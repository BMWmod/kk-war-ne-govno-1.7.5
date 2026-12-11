import sys,os,re,io,json
import numpy as np
HERE=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,HERE)
sys.path.insert(0,os.path.join(HERE,"gw"))
import vfs
from gwformats import ply as PLY, mdl as MDL
def mat4(m):
    M=np.eye(4); M[0,:3]=m[0:3]; M[1,:3]=m[3:6]; M[2,:3]=m[6:9]; M[3,:3]=m[9:12]; return M
def bake(folder,mdlname,res=1024,skipbones=()):
    data,_=vfs.read(folder+"/"+mdlname)
    tmp=os.path.join(HERE,"_tmp.mdl"); open(tmp,"wb").write(data)
    model=MDL.Model.read(tmp)
    fl=vfs.listdir(folder)
    mtlcache={}
    def tex_of(mat):
        mat=mat.lower()
        if mat in mtlcache: return mtlcache[mat]
        n=mat if mat.endswith(".mtl") else mat+".mtl"
        d,_=vfs.read(folder+"/"+n); t=None
        if d:
            m=re.search(r'\{diffuse\s+"([^"]+)"',d.decode("cp1251",errors="replace"))
            if m:
                p,_,_=vfs.findtex(folder,m.group(1)); t=p
        mtlcache[mat]=t; return t
    maps={}
    def get(t):
        if t not in maps: maps[t]={"pos":np.zeros((res,res,3),np.float32),"nrm":np.zeros((res,res,3),np.float32),"cov":np.zeros((res,res),bool),"best":np.full((res,res),-9.0,np.float32)}
        return maps[t]
    allp=[]
    def rec(b,Mp):
        M=mat4(b.matrix)@Mp
        if b.name.lower() in skipbones: return
        for v in b.views[:1]:
            d,_=vfs.read(folder+"/"+v.file)
            if d is None: continue
            try: p=PLY.parse(d)
            except Exception as e: print("ply err",v.file,e); continue
            vs=p.vertices()
            if not vs["uv"] or not vs["uv"][0]: continue
            P=np.array(vs["pos"],np.float64); P=np.c_[P,np.ones(len(P))]@M; P=P[:,:3]
            N=np.array(vs["normal"],np.float64)@M[:3,:3] if vs["normal"] else np.zeros_like(P)
            nn=np.linalg.norm(N,axis=1,keepdims=True); N=N/np.maximum(nn,1e-9)
            UV=np.array(vs["uv"][0],np.float64)
            allp.append(P)
            tris=np.array(p.triangles(),np.int64)
            for ms in p.meshes:
                if not ms.textures: continue
                t=tex_of(ms.textures[0])
                if not t: continue
                mp=get(t)
                for tr in tris[ms.first_face:ms.first_face+ms.face_count]:
                    uv=UV[tr].copy(); uv-=np.floor(uv.min(0)+1e-6)
                    px=uv*res
                    x0,y0=np.floor(px.min(0)).astype(int); x1,y1=np.ceil(px.max(0)).astype(int)
                    if x1-x0>res or y1-y0>res: continue
                    xs=np.arange(x0,x1+1); ys=np.arange(y0,y1+1)
                    X,Y=np.meshgrid(xs+0.5,ys+0.5)
                    a,b2,c=px
                    den=(b2[1]-c[1])*(a[0]-c[0])+(c[0]-b2[0])*(a[1]-c[1])
                    if abs(den)<1e-12: continue
                    w0=((b2[1]-c[1])*(X-c[0])+(c[0]-b2[0])*(Y-c[1]))/den
                    w1=((c[1]-a[1])*(X-c[0])+(a[0]-c[0])*(Y-c[1]))/den
                    w2=1-w0-w1
                    e=-0.6/max(1.0,np.sqrt(abs(den)))  # small dilation
                    m=(w0>=e)&(w1>=e)&(w2>=e)
                    if not m.any(): continue
                    yy,xx=np.nonzero(m)
                    W=np.stack([w0[m],w1[m],w2[m]],1)
                    gx=(xs[xx])%res; gy=(ys[yy])%res
                    nw=W@N[tr]; pw=W@P[tr]
                    better=nw[:,2]>mp["best"][gy,gx]
                    gy,gx,nw,pw=gy[better],gx[better],nw[better],pw[better]
                    mp["pos"][gy,gx]=pw; mp["nrm"][gy,gx]=nw; mp["cov"][gy,gx]=True; mp["best"][gy,gx]=nw[:,2]
        for c in b.children: rec(c,M)
    for b in model.bones: rec(b,np.eye(4))
    A=np.concatenate(allp) if allp else np.zeros((1,3))
    print("bbox",A.min(0).round(1),A.max(0).round(1))
    for t,m in maps.items(): print("  ",t,int(m["cov"].sum()))
    return maps,(A.min(0),A.max(0))
if __name__=="__main__":
    folder,mdl,out=sys.argv[1:4]; res=int(sys.argv[4]) if len(sys.argv)>4 else 1024
    maps,bb=bake(folder,mdl,res)
    np.savez_compressed(out,bbmin=bb[0],bbmax=bb[1],names=np.array(list(maps)),**{f"pos{i}":m["pos"] for i,m in enumerate(maps.values())},**{f"nrm{i}":m["nrm"] for i,m in enumerate(maps.values())},**{f"cov{i}":m["cov"] for i,m in enumerate(maps.values())})
