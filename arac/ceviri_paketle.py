# dil/sozluk*.txt, kaliplar.txt, cumleler.txt -> ArmutSes/CeviriVeri.h (Fransizca, Rusca, Cince, Hintce sozluk ve harfleri)
import sys,pathlib,json
B=pathlib.Path(__file__).resolve().parent;sys.path.insert(0,str(B));import harfciz;from dilkod import *
K=B/'../dil';D=['fr','ru','zh','hi'];TIP=['600 18px L6','600 18px L6','500 19px Z','600 19px H']
oku=lambda f:[l.split('|') for l in (K/f).read_text(encoding='utf-8').split('\n') if l and l[0]!='#']
soz={}
for f in('sozluk1.txt','sozluk2.txt','kaliplar.txt'):                # sonraki dosya oncekini ezer
    for p in oku(f):assert len(p)==5 and p[0].isascii(),p;soz[p[0]]=p[1:]
cum=oku('cumleler.txt')
for p in cum:assert len(p)==5 and all(x.count('*')==1 for x in p) and p[0][-1]=='*',p
assert len({p[0] for p in cum})==len(cum);cum.sort(key=lambda p:-len(p[0]))
f=open(B/'../Ilter/ArmutSes/CeviriVeri.h','w',encoding='utf-8',newline='\n')
f.write('#pragma once\n// arac/ceviri_paketle.py uretir, elle degistirme. Harfler: Inter ve Noto, SIL Open Font License.\n#include <stdint.h>\nnamespace cokdil {\n')
dizi=lambda t,ad,v:f.write(f'static const {t} {ad}[]={{'+'\n'.join(','.join(map(str,v[i:i+60]))+',' for i in range(0,len(v),60))+'};\n')
H=sorted((fnv(k.encode()),k) for k in soz);assert len({h for h,_ in H})==len(H)
dizi('uint32_t','ozet',[h for h,_ in H]);f.write('static const char*const kalip[]={'+','.join(json.dumps(p[0][:-1].strip()) for p in cum)+'};\n')
for i,(d,tip) in enumerate(zip(D,TIP)):
    k=Kodlayici(d);L=[chr(c) for c in range(32,127)];no={c:j for j,c in enumerate(L)}
    def kod(t):
        o=[]
        for c in k.bol(t.replace('…','...').replace('？','?').replace('’',"'").replace('«','"').replace('»','"').replace('\u00a0',' ').replace('\u202f',' ')):
            if c not in no:no[c]=len(L);L.append(c)
            o.append(no[c])
        return o
    metin=[];yer=[]
    for _,e in H:yer.append(len(metin));c=kod(soz[e][i]);metin+=[len(c)]+c
    ky=[]
    for p in cum:
        ky.append(len(metin));a,b=p[i+1].split('*');c=kod(a)+[65535]+kod(b);metin+=[len(c)]+c
    buyuk=[0]*len(L)
    if d in('fr','ru'):
        for c in list(L):
            u=c.upper()
            if u!=c and len(u)==1:buyuk[no[c]]=kod(u)[0]
        buyuk+=[0]*(len(L)-len(buyuk))
    R=harfciz.ciz([(c,'600 18px L6' if d=='hi' and c.isascii() else tip,0) for c in L]);veri=b'';gy=[]
    for r in R:w,h,x,y,a,s=resim(r,d);gy.append(len(veri));veri+=paketle(w,h,x,y+19 if w else 0,a,s)
    assert len(metin)<65535
    for t,ad,v in(('uint16_t','yer',yer),('uint16_t','kyer',ky),('uint16_t','metin',metin),('uint16_t','buyuk',buyuk),('uint32_t','gyer',gy),('uint8_t','harf',veri)):dizi(t,f'{ad}_{d}',v)
    print(d,'kayit',len(H),'cumle',len(cum),'harf',len(L),'bayt',2*len(metin)+len(veri)+6*len(L),'en yuksek',max(r[2] for r in R))
f.write(f'constexpr int KAYIT={len(H)},KALIP={len(cum)};\nstruct Dil{{const uint16_t*yer,*kyer,*metin,*buyuk;const uint32_t*gyer;const uint8_t*harf;}};\nstatic const Dil diller[4]={{'+','.join('{'+','.join(f'{a}_{d}' for a in('yer','kyer','metin','buyuk','gyer','harf'))+'}' for d in D)+'};\n}\n')
