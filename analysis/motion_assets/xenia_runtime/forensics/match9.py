"""Correct instance grouping (hkaRagdollInstance body arrays) -> clip match + overlap stats."""
import sys,os,json,collections
sys.path.insert(0,os.path.dirname(__file__))
from rag import *
from match8 import prep,F
def arr(inst):
    p,n=u32(inst+8,2); return list(u32(p,n))
INST={'A':arr(0xaccec090),'B':arr(0xacf98890),'ref':arr(0xacfa23d0)}
def pick(sample,who):
    by={b['at']:b for b in sample['bodies']}
    return [by[a] for a in INST[who] if a in by]
if __name__=='__main__':
    L=[json.loads(l) for l in open(D+'poses.jsonl')]
    print('samples',len(L),'bodies present per sample (A,B):',collections.Counter((len(pick(s,'A')),len(pick(s,'B'))) for s in L))
    names,P=prep(); use=[i for i,n in enumerate(names) if n not in ('Bip Pelvis','Bip Spine')]
    rows=[]; per=[]
    for si in range(1,len(L),5):
        out=[]
        for who in ('A','B'):
            g=pick(L[si],who)
            if len(g)<27: continue
            H=hk_locals(g); TQ=np.stack([q_of(F.T@H[n]@F) for n in names]); best=(1e9,)
            for name,dur,Q in P:
                E=np.degrees(2*np.arccos(np.clip(np.abs((Q*TQ[None]).sum(2)),0,1))); m=E[:,use].mean(1); f=int(m.argmin())
                if m[f]<best[0]: best=(float(m[f]),name,f,dur,E[f])
            out.append((who,best)); per.append(best[4]); rows.append(best[0])
        pa={b['name']:b for b in pick(L[si],'A')}; pb={b['name']:b for b in pick(L[si],'B')}
        dist=np.linalg.norm(np.array(pa['Ragdoll_Bip Pelvis']['position'])-np.array(pb['Ragdoll_Bip Pelvis']['position'])) if pa and pb else -1
        print('s%3d dist %.2f m | '%(si,dist)+' | '.join('%s %.1f (max %.0f %s) %s f=%d/%d'%(w,b[0],b[4][use].max(),names[use[int(b[4][use].argmax())]].replace('Bip ',''),b[1],b[2],b[3]) for w,b in out))
    A=np.array(per); print('n=%d fighter-samples; mean residual median %.2f'%(len(per),np.median(rows)))
    print('per-bone median / p90 residual deg:',' '.join('%s=%.1f/%.0f'%(n.replace('Bip ',''),np.median(A[:,i]),np.percentile(A[:,i],90)) for i,n in enumerate(names) if i in use))
