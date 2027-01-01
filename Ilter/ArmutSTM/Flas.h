// Son flash bolumu (128 KB): bastaki 96 KB dil paketi, sondaki 32 KB dort ayar yuvasi.
// Ayarlar her kayitta siradaki bos yuvaya yazilir. Bolum ancak yuvalar dolunca silinir: kayit hizlanir, flash az yipranir.
namespace flas {
#ifdef SIMULATOR
void ayarOku(){eeprom_buffer_fill();}
bool ayarYaz(){eeprom_buffer_flush();eeprom_buffer_fill();return true;}
bool bos(uint32_t,uint32_t){return true;}bool yaz(uint32_t,const uint8_t*,uint32_t){return true;}bool sil(){return true;}
#else
constexpr uint32_t YUVA=0x08078000,YBOY=8192,ISARET=0x544F4C53;
static_assert(E2END+1==YBOY,"ayar boyu");
struct Iz{uint32_t im,sira,crc,ters;};
inline const uint8_t* yer(int i){return (const uint8_t*)(YUVA+i*YBOY);}
inline const Iz& iz(int i){return *(const Iz*)(yer(i)+YBOY-sizeof(Iz));}
bool gecerli(int i){auto&z=iz(i);return z.im==ISARET&&z.ters==~z.crc&&dil::crcAl(yer(i),YBOY-sizeof(Iz))==z.crc;}
int sonuncu(){int e=-1;for(int i=0;i<4;i++)if(gecerli(i)&&(e<0||iz(i).sira>iz(e).sira))e=i;return e;}
void ayarOku(){                                         // isaretsiz eski kayit bolumun en sonunda durur
 int e=sonuncu();const uint8_t*p=yer(e<0?3:e);
 for(uint32_t i=0;i<YBOY;i++)eeprom_buffered_write_byte(i,i<YBOY-sizeof(Iz)?p[i]:255);
}
bool bos(uint32_t a,uint32_t n){for(uint32_t i=0;i<n;i+=4)if(*(const volatile uint32_t*)(a+i)!=~0u)return false;return true;}
void tazele(){__HAL_FLASH_DATA_CACHE_DISABLE();__HAL_FLASH_DATA_CACHE_RESET();__HAL_FLASH_DATA_CACHE_ENABLE();}
bool yaz(uint32_t a,const uint8_t*p,uint32_t n){
 if(a<dil::PAKET||a+n>YUVA+4*YBOY)return false;
 HAL_FLASH_Unlock();__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_OPERR|FLASH_FLAG_WRPERR|FLASH_FLAG_PGAERR|FLASH_FLAG_PGPERR|FLASH_FLAG_PGSERR);
 bool iyi=true;for(uint32_t i=0;i<n&&iyi;i+=4){uint32_t v;memcpy(&v,p+i,4);if(v!=~0u)iyi=HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,a+i,v)==HAL_OK;}
 HAL_FLASH_Lock();tazele();return iyi&&!memcmp((const void*)a,p,n);
}
bool yuvayaYaz(int i,uint32_t sira){
 uint8_t b[128];uint32_t c=~0u;constexpr uint32_t N=YBOY-sizeof(Iz);
 for(uint32_t y=0;y<N;y+=sizeof b){uint32_t n=min(uint32_t(sizeof b),N-y);for(uint32_t k=0;k<n;k++)b[k]=eeprom_buffered_read_byte(y+k);c=dil::crcAl(b,n,c);if(!yaz(YUVA+i*YBOY+y,b,n))return false;}
 Iz z={ISARET,sira,c,~c};return yaz(YUVA+i*YBOY+N,(const uint8_t*)&z,sizeof z);
}
// Bolumu siler, ayarlari geri yazar. Dil paketi de silinir, yeniden yuklenir.
bool sil(){
 int e=sonuncu();uint32_t s=e<0?0:iz(e).sira;dil::hazir=false;
 FLASH_EraseInitTypeDef q={};q.TypeErase=FLASH_TYPEERASE_SECTORS;q.Sector=FLASH_SECTOR_7;q.NbSectors=1;q.VoltageRange=FLASH_VOLTAGE_RANGE_3;uint32_t h=0;
 HAL_FLASH_Unlock();bool iyi=HAL_FLASHEx_Erase(&q,&h)==HAL_OK;HAL_FLASH_Lock();tazele();
 return iyi&&yuvayaYaz(0,s+1);
}
bool ayarYaz(){
 int e=sonuncu();uint32_t s=e<0?0:iz(e).sira;
 for(int k=1;k<=4;k++){int i=(e+k)&3;if(bos(YUVA+i*YBOY,YBOY)&&yuvayaYaz(i,s+1))return true;}
 return sil();
}
#endif
}
