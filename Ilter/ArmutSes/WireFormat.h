#pragma once
#include <stdint.h>
#include <string.h>
// STM32 <-> ESP32 cercevesi. Iki klasordeki kopya ayni olmali.
namespace cw {
constexpr unsigned span=1920, jpgLimit=65536, rows=192, width=240, tamBoy=320;
constexpr unsigned fotoSinir=800000, sesTampon=40960;
constexpr uint32_t surum=8;
enum Command:uint8_t { Idle, Ping, Start, Append, Decode, Pixels, Audio, Silence, Meter,
                       Sigdir, DuvarYaz, DuvarOku, Ton, Yanki, Bilgi, SesDuzey,
                       AgMod, AgDurumu, MsjYolla, MsjAl, KonumVer, DosyaAc, DosyaAl, DosyaVer, DosyaSonuc,
                       Konus, MikAc, MikAl, Veri, Cevir, Kontak,
                       Mp3Basla, Mp3Ver, Mp3Son, FotoAk, FotoVer, DilAl, CevirDil };
// DilAl (offset): bit24-31 dil-1 (en fr ru zh hi), bit0-23 paketteki yer. Paketin duzeni STM32 klasorundeki Dil.h'de.
// CevirDil (offset): bit0-7 giris dili (0 tr, 1 en), bit8-15 cikis dili (0 tr en fr ru zh hi), bit16-23 istenen satir.
//   Cevap offset: satir sayisi<<16 | bit0 kelime kelime cevrildi. Resim 216x26, 2 bit gri, satiri 54 bayt.
// Bilgi cevabi: 4 bayt (jpeg, duvar var, duvar bolumu, 0) ve ardindan EspBilgi
struct EspBilgi{int8_t isi;uint8_t neden;uint16_t mhz;uint32_t bosRam,bosPsram,psram,flash,program,calisma;char surum[8];};   // neden: 1 guc 2 voltaj 3 hata 4 yeniden
// Kontak istegi (offset): bit0-2 calinacak anons 1-4 (0 yok), bit3 kontak ters, bit4 kablo testi, bit5 GP8, bit6 GP9 (testte), bit8-15 ses ayari+1 (0 yok), bit16-18 anons dili
struct KontakDurum{uint8_t acik,biten,anahtar,gp10,mikVar,psram,yedek[2];};   // anahtar: GP7 GND'ye degiyor
// Mp3Ver ve FotoVer cevabi. offset: ESP'deki bos yer. hal: MP3 0 hazir degil 1 surer 2 bitti, foto 1 surer 2 tamam 3 bozuk
struct MedyaDurum{uint8_t kontak,hal,yedek[2];uint32_t alinan,calinan,kare;};   // calinan: 24 kHz ornek
struct Nota{uint16_t hz,ms;uint8_t guc,dalga;};          // dalga: 0 sinus, 1 kare, 2 ucgen
// ---- Kablosuz. Yazilar ISO-8859-9, konum 1e-5 derece (yoksa INT32_MIN)
constexpr int32_t KONUM_YOK=INT32_MIN;
enum AgBit:uint8_t{AgMesaj=1,AgDosya=2};
enum MsjTur:uint8_t{MYazi=1,MOnay=2,MKonum=3,MSes=4,MSos=5,MUlasmadi=6};
struct AgKur{char ad[14],oda[26],ssid[20],sifre[10];};
struct Msj{                                             // iki yonde de ayni kayit
  uint32_t sira,kimden,no;int32_t en,boy;uint8_t tur;int8_t rssi;char ad[14],metin[122];uint8_t yedek[2];
};
struct AgDurum{
  uint8_t acik,hata,telefon,istek;                      // istek: 0 yok 1 telefondan dosya 2 liste 3 telefona dosya
  uint8_t konusuyor,mikVar,kisi,konusanVar;
  uint32_t istekNo,boy,uretilen,msjSon,kimlik;uint16_t mikSeviye,yedek;
  char ad[62],klasor[10],konusan[14],yedek2[2];
};
struct Frame {
  uint32_t magic,offset;
  uint16_t seq,len;
  uint8_t cmd,status;
  uint16_t crc;
  uint8_t payload[span];
  void init(uint8_t op,uint16_t id,uint32_t pos=0){
    magic=0x32574346;offset=pos;seq=id;len=0;cmd=op;status=0;crc=0;
  }
  uint16_t sum() const{
    uint16_t a=0xffff;
    auto add=[&](uint8_t b){
      uint8_t t=(a>>8)^b;t^=t>>4;
      a=(a<<8)^(uint16_t(t)<<12)^(uint16_t(t)<<5)^t;
    };
    auto p=reinterpret_cast<const uint8_t*>(this);
    for(int i=0;i<14;i++) add(p[i]);
    for(unsigned i=0;i<len;i++)add(payload[i]);
    return a;
  }
  bool good() const{return magic==0x32574346 && len<=span && sum()==crc;}
};
static_assert(sizeof(Frame)==1936,"SPI framing");
}
