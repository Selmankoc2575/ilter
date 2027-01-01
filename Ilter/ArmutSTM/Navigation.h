// NMEA 0183, 9600 baud. USART1 on Nucleo F411RE. No commands are sent.
void gpsSaati(const char*,const char*);
namespace nav {
Uart receiver(PA_10, PA_9); // RX = D2, TX = D8 (STM32 core 3.1.0)
struct Location {
 double lat,lon;
 int used,visible,alt,speed,hdop,yon;
 bool linked,fix,seen,hasMotion,hasGga;
 uint32_t at,fixAt,skyAt,motionAt,ggaAt;
 uint8_t signal[12],prn[12];
} loc={};
char sentence[112];unsigned length=0;
int tab=0,zoom=0;
uint32_t painted=0,bayt=0,gecerli=0,hizAn=0,hizBayt=0;int hizNo=0;
bool mapOK=false;
int layerCache=-1,originX=0,originY=0;
bool fresh(uint32_t t){return uint32_t(millis()-t)<4500;}
bool live(){return loc.linked&&fresh(loc.at);}
bool fixed(){return live()&&loc.fix&&fresh(loc.fixAt);}
bool sky(){return loc.seen&&uint32_t(millis()-loc.skyAt)<10000;}
bool numeric(const char *s){
 if(!s||!*s)return false;
 if(*s=='-')s++;
 bool dot=false,digit=false;
 for(;*s;s++){if(*s=='.'&&!dot)dot=true;else if(*s>='0'&&*s<='9')digit=true;else return false;}
 return digit;
}
int number(const char* s,int hi=99){
 if(!numeric(s))return 0;
 double a=atof(s);return a>0&&a<=hi?int(a):0;
}
bool coord(const char* s,const char* hemi,bool lat,double& dst){
 if(!numeric(s)||!hemi[0]||hemi[1]||!strchr(lat?"NS":"EW",hemi[0]))return false;
 double v=atof(s);if(v<0||v>18000)return false;
 int d=int(v)/100;double m=v-d*100;
 if(m>=60||d+m/60>(lat?90:180))return false;
 dst=(d+m/60)*((hemi[0]=='S'||hemi[0]=='W')?-1:1);return true;
}
int hexDigit(char c){return c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:c>='a'&&c<='f'?c-'a'+10:-1;}
void parse(){
 char *star=strchr(sentence,'*');if(!star||strlen(star)!=3)return;
 uint8_t sum=0;for(char *p=sentence;p<star;p++)sum^=*p;
 if(hexDigit(star[1])!=sum/16||hexDigit(star[2])!=sum%16)return;
 *star=0;char* f[32]={sentence};int n=1;
 for(char* p=sentence;*p&&n<32;p++)if(*p==','){*p=0;f[n++]=p+1;}
 if(strlen(f[0])!=5||f[0][0]!='G')return;
 loc.at=millis();loc.linked=true;gecerli++;
 const char *type=f[0]+2;
 if(!strcmp(type,"GSV")&&n>=4){
  int pageNum=number(f[2]);if(!pageNum)return;
  if(pageNum==1){
   memset(loc.signal,0,sizeof(loc.signal));memset(loc.prn,0,sizeof(loc.prn));
   loc.visible=number(f[3]);loc.seen=true;loc.skyAt=millis();
  }
  for(int i=0;i<4&&i+4*(pageNum-1)<12&&7+4*i<n;i++){
   int k=i+4*(pageNum-1);loc.prn[k]=number(f[4+4*i],255);loc.signal[k]=number(f[7+4*i]);
  }
  return;
 }
 bool gga=!strcmp(type,"GGA")&&n>=10;
 bool rmc=!strcmp(type,"RMC")&&n>=8;
 if(!gga&&!rmc)return;
 bool good=gga?(number(f[6])>=1&&number(f[6])<=5):!strcmp(f[2],"A");
 if(gga){
  loc.ggaAt=millis();loc.hasGga=true;loc.used=number(f[7]);
  loc.hdop=numeric(f[8])&&atof(f[8])>0&&atof(f[8])<100?int(atof(f[8])*10+0.5):-1;
  loc.alt=numeric(f[9])&&fabs(atof(f[9]))<100000?int(atof(f[9])):-999999;
 }else{
  loc.hasMotion=good&&numeric(f[7])&&atof(f[7])>=0&&atof(f[7])<10000;
  if(loc.hasMotion){loc.speed=int(atof(f[7])*18.52+0.5);loc.motionAt=millis();}
  loc.yon=n>=9&&numeric(f[8])?int(atof(f[8])+0.5)%360:-1;
  if(good&&n>=10&&strlen(f[1])>=6&&strlen(f[9])==6)gpsSaati(f[1],f[9]);
 }
 int k=gga?2:3;double lat,lon;
 if(!good||!coord(f[k],f[k+1],true,lat)||!coord(f[k+2],f[k+3],false,lon)){loc.fix=false;return;}
 loc.lat=lat;loc.lon=lon;loc.fix=true;loc.fixAt=millis();
}
void feed(char c){
 if(c=='$'){length=1;return;}
 if(!length)return;
 if(c=='\r'||c=='\n'){sentence[length-1]=0;parse();length=0;return;}
 if(length>=sizeof(sentence)||c<32||c>126){length=0;return;}
 sentence[length++-1]=c;
}
// Veri geliyor ama anlasilmiyorsa kart baska hiza ayarli olabilir: 9600, 38400, 115200 sirayla denenir
void poll(){
 for(int n=0;n<256&&receiver.available();n++){feed(char(receiver.read()));bayt++;}
 if(gecerli||millis()-hizAn<4000)return;
 hizAn=millis();
 if(bayt-hizBayt>150){static const uint32_t h[]={9600,38400,115200};hizNo=(hizNo+1)%3;receiver.end();receiver.begin(h[hizNo]);length=0;}
 hizBayt=bayt;
}
void start(){receiver.begin(9600);}
void coordinate(char* b,double v,bool lat){
 unsigned long z=static_cast<unsigned long>(fabs(v)*100000+0.5);
 snprintf(b,22,"%lu.%05lu %c",z/100000,z%100000,lat?(v<0?'S':'N'):(v<0?'W':'E'));
}
void line(int y,const char *name,const char* value,uint16_t c){
 if(dil::acik()){ui::ciz(16,y-1,212,18,[&]{ui::dolgu(0,0,240,320,bg);ui::yazi(16,y-1,name,ui::F2,c,100);ui::yaziSag(226,y-1,value,ui::F2,c,120);});return;}
 char s[31];snprintf(s,sizeof(s),"%-12s%14s",name,value);printAt(16,y,s,c);
}
void dashboard(){
 char s[32],a[16]="--",b[16]="--";
 bool g=live()&&loc.hasGga&&fresh(loc.ggaAt);
 if(live()&&sky())snprintf(a,sizeof(a),"%d",loc.visible);
 if(g)snprintf(b,sizeof(b),"%d",loc.used);
 for(int i=0;i<2;i++){
  int x=8+i*114;box(x,76,110,66,card);
  printAt(x+10,82,i?"Kullan\375lan":"G\366r\374nen",dim,card);
  printAt(x+12,103,i?b:a,i?mint:txt,card,2);
 }
 if(fixed())coordinate(s,loc.lat,true);else strcpy(s,"--");line(155,"Enlem",s,txt);
 if(fixed())coordinate(s,loc.lon,false);else strcpy(s,"--");line(179,"Boylam",s,txt);
 if(fixed()&&g&&loc.alt!=-999999)snprintf(s,sizeof(s),"%d m",loc.alt);else strcpy(s,"--");line(203,"Rak\375m",s,mint);
 if(fixed()&&loc.hasMotion&&fresh(loc.motionAt))snprintf(s,sizeof(s),T("%d.%d km/sa"),loc.speed/10,loc.speed%10);else strcpy(s,"--");line(227,"H\375z",s,mint);
 if(fixed()&&g&&loc.hdop>=0)snprintf(s,sizeof(s),"%d.%d",loc.hdop/10,loc.hdop%10);else strcpy(s,"--");line(251,"HDOP",s,dim);
}
struct Layer {int w,h;double west,north,sx,sy;uint32_t offset;};
const Layer levels[]={{224,144,24,45.5,10,12.8,512},{1024,512,24,44,46,59,32768},{2048,1024,27.8,41.68,914,1200,557056}};
const uint16_t palette[]={0x11ae,0x2148,0x342d,0x2baf,0x2470,0x34b0,0x238c,0x6d55,0x08e6,0xffff};
bool window(int layer,int x0,int y0){
 if(layerCache==layer&&x0==originX&&y0==originY)return true;
 layerCache=-1;auto& l=levels[layer];
 // Reuse the Argon2 work area only while the vault is closed.
 for(int y=y0/16;y<=(y0+143)/16;y++)for(int x=x0/32;x<=(x0+223)/32;x++){
  poll();if(!wiki::book.read(l.offset+(y*(l.w/32)+x)*512,wiki::cache,512))return false;
  int dx=x*32-x0,dy=y*16-y0,lo=dx<0?-dx:0,hi=dx+32>224?224-dx:32;
  for(int j=0;j<16;j++)if(dy+j>=0&&dy+j<144)memcpy(workArea+(dy+j)*224+(dx+lo),wiki::cache+32*j+lo,hi-lo);
 }
 originX=x0;originY=y0;layerCache=layer;return true;
}
void plot(){
 bool have=fixed();int layer=0;
 if(have&&zoom!=1){
  layer=1;
  if(zoom!=2&&loc.lon>=27.8&&loc.lon<30.035&&loc.lat>40.83&&loc.lat<=41.68)layer=2;
 }
 int px=0,py=0,x0=0,y0=0;
 auto& l=levels[layer];bool regional=mapOK;
 if(have){
  px=int((loc.lon-l.west)*l.sx);py=int((l.north-loc.lat)*l.sy);
  if(px<0||py<0||px>=l.w||py>=l.h)regional=false;
  x0=constrain(px-112,0,l.w-224);y0=constrain(py-72,0,l.h-144);
 }
 if(regional&&!window(layer,x0,y0)){regional=false;mapOK=false;}
 if(!regional){px=int((180+loc.lon)*223/360);py=16+int((90-loc.lat)*111/180);x0=y0=0;}
 for(int y=0;y<144;y++){
  poll();
  for(int x=0;x<224;x++){
   int r=(x-px+x0)*(x-px+x0)+(y-py+y0)*(y-py+y0);
   int code=regional?workArea[224*y+x]:((y>=16&&y<128&&(land[(y-16)*28+x/8]&(128>>(x%8))))?3:0);
   uint16_t c=have&&r<=16?0xf981:have&&r<=36?txt:palette[code<10?code:0];
   rowPixels[2*x]=c>>8;rowPixels[2*x+1]=c;
  }
  beginPixels(8,70+y,224,1);hiz::gonder(rowPixels,448);endPixels();
 }
 fillRect(0,219,240,62,bg);
 center(220,!regional?(mapOK?"D\374nya":"D\374nya / GPSM.BIN yok"):layer==2?"\335stanbul / il\347eler":layer==1?"T\374rkiye / iller":"T\374rkiye",mint);
 if(have){char a[22],b[22],s[50];coordinate(a,loc.lat,true);coordinate(b,loc.lon,false);snprintf(s,sizeof(s),"%s  %s",a,b);center(242,s);}
 else center(242,"Ge\347erli konum bekleniyor",dim);
 center(263,layer==2&&regional?"\251 OpenStreetMap katk\375c\375lar\375":"Yukar\375 / a\376a\360\375: \366l\347ek",dim);
}
void satellites(){
 fillRect(0,70,240,214,bg);
 center(80,"Uydu sinyali  /  dB-Hz",dim);
 if(!live()||!sky()){center(155,"GSV verisi bekleniyor",warm);return;}
 char b[60];
 for(int i=0;i<12;i++)if(loc.prn[i]){
  int x=8+i*19,h=constrain(int(loc.signal[i])*2,0,100);
  fillRect(x,126,14,100,card);
  if(h)fillRect(x,226-h,14,h,h<45?warm:mint);
  snprintf(b,sizeof(b),"%02d",loc.signal[i]);printAt(x,105,b,dim);
  snprintf(b,sizeof(b),"%02d",loc.prn[i]%100);printAt(x,232,b);
 }
 snprintf(b,sizeof(b),T("G\366r\374nen %d  /  \335lk 12 uydu"),loc.visible);center(262,b,mint);
}
void draw(bool full){
 if(full)fillRect(0,38,240,282,bg);
 fillRect(0,43,240,22,bg);
 center(45,!live()?"GPS verisi yok / D2":fixed()?"Konum al\375nd\375":"Uydu aran\375yor",fixed()?mint:warm);
 if(!tab)dashboard();else if(tab==1)plot();else satellites();
 if(full){for(int i=0;i<3;i++){auto c=i==tab?mint:card;box(5+78*i,285,74,30,c);printAt(16+i*78,292,i==0?"Durum":i==1?"Harita":"Uydu",i==tab?bg:txt,c);}}
 painted=millis();
}
void open(int t){
 tab=t;zoom=0;layerCache=-1;
 mapOK=!wiki::host.begin()&&!wiki::book.mount("GPSM")&&wiki::book.size()==2654208&&wiki::book.read(0,wiki::cache,8)&&!memcmp(wiki::cache,"CEPMAP01",8);
 poll();draw(true);
}
void move(int dx,int dy){
 if(tab==1&&dy)zoom=wrap(zoom+dy,3);else tab=wrap(tab+dx+dy,3);
 draw(true);
}
void touchAt(Point p){
 if(p.y>=280){tab=constrain(int(p.x/80),0,2);draw(true);}
 else if(tab==1)move(0,1);else move(1,0);
}
void update(){if(millis()-painted>=950)draw(false);}
}
