// Karttan ham MP3 ve buyuk JPG. STM32 dosyayi oldugu gibi yollar, burada cozulur.
#pragma once
#pragma GCC push_options
#pragma GCC optimize("O3")
#define MINIMP3_IMPLEMENTATION
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#include "minimp3.h"
#pragma GCC pop_options
// ---- MP3: SPI gorevi halkaya yazar, mp3 gorevi cozup 24 kHz mono olarak pcmStream'e koyar
namespace mp3 {
constexpr uint32_t HALKA=65536;constexpr int GIRIS=8192,KOL=32,FAZ=128;
static uint8_t*halka=nullptr,*giris=nullptr;static int16_t*pcm=nullptr,*suz=nullptr,*gecmis=nullptr;static mp3dec_t*coz=nullptr;
static volatile uint32_t yazilan=0,okunan=0,oturum=0,hazir=0,cikanBas=0,toplamCikan=0,cozumUs=0,kareSay=0;
static volatile bool calis=false,son=false,bitti=false;static bool kurulu=false;static TaskHandle_t is=nullptr;
static int hzSimdi=0,gN=0;static double faz=0;
// 24 kHz'e indirirken tiz seslerin bozulmamasi icin suzgecli ornekleme
static void suzgec(int hz){
  hzSimdi=hz;faz=0;gN=KOL-1;memset(gecmis,0,sizeof(int16_t)*KOL);
  float k=hz>24000?24000.f/hz*.94f:.97f;
  for(int f=0;f<=FAZ;f++){
    float w[KOL],t=0;
    for(int i=0;i<KOL;i++){
      float x=i-(KOL/2-1)-float(f)/FAZ,p=float(M_PI)*x*k,s=fabsf(x)<1e-5f?1:sinf(p)/p;
      float a=(x+KOL/2)/KOL;s*=a<=0||a>=1?0:.42f-.5f*cosf(2*float(M_PI)*a)+.08f*cosf(4*float(M_PI)*a);w[i]=s;t+=s;
    }
    for(int i=0;i<KOL;i++)suz[f*KOL+i]=lrintf(w[i]/t*16384);
  }
}
static bool gonder(const int16_t*o,int n,uint32_t benim){
  while(xStreamBufferSpacesAvailable(pcmStream)<size_t(n)*2){if(oturum!=benim||!calis)return false;vTaskDelay(pdMS_TO_TICKS(5));}
  if(oturum!=benim||!calis)return false;
  xStreamBufferSend(pcmStream,o,n*2,0);return true;
}
static bool ver(int n,int kanal,int hz,uint32_t benim){
  static int16_t o[256];int oN=0;
  if(hz!=hzSimdi)suzgec(hz);
  for(int i=0;i<n;i++)gecmis[gN+i]=kanal==2?(pcm[2*i]+pcm[2*i+1])/2:pcm[i];
  gN+=n;double adim=hz/24000.0;int y=int(faz);
  while(y+KOL<=gN){
    const int16_t*g=gecmis+y,*w=suz+int((faz-y)*FAZ+.5)*KOL;int32_t t=8192;
    for(int i=0;i<KOL;i++)t+=int32_t(g[i])*w[i];
    t>>=14;o[oN++]=t>32767?32767:t<-32768?-32768:t;
    if(oN==256){if(!gonder(o,oN,benim))return false;oN=0;}
    faz+=adim;y=int(faz);
  }
  if(y>gN)y=gN;
  memmove(gecmis,gecmis+y,(gN-y)*2);gN-=y;faz-=y;
  return !oN||gonder(o,oN,benim);
}
static void gorev(void*){
  uint32_t benim=0;int n=0;
  for(;;){
    if(benim!=oturum){
      benim=oturum;n=0;
      for(int i=0;i<60&&sesSil;i++)vTaskDelay(pdMS_TO_TICKS(5));   // onceki sesin silinmesini bekle
      mp3dec_init(coz);hzSimdi=0;cozumUs=kareSay=0;son=bitti=false;yazilan=okunan=0;cikanBas=toplamCikan;hazir=benim;
    }
    if(!calis||bitti){vTaskDelay(pdMS_TO_TICKS(10));continue;}
    uint32_t var=yazilan-okunan;
    while(var&&n<GIRIS){uint32_t p=okunan%HALKA,k=min(min(var,uint32_t(GIRIS-n)),HALKA-p);memcpy(giris+n,halka+p,k);n+=k;okunan=okunan+k;var-=k;}
    bool hepsi=son&&okunan==yazilan;
    if(n<GIRIS/2&&!hepsi){vTaskDelay(pdMS_TO_TICKS(5));continue;}
    mp3dec_frame_info_t b;uint32_t t=micros();int s=n?mp3dec_decode_frame(coz,giris,n,pcm,&b):0;t=micros()-t;
    int git=n?b.frame_bytes:0;
    if(git<=0){
      if(hepsi){                                        // son sesler de caldiktan sonra bitti de
        while(oturum==benim&&calis&&!xStreamBufferIsEmpty(pcmStream))vTaskDelay(pdMS_TO_TICKS(10));
        if(oturum==benim)bitti=true;continue;
      }
      git=n/2;
    }
    memmove(giris,giris+git,n-git);n-=git;
    if(s>0&&b.hz>=8000&&b.hz<=48000){cozumUs=cozumUs+t;kareSay=kareSay+1;ver(s,b.channels,b.hz,benim);}
  }
}
static bool basla(){
  if(!pcmStream)return false;
  if(!kurulu){
    if(!halka)halka=(uint8_t*)ps_malloc(HALKA);if(!giris)giris=(uint8_t*)ps_malloc(GIRIS);
    if(!pcm)pcm=(int16_t*)ps_malloc(MINIMP3_MAX_SAMPLES_PER_FRAME*2);if(!gecmis)gecmis=(int16_t*)ps_malloc((KOL*4+1152)*2);
    if(!suz)suz=(int16_t*)ps_malloc((FAZ+1)*KOL*2);if(!coz)coz=(mp3dec_t*)malloc(sizeof(mp3dec_t));
    if(!halka||!giris||!pcm||!gecmis||!suz||!coz)return false;
    if(xTaskCreatePinnedToCore(gorev,"mp3",20480,nullptr,1,&is,1)!=pdPASS)return false;
    kurulu=true;
  }
  notaSayi=0;sesSil=true;calis=true;uint32_t o=oturum+1;oturum=o?o:1;return true;
}
static void dur(){if(calis){calis=false;oturum=oturum+1;}}
static bool acik(){return calis&&hazir==oturum;}
static uint32_t bosYer(){return HALKA-(yazilan-okunan);}
static void ekle(const uint8_t*v,uint32_t n){uint32_t p=yazilan%HALKA,k=min(n,HALKA-p);memcpy(halka+p,v,k);memcpy(halka,v+k,n-k);__sync_synchronize();yazilan=yazilan+n;}
static uint8_t al(const cw::Frame&q,cw::Frame&c){        // offset: gonderilen bayt sirasi, bos cerceve yalniz sorar
  uint8_t d=0;cw::MedyaDurum m={};m.kontak=kontakOn;bool a=acik();
  if(q.len){
    if(!a||son)d=7;else if(q.offset!=yazilan)d=3;else if(HALKA-(yazilan-okunan)<q.len)d=6;
    else{uint32_t p=yazilan%HALKA,k=min(uint32_t(q.len),HALKA-p);memcpy(halka+p,q.payload,k);memcpy(halka,q.payload+k,q.len-k);yazilan=yazilan+q.len;}
  }
  m.hal=!a?0:bitti?2:1;m.alinan=a?yazilan:0;m.calinan=a?toplamCikan-cikanBas:0;m.kare=a?kareSay:0;
  c.offset=a?HALKA-(yazilan-okunan):0;c.len=sizeof m;memcpy(c.payload,&m,sizeof m);return d;
}
}
// ---- Buyuk JPG: jpegData halka olarak kullanilir, dosya akarken cozulur
namespace akis {
constexpr uint32_t HALKA=786432,GERI=65536;static_assert(HALKA<=cw::fotoSinir,"halka");
enum:uint8_t{Bos,Surer,Tamam,Bozuk};
static volatile uint32_t boy=0,yazilan=0,taban=0,sonAn=0;static volatile uint8_t hal=Bos;static volatile bool iptalEt=false,canli=false;
static int32_t oku(JPEGFILE*f,uint8_t*o,int32_t n){
  uint32_t p=f->iPos;if(p>=boy)return 0;if(uint32_t(n)>boy-p)n=boy-p;
  while(yazilan<p+n){if(iptalEt||millis()-sonAn>6000)return 0;vTaskDelay(1);}
  if(p<taban)return 0;
  uint32_t y=p%HALKA,k=min(uint32_t(n),HALKA-y);memcpy(o,jpegData+y,k);memcpy(o+k,jpegData,n-k);
  f->iPos=p+n;if(p+n>GERI&&p+n-GERI>taban)taban=p+n-GERI;
  return n;
}
static int32_t git(JPEGFILE*f,int32_t p){f->iPos=p<0?0:p;return f->iPos;}
static void kapat(void*){}
static void gorev(void*){
  bool iyi=decoder.open((void*)1,boy,kapat,oku,git,araBlok)&&araKur(true)&&araCoz()&&!iptalEt;
  hal=iyi?Tamam:Bozuk;canli=false;vTaskDelete(nullptr);
}
static void iptal(){if(canli){iptalEt=true;for(int i=0;i<4000&&canli;i++)vTaskDelay(1);}hal=Bos;}
static uint8_t basla(uint32_t n){
  iptal();if(canli||!jpegData||!rgb||n<256)return 2;
  received=expected=0;validPicture=false;araBirak();
  boy=n;yazilan=taban=0;iptalEt=false;sonAn=millis();hal=Surer;canli=true;
  if(xTaskCreatePinnedToCore(gorev,"foto",8192,nullptr,1,nullptr,1)!=pdPASS){canli=false;hal=Bozuk;return 2;}
  return 0;
}
static uint8_t al(const cw::Frame&q,cw::Frame&c){
  uint8_t d=0;
  if(q.len){
    if(hal!=Surer)d=7;else if(q.offset!=yazilan||q.len>boy-yazilan)d=3;else if(HALKA-(yazilan-taban)<q.len)d=6;
    else{uint32_t p=yazilan%HALKA,k=min(uint32_t(q.len),HALKA-p);memcpy(jpegData+p,q.payload,k);memcpy(jpegData,q.payload+k,q.len-k);yazilan=yazilan+q.len;}
  }
  sonAn=millis();cw::MedyaDurum m={};m.kontak=kontakOn;m.hal=hal;m.alinan=yazilan;
  c.offset=HALKA-(yazilan-taban);c.len=sizeof m;memcpy(c.payload,&m,sizeof m);return d;
}
}
