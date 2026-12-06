import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from skel import *
tab=u32(0xaa5ccb34,168)
h2n={bone_hash(n):n for n in NAME}
names=[h2n.get(h,'?%08x'%h) for h in tab]
print(sum(not n.startswith('?') for n in names), names[:30])
def hexd(a,n):
    v=u32(a,n//4)
    for i in range(0,len(v),8): print('  %08x: '%(a+i*4)+' '.join('%08x'%x for x in v[i:i+8]))
hexd(0xaa5ccb34-0x140,0x140)
hexd(0xaa5ccb34+168*4,0x400)
