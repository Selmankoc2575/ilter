"""sozluk.txt dosyasından ArmutSes/Dict.h üretir."""
from pathlib import Path
import re,sys
kok=Path(__file__).resolve().parent
tur={'fiil':'v','isim':'n','sifat':'a','diger':'o','soru':'q','kalip':'p','ters':'t'}
sec=None;liste=[];gor=set()
for no,s in enumerate((kok/'sozluk.txt').read_text(encoding='utf-8-sig').splitlines(),1):
    s=s.strip()
    if not s or s[0]=='#':continue
    if s[0]=='[':
        sec=tur.get(s.strip('[]'))
        if not sec:sys.exit(f'{no}. satır: bilinmeyen bölüm {s}')
        continue
    for p in s.split(';'):
        if not p.strip():continue
        try:en,tr=[re.sub(r'\s+',' ',x.strip()) for x in p.split('=')];b=(en.encode('ascii'),tr.encode('iso8859-9'))
        except ValueError:sys.exit(f'{no}. satır hatalı: {p}')
        if len(b[0])>46 or len(b[1])>46 or not all(b):sys.exit(f'{no}. satır çok uzun veya boş: {p}')
        if sec=='v' and not tr.endswith(('mak','mek')):sys.exit(f'{no}. satır: fiil mak/mek ile bitmeli: {p}')
        if (sec,en,tr) not in gor:gor.add((sec,en,tr));liste.append((sec,*b))
veri=bytearray();yer=[]
for t,e,r in liste:yer.append(len(veri));veri+=t.encode()+e+b'\0'+r+b'\0'
if len(veri)>65000:sys.exit('Sözlük belleğe sığmıyor, kelime azalt.')
en=sorted((i for i in range(len(liste)) if liste[i][0]!='t'),key=lambda i:(liste[i][1],i))
tr=sorted(range(len(liste)),key=lambda i:(liste[i][2],i))
f=lambda ad,x,t:f'const {t} {ad}[]={{'+''.join(('\n' if k%24==0 else '')+f'{v},' for k,v in enumerate(x))+'};\n'
(kok.parent/'ArmutSes'/'Dict.h').write_text('#pragma once\n// Sozluk/olustur.py uretir, elle degistirme.\nnamespace ceviri {\n'+f('veri',veri,'uint8_t')+f('sirEn',[yer[i] for i in en],'uint16_t')+f('sirTr',[yer[i] for i in tr],'uint16_t')+f'constexpr int adetEn={len(en)},adetTr={len(tr)};\n}}\n',encoding='ascii')
print(f'{len(liste)} kayıt, {(len(veri)+2*(len(en)+len(tr)))/1024:.1f} KB. ArmutSes.ino dosyasını yeniden yükle.')
