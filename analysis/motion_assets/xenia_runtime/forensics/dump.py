"""Guest heap dump access helpers."""
import re, struct, numpy as np
D='/home/rodrigosimon/open-mat/analysis/motion_assets/xenia_runtime/'
blob=open(D+'poses.heap.bin','rb').read()
pages=[int(l,16) for l in open(D+'poses.heap.bin.idx').read().split()]
pidx={p:i for i,p in enumerate(pages)}
def g2o(a):
    i=pidx.get(a&~0xFFFF)
    return None if i is None else (i<<16)|(a&0xFFFF)
def o2g(o): return pages[o>>16]+(o&0xFFFF)
def rd(a,n):
    out=b''
    while n>0:
        o=g2o(a)
        if o is None: return None
        k=min(n,0x10000-(a&0xFFFF)); out+=blob[o:o+k]; a+=k; n-=k
    return out
def u32(a,n=1):
    r=rd(a,4*n); return None if r is None else struct.unpack('>%dI'%n,r)
def f32(a,n=1):
    r=rd(a,4*n); return None if r is None else np.array(struct.unpack('>%df'%n,r))
def cstr(a,n=64):
    r=rd(a,n); return None if r is None else r.split(b'\0')[0].decode('latin1')
def bodies():
    names={o2g(m.start()):blob[m.start():m.start()+40].split(b'\0')[0].decode('latin1') for m in re.finditer(rb'Ragdoll_Bip',blob)}
    pat=re.compile(b'|'.join(re.escape(struct.pack('>I',a)) for a in names))
    out=[]
    for m in pat.finditer(blob):
        if m.start()%4: continue
        at=o2g(m.start())-120
        r=f32(at+0xf0,16)
        if r is None: continue
        R=np.array([r[0:3],r[4:7],r[8:11]]).T  # columns
        if np.allclose((R*R).sum(0),1,atol=1e-3) and abs(r[12:15]).max()<50:
            out.append((at,names[struct.unpack('>I',m.group())[0]],R,r[12:15]))
    return out
