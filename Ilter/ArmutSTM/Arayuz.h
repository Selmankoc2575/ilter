#pragma once
#include "Dil.h"
// Bantli cizim: ekranin her bandi once bellekte tamamlanir, sonra tek seferde yollanir.
// Boylece titreme olmaz, saydamlik ve duvar kagidi ustune yazi mumkun olur.
namespace ui {
#include "Gorsel.h"
constexpr int BANT=20;
uint16_t tampon[240*BANT];
int bx,by,bw,bh;                 // cizilen bandin ekrandaki yeri
int kx0,ky0,kx1,ky1;             // kirpma siniri
constexpr uint16_t renk(uint8_t r,uint8_t g,uint8_t b){return uint16_t((r>>3)<<11|(g>>2)<<5|b>>3);}
constexpr uint16_t BEYAZ=0xFFFF,SIYAH=0,ZEMIN=renk(10,14,24),KART=renk(28,35,52),KART2=renk(42,51,74),SOLUK=renk(150,162,186),KIRMIZI=renk(240,72,80),YESIL=renk(52,199,120),TURUNCU=renk(255,159,40),MAVI=renk(56,132,255);
inline uint16_t kar(uint16_t alt,uint16_t ust,int a){          // a: 0-32
 uint32_t x=(alt|uint32_t(alt)<<16)&0x07E0F81F,y=(ust|uint32_t(ust)<<16)&0x07E0F81F;
 x=(x+(((y-x)*a)>>5))&0x07E0F81F;return uint16_t(x|x>>16);
}
inline bool gorunur(int x,int y,int w,int h){return x<kx1&&y<ky1&&x+w>kx0&&y+h>ky0;}
inline uint16_t* nokta(int x,int y){return tampon+(y-by)*bw+x-bx;}
void dolgu(int x,int y,int w,int h,uint16_t c,int a=32){
 int x0=max(x,kx0),y0=max(y,ky0),x1=min(x+w,kx1),y1=min(y+h,ky1);
 for(int j=y0;j<y1;j++){uint16_t*p=nokta(x0,j);if(a>=32)for(int i=x0;i<x1;i++)*p++=c;else for(int i=x0;i<x1;i++,p++)*p=kar(*p,c,a);}
}
// Yuvarlak koseli kutu, kenarlari yumusatilmis
void kutu(int x,int y,int w,int h,int r,uint16_t c,int a=32,uint16_t c2=0,bool gecis=false){
 if(!gorunur(x,y,w,h))return;
 r=min(r,min(w,h)/2);
 int y0=max(y,ky0),y1=min(y+h,ky1);
 for(int j=y0;j<y1;j++){
  uint16_t cc=gecis?kar(c,c2,(j-y)*32/h):c;
  int dy=j<y+r?y+r-1-j:j>=y+h-r?j-(y+h-r):-1;
  if(dy<0){dolgu(x,j,w,1,cc,a);continue;}
  float gx=r*r-(dy+.5f)*(dy+.5f);gx=gx>0?sqrtf(gx):0;
  int tam=int(gx),kes=int((gx-tam)*32);int sol=x+r-tam;
  dolgu(sol,j,w-2*(r-tam),1,cc,a);
  if(kes){dolgu(sol-1,j,1,1,cc,kes*a/32);dolgu(x+w-r+tam,j,1,1,cc,kes*a/32);}
 }
}
void daire(int cx,int cy,int r,uint16_t c,int a=32){kutu(cx-r,cy-r,2*r,2*r,r,c,a);}
// Halka dilimi: bas ve son derece, 0 = ust, saat yonu
void halka(int cx,int cy,int r,int kalin,int bas,int son,uint16_t c,int a=32){
 if(!gorunur(cx-r,cy-r,2*r+1,2*r+1))return;
 int ic=r-kalin;
 for(int j=max(cy-r,ky0);j<min(cy+r+1,ky1);j++)for(int i=max(cx-r,kx0);i<min(cx+r+1,kx1);i++){
  int dx=i-cx,dy=j-cy,m=dx*dx+dy*dy;
  if(m>(r+1)*(r+1)||m<(ic-1)*(ic-1))continue;
  if(son-bas<360){float d=atan2f(dx,-dy)*57.29578f;if(d<0)d+=360;float b=fmodf(d-bas+720,360);if(b>son-bas)continue;}
  float u=sqrtf(m);float k=min(r+.5f-u,u-ic+.5f);if(k<=0)continue;
  uint16_t*p=nokta(i,j);*p=kar(*p,c,k>=1?a:int(k*a));
 }
}
void maske(int x,int y,int w,int h,const uint8_t*v,uint16_t c,int a=32){
 if(!gorunur(x,y,w,h))return;
 int x0=max(x,kx0),x1=min(x+w,kx1);
 for(int j=max(y,ky0);j<min(y+h,ky1);j++){
  uint32_t k=uint32_t(j-y)*w+x0-x;uint16_t*p=nokta(x0,j);
  for(int i=x0;i<x1;i++,k++,p++){int m=(k&1)?v[k>>1]&15:v[k>>1]>>4;if(m)*p=kar(*p,c,m==15?a:(m*a*2+15)/30);}
 }
}
void maske2(int x,int y,int w,int h,const uint8_t*v,uint16_t c,int a=32){      // dil paketindeki 2 bitlik harf
 if(!gorunur(x,y,w,h))return;
 int x0=max(x,kx0),x1=min(x+w,kx1);
 for(int j=max(y,ky0);j<min(y+h,ky1);j++){
  uint32_t k=uint32_t(j-y)*w+x0-x;uint16_t*p=nokta(x0,j);
  for(int i=x0;i<x1;i++,k++,p++){int m=v[k>>2]>>(6-2*(k&3))&3;if(m)*p=kar(*p,c,m==3?a:m*a/3);}
 }
}
int harfNo(uint8_t c){
 if(c>=32&&c<127)return c-32;
 for(int i=0;i<EK_HARF;i++)if(ekHarf[i]==c)return 95+i;
 // Fontta olmayan aksanli harf yerine duz hali
 if(c>=0xC0)return "AAAAAAACEEEEIIIIGNOOOOOxOUUUUISsaaaaaaaceeeeiiiignooooo-ouuuuisy"[c-0xC0]-32;
 return '?'-32;
}
inline int punto(const Font&f){return &f==&F3?2:&f==&F2?1:0;}
int harfAdim(const char*s,const Font&f){dil::Glif g;return dil::kod(s)?(dil::glif(s,punto(f),g)?g.adim:0):f.tab[harfNo(uint8_t(*s))].adim;}
// "Ham" olanlar yaziyi cevirmeden kullanir
int genislikHam(const char*s,const Font&f){
 int w=0;bool rakam=&f==&FS||&f==&FM;
 for(;*s;s+=dil::boyu(s))w+=rakam?f.tab[*s==' '?10:*s-'0'].adim:harfAdim(s,f);
 return w;
}
int genislik(const char*s,const Font&f){return genislikHam(&f==&FS||&f==&FM?s:T(s),f);}
// Satirin ust kenarindan yazar; en asilirsa ... ile keser
void yaziHam(int x,int y,const char*s,const Font&f,uint16_t c,int en=240,int a=32){
 if(!gorunur(0,y-4,240,f.boy+8))return;
 bool rakam=&f==&FS||&f==&FM;int son=999;
 if(!rakam&&genislikHam(s,f)>en){int nk=genislikHam("\205",f);son=0;int w=0;while(s[son]){int k=harfAdim(s+son,f);if(w+k+nk>en)break;w+=k;son+=dil::boyu(s+son);}}
 for(int i=0;s[i]||i==son;i++){
  bool uc=i==son;
  if(!uc&&dil::kod(s+i)){dil::Glif g;if(dil::glif(s+i,punto(f),g)){if(g.w)maske2(x+g.x,y+g.y,g.w,g.h,g.v,c,a);x+=g.adim;}if(s[i+1])i++;continue;}
  const Harf&h=f.tab[rakam?(s[i]==' '?10:s[i]-'0'):harfNo(uc?0x85:uint8_t(s[i]))];
  if(h.w)maske(x+h.x,y+h.y,h.w,h.h,f.veri+h.yer,c,a);
  x+=h.adim;if(uc)break;
 }
}
void yazi(int x,int y,const char*s,const Font&f,uint16_t c,int en=240,int a=32){if(gorunur(0,y-4,240,f.boy+8))yaziHam(x,y,&f==&FS||&f==&FM?s:T(s),f,c,en,a);}
void yaziOrta(int cx,int y,const char*s,const Font&f,uint16_t c,int en=240,int a=32){if(!gorunur(0,y-4,240,f.boy+8))return;s=T(s);int w=min(en,genislikHam(s,f));yaziHam(cx-w/2,y,s,f,c,en,a);}
void yaziSag(int x,int y,const char*s,const Font&f,uint16_t c,int en=240,int a=32){if(!gorunur(0,y-4,240,f.boy+8))return;s=T(s);int w=min(en,genislikHam(s,f));yaziHam(x-w,y,s,f,c,en,a);}
void simge(int x,int y,int no,uint16_t c,int a=32){maske(x,y,20,20,simgeK+200*no,c,a);}
void simgeBuyuk(int x,int y,int no,uint16_t c,int a=32){maske(x,y,26,26,simgeB+338*no,c,a);}
// Birimi cagirana birakilan ucgen (ok ucu, isaret)
void ucgen(float x0,float y0,float x1,float y1,float x2,float y2,uint16_t c){
 int mx=int(min(x0,min(x1,x2))),Mx=int(max(x0,max(x1,x2)))+1,my=int(min(y0,min(y1,y2))),My=int(max(y0,max(y1,y2)))+1;
 if(!gorunur(mx,my,Mx-mx,My-my))return;
 float al=(x1-x0)*(y2-y0)-(x2-x0)*(y1-y0);if(fabsf(al)<1)return;float s=al>0?1:-1;
 auto kenar=[&](float ax,float ay,float bx_,float by_,float px,float py){float L=hypotf(bx_-ax,by_-ay);return s*((bx_-ax)*(py-ay)-(by_-ay)*(px-ax))/L;};
 for(int j=max(my,ky0);j<min(My,ky1);j++)for(int i=max(mx,kx0);i<min(Mx,kx1);i++){
  float px=i+.5f,py=j+.5f,d=min(kenar(x0,y0,x1,y1,px,py),min(kenar(x1,y1,x2,y2,px,py),kenar(x2,y2,x0,y0,px,py)))+.5f;
  if(d>0){uint16_t*p=nokta(i,j);*p=kar(*p,c,d>=1?32:int(d*32));}
 }
}
void cizgi(float x0,float y0,float x1,float y1,float kalin,uint16_t c){
 float L=hypotf(x1-x0,y1-y0);if(L<.5f)return;float nx=-(y1-y0)/L*kalin/2,ny=(x1-x0)/L*kalin/2;
 ucgen(x0+nx,y0+ny,x1+nx,y1+ny,x1-nx,y1-ny,c);ucgen(x0+nx,y0+ny,x1-nx,y1-ny,x0-nx,y0-ny,c);
}
// Bolgeyi bant bant cizdirir
template<class F> void ciz(int x,int y,int w,int h,F f){
 if(x<0){w+=x;x=0;}if(y<0){h+=y;y=0;}if(x+w>240)w=240-x;if(y+h>320)h=320-y;
 if(w<=0||h<=0)return;
 for(int j=0;j<h;j+=BANT){
  bx=kx0=x;by=ky0=y+j;bw=w;bh=min(BANT,h-j);kx1=x+w;ky1=by+bh;
  f();
  for(int i=0,n=bw*bh;i<n;i++)tampon[i]=__builtin_bswap16(tampon[i]);
  beginPixels(x,by,w,bh);hiz::gonder((const uint8_t*)tampon,uint32_t(bw)*bh*2);endPixels();
 }
}
// Ortak parcalar
void dugme(int x,int y,int w,int h,const char*s,bool secili,uint16_t vurgu,uint16_t zemin=KART){
 bool k=genislik(s,F2)>w-8;kutu(x,y,w,h,10,secili?vurgu:zemin);yaziOrta(x+w/2,y+h/2-(k?7:9),s,k?F1:F2,secili?SIYAH:BEYAZ,w-6);
}
void anahtar(int x,int y,bool acik,uint16_t vurgu){
 kutu(x,y,38,22,11,acik?vurgu:KART2);daire(acik?x+27:x+11,y+11,8,BEYAZ);
}
void surgu(int x,int y,int w,int deger,int en,uint16_t c){       // deger/en
 kutu(x,y,w,6,3,KART2);int d=en?int(int64_t(w)*deger/en):0;d=constrain(d,0,w);if(d>=6)kutu(x,y,d,6,3,c);daire(x+d,y+3,6,BEYAZ);
}
// Eski ekranlarin (printAt) yazisi, Turkce disindaki dillerde bu yazi tipleriyle cizilir. b: buyutme
void eskiYaz(int x,int y,int en,const char*s,uint16_t c,uint16_t z,int b=1,bool orta=false){
 s=T(s);const Font&f=b>1?(genislikHam(s,F3)<=en?F3:F2):genislikHam(s,F2)<=en?F2:F1;
 ciz(x,y-1,en,16*b+2,[&]{dolgu(0,0,240,320,z);int w=min(en,genislikHam(s,f));yaziHam(orta?x+(en-w)/2:x,y+(16*b-f.boy)/2,s,f,c,en);});
}
bool eskiMi(int x,int y,const char*s,uint16_t c,uint16_t z,int b){       // true: burada cizildi
 if(!dil::acik()||b>2)return false;
 if(*s&&x>=0&&x<240&&y>=0)eskiYaz(x,y,min(240-x,max(8*b*int(strlen(s)),genislik(s,b>1?F3:F2)+1)),s,c,z,b);
 return true;
}
}
