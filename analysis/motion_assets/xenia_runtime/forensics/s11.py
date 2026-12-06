import sys; sys.path.insert(0,'/home/rodrigosimon/open-mat')
from dump import *
def hexd(a,n=0x40):
    v=u32(a,n//4)
    for i in range(0,len(v),8): print('  %08x: '%(a+i*4)+' '.join('%08x'%x for x in v[i:i+8]))
for a in [int(x,16) for x in sys.argv[1:]]:
    print('---'); hexd(a-0x40,0x140)
