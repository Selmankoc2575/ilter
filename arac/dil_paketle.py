# dil/*.txt -> ArmutSes/DilPaket.h (ekran yazilari ve harfleri). Duzeni kaynak/Dil.h okur.
import struct,zlib,json,re,sys,pathlib
B=pathlib.Path(__file__).resolve().parent;sys.path.insert(0,str(B));import harfciz;from dilkod import *
D=['en','fr','ru','zh','hi'];K=B/'../dil';TB=(12,15,20)
oku=lambda f:[l.split('|') for l in (K/f).read_text(encoding='utf-8').split('\n') if l and l[0]!='#']
ANA={};
for f in('arayuz1.txt','arayuz2.txt','arayuz3.txt'):
    for p in oku(f):assert len(p)==6,p;ANA[p[0]]=p[1:]
EK={};ref=(B/'../Ilter/ArmutSTM/Reference.h').read_bytes().decode('latin1')
atom=[re.sub(r'\\(\d{3})',lambda m:bytes([int(m[1],8)]).decode('iso-8859-9'),m) for m in re.findall(r'\{"[A-Z][a-z]?","([^"]+)"',ref[ref.index('struct Element'):])]
el=oku('elementler.txt');assert len(atom)==len(el)==118,(len(atom),len(el))
for a,b in zip(atom,el):EK[a]=b
bk={p[0]:[p[1],p[2]]+[p[1]]*3 for p in oku('baskentler.txt')}
for u in json.loads((K/'ulkeler.json').read_text(encoding='utf-8')):
    EK[u[0]]=u[3:]
    if u[1] in bk:EK[u[1]]=bk[u[1]]
for k in list(EK):
    if k in ANA:del EK[k]
C=[];istek=[]
for i,d in enumerate(D):
    k=Kodlayici(d);M=[]
    for t,c in ANA.items():M.append((t,k.kod(c[i].replace('\\n','\n')),c[i]))
    ana=len(k.liste)
    for t,c in EK.items():M.append((t,k.kod(c[i]),c[i]))
    M=[(t.replace('\\n','\n').replace('…','\x85').encode('latin-1','ignore') if t.isascii() else t.replace('\\n','\n').encode('iso-8859-9','replace').replace(b'?' if '…' in t else b'\xff\xff',b'\x85'),v,h) for t,v,h in M]
    ist=[(p,n) for p in range(3) for n in range(len(k.liste)) if (p<2 if d in('zh','hi') else True) and (p==1 or n<ana)]
    C.append((d,k,M,ist,len(istek)))
    istek+=[(k.liste[n],yazitipi(d,p),0) for p,n in ist]
R=harfciz.ciz(istek);assert len(R)==len(istek);P=[]
for i,(d,k,M,ist,yer) in enumerate(C):
    S={}
    for t,v,h in M:
        x=fnv(t);assert x not in S or S[x]==v,('ozet cakisti',t);S[x]=v
    ozet=sorted(S);yazi=b'\0';yk={b'':0};y=[]
    for x in ozet:
        v=S[x]
        if v not in yk:yk[v]=len(yazi);yazi+=v+b'\0'
        y.append(yk[v])
    assert len(yazi)<65536;yazi+=b'\0'*(-len(yazi)%4)
    oz=60;yr=oz+4*len(ozet);yb=yr+2*len(ozet);yb+=-yb%4;g=yb+len(yazi);n=len(k.liste);T=[[0]*n for _ in range(3)];var=sorted({p for p,_ in ist});tb=g;veri=b''
    vs=tb+2*n*len(var);vs+=-vs%4
    for (p,m),r in zip(ist,R[yer:]):
        w,h,x,yy,a,s=resim(r,d);b=paketle(w,h,x,yy+TB[p] if w else 0,a,s);T[p][m]=(vs+len(veri))//2;assert T[p][m]<65536;veri+=b
    tab=b''.join(struct.pack(f'<{n}H',*T[p]) for p in var);tab+=b'\0'*(vs-tb-len(tab))
    go=[tb+2*n*var.index(p) if p in var and n else 0 for p in range(3)]
    gov=struct.pack('<6I',oz,yr,yb,*go)
    # Baslik: im boy crc | dil metin glif surum | ozet yer yazi g[3]
    ic=struct.pack('<4H',i+1,len(ozet),n,1)+gov;ic+=b'\0'*(oz-12-len(ic))
    ic+=struct.pack(f'<{len(ozet)}I',*ozet)+struct.pack(f'<{len(y)}H',*y);ic+=b'\0'*(yb-12-len(ic));ic+=yazi+tab+veri;ic+=b'\0'*(-len(ic)%4)
    p=struct.pack('<4sII',b'DIL1',len(ic)+12,zlib.crc32(ic))+ic;P.append(p)
    print(d,'yazi',len(ozet),'harf',n,'metin',len(yazi),'resim',len(veri),'toplam',len(p),'sinir',0x18000);assert len(p)<=0x18000
with open(B/'../Ilter/ArmutSes/DilPaket.h','w',newline='\n') as f:
    f.write('#pragma once\n// arac/dil_paketle.py uretir, elle degistirme. Harfler: Inter ve Noto, SIL Open Font License.\n#include <stdint.h>\n')
    for d,p in zip(D,P):f.write(f'alignas(4) static const uint8_t paket_{d}[]={{\n'+'\n'.join(','.join(map(str,p[i:i+64]))+',' for i in range(0,len(p),64))+'};\n')
    f.write('static const struct{const uint8_t*v;uint32_t n;}dilPaket[5]={'+','.join(f'{{paket_{d},sizeof paket_{d}}}' for d in D)+'};\n')
# Dil adlari: her dilin adi kendi harfleriyle, paket yokken de gorunsun diye Nucleo'da resim olarak durur
AD=[('Türkçe','600 15px L6'),('English','600 15px L6'),('Français','600 15px L6'),('Русский','600 15px L6'),('中文','500 16px Z'),('हिन्दी','600 16px H')]
r=harfciz.ciz([(a,f,0) for a,f in AD])
with open(B/'../kaynak/DilAd.h','w',encoding='utf-8',newline='\n') as f:
    f.write('// arac/dil_paketle.py uretir: dil adlarinin resimleri, 2 bit gri\n')
    for i,(ad,w,h,x,y,s) in enumerate(r):
        s+='0'*(-len(s)%4);b=[int(s[j])<<6|int(s[j+1])<<4|int(s[j+2])<<2|int(s[j+3]) for j in range(0,len(s),4)]
        f.write(f'const uint8_t dilAd{i}[]={{{",".join(map(str,b))}}};\n')
    f.write('const struct{const uint8_t*v;uint8_t w,h,y;}dilAd[]={'+','.join(f'{{dilAd{i},{g[1]},{g[2]},{15+g[4]}}}' for i,g in enumerate(r))+'};\n')
# Denetim: cevrilmis yazi baska bir anahtarla ayni olmasin (iki kez cevrilir), bicimli yazilar tamponuna sigsin
for i,(d,k,M,_,_) in enumerate(C):
    H={t:v for t,v,_ in M}
    for t,v,h in M:
        if v!=t and v in H and H[v]!=v:print('UYARI',d,'cift ceviri:',t.decode('iso-8859-9'),'->',h,'->',H[v])
KD={t:[v for (_,_,M,_,_) in C for tt,v,_ in M if tt==t] for t in {t for _,_,M,_,_ in C for t,_,_ in M if b'%' in t}}
coz=lambda s:re.sub(r'\\(\d{3})',lambda m:bytes([int(m[1],8)]).decode('iso-8859-9'),s).encode('iso-8859-9')
import glob
for f in glob.glob(str(B/'../kaynak/*.h'))+[str(B/f'../Ilter/ArmutSTM/{x}.h') for x in('Menu','Apps','Wiki','Packages','Navigation')]:
    for m in re.finditer(r'snprintf\(([\w.]+),(\d+),T\("([^"]*)"\)',open(f,encoding='utf-8').read()):
        t=coz(m[3]);en=max(map(len,KD.get(t,[b''])))
        if en+3*t.count(b'%')>int(m[2]):print('UYARI tampon',pathlib.Path(f).name,m[1],m[2],'gereken',en+3*t.count(b'%'),m[3])
