// Included inside namespace panel. No dynamic allocation on the reader path.
namespace wiki {
enum State {Search,Article,Photo,Fault};
State state=Search;
Card host;
#if CEP_S3
PictureLink helper;
int loadedPart=-1;
bool resimAc(const char*);bool resimOku(uint32_t,void*,uint32_t);uint32_t resimBoy();
#endif
WikiVolume<Card> book;
struct Record { char titleKey[32],title[76]; uint32_t part,picPos,picBytes,address,lines; };
static_assert(sizeof(Record)==128,"BIN format");
Record hits[4],active;
uint32_t count=0,first=0,start=0,lastFrame=0;
int focus=0,nHits=0;
char query[27]={};
bool version2=false;
int32_t top=0,target=0,maximum=0;
uint8_t cache[8192];
uint32_t base=0,endPos=0;
const char abc[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789<C[]";
void disableScroll(){
  SPI.beginTransaction(lcdSettings);writeRegister(1,0);
  writeRegister(0x14,0);writeRegister(0x15,0);SPI.endTransaction();
}
void fail(int code){
  disableScroll();state=Fault;
  fillRect(0,0,240,320,bg);
  char b[32];snprintf(b,32,"SD / E%02d",code);
  const char* why=code<=5?"microSD kart\375 kontrol et":code==6?"FAT32 ya da exFAT gerekli":code==7?"WIKI.BIN bulunamad\375":code==8?"Dosya fazla par\347al\375":code==9?"Kart okuma hatas\375":"WIKI.BIN ge\347ersiz";
  ui::ciz(0,0,240,320,[&]{using namespace ui;dolgu(0,0,240,320,ZEMIN);simge(8,9,K_SOL,mint);yazi(32,9,"Wiki",F2,BEYAZ);simgeBuyuk(107,92,B_WIKI,KIRMIZI);yaziOrta(120,132,why,F2,BEYAZ,232);yaziOrta(120,156,b,F1,SOLUK);
    kutu(50,196,140,40,20,mint);yaziOrta(120,207,"Tekrar dene",F2,SIYAH);});
  Serial.println(b);
}
bool entry(uint32_t i,Record& r){
  if(i>=count||!book.read(512+128*i,&r,128)){fail(9);return false;}
  r.title[75]=0;
  if(!version2 || !CEP_S3)r.picBytes=0;
  if(r.address<512+count*128||r.address>book.size()||!r.lines||r.lines>10000000u||r.lines>(book.size()-r.address)/30){fail(10);return false;}
  return true;
}
void tusBoya(int i){
  int x=(i%8)*30,y=152+(i/8)*29;if(!ui::gorunur(x,y,30,29))return;
  char b[]={abc[i],0};const char* label=i==36?"Sil":b;bool o=i==focus;
  uint16_t c=o?ui::SIYAH:i>=36?mint:ui::BEYAZ;
  ui::kutu(x+1,y+1,28,27,8,o?mint:i>=36?ui::KART2:ui::KART);
  if(i>=37)ui::simge(x+5,y+4,i==37?ui::K_CARPI:i==38?ui::K_SOL:ui::K_SAG,c);
  else ui::yaziOrta(x+15,y+(i>=36?7:5),label,i>=36?ui::F1:ui::F2,c);
}
void drawKey(int i){ui::ciz((i%8)*30,152+(i/8)*29,30,29,[&]{ui::dolgu(0,0,240,320,ui::ZEMIN);tusBoya(i);});}
void drawHit(int i){
  if(i<0||i>=nHits)return;
  int y=47+i*26;bool o=focus==40+i;
  ui::ciz(4,y,232,25,[&]{ui::dolgu(0,0,240,320,ui::ZEMIN);ui::kutu(4,y,232,24,8,o?mint:ui::KART);ui::yazi(12,y+3,hits[i].title,ui::F2,o?ui::SIYAH:ui::BEYAZ,hits[i].picBytes?190:216);
    if(hits[i].picBytes)ui::simge(210,y+2,ui::K_RESIM,o?ui::SIYAH:mint);});
}
void updateFocus(int to){
  int before=focus;focus=to;
  if(before<40)drawKey(before);else drawHit(before-40);
  if(to<40)drawKey(to);else drawHit(to-40);
}
void refresh(bool reset){
  int len=strlen(query);
  if(reset){
    uint32_t lo=0,hi=count;
    while(lo<hi){
      uint32_t mid=lo+(hi-lo)/2;Record r;
      if(!entry(mid,r))return;
      if(memcmp(r.titleKey,query,len)<0)lo=mid+1;else hi=mid;
    }
    first=start=lo;
  }
  nHits=0;
  while(nHits<4&&start+nHits<count){
    if(!entry(start+nHits,hits[nHits]))return;
    if(memcmp(hits[nHits].titleKey,query,len)!=0)break;
    nHits++;
  }
  if(focus>=40+nHits)focus=nHits?40:0;
  char title[32];snprintf(title,sizeof(title),T("%lu madde"),(unsigned long)count);
  ui::ciz(0,0,240,151,[&]{using namespace ui;dolgu(0,0,240,151,ZEMIN);
    simge(4,1,K_SOL,mint);yazi(26,2,"Wiki",F2,BEYAZ);yaziSag(234,4,title,F1,SOLUK);
    kutu(4,21,232,23,8,KART2);yazi(12,23,len?query:"Ba\376l\375k ara",F2,len?BEYAZ:SOLUK,212);
    if(!nHits)yaziOrta(120,88,"Sonu\347 bulunamad\375",F2,TURUNCU);});
  for(int i=0;i<nHits;i++)drawHit(i);
}
void search(){
  disableScroll();state=Search;
  refresh(false);if(state==Fault)return;
  ui::ciz(0,151,240,169,[]{ui::dolgu(0,0,240,320,ui::ZEMIN);for(int i=0;i<40;i++)tusBoya(i);});
}
void more(int delta){
  if(delta<0){
    if(start==first)return;
    start-=4;
  }else{
    if(nHits!=4||start+4>=count)return;
    Record r;if(!entry(start+4,r)||memcmp(r.titleKey,query,strlen(query)))return;
    start+=4;
  }
  if(focus>=40)focus=40;
  refresh(false);
}
void init(){
  disableScroll();
  fillRect(0,0,240,320,bg);ui::ciz(0,100,240,100,[]{ui::dolgu(0,0,240,320,ui::ZEMIN);ui::simgeBuyuk(107,112,ui::B_WIKI,mint);ui::yaziOrta(120,150,"Kart okunuyor",ui::F2,ui::SOLUK);});
  #if CEP_S3
  loadedPart=-1;
  #endif
  int e=host.begin();if(!e)e=book.mount();
  if(e){fail(e);return;}
  uint8_t h[12];
  if(!book.read(0,h,12)){fail(9);return;}
  count=le32(h+8);version2=!memcmp(h,"CEPWIKI2",8);
  if((!version2&&memcmp(h,"CEPWIKI1",8))||!count||count>(book.size()-512)/128){fail(10);return;}
  focus=0;query[0]=0;first=start=0;search();lastInput=millis();
}
void scrollReg(uint8_t reg,uint16_t v){writeRegister(reg,v>>8);writeRegister(reg+1,v);}
void scrollTo(int pos,bool setup=false){
  SPI.beginTransaction(lcdSettings);
  if(setup){scrollReg(0x0E,48);scrollReg(0x10,272);scrollReg(0x12,0);}
  scrollReg(0x14,48+pos%272);if(setup)writeRegister(1,8);
  SPI.endTransaction();
}
bool drawRows(int firstPixel,int amount){
  while(amount>0){
    int slotY=firstPixel%272;
    int block=272-slotY;if(block>amount)block=amount;
    uint32_t pos=uint32_t(firstPixel/16)*30;
    uint32_t required=uint32_t((firstPixel+block-1)/16+1)*30;
    if(required>active.lines*30)required=active.lines*30;
    if(pos<required&&(pos<base||required>endPos)){
      base=pos>2048?pos-2048:0;
      uint32_t n=active.lines*30-base;if(n>sizeof(cache))n=sizeof(cache);
      if(!book.read(active.address+base,cache,n)){fail(9);return false;}
      endPos=base+n;
    }
    beginPixels(0,48+slotY,240,block);
    for(int j=0;j<block;j++){
      uint32_t row=(firstPixel+j)/16;
      int k=0;
      for(int col=0;col<30;col++){
        uint8_t ch=row<active.lines?cache[row*30+col-base]:32;
        uint8_t m=glyph[ch][(firstPixel+j)%16];
        for(int b=128;b;b>>=1){
          uint16_t c=(m&b)?txt:bg;rowPixels[k++]=c>>8;rowPixels[k++]=c;
        }
      }
      hiz::gonder(rowPixels,480);
    }
    endPixels();firstPixel+=block;amount-=block;
  }
  return true;
}
void article(){
  state=Article;disableScroll();base=endPos=0;target=top;
  
  ui::ciz(0,0,240,48,[]{using namespace ui;dolgu(0,0,240,48,KART);simge(4,3,K_SOL,mint);yazi(26,4,"Ara",F2,mint);
    if(active.picBytes){kutu(168,2,68,22,11,mint);simge(172,3,K_RESIM,SIYAH);yazi(194,6,"Resim",F1,SIYAH);}
    yazi(8,25,active.title,F2,BEYAZ,226);});
  if(drawRows(top,272))scrollTo(top,true);
}
void step(){
  if(state!=Article||target==top||millis()-lastFrame<33)return;
  lastFrame=millis();int delta=constrain(target-top,-32,32);
  if(drawRows(delta>0?top+272:top+delta,abs(delta))){top+=delta;scrollTo(top);}
}
#if CEP_S3
const char* loadPicture(){
  if(active.part>=36 || active.picBytes>cw::jpgLimit)return "Resim boyutu hatali";
  if(!helper.baglan())return "S3 yok / SPI3 kontrol et";
  if(loadedPart!=int(active.part)){
    loadedPart=-1;
    char stem[]="PIC0";stem[3]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"[active.part];
    if(!resimAc(stem))return "PIC dosyasi bulunamadi";
    loadedPart=active.part;
  }
  if(active.picPos>resimBoy() || active.picBytes>resimBoy()-active.picPos)return "Resim dosyasi hatali";
  if(!helper.ask(cw::Start,active.picBytes))return "S3 baslatma hatasi";
  for(uint32_t i=0;i<active.picBytes;i+=cw::span){
    unsigned n=active.picBytes-i;if(n>cw::span)n=cw::span;
    if(!resimOku(active.picPos+i,cache,n))return "SD resim okuma hatasi";
    if(!helper.ask(cw::Append,i,cache,n))return "SPI3 aktarim hatasi";
  }
  if(!helper.ask(cw::Decode))return "JPEG / S3 hatasi";
  for(unsigned y=0;y<cw::rows;y+=4){
    if(!helper.ask(cw::Pixels,y*480) || helper.frame.len!=cw::span)return "SPI3 piksel hatasi";
    beginPixels(0,76+y,240,4);
    hiz::gonder(helper.frame.payload,cw::span);endPixels();
  }
  return nullptr;
}
void photo(){
  state=Photo;disableScroll();fillRect(0,0,240,320,bg);
  ui::ciz(0,0,240,72,[]{using namespace ui;dolgu(0,0,240,72,ZEMIN);simge(8,9,K_SOL,mint);yazi(32,9,"Metne d\366n",F2,BEYAZ);yaziOrta(120,46,active.title,F2,mint,228);});
  const char* msg=loadPicture();
  if(msg)center(143,msg,warm);
}
#else
void photo(){search();}
#endif
bool retreat(){
  if(state==Photo){article();return true;}
  if(state==Article){search();return true;}
  return false;
}
void activate(){
  if(state==Fault){init();return;}
  if(state==Photo){article();return;}
  if(state==Article){if(active.picBytes)photo();else search();return;}
  if(focus>=40){
    if(focus-40>=nHits)return;
    active=hits[focus-40];top=0;
    maximum=int32_t(active.lines)*16-272;if(maximum<0)maximum=0;
    article();return;
  }
  int n=strlen(query);
  if(focus==36){if(n)query[n-1]=0;}
  else if(focus==37)query[0]=0;
  else if(focus>=38){more(focus==38?-1:1);return;}
  else if(n<26){query[n]=abc[focus];query[n+1]=0;}
  refresh(true);
}
int priorKey=0;
void moveFocus(int dx,int dy){
  if(state==Article){
    target=constrain(target+dy*64+dx*240,0,maximum);return;
  }
  if(state!=Search)return;
  if(focus>=40){
    if(dx){more(dx);return;}
    int hit=focus-40+dy;
    if(hit<0||hit>=nHits)updateFocus(priorKey);
    else updateFocus(40+hit);
  }else{
    if((dy<0&&focus<8)||(dy>0&&focus>=32)){
      if(nHits){priorKey=focus;updateFocus(40);}
      else updateFocus(wrap(focus+dy*8,40));
    }else updateFocus(wrap(focus+dx+dy*8,40));
  }
}
bool touchPoint(Point p){
  if(state==Fault){init();return true;}
  if(state==Photo){article();return true;}
  if(state==Article){
    if(p.y<48){if(p.x>=168&&active.picBytes)photo();else search();}
    else moveFocus(0,p.y<184?-1:1);
    return true;
  }
  if(p.y<22&&p.x<72)return false;
  if(p.y>=47&&p.y<47+26*nHits){priorKey=focus<40?focus:0;updateFocus(40+(p.y-47)/26);activate();}
  else if(p.y>=152&&p.y<297){updateFocus((p.y-152)/29*8+p.x/30);activate();}
  return true;
}
}
