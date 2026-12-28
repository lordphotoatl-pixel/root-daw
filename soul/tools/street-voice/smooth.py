# smooth.py <out> [ids]: Tico again from the untouched recordings, same words at the same moments, with a softer finish
import sys,json,subprocess,os,numpy as np
from concurrent.futures import ThreadPoolExecutor
SR=44100; out=sys.argv[1]; R=json.load(open('remake.json')); ids=sys.argv[2:] or list(R); os.makedirs(out,exist_ok=True); EQ=os.environ['EQ']
rd=lambda f,r=SR:np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f,'-f','f32le','-ar',str(r),'-ac','1','-'],capture_output=True).stdout,'f4')
def one(i):
    r=R[i]; a=rd(f"{r['raw']}/{i}.wav"); X=int(SR*.012); y=np.zeros(int(SR*(r['mid']+.3)),'f4'); t=0; segs=r['segs']
    for k,(s,n) in enumerate(segs):          # join the pieces with a 24 ms crossfade, no gate and no dead silence
        lo=int((s+r['lag'])*SR); N=int(n*SR); A=X if k else 0; B=X if k<len(segs)-1 else 0
        idx=np.arange(lo-A,lo+N+B); c=np.where((idx>=0)&(idx<len(a)),a[np.clip(idx,0,len(a)-1)],0).copy()
        if A: c[:2*A]*=np.sin(np.linspace(0,np.pi/2,2*A))**2
        if B: c[-2*B:]*=np.cos(np.linspace(0,np.pi/2,2*B))**2
        p=t-A; y[p:p+len(c)]+=c[:len(y)-p]; t+=N
    y=y[:t+int(SR*.01)]; f=int(SR*.012); y[:f]*=np.linspace(0,1,f); f=int(SR*.05); y[-f:]*=np.linspace(1,0,f)
    v=y/np.sqrt(np.mean(y**2))*10**(-20/20)
    subprocess.run(['ffmpeg','-v','error','-y','-f','f32le','-ar',str(SR),'-ac','1','-i','-','-af',f'atempo=1.1,{EQ},alimiter=limit=0.84:attack=4:release=60:level=0,apad=whole_dur={r["fin"]},atrim=0:{r["fin"]}','-c:a','pcm_s16le',f'{out}/{i}.wav'],input=v.astype('f4').tobytes(),check=True)
with ThreadPoolExecutor(4) as p: list(p.map(one,ids))
