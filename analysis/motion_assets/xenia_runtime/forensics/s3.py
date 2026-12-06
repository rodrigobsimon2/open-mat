"""session3 loader: ragdoll records -> targets and bodies."""
import json,struct,numpy as np
S3='/home/rodrigosimon/open-mat/analysis/motion_assets/xenia_runtime/session3/'
BODY=['Bip','Pelvis','L Thigh','R Thigh','Spine','R Calf','L Calf','Spine1','L Ankle','R Ankle','Spine2','R Foot','L Foot','L Clavicle','Neck','R Clavicle','L UpperArm','L Toe0','Head','R Toe0','R UpperArm','L Forearm','R Forearm','L Wrist','R Wrist','L Hand','R Hand']
POSE=['null','Bip','Pelvis','L Thigh','L Calf','L Ankle','L Foot','L Toe0','R Thigh','R Calf','R Ankle','R Foot','R Toe0','Spine','Spine1','Spine2','Neck','Head','L Clavicle','L UpperArm','L Forearm','L Wrist','L Hand','R Clavicle','R UpperArm','R Forearm','R Wrist','R Hand']
def qmat(q):
    x,y,z,w=q; return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]])
def pose(hexs):
    v=np.array(struct.unpack('>224f',bytes.fromhex(hexs))).reshape(28,8); return v[:,:4],v[:,4:7]
def bodies(rec):
    R=[];P=[]
    for h in rec['bodies']:
        r=struct.unpack('>16f',bytes.fromhex(h)); R.append(np.array([r[0:3],r[4:7],r[8:11]]).T); P.append(r[12:15])
    return np.array(R),np.array(P)
def load(): return [json.loads(l) for l in open(S3+'ragdolls.jsonl')]
def live(sample):
    out=[]
    for r in sample['ragdolls']:
        R,P=bodies(r)
        if abs(P[1][0])>0.02 or abs(P[1][2]-0.916)>0.02: out.append(r)
    return out
if __name__=='__main__':
    np.set_printoptions(suppress=True,linewidth=200,precision=3)
    L=load(); print(len(L),'samples; span %.0f s'%(L[-1]['time']-L[0]['time']))
    import collections
    print(collections.Counter(tuple(sorted(hex(r['at']) for r in live(s))) for s in L))
    s=L[len(L)//2]; r=live(s)[0]
    for k in ('f4','f8','fc'):
        q,p=pose(r['poses'][k]); print(k); print(np.hstack([q,p])[:8])
    R,P=bodies(r); print(P[:6]); print('stress',np.round(struct.unpack('>27f',bytes.fromhex(r['stress'])),2)); print([hex(f) for f in r['filters']])
