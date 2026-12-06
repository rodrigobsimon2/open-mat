from dump import *
np.set_printoptions(suppress=True,linewidth=200,precision=4)
a=np.frombuffer(blob,dtype='>f4'); w=a[:len(a)//4*4].reshape(-1,4)
with np.errstate(all='ignore'):
    qn=(w.astype('f8')**2).sum(1); isq=np.abs(qn-1)<2e-3
    isp=(w[:,3]==1.0)&(np.abs(w[:,:3])<1000).all(1)
    isp0=(np.abs(w)<1000).all(1)&np.isfinite(w).all(1)
for label,P in (('q,pos(w=1)',isp),):
    ok=isq[:-1]&P[1:]; idx=np.flatnonzero(ok); s=set(idx.tolist()); seen=set(); runs=[]
    for i in idx.tolist():
        if i in seen or (i-2) in s: continue
        j=i
        while j in s: seen.add(j); j+=2
        if (j-i)//2>=16: runs.append((i,(j-i)//2))
    print(label,len(runs))
    import collections
    print(sorted(collections.Counter(k for _,k in runs).items()))
    out=[]
    for i,k in runs:
        T=w[i:i+2*k].reshape(k,2,4)
        nonident=int((np.abs(T[:,0,3])<0.9999).sum())
        # T-pose signature: quats only from a small set of |components| in {0,.5,.7071,1,...}
        out.append((o2g(i*16),k,nonident,T))
    np.save('qp_runs.npy',np.array([(g,k) for g,k,_,_ in out],dtype=np.int64))
    for g,k,ni,T in out:
        print('%08x n=%3d nonident=%3d p1=%s q3=%s q20=%s'%(g,k,ni,np.round(T[1,1,:3],1),np.round(T[min(3,k-1),0],3),np.round(T[min(20,k-1),0],3)))
