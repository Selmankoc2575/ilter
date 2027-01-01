#pragma once
#include "WireFormat.h"
#ifndef CEP_S3
#define CEP_S3 1
#endif
// ESP32-S3 baglantisi (SPI3). ESP her cevabi bir SONRAKI aktarimda verir, bu yuzden
// ses ve goruntu akisinda istekler pes pese gonderilir (boru hatti).
class PictureLink {
  SPIClass bus{PC12,PC11,PC10};
  static constexpr int selectPin=PC9;
  uint16_t seq=0;
  uint32_t hz=3125000;
  bool transfer(uint32_t sabir=850){
    uint32_t start=millis();
    while(!(GPIOC->IDR & (1u<<8))){
      if(millis()-start>sabir)return false;
      delayMicroseconds(5);
    }
    delayMicroseconds(5);
    bus.beginTransaction(SPISettings(hz,MSBFIRST,SPI_MODE0));
    digitalWrite(selectPin,LOW);
    bus.transfer(reinterpret_cast<uint8_t*>(&frame),sizeof(frame));
    digitalWrite(selectPin,HIGH);
    bus.endTransaction();
    delayMicroseconds(60);
    return true;
  }
public:
  cw::Frame frame;
  bool kuruldu=false,koptu=false,var=false;      // var: son yoklamada ESP cevap verdi
  uint32_t bosYer=0,bosAn=0;         // ESP ses tamponundaki bos bayt ve ogrenildigi an
  uint32_t sonHata=0,kontakAn=0;bool kontakAcik=true;    // ses akarken cevaplarla gelen kontak bilgisi
  cw::MedyaDurum mp3Durum={};uint32_t mp3Bos=0,mp3An=0;uint8_t mp3Hal=0;bool mp3Yeni=false;   // MP3 akisinin son cevabi
  void begin(){
    if(kuruldu)return;
    kuruldu=true;
    pinMode(selectPin,OUTPUT);digitalWrite(selectPin,HIGH);
    // F411RE, port C bit 8, CN10-2. Use GPIO directly.
    __HAL_RCC_GPIOC_CLK_ENABLE();
    GPIOC->MODER &= ~(3u<<16);
    GPIOC->PUPDR = (GPIOC->PUPDR & ~(3u<<16)) | (2u<<16);
    bus.begin();
  }
  // Istegi yollar, frame'e BIR ONCEKI istegin cevabini alir.
  bool yolla(uint8_t op,uint32_t pos=0,const uint8_t* data=nullptr,unsigned size=0,uint32_t sabir=850){
    if(size>cw::span)return false;
    frame.init(op,++seq,pos);
    if(size)memcpy(frame.payload,data,size);
    frame.len=size;frame.crc=frame.sum();
    if(!transfer(sabir)){var=false;koptu=true;return false;}
    bool iyi=frame.good();
    if(iyi&&frame.cmd==cw::Mp3Ver&&frame.len>=sizeof(cw::MedyaDurum)){memcpy(&mp3Durum,frame.payload,sizeof mp3Durum);mp3Bos=frame.offset;mp3An=millis();mp3Hal=frame.status;kontakAcik=mp3Durum.kontak;kontakAn=mp3An;mp3Yeni=true;}
    if(iyi&&frame.cmd==cw::Audio){bosYer=frame.offset;bosAn=millis();if(frame.len==2){kontakAcik=frame.payload[0];kontakAn=bosAn;}}
    if(!iyi)sonHata++;
    return iyi;
  }
  bool ask(uint8_t op,uint32_t pos=0,const uint8_t* data=nullptr,unsigned size=0,uint32_t sabir=850){
    if(!kuruldu)return false;
    koptu=false;yolla(op,pos,data,size,sabir);
    if(koptu)return false;
    uint16_t bekle=seq;
    if(!yolla(cw::Idle,0,nullptr,0,sabir))return false;
    var=true;
    return frame.seq==bekle && frame.cmd==op && !frame.status;
  }
  // Baglan, hizi dene. false: ESP yok ya da eski surum.
  bool baglan(){
    begin();
    if(var&&ask(cw::Ping))return true;
    hz=3125000;var=false;
    for(int i=0;i<2&&!var;i++)var=ask(cw::Bilgi,0,nullptr,0,120)&&frame.offset>=cw::surum;
    if(!var)return false;
    hz=6250000;
    uint8_t desen[256];for(int i=0;i<256;i++)desen[i]=i*73+(i>>3);
    for(int i=0;i<8;i++)if(!ask(cw::Yanki,0,desen,256)||memcmp(frame.payload,desen,256)){hz=3125000;ask(cw::Idle);break;}
    return var=ask(cw::Ping);
  }
  uint32_t hiz() const {return hz;}
};
