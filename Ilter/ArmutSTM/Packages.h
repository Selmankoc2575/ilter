// CEP1: fixed-size pages, bounded actions, no native code or hardware access.
namespace cep {
using Item=WikiVolume<Card>::Item;
struct Entry{Item item;char title[21];};
Entry items[32];
int total,selected,scene,focus;
bool active;
const char* fault;
int32_t reg[8];
uint32_t seed,previous;
uint8_t *data=wiki::cache; // Wiki and app runtime are mutually exclusive.
uint8_t* screen(){return data+512*(scene+1);}
bool validHeader(uint8_t* p,uint64_t n){
 return !memcmp(p,"CEP1",4)&&p[4]>0&&p[4]<=15&&n==512u*(1+p[4])&&p[12]&&p[32]==0;
}
bool validate(unsigned n){
 if(!validHeader(data,n))return false;
 uint32_t crc=~0u;
 for(unsigned i=12;i<n;i++){
  crc^=data[i];for(int k=0;k<8;k++)crc=(crc>>1)^((crc&1)?0xedb88320u:0);
 }
 if(~crc!=le32(data+8))return false;
 for(int j=0;j<data[4];j++){
  uint8_t* t=data+512*(j+1);
  if(t[188]<1||t[188]>4||t[31]||t[63]||t[95])return false;
  for(int i=0;i<4;i++)if(t[118+23*i])return false;
 }
 return true;
}
void scan(){
 total=selected=0;active=false;fault=nullptr;
 auto& vol=wiki::book;
 if(wiki::host.begin()||vol.volume()){fault="microSD okunamad\375";return;}
 Item folder=vol.topDir();auto batch=files::list;
 for(int level=0;level<2;level++){
  bool found=false;
  for(int skip=0;skip<512&&!found&&total<32;skip+=8){
   int n=vol.entries(folder,skip,batch);
   if(n<0){fault="Dizin okunamad\375";return;}
   for(int i=0;i<n&&total<32;i++){
    auto& f=batch[i];
    if(level==0){
     if(f.folder&&!strcasecmp(f.name,"APPS")){folder=f;found=true;break;}
    }else{
     const char* ext=strrchr(f.name,'.');
     if(f.folder||!ext||strcasecmp(ext,".CEP"))continue;
     auto& a=items[total++];a.item=f;
     if(vol.peek(f,data)&&validHeader(data,f.size))memcpy(a.title,data+12,21);
     else snprintf(a.title,sizeof(a.title),"! %.18s",f.name);
    }
   }
   if(n<8)break;
  }
  if(!level&&!found){fault="APPS klas\366r\374 yok";return;}
 }
 if(!total)fault="APPS i\347inde .CEP yok";
}
void catalog(){
 fillRect(0,39,240,281,bg);
 if(fault){center(128,fault,rose);center(174,"Bas: tekrar tara",dim);return;}
 char info[30];snprintf(info,sizeof(info),"microSD / APPS       %02d/%02d",selected+1,total);
 printAt(10,49,info,mint);
 for(int i=0;i<5;i++){
  int j=selected/5*5+i;if(j>=total)break;
  int y=78+41*i;bool sel=j==selected;
  uint16_t c=sel?mint:card;
  box(8,y,224,36,c);box(16,y+10,15,15,sel?bg:accents[j%4]);
  printAt(40,y+9,items[j].title,sel?bg:txt,c);printAt(211,y+9,">",sel?bg:mint,c);
 }
 center(294,"Se\347: a\347     Uzun bas: geri",dim);
}
void formatLine(char* out,const uint8_t* p,int maxlen){
 int n=0;
 while(*p&&n<maxlen){
  if(*p=='$'&&p[1]>='0'&&p[1]<='7'){
   char num[16];snprintf(num,sizeof(num),"%ld",long(reg[p[1]-'0']));p+=2;
   for(int i=0;num[i]&&n<maxlen;i++)out[n++]=num[i];
  }else {out[n++]=char(*p);p++;}
 }out[n]=0;
}
void drawButton(int i){
 char b[31];formatLine(b,screen()+96+i*23,25);
 int y=165+35*i;uint16_t c=i==focus?mint:card;
 box(8,y,224,30,c);printAt(120-4*int(strlen(b)),y+7,b,i==focus?bg:txt,c);
}
void draw(bool full){
 auto s=screen();char b[31];
 if(full){
  fillRect(0,39,240,281,bg);
  for(int i=0;i<s[188];i++)drawButton(i);
 }else fillRect(0,68,240,51,bg);
 if(full){formatLine(b,s,28);center(46,b,mint);}
 formatLine(b,s+32,28);center(79,b,txt,strlen(b)>14?1:2);
 if(full){formatLine(b,s+64,28);center(126,b,dim);}
}
void stop(const char* msg=nullptr){active=false;fault=msg;memset(reg,0,sizeof(reg));catalog();}
void execute(const uint8_t* p,bool tick=false){
 bool full=!tick;
 for(int k=0;k<8&&p[0];k++,p+=8){
  int op=p[0],r=p[1];int32_t v=int32_t(le32(p+4));
  if(r>=8||v>999999||v< -999999||op>13||(op>=7&&op<=10&&(v<0||v>=8))){
   stop("Ge\347ersiz komut");return;
  }
  if(op==13){stop();return;}
  if(op==6||op==11||op==12){
   if(op==11&&reg[r]!=0)continue;
   if(op==12&&reg[r]>=0)continue;
   if(v<0||v>=data[4]){stop("Ge\347ersiz ekran");return;}
   scene=v;focus=0;full=true;previous=millis();break;
  }
  int64_t a=reg[r];
  if(op>=7&&op<=10){v=reg[v];op-=6;}
  switch(op){
   case 1:a=v;break;
   case 2:a+=v;break;
   case 3:a*=v;break;
   case 4:if(!v){stop("S\375f\375ra b\366lme");return;}a/=v;break;
   case 5:if(v<1){stop("Zar aral\375\360\375 hatal\375");return;}
    seed=1664525u*seed+1013904223u;a=1+((seed>>4)%uint32_t(v));break;
  }
  reg[r]=a>999999?999999:a< -999999?-999999:int32_t(a);
 }
 if(!full){
  auto s=screen();full=strchr((char*)s,'$')||strchr((char*)s+64,'$');
  for(int i=0;i<s[188];i++)if(strchr((char*)s+96+23*i,'$'))full=true;
 }
 draw(full);
}
void select(){
 if(fault){scan();catalog();return;}
 if(active){execute(screen()+192+focus*64);return;}
 if(!total)return;
 auto& f=items[selected].item;
 if(!wiki::book.loadApp(f,data)||!validate(unsigned(f.size))){stop("Bozuk / uyumsuz paket");return;}
 memset(reg,0,sizeof(reg));seed=micros();active=true;scene=focus=0;previous=millis();execute(data+64);
}
void move(int dx,int dy){
 if(fault)return;
 if(!active){if(total){selected=wrap(selected+dy+dx*5,total);catalog();}return;}
 int old=focus;focus=wrap(focus+dx+dy,screen()[188]);drawButton(old);drawButton(focus);
}
void tapAt(Point p){
 if(fault){select();return;}
 if(active){
  if(p.y>=165&&p.y<305&&(p.y-165)/35<screen()[188]){focus=(p.y-165)/35;select();}
 }else if(p.y>=78&&p.y<283){
  int i=selected/5*5+(p.y-78)/41;if(i<total){selected=i;select();}
 }
}
void tick(){
 if(!active||!screen()[448])return;
 if(millis()-previous>=1000){previous+=1000;execute(screen()+448,true);}
}
}
