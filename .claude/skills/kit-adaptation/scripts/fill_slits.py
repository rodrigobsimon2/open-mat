# slit.py ART OUT R,G,B x0,y0,x1,y1 ...: in each box, white runs enclosed left and right by
# non-white pixels of the same row (the inside of a slit) -> fabric.
import sys,subprocess
art,out=sys.argv[1:3]; fab=bytes(map(int,sys.argv[3].split(',')))
raw=bytearray(subprocess.run(['ffmpeg','-v','error','-i',art,'-f','rawvideo','-pix_fmt','rgb24','-'],capture_output=True).stdout)
W=1024
def white(x,y): p=(y*W+x)*3; return min(raw[p:p+3])>170
for box in sys.argv[4:]:
    x0,y0,x1,y1=map(int,box.split(','))
    for y in range(y0,y1):
        x=x0
        while x<x1:
            if white(x,y):
                s=x
                while x<x1 and white(x,y): x+=1
                if s>x0 and x<x1 and not white(s-1,y) and not white(x,y):
                    for k in range(s,x): raw[(y*W+k)*3:(y*W+k)*3+3]=fab
            x+=1
subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1024x1024','-i','-',out],input=bytes(raw),check=True)
