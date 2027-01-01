// microSD dosya katmani: buyuk dosyalari akis olarak okur, medya klasorlerini listeler.
// Menu.h icinde, namespace panel altinda.
namespace yaz{extern uint32_t surumNo;}
namespace depo {
using Oge=WikiVolume<Card>::Item;
bool hazirMi=false;
uint32_t kartNo=0;                       // ilk sektorun ozeti, kart degisti mi?
bool hazir(){
 static uint8_t s[512];
 auto &d=wiki::host;
 if(hazirMi&&d.acik&&d.sector(0,s)&&crc16(s,512)==kartNo)return true;
 hazirMi=false;
 if(d.begin()||wiki::book.volume()||!d.sector(0,s))return false;
 kartNo=crc16(s,512);hazirMi=true;return true;
}
struct Dosya {
 uint32_t ilk=0,boy=0,no=0,kume=0;bool duz=false,acik=false;
 bool ac(uint32_t k,uint32_t b,bool d){
  acik=false;if(!b||!wiki::book.gecerli(k))return false;
  ilk=kume=k;boy=b;duz=d;no=0;return acik=true;
 }
 bool bul(uint32_t hedef){               // hedefinci kumeye git
  if(duz){kume=ilk+hedef;no=hedef;return wiki::book.gecerli(kume);}
  if(hedef<no){no=0;kume=ilk;}
  while(no<hedef){uint32_t s=wiki::book.sonraki(kume);if(!wiki::book.gecerli(s))return false;kume=s;no++;}
  return true;
 }
 bool oku(uint32_t yer,void*hedef,uint32_t n,bool denetle=true){
  if(!acik||yer>boy||n>boy-yer)return false;
  static uint8_t ara[512];static uint32_t araLba=UINT32_MAX,araKart=0;
  if(araKart!=kartNo+yaz::surumNo){araKart=kartNo+yaz::surumNo;araLba=UINT32_MAX;}
  uint8_t*o=static_cast<uint8_t*>(hedef);
  uint32_t spc=wiki::book.kumeSektoru();
  while(n){
   uint32_t s=yer/512,ofs=yer%512;
   if(!bul(s/spc))return false;
   uint32_t lba=wiki::book.lbaBul(kume)+s%spc;
   if(ofs||n<512){
    if(araLba!=lba){araLba=UINT32_MAX;if(!wiki::host.sector(lba,ara))return false;araLba=lba;}
    uint32_t k=min(512-ofs,n);memcpy(o,ara+ofs,k);o+=k;yer+=k;n-=k;continue;
   }
   // Bitisik kumeleri tek okumada birlestir
   uint32_t ist=n/512,var=spc-s%spc,k0=kume,n0=no;
   while(var<ist){
    uint32_t c=duz?kume+1:wiki::book.sonraki(kume);
    if(c!=kume+1||!wiki::book.gecerli(c))break;
    kume=c;no++;var+=spc;
   }
   kume=k0;no=n0;
   uint32_t k=min(ist,var);
   if(!wiki::host.sectors(lba,o,k,denetle))return false;
   o+=k*512;yer+=k*512;n-=k*512;
  }
  return true;
 }
};
enum Tur:uint8_t{Hicbiri,Film,Sarki,Foto,Kitap,Paket,Baska};
struct Kayit{uint32_t kume,boy;bool duz;Tur tur;char ad[46];};
constexpr int SINIR=80;
Kayit liste[SINIR];int sayi=0;Tur listeTur=Hicbiri;bool listeHata=false;
bool uzanti(const char*ad,const char*u){const char*p=strrchr(ad,'.');return p&&!strcasecmp(p+1,u);}
Tur turu(const char*ad){
 if(uzanti(ad,"ILV"))return Film;
 if(uzanti(ad,"MP3")||uzanti(ad,"WAV")||uzanti(ad,"ILS"))return Sarki;
 if(uzanti(ad,"JPG")||uzanti(ad,"JPEG"))return Foto;
 if(uzanti(ad,"TXT")||uzanti(ad,"MD"))return Kitap;
 if(uzanti(ad,"CEP"))return Paket;
 if(strlen(ad)==8&&(ad[0]=='M'||ad[0]=='m')&&uzanti(ad,"BIN"))return Sarki;   // eski M001.BIN
 return Baska;
}
const char* const klasorler[]={"","VIDEO","MUZIK","FOTO","KITAP","APPS",""};
bool ac(const Kayit&k,Dosya&d){return d.ac(k.kume,k.boy,k.duz);}
// Sirali ekler: buyuk kucuk harf ayirmaz, sayilari sayi gibi siralar
int kiyas(const char*a,const char*b){
 while(*a&&*b){
  if(isdigit(uint8_t(*a))&&isdigit(uint8_t(*b))){
   long x=strtol(a,(char**)&a,10),y=strtol(b,(char**)&b,10);if(x!=y)return x<y?-1:1;continue;
  }
  int x=tolower(uint8_t(*a)),y=tolower(uint8_t(*b));if(x!=y)return x-y;a++;b++;
 }
 return uint8_t(*a)-uint8_t(*b);
}
void ekle(const Oge&o,Tur t){
 if(sayi>=SINIR||o.folder||!o.size||o.size>0xFFFFFFFFull||o.name[0]=='.')return;
 Kayit k;k.kume=o.cluster;k.boy=uint32_t(o.size);k.duz=o.flat;k.tur=t;
 WikiVolume<Card>::kisalt(k.ad,46,o.name);
 int i=sayi++;while(i>0&&kiyas(liste[i-1].ad,k.ad)>0){liste[i]=liste[i-1];i--;}
 liste[i]=k;
}
// Kok dizini ve turun kendi klasorunu tarar
bool tara(Tur t){
 sayi=0;listeTur=t;listeHata=!hazir();if(listeHata)return false;
 static Oge g[8];Oge alt={};bool altVar=false;
 for(int tur=0;tur<2;tur++){
  Oge k=tur?alt:wiki::book.topDir();if(tur&&!altVar)break;
  for(int atla=0;atla<800;atla+=8){
   int n=wiki::book.entries(k,atla,g);if(n<0){listeHata=true;return false;}
   for(int i=0;i<n;i++){
    if(!tur&&g[i].folder&&!strcasecmp(g[i].name,klasorler[t])){alt=g[i];altVar=true;}
    else if(turu(g[i].name)==t)ekle(g[i],t);
   }
   if(n<8)break;
  }
 }
 return true;
}
bool taraK(const char*klasor,Tur t){                    // yalniz bir klasor
 sayi=0;listeTur=t;listeHata=!hazir();if(listeHata)return false;static Oge g[8];Oge alt={};bool var=false;
 for(int tur=0;tur<2;tur++){if(tur&&!var)break;Oge k=tur?alt:wiki::book.topDir();
  for(int a=0;a<800;a+=8){int n=wiki::book.entries(k,a,g);if(n<0){listeHata=true;return false;}for(int i=0;i<n;i++)if(!tur){if(g[i].folder&&!strcasecmp(g[i].name,klasor)){alt=g[i];var=true;}}else if(turu(g[i].name)==t||(t==Kitap&&(uzanti(g[i].name,"CSV")||uzanti(g[i].name,"TSV"))))ekle(g[i],t);if(n<8)break;}}
 return true;
}
int adBul(const char*ad){for(int i=0;i<sayi;i++)if(!strcmp(liste[i].ad,ad))return i;return -1;}
void uzantisiz(char*o,const char*ad,int n){strncpy(o,ad,n-1);o[n-1]=0;char*p=strrchr(o,'.');if(p&&p!=o)*p=0;for(p=o;*p;p++)if(*p=='_')*p=' ';}
void boyYaz(char*o,uint32_t b){
 if(b>=1048576)snprintf(o,16,"%lu,%lu MB",(unsigned long)(b/1048576),(unsigned long)(b%1048576*10/1048576));
 else snprintf(o,16,"%lu KB",(unsigned long)((b+1023)/1024));
}
}

// Wiki resim arsivi (PIC0.BIN ...) akis olarak okunur
namespace wiki {
depo::Dosya resimD;
bool resimAc(const char*k){
 char ad[12];snprintf(ad,12,"%s.BIN",k);static depo::Oge g[8];resimD.acik=false;
 for(int a=0;a<800;a+=8){int n=book.entries(book.topDir(),a,g);if(n<0)return false;for(int i=0;i<n;i++)if(!g[i].folder&&!strcasecmp(g[i].name,ad))return resimD.ac(g[i].cluster,uint32_t(g[i].size),g[i].flat);if(n<8)break;}
 return false;
}
bool resimOku(uint32_t y,void*h,uint32_t n){return resimD.oku(y,h,n);}
uint32_t resimBoy(){return resimD.boy;}
}
