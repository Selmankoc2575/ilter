# Harfleri tarayicinin yazi motoruyla cizer (Hintce birlesimleri dogru olsun diye). Yazi tipleri: Inter ve Noto, SIL OFL.
import json,os,subprocess,tempfile,re,sys,pathlib
B=pathlib.Path(__file__).resolve().parent
LAB=pathlib.Path(r'C:\Program Files\Android\Android Studio\plugins\design-tools\resources\layoutlib\data\fonts')
FONT={'L5':os.environ.get('FONT_L5',r'C:\Windows\Fonts\Inter-Medium.ttf'),'L6':os.environ.get('FONT_L6',r'C:\Windows\Fonts\Inter-SemiBold.ttf'),
 'Z':os.environ.get('FONT_Z',str(B/'../varlik/NotoSansCJKsc-Regular.otf')),'H':os.environ.get('FONT_H',str(LAB/'NotoSansDevanagari-VF.ttf'))}
EDGE=os.environ.get('TARAYICI',r'C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe')
def ciz(istek):                                          # [(yazi, css yazi tipi, kayma)] -> [(ilerleme,w,h,x,y,gri)]
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as d:
        d=pathlib.Path(d);h=(B/'harf.html').read_text(encoding='utf-8')
        for k,v in FONT.items():h=h.replace('FONT_'+k,'"'+pathlib.Path(v).resolve().as_uri()+'"')
        (d/'a.html').write_text(h,encoding='utf-8');(d/'istek.js').write_text('const ISTEK='+json.dumps(istek),encoding='utf-8')
        r=subprocess.run([EDGE,'--headless=new','--disable-gpu','--allow-file-access-from-files','--user-data-dir='+str(d/'p'),'--virtual-time-budget=20000','--dump-dom',(d/'a.html').as_uri()],capture_output=True,timeout=110)
        m=re.search(r'>BASLA(\[.*\])BITTI',r.stdout.decode('utf-8'),re.S)
        if not m:sys.exit('tarayici cizemedi: '+r.stderr.decode('utf-8','replace')[-500:])
        return json.loads(m[1])
