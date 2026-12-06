"""Ragdoll bodies (jsonl) -> game-convention local rotations of the 23 core bones."""
import sys,os,json,itertools
sys.path.insert(0,os.path.dirname(__file__))
from match import *
from tools.ycx_reader import CORE_BONE_NAMES
CORE=list(CORE_BONE_NAMES)
def core_parent(n):
    p=_par_name(n)
    while p is not None and p not in CORE: p=_par_name(p)
    return p
def _par_name(n):
    i=RIDX[n]; p=RPARENT[i]; return RNAME[p] if p>=0 else None
CP={n:core_parent(n) for n in CORE}
ROTS=[]
for perm in itertools.permutations(range(3)):
    for s in itertools.product((1,-1),repeat=3):
        M=np.zeros((3,3)); 
        for i,(p,sg) in enumerate(zip(perm,s)): M[i,p]=sg
        if np.linalg.det(M)>0: ROTS.append(M)
def game_bind_locals():
    W=rmats(0xaa6159c0)  # bind world? use bind-local chain instead
    BL=rmats(0xaa5daff0); Wb=np.empty_like(BL)
    for i,p in enumerate(RPARENT): Wb[i]=BL[i] if p<0 else BL[i]@Wb[p]
    out={}
    for n in CORE:
        if CP[n]: out[n]=(Wb[RIDX[n]]@np.linalg.inv(Wb[RIDX[CP[n]]]))[:3,:3].T   # column convention
    return out
def hk_locals(bodies):
    R={b['name'].replace('Ragdoll_',''):np.array(b['rotation']).reshape(3,3).T for b in bodies}
    return {n:R[CP[n]].T@R[n] for n in CORE if CP[n] and n in R and CP[n] in R}
def instances(sample):
    live=sorted(sample['bodies'],key=lambda b:b['at']); groups=[]
    for b in live:
        if groups and b['at']-groups[-1][-1]['at']<0x1000 and b['name'] not in {x['name'] for x in groups[-1]}: groups[-1].append(b)
        else: groups.append([b])
    return [g for g in groups if len(g)>=25]
if __name__=='__main__':
    print(CP)
    L=[json.loads(l) for l in open(D+'poses.jsonl')]
    inst=instances(L[0]); print(len(inst),[hex(g[0]['at']) for g in inst])
    tmpl=[g for g in inst if abs({b['name']:b for b in g}['Ragdoll_Bip Pelvis']['position'][2]-0.916)<0.01][0]
    H=hk_locals(tmpl); Gb=game_bind_locals()
    for k,F in enumerate(ROTS):
        for mode in (0,1):
            errs=[rot_angle(F.T@(H[n] if mode==0 else H[n].T)@F,Gb[n]) for n in H]
            if max(errs)<5: print('F#%d mode %d max err %.3f deg'%(k,mode,max(errs)),F.tolist())
    allr=sorted((max(rot_angle(F.T@(H[n] if m==0 else H[n].T)@F,Gb[n]) for n in H),k,m) for k,F in enumerate(ROTS) for m in (0,1))
    print(allr[:4])
    k,m=allr[0][1:]; F=ROTS[k]
    print({n.replace('Bip ',''):round(rot_angle(F.T@(H[n] if m==0 else H[n].T)@F,Gb[n]),2) for n in H})
