#pragma once
#include <EEPROM.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
namespace panel {
struct Date {int y,m,d,h,min,sec;};
Date nowDate,edit;
const char* months[]={"Ocak","\336ubat","Mart","Nisan","May\375s","Haziran","Temmuz","A\360ustos","Eyl\374l","Ekim","Kas\375m","Aral\375k"};
const char* days[]={"Pazartesi","Sal\375","\307ar\376amba","Per\376embe","Cuma","Cumartesi","Pazar"};
int wrap(int v,int n){return (v%n+n)%n;}
int monthDays(int y,int m){
  static const int lengths[]={31,28,31,30,31,30,31,31,30,31,30,31};
  return lengths[m-1]+(m==2&&y%4==0&&(y%100!=0||y%400==0));
}
int weekday(int y,int m,int d){
  static const int shift[]={0,3,2,5,0,3,5,1,4,6,2,4};
  if(m<3)y--;
  return (y+y/4-y/100+y/400+shift[m-1]+d+6)%7;
}
void setBuildTime(){
  const char *s=__DATE__,*t=__TIME__;int m=0;
  while(m<11&&strncmp(s,"JanFebMarAprMayJunJulAugSepOctNovDec"+m*3,3))m++;
  nowDate={atoi(s+7),m+1,atoi(s+4),atoi(t),atoi(t+3),atoi(t+6)};
}
uint32_t tickAt=0;uint64_t uptime=0;
void advance(){
  if(++nowDate.sec<60)return;
  nowDate.sec=0;if(++nowDate.min<60)return;
  nowDate.min=0;if(++nowDate.h<24)return;
  nowDate.h=0;if(++nowDate.d<=monthDays(nowDate.y,nowDate.m))return;
  nowDate.d=1;if(++nowDate.m<=12)return;
  nowDate.m=1;nowDate.y++;
}
struct Saved {
  uint32_t mark;
  char notes[4][113];
  uint8_t theme,timeout,reserved[2];
  uint32_t crc;
};
Saved saved={};
uint32_t checksum(const Saved& v){
  uint32_t n=2166136261u;
  const uint8_t* data=(const uint8_t*)&v;
  for(unsigned i=0;i<offsetof(Saved,crc);i++)n=(n^data[i])*16777619u;
  return n;
}
bool storageOK=true;
// Flash silme 1-2 sn ekrani durdurur. Birden cok kayit varsa hepsi tek seferde yazilir.
bool topla=false,flashBekler=false;
#include "Flas.h"
void flashYaz(){if(topla){flashBekler=true;return;}flas::ayarYaz();}
void restore(){
  static_assert(sizeof(Saved)<=E2END+1,"EEPROM size");
  flas::ayarOku();
  for(unsigned i=0;i<sizeof(saved);i++)((uint8_t*)&saved)[i]=eeprom_buffered_read_byte(i);
  if(saved.mark!=0x324d5043||saved.crc!=checksum(saved)||saved.theme>3||saved.timeout>3){
    memset(&saved,0,sizeof(saved));saved.mark=0x324d5043;
  }
  for(auto &note:saved.notes)note[112]=0;
}
void commit(){
  uint32_t crc=checksum(saved);
  if(crc==saved.crc&&storageOK)return;
  saved.crc=crc;
  for(unsigned i=0;i<sizeof(saved);i++)eeprom_buffered_write_byte(i,((uint8_t*)&saved)[i]);
  flashYaz();storageOK=true;
  for(unsigned i=0;i<sizeof(saved);i++)if(eeprom_buffered_read_byte(i)!=((uint8_t*)&saved)[i])storageOK=false;
}
uint64_t stopwatchStart=0,elapsed=0,laps[3]={};
bool running=false;
int lapCount=0;
uint64_t watchMs(){return elapsed+(running?uptime-stopwatchStart:0);}
void watchAction(int i){
  if(i==0){if(running)elapsed=watchMs();else stopwatchStart=uptime;running=!running;}
  if(i==1&&running){laps[2]=laps[1];laps[1]=laps[0];laps[0]=watchMs();lapCount++;}
  if(i==2&&!running){lapCount=0;elapsed=0;}
}
void formatWatch(char*s,uint64_t ms){
  uint32_t cs=(ms/10)%100,seconds=ms/1000;
  snprintf(s,32,"%02u:%02u:%02u.%02u",unsigned(seconds/3600),unsigned(seconds/60%60),unsigned(seconds%60),unsigned(cs));
}
struct Group {const char* label; int count; const char* unit[6];double factor[6];};
const Group units[]={
 {"Uzunluk",6,{"mm","cm","m","km","in\347","ft"},{.001,.01,1,1000,.0254,.3048}},
 {"K\374tle",5,{"mg","g","kg","ton","lb"},{.000001,.001,1,1000,.45359237}},
 {"S\375cakl\375k",3,{"Celsius","Fahrenhayt","Kelvin"},{1,1,1}},
 {"H\375z",3,{"km/sa","m/s","mph"},{1,3.6,1.609344}},
 {"Alan",4,{"cm2","m2","d\366n\374m","km2"},{.0001,1,1000,1000000}},
 {"Hacim",4,{"ml","litre","m3","cm3"},{.001,1,1000,.001}},
 {"Zaman",4,{"sn","dk","saat","g\374n"},{1,60,3600,86400}}};
int group=0,src=0,dst=1;
char value[14]="1";
double convertValue(double v,int g,int a,int b){
  if(g!=2)return v*units[g].factor[a]/units[g].factor[b];
  double c=a==1?(v-32)/1.8:(a==2?v-273.15:v);
  return b==1?c*1.8+32:(b==2?c+273.15:c);
}
void formatValue(double v,char* out){
  if(!isfinite(v)||fabs(v)>1e18){strcpy(out,"S\375n\375r a\376\375ld\375");return;}
  if(fabs(v)<1e-14)v=0;
  int exponent=0;
  if(fabs(v)>=1e10||(v&&fabs(v)<.0001)){
    while(fabs(v)>=10){v/=10;exponent++;}
    while(fabs(v)<1){v*=10;exponent--;}
  }
  auto whole=(uint64_t)fabs(v);unsigned frac=unsigned((fabs(v)-whole)*1000000+.5);
  if(frac==1000000){whole++;frac=0;}
  char *p=out;if(v<0)*p++='-';
  char tmp[18];int n=0;do{tmp[n++]=char('0'+whole%10);whole/=10;}while(whole);
  while(n)*p++=tmp[--n];
  if(frac){*p++='.';for(unsigned i=100000;i&&frac;i/=10){*p++=char('0'+frac/i);frac%=i;}}
  if(exponent)snprintf(p,10,"e%d",exponent);else *p=0;
}
}
