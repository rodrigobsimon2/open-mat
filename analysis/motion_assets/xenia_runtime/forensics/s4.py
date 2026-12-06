from dump import *
R=np.load('runs.npy')
ref=None
for g,k in R:
    T=f32(int(g),12*k).reshape(k,3,4)
    if ref is None: ref=T
    dq=np.degrees(2*np.arccos(np.clip(np.abs((T[:,1]*ref[:,1]).sum(1)),0,1)))
    print('%08x maxrotdiff %.3f deg  max|dt| %.4f  t0 %s  q1 %s'%(g,dq.max(),np.abs(T[:,0,:3]-ref[:,0,:3]).max(),np.round(T[0,0,:3],3),np.round(T[1,1],3)))
