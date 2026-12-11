import numpy as np, paintlib as pl
from PIL import Image
T="texture/common/model/f-16c/body.dds"
m=pl.load_maps("f16.npz")[T]; pos,nrm,cov=m["pos"],m["nrm"],m["cov"]
t=pl.load_tex(T); A=np.asarray(t,np.float32)/255; rgb=A[...,:3].copy(); L=pl.lum(rgb)
sat=rgb.max(-1)-rgb.min(-1)
paint=cov&(L>0.22)&(sat<0.16)
# keep radome, nozzle
paint&=~(pos[...,0]>141)
fin0=(pos[...,2]>62)&(pos[...,0]<-40)&cov
paint|=fin0&(L>0.2)
pm=pl.blur(paint.astype(np.float32),1.2)
det=pl.detail(L,r=8,lo=0.72,hi=1.0)
fin=(pos[...,2]>62)&(pos[...,0]<-40)
det=np.where(fin,1.0,det)
col=pl.camo3(pos,scale=36.,seed=5,q=(0.27,0.72))
under=pl.island_vote(((nrm[...,2]<-0.2)|((pos[...,2]<40)&(nrm[...,2]<0.5)))&cov,cov).astype(np.float32)
under=pl.sstep(0.3,0.7,pl.blur(under,2.0))[...,None]
col=col*(1-under)+pl.UNDER*under
shade=0.80+0.35*np.clip(pl.blur(L,16),0,1)   # keep a bit of large-scale shading
new=col*det[...,None]*shade[...,None]
for sy in (1,-1):
    pl.roundel(new,pos,nrm,(-30,56*sy,None),6.0,(0,1),(2,1))
    pl.roundel(new,pos,nrm,(-30,56*sy,None),6.0,(0,1),(2,-1))
out=rgb*(1-pm[...,None])+new*pm[...,None]
core=paint&(pm>0.97)
filled,reach=pl.pad(np.where(core[...,None],new,0),core,iters=8)
gut=(~cov)&reach
out[gut]=filled[gut]
pl.preview([(out,pos,cov)]).save("f16_isr.png")
img=Image.fromarray((np.clip(np.dstack([out,A[...,3:]]),0,1)*255).astype(np.uint8),"RGBA")
img.save("f16_isr_tex.png"); pl.save_dds(img,pl.out_path(T),"DXT5" if A[...,3].min()<0.99 else "DXT1")
print("alpha min",A[...,3].min())
