"""All samples: best clip per fighter; analyse samples where A and B independently pick the two roles of one variant."""
import sys,os,json,pickle
sys.path.insert(0,os.path.dirname(__file__))
from match9 import *
OUT='/tmp/claude-1000/s/207067807538/scratchpad/forensics/match10.pkl'
if __name__=='__main__':
    L=[json.loads(l) for l in open(D+'poses.jsonl')]
    names,P=prep(); use=[i for i,n in enumerate(names) if n not in ('Bip Pelvis','Bip Spine')]
    if not os.path.exists(OUT):
        res=[]
        for si in range(len(L)):
            row={}
            for who in ('A','B'):
                H=hk_locals(pick(L[si],who)); TQ=np.stack([q_of(F.T@H[n]@F) for n in names]); best=(1e9,)
                for name,dur,Q in P:
                    E=np.degrees(2*np.arccos(np.clip(np.abs((Q*TQ[None]).sum(2)),0,1))); m=E[:,use].mean(1); f=int(m.argmin())
                    if m[f]<best[0]: best=(float(m[f]),name,f,dur,E[f])
                row[who]=(best,TQ)
            res.append(row)
        pickle.dump(res,open(OUT,'wb'))
    res=pickle.load(open(OUT,'rb'))
    def still(si,who):   # largest change of any local rotation to the next/prev sample
        j=si+1 if si+1<len(res) else si-1
        return float(np.degrees(2*np.arccos(np.clip(np.abs((res[si][who][1]*res[j][who][1]).sum(1)),0,1)))[use].max())
    paired=[]; 
    for si,row in enumerate(res):
        a,b=row['A'][0],row['B'][0]
        if a[1][:-1]==b[1][:-1] and a[1][-1]!=b[1][-1] and abs(a[2]-b[2])<=10: paired.append(si)
    print('samples %d; A/B picked the two roles of one variant within 10 frames: %d'%(len(res),len(paired)))
    un=[n.replace('Bip ','') for i,n in enumerate(names) if i in use]
    def stats(sel,label):
        E=np.array([res[si][w][0][4][use] for si in sel for w in 'AB'])
        if not len(E): return
        print(label,'n=%d fighter-samples; mean-over-bones median %.1f deg'%(len(E),np.median(E.mean(1))))
        print('   median/p90 per bone:',' '.join('%s=%.1f/%.0f'%(n,np.median(E[:,i]),np.percentile(E[:,i],90)) for i,n in enumerate(un)))
    stats(paired,'PAIRED-identified')
    st=[si for si in paired if max(still(si,'A'),still(si,'B'))<6]
    stats(st,'PAIRED and quasi-static (<6 deg change to next sample)')
    for si in paired:
        a,b=res[si]['A'][0],res[si]['B'][0]
        print('  s%3d %s f=%d|%d/%d  A mean %.1f max %.0f  B mean %.1f max %.0f  still A %.0f B %.0f'%(si,a[1][:-1],a[2],b[2],a[3],a[0],a[4][use].max(),b[0],b[4][use].max(),still(si,'A'),still(si,'B')))
