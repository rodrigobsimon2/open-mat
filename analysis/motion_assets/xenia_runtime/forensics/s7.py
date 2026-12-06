from dump import *
np.set_printoptions(suppress=True,linewidth=200,precision=4)
def hexd(a,n=0x40):
    v=u32(a,n//4)
    for i in range(0,len(v),8): print('  %08x: '%(a+i*4)+' '.join('%08x'%x for x in v[i:i+8]))
for name,obj in (('A',0xaa877480),('B',0xaacc8b30),('ref',0xad78efc0)):
    v=u32(obj,0x140//4); print(name,'obj %08x'%obj); hexd(obj,0x140)
    sk=v[0xe8//4]; n=u32(sk+0xbc)[0]; print(' +e8 obj %08x count@bc=%d'%(sk,n)); hexd(sk,0x100)
    for off in (0xf8,0xfc):
        p=v[off//4]; print(' pose +%x at %08x'%(off,p)); print(f32(p,8*min(n,60)).reshape(-1,8)[:40])
    print(' stress ptr +bb6c',hex(u32(obj+0xbb6c)[0]), f32(u32(obj+0xbb6c)[0],32))
