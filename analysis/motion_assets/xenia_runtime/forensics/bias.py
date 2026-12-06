"""Is the residual a constant per-bone offset (systematic) or scattered (runtime)?"""
import sys,os,json,pickle
sys.path.insert(0,os.path.dirname(__file__))
from match8 import *
res=pickle.load(open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/match10.pkl','rb'))
names,P=prep(); PD={n:(d,Q) for n,d,Q in P}
paired=[si for si,row in enumerate(res) if row['A'][0][1][:-1]==row['B'][0][1][:-1] and row['A'][0][1][-1]!=row['B'][0][1][-1] and abs(row['A'][0][2]-row['B'][0][2])<=10]
def qmul(a,b):
    ax,ay,az,aw=a; bx,by,bz,bw=b
    return np.array([aw*bx+ax*bw+ay*bz-az*by, aw*by-ax*bz+ay*bw+az*bx, aw*bz+ax*by-ay*bx+az*bw, aw*bw-ax*bx-ay*by-az*bz])
def rv(q):
    q=q if q[3]>=0 else -q; s=np.linalg.norm(q[:3]); return np.zeros(3) if s<1e-9 else q[:3]/s*2*np.arctan2(s,q[3])
V={n:[] for n in names}
for si in paired:
    for w in 'AB':
        b,TQ=res[si][w]; Q=PD[b[1]][1][b[2]]
        for i,n in enumerate(names):
            c=Q[i]*np.array([-1,-1,-1,1]); V[n].append(np.degrees(rv(qmul(c,TQ[i]))))   # clip^-1 * runtime, in the bone's parent-local frame
print('bone: |mean offset| deg / mean |offset| deg (ratio near 1 = constant bias) ; mean vector')
for n in names:
    if n in ('Bip Pelvis','Bip Spine'): continue
    v=np.array(V[n]); m=v.mean(0); print('%-16s %5.1f / %5.1f  ratio %.2f  %s'%(n,np.linalg.norm(m),np.linalg.norm(v,axis=1).mean(),np.linalg.norm(m)/np.linalg.norm(v,axis=1).mean(),np.round(m,1)))
