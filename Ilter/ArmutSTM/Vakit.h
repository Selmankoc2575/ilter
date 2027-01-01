// Alarm, geri sayim, gun sayaci
namespace saat {
uint32_t sayacBitis=0;int sayacSn=300;bool sayacAcik=false;     // geri sayim
int calan=-1;uint32_t calanAn=0;int erteleDk=-1;Page donus=Lock;bool uyuyordu=false;int sonDk=-1;
int sekme=0,duzenle=-1,odak=0;
const char*const gunK[]={"Pt","Sa","\307a","Pe","Cu","Ct","Pz"};
bool kurulu(){for(auto&a:duzen::v.alarm)if(a.acik)return true;return erteleDk>=0;}
int dakikaSonra(const duzen::Alarm&a){                  // kac dakika sonra calar
 int t=nowDate.h*60+nowDate.min,g=weekday(nowDate.y,nowDate.m,nowDate.d);
 for(int i=0;i<8;i++){int f=i*1440+a.s*60+a.d-t;if(f>0&&(!a.gun||(a.gun>>((g+i)%7)&1)))return f;}
 return 99999;
}
void ozet(char*o){
 int e=99999;const duzen::Alarm*s=nullptr;for(auto&a:duzen::v.alarm)if(a.acik){int k=dakikaSonra(a);if(k<e){e=k;s=&a;}}
 if(s&&e<1440*2)snprintf(o,24,"%02d:%02d",s->s,s->d);else o[0]=0;
}
void gunYaz(char*o,uint8_t g){
 if(!g)strcpy(o,"Bir kez");else if(g==127)strcpy(o,"Her g\374n");else if(g==31)strcpy(o,"Hafta i\347i");else if(g==96)strcpy(o,"Hafta sonu");
 else{o[0]=0;for(int i=0;i<7;i++)if(g>>i&1){strcat(o,T(gunK[i]));strcat(o," ");}}
}
uint32_t sayacKalan(){int32_t k=int32_t(sayacBitis-millis());return sayacAcik?(k>0?(k+999)/1000:0):sayacSn;}
void boyaCal();
void baslaCal(int kim){
 calan=kim;calanAn=millis();uyuyordu=asleep;donus=(page==Lock||page==Pin||asleep)?Lock:Home;
 if(vid::oynuyor)vid::durdur();mz::dur();
 static const cw::Nota n[]={{880,160,90,2},{0,60,0,0},{1175,160,90,2},{0,60,0,0},{1568,240,90,2},{0,700,0,0}};
 ses::ton(n,6,true);asleep=false;light();go(Calar);
}
void bitirCal(bool ertele){
 ses::tonSus();if(ertele){int t=nowDate.h*60+nowDate.min+5;erteleDk=t%1440;}
 calan=-1;go(donus);
}
void tik(){                                             // her dongude, uykuda da
 if(sayacAcik&&int32_t(millis()-sayacBitis)>=0){sayacAcik=false;baslaCal(10);return;}
 int t=nowDate.h*60+nowDate.min;if(t==sonDk)return;bool ilk=sonDk<0;sonDk=t;if(ilk||calan>=0)return;
 int g=weekday(nowDate.y,nowDate.m,nowDate.d);
 if(erteleDk==t){erteleDk=-1;baslaCal(11);return;}
 for(int i=0;i<4;i++){auto&a=duzen::v.alarm[i];if(a.acik&&a.s*60+a.d==t&&(!a.gun||(a.gun>>g&1))){if(!a.gun){a.acik=0;duzen::kirli=true;}baslaCal(i);return;}}
}
void boyaCal(){
 duvarHazir(duvarlar[1]);char s[12];
 yaziOrta(120,36,calan==10?"S\374re doldu":"Alarm",F3,BEYAZ);clockText(s);yazi(120-genislik(s,FS)/2,80,s,FS,BEYAZ);
 simge(110,150,K_ZIL,BEYAZ);
 if(calan!=10){kutu(20,196,200,46,23,BEYAZ,8);yaziOrta(120,210,"5 dakika ertele",F2,BEYAZ);}
 kutu(20,254,200,50,25,BEYAZ);yaziOrta(120,269,"Kapat",F2,SIYAH);
}
void acCal(){yenile();}
void dokunCal(Point p){if(p.y>=190&&p.y<248&&calan!=10)bitirCal(true);else if(p.y>=248)bitirCal(false);}
void basCal(){bitirCal(false);}
void tikCal(){
 lastInput=millis();static uint32_t e=0;if(millis()-e>700){e=millis();static bool a=false;a=!a;analogWrite(LCD_BL,a?250:90);}
 if(millis()-calanAn>120000)bitirCal(calan<10||calan==11);
}
void kapatCal(){light();}
bool geriCal(){bitirCal(false);return true;}
// ---- Saat uygulamasi
void boya(){
 char s[32];baslik(duzenle>=0?"Alarm\375 d\374zenle":"Saat",duzenle>=0?int(K_TIK):-1);
 if(duzenle>=0){
  auto&a=duzen::v.alarm[duzenle];
  for(int i=0;i<2;i++){int cx=i?172:68;simge(cx-10,50,K_YUKARI,odak==i?mint:SOLUK);snprintf(s,8,"%02d",i?a.d:a.s);yazi(cx-genislik(s,FS)/2,74,s,FS,BEYAZ);simge(cx-10,130,K_ASAGI,odak==i?mint:SOLUK);}
  yaziOrta(120,86,":",F3,SOLUK);
  for(int i=0;i<7;i++){bool v=a.gun>>i&1;daire(21+i*33,180,15,v?mint:KART);if(odak==i+2)halka(21+i*33,180,16,2,0,360,BEYAZ);yaziOrta(21+i*33,173,gunK[i],F1,v?SIYAH:BEYAZ);}
  gunYaz(s,a.gun);yaziOrta(120,206,s,F1,SOLUK);
  dugme(14,240,212,40,"Kaydet",true,mint);yaziOrta(120,292,"G\374n se\347mezsen bir kez \347alar",F1,SOLUK);return;
 }
 const char*sk[]={"Alarm","Saya\347","Krono"};
 for(int i=0;i<3;i++)dugme(6+i*77,42,74,30,sk[i],i==sekme,mint);
 if(sekme==0)for(int i=0;i<4;i++){
  auto&a=duzen::v.alarm[i];int y=80+i*58;kutu(6,y,228,52,14,odak==i?KART2:KART);
  snprintf(s,8,"%02d:%02d",a.s,a.d);yazi(16,y+5,s,FM,a.acik?BEYAZ:SOLUK);gunYaz(s,a.gun);yazi(16,y+34,s,F1,SOLUK,150);anahtar(186,y+15,a.acik,mint);
 }else{
  uint32_t k=sayacKalan();halka(120,160,70,9,0,360,KART);int d=sayacSn?int(k*360/sayacSn):0;if(d>2)halka(120,160,70,9,0,min(d,360),mint);
  sureFmt(s,k);yazi(120-genislik(s,FM)/2,147,s,FM,BEYAZ);
  const char*b[]={"-1 dk","+1 dk","+5 dk"};if(!sayacAcik)for(int i=0;i<3;i++)dugme(8+i*76,242,72,30,b[i],odak==i+1,KART2);
  dugme(14,278,212,36,sayacAcik?"Durdur":"Ba\376lat",true,sayacAcik?KIRMIZI:mint);
 }
}
void ac(){sekme=sayacAcik?1:0;duzenle=-1;odak=0;yenile();}
void sayacAyar(int d){sayacSn=constrain(sayacSn+d,60,35999);yenile(0,80,240,160);}
void sayacBas(){if(sayacAcik){sayacSn=max(uint32_t(1),sayacKalan());sayacAcik=false;}else{sayacBitis=millis()+sayacSn*1000u;sayacAcik=true;}yenile();}
void degis(int i,int d){auto&a=duzen::v.alarm[duzenle];if(i==0)a.s=wrap(a.s+d,24);else if(i==1)a.d=wrap(a.d+d,60);else a.gun^=1<<(i-2);duzen::kirli=true;yenile(0,44,240,180);}
void bitir(){duzen::v.alarm[duzenle].acik=1;duzen::kirli=true;duzenle=-1;odak=0;yenile();}
void dokun(Point p){
 if(duzenle>=0){
  if(p.y<40){if(p.x>190)bitir();}else if(p.y<100)degis(p.x>=120,1);else if(p.y<158)degis(p.x>=120,-1);else if(p.y<200)degis(2+constrain((int(p.x)-5)/33,0,6),1);else if(p.y>236&&p.y<284)bitir();return;}
 if(p.y>=40&&p.y<76){int i=constrain(int(p.x)/80,0,2);if(i==2){go(Watch);return;}sekme=i;odak=0;yenile();return;}
 if(sekme==0){int i=(p.y-80)/58;if(p.y<80||i>3)return;if(p.x>176){duzen::v.alarm[i].acik^=1;duzen::kirli=true;yenile(0,80+i*58,240,54);}else{duzenle=i;odak=0;yenile();}}
 else if(p.y>=276)sayacBas();else if(p.y>=238&&!sayacAcik)sayacAyar(p.x<80?-60:p.x<160?60:300);
}
void joy(int dx,int dy){
 if(duzenle>=0){if(dx){odak=wrap(odak+dx,9);yenile(0,44,240,180);}if(dy&&odak<2)degis(odak,-dy);return;}
 if(dx){sekme=wrap(sekme+dx,2);odak=0;yenile();return;}
 if(sekme==0){odak=wrap(odak+dy,4);yenile(0,80,240,232);}else if(!sayacAcik)sayacAyar(-dy*60);
}
void bas(){if(duzenle>=0){if(odak>=2)degis(odak,1);else bitir();}else if(sekme==0){duzenle=odak;odak=0;yenile();}else sayacBas();}
bool geri(){if(duzenle>=0){duzenle=-1;odak=0;yenile();return true;}return false;}
void sayfaTik(){static uint32_t e=0;if(sekme==1&&sayacAcik&&duzenle<0&&millis()-e>=1000){e=millis();yenile(44,84,152,152);}}
}
bool alarmKurulu(){return saat::kurulu();}
void sonrakiAlarm(char*o){saat::ozet(o);}
namespace gunsay {
long gunNo(int y,int m,int d){int a=(14-m)/12,yy=y+4800-a,mm=m+12*a-3;return d+(153*mm+2)/5+365L*yy+yy/4-yy/100+yy/400-32045;}
long fark(const duzen::Gun&g){return gunNo(g.y,g.a,g.g)-gunNo(nowDate.y,nowDate.m,nowDate.d);}
int yakin(char*o){int e=-1;long k=99999;for(int i=0;i<4;i++){auto&g=duzen::v.gun[i];if(g.ad[0]&&fark(g)>=0&&fark(g)<k){k=fark(g);e=i;}}
 if(e>=0){if(k)snprintf(o,48,T("%s: %ld g\374n"),duzen::v.gun[e].ad,k);else snprintf(o,48,T("Bug\374n: %s"),duzen::v.gun[e].ad);}return e;}
int sec=0,odak=0;bool duz=false;
void boya(){
 baslik(duz?"\326zel g\374n":"G\374n Say",duz?int(K_TIK):-1);char s[48];
 if(duz){auto&g=duzen::v.gun[sec];
  kutu(8,48,224,44,12,odak==0?KART2:KART);yazi(18,60,g.ad[0]?g.ad:"Ad yaz",F2,g.ad[0]?BEYAZ:SOLUK,200);
  const char*b[]={"G\374n","Ay","Y\375l"};for(int i=0;i<3;i++){int cx=44+i*76;simge(cx-10,106,K_YUKARI,odak==i+1?mint:SOLUK);snprintf(s,8,"%02d",i==0?g.g:i==1?g.a:g.y%100);yazi(cx-genislik(s,FM)/2,134,s,FM,BEYAZ);simge(cx-10,168,K_ASAGI,odak==i+1?mint:SOLUK);yaziOrta(cx,192,b[i],F1,SOLUK);}
  snprintf(s,48,"%d %s %d, %s",g.g,T(months[g.a-1]),g.y,T(days[weekday(g.y,g.a,g.g)]));yaziOrta(120,218,s,F1,BEYAZ);
  dugme(14,246,102,40,"Sil",false,mint);dugme(124,246,102,40,"Tamam",true,mint);return;}
 for(int i=0;i<4;i++){auto&g=duzen::v.gun[i];int y=46+i*66;kutu(8,y,224,60,14,i==sec?KART2:KART);
  if(!g.ad[0]){simge(20,y+20,K_ARTI,SOLUK);yazi(48,y+20,"\326zel g\374n ekle",F2,SOLUK);continue;}
  long f=fark(g);yazi(18,y+8,g.ad,F2,BEYAZ,130);snprintf(s,48,"%d %s %d",g.g,T(months[g.a-1]),g.y);yazi(18,y+32,s,F1,SOLUK);
  snprintf(s,16,"%ld",labs(f));yaziSag(220,y+6,s,F3,mint);yaziSag(220,y+34,f==0?"bug\374n":f>0?"g\374n kald\375":"g\374n oldu",F1,SOLUK);}
}
void ac(){duz=false;yenile();}
void duzenle(int i){sec=i;auto&g=duzen::v.gun[i];if(!g.y){g.y=nowDate.y;g.a=nowDate.m;g.g=nowDate.d;}duz=true;odak=0;yenile();}
void degis(int i,int d){auto&g=duzen::v.gun[sec];if(i==1)g.g=1+wrap(g.g-1+d,monthDays(g.y,g.a));else if(i==2)g.a=1+wrap(g.a-1+d,12);else if(i==3)g.y=constrain(g.y+d,1950,2099);g.g=min(int(g.g),monthDays(g.y,g.a));duzen::kirli=true;yenile(0,100,240,140);}
void adYaz(){klavye::ac(duzen::v.gun[sec].ad,17,"\326zel g\374n ad\375",OzelGun);}
void donus(){duz=true;}
void tamam(){duz=false;duzen::kirli=true;yenile();}
void sil(){memset(&duzen::v.gun[sec],0,sizeof(duzen::Gun));tamam();}
void dokun(Point p){
 if(duz){if(p.y<40){if(p.x>190)tamam();}else if(p.y<96)adYaz();else if(p.y<206)degis(1+constrain(int(p.x)/80,0,2),p.y<148?1:-1);else if(p.y>242&&p.y<290){if(p.x<120)sil();else tamam();}return;}
 if(p.y>=46&&p.y<310)duzenle(min(3,int(p.y-46)/66));}
void joy(int dx,int dy){if(duz){if(dx){odak=wrap(odak+dx,4);yenile();}if(dy&&odak)degis(odak,-dy);}else{sec=wrap(sec+dx+dy,4);yenile();}}
void bas(){if(duz){if(odak==0)adYaz();else tamam();}else duzenle(sec);}
bool geri(){if(duz){duz=false;yenile();return true;}return false;}
}
