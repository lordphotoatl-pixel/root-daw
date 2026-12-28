# cut.py <file.wav> <outdir> ids...   finds where each line starts and ends from its words, and cuts in the quiet between
import sys,re,os,unicodedata,difflib,numpy as np,subprocess
from faster_whisper import WhisperModel
f,out,*ids=sys.argv[1:]; os.makedirs(out,exist_ok=True)
src=open('lines.mjs').read(); words=lambda s:[w for w in re.sub(r"[^a-z0-9' ]"," ",unicodedata.normalize('NFKD',s.lower().replace('’',"'")).encode('ascii','ignore').decode().replace("'","")).split()]
L={i:re.search(r"^  "+i+r": '(.*)',$",src,re.M).group(1) for i in ids}
SR=44100; a=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f,'-f','f32le','-ar',str(SR),'-ac','1','-'],capture_output=True).stdout,np.float32)
h=int(SR*.02); e=np.array([np.sqrt((a[i:i+h]**2).mean()) for i in range(0,len(a)-h,h)]); db=20*np.log10(e+1e-7); q=db<max(db.max()-42,-55)
gaps=[];s=None
for i,x in enumerate(list(q)+[False]):
    if x and s is None:s=i
    if not x and s is not None:
        if (i-s)*.02>=.18:gaps.append((s*.02,i*.02))
        s=None
m=WhisperModel('asr/m',device='cpu',compute_type='int8',cpu_threads=3)
b=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f,'-f','f32le','-ar','16000','-ac','1','-'],capture_output=True).stdout,np.float32)
seg,_=m.transcribe(b,language='en',beam_size=3,word_timestamps=True); W=[(words(w.word),w.start,w.end) for x in seg for w in x.words]; H=[(t,s,e) for ws,s,e in W for t in ws]
T=[(t,i) for i in ids for t in words(L[i])]
sm=difflib.SequenceMatcher(None,[t for t,_ in T],[t for t,_,_ in H],autojunk=False); at={}
for x,y,n in sm.get_matching_blocks():
    for k in range(n): at[x+k]=y+k
first={};last={}
for k,(t,i) in enumerate(T):
    if k in at: first.setdefault(i,H[at[k]][1]); last[i]=H[at[k]][2]
cuts=[0]
for p,n in zip(ids,ids[1:]):
    lo,hi=last.get(p,cuts[-1]),first.get(n,len(a)/SR); g=[g for g in gaps if g[1]>lo-.4 and g[0]<hi+.4] or [(lo,hi)]
    g=max(g,key=lambda g:g[1]-g[0]); cuts.append((g[0]+g[1])/2); print(f'  gap before {n}: {g[1]-g[0]:.2f}s')
cuts.append(len(a)/SR)
for i,x,y in zip(ids,cuts,cuts[1:]):
    c=a[int(x*SR):int(y*SR)]; subprocess.run(['ffmpeg','-v','error','-y','-f','f32le','-ar',str(SR),'-ac','1','-i','-',f'{out}/{i}.wav'],input=c.tobytes())
    said=' '.join(t for t,s,e in H if x-.05<=(s+e)/2<y+.05); r=difflib.SequenceMatcher(None,words(L[i]),said.split()).ratio(); print(f'{i} {y-x:.1f}s {r:.2f} {said}')
