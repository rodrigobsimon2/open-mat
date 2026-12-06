"""Q3 chain: decoded clip -> core pose (=fc) -> ragdoll (f8), per dump; Q4 stress via pointer."""
import sys,os,pickle
sys.path.insert(0,os.path.dirname(__file__))
os.chdir('/home/rodrigosimon/open-mat')
from s3d import *
from match import all_clips,bone_hash
from match5 import track
if __name__=='__main__':
    clips=all_clips(); names=[n for n in CORE if n!='Bip']; hs=[bone_hash('Bip '+n) for n in names]; P=[]
    for name,(dur,tr) in clips.items():
        if dur>3000 or dur<0 or any(h not in tr for h in hs): continue
        try: P.append((name,dur,np.stack([track(tr[h],dur) for h in hs],1)))
        except Exception: pass
    print('clips',len(P)); out=[]; allE=[]; stress={}
    for i in range(14):
        d=Dump(S3+'heap_%02d.bin'%i); line=[]
        for who in 'AB':
            c,Pz=read(d,who); TQ=np.stack([c[CORE.index(n),:4] for n in names]); best=(1e9,)
            for name,dur,Q in P:
                E=np.degrees(2*np.arccos(np.clip(np.abs((Q*TQ[None]).sum(2)),0,1))); m=E.mean(1); f=int(m.argmin())
                if m[f]<best[0]: best=(float(m[f]),name,f,dur,E[f])
            L8=locals_world(Pz['f8'][:,:4]); Lc={n:qmat(c[CORE.index(n),:4]) for n in PAR}
            rag=np.array([rotdeg(Lc[n],L8[n]) for n in names])
            line.append('%s %s f=%d/%d clip->core mean %.2f max %.1f(%s) | core->ragdoll mean %.1f max %.0f(%s)'%(who,best[1],best[2],best[3],best[0],best[4].max(),names[int(best[4].argmax())],rag.mean(),rag.max(),names[int(rag.argmax())]))
            allE.append(best[4]); out.append((i,who,best[1],best[2],best[0]))
            obj=FIGHT[who][0]; sp=d.u32(obj+0xbb6c); stress[(i,who)]=d.f(sp,27)
        print('dump %02d: '%i+'\n         '.join(line))
    A=np.array(allE); print('clip->core per-bone median/max deg over %d:'%len(A),' '.join('%s=%.1f/%.0f'%(n,np.median(A[:,j]),A[:,j].max()) for j,n in enumerate(names)))
    pickle.dump((out,stress),open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/s3f.pkl','wb'))
    S=np.array(list(stress.values())); from s3 import BODY
    print('stress (27 floats via pointer at +0xbb6c) per body median / p90 / max:')
    print(' '.join('%s=%.2f/%.2f/%.1f'%(BODY[j],np.median(S[:,j]),np.percentile(S[:,j],90),S[:,j].max()) for j in range(27)))
