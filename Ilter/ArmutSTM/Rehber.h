// Ilk yardim rehberi, ders kartlari, ses kaydedici, yuruyus kaydi
namespace yardim {                                      // yazi ve resimler ESP32'nin hafizasinda
struct Konu{char ad[28];uint8_t adim,bayrak;uint16_t renk;uint32_t yer;};static_assert(sizeof(Konu)==36,"konu");
constexpr int ENCOK=32;Konu*const konu=(Konu*)(workArea+20480);uint8_t*const pik=workArea;uint16_t pal[16];
int adet=0,no=-1,adimNo=0,son=0;uint32_t resimYer=0;char metin[136];const char*hata=nullptr;bool ritim=false;uint32_t vurus=0;
bool oku(uint32_t y,void*p,uint32_t n){
 uint8_t*o=(uint8_t*)p;auto&h=wiki::helper;while(n){bool iyi=false;for(int i=0;i<3&&!iyi;i++)iyi=h.ask(cw::Veri,y)&&h.frame.offset==y&&h.frame.len;if(!iyi)return false;uint32_t k=min(n,uint32_t(h.frame.len));memcpy(o,h.frame.payload,k);o+=k;y+=k;n-=k;}
 return true;
}
bool resim(int i){                                      // 16 renkli resmi coz: 240x150, noktasi 4 bit
 uint32_t g[2];if(!oku(resimYer+i*8,g,8)||g[1]<33||g[1]>16000)return false;uint32_t y=g[0]+32,s=g[0]+g[1];if(!oku(g[0],pal,32))return false;
 uint32_t n=0;bool uzun=false;uint8_t r=0;
 while(y<s){auto&h=wiki::helper;bool iyi=false;for(int t=0;t<3&&!iyi;t++)iyi=h.ask(cw::Veri,y)&&h.frame.offset==y&&h.frame.len;if(!iyi)return false;uint32_t k=min(s-y,uint32_t(h.frame.len));y+=k;
  for(uint32_t q=0;q<k;q++){uint8_t v=h.frame.payload[q];int m;if(uzun){uzun=false;m=v+16;}else{r=v&15;m=(v>>4)+1;if(m==16){uzun=true;continue;}}
   while(m--&&n<36000){if(n&1)pik[n>>1]|=r;else pik[n>>1]=r<<4;n++;}}}
 return n==36000;
}
bool adimYukle(){uint8_t s[136];if(!oku(konu[no].yer+adimNo*136,s,136)||!resim(s[0]))return false;memcpy(metin,s+1,135);metin[135]=0;return true;}
void satir(int i,lis::Satir&s){strcpy(s.ust,konu[i].ad);s.simge=i==0?K_YILDIZ:konu[i].bayrak&1?K_KALP:K_ARTI;s.renk=konu[i].renk;}
void boya(){
 baslik(no<0?"\335lk Yard\375m":konu[no].ad,-1);
 if(hata){yaziOrta(120,130,hata,F2,KIRMIZI);yaziOrta(120,156,"Acil durumda 112'yi ara",F2,BEYAZ);return;}
 kutu(190,7,44,24,12,KIRMIZI);yaziOrta(212,11,"112",F2,BEYAZ);
 if(no<0){lis::boya();yaziOrta(120,307,dil::acik()?"Yaln\375zca T\374rk\347e":"E\360itim yerine ge\347mez. Acilde \366nce 112",F1,SOLUK);return;}
 for(int y=max(38,ky0);y<min(188,ky1);y++){uint16_t*p=nokta(kx0,y);for(int x=kx0;x<kx1;x++){int n=(y-38)*240+x;*p++=pal[(n&1)?pik[n>>1]&15:pik[n>>1]>>4];}}
 if(konu[no].bayrak&1){kutu(6,160,86,24,12,ritim?KIRMIZI:renk(28,36,58));yaziOrta(49,164,ritim?"Durdur":"Ritim 110",F1,BEYAZ);}
 sarYaz(10,194,222,metin,F2,BEYAZ,19,true,5);
 simge(10,296,K_SOL,adimNo?mint:KART2);for(int i=0;i<konu[no].adim;i++)daire(120-(konu[no].adim-1)*7+i*14,306,i==adimNo?5:3,i==adimNo?mint:SOLUK);simge(210,296,adimNo+1<konu[no].adim?K_SAG:K_TIK,mint);
}
void ritimKur(bool a){if(a==ritim)return;ritim=a;if(a){static const cw::Nota n[]={{1500,45,100,1},{0,500,0,0}};mz::dur();ses::ton(n,2,true);}else ses::tonSus();}
void liste(){ritimKur(false);no=-1;lis::kur(adet,satir);lis::sec=son;lis::bas=son-2;lis::sinirla();yenile();}
void ac(){
 hata=nullptr;ritim=false;nav::layerCache=-1;uint8_t b[16];
 if(!wiki::helper.baglan()||!oku(0,b,16)||memcmp(b,"IY1",4)){hata="ESP32 cevap vermiyor";no=-1;adet=0;yenile();return;}
 adet=min(ENCOK,int(le16(b+4)));resimYer=le32(b+12);if(!oku(le32(b+8),konu,adet*sizeof(Konu))){hata="Aktar\375m hatas\375";adet=0;}
 liste();
}
void git(int a){if(a>=konu[no].adim){liste();return;}adimNo=max(0,a);if(!adimYukle())hata="Aktar\375m hatas\375";lastInput=millis();yenile();}
void sec(int i){no=son=i;git(0);}
void dokun(Point p){
 if(hata){ac();return;}
 if(no<0){int i=lis::bul(p);if(i>=0){lis::sec=i;sec(i);}return;}
 if((konu[no].bayrak&1)&&p.x<96&&p.y>154&&p.y<190){ritimKur(!ritim);yenile(0,156,100,32);return;}
 if(p.y>40)git(adimNo+(p.x<90?-1:1));
}
void joy(int dx,int dy){if(no<0)lis::joy(dy);else git(adimNo+(dx+dy<0?-1:adimNo+1<konu[no].adim?1:0));}
void bas(){if(no<0){if(adet)sec(lis::sec);}else if(konu[no].bayrak&1){ritimKur(!ritim);yenile(0,156,100,32);}else git(adimNo+1);}
bool geri(){if(no<0)return false;liste();return true;}
void kapat(){ritimKur(false);no=-1;}
void tik(){if(no>=0)lastInput=millis();if(ritim&&millis()-vurus>545){vurus=millis();static bool k;k=!k;yenile(6,160,86,24);}}
void surukle(int dx,int dy,Point){if(no<0)lis::kay(dy);else if(abs(dx)>30)git(adimNo+(dx<0?1:-1));}
}
namespace kart {                                        // ders kartlari: "soru ; cevap" ya da "soru ; dogru ; yanlis ..."
constexpr int COK=1500;uint32_t*const yer=(uint32_t*)(workArea+8192);uint8_t*const defter=workArea+14336;uint8_t*const kutuS=defter+16;
int adet=0,no=0,simdi=-1,once[3]={-1,-1,-1},bilinen=0,tur=0,dogruS=0;bool acikK=false,test=false,calis=false,kirli=false,coklu=false;const char*hata=nullptr;
char soru[128],cevap[4][72];int secN=0,dogru=0,secilen=-1;uint32_t gecAn=0;uint32_t rs=1;
uint32_t rnd(uint32_t n){rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;return n?rs%n:0;}
void satir(int i,lis::Satir&s){depo::uzantisiz(s.ust,depo::liste[i].ad,46);depo::boyYaz(s.alt,depo::liste[i].boy);s.simge=K_YAZI;s.renk=uyg[U_KART].b;}
int alan(uint32_t y,int hangi,char*o,int n){            // satirin hangi. alani; alan sayisini dondurur
 int a=0,k,i=0,bos=0;o[0]=0;while(true){int c=kitap::harfAl(y,k);if(c<0||c=='\n')break;y+=k;if(c==0||c=='\r')continue;
  bool ayir=c==';'||c=='\t';if(c=='='&&bos){int k2;int s=kitap::harfAl(y,k2);if(s==' ')ayir=true;}
  bos=c==' ';if(ayir){a++;continue;}
  if(a==hangi&&i<n-1&&(i||c!=' '))o[i++]=c;}
 while(i&&o[i-1]==' ')i--;o[i]=0;return a+1;
}
uint32_t imza(){uint32_t h=2166136261u;auto&k=depo::liste[no];for(const char*p=k.ad;*p;p++)h=(h^uint8_t(*p))*16777619u;return (h^k.boy)*16777619u;}
void yukleDefter(){
 uint32_t z=imza();memset(defter,0,2048);
 for(int i=0;i<28;i++){uint8_t b[16];if(!dat::oku(dat::DESTE+i*2048,b,16))break;if(!memcmp(b,"DST1",4)&&le32(b+4)==z){dat::oku(dat::DESTE+i*2048,defter,2048);break;}}
 if(le32(defter)!=0x31545344){memcpy(defter,"DST1",4);yaz::k32(defter+4,z);}
 for(int i=0;i<adet;i++)if(kutuS[i]>5)kutuS[i]=0;
}
void sakla(){
 if(!kirli)return;kirli=false;uint32_t z=le32(defter+4),en=UINT32_MAX,maxS=0;int yerN=0;bool bul=false;
 for(int i=0;i<28;i++){uint8_t b[16];if(!dat::oku(dat::DESTE+i*2048,b,16))break;bool v=!memcmp(b,"DST1",4);uint32_t s=v?le32(b+8):0;maxS=max(maxS,s);if(v&&le32(b+4)==z){yerN=i;bul=true;}else if(!bul&&s<en){en=s;yerN=i;}}
 yaz::k32(defter+8,maxS+1);if(!dat::sakla(dat::DESTE+yerN*2048,defter,2048))bildir("\335lerleme kaydedilemedi");
}
void say(){bilinen=0;for(int i=0;i<adet;i++)bilinen+=kutuS[i]>=3;}
void siradaki(){
 static const uint8_t ag[]={12,14,8,4,2,1};uint32_t t=0;int en=min(adet,adet<40?adet:40+bilinen+tur/2);   // yeni kartlari azar azar kat
 for(int i=0;i<en;i++){bool gec=false;for(int o:once)if(adet>4&&o==i)gec=true;if(!gec)t+=ag[kutuS[i]];}
 uint32_t r=rnd(t);simdi=0;for(int i=0;i<en;i++){bool gec=false;for(int o:once)if(adet>4&&o==i)gec=true;if(gec)continue;if(r<ag[kutuS[i]]){simdi=i;break;}r-=ag[kutuS[i]];}
 once[2]=once[1];once[1]=once[0];once[0]=simdi;acikK=false;secilen=-1;tur++;
 int n=alan(yer[simdi],0,soru,128);char d[72];alan(yer[simdi],1,d,72);
 secN=0;if(n>=3||test){
  int y=min(3,n>=3?n-2:adet-1);dogru=rnd(y+1);
  for(int i=0,q=0;i<=y;i++){if(i==dogru){strcpy(cevap[i],d);continue;}
   if(n>=3)alan(yer[simdi],2+q++,cevap[i],72);
   else for(int dene=0;dene<20;dene++){int k=rnd(adet);if(k==simdi)continue;alan(yer[k],1,cevap[i],72);bool ayni=!strcmp(cevap[i],d);for(int j=0;j<i;j++)if(j!=dogru&&!strcmp(cevap[j],cevap[i]))ayni=true;if(!ayni)break;}}
  secN=y+1;
 }else strcpy(cevap[0],d);
}
void not_(int v){uint8_t&k=kutuS[simdi];k=v>0?min(5,int(k)+(v==2||!k?2:1)):1;kirli=true;say();}
void boya(){
 if(!calis){baslik("Ders Kartlar\375",K_HOP);lis::boya();return;}
 char s[48];depo::uzantisiz(s,depo::liste[no].ad,46);baslik(s,coklu?-1:test?K_YAZI:K_TIK);
 if(hata){yaziOrta(120,140,hata,F2,KIRMIZI,230);return;}
 snprintf(s,48,T("%d / %d \366\360renildi"),bilinen,adet);yazi(12,38,s,F1,SOLUK);kutu(150,42,80,6,3,KART2);int w=80*bilinen/max(1,adet);if(w>5)kutu(150,42,w,6,3,mint);
 if(secN){
  kutu(6,58,228,92,14,KART);int n=sarYaz(0,0,206,soru,F2,0,20,false,4);sarYaz(17,104-n*10,206,soru,F2,BEYAZ,20,true,4,nullptr,true);
  int h=162/secN>50?50:162/secN;for(int i=0;i<secN;i++){int y=156+i*h;bool o=lis::odak&&lis::sec==i;uint16_t z=secilen>=0?(i==dogru?YESIL:i==secilen?KIRMIZI:KART):o?KART2:KART;kutu(6,y,228,h-4,10,z);int m=sarYaz(0,0,206,cevap[i],F2,0,16,false,2);sarYaz(17,y+(h-4)/2-m*8,206,cevap[i],F2,secilen>=0&&i==dogru?SIYAH:BEYAZ,16,true,2);}
  return;
 }
 kutu(6,58,228,196,18,acikK?renk(24,78,72):KART);const Font&f=genislik(soru,F3)<200?F3:F2;int n=sarYaz(0,0,204,soru,f,0,24,false,6);sarYaz(18,(acikK?110:150)-n*12,204,soru,f,BEYAZ,24,true,6,nullptr,true);
 if(acikK){dolgu(30,156,180,1,SOLUK);const Font&g=genislik(cevap[0],F3)<200?F3:F2;n=sarYaz(0,0,204,cevap[0],g,0,24,false,4);sarYaz(18,204-n*12,204,cevap[0],g,mint,24,true,4,nullptr,true);
  const char*b[]={"Bilemedim","Zorland\375m","Bildim"};const uint16_t r[]={KIRMIZI,TURUNCU,YESIL};for(int i=0;i<3;i++){kutu(6+i*77,264,74,48,12,lis::odak&&lis::sec!=i?KART:r[i]);yaziOrta(43+i*77,280,b[i],F1,BEYAZ);}}
 else yaziOrta(120,280,"Cevab\375 g\366rmek i\347in dokun",F2,mint);
}
void lAc(){calis=false;depo::taraK("KART",depo::Kitap);lis::kur(depo::sayi,satir,depo::listeHata?"SD kart okunamad\375":"Deste yok",depo::listeHata?"Kart\375 kontrol et":"KART klas\366r\374ne TXT koy: soru ; cevap");lis::sec=no;lis::sinirla();yenile();}
void ac(){nav::layerCache=-1;lAc();}
void baslat(int i){
 no=i;hata=nullptr;calis=true;adet=0;simdi=-1;tur=0;for(int&o:once)o=-1;rs=micros()|1;gecAn=0;
 dat::ac(true);                                         // calisma alani dolmadan once defteri hazirla
 auto&k=depo::liste[i];kitap::hata=nullptr;kitap::blokN=0;if(!depo::hazir()||!depo::ac(k,kitap::d)){hata="Dosya okunamad\375";yenile();return;}
 uint32_t y=0;bool bas_=true,dolu=false;uint32_t b=0;coklu=false;
 while(y<k.boy&&adet<COK){int c=kitap::bayt(y);if(c<0)break;if(bas_){b=y;bas_=false;dolu=false;}if(c==';'||c=='\t'||c=='=')dolu=true;y++;if(c=='\n'||y==k.boy){if(dolu)yer[adet++]=b;bas_=true;if(!(adet&63))nav::poll();}}
 if(adet<2){hata="Sat\375rlar: soru ; cevap";yenile();return;}
 char t[8];coklu=alan(yer[0],0,t,8)>=3;yukleDefter();say();lis::sec=0;siradaki();yenile();
}
void degerlendir(int i){not_(i==0?-1:i);siradaki();lis::sec=0;yenile(0,36,240,284);}
void secenek(int i){if(secilen>=0){gecAn=1;return;}if(i<0||i>=secN)return;secilen=i;not_(i==dogru?1:-1);static const cw::Nota iyi[]={{880,60,60,0},{1320,90,60,0}},kotu[]={{220,160,70,2}};if(!muzikCaliyor())ses::ton(i==dogru?iyi:kotu,i==dogru?2:1);gecAn=millis()+(i==dogru?700:2200);yenile(0,36,240,284);}
void dokun(Point p){
 if(!calis){if(p.y<40&&p.x>190){lAc();return;}int i=lis::bul(p);if(i>=0){lis::sec=i;baslat(i);}return;}
 if(hata){lAc();return;}
 if(p.y<38){if(p.x>190&&!coklu){test=!test;siradaki();yenile();bildir(test?"Test: do\360ru cevab\375 se\347":"Kart: \347evir ve de\360erlendir");}return;}
 if(secN){int h=162/secN>50?50:162/secN;secenek(p.y>=156?(p.y-156)/h:-1);return;}
 if(!acikK){acikK=true;yenile(0,56,240,264);}else if(p.y>=258)degerlendir(constrain(int(p.x)/80,0,2));
}
void joy(int dx,int dy){if(!calis){lis::joy(dy);return;}lis::odak=true;if(secN)lis::sec=wrap(lis::sec+dx+dy,secN);else lis::sec=wrap(lis::sec+dx+dy,3);yenile(0,150,240,170);}
void bas(){if(!calis){if(depo::sayi)baslat(lis::sec);return;}if(secN)secenek(lis::sec);else if(!acikK){acikK=true;yenile(0,56,240,264);}else degerlendir(lis::sec);}
void tik(){if(calis)if(gecAn&&secilen>=0&&int32_t(millis()-gecAn)>=0){gecAn=0;siradaki();yenile(0,36,240,284);}}
bool geri(){if(!calis)return false;sakla();lAc();return true;}
void kapat(){if(calis)sakla();calis=false;kitap::d.acik=false;}
void surukle(int,int dy,Point){if(!calis)lis::kay(dy);}
}
namespace kaydedici {                                   // INMP441 -> ESP32 -> SD, 12 kHz 16 bit WAV
bool kayit=false;uint32_t pos=0,bas0=0,an=0;const char*hata=nullptr;uint8_t*const tamp=workArea+12288;constexpr uint32_t HZ=12000;uint8_t cubuk[40];int cb=0;
void satir(int i,lis::Satir&s){depo::uzantisiz(s.ust,depo::liste[i].ad,46);char t[12];sureFmt(t,depo::liste[i].boy/(HZ*2));strcpy(s.alt,t);s.simge=mz::caliyor&&mz::sayi==1&&mz::liste[0].kume==depo::liste[i].kume?K_SES:K_OYNAT;s.renk=uyg[U_KAYIT].b;}
void boya(){
 baslik("Ses Kaydedici",-1);
 if(!kayit){lis::boya();kutu(0,222,240,110,18,KART);daire(120,268,30,BEYAZ);daire(120,268,24,KIRMIZI);yaziOrta(120,302,hata?hata:kab::gecerli&&!kab::d.mikVar?"INMP441 mikrofon tak\375l\375 de\360il":"Kaydetmek i\347in dokun",F1,hata?KIRMIZI:SOLUK,232);return;}
 char s[12];uint32_t sn=pos/(HZ*2);snprintf(s,12,"%02d:%02d",int(sn/60),int(sn%60));yazi(120-genislik(s,FS)/2,72,s,FS,BEYAZ);daire(120,60,5,KIRMIZI);
 for(int i=0;i<40;i++){int h=max(3,cubuk[(cb+i)%40]*70/255);kutu(4+i*6,186-h/2,4,h,2,mint);}
 daire(120,268,30,BEYAZ);kutu(107,255,26,26,5,KIRMIZI);yaziOrta(120,302,"Bitirmek i\347in dokun",F1,SOLUK);
}
void liste(){depo::taraK("KAYIT",depo::Sarki);lis::kur(depo::sayi,satir,depo::listeHata?"SD kart okunamad\375":"Kay\375t yok","");lis::gor=4;lis::sec=lis::bas=max(0,depo::sayi-1);lis::sinirla();}
void ac(){kayit=false;hata=nullptr;kab::oku();nav::layerCache=-1;liste();yenile();}
void basla(){
 hata=nullptr;mz::dur();if(!kab::oku()){hata="ESP32 cevap vermiyor";yenile();return;}if(!kab::d.mikVar){hata="INMP441 mikrofon tak\375l\375 de\360il";yenile();return;}
 bool iyi=false;for(uint32_t dk:{120u,30u,5u})if(!iyi)iyi=yaz::basla(dk*60*HZ*2+512,tamp,16384);
 if(!iyi){hata=yaz::hata;yenile();return;}
 uint8_t b[512]={};yaz::ekle(b,512);if(!wiki::helper.ask(cw::MikAc,1)){yaz::vazgec();hata="Mikrofon a\347\375lamad\375";yenile();return;}
 pos=0;kayit=true;memset(cubuk,0,40);yenile();
}
bool cek(uint32_t sure){                                // ESP32'deki sesi karta aktar; false: hata
 auto&h=wiki::helper;uint32_t t=millis(),istek=UINT32_MAX;int bos=0;
 while(millis()-t<sure){uint32_t r=istek==pos?pos+cw::span:pos;bool iyi=h.yolla(cw::MikAl,r);istek=r;
  if(iyi&&h.frame.cmd==cw::MikAl&&!h.frame.status&&h.frame.offset==pos&&h.frame.len){if(!yaz::ekle(h.frame.payload,h.frame.len))return false;pos+=h.frame.len;bos=0;}
  else if(++bos>3)break;}
 return true;
}
void bitir(){
 if(!kayit)return;kayit=false;auto&h=wiki::helper;h.ask(cw::MikAc,0);bool iyi=yaz::acik;for(int i=0;i<40&&iyi;i++){uint32_t e=pos;iyi=cek(120);if(e==pos)break;}
 uint8_t b[512]={};memcpy(b,"RIFF",4);yaz::k32(b+4,pos+504);memcpy(b+8,"WAVEfmt ",8);yaz::k32(b+16,16);b[20]=1;b[22]=1;yaz::k32(b+24,HZ);yaz::k32(b+28,HZ*2);b[32]=2;b[34]=16;memcpy(b+36,"JUNK",4);yaz::k32(b+40,460);memcpy(b+504,"data",4);yaz::k32(b+508,pos);
 char ad[40];snprintf(ad,40,"%04d-%02d-%02d %02d.%02d.wav",nowDate.y,nowDate.m,nowDate.d,nowDate.h,nowDate.min);
 if(pos<4800){yaz::vazgec();hata="Kay\375t \347ok k\375sa";}else if(!yaz::bitir("KAYIT",ad)||!wiki::host.yaz(yaz::lbaS,b))hata=yaz::hata?yaz::hata:"Kaydedilemedi";
}
void dugmeBas(){if(kayit){bitir();liste();yenile();if(!hata)bildir("Kaydedildi");}else basla();}
void cal(int i){if(muzikCaliyor()&&mz::liste[0].kume==depo::liste[i].kume){mz::dur();}else{mz::dur();mz::liste[0]=depo::liste[i];mz::sayi=1;mz::tekrar=0;mz::cal(0);if(mz::hata)bildir(mz::hata);}lis::ciz();}
void dokun(Point p){if(p.y>=222){dugmeBas();return;}if(kayit)return;int i=lis::bul(p);if(i>=0){lis::sec=i;cal(i);}}
void joy(int,int dy){if(!kayit)lis::joy(dy);}
void bas(){dugmeBas();}
void tik(){
 if(!kayit){static bool e=false;if(e!=mz::caliyor){e=mz::caliyor;lis::ciz();}static uint8_t m=9;if(kab::gecerli&&m!=kab::d.mikVar){m=kab::d.mikVar;yenile(0,296,240,24);}return;}
 lastInput=millis();if(!cek(60)){hata=yaz::hata;bitir();liste();yenile();return;}
 if(yaz::sinir-pos<100000){dugmeBas();return;}
 if(millis()-an>150){an=millis();kab::oku();cubuk[cb]=min(255,int(kab::d.mikSeviye)/100);cb=(cb+1)%40;yenile(0,150,240,74);static uint32_t s=99;if(s!=pos/(HZ*2)){s=pos/(HZ*2);yenile(0,50,240,90);}}
}
void kapat(){if(kayit)bitir();}
void surukle(int,int dy,Point){if(!kayit)lis::kay(dy);}
}
namespace yuru {                                        // GPS yolu: harita cizgisi, GPX kaydi, geldigin yoldan donus
struct N{int16_t x,y;uint16_t t;};constexpr int COK=1000;N n[COK];int adet=0;int32_t en0=0,boy0=0;uint32_t bas0=0,sureS=0,an=0,sonFix=0;float yol=0,aralik=6;
bool acikK=false,donus=false;int hedefI=0;Date basT;
double enD(int i){return (en0+n[i].y)/1e5;}double boyD(int i){return (boy0+n[i].x)/1e5;}
void isle(){                                            // her sayfada calisir
 if(!acikK||!nav::fixed()||nav::loc.fixAt==sonFix)return;sonFix=nav::loc.fixAt;if(nav::loc.hdop>60)return;
 int32_t e=lround(nav::loc.lat*1e5),b=lround(nav::loc.lon*1e5);
 if(!adet){en0=e;boy0=b;bas0=millis();}
 int32_t dy=e-en0,dx=b-boy0;if(abs(dx)>32000||abs(dy)>32000)return;
 if(donus){                                             // en yakin noktadan ~30 m geriyi goster
  int yak=0;float d=1e9;for(int i=0;i<=hedefI&&i<adet;i++){float m=hypotf((n[i].x-dx)*cosf(en0*1.7453e-7f),n[i].y-dy);if(m<=d){d=m;yak=i;}}
  float t=0;int i=yak;while(i>0&&t<30){t+=metre(enD(i),boyD(i),enD(i-1),boyD(i-1));i--;}hedefI=max(i,yak>0?yak-1:0);if(hedefI<yak)yak=hedefI;hedefI=min(adet-1,yak+3);evdon::hedefKoy(int32_t(en0+n[yak].y),int32_t(boy0+n[yak].x));evdon::araNokta=yak>0;return;
 }
 if(adet){float m=metre(enD(adet-1),boyD(adet-1),nav::loc.lat,nav::loc.lon);if(m<aralik||m>3000)return;yol+=m;}
 if(adet==COK){for(int i=1;i<COK/2;i++)n[i]=n[i*2];adet=COK/2;aralik*=2;}
 n[adet++]={int16_t(dx),int16_t(dy),uint16_t(min(uint32_t(65535),(millis()-bas0)/2000))};
}
uint32_t sure(){return adet?acikK&&!donus?(millis()-bas0)/1000:sureS:0;}
void boya(){
 baslik("Y\374r\374y\374\376",-1);kutu(6,38,228,170,14,KART);char s[24];
 if(adet<2){yaziOrta(120,104,acikK?nav::fixed()?"Y\374r\374meye ba\376la":"GPS bekleniyor":"Yolunu kaydet,",F2,SOLUK);if(!acikK)yaziOrta(120,126,"kaybolmadan geri d\366n",F2,SOLUK);}
 else{
  int x0=0,x1=0,y0=0,y1=0;for(int i=0;i<adet;i++){x0=min(x0,int(n[i].x));x1=max(x1,int(n[i].x));y0=min(y0,int(n[i].y));y1=max(y1,int(n[i].y));}
  float c=cosf(en0*1.7453e-7f),w=max(20.f,(x1-x0)*c),h=max(20.f,float(y1-y0)),o=min(200/w,142/h),ox=120-(x0+x1)*c*o/2,oy=123+(y0+y1)*o/2;
  auto X=[&](int i){return ox+n[i].x*c*o;};auto Y=[&](int i){return oy-n[i].y*o;};int ad=max(1,adet/160);
  for(int i=0;i+1<adet;i+=ad){int j=min(adet-1,i+ad);cizgi(X(i),Y(i),X(j),Y(j),3.4f,mint);}
  daire(int(X(0)),int(Y(0)),6,YESIL);daire(int(X(0)),int(Y(0)),3,BEYAZ);int px=int(X(adet-1)),py=int(Y(adet-1));
  if(donus&&nav::fixed()){px=constrain(int(ox+(nav::loc.lon*1e5-boy0)*c*o),12,228);py=constrain(int(oy-(nav::loc.lat*1e5-en0)*o),44,202);}daire(px,py,7,BEYAZ);daire(px,py,5,KIRMIZI);
 }
 const char*b[]={"Yol","S\374re","Ort. km/sa"};for(int i=0;i<3;i++){int x=6+i*77;kutu(x,214,74,46,10,KART);yaziOrta(x+37,218,b[i],F1,SOLUK);
  if(i==0)mesafeYaz(s,yol);else if(i==1)sureFmt(s,sure());else{int v=sure()>20?int(yol/sure()*36):0;snprintf(s,24,"%d,%d",v/10,v%10);}yaziOrta(x+37,236,s,F2,BEYAZ,72);}
 if(!acikK)dugme(6,268,228,44,"Ba\376lat",true,mint);else{dugme(6,268,111,44,donus?"Yolu g\366ster":"Geri d\366n",true,donus?mint:MAVI);dugme(123,268,111,44,"Bitir",true,KIRMIZI);}
}
void ac(){yenile();}
bool gpx(){
 char s[160];uint32_t gerek=400+uint32_t(adet)*110;static uint8_t t[512];if(!yaz::basla(gerek,t,512))return false;
 auto y=[&](int k){return yaz::ekle((const uint8_t*)s,k);};
 if(!y(snprintf(s,160,"<?xml version=\"1.0\"?>\n<gpx version=\"1.1\" creator=\"Ilter\" xmlns=\"http://www.topografix.com/GPX/1/1\"><trk><name>Yuruyus</name><trkseg>\n")))return false;
 uint32_t gb=basT.h*3600+basT.min*60+basT.sec;
 for(int i=0;i<adet;i++){int32_t e=en0+n[i].y,b=boy0+n[i].x;Date d=basT;uint32_t z=gb+n[i].t*2u;int64_t u=int64_t(z)-10800;d.h=0;while(u<0){u+=86400;if(--d.d<1){if(--d.m<1){d.m=12;d.y--;}d.d=monthDays(d.y,d.m);}}while(u>=86400){u-=86400;if(++d.d>monthDays(d.y,d.m)){d.d=1;if(++d.m>12){d.m=1;d.y++;}}}
  if(!y(snprintf(s,160,"<trkpt lat=\"%s%ld.%05ld\" lon=\"%s%ld.%05ld\"><time>%04d-%02d-%02dT%02d:%02d:%02dZ</time></trkpt>\n",e<0?"-":"",labs(e)/100000,labs(e)%100000,b<0?"-":"",labs(b)/100000,labs(b)%100000,d.y,d.m,d.d,int(u/3600),int(u/60%60),int(u%60))))return false;}
 if(!y(snprintf(s,160,"</trkseg></trk></gpx>\n")))return false;
 char ad[48];snprintf(ad,48,"Yuruyus %04d-%02d-%02d %02d.%02d.gpx",basT.y,basT.m,basT.d,basT.h,basT.min);return yaz::bitir("YOL",ad);
}
void bitir(){
 sureS=sure();acikK=false;if(donus){donus=false;}
 if(adet<2)bildir("Kaydedilecek yol yok");else if(mz::caliyor){mz::dur();bildir(gpx()?"YOL klas\366r\374ne kaydedildi":yaz::hata?yaz::hata:"Kaydedilemedi");}else bildir(gpx()?"YOL klas\366r\374ne kaydedildi":yaz::hata?yaz::hata:"Kaydedilemedi");
 yenile();
}
void solBas(){
 if(!acikK){adet=0;yol=0;aralik=6;donus=false;sureS=0;acikK=true;basT=nowDate;bas0=millis();yenile();return;}
 if(!donus){if(adet<2){bildir("Hen\374z yol yok");return;}sureS=sure();donus=true;hedefI=adet-1;sonFix=0;evdon::hedefKoy(int32_t(en0+n[adet-1].y),int32_t(boy0+n[adet-1].x));isle();}
 evdon::git("Geldi\360in yol",evdon::hedefN.en,evdon::hedefN.boy,Yuruyus);
}
void dokun(Point p){if(p.y<264)return;if(!acikK||p.x<120)solBas();else bitir();}
void joy(int dx,int){if(acikK&&dx>0)bitir();}
void bas(){solBas();}
void tik(){if(acikK){if(millis()-lastInput>20000&&mz::caliyor)return;if(millis()-an>2000){an=millis();yenile(0,38,240,224);}}}
}
