#pragma once
// SPI1 (ekran, dokunmatik, microSD) icin DMA'li hizli aktarim.
// DMA2 Stream0 Ch3 = RX, Stream3 Ch3 = TX (RM0383). DMA cevap vermezse kendiliginden SPI.transfer'e doner.
namespace hiz {
uint32_t ekranHz=12500000;
bool dma=HIZLI_DMA;
#if defined(SIMULATOR)
bool aktar(const uint8_t*tx,uint8_t*rx,uint32_t n){
 for(uint32_t i=0;i<n;i++){uint8_t v=SPI.transfer(tx?tx[i]:uint8_t(0xFF));if(rx)rx[i]=v;}
 return true;
}
void basla(const uint8_t*tx,uint32_t n){aktar(tx,nullptr,n);}
void bekle(){}
#else
bool surer=false,okur=false;
uint32_t sureUs=0,basladi=0;
static const uint8_t bosBayt=0xFF;
void dmaKur(const uint8_t*tx,uint8_t*rx,uint32_t n){
 __HAL_RCC_DMA2_CLK_ENABLE();
 DMA2_Stream3->CR=0;while(DMA2_Stream3->CR&DMA_SxCR_EN){}
 DMA2_Stream0->CR=0;while(DMA2_Stream0->CR&DMA_SxCR_EN){}
 DMA2->LIFCR=0x3Du|(0x3Du<<22);
 (void)SPI1->DR;(void)SPI1->SR;
 if(rx){
  DMA2_Stream0->PAR=uint32_t(&SPI1->DR);DMA2_Stream0->M0AR=uint32_t(rx);DMA2_Stream0->NDTR=n;DMA2_Stream0->FCR=0;
  DMA2_Stream0->CR=(3u<<25)|DMA_SxCR_PL_1|DMA_SxCR_MINC;
  DMA2_Stream0->CR|=DMA_SxCR_EN;
 }
 DMA2_Stream3->PAR=uint32_t(&SPI1->DR);DMA2_Stream3->M0AR=uint32_t(tx?tx:&bosBayt);DMA2_Stream3->NDTR=n;DMA2_Stream3->FCR=0;
 DMA2_Stream3->CR=(3u<<25)|DMA_SxCR_PL_0|DMA_SxCR_DIR_0|(tx?DMA_SxCR_MINC:0);
 okur=rx!=nullptr;surer=true;basladi=micros();
 sureUs=n*32+5000;             // en yavas 250 kHz icin bile yeterli
 SPI1->CR2|=SPI_CR2_TXDMAEN|(rx?SPI_CR2_RXDMAEN:0);
 DMA2_Stream3->CR|=DMA_SxCR_EN;
}
bool dmaBitir(){
 if(!surer)return true;
 uint32_t bayrak=okur?DMA_LISR_TCIF0:DMA_LISR_TCIF3;bool iyi=true;
 while(!(DMA2->LISR&bayrak))if(micros()-basladi>sureUs){iyi=false;break;}
 uint32_t t=micros();
 while((!(SPI1->SR&SPI_SR_TXE)||(SPI1->SR&SPI_SR_BSY))&&micros()-t<200){}
 SPI1->CR2&=~(SPI_CR2_TXDMAEN|SPI_CR2_RXDMAEN);
 DMA2_Stream3->CR=0;DMA2_Stream0->CR=0;
 (void)SPI1->DR;(void)SPI1->SR;       // OVR temizligi
 surer=false;
 if(!iyi){dma=false;Serial.println("DMA cevap vermedi, normal SPI kullaniliyor");}
 return iyi;
}
bool aktar(const uint8_t*tx,uint8_t*rx,uint32_t n){
 if(dma&&n>=16){dmaKur(tx,rx,n);return dmaBitir();}
 uint8_t b[64];
 while(n){
  uint32_t k=n>64?64:n;
  if(tx){memcpy(b,tx,k);tx+=k;}else memset(b,255,k);
  SPI.transfer(b,size_t(k));
  if(rx){memcpy(rx,b,k);rx+=k;}
  n-=k;
 }
 return true;
}
void bekle(){dmaBitir();}
// Gonderim surerken islemci sonraki satiri hazirlayabilir.
void basla(const uint8_t*tx,uint32_t n){if(dma&&n>=16)dmaKur(tx,nullptr,n);else aktar(tx,nullptr,n);}
#endif
void gonder(const uint8_t*tx,uint32_t n){aktar(tx,nullptr,n);}
}
