"""Paints the printed decals out of the Meshy player's team masks: the "52"s (chest, back, sleeves, helmet), the name
bar, and the maker's logos (the swoosh, the league shield), so the game's own numbers can go on and nothing branded
shows.

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/clean_decals.py -- <abs art/player_meshy> [preview]

Reads textures/raw/T_Player_Mask.png and T_Player_Shade.png (make_team_masks.py's output; copied there on the first
run) and writes textures/T_Player_Mask.png and T_Player_Shade.png. How it finds them, on a 1024 px copy of the mask:
  - light marks on the jersey: a blob of the secondary colour (mask G) that the primary colour (mask R) surrounds,
    smaller than a big number's digit and not a long thin stripe -> filled with the primary colour;
  - dark marks on the white parts: a small blob of anything not secondary that secondary surrounds -> secondary.
The fill takes the surrounding shade (the folds read through as an even tone). With "preview", writes
textures/T_Player_DecalsPreview.png (the base colour with every removed blob in red) and changes nothing else.
"""
import bpy, sys, os, shutil
from collections import deque
import numpy as np

args = sys.argv[sys.argv.index("--") + 1:]
ROOT = args[0]
PREVIEW = "preview" in args[1:]
TEX = os.path.join(ROOT, "textures")
RAW = os.path.join(TEX, "raw")
os.makedirs(RAW, exist_ok=True)
for n in ("T_Player_Mask.png", "T_Player_Shade.png"):
    if not os.path.exists(os.path.join(RAW, n)):
        shutil.copy2(os.path.join(TEX, n), os.path.join(RAW, n))


def load(path):
    im = bpy.data.images.load(path)
    im.colorspace_settings.name = "Non-Color"
    w, h = im.size
    px = np.empty(w * h * 4, np.float32)
    im.pixels.foreach_get(px)
    return px.reshape(h, w, 4)


mask = load(os.path.join(RAW, "T_Player_Mask.png"))
shade = load(os.path.join(RAW, "T_Player_Shade.png"))
H, W = mask.shape[:2]
S = 1024
k = H // S
small = mask.reshape(S, k, S, k, 4).mean((1, 3))
R, G, B = small[..., 0], small[..., 1], small[..., 2]
prim = R > 0.5
sec = G > 0.5


def components(on):
    """4-connected blobs of `on`: a list of (ys, xs) index arrays."""
    seen = np.zeros_like(on)
    out = []
    ys, xs = np.nonzero(on)
    for y0, x0 in zip(ys.tolist(), xs.tolist()):
        if seen[y0, x0]:
            continue
        q = deque([(y0, x0)])
        seen[y0, x0] = True
        cy, cx = [], []
        while q:
            y, x = q.popleft()
            cy.append(y)
            cx.append(x)
            for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                ny, nx = y + dy, x + dx
                if 0 <= ny < S and 0 <= nx < S and on[ny, nx] and not seen[ny, nx]:
                    seen[ny, nx] = True
                    q.append((ny, nx))
        out.append((np.array(cy), np.array(cx)))
    return out


def ring(ys, xs, r=2):
    """The pixels within r of the blob but outside it."""
    y0, y1 = max(ys.min() - r, 0), min(ys.max() + r + 1, S)
    x0, x1 = max(xs.min() - r, 0), min(xs.max() + r + 1, S)
    m = np.zeros((y1 - y0, x1 - x0), bool)
    m[ys - y0, xs - x0] = True
    d = m.copy()
    for _ in range(r):
        e = d.copy()
        e[1:] |= d[:-1]; e[:-1] |= d[1:]; e[:, 1:] |= d[:, :-1]; e[:, :-1] |= d[:, 1:]
        d = e
    by, bx = np.nonzero(d & ~m)
    return by + y0, bx + x0


def elongation(ys, xs):
    c = np.cov(np.stack([ys, xs]).astype(float)) if len(ys) > 2 else np.eye(2)
    ev = np.sort(np.linalg.eigvalsh(c))
    return float(np.sqrt(ev[1] / max(ev[0], 1e-3)))


def grow(m, r):
    d = m.copy()
    for _ in range(r):
        e = d.copy()
        e[1:] |= d[:-1]; e[:-1] |= d[1:]; e[:, 1:] |= d[:, :-1]; e[:, :-1] |= d[:, 1:]
        d = e
    return d


to_primary = np.zeros((S, S), bool)
to_secondary = np.zeros((S, S), bool)
kept = {"light": 0, "dark": 0}
for ys, xs in components(sec):
    n = len(ys)
    if n < 4 or n > 20000:
        continue
    by, bx = ring(ys, xs)
    el = elongation(ys, xs)
    # the big chest and back digits have a dark outline, so less of their edge is jersey: a looser test for them
    need = 0.65 if n > 2500 and el < 2.5 else 0.75
    if prim[by, bx].mean() < need or (B[by, bx] > 0.5).mean() > 0.1:
        continue
    # a sleeve or collar stripe: long and thin, and long enough to wrap; a swoosh is shorter
    if el > 4.0 and n > 300:
        continue
    to_primary[ys, xs] = True
    kept["light"] += 1
for ys, xs in components(~sec):
    n = len(ys)
    if n < 4 or n > 900:
        continue
    by, bx = ring(ys, xs)
    if sec[by, bx].mean() < 0.8:
        continue
    if grow(to_primary, 2)[ys, xs].any() or prim[ys, xs].mean() > 0.5 and len(ys) > 400:
        continue   # the hole in a number's 6 / 9 / 0 (filled with the number), or a navy panel on white
    to_secondary[ys, xs] = True
    kept["dark"] += 1
print(f"DECALS light blobs {kept['light']} ({to_primary.sum()} px), dark blobs {kept['dark']} ({to_secondary.sum()} px) at {S}")


if PREVIEW:
    base = load(os.path.join(ROOT, "source", "meshy_player_basecolor.png"))
    bs = base.reshape(S, k, S, k, 4).mean((1, 3))
    hit = to_primary | to_secondary
    bs[hit] = [1, 0, 0, 1]
    im = bpy.data.images.new("prev", S, S, alpha=True)
    im.pixels.foreach_set(bs.astype(np.float32).ravel())
    im.filepath_raw = os.path.join(TEX, "T_Player_DecalsPreview.png")
    im.file_format = "PNG"
    im.save()
    print("DECALS preview written")
    sys.exit(0)

# Up to full size, a pixel or two wider for the soft edges, then fill.
P = np.kron(grow(to_primary, 1), np.ones((k, k), bool))
Q = np.kron(grow(to_secondary, 1), np.ones((k, k), bool))
for m, rgb in ((P, (1.0, 0.0, 0.0)), (Q, (0.0, 1.0, 0.0))):
    mask[m, 0], mask[m, 1], mask[m, 2] = rgb
# Shade: the blurred shade of what's around (box blurs over the untouched pixels only).
fill = P | Q
sh = shade[..., 0].copy()
wt = (~fill).astype(np.float32)
val = sh * wt
for _ in range(6):
    for arr in (val, wt):
        arr[:] = sum(np.roll(np.roll(arr, dy, 0), dx, 1) for dy in (-8, 0, 8) for dx in (-8, 0, 8)) / 9.0
avg = np.where(wt > 1e-4, val / np.maximum(wt, 1e-4), 0.5)
sh[fill] = avg[fill]
shade[..., 0] = shade[..., 1] = shade[..., 2] = sh


def save(name, rgba):
    im = bpy.data.images.new(name, W, H, alpha=True, float_buffer=False)
    im.colorspace_settings.name = "Non-Color"
    im.pixels.foreach_set(rgba.astype(np.float32).ravel())
    im.filepath_raw = os.path.join(TEX, name + ".png")
    im.file_format = "PNG"
    im.save()


save("T_Player_Mask", mask)
save("T_Player_Shade", shade)
print("DECALS wrote", TEX)
