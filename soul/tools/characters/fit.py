# Puts MakeHuman's adult (the CC0 base mesh and shapes that come with MPFB2) into Soul's own pose and joints, and writes what the sculpting needs:
#   person.bin  how far every spot near the body is from it: the body itself, and the smooth form that clothes are cut round
#   bends.bin   how each spot moves when somebody is heavier, stronger, curvier and so on
# python3 tools/characters/fit.py <folder with MPFB2's data: 3dobjs, targets, rigs>     needs numpy, scipy and libigl; only when the body itself changes
# Only grown-ups: the shapes for children are never read. What's under clothes is one smooth form without detail.
import sys, os, json, gzip, zlib, struct, subprocess, numpy as np, scipy.sparse as sp, igl
from scipy.spatial import cKDTree
D=sys.argv[1].rstrip('/')+'/'; HERE=os.path.dirname(os.path.abspath(__file__))
R=json.loads(subprocess.check_output(['node','--input-type=module','-e',"import {BONE,REST,ARM,FINGERS} from '%s'; console.log(JSON.stringify({BONE,REST,ARM,F:FINGERS}))"%os.path.join(HERE,'../../client/characters/rig.js')]))
B=R['BONE']; REST=np.array(R['REST']); ARM=np.array([R['ARM']['x'],R['ARM']['y']])
sm=lambda a,b,x: (lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
V=[];G={};g=None
for l in open(D+'3dobjs/base.obj'):
    if l.startswith('v '): V.append([float(q) for q in l.split()[1:4]])
    elif l.startswith('g '): g=l.split()[1]; G.setdefault(g,[])
    elif l.startswith('f '): G[g].append([int(q.split('/')[0])-1 for q in l.split()[1:]])
V=np.array(V)
def target(n):
    d=np.zeros_like(V)
    for l in gzip.open(D+'targets/'+n+'.target.gz','rt'):
        if l[0]=='#' or not l.strip(): continue
        a=l.split(); d[int(a[0])]=[float(q) for q in a[1:4]]
    return d
def lohi(v,a,b,c): return {a:max(0,1-v*2),b:1-abs(v*2-1),c:max(0,v*2-1)}
def person(p):
    """gender, muscle, weight, cup, firm 0..1; race {african:1}; age 0 young..1 old; extra {target:amount}"""
    X=V.copy(); s=p['sex']; M=lohi(p.get('muscle',.5),'minmuscle','averagemuscle','maxmuscle'); W=lohi(p.get('weight',.5),'minweight','averageweight','maxweight'); A={'young':1-p.get('age',0),'old':p.get('age',0)}
    for a,wa in A.items():
        if not wa: continue
        for r,wr in p['race'].items(): X+=wa*wr*target(f'macrodetails/{r}-{s}-{a}')
        for m,wm in M.items():
            for w,ww in W.items():
                k=wa*wm*ww
                if k<1e-6: continue
                X+=k*target(f'macrodetails/universal-{s}-{a}-{m}-{w}')
                X+=k*p.get('ideal',.6)*target(f'macrodetails/proportions/{s}-{a}-{m}-{w}-idealproportions')
                if s=='female':
                    for c,wc in lohi(p.get('cup',.5),'mincup','averagecup','maxcup').items():
                        for f,wf in lohi(p.get('firm',.6),'minfirmness','averagefirmness','maxfirmness').items():
                            if wc*wf<1e-6 or (c=='averagecup' and f=='averagefirmness'): continue
                            X+=k*wc*wf*target(f'breast/female-{a}-{m}-{w}-{c}-{f}')
    for n,v in p.get('extra',{}).items(): X+=v*target(n)
    return X
def joint(X,n):
    q=sorted({i for f in G['joint-'+n] for i in f}); return X[q].mean(0)
def tri(g):
    o=[]
    for f in G[g]:
        o.append([f[0],f[1],f[2]])
        if len(f)==4: o.append([f[0],f[2],f[3]])
    return np.array(o)
W=json.load(open(D+'rigs/standard/weights.default.json'))['weights']
def kind(n):
    side='L' if n.endswith('.L') else 'R' if n.endswith('.R') else ''; b=n.split('.')[0]
    if b.startswith(('spine','breast','pelvis','root')): return 'torso'
    if b.startswith('neck'): return 'neck'
    if b.startswith(('clavicle','shoulder')): return 'collar'+side
    if b.startswith('upperarm'): return 'arm'+side
    if b.startswith('lowerarm'): return 'forearm'+side
    if b.startswith(('wrist','metacarpal')): return 'hand'+side
    if b.startswith('finger'): return b+side
    if b.startswith('upperleg'): return 'thigh'+side
    if b.startswith('lowerleg'): return 'shin'+side
    if b.startswith(('foot','toe')): return 'foot'+side
    return 'head'
def rot(a,b):
    a=a/np.linalg.norm(a); b=b/np.linalg.norm(b); v=np.cross(a,b); c=a@b; K=np.array([[0,-v[2],v[1]],[v[2],0,-v[0]],[-v[1],v[0],0]]); return np.eye(3)+K+K@K/(1+c)
def segment(p,a,b,A,B_,k=1,pre=np.eye(3)):
    a,b,A,B_=map(np.asarray,(a,b,A,B_)); q=(p-a)@pre.T; d=pre@(b-a); L=np.linalg.norm(d); d=d/L; t=q@d; q=q*k+np.outer(t*(np.linalg.norm(B_-A)/L-k),d); return A+q@rot(d,B_-A).T
def posed(P):
    """One grown-up, standing the way Soul's people are sculpted, joints where Soul's are."""
    X=person(P); J=lambda n:joint(X,n); s=P.get('scale',.0915 if P['sex']=='female' else .085); sh=P.get('head',.128)
    eye=J('l-eye'); body=np.unique(tri('body')); used=np.zeros(len(X),bool); used[body]=1; tight=np.unique(tri('helper-tights')); used[tight]=1
    w={}
    for n,l in W.items():
        k=kind(n); a=w.setdefault(k,np.zeros(len(X)))
        for i,v in l: a[i]+=v
    F={}
    # The trunk: straight up, hips and neck where Soul has them.
    ys=np.array([J('l-upper-leg')[1]-3,J('l-upper-leg')[1],J('neck')[1],J('neck')[1]+3]); yt=np.array([.9-3*s,.9,1.425,1.425+3*s]); zs=[J(n) for n in ['l-upper-leg','spine-3','spine-1','neck']]; zy=[a[1] for a in zs]; zz=[a[2] for a in zs]
    def torso(p):
        o=np.empty_like(p); o[:,0]=p[:,0]*s*(1-(1-P.get('tx',.95 if P['sex']=='female' else .9))*sm(4 if P['sex']=='male' else 3,2 if P['sex']=='male' else 1,abs(p[:,1]-J('spine-1')[1]))); o[:,1]=np.interp(p[:,1],ys,yt); mz=np.interp(p[:,1],zy,zz); tz=np.interp(o[:,1],[.9,1.19,1.38,1.425],[-.004,-.016,-.016,-.018]); o[:,2]=(p[:,2]-mz)*s+tz; return o
    F['torso']=torso
    def head(p):
        o=(p-np.array([0,eye[1],eye[2]]))*sh+np.array([0,1.611,.0806]); return o
    F['head']=head; hb=head(J('head')[None])[0]
    F['neck']=lambda p: segment(p,J('neck'),J('head'),[0,1.425,-.018],hb,s)
    def frame(f,ac): f=f/np.linalg.norm(f); ac=ac-(ac@f)*f; ac/=np.linalg.norm(ac); return np.array([f,ac,np.cross(f,ac)])
    for S_,m in (('L',1),('R',-1)):
        l='l-' if S_=='L' else 'r-'; at=lambda n,l=l:J(l+n); T=lambda n,S_=S_:REST[B[n+S_]]
        F['collar'+S_]=lambda p,at=at,T=T: segment(p,at('clavicle'),at('shoulder'),T('collar')*[.8,1,1],T('arm'),s)
        F['arm'+S_]=lambda p,at=at,T=T: segment(p,at('shoulder'),at('elbow'),T('arm'),T('forearm'),s*P.get('arm',1))
        # The hand has its own frame: fingers along the arm, thumb forward.
        onh=lambda a,z,n,m=m: np.array([(REST[B['handL']][0]+ARM[0]*a+ARM[1]*n)*m, REST[B['handL']][1]+ARM[1]*a-ARM[0]*n, REST[B['handL']][2]+z])
        h=at('hand'); src=frame(at('finger-3-1')-h,at('finger-2-1')-at('finger-5-1')); dst=frame(np.array([ARM[0]*m,ARM[1],0]),np.array([0,0,1.])); H=dst.T@src; hs=.09/np.linalg.norm(at('finger-3-1')-h); ha=P.get('hand',.96)*hs*1.0
        # Bones of the hand line up along z the way Soul's do.
        FI=R['F']; k3=(at('finger-3-1')-h)@H.T
        F['hand'+S_]=lambda p,h=h,H=H,hs=hs,T=T: (p-h)@H.T*hs+T('hand')
        F['forearm'+S_]=lambda p,at=at,T=T: segment(p,at('elbow'),at('hand'),T('forearm'),T('hand'),s)
        for i,(ac,fr,le,th) in enumerate([q[:4] for q in FI]):
            q=[at(f'finger-{i+2}-{j}') for j in (1,2,3,4)]; L=np.cumsum([0]+[np.linalg.norm(q[j+1]-q[j]) for j in range(3)]); L=L/L[-1]; t=[onh(fr+le*L[j],ac*(1+.13*L[j]),-.002+.02*L[j]**2) for j in range(4)]
            for j in range(3): F[f'finger{i+2}-{j+1}{S_}']=lambda p,a=q[j],b=q[j+1],A=t[j],B_=t[j+1],H=H,hs=hs: segment(p,a,b,A,B_,hs*.95,H)
        q=[at(f'finger-1-{j}') for j in (1,2,3,4)]; t=[onh(.024,.024,.008),onh(.05,.046,.012),onh(.074,.0615,.015),onh(.097,.071,.018)]
        for j in range(3): F[f'finger1-{j+1}{S_}']=lambda p,a=q[j],b=q[j+1],A=t[j],B_=t[j+1],H=H,hs=hs: segment(p,a,b,A,B_,hs*.95,H)
        F['thigh'+S_]=lambda p,at=at,T=T: segment(p,at('upper-leg'),at('knee'),T('thigh'),T('shin'),s*P.get('leg',1))
        F['shin'+S_]=lambda p,at=at,T=T: segment(p,at('knee'),at('ankle'),T('shin'),T('foot'),s*P.get('leg',1))
        a=at('ankle'); floor=X[body][:,1].min(); d=at('foot-2')-a; ang=np.arctan2(d[0],d[2])-m*.07; c,si=np.cos(ang),np.sin(ang); Q=np.array([[c,0,-si],[0,1,0],[si,0,c]])
        F['foot'+S_]=lambda p,a=a,Q=Q,T=T,floor=floor: ((p-a)@Q.T)*[s,.085/(a[1]-floor),s*.97]+T('foot')
    Y=np.zeros_like(X); tot=np.zeros(len(X))
    for k,a in w.items():
        i=np.nonzero(a*used)[0]; Y[i]+=a[i,None]*F[k](X[i]); tot[i]+=a[i]
    bad=np.nonzero(used&(tot<.5))[0]; Y[used&(tot>0)]/=tot[used&(tot>0),None]
    Y=(Y+0)
    return Y

# What's under the clothes is only a smooth form: no detail on the chest or between the legs.
plain=lambda v: sm(1.33,1.29,v[:,1])*sm(.80,.86,v[:,1])*(np.abs(v[:,0])<.24)*(v[:,2]>-.02)
def mesh(Y,g,smooth):
    f=tri(g); u,inv=np.unique(f,return_inverse=True); f=inv.reshape(-1,3); v=Y[u]
    A=igl.adjacency_matrix(f.astype(np.int64)); A=sp.diags(1/np.asarray(A.sum(1)).ravel())@A; k=smooth(v)[:,None]
    for _ in range(40): v=v+k*(A@v-v)*.5
    v,f=igl.loop(v,f.astype(np.int64)); return np.asarray(v,np.float64),np.asarray(f,np.int64)
under=lambda Y: mesh(Y,'helper-tights',lambda v:plain(v)*(v[:,1]>1.1)*.45)
race={'african':.5,'caucasian':.25,'asian':.25}
she=lambda **k: posed(dict(sex='female',race=race,weight=.47,muscle=.5,cup=.45,firm=.65,**{})|k)
he=lambda **k: posed(dict(sex='male',race=race,weight=.47,muscle=.55)|k)
both=lambda **k: (she(**k)+he(**k))/2
base=both()
two=lambda *n: {f'{a}/{s}-{b}':v for a,b,v in n for s in 'lr'}
ex=lambda **e: both(extra={k:v for k,v in e['of'].items()})
SHAPES={
 'curvy': (she()-he())/2,                     # half the way from a man to a woman
 'heavy': both(weight=1.0,ideal=.2)-base, 'thin': both(weight=.12)-base, 'strong': both(muscle=1.0)-base,
 'hips': ex(of={'hip/hip-scale-horiz-incr':.75,'hip/hip-scale-depth-incr':.25})-base, 'nohips': ex(of={'hip/hip-scale-horiz-decr':.6})-base,
 'waist': ex(of={'torso/measure-waist-circ-incr':.55})-base, 'nowaist': ex(of={'torso/measure-waist-circ-decr':.6,'stomach/stomach-tone-incr':.5})-base,
 'seat': ex(of={'buttocks/buttocks-volume-incr':1.0})-base, 'noseat': ex(of={'buttocks/buttocks-volume-decr':.7})-base,
 'thighs': ex(of=two(('legs','upperleg-fat-incr',1.0)))-base, 'nothighs': ex(of=two(('legs','upperleg-fat-decr',.8)))-base,
 'calves': ex(of=two(('legs','lowerleg-fat-incr',.9)))-base, 'nocalves': ex(of=two(('legs','lowerleg-fat-decr',.8)))-base,
 'arms': ex(of=two(('arms','upperarm-fat-incr',.9),('arms','lowerarm-fat-incr',.7)))-base, 'noarms': ex(of=two(('arms','upperarm-fat-decr',.8),('arms','lowerarm-fat-decr',.7)))-base,
 'chest': she(cup=.95)-she(), 'nochest': she(cup=.05)-she(),
}
# Distances, in steps of a twentieth of a millimetre, nothing further than ten centimetres.
lo=np.array([-.012,-.03,-.2]); c=.006; n=np.ceil((np.array([.62,1.56,.24])-lo)/c).astype(int)+1; at=np.stack(np.meshgrid(*[lo[i]+np.arange(n[i])*c for i in range(3)],indexing='ij'),-1).reshape(-1,3); grids=[]
for v,f in (mesh(base,'body',plain),under(base)):
    d=np.asarray(igl.signed_distance(at,v,f,igl.SIGNED_DISTANCE_TYPE_FAST_WINDING_NUMBER)[0]).reshape(n); grids.append(np.round(np.clip(d,-.1,.1)/.00005).astype(np.int16))
raw=b''.join(np.diff(g,axis=2,prepend=0).astype(np.int16).tobytes() for g in grids); packed=zlib.compress(raw,9)[2:-4]
open(os.path.join(HERE,'person.bin'),'wb').write(struct.pack('<4f3i',*lo,c,*[int(q) for q in n])+packed); print('person.bin',len(packed))
# How the smooth form moves, on a grid of 2.5 cm, the same on both sides.
v0,_=under(base); q0=v0*[1,1,1]; side=np.where(v0[:,0]<0,-1.,1.); q0[:,0]=np.abs(q0[:,0]); tree=cKDTree(q0)
lo=np.array([0,0,-.25]); c=.025; n=np.array([24,59,24]); at=np.stack(np.meshgrid(*[lo[i]+np.arange(n[i])*c for i in range(3)],indexing='ij'),-1).reshape(-1,3); far,near=tree.query(at,k=48)
wide=np.maximum(.012,far[:,:1]*.55); w=np.exp(-((far-far[:,:1])/wide)**2*1.0-(far/.05)**2*0); w/=w.sum(1,keepdims=True); keep=(1-sm(.07,.12,far[:,0]))[:,None]
out=[]; size=[]
for k,d in SHAPES.items():
    v1,_=under(base+d); m=(v1-v0); m[:,0]*=side; g=(m[near]*w[...,None]).sum(1)*keep; g[at[:,0]<.001,0]=0; y=at[:,1]; along=(at[:,0]-.163)*ARM[0]+(y-1.372)*ARM[1]; g*=(sm(.07,.16,y)*(1-sm(1.40,1.455,y))*(1-sm(.44,.5,along)*(at[:,0]>.4)))[:,None]
    big=np.abs(g).max(); size.append(big); out.append(np.round(g/big*127).astype(np.int8)); print(k,round(float(big)*1000,1),'mm')
raw=b''.join(o.reshape(*n,3).transpose(3,0,1,2).tobytes() for o in out); head=json.dumps({'names':list(SHAPES),'size':[float(np.float32(s)) for s in size],'lo':lo.tolist(),'cell':c,'n':n.tolist()}).encode()
open(os.path.join(HERE,'bends.bin'),'wb').write(struct.pack('<i',len(head))+head+raw); print('bends.bin',len(raw),'packed',len(zlib.compress(raw,9)))
