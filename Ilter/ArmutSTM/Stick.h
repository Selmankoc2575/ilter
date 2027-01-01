// A disconnected stick cannot generate movement until centred.
namespace stick {
bool enabled=false,pressed=false,raw=false;
uint32_t changed=0,down=0,repeat=0;
int px=0,py=0;
// Yon kaydi (pref.padding): 128 = ogrenildi, 1 = eksenler yer degistirir, 2 = sag/sol ters, 4 = yukari/asagi ters
bool ogren=false;
void oku(int&x,int&y){
 int a=analogRead(A0)-512,b=analogRead(A1)-512;
 uint8_t y0=(pref.padding&128)?pref.padding:0;
 x=(y0&1)?b:a;y=(y0&1)?a:b;
 if(y0&2)x=-x;
 if(y0&4)y=-y;
}
void begin(){
 if(!JOYSTICK_AKTIF)return;
 analogReadResolution(10);pinMode(A2,INPUT_PULLUP);
 int x=analogRead(A0),y=analogRead(A1);
 enabled=abs(x-512)<170&&abs(y-512)<170;
 ogren=enabled&&(!(pref.padding&128)||!digitalRead(A2)); // acilista kola basili tutunca yeniden sorar
 Serial.println(enabled?"Joystick OK":"Joystick off / centre at boot");
}
void poll(){
 if(!enabled){                                         // acilista bulunamadiysa bekle: 1.5 sn ortada ve sakin durursa ac
  static uint32_t bas=0,son=0;static int x0=0,y0=0;
  if(!JOYSTICK_AKTIF||millis()-son<50)return;son=millis();
  int x=analogRead(A0),y=analogRead(A1);
  if(abs(x-512)>=170||abs(y-512)>=170||abs(x-x0)>40||abs(y-y0)>40||!digitalRead(A2)){bas=millis();x0=x;y0=y;return;}
  if(millis()-bas<1500)return;
  enabled=true;raw=pressed=false;Serial.println("Joystick sonradan bulundu");
 }
 uint32_t t=millis();bool sw=!digitalRead(A2);
 if(raw!=sw){raw=sw;changed=t;}
 if(pressed!=raw&&t-changed>=35){
  pressed=raw;lastInput=t;
  if(pressed)down=t;
  else if(asleep){asleep=false;light();}
  else if(page==Telsiz&&!asleep){if(t-down<250)back();}      // basili tutmak konusur
  else if(t-down>=700){if(page==Home)ev::uzunBas();else back();}
  else if(page==Lock)kilitAc();
  else selectKey();
 }
 if(pressed||asleep||page==Lock)return;
 int x,y;oku(x,y);
 int dx=0,dy=0;
 if(abs(x)>abs(y)&&abs(x)>250)dx=x>0?1:-1;
 else if(abs(y)>250)dy=y>0?1:-1;
 if(!dx&&!dy){px=py=0;return;}
 bool first=dx!=px||dy!=py;
 if(!first&&int32_t(t-repeat)<0)return;
 px=dx;py=dy;repeat=t+(first?400:165);lastInput=t;
 moveKey(dx,dy);
}
}
// Kol nasil takilirsa takilsin dogru calissin: kullaniciya iki yon sor ve kaydet.
namespace stick {
bool devam(uint32_t son){return kontakAcik()&&!isPressed()&&int32_t(millis()-son)<0;}
bool ortala(uint32_t son){
 for(uint32_t t=millis();millis()-t<200;delay(5)){
  if(!devam(son))return false;
  if(abs(analogRead(A0)-512)>=150||abs(analogRead(A1)-512)>=150)t=millis();
 }
 return true;
}
// 0/1 eksen, isaret yonu verir. Kol 150 ms ayni yonde tutulmali.
bool yonOku(int&eksen,int&isaret,uint32_t son){
 int se=-1,si=0;uint32_t t=millis();
 while(devam(son)){
  int a=analogRead(A0)-512,b=analogRead(A1)-512,e=-1,i=0;
  if(abs(a)>300&&abs(a)>2*abs(b)){e=0;i=a>0?1:-1;}
  else if(abs(b)>300&&abs(b)>2*abs(a)){e=1;i=b>0?1:-1;}
  if(e!=se||i!=si){se=e;si=i;t=millis();}
  if(e>=0&&millis()-t>=150){eksen=e;isaret=i;return true;}
  delay(5);
 }
 return false;
}
void sor(const char*yon,const char*ok){
 fillRect(0,0,240,320,0);
 printAt(68,40,"Joystick ayar\375",dim,0);
 printAt((240-8*3*int(strlen(ok)))/2,110,ok,mint,0,3);
 printAt((240-8*2*int(strlen(yon)))/2,190,yon,txt,0,2);
 printAt(52,284,"Ge\347mek i\347in dokun",dim,0);
}
}
void joyOgret(){
 if(!stick::ogren||!kontakAcik())return;
 while(isPressed()&&kontakAcik())delay(5);
 for(int deneme=0;deneme<3;deneme++){
  uint32_t son=millis()+30000;int e1,i1,e2,i2;
  stick::sor("YUKARI it","^");
  if(!stick::ortala(son)||!stick::yonOku(e1,i1,son))break;
  fillRect(0,100,240,130,0);printAt(72,160,"Tamam, b\375rak",mint,0);
  if(!stick::ortala(son))break;
  stick::sor("SA\320A it",">");
  if(!stick::yonOku(e2,i2,son))break;
  if(e1==e2){fillRect(0,100,240,130,0);printAt(56,160,"Tekrar deneyelim",txt,0);delay(900);continue;}
  pref.padding=128|(e2==1?1:0)|(i2<0?2:0)|(i1>0?4:0);
  storePref();stick::ogren=false;
  fillRect(0,100,240,130,0);printAt(80,160,"Kaydedildi",mint,0);
  if(stick::ortala(millis()+5000))delay(300);
  break;
 }
 stick::ogren=false;
 while(isPressed()&&kontakAcik())delay(5);
 lastInput=millis();
}
void joySor(){stick::ogren=stick::enabled;joyOgret();}
