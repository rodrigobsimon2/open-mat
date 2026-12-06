import json
from dump import *
L=json.loads(open(D+'poses.jsonl').readline())
B={b[0]:b for b in bodies()}
n=0
for b in L['bodies']:
    if b['at'] in B:
        d=np.linalg.norm(B[b['at']][3]-np.array(b['position']))
        if d>1e-3 or abs(b['position'][0])>0.02 and n<400: print('%08x %-26s dump %s jsonl %s'%(b['at'],b['name'],np.round(B[b['at']][3],3),b['position'])); n+=1
    else: print('missing %08x'%b['at'])
print(len(L['bodies']),len(B))
