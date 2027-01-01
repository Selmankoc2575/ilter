// Kitap okuyucu, yapilacaklar, QR, fener, SOS, ton, klavye, ayarlar, cekmece
namespace klavye {
char*hedef=nullptr;int enCok=0;const char*ad="";Page donus=Home;int sec=14,kip=1;bool turk=true;char eskiMetin[128];
const char*const harf[]={"qwertyu\375op","asdfghjkli","zxcvbnm\366\347\376","1234567890","-/:;()&@\"%",".,?!'+*=#_"};
const char*const buyuk[]={"QWERTYUIOP","ASDFGHJKL\335","ZXCVBNM\326\307\336"};
struct Tus{int x,y,w;const char*s;char c;};
// 0-29 harfler, 30 shift 31 g 32 u 33 , 34 . 35 ? 36 sil, 37 123 38 bosluk 39 tamam
Tus tus(int i){
 static char b[2];b[1]=0;Tus t;
 if(i<30){t.x=i%10*24;t.y=148+i/10*34;t.w=24;const char*r=kip==2?harf[3+i/10]:kip==1?buyuk[i/10]:harf[i/10];b[0]=r[i%10];t.s=b;t.c=b[0];return t;}
 if(i<37){static const int x[]={0,36,60,84,108,132,156},w[]={36,24,24,24,24,24,84};t.x=x[i-30];t.w=w[i-30];t.y=250;t.c=0;
  const char*q=kip==1?"\320\334,.?":"\360\374,.?";if(i>30&&i<36){b[0]=q[i-31];t.c=b[0];t.s=b;}else t.s=i==30?"":"Sil";return t;}
 t.y=284;t.c=0;if(i==37){t.x=0;t.w=52;t.s=kip==2?"ABC":"123";}else if(i==38){t.x=52;t.w=110;t.s="bo\376luk";t.c=' ';}else{t.x=162;t.w=78;t.s="Tamam";}
 return t;
}
void boya(){
 dolgu(0,0,240,320,ZEMIN);yazi(12,10,ad,F2,mint,160);simge(212,10,K_CARPI,SOLUK);
 kutu(8,36,224,104,12,KART);int n=strlen(hedef),x=18,y=44;
 for(int i=0;i<=n;i++){                                 // harf harf, tasinca alt satir
  if(i==n){dolgu(x+1,y+1,2,17,mint);break;}
  char c[2]={hedef[i],0};int w=genislik(c,F2);if(x+w>222){x=18;y+=21;}yazi(x,y,c,F2,BEYAZ);x+=w;
 }
 char s[12];snprintf(s,12,"%d/%d",n,enCok);yaziSag(224,124,s,F1,SOLUK);
 for(int i=0;i<40;i++){Tus t=tus(i);bool o=i==sec;int h=33;
  kutu(t.x+1,t.y+1,t.w-2,h-1,6,o?mint:i>=30&&i!=38?KART2:KART);
  if(i==30)simge(t.x+8,t.y+7,K_YUKARI,o?SIYAH:kip==1?mint:BEYAZ);
  else yaziOrta(t.x+t.w/2,t.y+(i>35?9:7),t.s,i>35?F1:F2,o?SIYAH:i==39?mint:BEYAZ);}
}
void ac(char*h,int n,const char*a,Page d){hedef=h;enCok=n;ad=a;donus=d;strncpy(eskiMetin,h,127);eskiMetin[127]=0;kip=h[0]?0:1;sec=14;go(Klavye);}
void acS(){yenile();}
void ustCiz(){yenile(8,36,224,104);}
void calis(int i){
 int n=strlen(hedef);Tus t=tus(i);
 if(i==39){duzen::kirli=true;go(donus);return;}
 if(i==30){kip=kip==1?0:1;yenile(0,146,240,174);return;}
 if(i==37){kip=kip==2?0:2;yenile(0,146,240,174);return;}
 if(i==36){if(n)hedef[n-1]=0;}
 else if(t.c&&n<enCok){hedef[n]=t.c;hedef[n+1]=0;if(kip==1&&t.c!=' '){kip=0;yenile(0,146,240,174);}}
 ustCiz();
}
void hucre(int i){Tus t=tus(i);yenile(t.x,t.y,t.w,34);}
void dokun(Point p){
 if(p.y<36){if(p.x>190){strcpy(hedef,eskiMetin);go(donus);}return;}
 if(p.y<148)return;
 for(int i=0;i<40;i++){Tus t=tus(i);if(p.x>=t.x&&p.x<t.x+t.w&&p.y>=t.y&&p.y<t.y+(i>36?36:34)){int e=sec;sec=i;hucre(e);hucre(i);calis(i);return;}}
}
void joy(int dx,int dy){
 int e=sec;Tus t=tus(sec);
 if(dx){if(sec<30)sec=sec/10*10+wrap(sec%10+dx,10);else if(sec<37)sec=30+wrap(sec-30+dx,7);else sec=37+wrap(sec-37+dx,3);}
 else{int cx=t.x+t.w/2,sat=sec<30?sec/10:sec<37?3:4;sat=wrap(sat+dy,5);int a=sat<3?sat*10:sat==3?30:37,b=sat<3?a+10:sat==3?37:40;for(int i=a;i<b;i++){Tus q=tus(i);if(cx>=q.x&&cx<q.x+q.w){sec=i;break;}}}
 hucre(e);hucre(sec);
}
void bas(){calis(sec);}
bool geri(){strcpy(hedef,eskiMetin);go(donus);return true;}
}
namespace yapil {
int sec=0;int dolu(){int n=0;while(n<10&&duzen::v.yap[n][0])n++;return n;}
int adet(){return min(10,dolu()+1);}
void satir(int i,lis::Satir&s){if(i>=dolu()){strcpy(s.ust,"Yeni ekle");s.simge=K_ARTI;s.renk=KART2;return;}strncpy(s.ust,duzen::v.yap[i],47);bool t=duzen::v.yapTamam[i];s.simge=t?K_TIK:-1;if(t)strcpy(s.alt,"tamam");s.renk=YESIL;}
void boya(){baslik("Yap\375lacaklar",K_COP);lis::boya();}
void temizle(){int j=0;for(int i=0;i<10;i++)if(duzen::v.yap[i][0]&&!duzen::v.yapTamam[i]){if(i!=j){strcpy(duzen::v.yap[j],duzen::v.yap[i]);}duzen::v.yapTamam[j]=0;j++;}for(;j<10;j++){duzen::v.yap[j][0]=0;duzen::v.yapTamam[j]=0;}duzen::kirli=true;}
void ac(){int j=0;for(int i=0;i<10;i++)if(duzen::v.yap[i][0]){if(i!=j){strcpy(duzen::v.yap[j],duzen::v.yap[i]);duzen::v.yapTamam[j]=duzen::v.yapTamam[i];duzen::v.yap[i][0]=0;}j++;}lis::kur(adet(),satir);lis::sec=sec;lis::bas=sec-4;lis::sinirla();yenile();}
void bas(){int i=sec=lis::sec;if(i>=dolu()){duzen::v.yapTamam[i]=0;klavye::ac(duzen::v.yap[i],35,"Yap\375lacak i\376",Yapilacak);return;}duzen::v.yapTamam[i]^=1;duzen::kirli=true;lis::ciz();}
void dokun(Point p){if(p.y<40){if(p.x>190){temizle();sec=0;ac();bildir("Tamamlananlar silindi");}return;}int i=lis::bul(p);if(i>=0){lis::sec=i;bas();}}
void joy(int,int dy){lis::joy(dy);}
void surukle(int,int dy,Point){lis::kay(dy);}
}
namespace kitap {
int no=0;depo::Dosya d;uint32_t yer=0,ileri=0,gecmis[24];int gN=0;bool ust=false;const char*hata=nullptr;
constexpr int SATIR=18,HARF=58;char metin[SATIR][HARF];int satirS=0;
uint8_t blok[1024];uint32_t blokYer=0;int blokN=0;
const Font& yaziTipi(){return duzen::v.kitapBoy?F2:F1;}
int aralik(){return duzen::v.kitapBoy?21:17;}
void satir(int i,lis::Satir&s){auto&k=depo::liste[i];depo::uzantisiz(s.ust,k.ad,46);depo::boyYaz(s.alt,k.boy);for(auto&a:duzen::v.ayrac)if(a.boy==k.boy&&a.kume==k.kume)snprintf(s.alt,48,T("%%%d okundu"),int(uint64_t(a.yer)*100/a.boy));s.simge=K_YAZI;s.renk=uyg[U_KITAP].b;}
void lBoya(){baslik("Kitapl\375k",K_HOP);lis::boya();}
void lAc(){depo::tara(depo::Kitap);lis::kur(depo::sayi,satir,depo::listeHata?"SD kart okunamad\375":"Kitap yok",depo::listeHata?"Kart\375 kontrol et":"KITAP klas\366r\374ne TXT koy");lis::sec=no;lis::bas=no-2;lis::sinirla();yenile();}
void lDokun(Point p){if(p.y<40&&p.x>190){lAc();return;}int i=lis::bul(p);if(i>=0){lis::sec=no=i;go(Oku);}}
void lJoy(int,int dy){lis::joy(dy);}
void lBas(){if(depo::sayi){no=lis::sec;go(Oku);}else lAc();}
void lSur(int,int dy,Point){lis::kay(dy);}
int bayt(uint32_t y){
 if(y>=d.boy)return -1;
 if(y<blokYer||y>=blokYer+blokN){blokYer=y/512*512;blokN=min(uint32_t(sizeof blok),d.boy-blokYer);if(!d.oku(blokYer,blok,blokN)){blokN=0;hata="SD okuma hatas\375";return -1;}}
 return blok[y-blokYer];
}
// UTF-8 ya da ANSI (1254) harf; n: yenen bayt
int harfAl(uint32_t y,int&n){
 int c=bayt(y);n=1;if(c<128)return c;
 int e=c>=240?3:c>=224?2:c>=192?1:0;if(!e)return c;
 uint32_t u=c&(e==1?31:e==2?15:7);for(int i=1;i<=e;i++){int k=bayt(y+i);if(k<0||(k&192)!=128)return c;u=u<<6|(k&63);}
 n=e+1;if(u<256)return u==0xA0?' ':int(u);
 switch(u){case 0x2018:case 0x2019:case 0x2BC:return '\'';case 0x201C:case 0x201D:case 0x201E:return '"';case 0x2013:case 0x2014:case 0x2212:return '-';case 0x2026:return 0x85;case 0x2022:return 0xB7;case 0xFEFF:return 0;}
 return uint8_t(WikiVolume<Card>::fold(u));
}
uint32_t diz(uint32_t bas,bool yaz){                    // bir ekran dizer, sonraki ekranin yerini verir
 const Font&f=yaziTipi();int enCok=min(SATIR,(ust?250:290)/aralik());uint32_t y=bas;int s=0;
 while(s<enCok){
  char t[HARF];int n=0,w=0,son=-1;uint32_t sonYer=y;bool bitti=false;
  while(true){
   int k;int c=harfAl(y,k);if(c<0){bitti=true;break;}
   if(c==0||c=='\r'){y+=k;continue;}
   if(c=='\n'){y+=k;break;}
   if(c=='\t')c=' ';
   if(c==' '&&n==0&&y!=bas&&w==0&&son==-1){y+=k;continue;}
   int g=f.tab[harfNo(c)].adim;
   if(w+g>226||n>=HARF-1){if(c==' '){y+=k;break;}if(son>0){n=son;y=sonYer;}break;}
   t[n++]=char(c);w+=g;y+=k;if(c==' '||c=='-'){son=n;sonYer=y;}
  }
  t[n]=0;if(yaz){strcpy(metin[s],t);}s++;if(bitti)break;
 }
 if(yaz)satirS=s;return y;
}
void ayracKaydet(){
 if(!d.acik)return;auto*v=duzen::v.ayrac;int i=0;while(i<8&&!(v[i].boy==d.boy&&v[i].kume==d.ilk))i++;
 if(i<8&&v[i].yer==yer)return;if(i==8)i=7;for(;i>0;i--)v[i]=v[i-1];v[0]={d.ilk,d.boy,yer};duzen::kirli=true;
}
void boya(){
 uint16_t z=renk(250,244,230),m=renk(48,40,32);dolgu(0,0,240,320,z);
 if(hata){yaziOrta(120,140,hata,F2,KIRMIZI,230);return;}
 for(int i=0;i<satirS;i++)yazi(7,(ust?40:8)+i*aralik(),metin[i],yaziTipi(),m,232);
 char s[24];snprintf(s,24,T("%%%d"),d.boy?int(uint64_t(ileri)*100/d.boy):0);yaziOrta(120,303,s,F1,kar(z,m,16));
 if(ust){dolgu(0,0,240,34,m);simge(8,7,K_SOL,z);char a[48];depo::uzantisiz(a,depo::liste[no].ad,46);yazi(34,8,a,F2,z,130);yazi(178,8,duzen::v.kitapBoy?"A-":"A+",F2,z);simge(210,7,K_YILDIZ,z);surgu(30,296,180,ileri,max(uint32_t(1),d.boy),renk(200,120,40));}
}
void goster(){if(!hata)ileri=diz(yer,true);yenile();}
void ac(){
 hata=nullptr;gN=0;blokN=0;ust=false;auto&k=depo::liste[no];if(!depo::hazir()||!depo::ac(k,d)){d.acik=false;hata="Dosya okunamad\375";yenile();return;}
 yer=0;for(auto&a:duzen::v.ayrac)if(a.boy==k.boy&&a.kume==k.kume)yer=min(a.yer,k.boy-1);goster();
}
void sonraki(){if(hata||ileri>=d.boy)return;if(gN==24){memmove(gecmis,gecmis+1,23*4);gN=23;}gecmis[gN++]=yer;yer=ileri;goster();}
void onceki(){
 if(hata||!yer)return;
 if(gN)yer=gecmis[--gN];
 else{uint32_t a=yer>1400?yer-1400:0;if(a){int g=0;while(a<yer&&bayt(a)!='\n'&&g++<600)a++;if(a<yer&&bayt(a)=='\n')a++;else{a=yer>700?yer-700:0;while(a<yer&&(bayt(a)&192)==128)a++;}}
  uint32_t o=a;while(a<yer){o=a;uint32_t b=diz(a,false);if(b<=a)break;if(b>=yer)break;a=b;}yer=o<yer?o:0;}
 goster();
}
void git(uint32_t y){gN=0;yer=min(y,d.boy-1);while(yer&&(bayt(yer)&192)==128)yer--;int g=0;while(yer&&yer<d.boy&&bayt(yer-1)!=' '&&bayt(yer-1)!='\n'&&g++<40)yer--;goster();}
void dokun(Point p){
 if(hata){go(Kitaplik);return;}
 if(ust){if(p.y<36){if(p.x<40)go(Kitaplik);else if(p.x>168&&p.x<204){duzen::v.kitapBoy^=1;duzen::kirli=true;gN=0;goster();}else if(p.x>=204)kisayolEkle(depo::liste[no]);return;}
  if(p.y>284){git(uint64_t(constrain(int(p.x)-30,0,180))*(d.boy-1)/180);return;}}
 if(p.x<70)onceki();else if(p.x>170)sonraki();else{ust=!ust;goster();}
}
void joy(int dx,int dy){int k=dx?dx:dy;if(k>0)sonraki();else onceki();}
void bas(){ust=!ust;goster();}
bool geri(){go(Kitaplik);return true;}
void kapat(){ayracKaydet();}
void surukle(int dx,int dy,Point){int k=abs(dx)>abs(dy)?dx:dy;if(abs(k)>30){if(k<0)sonraki();else onceki();}}
}
namespace fener {
int kip=0;bool yandi=true;uint32_t an=0;int adimS=0;
const uint16_t renkler[]={0xFFFF,renk(255,190,110),renk(255,0,0)};
void boya(){dolgu(0,0,240,320,kip<3?renkler[kip]:yandi?0xFFFF:0);}
void isik(){analogWrite(LCD_BL,255);}
void ac(){kip=0;yandi=true;yenile();isik();}
void degis(int d){kip=wrap(kip+d,4);yandi=true;adimS=0;an=millis();yenile();isik();}
void dokun(Point){degis(1);}
void joy(int dx,int dy){degis(dx+dy);}
void bas(){degis(1);}
void kapat(){light();}
void tik(){
 lastInput=millis();if(kip<3)return;
 static const uint8_t mors[]={1,1,1,1,1,3,3,1,3,1,3,3,1,1,1,1,1,7};     // SOS: yanik, sonuk sureleri
 if(millis()-an>=mors[adimS]*200u){an=millis();adimS=(adimS+1)%18;yandi=!(adimS&1);analogWrite(LCD_BL,yandi?255:0);fillRect(0,0,240,320,yandi?0xFFFF:0);}
}
}
namespace acil {
bool siren=false;uint32_t an=0;bool renkA=false;int odak=0;
void boya(){
 baslik("SOS",-1);if(siren&&renkA)dolgu(0,0,240,320,KIRMIZI);
 kutu(8,42,224,62,16,KIRMIZI);yazi(20,50,"Acil \347a\360r\375 112",F3,BEYAZ);yazi(20,80,"Zehir dan\375\376ma 114 (UZEM)",F1,BEYAZ);
 for(int i=0;i<4;i++){int y=110+i*28;kutu(8,y,224,25,8,odak==i?KART2:KART);yazi(16,y+4,duzen::v.acil[i][0]?duzen::v.acil[i]:"Dokun, yaz",F2,duzen::v.acil[i][0]?BEYAZ:SOLUK,206);}
 char s[40];if(nav::fixed()){char a[22],b[22];nav::coordinate(a,nav::loc.lat,true);nav::coordinate(b,nav::loc.lon,false);snprintf(s,40,"%s  %s",a,b);}else strcpy(s,"Konum i\347in GPS bekleniyor");
 yaziOrta(120,228,s,F2,nav::fixed()?mint:SOLUK,232);
 dugme(8,254,109,54,siren?"Kapat":"Siren",true,siren?BEYAZ:KIRMIZI);dugme(123,254,109,54,"Yard\375m iste",true,TURUNCU);
}
void ac(){siren=false;yenile();}
void sirenKur(bool a){siren=a;if(a){static const cw::Nota n[]={{700,90,100,1},{900,90,100,1},{1150,90,100,1},{1450,120,100,1},{1150,90,100,1},{900,90,100,1}};mz::dur();ses::duzey(duzen::v.sesDuzey);ses::ton(n,6,true);analogWrite(LCD_BL,255);}else{ses::tonSus();light();}yenile();}
void iste();
void yazdir(int i){klavye::ac(duzen::v.acil[i],29,"Acil bilgin",Acil);}
void dokun(Point p){if(p.y>248){if(p.x<120)sirenKur(!siren);else iste();}else if(p.y>=110&&p.y<222)yazdir((p.y-110)/28);}
void joy(int dx,int dy){odak=wrap(odak+dx+dy,5);yenile();}
void bas(){if(odak<4)yazdir(odak);else sirenKur(!siren);}
void kapat(){if(siren){siren=false;ses::tonSus();light();}}
void tik(){if(siren){lastInput=millis();if(millis()-an>400){an=millis();renkA=!renkA;yenile();}}else{static uint32_t e=0;if(millis()-e>2000){e=millis();yenile(0,222,240,26);}}}
}
#include "Qr.h"
namespace qr {
char metin[90]="";int kaynak=0;uint8_t kod[QR_ALAN];int boyut=0;bool sigmadi=false;
const char*const kAd[]={"Yaz\375m","Konumum","Not 1","Not 2","Not 3","Not 4"};
void uret(){
 char g[400]="";
 if(kaynak==0)strcpy(g,metin);
 else if(kaynak==1){if(nav::fixed()){long a=lround(nav::loc.lat*1e5),b=lround(nav::loc.lon*1e5);snprintf(g,120,"https://maps.google.com/?q=%s%ld.%05ld,%s%ld.%05ld",a<0?"-":"",labs(a)/100000,labs(a)%100000,b<0?"-":"",labs(b)/100000,labs(b)%100000);}}
 else strcpy(g,saved.notes[kaynak-2]);
 char u[400];int n=0;for(const char*p=g;*p&&n<395;p++){uint8_t c=*p;uint32_t k=c;const uint8_t t[]={208,221,222,240,253,254};const uint16_t v[]={286,304,350,287,305,351};for(int i=0;i<6;i++)if(c==t[i])k=v[i];if(k<128)u[n++]=k;else{u[n++]=0xC0|k>>6;u[n++]=0x80|(k&63);}}
 u[n]=0;sigmadi=false;boyut=n?qrUret((const uint8_t*)u,n,kod):0;if(n&&!boyut)sigmadi=true;
}
void boya(){
 baslik("QR Kod",K_YAZI);
 if(!boyut)yaziOrta(120,140,sigmadi?"Yaz\375 \347ok uzun":kaynak==1?"GPS konumu bekleniyor":"Sa\360 \374stten yaz\375 yaz",F2,SOLUK);
 else{int k=212/(boyut+4),g=k*(boyut+4),x0=120-g/2,y0=44;dolgu(x0,y0,g,g,BEYAZ);for(int j=0;j<boyut;j++)for(int i=0;i<boyut;i++)if(kod[(j*boyut+i)>>3]>>((j*boyut+i)&7)&1)dolgu(x0+(i+2)*k,y0+(j+2)*k,k,k,SIYAH);}
 simge(12,272,K_SOL,mint);yaziOrta(120,272,kAd[kaynak],F2,BEYAZ);simge(208,272,K_SAG,mint);yaziOrta(120,298,"Telefon kameras\375yla okut",F1,SOLUK);
}
void ac(){uret();yenile();}
void yaz(){kaynak=0;klavye::ac(metin,89,"QR yaz\375s\375",Qr);}
void degis(int d){kaynak=wrap(kaynak+d,6);uret();yenile();}
void dokun(Point p){if(p.y<40){if(p.x>190)yaz();}else if(p.y>258)degis(p.x<120?-1:1);}
void joy(int dx,int dy){degis(dx+dy);}
void bas(){yaz();}
}
namespace tonu {
int hz=440,bpm=100,sekme=0,dalga=0;bool acik=false;
const char*const dAd[]={"Sin\374s","Kare","\334\347gen"};
void cal(){
 if(!acik){ses::tonSus();return;}
 if(!sekme){cw::Nota n={uint16_t(hz),1000,70,uint8_t(dalga)};cw::Nota d[]={n,n,n,n};d[0].ms=60000;ses::ton(d,1,true);}
 else{uint16_t s=60000/bpm;cw::Nota d[]={{1600,30,90,2},{0,uint16_t(s-30),0,0},{1100,30,70,2},{0,uint16_t(s-30),0,0},{1100,30,70,2},{0,uint16_t(s-30),0,0},{1100,30,70,2},{0,uint16_t(s-30),0,0}};ses::ton(d,8,true);}
}
void boya(){
 baslik("Ton ve Metronom",-1);const char*sk[]={"Ton","Metronom"};for(int i=0;i<2;i++)dugme(8+i*114,42,110,30,sk[i],i==sekme,mint);char s[16];
 snprintf(s,16,"%d",sekme?bpm:hz);yazi(120-genislik(s,FS)/2,100,s,FS,acik?mint:BEYAZ);yaziOrta(120,156,sekme?"vuru\376 / dakika":"Hz",F2,SOLUK);
 const char*b[]={"-10","-1","+1","+10"};for(int i=0;i<4;i++)dugme(8+i*57,186,53,38,b[i],false,mint);
 if(!sekme)dugme(8,232,224,30,dAd[dalga],false,mint);
 dugme(8,270,224,42,acik?"Durdur":"Ba\376lat",true,acik?KIRMIZI:mint);
}
void ac(){acik=false;mz::dur();yenile();}
void degis(int d){if(sekme)bpm=constrain(bpm+d,30,240);else{int k=hz>=1000?10:1;hz=constrain(hz+d*k,20,10000);}if(acik)cal();yenile(0,94,240,60);}
void bas(){acik=!acik;cal();yenile();}
void dokun(Point p){if(p.y>=40&&p.y<76){sekme=p.x>120;acik=false;cal();yenile();}else if(p.y>=182&&p.y<228){const int d[]={-10,-1,1,10};degis(d[constrain(int(p.x)/60,0,3)]);}else if(p.y>=230&&p.y<266&&!sekme){dalga=(dalga+1)%3;if(acik)cal();yenile(0,228,240,36);}else if(p.y>=266)bas();}
void joy(int dx,int dy){degis(dx-dy*10);}
void kapat(){if(acik){acik=false;ses::tonSus();}}
void tik(){if(acik)lastInput=millis();}
}
namespace duvarS {
int sec=0;bool foto=false;
void boya(){int e=duzen::v.duvar;duzen::v.duvar=sec;duvarCiz();duzen::v.duvar=e;
 char s[12];clockText(s);yazi(120-genislik(s,FS)/2,40,s,FS,BEYAZ);
 kutu(14,232,212,78,20,SIYAH,16);yaziOrta(120,240,sec>=DUVAR_SAYI?"Foto\360raf\375m":duvarlar[sec].ad,F2,BEYAZ);simge(24,240,K_SOL,BEYAZ);simge(196,240,K_SAG,BEYAZ);kutu(60,268,120,34,17,BEYAZ);yaziOrta(120,276,"Se\347",F2,SIYAH);}
void ac(){foto=wiki::helper.baglan()&&wiki::helper.ask(cw::Bilgi)&&wiki::helper.frame.payload[1];sec=duzen::v.duvar;if(sec>=DUVAR_SAYI&&!foto)sec=0;duvarHata=0;yenile();}
void degis(int d){sec=wrap(sec+d,DUVAR_SAYI+foto);yenile();}
void bas(){duzen::v.duvar=sec;duzen::kirli=true;go(Home);}
void dokun(Point p){if(p.y>262&&p.x>50&&p.x<190)bas();else degis(p.x<120?-1:1);}
void joy(int dx,int dy){degis(dx+dy);}
void surukle(int dx,int,Point){if(abs(dx)>30)degis(dx<0?1:-1);}
}
namespace hizli {                                       // yukaridan cekilen panel
int odak=0;
void boya(){
 duvarCiz();dolgu(0,0,240,320,SIYAH,18);char s[48];clockText(s);yazi(16,10,s,FM,BEYAZ);gunYaz(s,48);yaziSag(228,20,s,F1,BEYAZ,120);
 for(int i=0;i<2;i++){int y=48+i*42;kutu(10,y,220,38,14,odak==i?KART2:KART);simge(18,y+9,i?K_SES:K_GUNES,BEYAZ);surgu(50,y+16,164,i?int(duzen::v.sesDuzey):int(pref.light)*10,100,i?mint:TURUNCU);}
 const int sm[]={K_FENER2,K_KILIT,K_AY,K_AYAR2};const char*ad[]={"Fener","Kilitle","Uyu","Ayarlar"};
 for(int i=0;i<4;i++){int x=10+i*56;kutu(x,134,52,62,14,odak==2+i?KART2:KART);simge(x+16,144,sm[i],mint);yaziOrta(x+26,174,ad[i],F1,BEYAZ,50);}
 kutu(10,202,220,72,16,KART);mz::adYaz(s,48);yazi(22,210,s,F2,BEYAZ,196);const int k[]={K_GERI,mz::caliyor?K_DUR:K_OYNAT,K_ILERI};for(int i=0;i<3;i++)simge(50+i*60,242,k[i],odak==6+i?mint:BEYAZ);
 yaziOrta(120,284,"Kapatmak i\347in yukar\375 kayd\375r",F1,SOLUK);
}
void ac(){odak=0;yenile();}
void ayar(int i,int v){if(i)ses::duzey(v);else{pref.light=constrain(v/10,1,10);light();}yenile(10,48+i*42,220,38);}
void calis(int i){
 if(i==0)go(Fener);else if(i==1)go(Lock);else if(i==2){go(Lock);asleep=true;light();}else if(i==3)go(AyarSayfa);
 else{if(!mz::sayi)mz::tara();if(mz::no<0&&mz::sayi)mz::no=0;if(i==4)mz::atla(-1);else if(i==5)mz::degistir();else mz::atla(1);yenile(10,202,220,72);}
}
void dokun(Point p){
 if(p.y>=46&&p.y<132){ayar(p.y>=90,constrain((int(p.x)-50)*100/164,0,100));return;}
 if(p.y>=132&&p.y<200)calis(constrain((int(p.x)-10)/56,0,3));else if(p.y>=228&&p.y<276)calis(4+constrain((int(p.x)-30)/60,0,2));else if(p.y>=278)go(Home);
}
void joy(int dx,int dy){
 if(dx&&odak<2){ayar(odak,(odak?int(duzen::v.sesDuzey)+dx*5:int(pref.light+dx)*10));return;}
 odak=dx?wrap(odak+dx,9):odak<2?wrap(odak+dy,9):odak<6?(dy>0?7:1):(dy>0?0:2);yenile();
}
void bas(){if(odak>=2)calis(odak-2);}
void kapat(){duzen::tercih=true;}
void surukle(int,int dy,Point){if(dy<-40)go(Home);}
void tik(){static int e=-1;if(e!=nowDate.min){e=nowDate.min;yenile(0,0,240,46);}}
}
namespace ayar {
enum{SDil,SDuvar,SRenk,SParlak,SUyku,SKilit,SPin,SSifre,SSaat,SDilim,SGps,STus,SAnim,SHiz,SDokun,SJoy,SAdim,SPusula,SKablo,SSistem,SSay};
int son=0;uint32_t dene=0;
void dilimYaz(char*b){int d=int(duzen::v.saatDilimi)-24;snprintf(b,24,"UTC%c%d:%02d",d<0?'-':'+',abs(d)/2,abs(d)%2*30);}
void dilim(int d){auto&s=duzen::v.saatDilimi;int e=s;s=wrap(s+d,53);int f=(int(s)-e)*30,t=nowDate.h*60+nowDate.min+f;t=wrap(t,1440);nowDate.h=t/60;nowDate.min=t%60;duzen::kirli=true;}
void satir(int i,lis::Satir&s){
 auto yaz=[&](const char*u,const char*a,int sm,uint16_t r,int is=2){strcpy(s.ust,u);strcpy(s.alt,a);s.simge=sm;s.renk=r;s.isaret=is;};char b[24];
 switch(i){
  case SDil:yaz(dil::acik()?"Dil":"Dil / Language",dil::acik()?"Bu dil":"T\374rk\347e",K_YAZI,MAVI);break;
  case SDuvar:yaz("Duvar k\342\360\375d\375",duzen::v.duvar<DUVAR_SAYI?duvarlar[duzen::v.duvar].ad:"Foto\360raf\375m",K_DUVAR,renk(200,80,220));break;
  case SRenk:yaz("Vurgu rengi",themes[saved.theme],K_KALP,mint);break;
  case SParlak:snprintf(b,24,T("%%%d"),pref.light*10);yaz("Parlakl\375k",b,K_GUNES,TURUNCU);break;
  case SUyku:yaz("Ekran kapanmas\375",sleeps[pref.sleepTime],K_AY,MAVI);break;
  case SKilit:yaz("Otomatik kilit",timeouts[saved.timeout],K_KILIT,MAVI);break;
  case SPin:yaz("\336ifre iste","Kapal\375ysa dokununca a\347\375l\375r",K_KILIT,YESIL,!duzen::v.pinsiz);break;
  case SSifre:yaz("\336ifreyi de\360i\376tir","4 hane",K_KILIT,KART2);break;
  case SSaat:snprintf(b,24,"%02d:%02d  %d.%d.%d",nowDate.h,nowDate.min,nowDate.d,nowDate.m,nowDate.y);yaz("Saat ve tarih",b,K_AYAR2,KART2);break;
  case SDilim:dilimYaz(b);yaz("Saat dilimi",b,K_AYAR2,KART2,-1);break;
  case SGps:yaz("Saati GPS'ten al","Saat dilimine g\366re",K_GPS,YESIL,duzen::v.gpsSaat);break;
  case STus:yaz("Dokunma sesi","",K_SES,MAVI,duzen::v.tusSes);break;
  case SAnim:yaz("Animasyon","",K_ILERI,TURUNCU,pref.fx);break;
  case SHiz:yaz("H\375zl\375 ekran","Bozulma olursa kapat",K_OYNAT,KIRMIZI,duzen::v.ekranHiz);break;
  case SDokun:yaz("Dokunmatik ayar\375","\334\347 noktaya dokun",K_GPS,KART2);break;
  case SJoy:yaz("Joystick y\366n\374","Yeniden \366\360ret",K_TASI,KART2);break;
  case SAdim:yaz("Ad\375m sayar","HW-290 ile",K_BAYRAK,TURUNCU,duzen::v.adimAcik);break;
  case SPusula:yaz("Pusula ayar\375","Eve D\366n oku i\347in",K_GPS,MAVI);break;
  case SKablo:yaz("Kablo testi","Kontak, ses ve mod\374ller",K_AYAR2,YESIL);break;
  case SSistem:yaz("Sistem bilgisi","Nucleo ve ESP32",K_SD,KART2);break;
 }
}
void boya(){
 baslik("Ayarlar",-1);lis::boya();
 if(dene){kutu(20,110,200,110,18,KART2);yaziOrta(120,122,"G\366r\374nt\374 d\374zg\374n m\374?",F2,BEYAZ);char s[40];snprintf(s,40,T("%d sn sonra geri d\366ner"),int((9999-(millis()-dene))/1000));yaziOrta(120,146,s,F1,SOLUK);dugme(34,172,172,36,"Evet, b\366yle kals\375n",true,mint);}
}
void ac(){dene=0;lis::kur(SSay,satir);lis::sec=son;lis::bas=son-3;lis::sinirla();yenile();}
void bas(){
 if(dene){dene=0;duzen::v.ekranHiz=1;duzen::kirli=true;yenile();return;}
 auto&v=duzen::v;son=lis::sec;duzen::kirli=true;
 switch(lis::sec){
  case SDil:go(DilSec);return;
  case SDuvar:go(Duvar);return;
  case SRenk:saved.theme=wrap(saved.theme+1,4);mint=accents[saved.theme];yenile();return;
  case SParlak:pref.light=pref.light>=10?2:pref.light+2;light();break;
  case SUyku:pref.sleepTime=wrap(pref.sleepTime+1,5);break;
  case SKilit:saved.timeout=wrap(saved.timeout+1,4);break;
  case SPin:v.pinsiz^=1;break;
  case SSifre:phase=Current;go(Pin);return;
  case SSaat:go(Settings);return;
  case SDilim:dilim(1);break;
  case SGps:v.gpsSaat^=1;break;
  case STus:v.tusSes^=1;break;
  case SAnim:pref.fx=!pref.fx;break;
  case SHiz:if(v.ekranHiz){v.ekranHiz=0;hiz::ekranHz=12500000;}else{hiz::ekranHz=25000000;dene=millis();yenile();return;}break;
  case SDokun:calibrateNow();yenile();return;
  case SJoy:joySor();yenile();return;
  case SAdim:v.adimAcik^=1;break;
  case SPusula:go(PusulaAyar);return;
  case SKablo:go(KabloTest);return;
  case SSistem:go(SystemInfo);return;
 }
 lis::ciz();
}
void dokun(Point p){if(dene){if(p.y>166&&p.y<214)bas();return;}int i=lis::bul(p);if(i>=0){lis::sec=i;if(i==SDilim&&p.x<120){dilim(-1);lis::ciz();}else bas();}}
void joy(int dx,int dy){if(dene)return;if(dx&&lis::sec==SDilim){dilim(dx);lis::ciz();return;}lis::joy(dy);if(dx)bas();}
void kapat(){if(dene){dene=0;hiz::ekranHz=12500000;}duzen::tercih=true;}
void tik(){if(!dene)return;if(millis()-dene>9500){dene=0;hiz::ekranHz=12500000;yenile();}else{static int e=0;int k=(millis()-dene)/1000;if(k!=e){e=k;yenile(20,110,200,110);}}}
void surukle(int,int dy,Point){lis::kay(dy);}
}
