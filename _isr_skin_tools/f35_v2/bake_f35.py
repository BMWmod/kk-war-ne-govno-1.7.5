# bake_f35.py -- py -3 bake_f35.py <out.npz> [res=4096]
# Bakes, for every texel of the F-35's body texture ($/model/f-35b/body), the world position and normal of the
# model surface (f-35c_support.mdl from the Cold War pak), supersampled, then turns the low-vis IAF roundels of
# the 2026-12-09 skin into anti-aliased coverage at 1024 (same centres, radius and star as p_air3.py).
import sys, os, re, zipfile, tempfile
import numpy as np
sys.path.insert(0, "C:/Users/nikit/AppData/Roaming/Blender Foundation/Blender/5.3/extensions/user_default/gemwerk_io")
from formats import mdl as MDL, ply as PLY

CW = "C:/Steam/steamapps/common/Men of War Assault Squad 2/mods/cold war 1_7_5/resource/"
PAK = zipfile.ZipFile(CW + "entity/-vehicle/-modern/air_modern.pak")
NAMES = {n.lower(): n for n in PAK.namelist()}
FOLDER = "air_modern/usa/f-35c/"
out = sys.argv[1]; RES = int(sys.argv[2]) if len(sys.argv) > 2 else 4096


def read(name):
    n = NAMES.get((FOLDER + name).lower())
    return PAK.read(n) if n else None


def mat4(m):
    M = np.eye(4); M[0, :3] = m[0:3]; M[1, :3] = m[3:6]; M[2, :3] = m[6:9]; M[3, :3] = m[9:12]; return M


tmp = os.path.join(tempfile.gettempdir(), "_f35_bake.mdl"); open(tmp, "wb").write(read("f-35c_support.mdl"))
model = MDL.Model.read(tmp); os.remove(tmp)
_mt = {}


def is_body(mat):
    mat = mat.lower()
    if mat not in _mt:
        d = read(mat if mat.endswith(".mtl") else mat + ".mtl"); t = None
        if d:
            m = re.search(r'\{diffuse\s+"([^"]+)"', d.decode("cp1251", "replace")); t = m.group(1).lower() if m else None
        _mt[mat] = (t == "$/model/f-35b/body")
    return _mt[mat]


pos = np.zeros((RES, RES, 3), np.float32); nrm = np.zeros((RES, RES, 3), np.float32)
cov = np.zeros((RES, RES), bool); best = np.full((RES, RES), -9.0, np.float32)
ntri = 0


def rec(b, Mp):
    global ntri
    M = mat4(b.matrix) @ Mp
    for v in b.views[:1]:
        d = read(v.file)
        if d is None: continue
        p = PLY.parse(d); vs = p.vertices()
        if not vs["uv"] or not vs["uv"][0]: continue
        P = np.c_[np.array(vs["pos"], np.float64), np.ones(len(vs["pos"]))] @ M; P = P[:, :3]
        N = np.array(vs["normal"], np.float64) @ M[:3, :3] if vs["normal"] else np.zeros_like(P)
        N /= np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
        UV = np.array(vs["uv"][0], np.float64); tris = np.array(p.triangles(), np.int64)
        for ms in p.meshes:
            if not ms.textures or not is_body(ms.textures[0]): continue
            for tr in tris[ms.first_face:ms.first_face + ms.face_count]:
                uv = UV[tr].copy(); uv -= np.floor(uv.min(0) + 1e-6); px = uv * RES
                x0, y0 = np.floor(px.min(0)).astype(int); x1, y1 = np.ceil(px.max(0)).astype(int)
                if x1 - x0 > RES or y1 - y0 > RES: continue
                xs = np.arange(x0, x1 + 1); ys = np.arange(y0, y1 + 1); X, Y = np.meshgrid(xs + 0.5, ys + 0.5)
                a, b2, c = px
                den = (b2[1] - c[1]) * (a[0] - c[0]) + (c[0] - b2[0]) * (a[1] - c[1])
                if abs(den) < 1e-12: continue
                w0 = ((b2[1] - c[1]) * (X - c[0]) + (c[0] - b2[0]) * (Y - c[1])) / den
                w1 = ((c[1] - a[1]) * (X - c[0]) + (a[0] - c[0]) * (Y - c[1])) / den
                w2 = 1 - w0 - w1; e = -0.6 / max(1.0, np.sqrt(abs(den)))
                m = (w0 >= e) & (w1 >= e) & (w2 >= e)
                if not m.any(): continue
                yy, xx = np.nonzero(m); W = np.stack([w0[m], w1[m], w2[m]], 1)
                gx = xs[xx] % RES; gy = ys[yy] % RES; nw = W @ N[tr]; pw = W @ P[tr]
                k = nw[:, 2] > best[gy, gx]; gy, gx, nw, pw = gy[k], gx[k], nw[k], pw[k]
                pos[gy, gx] = pw; nrm[gy, gx] = nw; cov[gy, gx] = True; best[gy, gx] = nw[:, 2]; ntri += 1
    for ch in b.children: rec(ch, M)


for b in model.bones: rec(b, np.eye(4))
print("triangles", ntri, "covered texels", int(cov.sum()), "of", RES * RES)


def hexagram(dx, dy, r):          # filled Star of David, circumradius r, tips along +-dy (as in paintlib)
    def tri(sx):
        y = dy * sx; return (y >= -r / 2) & (y + np.sqrt(3) * np.abs(dx) <= r)
    return tri(1) | tri(-1)


paint = np.zeros((RES, RES), bool); where = []
for sy in (1, -1):                # wings, top (sg 1) and bottom (sg -1): the 2026-12-09 places
    for sg in (1, -1):
        cx, cy, r = -50.0, 56.0 * sy, 7.5
        dx = pos[..., 0] - cx; dy = pos[..., 1] - cy; d2 = dx * dx + dy * dy
        face = cov & (nrm[..., 2] * sg > 0.6)
        ring = face & (d2 <= r * r) & (d2 >= (r * 0.84) ** 2)
        star = face & hexagram(dx, dy, r * 0.70) & ~hexagram(dx, dy, r * 0.42)
        m = ring | star; paint |= m
        ys, xs = np.nonzero(face & (d2 <= r * r)); where.append((sy, sg, xs.mean() / RES * 1024 if len(xs) else -1, ys.mean() / RES * 1024 if len(ys) else -1, len(xs)))
k = RES // 1024
paint1k = paint.reshape(1024, k, 1024, k).mean((1, 3)).astype(np.float32)
disc1k = np.zeros((1024, 1024), np.float32)
for sy in (1, -1):
    for sg in (1, -1):
        dx = pos[..., 0] + 50.0; dy = pos[..., 1] - 56.0 * sy
        disc1k += (cov & (nrm[..., 2] * sg > 0.6) & (dx * dx + dy * dy <= 7.5 ** 2)).reshape(1024, k, 1024, k).mean((1, 3))
cov1k = cov.reshape(1024, k, 1024, k).mean((1, 3)).astype(np.float32)
for w in where: print("roundel side %+d face %+d -> texel centre (%.1f, %.1f), %d samples" % w)
np.savez_compressed(out, paint=paint1k, disc=np.clip(disc1k, 0, 1), cov=cov1k,
                    pos=pos[k // 2::k, k // 2::k], nrm=nrm[k // 2::k, k // 2::k])
print("saved", out)
