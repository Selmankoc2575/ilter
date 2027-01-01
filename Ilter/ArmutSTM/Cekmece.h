// Uygulama cekmecesi ve widget secimi
namespace cekmece {
int hedef=-1,hedefSayfa=0,sayfa=0,sec=0;constexpr int BOYUT=20;
int adet(){return U_SON-2;}
int sayfaS(){return (adet()+BOYUT-1)/BOYUT;}
void boya(){
 duvarCiz();dolgu(0,0,240,320,SIYAH,17);yazi(14,8,hedef>=0?"Eklenecek uygulama":"T\374m uygulamalar",F2,BEYAZ);
 if(hedef<0)yaziSag(228,10,"bas\375l\375 tut: ekle",F1,SOLUK);
 for(int i=0;i<BOYUT;i++){int k=sayfa*BOYUT+i;if(k>=adet())break;int x=i%4*60+9,y=32+i/4*56;if(ev::odak&&k==sec)kutu(x-4,y-3,50,60,12,BEYAZ,10);ev::simgeCiz(x,y,k+2,true);}
 for(int i=0;i<sayfaS();i++)kutu(120-sayfaS()*6+i*12,312,6,6,3,BEYAZ,i==sayfa?32:12);
}
void ac(){yenile();}
bool geri(){hedef=-1;go(Home);return true;}
void kapat(){hedef=-1;}
void koy(int k){uint8_t*y=ev::yer(hedef,hedefSayfa);*y=k+2;duzen::kirli=true;hedef=-1;go(Home);}
void calis(int k){if(k<0||k>=adet())return;if(hedef>=0)koy(k);else ev::ac(k+2);}
int bul(Point p){int i=(p.y-30)/56*4+constrain(int(p.x)/60,0,3);if(p.y<30||i>=BOYUT)return -1;i+=sayfa*BOYUT;return i<adet()?i:-1;}
void gec(int d);
void dokun(Point p){int k=bul(p);if(k>=0)calis(k);else if(p.y>300)gec(1);}
void uzun(Point p){int k=bul(p);if(k<0)return;if(ev::ekle(k+2)){bildir("Ana ekrana eklendi");}else bildir("Ana ekranda yer yok");}
void gec(int d){sayfa=wrap(sayfa+d,sayfaS());sec=sayfa*BOYUT;yenile();}
void joy(int dx,int dy){
 if(!ev::odak){ev::odak=true;sec=sayfa*BOYUT;yenile();return;}
 int e=sayfa,n=sec+dx+dy*4;if(n<0||n>=adet())return;sec=n;sayfa=sec/BOYUT;if(e!=sayfa)yenile();else{int a=sec%BOYUT,b=(sec-dx-dy*4)%BOYUT;for(int i:{a,b})yenile(i%4*60,28+i/4*56,60,62);}
}
void bas(){calis(sec);}
void surukle(int dx,int dy,Point){if(abs(dx)>abs(dy)){if(abs(dx)>30)gec(dx<0?1:-1);}else if(dy>50)go(Home);}
}
namespace parcaSec {
void satir(int i,lis::Satir&s){strcpy(s.ust,ev::parcaAd[i]);s.simge=K_PARCA;s.renk=MAVI;s.isaret=duzen::v.parca[ev::sayfa]==i?1:0;if(!i)strcpy(s.alt,"8 simge yeri a\347\375l\375r");}
void boya(){baslik("Widget se\347",-1);lis::boya();}
void ac(){lis::kur(ev::PARCA_SAYI,satir);lis::sec=duzen::v.parca[ev::sayfa];yenile();}
void bas(){
 auto&v=duzen::v;int s=ev::sayfa,yeni=lis::sec;bool eski=v.parca[s];v.parca[s]=yeni;
 if(yeni&&!eski)for(int i=0;i<8;i++)if(v.yuva[s][i]){uint8_t k=v.yuva[s][i];v.yuva[s][i]=0;ev::ekle(k);}
 duzen::kirli=true;go(Home);
}
void dokun(Point p){int i=lis::bul(p);if(i>=0){lis::sec=i;bas();}}
void joy(int,int dy){lis::joy(dy);}
}
