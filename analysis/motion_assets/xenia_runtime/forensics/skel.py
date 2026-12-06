"""Runtime fighter skeleton poses from the dump. Run with cwd = repo."""
import sys, os
sys.path.insert(0,'/home/rodrigosimon/open-mat'); sys.path.insert(0,os.path.dirname(__file__))
from dump import *
from tools.export_paired_motion_library import _fighter_model
from tools.ycx_reader import bone_hash
np.set_printoptions(suppress=True,linewidth=220,precision=3)
model=_fighter_model(); BONES=model.bones
NB=len(BONES); PARENT=[b.parent for b in BONES]; NAME=[b.name for b in BONES]
def mats(g,n=NB): return f32(g,16*n).reshape(n,4,4).astype('f8')
def locals_of(W):
    L=np.empty_like(W)
    for i,p in enumerate(PARENT):
        L[i]=W[i] if p<0 else W[i]@np.linalg.inv(W[p])   # row-vector convention
    return L
def rot_angle(Ra,Rb):
    c=(np.trace(Ra@Rb.T)-1)/2; return np.degrees(np.arccos(np.clip(c,-1,1)))
if __name__=='__main__':
    print(NB, NAME[:8], PARENT[:8])
    tab=u32(0xaa5ccb34-0x0,NB)
    print('hash table match:',sum(bone_hash(n)==h for n,h in zip(NAME,tab)),'/',NB)
    for label,g in (('A world',0xaa548670),('A local?',0xaa545c60),('A bindlocal?',0xaa5daff0),('A bind?',0xaa5cff10),('A bind2',0xaa6159c0),('A x',0xaa54b080)):
        W=mats(g); L=locals_of(W)
        bp=np.array([b.pos_cm for b in BONES])
        print(label,'local-from-parent T vs bind pos: median %.3f max %.3f | raw T vs bind pos: median %.3f max %.3f'%(np.median(np.linalg.norm(L[1:,3,:3]-bp[1:],axis=1)),np.linalg.norm(L[1:,3,:3]-bp[1:],axis=1).max(),np.median(np.linalg.norm(W[1:,3,:3]-bp[1:],axis=1)),np.linalg.norm(W[1:,3,:3]-bp[1:],axis=1).max()))
    for i in range(12): print(i,NAME[i],PARENT[i],BONES[i].pos_cm,BONES[i].rot_euler_rad)
