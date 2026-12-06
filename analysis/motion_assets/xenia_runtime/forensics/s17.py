import sys,os,re,struct
sys.path.insert(0,os.path.dirname(__file__))
from dump import *
offs=[o2g(m.start()) for m in re.finditer(b'YANM',blob)]
cand={}
for o in offs:
    for d in (0,8,-8,-16,-0x20): cand[o+d]=(o,d)
w=np.frombuffer(blob,dtype='>u4')
hit=np.flatnonzero(np.isin(w,np.array(list(cand),dtype=np.uint32)))
print('pointers to clips:',len(hit))
import collections
byd=collections.Counter(cand[int(w[i])][1] for i in hit); print(byd)
rows=[(o2g(int(i)*4),int(w[i])) for i in hit]
# those located in fighter A / B object neighbourhoods
for lo,hi,l in ((0xaa800000,0xaa8a8000,'A'),(0xaac50000,0xaad00000,'B')):
    sel=[r for r in rows if lo<=r[0]<hi]
    print(l,len(sel))
    for at,val in sel[:40]:
        v=u32(at-16,12); f=f32(at-16,12)
        print('  at %08x -> %08x (yanm@%08x%+d) ctx: %s'%(at,val,cand[val][0],cand[val][1],' '.join('%08x'%x for x in v)))
import collections
pg=collections.Counter(r[0]>>12 for r in rows)
print(sorted((hex(k<<12),v) for k,v in pg.items()))
for at,val in rows:
    if cand[val][1] in (0,8) :
        v=u32(at-24,16)
        print('  at %08x -> yanm@%08x%+d ctx: %s'%(at,cand[val][0],cand[val][1],' '.join('%08x'%x for x in v)))
