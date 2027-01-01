#pragma once
#include <WiFi.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_random.h>
#include <esp_mac.h>
constexpr int KANAL=6;                                  // Ilter ile ayni olmali
#include "Telsiz.h"
#include "Sayfa.h"
static WiFiServer sunucu(80);static DNSServer dns;static Preferences kayit;
static char ad[14]="",oda[26]="";static uint32_t kimlik=0;static bool yeniAyar=false;
void telsizHavaya(const uint8_t*p,int n){static const uint8_t h[6]={255,255,255,255,255,255};esp_now_send(h,p,n);}
void telsizRastgele(uint8_t*p,int n){esp_fill_random(p,n);}
void telsizSesGeldi(const int16_t*,int,bool){}          // hoparlor yok
static void alindi(const esp_now_recv_info_t*b,const uint8_t*p,int n){telsiz::hamGeldi(p,n,b->rx_ctrl?b->rx_ctrl->rssi:0);}
static uint8_t harf(const char*&p){
  uint8_t c=*p++;if(c<128)return c;int e=c>=240?3:c>=224?2:1;uint32_t u=c&(e==1?31:e==2?15:7);while(e--&&(*p&192)==128)u=u<<6|(*p++&63);
  switch(u){case 286:return 208;case 287:return 240;case 304:return 221;case 305:return 253;case 350:return 222;case 351:return 254;}return u<256?u:'?';
}
static bool parametre(const char*yol,const char*k,char*o,int n){
  static char u[600];auto h=[](char c){return c<='9'?c-'0':(c|32)-'a'+10;};int L=strlen(k);
  for(const char*p=strchr(yol,'?');p;p=strchr(p,'&')){p++;if(strncmp(p,k,L)||p[L]!='=')continue;p+=L+1;int i=0;
    while(*p&&*p!='&'&&i<599){if(*p=='%'&&isxdigit(p[1])&&isxdigit(p[2])){u[i++]=h(p[1])*16+h(p[2]);p+=3;}else if(*p=='+'){u[i++]=' ';p++;}else u[i++]=*p++;}u[i]=0;
    const char*q=u;i=0;while(*q&&i<n-1){uint8_t c=harf(q);o[i++]=c<32?' ':c;}o[i]=0;return true;}
  return false;
}
static String utf(const char*s){                        // ISO-8859-9 -> UTF-8
  String o;for(;*s;s++){uint32_t c=uint8_t(*s);if(c<32)c=' ';switch(c){case 208:c=286;break;case 240:c=287;break;case 221:c=304;break;case 253:c=305;break;case 222:c=350;break;case 254:c=351;break;}if(c<128)o+=char(c);else{o+=char(0xC0|c>>6);o+=char(0x80|(c&63));}}
  return o;
}
static void cevap(WiFiClient&c,int kod,const char*tip,const uint8_t*p,size_t n,const char*ek=""){
  String h="HTTP/1.1 "+String(kod)+(kod==200?" OK":kod==204?" No Content":kod==302?" Found":" Hata")+"\r\nContent-Type: "+tip+"\r\nContent-Length: "+String(n)+"\r\nCache-Control: no-store\r\nConnection: close\r\n"+ek+"\r\n";
  c.write((const uint8_t*)h.c_str(),h.length());if(n)c.write(p,n);
}
static void metin(WiFiClient&c,const String&s,int kod=200){cevap(c,kod,"text/plain; charset=utf-8",(const uint8_t*)s.c_str(),s.length());}
static void http(){
  WiFiClient c=sunucu.accept();if(!c)return;
  static char b[1500];int n=0;uint32_t t=millis();
  while(n<int(sizeof b)-1&&millis()-t<1500){if(c.available()){b[n++]=c.read();if(n>3&&!memcmp(b+n-4,"\r\n\r\n",4))break;}else{if(!c.connected())break;delay(1);telsiz::tik(millis());}}
  b[n]=0;char*yol=strchr(b,' '),*son=yol?strstr(yol+1," HTTP"):nullptr;if(!son){c.stop();return;}yol++;*son=0;
  auto y=[&](const char*s){int L=strlen(s);return !strncmp(yol,s,L)&&(!yol[L]||yol[L]=='?');};
  if(y("/"))cevap(c,200,"text/html; charset=utf-8",SAYFA,sizeof SAYFA,"Content-Encoding: gzip\r\n");
  else if(y("/al")){
    char s[12]="0";parametre(yol,"son",s,12);uint32_t i=strtoul(s,nullptr,10),e=telsiz::gelenSon;if(i>e)i=0;if(e-i>16)i=e-16;
    String o=String(e)+"\t"+String(telsiz::kisiSayi())+"\t";bool ilk=true;for(auto&k:telsiz::kisi)if(k.kim){if(!ilk)o+=", ";ilk=false;o+=utf(k.ad);}o+="\t"+String(telsiz::hazir?1:0)+"\n";
    for(;i<e;i++){auto&m=telsiz::gelen[i%16];o+=String(m.sira)+"\t"+String(int(m.tur))+"\t"+String(m.no)+"\t"+utf(m.ad)+"\t";if(m.en!=cw::KONUM_YOK)o+=String(m.en/1e5,5)+"\t"+String(m.boy/1e5,5);else o+="\t";o+="\t"+utf(m.metin)+"\n";}
    metin(c,o);}
  else if(y("/yolla")){char m[122]="",s[4]="0";parametre(yol,"m",m,122);parametre(yol,"sos",s,4);uint32_t no;telsizRastgele((uint8_t*)&no,4);bool iyi=m[0]&&telsiz::yolla(s[0]=='1'?cw::MSos:cw::MYazi,no,cw::KONUM_YOK,cw::KONUM_YOK,m);metin(c,iyi?String(no):String("dolu"),iyi?200:503);}
  else if(y("/ayar")){if(strchr(yol,'?')){parametre(yol,"ad",ad,14);parametre(yol,"oda",oda,26);kayit.putBytes("ad",ad,14);kayit.putBytes("oda",oda,26);yeniAyar=true;}metin(c,utf(ad)+"\t"+utf(oda));}
  else if(y("/generate_204")||y("/gen_204"))cevap(c,204,"text/plain",nullptr,0);
  else if(y("/hotspot-detect.html"))cevap(c,200,"text/html",(const uint8_t*)"<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>",68);
  else cevap(c,302,"text/plain",nullptr,0,"Location: http://192.168.4.1/\r\n");
  t=millis();while(c.connected()&&millis()-t<40)delay(2);c.stop();
}
static void arkadasBasla(){
  Serial.begin(115200);kayit.begin("arkadas",false);
  kayit.getBytes("ad",ad,14);kayit.getBytes("oda",oda,26);ad[13]=oda[25]=0;
  WiFi.persistent(false);WiFi.mode(WIFI_AP_STA);WiFi.setSleep(false);WiFi.softAP(WIFI_AD,WIFI_SIFRE,KANAL,0,4);
  dns.start(53,"*",WiFi.softAPIP());sunucu.begin();
  uint8_t mac[6];esp_read_mac(mac,ESP_MAC_WIFI_STA);memcpy(&kimlik,mac+2,4);
  esp_now_peer_info_t p={};memset(p.peer_addr,255,6);p.channel=0;p.ifidx=WIFI_IF_STA;
  bool iyi=esp_now_init()==ESP_OK&&esp_now_register_recv_cb(alindi)==ESP_OK&&esp_now_add_peer(&p)==ESP_OK;
  Serial.println(iyi?"Ilter Arkadas hazir: 192.168.4.1":"ESP-NOW acilamadi");
  yeniAyar=ad[0]&&oda[0];
}
static void arkadasTur(){
  if(yeniAyar){yeniAyar=false;telsiz::kapat();if(ad[0]&&oda[0])telsiz::kur(ad,oda,kimlik);}
  telsiz::tik(millis());dns.processNextRequest();http();delay(1);
}
