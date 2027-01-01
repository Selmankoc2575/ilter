import os,subprocess,wave,json,concurrent.futures as cf
M={'en':('en_US-ljspeech-medium',['Checking system.','Everything is ready.','Welcome.'],1.08),
'fr':('fr_FR-siwis-medium',['Vérification du système.','Tout est prêt.','Bienvenue.'],1.08),
'ru':('ru_RU-dmitri-medium',['Проверка системы.','Всё готово.','Добро пожаловать.'],1.08),
'zh':('zh_CN-chaowen-medium',['x i 4 t ong 3 j ian 3 ch a 2 zh ong 1 。','y i 2 q ie 4 j iu 4 x u 4 。','h uan 1 y ing 2 。'],1.1),
'hi':('hi_IN-rasa_female-medium',['सिस्टम की जाँच हो रही है।','सब कुछ तैयार है।','स्वागत है।'],1.05)}
def hazir(d):
    m,t,_=M[d];j=json.load(open(f'piper_indir/m/{m}.onnx.json',encoding='utf-8'));p=j['phoneme_id_map']
    if d=='zh':
        # hece = tek harf: bu piper surumu cok harfli ses birimi okumuyor
        yeni={k:p[k] for k in '_^$'};son=[]
        for c in t:
            s='';g=[]
            for x in c.split():
                g+=p[x]
                if x in '12345。':h=chr(0x4E01+sum(len(z) for z in son)+len(s));yeni[h]=g;g=[];s+=h
            son.append(s)
        j['phoneme_id_map']=yeni;j['phoneme_type']='text';t=son
    else:j['phoneme_id_map']={k:v for k,v in p.items() if len(k)==1}
    json.dump(j,open(f'ses_dil/{d}.json','w',encoding='utf-8'),ensure_ascii=False);return t
def is_(a):
    d,i,t=a;f=f'ses_dil/{d}{i}.wav';m,_,hiz=M[d]
    r=subprocess.run([os.path.abspath('piper_indir/prog/piper/piper.exe'),'-m',f'piper_indir/m/{m}.onnx','-c',f'ses_dil/{d}.json','-f',f,'--sentence_silence','0','--length_scale',str(hiz),'--noise_scale','0.4','--debug'],input=t.encode('utf-8'),capture_output=True)
    e=r.stderr.decode(errors='replace')
    if r.returncode:return f'{d}{i} HATA '+e[-200:]
    w=wave.open(f);s=f'{d}{i} {w.getframerate()} Hz {w.getnframes()/w.getframerate():.2f} sn'
    return s+(' | '+' '.join(l[-160:] for l in e.splitlines() if 'ids' in l.lower()or'missing' in l.lower()) if d=='zh' else ''.join(' UYARI '+l for l in e.splitlines() if 'warn' in l.lower() or 'missing' in l.lower()))
with cf.ThreadPoolExecutor(5) as e:print('\n'.join(e.map(is_,[(d,i,x) for d in M for i,x in enumerate(hazir(d))])))
