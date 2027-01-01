#pragma once
// Iki ya da daha cok cihaz arasinda internetsiz, sifreli mesaj ve ses (ESP-NOW yayini).
// Ayni "oda sifresi"ni yazan cihazlar birbirini duyar. Paket: "IL" 5 + nonce 24 + ozet 16 + sifreli govde.
#include <string.h>
#include <stdlib.h>
#include "WireFormat.h"
#include "monocypher.h"
void telsizHavaya(const uint8_t*p,int n);               // paketi yayinlar (platform saglar)
void telsizRastgele(uint8_t*p,int n);
void telsizSesGeldi(const int16_t*p,int n,bool son);    // 12 kHz, son: konusma bitti
namespace telsiz {
constexpr int UST=26,EK=43,SESORNEK=320;
struct Kisi{uint32_t kim,an;char ad[14];int32_t en,boy;int8_t rssi;};
Kisi kisi[8];
static uint8_t anahtar[32];static bool hazir=false;
static uint32_t kimlik=0;static char benAd[14]="";
static int32_t benEn=cw::KONUM_YOK,benBoy=cw::KONUM_YOK;
struct Giden{bool dolu;uint8_t deneme;uint8_t hop;uint32_t no,sonra;int n;uint8_t p[UST+134];}giden[6];
struct Aktar{bool dolu;uint32_t an;int n;uint8_t p[UST+134];}aktar[4];
static cw::Msj gelen[16];static volatile uint32_t gelenSon=0;
static uint32_t gKim[48],gNo[48];static int gI=0;
// WiFi gorevinden gelen ham paketler: tek yazan, tek okuyan
struct Ham{uint8_t n;int8_t rssi;uint8_t p[250];};static Ham ham[24];static volatile uint8_t hY=0,hO=0;
static uint32_t isaretAn=0,konusanKim=0,konusanAn=0;static char konusanAd[14]="";
static uint8_t sesSira=0;static int32_t adT=0;static int adI=0;
static uint32_t rasg(){uint32_t v;telsizRastgele((uint8_t*)&v,4);return v;}
static void adKoy(char*o,const char*s,int n){strncpy(o,s,n-1);o[n-1]=0;}
static bool kur(const char*ad,const char*oda,uint32_t kim){
  adKoy(benAd,ad,14);kimlik=kim?kim:1;hazir=false;
  void*is=malloc(48*1024);if(!is)return false;
  static const uint8_t tuz[16]={'I','l','t','e','r',' ','o','d','a','s','i',' ','v','5',0,0};
  crypto_argon2_config c;c.algorithm=CRYPTO_ARGON2_ID;c.nb_blocks=48;c.nb_passes=3;c.nb_lanes=1;
  crypto_argon2_inputs g;g.pass=(const uint8_t*)oda;g.salt=tuz;g.pass_size=strlen(oda);g.salt_size=16;
  crypto_argon2(anahtar,32,is,c,g,crypto_argon2_no_extras);free(is);
  memset(giden,0,sizeof giden);memset(aktar,0,sizeof aktar);memset(kisi,0,sizeof kisi);hO=hY;isaretAn=0;konusanKim=0;
  return hazir=true;
}
static void kapat(){hazir=false;crypto_wipe(anahtar,32);}
static int bas(uint8_t*p,uint8_t tur,uint8_t hop,uint32_t no){
  p[0]=tur;p[1]=hop;p[2]=p[3]=0;memcpy(p+4,&kimlik,4);memcpy(p+8,&no,4);memcpy(p+12,benAd,14);return UST;
}
static void yayinla(const uint8_t*p,int n){
  uint8_t t[250];if(!hazir||n+EK>250)return;
  t[0]='I';t[1]='L';t[2]=5;telsizRastgele(t+3,24);
  crypto_aead_lock(t+EK,t+27,anahtar,t+3,t,3,p,n);telsizHavaya(t,n+EK);
}
static bool gorulduMu(uint32_t kim,uint32_t no){
  for(int i=0;i<48;i++)if(gNo[i]==no&&gKim[i]==kim)return true;
  gKim[gI]=kim;gNo[gI]=no;gI=(gI+1)%48;return false;
}
static void bildirKayit(cw::Msj&m){m.sira=gelenSon+1;gelen[(m.sira-1)%16]=m;gelenSon=m.sira;}
static Kisi* kisiBul(uint32_t kim,bool ac){
  Kisi*e=&kisi[0];for(auto&k:kisi){if(k.kim==kim)return &k;if(!k.kim){if(e->kim)e=&k;}else if(e->kim&&k.an<e->an)e=&k;}
  if(!ac)return nullptr;memset(e,0,sizeof *e);e->kim=kim;e->en=e->boy=cw::KONUM_YOK;return e;
}
// Yazi ya da SOS. no cihazda uretilir ki cevap eslessin.
static bool yolla(uint8_t tur,uint32_t no,int32_t en,int32_t boy,const char*s){
  if(!hazir)return false;
  for(auto&g:giden)if(!g.dolu){
    int n=bas(g.p,tur,2,no),L=strlen(s);if(L>121)L=121;
    memcpy(g.p+n,&en,4);memcpy(g.p+n+4,&boy,4);memcpy(g.p+n+8,s,L);g.n=n+8+L;
    g.deneme=0;g.sonra=0;g.no=no;gorulduMu(kimlik,no);g.dolu=true;return true;
  }
  return false;
}
static void hamGeldi(const uint8_t*p,int n,int rssi){    // WiFi gorevi cagirir
  uint8_t y=hY,s=(y+1)%24;if(!hazir||s==hO||n<EK+UST||n>250||p[0]!='I'||p[1]!='L'||p[2]!=5)return;
  ham[y].n=n;ham[y].rssi=rssi;memcpy(ham[y].p,p,n);__sync_synchronize();hY=s;
}
// ---- IMA ADPCM, 4 bit
static const int16_t ADIM[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
static const int8_t KAY[8]={-1,-1,-1,-1,2,4,6,8};
static int32_t adCoz(uint8_t k,int32_t&t,int&i){
  int a=ADIM[i],d=a>>3;if(k&4)d+=a;if(k&2)d+=a>>1;if(k&1)d+=a>>2;t+=(k&8)?-d:d;
  t=t<-32768?-32768:t>32767?32767:t;i+=KAY[k&7];i=i<0?0:i>88?88:i;return t;
}
static uint8_t adKod(int32_t x,int32_t&t,int&i){
  int32_t f=x-t;uint8_t k=0;if(f<0){k=8;f=-f;}int a=ADIM[i];
  if(f>=a){k|=4;f-=a;}if(f>=a>>1){k|=2;f-=a>>1;}if(f>=a>>2)k|=1;adCoz(k,t,i);return k;
}
static void sesYolla(const int16_t*s,bool son){          // 320 ornek = 26,7 ms
  uint8_t p[UST+4+SESORNEK/2];int n=bas(p,cw::MSes,0,rasg());
  int16_t t=adT;memcpy(p+n,&t,2);p[n+2]=adI;p[n+3]=(++sesSira&127)|(son?128:0);
  for(int i=0;i<SESORNEK/2;i++){uint8_t a=adKod(s[2*i],adT,adI);p[n+4+i]=a|adKod(s[2*i+1],adT,adI)<<4;}
  yayinla(p,n+4+SESORNEK/2);
}
static void isle(const Ham&h,uint32_t ms){
  uint8_t p[208];int n=h.n-EK;
  if(crypto_aead_unlock(p,h.p+27,anahtar,h.p+3,h.p,3,h.p+EK,n))return;   // baska oda ya da bozuk
  uint32_t kim,no;memcpy(&kim,p+4,4);memcpy(&no,p+8,4);p[25]=0;if(kim==kimlik)return;
  uint8_t tur=p[0];int g=n-UST;const uint8_t*b=p+UST;
  if(tur==cw::MSes){
    if(g!=4+SESORNEK/2)return;
    if(konusanKim&&konusanKim!=kim&&ms-konusanAn<500)return;               // ilk konusan dinlenir
    konusanKim=kim;konusanAn=ms;adKoy(konusanAd,(char*)p+12,14);
    int16_t o[SESORNEK],t0;memcpy(&t0,b,2);int32_t t=t0;int i=b[2]>88?88:b[2];
    for(int k=0;k<SESORNEK/2;k++){o[2*k]=adCoz(b[4+k]&15,t,i);o[2*k+1]=adCoz(b[4+k]>>4,t,i);}
    bool son=b[3]&128;if(son)konusanAn=ms-501;telsizSesGeldi(o,SESORNEK,son);return;
  }
  bool eski=gorulduMu(kim,no);
  if(!kisiBul(kim,false))isaretAn=ms+100+rasg()%300;     // yeni biri: ona hemen kendini tanit
  Kisi*k=kisiBul(kim,true);k->an=ms?ms:1;adKoy(k->ad,(char*)p+12,14);if(!eski||p[1]==2||tur==cw::MKonum)k->rssi=h.rssi;
  if(tur==cw::MOnay){
    uint32_t hk,hn;if(g<8)return;memcpy(&hk,b,4);memcpy(&hn,b+4,4);
    if(hk==kimlik)for(auto&q:giden)if(q.dolu&&q.no==hn){q.dolu=false;cw::Msj m={};m.tur=cw::MOnay;m.kimden=kim;m.no=hn;m.en=m.boy=cw::KONUM_YOK;m.rssi=h.rssi;memcpy(m.ad,k->ad,14);bildirKayit(m);}
  }else if(tur==cw::MYazi||tur==cw::MSos||tur==cw::MKonum){
    if(g<8)return;int32_t en,boy;memcpy(&en,b,4);memcpy(&boy,b+4,4);
    if(en!=cw::KONUM_YOK){k->en=en;k->boy=boy;}else if(tur==cw::MKonum)k->en=k->boy=cw::KONUM_YOK;
    if(tur!=cw::MKonum){
      uint8_t o[UST+8];int u=bas(o,cw::MOnay,2,rasg());memcpy(o+u,&kim,4);memcpy(o+u+4,&no,4);yayinla(o,u+8);
      if(!eski){cw::Msj m={};m.tur=tur;m.kimden=kim;m.no=no;m.en=en;m.boy=boy;m.rssi=h.rssi;memcpy(m.ad,k->ad,14);int L=g-8;if(L>121)L=121;memcpy(m.metin,b+8,L);bildirKayit(m);}
    }
  }
  // Baskasinin mesajini bir kez ileri tasi: arada duran cihaz menzili uzatir
  if(!eski&&p[1]&&tur!=cw::MKonum&&n<=int(sizeof(aktar[0].p)))for(auto&a:aktar)if(!a.dolu){memcpy(a.p,p,n);a.p[1]--;a.n=n;a.an=ms+15+rasg()%50;a.dolu=true;break;}
}
static void tik(uint32_t ms){
  if(!hazir)return;
  for(int i=0;i<8&&hO!=hY;i++){isle(ham[hO],ms);hO=(hO+1)%24;}
  for(auto&a:aktar)if(a.dolu&&int32_t(ms-a.an)>=0){yayinla(a.p,a.n);a.dolu=false;}
  for(auto&g:giden)if(g.dolu&&(!g.deneme||int32_t(ms-g.sonra)>=0)){
    if(g.deneme>=10){g.dolu=false;cw::Msj m={};m.tur=cw::MUlasmadi;m.no=g.no;m.en=m.boy=cw::KONUM_YOK;bildirKayit(m);continue;}
    yayinla(g.p,g.n);g.deneme++;g.sonra=ms+(g.deneme<4?200:g.deneme<7?600:1500)+rasg()%120;
  }
  if(!isaretAn||int32_t(ms-isaretAn)>=0){                // 12 saniyede bir "buradayim"
    isaretAn=ms+11000+rasg()%2500;if(!isaretAn)isaretAn=1;
    uint8_t p[UST+8];int n=bas(p,cw::MKonum,0,rasg());memcpy(p+n,&benEn,4);memcpy(p+n+4,&benBoy,4);yayinla(p,n+8);
  }
  for(auto&k:kisi)if(k.kim&&ms-k.an>180000)k.kim=0;
  if(konusanKim&&ms-konusanAn>500)konusanKim=0;
}
static int kisiSayi(){int n=0;for(auto&k:kisi)n+=k.kim!=0;return n;}
}
