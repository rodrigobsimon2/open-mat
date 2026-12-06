"""Q1/Q2 with fc = animated target, f8 = ragdoll read-back (same instant), bodies as cross-check."""
import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from s3c import *
def rootplace(Rc,Pc,R8,P8):   # move the fc pose rigidly so its root (Bip) coincides with f8's root
    M=R8[0]@Rc[0].T; return np.array([M@r for r in Rc]),(Pc-Pc[0])@M.T+P8[0]
pe=[];re=[];pr=[];rr=[];ov=[];hh=[];rootd=[]
for s in E:
    pair=[]
    for r in live(s)[:2]:
        R,P=bodies(r); R8,P8=tgt(r,'f8'); Rc,Pc=tgt(r,'fc'); Rr,Pr=rootplace(Rc,Pc,R8,P8)
        pe.append(np.linalg.norm(P8-Pc,axis=1)*100); re.append([rotdeg(Rc[i],R8[i]) for i in range(27)])
        pr.append(np.linalg.norm(P8-Pr,axis=1)*100); rr.append([rotdeg(Rr[i],R8[i]) for i in range(27)])
        rootd.append((P8[0]-Pc[0])*100)
        hd=lambda X: np.linalg.norm(X[BODY.index('L Hand')]-X[BODY.index('R Hand')])*100
        hh.append((hd(P),hd(P8),hd(Pc))); pair.append(((R,P),(R8,P8),(Rc,Pc),(Rr,Pr)))
    ov.append([overlap(capsw(*pair[0][k]),capsw(*pair[1][k])) for k in range(4)])
pe,re,pr,rr,hh,rootd=map(np.array,(pe,re,pr,rr,hh,rootd))
print('n=%d fighter-samples (engaged <0.8 m). ragdoll read-back f8 vs animated target fc:'%len(pe))
print('root delta f8-fc cm: median |d| %.1f ; mean vector %s ; median |dy| %.1f'%(np.median(np.linalg.norm(rootd,axis=1)),np.round(rootd.mean(0),1),np.median(np.abs(rootd[:,1]))))
for g,bs in GROUP.items():
    ix=[BODY.index(b) for b in bs]; f=lambda A:(np.median(A[:,ix]),np.percentile(A[:,ix],90))
    print('%-14s world: pos %.1f/%.1f cm rot %.1f/%.1f deg | root-aligned: pos %.1f/%.1f cm rot %.1f/%.1f deg'%(g,*f(pe),*f(re),*f(pr),*f(rr)))
for k,n in enumerate(('ragdoll bodies','f8 (read-back)','fc target as stored','fc target, root on ragdoll root')):
    t=np.array([o[k][0] for o in ov]); w=np.array([o[k][1] for o in ov]); print('%-32s summed overlap cm median %.1f p90 %.1f max %.1f | deepest pair median %.1f p90 %.1f max %.1f'%(n,np.median(t),np.percentile(t,90),t.max(),np.median(w),np.percentile(w,90),w.max()))
d=np.array([o[2][0]-o[0][0] for o in ov]); print('target minus ragdoll summed overlap: median %.1f; target higher in %d/%d'%(np.median(d),(d>0).sum(),len(d)))
print('hand-hand cm body/f8/fc: min %s p10 %s'%(np.round(hh.min(0),1),np.round(np.percentile(hh,10,0),1)))
for th in (10,15):
    c=hh[hh[:,2]<th]; print('target hands <%d cm: n=%d -> target median %.1f, ragdoll(f8) median %.1f, bodies %.1f ; ragdoll-target diff median %.1f max %.1f'%(th,len(c),np.median(c[:,2]),np.median(c[:,1]),np.median(c[:,0]),np.median(c[:,1]-c[:,2]),(c[:,1]-c[:,2]).max()))
c=hh[hh[:,1]<10]; print('ragdoll hands <10 cm: n=%d -> target there median %.1f'%(len(c),np.median(c[:,2])))
# filters
import collections
L=load(); cnt=collections.Counter(); per=collections.Counter(); tot=0; changes=0; prev={}
for s in L:
    for r in live(s)[:2]:
        tot+=1; fl=r['filters']
        for i,f in enumerate(fl):
            if f&0x40000000: cnt[BODY[i]]+=1
        key=tuple(bool(f&0x40000000) for f in fl); per[sum(key)]+=1
        if r['at'] in prev and prev[r['at']]!=key: changes+=1
        prev[r['at']]=key
        other=[f&~0x40000000 for f in fl]
        cnt['_other_'+str(len(set(x>>16 for x in other[1:])))]+=1
print('filter bit30 set counts by body over %d fighter-samples:'%tot,dict(cnt)); print('bodies with bit30 per fighter-sample:',sorted(per.items()),'| bit30 pattern changed between consecutive samples:',changes)
allf=collections.Counter(f&0xbfffffff for s in L for r in live(s)[:2] for f in r['filters']); print('distinct filter words ignoring bit30:',len(allf))
