"""Team-colour masks for a Meshy body in a blank (all-white) uniform (2026-12-07: the WR and RB, Meshy's per-size bodies).

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/make_blank_masks.py -- <abs art/player_meshy> <body> [hem_in]

Reads fbx/SKM_Meshy<BODY>.blend (reskin_to_mannequin.py; the body standing in the mannequin's A-pose, metres) and
source/meshy_<body>_rigged_basecolor.png. Writes textures/T_<BODY>_Mask.png, T_<BODY>_Shade.png and T_<BODY>_MaskPreview.png,
in the same format as make_team_masks.py (the first player's), so M_PlayerTeam takes them as they are:
  R = primary (the jersey and the socks), G = secondary (the pants), B = skin; where R + G + B < 1 the paint shows
  (the black cleats, hair, the collar's trim).
The paint is all white, so colour can't tell the jersey from the pants: the colour says cloth / skin / other, and each
triangle's height on the body says which piece of cloth (Meshy's UV islands are small and scattered):
  above the hem (the hip joints + hem_in, default 7 in): the jersey; below the lowest skin on the legs: the socks;
  between: the pants.
"""
import bpy, sys, os, math
import numpy as np

argv = sys.argv[sys.argv.index("--") + 1:]
ROOT, BODY = argv[0], argv[1].lower()
HEM_IN = float(argv[2]) if len(argv) > 2 else 7.0
IN = 0.0254
TAG = BODY.upper()
OUT = os.path.join(ROOT, "textures")
os.makedirs(OUT, exist_ok=True)

bpy.ops.wm.open_mainfile(filepath=os.path.join(ROOT, "fbx", f"SKM_Meshy{TAG}.blend"))
arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
obj = next(o for o in bpy.data.objects if o.type == "MESH")
me = obj.data

# ---- the paint ----------------------------------------------------------------------------------------------------
img = bpy.data.images.load(os.path.join(ROOT, "source", f"meshy_{BODY}_rigged_basecolor.png"))
w, h = img.size
px = np.empty(w * h * 4, np.float32)
img.pixels.foreach_get(px)
srgb = px.reshape(-1, 4)[:, :3].copy()


def smoothstep(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


lin = np.where(srgb <= 0.04045, srgb / 12.92, ((srgb + 0.055) / 1.055) ** 2.4)
lum = lin @ np.array([0.2126, 0.7152, 0.0722], np.float32)
r, g, b = srgb.T
mx, mn = srgb.max(1), srgb.min(1)
d = np.maximum(mx - mn, 1e-6)
sat = np.where(mx > 1e-6, (mx - mn) / np.maximum(mx, 1e-6), 0.0)
hue = np.where(mx == r, ((g - b) / d) % 6, np.where(mx == g, (b - r) / d + 2, (r - g) / d + 4)) * 60.0
skinhue = smoothstep(0, 5, hue) * (1 - smoothstep(45, 55, hue)) + (hue > 350)
skin = skinhue * smoothstep(0.20, 0.30, sat) * smoothstep(0.08, 0.14, mx)
cloth = (1 - smoothstep(0.10, 0.22, sat)) * smoothstep(0.35, 0.50, mx) * (1 - skin)

# ---- which piece each triangle is ---------------------------------------------------------------------------------
mw = obj.matrix_world
V = np.array([tuple(mw @ v.co) for v in me.vertices])
me.calc_loop_triangles()
tris = np.array([t.vertices[:] for t in me.loop_triangles])
tri_loops = np.array([t.loops[:] for t in me.loop_triangles])
uv = np.empty(len(me.loops) * 2, np.float32)
me.uv_layers.active.data.foreach_get("uv", uv)
uv = uv.reshape(-1, 2)
zc = V[tris].mean(1)[:, 2]
hip = np.mean([(arm.matrix_world @ arm.data.bones[n].head_local).z for n in ("thigh_l", "thigh_r")])
knee = np.mean([(arm.matrix_world @ arm.data.bones[n].head_local).z for n in ("calf_l", "calf_r")])
hem = hip + HEM_IN * IN
# above the head bone (the base of the skull) nothing is uniform: the whites of the eyes and the teeth read as white cloth
neck = (arm.matrix_world @ arm.data.bones["head"].head_local).z
HEAD = 3

# the colour at each triangle's UV centre: skin triangles low on the legs give the gap between pants and socks
cu = uv[tri_loops].mean(1)
ci = np.clip((cu[:, 1] * h).astype(int), 0, h - 1) * w + np.clip((cu[:, 0] * w).astype(int), 0, w - 1)
leg_skin = (skin[ci] > 0.5) & (zc < knee + 0.05) & (zc > 0.05)
sock_top = float(np.percentile(zc[leg_skin], 3)) if leg_skin.any() else 0.3
PRIMARY, SECONDARY = 1, 2
# (labels per texel below, from its height)
print(f"MASK {TAG}: hip joints {hip / IN:.1f} in, hem {hem / IN:.1f} in, knee {knee / IN:.1f} in, sock top {sock_top / IN:.1f} in")

# rasterise the labels in UV space
lab = np.zeros((h, w), np.uint8)
for k in range(len(tris)):
    p = uv[tri_loops[k]] * np.array([w, h])
    x0, y0 = np.floor(p.min(0)).astype(int)
    x1, y1 = np.ceil(p.max(0)).astype(int)
    x0, y0, x1, y1 = max(x0, 0), max(y0, 0), min(x1, w - 1), min(y1, h - 1)
    if x1 < x0 or y1 < y0:
        continue
    xs, ys = np.meshgrid(np.arange(x0, x1 + 1) + 0.5, np.arange(y0, y1 + 1) + 0.5)
    a, b_, c = p
    den = (b_[1] - c[1]) * (a[0] - c[0]) + (c[0] - b_[0]) * (a[1] - c[1])
    if abs(den) < 1e-12:
        continue
    l1 = ((b_[1] - c[1]) * (xs - c[0]) + (c[0] - b_[0]) * (ys - c[1])) / den
    l2 = ((c[1] - a[1]) * (xs - c[0]) + (a[0] - c[0]) * (ys - c[1])) / den
    inside = (l1 >= -0.02) & (l2 >= -0.02) & (1 - l1 - l2 >= -0.02)
    # each texel's own height on the body (the corners' heights blended): a straight hem, not the triangles' steps
    zt = V[tris[k]][:, 2]
    zp = l1 * zt[0] + l2 * zt[1] + (1 - l1 - l2) * zt[2]
    sub = lab[y0:y1 + 1, x0:x1 + 1]
    sub[inside] = np.where(zp > neck, HEAD, np.where(zp > hem, PRIMARY, np.where(zp > sock_top, SECONDARY, PRIMARY)))[inside]
# the islands' padding takes the nearest label (texture filtering reads a few texels past the edge)
for _ in range(12):
    empty = lab == 0
    if not empty.any():
        break
    grow = lab.copy()
    for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0)):
        sh = np.roll(np.roll(lab, dy, 0), dx, 1)
        take = empty & (grow == 0) & (sh > 0)
        grow[take] = sh[take]
    lab = grow
lab = lab.ravel()

primary = cloth * (lab == PRIMARY)
secondary = cloth * (lab == SECONDARY)
skin = skin * (1 - cloth)
ref = float(np.median(lum[cloth > 0.9]))
shade = np.where(primary + secondary > 1e-4, np.clip(lum / ref * 0.5, 0.0, 1.0), 0.5)
print(f"MASK {TAG}: size {w}x{h}  primary {np.mean(primary > 0.5) * 100:.1f}%  secondary {np.mean(secondary > 0.5) * 100:.1f}%"
      f"  skin {np.mean(skin > 0.5) * 100:.1f}%  cloth ref lum {ref:.3f}")


def save(name, rgba, size=None):
    im = bpy.data.images.new(name, w, h, alpha=True, float_buffer=False)
    im.colorspace_settings.name = "Non-Color"
    im.pixels.foreach_set(rgba.astype(np.float32).ravel())
    if size:
        im.scale(size, size)
    im.filepath_raw = os.path.join(OUT, name + ".png")
    im.file_format = "PNG"
    im.save()
    return im


one = np.ones_like(primary)
save(f"T_{TAG}_Mask", np.stack([primary, secondary, skin, one], 1))
save(f"T_{TAG}_Shade", np.stack([shade, shade, shade, one], 1))
save(f"T_{TAG}_MaskPreview", np.stack([primary, secondary, skin, one], 1), 1024)
print("MASK wrote", OUT)
