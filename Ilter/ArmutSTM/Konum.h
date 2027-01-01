// GPS tabanli uygulamalar ve adim sayar
namespace adim {
uint32_t bugun=0;int gunu=-1;bool hazir=false;uint32_t son=0,sonAdim=0;float ort=1,tepe=0;bool yukari=false;int ardisik=0;
void isle(float g,uint32_t t){                          // ivme buyuklugu (g)
 ort+=(g-ort)*0.04f;float h=g-ort;tepe*=0.985f;if(fabsf(h)>tepe)tepe=fabsf(h);
 float esik=max(0.09f,tepe*0.45f);
 if(!yukari&&h>esik&&t-sonAdim>260){
  yukari=true;uint32_t ara=t-sonAdim;sonAdim=t;
  if(ara<1600){ardisik++;if(ardisik==6)bugun+=6;else if(ardisik>6)bugun++;}else ardisik=1;   // tek tuk sarsintiyi sayma
 }else if(yukari&&h<0)yukari=false;
}
void tik(){
 int g=nowDate.y*400+nowDate.m*32+nowDate.d;if(g!=gunu){if(gunu>=0)bugun=0;gunu=g;}
 if(!duzen::v.adimAcik||page==Weather||page==PusulaAyar||page==EveDon||vid::oynuyor)return;
 uint32_t t=millis();if(t-son<48)return;son=t;
 if(!hazir){static uint32_t dene=0;static int kez=0;if(diag::motion.enabled()){hazir=true;return;}if(dene&&t-dene<(kez>3?60000u:5000u))return;dene=t;kez++;if(diag::motion.state<diag::Wait)diag::ensure();hazir=diag::motion.enabled();return;}
 if(!bus::idle())return;
 uint8_t b[6];if(!bus::rd(diag::motion.addr,0x3b,b,6)){static int h=0;if(++h>20){h=0;hazir=false;}return;}
 float x=diag::be(b)/16384.f,y=diag::be(b+2)/16384.f,z=diag::be(b+4)/16384.f;isle(sqrtf(x*x+y*y+z*z),t);
}
void boya(){
 baslik("Ad\375m",-1);char s[40];int h=max(500,int(duzen::v.adimHedef));
 halka(120,140,82,14,0,360,KART);int d=min(uint32_t(360),bugun*360/h);if(d>2)halka(120,140,82,14,0,d,TURUNCU);
 simgeBuyuk(107,84,B_ADIM,TURUNCU);snprintf(s,12,"%lu",(unsigned long)bugun);yazi(120-genislik(s,FM)/2,122,s,FM,BEYAZ);
 snprintf(s,40,T("hedef %d"),h);yaziOrta(120,156,s,F1,SOLUK);
 uint32_t m=bugun*7/10;kutu(8,234,109,42,12,KART);kutu(123,234,109,42,12,KART);
 snprintf(s,20,"%lu,%02lu km",(unsigned long)(m/1000),(unsigned long)(m%1000/10));yaziOrta(62,246,s,F2,BEYAZ);
 snprintf(s,20,T("%%%d"),int(min(uint32_t(999),bugun*100/h)));yaziOrta(178,246,s,F2,BEYAZ);
 simge(12,288,K_SOL,mint);yaziOrta(120,290,!duzen::v.adimAcik?"Saya\347 kapal\375, dokun: a\347":hazir?"Hedefi de\360i\376tir":"HW-290 bulunamad\375",F1,SOLUK);simge(208,288,K_SAG,mint);
}
void ac(){yenile();}
void hedef(int d){duzen::v.adimHedef=constrain(int(duzen::v.adimHedef)+d*500,1000,30000);duzen::kirli=true;yenile();}
void dokun(Point p){if(p.y>276){if(!duzen::v.adimAcik){duzen::v.adimAcik=1;duzen::kirli=true;yenile();}else hedef(p.x<120?-1:1);}}
void joy(int dx,int dy){hedef(dx-dy);}
void bas(){duzen::v.adimAcik^=1;duzen::kirli=true;yenile();}
void sayfaTik(){static uint32_t e=0,a=0;if(a!=bugun&&millis()-e>600){e=millis();a=bugun;yenile(30,52,180,226);}}
}
float metre(double e1,double b1,double e2,double b2){
 const double R=0.017453292519943295;double de=(e2-e1)*R,db=(b2-b1)*R,a=sin(de/2)*sin(de/2)+cos(e1*R)*cos(e2*R)*sin(db/2)*sin(db/2);
 return float(12742000.0*asin(sqrt(min(1.0,a))));
}
float yonu(double e1,double b1,double e2,double b2){
 const double R=0.017453292519943295;double d=(b2-b1)*R;return direction::wrap360(float(atan2(sin(d)*cos(e2*R),cos(e1*R)*sin(e2*R)-sin(e1*R)*cos(e2*R)*cos(d))/R));
}
void mesafeYaz(char*o,float m){if(m<1000)snprintf(o,16,"%d m",int(m+.5f));else{int d=int(m/100+.5f);snprintf(o,16,"%d,%d km",d/10,d%10);}}
// Pusula ayari: bir tur, kuzey, dogu. Montaj yonunu ve eksen farkini birlikte duzeltir.
namespace pusula {
int asama=0;uint32_t an=0,turAn=0,uyariAn=0;const char*uyari="";float alt_[2],ust_[2];float yon=-1;
void oku(){for(unsigned k=0;k<sizeof(direction::cfg);k++)((uint8_t*)&direction::cfg)[k]=eeprom_buffered_read_byte(direction::offset+k);}
bool canli(){return diag::mag.state==diag::Live;}
void boya(){
 baslik("Pusula ayar\375",-1);const char*u,*a;char s[24];
 halka(120,130,70,6,0,360,KART);
 if(asama==1){int d=min(360,int(min(ust_[0]-alt_[0],ust_[1]-alt_[1])*3));if(d>3)halka(120,130,70,6,0,d,mint);}
 if(!asama&&yon>=0){float r=-yon*0.0174533f,x=sinf(r),y=-cosf(r);
  ucgen(120+x*58,130+y*58,120+y*14,130-x*14,120-y*14,130+x*14,KIRMIZI);ucgen(120-x*58,130-y*58,120+y*14,130-x*14,120-y*14,130+x*14,SOLUK);
  snprintf(s,24,T("%d derece"),int(yon+.5f)%360);yaziOrta(120,208,s,F2,mint);}
 else if(asama){snprintf(s,8,"%d/3",asama);yaziOrta(120,118,s,F3,BEYAZ);}
 if(!canli()){u="Pusula verisi yok";a="HW-290 ba\360lant\375s\375n\375 kontrol et";}
 else if(asama==1){u="D\374z tut, bir tur d\366nd\374r";a="En az 5 saniye s\374rs\374n";}
 else if(asama==2){u="\334st\374n\374 kuzeye \347evir";a="Telefon pusulas\375 ya da harita ile bul";}
 else if(asama==3){u="Sa\360a 90 derece \347evir";a="Ekran\375n \374st\374 do\360uya baks\375n";}
 else{u=direction::valid()?"Pusula ayarl\375":"Pusula ayarl\375 de\360il";a="Metalden uzakta, yatay tut";}
 bool uy=*uyari&&millis()-uyariAn<2500;yaziOrta(120,228,u,F2,BEYAZ);yaziOrta(120,250,uy?uyari:a,F1,uy?TURUNCU:SOLUK);
 dugme(14,272,212,38,asama?"Tamam":direction::valid()?"Yeniden ayarla":"Ba\376la",true,mint);
}
void ac(){oku();asama=0;yon=-1;uyari="";if(diag::motion.state<diag::Wait||!diag::mag.enabled())diag::ensure();yenile();}
void uyar(const char*s){uyari=s;uyariAn=millis();yenile(0,222,240,48);}
void bas(){
 using namespace direction;uyari="";
 if(!canli()||!horizontal()){uyar("Cihaz\375 d\374z tut");return;}
 if(!asama){for(int i=0;i<2;i++)alt_[i]=ust_[i]=diag::field[i];turAn=millis();asama=1;}
 else if(asama==1){
  if(millis()-turAn<5000||ust_[0]-alt_[0]<=60||ust_[1]-alt_[1]<=60){uyar("Yava\376\347a bir tur daha d\366nd\374r");return;}
  trial.x=(ust_[0]+alt_[0])/2;trial.y=(ust_[1]+alt_[1])/2;trial.rx=(ust_[0]-alt_[0])/2;trial.ry=(ust_[1]-alt_[1])/2;trial.model=diag::mag.addr;asama=2;
 }else{
  float a=raw(trial);if(!isfinite(a)||trial.model!=diag::mag.addr){uyar("Yak\375nda metal var, yeniden dene");return;}
  if(asama==2){trial.north=a;asama=3;}
  else{float d=norm(a-trial.north);if(fabsf(fabsf(d)-90)>18){uyar("Tam 90 derece \347evir");return;}trial.sign=d<0?-1:1;save();asama=0;bildir("Pusula ayarland\375");}
 }
 yenile();
}
void dokun(Point p){if(p.y>262)bas();}
bool geri(){if(asama){asama=0;yenile();return true;}go(AyarSayfa);return true;}
void tik(){
 diag::sampleSensors();lastInput=millis();
 if(asama==1&&canli()&&direction::horizontal())for(int i=0;i<2;i++){alt_[i]=min(alt_[i],diag::field[i]);ust_[i]=max(ust_[i],diag::field[i]);}
 if(millis()-an<200)return;an=millis();yon=-1;
 if(!asama&&direction::valid()&&canli()){float a=direction::raw(direction::cfg);if(isfinite(a))yon=direction::wrap360(direction::cfg.sign*direction::norm(a-direction::cfg.north));}
 yenile(46,56,148,170);static int e=-1;int k=canli()+(*uyari&&millis()-uyariAn<2500)*2;if(k!=e){e=k;yenile(0,222,240,48);}
}
}
namespace evdon {
int sec=0;bool yolda=false,gecici=false,araNokta=false;duzen::Nokta hedefN;Page donusS=Home;uint32_t an=0;float cihaz=-1;const char*kaynak="";
int doluSayi(){int n=0;while(n<6&&duzen::v.nokta[n].ad[0])n++;return n;}
void satir(int i,lis::Satir&s){
 if(i>=doluSayi()){strcpy(s.ust,"Buray\375 kaydet");strcpy(s.alt,nav::fixed()?"GPS konumu haz\375r":"GPS konumu bekleniyor");s.simge=K_ARTI;s.renk=nav::fixed()?YESIL:KART2;return;}
 auto&n=duzen::v.nokta[i];strcpy(s.ust,n.ad);s.simge=i?K_BAYRAK:K_EV;s.renk=uyg[U_EVEDON].b;s.isaret=2;
 if(nav::fixed()){char m[16];mesafeYaz(m,metre(nav::loc.lat,nav::loc.lon,n.en/1e5,n.boy/1e5));snprintf(s.alt,48,T("%s uzakta"),m);}else strcpy(s.alt,"GPS bekleniyor");
}
void yonOku(){                                          // once ayarli pusula, yoksa GPS hareket yonu
 cihaz=-1;kaynak="Y\366n i\347in y\374r\374 ya da pusulay\375 ayarla";
 diag::sampleSensors();
 if(direction::valid()&&diag::mag.state==diag::Live){float a=direction::raw(direction::cfg);if(isfinite(a)){cihaz=direction::wrap360(direction::cfg.sign*direction::norm(a-direction::cfg.north));kaynak="Pusula, d\374z tut";return;}}
 if(nav::fixed()&&nav::loc.hasMotion&&nav::fresh(nav::loc.motionAt)&&nav::loc.speed>25&&nav::loc.yon>=0){cihaz=nav::loc.yon;kaynak="GPS hareket y\366n\374";}
}
void boya(){
 if(!yolda){baslik("Eve D\366n",K_AYAR2);lis::boya();if(doluSayi()==0){yaziOrta(120,120,"Evden \347\375karken buray\375 kaydet,",F1,SOLUK);yaziOrta(120,136,"d\366n\374\376te ok sana yolu g\366stersin.",F1,SOLUK);}return;}
 auto&n=gecici?hedefN:duzen::v.nokta[sec];baslik(n.ad,gecici?-1:K_COP);char s[24];
 if(!nav::fixed()){halka(120,150,70,6,0,360,KART);yaziOrta(120,140,"GPS bekleniyor",F2,SOLUK);yaziOrta(120,250,"A\347\375k alana \347\375k",F1,SOLUK);return;}
 float m=metre(nav::loc.lat,nav::loc.lon,n.en/1e5,n.boy/1e5),y=yonu(nav::loc.lat,nav::loc.lon,n.en/1e5,n.boy/1e5);
 halka(120,142,86,5,0,360,KART);
 float a=(cihaz<0?y:y-cihaz)*0.0174533f;uint16_t c=cihaz<0?SOLUK:mint;float sx=sinf(a),cx=-cosf(a);
 ucgen(120+sx*70,142+cx*70,120-sx*40-cx*34,142-cx*40+sx*34,120-sx*18,142-cx*18,c);
 ucgen(120+sx*70,142+cx*70,120-sx*18,142-cx*18,120-sx*40+cx*34,142-cx*40-sx*34,kar(c,SIYAH,8));
 if(cihaz<0)yaziOrta(120,50,"Kuzey",F1,SOLUK);
 mesafeYaz(s,m);yaziOrta(120,238,araNokta?"Yolu izle":m<15?"Vard\375n":s,F3,BEYAZ);snprintf(s,24,T("%d derece"),int(y+.5f)%360);yaziOrta(120,266,s,F2,mint);yaziOrta(120,292,kaynak,F1,SOLUK);
}
void pusulaAl(){pusula::oku();}
void ac(){if(diag::motion.state<diag::Wait)diag::ensure();if(gecici){yolda=true;pusulaAl();yenile();return;}yolda=false;lis::kur(min(6,doluSayi()+1),satir);yenile();}
void bas(){
 if(yolda)return;int i=lis::sec;
 if(i<doluSayi()){sec=i;yolda=true;pusulaAl();yenile();return;}
 if(!nav::fixed()){bildir("\326nce GPS konumu gelmeli");return;}
 auto&n=duzen::v.nokta[i];snprintf(n.ad,14,i?dil::acik()?"Pin %d":"Nokta %d":"Ev",i+1);n.en=int32_t(nav::loc.lat*1e5);n.boy=int32_t(nav::loc.lon*1e5);duzen::kirli=true;ac();bildir("Konum kaydedildi");
}
void sil(){for(int i=sec;i<5;i++)duzen::v.nokta[i]=duzen::v.nokta[i+1];memset(&duzen::v.nokta[5],0,sizeof(duzen::Nokta));duzen::kirli=true;ac();}
void dokun(Point p){if(yolda){if(p.y<40&&p.x>190&&!gecici)sil();return;}if(p.y<40){if(p.x>190)go(PusulaAyar);return;}int i=lis::bul(p);if(i>=0){lis::sec=i;bas();}}
void joy(int,int dy){if(!yolda)lis::joy(dy);}
bool geri(){if(gecici){gecici=false;go(donusS);return true;}if(yolda){ac();return true;}return false;}
void hedefKoy(int32_t e,int32_t b){hedefN.en=e;hedefN.boy=b;}
void git(const char*ad,int32_t e,int32_t b,Page d){memset(hedefN.ad,0,14);strncpy(hedefN.ad,ad,13);hedefKoy(e,b);gecici=true;donusS=d;if(d!=Yuruyus)araNokta=false;go(EveDon);}
void kapat(){gecici=araNokta=false;}
void tik(){if(yolda){lastInput=millis();if(millis()-an>180){an=millis();yonOku();yenile(30,44,180,180);static uint32_t e=0;if(millis()-e>1000){e=millis();yenile(0,228,240,84);}}else diag::sampleSensors();}else if(millis()-an>2000){an=millis();lis::ciz();}}
}
namespace hizg {
float enCok=0,yol=0;double e0=0,b0=0;uint32_t sure=0,an=0;bool ilk=true;
void isle(){                                            // GPS geldikce yol topla
 static uint32_t son=0;if(!nav::fixed()||nav::loc.fixAt==son)return;son=nav::loc.fixAt;
 float v=nav::loc.hasMotion?nav::loc.speed/10.f:0;
 if(ilk){e0=nav::loc.lat;b0=nav::loc.lon;ilk=false;return;}
 if(v>enCok)enCok=v;float m=metre(e0,b0,nav::loc.lat,nav::loc.lon);
 if(v>2&&m>4){if(m<400)yol+=m;e0=nav::loc.lat;b0=nav::loc.lon;}if(v>2)sure++;
}
void boya(){
 baslik("H\375z",K_HOP);bool g=nav::fixed()&&nav::loc.hasMotion;int v=g?nav::loc.speed/10:0;char s[24];int ust=v>120?240:v>40?120:40;
 halka(120,158,96,14,225,495,KART);int d=v*270/ust;if(d>1)halka(120,158,96,14,225,225+min(270,d),v>100?KIRMIZI:mint);
 snprintf(s,8,"%d",v);yazi(120-genislik(s,FS)/2,128,s,FS,g?BEYAZ:SOLUK);yaziOrta(120,184,"km/sa",F2,SOLUK);
 snprintf(s,8,"%d",ust);yaziOrta(196,226,s,F1,SOLUK);yaziOrta(46,226,"0",F1,SOLUK);
 const char*b[]={"En \347ok","Ortalama","Yol"};
 for(int i=0;i<3;i++){int x=6+i*77;kutu(x,250,74,58,12,KART);yaziOrta(x+37,257,b[i],F1,SOLUK);
  if(i==0)snprintf(s,16,"%d",int(enCok+.5f));else if(i==1)snprintf(s,16,"%d",sure?int(min(yol/sure*3.6f,enCok)+.5f):0);else mesafeYaz(s,yol);yaziOrta(x+37,278,s,F2,BEYAZ,70);}
 if(!g)yaziOrta(120,212,"GPS bekleniyor",F1,TURUNCU);
}
void ac(){yenile();}
void sifirla(){enCok=yol=0;sure=0;ilk=true;yenile();}
void dokun(Point p){if(p.y<40&&p.x>190)sifirla();}
void bas(){sifirla();}
void tik(){lastInput=millis();if(millis()-an>=1000){an=millis();yenile(20,60,200,184);yenile(0,250,240,60);}}
}
