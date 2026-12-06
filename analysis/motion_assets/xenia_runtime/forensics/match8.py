"""Best decoded clip+frame for the RAGDOLL RESULT of jsonl samples (in-fight)."""
import sys,os,json
sys.path.insert(0,os.path.dirname(__file__))
from rag import *
from match5 import track
F=ROTS[4]
def targets(g):
    H=hk_locals(g); return {n:q_of(F.T@H[n]@F) for n in H}
def prep():
    clips=all_clips(); names=[n for n in CORE if CP[n]]; hs=[bone_hash(n) for n in names]; P=[]
    for name,(dur,tr) in clips.items():
        if dur>3000 or dur<0 or any(h not in tr for h in hs): continue
        try: P.append((name,dur,np.stack([track(tr[h],dur) for h in hs],1)))   # frames x bones x 4
        except Exception: pass
    return names,P
if __name__=='__main__':
    L=[json.loads(l) for l in open(D+'poses.jsonl')]
    names,P=prep(); print('clips',len(P))
    allres=[]
    for si in (2,10,25,40,60,80,100,120):
        inst=[g for g in instances(L[si]) if abs({b['name']:b for b in g}['Ragdoll_Bip Pelvis']['position'][2]-0.916)>0.02 or abs({b['name']:b for b in g}['Ragdoll_Bip Pelvis']['position'][0])>0.02]
        for g in inst:
            T=targets(g)
            if len(T)<len(names): continue
            TQ=np.stack([T[n] for n in names])
            best=(1e9,)
            for name,dur,Q in P:
                E=np.degrees(2*np.arccos(np.clip(np.abs((Q*TQ[None]).sum(2)),0,1))); m=E.mean(1); f=int(m.argmin())
                if m[f]<best[0]: best=(float(m[f]),name,f,dur,E[f])
            pel={b['name']:b for b in g}['Ragdoll_Bip Pelvis']['position']
            print('sample %d inst %08x pelvis %s: best mean %.2f deg  median %.2f  %s f=%d/%d'%(si,g[0]['at'],np.round(pel,2),best[0],np.median(best[4]),best[1],best[2],best[3]))
            print('     ',' '.join('%s=%.1f'%(n.replace('Bip ',''),e) for n,e in zip(names,best[4])))
            allres.append(best[4])
    A=np.array(allres); print('per-bone median residual over all:',' '.join('%s=%.1f'%(n.replace('Bip ',''),e) for n,e in zip(names,np.median(A,0))))
