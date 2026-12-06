import sys; sys.path.insert(0,'/home/rodrigosimon/open-mat')
from dump import *
from tools.ycx_reader import bone_hash, CORE_BONE_NAMES
w=np.frombuffer(blob,dtype='>u4')
H={bone_hash(n):n for n in CORE_BONE_NAMES}
h=bone_hash('Bip Pelvis')
hits=np.flatnonzero(w==h)
import collections
c=collections.Counter()
ex={}
for i in hits:
    ctx=w[i+1:i+200]
    nxt=[int(j)+1 for j in np.flatnonzero(np.isin(ctx,list(H)))[:2]]
    key=(tuple(nxt), int(w[i-1])>>16)
    c[key]+=1; ex.setdefault(key,[]).append(o2g(int(i)*4))
for k,v in c.most_common(): print(v,k,['%08x'%x for x in ex[k][:6]])
