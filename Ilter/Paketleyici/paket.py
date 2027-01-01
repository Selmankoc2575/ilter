"""CEP1 builder. Only reads the declarative cep.json, never extracts or runs ZIP contents."""
import json,sys,zipfile,struct,re,zlib
from pathlib import Path

def check(ok,msg):
    if not ok: raise ValueError(msg)

def compile_app(a):
    screens=a['screens']
    check(isinstance(screens,list) and 1<=len(screens)<=15,'1-15 ekran gerekli')
    b=bytearray(512*(1+len(screens)))
    def put(i,size,s):
        check(isinstance(s,str) and len(s)<size and all(c.isprintable() for c in s),'Metin uzun veya gecersiz: '+repr(s))
        b[i:i+len(s)]=s.encode('cp1254')
    def num(i,lo,hi):
        check(type(i)==int and lo<=i<=hi,'Aralik disi sayi: '+repr(i))
        return i
    def action(i,ops):
        check(isinstance(ops,list) and len(ops)<=8,'Bir eylemde en fazla 8 komut')
        for op in ops:
            check(isinstance(op,list) and op,'Komut dizi olmali')
            k=['','set','add','mul','div','rand','goto','copy','plus','times','over','ifzero','ifneg','exit'].index(op[0])
            check(k>0 and len(op)==(1 if k==13 else 2 if k==6 else 3),'Komut bicimi hatali')
            reg=0 if k in (6,13) else num(op[1],0,7)
            val=0 if k==13 else num(op[-1],-999999,999999)
            if k in (6,11,12):num(val,0,len(screens)-1)
            if 7<=k<=10:num(val,0,7)
            if k==5:num(val,1,999999)
            check(k!=4 or val!=0,'Sifira bolme')
            struct.pack_into('<BBxxi',b,i,k,reg,val)
            i+=8
    b[:4]=b'CEP1';b[4]=len(screens)
    put(12,21,a['title']);check(a['title'].strip(),'Isim gerekli')
    action(64,a.get('start',[]))
    for j,s in enumerate(screens,1):
        base=j*512
        for pos,field in enumerate(['label','value','hint']):put(base+32*pos,32,s.get(field,''))
        buttons=s['buttons'];check(1<=len(buttons)<=4,'1-4 buton gerekli')
        b[base+188]=len(buttons)
        for n,(label,ops) in enumerate(buttons):
            put(base+96+23*n,23,label);action(base+192+n*64,ops)
        action(base+448,s.get('tick',[]))
    struct.pack_into('<I',b,8,zlib.crc32(b[12:]))
    return b

def build(path):
    if path.suffix.lower()=='.zip':
        with zipfile.ZipFile(path) as z:
            files=[i for i in z.infolist() if i.filename.split('/')[-1]=='cep.json']
            check(len(files)==1,'ZIP icinde tek bir cep.json bulunmali. Arduino, APK veya EXE icin elle uyarlama gerekli.')
            with z.open(files[0]) as f: data=f.read(65537)
    else:
        check(path.suffix.lower()=='.json','ZIP veya JSON sec')
        with path.open('rb') as f:data=f.read(65537)
    check(len(data)<=65536,'cep.json 64 KB sinirini asti')
    app=json.loads(data.decode('utf-8-sig'));name=app['id']
    check(re.fullmatch('[A-Z][A-Z0-9_]{0,7}',name) and not re.fullmatch('AUX|NUL|PRN|CON|COM[1-9]|LPT[1-9]',name),'Gecersiz uygulama ID')
    result=compile_app(app)
    target=Path(__file__).resolve().parent/'CIKTI'/'APPS'/(name+'.CEP')
    target.parent.mkdir(parents=True,exist_ok=True)
    if target.exists() and target.read_bytes()==result:return target
    with target.open('xb') as f:f.write(result)
    return target

if __name__=='__main__':
    if len(sys.argv)<2:sys.exit('ZIP dosyasini PAKETLE.bat ustune surukle')
    failed=False
    for p in sys.argv[1:]:
        try: print('OK',build(Path(p)))
        except Exception as e:print('HATA:',p,str(e));failed=True
    sys.exit(int(failed))
