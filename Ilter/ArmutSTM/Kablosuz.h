// Mesaj, telsiz ve telefonla dosya aktarimi. Radyo ESP32'dedir, burada ekran ve karar tarafi var.
namespace dat {                                         // ILTER.DAT: 64 KB, bir kez ayrilir, sonra yerinde degisir
depo::Dosya d;uint32_t kartNo=0;constexpr uint32_t BOY=65536,MESAJ=512,DESTE=8192;
bool ac(bool olustur){
 if(!depo::hazir())return false;if(d.acik&&kartNo==depo::kartNo)return true;
 depo::Oge o;d.acik=false;
 if(!yaz::adBul(wiki::book.topDir(),"ILTER.DAT",o)||o.size!=BOY){
  if(!olustur)return false;
  static uint8_t b[512];if(!yaz::basla(BOY,b,512))return false;uint8_t s[128]={};for(uint32_t i=0;i<BOY;i+=128)if(!yaz::ekle(s,128))return false;
  if(!yaz::bitir("","ILTER.DAT")||!yaz::adBul(wiki::book.topDir(),yaz::sonAd,o))return false;
 }
 kartNo=depo::kartNo;return d.ac(o.cluster,uint32_t(o.size),o.flat);
}
bool oku(uint32_t y,void*p,uint32_t n){return ac(false)&&d.oku(y,p,n);}
bool sakla(uint32_t y,const uint8_t*p,uint32_t n){return ac(true)&&yaz::yerinde(d,y,p,n);}
}
namespace duzen {
struct EkVeri{uint32_t im;char ad[14],oda[26],sifre[10];uint8_t acik,konum,yedek[8];uint32_t crc;}ek;
constexpr int EKYER=3072;static_assert(YER+sizeof(Veri)<=EKYER,"ek EEPROM");
bool ekKirli=false;
uint32_t ekOzet(){uint32_t h=2166136261u;for(unsigned i=0;i<offsetof(EkVeri,crc);i++)h=(h^((const uint8_t*)&ek)[i])*16777619u;return h;}
void ekYukle(){
 for(unsigned i=0;i<sizeof ek;i++)((uint8_t*)&ek)[i]=eeprom_buffered_read_byte(EKYER+i);
 if(ek.im!=0x354B4549||ek.crc!=ekOzet()){memset(&ek,0,sizeof ek);ek.im=0x354B4549;ek.konum=1;}
}
void ekKaydet(){
 ekKirli=false;uint32_t c=ekOzet();if(c==ek.crc)return;ek.crc=c;
 for(unsigned i=0;i<sizeof ek;i++)eeprom_buffered_write_byte(EKYER+i,((const uint8_t*)&ek)[i]);flashYaz();
}
}
// Yaziyi kelimelerden bolerek yazar, satir sayisini dondurur. ciz=false yalniz olcer
int sarYaz(int x,int y,int en,const char*s,const Font&f,uint16_t c,int aralik,bool ciz=true,int enCok=99,int*enGenis=nullptr,bool orta=false){
 int sat=0;char t[64];if(enGenis)*enGenis=0;s=T(s);
 while(*s&&sat<enCok){
  int n=0,w=0,son=-1;const char*sonS=s;
  while(*s&&*s!='\n'&&n<61){int g=harfAdim(s,f);if(w+g>en)break;bool k=dil::boyu(s)==2;if(k)t[n++]=*s++;t[n++]=*s++;w+=g;if(s[-1]==' '||s[-1]=='-'||(k&&dil::secili==dil::Zh)){son=n;sonS=s;}}
  if(*s&&*s!='\n'&&*s!=' '&&son>0){n=son;s=sonS;}
  while(*s==' ')s++;if(*s=='\n')s++;t[n]=0;while(n&&t[n-1]==' ')t[--n]=0;
  if(enGenis)*enGenis=max(*enGenis,genislikHam(t,f));
  if(ciz)yaziHam(orta?x+(en-genislikHam(t,f))/2:x,y+sat*aralik,t,f,c);sat++;
 }
 return sat;
}
namespace kab {                                         // ESP32'deki kablosuz modulle konusma
using duzen::ek;
cw::AgDurum d={};uint8_t istenen=0;uint32_t an=0,kurAn=0,sonSira=0,konumAn=0;bool gecerli=false;
struct Kisi{uint32_t kim,an;char ad[14];int32_t en,boy;int8_t rssi;};Kisi kisi[8];int kisiS=0;
static_assert(sizeof(Kisi)==36,"kisi");
bool kur(uint8_t mod){
 cw::AgKur k={};strncpy(k.ad,ek.ad[0]?ek.ad:"\335lter",13);strncpy(k.oda,ek.oda,25);snprintf(k.ssid,20,"Ilter-%04lu",(unsigned long)(HAL_GetUIDw0()^HAL_GetUIDw1()^HAL_GetUIDw2())%10000);strncpy(k.sifre,ek.sifre,9);
 istenen=mod;kurAn=millis();gecerli=false;return wiki::helper.baglan()&&wiki::helper.ask(cw::AgMod,mod,(const uint8_t*)&k,sizeof k);
}
uint8_t olmasi(){return (ek.acik&&ek.oda[0]?cw::AgMesaj:0)|(page==Telefon?cw::AgDosya:0);}
bool oku(){auto&h=wiki::helper;if(!h.var||!h.ask(cw::AgDurumu)||h.frame.len!=sizeof d)return gecerli=false;memcpy(&d,h.frame.payload,sizeof d);return gecerli=true;}
bool mesajAcik(){return gecerli&&(d.acik&cw::AgMesaj);}
void geldi(const cw::Msj&);
void tik(){
 if(vid::oynuyor||page==Resim)return;
 uint8_t o=olmasi();uint32_t t=millis();
 if(o!=istenen&&t-kurAn>300){kur(o);return;}
 if(!o&&page!=Telsiz&&page!=Kaydedici){gecerli=false;return;}
 uint32_t ara=page==Telsiz?120:page==Telefon?250:mz::caliyor?1500:700;if(t-an<ara)return;an=t;
 if(!wiki::helper.var){static uint32_t e=0;if(t-e>15000){e=t;if(wiki::helper.baglan())kur(o);}return;}
 if(!oku())return;
 if(o&&(d.acik&o)!=o&&t-kurAn>4000){kur(o);return;}      // ESP32 yeniden basladiysa kipi tekrar iste
 if(!(d.acik&cw::AgMesaj))return;
 auto&h=wiki::helper;
 while(d.msjSon!=sonSira){
  if(d.msjSon<sonSira)sonSira=0;
  if(!h.ask(cw::MsjAl,sonSira)||!h.frame.len)break;cw::Msj m;memcpy(&m,h.frame.payload,sizeof m);sonSira=m.sira;geldi(m);
 }
 if(t-konumAn>4000||!konumAn){
  konumAn=t;int32_t k[2]={cw::KONUM_YOK,cw::KONUM_YOK};if(ek.konum&&nav::fixed()){k[0]=lround(nav::loc.lat*1e5);k[1]=lround(nav::loc.lon*1e5);}
  if(h.ask(cw::KonumVer,0,(const uint8_t*)k,8)){kisiS=min(8,int(h.frame.len/sizeof(Kisi)));memcpy(kisi,h.frame.payload,kisiS*sizeof(Kisi));}
 }
}
}
namespace evdon{void git(const char*,int32_t,int32_t,Page);}
namespace mesaj {
using duzen::ek;
struct Satir{uint32_t kimden,no;int32_t en,boy;uint8_t tur,durum,s,d;char ad[14],metin[122];};   // durum 0 yolda 1 iletildi 2 ulasmadi 3 gelen
constexpr int SAYI=24;Satir m[SAYI];int adet=0,kay=0,okunmamis=0;bool kirli=false,yuklendi=false;
char sosAd[14]="";uint32_t sosAn=0;
enum Gor{Sohbet,Hazir,Kisiler,Kur}gor=Sohbet;char taslak[122]="";bool yazdi=false;int odak=0;
const char*const hazirlar[]={"\335yiyim, merak etme","Geliyorum","Neredesin?","Bekle beni","Tamam","Hay\375r","Bulu\376ma yerindeyim","Eve d\366n\374yorum","Pilim az kald\375","Yard\375ma ihtiyac\375m var"};
void yukle(){if(yuklendi)return;yuklendi=true;static_assert(sizeof m<=4096-16,"mesaj boyu");if(dat::oku(dat::MESAJ,workArea,4096)&&le32(workArea)==0x314A534D){int n=workArea[4];if(n<=SAYI&&!adet){memcpy(m,workArea+16,sizeof m);adet=n;}}}
void sakla(){if(!kirli)return;kirli=false;memset(workArea+8192,0,4096);memcpy(workArea+8192,"MSJ1",4);workArea[8196]=adet;memcpy(workArea+8208,m,sizeof m);nav::layerCache=-1;dat::sakla(dat::MESAJ,workArea+8192,4096);}
Satir& yeni(){if(adet==SAYI){memmove(m,m+1,sizeof(Satir)*(SAYI-1));adet--;}auto&s=m[adet++];memset(&s,0,sizeof s);s.s=nowDate.h;s.d=nowDate.min;kay=0;kirli=true;return s;}
bool yolla(const char*t,uint8_t tur=cw::MYazi,bool konumlu=false){
 auto&s=yeni();s.tur=tur;s.no=micros()*2654435761u^millis();s.en=s.boy=cw::KONUM_YOK;strncpy(s.metin,t,121);
 if((konumlu||tur==cw::MSos)&&nav::fixed()){s.en=lround(nav::loc.lat*1e5);s.boy=lround(nav::loc.lon*1e5);}
 cw::Msj g={};g.tur=tur;g.no=s.no;g.en=s.en;g.boy=s.boy;strncpy(g.metin,s.metin,121);
 bool iyi=kab::mesajAcik();if(iyi){iyi=false;for(int i=0;i<4&&!iyi;i++){iyi=wiki::helper.ask(cw::MsjYolla,0,(const uint8_t*)&g,sizeof g);if(!iyi)delay(15);}}
 if(!iyi)s.durum=2;return iyi;
}
// ---- Cizim
int balonBoy(const Satir&s,int*en){int w;int n=sarYaz(0,0,176,s.metin,F2,0,19,false,8,&w);if(s.en!=cw::KONUM_YOK)w=max(w,150);*en=max(w,70)+20;return n*19+24+(s.durum==3?15:0)+(s.en!=cw::KONUM_YOK?20:0);}
int balonY[SAYI];
void sohbetBoya(){
 baslik("Mesaj",K_AYAR2);
 char b[40];if(!ek.acik||!ek.oda[0])strcpy(b,"Kapal\375, ayarlardan a\347");else if(!kab::mesajAcik())strcpy(b,wiki::helper.var?"A\347\375l\375yor":"ESP32 cevap vermiyor");else if(kab::d.kisi)snprintf(b,40,T("%d ki\376i yak\375nda"),kab::d.kisi);else strcpy(b,"Yak\375nda kimse yok");
 yaziSag(206,13,b,F1,kab::mesajAcik()&&kab::d.kisi?mint:SOLUK,130);
 int y=262;for(int i=adet-1;i>=0;i--)balonY[i]=0;
 if(!adet){yaziOrta(120,120,"Hen\374z mesaj yok",F2,SOLUK);yaziOrta(120,146,"Ayn\375 oda \376ifresini yazan",F1,SOLUK);yaziOrta(120,162,"cihazlarla konu\376ursun.",F1,SOLUK);}
 for(int i=adet-1-kay;i>=0&&y>44;i--){
  auto&s=m[i];int w,h=balonBoy(s,&w);y-=h+6;balonY[i]=y;bool ben=s.durum!=3;int x=ben?234-w:6;if(y+h<38)break;
  uint16_t z=s.tur==cw::MSos?KIRMIZI:ben?renk(24,104,92):KART2;
  if(gorunur(x,y,w,h)){
   int ky=ky0;ky0=max(ky0,38);
   kutu(x,y,w,h,12,z);int yy=y+6;if(!ben){yazi(x+10,yy,s.ad,F1,s.tur==cw::MSos?BEYAZ:mint,w-20);yy+=15;}
   yy+=19*sarYaz(x+10,yy,176,s.metin,F2,BEYAZ,19,true,8);
   if(s.en!=cw::KONUM_YOK){simge(x+7,yy-1,K_GPS,BEYAZ);yazi(x+30,yy+1,ben?"Konumun eklendi":"Konum: yol g\366ster",F1,BEYAZ);yy+=20;}
   char t[20];snprintf(t,20,"%02d:%02d",s.s,s.d);yaziSag(x+w-(ben?24:10),yy-1,t,F1,SOLUK);
   if(ben)simge(x+w-22,yy-4,s.durum==1?K_TIK:s.durum==2?K_CARPI:K_GONDER,s.durum==1?mint:s.durum==2?KIRMIZI:SOLUK);
   ky0=ky;
  }
 }
 dolgu(0,266,240,54,KART);const int k[]={K_YAZI,K_HIZLI,K_GPS,K_KISI};const char*a[]={"Yaz","Haz\375r","Konum","Ki\376iler"};
 for(int i=0;i<4;i++){if(lis::odak&&odak==i)kutu(i*60+3,268,54,48,10,KART2);simge(i*60+20,274,k[i],mint);yaziOrta(i*60+30,298,a[i],F1,BEYAZ);}
}
void hazirSatir(int i,lis::Satir&s){strcpy(s.ust,hazirlar[i]);}
void kisiSatir(int i,lis::Satir&s){
 auto&k=kab::kisi[i];strcpy(s.ust,k.ad[0]?k.ad:"Ads\375z");s.simge=K_KISI;s.renk=uyg[U_MESAJ].b;const char*g=k.rssi>-60?"\347ok yak\375n":k.rssi>-75?"yak\375n":k.rssi>-88?"uzak":"s\375n\375rda";
 if(k.en!=cw::KONUM_YOK&&nav::fixed()){char a[16];mesafeYaz(a,metre(nav::loc.lat,nav::loc.lon,k.en/1e5,k.boy/1e5));snprintf(s.alt,48,T("%s, yolu g\366ster"),a);s.isaret=2;}
 else snprintf(s.alt,48,T("Sinyal %s, %lu sn \366nce"),T(g),(unsigned long)k.an);
}
void kurSatir(int i,lis::Satir&s){
 const char*u[]={"Ad\375m","Oda \376ifresi","Mesaj ve telsiz","Konum payla\376"};strcpy(s.ust,u[i]);const int k[]={K_KISI,K_KILIT,K_WIFI,K_GPS};s.simge=k[i];s.renk=i==2?YESIL:MAVI;
 if(i==0){strcpy(s.alt,ek.ad[0]?ek.ad:"Dokun, yaz");s.isaret=2;}else if(i==1){strcpy(s.alt,ek.oda[0]?ek.oda:"Dokun, yaz");s.isaret=2;}else{s.isaret=i==2?ek.acik:ek.konum;strcpy(s.alt,i==2?"Radyo a\347\375k kal\375r":"Odadakiler g\366r\374r");}
}
void boya(){
 if(gor==Sohbet){sohbetBoya();return;}
 baslik(gor==Hazir?"Haz\375r mesajlar":gor==Kisiler?"Yak\375ndakiler":"Mesaj ayarlar\375",-1);lis::boya();
 if(gor==Kur){yaziOrta(120,236,"Ayn\375 oda \376ifresini yazan cihazlar",F1,SOLUK);yaziOrta(120,252,"birbirini duyar. Uzun bir \376ifre se\347,",F1,SOLUK);yaziOrta(120,268,"ba\376kas\375 tahmin edemesin.",F1,SOLUK);}
}
void goster(Gor g){gor=g;bool o=lis::odak;if(g==Hazir)lis::kur(10,hazirSatir);else if(g==Kisiler)lis::kur(kab::kisiS,kisiSatir,"Yak\375nda kimse yok","Di\360er cihaz a\347\375k ve ayn\375 odada m\375?");else if(g==Kur){lis::kur(4,kurSatir);lis::gor=4;}lis::odak=o;yenile();}
void ac(){
 yukle();okunmamis=0;sosAn=0;
 if(yazdi){yazdi=false;if(taslak[0]&&gor==Sohbet){yolla(taslak);taslak[0]=0;}else if(gor==Kur){duzen::ekKirli=true;kab::kurAn=0;kab::istenen=255;}}
 if(gor==Sohbet&&(!ek.oda[0]||!ek.ad[0]))gor=Kur;
 goster(gor);
}
void yaz(){taslak[0]=0;yazdi=true;klavye::ac(taslak,120,"Mesaj",Mesaj);}
void dugme4(int i){
 if(i==0)yaz();else if(i==1)goster(Hazir);
 else if(i==2){if(!nav::fixed()){bildir("GPS konumu bekleniyor");return;}yolla("Buraday\375m",cw::MYazi,true);yenile();}
 else goster(Kisiler);
}
void balon(int i){auto&s=m[i];if(s.durum==3&&s.en!=cw::KONUM_YOK)evdon::git(s.ad,s.en,s.boy,Mesaj);else if(s.durum==2){char t[122];strcpy(t,s.metin);memmove(m+i,m+i+1,sizeof(Satir)*(adet-i-1));adet--;yolla(t);yenile();}}
void sec(int i){
 if(gor==Hazir){yolla(hazirlar[i]);goster(Sohbet);}
 else if(gor==Kisiler){auto&k=kab::kisi[i];if(k.en!=cw::KONUM_YOK)evdon::git(k.ad,k.en,k.boy,Mesaj);else bildir("Konumu bilinmiyor");}
 else if(i<2){yazdi=true;klavye::ac(i?ek.oda:ek.ad,i?25:13,i?"Oda \376ifresi":"Ad\375n",Mesaj);}
 else{if(i==2){if(!ek.oda[0]||!ek.ad[0]){bildir("\326nce ad ve \376ifre yaz");return;}ek.acik^=1;}else ek.konum^=1;duzen::ekKirli=true;lis::ciz();}
}
void dokun(Point p){
 if(gor!=Sohbet){int i=lis::bul(p);if(i>=0){lis::sec=i;sec(i);}return;}
 if(p.y<38){if(p.x>190)goster(Kur);return;}
 if(p.y>=266){dugme4(p.x/60);return;}
 for(int i=0;i<adet;i++){int w;if(balonY[i]&&p.y>=balonY[i]&&p.y<balonY[i]+balonBoy(m[i],&w)){balon(i);return;}}
}
void joy(int dx,int dy){if(gor!=Sohbet){lis::joy(dy);return;}lis::odak=true;if(dy)kay=constrain(kay-dy,0,max(0,adet-1));odak=wrap(odak+dx,4);yenile();}
void bas(){if(gor!=Sohbet){if(lis::adet)sec(lis::sec);}else dugme4(odak);}
bool geri(){if(gor==Sohbet||!ek.oda[0]||!ek.ad[0]){gor=Sohbet;return false;}goster(Sohbet);return true;}
void kapat(){if(page==Mesaj&&!yazdi&&gor!=Kur)gor=Sohbet;}
void surukle(int,int dy,Point){if(gor!=Sohbet){lis::kay(dy);return;}int e=kay;kay=constrain(kay+dy/50+(abs(dy)<50?(dy>0?1:-1):0),0,max(0,adet-1));if(e!=kay)yenile();}
void tik(){static uint8_t e=255,a=255;static uint32_t t=0;if(gor==Sohbet&&(e!=kab::d.kisi||a!=kab::mesajAcik())){e=kab::d.kisi;a=kab::mesajAcik();yenile(60,0,180,36);}if(gor==Kisiler&&millis()-t>2500){t=millis();if(lis::adet!=kab::kisiS)goster(Kisiler);else lis::ciz();}}
void sesVer(bool sos){static const cw::Nota a[]={{1320,70,80,2},{0,40,0,0},{1760,110,80,2}},b[]={{900,180,100,1},{1400,180,100,1},{900,180,100,1},{1400,180,100,1},{900,180,100,1},{1400,180,100,1}};if(muzikCaliyor()&&!sos)return;ses::ton(sos?b:a,sos?6:3);}
}
void kab::geldi(const cw::Msj&g){
 using namespace mesaj;yukle();
 if(g.tur==cw::MOnay||g.tur==cw::MUlasmadi){for(int i=adet;i--;)if(m[i].no==g.no&&m[i].durum!=3){if(m[i].durum!=1){m[i].durum=g.tur==cw::MOnay?1:2;kirli=true;if(page==Mesaj&&gor==Sohbet)yenile();}break;}return;}
 for(int i=0;i<adet;i++)if(m[i].no==g.no&&m[i].kimden==g.kimden)return;
 int k=kay;auto&s=yeni();if(k)kay=k+1;s.kimden=g.kimden;s.no=g.no;s.en=g.en;s.boy=g.boy;s.tur=g.tur;s.durum=3;memcpy(s.ad,g.ad,14);s.ad[13]=0;memcpy(s.metin,g.metin,122);s.metin[121]=0;
 bool sos=g.tur==cw::MSos;sesVer(sos);if(sos){strcpy(sosAd,s.ad);sosAn=millis();}
 if(page==Mesaj&&gor==Sohbet&&!asleep){lastInput=millis();yenile();return;}
 okunmamis++;
 if(asleep){asleep=false;light();lastInput=millis();}
 char t[40];snprintf(t,40,"%s: %.22s",s.ad,s.metin);
 if(page==Lock)kilitCiz(false);else if(page==Home){ev::ciz(0,0,240,320);bildir(t);}else if(page>=Cekmece&&page!=Oynat&&page!=Resim&&page!=Calar)bildir(t);
}
void acil::iste(){                                      // odadaki herkese konumlu yardim cagrisi
 if(!kab::mesajAcik()){bildir("\326nce Mesaj ayarlar\375n\375 a\347");return;}
 char t[60];snprintf(t,60,dil::acik()?"I need help! %s":"Yard\375ma ihtiyac\375m var! %s",duzen::v.acil[2]);mesaj::yukle();bildir(mesaj::yolla(t,cw::MSos,true)?"Yard\375m \347a\360r\375s\375 g\366nderildi":"G\366nderilemedi");
}
namespace stick{extern bool pressed;}
namespace telsizS {                                     // bas-konus
bool basik=false,ac_=false;uint32_t an=0,basAn=0;int cizim=0;
void boya(){
 baslik("Telsiz",K_AYAR2);auto&d=kab::d;bool h=kab::mesajAcik();char s[48];
 if(!h)strcpy(s,duzen::ek.acik?"Ba\360lan\375yor":"Kapal\375, ayarlardan a\347");else snprintf(s,48,T("%d ki\376i yak\375nda"),d.kisi);yaziOrta(120,46,s,F2,h&&d.kisi?mint:SOLUK);
 bool dinle=h&&d.konusanVar;uint16_t r=ac_?KIRMIZI:dinle?mint:KART2;int g=ac_?min(26,int(d.mikSeviye)/900):dinle?8+cizim%3*5:0;
 if(g)daire(120,162,72+g,r,8);daire(120,162,72,r);daire(120,162,64,kar(r,SIYAH,ac_||dinle?6:10));
 simgeBuyuk(107,128,B_KAYIT,BEYAZ);yaziOrta(120,166,ac_?"Konu\376uyorsun":dinle?"Dinliyorsun":"Bas\375l\375 tut",F2,BEYAZ);if(dinle&&!ac_)yaziOrta(120,186,d.konusan,F1,BEYAZ,110);else yaziOrta(120,186,ac_?"b\375rak\375nca biter":"ve konu\376",F1,BEYAZ);
 if(h&&!d.mikVar)yaziOrta(120,270,"Mikrofon yok, yaln\375z dinlersin",F1,TURUNCU);else yaziOrta(120,270,"Ayn\375 anda bir ki\376i konu\376ur",F1,SOLUK);
 yaziOrta(120,290,"Ses i\347in sesi h\375zl\375 panelden a\347",F1,SOLUK);
}
void konus(bool k){if(k==ac_)return;if(k&&(!kab::mesajAcik()||!kab::d.mikVar||kab::d.konusanVar))return;if(k&&mz::caliyor)mz::dur();if(wiki::helper.ask(cw::Konus,k)||!k)ac_=k;yenile(20,60,200,200);}
void ac(){ac_=basik=false;yenile();}
void dokun(Point p){if(p.y<40&&p.x>190){mesaj::gor=mesaj::Kur;go(Mesaj);}}
void tik(){
 Point h;bool b=stick::pressed;if(isPressed()&&rawTouch(h)){Point p=screenPoint(h);b=p.y>70&&p.y<255;}
 if(b){basAn=millis();lastInput=basAn;}
 if(b!=basik&&(b||millis()-basAn>130)){basik=b;konus(b);}
 if(kab::d.konusanVar)lastInput=millis();
 static uint32_t e=0;static uint8_t k=0,a=0;if((ac_||kab::d.konusanVar)&&millis()-e>160){e=millis();cizim++;yenile(20,60,200,200);}
 if(k!=kab::d.kisi+kab::d.konusanVar*16||a!=kab::mesajAcik()+kab::d.mikVar*2){k=kab::d.kisi+kab::d.konusanVar*16;a=kab::mesajAcik()+kab::d.mikVar*2;yenile();}
}
void kapat(){if(ac_){wiki::helper.ask(cw::Konus,0);ac_=false;}}
}
namespace telefon {                                     // telefonla dosya alip verme
uint32_t sonNo=0,pos=0,boy=0,ciz=0,sonIlerleme=0;bool aliyor=false,veriyor=false;char son[64]="",sonHata[40]="";int alinan=0;bool sayfaQr=false;uint8_t eskiTel=255;depo::Dosya vd;char isim[62];
extern uint8_t* const tamp;constexpr uint32_t TB=16384;uint8_t* const tamp=workArea+12288;
void qrYap(){char u[90];if(sayfaQr)strcpy(u,"http://192.168.4.1");else snprintf(u,90,"WIFI:T:WPA;S:Ilter-%04lu;P:%s;;",(unsigned long)(HAL_GetUIDw0()^HAL_GetUIDw1()^HAL_GetUIDw2())%10000,duzen::ek.sifre);qr::boyut=qr::qrUret((const uint8_t*)u,strlen(u),qr::kod);}
void boya(){
 baslik("Telefon",-1);bool h=kab::gecerli&&(kab::d.acik&cw::AgDosya);
 if(!wiki::helper.var){yaziOrta(120,140,"ESP32 cevap vermiyor",F2,KIRMIZI);return;}
 if(!h){yaziOrta(120,140,"A\360 a\347\375l\375yor",F2,SOLUK);return;}
 if(aliyor||veriyor){
  simgeBuyuk(107,90,B_TELEFON,mint);yaziOrta(120,126,aliyor?"Dosya geliyor":"Telefona gidiyor",F2,BEYAZ);yaziOrta(120,150,isim,F1,SOLUK,220);
  kutu(20,176,200,10,5,KART2);int w=boy?int(uint64_t(200)*pos/boy):0;if(w>9)kutu(20,176,w,10,5,mint);char a[16],b[16],s[40];depo::boyYaz(a,pos);depo::boyYaz(b,boy);snprintf(s,40,"%s / %s",a,b);yaziOrta(120,196,s,F1,BEYAZ);yaziOrta(120,226,"Bu ekrandan \347\375kma",F1,TURUNCU);return;
 }
 if(kab::d.yedek2[0]){
  simgeBuyuk(107,90,B_MUZIK,mint);yaziOrta(120,130,"Telefondan \347al\375yor",F2,BEYAZ);char a[63];strncpy(a,kab::d.ad,62);a[62]=0;yaziOrta(120,156,a,F1,SOLUK,220);yaziOrta(120,226,"Bu ekrandan \347\375kma",F1,TURUNCU);return;
 }
 int k=164/(qr::boyut+4),g=k*(qr::boyut+4),x0=120-g/2,y0=62;yaziOrta(120,42,sayfaQr?"2. Bunu da okut, sayfa a\347\375ls\375n":"1. Telefonun kameras\375yla okut",F2,BEYAZ);
 kutu(x0,y0,g,g,4,BEYAZ);for(int j=0;j<qr::boyut;j++)for(int i=0;i<qr::boyut;i++)if(qr::kod[(j*qr::boyut+i)>>3]>>((j*qr::boyut+i)&7)&1)dolgu(x0+(i+2)*k,y0+(j+2)*k,k,k,SIYAH);
 char s[48];int y=y0+g+8;
 if(sayfaQr){yaziOrta(120,y,"ya da taray\375c\375ya yaz:",F1,SOLUK);yaziOrta(120,y+16,"192.168.4.1",F2,mint);}
 else{snprintf(s,48,T("A\360: Ilter-%04lu"),(unsigned long)(HAL_GetUIDw0()^HAL_GetUIDw1()^HAL_GetUIDw2())%10000);yaziOrta(120,y,s,F1,SOLUK);snprintf(s,48,T("\336ifre: %s"),duzen::ek.sifre);yaziOrta(120,y+16,s,F2,mint);}
 if(sonHata[0])yaziOrta(120,274,sonHata,F1,KIRMIZI,230);else if(son[0]){simge(10,270,K_TIK,mint);yazi(34,274,son,F1,BEYAZ,196);}
 simge(12,296,K_SOL,mint);yaziOrta(120,298,sayfaQr?"A\360 kodunu g\366ster":"Sayfa kodunu g\366ster",F1,SOLUK);simge(208,296,K_SAG,mint);
}
void ac(){
 if(!duzen::ek.sifre[0]){uint32_t v=micros()*2654435761u^HAL_GetUIDw0()*40503u^millis();snprintf(duzen::ek.sifre,10,"%08lu",(unsigned long)(v%100000000u));duzen::ekKirli=true;}
 aliyor=veriyor=false;son[0]=sonHata[0]=0;sayfaQr=false;alinan=0;eskiTel=255;mz::dur();kab::oku();sonNo=kab::d.istekNo;qrYap();yenile();
}
void degis(){if(aliyor||veriyor)return;sayfaQr=!sayfaQr;qrYap();yenile();}
void dokun(Point p){if(p.y>40)degis();}void joy(int dx,int dy){degis();}void bas(){degis();}
void sonuc(int kod,const char*s){for(int i=0;i<5;i++)if(wiki::helper.ask(cw::DosyaSonuc,kod,(const uint8_t*)s,strlen(s)))return;}
void bitti(const char*h){aliyor=veriyor=false;if(h){strncpy(sonHata,h,39);}yenile();}
void yeniIstek(){
 auto&d=kab::d;sonNo=d.istekNo;sonHata[0]=0;d.ad[61]=0;d.klasor[9]=0;strcpy(isim,d.ad);pos=0;boy=d.boy;sonIlerleme=millis();nav::layerCache=-1;
 if(d.istek==1){
  if(!yaz::basla(boy,tamp,TB)){const char*h=yaz::hata?yaz::hata:"Kart hatas\375";sonuc(1,h);bitti(h);return;}
  if(!wiki::helper.ask(cw::DosyaAc,boy)){yaz::vazgec();bitti("Aktar\375m hatas\375");return;}
  aliyor=true;yenile();
 }else if(d.istek==2){
  depo::Oge o;uint32_t y=0;int n=0;bool iyi=depo::hazir();
  if(iyi&&yaz::adBul(wiki::book.topDir(),d.klasor,o)&&o.folder){static depo::Oge g[8];for(int a=0;a<600&&iyi;a+=8){int k=wiki::book.entries(o,a,g);if(k<0){iyi=false;break;}for(int i=0;i<k;i++)if(!g[i].folder&&g[i].name[0]!='.'){char s[90];int L=snprintf(s,90,"%lu\t%s\n",(unsigned long)g[i].size,g[i].name);if(!wiki::helper.ask(cw::DosyaVer,y,(const uint8_t*)s,L)){iyi=false;break;}y+=L;n++;}if(k<8)break;}}
  sonuc(!iyi,iyi?"":"SD kart okunamad\375");
 }else if(d.istek==3){
  depo::Oge k,o;if(!depo::hazir()||!yaz::adBul(wiki::book.topDir(),d.klasor,k)||!yaz::adBul(k,d.ad,o)||!vd.ac(o.cluster,uint32_t(o.size),o.flat)){sonuc(1,"Dosya bulunamad\375");return;}
  boy=vd.boy;if(!wiki::helper.ask(cw::DosyaAc,boy)){sonuc(1,"Aktar\375m hatas\375");return;}veriyor=true;yenile();
 }
}
void aktar(){
 auto&h=wiki::helper;uint32_t t0=millis(),istek=UINT32_MAX;lastInput=t0;
 while(millis()-t0<180&&pos<boy){
  if(aliyor){
   uint32_t r=istek==pos?pos+cw::span:pos;bool iyi=h.yolla(cw::DosyaAl,r);istek=r;
   if(iyi&&h.frame.cmd==cw::DosyaAl&&!h.frame.status&&h.frame.offset==pos&&h.frame.len){
    uint32_t n=min(uint32_t(h.frame.len),boy-pos);if(!yaz::ekle(h.frame.payload,n)){sonuc(1,yaz::hata);bitti(yaz::hata);return;}pos+=n;sonIlerleme=millis();
   }
  }else{
   static uint8_t*b=tamp;uint32_t blok=pos/(cw::span*8);static uint32_t eski=UINT32_MAX,eskiNo=0;uint32_t bas=blok*cw::span*8;
   if(eski!=blok||eskiNo!=sonNo){if(!vd.oku(bas,b,min(uint32_t(cw::span*8),boy-bas))){sonuc(1,"SD okuma hatas\375");bitti("SD okuma hatas\375");return;}eski=blok;eskiNo=sonNo;}
   uint32_t n=min(uint32_t(cw::span),boy-pos);if(h.ask(cw::DosyaVer,pos,b+pos-bas,n)){pos+=n;sonIlerleme=millis();}else delay(3);
  }
 }
 if(pos>=boy){
  if(aliyor){h.ask(cw::Idle);if(yaz::bitir(kab::d.klasor,isim)){sonuc(0,yaz::sonAd);strcpy(son,yaz::sonAd);alinan++;bitti(nullptr);}else{sonuc(1,yaz::hata?yaz::hata:"Karta yaz\375lamad\375");bitti(yaz::hata);}}
  else{strcpy(son,isim);bitti(nullptr);}
  return;
 }
 if(millis()-sonIlerleme>1500){if(kab::oku()&&(kab::d.istekNo!=sonNo||!kab::d.istek||millis()-sonIlerleme>14000)){if(aliyor)yaz::vazgec();bitti("Telefon ba\360lant\375s\375 koptu");return;}}
 if(millis()-ciz>400){ciz=millis();yenile(16,170,208,44);}
}
void tik(){
 if(aliyor||veriyor){aktar();return;}
 if(!kab::gecerli)return;auto&d=kab::d;if(d.telefon)lastInput=millis();
 if(d.istek&&d.istekNo!=sonNo){yeniIstek();return;}
 uint8_t t=(d.acik&cw::AgDosya)?1+(d.telefon>0)+(d.yedek2[0]?4:0):0;if(t!=eskiTel){eskiTel=t;sayfaQr=t>=2;qrYap();yenile();}
}
void kapat(){if(aliyor)yaz::vazgec();if(aliyor||veriyor)sonuc(1,"\335lter'de ekran kapat\375ld\375");aliyor=veriyor=false;}
}
