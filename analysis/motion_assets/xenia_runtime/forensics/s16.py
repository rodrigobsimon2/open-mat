import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from match import *
for n,a in (('Bip L Thigh',0xaa85ef30),('Bip Head',0xaa85f2f0),('Bip L UpperArm',0xaa85f390),('Bip R Forearm',0xaa85f520)):
    print(n,RIDX[n],hex(a),hex(a-0xaa85ef30))
base=0xaa85ef30-4*0x20   # guess stride 0x20? print raw
v=f32(0xaa85ee90,8*24).reshape(-1,8)
for i,r in enumerate(v): print('%08x'%(0xaa85ee90+i*32),np.round(r,3))
def hexd(a,n):
    v=u32(a,n//4)
    for i in range(0,len(v),8): print('  %08x: '%(a+i*4)+' '.join('%08x'%x for x in v[i:i+8]))
hexd(0xaa85ee00,0x90)
w=np.frombuffer(blob,dtype='>u4')
for cand in range(0xaa85ee00,0xaa85ef40,16):
    r=[o2g(int(i)*4) for i in np.flatnonzero(w==cand)]
    if r: print('ptr to %08x at'%cand,' '.join('%08x'%x for x in r[:8]))
