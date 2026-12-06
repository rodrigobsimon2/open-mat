"""overlap_of_capture.py statistics with instances taken from the hkaRagdollInstance body arrays."""
import sys,os,json
sys.path.insert(0,os.path.dirname(__file__))
from dump import *
src=open(D+'overlap_of_capture.py').read()
exec(src[:src.index("L=[json.loads")])       # caps, segd, world from the project's script
def arr(inst):
    p,n=u32(inst+8,2); return list(u32(p,n))
INST={'A':arr(0xaccec090),'B':arr(0xacf98890)}
L=[json.loads(l) for l in open(D+'poses.jsonl')]
def overlap(A,B):
    WA={n:world(b) for n,b in A.items()}; WB={n:world(b) for n,b in B.items()}; tot=0; worst=(0,'')
    for na,ca in WA.items():
        for nb,cb in WB.items():
            dep=max((r1+r2-segd(a1,b1,a2,b2) for a1,b1,r1 in ca for a2,b2,r2 in cb),default=0)
            if dep>0:
                tot+=dep
                if dep>worst[0]: worst=(dep,na[12:]+'/'+nb[12:])
    return tot*100,worst[0]*100,worst[1]
rows=[]
for s in L:
    by={b['at']:b for b in s['bodies']}
    A={by[a]['name']:by[a] for a in INST['A']}; B={by[a]['name']:by[a] for a in INST['B']}
    d=np.linalg.norm(np.array(A['Ragdoll_Bip Pelvis']['position'])-np.array(B['Ragdoll_Bip Pelvis']['position']))
    hh=lambda X: 100*np.linalg.norm(np.array(X['Ragdoll_Bip L Hand']['position'])-np.array(X['Ragdoll_Bip R Hand']['position']))
    rows.append((d,)+overlap(A,B)+(hh(A),hh(B)))
if __name__=='__main__':
    print('caps bodies:',len(caps),'| names missing caps:',[n for n in A if n not in caps])
    eng=[r for r in rows if r[0]<1.2]
    for label,R in (('all',rows),('pelvis dist<1.2m',eng),('dist<0.6m',[r for r in rows if r[0]<0.6])):
        ov=np.array([r[1] for r in R]); w=np.array([r[2] for r in R])
        print('%s n=%d: summed overlap cm median %.1f p90 %.1f max %.1f | deepest pair median %.1f p90 %.1f max %.1f | min hand-hand A %.1f B %.1f cm'%(label,len(R),np.median(ov),np.percentile(ov,90),ov.max(),np.median(w),np.percentile(w,90),w.max(),min(r[4] for r in R),min(r[5] for r in R)))
    import collections
    print('deepest pair names:',collections.Counter(r[3] for r in eng).most_common(8))
    print('hand-hand <=10cm samples: A %d B %d of %d'%(sum(r[4]<=10 for r in rows),sum(r[5]<=10 for r in rows),len(rows)))
