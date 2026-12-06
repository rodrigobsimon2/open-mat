import sys,os,collections
sys.path.insert(0,os.path.dirname(__file__))
from dump import *
W=0xacd2a760
v=u32(W,0x400//4)
print('world vt %08x'%v[0])
for i,x in enumerate(v):
    if 0xa8000000<=x<0xb4000000:
        t=u32(x,1)
        if t and 0x82000000<=t[0]<0x83400000: print(' +%03x -> %08x vt=%08x'%(i*4,x,t[0]))
def hexd(a,n):
    v=u32(a,n//4)
    for i in range(0,len(v),8): print('  %08x: '%(a+i*4)+' '.join('%08x'%x for x in v[i:i+8]))
print('gravity',f32(W+0x10,4))
hexd(0xacd77680,0x140)
# active islands
p,n=u32(W+0x28,2); print('active islands',n); 
for isl in u32(p,n)[:10]:
    iv=u32(isl,0x60//4); print('  island %08x'%isl,' '.join('%08x'%x for x in iv[:24]))
p2,n2=u32(W+0x34,2); print('inactive islands',n2)
