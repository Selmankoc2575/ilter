// ESP32-S3 Zero + MAX98357A. Ilter SPI3 + I2S.
#include <ESP_I2S.h>
#include "Anons.h"
#include "AnonsDil.h"
#include "ImageServer.h"
#include "Kablosuz.h"
I2SClass speaker;
constexpr int KONTAK=7, IGN=8, FINISHED=9, PLAY_REQ=10, TEST_BUTTON=0;
constexpr int SES=100;            // acilis sesi, 0-100
constexpr int GENEL=40;           // butun seslerin ust siniri, 0-100 (acilis, muzik, uyari)
// INMP441 mikrofon istege bagli: SD -> GP16, SCK ve WS amfiyle ortak, L/R -> GND. Takiliysa kendiliginden taninir.
int32_t block[512],inputSamples[512];
int16_t music[256];
void imageTask(void*){serverBegin();for(;;)serverLoop();}
// Flash yazmasi uzun surer, SPI hattini bekletmesin diye ayri gorevde yapilir.
void duvarTask(void*){for(;;){if(duvarKaydet){duvarKaydet=false;duvarSakla();}delay(200);}}
void agTask(void*){for(;;){ag::tur();vTaskDelay(1);}}
// Alarm ve uyari sesleri icin ton ureteci
int32_t tonOrnek(){
  static uint32_t faz=0,gecen=0,gorulen=0;
  if(gorulen!=notaSurum){gorulen=notaSurum;faz=gecen=0;}
  int n=notaSayi;if(!n)return 0;
  int k=notaNo;if(k>=n){notaSayi=0;return 0;}
  cw::Nota t=notalar[k];uint32_t sure=uint32_t(t.ms)*24;
  if(gecen>=sure){gecen=0;k++;if(k>=n){if(notaDongu)k=0;else{notaSayi=0;return 0;}}notaNo=k;t=notalar[k];sure=uint32_t(t.ms)*24;}
  int32_t v=0;
  if(t.hz){
    faz+=uint32_t(uint64_t(t.hz)*4294967296ull/24000);
    if(t.dalga==0)v=int32_t(sinf(faz*1.4629180792671596e-9f)*12000);
    else if(t.dalga==1)v=(faz>>31)?5000:-5000;
    else{int32_t u=int32_t(faz>>16);v=(u<32768?u:65535-u)-16384;v=v*2/3;}
    uint32_t zarf=min(gecen,sure-gecen);if(zarf<120)v=v*int32_t(zarf)/120;
    v=v*t.guc/100;
  }
  gecen++;return v;
}
// Ses ekrani bekler: STM32 bir yaziyi cizince GP10'u yukseltir, o yazinin sesi calar,
// bitince GP9 yukselir. STM32 GP10'u indirince sira bir sonraki parcaya gecer.
const Parca*parca=SESLER;
size_t pos=0;
int sira=0,calan=0;
bool caliyor=false,test=false,bekle=false,testte=false;int istek=0;
bool kontakGoruldu=false,raw=false,on=false,prevBtn=false;
uint32_t changed=0,started=0,istekAt=0,lastReport=0;
// Turkce anons ham sestir, diger dillerinki 4 bit IMA ADPCM. Son parca (muzik) hepsinde aynidir.
const DilParca*dilSes=nullptr;int adTahmin=0,adIz=0;
int16_t adpcm(size_t i){
  static const int8_t artis[8]={-1,-1,-1,-1,2,4,6,8};
  static const uint16_t adim[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
  int k=dilSes->veri[i>>1]>>((i&1)*4)&15,s=adim[adIz],f=s>>3;if(k&4)f+=s;if(k&2)f+=s>>1;if(k&1)f+=s>>2;
  adTahmin=constrain(adTahmin+(k&8?-f:f),-32768,32767);adIz=constrain(adIz+artis[k&7],0,88);return adTahmin;
}
void cal(int n){calan=n;pos=0;adTahmin=adIz=0;dilSes=hatDil&&n<3?&dilParca[hatDil-1][n]:nullptr;caliyor=true;Serial.printf("Parca %d\n",n+1);}
void setup(){
  Serial.begin(115200);
  pinMode(KONTAK,INPUT_PULLUP);pinMode(TEST_BUTTON,INPUT_PULLUP);
  pinMode(PLAY_REQ,INPUT_PULLDOWN);
  pinMode(IGN,OUTPUT);pinMode(FINISHED,OUTPUT);
  digitalWrite(IGN,LOW);digitalWrite(FINISHED,LOW);
  pcmStream=xStreamBufferCreate(cw::sesTampon,1);
  if(pcmStream)xTaskCreatePinnedToCore(imageTask,"wiki",16384,nullptr,3,nullptr,0);
  xTaskCreatePinnedToCore(duvarTask,"duvar",4096,nullptr,1,nullptr,0);
  xTaskCreatePinnedToCore(agTask,"ag",9216,nullptr,2,nullptr,0);
  speaker.setPins(4,5,6,16);
  if(!speaker.begin(I2S_MODE_STD,24000,I2S_DATA_BIT_WIDTH_32BIT,I2S_SLOT_MODE_STEREO)){
    for(;;){Serial.println("I2S baslatilamadi");delay(1000);}
  }
  gpio_set_pull_mode(GPIO_NUM_16,GPIO_PULLDOWN_ONLY);    // mikrofon yoksa hat bosta oynamasin
}
void loop(){
  uint32_t now=millis();
  // Veri hattindan son 3 sn'de haber geldiyse anons istegi oradan, yoksa GP10 kablosundan alinir.
  uint32_t son=hatAn;bool hat=son&&int32_t(now-son)<3000;   // diger cekirdek yeni yazmis olabilir, fark eksi cikabilir
  if(hat&&(hatBit&16)){testte=true;digitalWrite(IGN,(hatBit&32)!=0);digitalWrite(FINISHED,(hatBit&64)!=0);}
  else if(testte){testte=false;digitalWrite(IGN,on);digitalWrite(FINISHED,LOW);}
  bool key=(digitalRead(KONTAK)==LOW)!=hatTers;
  if(key)kontakGoruldu=true;
  else if(!kontakGoruldu)key=true; // guc gelince kontagi beklemeden acil
  if(key!=raw){raw=key;changed=now;}
  if(raw!=on && now-changed>=(raw?40u:400u)){    // kapanista daha uzun bekle: anahtardaki titreme cihazi kapatmasin
    audioEnabled=false;mp3::dur();if(pcmStream)xStreamBufferReset(pcmStream);on=raw;started=now;
    caliyor=test=bekle=false;sira=0;
    sesBiten=0;istek=0;kontakOn=on;
    if(!testte){digitalWrite(FINISHED,LOW);digitalWrite(IGN,on);}
    Serial.println(on?"Kontak ON":"Kontak OFF");
  }
  bool btn=digitalRead(TEST_BUTTON)==LOW;
  int cmd=Serial.available()?Serial.read():-1;
  if(((btn&&!prevBtn)||cmd=='t'||cmd=='T') && !caliyor && !bekle){
    Serial.println("TEST: anons");test=true;cal(0);
  }
  prevBtn=btn;
  int iste=!on||testte?0:hat?int(hatIstek):digitalRead(PLAY_REQ)?-1:0;   // -1: kablodan, sirayla
  if(iste!=istek){
    istek=iste;
    if(iste){
      if(now-istekAt>3500)sira=0;          // uzun aradan sonra yeni acilis
      int n=iste>0?iste-1:sira;sesBiten=0;
      if(n<4){test=false;bekle=true;cal(n);sira=n+1;}
      if(!hat)digitalWrite(FINISHED,LOW);
    }else{
      if(bekle&&caliyor)caliyor=false;
      bekle=false;sesBiten=0;if(!testte)digitalWrite(FINISHED,LOW);
    }
    istekAt=now;
  }
  if(now-lastReport>=1500){
    lastReport=now;
    Serial.printf("Kontak=%d GP10=%d GP9=%d parca=%d\n",int(on),digitalRead(PLAY_REQ),digitalRead(FINISHED),caliyor?calan+1:0);
    if(mp3::calis&&mp3::kareSay)Serial.printf("MP3 %lu kare, kare basi %lu us, bos yigin %u, bos RAM %u\n",(unsigned long)mp3::kareSay,(unsigned long)(mp3::cozumUs/mp3::kareSay),unsigned(uxTaskGetStackHighWaterMark(mp3::is)),unsigned(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)));
  }
  bool playing=caliyor;size_t count=dilSes?dilSes->ornek:parca[calan].uzunluk;
  audioEnabled=(on && !caliyor && !bekle && pcmStream);
  if(sesSil){sesSil=false;if(pcmStream)xStreamBufferReset(pcmStream);}
  size_t got=audioEnabled?xStreamBufferReceive(pcmStream,music,sizeof(music),0)/2:0;
  mp3::toplamCikan=mp3::toplamCikan+got;
  for(int i=0;i<256;i++){
    int16_t sample=playing && pos<count?int32_t(dilSes?adpcm(pos):parca[calan].veri[pos])*SES/100*sesDuzey/100:0;
    if(!playing&&on){
      int32_t v=i<int(got)?int32_t(music[i])*sesDuzey/100:0;
      v+=tonOrnek();if(!ag::konus)v+=ag::rxOrnek()*(sesDuzey+30)/100;sample=constrain(v,-32767,32767);
    }
    block[2*i]=block[2*i+1]=int32_t(sample)*(65536*GENEL/100);
    if(playing)pos++;
  }
  if(speaker.write((uint8_t*)block,sizeof(block))!=sizeof(block)){
    Serial.println("I2S yazma hatasi");delay(25);
    return;
  }
  size_t bytes=speaker.readBytes((char*)inputSamples,sizeof(inputSamples));
  if(bytes==sizeof(inputSamples))ag::mikIsle(inputSamples,256);
  mikTakili=ag::mikVar;
  uint32_t level=ag::mikVar?ag::mikSeviye:0;
  micPeak=max(level,uint32_t(micPeak*9/10));
  if(playing && pos>=count+1920){          // 80 ms: DMA'daki son ses de ciksin
    caliyor=false;
    if(bekle){sesBiten=calan+1;digitalWrite(FINISHED,HIGH);}
    else if(test){if(calan<3)cal(calan+1);else{test=false;Serial.println("Bitti");}}
  }
}
