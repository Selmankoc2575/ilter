// Dil secimi ve paketin ESP32'den alinmasi, Nucleo ile ESP32 bilgi sayfasi
#define SURUM_AD "6.0"
namespace dilk {
#include "DilAd.h"
int odak=0,yuzde=-1;Page donus=AyarSayfa;
void basla(){uint8_t d=duzen::ek.yedek[1];dil::secili=d<dil::SAYI?d:0;dil::denetle();}      // acilista: kayitli paket saglamsa hemen kullan
bool parcaAl(uint8_t d,uint32_t y){
 auto&h=wiki::helper;for(int i=0;i<6;i++){if(h.ask(cw::DilAl,uint32_t(d-1)<<24|y)&&h.frame.offset==y&&h.frame.len>=4)return true;delay(4);}
 return false;
}
// d dilinin paketi flash'ta degilse ESP32'den alip yazar. Yarida kalirsa ilk 4 bayt yazilmadigi icin gecersiz sayilir.
bool kur(uint8_t d,void(*ciz)()=nullptr){
 if(!d||d>=dil::SAYI){dil::secili=0;dil::hazir=false;return true;}
 auto&h=wiki::helper;if(!h.baglan()||!parcaAl(d,0))return false;
 dil::Baslik b;memcpy(&b,h.frame.payload,sizeof b);if(b.im!=dil::IM||b.dil!=d||b.boy>dil::PAKET_BOY||b.boy<sizeof b)return false;
 dil::secili=d;if(!memcmp(dil::kok(),&b,sizeof b)&&dil::denetle())return true;
 dil::hazir=false;yuzde=0;if(ciz)ciz();
 if(!flas::bos(dil::PAKET,dil::PAKET_BOY)&&!flas::sil())return false;
 for(uint32_t y=0;y<b.boy;){
  if(!parcaAl(d,y))return false;uint32_t n=min(uint32_t(h.frame.len),b.boy-y),a=y?0:4;
  if(!flas::yaz(dil::PAKET+y+a,h.frame.payload+a,n-a))return false;
  y+=n;int e=yuzde;yuzde=y*100/b.boy;if(ciz&&yuzde/10!=e/10)ciz();
 }
 return flas::yaz(dil::PAKET,(const uint8_t*)&b,4)&&dil::denetle();
}
void adCiz(int i,int x,int y,uint16_t c){auto&a=dilAd[i];maske2(x,y+a.y,a.w,a.h,a.v,c);}
void boya(){
 baslik(dil::acik()?"Dil se\347imi":"Dil / Language",-1);
 for(int i=0;i<dil::SAYI;i++){int y=42+i*40;bool s=i==dil::secili;kutu(8,y,224,36,12,i==odak?KART2:KART);if(s)kutu(8,y+8,3,20,1,mint);adCiz(i,22,y+8,s?mint:BEYAZ);if(s)simge(202,y+8,K_TIK,mint);}
 yaziOrta(120,288,wiki::helper.var?"A\347\375l\375\376 sesi de de\360i\376ir":"ESP32 cevap vermiyor",F1,SOLUK);
}
void yukleniyor(){
 ui::ciz(20,130,200,64,[]{dolgu(0,0,240,320,ZEMIN);kutu(20,130,200,64,16,KART2);kutu(40,158,160,8,4,KART);int w=160*yuzde/100;if(w>8)kutu(40,158,w,8,4,mint);});
}
void ac(){odak=dil::secili;wiki::helper.baglan();yenile();}
void sec(int i){
 if(i<0||i>=dil::SAYI)return;odak=i;if(i==dil::secili&&(dil::hazir||!i)){go(donus);return;}
 mz::dur();uint8_t e=dil::secili;
 if(!kur(i,yukleniyor)){dil::secili=e;dil::denetle();yuzde=-1;if(e&&!dil::hazir)kur(e);yenile();bildir("Dil y\374klenemedi");return;}
 yuzde=-1;duzen::ek.yedek[1]=i;duzen::ekKirli=true;kayitlariYaz();yenile();
}
void dokun(Point p){if(p.y>=42&&p.y<282)sec((p.y-42)/40);}
void joy(int dx,int dy){int e=odak;odak=wrap(odak+dx+dy,dil::SAYI);yenile(8,42+e*40,224,36);yenile(8,42+odak*40,224,36);}
void bas(){sec(odak);}
bool geri(){go(AyarSayfa);return true;}
void tik(){                                             // paket silindiyse (ayar yuvalari doldu) ya da ESP32 gec geldiyse yeniden al
 static uint32_t an=0;if(!dil::secili||dil::hazir||mz::caliyor||vid::oynuyor||page==DilSec||(page!=Home&&page!=Lock)||millis()-an<(an?8000u:1500u))return;
 an=millis()|1;if(wiki::helper.var&&kur(dil::secili)){if(page==Home)ev::ciz(0,0,240,320);else kilitCiz(false);}
}
}
namespace sistem {
int sekme=0;uint32_t an=0;cw::EspBilgi e={};bool var=false;
extern "C" char _end,_estack,_sidata,_sdata,_edata;extern "C" char*sbrk(int);
uint32_t bosRam(){char u;return &u>sbrk(0)?&u-sbrk(0):0;}
uint32_t program(){return uint32_t(&_sidata)+uint32_t(&_edata-&_sdata)-0x08000000;}
void sureYaz(char*o,uint32_t sn){snprintf(o,24,"%02lu:%02lu:%02lu",(unsigned long)(sn/3600),(unsigned long)(sn/60%60),(unsigned long)(sn%60));}
const char*neden(int n){const char*const a[]={"Bilinmiyor","G\374\347 verildi","Voltaj d\374\376t\374","Program hatas\375","Yeniden ba\376lat\375ld\375"};return a[n>=0&&n<5?n:0];}
void kbYaz(char*o,uint32_t b){if(b>=10485760)snprintf(o,24,"%lu MB",(unsigned long)(b>>20));else snprintf(o,24,"%lu KB",(unsigned long)(b>>10));}
void satir(int i,const char*a,const char*d,uint16_t c=BEYAZ){int y=80+i*26;if(!gorunur(0,y,240,26))return;kutu(6,y,228,24,8,KART);int w=genislik(d,F2),k=206-w;bool ince=genislik(a,F2)>k;yazi(16,y+(ince?5:3),a,ince?F1:F2,SOLUK,k);yaziSag(226,y+3,d,F2,c);}
void boya(){
 baslik("Sistem",-1);dugme(8,42,110,30,"Nucleo",!sekme,mint);dugme(122,42,110,30,"ESP32",sekme,mint);char s[32];
 if(!sekme){
  satir(0,"\335\376lemci","STM32F411RE");snprintf(s,32,"%u MHz",unsigned(SystemCoreClock/1000000));satir(1,"CPU saati",s);
  satir(2,"RAM toplam","128 KB");kbYaz(s,bosRam());satir(3,"Bo\376 RAM",s);
  satir(4,"Flash toplam","512 KB");kbYaz(s,program());satir(5,"Program",s);
  sureYaz(s,uptime/1000);satir(6,"\307al\375\376ma s\374resi",s,mint);satir(7,"Son a\347\375l\375\376",neden(acilisNedeni));satir(8,"S\374r\374m","\335lter " SURUM_AD);
  return;
 }
 if(!var){yaziOrta(120,160,"ESP32 cevap vermiyor",F2,KIRMIZI);yaziOrta(120,184,"Kablo testine bak",F1,SOLUK);return;}
 snprintf(s,32,"ESP32-S3 %u MHz",e.mhz);satir(0,"\335\376lemci",s);
 snprintf(s,32,"%d \260C",e.isi);satir(1,"\307ip s\375cakl\375\360\375",s,e.isi>75?TURUNCU:BEYAZ);
 kbYaz(s,e.bosRam);satir(2,"Bo\376 RAM",s);if(e.psram){kbYaz(s,e.bosPsram);satir(3,"Bo\376 PSRAM",s);}else satir(3,"Bo\376 PSRAM","Yok",KIRMIZI);
 kbYaz(s,e.flash);satir(4,"Flash toplam",s);kbYaz(s,e.program);satir(5,"Program",s);
 sureYaz(s,e.calisma);satir(6,"\307al\375\376ma s\374resi",s,mint);satir(7,"Son a\347\375l\375\376",neden(e.neden),e.neden==2||e.neden==3?TURUNCU:BEYAZ);
 snprintf(s,32,"%.7s / %u",e.surum,unsigned(cw::surum));satir(8,"S\374r\374m",s);
}
void sor(){auto&h=wiki::helper;var=h.baglan()&&h.ask(cw::Bilgi)&&h.frame.len>=4+sizeof e;if(var)memcpy(&e,h.frame.payload+4,sizeof e);}
void ac(){sekme=0;an=millis();yenile();}
void degis(int s){if(s==sekme)return;sekme=s;if(s)sor();yenile();}
void dokun(Point p){if(p.y>=38&&p.y<78)degis(p.x>=120);}
void joy(int dx,int dy){if(dx||dy)degis(!sekme);}
void bas(){degis(!sekme);}
void surukle(int dx,int,Point){if(abs(dx)>30)degis(dx<0);}
void tik(){if(millis()-an<1000)return;an=millis();if(sekme){bool v=var;sor();if(v!=var){yenile();return;}yenile(0,106,240,50);}else yenile(0,158,240,26);yenile(0,236,240,26);}
}
