import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from match import *
mem=pickle.load(open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/memclips.pkl','rb'))
T=target(0xaa548670); conv=0
from tools.ycx_reader import CORE_BONE_NAMES
core={bone_hash(n) for n in CORE_BONE_NAMES}-{bone_hash('Bip')}
T={h:v for h,v in T.items() if h in core}
Tfull=target(0xaa548670)
skip=set()
res=[]
for g,(dur,tr) in mem.items():
    keys={h:[K(f,q) for f,q in v] for h,v in tr.items() if h in T and h not in skip}
    if len(keys)<18 or dur>5000: continue
    step=max(1,dur//30); best=(1e9,0)
    for f in list(range(0,dur+1,step))+[dur]:
        try: e=np.mean([ang(np.array(sample_rotation(k,f)),T[h][conv]) for h,k in keys.items()])
        except Exception: break
        if e<best[0]: best=(e,f)
    res.append((best[0],best[1],g,dur,len(keys)))
res.sort()
out=[]
for e,f,g,dur,n in res[:25]:
    tr=mem[g][1]; keys={h:[K(a,b) for a,b in v] for h,v in tr.items() if h in T and h not in skip}
    best=min((np.mean([ang(np.array(sample_rotation(k,ff)),T[h][conv]) for h,k in keys.items()]),ff) for ff in range(dur+1))
    out.append((best[0],best[1],g,dur,n))
out.sort()
for r in out[:10]: print('%.3f f=%d clip@%08x dur=%d n=%d'%r)
e,f,g,dur,n=out[0]
rows=[(ang(np.array(sample_rotation([K(a,b) for a,b in v],f)),T[h][conv]),RNAME[RHASH.index(h)]) for h,v in mem[g][1].items() if h in Tfull for T in [Tfull]]
print(' '.join('%s=%.2f'%(b.replace('Bip ',''),a) for a,b in sorted(rows,reverse=True)))
