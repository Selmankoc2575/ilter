#include "Reference.h"
void go(Page);void back();void render();
int atom=25,country=0;
const uint16_t kinds[]={0x4617,0x4617,0xb49f,0xfbec,0xfe6c,0x655f,0x7737,0xd6d0,0xec5b,0xcb1b,0x94d3};
const char* const chemical[]={"Ametal","Ametal","Soy gaz","Alkali metal","Toprak alkali metal","Ge\347i\376 metali","Ge\347i\376 sonras\375 metal","Yar\375 metal","Lantanit","Aktinit","Belirsiz"};
void cell(int i){
 auto &e=atoms[i];int x=3+(e.x-1)*13,y=48+(e.y-1)*14;
 uint16_t color=i==atom?txt:kinds[e.kind];
 beginPixels(x,y,12,13);
 for(int j=0;j<13;j++){
  for(int k=0;k<12;k++){
   bool ink=atomMask[i*13+j]&(1<<k);
   uint16_t v=(i==atom&&(k==0||k==11||j==0||j==12))?rose:ink?bg:color;
   rowPixels[k*2]=v>>8;rowPixels[k*2+1]=v;
  }hiz::gonder(rowPixels,24);
 }endPixels();
}
void elementInfo(){
 auto &e=atoms[atom];char b[48];fillRect(0,193,240,92,bg);
 box(7,196,55,72,kinds[e.kind]);snprintf(b,sizeof(b),"%d",atom+1);
 printAt(13,202,b,bg,kinds[e.kind]);printAt(17,223,e.symbol,bg,kinds[e.kind],2);
 printAt(73,197,e.name,mint);snprintf(b,sizeof(b),T("K\374tle %s"),e.mass);printAt(73,219,b);
 snprintf(b,sizeof(b),T("Periyot %d"),e.period);printAt(73,241,b,dim);
 center(270,chemical[e.kind]);center(297,"< \326nceki    +10    Sonraki >",dim);
}
void changeAtom(int i){int prev=atom;atom=wrap(i,118);cell(prev);cell(atom);elementInfo();}
int zone(){int i=0;while(country>=starts[i+1])i++;return i;}
void atlas(){
 auto &a=world[country];char b[50];
 snprintf(b,sizeof(b),"< %s >   %d/195",T(regions[zone()]),country+1);
 fillRect(0,42,240,20,bg);center(43,b,mint);
 beginPixels(8,68,224,112);
 for(int y=0;y<112;y++){
  for(int x=0;x<224;x++){
   int r=(x-a.x)*(x-a.x)+(y-a.y)*(y-a.y);
   uint16_t c=r<6?rose:r<16?txt:(land[y*28+x/8]&(128>>(x%8)))?0x4492:0x1129;
   rowPixels[x*2]=c>>8;rowPixels[x*2+1]=c;
  }hiz::gonder(rowPixels,448);
 }endPixels();
 fillRect(0,186,240,101,bg);
 uint8_t f[160];bayrakCoz(country,f);beginPixels(88,184,64,40);
 for(int y=0;y<40;y++){for(int x=0;x<64;x++){uint16_t c=colors565[f[y/4*16+x/4]];rowPixels[x*2]=c>>8;rowPixels[x*2+1]=c;}hiz::gonder(rowPixels,128);}
 endPixels();
 center(225,a.name,txt,strlen(a.name)<15||dil::acik()?2:1);center(264,a.capital,mint);
 center(297,"< \334lke     +10      \334lke >",dim);
}
void travel(int dx,int dy){country=dy?starts[wrap(zone()+dy,6)]:wrap(country+dx,195);atlas();}
namespace depo{using Oge=WikiVolume<Card>::Item;}bool dosyadanAc(const depo::Oge&);
namespace files {
 using Item=WikiVolume<Card>::Item;
 Item dirs[9],list[8];int depth,offset[9],count;bool detail;
 void line(int i){char s[26];snprintf(s,sizeof(s),"%c %.22s",list[i].folder?'>':' ',list[i].name);option(i,69+i*31,s,"");}
 void draw(){
  fillRect(0,40,240,280,bg);
  if(count<0){center(120,"microSD okunamad\375",rose);center(163,"Bas: tekrar dene");return;}
  if(detail){
   auto &a=list[key];slice(8,48,a.name,28,mint);if(strlen(a.name)>28)slice(8,65,a.name+28,28,mint);
   char b[32];uint64_t v=a.size;int u=0;while(v>=1024){v/=1024;u++;}
   const char*unit[]={"bayt","KiB","MiB","GiB","TiB","PiB","EiB"};
   snprintf(b,32,"%lu %s",static_cast<unsigned long>(v),unit[u]);printAt(8,88,b);
   const char *s=strrchr(a.name,'.');
   if(s&&(!strcasecmp(s,".txt")||!strcasecmp(s,".md")||!strcasecmp(s,".csv"))&&a.size){
    uint8_t buf[512];if(!wiki::book.peek(a,buf)){center(158,"Okuma hatas\375",rose);return;}
    int n=a.size<512?int(a.size):512,x=0,y=0;char row[29]={};
    for(int i=0;i<n&&y<10;i++){
     uint16_t c=buf[i];if(c==13)continue;
     if(c>=192&&c<224&&i+1<n){i++;c=(c&31)*64+(buf[i]&63);}
     else if(c>=224){while(i+1<n&&(buf[i+1]&192)==128)i++;c='?';}
     if(c!=10)row[x++]=c<32?' ':wiki::book.fold(c);
     if(x==28||c==10||i==n-1){row[x]=0;printAt(8,114+y*17,row);x=0;y++;}
    }center(295,"\326nizleme / ilk 10 sat\375r",dim);
   }else if(s&&(!strcasecmp(s,".mp4")||!strcasecmp(s,".mov")||!strcasecmp(s,".mkv")||!strcasecmp(s,".webm"))){center(150,"Bu video a\347\375lamaz",rose);center(172,"\335lter .ILV ister",dim);}
   else if(s&&(!strcasecmp(s,".m4a")||!strcasecmp(s,".ogg")||!strcasecmp(s,".opus")||!strcasecmp(s,".flac")||!strcasecmp(s,".aac"))){center(150,"Bu ses t\374r\374 a\347\375lamaz",rose);center(172,"MP3 olmal\375",dim);}
   else if(s&&(!strcasecmp(s,".png")||!strcasecmp(s,".heic")||!strcasecmp(s,".webp"))){center(150,"Bu resim t\374r\374 a\347\375lamaz",rose);center(172,"JPG olmal\375",dim);}
   else center(167,"Salt okunur",dim);
   return;
  }
  char b[32];snprintf(b,32,"%.18s   %d",dirs[depth].name,1+offset[depth]/7);printAt(9,45,b,mint);
  if(!count)center(120,"Klas\366r bo\376",dim);
  for(int i=0;i<count&&i<7;i++)line(i);
  center(293,depth==8&&count&&list[key].folder?"Dizin derinlik s\375n\375r\375":"< Sayfa     Salt okunur   >",dim);
 }
 void scan(){key=0;detail=false;count=wiki::book.entries(dirs[depth],offset[depth],list);draw();}
 void init(){depth=offset[0]=0;detail=false;if(wiki::host.begin()||wiki::book.volume()){count=-1;draw();return;}dirs[0]=wiki::book.topDir();scan();}
 void move(int dx,int dy){
  if(detail||count<1)return;
  if(dx){if(dx>0?count==8:offset[depth]>0){offset[depth]+=dx*7;scan();}return;}
  int old=key;key=wrap(key+dy,count>7?7:count);line(old);line(key);
 }
 bool up(){if(detail){detail=false;draw();return true;}if(!depth)return false;depth--;scan();return true;}
 void openItem(){
  if(detail){up();return;}if(count<0){init();return;}if(!count)return;
  if(!list[key].folder&&dosyadanAc(list[key]))return;
  if(list[key].folder){if(depth<8){dirs[++depth]=list[key];offset[depth]=0;scan();}else draw();}
  else{detail=true;draw();}
 }
}
const int idleSecs[]={0,15,60,180,300};
const char* const sleeps[]={"Kapal\375","15 sn","1 dk","3 dk","5 dk"};
void calibrateNow(){
 auto acik=kontakAcik;
 for(int deneme=0;deneme<4;deneme++){
  uint32_t b=millis();bool uyari=false;
  while(isPressed()&&acik()&&millis()-b<60000){          // parmak yokken basili gorunuyorsa kapak ekrana degiyordur
   if(!uyari&&millis()-b>5000){uyari=true;fillRect(0,0,240,320,0);center(110,"Ekrana bir \376ey bas\375yor",warm);center(140,"Parma\360\375n\375 \347ek",txt);center(162,"\326n kapa\360\375 gev\376et",txt);}
   delay(5);
  }
  if(!acik())return;
  if(isPressed())break;
  delay(80);
  fillRect(0,0,240,320,0);center(120,"D\366rt art\375ya s\375rayla bas",txt);center(144,"T\375rnak ya da kalem ucu kullan",dim);center(166,"Yar\375m saniye tut, b\375rak",dim);
  touch=calibrate();if(!acik())return;
  if(touch){
   pref.calibrated=DOKUNMA_SURUM;pref.cal[0]=rawTopLeft;pref.cal[1]=rawTopRight;pref.cal[2]=rawBottomLeft;
   storePref();fillRect(0,0,240,320,0);center(140,"Dokunma ayarland\375",mint);delay(500);lastInput=millis();return;
  }
  fillRect(0,0,240,320,0);center(130,"Tutmad\375, yeniden",warm);center(156,"Art\375lar\375n tam ortas\375na bas",dim);delay(1300);
 }
 // Olmadiysa eski ayara don; hic ayar yoksa joystick ile devam
 rawTopLeft=pref.cal[0];rawTopRight=pref.cal[1];rawBottomLeft=pref.cal[2];
 determinant=(rawTopRight.x-rawTopLeft.x)*(rawBottomLeft.y-rawTopLeft.y)-(rawTopRight.y-rawTopLeft.y)*(rawBottomLeft.x-rawTopLeft.x);
 touch=pref.calibrated==DOKUNMA_SURUM&&abs(determinant)>=100000;lastInput=millis();
}
