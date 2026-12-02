# thumb.py ART OUT: STORE picture of a kit (SKILL.md step 6): the front view (left half; the back is painted white), its bounding box padded to a square, 384 px.
import sys, subprocess
art,out=sys.argv[1:3]
raw=subprocess.run(['ffmpeg','-v','error','-i',art,'-f','rawvideo','-pix_fmt','gray','-'],capture_output=True).stdout
W=1024
xs=[];ys=[]
for y in range(0,1024,2):
    for x in range(0,512,2):
        if raw[y*W+x]<200: xs.append(x); ys.append(y)
x0,x1,y0,y1=min(xs),max(xs),min(ys),max(ys)
side=max(x1-x0,y1-y0)+40
cx=(x0+x1)//2; cy=(y0+y1)//2
X=cx-side//2; Y=cy-side//2
subprocess.run(['ffmpeg','-v','error','-y','-i',art,'-vf',f'drawbox=x=512:y=0:w=512:h=1024:color=white:t=fill,pad=1024+{2*side}:1024+{2*side}:{side}:{side}:white,crop={side}:{side}:{X+side}:{Y+side},scale=384:384',out],check=True)
print(out,x0,y0,x1,y1)
