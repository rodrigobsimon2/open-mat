"""Identify the playing clip by the Bip (root) translation, independent of rotation decoding."""
import sys,os,re,struct
sys.path.insert(0,os.path.dirname(__file__))
from match import *
from match5 import track
from match6 import core_pose
from tools.ycx_reader import CORE_BONE_NAMES
HB=bone_hash('Bip')
def decode_all():
    cache='/tmp/claude-1000/s/207067807538/scratchpad/forensics/clips_full.pkl'
    if os.path.exists(cache): return pickle.load(open(cache,'rb'))
    out={}
    def add(name,payload):
        try: c=decode_yanm(payload)
        except Exception: return
        out[name]=(c.duration_frames,{t.bone_hash:[(k.frame,k.quat_xyzw) for k in t.rotations] for t in c.tracks if t.rotations},
                   {t.bone_hash:[(k.frame,k.pos_cm) for k in t.translations] for t in c.tracks if t.translations})
    leaves=json.loads(Path('analysis/motion_assets/motion_leaves.json').read_text())
    for mpc,rows in leaves.items():
        if not isinstance(rows,list) or not rows: continue
        b=(Path('extracted/DAT/motion')/mpc).read_bytes()
        for r in rows:
            try: ch=split_chunks(b[r['offset']:r['offset']+r['size']])
            except Exception: continue
            if 'YANM' in ch: add(mpc+':'+r['path'],ch['YANM'])
    for m in re.finditer(b'YANM',blob):
        o=m.start(); size=struct.unpack_from('>I',blob,o+4)[0]; add('mem@%08x'%o2g(o),blob[o+8:o+8+size])
    pickle.dump(out,open(cache,'wb')); return out
def ttrack(keys,dur):
    f=np.array([k[0] for k in keys],float); p=np.array([k[1] for k in keys],float); x=np.arange(dur+1)
    return np.stack([np.interp(x,f,p[:,c]) for c in range(3)],1)
if __name__=='__main__':
    C=decode_all(); print('clips',len(C))
    for label,base in (('A',0xaa85ee90),('B',0xaacb0540)):
        Q,P,P2=core_pose(base); res=[]
        for name,(dur,rot,tr) in C.items():
            if HB not in tr or dur<0 or dur>20000: continue
            t=ttrack(tr[HB],dur)
            for tgt,tag in ((P2[0],'pos2'),(P[0],'pos')):
                d=np.abs(t[:,[0,2]]-tgt[[0,2]]).max(1); f=int(d.argmin())
                res.append((float(d[f]),tag,name,f,dur,t[f]))
        res.sort(key=lambda r:r[0])
        print(label,'target pos',P[0],'pos2',P2[0])
        for r in res[:12]: print('   xz err %.4f cm (%s) %s f=%d/%d clipT=%s'%(r[0],r[1],r[2],r[3],r[4],np.round(r[5],3)))
