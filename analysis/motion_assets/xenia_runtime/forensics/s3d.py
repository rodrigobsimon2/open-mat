"""Q3: core pose (clip sample) vs f4 / f8 / fc local rotations, from the 14 dumps."""
import sys,os,struct
sys.path.insert(0,os.path.dirname(__file__))
from s3 import *
np.set_printoptions(suppress=True,linewidth=220,precision=1)
CORE=["Bip","Pelvis","L Thigh","L Calf","L Foot","L Toe0","R Thigh","R Calf","R Foot","R Toe0","Spine","Spine1","Spine2","Neck","Head","L Clavicle","L UpperArm","L Forearm","L Hand","R Clavicle","R UpperArm","R Forearm","R Hand"]
PAR={'Pelvis':'Bip','L Thigh':'Pelvis','L Calf':'L Thigh','L Foot':'L Calf','L Toe0':'L Foot','R Thigh':'Pelvis','R Calf':'R Thigh','R Foot':'R Calf','R Toe0':'R Foot','Spine':'Bip','Spine1':'Spine','Spine2':'Spine1','Neck':'Spine2','Head':'Neck',
     'L Clavicle':'Spine2','L UpperArm':'L Clavicle','L Forearm':'L UpperArm','L Hand':'L Forearm','R Clavicle':'Spine2','R UpperArm':'R Clavicle','R Forearm':'R UpperArm','R Hand':'R Forearm'}
class Dump:
    def __init__(s,path):
        s.blob=open(path,'rb').read(); s.off={int(l,16):i*0x10000 for i,l in enumerate(open(path+'.idx').read().split())}
    def rd(s,a,n):
        b=s.off.get(a&~0xFFFF); return b'' if b is None else s.blob[b+(a&0xFFFF):b+(a&0xFFFF)+n]
    def u32(s,a): return struct.unpack('>I',s.rd(a,4))[0]
    def f(s,a,n): return np.array(struct.unpack('>%df'%n,s.rd(a,4*n)))
FIGHT={'A':(0xaa877480,0xaa85ee90),'B':(0xaacc8b30,0xaacb0540)}
def rotdeg(Ra,Rb): return np.degrees(np.arccos(np.clip((np.trace(Ra.T@Rb)-1)/2,-1,1)))
def locals_world(q):
    R={n:qmat(q[POSE.index(n)]) for n in CORE}; return {n:R[PAR[n]].T@R[n] for n in PAR}
def read(d,who):
    obj,core=FIGHT[who]; c=d.f(core,20*23).reshape(23,20)
    P={k:d.f(d.u32(obj+o),224).reshape(28,8) for k,o in (('f4',0xf4),('f8',0xf8),('fc',0xfc))}
    return c,P
if __name__=='__main__':
    rows={k:[] for k in ('core~f4','core~f8','core~fc','f8~fc')}
    for i in range(14):
        d=Dump(S3+'heap_%02d.bin'%i)
        for who in 'AB':
            c,P=read(d,who); cq=c[:,:4]
            if not np.allclose((cq*cq).sum(1),1,atol=1e-3): print('core invalid',i,who); continue
            Lc={n:qmat(cq[CORE.index(n)]) for n in PAR}
            L4={n:qmat(P['f4'][POSE.index(n),:4]) for n in PAR}
            L8=locals_world(P['f8'][:,:4]); Lf=locals_world(P['fc'][:,:4])
            rows['core~f4'].append([rotdeg(Lc[n],L4[n]) for n in PAR]); rows['core~f8'].append([rotdeg(Lc[n],L8[n]) for n in PAR]); rows['core~fc'].append([rotdeg(Lc[n],Lf[n]) for n in PAR]); rows['f8~fc'].append([rotdeg(L8[n],Lf[n]) for n in PAR])
    print('local-rotation difference deg, median over %d fighter-dumps (p90)'%len(rows['core~f4']))
    print('%-12s'%'bone'+''.join('%16s'%k for k in rows))
    for j,n in enumerate(PAR): print('%-12s'%n+''.join('%9.1f (%4.0f)'%(np.median(np.array(v)[:,j]),np.percentile(np.array(v)[:,j],90)) for v in rows.values()))
    # twist entries in f4 (wrist/ankle) and translations
