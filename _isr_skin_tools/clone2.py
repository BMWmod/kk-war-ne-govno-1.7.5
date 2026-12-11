import os, re, sys, json, glob
import vfs
MOD = vfs.MOD.replace("\\", "/")
ROOT = MOD if MOD.endswith("resource") else MOD + "/resource"
MODROOT = os.path.dirname(ROOT)
idx = json.load(open("pakidx.json"))
SUF = "_idf"
CRLF = chr(13) + chr(10)
NL = chr(10)
CL = {"hmmwv_m998": "isr", "hmmwv_turret": "israel", "hmmwv_tow": "isr", "m939": "isr", "m939_art": "isr",
      "m939_art_pvo": "isr", "m939_avia": "isr", "m939_eng": "isr", "hemtt_refueller": "isr", "patriot_truck": "isr",
      "patriot_launcher": "isr", "patriot_radar": "isr", "hawk_rls": "isr",
      "paladin": "isr", "mrls": "isr", "m113a": "isr", "uh60": "isr", "Apache": "isr", "Apache_spike": "isr",
      "f-16c_aa": "isr", "f-16c_support": "isr", "f-16c_antirad": "isr", "f-15e_kab": "idfdesert", "f-15c_aa": "idf"}
CL.update({"f-35c_support": "isr", "f-35c_stealthaa": "isr", "mq9_recon": "isr"})
only = [a for a in sys.argv[1:] if not a.startswith("--")]
if only:
    CL = {k: v for k, v in CL.items() if k in only}
write = "--write" in sys.argv
loose = {}
for dp, dn, fn in os.walk(ROOT + "/entity"):
    for f in fn:
        if f.lower().endswith(".def"):
            loose[f.lower()] = os.path.relpath(os.path.join(dp, f), ROOT).replace("\\", "/")
pakdef = {}
for p in idx:
    if p.lower().endswith(".def") and p.startswith("entity/"):
        pakdef.setdefault(os.path.basename(p).lower(), []).append(p)


def find(name):
    k = name.lower() + ".def"
    if k in loose:
        return loose[k]
    c = pakdef.get(k, [])
    return c[0] if c else None


made = []


def clone(name, suffix, texmod):
    src = find(name + suffix)
    if not src:
        return None
    d, _ = vfs.read(src)
    t = d.decode("latin-1")
    srcprop = os.path.splitext(os.path.basename(src))[0]
    add = '\t{texmod "%s"}' % texmod + CRLF + '\t{props "%s"}' % srcprop + CRLF
    if re.search(r'\{texmod\s+"[^"]*"\}', t):
        t = re.sub(r'\{texmod\s+"[^"]*"\}', '', t, count=1)
    m = re.search(r'[ \t]*\{Extension\s+"[^"]+"\}[^\n]*\n', t, re.I)
    if not m:
        print("  !! no Extension in", src)
        return None
    t2 = t[:m.end()] + add + t[m.end():]
    dst = os.path.dirname(src) + "/" + name + SUF + suffix + ".def"
    if write:
        os.makedirs(os.path.dirname(ROOT + "/" + dst), exist_ok=True)
        open(ROOT + "/" + dst, "wb").write(t2.encode("latin-1"))
    made.append(dst)
    return dst


for n, tm in CL.items():
    r = clone(n, "", tm)
    xs = [s for s in ("_x", "_xx") if clone(n, s, tm)]
    print(n, "->", r, xs)

# registry + localization
files = [ROOT + "/set/registry/unit.reg"] + [p.replace("\\", "/") for p in glob.glob(MODROOT + "/localization/**/*", recursive=True) if os.path.isfile(p)]
for f in files:
    t = open(f, "rb").read().decode("latin-1")
    n = 0
    isveh = f.endswith("cw_rus_veh.inc")
    for c in CL:
        if re.search(r'(?i)\{"%s%s"' % (re.escape(c), SUF), t):
            continue
        ilname = None
        if isveh:
            mi = re.search(r'(?im)^[ \t]*\{"%s_isr"[ \t]+"([^"\n]*)"' % re.escape(c), t)
            if mi:
                ilname = mi.group(1)
        pat = re.compile(r'(?im)^[ \t]*\{"(%s)"[ \t][^\n]*\n?' % re.escape(c))
        out = []
        pos = 0
        k = 0
        for m in pat.finditer(t):
            ln = m.group(0)
            if not ln.endswith(NL):
                ln += CRLF
            key = m.group(1)
            dup = ln.replace('{"%s"' % key, '{"%s%s"' % (key, SUF), 1)
            if ilname:
                mm = re.match(r'([ \t]*\{"[^"]+"[ \t]+")([^"\n]*)(".*)', dup, re.S)
                if mm and '"' not in mm.group(3).split('}')[0][1:]:
                    dup = mm.group(1) + ilname + mm.group(3)
            out.append(t[pos:m.start()] + ln + dup)
            pos = m.end()
            k += 1
        if k:
            t = "".join(out) + t[pos:]
            n += k
    if n:
        print(os.path.relpath(f, MODROOT), n)
        if write:
            open(f, "wb").write(t.encode("latin-1"))

# unit set
f = ROOT + "/set/multiplayer/units/nz_isr.set"
t = open(f, "rb").read().decode("latin-1")
n = 0
for c in CL:
    t, k = re.subn(r'(c\d\()%s(?=[:)])' % re.escape(c), lambda m: m.group(1) + c + SUF, t)
    n += k

def fix_content(m):
    global n
    s = m.group(0)
    for c in CL:
        s, k = re.subn(r'(?<![\w/:.-])%s(?= \()' % re.escape(c), c + SUF, s)
        n += k
    return s

t = re.sub(r'\{content "[^"]*"', fix_content, t)
print("nz_isr.set replacements", n)
if write:
    open(f, "wb").write(t.encode("latin-1"))
print("defs", len(made))
