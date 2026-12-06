import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from s3 import *
from s3a import E,PI,rotdeg
F=np.array([[1,0,0],[0,0,-1],[0,1,0.]])
def kabsch(A,B):  # rigid R,t minimizing |R A + t - B|
    ca,cb=A.mean(0),B.mean(0); H=(A-ca).T@(B-cb); U,_,Vt=np.linalg.svd(H); d=np.sign(np.linalg.det(Vt.T@U.T)); R=Vt.T@np.diag([1,1,d])@U.T
    return R,cb-R@ca
rows=[]
for s in E:
    for r in live(s)[:2]:
        q8,p8=pose(r['poses']['f8']); qc,pc=pose(r['poses']['fc']); R,P=bodies(r)
        t8=p8[PI]/100; tc=pc[PI]/100
        Rk,t=kabsch(t8,tc); res=np.linalg.norm((t8@Rk.T+t)-tc,axis=1)*100
        Rb,tb=kabsch(t8,P); resb=np.linalg.norm((t8@Rb.T+tb)-P,axis=1)*100
        Rc,tcc=kabsch(tc,P); resc=np.linalg.norm((tc@Rc.T+tcc)-P,axis=1)*100
        rows.append((np.linalg.norm(t8-tc,axis=1).mean()*100,res.mean(),np.degrees(np.arccos(np.clip((np.trace(Rk)-1)/2,-1,1))),np.linalg.norm(t)*100,
                     np.linalg.norm(t8-P,axis=1).mean()*100,resb.mean(),np.linalg.norm(tc-P,axis=1).mean()*100,resc.mean(),
                     np.linalg.norm(t8[0]-P[0])*100,np.linalg.norm(tc[0]-P[0])*100,rotdeg(qmat(q8[1])@F,R[0]),rotdeg(qmat(qc[1])@F,R[0])))
A=np.array(rows)
lab=['f8-fc raw cm','f8-fc after rigid fit cm','f8->fc rigid rot deg','f8->fc rigid shift cm','body-f8 raw cm','body-f8 after rigid fit','body-fc raw cm','body-fc after rigid fit','root body pos vs f8 cm','root body pos vs fc cm','root rot vs f8 deg','root rot vs fc deg']
for i,l in enumerate(lab): print('%-28s min %.2f median %.2f p90 %.2f'%(l,A[:,i].min(),np.median(A[:,i]),np.percentile(A[:,i],90)))
print('sorted by root-vs-f8: rootpos rootrot | f8-fc raw, rigidfit, rigidrot, shift | body-f8 raw, fit | body-fc raw, fit')
o=np.argsort(A[:,8]+A[:,10]/3)
for i in list(o[:28])+list(o[-4:]): print('  %.2f %.2f | %.2f %.2f %.2f %.2f | %.2f %.2f | %.2f %.2f'%(A[i,8],A[i,10],A[i,0],A[i,1],A[i,2],A[i,3],A[i,4],A[i,5],A[i,6],A[i,7]))
print('correlation root err vs body-f8 fit residual: %.2f'%np.corrcoef(A[:,8],A[:,5])[0,1])
