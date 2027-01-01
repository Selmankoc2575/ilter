// MP3 dosyasinin basini okur: sesin yeri, suresi ve sarma tablosu. Cozme isi ESP32'de (HamMedya.h).
#pragma once
#include <stdint.h>
#include <string.h>
namespace mp3b {
struct Bilgi{uint32_t yer,boy,ms;uint8_t toc[100];bool tocVar;};
struct Kare{int hz,boy,ornek,yan;uint32_t bit;};
inline uint32_t bb(const uint8_t*p){return uint32_t(p[0])<<24|uint32_t(p[1])<<16|uint32_t(p[2])<<8|p[3];}
inline bool kareCoz(const uint8_t*h,Kare&k){            // yalniz MPEG 1, 2, 2.5 katman 3
  static const uint8_t b1[]={0,4,5,6,7,8,10,12,14,16,20,24,28,32,40},b2[]={0,1,2,3,4,5,6,7,8,10,12,14,16,18,20};
  static const uint16_t z[]={44100,48000,32000};
  if(h[0]!=255||(h[1]&0xE6)!=0xE2)return false;
  int v=h[1]>>3&3,b=h[2]>>4,s=h[2]>>2&3;if(v==1||!b||b==15||s==3)return false;
  bool bir=v==3,mono=(h[3]>>6)==3;k.hz=z[s]>>(bir?0:v==2?1:2);k.bit=uint32_t(bir?b1[b]:b2[b])*8000;
  k.ornek=bir?1152:576;k.boy=int(k.ornek/8*k.bit/k.hz)+(h[2]>>1&1);k.yan=bir?(mono?17:32):(mono?9:17);return true;
}
// oku(yer,hedef,n) dosyadan okur; ara en az 2048 bayt
template<class O> bool oku(O oku_,uint32_t boy,uint8_t*ara,Bilgi&b){
  memset(&b,0,sizeof b);uint32_t y=0;
  for(int i=0;i<4&&y+10<boy;i++){                       // kapak resmi vb. tasiyan ID3v2
    if(!oku_(y,ara,10))return false;if(memcmp(ara,"ID3",3))break;
    y+=10+(uint32_t(ara[6]&127)<<21|uint32_t(ara[7]&127)<<14|uint32_t(ara[8]&127)<<7|(ara[9]&127))+((ara[5]&16)?10:0);
  }
  Kare k,k2;bool var=false;
  for(int t=0;t<48&&!var&&y+512<boy;t++){               // ilk gecerli kare, arkasindaki de tutmali
    uint32_t n=boy-y<2048?boy-y:2048;if(!oku_(y,ara,n))return false;uint32_t i=0;
    for(;i+4<=n&&i<1024;i++)if(kareCoz(ara+i,k)&&k.boy>24){uint8_t h[4];if(y+i+k.boy+4<=boy&&oku_(y+i+k.boy,h,4)&&kareCoz(h,k2)&&k2.hz==k.hz){var=true;break;}}
    y+=i;
  }
  if(!var)return false;
  uint32_t son=boy;if(boy>y+128&&oku_(boy-128,ara,3)&&!memcmp(ara,"TAG",3))son-=128;
  b.yer=y;b.boy=son-y;uint32_t n=b.boy<256?b.boy:256;memset(ara,0,256);if(!oku_(y,ara,n))return false;
  const uint8_t*x=ara+4+k.yan;uint32_t kare=0;
  if(!memcmp(x,"Xing",4)||!memcmp(x,"Info",4)){
    uint32_t f=bb(x+4);const uint8_t*p=x+8;if(f&1){kare=bb(p);p+=4;}if(f&2)p+=4;if(f&4){memcpy(b.toc,p,100);b.tocVar=true;}
  }else if(!memcmp(ara+36,"VBRI",4))kare=bb(ara+50);
  b.ms=kare?uint32_t(uint64_t(kare)*k.ornek*1000/k.hz):uint32_t(uint64_t(b.boy)*8000/k.bit);
  return b.ms>0;
}
inline uint32_t bayt(const Bilgi&b,uint32_t ms){        // sureden dosya yerine
  if(ms>=b.ms)return b.boy;if(!b.tocVar)return uint32_t(uint64_t(b.boy)*ms/b.ms);
  uint32_t o=uint32_t(uint64_t(ms)*25600/b.ms),i=o>>8;uint32_t a=b.toc[i],c=i<99?b.toc[i+1]:256;if(c<a)c=a;
  return uint32_t(uint64_t(b.boy)*(a*256+(c-a)*(o&255))/65536);
}
}
