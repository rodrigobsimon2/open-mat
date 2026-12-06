from dump import *
np.set_printoptions(suppress=True,linewidth=200,precision=3)
a=np.frombuffer(blob,dtype='>f4'); w=a[:len(a)//4*4].reshape(-1,4).astype('f8')
with np.errstate(all='ignore'):
    n3=(w[:,:3]**2).sum(1)
    unit3=(np.abs(n3-1)<5e-3)&np.isfinite(w).all(1)
    fin=np.isfinite(w).all(1)&(np.abs(w)<5000).all(1)
# 4x4: three unit rows then a finite row; orthogonality check on first two rows
N=len(w)
c=unit3[:-3]&unit3[1:-2]&unit3[2:-1]&fin[3:]
with np.errstate(all='ignore'):
    d01=np.abs((w[:-3,:3]*w[1:-2,:3]).sum(1))<5e-3
c&=d01
idx=np.flatnonzero(c)
for stride,label in ((4,'4x4'),(3,'3x4')):
    if stride==3:
        c3=unit3[:-2]&unit3[1:-1]&unit3[2:]&(np.abs((w[:-2,:3]*w[1:-1,:3]).sum(1))<5e-3)
        idx=np.flatnonzero(c3)
    s=set(idx.tolist()); seen=set(); runs=[]
    for i in idx.tolist():
        if i in seen or (i-stride) in s: continue
        j=i
        while j in s: seen.add(j); j+=stride
        if (j-i)//stride>=15: runs.append((i,(j-i)//stride))
    print(label,len(runs))
    for i,k in runs:
        M=w[i:i+stride*k].reshape(k,stride,4)
        nonid=int((np.abs(M[:,0,0])<0.999).sum())
        axisal=int((np.abs(np.abs(M[:,:3,:3]).max(2)-1)<1e-3).all(1).sum())  # axis-aligned (T-pose-like)
        tr=M[:,3,:3] if stride==4 else M[:,:,3]
        print('%s %08x n=%3d nonident=%3d axisaligned=%3d trans_range=%s col3=%s'%(label,o2g(i*16),k,nonid,axisal,np.round(np.ptp(tr,0),2),np.round(M[0,:3,3],2)))
