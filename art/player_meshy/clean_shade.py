"""Direction B - the clean read: Meshy's baked shading on the uniform, cleaned (docs/handoffs/uniform-research.md).

  E:/Blender/blender.exe -b --factory-startup --python art/player_meshy/clean_shade.py -- <abs art/player_meshy> <body> [<body>...]

M_PlayerTeam colours the cloth as team colour x ShadeTex x 2; Meshy's shading is painted in (blotches, painted folds,
noise) and the folds are also in the normal map, so they count twice. On the cloth (mask R or G) the shade is smoothed
(SMOOTH_PX, a box blur run three times: about a gaussian) and pulled toward flat by KEEP: the panels read clean and even,
the light and the normal map do the shaping. Skin and the rest are left alone. Writes textures/T_<BODY>_Shade.png over
the old one (the original stays in git history and in make_blank_masks.py's output).
"""
import bpy, sys, os
import numpy as np

argv = sys.argv[sys.argv.index("--") + 1:]
ROOT, BODIES = argv[0], argv[1:]
SMOOTH_PX = 4          # on the 2048 texture (about 0.15 in on the jersey)
KEEP = 0.55            # how much of the shading's swing survives (0 = flat)


def load(path):
    im = bpy.data.images.load(path)
    im.colorspace_settings.name = "Non-Color"   # the numbers as stored
    w, h = im.size
    a = np.array(im.pixels[:], np.float32).reshape(h, w, 4)
    bpy.data.images.remove(im)
    return a


def box(a, r):
    c = np.cumsum(np.pad(a, ((r + 1, r), (0, 0)), mode="edge"), 0)
    a = (c[2 * r + 1:] - c[:-2 * r - 1]) / (2 * r + 1)
    c = np.cumsum(np.pad(a, ((0, 0), (r + 1, r)), mode="edge"), 1)
    return (c[:, 2 * r + 1:] - c[:, :-2 * r - 1]) / (2 * r + 1)


for body in BODIES:
    tag = body.upper()
    name = {"PLAYER": "Player"}.get(tag, tag)
    shade = load(os.path.join(ROOT, "textures", f"T_{name}_Shade.png"))
    mask = load(os.path.join(ROOT, "textures", f"T_{name}_Mask.png"))
    if mask.shape[:2] != shade.shape[:2]:
        ys = np.arange(shade.shape[0]) * mask.shape[0] // shade.shape[0]
        xs = np.arange(shade.shape[1]) * mask.shape[1] // shade.shape[1]
        mask = mask[ys][:, xs]
    s = shade[..., 0]
    cloth = (mask[..., 0] > 0.5) | (mask[..., 1] > 0.5)
    # blur only cloth with cloth (weights), so skin and paint don't bleed in at the seams
    w = cloth.astype(np.float32)
    num, den = s * w, w
    for _ in range(3):
        num, den = box(num, SMOOTH_PX), box(den, SMOOTH_PX)
    smooth = np.where(den > 1e-3, num / np.maximum(den, 1e-3), s)
    mean = float(s[cloth].mean())
    clean = mean + (smooth - mean) * KEEP
    out = np.where(cloth, clean, s)
    print(f"CLEAN {tag}: cloth shade mean {mean:.3f}, spread {s[cloth].std():.3f} -> {out[cloth].std():.3f}")
    im = bpy.data.images.new(f"T_{name}_Shade", s.shape[1], s.shape[0], alpha=True)
    im.colorspace_settings.name = "Non-Color"
    im.pixels.foreach_set(np.dstack([out, out, out, np.ones_like(out)]).astype(np.float32).ravel())
    im.filepath_raw = os.path.join(ROOT, "textures", f"T_{name}_Shade.png")
    im.file_format = "PNG"
    im.save()
