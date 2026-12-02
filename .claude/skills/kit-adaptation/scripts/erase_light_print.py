# letters.py ART OUT R,G,B x0,y0,x1,y1 ...: paper = near-white flood-filled from the image border;
# in each box, non-paper pixels brighter than the fabric (+18) -> fabric (light prints on dark cloth).
import sys,subprocess
from collections import deque
art,out=sys.argv[1:3]; fab=bytes(map(int,sys.argv[3].split(',')))
raw=bytearray(subprocess.run(['ffmpeg','-v','error','-i',art,'-f','rawvideo','-pix_fmt','rgb24','-'],capture_output=True).stdout)
W=H=1024; lumf=sum(fab)/3
def lum(i): return (raw[i*3]+raw[i*3+1]+raw[i*3+2])/3
paper=bytearray(W*H); q=deque()
for x in range(W):
    for y in (0,H-1): q.append(y*W+x)
for y in range(H):
    for x in (0,W-1): q.append(y*W+x)
while q:
    i=q.popleft()
    if paper[i] or lum(i)<200: continue
    paper[i]=1; x,y=i%W,i//W
    if x>0: q.append(i-1)
    if x<W-1: q.append(i+1)
    if y>0: q.append(i-W)
    if y<H-1: q.append(i+W)
for box in sys.argv[4:]:
    x0,y0,x1,y1=map(int,box.split(','))
    for y in range(y0,y1):
        for x in range(x0,x1):
            i=y*W+x
            if not paper[i] and lum(i)>lumf+6: raw[i*3:i*3+3]=fab
subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1024x1024','-i','-',out],input=bytes(raw),check=True)
