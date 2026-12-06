import sys,os,collections
sys.path.insert(0,os.path.dirname(__file__))
from dump import *
def arr(inst): 
    p,n=u32(inst+8,2); return list(u32(p,n))
worlds=collections.Counter()
for label,inst in (('A',0xaccec090),('B',0xacf98890),('referee',0xacfa23d0)):
    print(label)
    for b in arr(inst):
        v=u32(b,0x130//4); info=v[0x2c//4]
        mt=rd(b+0xe8,1)[0]; worlds[v[2]]+=1
        print('  %08x %-24s world=%08x bpId=%08x filter=%08x layer=%2d sys=%5d sub=%2d nocol=%2d motionType=%d qual=%d'%(b,cstr(v[120//4]),v[2],v[0x24//4],info,info&31,info>>16,(info>>5)&31,(info>>10)&31,mt,rd(b+0x2a,1)[0]))
print(worlds)
# all Ragdoll bodies: filter/world summary by instance root
B=bodies(); c=collections.Counter()
for at,n,R,p in B:
    v=u32(at,16)
    if v[0]==0x820cef2c: c[(v[2],v[0x2c//4]>>16,v[0x2c//4]&31)]+=1
print('all hkpRigidBody ragdoll bodies by (world, systemGroup, layer):'); 
for k,v in sorted(c.items()): print('  world=%08x sys=%d layer=%d : %d'%(*k,v))
