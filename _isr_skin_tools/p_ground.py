import numpy as np, paintlib as pl, json, os, re, subprocess, sys, io
from PIL import Image
import vfs
REF_G=np.array([118,108,88],np.float32); REF_H=np.array([108,98,68],np.float32)
ENT=[  # name, def vpath, ref colour, texmod
 ("hmmwv_m998","entity/-vehicle/-modern/car_modern/usa/hmmwv_m998_tent/hmmwv_m998.def",REF_G),
 ("hmmwv_tow","entity/-vehicle/-modern/car_modern/usa/hmmwv_tow/hmmwv_tow.def",REF_G),
 ("m939","entity/-vehicle/-modern/car_modern/usa/m939/m939.def",REF_G),
 ("m939_eng","entity/-vehicle/-modern/car_modern/usa/m939_eng/m939_eng.def",REF_G),
 ("hemtt_refueller","entity/-vehicle/-modern/car_modern/usa/hemtt/hemtt_refueller.def",REF_G),
 ("patriot_truck","entity/-vehicle/-modern/car_modern/usa/patriot_truck/patriot_truck.def",REF_G),
 ("paladin","entity/-vehicle/-modern/art_modern/usa/paladin/paladin.def",REF_G),
 ("mrls","entity/-vehicle/-modern/art_modern/usa/mrls_new/mrls.def",REF_G),
 ("m113a","entity/-vehicle/-modern/btr_modern/usa/m113/m113a.def",REF_G),
 ("patriot_launcher","entity/-vehicle/-modern/cannon_modern/usa/patriot/patriot_launcher/patriot_launcher.def",REF_G),
 ("patriot_radar","entity/-vehicle/-modern/cannon_modern/usa/patriot/patriot_radar/patriot_radar.def",REF_G),
 ("hawk_rls","entity/-vehicle/-modern/cannon_modern/usa/hawk_rls/hawk_rls.def",REF_G),
 ("uh60","entity/-vehicle/-modern/air_modern/usa/uh60/uh60.def",REF_H),
 ("Apache","entity/-vehicle/-modern/air_modern/usa/apache/apache.def",REF_H),
]
CAMO=re.compile(r"m998_.*_w_co|m1025_g_co|patriot_truck|mrls/main|hemtt/body|truck/new_cabin|m113|patriot/|hawx_rls",re.I)
SRC={"texture/common/model/m113/m113.dds":"texture/common/model/m113/m113#m163.dds"}
SKIP=re.compile(r"enumerator|glass|tactical_abrams|/human|interior|chassis_b|wheel|track|/f-35|/a-10|decal|light|gratting|/hmmwv_turret/|interier|interior|salon|rockets|pult|ka50|skameika|mgun|pz4g|5c57f154|/urals/",re.I)
def dilate_lab(lab,n):
    for _ in range(n):
        m=lab.copy()
        m[1:]=np.maximum(m[1:],lab[:-1]); m[:-1]=np.maximum(m[:-1],lab[1:]); m[:,1:]=np.maximum(m[:,1:],lab[:,:-1]); m[:,:-1]=np.maximum(m[:,:-1],lab[:,1:])
        lab=np.where(lab==0,m,lab)
    return lab
def kmeans(X,k=3,it=12,seed=1):
    rs=np.random.RandomState(seed); C=X[rs.choice(len(X),k,replace=False)].copy()
    for _ in range(it):
        d=((X[:,None,:]-C[None])**2).sum(-1); l=d.argmin(1)
        for j in range(k):
            if (l==j).any(): C[j]=X[l==j].mean(0)
    return C
def process(tex,cov,ref,log):
    img=pl.load_tex(SRC.get(tex,tex)); A=np.asarray(img,np.float32)/255; rgb=A[...,:3]; L=pl.lum(rgb); H,W=L.shape
    h,s,v=pl.hsv(rgb)
    flag=(s>0.07)&(h>=18)&(h<=175)&(L>0.06)&(L<0.9)
    lab=pl.islands(cov); lab=dilate_lab(lab,3); lab=pl.up(lab,(W,H))
    ids,inv=np.unique(lab,return_inverse=True); inv=inv.reshape(lab.shape)
    tot=np.bincount(inv.ravel()); fr=np.bincount(inv.ravel(),weights=flag.ravel().astype(np.float64))/np.maximum(tot,1)
    isl=(fr[inv]>0.30)&(lab>0)
    lights=((s>0.5)&((h<18)|(h>320))&(L>0.25))|((h>185)&(h<275)&(s>0.25))|(L>0.9)
    camo=bool(CAMO.search(tex)); lo=0.012 if camo else 0.04
    r=(16 if camo else 6)*W//1024+1
    fb=flag|(pl.closing(flag,r)&(L>lo)&(L<0.3)&(s<0.4)) if camo else flag
    p=(isl&(L>lo)&~lights)|(flag&(s>0.11)&(lab>0))|((lab==0)&fb&~lights)
    if p.mean()<0.25: log.append(f"   skip {tex} paint={p.mean():.3f}"); return None
    X=rgb[p]; sub=X[::max(1,len(X)//60000)]
    C=kmeans(sub,k=5 if camo else 3); K=len(C)
    ch=C/np.maximum(C.sum(1,keepdims=True),1e-3); 
    Lc=pl.lum(C)
    if camo:
        sm=np.asarray(img.convert("RGB").filter(pl.ImageFilter.GaussianBlur(2.0)),np.float32)/255
        lbl=np.zeros((H,W),np.uint8); best=np.full((H,W),1e9,np.float32)
        for j in range(K):
            d=((sm-C[j])**2).sum(-1); m=d<best; lbl[m]=j; best[m]=d[m]
        E=np.zeros((H,W),np.float32)
        for j in range(K):
            m=p&(lbl==j); E[lbl==j]=np.median(L[m]) if m.any() else Lc[j]
        E=pl.blur(E,1.5); d=np.clip(L/np.maximum(E,0.03),0.35,1.4)
    else:
        num=pl.blur(np.where(p,L,0),24*W//1024+1); den=np.maximum(pl.blur(p.astype(np.float32),24*W//1024+1),1e-3)
        g=np.median(L[p]); E=0.5*num/den+0.5*g; d=np.clip(L/np.maximum(E,0.02),0.5,1.5)
    ml=np.median(L[p]); tl=np.clip(ml*1.12,0.33,0.42) if ref is REF_G else np.clip(ml*1.05,0.27,0.36)
    target=ref/255.; target=target*(tl/pl.lum(target))
    new=np.clip(target[None,None,:]*d[...,None],0,1)
    pm=pl.blur(p.astype(np.float32),0.8)[...,None]
    out=rgb*(1-pm)+new*pm
    res=Image.fromarray((np.clip(np.dstack([out,A[...,3:]]),0,1)*255).astype(np.uint8),"RGBA")
    log.append(f"   {tex} {W}x{H} paint={p.mean():.2f} camo={camo} medL={ml:.2f} target={np.round(target*255)}")
    return img,res,A[...,3].min()<0.99
if __name__=="__main__":
    write="--write" in sys.argv; only=[a for a in sys.argv[1:] if not a.startswith("--")]
    sheet=[]; done={}
    for name,dp,ref in ENT:
        if only and name not in only: continue
        d,_=vfs.read(dp); t=d.decode("cp1251","replace"); mdl=re.search(r'\{Extension\s+"([^"]+)"',t,re.I).group(1)
        folder=os.path.dirname(dp); npz=f"bk_{name}.npz"
        if not os.path.exists(npz): subprocess.run([sys.executable,"bake.py",folder,mdl,npz,"512"],capture_output=True)
        maps=pl.load_maps(npz); log=[name]
        for tex,m in maps.items():
            if SKIP.search(tex) or tex in done: continue
            try: r=process(tex,m["cov"],ref,log)
            except Exception as e: log.append(f"   ERR {tex} {e}"); continue
            if r is None: continue
            done[tex]=1; img,res,alpha=r
            sheet.append((tex,img,res))
            if write:
                b,e=os.path.splitext(tex); pl.save_dds(res,os.path.join(pl.MOD,"resource",b+"#isr.dds") if not pl.MOD.replace("\\","/").endswith("resource") else os.path.join(pl.MOD,b+"#isr.dds"),"DXT5" if alpha else "DXT1")
        print("\n".join(log),flush=True)
    n=len(sheet); cols=6; T=300; rows=(n+cols-1)//cols
    Wm=Image.new("RGB",(cols*(T+4),rows*(2*T+12)),(20,20,20))
    for i,(tex,a,b) in enumerate(sheet):
        x=(i%cols)*(T+4); y=(i//cols)*(2*T+12)
        Wm.paste(a.convert("RGB").resize((T,T)),(x,y)); Wm.paste(b.convert("RGB").resize((T,T)),(x,y+T+2))
    Wm.save("ground_sheet.png"); print("MOD",pl.MOD)
