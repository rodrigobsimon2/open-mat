"""Residual (ragdoll result vs decoded clip) by YANM track flag, on paired-identified samples."""
import sys,os,json,pickle,collections
sys.path.insert(0,os.path.dirname(__file__))
from rag import *
from pathlib import Path
res=pickle.load(open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/match10.pkl','rb'))
names=[n for n in CORE if CP[n]]; use=[i for i,n in enumerate(names) if n not in ('Bip Pelvis','Bip Spine')]
leaves=json.loads(Path('analysis/motion_assets/motion_leaves.json').read_text())
idx={mpc+':'+r['path']:(mpc,r) for mpc,rows in leaves.items() if isinstance(rows,list) for r in rows}
cache={}
def flags(name):
    if name not in cache:
        mpc,r=idx[name]; b=(Path('extracted/DAT/motion')/mpc).read_bytes()
        c=decode_yanm(split_chunks(b[r['offset']:r['offset']+r['size']])['YANM'])
        cache[name]={t.bone_hash:(t.flags,len(t.rotations)) for t in c.tracks}
    return cache[name]
paired=[si for si,row in enumerate(res) if row['A'][0][1][:-1]==row['B'][0][1][:-1] and row['A'][0][1][-1]!=row['B'][0][1][-1] and abs(row['A'][0][2]-row['B'][0][2])<=10]
byflag=collections.defaultdict(list); bybit=collections.defaultdict(list); nokey=[]
for si in paired:
    for w in 'AB':
        b=res[si][w][0]; fl=flags(b[1])
        for i in use:
            f,nk=fl[bone_hash(names[i])]; e=float(b[4][i]); byflag[f].append(e)
            for bit in (0x4000,0x2000,0x1000,0x0800,0x0400,0x0200,0x0100,0x0020,0x0010,0x0008,0x0004): bybit[(bit,bool(f&bit))].append(e)
            if nk<=1: nokey.append(e)
print('paired samples',len(paired))
for f,v in sorted(byflag.items(),key=lambda kv:-len(kv[1])): print('flags %04x n=%4d median %.1f p90 %.1f'%(f,len(v),np.median(v),np.percentile(v,90)))
for (bit,on),v in sorted(bybit.items()): print('bit %04x %s n=%4d median %.1f p90 %.1f'%(bit,'set  ' if on else 'clear',len(v),np.median(v),np.percentile(v,90)))
print('tracks with <=1 rotation key: n=%d median %.1f'%(len(nokey),np.median(nokey) if nokey else -1))
