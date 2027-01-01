#pragma once
#include <Arduino.h>
#include <JPEGDEC.h>
#include <driver/spi_slave.h>
#include <driver/gpio.h>
#include <esp_heap_caps.h>
#include <esp_partition.h>
#include <esp_system.h>
#include <esp_ota_ops.h>
#include "WireFormat.h"
#include "DilPaket.h"

#include "freertos/stream_buffer.h"
static StreamBufferHandle_t pcmStream;
static volatile uint32_t micPeak=0;
static volatile bool audioEnabled=false,sesSil=false;
static constexpr auto readyLine=GPIO_NUM_2;
static cw::Frame *incoming,*outgoing;
static uint8_t *jpegData,*rgb,*duvar;          // PSRAM: gelen JPEG, ekrana hazir resim, duvar kagidi
static uint16_t *ara;                          // foto kucultme ara tamponu
static JPEGDEC decoder;
static bool validPicture=false,duvarVar=false;
static uint32_t received=0,expected=0;
static int araW=0,araH=0;
static volatile int sesDuzey=35,menuSes=35;static volatile uint32_t sesSahip=0;   // sesSahip: STM32 ses isteyince artar, telefondan calan birakir
static volatile bool telCalar=false;static void menuSesAyar(int d){if(d==menuSes&&telCalar)return;menuSes=d;sesDuzey=d;}
static volatile bool duvarKaydet=false;
// Ton dizisi: alarm, zamanlayici, metronom, ses ureteci
static cw::Nota notalar[64];
static volatile int notaSayi=0,notaNo=0;
static volatile bool notaDongu=false;
static volatile uint32_t notaSurum=0;
// Kontak ve anons bilgisi SPI hattindan da gider, GP8-GP9-GP10 kablolari yedektir.
static volatile int hatIstek=0,hatBit=0,hatDil=0;static volatile uint32_t hatAn=0;
static volatile bool kontakOn=false,hatTers=false,mikTakili=false;static volatile int sesBiten=0;
static void IRAM_ATTR readyOn(spi_slave_transaction_t*){gpio_set_level(readyLine,1);}
static void IRAM_ATTR readyOff(spi_slave_transaction_t*){gpio_set_level(readyLine,0);}
static int drawBlock(JPEGDRAW *block){
  if(block->x<0 || block->y<0 || block->iWidth<=0 || block->iHeight<=0 ||
     block->x+block->iWidth>int(cw::width) || block->y+block->iHeight>int(cw::rows))return 0;
  for(int j=0;j<block->iHeight;j++)
    memcpy(rgb+((block->y+j)*cw::width+block->x)*2,
           block->pPixels+j*block->iWidth,block->iWidth*2);
  return 1;
}
static bool decodePicture(){
  if(!expected || expected!=received || !decoder.openRAM(jpegData,received,drawBlock))return false;
  decoder.setPixelType(RGB565_BIG_ENDIAN);
  bool ok=decoder.getWidth()==int(cw::width) && decoder.getHeight()==int(cw::rows)
          && decoder.decode(0,0,0);
  decoder.close();
  return ok;
}
// Her boyda JPEG'i ekrana sigdirir. bit0: 90 derece cevir, bit1: ekrani doldur (kirp)
static int araEk=1,araYon=0;static bool araBuyuk=false;     // araEk: 1/8 bile buyukse her araEk pikselden biri
static void araBirak(){if(ara)free(ara);ara=nullptr;araBuyuk=false;}
static int araBlok(JPEGDRAW *b){
  for(int j=0;j<b->iHeight;j++){
    int y=b->y+j;if(y%araEk)continue;y/=araEk;if(y<0||y>=araH)continue;
    const uint16_t*k=b->pPixels+j*b->iWidth;
    if(araEk==1){
      int n=b->iWidth;if(b->x<0||b->x>=araW)break;
      if(b->x+n>araW)n=araW-b->x;
      memcpy(ara+size_t(y)*araW+b->x,k,n*2);
    }else for(int i=0;i<b->iWidth;i++){int x=b->x+i;if(x%araEk==0&&x/araEk<araW)ara[size_t(y)*araW+x/araEk]=k[i];}
  }
  return 1;
}
static int araOlcek=0;
static bool araKur(bool buyuk){                         // decoder acik olmali
  decoder.setPixelType(RGB565_LITTLE_ENDIAN);
  int w=decoder.getWidth(),h=decoder.getHeight();araYon=decoder.getOrientation();
  if(w<8||h<8){decoder.close();return false;}
  int bol=1;
  while(bol<8&&(w/(bol*2)>=int(cw::tamBoy)&&h/(bol*2)>=int(cw::width)))bol*=2;
  while(bol<8&&size_t(w/bol)*(h/bol)>290000)bol*=2;
  if(decoder.getJPEGType()==JPEG_MODE_PROGRESSIVE)bol=8;  // asamali dosyanin yalniz 1/8 on izlemesi cozulur
  araOlcek=bol==2?JPEG_SCALE_HALF:bol==4?JPEG_SCALE_QUARTER:bol==8?JPEG_SCALE_EIGHTH:0;
  int tw=(w+bol-1)/bol,th=(h+bol-1)/bol;araEk=1;
  while(size_t(tw/araEk)*(th/araEk)>290000)araEk++;
  araBirak();
  for(;!ara&&araEk<9;araEk++){                          // yer yoksa daha kucuk dene
    araW=(tw+araEk-1)/araEk;araH=(th+araEk-1)/araEk;ara=(uint16_t*)ps_malloc(size_t(araW)*araH*2);if(ara)break;
  }
  if(!ara){decoder.close();return false;}
  memset(ara,0,size_t(araW)*araH*2);araBuyuk=buyuk;return true;
}
static bool araCoz(){bool ok=decoder.decode(0,0,araOlcek);decoder.close();if(!ok)araBirak();return ok;}
static void araYerlestir(uint32_t secenek){
    int yon=araYon;
    // yon: EXIF 1 duz, 3 ters, 6 saat yonu, 8 ters saat yonu
    int donus=yon==3?2:yon==6?1:yon==8?3:0;
    if(secenek&1)donus=(donus+1)&3;
    bool yan=donus&1;int kw=yan?araH:araW,kh=yan?araW:araH;
    float ox=float(cw::width)/kw,oy=float(cw::tamBoy)/kh,o=(secenek&2)?max(ox,oy):min(ox,oy);
    if(!(secenek&2)&&o>2)o=2;
    float bx=(cw::width-kw*o)/2,by=(cw::tamBoy-kh*o)/2;
    for(int y=0;y<int(cw::tamBoy);y++)for(int x=0;x<int(cw::width);x++){
      float fx=(x+.5f-bx)/o-.5f,fy=(y+.5f-by)/o-.5f;uint16_t c=0;
      if(fx>-1&&fy>-1&&fx<kw&&fy<kh){
        fx=constrain(fx,0.f,kw-1.001f);fy=constrain(fy,0.f,kh-1.001f);
        int ix=fx,iy=fy;int ax=(fx-ix)*16,ay=(fy-iy)*16;uint32_t r=0,g=0,m=0;
        for(int k=0;k<4;k++){
          int sx=min(ix+(k&1),kw-1),sy=min(iy+(k>>1),kh-1),px,py;
          if(donus==0){px=sx;py=sy;}else if(donus==1){px=sy;py=araH-1-sx;}
          else if(donus==2){px=araW-1-sx;py=araH-1-sy;}else{px=araW-1-sy;py=sx;}
          uint16_t v=ara[size_t(py)*araW+px];int a=((k&1)?ax:16-ax)*((k>>1)?ay:16-ay);
          r+=(v>>11)*a;g+=((v>>5)&63)*a;m+=(v&31)*a;
        }
        c=uint16_t(((r>>8)<<11)|((g>>8)<<5)|(m>>8));
      }
      rgb[(y*cw::width+x)*2]=c>>8;rgb[(y*cw::width+x)*2+1]=c;
    }
}
#include "HamMedya.h"
static bool sigdir(uint32_t secenek){
  if(akis::hal==akis::Surer)return false;
  if(akis::hal==akis::Tamam&&ara&&araBuyuk){araYerlestir(secenek);return true;}
  if(!expected||expected!=received||!decoder.openRAM(jpegData,received,araBlok))return false;
  if(!araKur(false)||!araCoz())return false;
  araYerlestir(secenek);araBirak();return true;
}
// Duvar kagidi, karttaki kullanilmayan SPIFFS bolumunde saklanir (Huge APP semasinda var).
static const esp_partition_t* duvarBolum(){
  return esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,nullptr);
}
constexpr uint32_t duvarBoy=cw::width*cw::tamBoy*2,duvarIsaret=0x31525644;
static void duvarYukle(){
  auto p=duvarBolum();uint32_t m=0;
  if(p&&duvar&&p->size>=duvarBoy+4096&&esp_partition_read(p,0,&m,4)==ESP_OK&&m==duvarIsaret)
    duvarVar=esp_partition_read(p,4096,duvar,duvarBoy)==ESP_OK;
}
static void duvarSakla(){
  auto p=duvarBolum();if(!p||!duvar||p->size<duvarBoy+4096+4096)return;
  uint32_t n=(4096+duvarBoy+4095)/4096*4096;
  // Sektor sektor sil, arada SPI ve ses gorevlerine nefes ver
  for(uint32_t i=0;i<n;i+=4096){if(esp_partition_erase_range(p,i,4096)!=ESP_OK)return;delay(3);}
  static uint8_t gecici[1024];
  for(uint32_t i=0;i<duvarBoy;i+=1024){memcpy(gecici,duvar+i,1024);if(esp_partition_write(p,4096+i,gecici,1024)!=ESP_OK)return;}
  esp_partition_write(p,0,&duvarIsaret,4);
}
namespace ag{static uint8_t komut(const cw::Frame&,cw::Frame&);}
#include "IlkYardim.h"
#include "Translate.h"
#include "CeviriDil.h"
// Sistem sayfasi icin. Program boyu acilista bir kez olculur.
static uint32_t programBoy=0;
static cw::EspBilgi espBilgi(){
  cw::EspBilgi b={};b.isi=int8_t(constrain(temperatureRead(),-40.f,120.f));
  esp_reset_reason_t r=esp_reset_reason();
  b.neden=r==ESP_RST_POWERON?1:r==ESP_RST_BROWNOUT?2:r==ESP_RST_PANIC||r==ESP_RST_INT_WDT||r==ESP_RST_TASK_WDT||r==ESP_RST_WDT?3:r==ESP_RST_UNKNOWN?0:4;
  b.mhz=getCpuFrequencyMhz();b.bosRam=heap_caps_get_free_size(MALLOC_CAP_INTERNAL);b.psram=ESP.getPsramSize();b.bosPsram=ESP.getFreePsram();
  b.flash=ESP.getFlashChipSize();b.program=programBoy;b.calisma=millis()/1000;strcpy(b.surum,"6.0");return b;
}
static uint8_t processFrame(const cw::Frame& req,cw::Frame& reply){
  // jpegData'yi kullanan baska isler akan fotoyu birakir
  if(req.cmd==cw::Start||req.cmd==cw::DosyaAc||req.cmd==cw::MikAc){akis::iptal();araBirak();}
  if(req.cmd==cw::Mp3Basla||req.cmd==cw::Audio||req.cmd==cw::Silence)sesSahip=sesSahip+1;
  switch(req.cmd){
    case cw::Mp3Basla:return mp3::basla()?0:2;
    case cw::Mp3Ver:return mp3::al(req,reply);
    case cw::Mp3Son:if(!mp3::acik()||req.offset!=mp3::yazilan)return 3;mp3::son=true;return 0;
    case cw::FotoAk:return akis::basla(req.offset);
    case cw::FotoVer:return akis::al(req,reply);
    case cw::Audio:{
      uint8_t durum=0;mp3::dur();
      if(!audioEnabled||!req.len||(req.len&1)||xStreamBufferSpacesAvailable(pcmStream)<req.len)durum=7;
      else if(xStreamBufferSend(pcmStream,req.payload,req.len,0)!=req.len)durum=8;
      reply.len=2;reply.payload[0]=kontakOn;reply.payload[1]=0;
      reply.offset=audioEnabled?xStreamBufferSpacesAvailable(pcmStream):0;return durum;}
    case cw::Silence:
      mp3::dur();sesSil=true;notaSayi=0;return 0;
    case cw::SesDuzey:
      menuSesAyar(req.offset>100?100:req.offset);return 0;
    case cw::Ton:{
      int n=req.len/sizeof(cw::Nota);if(n>64)n=64;
      notaSayi=0;memcpy(notalar,req.payload,n*sizeof(cw::Nota));
      notaDongu=req.offset&1;notaNo=0;notaSurum++;notaSayi=n;return 0;}
    case cw::Meter:
      reply.offset=micPeak;return 0;
    case cw::Yanki:
      reply.len=req.len;memcpy(reply.payload,req.payload,req.len);return 0;
    case cw::Bilgi:
      reply.offset=cw::surum;reply.len=4;
      reply.payload[0]=jpegData&&rgb;reply.payload[1]=duvarVar;reply.payload[2]=duvarBolum()!=nullptr;reply.payload[3]=0;
      {cw::EspBilgi b=espBilgi();reply.len=4+sizeof b;memcpy(reply.payload+4,&b,sizeof b);}return 0;
    case cw::DilAl:{
      uint32_t d=req.offset>>24,y=req.offset&0xffffff;if(d>4||y>=dilPaket[d].n)return 5;
      uint32_t n=min(uint32_t(cw::span),dilPaket[d].n-y);reply.offset=y;reply.len=n;memcpy(reply.payload,dilPaket[d].v+y,n);return 0;}
    case cw::CevirDil:return cevirDil(req,reply);
    case cw::Idle:case cw::Ping:return 0;
    case cw::Start:
      if(!jpegData || !rgb)return 2;
      validPicture=false;received=expected=0;
      if(!req.offset || req.offset>cw::fotoSinir)return 2;
      expected=req.offset;return 0;
    case cw::Append:
      if(req.offset!=received || req.len>expected-received)return 3;
      memcpy(jpegData+received,req.payload,req.len);received+=req.len;return 0;
    case cw::Decode:
      validPicture=decodePicture();return validPicture?0:4;
    case cw::Sigdir:
      validPicture=sigdir(req.offset);return validPicture?0:4;
    case cw::DuvarYaz:
      if(!validPicture||!duvar)return 5;
      memcpy(duvar,rgb,duvarBoy);duvarVar=true;duvarKaydet=true;return 0;
    case cw::DuvarOku:
      if(!duvarVar||req.offset>duvarBoy-cw::span)return 5;
      reply.offset=req.offset;reply.len=cw::span;memcpy(reply.payload,duvar+req.offset,cw::span);return 0;
    case cw::Pixels:
      if(!validPicture || req.offset>duvarBoy-cw::span)return 5;
      reply.offset=req.offset;reply.len=cw::span;memcpy(reply.payload,rgb+req.offset,cw::span);return 0;
    case cw::Cevir:{                                    // offset: 1 EN>TR, 0 TR>EN
      char g[64];int n=req.len>63?63:req.len;memcpy(g,req.payload,n);g[n]=0;ceviri::C c;ceviri::cevir(g,req.offset!=0,c);
      reply.len=200;memset(reply.payload,0,200);strncpy((char*)reply.payload,c.s,199);return 0;}
    case cw::Veri:{                                     // ilk yardim rehberi
      if(req.offset>=sizeof ILKYARDIM)return 5;uint32_t n=sizeof ILKYARDIM-req.offset;if(n>cw::span)n=cw::span;
      reply.offset=req.offset;reply.len=n;memcpy(reply.payload,ILKYARDIM+req.offset,n);return 0;}
    case cw::Kontak:{
      if(int d=req.offset>>8&255)menuSesAyar(d>101?100:d-1);   // menudeki ses ayari, acilis sesine de uygulanir
      hatIstek=req.offset&7;hatTers=req.offset&8;hatDil=min(5u,unsigned(req.offset>>16&7));hatBit=req.offset&0x70;hatAn=millis();if(!hatAn)hatAn=1;
      cw::KontakDurum k={};k.acik=kontakOn;k.biten=sesBiten==(req.offset&7)?sesBiten:0;k.anahtar=digitalRead(7)==LOW;k.gp10=digitalRead(10);
      k.mikVar=mikTakili;k.psram=jpegData&&rgb;reply.len=sizeof k;memcpy(reply.payload,&k,sizeof k);return 0;}
    default:return ag::komut(req,reply);
  }
}
static void fatalS3(const char* msg){Serial.println(msg);vTaskDelete(nullptr);}
static void serverBegin(){
  Serial.begin(115200);
  pinMode(2,OUTPUT);digitalWrite(2,LOW);
  gpio_set_pull_mode(GPIO_NUM_11,GPIO_PULLUP_ONLY);
  incoming=(cw::Frame*)heap_caps_calloc(1,sizeof(cw::Frame),MALLOC_CAP_DMA|MALLOC_CAP_INTERNAL);
  outgoing=(cw::Frame*)heap_caps_calloc(1,sizeof(cw::Frame),MALLOC_CAP_DMA|MALLOC_CAP_INTERNAL);
  jpegData=(uint8_t*)ps_malloc(cw::fotoSinir);
  rgb=(uint8_t*)ps_malloc(duvarBoy);duvar=(uint8_t*)ps_malloc(duvarBoy);
  duvarYukle();programBoy=ESP.getSketchSize();
  if(!incoming || !outgoing)fatalS3("DMA memory error");
  if(!jpegData || !rgb)Serial.println("Resimler kapali - QSPI PSRAM sec");
  spi_bus_config_t bus={};
  bus.mosi_io_num=12;bus.miso_io_num=13;bus.sclk_io_num=1;
  bus.quadwp_io_num=-1;bus.quadhd_io_num=-1;bus.max_transfer_sz=sizeof(cw::Frame);
  spi_slave_interface_config_t dev={};
  dev.spics_io_num=11;dev.mode=0;dev.queue_size=1;
  dev.post_setup_cb=readyOn;dev.post_trans_cb=readyOff;
  if(spi_slave_initialize(SPI2_HOST,&bus,&dev,SPI_DMA_CH_AUTO)!=ESP_OK)fatalS3("SPI init error");
  Serial.println("Ilter S3 OK");
}
static void serverLoop(){
  spi_slave_transaction_t tr={};
  tr.length=sizeof(cw::Frame)*8;tr.tx_buffer=outgoing;tr.rx_buffer=incoming;
  if(spi_slave_transmit(SPI2_HOST,&tr,portMAX_DELAY)!=ESP_OK)fatalS3("SPI error");
  outgoing->init(incoming->cmd,incoming->seq);
  outgoing->status=(tr.trans_len==tr.length && incoming->good())?processFrame(*incoming,*outgoing):1;
  outgoing->crc=outgoing->sum();
}
