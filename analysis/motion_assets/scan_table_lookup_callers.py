import sys, json, struct, bisect
sys.path.insert(0,'.')
from pathlib import Path
from tools.xex_image import parse_image
image=Path("extracted/default.memory.bin").read_bytes()
L=parse_image(image)
entries=json.loads(Path("analysis/preparation_audit/pdata_candidates.json").read_text())
pdata=sorted((int(e["entry"],16),int(e["end_exclusive"],16)) for e in entries["entries"])
starts=[s for s,_ in pdata]
def cont(a):
    i=bisect.bisect_right(starts,a)-1
    return pdata[i] if i>=0 and a<pdata[i][1] else None
W=lambda a: struct.unpack_from(">I",image,a-L.base)[0]
targets={int(t,16) for t in sys.argv[1:]}
for a in range(0x82220000,0x8324CE00,4):
    w=W(a)
    if w>>26==18 and w&1:
        off=w&0x3fffffc
        if off&0x2000000: off-=0x4000000
        t=(a+off)&0xffffffff
        if t in targets:
            hits=[]
            for k in range(1,14):
                n=W(a+4*k)
                if n>>26==32 and (n&0xffff)==0x1c: hits.append(f"+{k}:lwz r{(n>>21)&31},0x1c(r{(n>>16)&31})")
            f=cont(a)
            print(hex(t), hex(a), f and hex(f[0]), hits)
