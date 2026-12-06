import json, numpy as np, collections
caps={}
for b in json.load(open('godot/assets/fighters/ragdoll_bodies.json')):
    nm=b['bone'].replace('ForeTwist','Wrist').replace('CalfTwist','Ankle')
    caps['Ragdoll_'+nm]=[(np.array([c[0],-c[2],c[1]]),np.array([c[3],-c[5],c[4]]),c[6]) for c in b['capsules']]
def segd(p1,q1,p2,q2):
    d1=q1-p1; d2=q2-p2; r=p1-p2; a=d1@d1; e=d2@d2; f=d2@r
    if a<1e-12 and e<1e-12: return np.linalg.norm(r)
    if a<1e-12: s=0; t=np.clip(f/e,0,1)
    else:
        c=d1@r
        if e<1e-12: t=0; s=np.clip(-c/a,0,1)
        else:
            b=d1@d2; den=a*e-b*b; s=np.clip((b*f-c*e)/den,0,1) if den>1e-12 else 0
            t=(b*s+f)/e
            if t<0: t=0; s=np.clip(-c/a,0,1)
            elif t>1: t=1; s=np.clip((b-c)/a,0,1)
    return np.linalg.norm(p1+d1*s-p2-d2*t)
def world(body):
    R=np.array(body['rotation']).reshape(3,3).T; p=np.array(body['position'])
    return [(R@a+p,R@b+p,r) for a,b,r in caps.get(body['name'],[])]
L=[json.loads(l) for l in open('analysis/motion_assets/xenia_runtime/poses.jsonl')]
print(len(L),'samples over %.0f s'%(L[-1]['time']-L[0]['time']))
rows=[]
for s in L:
    inst=collections.defaultdict(dict)
    live=[b for b in s['bodies'] if b['name'] in caps]
    # group into instances: consecutive addresses within 0x6000 of a 'Ragdoll_Bip' root
    live.sort(key=lambda b:b['at']); groups=[]
    for b in live:
        if groups and b['at']-groups[-1][-1]['at']<0x1000 and b['name'] not in {x['name'] for x in groups[-1]}: groups[-1].append(b)
        else: groups.append([b])
    f=[]
    for g in groups:
        d={b['name']:b for b in g}
        if len(g)>=25 and 'Ragdoll_Bip Pelvis' in d:
            p=d['Ragdoll_Bip Pelvis']['position']
            if abs(p[0])>0.02 or abs(p[2]-0.916)>0.02: f.append(d)
    if len(f)<2: rows.append(None); continue
    f.sort(key=lambda d:np.hypot(d['Ragdoll_Bip Pelvis']['position'][0],d['Ragdoll_Bip Pelvis']['position'][2]-0))
    # pick the two closest to each other
    best=min(((np.linalg.norm(np.array(a['Ragdoll_Bip Pelvis']['position'])-np.array(b['Ragdoll_Bip Pelvis']['position'])),i,j) for i,a in enumerate(f) for j,b in enumerate(f) if i<j))
    A,B=f[best[1]],f[best[2]]
    WA={n:world(b) for n,b in A.items()}; WB={n:world(b) for n,b in B.items()}
    tot=0; worst=(0,'')
    for na,ca in WA.items():
        for nb,cb in WB.items():
            dep=max((r1+r2-segd(a1,b1,a2,b2) for a1,b1,r1 in ca for a2,b2,r2 in cb),default=0)
            if dep>0:
                tot+=dep
                if dep>worst[0]: worst=(dep,na[12:]+'/'+nb[12:])
    hh=lambda d: np.linalg.norm(np.array(d['Ragdoll_Bip L Hand']['position'])-np.array(d['Ragdoll_Bip R Hand']['position']))
    rows.append((s['time']-L[0]['time'],A['Ragdoll_Bip Pelvis']['position'][1],B['Ragdoll_Bip Pelvis']['position'][1],A['Ragdoll_Bip Head']['position'][1],B['Ragdoll_Bip Head']['position'][1],best[0],tot*100,worst[0]*100,worst[1],hh(A)*100,hh(B)*100))
ok=[r for r in rows if r]
print(len(ok),'with two fighters')
print('t  pelvA pelvB headA headB dist  overlap_cm worst_cm pair  handsA handsB')
step=max(1,len(ok)//45)
for r in ok[::step]: print('%4.0f %.2f %.2f %.2f %.2f %.2f  %6.1f %5.1f %-22s %4.0f %4.0f'%r)
ov=np.array([r[6] for r in ok]); w=np.array([r[7] for r in ok])
print('overlap total cm: median %.1f p90 %.1f max %.1f | deepest single pair: median %.1f p90 %.1f max %.1f'%(np.median(ov),np.percentile(ov,90),ov.max(),np.median(w),np.percentile(w,90),w.max()))
