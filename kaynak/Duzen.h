// Ana ekran duzeni ve yeni uygulamalarin kayitlari. Eski kayitlara (0-1023) dokunmaz.
namespace duzen {
struct Alarm{uint8_t s,d,gun,acik;};                    // gun: bit0 Pazartesi ... 0 = bir kez
struct Nokta{char ad[14];int32_t en,boy;};              // 1e-5 derece
struct Gun{char ad[18];uint16_t y;uint8_t a,g;};
struct Kisayol{char ad[46];uint8_t tur;};
struct Ayrac{uint32_t kume,boy,yer;};
struct Veri{
 uint32_t im;
 uint8_t yuva[4][16],dock[4],parca[4];
 // saatDilimi: UTC farki, yarim saat adimla; 24 = UTC
 uint8_t duvar,ekranHiz,pinsiz,sesDuzey,saatDilimi,gpsSaat,tusSes,adimAcik;
 uint16_t adimHedef;uint8_t kitapBoy,yedek;
 Alarm alarm[4];
 char yap[10][36];uint8_t yapTamam[10];
 Nokta nokta[6];Gun gun[4];Kisayol kisayol[12];Ayrac ayrac[8];
 char acil[4][30];
 uint32_t crc;
} v;
constexpr int YER=1024;
static_assert(YER+sizeof(Veri)<=E2END+1,"duzen EEPROM");
uint32_t ozet(){uint32_t h=2166136261u;for(unsigned i=0;i<offsetof(Veri,crc);i++)h=(h^((const uint8_t*)&v)[i])*16777619u;return h;}
bool kirli=false,tercih=false,yeni=false;
void varsayilan();
void yukle(){
 for(unsigned i=0;i<sizeof(v);i++)((uint8_t*)&v)[i]=eeprom_buffered_read_byte(YER+i);
 if(v.im!=0x34564C49||v.crc!=ozet()){memset(&v,0,sizeof v);v.im=0x34564C49;varsayilan();}
 if(v.yedek<6){                                         // 6.0: Namaz (12) ve Kible (13) kalkti, sonraki kodlar iki geri kaydi
  v.saatDilimi=30;auto cevir=[](uint8_t&k){if(k==12||k==13)k=0;else if(k>13&&k<64)k-=2;};
  for(auto&s:v.yuva)for(auto&k:s)cevir(k);for(auto&k:v.dock)cevir(k);
  for(auto&p:v.parca)if(p==2)p=4;else if(p>2)p--;
  yeni=v.yedek<5;v.yedek=6;kirli=true;
 }
 hiz::ekranHz=v.ekranHiz?25000000:12500000;
}
// Flash silme 1-2 sn surer, bu yuzden kilitlenince ya da cihaz bosta beklerken yazilir.
void kaydet(){
 kirli=false;uint32_t c=ozet();if(c==v.crc)return;v.crc=c;
 for(unsigned i=0;i<sizeof(v);i++)eeprom_buffered_write_byte(YER+i,((const uint8_t*)&v)[i]);
 flashYaz();
 for(unsigned i=0;i<sizeof(v);i++)if(eeprom_buffered_read_byte(YER+i)!=((const uint8_t*)&v)[i]){storageOK=false;break;}
}
void hepsi(){if(tercih){tercih=false;storePref();commit();}if(kirli)kaydet();}
}
