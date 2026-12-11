import os,zipfile,json,re
S=os.path.dirname(os.path.abspath(__file__))
IDX=json.load(open(S+"/pakidx.json"))
MOD="C:/Steam/steamapps/common/Men of War Assault Squad 2/mods/kk-war-ne-govno-1.7.5/resource"
_z={}
_modtex=None
def modpak():
    # mod's own texture.pak
    global _modtex
    if _modtex is None:
        _modtex={}
        for p in ("texture.pak",):
            fp=os.path.join(MOD,p)
            if os.path.exists(fp):
                z=zipfile.ZipFile(fp); _z[fp]=z
                for n in z.namelist(): _modtex[n.lower()]=(fp,n)
    return _modtex
def read(v):
    v=v.lower().lstrip("/")
    p=os.path.join(MOD,v)
    if os.path.exists(p): return open(p,"rb").read(),"mod"
    if v in modpak():
        fp,n=modpak()[v]; return _z[fp].read(n),"modpak"
    if v in IDX:
        fp,n=IDX[v]
        fp=os.path.join(MOD,"..",fp) if not os.path.isabs(fp) else fp
        fp=os.path.normpath(os.path.join(MOD,"..",os.path.relpath(IDX[v][0],".."))) if False else IDX[v][0]
        if fp not in _z: _z[fp]=zipfile.ZipFile(os.path.join(MOD,"..",fp) if not os.path.exists(fp) else fp)
        return _z[fp].read(n),"base"
    return None,None
def listdir(v):
    v=v.lower().strip("/")+"/"
    out={}
    for k in IDX:
        if k.startswith(v) and "/" not in k[len(v):] and k!=v: out[k[len(v):]]="base"
    for k in modpak():
        if k.startswith(v) and "/" not in k[len(v):] and k!=v: out[k[len(v):]]="modpak"
    p=os.path.join(MOD,v)
    if os.path.isdir(p):
        for f in os.listdir(p):
            if os.path.isfile(os.path.join(p,f)): out[f.lower()]="mod"
    return out
EXT=(".dds",".tga",".png",".bmp",".jpg")
def findtex(folder,name):
    name=name.strip().lower()
    if name.startswith("$"): base=name[1:].lstrip("/"); cands=[base, "texture/common/"+base]
    else: cands=[folder.strip("/")+"/"+name, "texture/common/"+name]
    for c in cands:
        for e in ("",)+EXT:
            d,src=read(c+e)
            if d is not None: return c+e,src,d
    return None,None,None
