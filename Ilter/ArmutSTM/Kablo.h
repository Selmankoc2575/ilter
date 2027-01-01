// Kartlar arasindaki kablolari tek tek dener. Test sirasinda kontak ekrani kapatmaz.
namespace boot{extern int hatParca,hatHata;extern bool eskiEsp;extern cw::KontakDurum hat;extern uint8_t testBit;bool hatSor();}
namespace stick{extern bool enabled;}
namespace kablo {
uint8_t adim=0,iz12=0,iz14=0,iz10=0;uint32_t an=0;bool tamam=false,hatIyi=false;uint32_t gpsIlk=0,sensorAn=0,joyAn=0;uint32_t izler[8]={};
// iz: her adimda okunan deger. Adimlar: 0 hepsi 0, 1 GP8=1, 2 GP9=1, 3 PB13=1
constexpr uint8_t B12=2,B14=4,B10=8;
int durum(int i){                                       // 0 bekle 1 iyi 2 kotu
 if(i==0)return !tamam?0:hatIyi?1:2;
 if(i==1)return !tamam||!hatIyi?0:iz12==B12?1:2;
 if(i==2)return !tamam||!hatIyi?0:iz14==B14?1:2;
 if(i==3)return !tamam||!hatIyi?0:iz10==B10?1:2;
 if(i==5)return nav::live()?1:2;
 if(i==7)return stick::enabled?1:2;
 return diag::motion.enabled()?1:2;
}
const char*alt(int i){
 int d=durum(i);
 switch(i){
  case 0:return d==0?"Deneniyor":d==1?"\307al\375\376\375yor":boot::eskiEsp?"ESP32 eski, ArmutSes'i y\374kle":"GP11-GP15 ve GND'ye bak";
  case 1:return d==0?"Bekliyor":d==1?"\307al\375\376\375yor":iz12==B14&&iz14==B12?"PB14 ile yer de\360i\376mi\376":iz12&B12?"Hep a\347\375k, k\375sa devre olabilir":"Kopuk ya da yanl\375\376 yerde";
  case 2:return d==0?"Bekliyor":d==1?"\307al\375\376\375yor":iz12==B14&&iz14==B12?"PB12 ile yer de\360i\376mi\376":iz14&B14?"Hep a\347\375k, k\375sa devre olabilir":"Kopuk ya da yanl\375\376 yerde";
  case 3:return d==0?"Bekliyor":d==1?"\307al\375\376\375yor":iz10&B10?"Hep a\347\375k, k\375sa devre olabilir":"Kopuk ya da yanl\375\376 yerde";
  case 4:return !hatIyi?"Bilinmiyor":boot::hat.anahtar?"U\347lar birle\376ik":"U\347lar ayr\375k";
  case 7:{static char s[48];int x=analogRead(A0),y=analogRead(A1);bool b=!digitalRead(A2);
   if(x<40&&y<40)return "X ve Y 0: 3.3V gelmiyor";
   if(x>980&&y>980)return "X ve Y en \374stte: GND kopuk";
   snprintf(s,48,"X %d  Y %d  %s%s",(x+8)/16*16,(y+8)/16*16,b?T("bas\375l\375"):"",d==1?"":T("  kol ortada de\360il"));return s;}
  case 5:return d==1?"Veri geliyor":nav::bayt-gpsIlk>60?"Veri bozuk, h\375z deneniyor":digitalRead(PA10)?"Veri yok: TX/RX ters olabilir":"Hat 0: VCC, GND, TX'e bak";
  case 6:{static char h[48];bool sd=digitalRead(D14),sc=digitalRead(D15);
   if(d==1){snprintf(h,48,T("\335vme var  Pusula %s  Bas\375n\347 %s"),T(diag::mag.enabled()?"var":"yok"),T(diag::bar.enabled()?"var":"yok"));return h;}
   if(!sd&&!sc)return "Hatlar 0: 3.3V gelmiyor";
   if(!sd)return "SDA 0: PB9 kablosuna bak";
   if(!sc)return "SCL 0: PB8 kablosuna bak";
   if(diag::motion.state==diag::Unknown){snprintf(h,48,T("Farkl\375 ivme \347ipi: %02X"),diag::motion.id);return h;}
   return "Cevap yok: SDA/SCL ters mi?";}
 }
 return "";
}
void boya(){
 baslik("Kablo testi");
 const char*u[]={"Veri hatt\375","PB12 - GP8  kontak","PB14 - GP9  ses bitti","PB13 - GP10  ses iste","Anahtar  GP7 - GND","GPS","HW-290  ivme ve pusula","Joystick"};
 for(int i=0;i<8;i++){int y=38+i*29,d=i==4?(hatIyi?boot::hat.anahtar!=(duzen::ek.yedek[0]!=0)?1:0:0):durum(i);
  kutu(6,y,228,27,8,KART);daire(20,y+13,6,d==1?YESIL:d==2?KIRMIZI:SOLUK);
  yazi(34,y,u[i],F1,BEYAZ,196);yazi(34,y+13,alt(i),F1,d==2?TURUNCU:SOLUK,196);}
 dugme(6,274,111,40,duzen::ek.yedek[0]?"Kontak: ters":"Kontak: d\374z",duzen::ek.yedek[0],TURUNCU);dugme(123,274,111,40,"Sesi dene",true,mint);
}
void ac(){adim=iz12=iz14=iz10=0;tamam=hatIyi=false;boot::eskiEsp=false;kontak::test=true;boot::hatParca=0;gpsIlk=nav::bayt;memset(izler,0,sizeof izler);diag::ensure();sensorAn=millis();boot::testBit=0;digitalWrite(PB13,LOW);boot::hatSor();an=millis();yenile();}
void tik(){
 if(millis()-an<(hatIyi||!tamam?120u:700u))return;
 bool v=boot::hatSor();uint8_t b=1<<adim;
 static uint8_t y12=0,y14=0,y10=0;static bool yh=true;if(!adim){y12=y14=y10=0;yh=true;}
 if(v){if(digitalRead(PB12))y12|=b;if(digitalRead(PB14))y14|=b;if(boot::hat.gp10)y10|=b;}else yh=false;
 adim=(adim+1)&3;if(!adim){iz12=y12;iz14=y14;iz10=y10;hatIyi=yh;tamam=true;}
 boot::testBit=adim==1?32:adim==2?64:0;digitalWrite(PB13,adim==3);boot::hatSor();an=millis();
 if(!diag::motion.enabled()&&millis()-sensorAn>3000){diag::detect();sensorAn=millis();}
 for(int i=0;i<8;i++){                                  // yalniz degisen satiri ciz
  if(i==7){if(millis()-joyAn<200)continue;joyAn=millis();}
  uint32_t z=2166136261u;for(const char*q=alt(i);*q;q++)z=(z^uint8_t(*q))*16777619u;z=z*31+durum(i)+(i==4&&hatIyi?boot::hat.anahtar*4:0);
  if(z!=izler[i]){izler[i]=z;yenile(0,38+i*29,240,28);}
 }
}
void bas(){static const cw::Nota n[]={{523,160,60,0},{659,160,60,0},{784,260,60,0}};ses::ton(n,3);}
void dokun(Point p){if(p.y<268)return;if(p.x<120){duzen::ek.yedek[0]^=1;duzen::ekKirli=true;yenile(0,36,240,284);}else bas();}
bool geri(){go(AyarSayfa);return true;}
void kapat(){
 digitalWrite(PB13,LOW);boot::testBit=0;kontak::test=false;kontak::farkli=0;
 if(tamam&&hatIyi)kontak::kabloIyi=iz12==B12;
 boot::hatSor();
}
}
