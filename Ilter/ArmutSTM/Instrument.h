#pragma once
namespace diag {
constexpr uint16_t bg=0x08C4,txt=0xEF9F,mint=0x47B7,dim=0x8D58,red=0xFACC,amber=0xFE48,card=0x11C8;
void printAt(int x,int y,const char *s,uint16_t fg=txt,uint16_t back=bg,int z=1){
  if(ui::eskiMi(x,y,s,fg,back,z))return;
  int n=strlen(s);
  if(n>(240-x)/(8*z))n=(240-x)/(8*z);
  if(n<1||x<0||y<0||y+16*z>320)return;
  beginPixels(x,y,n*8*z,16*z);
  for(int r=0;r<16*z;r++){
    int k=0;
    for(int i=0;i<n;i++){
      uint8_t m=glyph[(uint8_t)s[i]][r/z];
      for(int b=0;b<8;b++){
        uint16_t c=m&(128>>b)?fg:back;
        for(int u=0;u<z;u++){rowPixels[k++]=c>>8;rowPixels[k++]=c;}
      }
    }
    hiz::gonder(rowPixels,k);
  }
  endPixels();
}
int page=0,istenen=0;
bool mapped=true;
uint32_t nextScan=0,paintAt=0;
const char *states[]={"YOK","KIMLIK?","OKUMA!","BEKLE","CANLI","DONDU","TASMA"};
const char *tabs[]={"Test","Egilim","Pusula","Hava"};
char cache[11][57];uint16_t ink[11];
void line(int n,uint16_t c,const char* fmt,...){
 char t[57]={};va_list ap;va_start(ap,fmt);vsnprintf(t,dil::acik()?57:29,T(fmt),ap);va_end(ap);
 if(!strcmp(cache[n],t)&&ink[n]==c)return;
 strcpy(cache[n],t);ink[n]=c;
 if(dil::acik()){ui::eskiYaz(8,37+18*n,226,t,c,bg);return;}
 for(int i=strlen(t);i<28;i++)t[i]=' ';
 printAt(8,37+18*n,t,c);
}
void button(int x,int y,int w,const char *s,bool on){
 fillRect(x,y,w,35,on?mint:card);
 if(dil::acik()){ui::eskiYaz(x+2,y+9,w-4,s,on?bg:txt,on?mint:card,1,true);return;}
 printAt(x+(w-int(strlen(s))*8)/2,y+9,s,on?bg:txt,on?mint:card);
}
void layout(){
 memset(ink,0,sizeof ink);
 fillRect(0,0,240,320,bg);
 printAt(8,10,"< Geri",mint);printAt(152,10,"HW-290",txt);
 fillRect(8,30,224,1,card);
 if(!mapped)button(6,240,228,"Dokun ve ekrani ayarla",true);
 else{
  button(5,240,111,"Tara",false);
  button(123,240,112,page==0?"Sayac sil":page==1?"Duz kabul":page==2?(calibrating?"Bitir":"Kalibre"):"0 metre",false);
 }
 for(int i=0;i<4;i++)button(60*i+1,281,58,tabs[i],i==page);
}
float tiltX(){return atan2f(acc[0],hypotf(acc[1],acc[2]))*57.29578f;}
float tiltY(){return atan2f(acc[1],hypotf(acc[0],acc[2]))*57.29578f;}
void dial(float x,float y,bool compass){
 // Draw a 96 x 96 window in one SPI transaction.
 int dx=roundf(38*constrain(x,-1.f,1.f)),dy=roundf(38*constrain(y,-1.f,1.f));
 beginPixels(72,73,96,96);
 for(int j=-48;j<48;j++){
  int k=0;
  for(int i=-48;i<48;i++){
   int r=i*i+j*j;
   uint16_t c=r>2116?bg:r>1936?dim:(i==0||j==0)?0x2AEB:card;
   if(compass&&abs(i*dy-j*dx)<68&&i*dx+j*dy>0&&r<1450)c=mint;
   if((i-dx)*(i-dx)+(j-dy)*(j-dy)<=30)c=compass?amber:mint;
   rowPixels[k++]=c>>8;rowPixels[k++]=c;
  }
  hiz::gonder(rowPixels,k);
 }
 endPixels();
}
void status(Sensor &s,int i){
 char a[8]="--",id[8]="--";
 if(s.addr)sprintf(a,"%02X",s.addr);
 if(s.id>=0)sprintf(id,"%02X",s.id);
 line(i,s.state==Live?mint:s.state==Wait?amber:red,"%-9s %s/%s %7s",T(s.name),a,id,T(states[s.state]));
 line(i+1,dim,"  Veri %-7lu Hata %lu",(unsigned long)s.good,(unsigned long)s.errors);
}
const char* hint(){
 if(!digitalRead(D15))return "SCL dusuk: PB8'i kontrol et";
 if(!digitalRead(D14))return "SDA dusuk: PB9'u kontrol et";
 if(!motion.addr&&!bar.addr&&!mag.addr)return "Guc, GND ve SDA/SCL kontrol";
 if(bar.id==0x58||bar.id==0x60)return "BMP/BME280 farkli surucu";
 for(auto s:all)if(s->state==Unknown)return "Adres var, kimlik farkli";
 if(motion.state!=Live)return "MPU: 68/69, besleme kontrol";
 if(mag.state==Overflow)return "Miknatislardan uzaklastir";
 if(mag.state!=Live)return bypass?"Pusula / AUX hatti kontrol":"MPU bypass acilamadi";
 if(bar.state!=Live)return "Basinc: 77 / baglanti";
 return "3 sensor veri gonderiyor";
}
bool wasBlank=false;
void paint(){
 if(!page){
  line(0,txt,"SDA %d  SCL %d    Tarama %d",digitalRead(D14),digitalRead(D15),runs);
  line(1,dim,"Once  %.21s",before);line(2,dim,"Sonra %.21s",after);
  for(int i=0;i<3;i++)status(*all[i],3+i*2);
  line(9,bypass?mint:amber,"Bypass %s   Kurtarma %d",bypass?T("ACIK"):"--",clears);
  line(10,amber,"%s",T(hint()));return;
 }
 Sensor &s=*all[page-1];bool blank=s.state!=Live;
 if(blank!=wasBlank){layout();wasBlank=blank;}
 status(s,0);
 if(blank){
  line(4,red,"Guncel olcum yok");
  line(6,amber,"%s",T(hint()));line(9,dim,"Yeniden tarama otomatik");return;
 }
 if(page==1){
  float x=tiltX()-zeroX,y=tiltY()-zeroY;
  dial(x/30,y/30,false);
  line(8,txt,"X %+4d   Y %+4d derece",int(roundf(x)),int(roundf(y)));
  line(9,dim,"mg %d %d %d",int(acc[0]*1000),int(acc[1]*1000),int(acc[2]*1000));
  line(10,mint,"d/s %d %d %d",int(gyro[0]),int(gyro[1]),int(gyro[2]));
 }else if(page==2){
  float x=field[0]-bias[0],y=field[1]-bias[1];
  float a=atan2f(y,x);
  dial(sinf(a),-cosf(a),true);
  if(calibrating)line(8,amber,"Tum eksenlerde yavas cevir");
  else if(hypotf(x,y)<1)line(8,red,"Yatay alan yetersiz");
  else line(8,txt,"%s %03d derece",T(calOK?"Manyetik":"Ham yon"),int(roundf(a*57.29578f)+360)%360);
  line(9,dim,"XYZ %d %d %d",int(field[0]),int(field[1]),int(field[2]));
  line(10,mint,calibrating?"Bitir icin tekrar dokun":"Duz tut / manyetik yon");
 }else{
  int t=roundf(temp*10),p=roundf(pressure*100);
  line(3,dim,"Sensor sicakligi");
  line(4,txt,"%s%d.%d C",t<0?"-":"",abs(t)/10,abs(t)%10);
  line(6,dim,"Atmosfer basinci");line(7,mint,"%d.%02d hPa",p/100,p%100);
  line(9,dim,"Referans %d hPa",int(roundf(base)));
  line(10,txt,"Yaklasik yukseklik %d m",int(roundf(44330*(1-powf(pressure/base,0.190295f)))));
 }
}
void rescan(){
 detect();nextScan=millis()+6000;paintAt=millis()-200;
}
void action(Point p){
 if(p.y>=279){calibrating=false;page=constrain(int(p.x)/60,0,3);layout();return;}
 if(p.y<235)return;
 if(p.x<120){rescan();return;}
 if(!page){for(auto s:all)s->good=s->errors=0;clears=0;}
 if(page==1&&motion.state==Live){zeroX=tiltX();zeroY=tiltY();}
 if(page==2&&mag.state==Live){
  if(!calibrating){
   for(int i=0;i<3;i++)lo[i]=hi[i]=field[i];
   calibrating=true;
  }else if(hi[0]-lo[0]>60&&hi[1]-lo[1]>60){
   for(int i=0;i<3;i++)bias[i]=(hi[i]+lo[i])/2;
   calOK=true;calibrating=false;
  }else{line(10,red,"Daha fazla cevir");delay(600);}
  layout();
 }
 if(page==3&&bar.state==Live)base=pressure;
}

void ensure(){static bool ready=false;if(!ready){bus::init();ready=true;}rescan();}
void openSensors(){ensure();page=istenen;istenen=0;layout();}
void sampleSensors(){
 static uint32_t lastSample=0,lastBar=0;
 uint32_t now=millis();
 if(now-lastSample>=45){
  lastSample=now;
  if(!bus::idle()){stuck=true;for(auto s:all)if(s->enabled())s->fail();}
  else{
   if(motion.enabled())readMotion();
   if(mag.enabled())readMag();
   if(bar.enabled()&&now-lastBar>=400){lastBar=now;readBar();}
  }
 }
 bool trouble=stuck;
 for(auto s:all)if(s->state!=Live&&s->state!=Wait)trouble=true;
 if(mag.state!=Live&&mag.state!=Wait)calibrating=false;
 if(trouble&&int32_t(now-nextScan)>=0&&!isPressed()&&!calibrating){rescan();return;}

}
void refresh(){if(millis()-paintAt>=160){paintAt=millis();paint();}}
}
