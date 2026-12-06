"""Runtime skeleton: names/parents (by name from 001.ymx) for the 168-bone runtime order."""
import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from skel import *
RN=168
RHASH=list(u32(0xaa5ccb30,RN))
_h2n={bone_hash(n):n for n in NAME}
RNAME=[_h2n.get(h,'?%08x'%h) for h in RHASH]
_par={b.name:(NAME[b.parent] if b.parent>=0 else None) for b in BONES}
RIDX={n:i for i,n in enumerate(RNAME)}
RPARENT=[RIDX.get(_par.get(n),-1) if n in _par else -2 for n in RNAME]
def rmats(g): return mats(g,RN)
def rlocals(W,parent=RPARENT):
    L=np.empty_like(W)
    for i,p in enumerate(parent):
        L[i]=W[i] if p<0 else W[i]@np.linalg.inv(W[p])
    return L
if __name__=='__main__':
    print([ (i,n) for i,n in enumerate(RNAME) if n.startswith('?')], RNAME[:5], RPARENT[:12])
    for who,world,bindl in (('A',0xaa548670,0xaa5daff0),('B',0xaa9a8650,0xaaa6e9b0)):
        W=rmats(world); BL=rmats(bindl); L=rlocals(W)
        ok=[i for i in range(RN) if RPARENT[i]>=0]
        d=np.linalg.norm(L[ok,3,:3]-BL[ok,3,:3],axis=1)
        print(who,'local T vs runtime bind-local T (cm): median %.4f p90 %.4f max %.4f (%s)'%(np.median(d),np.percentile(d,90),d.max(),RNAME[ok[int(d.argmax())]]))
        det=[np.linalg.det(L[i,:3,:3]) for i in ok]; print('  det range',min(det),max(det))
        big=[(RNAME[i],round(float(x),2)) for i,x in zip(ok,d) if x>0.05]; print('  T mismatches >0.05cm:',big[:40])
