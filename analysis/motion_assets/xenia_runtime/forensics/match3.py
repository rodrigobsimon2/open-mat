import sys,os,re,struct
sys.path.insert(0,os.path.dirname(__file__))
from match import *
from tools.yanm_chunks import CHUNK_HEADER
import tools.yanm_chunks as yc, inspect
offs=[m.start() for m in re.finditer(b'YANM',blob)]
print('YANM magics in dump:',len(offs))
print(blob[offs[0]-16:offs[0]+32].hex())
T=target(0xaa548670); conv=0
mem={}
bad=0
for o in offs:
    size=struct.unpack_from('>I',blob,o+4)[0]
    for start,ln in ((o+8,size),(o+8,size-8),(o+16,size)):
        try:
            c=decode_yanm(blob[start:start+ln]); break
        except Exception as e: c=None
    if c is None: bad+=1; continue
    mem[o2g(o)]=(c.duration_frames,{t.bone_hash:[(k.frame,k.quat_xyzw) for k in t.rotations] for t in c.tracks if t.rotations})
print('decoded',len(mem),'bad',bad)
pickle.dump(mem,open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/memclips.pkl','wb'))
