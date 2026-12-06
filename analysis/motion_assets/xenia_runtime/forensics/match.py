"""Find the decoded clip+frame whose local rotations best match the runtime pose."""
import sys,os,json,pickle
sys.path.insert(0,os.path.dirname(__file__))
from rt import *
from pathlib import Path
from tools.yanm_chunks import split_chunks
from tools.yanm_decoder import decode_yanm, sample_rotation
def q_of(R):  # column-vector rotation matrix -> xyzw
    t=np.trace(R)
    if t>0: s=np.sqrt(t+1)*2; q=[(R[2,1]-R[1,2])/s,(R[0,2]-R[2,0])/s,(R[1,0]-R[0,1])/s,s/4]
    else:
        i=int(np.argmax(np.diag(R))); j=(i+1)%3; k=(i+2)%3
        s=np.sqrt(1+R[i,i]-R[j,j]-R[k,k])*2; q=[0,0,0,0]
        q[i]=s/4; q[j]=(R[j,i]+R[i,j])/s; q[k]=(R[k,i]+R[i,k])/s; q[3]=(R[k,j]-R[j,k])/s
    return np.array(q)
def ang(qa,qb): return np.degrees(2*np.arccos(np.clip(abs(float(np.dot(qa,qb))),0,1)))
def target(world):
    L=rlocals(rmats(world))
    return {RHASH[i]:(q_of(L[i,:3,:3].T),q_of(L[i,:3,:3])) for i in range(RN) if RPARENT[i]>=0}
def all_clips():
    cache='/tmp/claude-1000/s/207067807538/scratchpad/forensics/clips.pkl'
    if os.path.exists(cache): return pickle.load(open(cache,'rb'))
    leaves=json.loads(Path('analysis/motion_assets/motion_leaves.json').read_text()); out={}
    for mpc,rows in leaves.items():
        if not isinstance(rows,list) or not rows: continue
        blob=(Path('extracted/DAT/motion')/mpc).read_bytes()
        for r in rows:
            try:
                ch=split_chunks(blob[r['offset']:r['offset']+r['size']])
                if 'YANM' not in ch: continue
                c=decode_yanm(ch['YANM'])
            except Exception as e: continue
            out[mpc+':'+r['path']]=(c.duration_frames,{t.bone_hash:[(k.frame,k.quat_xyzw) for k in t.rotations] for t in c.tracks if t.rotations})
    pickle.dump(out,open(cache,'wb')); return out
class K:  # adapter for sample_rotation
    def __init__(s,f,q): s.frame=f; s.quat_xyzw=q
PROBE=['Bip L Thigh','Bip R Thigh','Bip Spine','Bip L UpperArm','Bip R UpperArm','Bip L Forearm','Bip R Forearm','Bip L Calf','Bip R Calf','Bip Head']
def search(world,conv):
    T=target(world); clips=all_clips(); ph=[bone_hash(n) for n in PROBE]
    short=[]
    for name,(dur,tr) in clips.items():
        if not all(h in tr for h in ph[:5]): continue
        tot=0
        for h in ph:
            if h not in tr: continue
            ks=np.array([q for _,q in tr[h]]); d=np.abs(ks@T[h][conv]).max(); tot+=np.degrees(2*np.arccos(min(d,1)))
        short.append((tot,name))
    short.sort(); res=[]
    for tot,name in short[:60]:
        dur,tr=clips[name]; keys={h:[K(f,q) for f,q in v] for h,v in tr.items() if h in T}
        best=(1e9,0)
        for f in range(dur+1):
            e=np.mean([ang(np.array(sample_rotation(keys[h],f)),T[h][conv]) for h in ph if h in keys])
            if e<best[0]: best=(e,f)
        res.append((best[0],best[1],name,dur))
    res.sort(); return res,T,clips
def residuals(name,f,T,clips,conv):
    dur,tr=clips[name]; rows=[]
    for h,v in tr.items():
        if h in T: rows.append((ang(np.array(sample_rotation([K(a,b) for a,b in v],f)),T[h][conv]),RNAME[RHASH.index(h)]))
    return rows
if __name__=='__main__':
    for who,world in (('A',0xaa548670),('B',0xaa9a8650)):
        for conv in (0,1):
            res,T,clips=search(world,conv)
            print(who,'conv',conv,'clips',len(clips),'top:',[(round(e,2),f,n,d) for e,f,n,d in res[:6]])
            if res[0][0]<15:
                e,f,n,d=res[0]; rows=residuals(n,f,T,clips,conv)
                print('  residual per bone deg @',n,f,':',' '.join('%s=%.2f'%(b.replace('Bip ',''),a) for a,b in sorted(rows,reverse=True)))
