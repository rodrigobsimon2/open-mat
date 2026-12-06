"""Q1 target(f8) vs ragdoll per body group; Q2 overlap on target vs ragdoll."""
import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from s3 import *
from s3a import E,PI,rotdeg
D0='/home/rodrigosimon/open-mat/analysis/motion_assets/xenia_runtime/'
src=open(D0+'overlap_of_capture.py').read(); os.chdir('/home/rodrigosimon/open-mat'); exec(src[:src.index("L=[json.loads")])
F=np.array([[1,0,0],[0,0,-1],[0,1,0.]])
NM=['Ragdoll_Bip'+('' if b=='Bip' else ' '+b) for b in BODY]
GROUP={'root':['Bip'],'pelvis+spine':['Pelvis','Spine','Spine1','Spine2'],'neck+head':['Neck','Head'],'thigh':['L Thigh','R Thigh'],'calf+ankle':['L Calf','R Calf','L Ankle','R Ankle'],'foot+toe':['L Foot','R Foot','L Toe0','R Toe0'],
       'clavicle':['L Clavicle','R Clavicle'],'upperarm':['L UpperArm','R UpperArm'],'forearm+wrist':['L Forearm','R Forearm','L Wrist','R Wrist'],'hand':['L Hand','R Hand']}
def tgt(r,k):
    q,p=pose(r['poses'][k]); return np.array([qmat(q[pi])@F for pi in PI]),p[PI]/100
def capsw(R,P): return {NM[i]:[(R[i]@a+P[i],R[i]@b+P[i],rad) for a,b,rad in caps.get(NM[i],[])] for i in range(27)}
def overlap(WA,WB):
    tot=0; worst=0
    for na,ca in WA.items():
        for nb,cb in WB.items():
            dep=max((r1+r2-segd(a1,b1,a2,b2) for a1,b1,r1 in ca for a2,b2,r2 in cb),default=0)
            if dep>0: tot+=dep; worst=max(worst,dep)
    return tot*100,worst*100
if __name__=='__main__':
    pe=[];re=[];still=[];ov=[];hh=[]
    for s in E:
        pair=[]
        for r in live(s)[:2]:
            R,P=bodies(r); Rt,Pt=tgt(r,'f8'); Rc,Pc=tgt(r,'fc')
            pe.append(np.linalg.norm(P-Pt,axis=1)*100); re.append([rotdeg(Rt[i],R[i]) for i in range(27)])
            still.append(pe[-1][0]<1.0 and re[-1][0]<2.5)
            pair.append(((R,P),(Rt,Pt),(Rc,Pc)))
            hd=lambda X: np.linalg.norm(X[BODY.index('L Hand')]-X[BODY.index('R Hand')])*100
            hh.append((hd(P),hd(Pt),hd(Pc)))
        ov.append([overlap(capsw(*pair[0][k]),capsw(*pair[1][k])) for k in range(3)]+[still[-1] and still[-2]])
    pe=np.array(pe);re=np.array(re);still=np.array(still)
    print('fighter-samples %d, skew-free (root within 1 cm / 2.5 deg of f8): %d'%(len(pe),still.sum()))
    for g,bs in GROUP.items():
        ix=[BODY.index(b) for b in bs]; a=pe[:,ix].ravel(); b=re[:,ix].ravel(); a2=pe[still][:,ix].ravel(); b2=re[still][:,ix].ravel()
        print('%-14s all: pos %.1f/%.1f cm rot %.1f/%.1f deg | skew-free: pos %.1f/%.1f cm rot %.1f/%.1f deg'%(g,np.median(a),np.percentile(a,90),np.median(b),np.percentile(b,90),np.median(a2),np.percentile(a2,90),np.median(b2),np.percentile(b2,90)))
    for label,sel in (('all engaged',[o for o in ov]),('both skew-free',[o for o in ov if o[3]])):
        print(label,'n=%d'%len(sel))
        for k,n in enumerate(('ragdoll bodies','target f8','fc')):
            t=np.array([o[k][0] for o in sel]); w=np.array([o[k][1] for o in sel]); print('   %-15s summed overlap cm median %.1f p90 %.1f max %.1f | deepest pair median %.1f p90 %.1f max %.1f'%(n,np.median(t),np.percentile(t,90),t.max(),np.median(w),np.percentile(w,90),w.max()))
        d=np.array([o[0][0]-o[1][0] for o in sel]); print('   ragdoll minus f8 summed overlap: median %.1f, ragdoll lower in %d/%d'%(np.median(d),(d<0).sum(),len(d)))
    hh=np.array(hh); print('hand-hand cm (body/f8/fc): min %s  p10 %s median %s'%(np.round(hh.min(0),1),np.round(np.percentile(hh,10,0),1),np.round(np.median(hh,0),1)))
    close=hh[hh[:,1]<12]; print('samples with f8 hands <12 cm: %d ; there body %s f8 %s fc %s (median)'%(len(close),*np.round(np.median(close,0),1)))
    print('body-vs-f8 hand distance difference cm: median %.1f p90 abs %.1f'%(np.median(hh[:,0]-hh[:,1]),np.percentile(np.abs(hh[:,0]-hh[:,1]),90)))
