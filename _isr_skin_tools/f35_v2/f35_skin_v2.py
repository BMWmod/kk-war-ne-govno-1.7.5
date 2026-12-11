# f35_skin_v2.py -- py -3 f35_skin_v2.py <bake.npz> <out.dds> <preview dir>
# F-35I "Adir" body#isr skin, v2 (2026-12-11). Starts from the Cold War US texture f-35b/body.dds and changes only:
#   * the six US national markings (star-and-bar on the left wing, NAVY on the right wing, four small side insignia):
#     Poisson-blended copies of nearby clean skin from the same texture;
#   * the four low-vis IAF roundels of the 2026-12-09 skin (wings, top and bottom; same place, size and star),
#     now anti-aliased and kept to the wing islands.
# v1 (p_air3.py) blurred every bright texel of the texture (edges, stencils, warning triangles) and its roundel mask
# leaked through internal wing faces into the canopy texels, which showed as a grey smear in the cockpit glass.
# Every DXT1 block that v2 does not touch is copied byte for byte from the original, on every mip level.
import sys, os, io, zipfile
import numpy as np
from PIL import Image, ImageFilter
import ddsio

bake, out, prev = sys.argv[1:4]
os.makedirs(prev, exist_ok=True)
CW = "C:/Steam/steamapps/common/Men of War Assault Squad 2/mods/cold war 1_7_5/resource/"
raw = bytearray(zipfile.ZipFile(CW + "texture/common/model/vtp_aviation.pak").read("f-35b/body.dds"))
LV = ddsio.levels(raw)
O = ddsio.decode_level(raw, 0)                      # RGBA float, 1024x1024
rgb = O[..., :3].copy(); H, W = rgb.shape[:2]
L = rgb @ np.array([0.299, 0.587, 0.114], np.float32)
Z = np.load(bake); cov = Z["cov"] > 0.99


def dil(m, r):
    return np.asarray(Image.fromarray(m.astype(np.uint8) * 255).filter(ImageFilter.MaxFilter(2 * r + 1))) > 127


def ero(m, r):
    return np.asarray(Image.fromarray(m.astype(np.uint8) * 255).filter(ImageFilter.MinFilter(2 * r + 1))) > 127


def fill_holes(m):
    """Pixels not reachable from the border through ~m are holes."""
    out = ~m; reach = np.zeros_like(m); reach[0, :] = out[0, :]; reach[-1, :] = out[-1, :]; reach[:, 0] = out[:, 0]; reach[:, -1] = out[:, -1]
    while True:
        n = reach.copy(); n[1:] |= reach[:-1]; n[:-1] |= reach[1:]; n[:, 1:] |= reach[:, :-1]; n[:, :-1] |= reach[:, 1:]; n &= out
        if (n == reach).all(): break
        reach = n
    return ~reach


# ---------------- the six US markings
BOXES = {"wing_l_star": (150, 712, 222, 756), "wing_r_navy": (556, 722, 632, 750),
         "side_1": (672, 140, 712, 210), "side_2": (730, 140, 770, 210),
         "side_3": (843, 180, 885, 245), "side_4": (940, 180, 982, 245)}
MASK = np.zeros((H, W), bool); masks = {}
for nm, (x0, y0, x1, y1) in BOXES.items():
    sub = L[y0:y1, x0:x1]; bg = np.median(sub)
    m = sub > bg + 0.16
    m = dil(m, 1); m = ero(dil(m, 2), 2); m = fill_holes(m); m = dil(m, 2)
    full = np.zeros((H, W), bool); full[y0:y1, x0:x1] = m
    masks[nm] = full; MASK |= full
    print("%-12s box %s  bg %.2f  marking texels %d" % (nm, (x0, y0, x1, y1), bg, int(m.sum())))


def poisson(dst, src, m):
    """Seamless clone: src inside m, matched to dst on the boundary of m (dense solve, m is small)."""
    ys, xs = np.nonzero(m); n = len(ys); idx = -np.ones(m.shape, int); idx[ys, xs] = np.arange(n)
    A = np.zeros((n, n)); b = np.zeros((n, dst.shape[2]))
    for i, (y, x) in enumerate(zip(ys, xs)):
        A[i, i] = 4
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            yy, xx = y + dy, x + dx
            if m[yy, xx]: A[i, idx[yy, xx]] = -1
            else: b[i] += dst[yy, xx] - src[yy, xx]
    h = np.linalg.solve(A, b)
    res = dst.copy(); res[ys, xs] = src[ys, xs] + h
    return res


N = rgb.copy(); donors = {}
for nm, m in masks.items():
    ys, xs = np.nonzero(m); y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    ring = dil(m, 4) & ~m
    ry, rx = np.nonzero(ring)
    best = None
    for dy in range(-70, 71):
        for dx in range(-70, 71):
            if abs(dy) < (y1 - y0) and abs(dx) < (x1 - x0): continue            # donor must not overlap the marking
            sy, sx = ys + dy, xs + dx
            if sy.min() < 1 or sx.min() < 1 or sy.max() >= H - 1 or sx.max() >= W - 1: continue
            if MASK[sy, sx].any() or not cov[sy, sx].all(): continue
            qy, qx = ry + dy, rx + dx
            if qy.min() < 0 or qx.min() < 0 or qy.max() >= H or qx.max() >= W or not cov[qy, qx].all() or MASK[qy, qx].any(): continue
            e = ((rgb[ry, rx] - rgb[qy, qx]) ** 2).sum() / len(ry) + 1e-7 * (dx * dx + dy * dy)
            if best is None or e < best[0]: best = (e, dy, dx)
    e, dy, dx = best; donors[nm] = (dy, dx, e)
    src = np.roll(rgb, (-dy, -dx), (0, 1))                                     # src[y,x] = rgb[y+dy, x+dx]
    win = (slice(max(0, y0 - 6), y1 + 6), slice(max(0, x0 - 6), x1 + 6))
    N[win] = poisson(N[win], src[win], m[win])
    print("%-12s donor offset (%+d,%+d) ring rms %.4f" % (nm, dy, dx, np.sqrt(e)))

# ---------------- the low-vis roundels: AA coverage from the bake, only on the wing islands
COL = np.array([150, 154, 160], np.float32) / 255
paint = Z["paint"]; keep = np.zeros((H, W), bool)
CENTRES = [(183, 735), (592, 740), (100, 161), (197, 417)]                    # texel centres (x, y), wing top l/r, bottom l/r
yy, xx = np.mgrid[0:H, 0:W]
for (cx, cy) in CENTRES: keep |= (xx - cx) ** 2 + (yy - cy) ** 2 <= 40 ** 2
a = np.where(keep, paint, 0)[..., None]
leak = float(np.where(keep, 0, paint).sum())
print("roundel coverage kept %.0f texels, dropped (outside the wings, e.g. canopy) %.0f" % (a.sum(), leak))
N = N * (1 - a) + COL * a

# ---------------- write: untouched blocks stay the original bytes, on every level
new0 = np.dstack([N, O[..., 3:]])
q = lambda x: np.round(np.clip(x, 0, 1) * 255)
changed = (np.abs(q(new0) - q(O)) > 0).any(-1)
print("changed texels", int(changed.sum()))
outraw = bytearray(raw); total = 0
for k, (off, size, lw, lh) in enumerate(LV):
    f = 2 ** k; bsz = 4 * f
    bw, bh = max(1, (lw + 3) // 4), max(1, (lh + 3) // 4)
    pad = np.zeros((bh * bsz, bw * bsz), bool); pad[:H, :W] = changed[:bh * bsz, :bw * bsz]
    cb = pad.reshape(bh, bsz, bw, bsz).any((1, 3))
    if not cb.any(): continue
    ok = ddsio.decode_level(raw, k)
    lk = new0 if k == 0 else np.clip(ok + ddsio.box_down(new0, f) - ddsio.box_down(O, f), 0, 1)
    blk = ddsio.encode_blocks(lk)[:bh, :bw]
    lvl = np.frombuffer(bytes(raw[off:off + size]), np.uint8).reshape(bh, bw, 8).copy()
    lvl[cb] = blk[cb]; outraw[off:off + size] = lvl.tobytes(); total += int(cb.sum())
    print("level %2d %4dx%-4d re-encoded blocks %5d of %d" % (k, lw, lh, int(cb.sum()), bw * bh))
open(out, "wb").write(bytes(outraw)); print("wrote", out, len(outraw), "bytes, blocks re-encoded", total)

# ---------------- previews
D = ddsio.decode_level(outraw, 0)[..., :3]
Image.fromarray((q(D)).astype(np.uint8)).save(os.path.join(prev, "v2_tex.png"))
ov = rgb * 0.55; ov[MASK] = ov[MASK] * 0.4 + np.array([1, 0.2, 0.2]) * 0.6; ov = ov * (1 - a) + np.array([0.2, 1, 0.2]) * a
Image.fromarray(q(ov).astype(np.uint8)).save(os.path.join(prev, "v2_masks.png"))
