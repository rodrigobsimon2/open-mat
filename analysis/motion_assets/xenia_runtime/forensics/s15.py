import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from match import *
a=np.frombuffer(blob,dtype='>f4'); w=a[:len(a)//4*4].reshape(-1,4).astype('f8')
for who,world in (('A',0xaa548670),('B',0xaa9a8650)):
    T=target(world)
    for bn in ('Bip L UpperArm','Bip R Forearm','Bip L Thigh','Bip Head'):
        for conv in (0,1):
            q=T[bone_hash(bn)][conv]
            with np.errstate(all='ignore'):
                d=np.abs(w@q); n=(w*w).sum(1)
                hit=np.flatnonzero((d>0.99999)&(np.abs(n-1)<1e-3))
            print(who,bn,'conv',conv,np.round(q,4),'hits:',' '.join('%08x'%o2g(int(i)*16) for i in hit[:20]))
