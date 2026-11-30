import struct,json,sys
b=open('extracted/mpc_catalogs/static_x/root/sys/prtb','rb').read()
keys=[]
o=0x860
while o<0x239c:
    k=b[o:o+4]
    if not all(32<=c<127 for c in k): break
    st,cnt=struct.unpack_from('>HH',b,o+4)
    keys.append((k.decode(),st,cnt)); o+=8
def val(i,base=0x860):
    raw=b[base+4*i:base+4*i+4]
    f=struct.unpack('>f',raw)[0]; n=struct.unpack('>i',raw)[0]
    return f if (abs(f)>1e-6 and abs(f)<1e7) or n==0 else n
out={k:[val(st+j) for j in range(max(cnt,1))] for k,st,cnt in keys}
json.dump(out,open(sys.argv[1],'w'),indent=0)
for k in ['C001','C002','C003','C004','C005','C007','C009','J001','J003']:
    print(k,out.get(k))
print(len(keys), keys[-1], hex(o))
