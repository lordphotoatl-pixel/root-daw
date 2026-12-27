# align.py LINES|DAYO <folder> <out.json>: when each written word is said, and when the lips have to be shut for an m, a b or a p
import sys,re,json,subprocess,numpy as np
from faster_whisper import WhisperModel
from faster_whisper.tokenizer import Tokenizer
who,folder,out=sys.argv[1:4]; block=re.search(r'export const '+who+r' = \{\n(.*?)\n\};',open('lines.mjs').read(),re.S).group(1); L=dict(re.findall(r"^  (\w+): '(.*)',$",block,re.M))
m=WhisperModel('asr/m',device='cpu',compute_type='int8',cpu_threads=4); tk=Tokenizer(m.hf_tokenizer,m.model.is_multilingual,task='transcribe',language='en'); R=json.load(open(out)) if len(sys.argv)>4 else {}   # with ids after it, only those are done again
only=sys.argv[4:]
for i,text in L.items():
    if only and i not in only: continue
    try: raw=subprocess.run(['ffmpeg','-v','error','-i',f'{folder}/{i}.wav','-f','f32le','-ar','16000','-ac','1','-'],capture_output=True,check=True).stdout
    except Exception: continue
    a=np.frombuffer(raw,np.float32); secs=len(a)/16000
    f=m.feature_extractor(np.concatenate([a,np.zeros(8000,np.float32)])); n=f.shape[-1]
    if n<3000: f=np.pad(f,((0,0),(0,3000-n)))
    enc=m.encode(f[:,:3000]); plain=text.replace('’',"'"); toks=tk.encode(' '+plain); al=m.find_alignment(tk,[toks],enc,min(n,3000),7)[0]
    words=plain.split(' '); starts=[None]*len(words); ends=[None]*len(words); pos=0; edge=[]; p=0
    for w in words: edge.append((p,p+len(w))); p+=len(w)+1
    joined=' '+plain; cur=0
    for w in al:
        s=w['word']; b=joined.find(s,cur); b=cur if b<0 else b; cur=b+len(s); c=b+len(s)-len(s.lstrip())-1; k=next((k for k,(x,y) in enumerate(edge) if x<=c<y),None)
        if k is None or not re.search(r'\w',s): continue
        if starts[k] is None: starts[k]=float(w['start'])
        ends[k]=float(w['end'])
    for k in range(len(words)):
        if starts[k] is None: starts[k]=ends[k]=(ends[k-1] if k else 0)
    h=160; e=np.array([np.sqrt((a[j:j+320]**2).mean()) for j in range(0,max(1,len(a)-320),h)]); d=np.diff(a,prepend=0); hi=np.array([np.sqrt((d[j:j+320]**2).mean()) for j in range(0,max(1,len(a)-320),h)]); shut=[]
    floor=e.max()*.05
    for k in range(len(words)):      # a word starts with its first sound, not in the quiet before it
        while starts[k]+.03<ends[k] and int(starts[k]*100)<len(e) and e[int(starts[k]*100)]<floor: starts[k]+=.01
    for k in range(len(words)-1):    # a laugh or a sigh before a word isn't the word: if it runs on into the next one, it starts later than that
        long=.14+.075*len(re.sub(r'\W','',words[k])); nx=starts[k+1]; near=e[int(max(0,nx-.1)*100):int(nx*100)]
        if nx-starts[k]>long*1.9 and len(near) and near.mean()>floor*1.5: starts[k]=nx-long
    for w,s,z in zip(words,starts,ends):
        b=re.sub(r"[^a-záéíóúñü]",'',w.lower())
        for x in re.finditer(r'mm|bb|pp|[mbp]',b):
            if x.group()=='p' and b[x.end():x.end()+1]=='h': continue
            if x.group()=='b' and b.endswith('mb') and x.end()==len(b): continue
            t=s+(z-s)*(x.start()+(0.1 if x.start()==0 else .4))/max(1,len(b)); lo,hi2=int(max(0,t-.1)*100),int(min(secs,t+.1)*100)+1
            if hi2-lo<2 or lo>=len(hi): continue
            q=lo+int(np.argmin(hi[lo:hi2])); tt=round(q*.01+.01,2)
            if not shut or tt-shut[-1]>.09: shut.append(tt)
    R[i]=[[round(x,2) for x in starts],sorted(shut)]; print(i,f'{secs:.2f}',' '.join(f'{w}@{s:.2f}' for w,s in zip(words,starts)),'| shut',shut,flush=True)
json.dump(R,open(out,'w'))
