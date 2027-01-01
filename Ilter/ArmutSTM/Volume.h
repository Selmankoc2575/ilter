#pragma once
#include <stdint.h>
#include <string.h>

inline uint16_t le16(const uint8_t *p) {
  return p[0] | (uint16_t(p[1]) << 8);
}
inline uint32_t le32(const uint8_t *p) {
  return le16(p) | (uint32_t(le16(p+2)) << 16);
}

// Read-only FAT32 and exFAT, first usable MBR partition or superfloppy.
// Root files with a four-character stem and BIN extension. Cache contiguous cluster runs.
template<class Disk> class WikiVolume {
  Disk *dp;
  uint32_t fat, heap, root, clusters, spc, bytes;
  uint32_t kok;
  uint8_t sector[512], table[512];
  uint32_t lastData, lastFat;
  bool exfat;
  uint32_t basLba,fatBoy_;uint8_t fatS;
  struct Run { uint32_t index, first; };
  Run runs[1024];
  unsigned used;
  bool valid(uint32_t c) const { return c >= 2 && c-2 < clusters; }
  uint32_t next(uint32_t c) {
    uint32_t lba = fat + c/128;
    if (lastFat != lba) {
      if (!dp->sector(lba, table)) return 0;
      lastFat = lba;
    }
    return le32(table + (c%128)*4) & (exfat ? 0xFFFFFFFFUL : 0x0FFFFFFFUL);
  }
  bool boot(uint32_t start) {
    if (!dp->sector(start,sector) || le16(sector+510)!=0xAA55) return false;
    exfat = !memcmp(sector+3, "EXFAT   ", 8);
    basLba=start;
    if (exfat) {
      fatS=1;fatBoy_=le32(sector+84);
      if (sector[108]!=9 || sector[109]>16 || (le16(sector+106)&1)) return false;
      spc = 1UL << sector[109];
      fat = start + le32(sector+80);
      heap = start + le32(sector+88);
      clusters = le32(sector+92);
      root = le32(sector+96);
    } else {
      if (le16(sector+11)!=512 || le16(sector+17) || le16(sector+22)) return false;
      spc = sector[13];
      if (!spc || (spc & (spc-1)) || !sector[16]) return false;
      fatS=sector[16];fatBoy_=le32(sector+36);
      fat = start + le16(sector+14);
      heap = fat + sector[16]*le32(sector+36);
      if (heap <= start || le32(sector+32) <= heap-start) return false;
      clusters = (le32(sector+32)-(heap-start))/spc;
      root = le32(sector+44);
    }
    return valid(root) && heap > fat;
  }
  int mapFile(uint32_t first, bool contiguous) {
    if (!valid(first) || bytes < 512) return 9;
    runs[0] = {0,first};
    used = 1;
    uint32_t count = 1 + (bytes-1)/(512*spc);
    if (count > clusters) return 9;
    if (contiguous) return valid(first+count-1) ? 0 : 9;
    uint32_t prev = first;
    for (uint32_t i=1; i<count; ++i) {
      uint32_t c = next(prev);
      if (!valid(c)) return 9;
      if (c != prev+1) {
        if (used == 1024) return 8;
        runs[used++] = {i,c};
      }
      prev = c;
    }
    return 0;
  }
public:
  constexpr WikiVolume() : dp(nullptr),fat(0),heap(0),root(0),clusters(0),spc(0),bytes(0),kok(0),sector{},table{},lastData(0),lastFat(0),exfat(false),basLba(0),fatBoy_(0),fatS(0),runs{},used(0) {}
  void bagla(Disk&d){dp=&d;}
  // Medya akisi icin birim bilgisi
  uint32_t kumeSektoru() const {return spc;}
  uint32_t lbaBul(uint32_t c) const {return heap+(c-2)*spc;}
  bool exfatMi() const {return exfat;}
  uint32_t bas() const {return basLba;}
  uint32_t fatLba() const {return fat;}
  uint32_t fatBoy() const {return fatBoy_;}
  int fatSayi() const {return fatS;}
  uint32_t kumeler() const {return clusters;}
  uint32_t kokKume() const {return kok;}
  bool gecerli(uint32_t c) const {return valid(c);}
  uint32_t sonraki(uint32_t c){return next(c);}
  void onbellekSil(){lastData=lastFat=UINT32_MAX;}
  struct Item {char name[64];uint32_t cluster;uint64_t size;bool folder,flat;};
  Item topDir(){Item a={};a.cluster=kok;a.folder=true;strcpy(a.name,"microSD");return a;}
  static char fold(uint16_t c){
    switch(c){case 286:return char(208);case 287:return char(240);case 304:return char(221);case 305:return char(253);case 350:return char(222);case 351:return char(254);}
    return c>255?'?':char(c);
  }
  // Uzun ad kisalirken uzanti (.mp3, .jpg, .jpeg) korunur
  static void kisalt(char*o,int cap,const char*ad){
    int n=strlen(ad);if(n<cap){memcpy(o,ad,n+1);return;}
    const char*u=strrchr(ad,'.');int k=u?n-int(u-ad):0;if(k>7)k=0;
    memcpy(o,ad,cap-1-k);memcpy(o+cap-1-k,ad+n-k,k);o[cap-1]=0;
  }
  int entries(Item dir,int skip,Item* out){
    char tam[262]={};
    uint32_t c=dir.cluster;int count=0,remain=0,off=0;Item a={};
    for(unsigned hop=0;valid(c)&&hop<1024;hop++){
      if(dir.flat&&uint64_t(hop)*spc*512>=dir.size)break;
      for(unsigned n=0;n<spc;n++){
        if(!dp->sector(heap+(c-2)*spc+n,sector))return -1;
        for(int k=0;k<512;k+=32){
          uint8_t* e=sector+k;if(!*e)return count;
          if(exfat){
            if(*e==0x85){a={};tam[0]=0;a.folder=e[4]&16;remain=0;continue;}
            if(*e==0xc0){remain=e[3];off=0;a.cluster=le32(e+20);a.size=le32(e+24)|(uint64_t(le32(e+28))<<32);a.flat=e[1]&2;continue;}
            if(*e!=0xc1||!remain)continue;
            for(int i=0;i<15&&remain;i++,remain--)if(off<260)tam[off++]=fold(le16(e+2+i*2));
            if(remain)continue;tam[off]=0;kisalt(a.name,64,tam);
          }else{
            if(*e==229||*e=='.'){a={};tam[0]=0;continue;}
            if(e[11]==15){
              if(*e&64){a={};memset(tam,0,sizeof tam);}
              const uint8_t pos[]={1,3,5,7,9,14,16,18,20,22,24,28,30};
              int j=((*e&31)-1)*13;
              for(int i:pos){if(j>=0&&j<260)tam[j]=fold(le16(e+i));j++;}
              continue;
            }
            if(e[11]&8){a={};tam[0]=0;continue;}
            kisalt(a.name,64,tam);
            if(!a.name[0]){
              int i=0;for(int j=0;j<11;j++)if(e[j]!=' '){if(j==8)a.name[i++]='.';a.name[i++]=e[j];}
            }
            a.folder=e[11]&16;a.size=le32(e+28);a.cluster=(uint32_t(le16(e+20))<<16)|le16(e+26);
          }
          if(a.name[0]=='.'){a={};tam[0]=0;continue;}     // ".nomedia" ve Mac'in "._" ile baslayan sahte ikizleri
          if(skip>0)skip--;else {out[count++]=a;if(count==8)return count;}
          a={};tam[0]=0;
        }
      }
      c=dir.flat?c+1:next(c);
    }return count;
  }
  bool loadApp(const Item& a,uint8_t* buf){
    if(a.folder||a.size<1024||a.size>8192||a.size%512)return false;
    bytes=uint32_t(a.size);lastData=UINT32_MAX;
    return !mapFile(a.cluster,a.flat)&&read(0,buf,bytes);
  }
  bool peek(const Item& a,uint8_t* buf){return valid(a.cluster)&&dp->sector(heap+(a.cluster-2)*spc,buf);}
  int volume(){
    used=0; lastFat=lastData=UINT32_MAX;
    if (!boot(0)) {
      if (!dp->sector(0,sector)) return 9;
      uint32_t starts[4];
      for (int i=0;i<4;++i) starts[i] = le32(sector+454+16*i);
      bool found = false;
      for (uint32_t s: starts) {
        if (s && boot(s)) {found=true; break;}
      }
      if (!found) return 6;
    }
    kok=root;
    return 0;
  }
  int mount(const char *stem="WIKI") {
    int rc=volume();if(rc)return rc;
    char name[]="WIKI    BIN", full[]="WIKI.BIN";
    memcpy(name,stem,4); memcpy(full,stem,4);
    bool stream = false, contiguous = false;
    uint32_t first = 0;
    for (unsigned hop=0; valid(root) && hop<1024; ++hop,root=next(root)) {
      for (uint32_t n=0; n<spc; ++n) {
        if (!dp->sector(heap+(root-2)*spc+n,sector)) return 9;
        for (int i=0; i<512; i+=32) {
          uint8_t *e = sector+i;
          if (!e[0]) return 7;
          if (!exfat) {
            if (!(e[11]&0x18) && !memcmp(e,name,11)) {
              bytes = le32(e+28);
              return mapFile(uint32_t(le16(e+20))<<16 | le16(e+26), false);
            }
          } else if (e[0]==0xC0 && e[3]==8 && !le32(e+28)) {
            first = le32(e+20);
            bytes = le32(e+24);
            contiguous = e[1]&2;
            stream = true;
          } else {
            if (stream && e[0]==0xC1) {
              bool match=true;
              for (int j=0;j<8;++j) {
                uint16_t ch = le16(e+2+2*j);
                if (ch>='a' && ch<='z') ch-=32;
                if (ch != full[j]) match=false;
              }
              if (match) return mapFile(first,contiguous);
            }
            stream=false;
          }
        }
      }
    }
    return 7;
  }
  uint32_t size() const {return bytes;}
  bool read(uint32_t pos, void *output, uint32_t length) {
    if (pos > bytes || length > bytes-pos || !used) return false;
    uint8_t *out = static_cast<uint8_t*>(output);
    while (length) {
      uint32_t s = pos/512, idx = s/spc;
      unsigned lo=0, hi=used;
      while (hi-lo>1) {
        unsigned mid = (hi+lo)/2;
        if (runs[mid].index <= idx) lo=mid;
        else hi=mid;
      }
      uint32_t c = runs[lo].first + (idx-runs[lo].index);
      uint32_t lba = heap+(c-2)*spc+s%spc;
      if (lastData!=lba) {
        if (!dp->sector(lba, sector)) return false;
        lastData=lba;
      }
      uint32_t take = 512-pos%512;
      if (take>length) take=length;
      memcpy(out,sector+pos%512,take);
      out+=take;
      length-=take;
      pos+=take;
    }
    return true;
  }
};
