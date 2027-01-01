// Ceviri uygulamasi. Menu.h icinde, namespace panel altinda acilir.
namespace cevirici {
const char tuslar[]="ABC\307DEFG\320HI\335JKLMNO\326PQRS\336TU\334VWXYZ',?_<C~=";
static_assert(sizeof(tuslar)==41,"40 tus");
char giris[57]={};
struct{char s[200];}sonuc={};
bool en=true,eski=false,kelime=false;
int cik=0;                                                  // cikis dili: 0 tr en fr ru zh hi (dilk sirasi)
constexpr int EN=216,SAT=26,BOY=SAT*EN/4;                    // ESP32'nin cizdigi satir
const uint8_t*resim(){return workArea;}bool resimVar=false;
int odak=0,kay=0,satirSayisi=0;
void tusBoya(int i){
  int x=(i%8)*30,y=152+(i/8)*29;if(!ui::gorunur(x,y,30,29))return;
  char b[]={tuslar[i],0};bool o=i==odak;const char*l=i==35?"Bo\376":i==36?"Sil":i==39?"OK":b;uint16_t c=o?ui::SIYAH:i>=35?mint:ui::BEYAZ;
  ui::kutu(x+1,y+1,28,27,8,o?mint:i>=35?ui::KART2:ui::KART);
  if(i==37)ui::simge(x+5,y+4,ui::K_CARPI,c);else if(i==36&&ui::genislik(l,ui::F1)>27)ui::simge(x+5,y+4,ui::K_SOL,c);else if(i==35&&ui::genislik(l,ui::F1)>27)ui::kutu(x+7,y+17,16,3,1,c);else if(i==38)ui::simge(x+5,y+4,ui::K_HOP,c);
  else ui::yaziOrta(x+15,y+(i>=35?7:5),l,i>=35?ui::F1:ui::F2,c);
}
void tus(int i){ui::ciz((i%8)*30,152+(i/8)*29,30,29,[&]{ui::dolgu(0,0,240,320,ui::ZEMIN);tusBoya(i);});}
// Uzun metni iki satira boler, sigmayan kismi kaydirilir
int satirla(int y,const char*s,uint16_t c,int bas,int gor,bool ciz){
  int sat=0;char t[40];
  while(*s){int n=0,w=0,son=0;while(s[n]&&n<39){int g=ui::harfAdim(s+n,ui::F2);if(w+g>216)break;w+=g;t[n]=s[n];n++;if(s[n-1]==' ')son=n;}
    if(s[n]&&son)n=son;t[n]=0;if(ciz&&sat>=bas&&sat<bas+gor)ui::yaziHam(12,y+(sat-bas)*19,t,ui::F2,c);sat++;s+=n;}
  return sat;
}
void ust(){
  ui::ciz(0,38,240,54,[]{using namespace ui;dolgu(0,38,240,54,ZEMIN);kutu(4,38,104,20,9,KART2);kutu(132,38,104,20,9,KART2);simge(108,36,K_SAG,SOLUK);dilk::adCiz(en,30,39,BEYAZ);dilk::adCiz(cik,158,39,mint);
    int n=giris[0]?satirla(0,giris,0,0,0,false):0;if(!giris[0])yazi(12,64,"Yaz, sonra OK'e bas",F2,SOLUK);else satirla(57,giris,BEYAZ,max(0,n-2),2,true);});
}
void alt(){
  if(!resimVar)satirSayisi=satirla(0,T(sonuc.s),0,0,0,false);
  ui::ciz(0,92,240,60,[]{using namespace ui;dolgu(0,92,240,60,ZEMIN);kutu(4,93,232,57,10,KART);const int g=resimVar?2:3;
    if(resimVar){for(int i=0;i<2&&kay+i<satirSayisi;i++)maske2(12,96+i*SAT,EN,SAT,resim()+i*BOY,eski?SOLUK:mint);if(kelime&&satirSayisi<2)yaziSag(228,132,"Kelime kelime \347eviri",F1,SOLUK);}
    else satirla(94,T(sonuc.s),eski?SOLUK:mint,kay,3,true);if(satirSayisi>kay+g)simge(216,132,K_ASAGI,mint);});
}
// ESP32 sonucu satir satir resim olarak yollar
bool satirAl(){
  auto&h=wiki::helper;int n=0;
  for(int i=0;i<2;i++){
    if(i&&kay+i>=satirSayisi)break;
    if(!h.ask(cw::CevirDil,uint32_t(en)|cik<<8|uint32_t(kay+i)<<16,(const uint8_t*)giris,strlen(giris)+1,2000)||h.frame.len!=BOY)return false;
    memcpy(workArea+i*BOY,h.frame.payload,BOY);satirSayisi=h.frame.offset>>16;kelime=h.frame.offset&1;n++;
  }
  return n>0;
}
void ac(){static bool ilk=true;if(ilk){ilk=false;if(dil::secili){en=dil::secili==dil::En?false:true;cik=dil::secili;}else{en=true;cik=0;}}resimVar=false;sonuc.s[0]=0;kay=0;ust();alt();ui::ciz(0,152,240,168,[]{ui::dolgu(0,0,240,320,ui::ZEMIN);for(int i=0;i<40;i++)tusBoya(i);});}
void calistir();
void kaydir(){int g=resimVar?2:3;if(satirSayisi<=g)return;kay=kay+g<satirSayisi?kay+g:0;if(resimVar&&!satirAl()){resimVar=false;strcpy(sonuc.s,"ESP32 cevap vermiyor");kay=0;}alt();}
void eskit(){if(giris[0]&&(sonuc.s[0]||resimVar)){calistir();ust();return;}eski=true;ust();alt();}
void yon(){en=!en;if(cik==en)cik=!en;eskit();}               // giris dili
void hedef(){do cik=wrap(cik+1,dil::SAYI);while(cik==en);eskit();}
void calistir(){
  if(!giris[0])return;
  resimVar=false;kay=0;
  if(cik>1){resimVar=wiki::helper.baglan()&&satirAl();if(!resimVar)strcpy(sonuc.s,"ESP32 cevap vermiyor");}
  else if(!wiki::helper.baglan()||!wiki::helper.ask(cw::Cevir,en,(const uint8_t*)giris,strlen(giris)+1,2000))strcpy(sonuc.s,"ESP32 cevap vermiyor");else{memcpy(sonuc.s,wiki::helper.frame.payload,199);sonuc.s[199]=0;}kay=0;eski=false;alt();
}
void bas(){
  char c=tuslar[odak];int n=strlen(giris);
  if(c=='='){calistir();return;}
  if(c=='~'){hedef();return;}
  if(c=='C'&&odak==37){giris[0]=0;sonuc.s[0]=0;kay=0;resimVar=false;}
  else if(c=='<'){if(n)giris[n-1]=0;}
  else if(n<56&&!(c=='_'&&(!n||giris[n-1]==' '))){giris[n]=c=='_'?' ':c;giris[n+1]=0;}
  if((sonuc.s[0]||resimVar)&&!eski){eski=true;alt();}
  else if(!sonuc.s[0]&&!resimVar)alt();
  ust();
}
void gez(int dx,int dy){int e=odak;odak=wrap(odak+dx+8*dy,40);tus(e);tus(odak);}
void dokun(Point p){
  if(p.y>=152&&p.y<297){int e=odak;odak=(p.y-152)/29*8+p.x/30;if(odak>39)odak=39;tus(e);tus(odak);bas();}
  else if(p.y>=38&&p.y<58){if(p.x<120)yon();else hedef();}
  else if(p.y>=92&&p.y<152)kaydir();
}
}
