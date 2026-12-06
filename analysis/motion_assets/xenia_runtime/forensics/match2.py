import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from match import *
def run(world,label):
    T=target(world); clips=all_clips(); conv=0
    ph=[bone_hash(n) for n in ['Bip L Thigh','Bip R Thigh','Bip Spine','Bip L UpperArm','Bip R UpperArm','Bip L Forearm']]
    coarse=[]
    for name,(dur,tr) in clips.items():
        ks={h:[K(f,q) for f,q in tr[h]] for h in ph if h in tr}
        if len(ks)<4: continue
        step=max(1,dur//40); best=1e9
        for f in range(0,dur+1,step):
            e=np.mean([ang(np.array(sample_rotation(k,f)),T[h][conv]) for h,k in ks.items()])
            best=min(best,e)
        coarse.append((best,name))
    coarse.sort(); res=[]
    for _,name in coarse[:40]:
        dur,tr=clips[name]; keys={h:[K(f,q) for f,q in v] for h,v in tr.items() if h in T and RNAME[RHASH.index(h)]!='Bip'}
        best=(1e9,0)
        for f in range(dur+1):
            e=np.mean([ang(np.array(sample_rotation(k,f)),T[h][conv]) for h,k in keys.items()])
            if e<best[0]: best=(e,f)
        res.append((best[0],best[1],name,dur,len(keys)))
    res.sort()
    print(label,'top (mean deg over all tracked bones, frame, clip, dur, ntracks):')
    for r in res[:8]: print('   %.2f f=%d %s dur=%d n=%d'%r)
    e,f,n,d,_=res[0]; rows=residuals(n,f,T,clips,conv)
    print('  per-bone residual deg @',n,f,':',' '.join('%s=%.2f'%(b.replace('Bip ',''),a) for a,b in sorted(rows,reverse=True)))
    return res
if __name__=='__main__':
    run(0xaa548670,'A'); run(0xaa9a8650,'B')
