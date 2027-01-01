#pragma once
// Dil paketi. Ekran yazilari koda Turkce yazilir, cizilirken se\347ili dile \347evrilir.
// Paket (cumleler ve o dilin harfleri) ESP32'den gelir, Nucleo'nun son flash bolumunde durur.
// Harfler: 0x0E-0x1A arasi bir bayt ve 0x80-0xFF arasi ikinci bayt, paketteki resim numarasidir.
namespace dil {
enum No:uint8_t{Tr,En,Fr,Ru,Zh,Hi,SAYI};
constexpr uint32_t PAKET=0x08060000,PAKET_BOY=0x18000,IM=0x314C4944;
struct Baslik{uint32_t im,boy,crc;uint16_t dil,metin,glif,surum;uint32_t ozet,yer,yazi,g[3];};   // yerler paketin basindan
uint8_t secili=Tr;
#ifdef SIMULATOR
extern uint8_t simPaket[];inline const uint8_t*kok(){return simPaket;}
#else
inline const uint8_t*kok(){return (const uint8_t*)PAKET;}
#endif
inline const Baslik& bas(){return *(const Baslik*)kok();}
bool hazir=false;
uint32_t crcAl(const uint8_t*p,uint32_t n,uint32_t c=~0u){
 static const uint32_t t[16]={0,0x1db71064,0x3b6e20c8,0x26d930ac,0x76dc4190,0x6b6b51f4,0x4db26158,0x5005713c,0xedb88320,0xf00f9344,0xd6d6a3e8,0xcb61b38c,0x9b64c2b0,0x86d3d2d4,0xa00ae278,0xbdbdf21c};
 while(n--){c=t[(c^*p)&15]^(c>>4);c=t[(c^(*p++>>4))&15]^(c>>4);}return c;
}
bool denetle(){
 auto&b=bas();
 return hazir=secili!=Tr&&b.im==IM&&b.boy>sizeof b&&b.boy<=PAKET_BOY&&b.dil==secili&&~crcAl(kok()+12,b.boy-12)==b.crc;
}
inline bool acik(){return hazir;}
// B\374t\374n yazi pakette varsa \347evirisi, yoksa kendisi
const char* bul(const char*s){
 if(!hazir||!*s)return s;
 uint32_t h=2166136261u;for(const char*p=s;*p;p++)h=(h^uint8_t(*p))*16777619u;
 auto&b=bas();const uint32_t*o=(const uint32_t*)(kok()+b.ozet);int lo=0,hi=b.metin;
 while(lo<hi){int m=(lo+hi)/2;if(o[m]<h)lo=m+1;else hi=m;}
 return lo<b.metin&&o[lo]==h?(const char*)kok()+b.yazi+((const uint16_t*)(kok()+b.yer))[lo]:s;
}
inline bool kod(const char*p){return uint8_t(*p)>=0x0E&&uint8_t(*p)<=0x1A;}
inline int no(const char*p){return (uint8_t(p[0])-0x0E)<<7|(uint8_t(p[1])&127);}
inline int boyu(const char*p){return kod(p)&&p[1]?2:1;}
// Harf resmi: 2 bit gri. bilgi: w6 h5 x+4:5 y+4:5 adim6. taban: F1, F2, F3 yazi cizgisi
const uint8_t taban[3]={12,15,20};
struct Glif{const uint8_t*v;uint8_t w,h;int8_t x,y;uint8_t adim;};
bool glif(const char*p,int punto,Glif&g){
 auto&b=bas();int n=no(p);if(!hazir||!p[1]||n>=b.glif)return false;
 for(int k:{punto,1,0}){
  if(!b.g[k])continue;uint16_t y=((const uint16_t*)(kok()+b.g[k]))[n];if(!y)continue;
  const uint8_t*q=kok()+uint32_t(y)*2;uint32_t m=q[0]|q[1]<<8|q[2]<<16|uint32_t(q[3])<<24;
  g={q+4,uint8_t(m&63),uint8_t(m>>6&31),int8_t(int(m>>11&31)-4),int8_t(int(m>>16&31)-4+taban[punto]-taban[k]),uint8_t(m>>21&63)};return true;
 }
 return false;
}
}
// Bi\347im yazilari ve par\347alar i\347in: snprintf(s,n,T("%d ad\375m"),k)
inline const char* T(const char*s){return dil::bul(s);}
