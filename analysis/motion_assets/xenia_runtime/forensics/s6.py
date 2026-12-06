from dump import *
import sys
w=np.frombuffer(blob,dtype='>u4')
def find(val): return [o2g(int(i)*4) for i in np.flatnonzero(w==val)]
def hexd(a,n=0x40):
    v=u32(a,n//4)
    for i in range(0,len(v),8): print('  %08x: '%(a+i*4)+' '.join('%08x'%x for x in v[i:i+8]))
for inst in (0xaccec090,0xacf98890,0xacfa23d0):
    print('inst %08x'%inst); hexd(inst,0x40)
    for r in find(inst):
        print(' ref at %08x'%r)
        base=r-0xc
        v=u32(base,0x110//4)
        if v: print('   base %08x: +0=%08x +10=%08x +28=%08x +e8=%08x +f8=%08x +fc=%08x'%(base,v[0],v[4],v[10],v[0xe8//4],v[0xf8//4],v[0xfc//4]))
