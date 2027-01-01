void evBasa();
void checkCode(){
 char c=pinKeys[key];int n=strlen(pin);pinError=false;
 if(c=='X'){back();return;}
 if(blocked()){pinStatus();return;}
 if(c=='<'){if(n)pin[n-1]=0;pinStatus();return;}
 pin[n++]=c;pin[n]=0;
 if(n<(phase>=OpenSafe?8:4)){pinStatus();return;}
 bool ok=false;Page next=Pin;
 if(phase==Current||phase==Unlock){
  uint8_t h[32];hashPin(h,pin);ok=crypto_verify32(h,pref.hash)==0;crypto_wipe(h,sizeof(h));
  if(ok){if(phase==Current)phase=NewCode;else {evBasa();next=Home;}}
 }else if(phase==NewCode||phase==SetSafe){
  strcpy(confirmCode,pin);phase=phase==NewCode?Again:RepeatSafe;ok=true;
 }else if(phase==Again||phase==RepeatSafe){
  if(strcmp(confirmCode,pin)){phase=phase==Again?NewCode:SetSafe;}
  else if(phase==Again){hashPin(pref.hash,pin);storePref();next=AyarSayfa;ok=true;}
  else {ok=safeOpen(true);next=Writer;}
  crypto_wipe(confirmCode,sizeof(confirmCode));
 }else {ok=safeOpen(false);if(ok)next=Writer;}
 crypto_wipe(pin,sizeof(pin));
 if(ok){
  if(next!=Pin||phase==NewCode)mistakes=0;
  if(next!=Pin){phase=Unlock;go(next);return;}
 }else{pinError=true;if(++mistakes>=3)blockedAt=millis();}
 pinStatus();
}
