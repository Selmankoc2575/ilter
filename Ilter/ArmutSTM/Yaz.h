// microSD'ye dosya yazma (FAT32 ve exFAT). Kural: once bitisik BOS alan bulunur, veri oraya yazilir,
// dosya tablosu ve dizin en sonda islenir. Yarida elektrik giderse karttaki eski dosyalara dokunulmamis olur.
namespace yaz {
uint32_t surumNo=0;                                     // yazma oldukca artar, okuma onbellekleri tazelenir
uint32_t ilkK=0,adetK=0,lbaS=0,yazilan=0,sinir=0;int tN=0;uint8_t*tampon_=nullptr;uint32_t tBoy=0;bool acik=false;
const char*hata=nullptr;
uint8_t sk[512];                                        // dizin ve tablo sektoru
uint32_t bmLba=0;uint32_t upLba=0,upBoy=0;              // exFAT bit haritasi ve buyuk harf tablosu
auto&bk=wiki::book;auto&kt=wiki::host;
void k16(uint8_t*p,uint16_t v){p[0]=v;p[1]=v>>8;}void k32(uint8_t*p,uint32_t v){k16(p,v);k16(p+2,v>>16);}
bool oku1(uint32_t l){return kt.sector(l,sk);}
bool yaz1(uint32_t l){                                  // yaz ve geri okuyup karsilastir
 if(!kt.yaz(l,sk))return false;uint16_t c=crc16(sk,512);return kt.sector(l,sk)&&crc16(sk,512)==c;
}
uint16_t harf16(uint8_t c){switch(c){case 208:return 286;case 240:return 287;case 221:return 304;case 253:return 305;case 222:return 350;case 254:return 351;}return c;}
bool exHazir(){
 uint32_t c=bk.kokKume();bmLba=upLba=0;
 for(int h=0;h<64&&bk.gecerli(c);h++){
  for(uint32_t n=0;n<bk.kumeSektoru();n++){
   if(!oku1(bk.lbaBul(c)+n))return false;
   for(int i=0;i<512;i+=32){uint8_t*e=sk+i;if(!*e)return bmLba&&upLba;
    if(*e==0x81&&!(e[1]&1)){uint32_t k=le32(e+20),b=le32(e+24),m=(b-1)/(bk.kumeSektoru()*512);bmLba=bk.lbaBul(k);
     for(uint32_t j=0;j<m;j++)if(bk.sonraki(k+j)!=k+j+1)return false;}       // parcali harita: dokunma
    if(*e==0x82){upLba=bk.lbaBul(le32(e+20));upBoy=le32(e+24);}
    if(bmLba&&upLba)return true;}
  }
  c=bk.sonraki(c);
 }
 return false;
}
// Bitisik n bos kume. FAT32'de tablo, exFAT'ta bit haritasi taranir.
uint32_t bosBul(uint32_t n){
 static uint32_t ipucu=2;uint32_t son=bk.kumeler()+2,say=0,ilk=0;bool ex=bk.exfatMi();uint32_t blokNo=UINT32_MAX;
 if(!ex&&kt.sector(bk.bas()+1,sk)&&le32(sk)==0x41615252&&le32(sk+484)==0x61417272){uint32_t k=le32(sk+492);if(k>=2&&k<son&&ipucu==2)ipucu=k;}
 constexpr uint32_t BL=16;uint8_t*b=workArea;            // 8 KB'lik parcalarla tara
 for(int tur=0;tur<2;tur++){
  uint32_t a=tur?2:ipucu,z=tur?min(son,ipucu+n):son;say=0;
  for(uint32_t c=a;c<z;c++){
   uint32_t bayt=ex?(c-2)/8:c*4,bl=bayt/(512*BL);
   if(bl!=blokNo){if(!kt.sectors((ex?bmLba:bk.fatLba())+bl*BL,b,BL))return 0;blokNo=bl;nav::poll();}
   uint32_t o=bayt%(512*BL);bool bos=ex?!(b[o]>>((c-2)&7)&1):!(le32(b+o)&0x0FFFFFFF);
   if(ex&&!say&&b[o]==255&&!((c-2)&7)){c+=7;continue;}
   if(bos){if(!say)ilk=c;if(++say>=n){ipucu=ilk+n;if(ipucu>=son)ipucu=2;return ilk;}}else say=0;
  }
  if(ipucu==2)break;
 }
 return 0;
}
// Kume zincirini tabloya isler. FAT32: iki kopya. exFAT: yalniz bit haritasi (NoFatChain).
bool zincirYaz(uint32_t ilk,uint32_t n,uint32_t onceki=0){
 if(bk.exfatMi()){
  for(uint32_t c=ilk-2,s=ilk-2+n;c<s;){uint32_t l=bmLba+c/4096;if(!oku1(l))return false;for(uint32_t l0=c/4096;c<s&&c/4096==l0;c++){uint8_t&x=sk[c%4096/8];if(x>>(c&7)&1)return false;x|=1<<(c&7);}if(!yaz1(l))return false;}
  bk.onbellekSil();return true;
 }
 for(uint32_t c=ilk,s=ilk+n;c<s;){
  uint32_t l0=c/128;if(!oku1(bk.fatLba()+l0))return false;
  for(;c<s&&c/128==l0;c++){uint8_t*e=sk+c%128*4;if(le32(e)&0x0FFFFFFF)return false;k32(e,(le32(e)&0xF0000000)|(c+1<s?c+1:0x0FFFFFFF));}
  for(int k=0;k<bk.fatSayi();k++)if(!yaz1(bk.fatLba()+k*bk.fatBoy()+l0))return false;
 }
 if(onceki){if(!oku1(bk.fatLba()+onceki/128))return false;uint8_t*e=sk+onceki%128*4;k32(e,(le32(e)&0xF0000000)|ilk);for(int k=0;k<bk.fatSayi();k++)if(!yaz1(bk.fatLba()+k*bk.fatBoy()+onceki/128))return false;}
 if(oku1(bk.bas()+1)&&le32(sk)==0x41615252&&le32(sk+484)==0x61417272){uint32_t b=le32(sk+488);if(b!=0xFFFFFFFF)k32(sk+488,b>n?b-n:0);k32(sk+492,ilk+n<bk.kumeler()+2?ilk+n:2);yaz1(bk.bas()+1);}
 bk.onbellekSil();return true;
}
uint16_t buyuk(uint16_t c){                             // exFAT buyuk harf tablosu (sikistirilmis)
 static uint8_t b[512];uint32_t no=0,sek=UINT32_MAX;
 for(uint32_t i=0;i+1<upBoy;i+=2){
  auto al=[&](uint32_t y){uint32_t s=y/512;if(s!=sek){if(!kt.sector(upLba+s,b))return uint16_t(0);sek=s;}return le16(b+y%512);};
  uint16_t v=al(i);
  if(v==0xFFFF&&i+3<upBoy){uint16_t m=al(i+2);if(c<no+m)return c;no+=m;i+=2;continue;}
  if(no==c)return v;no++;
 }
 return c;
}
bool kumeSifirla(uint32_t c){memset(workArea,0,8192);for(uint32_t i=0;i<bk.kumeSektoru();i+=min(uint32_t(16),bk.kumeSektoru()))if(!kt.yaz(bk.lbaBul(c)+i,workArea,min(uint32_t(16),bk.kumeSektoru()-i)))return false;return true;}
uint32_t dosTarih(){return uint32_t((nowDate.y-1980)<<9|nowDate.m<<5|nowDate.d)<<16|(nowDate.h<<11|nowDate.min<<5|nowDate.sec/2);}
// Dizine 32 baytlik girdi dizisi ekler
bool girdiYaz(depo::Oge dir,const uint8_t*g,int adet){
 uint32_t c=dir.cluster,son=c;uint32_t yL[20];int yO[20],n=0;bool sifir=false;uint32_t spc=bk.kumeSektoru();
 bool bitir=false;uint32_t bitL=0;int bitO=0;
 for(unsigned h=0;bk.gecerli(c)&&h<4096;h++){
  if(dir.flat&&uint64_t(h)*spc*512>=dir.size)break;
  for(uint32_t s=0;s<spc;s++){
   uint32_t l=bk.lbaBul(c)+s;if(!oku1(l))return false;
   for(int i=0;i<512;i+=32){
    uint8_t v=sk[i];if(!v)sifir=true;
    bool bos=sifir||(bk.exfatMi()?!(v&0x80):v==0xE5);
    if(n==adet){if(sifir){bitir=true;bitL=l;bitO=i;}goto bulundu;}
    if(bos){yL[n]=l;yO[n++]=i;}else n=0;
   }
  }
  son=c;c=dir.flat?c+1:bk.sonraki(c);
 }
 if(n<adet){                                            // dizin dolu: FAT32'de bir kume ekle
  if(bk.exfatMi()){hata="Klas\366r dolu";return false;}
  uint32_t y=bosBul(1);if(!y||!kumeSifirla(y)||!zincirYaz(y,1,son)){hata="Klas\366r b\374y\374t\374lemedi";return false;}
  for(int i=0;n<adet;i++){yL[n]=bk.lbaBul(y)+i/16;yO[n++]=i%16*32;}
 }
bulundu:
 if(bitir){if(!oku1(bitL))return false;if(sk[bitO]){sk[bitO]=0;if(!yaz1(bitL))return false;}}
 // Sondan basa yaz: ilk girdi en son gorunur olur
 for(int i=adet-1;i>=0;){
  uint32_t l=yL[i];if(!oku1(l))return false;
  for(;i>=0&&yL[i]==l;i--)memcpy(sk+yO[i],g+i*32,32);
  if(!yaz1(l))return false;
 }
 surumNo++;return true;
}
bool girdiEkle(depo::Oge dir,const char*ad,bool klasor,uint32_t k,uint32_t boy){
 static uint8_t g[20*32];memset(g,0,sizeof g);int L=min(60,int(strlen(ad)));uint32_t t=dosTarih();
 if(bk.exfatMi()){
  int an=(L+14)/15;uint8_t*e=g;e[0]=0x85;e[1]=an+1;k16(e+4,klasor?0x10:0x20);for(int i:{8,12,16})k32(e+i,t);
  e[22]=e[23]=e[24]=0x80|12;                             // UTC+3
  e=g+32;e[0]=0xC0;e[1]=k?3:1;e[3]=L;uint16_t h=0;
  for(int i=0;i<L;i++){uint16_t u=buyuk(harf16(ad[i]));for(int j=0;j<2;j++)h=uint16_t((h&1?0x8000:0)+(h>>1)+uint8_t(u>>8*j));}
  k16(e+4,h);k32(e+8,boy);k32(e+20,k);k32(e+24,boy);
  for(int a=0;a<an;a++){e=g+64+a*32;e[0]=0xC1;for(int i=0;i<15;i++)if(a*15+i<L)k16(e+2+i*2,harf16(ad[a*15+i]));}
  uint16_t c=0;for(int i=0;i<(an+2)*32;i++)if(i!=2&&i!=3)c=uint16_t((c&1?0x8000:0)+(c>>1)+g[i]);k16(g+2,c);
  return girdiYaz(dir,g,an+2);
 }
 int an=L/13+1;if(L%13==0&&L)an=L/13;
 char kisa[12];memset(kisa,' ',11);kisa[11]=0;          // benzersiz kisa ad: adin ozeti
 uint32_t oz=2166136261u;for(int i=0;i<L;i++)oz=(oz^uint8_t(ad[i]))*16777619u;oz^=micros()*2654435761u;
 static const char hx[]="0123456789ABCDEFGHJKMNPQRSTVWXYZ";int j=0;
 for(int i=0;i<L&&j<2&&ad[i]!='.';i++)if(isalnum(uint8_t(ad[i]))&&uint8_t(ad[i])<128)kisa[j++]=toupper(ad[i]);
 for(int i=0;i<4;i++)kisa[j++]=hx[oz>>i*5&31];kisa[j++]='~';kisa[j++]='1';
 const char*u=strrchr(ad,'.');if(u&&!klasor)for(int i=0;i<3&&u[1+i];i++)kisa[8+i]=toupper(u[1+i]);
 uint8_t cs=0;for(int i=0;i<11;i++)cs=uint8_t((cs&1)<<7)+(cs>>1)+uint8_t(kisa[i]);
 const uint8_t pos[]={1,3,5,7,9,14,16,18,20,22,24,28,30};
 for(int a=0;a<an;a++){uint8_t*e=g+(an-1-a)*32;e[0]=(a+1)|(a==an-1?64:0);e[11]=15;e[13]=cs;for(int i=0;i<13;i++){int q=a*13+i;k16(e+pos[i],q<L?harf16(ad[q]):q==L?0:0xFFFF);}}
 uint8_t*e=g+an*32;memcpy(e,kisa,11);e[11]=klasor?0x10:0x20;k32(e+14,t);k16(e+18,t>>16);k16(e+20,k>>16);k32(e+22,t);k16(e+26,k);k32(e+28,klasor?0:boy);
 return girdiYaz(dir,g,an+1);
}
bool adBul(depo::Oge dir,const char*ad,depo::Oge&o){
 static depo::Oge g[8];for(int a=0;a<4000;a+=8){int n=bk.entries(dir,a,g);if(n<0)return false;for(int i=0;i<n;i++)if(!strcasecmp(g[i].name,ad)){o=g[i];return true;}if(n<8)break;}
 return false;
}
bool klasorBul(const char*ad,depo::Oge&o){               // yoksa olusturur
 if(!ad[0]){o=bk.topDir();return true;}
 if(adBul(bk.topDir(),ad,o)&&o.folder)return true;
 uint32_t k=bosBul(1);if(!k){hata="Kart dolu";return false;}
 if(!kumeSifirla(k)){hata="Karta yaz\375lamad\375";return false;}
 uint32_t kb=bk.kumeSektoru()*512;
 if(!bk.exfatMi()){
  if(!oku1(bk.lbaBul(k)))return false;uint32_t t=dosTarih();
  for(int i=0;i<2;i++){uint8_t*e=sk+i*32;memset(e,' ',11);e[0]='.';if(i)e[1]='.';e[11]=0x10;k32(e+14,t);k16(e+18,t>>16);k32(e+22,t);if(!i){k16(e+20,k>>16);k16(e+26,k);}}
  if(!yaz1(bk.lbaBul(k)))return false;
 }
 if(!zincirYaz(k,1)||!girdiEkle(bk.topDir(),ad,true,k,bk.exfatMi()?kb:0)){if(!hata)hata="Klas\366r a\347\375lamad\375";return false;}
 return adBul(bk.topDir(),ad,o);
}
void adTemizle(char*ad){for(char*p=ad;*p;p++)if(strchr("\\/:*?\"<>|",*p)||uint8_t(*p)<32||(uint8_t(*p)>=127&&uint8_t(*p)<160))*p='-';int n=strlen(ad);while(n&&(ad[n-1]==' '||ad[n-1]=='.'))ad[--n]=0;}
// ---- Dosya akisi. enCok: ayrilacak bayt. tam: buf en az 512 bayt, sektorun kati
bool basla(uint32_t enCok,uint8_t*buf,uint32_t bufBoy){
 acik=false;hata=nullptr;if(!depo::hazir()){hata="SD kart okunamad\375";return false;}
 bk.onbellekSil();if(bk.exfatMi()&&!exHazir()){hata="exFAT bu kartta yaz\375lam\375yor";return false;}
 uint32_t kb=bk.kumeSektoru()*512;adetK=uint32_t((uint64_t(enCok)+kb-1)/kb);if(!adetK)adetK=1;
 ilkK=bosBul(adetK);if(!ilkK){hata="Kartta yer yok";return false;}
 lbaS=bk.lbaBul(ilkK);yazilan=0;sinir=uint32_t(min(uint64_t(0xFFFFFE00u),uint64_t(adetK)*kb));tampon_=buf;tBoy=bufBoy;tN=0;return acik=true;
}
bool bosalt(){
 if(!tN)return true;uint32_t n=(tN+511)/512;memset(tampon_+tN,0,n*512-tN);
 if(!kt.yaz(lbaS+(yazilan-tN)/512,tampon_,n)){hata="Karta yaz\375lamad\375";acik=false;return false;}
 tN=0;return true;
}
bool ekle(const uint8_t*p,uint32_t n){
 if(!acik)return false;if(n>sinir-yazilan){hata="Ayr\375lan yer doldu";return false;}
 while(n){uint32_t k=min(n,tBoy-tN);memcpy(tampon_+tN,p,k);tN+=k;yazilan+=k;p+=k;n-=k;if(uint32_t(tN)==tBoy&&!bosalt())return false;}
 return true;
}
bool ilkSektor(const uint8_t*p){return acik&&kt.yaz(lbaS,p);}
char sonAd[62];
bool bitir(const char*klasor,const char*ad){             // ad doluysa " 2", " 3" eklenir
 if(!acik||!bosalt())return false;acik=false;if(!yazilan){hata="Dosya bo\376";return false;}
 depo::Oge dir={},o;uint32_t kb=bk.kumeSektoru()*512,n=(yazilan+kb-1)/kb,k=ilkK;
 if(!zincirYaz(k,n)){hata="Dosya tablosu yaz\375lamad\375";return false;}
 if(!klasorBul(klasor,dir))return false;
 char t[62];strncpy(t,ad,54);t[54]=0;adTemizle(t);if(!t[0])strcpy(t,"dosya");strcpy(sonAd,t);
 for(int i=2;i<100&&adBul(dir,sonAd,o);i++){const char*u=strrchr(t,'.');int g=u?int(u-t):int(strlen(t));snprintf(sonAd,62,"%.*s %d%s",min(g,46),t,i,u?u:"");}
 if(!girdiEkle(dir,sonAd,false,k,yazilan)){if(!hata)hata="Dizine yaz\375lamad\375";return false;}
 return true;
}
void vazgec(){acik=false;}
// Var olan dosyanin icindeki sektorleri degistirir (boy degismez)
bool yerinde(depo::Dosya&d,uint32_t yer,const uint8_t*p,uint32_t n){
 uint32_t spc=bk.kumeSektoru();
 for(uint32_t i=0;i<n;i+=512){uint32_t s=(yer+i)/512;if(yer+i+512>d.boy||!d.bul(s/spc)||!kt.yaz(bk.lbaBul(d.kume)+s%spc,p+i))return false;}
 surumNo++;return true;
}
}
