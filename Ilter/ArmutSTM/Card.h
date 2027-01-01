#pragma once
// microSD: SDSC v2, SDHC, SDXC, SPI kipi. Okumada ve yazmada CRC denetlenir.
uint16_t crc16(const uint8_t*p,uint32_t n){
  uint16_t a=0;
  while(n--){uint8_t t=(a>>8)^*p++;t^=t>>4;a=(a<<8)^(uint16_t(t)<<12)^(uint16_t(t)<<5)^t;}
  return a;
}
class Card {
  bool highCapacity=false;
  uint32_t hz=250000;
  uint8_t tick(uint8_t b=255){return SPI.transfer(b);}
  void release(){
    digitalWrite(SD_CS,HIGH); tick(); SPI.endTransaction();
  }
  static uint8_t crc7(const uint8_t*p,int n){
    uint8_t c=0;while(n--){uint8_t d=*p++;for(int i=0;i<8;i++){c<<=1;if((d^c)&0x80)c^=9;d<<=1;}}
    return uint8_t(c<<1|1);
  }
  uint8_t command(uint8_t cmd,uint32_t arg,uint8_t=1){
    uint8_t pk[5]={uint8_t(0x40|cmd),uint8_t(arg>>24),uint8_t(arg>>16),uint8_t(arg>>8),uint8_t(arg)};
    SPI.beginTransaction(SPISettings(hz,MSBFIRST,SPI_MODE0));
    digitalWrite(SD_CS,LOW);
    tick();
    for(uint8_t b:pk)tick(b);
    tick(crc7(pk,5));
    for(int i=0;i<16;i++){
      result=tick();
      if(!(result&128)) break;
    }
    return result;
  }
  uint8_t shortCmd(uint8_t cmd,uint32_t arg,uint8_t crc=1){
    command(cmd,arg,crc);release();return result;
  }
  bool blok(uint8_t*out,bool denetle){
    uint32_t start=millis();
    do{result=tick();}while(result==255 && millis()-start<300);
    if(result!=0xFE||!hiz::aktar(nullptr,out,512))return false;
    uint16_t c=tick()<<8;c|=tick();
    return !denetle||c==crc16(out,512);
  }
  bool mesgulBekle(uint32_t sure=800){
    uint32_t t=millis();while(tick()!=255)if(millis()-t>sure)return false;
    return true;
  }
  bool yazBlok(uint8_t isaret,const uint8_t*p){
    uint16_t c=crc16(p,512);tick();tick(isaret);
    if(!hiz::aktar(p,nullptr,512))return false;
    tick(c>>8);tick(c);
    uint8_t v=255;for(int i=0;i<8&&v==255;i++)v=tick();
    bool iyi=(v&31)==5;return mesgulBekle()&&iyi;
  }
public:
  uint8_t result=255;
  bool acik=false;
  uint32_t hiziMHz10() const {return hz/100000;}
  int begin(){
    acik=false;hz=250000;
    SPI.beginTransaction(SPISettings(hz,MSBFIRST,SPI_MODE0));
    for(int i=0;i<16;i++) tick();
    SPI.endTransaction();
    for(int i=0;i<20 && shortCmd(0,0,0x95)!=1;i++) delay(5);
    if(result!=1)return 1;
    command(8,0x1AA,0x87);tick();tick();
    uint8_t v=tick(); uint8_t pattern=tick();release();
    if(result!=1||v!=1||pattern!=0xAA)return 2;
    uint32_t start=millis();
    do{
      shortCmd(55,0);
      if(shortCmd(41,0x40000000)==0) break;
      delay(5);
    }while(millis()-start<2500);
    if(result)return 3;
    command(58,0);
    highCapacity=(tick()&0x40)!=0;tick();tick();tick();release();
    if(result)return 4;
    if(!highCapacity && shortCmd(16,512))return 5;
    // 25 MHz'i CRC ile dene, tek hata olsa bile 12,5 MHz'de kal.
    static uint8_t t[512];hz=25000000;bool hizli=true;
    for(int i=0;i<24&&hizli;i++){
      hizli=!command(17,highCapacity?i*61:i*61*512)&&blok(t,true);release();
    }
    if(!hizli){hz=12500000;delay(5);}
    shortCmd(59,1);                      // kart yazilan veriyi de CRC ile denetlesin
    acik=true;return 0;
  }
  bool sector(uint32_t lba,uint8_t *out){
    for(int attempt=0;attempt<4;attempt++){
      if(!command(17,highCapacity?lba:lba*512)&&blok(out,true)){release();return true;}
      release();
      hz=attempt==0?hz:attempt==1?6250000:3000000;
    }
    acik=false;return false;
  }
  // Ardisik n sektor. Buyuk okumalarda tek komutla cok daha hizli.
  bool sectors(uint32_t lba,uint8_t*out,uint32_t n,bool denetle=true){
    if(n>1&&!command(18,highCapacity?lba:lba*512)){
      bool iyi=true;uint32_t i=0;
      for(;i<n&&iyi;i++)iyi=blok(out+i*512,denetle);
      tick(0x4C);for(int k=0;k<4;k++)tick(0);tick(0x61);tick();
      for(int k=0;k<16;k++){result=tick();if(!(result&128))break;}
      uint32_t t=millis();while(tick()!=255&&millis()-t<300){}
      release();
      if(iyi)return true;
    }else if(n>1)release();
    for(uint32_t i=0;i<n;i++)if(!sector(lba+i,out+i*512))return false;
    return true;
  }
  // Yazma en cok 12,5 MHz. Kart her blogu CRC ile onaylar.
  bool yaz(uint32_t lba,const uint8_t*p,uint32_t n=1){
    uint32_t eski=hz;if(hz>12500000)hz=12500000;
    bool iyi=false;
    for(int d=0;d<3&&!iyi;d++){
      uint32_t i=0;
      if(!command(n>1?25:24,highCapacity?lba:lba*512)){
        iyi=true;
        for(;i<n&&iyi;i++)iyi=yazBlok(n>1?0xFC:0xFE,p+i*512);
        if(n>1){tick(0xFD);tick();if(!mesgulBekle())iyi=false;}
      }
      release();
      if(iyi){                             // kartin durumunu sor (CMD13)
        command(13,0);uint8_t ikinci=tick();iyi=!result&&!ikinci;release();
      }
      if(!iyi){delay(5);if(d)hz=3125000;}
    }
    hz=eski;return iyi;
  }
};
