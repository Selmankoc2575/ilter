// Fransizca, Rusca, Cince ve Hintceye ceviri. Turkce giris once Translate.h ile Ingilizceye cevrilir.
// Sira: hazir cumle, kalip cumle, kelime kelime. Sonuc harfleriyle birlikte resim olarak doner; Nucleo'nun yazi tipi bilmesi gerekmez.
#include "CeviriVeri.h"
namespace cokdil {
constexpr int ENI=216,SATIR=26,BAYT=ENI/4,COK=300;
struct Yazi{uint16_t h[COK];int n=0;bool kelime=false;
  void ek(uint16_t c){if(n<COK&&!(c==0&&(!n||h[n-1]==0)))h[n++]=c;}
  void ek(const uint16_t*p){for(int i=1;i<=p[0];i++)ek(p[i]);}
  void ascii(const char*s){for(;*s;s++)if(*s>=32&&*s<127)ek(*s-32);}
};
uint32_t fnv(const char*s){uint32_t h=2166136261u;for(;*s;s++)h=(h^uint8_t(*s))*16777619u;return h;}
int ara(const char*s){uint32_t h=fnv(s);int a=0,b=KAYIT;while(a<b){int m=(a+b)/2;if(ozet[m]<h)a=m+1;else b=m;}return a<KAYIT&&ozet[a]==h?a:-1;}
// kelimeyi, cekimliyse yalin halini sozlukte arar
int araKok(const char*s){
  int i=ara(s);if(i>=0)return i;ceviri::Kayit r;char b;
  if(ceviri::ingCogul(s,r)&&(i=ara(r.en))>=0)return i;
  if(ceviri::ingKok(s,r,b)&&(i=ara(r.en))>=0)return i;
  return -1;
}
bool atla(const char*w){return ceviri::var(w,"|a|an|the|do|does|did|'s|");}
void kelimeler(const Dil&d,int dn,const ceviri::Kelimeler&k,int bas,Yazi&o){
  int parca=0;
  for(int i=bas;i<k.n;){
    if(atla(k.w[i].s)||(dn==1&&ceviri::var(k.w[i].s,"|am|is|are|"))){i++;continue;}
    int u=min(5,k.n-i),y=-1;for(;u>0&&y<0;u--)y=u>1?ara(k.birlesik(i,u).s):araKok(k.w[i].s);u++;
    if(o.n&&dn!=2)o.ek(uint16_t(0));
    if(y>=0)o.ek(d.metin+d.yer[y]);
    else{if(dn==2&&o.n)o.ek(uint16_t(0));char t[64];strlcpy(t,k.w[i].s,sizeof t);if(t[0]>='a'&&t[0]<='z')t[0]-=32;o.ascii(t);u=1;}      // bilinmeyen: ozel isim say
    i+=u;parca++;
  }
  if(parca>1)o.kelime=true;
}
void cumle(int dn,const char*s,char isaret,Yazi&o){
  const Dil&d=diller[dn];ceviri::Kelimeler k;ceviri::parcala(s,k,true);if(!k.n)return;
  bool lutfen=k.n>1&&ceviri::es(k.w[k.n-1].s,"please")&&ara(k.birlesik(0,k.n).s)<0;if(lutfen)k.n--;
  if(o.n)o.ek(uint16_t(0));const int bas=o.n;
  int y=ara(k.birlesik(0,min(k.n,12)).s);if(k.n>12)y=-1;
  if(y>=0)o.ek(d.metin+d.yer[y]);
  else{
    int b=-1,kn=0;
    for(int i=0;i<KALIP&&b<0;i++){ceviri::Kelimeler q;ceviri::parcala(kalip[i],q,false);if(q.n>=k.n)continue;bool ayni=true;for(int j=0;j<q.n&&ayni;j++)ayni=ceviri::es(q.w[j].s,k.w[j].s);if(ayni){b=i;kn=q.n;}}
    if(b<0)kelimeler(d,dn,k,0,o);
    else{
      const uint16_t*p=d.metin+d.kyer[b];
      for(int i=1;i<=p[0];i++)if(p[i]!=65535)o.ek(p[i]);else{Yazi*ic=new Yazi;kelimeler(d,dn,k,kn,*ic);for(int j=0;j<ic->n;j++)o.ek(ic->h[j]);o.kelime|=ic->kelime;delete ic;}
    }
  }
  if(lutfen){o.ascii(dn==2?" ":", ");int l=ara("please");if(l>=0)o.ek(d.metin+d.yer[l]);}
  if(dn<2&&o.n>bas&&d.buyuk[o.h[bas]]&&(!bas||o.h[bas-1]!=0||(bas>1&&o.h[bas-2]!=','-32)))o.h[bas]=d.buyuk[o.h[bas]];
  // cumle sonundaki isaret, ceviride zaten yoksa eklenir
  while(o.n>bas&&o.h[o.n-1]==0)o.n--;
  bool var=false;if(isaret=='?')for(int i=bas;i<o.n;i++)var|=o.h[i]=='?'-32;
  if(isaret&&!var){if(isaret=='?'&&!dn)o.ek(uint16_t(0));o.ek(uint16_t(isaret-32));}
}
void cevir(int dn,const char*en,Yazi&o){
  char p[200];int n=0;
  for(const char*s=en;;s++){
    char c=*s;if(!c||strchr(".,!?;:",c)){while(n&&p[n-1]==' ')n--;p[n]=0;if(n)cumle(dn,p,c,o);n=0;if(!c)return;continue;}
    uint8_t u=c;const char*tr="\347c\360g\375i\366o\376s\374u\307c\320g\335i\326o\336s\334u\342a\356i\373u";char h=ceviri::kucuk(c,true);
    if(u>=128){h=0;for(const char*q=tr;*q;q+=2)if(uint8_t(*q)==u)h=q[1];}
    if(h&&!(h==' '&&!n)&&n<199)p[n++]=h;
  }
}
struct Harf{const uint8_t*v;int w,h,x,y,a;};
Harf harf(const Dil&d,int i){const uint8_t*p=d.harf+d.gyer[i];uint32_t b=p[0]|p[1]<<8|p[2]<<16|uint32_t(p[3])<<24;return {p+4,int(b&63),int(b>>6&31),int(b>>11&31)-4,int(b>>16&31)-4,int(b>>21&63)};}
// satir no'yu 2 bit gri resme cizer, toplam satir sayisini doner
int ciz(int dn,const Yazi&o,int no,uint8_t*r){
  const Dil&d=diller[dn];int i=0,sat=0;memset(r,0,BAYT*SATIR);
  while(i<o.n){
    int w=0,j=i,son=i;while(j<o.n){int a=harf(d,o.h[j]).a;if(w+a>ENI&&j>i&&o.h[j])break;w+=a;j++;if(o.h[j-1]==0||(dn==2&&(j>=o.n||(o.h[j]>=95||!o.h[j]))))son=j;}
    if(j<o.n&&son>i)j=son;
    if(sat==no){int x=0;for(int k=i;k<j;k++){Harf h=harf(d,o.h[k]);
      for(int b=0;b<h.h;b++)for(int a=0;a<h.w;a++){int z=b*h.w+a,g=h.v[z>>2]>>(6-2*(z&3))&3,X=x+h.x+a,Y=h.y+b;if(!g||X<0||X>=ENI||Y<0||Y>=SATIR)continue;
        uint8_t&t=r[Y*BAYT+X/4];int s=6-2*(X&3);if((t>>s&3)<g)t=(t&~(3<<s))|g<<s;}
      x+=h.a;}}
    sat++;i=j;while(i<o.n&&!o.h[i])i++;
  }
  return sat;
}
}
static uint8_t cevirDil(const cw::Frame&q,cw::Frame&a){
  int gir=q.offset&255,cik=(q.offset>>8&255)-2,no=q.offset>>16&255;if(cik<0||cik>3||gir>1)return 5;
  static cokdil::Yazi o;static char son[64];static int sonDil=-1;
  char g[64];int n=q.len>63?63:q.len;memcpy(g,q.payload,n);g[n]=0;
  if(sonDil!=gir*8+cik||strcmp(son,g)){                 // ayni metnin sonraki satirlari icin yeniden cevirme
    strcpy(son,g);sonDil=gir*8+cik;o.n=0;o.kelime=false;
    if(gir)cokdil::cevir(cik,g,o);else{ceviri::C c;ceviri::cevir(g,false,c);cokdil::cevir(cik,c.s,o);}
  }
  a.len=cokdil::BAYT*cokdil::SATIR;int s=cokdil::ciz(cik,o,no,a.payload);a.offset=uint32_t(s)<<16|o.kelime;return 0;
}
