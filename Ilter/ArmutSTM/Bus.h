#pragma once
// Open-drain I2C with bounded clock stretching. External pullups to 3V3.
namespace bus {
const int clk=D15,dat=D14;
void init(){pinMode(clk,OUTPUT_OPEN_DRAIN);pinMode(dat,OUTPUT_OPEN_DRAIN);digitalWrite(dat,HIGH);digitalWrite(clk,HIGH);delay(2);}
void waitBit(){delayMicroseconds(5);}
void low(){digitalWrite(clk,LOW);waitBit();}
bool high(){
 digitalWrite(clk,HIGH);
 uint32_t t=micros();
 while(!digitalRead(clk))if(micros()-t>700)return false;
 waitBit();return true;
}
bool idle(){return digitalRead(dat)&&digitalRead(clk);}
void stop(){low();digitalWrite(dat,LOW);high();digitalWrite(dat,HIGH);waitBit();}
bool recover(){
 digitalWrite(dat,HIGH);
 if(!high())return false;
 for(int i=0;i<9&&!digitalRead(dat);i++){low();if(!high())return false;}
 stop();return idle();
}
bool send(uint8_t x){
 for(int b=128;b;b>>=1){
  digitalWrite(dat,(x&b)?HIGH:LOW);waitBit();if(!high())return false;low();
 }
 digitalWrite(dat,HIGH);waitBit();if(!high())return false;
 bool ack=!digitalRead(dat);low();return ack;
}
bool address(int n,bool read=false){
 digitalWrite(dat,HIGH);waitBit();
 if(!high()||!digitalRead(dat))return false;
 digitalWrite(dat,LOW);waitBit();low();return send(n*2+read);
}
bool probe(int n){bool ok=address(n);stop();return ok&&idle();}
bool wr(int n,int reg,int val){bool ok=address(n)&&send(reg)&&send(val);stop();return ok&&idle();}
bool rd(int n,int reg,uint8_t *p,int len){
 bool ok=address(n)&&send(reg)&&address(n,true);
 for(int i=0;i<len&&ok;i++){
  digitalWrite(dat,HIGH);uint8_t v=0;
  for(int j=0;j<8;j++){if(!high()){ok=false;break;}v=(v<<1)|digitalRead(dat);low();}
  if(!ok)break;
  p[i]=v;digitalWrite(dat,i+1==len?HIGH:LOW);waitBit();ok=high();low();
 }
 stop();return ok&&idle();
}
int reg(int n,int r){uint8_t v;return rd(n,r,&v,1)?v:-1;}
}
