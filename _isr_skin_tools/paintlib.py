import numpy as np, io, os, sys, struct
from PIL import Image, ImageFilter
HERE=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,HERE)
import vfs
MOD=vfs.MOD
def load_tex(p):
    d,_=vfs.read(p); return Image.open(io.BytesIO(d)).convert("RGBA")
def load_maps(npz):
    z=np.load(npz,allow_pickle=True); out={}
    for i,n in enumerate(z["names"]): out[str(n)]={"pos":z[f"pos{i}"],"nrm":z[f"nrm{i}"],"cov":z[f"cov{i}"]}
    return out
def up(a,size):
    # resize map HxWxC (float) to size with nearest
    if a.shape[0]==size[1] and a.shape[1]==size[0]: return a
    iy=(np.arange(size[1])*a.shape[0]//size[1]); ix=(np.arange(size[0])*a.shape[1]//size[0])
    return a[iy][:,ix]
def blur(a,r):
    im=Image.fromarray((np.clip(a,0,1)*255).astype(np.uint8)); return np.asarray(im.filter(ImageFilter.GaussianBlur(r)),np.float32)/255
def lum(rgb): return rgb[...,0]*0.299+rgb[...,1]*0.587+rgb[...,2]*0.114
def detail(L,r=10,lo=0.45,hi=1.7):
    Ll=blur(L,r); return np.clip(L/np.maximum(Ll,0.03),lo,hi)
def vnoise(x,y,seed=0):
    # smooth value noise on world coords
    rs=np.random.RandomState(seed); G=rs.rand(64,64)
    xi=np.floor(x).astype(int); yi=np.floor(y).astype(int); fx=x-xi; fy=y-yi
    fx=fx*fx*(3-2*fx); fy=fy*fy*(3-2*fy)
    g=lambda a,b:G[a%64,b%64]
    return (g(xi,yi)*(1-fx)+g(xi+1,yi)*fx)*(1-fy)+(g(xi,yi+1)*(1-fx)+g(xi+1,yi+1)*fx)*fy
def fbm(x,y,seed=0):
    return (vnoise(x,y,seed)+0.5*vnoise(x*2.1,y*2.1,seed+1)+0.25*vnoise(x*4.3,y*4.3,seed+2))/1.75
def save_dds(img,path,fmt="DXT1"):
    """DDS with full mip chain (PIL writes level by level)."""
    img=img.convert("RGBA"); w,h=img.size; lv=[]; im=img
    while True:
        b=io.BytesIO(); im.save(b,"DDS",pixel_format=fmt); raw=b.getvalue()
        if not lv: head=bytearray(raw[:128])
        lv.append(raw[128:])
        if im.size==(1,1): break
        im=im.resize((max(1,im.width//2),max(1,im.height//2)),Image.LANCZOS)
    fl=struct.unpack_from("<I",head,8)[0]|0x20000; struct.pack_into("<I",head,8,fl)
    struct.pack_into("<I",head,28,len(lv))
    caps=struct.unpack_from("<I",head,108)[0]|0x400008; struct.pack_into("<I",head,108,caps)
    os.makedirs(os.path.dirname(path),exist_ok=True)
    open(path,"wb").write(bytes(head)+b"".join(lv))
def out_path(vpath,mod="isr"):
    b,e=os.path.splitext(vpath); return os.path.join(MOD,b+"#"+mod+".dds")
def preview(items,axes=(0,1,2),size=700,bg=(70,90,110)):
    """items: list of (rgb HxWx3 float, pos, cov). Top view (looking down up-axis) and side view."""
    P=np.concatenate([p[c] for _,p,c in items]); C=np.concatenate([r[c] for r,_,c in items])
    ok=np.all(np.abs(P)<1e5,axis=1); P=P[ok]; C=C[ok]
    f,s,u=axes
    mn=P.min(0); mx=P.max(0); sc=(size-20)/max(mx[f]-mn[f],mx[s]-mn[s],1e-6)
    views=[]
    for a,b,depth,sign in ((f,s,u,1),(f,u,s,1),(f,s,u,-1)):
        W=size; Hh=int((mx[b]-mn[b])*sc)+20
        img=np.zeros((Hh,W,3),np.float32)+np.array(bg)/255.; zb=np.full((Hh,W),-1e9)
        X=((P[:,a]-mn[a])*sc+10).astype(int); Y=(Hh-1-((P[:,b]-mn[b])*sc+10)).astype(int)
        D=P[:,depth]*sign; o=np.argsort(D)
        X,Y,Cc=X[o],Y[o],C[o]
        for dx in (0,1):
            for dy in (0,1):
                xx=np.clip(X+dx,0,W-1); yy=np.clip(Y+dy,0,Hh-1); img[yy,xx]=Cc
        views.append(Image.fromarray((np.clip(img,0,1)*255).astype(np.uint8)))
    Hh=sum(v.height for v in views)+10*len(views); out=Image.new("RGB",(size,Hh),(0,0,0)); y=0
    for v in views: out.paste(v,(0,y)); y+=v.height+10
    return out

SAND=np.array([222,186,146])/255.; BROWN=np.array([172,118,84])/255.; GREEN=np.array([170,176,144])/255.; UNDER=np.array([168,174,180])/255.
IAF_BLUE=np.array([0,56,160])/255.
def sstep(e0,e1,x):
    t=np.clip((x-e0)/(e1-e0),0,1); return t*t*(3-2*t)
def camo3(pos,scale=62.,seed=3,q=(0.33,0.70),cols=None,soft=0.012):
    cols=cols or (BROWN,SAND,GREEN)
    n=fbm(pos[...,0]/scale+11.3,(pos[...,1]+0.8*pos[...,2])/scale+5.7,seed)
    ok=np.isfinite(n)&(np.abs(pos).max(-1)<1e5)&(np.abs(pos).sum(-1)>0); a,b=np.quantile(n[ok],q) if ok.any() else (0.4,0.6)
    wa=sstep(a-soft,a+soft,n)[...,None]; wb=sstep(b-soft,b+soft,n)[...,None]
    out=cols[0]*(1-wa)+cols[1]*wa
    out=out*(1-wb)+cols[2]*wb
    return out.astype(np.float32)
def pad(rgb,mask,iters=10):
    """Edge padding: spread colours of mask pixels into the neighbouring non-mask pixels."""
    rgb=rgb.copy(); m=mask.copy()
    for _ in range(iters):
        acc=np.zeros_like(rgb); cnt=np.zeros(m.shape,np.float32)
        for dy,dx in ((0,1),(0,-1),(1,0),(-1,0),(1,1),(1,-1),(-1,1),(-1,-1)):
            sm=np.roll(m,(dy,dx),(0,1)); acc+=np.roll(rgb,(dy,dx),(0,1))*sm[...,None]; cnt+=sm
        new=(~m)&(cnt>0)
        rgb[new]=acc[new]/cnt[new][:,None]; m=m|new
    return rgb,m
def hexagram(dx,dy,r):
    # filled Star of David of circumradius r
    def tri(sx):
        # triangle pointing up (sx=1) or down (-1)
        y=dy*sx
        return (y>=-r/2)&(y+np.sqrt(3)*np.abs(dx)<=r)
    return tri(1)|tri(-1)
def roundel(rgb,pos,nrm,center,r,plane,facing,star_frac=0.78):
    """plane: (i,j) world axes spanning the roundel; facing: (axis,sign) the normal must point to."""
    i,j=plane; ax,sg=facing
    dx=pos[...,i]-center[i]; dy=pos[...,j]-center[j]
    k=3-i-j
    near=(np.abs(pos[...,k]-center[k])<r*2.5) if center[k] is not None else True
    m=(dx*dx+dy*dy<=r*r)&(nrm[...,ax]*sg>0.6)&near
    rgb[m]=1.0
    ring=m&(dx*dx+dy*dy>=(r*0.86)**2); 
    st=m&hexagram(dx,dy,r*star_frac)
    inner=m&hexagram(dx,dy,r*star_frac*0.0)
    rgb[st]=IAF_BLUE
    return m

def islands(cov):
    """Connected components of a bool mask (4-neighbour), by min-label propagation at half resolution."""
    h,w=cov.shape; c=cov[::2,::2]
    lab=np.where(c,np.arange(c.size).reshape(c.shape)+1,0).astype(np.int64)
    big=np.int64(1)<<40
    for _ in range(4000):
        l=np.where(c,lab,big); n=l.copy()
        n[1:]=np.minimum(n[1:],l[:-1]); n[:-1]=np.minimum(n[:-1],l[1:])
        n[:,1:]=np.minimum(n[:,1:],l[:,:-1]); n[:,:-1]=np.minimum(n[:,:-1],l[:,1:])
        n=np.where(c,n,0)
        if (n==lab).all(): break
        lab=n
    return np.repeat(np.repeat(lab,2,0),2,1)[:h,:w]
def island_vote(flag,cov,hi=0.6,lo=0.12):
    lab=islands(cov); out=flag.copy()
    ids,inv=np.unique(lab,return_inverse=True); inv=inv.reshape(lab.shape)
    tot=np.bincount(inv.ravel()); pos=np.bincount(inv.ravel(),weights=flag.ravel().astype(np.float64))
    frac=pos/np.maximum(tot,1)
    f=frac[inv]
    out=np.where(f>hi,True,np.where(f<lo,False,flag))
    return out&cov

SINAI=np.array([124,116,96])/255.
HELI_UH=np.array([122,112,78])/255.
HELI_AH=np.array([104,96,72])/255.
def hsv(rgb):
    mx=rgb.max(-1); mn=rgb.min(-1); d=mx-mn; s=d/np.maximum(mx,1e-6)
    r,g,b=rgb[...,0],rgb[...,1],rgb[...,2]
    h=np.zeros_like(mx); dd=np.maximum(d,1e-6)
    h=np.where(mx==r,((g-b)/dd)%6,np.where(mx==g,(b-r)/dd+2,(r-g)/dd+4))*60
    return h,s,mx
def closing(mask,r):
    im=Image.fromarray(mask.astype(np.uint8)*255)
    k=2*r+1
    im=im.filter(ImageFilter.MaxFilter(k)).filter(ImageFilter.MinFilter(k))
    return np.asarray(im)>127
def repaint(img,target,camo_r=0,hue=(18,175),smin=0.07,lmin=0.06,lmax=0.92,det_r=14,det=(0.5,1.55),keep=None,gain=1.0):
    """Uniform repaint of the painted (olive/green/tan/brown) areas, keeping panel detail and shading."""
    A=np.asarray(img.convert("RGBA"),np.float32)/255; rgb=A[...,:3]; L=lum(rgb)
    h,s,v=hsv(rgb)
    p=(s>smin)&(h>=hue[0])&(h<=hue[1])&(L>lmin)&(L<lmax)
    if camo_r:
        dark=(L>0.035)&(L<0.30)&(s<0.35)
        c=closing(p,camo_r)
        p=p|(c&dark)
    if keep is not None: p&=~keep
    pm=blur(p.astype(np.float32),1.0)
    # masked local mean of luminance
    num=blur(np.where(p,L,0),det_r); den=np.maximum(blur(p.astype(np.float32),det_r),1e-3)
    d=np.clip(L/np.maximum(num/den,0.02),det[0],det[1])
    # keep some of the large-scale light/dark of the original
    Lg=num/den; mg=np.median(Lg[p]) if p.any() else 0.3
    shade=np.clip(0.75+0.25*Lg/max(mg,1e-3),0.7,1.2)
    new=target[None,None,:]*d[...,None]*shade[...,None]*gain
    out=rgb*(1-pm[...,None])+np.clip(new,0,1)*pm[...,None]
    return Image.fromarray((np.clip(np.dstack([out,A[...,3:]]),0,1)*255).astype(np.uint8),"RGBA"),p
