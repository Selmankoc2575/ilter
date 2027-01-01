// QR kod uretici: bayt kipi, L duzeltme, surum 1-10. ISO/IEC 18004 algoritmasi.
namespace qr {
constexpr int QR_ALAN=410;
const uint8_t eccS[]={0,7,10,15,20,26,18,20,24,30,18},blokS[]={0,1,1,1,1,1,2,2,2,2,4};
int hamModul(int v){int r=(16*v+128)*v+64;if(v>=2){int n=v/7+2;r-=(25*n-10)*n-55;if(v>=7)r-=36;}return r;}
int veriKod(int v){return hamModul(v)/8-eccS[v]*blokS[v];}
uint8_t carp(uint8_t a,uint8_t b){int z=0;for(int i=7;i>=0;i--){z=(z<<1)^((z>>7)*0x11D);z^=((b>>i)&1)*a;}return z;}
uint8_t *K;uint8_t *islev;int N;
bool al(const uint8_t*p,int x,int y){int i=y*N+x;return p[i>>3]>>(i&7)&1;}
void koy(uint8_t*p,int x,int y,bool d){int i=y*N+x;if(d)p[i>>3]|=1<<(i&7);else p[i>>3]&=~(1<<(i&7));}
void sabit(int x,int y,bool d){if(x<0||y<0||x>=N||y>=N)return;koy(K,x,y,d);koy(islev,x,y,true);}
void bicim(int maske){
 int d=1<<3|maske,r=d;for(int i=0;i<10;i++)r=(r<<1)^((r>>9)*0x537);int b=(d<<10|r)^0x5412;
 auto g=[&](int i){return bool(b>>i&1);};
 for(int i=0;i<=5;i++)sabit(8,i,g(i));sabit(8,7,g(6));sabit(8,8,g(7));sabit(7,8,g(8));for(int i=9;i<15;i++)sabit(14-i,8,g(i));
 for(int i=0;i<8;i++)sabit(N-1-i,8,g(i));for(int i=8;i<15;i++)sabit(8,N-15+i,g(i));sabit(8,N-8,true);
}
bool maskeli(int m,int x,int y){
 switch(m){case 0:return (x+y)%2==0;case 1:return y%2==0;case 2:return x%3==0;case 3:return (x+y)%3==0;case 4:return (x/3+y/2)%2==0;case 5:return x*y%2+x*y%3==0;case 6:return (x*y%2+x*y%3)%2==0;}
 return ((x+y)%2+x*y%3)%2==0;
}
void uygula(int m){for(int y=0;y<N;y++)for(int x=0;x<N;x++)if(!al(islev,x,y)&&maskeli(m,x,y))koy(K,x,y,!al(K,x,y));}
long ceza(){
 long c=0;int kara=0;
 for(int e=0;e<2;e++)for(int a=0;a<N;a++){int k=0;bool o=false;int g=0;for(int b=0;b<N;b++){bool d=e?al(K,a,b):al(K,b,a);if(b&&d==o){k++;if(k==5)c+=3;else if(k>5)c++;}else{o=d;k=1;}g=(g<<1|d)&0x7FF;if(b>=10&&(g==0x5D0||g==0x05D))c+=40;if(!e)kara+=d;}}
 for(int y=0;y<N-1;y++)for(int x=0;x<N-1;x++){bool d=al(K,x,y);if(d==al(K,x+1,y)&&d==al(K,x,y+1)&&d==al(K,x+1,y+1))c+=3;}
 return c+labs(kara*20L-N*N*10L)/(N*N)*10;
}
int qrUret(const uint8_t*v,int n,uint8_t*cikis){
 int s=1;while(s<=10&&(n*8+4+(s<10?8:16)+7)/8>veriKod(s))s++;if(s>10)return 0;
 uint8_t *kod=workArea,*son=workArea+400,*isl=workArea+800;      // toplam < 1300 bayt
 memset(workArea,0,1300);N=17+4*s;K=cikis;islev=isl;memset(cikis,0,QR_ALAN);
 int bit=0,dk=veriKod(s);auto ekle=[&](uint32_t d,int k){for(int i=k-1;i>=0;i--,bit++)if(d>>i&1)kod[bit>>3]|=128>>(bit&7);};
 ekle(4,4);ekle(n,s<10?8:16);for(int i=0;i<n;i++)ekle(v[i],8);
 bit=min(bit+4,dk*8);bit=(bit+7)/8*8;for(int p=0xEC;bit<dk*8;p^=0xEC^0x11)ekle(p,8);
 // Reed-Solomon ve serpistirme
 int bl=blokS[s],ec=eccS[s],ham=hamModul(s)/8,kisaB=bl-ham%bl,kisa=ham/bl-ec;uint8_t bolen[30]={},kok=1;bolen[ec-1]=1;
 for(int i=0;i<ec;i++){for(int j=0;j<ec;j++){bolen[j]=carp(bolen[j],kok);if(j+1<ec)bolen[j]^=bolen[j+1];}kok=carp(kok,2);}
 int bas=0;for(int b=0;b<bl;b++){
  int u=kisa+(b>=kisaB);uint8_t kal[30]={};
  for(int i=0;i<u;i++){uint8_t f=kod[bas+i]^kal[0];memmove(kal,kal+1,ec-1);kal[ec-1]=0;for(int j=0;j<ec;j++)kal[j]^=carp(bolen[j],f);
   int yer=i<kisa?i*bl+b:kisa*bl+b-kisaB;son[yer]=kod[bas+i];}
  for(int j=0;j<ec;j++)son[dk+j*bl+b]=kal[j];bas+=u;
 }
 // Sabit desenler
 for(int i=0;i<N;i++){sabit(6,i,i%2==0);sabit(i,6,i%2==0);}
 for(int k=0;k<3;k++){int cx=k==1?N-4:3,cy=k==2?N-4:3;for(int y=-4;y<=4;y++)for(int x=-4;x<=4;x++){int u=max(abs(x),abs(y));sabit(cx+x,cy+y,u!=2&&u!=4);}}
 if(s>1){int a=s/7+2,ad=(s*8+a*3+5)/(a*4-4)*2,p[3];p[0]=6;for(int i=a-1,q=N-7;i>=1;i--,q-=ad)p[i]=q;
  for(int i=0;i<a;i++)for(int j=0;j<a;j++){if((!i&&!j)||(!i&&j==a-1)||(i==a-1&&!j))continue;for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)sabit(p[i]+x,p[j]+y,max(abs(x),abs(y))!=1);}}
 bicim(0);
 if(s>=7){int r=s;for(int i=0;i<12;i++)r=(r<<1)^((r>>11)*0x1F25);long b=long(s)<<12|r;for(int i=0;i<18;i++){bool d=b>>i&1;int x=N-11+i%3,y=i/3;sabit(x,y,d);sabit(y,x,d);}}
 int i=0;for(int sg=N-1;sg>=1;sg-=2){if(sg==6)sg=5;for(int d=0;d<N;d++)for(int j=0;j<2;j++){int x=sg-j;bool yuk=((sg+1)&2)==0;int y=yuk?N-1-d:d;if(!al(islev,x,y)&&i<ham*8){koy(K,x,y,son[i>>3]>>(7-(i&7))&1);i++;}}}
 int en=0;long az=0x7FFFFFFF;for(int m=0;m<8;m++){uygula(m);bicim(m);long c=ceza();if(c<az){az=c;en=m;}uygula(m);}
 uygula(en);bicim(en);return N;
}
}
