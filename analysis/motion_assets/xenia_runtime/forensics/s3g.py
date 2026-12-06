"""Q5: per-fighter state words that change between dumps; Q4: bit30 per fighter."""
import sys,os,pickle,collections
sys.path.insert(0,os.path.dirname(__file__))
from s3d import *
out,stress=pickle.load(open('/tmp/claude-1000/s/207067807538/scratchpad/forensics/s3f.pkl','rb'))
clip={(i,w):(n,f) for i,w,n,f,e in out}
D=[Dump(S3+'heap_%02d.bin'%i) for i in range(14)]
d=D[0]; w=np.frombuffer(d.blob,dtype='>u4'); pages=sorted(d.off,key=d.off.get)
for who in 'AB':
    obj=FIGHT[who][0]
    refs=[pages[int(i)*4>>16]+(int(i)*4&0xFFFF) for i in np.flatnonzero(w==obj)]
    print(who,'refs to ragdoll obj:',[hex(r) for r in refs])
    for r in refs:
        base=r-0xbb4
        if not d.rd(base,4): continue
        vt=d.u32(base); print('  candidate fighter object %08x vtable %08x'%(base,vt))
        if not (0x82000000<=vt<0x83400000): continue
        size=0x4400; M=np.array([np.frombuffer(x.rd(base,size),dtype='>u4') for x in D])
        var=[j for j in range(M.shape[1]) if len(set(M[:,j].tolist()))>1]
        ints=[j for j in var if all((v<2000000) for v in M[:,j].tolist())]
        print('   words varying across dumps: %d; small-int ones: %d'%(len(var),len(ints)))
        for j in ints:
            vals=M[:,j].tolist()
            if max(vals)>=1000: print('    +0x%04x: %s'%(j*4,vals))
        print('   clips:',[clip[(i,who)][0].split(':')[1] for i in range(14)])
        print('   timer +0x3f60 floats:',np.round([x.f(base+0x3f60,1)[0] for x in D],3))
