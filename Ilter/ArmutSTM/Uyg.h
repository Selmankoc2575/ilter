namespace mesaj{extern int okunmamis;}
// Telefon gibi ana ekran: 4 sayfa, dock, widget, surukle birak, uygulama cekmecesi
enum UygNo:uint8_t{U_YOK,U_CEKMECE,U_WIKI,U_CEVIRI,U_VIDEO,U_MUZIK,U_GALERI,U_KITAP,U_NOT,U_YAPILACAK,U_SAAT,U_TAKVIM,U_GPS,U_EVEDON,U_HIZ,U_ADIM,U_SENSOR,U_TERAZI,U_HESAP,U_BIRIM,U_KRONO,U_OZELGUN,U_FENER,U_ACIL,U_QR,U_TON,U_TABLO,U_ATLAS,U_DOSYA,U_KASA,U_SDAPP,U_AYAR,U_SISTEM,U_MESAJ,U_TELSIZ,U_TELEFON,U_YARDIM,U_KART,U_KAYIT,U_YURU,U_SON};
struct Uygulama{const char*ad;uint8_t sim;uint16_t a,b;Page sayfa;};
const Uygulama uyg[U_SON]={
 {"",0,0,0,Home},
 {"T\374m\374",B_CEKMECE,renk(88,98,124),renk(56,64,88),Cekmece},
 {"Wiki",B_WIKI,renk(250,250,252),renk(200,206,220),Wiki},
 {"\307eviri",B_CEVIRI,renk(70,140,255),renk(30,84,220),Cevir},
 {"Video",B_VIDEO,renk(255,96,88),renk(208,36,60),Videolar},
 {"M\374zik",B_MUZIK,renk(255,92,150),renk(214,36,110),Muzik},
 {"Galeri",B_GALERI,renk(255,190,70),renk(240,120,50),Galeri},
 {"Kitap",B_KITAP,renk(255,150,60),renk(216,96,24),Kitaplik},
 {"Notlar",B_NOT,renk(255,214,80),renk(236,170,30),Notes},
 {"Liste",B_YAPILACAK,renk(74,208,140),renk(28,160,100),Yapilacak},
 {"Saat",B_SAAT,renk(60,66,86),renk(26,30,44),Saat},
 {"Takvim",B_TAKVIM,renk(255,92,92),renk(214,48,64),Calendar},
 {"GPS",B_HARITA,renk(90,200,110),renk(38,150,76),GPSView},
 {"Eve D\366n",B_EVEDON,renk(92,170,255),renk(38,110,226),EveDon},
 {"H\375z",B_HIZ,renk(120,110,255),renk(76,60,214),HizGos},
 {"Ad\375m",B_ADIM,renk(255,130,90),renk(226,76,56),Adim},
 {"Sens\366r",B_SENSOR,renk(80,190,220),renk(30,132,176),Weather},
 {"Terazi",B_TERAZI,renk(150,160,180),renk(96,106,130),Weather},
 {"Hesap",B_HESAP,renk(255,164,50),renk(236,120,16),Calculator},
 {"Birim",B_BIRIM,renk(110,130,170),renk(66,84,124),Convert},
 {"Krono",B_KRONO,renk(86,92,116),renk(44,48,66),Watch},
 {"G\374n Say",B_OZELGUN,renk(214,110,255),renk(150,56,214),OzelGun},
 {"Fener",B_FENER,renk(255,226,110),renk(244,184,40),Fener},
 {"SOS",B_SOS,renk(255,76,76),renk(196,20,36),Acil},
 {"QR",B_QR,renk(70,76,96),renk(30,34,48),Qr},
 {"Ton",B_TON,renk(80,220,210),renk(26,160,164),Ton},
 {"Tablo",B_TABLO,renk(130,120,240),renk(84,70,200),Elements},
 {"Atlas",B_ATLAS,renk(70,170,240),renk(24,110,196),Atlas},
 {"Dosya",B_DOSYA,renk(90,160,250),renk(44,110,222),Files},
 {"Kasa",B_KASA,renk(120,128,146),renk(70,76,96),Pin},
 {"SD Apps",B_SDAPP,renk(160,120,240),renk(110,70,206),Packages},
 {"Ayarlar",B_AYAR,renk(142,150,168),renk(92,98,118),AyarSayfa},
 {"Sistem",B_SISTEM,renk(84,150,160),renk(40,100,114),SystemInfo},
 {"Mesaj",B_MESAJ,renk(70,214,120),renk(20,160,84),Mesaj},
 {"Telsiz",B_TELSIZ,renk(255,150,70),renk(226,92,30),Telsiz},
 {"Telefon",B_TELEFON,renk(100,150,255),renk(50,90,226),Telefon},
 {"\335lk Yard\375m",B_YARDIM,renk(255,96,96),renk(214,34,48),IlkYardim},
 {"Kartlar",B_KART,renk(176,120,255),renk(116,64,220),Kartlar},
 {"Kay\375t",B_KAYIT,renk(255,92,110),renk(190,30,66),Kaydedici},
 {"Y\374r\374y\374\376",B_YURU,renk(80,200,170),renk(24,130,120),Yuruyus},
};
namespace duzen {
void varsayilan(){
 const uint8_t s0[]={0,0,0,0,0,0,0,0,U_VIDEO,U_GALERI,U_KITAP,U_SAAT,U_ADIM,U_YAPILACAK,U_FENER,U_AYAR};
 const uint8_t s1[]={U_NOT,U_TAKVIM,U_HESAP,U_BIRIM,U_GPS,U_KART,U_EVEDON,U_HIZ,U_KAYIT,U_SENSOR,U_TERAZI,U_KRONO,U_DOSYA,U_KASA,U_QR,U_ACIL};
 const uint8_t s2[]={0,0,0,0,0,0,0,0,U_TABLO,U_ATLAS,U_SDAPP,U_TON,U_OZELGUN,U_SISTEM,0,0};
 memcpy(v.yuva[0],s0,16);memcpy(v.yuva[1],s1,16);memcpy(v.yuva[2],s2,16);const uint8_t s3[16]={U_MESAJ,U_TELSIZ,U_TELEFON,U_YARDIM,U_YURU,0,0,0,0,0,0,0,0,0,0,0};memcpy(v.yuva[3],s3,16);v.yedek=6;
 const uint8_t d[]={U_WIKI,U_CEVIRI,U_MUZIK,U_CEKMECE};memcpy(v.dock,d,4);
 v.parca[0]=1;v.parca[2]=4;v.sesDuzey=35;v.saatDilimi=30;v.gpsSaat=1;v.adimAcik=1;v.adimHedef=6000;v.kitapBoy=1;
 strcpy(v.acil[0],"Ad: ");strcpy(v.acil[1],"Kan grubu: ");strcpy(v.acil[2],"Yak\375n\375m: ");
}
}
// ---- Duvar kagidi
struct DuvarK{const char*ad;uint8_t u[3],a[3],p1[3],p2[3];int16_t x1,y1,r1,x2,y2,r2;};
const DuvarK duvarlar[]={
 {"Gece mavisi",{14,20,44},{36,24,74},{70,96,220},{150,60,180},40,60,190,220,260,200},
 {"G\374n bat\375m\375",{40,20,70},{230,96,70},{255,170,90},{240,70,120},180,230,200,20,120,160},
 {"Orman",{8,34,36},{20,84,66},{70,190,130},{30,120,150},210,70,180,30,280,200},
 {"Okyanus",{6,30,64},{10,120,160},{60,190,230},{30,70,190},60,250,210,220,60,170},
 {"Erik",{36,12,52},{94,28,96},{230,90,170},{90,70,220},30,40,180,220,240,200},
 {"K\366m\374r",{12,13,18},{30,33,42},{64,70,88},{40,44,58},190,40,190,30,280,180}};
constexpr int DUVAR_SAYI=6;                         // 6 = ESP32'de saklanan foto
int duvarHata=0;
void duvarHazir(const DuvarK&k){
 static const uint8_t bayer[16]={0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5};
 for(int y=ky0;y<ky1;y++){
  uint16_t*p=nokta(kx0,y);int t=y*256/320;
  int tb[3];for(int i=0;i<3;i++)tb[i]=k.u[i]*256+(k.a[i]-k.u[i])*t;
  int d1=(y-k.y1)*(y-k.y1),d2=(y-k.y2)*(y-k.y2),R1=k.r1*k.r1,R2=k.r2*k.r2;
  for(int x=kx0;x<kx1;x++){
   int a=256-(d1+(x-k.x1)*(x-k.x1))*256/R1,b=256-(d2+(x-k.x2)*(x-k.x2))*256/R2;
   a=a>0?a*a>>9:0;b=b>0?b*b>>9:0;
   int c[3];int dt=bayer[(y&3)*4+(x&3)]*128;
   for(int i=0;i<3;i++){int v=tb[i];v+=(k.p1[i]*256-v)/256*a;v+=(k.p2[i]*256-v)/256*b;c[i]=v;}
   int r=min(255,(c[0]+dt)>>8),g=min(255,(c[1]+dt/2)>>8),m=min(255,(c[2]+dt)>>8);
   *p++=renk(r,g,m);
  }
 }
}
bool duvarFoto(uint8_t op){                          // bandi ESP32'den boru hattiyla al
 auto&h=wiki::helper;int ilk=ky0/4,son=(ky1+3)/4;
 if(!h.var)return false;
 for(int i=ilk;i<=son;i++){
  bool iyi=i<son?h.yolla(op,uint32_t(i)*cw::span):h.yolla(cw::Idle);
  if(i==ilk)continue;
  int s=i-1;if(!iyi||h.frame.cmd!=op||h.frame.status||h.frame.offset!=uint32_t(s)*cw::span)return false;
  for(int j=0;j<4;j++){int y=s*4+j;if(y<ky0||y>=ky1)continue;
   uint16_t*p=nokta(kx0,y);const uint8_t*q=h.frame.payload+j*480+kx0*2;for(int x=kx0;x<kx1;x++,q+=2)*p++=q[0]<<8|q[1];}
 }
 return true;
}
void duvarCiz(){
 int d=duzen::v.duvar;
 if(d>=DUVAR_SAYI){if(duvarHata<3){if(duvarFoto(cw::DuvarOku))return;duvarHata++;}d=0;}
 duvarHazir(duvarlar[d]);
}
// ---- Durum cubugu
bool muzikCaliyor();bool alarmKurulu();void sonrakiAlarm(char*);
void durumBoya(){
 if(!gorunur(0,0,240,21))return;
 char s[12];clockText(s);yazi(8,4,s,F1,BEYAZ);int x=218;
 if(wiki::helper.var==false){simge(x-2,0,K_SESSIZ,BEYAZ,18);x-=20;}
 if(depo::hazirMi){simge(x-2,0,K_SD,BEYAZ);x-=20;}
 if(nav::fixed()){simge(x-2,0,K_GPS,BEYAZ);x-=20;}
 if(alarmKurulu()){simge(x-2,0,K_ZIL,BEYAZ);x-=20;}
 if(mesaj::okunmamis){simge(x-2,0,K_BALON,mint);x-=20;}
 if(muzikCaliyor()){simge(x-2,0,K_NOTA,mint);x-=20;}
}
namespace klavye{void ac(char*,int,const char*,Page);}
namespace cekmece{extern int hedef,hedefSayfa;}
void kisayolAc(int);void kisayolEkle(const depo::Kayit&);
