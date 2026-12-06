import sys; sys.path.insert(0,'/home/rodrigosimon/open-mat')
from dump import *
np.set_printoptions(suppress=True,linewidth=220,precision=3)
arr=[l.split() for l in open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/mat.txt') if l.startswith('4x4') and 'n=168' in l]
for l in arr:
    g=int(l[1],16); M=f32(g,16*168).reshape(168,4,4)
    print('%08x'%g,l[3],l[4],l[5],'| pelvis(3) T',M[3,3,:3],'R0',M[3,0,:3],'| b0 T',M[0,3,:3],'| b20 T',M[20,3,:3],'prevhdr',' '.join('%08x'%x for x in u32(g-16,4)))
