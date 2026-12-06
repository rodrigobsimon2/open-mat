from dump import *
B=bodies(); addrs={b[0]:b[1] for b in B}
w=np.frombuffer(blob,dtype='>u4')
def find(val):
    return [o2g(int(i)*4) for i in np.flatnonzero(w==val)]
# runs of pointers to bodies
isb=np.isin(w,np.array(list(addrs),dtype=np.uint32))
idx=np.flatnonzero(isb); 
runs=[]; s=idx[0]; p=idx[0]
for i in idx[1:]:
    if i!=p+1:
        if p-s+1>=20: runs.append((s,p-s+1))
        s=i
    p=i
if p-s+1>=20: runs.append((s,p-s+1))
for s,k in runs:
    g=o2g(int(s)*4)
    first=int(w[s]); 
    refs=find(g)
    print('array %08x n=%d first=%08x(%s) second=%s  refs:%s'%(g,k,first,addrs[first],addrs[int(w[s+1])],' '.join('%08x'%r for r in refs[:8])))
