import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from s3 import *
np.set_printoptions(suppress=True,linewidth=200,precision=2)
L=load()
PI=[POSE.index(b) for b in BODY]
def rotdeg(Ra,Rb): return np.degrees(np.arccos(np.clip((np.trace(Ra.T@Rb)-1)/2,-1,1)))
def engaged(s):
    lv=live(s)[:2]
    if len(lv)<2: return False
    return np.linalg.norm(bodies(lv[0])[1][1]-bodies(lv[1])[1][1])<0.8
E=[s for s in L if engaged(s)]; print('engaged samples',len(E))
# fixed frame offset F per pose buffer: mean of Rpose^T Rbody
for k in ('f8','fc'):
    Ms=[];dp=[]
    for s in E:
        for r in live(s)[:2]:
            q,p=pose(r['poses'][k]); R,P=bodies(r)
            for b,pi in enumerate(PI):
                Ms.append(qmat(q[pi]).T@R[b]); dp.append(np.linalg.norm(p[pi]/100-P[b])*100)
    M=np.mean(Ms,0); U,_,Vt=np.linalg.svd(M); F=U@Vt
    print(k,'F=\n',F,'\n spread of Rpose^T Rbody about F: median %.2f p90 %.2f deg ; position err cm median %.2f p90 %.2f'%(np.median([rotdeg(F,m) for m in Ms]),np.percentile([rotdeg(F,m) for m in Ms],90),np.median(dp),np.percentile(dp,90)))
# is f8 == fc sometimes? relation f8 vs fc
d=[];
for s in E:
    for r in live(s)[:2]:
        q8,p8=pose(r['poses']['f8']); qc,pc=pose(r['poses']['fc']); d.append(np.linalg.norm(p8-pc,axis=1))
d=np.array(d); print('f8-fc position diff cm per pose index median:',np.median(d,0))
