// Sayfa tablosu, kilit ekrani ve arka plan isleri
const Sayfa sayfalar[]={
 {"\307ekmece",cekmece::ac,cekmece::boya,cekmece::dokun,cekmece::joy,cekmece::bas,nullptr,cekmece::geri,cekmece::kapat,cekmece::surukle},
 {"Videolar",vid::lAc,vid::lBoya,vid::lDokun,vid::lJoy,vid::lBas,nullptr,nullptr,nullptr,vid::lSur},
 {"Oynat",vid::ac,vid::boya,vid::dokun,vid::joy,vid::bas,vid::tik,vid::geri,vid::kapat,nullptr},
 {"M\374zik",mz::ac,mz::boya,mz::dokun,mz::joy,mz::bas,mz::sayfaTik,nullptr,nullptr,mz::surukle},
 {"Galeri",gal::lAc,gal::lBoya,gal::lDokun,gal::lJoy,gal::lBas,nullptr,nullptr,nullptr,gal::lSur},
 {"Resim",gal::ac,gal::boya,gal::dokun,gal::joy,gal::bas,gal::tik,gal::geri,nullptr,gal::surukle},
 {"Kitapl\375k",kitap::lAc,kitap::lBoya,kitap::lDokun,kitap::lJoy,kitap::lBas,nullptr,nullptr,nullptr,kitap::lSur},
 {"Oku",kitap::ac,kitap::boya,kitap::dokun,kitap::joy,kitap::bas,nullptr,kitap::geri,kitap::kapat,kitap::surukle},
 {"Saat",saat::ac,saat::boya,saat::dokun,saat::joy,saat::bas,saat::sayfaTik,saat::geri,nullptr,nullptr},
 {"Alarm",saat::acCal,saat::boyaCal,saat::dokunCal,nullptr,saat::basCal,saat::tikCal,saat::geriCal,saat::kapatCal,nullptr},
 {"Eve D\366n",evdon::ac,evdon::boya,evdon::dokun,evdon::joy,evdon::bas,evdon::tik,evdon::geri,evdon::kapat,nullptr},
 {"H\375z",hizg::ac,hizg::boya,hizg::dokun,nullptr,hizg::bas,hizg::tik,nullptr,nullptr,nullptr},
 {"Ad\375m",adim::ac,adim::boya,adim::dokun,adim::joy,adim::bas,adim::sayfaTik,nullptr,nullptr,nullptr},
 {"Fener",fener::ac,fener::boya,fener::dokun,fener::joy,fener::bas,fener::tik,nullptr,fener::kapat,nullptr},
 {"SOS",acil::ac,acil::boya,acil::dokun,acil::joy,acil::bas,acil::tik,nullptr,acil::kapat,nullptr},
 {"QR",qr::ac,qr::boya,qr::dokun,qr::joy,qr::bas,nullptr,nullptr,nullptr,nullptr},
 {"Ton",tonu::ac,tonu::boya,tonu::dokun,tonu::joy,tonu::bas,tonu::tik,nullptr,tonu::kapat,nullptr},
 {"Yap\375lacaklar",yapil::ac,yapil::boya,yapil::dokun,yapil::joy,yapil::bas,nullptr,nullptr,nullptr,yapil::surukle},
 {"G\374n Say",gunsay::ac,gunsay::boya,gunsay::dokun,gunsay::joy,gunsay::bas,nullptr,gunsay::geri,nullptr,nullptr},
 {"Duvar",duvarS::ac,duvarS::boya,duvarS::dokun,duvarS::joy,duvarS::bas,nullptr,nullptr,nullptr,duvarS::surukle},
 {"Widget",parcaSec::ac,parcaSec::boya,parcaSec::dokun,parcaSec::joy,parcaSec::bas,nullptr,nullptr,nullptr,nullptr},
 {"Mesaj",mesaj::ac,mesaj::boya,mesaj::dokun,mesaj::joy,mesaj::bas,mesaj::tik,mesaj::geri,mesaj::kapat,mesaj::surukle},
 {"Telsiz",telsizS::ac,telsizS::boya,telsizS::dokun,nullptr,nullptr,telsizS::tik,nullptr,telsizS::kapat,nullptr},
 {"Telefon",telefon::ac,telefon::boya,telefon::dokun,telefon::joy,telefon::bas,telefon::tik,nullptr,telefon::kapat,nullptr},
 {"\335lk Yard\375m",yardim::ac,yardim::boya,yardim::dokun,yardim::joy,yardim::bas,yardim::tik,yardim::geri,yardim::kapat,yardim::surukle},
 {"Kartlar",kart::ac,kart::boya,kart::dokun,kart::joy,kart::bas,kart::tik,kart::geri,kart::kapat,kart::surukle},
 {"Kaydedici",kaydedici::ac,kaydedici::boya,kaydedici::dokun,kaydedici::joy,kaydedici::bas,kaydedici::tik,nullptr,kaydedici::kapat,kaydedici::surukle},
 {"Y\374r\374y\374\376",yuru::ac,yuru::boya,yuru::dokun,yuru::joy,yuru::bas,yuru::tik,nullptr,nullptr,nullptr},
 {"Klavye",klavye::acS,klavye::boya,klavye::dokun,klavye::joy,klavye::bas,nullptr,klavye::geri,nullptr,nullptr},
 {"Ayarlar",ayar::ac,ayar::boya,ayar::dokun,ayar::joy,ayar::bas,ayar::tik,nullptr,ayar::kapat,ayar::surukle},
 {"Panel",hizli::ac,hizli::boya,hizli::dokun,hizli::joy,hizli::bas,hizli::tik,nullptr,hizli::kapat,hizli::surukle},
 {"Kablo testi",kablo::ac,kablo::boya,kablo::dokun,nullptr,kablo::bas,kablo::tik,kablo::geri,kablo::kapat,nullptr},
 {"Pusula ayar\375",pusula::ac,pusula::boya,pusula::dokun,nullptr,pusula::bas,pusula::tik,pusula::geri,nullptr,nullptr},
 {"Dil",dilk::ac,dilk::boya,dilk::dokun,dilk::joy,dilk::bas,nullptr,dilk::geri,nullptr,nullptr},
 {"Sistem",sistem::ac,sistem::boya,sistem::dokun,sistem::joy,sistem::bas,sistem::tik,nullptr,nullptr,sistem::surukle},
};
static_assert(sizeof(sayfalar)/sizeof(sayfalar[0])==SystemInfo-Cekmece+1,"sayfa tablosu");
// ---- Kilit ekrani
void kilitBoya(){
 duvarCiz();durumBoya();char s[48];
 clockText(s);yazi(120-genislik(s,FS)/2,58,s,FS,BEYAZ);
 gunYaz(s,48);yaziOrta(120,116,s,F2,BEYAZ);
 int y=178;char a[24];saat::ozet(a);
 auto satir=[&](int sm,const char*t,uint16_t c){kutu(24,y,192,32,16,SIYAH,12);simge(34,y+6,sm,c);yazi(62,y+7,t,F2,BEYAZ,146);y+=38;};
 if(mesaj::sosAn){char m[40];snprintf(m,40,T("%s yard\375m istiyor"),mesaj::sosAd);satir(K_ZIL,m,KIRMIZI);}else if(mesaj::okunmamis){char m[32];snprintf(m,32,T("%d yeni mesaj"),mesaj::okunmamis);satir(K_BALON,m,mint);}
 if(mz::caliyor){char m[48];mz::adYaz(m,48);satir(K_NOTA,m,mint);}
 if(a[0])satir(K_ZIL,a,TURUNCU);
 if(yuru::acikK){char m[40],a[16];mesafeYaz(a,yuru::yol);snprintf(m,40,T("Y\374r\374y\374\376 %s"),a);satir(K_BAYRAK,m,mint);}
 if(y<290&&adim::bugun>0){snprintf(s,48,T("%lu ad\375m"),(unsigned long)adim::bugun);satir(K_BAYRAK,s,TURUNCU);}
 simge(110,286,duzen::v.pinsiz?K_YUKARI:K_KILIT,BEYAZ);yaziOrta(120,305,"A\347mak i\347in kayd\375r ya da dokun",F1,BEYAZ);
}
void kilitCiz(bool yalniz){if(yalniz)ui::ciz(0,0,240,300,kilitBoya);else ui::ciz(0,0,240,320,kilitBoya);}
void kilitAc(){
 if(duzen::v.pinsiz){phase=Unlock;ev::sayfa=0;go(Home);}else go(Pin);
}
// Uygulama acilis hareketi: simgeden buyuyen kutu
void acilis(){
 uint16_t c=ZEMIN;for(int i=1;i<U_SON;i++)if(uyg[i].sayfa==page||false){c=uyg[i].b;}
 int x,y;ev::konum(ev::sec,x,y);
 for(int k=1;k<=2;k++){int w=42+(240-42)*k/4,h=42+(320-42)*k/4,cx=x+21+(120-x-21)*k/4,cy=y+21+(160-y-21)*k/4;fillRect(max(0,cx-w/2),max(0,cy-h/2),min(w,240-max(0,cx-w/2)),min(h,320-max(0,cy-h/2)),c);}
}
// ---- Ana ekrana sabitlenen SD dosyalari
bool medyaAc(depo::Tur t,int i){
 switch(t){case depo::Film:vid::no=i;go(Oynat);return true;case depo::Foto:gal::no=i;go(Resim);return true;case depo::Kitap:kitap::no=i;go(Oku);return true;default:return false;}
}
void kisayolAc(int k){
 auto&q=duzen::v.kisayol[k];auto t=depo::Tur(q.tur);
 if(t==depo::Sarki){if(!mz::tara()){bildir("SD kart okunamad\375");return;}for(int i=0;i<mz::sayi;i++)if(!strcmp(mz::liste[i].ad,q.ad)){mz::cal(i);go(Muzik);return;}bildir("Dosya bulunamad\375");return;}
 if(t==depo::Paket){go(Packages);return;}
 if(!depo::tara(t)){bildir("SD kart okunamad\375");return;}
 int i=depo::adBul(q.ad);if(i<0){bildir("Dosya bulunamad\375");return;}
 medyaAc(t,i);
}
void kisayolEkle(const depo::Kayit&d){
 auto&v=duzen::v;int bos=-1;
 for(int i=0;i<12;i++){                                 // kullanilmayan kaydi yeniden kullan
  bool var=false;for(auto&s:v.yuva)for(uint8_t k:s)if(k==64+i)var=true;for(uint8_t k:v.dock)if(k==64+i)var=true;
  if(!var&&bos<0)bos=i;
 }
 if(bos<0){bildir("K\375sayol yeri dolu");return;}
 strcpy(v.kisayol[bos].ad,d.ad);v.kisayol[bos].tur=d.tur;duzen::kirli=true;
 bildir(ev::ekle(64+bos)?"Ana ekrana eklendi":"Ana ekranda yer yok");
}
// Dosyalar uygulamasindan ortam dosyasi acma
bool dosyadanAc(const depo::Oge&o){
 depo::Tur t=depo::turu(o.name);if(t==depo::Baska||t==depo::Paket||!depo::hazir())return false;
 depo::sayi=0;depo::listeTur=t;depo::ekle(o,t);if(!depo::sayi)return false;
 if(t==depo::Sarki){mz::dur();mz::liste[0]=depo::liste[0];mz::sayi=1;mz::cal(0);bildir(mz::hata?mz::hata:"\307al\375yor");return true;}
 return medyaAc(t,0);
}
// ---- GPS'ten saat, secilen saat dilimiyle
void gpsSaati(const char*s,const char*t){
 static uint32_t son=0;if(!duzen::v.gpsSaat||(son&&millis()-son<600000))return;
 auto iki=[](const char*p){return (p[0]-'0')*10+p[1]-'0';};for(int i=0;i<6;i++)if(!isdigit(uint8_t(s[i]))||!isdigit(uint8_t(t[i])))return;
 Date d={2000+iki(t+4),iki(t+2),iki(t),iki(s),iki(s+2),iki(s+4)};if(d.y<2025||d.y>2089||d.m<1||d.m>12||d.d<1||d.d>31)return;
 int dk=d.h*60+d.min+(int(duzen::v.saatDilimi)-24)*30;
 if(dk>=1440){dk-=1440;if(++d.d>monthDays(d.y,d.m)){d.d=1;if(++d.m>12){d.m=1;d.y++;}}}
 else if(dk<0){dk+=1440;if(--d.d<1){if(--d.m<1){d.m=12;d.y--;}d.d=monthDays(d.y,d.m);}}
 d.h=dk/60;d.min=dk%60;
 nowDate=d;tickAt=millis();son=millis();
}
// 4.0'dan gelen duzene yeni uygulamalari bir kez ekle
namespace duzen{void yeniUygulamalar(){if(!yeni)return;yeni=false;int e=ev::sayfa;ev::sayfa=3;for(uint8_t k=U_MESAJ;k<=U_YURU;k++){bool var=false;for(auto&s:v.yuva)for(uint8_t x:s)var|=x==k;if(!var)ev::ekle(k);}ev::sayfa=e;kirli=true;}}
void kayitlariYaz(){
 topla=true;duzen::hepsi();if(duzen::ekKirli)duzen::ekKaydet();topla=false;
 if(flashBekler){flashBekler=false;flashYaz();}
 mesaj::sakla();
}
// ---- Her dongude: muzik, alarm, adim, yol
void arkaPlan(){
 mz::tik();saat::tik();adim::tik();hizg::isle();yuru::isle();
 static bool ilk=true;if(ilk){ilk=false;wiki::helper.baglan();depo::hazir();ses::duzey(duzen::v.sesDuzey);if(page==Lock)kilitCiz(false);duzen::yeniUygulamalar();}
 kab::tik();dilk::tik();
 static bool dedi=false;if(!dedi&&page==Home&&!TEK_KART&&(boot::eskiEsp||!wiki::helper.var)){dedi=true;bildir(boot::eskiEsp?"ESP32 eski, onu da y\374kle":"ESP32 yok, Kablo testine bak");}
 if((duzen::kirli||duzen::tercih||duzen::ekKirli||mesaj::kirli)&&(page==Home||page==Lock)&&!mz::caliyor&&millis()-lastInput>(page==Lock?3000u:40000u))kayitlariYaz();
}
void evBasa(){ev::sayfa=0;}
