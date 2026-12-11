import numpy as np, paintlib as pl
from PIL import Image, ImageFilter


def mblur(a, m, r):
    den = np.maximum(pl.blur(m.astype(np.float32), r), 1e-3)
    if a.ndim == 2:
        return pl.blur(np.where(m, a, 0), r) / den
    return np.dstack([pl.blur(np.where(m, a[..., i], 0), r) / den for i in range(3)])


def dilate(m, r):
    return np.asarray(Image.fromarray(m.astype(np.uint8) * 255).filter(ImageFilter.MaxFilter(2 * r + 1))) > 127


def uv_star(H, W, cx, cy, r, tip_along_u=True, ss=4):
    """Anti-aliased hexagram and disc coverage drawn directly in texture space."""
    x0, x1 = int(cx - r - 3), int(cx + r + 4)
    y0, y1 = int(cy - r - 3), int(cy + r + 4)
    ys, xs = np.mgrid[y0 * ss:y1 * ss, x0 * ss:x1 * ss]
    u = (xs + 0.5) / ss - cx
    v = (ys + 0.5) / ss - cy
    a, b = (v, u) if tip_along_u else (u, v)
    disc = (u * u + v * v) <= r * r
    star = pl.hexagram(a, b, r * 0.78)
    hollow = pl.hexagram(a, b, r * 0.78) & ~pl.hexagram(a, b, r * 0.47)
    ring = disc & ((u * u + v * v) >= (r * 0.84) ** 2)

    def down(m):
        return m.reshape(y1 - y0, ss, x1 - x0, ss).mean((1, 3)).astype(np.float32)
    return (slice(y0, y1), slice(x0, x1)), down(disc), down(star), down(hollow), down(ring)


def save(out, A, T, pos, cov, prev):
    pl.preview([(out, pos, cov)], size=600).save(prev)
    img = Image.fromarray((np.clip(np.dstack([out, A[..., 3:]]), 0, 1) * 255).astype(np.uint8), "RGBA")
    img.convert("RGB").save(prev.replace(".png", "_tex.png"))
    pl.save_dds(img, pl.out_path(T), "DXT5" if A[..., 3].min() < 0.99 else "DXT1")


# ---------------- F-35I
T = "texture/common/model/f-35b/body.dds"
m = pl.load_maps("f35.npz")[T]
pos, nrm, cov = m["pos"], m["nrm"], m["cov"]
A = np.asarray(pl.load_tex(T), np.float32) / 255
rgb = A[..., :3].copy()
L = pl.lum(rgb)
sat = rgb.max(-1) - rgb.min(-1)
base = (L > 0.10) & (L < 0.55) & (sat < 0.12)
loc = mblur(L, base, 12)
seed = (L > np.maximum(loc * 1.35, 0.33)) & (sat < 0.25)
grow = dilate(seed, 3) & (L > loc * 1.10)
mk = dilate(seed | grow, 1)
fill = mblur(rgb, base & ~dilate(mk, 2), 7)
a = pl.blur(mk.astype(np.float32), 0.8)[..., None]
out = rgb * (1 - a) + fill * a
col = np.array([150, 154, 160]) / 255.


def lowvis(rgb_, cx, cy, r, sign):
    dx = pos[..., 0] - cx
    dy = pos[..., 1] - cy
    d2 = dx * dx + dy * dy
    face = nrm[..., 2] * sign > 0.6
    ring = face & (d2 <= r * r) & (d2 >= (r * 0.84) ** 2)
    star = face & pl.hexagram(dx, dy, r * 0.70) & ~pl.hexagram(dx, dy, r * 0.42)
    rgb_[ring | star] = col


for sy in (1, -1):
    for sg in (1, -1):
        lowvis(out, -50.0, 56.0 * sy, 7.5, sg)
left = cov & (pl.lum(out) > 0.62)
print("F-35 bright texels left:", int(left.sum()), "of", int(cov.sum()))
save(out, A, T, pos, cov, "f35_isr.png")

# ---------------- Heron (MQ-9 model)
T = "texture/common/model/mq9/body.dds"
m = pl.load_maps("mq9.npz")[T]
pos, nrm, cov = m["pos"], m["nrm"], m["cov"]
A = np.asarray(pl.load_tex(T), np.float32) / 255
rgb = A[..., :3].copy()
H, W = rgb.shape[:2]
L = pl.lum(rgb)
sat = rgb.max(-1) - rgb.min(-1)
# only the light-grey painted skin; dark parts (gear, sensors, holes) stay untouched
w = pl.sstep(0.42, 0.56, L) * (1 - pl.sstep(0.10, 0.18, sat))
loc = pl.blur(L, 2.5)
det = np.clip(L / np.maximum(loc, 0.05), 0.80, 1.03)
target = np.array([182, 184, 187]) / 255.
# US insignia, serials and tail checker: flat paint
flat = np.zeros((H, W), bool)
for (cx, cy, hw, hh) in ((104, 341, 34, 50), (257, 563, 34, 50), (775, 313, 30, 48), (997, 313, 30, 48),
                         (792, 683, 14, 34), (980, 683, 14, 34), (450, 621, 52, 20)):
    flat[cy - hh:cy + hh, cx - hw:cx + hw] = True
fw = pl.blur(flat.astype(np.float32), 2.0)
det = det * (1 - fw) + 1.0 * fw
w = np.maximum(w, fw * (L > 0.04))
new = target[None, None, :] * det[..., None]
out = rgb * (1 - w[..., None]) + new * w[..., None]
blue = pl.IAF_BLUE
for (cx, cy, r) in ((104, 341, 21), (257, 563, 21), (775, 313, 15), (997, 313, 15)):
    sl, disc, star, hollow, ring = uv_star(H, W, cx, cy, r)
    reg = out[sl]
    reg[:] = reg * (1 - disc[..., None]) + 1.0 * disc[..., None]
    reg[:] = reg * (1 - star[..., None]) + blue * star[..., None]
save(out, A, T, pos, cov, "mq9_isr.png")
a = Image.open("f35_isr.png")
b = Image.open("mq9_isr.png")
Wm = Image.new("RGB", (1210, max(a.height, b.height)))
Wm.paste(a, (0, 0))
Wm.paste(b, (610, 0))
Wm.save("air3_isr.png")
t = Image.open("mq9_isr_tex.png").resize((800, 800))
t.save("mq9_tex_small.png")
