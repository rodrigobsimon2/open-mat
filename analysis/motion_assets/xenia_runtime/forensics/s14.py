import sys,os
sys.path.insert(0,os.path.dirname(__file__))
from match import *
from tools.ycx_reader import CORE_BONE_NAMES
W=rmats(0xaa548670); L=rlocals(W); X=rmats(0xaa545c60); BL=rmats(0xaa5daff0); W2=rmats(0xaa754be0)
print('world copies max diff',np.abs(W-W2).max())
core=[RIDX[n] for n in CORE_BONE_NAMES]
for i in core[:23]:
    print('%-16s L~X %.2f  L~bindL %.2f  X~bindL %.2f  X.T %s'%(RNAME[i],rot_angle(L[i,:3,:3],X[i,:3,:3]),rot_angle(L[i,:3,:3],BL[i,:3,:3]),rot_angle(X[i,:3,:3],BL[i,:3,:3]),np.round(X[i,3,:3],2)))
# identical poses A and B?
LB=rlocals(rmats(0xaa9a8650))
print('A vs B local rot max deg',max(rot_angle(L[i,:3,:3],LB[i,:3,:3]) for i in range(2,RN)))
print('Bip world A',W[1],'\nBip world B',rmats(0xaa9a8650)[1])
