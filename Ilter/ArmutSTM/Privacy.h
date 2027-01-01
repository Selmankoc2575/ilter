struct Pref {
 uint32_t mark;
 uint8_t light,wall,hasVault,calibrated;
 Point cal[3];
 uint8_t hash[32],salt[16],nonce[24],tag[16],cipher[113];
 uint8_t sleepTime,fx,padding;
 uint32_t crc;
} pref;
static_assert(sizeof(Saved)<=512 && 512+sizeof(Pref)<=E2END+1,"EEPROM");
bool privateEdit=false,asleep=false,dirtyVault=false;
char secret[113]={},confirmCode[9]={};
uint8_t vaultKey[32];
alignas(8) static uint8_t workArea[32768];
enum Step {Unlock,Current,NewCode,Again,OpenSafe,SetSafe,RepeatSafe};
Step phase=Unlock;
uint32_t blockedAt=0;
unsigned mistakes=0;
bool blocked(){return mistakes>=3 && uint32_t(millis()-blockedAt)<15000;}
void hashPin(uint8_t* digest,const char* v){crypto_blake2b(digest,32,(const uint8_t*)v,4);}
uint32_t prefSum(){
 uint32_t h=2166136261u;
 for(unsigned i=0;i<offsetof(Pref,crc);i++)h=(h^((uint8_t*)&pref)[i])*16777619u;
 return h;
}
void storePref(){
 uint32_t c=prefSum();if(pref.crc==c&&storageOK)return;
 pref.crc=c;
 for(unsigned i=0;i<sizeof(pref);i++)eeprom_buffered_write_byte(512+i,((uint8_t*)&pref)[i]);
 flashYaz();
 for(unsigned i=0;i<sizeof(pref);i++)if(eeprom_buffered_read_byte(512+i)!=((uint8_t*)&pref)[i])storageOK=false;
}
void loadPref(){
 for(unsigned i=0;i<sizeof(pref);i++)((uint8_t*)&pref)[i]=eeprom_buffered_read_byte(512+i);
 if(pref.mark!=0x43455034||pref.crc!=prefSum()||pref.wall>2||pref.light<1||pref.light>10||pref.sleepTime>4){
  memset(&pref,0,sizeof(pref));pref.mark=0x43455034;pref.light=9;pref.sleepTime=2;pref.fx=1;
  hashPin(pref.hash,GIRIS_KODU);
 }
 touch=false;
 if(pref.calibrated==DOKUNMA_SURUM){
  rawTopLeft=pref.cal[0];rawTopRight=pref.cal[1];rawBottomLeft=pref.cal[2];
  determinant=(rawTopRight.x-rawTopLeft.x)*(rawBottomLeft.y-rawTopLeft.y)-(rawTopRight.y-rawTopLeft.y)*(rawBottomLeft.x-rawTopLeft.x);
  touch=abs(determinant)>=100000;
 }
}
void light(){analogWrite(LCD_BL,asleep?0:pref.light*25);}
bool safeOpen(bool create){
 if(create){
  uint32_t seed[]={HAL_GetUIDw0(),HAL_GetUIDw1(),HAL_GetUIDw2(),micros(),millis()};
  crypto_blake2b(pref.salt,16,(uint8_t*)seed,sizeof(seed));
 }
 crypto_argon2(vaultKey,32,workArea,{CRYPTO_ARGON2_ID,32,3,1},{(uint8_t*)pin,pref.salt,8,16},crypto_argon2_no_extras);
 crypto_wipe(workArea,sizeof(workArea));
 if(!create&&crypto_aead_unlock((uint8_t*)secret,pref.tag,vaultKey,pref.nonce,nullptr,0,pref.cipher,113)){
  crypto_wipe(secret,sizeof(secret));crypto_wipe(vaultKey,32);return false;
 }
 secret[112]=0;privateEdit=true;dirtyVault=create;return true;
}
void safeClose(){
 if(dirtyVault){
  uint8_t seed[141];memcpy(seed,pref.nonce,24);memcpy(seed+24,secret,113);
  uint32_t t=micros();memcpy(seed+137,&t,4);
  crypto_blake2b_keyed(pref.nonce,24,vaultKey,32,seed,sizeof(seed));crypto_wipe(seed,sizeof(seed));
  crypto_aead_lock(pref.cipher,pref.tag,vaultKey,pref.nonce,nullptr,0,(uint8_t*)secret,113);
  pref.hasVault=1;storePref();
 }
 crypto_wipe(secret,sizeof(secret));crypto_wipe(vaultKey,32);privateEdit=false;dirtyVault=false;
}
