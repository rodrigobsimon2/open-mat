import struct, json, sys
img=open('extracted/default.memory.bin','rb').read(); B=0x82000000
w=lambda a: struct.unpack_from('>I',img,a-B)[0]
idx=json.load(open(sys.argv[1]))
out={}
src=None
for a in range(0x82edc01c,0x82eddb6c,4):
    i=w(a); op=i>>26; ra=(i>>16)&31; d=i&0xffff; sd=d-0x10000 if d&0x8000 else d
    if op in (48,32,40,34) and ra==10: src=sd
    elif op in (52,36,44,38) and ra==9 and src is not None:
        p=src//4; k=idx[p]
        out[hex(0x8333a0b0+sd)]={'param':hex(p),'key':k[1],'sub':k[2],'value':k[3]}
        src=None
json.dump(out,open(sys.argv[2],'w'),indent=0)
print(len(out))
for g in ['0x8333b7d8','0x8333b7e0','0x8333b7ec','0x8333b7f0','0x8333b7f4','0x8333b7f8','0x8333b7fc','0x8333b800','0x8333b804','0x8333b970','0x8333b978','0x8333b97c','0x8333b824']:
    print(g,out.get(g))
