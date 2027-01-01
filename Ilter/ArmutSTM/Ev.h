// Ana ekran: sayfalar, dock, widget, surukle birak
namespace ev {
constexpr int UST=24,HY=57,DOCKY=268;
int sayfa=0,sec=8;bool odak=false;int kayma=0;       // kayma: gecis animasyonu
enum Mod{Olagan,Tut,Surukle,Menu,Yerlestir}mod=Olagan;
int tutulan=-1,tutSayfa=0,px=0,py=0,kenar=0;uint32_t kenarAn=0;uint8_t tutKod=0;
int menuSec=0,menuSayi=0;const char*menuAd[6];uint8_t menuIs[6],menuSim[6];
uint8_t* yer(int i,int s){return i>=16?&duzen::v.dock[i-16]:&duzen::v.yuva[s][i];}
bool acikYuva(int i,int s){return i>=16||!(duzen::v.parca[s]&&i<8);}
void konum(int i,int&x,int&y){if(i>=16){x=(i-16)*60+9;y=DOCKY+3;}else{x=i%4*60+9;y=UST+i/4*HY;}}
const char* kodAd(uint8_t k){
 static char t[48];if(k>=64){auto&q=duzen::v.kisayol[k-64];depo::uzantisiz(t,q.ad,47);return t;}
 return uyg[k].ad;
}
void simgeCiz(int x,int y,uint8_t k,bool ad,int a=32){
 if(!k||!gorunur(x-9,y-3,62,62))return;
 uint16_t c1,c2;int s;
 if(k>=64){int t=duzen::v.kisayol[k-64].tur;const uint8_t u[]={U_DOSYA,U_VIDEO,U_MUZIK,U_GALERI,U_KITAP,U_SDAPP,U_DOSYA};auto&q=uyg[u[t]];c1=q.b;c2=q.a;s=t==depo::Kitap?int(B_METIN):q.sim;}
 else{if(k>=U_SON)return;c1=uyg[k].a;c2=uyg[k].b;s=uyg[k].sim;}
 kutu(x,y,42,42,12,c1,a,c2,true);
 bool acik=k==U_WIKI||k==U_FENER||k==U_NOT;
 simgeBuyuk(x+8,y+8,s,acik?renk(40,44,60):BEYAZ,a);
 if(k>=64){daire(x+38,y+38,7,BEYAZ,a);simge(x+28,y+28,K_YILDIZ,TURUNCU,a);}
 if(k==U_MESAJ&&mesaj::okunmamis){char t[4];snprintf(t,4,"%d",min(99,mesaj::okunmamis));kutu(x+27,y-4,20,18,9,KIRMIZI);yaziOrta(x+37,y-2,t,F1,BEYAZ);}
 if(ad){const char*n=kodAd(k);yaziOrta(x+22,y+44,n,F1,SIYAH,58,12);yaziOrta(x+21,y+43,n,F1,BEYAZ,58,a);}
}
void ciz(int x=0,int y=0,int w=240,int h=320);
#include "Parca.h"
void sayfaCiz(int s,int ox){
 if(ox<=-240||ox>=240)return;
 if(duzen::v.parca[s])parcaCiz(duzen::v.parca[s],6+ox,UST,228,2*HY-8);
 for(int i=0;i<16;i++){
  if(!acikYuva(i,s))continue;
  int x,y;konum(i,x,y);
  if((mod==Surukle||mod==Yerlestir)&&s==tutSayfa&&i==tutulan){kutu(x+ox,y,42,42,12,BEYAZ,6);if(mod==Surukle)continue;}
  if(odak&&s==sayfa&&i==sec&&!kayma)kutu(x-4+ox,y-3,50,62,12,BEYAZ,8);
  simgeCiz(x+ox,y,*yer(i,s),true);
 }
}
void boya(){
 duvarCiz();
 if(mod==Surukle){kutu(50,1,140,20,10,KIRMIZI);yaziOrta(120,3,"Kald\375rmak i\347in b\375rak",F1,BEYAZ);}
 else if(mod==Yerlestir){kutu(30,1,180,20,10,mint);yaziOrta(120,3,"Yeni yerini se\347",F1,SIYAH);}
 else durumBoya();
 sayfaCiz(sayfa,kayma);if(kayma)sayfaCiz(wrap(sayfa+(kayma>0?-1:1),4),kayma+(kayma>0?-240:240));
 if(gorunur(0,254,240,12))for(int i=0;i<4;i++)kutu(100+i*11-(i==sayfa?2:0),257,i==sayfa?10:6,6,3,BEYAZ,i==sayfa?32:13);
 kutu(4,DOCKY-2,232,52,16,BEYAZ,6);
 for(int i=16;i<20;i++){int x,y;konum(i,x,y);if(mod==Surukle&&tutulan==i)continue;if(odak&&i==sec)kutu(x-4,y-3,50,48,12,BEYAZ,10);simgeCiz(x,y,*yer(i,0),false);}
 if(mod==Surukle){kutu(px-22,py-22,46,46,14,SIYAH,10);simgeCiz(px-21,py-24,tutKod,false);}
 if(mod==Menu){
  dolgu(0,0,240,320,SIYAH,14);int h=menuSayi*38+12,y0=160-h/2;kutu(26,y0,188,h,16,KART);
  for(int i=0;i<menuSayi;i++){int y=y0+6+i*38;if(odak&&i==menuSec)kutu(32,y,176,38,10,KART2);simge(42,y+9,menuSim[i],mint);yazi(72,y+9,menuAd[i],F2,BEYAZ,130);}
 }
}
void ciz(int x,int y,int w,int h){ui::ciz(x,y,w,h,boya);}
void hucre(int i){int x,y;konum(i,x,y);ciz(x-9,y-3,60,i>=16?50:62);}
void gec(int d){
 if(pref.fx&&(duzen::v.duvar<DUVAR_SAYI)){
  int yeni=wrap(sayfa+d,4);sayfa=yeni;
  for(int k:{150,70,22}){kayma=d>0?k:-k;ciz(0,22,240,234);}
  kayma=0;
 }else sayfa=wrap(sayfa+d,4);
 while(!acikYuva(sec,sayfa))sec+=8;
 ciz(0,22,240,246);
}
void menuEkle(const char*a,int s,int is){menuAd[menuSayi]=a;menuSim[menuSayi]=s;menuIs[menuSayi++]=is;}
void menuAc(int i){
 mod=Menu;menuSayi=menuSec=0;tutulan=i;tutSayfa=sayfa;uint8_t k=i>=0?*yer(i,sayfa):0;
 if(k){menuEkle("A\347",K_OYNAT,1);menuEkle("Ta\376\375",K_TASI,2);menuEkle("Kald\375r",K_COP,3);}
 else if(i>=0)menuEkle("Uygulama ekle",K_ARTI,4);
 menuEkle("Widget",K_PARCA,5);menuEkle("Duvar k\342\360\375d\375",K_DUVAR,6);
 if(!k)menuEkle("D\374zeni s\375f\375rla",K_HOP,7);
 ciz();
}
void ac(uint8_t k);
void menuCalis(int m){
 int is=menuIs[m],i=tutulan;mod=Olagan;
 switch(is){
  case 1:ac(*yer(i,tutSayfa));return;
  case 2:mod=Yerlestir;tutKod=*yer(i,tutSayfa);break;
  case 3:*yer(i,tutSayfa)=0;duzen::kirli=true;break;
  case 4:cekmece::hedef=i;cekmece::hedefSayfa=sayfa;go(Cekmece);return;
  case 5:go(ParcaSec);return;
  case 6:go(Duvar);return;
  case 7:{auto y=duzen::v;duzen::varsayilan();memcpy(y.yuva,duzen::v.yuva,sizeof y.yuva);memcpy(y.dock,duzen::v.dock,4);memcpy(y.parca,duzen::v.parca,4);duzen::v=y;duzen::kirli=true;sayfa=0;break;}
 }
 ciz();
}
void birak(int i){                                    // tutulan simgeyi i yuvasina koy (dolu ise yer degistir)
 if(i>=0&&acikYuva(i,sayfa)){uint8_t*a=yer(tutulan,tutSayfa),*b=yer(i,sayfa);uint8_t t=*a;*a=*b;*b=t;duzen::kirli=true;sec=i;}
 mod=Olagan;ciz();
}
int bul(Point p){
 if(p.y>=DOCKY-4)return 16+constrain(int(p.x)/60,0,3);
 if(p.y<UST||p.y>=UST+4*HY)return -1;
 int i=(p.y-UST)/HY*4+constrain(int(p.x)/60,0,3);return acikYuva(i,sayfa)?i:-1;
}
void ac(uint8_t k){
 if(!k)return;
 if(k>=64){kisayolAc(k-64);return;}
 if(k==U_TERAZI)diag::istenen=1;
 if(k==U_KASA)phase=pref.hasVault?OpenSafe:SetSafe;
 go(uyg[k].sayfa);
}
void dokun(Point p){
 odak=false;
 if(mod==Menu){int h=menuSayi*38+12,y0=160-h/2;int i=(p.y-y0-6)/38;if(p.x>26&&p.x<214&&p.y>=y0+6&&i<menuSayi)menuCalis(i);else{mod=Olagan;ciz();}return;}
 if(mod==Yerlestir){birak(bul(p));return;}
 int i=bul(p);
 if(i<0){if(duzen::v.parca[sayfa]&&p.y>=UST&&p.y<UST+2*HY)parcaDokun(duzen::v.parca[sayfa],p.x-6,p.y-UST);return;}
 sec=i;uint8_t k=*yer(i,sayfa);if(!k)return;
 int x,y;konum(i,x,y);ui::ciz(x-2,y-2,46,46,[]{boya();int x,y;konum(sec,x,y);kutu(x,y,42,42,12,BEYAZ,12);});
 ac(k);
}
// Parmak basiliyken her dongude cagrilir
void basili(Point ilk,Point p,uint32_t sure){
 if(mod==Olagan){
  if(sure<550||abs(p.x-ilk.x)>14||abs(p.y-ilk.y)>14)return;
  int i=bul(ilk);tutulan=i;tutSayfa=sayfa;tutKod=i>=0?*yer(i,sayfa):0;
  mod=Tut;odak=false;if(i>=0&&tutKod){int x,y;konum(i,x,y);ui::ciz(x-9,y-3,60,60,[]{boya();int x,y;konum(tutulan,x,y);kutu(x-3,y-3,48,48,14,BEYAZ,10);});}
  px=p.x;py=p.y;return;
 }
 if(mod==Tut){if(tutKod&&(abs(p.x-ilk.x)>12||abs(p.y-ilk.y)>12)){mod=Surukle;px=p.x;py=p.y;ciz();}return;}
 if(mod!=Surukle)return;
 int k=p.x<12?-1:p.x>227?1:0;
 if(k!=kenar){kenar=k;kenarAn=millis();}
 else if(k&&millis()-kenarAn>650){kenarAn=millis();sayfa=wrap(sayfa+k,4);ciz();return;}
 if(abs(p.x-px)+abs(p.y-py)<4)return;
 int ox=px,oy=py;px=p.x;py=p.y;
 int x0=max(0,min(ox,px)-26),y0=max(0,min(oy,py)-26),x1=min(240,max(ox,px)+26),y1=min(320,max(oy,py)+26);
 ciz(x0,y0,x1-x0,y1-y0);
}
bool birakildi(Point p){                              // true: olay kullanildi
 if(mod==Tut){menuAc(tutulan);return true;}
 if(mod==Surukle){
  if(p.y<22){*yer(tutulan,tutSayfa)=0;duzen::kirli=true;mod=Olagan;ciz();bildir("Ana ekrandan kald\375r\375ld\375");}
  else birak(bul(p));
  return true;
 }
 return false;
}
void joy(int dx,int dy){
 if(mod==Menu){odak=true;menuSec=wrap(menuSec+dx+dy,menuSayi);int h=menuSayi*38+12;ciz(26,160-h/2,188,h);return;}
 if(!odak){odak=true;hucre(sec);return;}
 int e=sec,sut=sec>=16?sec-16:sec%4,sat=sec>=16?4:sec/4,ilk=duzen::v.parca[sayfa]?2:0;
 if(dx){sut+=dx;if(sut<0||sut>3){sut=wrap(sut,4);if(sec<16){sec=sat*4+sut;gec(dx);return;}}}
 if(dy){sat+=dy;if(sat<ilk)sat=4;if(sat>4)sat=ilk;}
 sec=sat==4?16+sut:sat*4+sut;hucre(e);hucre(sec);
}
void bas(){
 if(mod==Menu){menuCalis(menuSec);return;}
 if(mod==Yerlestir){birak(sec);return;}
 if(!odak){odak=true;hucre(sec);return;}
 uint8_t k=*yer(sec,sayfa);if(k)ac(k);else menuAc(sec);
}
void uzunBas(){if(mod==Olagan){odak=true;menuAc(sec);}else{mod=Olagan;ciz();}}
void dakika(){if(mod==Olagan){ciz(0,0,240,22);if(duzen::v.parca[sayfa])ciz(0,UST,240,2*HY-6);}}
bool ekle(uint8_t k){                                 // bos ilk yuvaya koy
 for(int n=0;n<4;n++){int s=wrap(sayfa+n,4);for(int i=0;i<16;i++)if(acikYuva(i,s)&&!duzen::v.yuva[s][i]){duzen::v.yuva[s][i]=k;duzen::kirli=true;return true;}}
 return false;
}
}
void evBoya(){ev::boya();}
