"""Per-limb-group best match over all catalog + in-memory clips, every frame (vectorised nlerp)."""
import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from match import *
G={'legs':['Bip L Thigh','Bip L Calf','Bip L Foot','Bip R Thigh','Bip R Calf','Bip R Foot'],
   'spine':['Bip Spine','Bip Spine1','Bip Spine2','Bip Neck','Bip Head'],
   'armL':['Bip L Clavicle','Bip L UpperArm','Bip L Forearm','Bip L Hand'],
   'armR':['Bip R Clavicle','Bip R UpperArm','Bip R Forearm','Bip R Hand'],
   'all':['Bip L Thigh','Bip L Calf','Bip L Foot','Bip R Thigh','Bip R Calf','Bip R Foot','Bip Spine','Bip Spine1','Bip Spine2','Bip Neck','Bip Head','Bip L Clavicle','Bip L UpperArm','Bip L Forearm','Bip L Hand','Bip R Clavicle','Bip R UpperArm','Bip R Forearm','Bip R Hand']}
def track(keys,dur):
    f=np.array([k[0] for k in keys],float); q=np.array([k[1] for k in keys],float)
    for i in range(1,len(q)):
        if q[i]@q[i-1]<0: q[i]=-q[i]
    x=np.arange(dur+1)
    out=np.stack([np.interp(x,f,q[:,c]) for c in range(4)],1)
    return out/np.linalg.norm(out,axis=1,keepdims=True)
def run(world):
    T=target(world)
    clips=dict(all_clips())
    mem=pickle.load(open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/memclips.pkl','rb'))
    clips.update({'mem@%08x'%g:v for g,v in mem.items()})
    names=G['all']; hs=[bone_hash(n) for n in names]
    best={g:(1e9,) for g in G}
    for name,(dur,tr) in clips.items():
        if dur>4000 or dur<0 or any(h not in tr for h in hs): continue
        try: E=np.stack([np.degrees(2*np.arccos(np.clip(np.abs(track(tr[h],dur)@T[h][0]),0,1))) for h in hs],1)
        except Exception: continue
        for g,bn in G.items():
            idx=[names.index(b) for b in bn]; m=E[:,idx].max(1); f=int(m.argmin())
            if m[f]<best[g][0]: best[g]=(float(m[f]),name,f,dur,{b.replace('Bip ',''):round(float(E[f,names.index(b)]),2) for b in bn})
    for g,b in best.items(): print(g,'best max-residual %.2f deg'%b[0],b[1:])
if __name__=='__main__': run(0xaa548670)
