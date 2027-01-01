// Ana ekran widget'lari (ev icinde acilir). x,y,w,h: kutunun yeri
const char* const parcaAd[]={"Yok","Saat","M\374zik","Yap\375lacaklar","Bug\374n"};
constexpr int PARCA_SAYI=5;
void parcaCiz(int t,int x,int y,int w,int h){
 if(!gorunur(x,y,w,h))return;
 char s[48];
 kutu(x,y,w,h,18,SIYAH,t==1?6:12);
 if(t==1){
  clockText(s);int g=genislik(s,FS);yazi(x+w/2-g/2,y+10,s,FS,BEYAZ);
  gunYaz(s,48);
  yaziOrta(x+w/2,y+66,s,F2,BEYAZ,w-16);
  sonrakiAlarm(s);if(s[0]){int g=genislik(s,F1);simge(x+w/2-g/2-22,y+83,K_ZIL,mint);yaziOrta(x+w/2+2,y+86,s,F1,mint);}
  else if(gunsay::yakin(s)>=0)yaziOrta(x+w/2,y+86,s,F1,mint,w-16);
 }else if(t==2){
  kutu(x+12,y+14,44,44,12,uyg[U_MUZIK].a,32,uyg[U_MUZIK].b,true);simgeBuyuk(x+21,y+23,B_MUZIK,BEYAZ);
  mz::adYaz(s,48);yazi(x+68,y+16,s,F2,BEYAZ,w-80);mz::sureYaz(s);yazi(x+68,y+38,s,F1,SOLUK);
  const int k[]={K_GERI,mz::caliyor?K_DUR:K_OYNAT,K_ILERI};
  for(int i=0;i<3;i++){int cx=x+w/2+(i-1)*64;if(i==1)daire(cx,y+82,17,BEYAZ);simge(cx-10,y+72,k[i],i==1?SIYAH:BEYAZ);}
 }else if(t==3){
  yazi(x+14,y+8,"Yap\375lacaklar",F2,mint);int n=0,kalan=0;
  for(int i=0;i<10;i++)if(duzen::v.yap[i][0]&&!duzen::v.yapTamam[i]){kalan++;if(n<3){int yy=y+32+n*24;kutu(x+15,yy+2,13,13,4,BEYAZ,12);yazi(x+36,yy,duzen::v.yap[i],F2,BEYAZ,w-50);n++;}}
  if(!n)yaziOrta(x+w/2,y+52,"Hepsi tamam",F2,SOLUK);
  snprintf(s,16,"%d",kalan);yaziSag(x+w-16,y+8,s,F2,BEYAZ);
 }else if(t==4){
  snprintf(s,48,"%d %s",nowDate.d,T(months[nowDate.m-1]));yazi(x+14,y+8,s,F3,BEYAZ);
  yazi(x+14,y+36,days[weekday(nowDate.y,nowDate.m,nowDate.d)],F1,SOLUK);
  int g=gunsay::yakin(s);if(g>=0)yazi(x+14,y+60,s,F2,BEYAZ,128);
  sonrakiAlarm(s);if(s[0]){simge(x+10,y+80,K_ZIL,mint);yazi(x+34,y+84,s,F1,mint,90);}
  int hdf=max(500,int(duzen::v.adimHedef)),c=x+w-46;
  halka(c,y+52,34,6,0,360,BEYAZ,8);int d=min(360,int(adim::bugun*360/hdf));if(d>3)halka(c,y+52,34,6,0,d,TURUNCU);
  snprintf(s,16,"%lu",(unsigned long)adim::bugun);yaziOrta(c,y+40,s,F2,BEYAZ);yaziOrta(c,y+58,"ad\375m",F1,SOLUK);
 }
}
void parcaDokun(int t,int x,int y){
 if(t==1)go(Saat);else if(t==3)go(Yapilacak);else if(t==4)go(x>140?Adim:Calendar);
 else if(t==2){if(y>62&&mz::secili()){int i=(x-114+32)/64;if(x<82)mz::atla(-1);else if(i>1||x>146)mz::atla(1);else mz::degistir();ciz(0,UST,240,2*HY-6);}else go(Muzik);}
}
