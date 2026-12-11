# ddsio.py -- DXT1/DXT5 DDS level access without re-encoding untouched blocks
import io, struct
import numpy as np
from PIL import Image

BLOCK = {b"DXT1": 8, b"DXT5": 16}


def levels(raw):
    """[(offset, size, w, h)] of every mip level stored in the file."""
    h, w = struct.unpack_from("<II", raw, 12)                 # header: height at 12, width at 16
    n = max(1, struct.unpack_from("<I", raw, 28)[0]); bs = BLOCK[bytes(raw[84:88])]
    out = []; off = 128
    for k in range(n):
        lw, lh = max(1, w >> k), max(1, h >> k)
        size = max(1, (lw + 3) // 4) * max(1, (lh + 3) // 4) * bs
        out.append((off, size, lw, lh)); off += size
    return out


def decode_level(raw, k):
    off, size, lw, lh = levels(raw)[k]
    head = bytearray(raw[:128])
    struct.pack_into("<II", head, 12, lh, lw)                 # height, width
    struct.pack_into("<I", head, 28, 1)
    struct.pack_into("<I", head, 8, struct.unpack_from("<I", head, 8)[0] & ~0x20000)
    struct.pack_into("<I", head, 108, struct.unpack_from("<I", head, 108)[0] & ~0x400000)
    return np.asarray(Image.open(io.BytesIO(bytes(head) + bytes(raw[off:off + size]))).convert("RGBA"), np.float32) / 255


def encode_blocks(rgba, fourcc=b"DXT1"):
    """PIL's encoding of a whole level, as an array of blocks [by, bx, bytes]."""
    h, w = rgba.shape[:2]
    im = Image.fromarray((np.clip(rgba, 0, 1) * 255 + 0.5).astype(np.uint8), "RGBA")
    pw, ph = max(4, (w + 3) // 4 * 4), max(4, (h + 3) // 4 * 4)
    if (pw, ph) != (w, h):                                     # pad small levels to whole blocks
        big = Image.new("RGBA", (pw, ph)); big.paste(im, (0, 0))
        for x in range(w, pw): big.paste(im.crop((w - 1, 0, w, h)), (x, 0))
        for y in range(h, ph): big.paste(big.crop((0, h - 1, pw, h)), (0, y))
        im = big
    b = io.BytesIO(); im.save(b, "DDS", pixel_format=fourcc.decode()); raw = b.getvalue()
    bs = BLOCK[fourcc]; nb = (ph // 4) * (pw // 4)
    assert raw[84:88] == fourcc and len(raw) >= 128 + nb * bs, (raw[84:88], len(raw), nb)
    data = raw[128:128 + nb * bs]
    return np.frombuffer(data, np.uint8).reshape(ph // 4, pw // 4, bs)


def box_down(a, f):
    if f == 1: return a
    h, w = a.shape[:2]
    return a.reshape(h // f, f, w // f, f, -1).mean((1, 3))
