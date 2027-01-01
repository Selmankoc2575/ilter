// Yeni sayfalarin ortak yapisi. Her sayfanin boya() islevi tum ekrani tarif eder,
// yenile() yalnizca istenen bolgeyi cizer.
using namespace ui;
struct Sayfa{const char*ad;void(*ac)();void(*boya)();void(*dokun)(Point);void(*joy)(int,int);void(*bas)();void(*tik)();bool(*geri)();void(*kapat)();void(*surukle)(int,int,Point);};
extern const Sayfa sayfalar[];
void go(Page);void back();void render();
const Sayfa& syf(){return sayfalar[page-Cekmece];}
void yenile(int x=0,int y=0,int w=240,int h=320){if(page>=Cekmece&&syf().boya)ui::ciz(x,y,w,h,syf().boya);}
void baslik(const char*s,int sag=-1){
 dolgu(0,0,240,320,ZEMIN);
 simge(8,10,K_SOL,mint);yazi(32,10,s,F2,BEYAZ,170);
 if(sag>=0)simge(212,10,sag,mint);
}
// Kisa bildirim balonu
void evBoya();
char bildirim[40]={};uint32_t bildirimSon=0;
void bildirimBoya(){
 int w=min(228,genislik(bildirim,F2)+28);kutu(120-w/2,272,w,34,17,renk(235,240,250));yaziOrta(120,280,bildirim,F2,SIYAH,w-16);
}
void bildir(const char*s){
 strncpy(bildirim,s,39);bildirim[39]=0;bildirimSon=millis()+1700;
 if(page>=Cekmece&&syf().boya)ui::ciz(0,268,240,42,[]{syf().boya();bildirimBoya();});
 else ui::ciz(0,268,240,42,[]{if(page==Home)evBoya();else dolgu(0,0,240,320,bg);bildirimBoya();});
}
// Liste: sirali satirlar, kaydirma, secim
namespace lis {
struct Satir{char ust[48],alt[48];int simge=-1;uint16_t renk=MAVI;int isaret=-1;};     // isaret: 0/1 anahtar, 2 ok
int adet=0,sec=0,bas=0,gor=6;bool odak=false;const char*bos="Bo\376";const char*bos2="";
void(*doldur)(int,Satir&)=nullptr;
constexpr int BOY=44,UST=42;
void sinirla(){sec=adet?constrain(sec,0,adet-1):0;bas=constrain(bas,0,max(0,adet-gor));}
void kur(int n,void(*f)(int,Satir&),const char*b="Bo\376",const char*b2=""){adet=n;doldur=f;sec=bas=0;bos=b;bos2=b2;gor=6;}
void boya(){
 if(!adet){yaziOrta(120,140,bos,F2,SOLUK,228);yaziOrta(120,166,bos2,F1,SOLUK,232);return;}
 for(int i=0;i<gor&&bas+i<adet;i++){
  int y=UST+i*BOY;if(!gorunur(0,y,240,BOY))continue;
  Satir s;s.ust[0]=s.alt[0]=0;doldur(bas+i,s);
  bool o=odak&&bas+i==sec;
  kutu(6,y+2,adet>gor?222:228,BOY-4,10,o?KART2:KART);
  if(o)kutu(6,y+8,3,BOY-16,1,mint);
  int x=16;
  if(s.simge>=0){kutu(14,y+8,28,28,8,s.renk);simge(18,y+12,s.simge,BEYAZ);x=50;}
  int en=(s.isaret>=0?180:216)-x;
  if(s.alt[0]){yazi(x,y+5,s.ust,F2,BEYAZ,en);yazi(x,y+24,s.alt,F1,SOLUK,en);}
  else yazi(x,y+13,s.ust,F2,BEYAZ,en);
  if(s.isaret==2)simge(202,y+12,K_SAG,SOLUK);else if(s.isaret>=0)anahtar(186,y+11,s.isaret==1,mint);
 }
 if(adet>gor){int h=gor*BOY-4,b=max(18,h*gor/adet);kutu(232,UST+2,4,h,2,KART);kutu(232,UST+2+(h-b)*bas/max(1,adet-gor),4,b,2,SOLUK);}
}
void ciz(){yenile(0,UST,240,gor*BOY);}
int bul(Point p){if(p.y<UST||p.y>=UST+gor*BOY)return -1;int i=bas+(p.y-UST)/BOY;return i<adet?i:-1;}
void joy(int dy){
 if(!adet||!dy)return;odak=true;int e=sec,b=bas;sec=wrap(sec+dy,adet);
 if(sec<bas)bas=sec;if(sec>=bas+gor)bas=sec-gor+1;
 if(b!=bas)ciz();else{yenile(0,UST+(e-bas)*BOY,240,BOY);yenile(0,UST+(sec-bas)*BOY,240,BOY);}
}
void kay(int dy){int b=bas;bas-=dy/BOY+(abs(dy)%BOY>14?(dy>0?1:-1):0);sinirla();if(sec<bas||sec>=bas+gor)sec=bas;if(b!=bas)ciz();}
}
