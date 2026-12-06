import sys,os,collections
sys.path.insert(0,os.path.dirname(__file__))
from s3d import *
D=[Dump(S3+'heap_%02d.bin'%i) for i in range(14)]
for who,base in (('A',0xae88e280),('B',0xae94cc10)):
    M=np.array([np.frombuffer(x.rd(base,0x4400),dtype='>u4') for x in D])
    print(who,'+0x3ad0',M[:,0x3ad0//4].tolist(),'+0x2f04',M[:,0x2f04//4].tolist())
    for j in range(M.shape[1]):
        v=M[:,j].tolist()
        if len(set(v))>1 and j*4<0x42b0 and (all(100<=x<=260 for x in v) or all(x==0 or 500000<=x<=1100000 for x in v)): print('   +0x%04x %s'%(j*4,v))
# filters per fighter from jsonl
from s3 import load,live,BODY
L=load(); c={}
for s in L:
    for r in live(s)[:2]:
        k=tuple(BODY[i] for i,f in enumerate(r['filters']) if f&0x40000000); c.setdefault(r['at'],collections.Counter())[k]+=1
for at,cc in c.items(): print(hex(at),cc.most_common(6))
