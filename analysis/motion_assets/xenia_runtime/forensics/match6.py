"""Match the runtime core-pose record array (0x50/bone, CORE order) against every decoded clip frame."""
import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from match import *
from match5 import track
from tools.ycx_reader import CORE_BONE_NAMES
def core_pose(base,n=23):
    v=f32(base,20*n).reshape(n,20); return v[:,:4].astype('f8'),v[:,4:7].astype('f8'),v[:,12:15].astype('f8')
def run(base,label):
    Q,P,P2=core_pose(base)
    print(label,'unit quats:',np.allclose((Q*Q).sum(1),1,atol=1e-3),'Bip pos',P[0],'pos2',P2[0])
    clips=dict(all_clips()); mem=pickle.load(open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/memclips.pkl','rb'))
    clips.update({'mem@%08x'%g:v for g,v in mem.items()})
    names=list(CORE_BONE_NAMES[2:]); hs=[bone_hash(n) for n in names]; TQ=Q[2:]
    res=[]
    for name,(dur,tr) in clips.items():
        if dur>4000 or dur<0 or sum(h in tr for h in hs)<19: continue
        try: E=np.stack([np.degrees(2*np.arccos(np.clip(np.abs(track(tr[h],dur)@TQ[i]),0,1))) if h in tr else np.zeros(dur+1) for i,h in enumerate(hs)],1)
        except Exception: continue
        m=E.mean(1); f=int(m.argmin()); res.append((float(m[f]),float(E[f].max()),name,f,dur,E[f]))
    res.sort(key=lambda r:r[0])
    for r in res[:8]: print('  mean %.3f max %.3f %s f=%d/%d'%r[:5])
    r=res[0]; print('  per-bone deg:',' '.join('%s=%.2f'%(n.replace('Bip ',''),e) for n,e in zip(names,r[5])))
    return res
if __name__=='__main__':
    run(0xaa85ee90,'A'); run(0xaacb0540,'B')
