# sleeve.py ART OUT R,G,B side x0,y0,x1,y1 [...]: repaint a sleeve band.
#  side R: paper to the right of the sleeve edge (front image-right sleeve); L: to the left.
#  Edge per row = first paper pixel from the fabric side, smoothed by a quadratic fit
#  with outliers (print over the outline) dropped. Fabric side: grey grid lines kept,
#  everything else -> fabric; 2 px outline at the edge; paper beyond.
import sys,subprocess
art,out=sys.argv[1:3]; fab=bytes(map(int,sys.argv[3].split(',')))
raw=bytearray(subprocess.run(['ffmpeg','-v','error','-i',art,'-f','rawvideo','-pix_fmt','rgb24','-'],capture_output=True).stdout)
W=1024
def px(x,y): p=(y*W+x)*3; return raw[p:p+3]
def paper(x,y): return min(px(x,y))>235
def grid(x,y):
    c=px(x,y); return sum(c)/3>78 and max(c)-min(c)<25
def solve(A,b):
    n=len(b)
    M=[A[i][:]+[b[i]] for i in range(n)]
    for i in range(n):
        piv=max(range(i,n),key=lambda r:abs(M[r][i])); M[i],M[piv]=M[piv],M[i]
        for r in range(n):
            if r!=i:
                f=M[r][i]/M[i][i]
                for c in range(i,n+1): M[r][c]-=f*M[i][c]
    return [M[i][n]/M[i][i] for i in range(n)]
def fit(pts):
    for _ in range(4):
        A=[[0.0]*3 for _ in range(3)]; b=[0.0]*3
        for y,e in pts:
            v=[1,y,y*y]
            for i in range(3):
                b[i]+=v[i]*e
                for j in range(3): A[i][j]+=v[i]*v[j]
        c=solve(A,b)
        res=[abs(c[0]+c[1]*y+c[2]*y*y-e) for y,e in pts]
        lim=max(1.5,sorted(res)[int(len(res)*0.7)]*2)
        pts=[p for p,r in zip(pts,res) if r<=lim]
    return c
args=sys.argv[4:]
for k in range(0,len(args),2):
    side=args[k]; x0,y0,x1,y1=map(int,args[k+1].split(','))
    pts=[]
    for y in range(y0,y1):
        xs=range(x0,x1) if side=='R' else range(x1-1,x0-1,-1)
        for x in xs:
            if paper(x,y) and all(paper(x+(d if side=='R' else -d),y) for d in (1,2,3)):
                pts.append((y,x)); break
    c=fit(pts)
    for y in range(y0,y1):
        e=round(c[0]+c[1]*y+c[2]*y*y)
        for x in range(x0,x1):
            p=(y*W+x)*3
            inside = x<e-2 if side=='R' else x>e+1
            edge = (e-2<=x<e) if side=='R' else (e<=x<=e+1)
            if edge: raw[p:p+3]=b'\x1a\x1a\x1a'
            elif inside:
                if not grid(x,y): raw[p:p+3]=fab
            else: raw[p:p+3]=b'\xff\xff\xff'
subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1024x1024','-i','-',out],input=bytes(raw),check=True)
