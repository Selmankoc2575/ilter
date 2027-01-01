#pragma once
#include "Bus.h"
namespace diag {
using bus::rd;using bus::wr;using bus::reg;
int16_t be(const uint8_t *p){return int16_t(p[0]*256+p[1]);}
int16_t le(const uint8_t *p){return int16_t(p[1]*256+p[0]);}
enum State {Missing,Unknown,Fault,Wait,Live,Stale,Overflow};
struct Sensor{
 const char *name;
 int addr=0,id=-1;
 State state=Missing;
 uint32_t errors=0,good=0,last=0;
 Sensor(const char* n):name(n){}
 void reset(){state=Missing;addr=0;id=-1;last=millis();}
 void fail(State s=Fault){if(state!=s||s==Fault)errors++;state=s;}
 bool enabled(){return state>=Wait;}
 void pass(){good++;last=millis();state=Live;}
 void pending(){if(millis()-last>1100)fail(Stale);}
} motion("Hareket"),mag("Pusula"),bar("Basinc");
Sensor *all[]={&motion,&mag,&bar};
char before[30],after[30];bool bypass=false,stuck=false;
int runs=0,clears=0;
float acc[3],gyro[3],field[3],bias[3],lo[3],hi[3],temp,pressure,base=1013.25f;
bool calibrating=false,calOK=false;
float zeroX=0,zeroY=0;
int16_t cf[11];
void scan(char *line){
 line[0]=0;
 for(int i=8;i<=119&&bus::idle();i++)if(bus::probe(i)&&strlen(line)<24)
  sprintf(line+strlen(line),"%02X ",i);
 if(!line[0])strcpy(line,"--");
}
void initMotion(){
 for(int a:{0x68,0x69})if(bus::probe(a)){
  motion.addr=a;motion.id=reg(a,0x75);
  // Ayni kartin yeni partilerinde MPU6500/9250 ya da benzeri cikabiliyor, ivme yazmaclari aynidir
  bool bilinen=false;for(int k:{0x68,0x69,0x70,0x71,0x72,0x73,0x74,0x75,0x98})bilinen|=motion.id==k;
  if(!bilinen){motion.fail(Unknown);continue;}
  motion.name=motion.id<0x70?"MPU6050":"MPU65xx";
  if(!wr(a,0x6b,1)){motion.fail();return;}delay(45);
  bypass=wr(a,0x6a,0)&&wr(a,0x37,2)&&reg(a,0x37)==2;
  if(!wr(a,0x6c,0)||!wr(a,0x1b,0)||!wr(a,0x1c,0)||!wr(a,0x1a,3)||!wr(a,0x19,9)||!wr(a,0x38,1)){motion.fail();return;}
  motion.state=Wait;return;
 }
}
void initMag(){
 for(int a:{0x1e,0x0d,0x2c})if(bus::probe(a)){
  mag.addr=a;bool ok=false;
  if(a==0x1e){
   mag.id=reg(a,10);if(mag.id!=72||reg(a,11)!=52||reg(a,12)!=51){mag.fail(Unknown);continue;}
   mag.name="HMC5883L";ok=wr(a,0,0x70)&&wr(a,1,0x20)&&wr(a,2,0);
  }else if(a==13){
   mag.id=reg(a,13);if(mag.id!=255){mag.fail(Unknown);continue;}
   mag.name="QMC5883L";ok=wr(a,11,1)&&wr(a,9,0x15);
  }else{
   mag.id=reg(a,0);if(mag.id!=0x80){mag.fail(Unknown);continue;}
   mag.name="QMC5883P";ok=wr(a,0x0b,0)&&wr(a,0x0a,5);
  }
  if(ok)mag.state=Wait;else mag.fail();return;
 }
}
void initBar(){
 for(int a:{0x77,0x76})if(bus::probe(a)){
  bar.addr=a;bar.id=reg(a,0xd0);
  if(bar.id!=0x55){bar.fail(Unknown);continue;}
  bar.name="BMP180";uint8_t b[22];
  if(!rd(a,0xaa,b,22)){bar.fail();return;}
  for(int i=0;i<11;i++)cf[i]=be(b+2*i);
  if(!cf[3]||cf[3]==-1||!cf[4]){bar.fail();return;}
  bar.state=Wait;return;
 }
}
bool compensate(int ut,int up){
 // BMP180 data sheet, oversampling 0. Wider intermediates for damaged data.
 int64_t x=((ut-int64_t(uint16_t(cf[5])))*uint16_t(cf[4]))>>15;
 if(x+cf[10]==0)return false;
 int64_t b5=x+(int64_t(cf[9])*2048)/(x+cf[10]);
 if(b5 < -6600 || b5>14000)return false;
 int64_t b6=b5-4000,sq=b6*b6>>12;
 int64_t b3=(4LL*cf[0]+((cf[7]*sq)>>11)+((cf[1]*b6)>>11)+2)>>2;
 int64_t x3=(((cf[2]*b6)>>13)+((cf[6]*sq)>>16)+2)>>2;
 int64_t b4=uint16_t(cf[3])*(x3+32768)>>15;
 if(b4<=0||up<=b3)return false;
 int64_t b7=(up-b3)*50000;
 int64_t p=b7<2147483648LL?2*b7/b4:(b7/b4)*2;
 if(p>130000)return false;
 p+=((((p>>8)*(p>>8)*3038)>>16)+((-7357*p)>>16)+3791)>>4;
 if(p<30000||p>110000)return false;
 temp=((b5+8)>>4)/10.f;pressure=p/100.f;return true;
}
void readBar(){
 int a=bar.addr;uint8_t b[2];
 if(!wr(a,0xf4,0x2e)){bar.fail();return;}delay(6);
 if(!rd(a,0xf6,b,2)){bar.fail();return;}
 int ut=uint16_t(be(b));
 if(!wr(a,0xf4,0x34)){bar.fail();return;}delay(6);
 if(rd(a,0xf6,b,2)&&compensate(ut,uint16_t(be(b))))bar.pass();else bar.fail();
}
void readMotion(){
 uint8_t b[14];int v=reg(motion.addr,0x3a);
 if(v<0){motion.fail();return;}if(!(v&1)){motion.pending();return;}
 if(!rd(motion.addr,0x3b,b,14)){motion.fail();return;}
 for(int i=0;i<3;i++){acc[i]=be(b+2*i)/16384.f;gyro[i]=be(b+8+2*i)/131.f;}
 motion.pass();
}
void readMag(){
 int a=mag.addr;int s=reg(a,a==13?6:9);
 if(s<0){mag.fail();return;}if(!(s&1)){mag.pending();return;}
 uint8_t b[6];if(!rd(a,a==13?0:3,b,6)){mag.fail();return;}
 if(a!=30&&(s&2)){mag.fail(Overflow);return;}
 for(int i=0;i<3;i++){
  int v=a==30?be(b+(i==0?0:i==1?4:2)):le(b+2*i);
  if(a==30&&v==-4096){mag.fail(Overflow);return;}
  field[i]=v;
  if(calibrating){lo[i]=min(lo[i],field[i]);hi[i]=max(hi[i],field[i]);}
 }
 mag.pass();
}
void detect(){
 ++runs;calibrating=false;
 for(auto s:all)s->reset();
 motion.name="Hareket";mag.name="Pusula";bar.name="Basinc";
 bypass=false;before[0]=after[0]=0;
 stuck=!bus::idle();if(stuck){++clears;stuck=!bus::recover();}
 if(!stuck){
  scan(before);initMotion();delay(20);scan(after);initMag();initBar();for(auto s:all)if(s->state==Missing&&s->good)s->errors++;stuck=!bus::idle();
 }
 char line[120];snprintf(line,sizeof line,"Tarama %d | once %s | sonra %s | bypass %d | SDA %d SCL %d",runs,before,after,bypass,digitalRead(D14),digitalRead(D15));Serial.println(line);
}
}
