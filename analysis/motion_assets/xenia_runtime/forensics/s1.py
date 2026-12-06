from dump import *
B=bodies(); print(len(B))
prev=0
for at,n,R,p in sorted(B,key=lambda b:b[0]):
    print('%08x %+7x %-28s %s vt=%08x'%(at,at-prev,n,np.round(p,3),u32(at)[0])); prev=at
