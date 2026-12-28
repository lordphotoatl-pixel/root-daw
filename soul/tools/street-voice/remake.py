# finds, for each finished line, which stretches of the untouched recording it was made of; checks it by rebuilding
import sys,subprocess,os,json,numpy as np
rd=lambda f,r=24000:np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f,'-f','f32le','-ar',str(r),'-ac','1','-'],capture_output=True).stdout,'f4')
def lag(a,b):   # where b sits in a
    n=1<<int(np.ceil(np.log2(len(a)+len(b)))); c=np.fft.irfft(np.fft.rfft(a,n)*np.conj(np.fft.rfft(b,n)),n); k=int(np.argmax(c)); return k if k<len(a) else k-n
R={}
for p in sorted(os.listdir('x3')):
    i=p[:-4]; one=next((d for d in ('x1c','x1b','x1') if os.path.exists(f'{d}/{p}')),None); raw=next((d for d in ('tr3','tr2','tr','newt3','newt2','newt') if os.path.exists(f'{d}/{p}')),None)
    a=rd(f'{one}/{p}'); m=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',f'{one}/{p}','-af','silenceremove=stop_periods=-1:stop_duration=0.28:stop_threshold=-45dB:stop_silence=0.2','-f','f32le','-ar','24000','-ac','1','-'],capture_output=True).stdout,'f4')
    segs=[];x=y=0
    while y<len(m):
        k=min(len(a)-x,len(m)-y); d=np.nonzero(np.abs(a[x:x+k]-m[y:y+k])>1e-6)[0]; n=int(d[0]) if len(d) else k; 
        if n: segs.append([x,n])
        x+=n; y+=n
        if y>=len(m) or not len(d): break
        w=m[y:y+240]; best=None
        for s in range(x+1,len(a)-len(w)):
            if abs(a[s]-w[0])<1e-6 and np.abs(a[s:s+len(w)]-w).max()<1e-5: best=s; break
        if best is None: print(i,'lost at',y/24000,len(m)/24000); break
        x=best
    r=rd(f'{raw}/{p}'); L=lag(r,a); fin=len(rd(f'x3/{p}'))/24000
    R[i]=dict(raw=raw,one=one,lag=L/24000,segs=[[s/24000,n/24000] for s,n in segs],fin=fin,mid=len(m)/24000); print(i,raw,one,f'lag {L/24000:.3f}',len(segs),f'mid {len(m)/24000:.2f} fin {fin:.2f} ratio {len(m)/24000/max(.1,fin-.12):.3f}')
json.dump(R,open('remake.json','w'))
