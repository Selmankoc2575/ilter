#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <initializer_list>
#include <math.h>
#include "Ayarlar.h"
#include "Display.h"
#include "Font.h"
#include "Arayuz.h"
#include "Calc.h"
#include "Art.h"
#include "Model.h"
#include "Volume.h"
#include "Card.h"
#include "Link.h"
#include "monocypher.h"
#include <strings.h>
#include <ctype.h>
#include "Sensors.h"
#include "Instrument.h"
extern uint32_t acilisNedeni;
namespace panel {
enum Page{Home,Calculator,Notes,Watch,Calendar,Convert,Weather,Settings,Lock,Pin,Writer,Number,Wiki,Elements,Atlas,Files,Controls,Packages,GPSView,Sound,Cevir,
 Cekmece,Videolar,Oynat,Muzik,Galeri,Resim,Kitaplik,Oku,Saat,Calar,EveDon,HizGos,Adim,Fener,Acil,Qr,Ton,Yapilacak,OzelGun,Duvar,ParcaSec,Mesaj,Telsiz,Telefon,IlkYardim,Kartlar,Kaydedici,Yuruyus,Klavye,AyarSayfa,Hizli,KabloTest,PusulaAyar,DilSec,SystemInfo};
Page page=Lock;
bool touch=false,done=false,numMode=false,pinError=false;
int key=0,err=0,slot=0,year=0,month=0;
uint32_t lastInput=0,paintAt=0;
char expression[49]={},result[32]={},pin[9]={};
constexpr char digits[]="1234567890+-*/.()<=C";
constexpr char letters[]="ABC\307DEFG\320HI\335JKLMNO\326PRS\336TU\334VYZ_<#";
constexpr char symbols[]="1234567890.,?!:;+-*/()@%=\'&/$_<#";
constexpr char pinKeys[]="123456789<0X";
constexpr char numKeys[]="1234567890.-<C=";
static_assert(sizeof(letters)==33 && sizeof(symbols)==33,"key count");
constexpr uint16_t bg=0x0863,card=0x1927,txt=0xF7BF,dim=0xA558,warm=0xFD48,rose=0xFAEC;
const uint16_t accents[]={0x4F37,0x5DFF,0xFED0,0xDBBF};
uint16_t mint=accents[0];
const char *titles[]={"Men\374","Hesap","Notlar","Kronometre","Takvim","Birimler","Sens\366r","Ayarlar","Wiki","\336ifre","Not yaz","De\360er"};
#include "Privacy.h"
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
void center(int y,const char*s,uint16_t fg=txt,int size=1){
  if(dil::acik()&&size<3){ui::eskiYaz(0,y,240,s,fg,bg,size,true);return;}
  printAt((240-int(strlen(s))*8*size)/2,y,s,fg,bg,size);
}
void slice(int x,int y,const char*s,int n,uint16_t color){
  char t[31]={};strncpy(t,s,n);printAt(x,y,t,color);
}
void enterCalc(char ch){
  err=0;
  if(ch=='C'){expression[0]=result[0]=0;done=false;return;}
  if(ch=='='){
    if(!expression[0])return;
    MathInput input(expression);err=input.answer(result);done=!err;return;
  }
  if(done){
    if(strchr("+-*/",ch))strcpy(expression,result);
    else if(ch!='<')expression[0]=0;
    done=false;
  }
  int n=strlen(expression);
  if(ch=='<'){if(n)expression[n-1]=0;return;}
  if(n>=48){err=4;return;}
  expression[n]=ch;expression[n+1]=0;
}
void blit(int x,int y,int w,int h,const uint8_t* p){
  beginPixels(x,y,w,h);
  while(h--){
    int k=0;for(int i=0;i<w;i++){uint16_t c=colors565[*p++];rowPixels[k++]=c>>8;rowPixels[k++]=c;}
    hiz::gonder(rowPixels,k);
  }endPixels();
}
void box(int x,int y,int w,int h,uint16_t c){
  fillRect(x+3,y,w-6,h,c);fillRect(x,y+3,w,h-6,c);
}
void border(int x,int y,int w,int h,uint16_t c){
  fillRect(x+3,y,w-6,2,c);fillRect(x+3,y+h-2,w-6,2,c);
  fillRect(x,y+2,2,h-4,c);fillRect(x+w-2,y+2,2,h-4,c);
}
void clockText(char* b){snprintf(b,12,"%02d:%02d",nowDate.h,nowDate.min);}
const char* sayfaAdi(){return page==Cevir?"\307eviri":page==GPSView?"GPS / Konum":page==Packages?"SD Uygulamalar":page==Elements?"Periyodik Tablo":page==Atlas?"D\374nya Atlas\375":page==Files?"Dosyalar":privateEdit?"Kasa":page==Settings?"Saat ve Tarih":page==Convert?"Birim \307evirici":titles[page];}
void header(){
  ui::ciz(0,0,240,37,[]{ui::dolgu(0,0,240,37,bg);ui::simge(8,9,ui::K_SOL,mint);ui::yazi(32,9,sayfaAdi(),ui::F2,ui::BEYAZ,196);});
}
void pinStatus(){
  const char* labels[]={"\336ifreni gir","Mevcut \376ifre","Yeni \376ifre","Yeni \376ifreyi tekrarla","Kasa kodu","Kasa kodu olu\376tur","Kasa kodunu tekrarla"};
  bool hata=pinError||blocked();const char*s=blocked()?"15 saniye bekle":pinError?"Hatal\375, yine dene":labels[phase];
  int n=phase>=OpenSafe?8:4,d=strlen(pin);
  ui::ciz(0,0,240,84,[&]{ui::dolgu(0,0,240,84,ui::ZEMIN);ui::yaziOrta(120,14,s,ui::F3,hata?ui::KIRMIZI:ui::BEYAZ);
    for(int i=0;i<n;i++){int x=120-(n-1)*12+i*24;ui::daire(x,60,7,i<d?mint:ui::KART2);}});
}
const char* keyset(){
  return page==Pin?pinKeys:page==Number?numKeys:page==Calculator?digits:numMode?symbols:letters;
}
struct Layout{int n,w,h,y,z;};
Layout layout(){
  if(page==Pin)return {3,72,48,86,2};
  if(page==Calculator)return {5,46,41,126,2};
  if(page==Number)return {5,46,50,118,2};
  return {8,30,36,145,1};
}
void tusBoya(int i,bool ince){
  Layout l=layout();int x=(240-l.n*l.w)/2+i%l.n*l.w,y=l.y+i/l.n*l.h;
  if(!ui::gorunur(x,y,l.w,l.h))return;
  char ch=keyset()[i],s[]={ch,0};bool o=key==i,ozel=page==Writer?i>=29:page==Pin?i==9||i==11:i>=10;
  uint16_t z=o?mint:ozel?ui::KART2:ui::KART,c=o?ui::SIYAH:ozel?mint:ui::BEYAZ;
  ui::kutu(x+2,y+2,l.w-4,l.h-4,ince?8:14,z);
  int cx=x+l.w/2,cy=y+l.h/2;const char*u=ch=='<'?"Sil":ch=='_'?"Bo\376":ch=='#'?(numMode?"ABC":"123"):page==Number&&ch=='='?"OK":s;
  if((ch=='X'&&page==Pin)||(ch=='<'&&ui::genislik(u,ince?ui::F1:ui::F2)>l.w-6))ui::simge(cx-10,cy-10,ui::K_SOL,c);
  else if(u!=s)ui::yaziOrta(cx,cy-(ince?7:9),u,ince?ui::F1:ui::F2,c,l.w-4);
  else if(ince)ui::yaziOrta(cx,cy-9,u,ui::F2,c);
  else ui::yaziOrta(cx,cy-12,ch=='*'?"x":u,ui::F3,c);
}
void button(int i){
  Layout l=layout();ui::ciz((240-l.n*l.w)/2+i%l.n*l.w,l.y+i/l.n*l.h,l.w,l.h,[&]{ui::dolgu(0,0,240,320,ui::ZEMIN);tusBoya(i,page==Writer);});
}
void keyboard(){
  Layout l=layout();int n=strlen(keyset());
  ui::ciz(0,l.y,240,320-l.y,[&]{ui::dolgu(0,0,240,320,ui::ZEMIN);for(int i=0;i<n;i++)tusBoya(i,page==Writer);});
}
void showInput(){
  using namespace ui;
  if(page==Pin){pinStatus();return;}
  if(page==Writer){
    const char* s=privateEdit?secret:saved.notes[slot];int n=strlen(s);
    char b[48];snprintf(b,48,"%d/112",n);
    ui::ciz(0,38,240,106,[&]{dolgu(0,38,240,106,ZEMIN);kutu(6,40,228,102,12,KART);
      if(!n)yazi(21,47,"Yazmaya ba\376la",F2,SOLUK);
      int x=16,y=46;for(int i=0;i<=n;i++){if(i==n){dolgu(x+1,y+1,2,16,mint);break;}char c[2]={s[i],0};int w=genislik(c,F2);if(x+w>226){x=16;y+=19;}yazi(x,y,c,F2,BEYAZ);x+=w;}
      yaziSag(226,126,b,F1,SOLUK);if(privateEdit)yazi(16,126,"Kasa, geri bas\375nca kaydeder",F1,mint);});
  }else if(page==Number){
    ui::ciz(0,40,240,76,[&]{dolgu(0,40,240,76,ZEMIN);yaziOrta(120,64,value[0]?value:"0",F3,mint);});
  }else{
    int n=strlen(expression);
    const char *msg[]={"","\335\376lemi kontrol et","S\375f\375ra b\366l\374nemez","Say\375 ya da parantez s\375n\375r\375","48 karakter s\375n\375r\375"};
    char a[30]={},b[30]={};strncpy(a,expression,min(n,26));if(n>26)strncpy(b,expression+26,24);
    ui::ciz(0,38,240,88,[&]{dolgu(0,38,240,88,ZEMIN);kutu(6,40,228,82,14,KART);
      if(!n)yaziSag(224,48,"\335\376lem gir",F2,SOLUK);else{yaziSag(224,46,a,F2,done?SOLUK:BEYAZ,212);if(n>26)yaziSag(224,65,b,F2,done?SOLUK:BEYAZ,212);}
      if(err)yaziSag(224,92,msg[err],F2,KIRMIZI);else if(done)yaziSag(224,90,result,F3,mint,212);});
  }
}
void option(int i,int y,const char*left,const char*right){
  static int o_;static const char*l_,*r_;static int y_;o_=i==key;l_=left;r_=right;y_=y;
  ui::ciz(8,y,224,29,[]{ui::dolgu(0,0,240,320,bg);ui::kutu(8,y_,224,29,8,o_?mint:card);
    ui::yazi(18,y_+6,l_,ui::F2,o_?bg:txt,140);ui::yaziSag(222,y_+6,r_,ui::F2,o_?bg:mint,120);});
}
void notesRow(int i){
  using namespace ui;int y=44+i*61;char b[30];snprintf(b,30,T("Not %d"),i+1);const char*s=saved.notes[i];
  ui::ciz(6,y,228,58,[&]{dolgu(0,0,240,320,ZEMIN);kutu(6,y,228,56,14,i==key?KART2:KART);kutu(16,y+10,36,36,10,renk(244,184,48));simge(24,y+18,K_YAZI,SIYAH);
    yazi(62,y+9,b,F2,BEYAZ);yazi(62,y+31,*s?s:"Bo\376, yazmak i\347in dokun",F1,SOLUK,164);});
}
void watchTime(){
  char b[32];formatWatch(b,watchMs());
  ui::ciz(0,56,240,44,[&]{ui::dolgu(0,56,240,44,bg);ui::yaziOrta(120,64,b,ui::F3,running?mint:txt);});
}
void watchScreen(){
  watchTime();
  for(int i=0;i<3;i++){
    char b[32]={},t[24];
    if(i<lapCount){formatWatch(b,laps[i]);snprintf(t,12,T("Tur %d"),lapCount-i);printAt(16,120+25*i,t,dim);printAt(128,120+25*i,b);}
  }
  option(0,198,running?"Durdur":elapsed?"Devam":"Ba\376lat","");
  option(1,235,"Tur",running?"+":"-");option(2,272,"S\375f\375rla",running?"-":"");
}
void calendar(){
  using namespace ui;char b[40],ay[12];snprintf(ay,12,"%s ",months[month-1]);snprintf(b,40,"%s %d",dil::acik()?T(ay):months[month-1],year);int a=weekday(year,month,1),son=monthDays(year,month);
  const char* gun[]={"Pt","Sa","\307a","Pe","Cu","Ct","Pz"};
  ui::ciz(0,40,240,280,[&]{
    dolgu(0,40,240,280,ZEMIN);simge(12,48,K_SOL,mint);simge(208,48,K_SAG,mint);yaziOrta(120,46,b,F3,BEYAZ);
    kutu(4,78,232,212,16,KART);
    for(int i=0;i<7;i++)yaziOrta(21+i*33,86,gun[i],F1,i>4?KIRMIZI:SOLUK);
    for(int d=1;d<=son;d++){
      int n=d-1+a,x=21+n%7*33,y=108+n/7*30;char t[4];snprintf(t,4,"%d",d);bool o=year==nowDate.y&&month==nowDate.m&&d==nowDate.d;
      if(o)daire(x,y+9,14,mint);yaziOrta(x,y,t,F2,o?SIYAH:n%7>4?renk(255,150,150):BEYAZ);}
    yaziOrta(120,300,"Ortaya dokun: bug\374n",F1,SOLUK);});
}
void convertScreen(){
  const Group& g=units[group];
  option(0,47,"T\374r",g.label);option(1,84,"Kaynak",g.unit[src]);
  option(2,121,"Hedef",g.unit[dst]);option(3,158,"De\360er",value);
  fillRect(0,194,240,96,bg);
  char b[40];formatValue(convertValue(strtod(value,nullptr),group,src,dst),b);
  ui::ciz(0,196,240,90,[&]{ui::dolgu(0,196,240,90,bg);ui::yaziOrta(120,212,b,ui::F3,mint);ui::yaziOrta(120,244,g.unit[dst],ui::F2,ui::BEYAZ);});
  center(295,"Sa\360/sol de\360i\376tir   Bas: A\347",dim);
}
const char *themes[]={"Mint","Mavi","Bal","Lila"};
const int lockTimes[]={0,1,3,5};
const char *timeouts[]={"Kapal\375","1 dk","3 dk","5 dk"};
void settings(){
  const char* names[]={"Saat","Dakika","G\374n","Ay","Y\375l","Renk","Kilit","Kaydet"};
  int values[]={edit.h,edit.min,edit.d,edit.m,edit.y};
  for(int i=0;i<8;i++){
    char b[18]={};
    if(i<5)snprintf(b,sizeof(b),"%02d",values[i]);
    option(i,42+i*32,i||!dil::acik()?names[i]:"Saat (0-23)",i==5?themes[saved.theme]:i==6?timeouts[saved.timeout]:i==7?"OK":b);
  }
  center(301,"Sa\360/sol de\360i\376tir",dim);
}
// Bugunun tarihi. Cincede ay once gelir: 12 ay 31 gun ("Pz" karsiligi ayni zamanda "gun" harfi)
void gunYaz(char*s,int n){
  const char*a=T(months[nowDate.m-1]),*g=T(days[weekday(nowDate.y,nowDate.m,nowDate.d)]);
  if(dil::acik()&&dil::secili==dil::Zh)snprintf(s,n,"%s%d%s %s",a,nowDate.d,T("Pz"),g);else snprintf(s,n,"%d %s %s",nowDate.d,a,g);
}
void kilitCiz(bool);
#include "Wiki.h"
#include "Depo.h"
#include "Apps.h"
#include "Unlock.h"
#include "Packages.h"
#include "Navigation.h"
#include "Direction.h"
namespace dilk{void adCiz(int i,int x,int y,uint16_t c);}
#include "Cevirici.h"
bool kilitTus=false;
#include "Yaz.h"
#include "Sayfa.h"
#include "Duzen.h"
#include "Uyg.h"
#include "Medya.h"
void kayitlariYaz();void joySor();void kilitCiz(bool);void kilitAc();void acilis();void arkaPlan();
#include "Vakit.h"
#include "Konum.h"
#include "Araclar.h"
namespace ev{void ciz(int,int,int,int);}
#include "Kablosuz.h"
#include "Rehber.h"
#include "Sistem.h"
#include "Ev.h"
#include "Cekmece.h"
#include "Kablo.h"
#include "Baglanti.h"

void render(){
  if(page>=Cekmece){syf().ac();return;}
  if(page==Weather){diag::openSensors();return;}
  if(page==Wiki){wiki::init();return;}
  if(page==Home){ev::mod=ev::Olagan;ev::ciz();return;}
  if(page==Lock){kilitCiz(false);return;}
  fillRect(0,0,240,320,bg);
  if(page!=Pin)header();
  if(page==Cevir){cevirici::ac();return;}
  switch(page){
    case Pin:case Calculator:case Number:case Writer:
      showInput();keyboard();
      break;
    case Notes:for(int i=0;i<4;i++)notesRow(i);if(!storageOK)center(292,"Kay\375t hatas\375",rose);break;
    case Watch:watchScreen();break;
    case Calendar:calendar();break;
    case Convert:convertScreen();break;
    case Elements:for(int i=0;i<118;i++)cell(i);elementInfo();break;
    case GPSView:nav::open(0);break;
    case Packages:cep::scan();cep::catalog();break;
    case Files:files::init();break;
    case Atlas:atlas();break;
    case Settings:settings();break;
    case Weather:break;
    default:break;
  }
}
bool clockEdited=false;
void go(Page next){
  if(next==Controls)next=Hizli;
  if(next==Sound)next=Muzik;
  if(page>=Cekmece&&next!=page&&syf().kapat)syf().kapat();
  if(page==Weather)diag::calibrating=false;
  if(page==Packages)cep::active=false;
  if(page==Wiki)wiki::disableScroll();
  bool wasSafe=privateEdit;
  if(page==Writer){if(privateEdit)safeClose();else commit();}
  if(next==Lock||page==Pin){crypto_wipe(confirmCode,sizeof(confirmCode));phase=Unlock;}
  if(page==Settings){mint=accents[saved.theme];commit();}
  if(pref.fx&&page==Home&&next>Home&&next!=Lock&&next!=Hizli&&next!=Klavye)acilis();
  if(next==Lock&&!mz::caliyor)kayitlariYaz();
  page=next;key=0;lastInput=millis();paintAt=lastInput;
  if(next==Lock||next==Pin){memset(pin,0,sizeof(pin));pinError=false;}
  if(next==Settings){edit=nowDate;clockEdited=false;}
  if(next==Calendar){year=nowDate.y;month=nowDate.m;}
  if(next==Writer)numMode=false;
  if(next==Notes)key=slot;
  if(next==Number)key=0;
  render();
}
void back(){
  if(page==Wiki&&wiki::retreat())return;
  if(page==Packages&&cep::active){cep::stop();return;}
  if(page==Files&&files::up())return;
  if(page>=Cekmece){if(syf().geri&&syf().geri())return;go(Home);return;}
  if(page==Pin&&phase!=Unlock){go(phase>=OpenSafe?Home:AyarSayfa);return;}
  if(page==Lock)kilitAc();
  else if(page==Home){if(ev::mod!=ev::Olagan){ev::mod=ev::Olagan;ev::ciz();}else go(Lock);}
  else if(page==Pin)go(Lock);
  else if(page==Settings)go(AyarSayfa);
  else if(page==Writer)go(privateEdit?Home:Notes);
  else if(page==Number)go(Convert);
  else go(Home);
}
void changeSetting(int v){
  if(key<5)clockEdited=true;
  switch(key){
    case 0:edit.h=wrap(edit.h+v,24);break;
    case 1:edit.min=wrap(edit.min+v,60);break;
    case 2:edit.d=1+wrap(edit.d-1+v,monthDays(edit.y,edit.m));break;
    case 3:edit.m=1+wrap(edit.m-1+v,12);break;
    case 4:edit.y=2000+wrap(edit.y-2000+v,100);break;
    case 5:saved.theme=wrap(saved.theme+v,4);mint=accents[saved.theme];break;
    case 6:saved.timeout=wrap(saved.timeout+v,4);break;
  }
  if(edit.d>monthDays(edit.y,edit.m))edit.d=monthDays(edit.y,edit.m);
  settings();
}
void changeUnit(int v){
  if(!key){group=wrap(group+v,7);src=0;dst=1;}
  if(key==1)src=wrap(src+v,units[group].count);
  if(key==2)dst=wrap(dst+v,units[group].count);
  convertScreen();
}
void moveKey(int dx,int dy){
  lastInput=millis();if(page>=Cekmece){if(syf().joy)syf().joy(dx,dy);return;}
  if(page==Wiki){wiki::moveFocus(dx,dy);return;}int old=key;
  switch(page){
    case Home:ev::joy(dx,dy);break;
    case Pin:case Writer:case Calculator:case Number:
      key=wrap(key+dx+dy*layout().n,int(strlen(keyset())));button(old);button(key);break;
    case Cevir:cevirici::gez(dx,dy);break;
    case GPSView:nav::move(dx,dy);break;
    case Packages:cep::move(dx,dy);break;
    case Files:files::move(dx,dy);break;
    case Elements:changeAtom(atom+dx+dy*10);break;
    case Atlas:travel(dx,dy);break;
    case Notes:key=wrap(key+dx+dy,4);notesRow(old);notesRow(key);break;
    case Watch:key=wrap(key+dx+dy,3);watchScreen();break;
    case Calendar:{
      int k=wrap((year-2000)*12+month-1+dx-dy*12,1200);
      month=k%12+1;year=k/12+2000;fillRect(0,40,240,249,bg);calendar();break;
    }
    case Settings:if(dy)key=wrap(key+dy,8);if(dx)changeSetting(dx);else settings();break;
    case Convert:if(dy)key=wrap(key+dy,4);if(dx)changeUnit(dx);else convertScreen();break;
    default:break;
  }
}
void selectKey(){
  lastInput=millis();if(page>=Cekmece){if(syf().bas)syf().bas();return;}
  switch(page){
    case Home:ev::bas();return;
    case Cevir:cevirici::bas();return;
    case Elements:changeAtom(atom+10);return;
    case Atlas:travel(10,0);return;
    case GPSView:return;
    case Packages:cep::select();return;
    case Files:files::openItem();return;
    case Wiki:wiki::activate();return;
    case Lock:return;
    case Pin:checkCode();return;
    case Notes:slot=key;go(Writer);return;
    case Writer:{
      char c=keyset()[key],*s=privateEdit?secret:saved.notes[slot];int n=strlen(s);
      if(privateEdit&&c!='#')dirtyVault=true;
      if(c=='#'){numMode=!numMode;keyboard();}
      else if(c=='<'){if(n)s[n-1]=0;}
      else if(n<112){s[n]=c=='_'?' ':c;s[n+1]=0;}
      showInput();return;
    }
    case Calculator:enterCalc(digits[key]);showInput();return;
    case Watch:watchAction(key);fillRect(0,112,240,82,bg);watchScreen();return;
    case Calendar:go(Calendar);return;
    case Convert:if(key==3)go(Number);else changeUnit(1);return;
    case Number:{
      char c=numKeys[key];int n=strlen(value);
      if(c=='='){
        if(!n||!strcmp(value,"-")||!strcmp(value,".")||!strcmp(value,"-."))strcpy(value,"0");
        go(Convert);return;
      }
      if(c=='C')value[0]=0;
      else if(c=='<'){if(n)value[n-1]=0;}
      else if(c=='-'){
        if(value[0]=='-')memmove(value,value+1,n);
        else if(n<12){memmove(value+1,value,n+1);value[0]='-';}
      }else if(n<12 && (c!='.'||!strchr(value,'.'))){value[n]=c;value[n+1]=0;}
      showInput();return;
    }
    case Settings:
      if(key==7){
        if(clockEdited){nowDate=edit;nowDate.sec=0;tickAt=millis();}
        go(Home);
      }else moveKey(0,1);
      return;
    default:go(Home);return;
  }
}
void tap(Point p){
  if(page==Lock)return;
  lastInput=millis();ses::tik();
  if(page==Home){ev::dokun(p);return;}
  if(page>=Cekmece){if(page!=Oynat&&page!=Calar&&page!=Klavye&&page!=Oku&&page!=Hizli&&page!=Fener&&page!=Duvar&&page!=Resim&&page!=Cekmece&&p.y<38&&p.x<90){back();return;}if(syf().dokun)syf().dokun(p);return;}
  if(page==Wiki){if(wiki::state==wiki::Fault&&p.y<70){go(Home);return;}if(!wiki::touchPoint(p))go(Home);return;}
  if(page!=Pin && page!=Home && p.y<40 && p.x<90){back();return;}
  if(page==Cevir){cevirici::dokun(p);return;}
  if(page==GPSView){nav::touchAt(p);return;}
  if(page==Weather){diag::action(p);return;}
  if(page==Packages){cep::tapAt(p);return;}
  if(page==Files){
    if(files::detail||files::count<0)selectKey();
    else if(p.y>=286)files::move(p.x<120?-1:1,0);
    else if(p.y>=69&&p.y<286&&(p.y-69)/31<files::count){key=(p.y-69)/31;selectKey();}
    return;
  }
  if(page==Elements){
    if(p.y>278)changeAtom(atom+(p.x<80?-1:p.x>160?1:10));
    else if(p.x>=3&&p.y>=48)for(int i=0;i<118;i++)if(atoms[i].x==1+(p.x-3)/13&&atoms[i].y==1+(p.y-48)/14){changeAtom(i);break;}
    return;
  }
  if(page==Atlas){if(p.y<68)travel(0,p.x<120?-1:1);else travel(p.x<80?-1:p.x>160?1:10,0);return;}
  if(page==Writer||page==Calculator||page==Pin||page==Number){
    Layout l=layout();int x=p.x-(240-l.n*l.w)/2,y=p.y-l.y;
    if(x<0||x>=l.w*l.n||y<0)return;
    int i=y/l.h*l.n+x/l.w;
    if(i>=int(strlen(keyset())))return;
    int before=key;key=i;button(before);button(key);selectKey();return;
  }
  if(page==Notes&&p.y>=44&&p.y<288){key=(p.y-44)/61;selectKey();}
  else if(page==Watch&&p.y>=198&&p.y<309){key=(p.y-198)/37;selectKey();}
  else if(page==Calendar){if(p.x<80)moveKey(-1,0);else if(p.x>160)moveKey(1,0);else selectKey();}
  else if(page==Settings&&p.y>=42&&p.y<298){key=(p.y-42)/32;if(key==7)selectKey();else changeSetting(p.x<120?-1:1);}
  else if(page==Convert&&p.y>=47&&p.y<195){key=(p.y-47)/37;if(key==3)selectKey();else changeUnit(p.x<120?-1:1);}
}
namespace boot {
enum Stage {Off,Logo,Speaking,Running};
Stage stage=Off;
uint32_t since=0;
constexpr int request=PB13,finished=PB14;
void show(){
 fillRect(0,0,240,320,0);
 beginPixels(64,76,112,160);
 int k=0;
 for(uint8_t b:ui::armutKisa){
  uint8_t a=(b&15)*17;uint16_t pix=((a>>3)<<11)|((a>>2)<<5)|(a>>3);
  for(int n=((b>>4&7)+1)*((b&128)?8:1);n;n--){rowPixels[k++]=pix>>8;rowPixels[k++]=pix;if(k==224){hiz::gonder(rowPixels,224);k=0;}}
 }
 endPixels();
}
// Ses ekrani bekler: once yazi cizilir, sonra ses istenir, ses bitince sonraki yaziya gecilir.
#include "AnonsSure.h"
constexpr uint32_t ara[4]={2000,400,300,0};      // ses bittikten sonra ekranda kalma, ms
// Ses ve yazi ayni dilde olsun: paket yoksa ikisi de Turkce
int dilNo(){return dil::acik()?dil::secili:0;}
uint32_t parcaSure(int i){return i<3?dilSure[dilNo()][i]:jenerikSure;}
void yaz(const char*s,uint16_t c){if(dil::acik()){ui::eskiYaz(0,250,240,s,c,0,1,true);return;}fillRect(0,250,240,20,0);printAt((240-8*int(strlen(s)))/2,252,s,c,0);}
int adim=0,harfSay=0;uint32_t kare=0,bitti=0;bool sesVar=false;
int hatParca=0;uint32_t hatDeneme=0;int hatHata=0;bool eskiEsp=false;cw::KontakDurum hat={};uint8_t testBit=0;
bool hatTaze(){return kontak::hatVar&&hatHata<4;}
// ESP32'ye veri hattindan kontagi sor, calinacak anonsu bildir. CRC'li oldugu icin tek tek kablolardan guvenilir.
bool hatSor(){
 auto&h=wiki::helper;h.begin();hatDeneme=millis();
 bool v=h.var,iyi=h.ask(cw::Kontak,hatParca|(duzen::ek.yedek[0]?8:0)|(kontak::test?16:0)|testBit|(uint32_t(min(int(duzen::v.sesDuzey),100)+1)<<8)|(uint32_t(dilNo())<<16),nullptr,0,30)&&h.frame.len==sizeof hat;
 if(iyi)memcpy(&hat,h.frame.payload,sizeof hat);
 else if(!h.koptu&&h.frame.good()&&h.frame.cmd==cw::Kontak&&h.frame.status)eskiEsp=true;
 h.var=v;
 if(!iyi){if(hatHata<100)hatHata++;return false;}
 hatHata=0;eskiEsp=false;kontak::hatVar=true;
 if(kontak::test)return true;
 kontak::hatAcik=hat.acik;kontak::hatAn=millis();
 if(bool(digitalRead(IGNITION))==bool(hat.acik))kontak::farkli=0;
 else if(++kontak::farkli>=3&&kontak::kabloIyi){kontak::kabloIyi=false;Serial.println("PB12-GP8 kablosu calismiyor, kontak veri hattindan okunuyor");}
 return true;
}
void hatTik(){
 auto&h=wiki::helper;
 if(stage==Running&&(vid::oynuyor||page==Oynat||page==Resim||(page==Telefon&&(telefon::aliyor||telefon::veriyor)))){
  if(h.kontakAn&&millis()-h.kontakAn<500){kontak::hatAcik=h.kontakAcik;kontak::hatAn=h.kontakAn;}return;}
 uint32_t ara=stage==Speaking?60:stage!=Running?150:hatHata>10?5000:kontak::farkli||kontak::kapaliAn||!kontak::kabloIyi?300:1000;
 if(page!=KabloTest&&millis()-hatDeneme>=ara)hatSor();
}
void ekranCiz(){
 kare=0;bitti=0;harfSay=0;
 if(adim==0){yaz("Sistem denetleniyor",txt);fillRect(40,280,160,4,card);}
 else if(adim==1){fillRect(40,280,160,4,mint);yaz("Her \376ey haz\375r",mint);}
 else if(adim==2)yaz("Ho\376 geldiniz",txt);
 else fillRect(0,0,240,320,0);
 if(!adim){if(eskiEsp)printAt(4,300,"ESP32 eski: ArmutSes'i y\374kle",warm,0);else if(!hatTaze())printAt(12,300,"ESP32 hatt\375 yok: GP11-GP15",warm,0);}
 digitalWrite(request,HIGH);hatParca=adim+1;hatSor();since=millis();
}
void oynat(uint32_t t){
 if(t-kare<40&&t>=kare)return;
 kare=t;
 if(adim==0){int w=min(160,int(t*160/(parcaSure(0)+ara[0])));if(w)fillRect(40,280,w,4,mint);}
 if(adim==3&&t<parcaSure(3)){
  static const char*const harf[]={"\335","L","T","E","R"};
  while(harfSay<5&&harfSay<int(t/170)){printAt(20+40*harfSay,96,harf[harfSay],(harfSay&1)?mint:txt,0,5);harfSay++;}
  for(int i=0;i<12;i++){ // ses cubuklari
   float e=1.f-t/float(parcaSure(3)+100);
   int h=4+int(56*e*fabsf(sinf((t+6000)*.006f+i*.9f)));
   fillRect(18+i*17,280-h,12,h,i&1?mint:warm);if(h<60)fillRect(18+i*17,220,12,60-h,0);
  }
 }
}
// true: butun acilis bitti
bool jenerik(){
 uint32_t t=millis()-since;
 oynat(t);
 if(!bitti){
  bool ses=hatTaze()?hat.biten==adim+1:digitalRead(finished);
  // Ilk parcada ESP32'nin acilmasi icin fazladan bekle. Cevap yoksa sessiz devam et.
  uint32_t sinir=parcaSure(adim)+(sesVar||adim?1200:5000);
  if(!ses&&t<sinir)return false;
  if(ses)sesVar=true;
  else Serial.println("Ses cevabi yok, ESP32 baglantisini kontrol et");
  digitalWrite(request,LOW);hatParca=0;bitti=max(uint32_t(1),t);
  return false;
 }
 if(t-bitti<ara[adim]||((hatTaze()?hat.biten!=0:digitalRead(finished))&&t-bitti<ara[adim]+500))return false;
 if(adim==3)return true;
 adim++;ekranCiz();
 return false;
}
}
void joyOgret();
namespace boot {
bool dilSoruldu=false;
bool ready(){
 if(!TEK_KART)hatTik();
 if(!kontakAcik()){
  if(stage!=Off){
   digitalWrite(request,LOW);hatParca=0;
   asleep=true;light();mz::caliyor=false;
   if(stage==Running)go(Lock);
   fillRect(0,0,240,320,0);
   stage=Off;
  }
  return false;
 }
 switch(stage){
  case Off:
   show();asleep=false;light();
   digitalWrite(request,LOW);adim=0;sesVar=dilSoruldu=false;stage=Logo;since=millis();Serial.println("Logo");break;
  case Logo:
   if(dil::secili&&!dilSoruldu&&millis()-since>600&&hatTaze()){dilSoruldu=true;dilk::kur(dil::secili);}
   if(millis()-since>=5000){
    stage=Speaking;if(!TEK_KART)ekranCiz();
   }
   break;
  case Speaking:
   if(TEK_KART||jenerik()){
    stage=Running;
    if(!touch||isPressed())calibrateNow();
    joyOgret();
    if(kontakAcik())go(Lock);
   }
   break;
  case Running:return true;
 }
 return false;
}
}
#include "Stick.h"
void beginAll(){
  pinMode(IGNITION,INPUT_PULLDOWN);pinMode(boot::finished,INPUT_PULLDOWN);
  pinMode(boot::request,OUTPUT);digitalWrite(boot::request,LOW);
  Serial.begin(115200);
  pinMode(TOUCH_IRQ,INPUT_PULLUP);
  const int pins[]={LCD_CS,LCD_DC,LCD_BL,TOUCH_CS,SD_CS};for(int p:pins){pinMode(p,OUTPUT);digitalWrite(p,p==LCD_BL?LOW:HIGH);}
  SPI.setMOSI(D11);SPI.setMISO(D12);SPI.setSCLK(D13);SPI.begin();
  delay(160);initDisplay();restore();mint=accents[saved.theme];setBuildTime();tickAt=millis();
  wiki::book.bagla(wiki::host);loadPref();duzen::yukle();duzen::ekYukle();dilk::basla();asleep=true;light();fillRect(0,0,240,320,0);nav::start();stick::begin();
}

void gesture(Point a,Point b){
 int dx=b.x-a.x,dy=b.y-a.y;
 if(page==Lock){if(dy<-30||(abs(dx)<24&&abs(dy)<24))kilitAc();return;}
 if(a.y<26&&dy>60&&dy>abs(dx)&&page!=Pin&&page!=Klavye&&page!=Telefon&&page!=Kaydedici&&page!=Calar&&page!=Oynat&&page!=Writer){go(Hizli);return;}
 bool kay=abs(dx)>=24||abs(dy)>=24;
 if(kay&&page==Home){if(ev::mod!=ev::Olagan)return;if(abs(dx)>40&&abs(dx)>abs(dy))ev::gec(dx<0?1:-1);else if(dy<-45)go(Cekmece);else if(dy>45)go(Hizli);return;}
 if(kay&&page>=Cekmece){if(syf().surukle)syf().surukle(dx,dy,a);return;}
 if(abs(dx)>40&&abs(dx)>abs(dy)){
   if(page==Packages&&!cep::active){moveKey(0,dx<0?1:-1);return;}
   if(page==GPSView||page==Atlas||page==Elements||page==Files){moveKey(dx<0?1:-1,0);return;}
 }
 if(!kay)tap(b);
}
void run(){
  nav::poll();

  static uint32_t prev=0;
  uint32_t ms=millis();uptime+=uint32_t(ms-prev);prev=ms;
  int old=nowDate.min;
  while(uint32_t(ms-tickAt)>=1000){tickAt+=1000;advance();}
  static bool tapped=false,waking=false;
  static Point first,last;
  static uint32_t seen=0,started=0;
  if(!boot::ready()){tapped=waking=false;mz::caliyor=false;delay(3);return;}
  arkaPlan();
  stick::poll();
  if(asleep){
    if(isPressed())waking=true;
    if(waking&&!isPressed()){asleep=waking=false;light();lastInput=ms;}
    delay(8);return;
  }
  if(page==Pin&&mistakes>=3&&!blocked()){mistakes=0;pinError=false;pinStatus();}
  if(old!=nowDate.min){
    if(page==Lock)kilitCiz(true);
    if(page==Home&&!tapped)ev::dakika();
    if(page==Calendar&&!nowDate.h&&!nowDate.min)render();
  }
  if(page==Watch&&running&&ms-paintAt>=50){paintAt=ms;watchTime();}
  int limit=lockTimes[saved.timeout];
  int idle=idleSecs[pref.sleepTime];
  ms=millis();                       // yukarida ekran cizilmis olabilir, eski zamanla cikarma tasar
  if(idle&&ms-lastInput>=uint32_t(idle)*1000){
    asleep=true;light();tapped=false;if(page!=Lock)go(Lock);return;
  }
  if(page!=Lock&&((page==Pin&&ms-lastInput>30000)||(limit&&ms-lastInput>=uint32_t(limit)*60000))){go(Lock);tapped=false;return;}
  Point raw;
  if(touch&&rawTouch(raw)){
    lastInput=seen=millis();last=screenPoint(raw);
    if(!tapped){first=last;tapped=true;started=seen;}
    else if(page==Home)ev::basili(first,last,seen-started);
  }else if(tapped){
    if(millis()-seen>55){tapped=false;if(page==Home&&ev::birakildi(last)){}else if(page==Cekmece&&seen-started>=600&&abs(first.x-last.x)<20&&abs(first.y-last.y)<20)cekmece::uzun(last);else if(page!=Telsiz&&seen-started>=800&&abs(first.x-last.x)<20&&abs(first.y-last.y)<20)back();else gesture(first,last);}
  }
  if(page>=Cekmece&&syf().tik)syf().tik();
  if(bildirimSon&&int32_t(millis()-bildirimSon)>=0){bildirimSon=0;if(page==Home)ev::ciz(0,268,240,42);else if(page>=Cekmece&&page!=Oynat&&page!=Resim)yenile(0,268,240,42);else if(page==Resim&&!gal::hata)gal::goster(cw::Pixels);}
  if(page==Wiki)wiki::step();
  if(page==GPSView)nav::update();
  if(page==Weather){diag::sampleSensors();diag::refresh();}
  if(page==Packages)cep::tick();

  if(page!=Oynat)delay(2);
}
}
void startPanel(){panel::beginAll();}
void servicePanel(){panel::run();}
