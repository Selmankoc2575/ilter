// Ses hatti, muzik calar, video oynatici, galeri
namespace ses {
constexpr uint32_t TAMPON=cw::sesTampon;
uint32_t bosBilinen=TAMPON,anBilinen=0,oncekiAn=0,yolda=0,toplam=0;
bool acik=false;
uint8_t paket[cw::span];                                // muzik ve video ortak kullanir
bool ac(){
 auto&h=wiki::helper;toplam=yolda=0;acik=h.baglan();
 if(acik){h.ask(cw::Silence);delay(14);h.ask(cw::SesDuzey,duzen::v.sesDuzey);}
 bosBilinen=TAMPON;anBilinen=oncekiAn=millis();return acik;
}
uint32_t bos(){uint32_t b=bosBilinen+(millis()-anBilinen)*48;if(b>TAMPON)b=TAMPON;return b>yolda?b-yolda:0;}
uint32_t bekleyen(){return TAMPON-bos();}
uint32_t calinan(){uint32_t b=bekleyen();return toplam>b?toplam-b:0;}
bool yolla(const uint8_t*p,unsigned n){
 auto&h=wiki::helper;uint32_t t=millis();
 h.koptu=false;bool iyi=h.yolla(cw::Audio,0,p,n,400);
 if(h.koptu){acik=false;return false;}
 if(iyi&&h.frame.cmd==cw::Audio){bosBilinen=h.frame.offset;anBilinen=oncekiAn;yolda=n;}else yolda+=n;
 if(yolda>TAMPON)yolda=TAMPON;
 oncekiAn=t;toplam+=n;return true;
}
void sus(){if(wiki::helper.var){wiki::helper.ask(cw::Silence);delay(12);}toplam=yolda=0;bosBilinen=TAMPON;anBilinen=oncekiAn=millis();}
void duzey(int d){duzen::v.sesDuzey=constrain(d,0,100);duzen::kirli=true;if(wiki::helper.var)wiki::helper.ask(cw::SesDuzey,duzen::v.sesDuzey);}
void ton(const cw::Nota*n,int adet,bool dongu=false){if(wiki::helper.var||wiki::helper.baglan())wiki::helper.ask(cw::Ton,dongu,(const uint8_t*)n,adet*sizeof(cw::Nota));}
void tonSus(){if(wiki::helper.var)wiki::helper.ask(cw::Ton,0,nullptr,0);}
void tik(){static const cw::Nota t[]={{1800,12,25,0}};if(duzen::v.tusSes&&!muzikCaliyor()&&wiki::helper.var)ton(t,1);}
}
void sureFmt(char*o,uint32_t sn){if(sn>=3600)snprintf(o,12,"%lu:%02lu:%02lu",(unsigned long)(sn/3600),(unsigned long)(sn/60%60),(unsigned long)(sn%60));else snprintf(o,12,"%lu:%02lu",(unsigned long)(sn/60),(unsigned long)(sn%60));}
#include "Mp3Bilgi.h"
namespace mz {
constexpr int SARKI=64;
depo::Kayit liste[SARKI];int sayi=0,no=-1;
depo::Dosya d;
bool caliyor=false,karisik=false;uint8_t tekrar=1;
uint32_t veriYer=0,veriBoy=0,okunan=0,hz=24000;int kanal=1;
uint8_t giris[2048];int gN=0,gI=0;
uint32_t faz=0,adimF=65536;int32_t f0=0,f1=0,f2=0,c0=0,c1=0;
uint32_t basYer=0;const char*hata=nullptr;
bool mp=false;mp3b::Bilgi mb;uint32_t mpBas=0,mpGiden=0,mpYolda=0,mpKayit=0,mpSoru=0;bool mpSon=false;   // MP3: dosya ESP32'ye ham gider
bool secili(){return no>=0&&no<sayi;}
void adYaz(char*o,int n){if(secili())depo::uzantisiz(o,liste[no].ad,n);else strncpy(o,"\336ark\375 se\347ilmedi",n);}
uint32_t sure(){return mp?(veriBoy?mb.ms/1000:0):veriBoy?uint32_t(veriBoy/(uint32_t(kanal)*2)/hz):0;}
uint32_t yer(){                                       // calan saniye
 if(!veriBoy)return 0;if(mp)return min((mpBas+(caliyor?wiki::helper.mp3Durum.calinan/24:0))/1000,sure());uint32_t s=basYer/(uint32_t(kanal)*2)/hz+ses::calinan()/48000;return min(s,sure());
}
void sureYaz(char*o){if(!veriBoy){strcpy(o,hata?hata:"");return;}char a[12],b[12];sureFmt(a,yer());sureFmt(b,sure());snprintf(o,30,"%s / %s",a,b);}
bool dosyaAc(int i){
 hata=nullptr;veriBoy=0;auto&k=liste[i];uint8_t h[512];
 if(!depo::hazir()||!depo::ac(k,d)||k.boy<1024||!d.oku(0,h,512)){hata="Dosya okunamad\375";return false;}
 kanal=1;hz=24000;veriYer=0;veriBoy=k.boy;mp=false;
 if(depo::uzanti(k.ad,"MP3")){
  veriBoy=0;mpBas=0;if(!mp3b::oku([](uint32_t y,uint8_t*o,uint32_t n){return d.oku(y,o,n);},k.boy,giris,mb)){hata=!memcmp(h+4,"ftyp",4)?"MP3 de\360il, M4A dosyas\375":"MP3 a\347\375lamad\375";return false;}
  mp=true;veriYer=mb.yer;veriBoy=mb.boy;return true;
 }
 if(!memcmp(h,"ILS1",4)){veriYer=512;veriBoy=k.boy-512;}
 else if(!memcmp(h,"RIFF",4)&&!memcmp(h+8,"WAVE",4)){
  uint32_t p=12;bool bicim=false;veriBoy=0;
  for(int t=0;t<20&&p+8<=k.boy;t++){
   uint8_t b[24];if(!d.oku(p,b,min(uint32_t(24),k.boy-p)))break;uint32_t n=le32(b+4);
   if(!memcmp(b,"fmt ",4)){int tur=le16(b+8);kanal=le16(b+10);hz=le32(b+12);
    if((tur!=1&&tur!=0xFFFE)||le16(b+22)!=16||kanal<1||kanal>2||hz<8000||hz>48000){hata="WAV: 16 bit PCM olmal\375";return false;}bicim=true;}
   else if(!memcmp(b,"data",4)){if(!bicim)break;veriYer=p+8;veriBoy=min(n,k.boy-veriYer);break;}
   p+=8+n+(n&1);if(n>k.boy)break;
  }
  if(!veriBoy){hata="WAV ba\376l\375\360\375 bozuk";return false;}
 }
 veriBoy-=veriBoy%(uint32_t(kanal)*2);return veriBoy>0;
}
void konumla(uint32_t bayt){if(mp){if(!bayt)mpBas=0;okunan=basYer=bayt;return;}okunan=basYer=bayt-bayt%(uint32_t(kanal)*2);gN=gI=0;faz=0;f0=f1=f2=c0=c1=0;adimF=uint32_t((uint64_t(hz)<<16)/24000);}
int32_t kare(){                                       // sonraki kaynak ornegi (mono)
 if(gI>=gN){
  uint32_t n=min(uint32_t(sizeof giris),veriBoy-okunan);if(!n)return 0;
  uint32_t y=veriYer+okunan,hiza=y%512;if(n>sizeof(giris)-hiza)n=sizeof(giris)-hiza;     // sonraki okumalar sektore hizali
  n-=n%(uint32_t(kanal)*2);if(!d.oku(y,giris,n)){okunan=veriBoy;return 0;}
  okunan+=n;gN=n;gI=0;
 }
 int32_t s=int16_t(le16(giris+gI));gI+=2;if(kanal==2){s=(s+int16_t(le16(giris+gI)))/2;gI+=2;}
 return s;
}
bool bitti(){return okunan>=veriBoy&&gI>=gN;}
int uret(uint8_t*o,int n){                            // n ornek, 24 kHz
 int k=0;
 for(;k<n&&!bitti();k++){
  int32_t s;
  if(hz==24000)s=kare();
  else{
   faz+=adimF;
   while(faz>=65536){faz-=65536;f2=f1;f1=f0;f0=kare();c0=c1;c1=adimF>65536?(f0+2*f1+f2)/4:f0;}
   s=c0+int32_t((int64_t(c1-c0)*faz)>>16);
  }
  s=constrain(s,-32768,32767);o[2*k]=s;o[2*k+1]=s>>8;
 }
 return k;
}
void dur(){if(caliyor&&mp){uint32_t t=mpBas+wiki::helper.mp3Durum.calinan/24;caliyor=false;ses::sus();mpBas=min(t,mb.ms);if(veriBoy)konumla(max(uint32_t(1),min(mp3b::bayt(mb,mpBas),veriBoy-1)));}else if(caliyor){uint32_t y=basYer+uint32_t(uint64_t(ses::calinan())*hz*kanal/24000);caliyor=false;ses::sus();if(veriBoy)konumla(min(y,veriBoy-1));}}
void tik();
void atla(int);void cal(int);
bool mpBasla(){                                         // ESP32'de yeni MP3 oturumu ac, hazir olmasini bekle
 auto&h=wiki::helper;h.mp3Durum={};h.mp3Yeni=false;mpGiden=mpYolda=0;mpSon=false;mpKayit=okunan;if(!h.ask(cw::Mp3Basla))return false;
 for(uint32_t t=millis();millis()-t<700;delay(5))if(h.ask(cw::Mp3Ver)&&h.mp3Durum.hal==1){mpSoru=millis();return true;}
 return false;
}
void mpTik(){
 auto&h=wiki::helper;
 // Cevap bir aktarim geriden gelir. Ret varsa hatti bosaltip ESP32'nin bekledigi bayttan surdur.
 if(h.mp3Yeni){h.mp3Yeni=false;if(h.mp3Hal){h.ask(cw::Mp3Ver);h.mp3Yeni=false;mpGiden=h.mp3Durum.alinan;mpYolda=0;}else mpYolda=mpGiden>h.mp3Durum.alinan?mpGiden-h.mp3Durum.alinan:0;mpSoru=millis();}
 if(!h.mp3Durum.hal){caliyor=false;return;}            // ESP32 yeniden baslamis ya da sesi baska is almis
 if(h.mp3Durum.hal==2&&mpSon){
  if(!h.mp3Durum.kare){caliyor=false;hata="MP3 \347\366z\374lemedi";ses::sus();return;}
  if(tekrar==2){cal(no);return;}
  if(tekrar==0&&!karisik&&no+1>=sayi){caliyor=false;ses::sus();konumla(0);return;}
  atla(1);return;
 }
 for(int i=0;i<4;i++){
  uint32_t yer=mpKayit+mpGiden;
  if(yer>=veriBoy){if(!mpSon){if(h.ask(cw::Mp3Ver)){mpGiden=h.mp3Durum.alinan;mpYolda=0;if(mpKayit+mpGiden>=veriBoy)mpSon=h.ask(cw::Mp3Son,mpGiden);}h.mp3Yeni=false;}break;}
  if(h.mp3Bos<mpYolda+cw::span)break;
  uint32_t n=min(uint32_t(cw::span),veriBoy-yer),k=(veriYer+yer)%512;if(k&&n>cw::span-k)n=cw::span-k;   // okumalar sektore hizalansin
  if(!d.oku(veriYer+yer,ses::paket,n)){caliyor=false;hata="SD okuma hatas\375";ses::sus();return;}
  h.koptu=false;h.yolla(cw::Mp3Ver,mpGiden,ses::paket,n,400);
  if(h.koptu){caliyor=false;hata="Ses ba\360lant\375s\375 koptu";return;}
  mpGiden+=n;mpYolda+=n;okunan=mpKayit+mpGiden;
  if(h.mp3Yeni&&!h.mp3Hal){h.mp3Yeni=false;mpYolda=mpGiden>h.mp3Durum.alinan?mpGiden-h.mp3Durum.alinan:0;}else if(h.mp3Yeni)break;
 }
 if(millis()-mpSoru>150){mpSoru=millis();h.koptu=false;h.yolla(cw::Mp3Ver,0,nullptr,0,400);if(h.koptu){caliyor=false;hata="Ses ba\360lant\375s\375 koptu";}}
}
void basla(){
 if(!secili()||!veriBoy)return;
 if(!ses::ac()){hata="ESP32 cevap vermiyor";caliyor=false;return;}
 hata=nullptr;konumla(okunan>=veriBoy&&!mp?0:basYer>=veriBoy?0:basYer);if(mp&&!mpBasla()){hata="ESP32 cevap vermiyor";caliyor=false;return;}caliyor=true;for(int i=0;i<4&&caliyor&&!bitti();i++)tik();
}
void cal(int i){caliyor=false;no=i;if(dosyaAc(i)){konumla(0);basla();}}
void degistir(){if(caliyor)dur();else if(secili()){if(!veriBoy)cal(no);else basla();}}
void atla(int y){
 if(!sayi)return;
 if(y<0&&caliyor&&yer()>4){cal(no);return;}
 int i=karisik&&sayi>1?(no+1+int(micros()%uint32_t(sayi-1)))%sayi:wrap(no+y,sayi);cal(i);
}
void sar(uint32_t sn){if(!veriBoy)return;bool c=caliyor;if(c)ses::sus();caliyor=false;if(mp){mpBas=min(sn*1000,mb.ms);konumla(min(mp3b::bayt(mb,mpBas),veriBoy-1));if(c)basla();return;}uint64_t b=uint64_t(sn)*hz*kanal*2;konumla(b>=veriBoy?veriBoy-1:uint32_t(b));if(c)basla();}
void tik(){
 if(!caliyor)return;if(mp){mpTik();return;}
 uint8_t*p=ses::paket;
 for(int i=0;i<3&&ses::bos()>=cw::span+960;i++){
  int n=uret(p,cw::span/2);
  if(!n){
   if(ses::bekleyen()>4000)return;
   if(tekrar==2){cal(no);return;}
   if(tekrar==0&&!karisik&&no+1>=sayi){caliyor=false;konumla(0);return;}
   atla(1);return;
  }
  if(!ses::yolla(p,n*2)){caliyor=false;hata="Ses ba\360lant\375s\375 koptu";return;}
 }
}
bool tara(){
 if(!depo::tara(depo::Sarki)){return false;}
 char eski[46]="";if(secili())strcpy(eski,liste[no].ad);
 sayi=min(depo::sayi,SARKI);memcpy(liste,depo::liste,sayi*sizeof(depo::Kayit));
 no=-1;for(int i=0;i<sayi;i++)if(eski[0]&&!strcmp(eski,liste[i].ad))no=i;
 if(no<0){caliyor=false;veriBoy=0;}
 return true;
}
// ---- Sayfa
uint32_t cizim=0;
void satir(int i,lis::Satir&s){
 depo::uzantisiz(s.ust,liste[i].ad,46);depo::boyYaz(s.alt,liste[i].boy);s.simge=i==no&&caliyor?K_SES:K_NOTA;s.renk=i==no?mint:uyg[U_MUZIK].b;
}
void boya(){
 baslik("M\374zik",K_HOP);lis::boya();
 kutu(0,222,240,110,18,KART);char s[48];
 adYaz(s,48);yazi(14,229,s,F2,BEYAZ,150);sureYaz(s);if(hata)yazi(14,248,hata,F1,KIRMIZI,212);else{yaziSag(228,231,s,F1,SOLUK,80);surgu(14,254,212,yer(),max(uint32_t(1),sure()),mint);}
 simge(12,284,K_KARISIK,karisik?mint:SOLUK);simge(58,284,K_GERI,BEYAZ);
 daire(120,294,20,mint);simge(110,284,caliyor?K_DUR:K_OYNAT,SIYAH);
 simge(162,284,K_ILERI,BEYAZ);simge(208,284,K_TEKRAR,tekrar?mint:SOLUK);if(tekrar==2)yazi(227,292,"1",F1,mint);
}
void ac(){tara();lis::kur(sayi,satir,depo::listeHata?"SD kart okunamad\375":"\336ark\375 yok",depo::listeHata?"Kart\375 kontrol et":"MUZIK klas\366r\374ne MP3 koy");lis::gor=4;if(no>=0){lis::sec=no;lis::bas=no-1;}lis::sinirla();yenile();}
void panel(){yenile(0,222,240,98);}
void dokun(Point p){
 if(p.y<40){if(p.x>190)ac();return;}
 int i=lis::bul(p);if(i>=0){lis::sec=i;if(i==no&&veriBoy)degistir();else cal(i);yenile();return;}
 if(p.y>=222&&p.y<270){if(veriBoy)sar(uint64_t(constrain(int(p.x)-14,0,212))*sure()/212);panel();return;}
 if(p.y>=270){int k=p.x/48;if(k==0)karisik=!karisik;else if(k==1)atla(-1);else if(k==2)degistir();else if(k==3)atla(1);else tekrar=(tekrar+1)%3;yenile();}
}
void joy(int dx,int dy){if(dy)lis::joy(dy);if(dx){ses::duzey(duzen::v.sesDuzey+dx*5);char s[40];snprintf(s,40,T("Ses %%%d"),duzen::v.sesDuzey);bildir(s);}}
void bas(){if(!sayi){ac();return;}if(lis::sec==no&&veriBoy)degistir();else cal(lis::sec);yenile();}
void sayfaTik(){static int eski=-2;if(eski!=no){eski=no;yenile();}if(caliyor&&millis()-cizim>1000){cizim=millis();panel();}}
void surukle(int,int dy,Point){lis::kay(dy);}
}
bool muzikCaliyor(){return mz::caliyor;}
// ---- Video: .ILV dosyasi. Her kare kendi sesini tasir, boylece ses hic kaymaz.
namespace vid {
struct Baslik{int w,h,kareHz,bayrak;uint32_t kare,parca,ses,sesDolu;}b;
depo::Dosya d;int no=-1;bool oynuyor=false,sesli=false,tam=false;
uint32_t k=0,sk=0,sesBas=0,cizilen=0,atlanan=0,cizim=0,saat0=0,k0=0;char ad[48];const char*hata=nullptr;
int vx,vy;
void satir(int i,lis::Satir&s){depo::uzantisiz(s.ust,depo::liste[i].ad,46);depo::boyYaz(s.alt,depo::liste[i].boy);s.simge=K_FILM;s.renk=uyg[U_VIDEO].b;}
void lBoya(){baslik("Videolar",K_HOP);lis::boya();}
void lAc(){static int son=0;depo::tara(depo::Film);lis::kur(depo::sayi,satir,depo::listeHata?"SD kart okunamad\375":"Video yok",depo::listeHata?"Kart\375 kontrol et":"ILTER_HAZIRLA.html ile .ILV yap, VIDEO'ya koy");if(no>=0)son=no;lis::sec=son;lis::bas=son-2;lis::sinirla();yenile();}
void oynat(int i){no=i;go(Oynat);}
void lDokun(Point p){if(p.y<40&&p.x>190){lAc();return;}int i=lis::bul(p);if(i>=0){lis::sec=i;oynat(i);}}
void lJoy(int,int dy){lis::joy(dy);}
void lBas(){if(depo::sayi)oynat(lis::sec);else lAc();}
void lSur(int,int dy,Point){lis::kay(dy);}
uint32_t saniye(uint32_t kare){return uint64_t(kare)*100/b.kareHz;}
void boya(){                                           // yalniz denetim bolgeleri
 dolgu(0,0,240,320,SIYAH);
 if(!tam||!oynuyor){
  if(!tam||hata){simge(8,10,K_SOL,mint);yazi(32,10,ad,F2,BEYAZ,200);}
  if(hata){yaziOrta(120,130,hata,F2,KIRMIZI,230);return;}
  char s[12];int y=tam?246:256;
  sureFmt(s,saniye(k));yazi(12,y,s,F1,SOLUK);sureFmt(s,saniye(b.kare));yaziSag(228,y,s,F1,SOLUK);
  surgu(12,y+18,216,k,max(uint32_t(1),b.kare),mint);
  y+=32;simge(14,y+6,K_SESSIZ,BEYAZ);yaziOrta(74,y+7,"-10",F2,BEYAZ);daire(120,y+15,16,mint);simge(110,y+5,oynuyor?K_DUR:K_OYNAT,SIYAH);yaziOrta(166,y+7,"+10",F2,BEYAZ);simge(206,y+6,K_SES,BEYAZ);
 }
}
int denetY(){return tam?240:252;}
void denet(){if(!tam||!oynuyor)yenile(0,denetY(),240,320-denetY());}
bool kareCiz(uint32_t n){
 constexpr uint32_t PAY=512,BLOK=sizeof(workArea)-PAY;
 uint8_t*blok=workArea+PAY;uint32_t yer=512+n*b.parca+b.sesDolu,kalan=(512+uint32_t(b.w)*b.h+511)/512*512;
 static uint16_t pal[256];uint32_t artik=0;int y=0;bool ilk=true;
 while(y<b.h){
  uint32_t oku=min(kalan,BLOK);if(!oku||!d.oku(yer,blok,oku,false))return false;
  yer+=oku;kalan-=oku;uint8_t*p=blok-artik;uint32_t var=artik+oku;
  if(ilk){memcpy(pal,blok,512);p+=512;var-=512;ilk=false;}
  int satir=min(uint32_t(b.h-y),var/b.w);
  beginPixels(vx,vy+y,b.w,satir);
  uint16_t*yarim[2]={ui::tampon,ui::tampon+120*ui::BANT};int t=0,sig=120*ui::BANT/b.w;
  for(int s=0;s<satir;){
   int m=min(sig,satir-s);uint16_t*o=yarim[t];const uint8_t*q=p+uint32_t(s)*b.w;
   for(int i=m*b.w;i>=4;i-=4,q+=4,o+=4){o[0]=pal[q[0]];o[1]=pal[q[1]];o[2]=pal[q[2]];o[3]=pal[q[3]];}
   for(int i=(m*b.w)&3;i;i--)*o++=pal[*q++];
   hiz::bekle();hiz::basla((const uint8_t*)yarim[t],uint32_t(m)*b.w*2);t^=1;s+=m;
  }
  hiz::bekle();endPixels();
  y+=satir;artik=var-uint32_t(satir)*b.w;memmove(blok-artik,p+uint32_t(satir)*b.w,artik);
 }
 cizilen++;return true;
}
void saatKur(){saat0=millis();k0=k;sk=k;sesBas=k;if(sesli)ses::sus();}
uint32_t simdiki(){return sesli?sesBas+ses::calinan()/b.ses:k0+uint32_t(uint64_t(millis()-saat0)*b.kareHz/100000);}
void baslat(){
 if(hata)return;if(k>=b.kare)k=0;
 sesli=b.ses&&ses::ac();oynuyor=true;saatKur();
 if(tam){fillRect(0,0,240,320,0);}denet();
}
void durdur(){if(!oynuyor)return;oynuyor=false;if(sesli)ses::sus();denet();}
void ac(){
 mz::dur();hata=nullptr;oynuyor=false;k=0;cizilen=atlanan=0;tam=false;nav::layerCache=-1;
 uint8_t h[512];auto&f=depo::liste[no];depo::uzantisiz(ad,f.ad,48);
 if(!depo::hazir()||!depo::ac(f,d)||f.boy<2048||!d.oku(0,h,512))hata="Dosya okunamad\375";
 else if(memcmp(h,"ILV1",4))hata="Bu dosya .ILV bi\347iminde de\360il";
 else{
  b.w=le16(h+4);b.h=le16(h+6);b.kareHz=le16(h+8);b.bayrak=le16(h+10);b.kare=le32(h+12);b.parca=le32(h+16);b.ses=le16(h+20);
  b.sesDolu=(b.ses+511)/512*512;uint32_t gerek=b.sesDolu+(512+uint32_t(b.w)*b.h+511)/512*512;
  if(b.w<16||b.w>240||b.h<16||b.h>320||b.kareHz<100||b.kareHz>3000||b.ses>9600||(b.ses&1)||b.parca!=gerek||!b.kare||f.boy<512+b.parca)hata="Video ba\376l\375\360\375 bozuk";
  else{b.kare=min(b.kare,(f.boy-512)/b.parca);tam=b.h>206;vx=(240-b.w)/2;vy=tam?(320-b.h)/2:42+(206-b.h)/2;}
 }
 yenile();if(!hata){kareCiz(0);baslat();}
}
void sar(int sn){
 int64_t y=int64_t(k)+int64_t(sn)*b.kareHz/100;k=y<0?0:y>=b.kare?b.kare-1:uint32_t(y);
 if(oynuyor)saatKur();else kareCiz(k);denet();
}
void tik(){
 if(!oynuyor)return;lastInput=millis();
 if(sesli){                                            // sesi goruntunun onunde tut
  uint8_t*p=ses::paket;
  for(int t=0;t<2&&sk<b.kare&&ses::bos()>=b.ses+cw::span;t++,sk++)
   for(uint32_t i=0;i<b.ses;i+=cw::span){
    unsigned n=min(uint32_t(cw::span),b.ses-i);
    if(!d.oku(512+sk*b.parca+i,p,n)){hata="SD okuma hatas\375";durdur();yenile();return;}
    if(!ses::yolla(p,n)){sesli=false;saat0=millis();k0=k;break;}
   }
 }
 uint32_t h=simdiki();
 if(k>=b.kare){if(!sesli||ses::bekleyen()<3000){oynuyor=false;k=b.kare;if(sesli)ses::sus();if(tam)yenile(0,denetY(),240,320-denetY());else denet();}return;}
 if(k<=h){
  if(h>k+1){uint32_t y=min(h,b.kare-1);atlanan+=y-k;k=y;}
  if(!kareCiz(k)){hata="SD okuma hatas\375";durdur();yenile();return;}
  k++;
 }
 if(!tam&&millis()-cizim>1000){cizim=millis();yenile(0,252,240,36);}
}
void degistir(){if(hata)return;if(oynuyor)durdur();else baslat();}
void sesAyar(int d){ses::duzey(duzen::v.sesDuzey+d);char s[40];snprintf(s,40,T("Ses %%%d"),duzen::v.sesDuzey);if(!tam)bildir(s);}
void dokun(Point p){
 if(hata){go(Videolar);return;}
 if(tam&&oynuyor){durdur();return;}
 if(p.y<40&&p.x<90){go(Videolar);return;}
 int y=tam?246:256;
 if(p.y>=y&&p.y<y+30){int64_t t=int64_t(constrain(int(p.x)-12,0,216))*b.kare/216;k=min(uint32_t(t),b.kare-1);if(oynuyor)saatKur();else kareCiz(k);denet();}
 else if(p.y>=y+30){int i=p.x/48;if(i==0)sesAyar(-10);else if(i==1)sar(-10);else if(i==2)degistir();else if(i==3)sar(10);else sesAyar(10);}
 else degistir();
}
void joy(int dx,int dy){if(hata)return;if(dx)sar(dx*10);if(dy)sesAyar(-dy*5);}
void bas(){if(hata)go(Videolar);else degistir();}
bool geri(){go(Videolar);return true;}
void kapat(){if(oynuyor&&sesli)ses::sus();oynuyor=false;}
}
// ---- Galeri: JPG'yi ESP32 cozer
namespace gal {
int no=0;uint8_t secenek=0;bool slayt=false,ust=false,iyi=false;uint32_t an=0;const char*hata=nullptr;
void satir(int i,lis::Satir&s){depo::uzantisiz(s.ust,depo::liste[i].ad,46);depo::boyYaz(s.alt,depo::liste[i].boy);s.simge=K_RESIM;s.renk=uyg[U_GALERI].b;}
void lBoya(){baslik("Galeri",K_HOP);lis::boya();}
void lAc(){depo::tara(depo::Foto);lis::kur(depo::sayi,satir,depo::listeHata?"SD kart okunamad\375":"Foto\360raf yok",depo::listeHata?"Kart\375 kontrol et":"FOTO klas\366r\374ne JPG koy");lis::sec=no;lis::bas=no-2;lis::sinirla();yenile();}
void lDokun(Point p){if(p.y<40&&p.x>190){lAc();return;}int i=lis::bul(p);if(i>=0){lis::sec=no=i;go(Resim);}}
void lJoy(int,int dy){lis::joy(dy);}
void lBas(){if(depo::sayi){no=lis::sec;go(Resim);}else lAc();}
void lSur(int,int dy,Point){lis::kay(dy);}
const char* akit(const depo::Kayit&f,depo::Dosya&d){      // bellege sigmayan JPG: ESP32 gelirken cozer
 auto&h=wiki::helper;if(!h.ask(cw::FotoAk,f.boy,nullptr,0,5000))return "ESP32 foto\360raf\375 alamad\375";
 constexpr uint32_t BLOK=cw::span*16;uint32_t p=0,bl=UINT32_MAX,bos=cw::span*4,yolda=0,son=millis(),ciz=0;int ret=0;
 while(true){
  bool sor=p>=f.boy||bos<yolda+cw::span;cw::MedyaDurum m;
  if(sor){
   if(p<f.boy||bl!=UINT32_MAX)delay(4);
   if(!h.ask(cw::FotoVer)||h.frame.len<sizeof m){if(++ret>8)return "Aktar\375m hatas\375";continue;}
   memcpy(&m,h.frame.payload,sizeof m);bos=h.frame.offset;if(m.alinan!=p)p=m.alinan;yolda=0;
  }else{
   uint32_t b=p/BLOK*BLOK,n=min(uint32_t(cw::span),f.boy-p);if(b!=bl){if(!d.oku(b,workArea,min(BLOK,f.boy-b)))return "SD okuma hatas\375";bl=b;}
   bool iyi=h.yolla(cw::FotoVer,p,workArea+(p-b),n);if(h.koptu)return "Aktar\375m hatas\375";
   bool cevap=iyi&&h.frame.cmd==cw::FotoVer&&h.frame.len>=sizeof m;p+=n;yolda+=n;son=millis();
   if(!cevap){if(!iyi)bos=0;mz::tik();continue;}
   memcpy(&m,h.frame.payload,sizeof m);if(h.frame.status){bos=0;}else{bos=h.frame.offset;yolda=p-m.alinan;}
  }
  if(m.hal==2)return nullptr;
  if(m.hal!=1)return "JPG a\347\375lamad\375";
  if(!kontakAcik())return "Kapat\375ld\375";
  if(millis()-son>15000)return "Foto\360raf \347\366z\374lemedi";
  if(millis()-ciz>300){ciz=millis();static int yz;yz=int(uint64_t(p)*100/f.boy);ui::ciz(80,146,80,28,[]{dolgu(0,0,240,320,SIYAH);kutu(80,146,80,28,14,KART);char s[40];snprintf(s,40,T("A\347\375l\375yor %%%d"),yz);yaziOrta(120,152,s,F1,BEYAZ);});}
  mz::tik();
 }
}
const char* yukle(const depo::Kayit&f){
 auto&h=wiki::helper;depo::Dosya d;
 if(!h.baglan())return "ESP32 cevap vermiyor";
 if(!depo::hazir()||!depo::ac(f,d))return "Dosya okunamad\375";
 if(f.boy>cw::fotoSinir)return akit(f,d);
 if(!h.ask(cw::Start,f.boy))return "ESP32: PSRAM kapal\375";
 constexpr uint32_t BLOK=cw::span*16;                   // 30 KB, 60 sektor
 for(uint32_t i=0;i<f.boy;i+=BLOK){
  uint32_t n=min(BLOK,f.boy-i);if(!d.oku(i,workArea,n))return "SD okuma hatas\375";
  for(uint32_t j=0;j<n;j+=cw::span){
   if(!h.yolla(cw::Append,i+j,workArea+j,min(uint32_t(cw::span),n-j))||h.frame.status)return "Aktar\375m hatas\375";
   mz::tik();
  }
 }
 if(!h.yolla(cw::Idle)||h.frame.status)return "Aktar\375m hatas\375";
 return nullptr;
}
bool goster(uint8_t op){                                // ESP32'deki 240x320 resmi ekrana
 auto&h=wiki::helper;
 for(int i=0;i<=80;i++){
  bool ok=i<80?h.yolla(op,uint32_t(i)*cw::span):h.yolla(cw::Idle);if(!i)continue;
  if(!ok||h.frame.status||h.frame.offset!=uint32_t(i-1)*cw::span)return false;
  beginPixels(0,(i-1)*4,240,4);hiz::gonder(h.frame.payload,cw::span);endPixels();
 }
 return true;
}
void boya(){                                            // alt denetim seridi ve hata
 dolgu(0,0,240,320,SIYAH);
 if(hata){simge(8,10,K_SOL,mint);yaziOrta(120,140,hata,F2,KIRMIZI,230);return;}
 kutu(0,262,240,70,16,KART);char s[64];depo::uzantisiz(s,depo::liste[no].ad,46);yazi(12,267,s,F1,BEYAZ,170);
 char t[16];snprintf(t,16,"%d/%d",no+1,depo::sayi);yaziSag(228,267,t,F1,SOLUK);
 const int k[]={K_SOL,K_HOP,K_TASI,K_DUVAR,K_YILDIZ};for(int i=0;i<5;i++)simge(14+i*48,291,k[i],i==2&&(secenek&2)?mint:BEYAZ);
}
void coz(){
 iyi=wiki::helper.ask(cw::Sigdir,secenek,nullptr,0,9000);
 if(!iyi){hata="JPG a\347\375lamad\375";yenile();return;}
 if(!goster(cw::Pixels)){hata="Resim aktar\375lamad\375";yenile();return;}
 if(ust)yenile(0,262,240,58);
}
void yukleGoster(){
 hata=nullptr;ui::ciz(80,146,80,28,[]{dolgu(0,0,240,320,SIYAH);kutu(80,146,80,28,14,KART);yaziOrta(120,152,"A\347\375l\375yor",F1,BEYAZ);});
 hata=yukle(depo::liste[no]);if(hata){yenile();return;}
 coz();an=millis();
}
void ac(){secenek&=2;ust=false;slayt=false;fillRect(0,0,240,320,0);yukleGoster();}
void git(int y){if(!depo::sayi)return;no=wrap(no+y,depo::sayi);secenek&=2;yukleGoster();}
void dokun(Point p){
 if(hata){go(Galeri);return;}
 if(ust&&p.y>=280){
  int i=p.x/48;
  if(i==0)go(Galeri);else if(i==1){secenek^=1;coz();}else if(i==2){secenek^=2;coz();}
  else if(i==3){if(wiki::helper.ask(cw::DuvarYaz)){duzen::v.duvar=DUVAR_SAYI;duvarHata=0;duzen::kirli=true;bildir("Duvar k\342\360\375d\375 yap\375ld\375");}else bildir("Kaydedilemedi");}
  else kisayolEkle(depo::liste[no]);
  return;
 }
 if(p.x<60)git(-1);else if(p.x>180)git(1);else{ust=!ust;if(ust)yenile(0,262,240,58);else goster(cw::Pixels);}
}
void joy(int dx,int dy){if(hata)return;if(dx)git(dx);if(dy<0){secenek^=1;coz();}if(dy>0){secenek^=2;coz();}}
void bas(){if(hata){go(Galeri);return;}slayt=!slayt;an=millis();bildir(slayt?"Slayt g\366sterisi":"Slayt durdu");}
void tik(){if(slayt&&!hata){lastInput=millis();if(millis()-an>6000)git(1);}}
bool geri(){go(Galeri);return true;}
void surukle(int dx,int,Point){if(abs(dx)>30)git(dx<0?1:-1);}
}
