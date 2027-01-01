#pragma once
// Kablosuz isler: cihazlar arasi mesaj/telsiz (ESP-NOW) ve telefonla dosya aktarimi (kendi Wi-Fi agi).
// Hepsi agTask gorevinde doner. STM32 komutlari yalnizca bayrak birakir, beklemez.
#include <WiFi.h>
#include <DNSServer.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_random.h>
#include <esp_mac.h>
#include <lwip/sockets.h>
#ifndef SIMULATOR
static inline uint32_t agMillis(){return millis();}
static inline void agBekle(int ms){TickType_t t=pdMS_TO_TICKS(ms);vTaskDelay(t?t:1);}
#endif
#include "Telsiz.h"
#include "Telefon.h"
namespace ag {
constexpr int KANAL=6;constexpr uint32_t HALKA=cw::span*416;   // 798720 bayt, PSRAM'deki resim alani
static volatile uint8_t istenen=0;static volatile uint32_t kurNo=0;static cw::AgKur ayar={};
static uint8_t acik=0,hata=0;static uint32_t kurulu=0,kimlik=0;static bool kuruldu=false;
static uint8_t* halka;                                  // = jpegData
static volatile uint32_t uret=0,tuket=0,istekNo=0,istekBoy=0;static volatile uint8_t istek=0;
static volatile int sonuc=-1;static volatile bool hazirlandi=false;
static char istekAd[62]="",istekKlasor[10]="",sonucYazi[62]="";
static cw::Msj gidecek;static volatile bool gidecekVar=false;
static volatile int32_t konEn=cw::KONUM_YOK,konBoy=cw::KONUM_YOK;
// ---- Mikrofon ve telsiz sesi (12 kHz)
static volatile bool konus=false,mikAcik=false,mikVar=false,sonGonder=false;static volatile uint16_t mikSeviye=0;
static int16_t sesKuyruk[8][telsiz::SESORNEK];static volatile uint8_t sY=0,sO=0;static int sN=0;
constexpr int RXB=6000;static int16_t rx[RXB];static volatile uint32_t rxY=0,rxO=0;static volatile bool rxSon=false;static bool rxCal=false;
static int32_t dcT=0;static float kazanc=6;
// Ses gorevi: 24 kHz, 256 ornek, 32 bit INMP441 (sol)
static void mikIsle(const int32_t*g,int n){
  static int32_t onceki=0;static uint32_t ayni=0;int tepe=0;
  for(int i=0;i<n;i+=2){
    int32_t a=g[i*2]>>12,b=g[i*2+2]>>12;if(a==onceki&&b==onceki)ayni++;else ayni=0;onceki=b;
    int32_t x=(a+b)/2;dcT+=((x<<8)-dcT)>>9;x-=dcT>>8;   // iki ornegi birlestir, sabit kaymayi at
    int32_t y=int32_t(x*kazanc/4);if(y>32767)y=32767;if(y<-32768)y=-32768;int m=y<0?-y:y;if(m>tepe)tepe=m;
    if(konus||sonGonder){
      sesKuyruk[sY&7][sN++]=y;if(sN==telsiz::SESORNEK){sN=0;if(uint8_t(sY-sO)<7)sY=sY+1;}
    }
    if(mikAcik&&halka){uint32_t u=uret;if(u-tuket<HALKA-2){halka[u%HALKA]=y;halka[(u+1)%HALKA]=y>>8;uret=u+2;}}
  }
  mikVar=ayni<6000;                                     // hep ayni deger: mikrofon takili degil
  if(tepe>26000)kazanc*=.86f;else if(tepe<9000&&tepe>250&&kazanc<40)kazanc*=1.004f;
  mikSeviye=max(uint32_t(tepe),uint32_t(mikSeviye)*7/8);
}
static int32_t rxOrnek(){                               // 24 kHz'e cikarilmis telsiz sesi
  static bool ara=false;static int16_t eski=0,yeni=0;
  if(!rxCal){if(rxY-rxO>=960||(rxSon&&rxY!=rxO))rxCal=true;else{eski=yeni=0;return 0;}}
  if(ara){ara=false;return yeni;}
  if(rxO==rxY){rxCal=false;rxSon=false;return 0;}
  eski=yeni;yeni=rx[rxO%RXB];rxO=rxO+1;ara=true;return (int32_t(eski)+yeni)/2;
}
static uint16_t kucukUtf(const char*&p){                // UTF-8 -> tek bayt ISO-8859-9
  uint8_t c=*p++;if(c<128)return c;int e=c>=240?3:c>=224?2:1;uint32_t u=c&(e==1?31:e==2?15:7);while(e--&&(*p&192)==128)u=u<<6|(*p++&63);
  switch(u){case 286:return 208;case 287:return 240;case 304:return 221;case 305:return 253;case 350:return 222;case 351:return 254;}
  return u<256?u:'_';
}
static void utf8Latin(char*o,const char*p,int n){int i=0;while(*p&&i<n-1)o[i++]=char(kucukUtf(p));o[i]=0;}
static void yuzdeCoz(char*o,const char*p,int n){
  auto h=[](char c){return c<='9'?c-'0':(c|32)-'a'+10;};int i=0;
  while(*p&&*p!='&'&&*p!=' '&&i<n-1){if(*p=='%'&&isxdigit(p[1])&&isxdigit(p[2])){o[i++]=h(p[1])*16+h(p[2]);p+=3;}else o[i++]=*p++;}
  o[i]=0;
}
static bool parametre(const char*yol,const char*ad,char*o,int n){
  char u[140];o[0]=0;const char*p=strchr(yol,'?');int L=strlen(ad);
  while(p){p++;if(!strncmp(p,ad,L)&&p[L]=='='){yuzdeCoz(u,p+L+1,sizeof u);utf8Latin(o,u,n);return true;}p=strchr(p,'&');}
  return false;
}
static void ara();
static bool yazTum(WiFiClient&c,const uint8_t*p,size_t n){
  uint32_t t=agMillis();while(n){size_t k=c.write(p,n>4096?4096:n);if(k){p+=k;n-=k;t=agMillis();}else{if(!c.connected()||agMillis()-t>10000)return false;agBekle(2);}ara();}
  return true;
}
static void cevap(WiFiClient&c,int kod,const char*tip,const uint8_t*p,size_t n,const char*ek=""){
  char h[240];int k=snprintf(h,sizeof h,"HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %u\r\nCache-Control: no-store\r\nConnection: close\r\n%s\r\n",kod,kod==200?"OK":kod==204?"No Content":kod==302?"Found":"Hata",tip,unsigned(n),ek);
  if(yazTum(c,(const uint8_t*)h,k)&&n)yazTum(c,p,n);
}
static void metin(WiFiClient&c,int kod,const char*s){cevap(c,kod,"text/plain",(const uint8_t*)s,strlen(s));}
static void istekBaslat(uint8_t tur,uint32_t boy){
  istek=0;uret=tuket=0;sonuc=-1;hazirlandi=false;sonucYazi[0]=0;istekBoy=boy;__sync_synchronize();istekNo=istekNo+1;istek=tur;
}
static bool stmBekle(uint32_t sure,bool hazirlik){
  uint32_t t=agMillis();while(sonuc<0&&!(hazirlik&&hazirlandi)){if(agMillis()-t>sure)return false;ara();agBekle(2);}
  return true;
}
static void yukle(WiFiClient&c,const char*yol,uint32_t boy){
  parametre(yol,"k",istekKlasor,sizeof istekKlasor);parametre(yol,"ad",istekAd,sizeof istekAd);
  static const char*const izin[]={"VIDEO","MUZIK","FOTO","KITAP","KART"};bool iyi=false;for(auto k:izin)iyi|=!strcmp(k,istekKlasor);
  if(!iyi||!istekAd[0]||!boy||!halka){metin(c,400,"Istek hatali");return;}
  istekBaslat(1,boy);if(!stmBekle(8000,true)||sonuc>=0){metin(c,507,sonucYazi[0]?sonucYazi:"Ilter hazir degil");istek=0;return;}
  static uint8_t t[2048];uint32_t son=agMillis();
  while(uret<boy&&sonuc<0){
    uint32_t bos=HALKA-(uret-tuket),y=uret%HALKA,n=boy-uret;if(n>bos)n=bos;if(n>HALKA-y)n=HALKA-y;if(n>sizeof t)n=sizeof t;
    int k=n?c.available():0;
    if(k>0){k=c.read(t,uint32_t(k)<n?k:n);if(k>0){memcpy(halka+y,t,k);__sync_synchronize();uret=uret+k;son=agMillis();}}
    else{if(agMillis()-son>12000||(!c.connected()&&!c.available()))break;agBekle(1);}
    ara();
  }
  if(uret<boy&&sonuc<0){istek=0;return;}                // telefon koptu; STM32 bunu gorup vazgecer
  if(!stmBekle(15000,false)){istek=0;metin(c,504,"Ilter cevap vermedi");return;}
  metin(c,sonuc?507:200,sonucYazi);istek=0;
}
static void indir(WiFiClient&c,const char*yol,bool liste){
  parametre(yol,"k",istekKlasor,sizeof istekKlasor);parametre(yol,"ad",istekAd,sizeof istekAd);
  if(!halka){metin(c,500,"PSRAM yok");return;}
  istekBaslat(liste?2:3,0);
  if(liste){
    if(!stmBekle(9000,false)||sonuc){metin(c,507,sonucYazi[0]?sonucYazi:"Ilter hazir degil");istek=0;return;}
    cevap(c,200,"text/plain",halka,uret);istek=0;return;
  }
  if(!stmBekle(8000,true)||sonuc>=0){metin(c,404,sonucYazi[0]?sonucYazi:"Dosya yok");istek=0;return;}
  uint32_t boy=istekBoy;char h[200];int k=snprintf(h,sizeof h,"HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\nContent-Disposition: attachment\r\nContent-Length: %u\r\nConnection: close\r\n\r\n",unsigned(boy));
  bool iyi=yazTum(c,(const uint8_t*)h,k);uint32_t son=agMillis();
  while(iyi&&tuket<boy){
    uint32_t n=uret-tuket,y=tuket%HALKA;if(n>HALKA-y)n=HALKA-y;if(n>4096)n=4096;
    if(n){iyi=yazTum(c,halka+y,n);tuket=tuket+n;son=agMillis();}else{if(agMillis()-son>8000||sonuc>0)iyi=false;agBekle(1);}
    ara();
  }
  istek=0;
}
static WiFiServer sunucu(80);static DNSServer dns;
// ---- Telefondan calma: govde sarki hizinda okunur, TCP telefonu kendiliginden bekletir.
// tip=m ham MP3, tip=p 24 kHz mono 16 bit. Calarken gelen kisa istekler (/dur /ses /durum) icten karsilanir.
static volatile bool telDur=false;static uint32_t telBas=0;
static void http(bool ic=false);
static void ses(const char*yol){char s[8];if(parametre(yol,"s",s,sizeof s)&&isdigit(uint8_t(s[0]))){int d=atoi(s);sesDuzey=d>100?100:d;}}
static void telDurum(WiFiClient&c){char s[80];snprintf(s,sizeof s,"{\"cal\":%d,\"ms\":%lu,\"ses\":%d}",int(telCalar),(unsigned long)(telCalar?(mp3::toplamCikan-telBas)/24:0),int(sesDuzey));cevap(c,200,"application/json",(const uint8_t*)s,strlen(s));}
static void cal(WiFiClient&c,const char*yol,uint32_t boy){
  char tip[4];parametre(yol,"tip",tip,sizeof tip);bool ham=tip[0]=='p';
  if(!boy||!pcmStream||!kontakOn||konus||istek){metin(c,503,"Ilter hazir degil");return;}
  parametre(yol,"ad",istekAd,sizeof istekAd);uint32_t benim=sesSahip,t=agMillis();telDur=false;
  if(ham){mp3::dur();notaSayi=0;sesSil=true;while(sesSil&&agMillis()-t<300)agBekle(2);}
  else{if(!mp3::basla()){metin(c,500,"Bellek yok");return;}while(!mp3::acik()&&agMillis()-t<700)agBekle(2);if(!mp3::acik()){metin(c,500,"Ses baslamadi");return;}}
  telBas=mp3::toplamCikan;telCalar=true;ses(yol);
  static uint8_t v[2050];uint32_t al=0,son=agMillis();int art=0;
  auto surer=[&]{return !telDur&&sesSahip==benim&&kontakOn&&(ham||mp3::acik());};
  auto hizmet=[&]{ara();dns.processNextRequest();http(true);};
  while(al<boy&&surer()){
    uint32_t bos=ham?xStreamBufferSpacesAvailable(pcmStream):mp3::bosYer(),n=boy-al;if(n>2048)n=2048;
    if(bos<n+2){son=agMillis();agBekle(4);hizmet();continue;}
    int k=c.available();
    if(k>0){
      k=c.read(v+art,uint32_t(k)<n?k:n);
      if(k>0){al+=k;son=agMillis();k+=art;art=0;
        if(ham){art=k&1;k-=art;if(k)xStreamBufferSend(pcmStream,v,k,0);if(art)v[0]=v[k];}else mp3::ekle(v,k);}
    }else{if(agMillis()-son>12000||!c.connected())break;agBekle(2);hizmet();}
  }
  bool tam=al==boy;
  if(tam&&surer()){                                      // kalan ses de calsin
    if(!ham)mp3::son=true;t=agMillis();
    while(surer()&&agMillis()-t<8000&&!(ham?bool(xStreamBufferIsEmpty(pcmStream)):bool(mp3::bitti))){agBekle(5);hizmet();}
    tam=surer();
  }else tam=false;
  if(sesSahip==benim){if(!tam){mp3::dur();sesSil=true;}else if(!ham)mp3::dur();}
  bool baska=sesSahip!=benim;telCalar=false;sesDuzey=menuSes;istekAd[0]=0;
  metin(c,200,tam?"bitti":baska?"baska":!kontakOn?"kapali":"durdu");
}
static void http(bool ic){
  WiFiClient c=sunucu.accept();if(!c)return;
  static char tampon[2][1400];constexpr int BB=1400;char*b=tampon[ic];int n=0;uint32_t t=agMillis(),sabir=ic?250:3000;
  while(n<BB-1&&agMillis()-t<sabir){           // baslik satirlari
    if(c.available()){b[n++]=c.read();if(n>3&&!memcmp(b+n-4,"\r\n\r\n",4))break;}
    else{if(!c.connected()||(!n&&agMillis()-t>800))break;agBekle(1);ara();}   // bos acilan baglanti digerlerini bekletmesin
  }
  b[n]=0;if(n<10){Serial.printf("HTTP bos baglanti, %d bayt\n",n);c.stop();return;}
  bool post=!strncmp(b,"POST ",5);char*yol=strchr(b,' ');if(!yol){c.stop();return;}yol++;
  char*son=strstr(yol," HTTP"),*bas=strstr(b,"\r\n");if(!son||!bas){c.stop();return;}*son=0;
  Serial.printf("HTTP %s %.60s\n",post?"POST":"GET",yol);
  uint32_t boy=0;for(char*p=bas;p&&p[2];p=strstr(p+2,"\r\n"))if(!strncasecmp(p+2,"Content-Length:",15))boy=strtoul(p+17,nullptr,10);
  auto yolu=[&](const char*s){int L=strlen(s);return !strncmp(yol,s,L)&&(!yol[L]||yol[L]=='?');};
  if(yolu("/durum"))telDurum(c);
  else if(yolu("/ses")){ses(yol);telDurum(c);}
  else if(yolu("/dur")){telDur=true;telDurum(c);}
  else if(ic&&(yolu("/cal")||yolu("/yukle")||yolu("/liste")||yolu("/indir")))metin(c,503,"Once muzigi durdur");
  else if(post&&yolu("/cal"))cal(c,yol,boy);
  else if(post&&yolu("/yukle"))yukle(c,yol,boy);
  else if(yolu("/liste"))indir(c,yol,true);
  else if(yolu("/indir"))indir(c,yol,false);
  else if(yolu("/"))cevap(c,200,"text/html; charset=utf-8",TELEFON_SAYFA,sizeof TELEFON_SAYFA,"Content-Encoding: gzip\r\n");
  // Telefonun "internet var mi" sorusuna evet de ki aga bagli kalsin
  else if(yolu("/generate_204")||yolu("/gen_204"))cevap(c,204,"text/plain",nullptr,0);
  else if(yolu("/hotspot-detect.html")||yolu("/library/test/success.html"))cevap(c,200,"text/html",(const uint8_t*)"<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>",68);
  else if(yolu("/connecttest.txt"))metin(c,200,"Microsoft Connect Test");
  else if(yolu("/favicon.ico"))cevap(c,404,"text/plain",nullptr,0);
  else cevap(c,302,"text/plain",nullptr,0,"Location: http://192.168.4.1/\r\n");
  uint32_t gt=agMillis();bool ulasti=false;
  if(!post&&c.fd()>=0){                                  // yazma bitti de, telefon hepsini alip kapatana kadar bekle
    int fd=c.fd();::shutdown(fd,SHUT_WR);uint8_t g[64];
    while(agMillis()-gt<(ic?120u:2500u)){int q=::recv(fd,g,sizeof g,MSG_DONTWAIT);if(!q){ulasti=true;break;}if(q<0&&errno!=EWOULDBLOCK&&errno!=EAGAIN)break;agBekle(2);ara();}
    Serial.printf("  cevap %lu ms, telefon %s %lu ms\n",(unsigned long)(gt-t),ulasti?"aldi":"ALMADI",(unsigned long)(agMillis()-gt));c.stop();return;
  }
  // Hata cevabi telefona ulassin diye yarim kalan veriyi oku ve at
  uint32_t k=agMillis(),k0=k;static uint8_t cop[1024];
  while(c.connected()&&agMillis()-k<60&&agMillis()-k0<(ic||yolu("/cal")?150:20000)){if(c.available()>0&&c.read(cop,sizeof cop)>0)k=agMillis();else agBekle(2);ara();}
  c.stop();
}
#if ESP_IDF_VERSION>=ESP_IDF_VERSION_VAL(5,0,0)
static void alindi(const esp_now_recv_info_t*b,const uint8_t*p,int n){telsiz::hamGeldi(p,n,b->rx_ctrl?b->rx_ctrl->rssi:0);}
#else
static void alindi(const uint8_t*,const uint8_t*p,int n){telsiz::hamGeldi(p,n,0);}
#endif
static void agOlay(WiFiEvent_t e){
  if(e==ARDUINO_EVENT_WIFI_AP_STACONNECTED)Serial.println("AG telefon baglandi");
  else if(e==ARDUINO_EVENT_WIFI_AP_STADISCONNECTED)Serial.println("AG telefon ayrildi");
  else if(e==ARDUINO_EVENT_WIFI_AP_STAIPASSIGNED)Serial.println("AG telefona adres verildi");
}
static void uygula(){                                   // istenen kipe gec
  uint8_t m=istenen;uint32_t no=kurNo;
  if(acik&cw::AgMesaj){esp_now_deinit();telsiz::kapat();}
  if(acik&cw::AgDosya){sunucu.end();dns.stop();WiFi.softAPdisconnect(true);}
  acik=0;hata=0;istek=0;konus=false;
  if(!m){if(kuruldu){WiFi.mode(WIFI_OFF);kuruldu=false;}kurulu=no;return;}
  {static bool o=false;if(!o){o=true;WiFi.onEvent(agOlay);}}
  WiFi.persistent(false);
  WiFi.mode((m&cw::AgDosya)?WIFI_AP_STA:WIFI_STA);kuruldu=true;WiFi.setSleep(false);
  if(m&cw::AgDosya){
    if(WiFi.softAP(ayar.ssid,ayar.sifre,KANAL,0,2)){dns.start(53,"*",WiFi.softAPIP());sunucu.begin();Serial.printf("AG acildi %s\n",WiFi.softAPIP().toString().c_str());acik|=cw::AgDosya;}else hata=1;
  }else esp_wifi_set_channel(KANAL,WIFI_SECOND_CHAN_NONE);
  if(m&cw::AgMesaj){
    uint8_t mac[6];esp_read_mac(mac,ESP_MAC_WIFI_STA);memcpy(&kimlik,mac+2,4);
    esp_now_peer_info_t p={};memset(p.peer_addr,255,6);p.channel=0;p.ifidx=WIFI_IF_STA;p.encrypt=false;
    if(esp_now_init()==ESP_OK&&esp_now_register_recv_cb(alindi)==ESP_OK&&esp_now_add_peer(&p)==ESP_OK&&telsiz::kur(ayar.ad,ayar.oda,kimlik))acik|=cw::AgMesaj;else hata|=2;
  }
  kurulu=no;
}
static void ara(){                                      // uzun aktarimlarda da mesajlar aksın
  static bool ic=false;if(ic)return;ic=true;
  if(acik&cw::AgMesaj){
    telsiz::benEn=konEn;telsiz::benBoy=konBoy;
    if(gidecekVar){if(!telsiz::yolla(gidecek.tur,gidecek.no,gidecek.en,gidecek.boy,gidecek.metin)){cw::Msj m={};m.tur=cw::MUlasmadi;m.no=gidecek.no;telsiz::bildirKayit(m);}gidecekVar=false;}
    while(sO!=sY){uint8_t i=sO;bool son=sonGonder&&uint8_t(i+1)==sY;telsiz::sesYolla(sesKuyruk[i&7],son);sO=i+1;if(son)sonGonder=false;}
    telsiz::tik(agMillis());
  }
  ic=false;
}
static void tur(){
  if(!halka)halka=jpegData;
  if(kurulu!=kurNo)uygula();
  ara();
  if(acik&cw::AgDosya){dns.processNextRequest();http();}
}
// ---- STM32 komutlari (SPI gorevi). Hicbiri beklemez.
static uint8_t komut(const cw::Frame&q,cw::Frame&r){
  switch(q.cmd){
    case cw::AgMod:
      if(q.len!=sizeof(cw::AgKur))return 2;
      memcpy(&ayar,q.payload,sizeof ayar);istenen=q.offset;kurNo=kurNo+1;return 0;
    case cw::AgDurumu:{
      cw::AgDurum d={};bool son=kurulu==kurNo;d.acik=son?acik:0;d.hata=hata;d.telefon=(acik&cw::AgDosya)?WiFi.softAPgetStationNum():0;d.istek=istek;
      d.konusuyor=konus;d.mikVar=mikVar;d.kisi=telsiz::hazir?telsiz::kisiSayi():0;d.konusanVar=telsiz::konusanKim!=0;
      d.yedek2[0]=telCalar;d.istekNo=istekNo;d.boy=istekBoy;d.uretilen=uret;d.msjSon=telsiz::gelenSon;d.kimlik=kimlik;d.mikSeviye=mikSeviye;
      memcpy(d.ad,istekAd,62);memcpy(d.klasor,istekKlasor,10);memcpy(d.konusan,telsiz::konusanAd,14);
      memcpy(r.payload,&d,sizeof d);r.len=sizeof d;return 0;}
    case cw::MsjYolla:
      if(q.len!=sizeof(cw::Msj)||!(acik&cw::AgMesaj))return 2;
      if(gidecekVar)return 7;memcpy(&gidecek,q.payload,sizeof gidecek);gidecek.metin[121]=0;__sync_synchronize();gidecekVar=true;return 0;
    case cw::MsjAl:{                                    // offset: STM32'nin son gordugu sira
      uint32_t son=telsiz::gelenSon,i=q.offset;if(i>son)i=0;if(son-i>16)i=son-16;int n=0;
      for(;i<son&&n<12;i++,n++)memcpy(r.payload+n*sizeof(cw::Msj),&telsiz::gelen[i%16],sizeof(cw::Msj));
      r.len=n*sizeof(cw::Msj);r.offset=son;return 0;}
    case cw::KonumVer:if(q.len!=8)return 2;{int32_t v[2];memcpy(v,q.payload,8);konEn=v[0];konBoy=v[1];}
      {int n=0;for(auto&k:telsiz::kisi)if(k.kim){telsiz::Kisi t=k;t.an=(agMillis()-k.an)/1000;memcpy(r.payload+n++*sizeof t,&t,sizeof t);}r.len=n*sizeof(telsiz::Kisi);}return 0;
    case cw::DosyaAc:                                   // aktarim basliyor; offset: dosya boyu
      if(!istek)return 5;istekBoy=istek==3?q.offset:istekBoy;hazirlandi=true;return 0;
    case cw::DosyaAl:{                                  // offset: STM32'nin karta yazdigi bayt
      if(istek!=1)return 5;uint32_t t=q.offset;if(t<tuket||t>uret)return 3;if(t>3840&&t-3840>tuket)tuket=t-3840;   // kaybolan cevap yeniden istenebilsin
      uint32_t n=uret-t,y=t%HALKA;if(n>cw::span)n=cw::span;if(n>HALKA-y)n=HALKA-y;if(n<cw::span&&uret!=istekBoy)n=0;
      r.offset=t;r.len=n;memcpy(r.payload,halka+y,n);return 0;}
    case cw::DosyaVer:
      if(istek!=2&&istek!=3)return 5;if(q.offset<uret)return 0;if(q.offset!=uret)return 3;if(uret-tuket+q.len>HALKA)return 7;
      {uint32_t y=uret%HALKA,a=min(uint32_t(q.len),HALKA-y);memcpy(halka+y,q.payload,a);memcpy(halka,q.payload+a,q.len-a);__sync_synchronize();uret=uret+q.len;}return 0;
    case cw::DosyaSonuc:
      {int n=q.len>61?61:q.len;memcpy(sonucYazi,q.payload,n);sonucYazi[n]=0;}__sync_synchronize();sonuc=q.offset;return 0;
    case cw::Konus:
      if(q.offset){if(!(acik&cw::AgMesaj))return 5;sN=0;telsiz::adT=0;telsiz::adI=0;sonGonder=false;konus=true;}
      else if(konus){konus=false;sonGonder=true;}
      return 0;
    case cw::MikAc:
      if(q.offset){if(!halka||istek)return 5;uret=tuket=0;mikAcik=true;}else mikAcik=false;return 0;
    case cw::MikAl:{
      uint32_t t=q.offset;if(t<tuket||t>uret)return 3;if(t>3840&&t-3840>tuket)tuket=t-3840;uint32_t n=uret-t,y=t%HALKA;if(n>cw::span)n=cw::span;if(n>HALKA-y)n=HALKA-y;if(n<cw::span&&mikAcik)n=0;
      r.offset=t;r.len=n;memcpy(r.payload,halka+y,n);return 0;}
  }
  return 6;
}
}
void telsizHavaya(const uint8_t*p,int n){static const uint8_t herkes[6]={255,255,255,255,255,255};esp_now_send(herkes,p,n);}
void telsizRastgele(uint8_t*p,int n){esp_fill_random(p,n);}
void telsizSesGeldi(const int16_t*p,int n,bool son){
  if(ag::rxY-ag::rxO+n>ag::RXB)return;for(int i=0;i<n;i++)ag::rx[(ag::rxY+i)%ag::RXB]=p[i];__sync_synchronize();ag::rxY=ag::rxY+n;if(son)ag::rxSon=true;
}
