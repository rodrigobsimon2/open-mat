import sys,os,collections
sys.path.insert(0,os.path.dirname(__file__))
from dump import *
def arr(inst):
    p,n=u32(inst+8,2); return list(u32(p,n))
A=arr(0xaccec090); Bb=arr(0xacf98890)
name={b+0x10:('A',cstr(u32(b+120)[0])[12:]) for b in A}; name.update({b+0x10:('B',cstr(u32(b+120)[0])[12:]) for b in Bb})
w=np.frombuffer(blob,dtype='>u4')
isc=np.isin(w,np.array(list(name),dtype=np.uint32))
idx=np.flatnonzero(isc[:-1]&isc[1:])
c=collections.Counter(); ex=[]
for i in idx:
    a=name[int(w[i])]; b=name[int(w[i+1])]
    kind=a[0]+b[0]; c[kind]+=1
    if kind in('AB','BA'): ex.append((o2g(int(i)*4),a[1],b[1]))
print('adjacent collidable-pointer pairs (agent entries):',dict(c))
pairs=collections.Counter((a,b) for _,a,b in ex)
print('distinct A-B body pairs:',len(pairs)); print(ex[:6])
# filter evaluation with stock hkpGroupFilter semantics
T=u32(0xacd77680+0x30,32)
def enabled(a,b):
    if ((a^b)&0xffff0000)==0 and (a&0xffff0000):
        return ((a>>5)&31)!=((b>>10)&31) and ((b>>5)&31)!=((a>>10)&31)
    return bool(T[a&31]&(1<<(b&31)))
fa=[u32(b+0x2c)[0] for b in A]; fb=[u32(b+0x2c)[0] for b in Bb]
print('lookup table:',' '.join('%08x'%x for x in T[:16]))
print('A-B pairs enabled: %d/%d'%(sum(enabled(x,y) for x in fa for y in fb),len(fa)*len(fb)))
print('A-A pairs enabled: %d/%d ; B-B: %d/%d'%(sum(enabled(x,y) for i,x in enumerate(fa) for y in fa[i+1:]),27*26//2,sum(enabled(x,y) for i,x in enumerate(fb) for y in fb[i+1:]),27*26//2))
