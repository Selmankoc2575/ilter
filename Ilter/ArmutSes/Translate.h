#pragma once
// Internetsiz EN <-> TR ceviri. Sozluk + basit cumle kurallari. Metinler ISO-8859-9.
#include <string.h>
#include <stdint.h>
#include "Dict.h"
namespace ceviri {
template<int N> struct Metin {
  char s[N];
  Metin(){s[0]=0;}
  __attribute__((noinline)) Metin(const char*p){s[0]=0;ek(p);}
  __attribute__((noinline)) int n()const{return strlen(s);}
  char son(int k=1)const{int l=n();return l>=k?s[l-k]:0;}
  __attribute__((noinline)) void kes(int k){int l=n();s[l>k?l-k:0]=0;}
  __attribute__((noinline)) void ek(const char*p){int l=n();while(*p&&l<N-1)s[l++]=*p++;s[l]=0;}
  __attribute__((noinline)) void ek(char c){char t[2]={c,0};ek(t);}
  __attribute__((noinline)) void kelime(const char*p){if(!*p)return;if(s[0])ek(' ');ek(p);}
  bool bos()const{return !s[0];}
};
typedef Metin<64> K;
typedef Metin<200> C;
__attribute__((noinline)) inline bool es(const char*a,const char*b){return !strcmp(a,b);}
__attribute__((noinline)) inline bool var(const char*w,const char*liste){ // liste: "|a|b|"
  int n=strlen(w);if(!n)return false;
  for(const char*p=liste;(p=strstr(p,w));p++)if(p>liste&&p[-1]=='|'&&p[n]=='|')return true;
  return false;
}
struct Kayit {char tur;const char*en,*tr;};
inline Kayit al(uint16_t o){
  const char*p=(const char*)veri+o;Kayit k={*p,p+1,nullptr};k.tr=k.en+strlen(k.en)+1;return k;
}
// tercih icindeki turlerden ilk uygun kayit
inline bool bul(const char*w,bool en,const char*tercih,Kayit&r){
  const uint16_t*dizi=en?sirEn:sirTr;int lo=0,hi=en?adetEn:adetTr,son=hi;
  while(lo<hi){int m=(lo+hi)/2;Kayit k=al(dizi[m]);if(strcmp(en?k.en:k.tr,w)<0)lo=m+1;else hi=m;}
  int iyi=99;
  for(;lo<son;lo++){
    Kayit k=al(dizi[lo]);if(!es(en?k.en:k.tr,w))break;
    const char*p=strchr(tercih,k.tur);if(p&&p-tercih<iyi){iyi=p-tercih;r=k;}
  }
  return iyi<99;
}
// ---- Turkce ses kurallari ----
inline bool unlu(char c){return c&&strchr("ae\375io\366u\374",c);}
inline char sonUnlu(const char*s){char v='e';for(;*s;s++)if(unlu(*s))v=*s;return v;}
inline bool kalin(const char*s){char v=sonUnlu(s);return v=='a'||v=='\375'||v=='o'||v=='u';}
inline char A(const char*s){return kalin(s)?'a':'e';}
inline char I(const char*s){
  switch(sonUnlu(s)){case 'a':case '\375':return '\375';case 'o':case 'u':return 'u';case '\366':case '\374':return '\374';}
  return 'i';
}
inline int heceler(const char*s){int n=0;for(;*s;s++)n+=unlu(*s);return n;}
inline bool sert(char c){return c&&strchr("fstk\347\376hp",c);}
inline const char* sonKelime(const char*s){const char*p=strrchr(s,' ');return p?p+1:s;}
template<int N> void yumusat(Metin<N>&w){ // unluyle baslayan ek oncesi
  const char*s=sonKelime(w.s);int l=w.n();char c=w.son();
  const char*dusen[][2]={{"\376ehir","\376ehr"},{"a\360\375z","a\360z"},{"burun","burn"},{"o\360ul","o\360l"},{"beyin","beyn"},{"isim","ism"},{"resim","resm"},{"nehir","nehr"},{"boyun","boyn"}};
  for(auto&d:dusen)if(es(s,d[0])){w.kes(strlen(d[0]));w.ek(d[1]);return;}
  if(var(s,"|renk|")){w.s[l-1]='g';return;}
  if(heceler(s)<2||var(s,"|sepet|bilet|market|millet|"))return;
  if(c=='k')w.s[l-1]='\360';else if(c=='p')w.s[l-1]='b';else if(c=='\347')w.s[l-1]='c';
}
enum Hal{Yalin,Bel,Yon,Bul,Ayr,Tam,Ile};
// iye: 0 yok, 1 ben, 2 sen, 3 o, 4 biz, 5 siz, 6 onlar
template<int N> void isimEk(Metin<N>&w,bool cogul,int iye,Hal h){
  bool tamlama=strchr(w.s,' ')&&strchr("\375iu\374",w.son())&&!cogul&&!iye;
  if(cogul){char a=A(w.s);w.ek('l');w.ek(a);w.ek('r');}
  bool u3=false;
  if(iye){
    bool v=unlu(w.son());
    if(es(sonKelime(w.s),"su")){w.ek('y');v=false;}else if(!v&&iye<6)yumusat(w);
    if(iye==6&&!cogul){char a=A(w.s);w.ek('l');w.ek(a);w.ek('r');v=false;}
    char i=I(w.s);
    switch(iye){
      case 1:if(!v)w.ek(i);w.ek('m');break;
      case 2:if(!v)w.ek(i);w.ek('n');break;
      case 4:if(!v)w.ek(i);w.ek('m');w.ek(i);w.ek('z');break;
      case 5:if(!v)w.ek(i);w.ek('n');w.ek(i);w.ek('z');break;
      default:if(v)w.ek('s');w.ek(i);u3=true;
    }
  }
  if(h==Yalin)return;
  bool n3=u3||tamlama||var(w.s,"|bu|\376u|o|");
  bool v=unlu(w.son());
  if(h==Ile){if(v)w.ek('y');char a=A(w.s);w.ek('l');w.ek(a);return;}
  if(h==Bul||h==Ayr){
    if(n3)w.ek('n');
    char a=A(w.s);w.ek(sert(w.son())?'t':'d');w.ek(a);if(h==Ayr)w.ek('n');return;
  }
  if(v)w.ek(n3||h==Tam?'n':'y');else yumusat(w);
  if(h==Yon)w.ek(A(w.s));
  else{w.ek(I(w.s));if(h==Tam)w.ek('n');}
}
enum Zaman{Simdi,Gecmis,Gelecek,Yeter,Gerek,Emir,Surerdi,Genis,Yapamiyor,Haydi};
template<int N> void kisiA(Metin<N>&w,int k){ // -im -sin - -iz -siniz -ler
  bool v=unlu(w.son());char i=I(w.s);
  if(k==1||k==4){if(v)w.ek('y');else yumusat(w);w.ek(i);w.ek(k==1?'m':'z');}
  if(k==2||k==5){w.ek('s');w.ek(i);w.ek('n');if(k==5){w.ek(i);w.ek('z');}}
  if(k==6){char a=A(w.s);w.ek('l');w.ek(a);w.ek('r');}
}
template<int N> void kisiB(Metin<N>&w,int k){
  char i=I(w.s);
  if(k==1)w.ek('m');
  if(k==2||k==5)w.ek('n');
  if(k==4)w.ek('k');
  if(k==5){w.ek(i);w.ek('z');}
  if(k==6){char a=A(w.s);w.ek('l');w.ek(a);w.ek('r');}
}
template<int N> void gecmisEk(Metin<N>&w){char i=I(w.s);w.ek(sert(w.son())?'t':'d');w.ek(i);}
template<int N> void soruEk(Metin<N>&w,int kisi){
  char i=I(w.s);w.ek(" m");w.ek(i);if(kisi&&kisi!=6)kisiA(w,kisi);
}
template<int N> void cek(Metin<N>&w,const char*mastar,Zaman z,bool olumsuz,int k,bool soru=false){
  K f(mastar);f.kes(3);const char*kok=sonKelime(f.s);
  bool td=var(kok,"|git|et|tat|\375\376\375t|");
  bool yeDe=es(kok,"ye")||es(kok,"de");
  auto yumus=[&]{if(td)f.s[f.n()-1]='d';};
  if(z==Emir){
    if(olumsuz){char a=A(f.s);f.ek('m');f.ek(a);}
    if(k==5){if(unlu(f.son()))f.ek('y');else yumus();char i=I(f.s);f.ek(i);f.ek('n');}
    w.ek(f.s);return;
  }
  if(z==Haydi){
    if(olumsuz){char a=A(f.s);f.ek('m');f.ek(a);}
    if(yeDe&&!olumsuz){f.kes(1);f.ek("iy");}else if(unlu(f.son()))f.ek('y');else yumus();
    char a=A(f.s);f.ek(a);f.ek('l');f.ek(I(f.s));f.ek('m');w.ek(f.s);return;
  }
  if(z==Yapamiyor){
    if(yeDe){f.kes(1);f.ek("iy");}else if(unlu(f.son()))f.ek('y');else yumus();
    char a=A(f.s);f.ek(a);f.ek('m');char i=I(f.s);f.ek(i);f.ek("yor");kisiA(f,k);w.ek(f.s);return;
  }
  if(z==Simdi||z==Surerdi){
    if(olumsuz){f.ek('m');char i=I(f.s);f.ek(i);}
    else if(yeDe){f.kes(1);f.ek('i');}
    else if(unlu(f.son())){char c=f.son();if(c=='a'||c=='e'){f.kes(1);f.ek(heceler(f.s)?I(f.s):(c=='a'?'\375':'i'));}}
    else{yumus();char i=I(f.s);f.ek(i);}
    f.ek("yor");
    if(z==Surerdi){f.ek("du");kisiB(f,k);if(soru)f.ek(" mu");}
    else if(soru){if(k==6)f.ek("lar");f.ek(k==6?" m\375":" mu");if(k!=6)kisiA(f,k);}
    else kisiA(f,k);
    w.ek(f.s);return;
  }
  if(z==Gecmis){
    if(olumsuz){char a=A(f.s);f.ek('m');f.ek(a);}
    gecmisEk(f);kisiB(f,k);if(soru)soruEk(f,0);w.ek(f.s);return;
  }
  if(z==Gelecek){
    if(olumsuz){char a=A(f.s);f.ek('m');f.ek(a);}
    if(yeDe){f.kes(1);f.ek("iy");}else if(unlu(f.son()))f.ek('y');else yumus();
    char a=A(f.s);f.ek(a);f.ek('c');f.ek(a);f.ek('k');
  }else if(z==Gerek){
    char a=A(f.s);if(olumsuz){f.ek('m');f.ek(a);}
    f.ek('m');f.ek(a);f.ek(a=='a'?"l\375":"li");
  }else if(z==Yeter){
    if(yeDe){f.kes(1);f.ek("iy");}else if(unlu(f.son()))f.ek('y');else yumus();
    char a=A(f.s);f.ek(a);
    if(olumsuz){
      f.ek('m');f.ek(a);
      if(soru){f.ek('z');}else if(k==1){f.ek('m');w.ek(f.s);return;}
      else if(k==4){f.ek(a=='a'?"y\375z":"yiz");w.ek(f.s);return;}else f.ek('z');
    }else f.ek("bilir");
  }else{ // Genis
    if(olumsuz){
      char a=A(f.s);f.ek('m');f.ek(a);
      if(k==1){f.ek('m');w.ek(f.s);return;}
      if(k==4){f.ek(a=='a'?"y\375z":"yiz");w.ek(f.s);return;}
      f.ek('z');
    }else if(unlu(f.son()))f.ek('r');
    else{
      bool dar=heceler(kok)>1||var(kok,"|al|bil|bul|dur|gel|g\366r|kal|ol|\366l|san|var|ver|vur|");
      yumus();char i=dar?I(f.s):A(f.s);f.ek(i);f.ek('r');
    }
  }
  if(soru){if(k==6)kisiA(f,6);soruEk(f,k);}else kisiA(f,k);
  w.ek(f.s);
}
// ---- Ingilizce fiil bicimleri ----
const char*const duzensiz[][2]={ // yalin, gecmis|3. hal
{"go","|went|gone|"},{"come","|came|"},{"do","|did|done|"},{"make","|made|"},{"take","|took|taken|"},{"get","|got|gotten|"},{"give","|gave|given|"},{"see","|saw|seen|"},{"know","|knew|known|"},{"think","|thought|"},{"eat","|ate|eaten|"},{"drink","|drank|drunk|"},{"sleep","|slept|"},{"sit","|sat|"},{"run","|ran|"},{"drive","|drove|driven|"},{"ride","|rode|ridden|"},{"fly","|flew|flown|"},{"swim","|swam|swum|"},{"teach","|taught|"},{"write","|wrote|written|"},{"speak","|spoke|spoken|"},{"say","|said|"},{"tell","|told|"},{"hear","|heard|"},{"understand","|understood|"},{"begin","|began|begun|"},{"buy","|bought|"},{"sell","|sold|"},{"pay","|paid|"},{"find","|found|"},{"lose","|lost|"},{"win","|won|"},{"send","|sent|"},{"bring","|brought|"},{"put","|put|"},{"feel","|felt|"},{"forget","|forgot|forgotten|"},{"become","|became|"},{"leave","|left|"},{"meet","|met|"},{"wear","|wore|worn|"},{"cut","|cut|"},{"break","|broke|broken|"},{"build","|built|"},{"draw","|drew|drawn|"},{"sing","|sang|sung|"},{"fall","|fell|fallen|"},{"throw","|threw|thrown|"},{"catch","|caught|"},{"hold","|held|"},{"hit","|hit|"},{"fight","|fought|"},{"choose","|chose|chosen|"},{"grow","|grew|grown|"},{"lend","|lent|"},{"hide","|hid|hidden|"},{"steal","|stole|stolen|"},{"keep","|kept|"},{"spend","|spent|"},{"let","|let|"},{"read","|read|"},{"have","|had|"},{"be","|been|"}};
inline bool sesli(char c){return c&&strchr("aeiou",c);}
// fiilin ilk kelimesini ceker: "wake up" -> "woke up"
inline K ingBicim(const char*f,char b){ // 's','g'(-ing),'d'(gecmis)
  K ilk,kalan;const char*sp=strchr(f,' ');
  ilk.ek(f);if(sp){ilk.s[sp-f]=0;kalan.ek(sp);}
  if(es(ilk.s,"wake")&&b=='d'){K r("woke");r.ek(kalan.s);return r;}
  if(es(ilk.s,"stand")&&b=='d'){K r("stood");r.ek(kalan.s);return r;}
  if(b=='d')for(auto&d:duzensiz)if(es(d[0],ilk.s)){
    K r;for(const char*p=d[1]+1;*p!='|';p++)r.ek(*p);r.ek(kalan.s);return r;
  }
  char c=ilk.son(),c2=ilk.son(2),c3=ilk.son(3);
  int us=0;for(const char*p=ilk.s;*p;p++)us+=sesli(*p);
  bool cift=!sesli(c)&&sesli(c2)&&!sesli(c3)&&!strchr("wxy",c)&&(us==1||var(ilk.s,"|forget|begin|"));
  if(b=='s'){
    if(es(ilk.s,"have"))ilk=K("has");
    else if(c=='y'&&!sesli(c2)){ilk.kes(1);ilk.ek("ies");}
    else if(strchr("sxzo",c)||(c=='h'&&(c2=='s'||c2=='c')))ilk.ek("es");
    else ilk.ek('s');
  }else if(b=='g'){
    if(es(ilk.s,"lie")||es(ilk.s,"die")){ilk.kes(2);ilk.ek('y');}
    else if(c=='e'&&c2!='e'&&ilk.n()>2)ilk.kes(1);
    else if(cift)ilk.ek(c);
    ilk.ek("ing");
  }else{
    if(c=='e')ilk.ek('d');
    else if(c=='y'&&!sesli(c2)){ilk.kes(1);ilk.ek("ied");}
    else{if(cift)ilk.ek(c);ilk.ek("ed");}
  }
  ilk.ek(kalan.s);return ilk;
}
// cekimli Ingilizce fiili yalin hale getir. zaman: 0 yalin, 's', 'g', 'd'
inline bool ingKok(const char*w,Kayit&r,char&b){
  b=0;if(bul(w,true,"v",r))return true;
  char ilk[3]={w[0],w[1],0};
  for(auto&d:duzensiz){const char*sp=strchr(w,' ');K a;a.ek(w);if(sp)a.s[sp-w]=0;
    if(var(a.s,d[1])){K t(d[0]);if(sp)t.ek(sp);if(bul(t.s,true,"v",r)){b='d';return true;}}}
  int lo=0,hi=adetEn;
  while(lo<hi){int m=(lo+hi)/2;if(strncmp(al(sirEn[m]).en,ilk,1)<0)lo=m+1;else hi=m;}
  for(;lo<adetEn;lo++){
    Kayit k=al(sirEn[lo]);if(k.en[0]!=w[0])break;
    if(k.tur!='v'||(k.en[1]!=w[1]&&k.en[1]!='i'&&k.en[1]!='t'))continue;
    for(char c:{'s','g','d'})if(es(ingBicim(k.en,c).s,w)){r=k;b=c;return true;}
  }
  return false;
}
inline bool ingCogul(const char*w,Kayit&r){
  if(var(w,"|children|teeth|feet|men|women|mice|sheep|knives|leaves|lives|wives|")){
    const char*t=es(w,"children")?"child":es(w,"teeth")?"tooth":es(w,"feet")?"foot":es(w,"men")?"man":es(w,"women")?"woman":es(w,"mice")?"mouse":es(w,"knives")?"knife":es(w,"leaves")?"leaf":es(w,"lives")?"life":es(w,"wives")?"wife":"sheep";
    return bul(t,true,"n",r);
  }
  K k(w);if(k.son()!='s'||k.n()<3)return false;
  k.kes(1);if(bul(k.s,true,"n",r))return true;
  if(k.son()=='e'){k.kes(1);if(bul(k.s,true,"n",r))return true;if(k.son()=='i'){k.kes(1);k.ek('y');return bul(k.s,true,"n",r);}}
  return false;
}
struct Kelimeler {
  K w[26];int n=0;
  K birlesik(int i,int k)const{K r;for(int j=0;j<k&&i+j<n;j++)r.kelime(w[i+j].s);return r;}
  void ekle(const char*p){if(n<26&&*p)w[n++]=K(p);}
};
inline const char* kisaltma(const char*w){
  static const char*const t[][2]={{"im","i am"},{"i'm","i am"},{"i've","i have"},{"i'll","i will"},{"i'd","i would"},{"dont","do not"},{"can't","can not"},{"cannot","can not"},{"cant","can not"},{"won't","will not"},{"let's","let us"},{"u","you"},{"isnt","is not"},{"didnt","did not"},{"doesnt","does not"},{"gonna","going to"},{"wanna","want to"}};
  for(auto&x:t)if(es(x[0],w))return x[1];
  return nullptr;
}
inline void parcala(const char*s,Kelimeler&o,bool en){
  while(*s){
    while(*s==' ')s++;
    K k;while(*s&&*s!=' ')k.ek(*s++);
    if(k.bos())break;
    if(!en){o.ekle(k.s);continue;}
    if(const char*u=kisaltma(k.s)){parcala(u,o,false);continue;}
    int l=k.n();const char*ek=nullptr;
    if(l>3&&es(k.s+l-3,"n't")){k.kes(3);ek="not";}
    else if(l>3&&es(k.s+l-3,"'re")){k.kes(3);ek="are";}
    else if(l>3&&es(k.s+l-3,"'ve")){k.kes(3);ek="have";}
    else if(l>3&&es(k.s+l-3,"'ll")){k.kes(3);ek="will";}
    else if(l>2&&es(k.s+l-2,"'s")){k.kes(2);ek=var(k.s,"|he|she|it|that|this|what|where|who|how|there|here|when|")?"is":"'s";}
    o.ekle(k.s);if(ek)o.ekle(ek);
  }
}
// ---- EN -> TR ----
inline char kucuk(char ch,bool en){
  uint8_t c=ch;
  if(c=='I')return en?'i':'\375';
  if(c==0xDD)return 'i';
  if(c>='A'&&c<='Z')return c+32;
  if(c>=0xC0&&c<=0xDE&&c!=0xD7)return c+32;
  return ch;
}
inline char buyuk(char ch,bool en){
  uint8_t c=ch;
  if(c=='i')return en?'I':'\335';
  if(c==0xFD)return 'I';
  if(c>='a'&&c<='z')return c-32;
  if(c>=0xE0&&c<=0xFE&&c!=0xF7)return c-32;
  return ch;
}
#define YERADI "|istanbul|ankara|t\374rkiye|ingiltere|amerika|almanya|fransa|ali|"
#define OZELEN "|istanbul|ankara|turkey|england|america|germany|france|english|turkish|german|french|arabic|monday|tuesday|wednesday|thursday|friday|saturday|sunday|january|february|march|april|june|july|august|september|october|november|december|"
const char*const ozne[]={"","ben","sen","o","biz","siz","onlar"};
const char*const zamirBel[]={"","beni","seni","onu","bizi","sizi","onlar\375"};
const char*const zamirYon[]={"","bana","sana","ona","bize","size","onlara"};
const char*const zamirBul[]={"","bende","sende","onda","bizde","sizde","onlarda"};
const char*const zamirAyr[]={"","benden","senden","ondan","bizden","sizden","onlardan"};
const char*const zamirTam[]={"","benim","senin","onun","bizim","sizin","onlar\375n"};
inline int kisiEn(const char*w){return es(w,"i")?1:es(w,"you")?2:var(w,"|he|she|it|")?3:es(w,"we")?4:es(w,"they")?6:0;}
inline int nesneEn(const char*w){return es(w,"me")?1:es(w,"you")?2:var(w,"|him|her|it|")?3:es(w,"us")?4:es(w,"them")?6:0;}
inline int iyeEn(const char*w){return es(w,"my")?1:es(w,"your")?2:var(w,"|his|her|its|")?3:es(w,"our")?4:es(w,"their")?6:0;}
struct Obek {K t;bool belli=false,cogul=false,isim=false,sayi=false,birVar=false,ozel=false;int iye=0,zamir=0;};
inline bool sinirEn(const char*w){
  return var(w,"|am|is|are|was|were|do|does|did|will|can|could|must|should|would|to|in|at|on|from|with|for|about|without|under|of|not|and|or|but|because|inside|into|before|after|have|has|had|'s|near|behind|i|he|she|we|they|than|me|him|us|them|");
}
struct EnTr {
  const Kelimeler&k;int i=0;
  EnTr(const Kelimeler&x):k(x){}
  bool obek(Obek&o,bool fiilBekle){
    o=Obek();int bas=i;
    while(i<k.n){
      const char*w=k.w[i].s;
      if(es(w,"the")){o.belli=true;i++;continue;}
      if(var(w,"|more|most|")&&i+1<k.n){Kayit a;if(bul(k.w[i+1].s,true,"a",a)){o.t.kelime(es(w,"more")?"daha":"en");i++;continue;}}
      if(var(w,"|a|an|")){o.birVar=true;i++;continue;}
      if(int p=iyeEn(w)){if(i+1<k.n&&!sinirEn(k.w[i+1].s)){o.iye=p;o.belli=true;i++;continue;}}
      if(sinirEn(w))break;
      Kayit r;bool cok=false,bulundu=false;int u=0;
      for(u=4;u>0&&!bulundu;u--){
        K m=k.birlesik(i,u);if(u>k.n-i)continue;
        if(u>1&&bul(m.s,true,"vo",r)&&r.tur!='n')if(fiilBekle||r.tur=='o')break;
        if(bul(m.s,true,"na",r)){bulundu=true;break;}
        if(ingCogul(m.s,r)){
          Kayit f;char b;
          if(!(fiilBekle&&o.isim&&ingKok(m.s,f,b))){bulundu=cok=true;break;}
        }
      }
      if(!bulundu&&strlen(w)>4){ // faster, biggest
        int l=strlen(w),e=es(w+l-2,"er")?2:es(w+l-3,"est")?3:0;
        if(e){
          K t(w);t.kes(e);
          for(int d=0;d<4&&!bulundu;d++){
            K x(t);if(d==1)x.ek('e');if(d==2)x.kes(1);if(d==3){x.kes(1);x.ek('y');}
            if(bul(x.s,true,"a",r)){o.t.kelime(e==2?"daha":"en");bulundu=true;u=1;}
          }
        }
        if(bulundu){o.t.kelime(r.tr);i++;continue;}
      }
      if(!bulundu){
        Kayit f;char b;
        if(bul(w,true,"oq",r)||((o.isim||fiilBekle)&&ingKok(w,f,b)))break;
        if(o.isim)break;
        if(o.birVar){o.t.kelime("bir");o.birVar=false;}
        {K b(w);b.s[0]=b.s[0]=='i'?'\335':b.s[0]>='a'&&b.s[0]<='z'?b.s[0]-32:b.s[0];o.t.kelime(b.s);}
        if(w[0]>='0'&&w[0]<='9'){o.sayi=true;i++;continue;}
        o.isim=o.ozel=true;i++;continue; // ozel isim veya bilinmeyen
      }
      if(r.tur=='n'&&fiilBekle&&o.isim){Kayit f;if(bul(w,true,"v",f))break;}
      if(r.tur=='a'&&var(w,"|this|that|these|those|")){o.belli=true;o.t.kelime(r.tr);i++;continue;}
      if(r.tur=='a'&&o.isim)break;
      if(r.tur=='n'&&o.birVar){o.t.kelime("bir");o.birVar=false;}
      if(r.tur=='a'&&(var(r.en,"|two|three|four|five|six|seven|eight|nine|ten|eleven|twelve|fifteen|twenty|thirty|forty|fifty|sixty|seventy|eighty|ninety|hundred|thousand|million|many|few|")))o.sayi=true;
      if(r.tur=='n'&&var(r.tr,YERADI)){K b(r.tr);b.s[0]=buyuk(b.s[0],false);o.t.kelime(b.s);o.ozel=true;}else o.t.kelime(r.tr);
      i+=u;
      if(r.tur=='n'){o.isim=true;o.cogul=cok&&!o.sayi;}
    }
    if(i==bas)return false;
    if(o.birVar&&o.t.bos())o.t.kelime("bir");
    if(i+1<k.n&&es(k.w[i].s,"'s")){ // ali's car
      isimEk(o.t,o.cogul,o.iye,Tam);K on=o.t;i++;Obek p;
      if(obek(p,fiilBekle)){on.kelime(p.t.s);p.t=on;p.iye=3;p.belli=true;o=p;}
    }else if(i+1<k.n&&es(k.w[i].s,"of")&&o.isim){
      i++;Obek p;if(obek(p,fiilBekle)){isimEk(p.t,p.cogul,p.iye,Tam);p.t.kelime(o.t.s);o.t=p.t;o.iye=3;o.belli=true;}
    }
    if(i+1<k.n&&var(k.w[i].s,"|and|or|")&&!kisiEn(k.w[i+1].s)&&!sinirEn(k.w[i+1].s)){
      int geri=i;bool ve=es(k.w[i].s,"and");i++;Obek p;Kayit f;char b;
      if(!ingKok(k.w[i].s,f,b)&&obek(p,fiilBekle)){
        isimEk(o.t,o.cogul,o.iye,Yalin);o.t.kelime(ve?"ve":"veya");o.t.kelime(p.t.s);p.t=o.t;p.belli|=o.belli;o=p;
      }else i=geri;
    }
    return true;
  }
  static K halli(const Obek&o,Hal h){
    K r(o.t);
    if(o.zamir)return K(h==Bel?zamirBel[o.zamir]:h==Yon?zamirYon[o.zamir]:h==Bul?zamirBul[o.zamir]:h==Ayr?zamirAyr[o.zamir]:h==Tam?zamirTam[o.zamir]:ozne[o.zamir]);
    if(o.ozel&&!o.cogul&&!o.iye&&h!=Yalin){ // Istanbul'a
      int l=r.n();K x(r);char c=x.son();if(!unlu(c)&&strchr("kp\347",c)){x.s[l-1]='t';if(h==Yon||h==Bel||h==Tam)x.s[l-1]='r';}
      isimEk(x,false,0,h);K y(r);y.ek('\'');y.ek(x.s+l);return y;
    }
    isimEk(r,o.cogul,o.iye,h);return r;
  }
};
inline const char* yonFiil(const char*tr){ // nesnesi -e/-den alan fiiller
  const char*s=sonKelime(tr);
  if(var(s,"|bakmak|inanmak|dokunmak|vurmak|binmek|basmak|sormak|ba\376lamak|girmek|kat\375lmak|sar\375lmak|varmak|")||var(tr,"|yard\375m etmek|cevap vermek|te\376ekk\374r etmek|dikkat etmek|dua etmek|izin vermek|devam etmek|dans etmek|"))return "y";
  if(var(tr,"|nefret etmek|ayr\375lmak|\366z\374r dilemek|ho\376lanmak|"))return "a";
  return "";
}
inline void enTr(const char*metin,bool soru,C&out){
  Kelimeler k;parcala(metin,k,true);if(!k.n)return;
  K tum=k.birlesik(0,k.n);Kayit r;
  if(k.birlesik(0,k.n).n()<47&&bul(tum.s,true,"p",r)){out.kelime(r.tr);return;}
  if(k.n==1||bul(tum.s,true,"nvaoq",r)){ // tek sozcuk: butun anlamlar
    if(bul(tum.s,true,"nvaoq",r)){
      bool ilk=true;
      for(int j=0;j<adetEn;j++){Kayit x=al(sirEn[j]);if(es(x.en,tum.s)){if(!ilk)out.ek(", ");else if(!out.bos())out.ek(' ');out.ek(x.tr);ilk=false;}}
      return;
    }
    char b;if(ingCogul(tum.s,r)){K t(r.tr);isimEk(t,true,0,Yalin);out.kelime(t.s);return;}
    if(ingKok(tum.s,r,b)){out.kelime(r.tr);return;}
    out.kelime(metin);return;
  }
  EnTr e(k);int&i=e.i;
  if(!strncmp(tum.s,"my name is ",11)){K a(tum.s+11);a.s[0]=a.s[0]=='i'?'\335':buyuk(a.s[0],true);out.kelime("benim ad\375m");out.kelime(a.s);return;}
  C bas,ek,nesne,zarf;K q,ozneT;Obek oz;Kayit fiil{},fiil2{};bool f=false,f2=false,olumsuz=false,be=false,gecmis=false,sahip=false,varYok=false,yardimci=false;
  Zaman z=Simdi;int kisi=0,sonIye=0;
  while(i<k.n&&bul(k.w[i].s,true,"o",r)&&var(k.w[i].s,"|please|yes|no|and|but|or|so|then|because|if|maybe|also|okay|ok|")){bas.kelime(r.tr);i++;}
  for(int u=3;u>0;u--)if(u<=k.n-i&&bul(k.birlesik(i,u).s,true,"q",r)){
    q=K(r.tr);bool sayi=var(r.en,"|which|how many|how much|what kind of|");i+=u;soru=true;
    if(sayi){Obek p;int g=i;if(e.obek(p,false)&&p.isim){p.cogul=false;q.kelime(p.t.s);}else i=g;}
    break;
  }
  if(i<k.n&&var(k.w[i].s,"|am|is|are|was|were|do|does|did|will|can|could|should|must|would|have|has|")&&i+1<k.n&&!f&&!es(k.w[i+1].s,"not"))if(!es(k.w[i].s,"do")||kisiEn(k.w[i+1].s)||q.s[0]||soru)soru=true;
  if(k.n-i>2&&es(k.w[i].s,"let")&&es(k.w[i+1].s,"us")&&bul(k.w[i+2].s,true,"v",r)){i+=2;z=Haydi;kisi=4;yardimci=true;soru=false;}
  while(i<k.n){
    const char*w=k.w[i].s,*w2=i+1<k.n?k.w[i+1].s:"";
    if(var(w,"|am|is|are|was|were|")){
      be=true;if(var(w,"|was|were|"))gecmis=true;i++;continue;
    }
    if(es(w,"there")&&(be||var(w2,"|is|are|was|were|"))&&ozneT.bos()&&!kisi){varYok=true;i++;continue;}
    if(var(w,"|do|does|did|")&&!f&&(es(w2,"not")||kisiEn(w2)||(soru&&ozneT.bos()&&!kisi))){yardimci=true;if(es(w,"did"))z=Gecmis;i++;continue;}
    if(es(w,"not")){olumsuz=true;i++;continue;}
    if(es(w,"never")){olumsuz=true;ek.kelime("asla");i++;continue;}
    if(es(w,"no")&&(varYok||sahip)){olumsuz=true;i++;continue;}
    if(var(w,"|any|some|")&&(varYok||sahip)){i++;continue;}
    if(es(w,"will")){z=Gelecek;yardimci=true;i++;continue;}
    if(var(w,"|can|could|")){z=Yeter;yardimci=true;i++;continue;}
    if(var(w,"|must|should|")){z=Gerek;yardimci=true;i++;continue;}
    if(var(w,"|have|has|had|need|needs|")&&es(w2,"to")&&!f){z=Gerek;yardimci=true;i+=2;continue;}
    if(es(w,"would")){if(!(es(w2,"like"))){yardimci=true;i++;continue;}i++;bul("want",true,"v",fiil);f=true;i++;continue;}
    if(var(w,"|going|")&&es(w2,"to")&&i+2<k.n&&bul(k.w[i+2].s,true,"v",r)&&!f){z=Gelecek;be=false;yardimci=true;i+=2;continue;}
    if(!f&&!kisi&&ozneT.bos()&&kisiEn(w)){kisi=kisiEn(w);ozneT=K(ozne[kisi]);i++;continue;}
    if(var(w,"|have|has|had|")&&!f&&!sahip){
      Kayit g;char b;
      if(*w2&&ingKok(w2,g,b)&&b=='d'){z=Gecmis;i++;continue;} // have gone
      sahip=true;if(es(w,"had"))gecmis=true;i++;continue;
    }
    if(es(w,"to")&&f&&!f2&&bul(w2,true,"v",r)){fiil2=r;f2=true;i+=2;
      for(int u=2;u>0;u--){K m(r.en);for(int j=0;j<u&&i+j<k.n;j++)m.kelime(k.w[i+j].s);Kayit g;if(i+u<=k.n&&bul(m.s,true,"v",g)){fiil2=g;i+=u;break;}}
      continue;}
    // edat obegi
    if(var(w,"|to|in|at|on|from|with|for|about|without|under|inside|into|near|behind|before|after|than|")){
      int g=i;i++;Obek p;K m;
      if(i<k.n&&nesneEn(k.w[i].s)&&!(es(k.w[i].s,"her")&&i+1<k.n&&!sinirEn(k.w[i+1].s))){p.zamir=nesneEn(k.w[i].s);i++;}
      else if(!e.obek(p,false)){i=g+1;continue;}
      if(var(w,"|to|into|"))m=EnTr::halli(p,Yon);
      else if(var(w,"|in|at|on|inside|")){
        m=EnTr::halli(p,Bul);const char*t=sonKelime(p.t.s);
        if(es(w,"on")&&var(t,"|pazartesi|sal\375|\347ar\376amba|per\376embe|cuma|cumartesi|pazar|")){m=p.t;m.ek(" g\374n\374");}
        if(f&&var(sonKelime(fiil.tr),"|binmek|"))m=EnTr::halli(p,Yon);
      }
      else if(es(w,"from"))m=EnTr::halli(p,Ayr);
      else if(es(w,"than")){m=EnTr::halli(p,Ayr);}
      else if(es(w,"before")){m=EnTr::halli(p,Ayr);m.ek(" \366nce");}
      else if(es(w,"after")){m=EnTr::halli(p,Ayr);m.ek(" sonra");}
      else{
        const char*son=es(w,"with")?"ile":es(w,"for")?"i\347in":es(w,"about")?"hakk\375nda":es(w,"without")?"olmadan":es(w,"under")?"alt\375nda":es(w,"near")?"yan\375nda":"arkas\375nda";
        bool tam=var(w,"|under|near|behind|");
        if(p.zamir&&!es(w,"without")){
          if(p.zamir==6&&!tam)m=K("onlar");else m=K(zamirTam[p.zamir]);
          if(es(w,"about")){static const char*const h[]={"","hakk\375mda","hakk\375nda","hakk\375nda","hakk\375m\375zda","hakk\375n\375zda","hakk\375nda"};m.kelime(h[p.zamir]);}
          else m.kelime(son);
        }else{m=EnTr::halli(p,tam?Tam:Yalin);m.kelime(son);}
      }
      ek.kelime(m.s);continue;
    }
    // fiil
    bool ozneVar=kisi||!ozneT.bos();
    if(!f&&!sahip&&(ozneVar||yardimci||(!be&&!soru&&nesne.bos()))){
      char b=0;bool bulundu=false;int u;
      for(u=3;u>0;u--)if(u<=k.n-i&&ingKok(k.birlesik(i,u).s,r,b)){bulundu=true;break;}
      Kayit a;
      if(bulundu&&be&&b!='g'&&b!='d')bulundu=false;
      if(bulundu&&be&&b=='d'&&bul(w,true,"a",a))bulundu=false;
      if(bulundu&&!ozneVar&&!yardimci){
        if(b||(bul(w,true,"a",a)&&!var(w2,"|the|a|an|this|that|my|your|his|her|our|their|"))||(bul(w,true,"n",a)&&k.n>1&&i+1<k.n&&(var(w2,"|is|are|was|were|and|")||(!sinirEn(w2)&&!iyeEn(w2)&&!var(w2,"|the|a|an|this|that|")))))bulundu=false;
        else {z=Emir;kisi=2;}
      }
      if(bulundu&&!ozneVar&&yardimci&&olumsuz&&z==Simdi&&!soru){z=Emir;kisi=2;}
      if(bulundu){
        fiil=r;f=true;i+=u;
        if(b=='g'){z=be&&gecmis?Surerdi:z;be=false;}
        else if(b=='d'){if(be)be=false;if(z==Simdi)z=Gecmis;}
        continue;
      }
    }
    if(bul(w,true,"o",r)||[&]{for(int u=3;u>1;u--)if(u<=k.n-i&&bul(k.birlesik(i,u).s,true,"o",r)){return true;}return false;}()){
      Kayit g;int u=1;for(int t=3;t>1;t--)if(t<=k.n-i&&bul(k.birlesik(i,t).s,true,"o",g)){r=g;u=t;break;}
      if(es(w,"please"))bas.kelime(r.tr);
      else if(!be||f||var(w,"|now|today|tomorrow|yesterday|always|sometimes|here|there|really|still|usually|often|")){
        if(var(w,"|there|here|"))ek.kelime(f&&var(sonKelime(fiil.tr),"|gitmek|gelmek|varmak|")?(es(w,"here")?"buraya":"oraya"):r.tr);
        else if(var(w,"|very|too|a|"))nesne.kelime(r.tr);else zarf.kelime(r.tr);
      }
      else nesne.kelime(r.tr);
      i+=u;continue;
    }
    if(f&&nesneEn(w)&&!(es(w,"her")&&*w2&&!sinirEn(w2))){
      const char*y=yonFiil(f2?fiil2.tr:fiil.tr);int p=nesneEn(w);
      bool ikili=var(fiil.tr,"|vermek|g\366stermek|s\366ylemek|anlatmak|g\366ndermek|getirmek|\366\360retmek|almak|");
      nesne.kelime(*y=='y'||ikili?zamirYon[p]:*y=='a'?zamirAyr[p]:zamirBel[p]);i++;continue;
    }
    if(!f&&*w2==0&&var(w,"|me|him|us|them|")){nesne.kelime(ozne[nesneEn(w)]);i++;continue;}
    Obek p;
    if(!e.obek(p,!f&&!be&&!sahip)){nesne.kelime(w);i++;continue;}
    if(!ozneVar&&!f&&!varYok&&!sahip&&(!be||soru||i<k.n)&&!(be&&q.s[0]==0&&!soru)){
      oz=p;ozneT=EnTr::halli(p,Yalin);kisi=3;continue;
    }
    if(!ozneVar&&be&&q.s[0]){oz=p;ozneT=EnTr::halli(p,Yalin);kisi=3;continue;}
    if(f){
      const char*hedef=f2?fiil2.tr:fiil.tr;const char*y=yonFiil(hedef);
      if(es(fiil.en,"need")&&!f2)nesne.kelime(EnTr::halli(p,Yon).s);
      else if(*y)nesne.kelime(EnTr::halli(p,*y=='y'?Yon:Ayr).s);
      else if(es(hedef,"gitmek")||es(hedef,"varmak"))ek.kelime(EnTr::halli(p,Yon).s);
      else nesne.kelime(EnTr::halli(p,p.belli||p.iye?Bel:Yalin).s);
    }else{nesne.kelime(EnTr::halli(p,Yalin).s);sonIye=p.iye;}
    if(sahip||varYok){oz.t=K(nesne.s);oz.iye=p.iye;oz.cogul=false;}
  }
  if(!kisi)kisi=3;
  C c(bas.s);
  if(sahip){
    K o2;int n=kisi;
    if(ozneT.bos()||es(ozneT.s,ozne[n]))o2=K(zamirTam[n]);else{o2=oz.zamir?K(zamirTam[oz.zamir]):ozneT;isimEk(o2,false,0,Tam);n=3;}
    c.kelime(o2.s);c.kelime(zarf.s);c.kelime(ek.s);if(nesne.bos()&&!q.bos())isimEk(q,false,n,Yalin);c.kelime(q.s);K v(nesne.s);if(!v.bos())isimEk(v,false,n,Yalin);c.kelime(v.s);
    K y(olumsuz?"yok":"var");if(gecmis)gecmisEk(y);if(soru&&q.bos())soruEk(y,0);c.kelime(y.s);
  }else if(varYok){
    c.kelime(zarf.s);c.kelime(ek.s);c.kelime(q.s);c.kelime(nesne.s);
    K y(olumsuz?"yok":"var");if(gecmis)gecmisEk(y);if(soru&&q.bos())soruEk(y,0);c.kelime(y.s);
  }else if(f&&es(fiil.en,"need")&&!f2&&!nesne.bos()&&z==Simdi){ // ihtiyacim var
    K o2;int n=kisi;
    if(ozneT.bos()||es(ozneT.s,ozne[n]))o2=K(zamirTam[n]);else{o2=ozneT;isimEk(o2,false,0,Tam);n=3;}
    K v(nesne.s),ih("ihtiya\347");isimEk(ih,false,n,Yalin);
    c.kelime(o2.s);c.kelime(zarf.s);c.kelime(v.s);c.kelime(ih.s);
    K y(olumsuz?"yok":"var");if(soru)soruEk(y,0);c.kelime(y.s);
  }else if(f){
    if(z!=Emir)c.kelime(ozneT.s);
    c.kelime(zarf.s);
    c.kelime(ek.s);c.kelime(nesne.s);
    if(var(q.s,"|nerede|")&&var(sonKelime(f2?fiil2.tr:fiil.tr),"|gitmek|varmak|"))q=K("nereye");
    c.kelime(q.s);
    K v;bool so=soru&&q.bos();
    if(f2){c.kelime(fiil2.tr);}
    cek(v,fiil.tr,z,olumsuz,kisi,so);c.kelime(v.s);
  }else{
    c.kelime(ozneT.s);
    bool kim=es(q.s,"kim")&&kisi!=3;
    c.kelime(zarf.s);
    if(!ek.bos()&&!nesne.bos())c.kelime(ek.s);
    if(oz.belli&&oz.iye==0&&var(ozneT.s,"|bu|\376u|")&&sonIye&&sonIye!=3)c.kelime(zamirTam[sonIye]);
    C son;if(q.s[0]&&!nesne.bos()){son=C(q.s);son.kelime(nesne.s);}else{son=C(nesne.bos()?ek.s:nesne.s);son.kelime(q.s);}
    K v(sonKelime(son.s));son.kes(v.n());c.kelime("");
    if(be||kisi!=3||kim){
      if(olumsuz)v.ek(" de\360il");
      if(gecmis){if(unlu(v.son()))v.ek('y');gecmisEk(v);kisiB(v,kisi==6?3:kisi);if(soru&&q.bos())soruEk(v,0);}
      else if(soru&&q.bos())soruEk(v,kisi);
      else if(kisi!=3&&kisi!=6&&be)kisiA(v,kisi);
    }else if(olumsuz)v.ek(" de\360il");
    if(!c.bos()&&!(son.bos()&&v.bos()))c.ek(' ');
    c.ek(son.s);c.ek(v.s);
  }
  out.kelime(c.s);
}
// ---- TR -> EN ----
const char*const ozneEn[]={"","I","you","he","we","you","they"};
const char*const iyeEnT[]={"","my","your","his","our","your","their"};
const char*const nesneEnT[]={"","me","you","him","us","you","them"};
inline int zamirTr(const char*w,Hal&h){
  for(int p=1;p<7;p++){
    if(es(w,ozne[p])){h=Yalin;return p;}
    if(es(w,zamirBel[p])){h=Bel;return p;}
    if(es(w,zamirYon[p])){h=Yon;return p;}
    if(es(w,zamirBul[p])){h=Bul;return p;}
    if(es(w,zamirAyr[p])){h=Ayr;return p;}
    if(es(w,zamirTam[p])){h=Tam;return p;}
  }
  return 0;
}
inline bool durumFiil(const char*en){return var(en,"|know|want|need|like|love|hate|see|hear|understand|believe|remember|live|cost|hope|miss|feel|forget|");}
// cekimli Turkce fiil: butun bicimleri uretip karsilastirir
inline bool fiilTr(const char*w,bool soru,Kayit&r,Zaman&z,bool&neg,int&kisi){
  const Zaman sira[]={Simdi,Gecmis,Gelecek,Genis,Yeter,Gerek,Surerdi,Yapamiyor,Haydi,Emir};
  int nw=strlen(w);
  for(int j=0;j<adetTr;j++){
    Kayit k=al(sirTr[j]);if(k.tur!='v'||es(k.en,"be"))continue;
    int l=strlen(k.tr)-3,ayni=0;while(ayni<l&&ayni<nw&&k.tr[ayni]==w[ayni])ayni++;
    if(ayni<l-1||!ayni)continue;
    for(Zaman t:sira)for(int o=0;o<2;o++)for(int p=1;p<7;p++){
      if((t==Emir&&p!=2&&p!=5)||(t==Yapamiyor&&!o)||(t==Haydi&&p!=4))continue;
      K v;cek(v,k.tr,t,o,p);
      if(es(v.s,w)){r=k;z=t;neg=o;kisi=p;
        Kayit g=k;for(int q=0;q<adetTr;q++){Kayit x=al(sirTr[q]);if(x.tur=='v'&&es(x.tr,k.tr)){g=x;break;}}r=g;if(t==Yapamiyor)z=Yeter;return true;}
    }
  }
  return false;
}
struct Ad{Kayit k;bool cogul=false;int iye=0;Hal hal=Yalin;};
inline bool adTr(const char*w,Ad&a){
  if(const char*kes=strchr(w,'\'')){ // Ali'nin, Istanbul'a
    static K oz_;K kok(w);kok.s[kes-w]=0;K tum(kok);tum.ek(kes+1);
    if(!bul(kok.s,false,"na",a.k)){oz_=kok;oz_.s[0]=buyuk(oz_.s[0],true);a.k={'n',oz_.s,oz_.s};}
    for(int h=1;h<7;h++){K v(kok);isimEk(v,false,0,Hal(h));int n=v.n();
      K x(tum);if(es(v.s,x.s)||(n==x.n()&&!strcmp(v.s+kok.n(),x.s+kok.n()))){a.hal=Hal(h);return true;}}
    for(int p=1;p<7;p++){K v(kok);isimEk(v,false,p,Yalin);if(es(v.s,tum.s)){a.iye=p;return true;}}
    return true;
  }
  if(bul(w,false,"nao",a.k))return true;
  int nw=strlen(w);
  int enUzun=0;bool var_=false;
  for(int j=0;j<adetTr;j++){
    Kayit k=al(sirTr[j]);if(k.tur!='n'&&!(k.tur=='a'))continue;
    int l=strlen(k.tr),ayni=0;while(ayni<l&&ayni<nw&&k.tr[ayni]==w[ayni])ayni++;
    if(ayni<2||ayni<l-2||l>nw||l<=enUzun)continue;
    bool tamam=false;
    for(int c=0;c<2&&!tamam;c++)for(int p=0;p<7&&!tamam;p++)for(int h=0;h<7&&!tamam;h++){
      if(!c&&!p&&!h)continue;
      K v(k.tr);isimEk(v,c,p,Hal(h));
      if(es(v.s,w)){a.k=k;a.cogul=c;a.iye=p;a.hal=Hal(h);tamam=var_=true;enUzun=l;}
    }
  }
  if(!var_){ // evdeki
    int l=nw;if(l>4&&es(w+l-2,"ki")){K v(w);v.kes(2);return adTr(v.s,a);}
  }
  return var_;
}
inline bool unluIng(const char*s){return sesli(s[0])&&strncmp(s,"uni",3);}
inline int min4(int n){return n<4?n:4;}
inline void sahipTr(int iye,int&kisi){kisi=iye;}
inline K cogulEn(const char*en){
  if(var(en,"|people|children|teeth|feet|glasses|clothes|news|money|water|"))return K(en);
  static const char*const cg[][2]={{"man","men"},{"woman","women"},{"child","children"},{"person","people"},{"mouse","mice"},{"knife","knives"},{"leaf","leaves"},{"foot","feet"},{"tooth","teeth"}};
  for(auto&x:cg)if(es(x[0],en))return K(x[1]);
  if(var(en,"|sheep|fish|"))return K(en);
  if(var(en,"|photo|radio|video|")){K r(en);r.ek('s');return r;}
  return ingBicim(en,'s');
}
inline void trEn(const char*metin,bool soru,C&out){
  Kelimeler k;parcala(metin,k,false);if(!k.n)return;
  C tum;for(int j=0;j<k.n;j++)tum.kelime(k.w[j].s);
  Kayit r;
  if(tum.n()<47){
    if(k.n>1&&bul(tum.s,false,"pt",r)){out.kelime(r.en);return;}
    if(bul(tum.s,false,"nvaoqpt",r)){
      if(bul(tum.s,false,"pt",r)&&k.n==1){out.kelime(r.en);return;}
      bool ilk=true;int say=0;
      for(int j=0;j<adetTr&&say<5;j++){Kayit x=al(sirTr[j]);if(es(x.tr,tum.s)&&x.tur!='t'){if(!ilk)out.ek(", ");else if(!out.bos())out.ek(' ');if(x.tur=='v')out.ek("to ");out.ek(x.en);ilk=false;say++;}}
      return;
    }
  }
  C oz,nesne,ek,bas;K np,tamGen;int kisi=0,soruKisi=0,genKisi=0;bool npBir=false;
  Kayit f{},mastar{};bool fv=false,neg=false,mv=false,kop=false,degil=false,varmi=false,yok=false,gecmis=false;
  Zaman z=Simdi;K q;
  auto belirt=[&](K&m,bool the){K x;if(the&&!npBir){x.ek("the ");x.ek(m.s);m=x;}};
  // soru eki
  for(int j=0;j<k.n;j++){
    char*w=k.w[j].s;
    if(w[0]=='m'&&strchr("\375iu\374",w[1])&&w[1]&&strlen(w)<9){
      K g("m");char iu[2]={w[1],0};g.ek(iu);const char*son=w+2;int p=-1;
      for(int t=0;t<7&&p<0;t++){K v(g);if(t)kisiA(v,t);if(es(v.s,w))p=t==0?3:t;}
      (void)son;
      if(p>0){soru=true;soruKisi=p;for(int u=j;u+1<k.n;u++)k.w[u]=k.w[u+1];k.n--;break;}
    }
  }
  int i=0;int ozTur=0;C bekleyen,yone;bool belNesne=false,yalinAd=false,bekYalin=false;
  auto koy=[&](const char*t,Hal h){ // bitmis isim obegi
    const char*sn=sonKelime(t);
    if(h==Yon){yone.kelime("to");yone.kelime(t);}
    else if(h==Ile){ek.kelime("with");ek.kelime(t);}
    else if(h==Bul){ek.kelime(var(sn,"|table|floor|wall|chair|roof|road|street|island|beach|bus|train|plane|")?"on":var(sn,"|station|airport|home|school|work|stop|party|door|")?"at":"in");ek.kelime(t);}
    else if(h==Ayr){ek.kelime("from");ek.kelime(t);}
    else if(h==Bel){nesne.kelime(t);belNesne=true;}
    else if(oz.bos()&&!ozTur&&nesne.bos()&&bekleyen.bos()){bekleyen=C(t);bekYalin=yalinAd;}
    else nesne.kelime(t);
  };
  while(i<k.n){
    const char*w=k.w[i].s;bool sonuncu=i==k.n-1;const char*w2=sonuncu?"":k.w[i+1].s;
    Hal h=Yalin;int p=zamirTr(w,h);
    if(es(w,"o")&&np.bos()&&*w2){Ad a;Zaman tz;bool tn;int tk;Kayit tr_;if(!zamirTr(w2,h)&&adTr(w2,a)&&(a.k.tur=='n')&&a.hal==Yalin&&!a.iye&&i+2<k.n&&!fiilTr(w2,false,tr_,tz,tn,tk)){np.kelime("that");i++;continue;}h=Yalin;}
    if(p&&np.bos()){
      if(h==Tam){
        if(var(w2,"|ile|i\347in|")){ek.kelime(es(w2,"ile")?"with":"for");ek.kelime(nesneEnT[p]);i+=2;continue;}
        genKisi=p;i++;continue;
      }
      if(h==Yalin){if(!ozTur&&oz.bos()){ozTur=p;}else nesne.kelime(ozneEn[p]);}
      else if(h==Bel){C t(nesneEnT[p]);t.kelime(nesne.s);nesne=t;}
      else koy(nesneEnT[p],h);
      i++;continue;
    }
    if(p&&h!=Yalin){i++;koy(nesneEnT[p],h);continue;}
    if(es(w,"seninle")||es(w,"benimle")||es(w,"onunla")||es(w,"bizimle")||es(w,"sizinle")||es(w,"onlarla")){
      int n=w[0]=='s'?(w[1]=='e'?2:5):w[0]=='b'?(w[1]=='e'?1:4):es(w,"onlarla")?6:3;ek.kelime("with");ek.kelime(nesneEnT[n]);i++;continue;}
    if(es(w,"var")||es(w,"yok")||es(w,"vard\375")||es(w,"yoktu")){varmi=true;yok=w[0]=='y';gecmis=strlen(w)>3;i++;continue;}
    if(!strncmp(w,"de\360il",5)){degil=true;kop=true;for(int t=1;t<7;t++){K v("de\360il");kisiA(v,t);if(es(v.s,w)&&t!=3)kisi=t;}i++;continue;}
    if(es(w,"bir")&&*w2){K x("a");x.kelime(np.s);np=x;npBir=true;i++;continue;}
    if(!strncmp(w,"ihtiya",6)){
      for(int t=1;t<7;t++){K v("ihtiya\347");isimEk(v,false,t,Yalin);if(es(v.s,w)&&(es(w2,"var")||es(w2,"yok"))){
        bul("need",true,"v",f);fv=true;kisi=t;neg=es(w2,"yok");}}
      if(fv){i+=2;continue;}
    }
    // en uzun sozluk eslesmesi
    bool gecti=false;
    for(int u=min4(k.n-i);u>1&&!gecti;u--){
      K m=k.birlesik(i,u);if(strchr(m.s,'\''))continue;
      if(bul(m.s,false,"q",r)){q=K(r.en);i+=u;gecti=true;}
      else if(np.bos()&&bul(m.s,false,"o",r)){ek.kelime(r.en);i+=u;gecti=true;}
      else if(bul(m.s,false,"v",r)){mastar=r;mv=true;i+=u;gecti=true;}
      else{
        Ad a;Zaman tz;bool tn;int tk;
        if(fiilTr(m.s,soru,r,tz,tn,tk)){f=r;fv=true;z=tz;neg=tn;kisi=tk;i+=u;gecti=true;}
        else if(adTr(m.s,a)&&strchr(a.k.tr,' ')){
          np.kelime(a.k.en);if(a.cogul){K c=cogulEn(a.k.en);np.kes(strlen(a.k.en));np.ek(c.s);}
          yalinAd=np.n()==int(strlen(a.k.en))&&!a.iye&&!genKisi&&!a.cogul;
          if(a.iye){K x(iyeEnT[a.iye]);if(genKisi)x=K(iyeEnT[genKisi]);x.kelime(np.s);np=x;genKisi=0;}
          koy(np.s,a.hal);np=K();npBir=false;i+=u;gecti=true;
        }
      }
    }
    if(gecti)continue;
    if(bul(w,false,"q",r)||es(w,"nereye")||es(w,"kimin")||es(w,"neyi")){q=K(es(w,"nereye")?"where":es(w,"kimin")?"whose":es(w,"neyi")?"what":r.en);
      if(var(w,"|hangi|ka\347|")){Ad a;if(*w2&&adTr(w2,a)&&a.k.tur=='n'){q.kelime(es(w,"ka\347")?cogulEn(a.k.en).s:a.k.en);if(a.iye||(a.hal==Tam&&k.n>i+2)){ozTur=a.iye?a.iye:2;}i++;}}
      i++;continue;}
    if(var(w,"|ile|i\347in|hakk\375nda|gibi|")&&(!nesne.bos()||!bekleyen.bos()||!np.bos())){
      K o;if(!np.bos()){o=np;np=K();npBir=false;}else if(!nesne.bos()){o=K(nesne.s);nesne=C();}else{o=K(bekleyen.s);bekleyen=C();}
      ek.kelime(es(w,"ile")?"with":es(w,"i\347in")?"for":es(w,"gibi")?"like":"about");ek.kelime(o.s);i++;continue;}
    Zaman tz;bool tn;int tk;
    bool fiilMi=fiilTr(w,soru,r,tz,tn,tk);Kayit ad;
    if(fiilMi&&(tz!=Emir||sonuncu)&&!(tz==Emir&&bul(w,false,"na",ad)&&!belNesne&&yone.bos())){
      f=r;fv=true;z=tz;neg=tn;kisi=tk;i++;continue;}
    if(np.bos()&&bul(w,false,"o",r)&&!bul(w,false,"na",ad)){
      if(var(w,"|ve|veya|ama|\347\374nk\374|e\360er|l\374tfen|evet|hay\375r|belki|"))if(es(w,"ve")||es(w,"veya")){
        C&h2=!nesne.bos()?nesne:bekleyen;h2.kelime(r.en);
        Ad a;if(*w2&&adTr(w2,a)){h2.kelime(a.cogul?cogulEn(a.k.en).s:a.k.en);i++;}
      }else bas.kelime(r.en);
      else ek.kelime(r.en);
      i++;continue;}
    if(bul(w,false,"v",r)){mastar=r;mv=true;i++;continue;}
    if(es(w,"\347ok")&&*w2){Ad a;if(adTr(w2,a)&&a.k.tur=='n'){np.kelime("many");i++;continue;}
      np.kelime("very");i++;continue;}
    if(np.bos()&&!sonuncu&&var(w,"|sabah|ak\376am|gece|")){ek.kelime(es(w,"gece")?"at night":es(w,"sabah")?"in the morning":"in the evening");i++;continue;}
    Ad a;
    if(adTr(w,a)&&a.k.tur!='o'){
      if(a.hal==Tam&&!a.iye&&(sonuncu||es(w2,"var")||es(w2,"yok"))){K v(a.k.tr);isimEk(v,a.cogul,2,Yalin);if(es(v.s,w)){a.iye=2;a.hal=Yalin;}}
      if(a.k.tur=='a'&&a.hal==Yalin&&!a.iye&&!a.cogul){
        np.kelime(a.k.en);i++;
        if(sonuncu||(k.n==i+1&&(es(k.w[i].s,"de\360il")||es(k.w[i].s,"var")||es(k.w[i].s,"yok")))){
          kop=true;if(npBir)npBir=false;nesne.kelime(np.s);np=K();}
        else{Ad b;Hal hh;if(zamirTr(k.w[i].s,hh)||es(k.w[i].s,"ne")||bul(k.w[i].s,false,"q",r)){koy(np.s,Yalin);np=K();}}
        continue;
      }
      // son sozcukte bildirme eki: doktorum, mutluyum
      if(sonuncu&&!fv&&(a.iye||a.hal)&&(a.k.tur=='a'||ozTur)){
        for(int t=1;t<6;t++){K v(a.k.tr);kisiA(v,t);if(t!=3&&es(v.s,w)){kop=true;kisi=t;a.iye=0;a.hal=Yalin;break;}}
      }
      if(!a.cogul&&a.k.tur=='n'){ // iki kitap -> two books
        K ilk;for(const char*x=np.s;*x&&*x!=' ';x++)ilk.ek(*x);
        if(var(ilk.s,"|two|three|four|five|six|seven|eight|nine|ten|eleven|twelve|fifteen|twenty|thirty|forty|fifty|sixty|seventy|eighty|ninety|hundred|thousand|many|few|")||(ilk.s[0]>='0'&&ilk.s[0]<='9'&&!es(ilk.s,"1")))a.cogul=true;
      }
      yalinAd=a.k.tur=='n'&&!a.cogul&&!a.iye&&!npBir&&tamGen.bos()&&!genKisi&&strncmp(np.s,"this",4)&&strncmp(np.s,"that",4)&&!var(a.k.en,OZELEN)&&!var(a.k.en,"|people|god|life|love|");
      K en=a.cogul?cogulEn(a.k.en):K(a.k.en);
      if(a.hal==Tam){K g(np);g.kelime(en.s);g.ek("'s");if(a.iye){K x(iyeEnT[a.iye]);x.kelime(g.s);g=x;}tamGen=g;np=K();npBir=false;i++;continue;}
      np.kelime(en.s);
      if(npBir&&!strncmp(np.s,"a ",2)&&unluIng(np.s+2)){K x("an");x.ek(np.s+1);np=x;}
      if(a.iye){
        K x;if(!tamGen.bos()){x=tamGen;tamGen=K();}else if(genKisi){x=K(iyeEnT[genKisi]);genKisi=0;}
        else if(varmi||(!sonuncu&&var(k.w[k.n-1].s,"|var|yok|vard\375|yoktu|"))){ozTur=ozTur?ozTur:a.iye;x=K();sahipTr(a.iye,kisi);}
        else x=K(iyeEnT[a.iye]);
        if(!x.bos()){x.kelime(np.s);np=x;}npBir=true;
      }else if(genKisi&&a.hal==Yalin&&sonuncu){K x(iyeEnT[genKisi]);x.kelime(np.s);np=x;genKisi=0;npBir=true;}
      if(a.hal==Yalin&&!a.iye&&!sonuncu){ // sonraki isimle tamlama?
        Ad b;Kayit t;Zaman z2;bool n2;int k2;Hal hh;
        if(!zamirTr(w2,hh)&&!fiilTr(w2,soru,t,z2,n2,k2)&&adTr(w2,b)&&b.k.tur=='n'&&b.iye==3){k.w[i+1]=K(b.k.tr);isimEk(k.w[i+1],b.cogul,0,b.hal);i++;continue;}
      }
      bool the=(a.hal==Bel||a.hal==Yon||a.hal==Bul||a.hal==Ayr)&&!var(a.k.en,"|home|school|work|istanbul|ankara|turkey|england|america|germany|france|bed|")&&strncmp(np.s,"this",4)&&strncmp(np.s,"that",4);
      belirt(np,the);
      if(sonuncu&&!fv&&a.hal==Yalin)kop=true;
      koy(np.s,a.hal);np=K();npBir=false;i++;continue;
    }
    // sifatlasmis kisi eki: mutluyum
    bool oldu=false;
    if(sonuncu)for(int j=0;j<adetTr&&!oldu;j++){Kayit x=al(sirTr[j]);if(x.tur!='a'&&x.tur!='n')continue;if(x.tr[0]!=w[0])continue;
      for(int t=1;t<7;t++){K v(x.tr);kisiA(v,t);if(t!=3&&es(v.s,w)){np.kelime(x.en);kop=true;kisi=t;oldu=true;break;}
        K g(x.tr);if(unlu(g.son()))g.ek('y');gecmisEk(g);kisiB(g,t);if(es(g.s,w)){np.kelime(x.en);kop=gecmis=true;kisi=t;oldu=true;break;}}}
    yalinAd=false;
    if(!oldu){K b(w);b.s[0]=buyuk(b.s[0],true);np.kelime(b.s);}
    if(oldu||sonuncu||!npBir){koy(np.s,Yalin);np=K();npBir=false;}
    i++;
  }
  if(!np.bos()){koy(np.s,Yalin);}
  if(soruKisi&&soruKisi!=3)kisi=soruKisi;
  if(ozTur&&(!kisi||kisi==3||fv==false))kisi=ozTur;
  if(!kisi)kisi=3;
  // bekleyen: ilk eksiz isim -> ozne mi nesne mi
  if(!bekleyen.bos()){
    bool ozneOlur=(kisi==3&&!ozTur&&(fv||kop||varmi==false)&&!(fv&&z==Emir)&&!(nesne.bos()&&!fv&&ek.bos()&&q.bos()&&!degil&&!soru))||(kop&&!ozTur&&kisi==3&&!nesne.bos());
    if(ozneOlur&&!varmi){if(bekYalin)oz=C("the");oz.kelime(bekleyen.s);}
    else{C t(bekleyen.s);t.kelime(nesne.s);nesne=t;}
  }
  if(oz.bos())oz=C(ozneEn[kisi]);
  bool ucuncu=kisi==3;
  if(!ozTur&&kisi==3&&oz.n()>3&&oz.son()=='s'&&!es(oz.s,"this")&&oz.son(2)!='s'&&oz.son(2)!='u')ucuncu=false;
  if(var(sonKelime(oz.s),"|people|children|men|women|teeth|feet|"))ucuncu=false;
  if(fv&&es(f.en,"love")&&(neg||!belNesne))f.en="like";
  if(!yone.bos()){
    if(fv&&var(f.en,"|touch|help|hit|ride|ask|answer|press|thank|enter|start|call|need|believe|")){C t(yone.s+3);nesne.kelime(es(f.en,"need")&&!strncmp(t.s,"the ",4)?t.s+4:t.s);}
    else{if(fv&&es(f.en,"look")){yone.s[0]='a';yone.s[1]='t';}if(fv&&es(f.en,"put")){yone.s[0]='o';yone.s[1]='n';}yone.kelime(ek.s);ek=yone;}
  }
  const char*olmak=gecmis||z==Surerdi?(kisi==1||ucuncu?"was":"were"):kisi==1?"am":ucuncu?"is":"are";
  C c(bas.s);
  if(varmi){
    if(ozTur||genKisi){
      if(soru&&q.bos()){c.kelime(gecmis?"did":ucuncu?"does":"do");c.kelime(oz.s);c.kelime("have");}
      else{c.kelime(q.s);if(!q.bos()){c.kelime(ucuncu?"does":"do");c.kelime(oz.s);c.kelime("have");}else{c.kelime(oz.s);if(yok){c.kelime(gecmis?"did not have":ucuncu?"does not have":"do not have");}else c.kelime(gecmis?"had":ucuncu?"has":"have");}}
      c.kelime(nesne.s);
    }else{
      C&n=nesne;bool cg=n.n()>3&&n.son()=='s'&&n.son(2)!='s';const char*b=gecmis?(cg?"were":"was"):cg?"are":"is";
      if(soru&&q.bos()){c.kelime(b);c.kelime("there");}else if(!q.bos()){c.kelime(q.s);c.kelime(b);c.kelime("there");}else{c.kelime("there");c.kelime(b);}
      if(yok)c.kelime("no");else if(!strncmp(n.s,"a ",2)||!strncmp(n.s,"an ",3)||cg||n.bos()||!strncmp(n.s,"many",4)){}else c.kelime(var(n.s,"|water|money|time|problem|")?"":"a");
      if(!yok&&c.son()=='a'&&unluIng(n.s)&&c.son(2)==' ')c.ek('n');
      c.kelime(n.s);
    }
  }else if(fv){
    if(z==Emir){if(neg)c.kelime("do not");c.kelime(f.en);}
    else if(z==Haydi){c.kelime(soru?"shall we":"let us");if(neg)c.kelime("not");c.kelime(f.en);}
    else{
      bool durum=durumFiil(f.en);K yard,fi(f.en);
      if(z==Simdi&&!durum){yard=K(olmak);fi=ingBicim(f.en,'g');}
      else if(z==Surerdi){yard=K(olmak);fi=ingBicim(f.en,'g');}
      else if(z==Simdi||z==Genis){if(soru||neg||!q.bos())yard=K(ucuncu?"does":"do");else if(ucuncu)fi=ingBicim(f.en,'s');}
      else if(z==Gecmis){if(soru||neg||!q.bos())yard=K("did");else fi=ingBicim(f.en,'d');}
      else if(z==Gelecek)yard=K("will");
      else if(z==Yeter)yard=K("can");
      else yard=K("must");
      bool ozSoru=!q.bos()&&es(q.s,"who")&&!ozTur&&kisi==3&&bekleyen.bos();
      if(ozSoru){c.kelime("who");if(es(yard.s,"does")||es(yard.s,"did")){fi=z==Gecmis?ingBicim(f.en,'d'):ingBicim(f.en,'s');yard=K();}c.kelime(yard.s);}
      else if(soru||!q.bos()){c.kelime(q.s);c.kelime(yard.s);c.kelime(oz.s);}
      else{c.kelime(oz.s);c.kelime(yard.s);}
      if(neg)c.kelime("not");
      c.kelime(fi.s);
    }
    if(mv){if(!es(f.en,"can"))c.kelime("to");c.kelime(mastar.en);}
    c.kelime(nesne.s);
  }else{
    bool tekObek=!kop||(oz.n()&&kisi==3&&!ozTur&&bekleyen.bos()&&q.bos()&&!soru&&!degil&&ek.bos());
    if(!q.bos()){c.kelime(q.s);c.kelime(olmak);c.kelime(bekleyen.bos()&&!ozTur&&!nesne.bos()?"":oz.s);c.kelime(nesne.s);}
    else if(tekObek&&(ek.bos()||bekleyen.bos())&&!ozTur&&kisi==3&&(bekleyen.bos()||nesne.bos())&&!soru&&!(ek.n()&&!bekleyen.bos()&&es(oz.s,bekleyen.s))){c.kelime(nesne.s);if(mv){c.kelime("to");c.kelime(mastar.en);}}
    else{
      if(soru){c.kelime(olmak);c.kelime(oz.s);if(degil)c.kelime("not");}
      else{c.kelime(oz.s);c.kelime(olmak);if(degil)c.kelime("not");}
      {Kayit n;if(bul(nesne.s,true,"na",n)&&n.tur=='n'&&kisi<4)c.kelime(unluIng(nesne.s)?"an":"a");}
      c.kelime(nesne.s);
    }
  }
  c.kelime(ek.s);out.kelime(c.s);
}
// ---- giris noktasi ----
inline void ozelBuyut(C&t,bool tr){
  for(char*p=t.s;*p;){char*b=p;while(*p&&*p!=' ')p++;K w;for(char*q=b;q<p;q++)w.ek(*q);if(tr){if(!strncmp(w.s,"t\374rk\347e",6)||!strncmp(w.s,"ingilizce",9)||!strncmp(w.s,"almanca",7)||!strncmp(w.s,"frans\375zca",9)||!strncmp(w.s,"arap\347a",6))*b=buyuk(*b,false);}
    else if(var(w.s,OZELEN))*b=buyuk(*b,true);
    else if(es(w.s,"i"))*b='I';
    while(*p==' ')p++;}
}
inline void cevir(const char*giris,bool en,C&cikti){
  cikti=C();char p[72];int n=0;bool basla=true;
  auto bitir=[&](char isaret){
    p[n]=0;while(n&&p[n-1]==' ')p[--n]=0;
    if(n){
      C t;bool soru=isaret=='?';if(en)enTr(p,soru,t);else trEn(p,soru,t);
      if(basla&&t.s[0])t.s[0]=buyuk(t.s[0],!en);
      ozelBuyut(t,en);
      cikti.kelime(t.s);basla=false;
    }
    if(isaret){if(!cikti.bos())cikti.ek(isaret);basla=isaret!=',';}
    n=0;
  };
  for(const char*s=giris;;s++){
    char c=*s;
    if(!c){bitir(0);break;}
    if(strchr(".,!?;:",c)){bitir(c);continue;}
    if(c==' '&&(!n||p[n-1]==' '))continue;
    if(n<70)p[n++]=kucuk(c,en);
    // yeni ozneyle baslayan ikinci cumle
    if(c==' '&&en){
      p[n]=0;
      const char*bag[]={" and "," but "," because "," or "," so "};
      for(auto b:bag){int l=strlen(b);if(n>l&&es(p+n-l,b)){
        K sonra;for(const char*q=s+1;*q&&*q!=' '&&*q!='\'';q++)sonra.ek(kucuk(*q,true));
        if(kisiEn(sonra.s)||!strncmp(b," bu",3)||!strncmp(b," be",3)){
          p[n-l]=0;n-=l;bitir(0);K w;for(const char*q=b+1;*q!=' ';q++)w.ek(*q);Kayit r;if(bul(w.s,true,"o",r))cikti.kelime(r.tr);}
        break;}}
    }else if(c==' '){
      p[n]=0;const char*bag[]={" ama "," \347\374nk\374 "};
      for(auto b:bag){int l=strlen(b);if(n>l&&es(p+n-l,b)){p[n-l]=0;n-=l;bitir(0);cikti.kelime(b[1]=='a'?"but":"because");break;}}
    }
  }
}
}
