"""Uniform trim for a Meshy body (Rob 2026-12-07, uniform-plan.md step 2): where the sleeve stripes and the pants stripe go,
and where the shoulder numbers sit.

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/make_trim.py -- <abs art/player_meshy> <body>...

Reads fbx/SKM_Meshy<BODY>.blend (the body in the mannequin's A-pose, metres) and textures/T_<BODY>_Mask.png (R jersey and
socks, G pants). Writes:
  textures/T_<BODY>_Trim.png (2048 px): R = the sleeve stripes (two bands, SLEEVE_BANDS in from the sleeve's hem, measured
    along the upper arm), G = the pants stripe (PANTS_HALF either side of the outermost line of each leg, thigh and calf);
    B = gloves (the bare skin of the hands, from a cuff GLOVE_CUFF up the forearm); M_PlayerTeam paints R in the trim
    colour on the jersey, G in the jersey colour on the pants and B in the jersey colour over the skin.
  fbx/trim.json: per body, each shoulder number's spot on the sleeve (out from the upper arm, a third of the way down it),
    its outward direction and its up (toward the shoulder), Unreal component space (cm, X right, Y forward, Z up); and
    the helmet's own spots (the logo's centre on its right side, the back number), its local space in cm.
Also shots/trim_<body>_preview.png (the trim over the mask, 1024 px).
"""
import bpy, sys, os, json
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree
from mathutils.kdtree import KDTree

argv = sys.argv[sys.argv.index("--") + 1:]
ROOT, BODIES = argv[0], [b.upper() for b in argv[1:]]
IN = 0.0254
N = 2048
SLEEVE_BANDS = ((0.55, 0.95), (1.35, 1.75))     # in from the hem, inches
PANTS_HALF = 0.7 * IN                            # half the pants stripe's width
GLOVE_CUFF = 1.0                                 # the glove runs this far up the forearm past the wrist joint, inches
NUMBER_ABOVE_HEM = 3.0                           # the sleeve number's centre, inches up the arm from the hem (2.75 in tall)
CHEST_DOWN, BACK_DOWN = 0.14, 0.08               # the chest and back numbers' heights under spine_05 (FootballPlayerVisual.cpp)
COLLAR_BAND = 0.75                                 # in: the collar's trim band (Direction C)
# Direction C - the numbers tailored to each jersey: the front number's top FRONT_TOP below the V of the collar, the back
# number's top BACK_TOP below the back of the collar (room for the name bar), 8 in and 10 in tall (the league's minimums)
# unless the panel facing straight out is too narrow for two digits (then as tall as fits with 1/2 in each side), and
# at least 2 in above the hem; centred across the panel.
FRONT_TOP, BACK_TOP, FRONT_H, BACK_H, DIGITS_W = 2.5, 5.0, 8.0, 10.0, 1.2   # in; two digits' ink is about 1.2x the height
OUT_JSON = os.path.join(ROOT, "fbx", "trim.json")
HELMET = os.path.join(ROOT, "..", "..", "football-helmet", "ue_ready", "SM_FootballHelmet.fbx")


def ue(v):
    """Blender (metres, -Y forward) to Unreal component space (cm, +Y forward)."""
    return [round(float(v[0]) * 100, 2), round(-float(v[1]) * 100, 2), round(float(v[2]) * 100, 2)]


def ue_dir(v):
    return [round(float(v[0]), 4), round(-float(v[1]), 4), round(float(v[2]), 4)]


def load_image(path):
    im = bpy.data.images.load(path)
    w, h = im.size
    px = np.empty(w * h * 4, np.float32)
    im.pixels.foreach_get(px)
    return px.reshape(h, w, 4)


def seg_param(P, a, b):
    """Each point's place along a -> b (0 at a, 1 at b), its distance from the line and its offset from it."""
    ab = b - a
    t = ((P - a) @ ab) / (ab @ ab)
    foot = a + np.outer(t, ab)
    d = P - foot
    return t, np.linalg.norm(d, axis=1), d


results = json.load(open(OUT_JSON)) if os.path.exists(OUT_JSON) else {}
for TAG in BODIES:
    bpy.ops.wm.open_mainfile(filepath=os.path.join(ROOT, "fbx", f"SKM_Meshy{TAG}.blend"))
    arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
    obj = next(o for o in bpy.data.objects if o.type == "MESH")
    me = obj.data
    mw = obj.matrix_world
    joint = lambda n: np.array(arm.matrix_world @ arm.data.bones[n].head_local)
    NEXT = {"upperarm": "lowerarm", "thigh": "calf", "calf": "foot"}
    # a limb bone from its joint to the next joint down the limb (the re-skin leaves the bones' tails short)
    bone = lambda n: (joint(n), joint(NEXT[n.rsplit("_", 1)[0]] + "_" + n.rsplit("_", 1)[1]))
    mask = load_image(os.path.join(ROOT, "textures", f"T_{TAG}_Mask.png"))
    mh, mwid = mask.shape[:2]

    # ---- every texel's spot on the body (UV rasterised, corners blended) ----------------------------------------
    V = np.array([tuple(mw @ v.co) for v in me.vertices])
    VN = np.array([tuple((mw.to_3x3() @ v.normal).normalized()) for v in me.vertices])
    me.calc_loop_triangles()
    tris = np.array([t.vertices[:] for t in me.loop_triangles])
    tri_loops = np.array([t.loops[:] for t in me.loop_triangles])
    uv = np.empty(len(me.loops) * 2, np.float32)
    me.uv_layers.active.data.foreach_get("uv", uv)
    uv = uv.reshape(-1, 2)
    pos = np.zeros((N, N, 3), np.float32)
    nrm = np.zeros((N, N, 3), np.float32)
    have = np.zeros((N, N), bool)
    for k in range(len(tris)):
        p = uv[tri_loops[k]] * N
        x0, y0 = np.floor(p.min(0)).astype(int)
        x1, y1 = np.ceil(p.max(0)).astype(int)
        x0, y0, x1, y1 = max(x0, 0), max(y0, 0), min(x1, N - 1), min(y1, N - 1)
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
        Vt = V[tris[k]]
        P = l1[..., None] * Vt[0] + l2[..., None] * Vt[1] + (1 - l1 - l2)[..., None] * Vt[2]
        sub, hv = pos[y0:y1 + 1, x0:x1 + 1], have[y0:y1 + 1, x0:x1 + 1]
        sub[inside] = P[inside]
        hv[inside] = True
        Nt = VN[tris[k]]
        Nn = l1[..., None] * Nt[0] + l2[..., None] * Nt[1] + (1 - l1 - l2)[..., None] * Nt[2]
        nrm[y0:y1 + 1, x0:x1 + 1][inside] = Nn[inside]
    # the mask at each texel (the mask may be another size: nearest texel)
    yy, xx = np.meshgrid(np.arange(N), np.arange(N), indexing="ij")
    m = mask[(yy * mh // N), (xx * mwid // N)]
    jersey = have & (m[..., 0] > 0.5)
    pants = have & (m[..., 1] > 0.5)
    P = pos.reshape(-1, 3)
    NR = nrm.reshape(-1, 3) / np.maximum(np.linalg.norm(nrm.reshape(-1, 3), axis=1, keepdims=True), 1e-6)
    skin_all = (have & (m[..., 2] > 0.5)).ravel()

    # ---- sleeve stripes -------------------------------------------------------------------------------------------
    sleeve = np.zeros((N, N), np.float32)
    numbers = {}
    for side in ("l", "r"):
        a, b = bone(f"upperarm_{side}")
        L = np.linalg.norm(b - a)
        t, dist, _ = seg_param(P, a, b)
        on_arm = jersey.ravel() & (t > 0.08) & (t < 1.0) & (dist < 4.5 * IN)
        if not on_arm.any():
            print(f"TRIM {TAG}: no sleeve on {side}"); continue
        hem = np.percentile(t[on_arm] * L, 98)          # the sleeve's end, along the arm (metres)
        # Direction C: the stripes run parallel to the sleeve's hem (cut on a slant, higher under the arm), as they are
        # sewn: each texel's distance from the hem's edge, not from a line square to the bone.
        arm_skin = skin_all & (t > 0.0) & (t < 1.2) & (dist < 4.5 * IN)
        hem_pts = np.flatnonzero(on_arm & (t * L > hem - 4 * IN))
        sk = np.flatnonzero(arm_skin)[::3]
        kd = KDTree(len(sk))
        for j, i_ in enumerate(sk):
            kd.insert(Vector(P[i_]), j)
        kd.balance()
        edge = [i_ for i_ in hem_pts[::2] if kd.find(Vector(P[i_]))[2] < 0.3 * IN]
        if len(edge) > 20:
            # the hem's best-fit plane (its edge is ragged texel by texel): the stripes run parallel to it, straight
            E = P[edge]
            c = E.mean(0)
            n = np.linalg.svd(E - c)[2][2]
            n = n if n @ ((b - a) / L) < 0 else -n          # pointing back up the arm, toward the shoulder
            back = (P - c) @ n
            tilt = np.degrees(np.arccos(min(1.0, abs(n @ ((b - a) / L)))))
            print(f"TRIM {TAG}: {side} hem edge {len(edge)} texels, its plane {tilt:.0f} deg off square to the arm")
        else:
            back = hem - t * L                             # how far in from the hem
        band = np.zeros_like(t, bool)
        for lo, hi in SLEEVE_BANDS:
            band |= (back > lo * IN) & (back < hi * IN)
        sleeve.ravel()[on_arm & band] = 1.0
        print(f"TRIM {TAG}: {side} sleeve ends {hem / IN:.1f} in down the upper arm (shoulder to elbow {L / IN:.1f} in)")
        # the shoulder number: on the shoulder above the stripes (its centre NUMBER_ABOVE_HEM up the arm from the sleeve's
        # hem, at most to 0.5 in past the shoulder joint), on the arm's outer side (up and out in the A-pose)
        axis = (b - a) / L
        outward = np.array([1.0 if a[0] > 0 else -1.0, 0.0, 0.0])
        outward = outward - axis * (outward @ axis)
        outward /= np.linalg.norm(outward)
        at = a + axis * max(hem - NUMBER_ABOVE_HEM * IN, -0.5 * IN)
        bvh = BVHTree.FromPolygons([Vector(v) for v in V], [tuple(t_) for t_ in tris])
        hit = bvh.ray_cast(Vector(at + outward * 0.3), Vector(-outward), 0.3)
        if hit[0] is not None:
            numbers[side] = {"at_cm": ue(np.array(hit[0]) + outward * 0.004), "out": ue_dir(outward), "up": ue_dir(-axis),
                             "bone": f"upperarm_{side}"}

    # ---- collar band (Direction C): the jersey within COLLAR_BAND of the neck's skin, in the trim colour (the R channel,
    # with the sleeve stripes) - the rib collar of a real jersey in its contrasting colour.
    nk, shz = joint("neck_01"), joint("upperarm_l")[2]
    # the neck's and the V's skin: near the centre line (the arms are out wide), down to 8 in under the shoulders
    neck_skin = np.flatnonzero(skin_all & (P[:, 2] > shz - 8 * IN) & (np.abs(P[:, 0] - nk[0]) < 4 * IN))
    if len(neck_skin):
        kd = KDTree(len(neck_skin))
        for j, i_ in enumerate(neck_skin):
            kd.insert(Vector(P[i_]), j)
        kd.balance()
        cand = np.flatnonzero(jersey.ravel() & (P[:, 2] > shz - 9 * IN) & (np.abs(P[:, 0] - nk[0]) < 6 * IN))
        col = [i_ for i_ in cand if kd.find(Vector(P[i_]))[2] < COLLAR_BAND * IN]
        sleeve.ravel()[col] = 1.0
        print(f"TRIM {TAG}: collar band {len(col)} texels")

    # ---- pants stripe: the outermost line of each leg --------------------------------------------------------------
    stripe = np.zeros(N * N, np.float32)
    for side in ("l", "r"):
        best = None
        for seg in ("thigh", "calf"):
            a, b = bone(f"{seg}_{side}")
            t, dist, d = seg_param(P, a, b)
            sel = pants.ravel() & (t > -0.1) & (t < 1.1) & (np.sign(P[:, 0]) == np.sign(a[0]))
            axis = (b - a) / np.linalg.norm(b - a)
            out = np.array([np.sign(a[0]), 0.0, 0.0]); out -= axis * (out @ axis); out /= np.linalg.norm(out)
            fwd = np.cross(axis, out)
            on = sel & ((d @ out) > 0) & (np.abs(d @ fwd) < PANTS_HALF)
            stripe[on] = 1.0
    stripe = stripe.reshape(N, N)

    # ---- gloves: the bare hands (skin past the wrist, from a cuff GLOVE_CUFF up the forearm) --------------------------
    skin = have & (m[..., 2] > 0.5)
    glove = np.zeros(N * N, np.float32)
    for side in ("l", "r"):
        a, b = joint(f"lowerarm_{side}"), joint(f"hand_{side}")
        L = np.linalg.norm(b - a)
        t, dist, _ = seg_param(P, a, b)
        near_hand = np.linalg.norm(P - b, axis=1) < 9 * IN
        on = skin.ravel() & near_hand & (t * L > L - GLOVE_CUFF * IN)
        glove[on] = 1.0
    glove = glove.reshape(N, N)
    print(f"TRIM {TAG}: gloves {glove.mean() * 100:.2f}% of the texture")

    # ---- pad the islands (texture filtering reads past their edges) and save --------------------------------------
    def dilate(img, valid, n=8):
        img, valid = img.copy(), valid.copy()
        for _ in range(n):
            grow, gv = img.copy(), valid.copy()
            for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                sh, sv = np.roll(np.roll(img, dy, 0), dx, 1), np.roll(np.roll(valid, dy, 0), dx, 1)
                take = ~gv & sv
                grow[take] = sh[take]
                gv |= take
            img, valid = grow, gv
        return img
    sleeve = dilate(sleeve, have)
    stripe = dilate(stripe, have)
    glove = dilate(glove, have)

    def save(name, rgb, size=None, folder="textures"):
        im = bpy.data.images.new(name, N, N, alpha=True)
        im.colorspace_settings.name = "Non-Color"
        im.pixels.foreach_set(np.dstack([rgb, np.ones((N, N))]).astype(np.float32).ravel())
        if size:
            im.scale(size, size)
        im.filepath_raw = os.path.join(ROOT, folder, name + ".png")
        im.file_format = "PNG"
        im.save()
    zero = np.zeros((N, N))
    save(f"T_{TAG}_Trim", np.dstack([sleeve, stripe, glove]))
    prev = np.dstack([np.maximum(m[..., 0] * 0.35, sleeve), np.maximum(m[..., 1] * 0.35, stripe), np.maximum(m[..., 2] * 0.35, glove)])
    save(f"trim_{TAG.lower()}_preview", prev, 1024, "shots")
    print(f"TRIM {TAG}: sleeve stripes {sleeve.mean() * 100:.2f}% of the texture, pants stripe {stripe.mean() * 100:.2f}%")
    # the chest and back numbers: how far out of spine_05 the jersey's surface is, straight ahead and straight back, at
    # each number's height (FootballPlayerVisual::PlaceNumbers puts them 0.4 in off it)
    sp = joint("spine_05")
    bvh = BVHTree.FromPolygons([Vector(v) for v in V], [tuple(t_) for t_ in tris])

    def out_over(down, half_h, half_w, sign):
        """The furthest the jersey stands out of spine_05 (ahead: sign -1, Blender's front is -y; behind: +1) over a
        number's whole face: a flat number must clear every point of it."""
        best = None
        for dz in np.linspace(-half_h, half_h, 7):
            for dx in np.linspace(-half_w, half_w, 7):
                hit = bvh.ray_cast(Vector((dx, sp[1] + sign * 0.5, sp[2] - down + dz)), Vector((0, -sign, 0)), 0.5)
                if hit[0] is not None:
                    d = abs(float(hit[0].y - sp[1])) * 100
                    best = d if best is None else max(best, d)
        return round(best, 2) if best is not None else None
    J = jersey.ravel()

    def panel(sign, top_gap, h_want):
        """The chest (sign -1) or back (+1) panel: the collar's lowest point on the centre line, the hem, the width
        facing straight out at the number's middle. Returns the number's centre (x, down from spine_05) and height."""
        mid = J & (np.abs(P[:, 0] - sp[0]) < 1 * IN) & (np.sign(P[:, 1] - sp[1]) == sign) & (P[:, 2] > sp[2] - 0.5)
        collar, hem = P[mid, 2].max(), P[mid, 2].min()
        h = h_want * IN
        for _ in range(3):
            zc = collar - top_gap * IN - h / 2
            row = J & (np.abs(P[:, 2] - zc) < 1 * IN) & (NR[:, 1] * sign > 0.5) & (np.sign(P[:, 1] - sp[1]) == sign)
            x0, x1 = np.percentile(P[row, 0], [1, 99])
            h = min(h_want * IN, (x1 - x0 - 1 * IN) / DIGITS_W, (collar - top_gap * IN) - (hem + 2 * IN))
        zc = collar - top_gap * IN - h / 2
        return {"dx_cm": round(float((x0 + x1) / 2 - sp[0]) * 100, 2), "down_cm": round(float(sp[2] - zc) * 100, 2),
                "h_cm": round(float(h) * 100, 2), "panel_w_in": round(float(x1 - x0) / IN, 1),
                "collar_in": round(float(collar - sp[2]) / IN, 1), "hem_in": round(float(hem - sp[2]) / IN, 1)}
    fp, bp = panel(-1, FRONT_TOP, FRONT_H), panel(1, BACK_TOP, BACK_H)
    chest = {"front_out_cm": out_over(fp["down_cm"] / 100, fp["h_cm"] / 200, fp["h_cm"] * 0.6 / 100, -1),
             "back_out_cm": out_over(bp["down_cm"] / 100, bp["h_cm"] / 200, bp["h_cm"] * 0.6 / 100, 1),
             "front": fp, "back": bp}
    print(f"TRIM {TAG}: chest surface {chest['front_out_cm']} cm ahead of spine_05, back {chest['back_out_cm']} cm behind")
    print(f"TRIM {TAG}: front panel {fp}")
    print(f"TRIM {TAG}: back panel {bp}")
    results[TAG] = {"shoulder_numbers": numbers, "chest_numbers": chest}

# ---- the helmet's spots (its own space; same helmet for every body) --------------------------------------------------
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=HELMET)
h = next(o for o in bpy.data.objects if o.type == "MESH")
HV = [h.matrix_world @ v.co for v in h.data.vertices]
shell = [tuple(p.vertices) for p in h.data.polygons if h.data.materials[p.material_index].name == "M_Helmet_Shell"]
hb = BVHTree.FromPolygons(HV, shell)
side = hb.ray_cast(Vector((0.3, 1.0 * IN, 4.0 * IN)), Vector((-1, 0, 0)), 0.3)      # above and a little behind the ear hole
back = hb.ray_cast(Vector((0.0, 0.3, 3.5 * IN)), Vector((0, -1, 0)), 0.3)           # the back of the shell, low
# Direction C: the logo centred in the side's clear patch - the point of the shell's side furthest (seen from the side)
# from every hole (the ear hole, the vents, the rim: the shell's open edges) and every piece of hardware (straps, clips,
# the facemask's mounts), and as big as fits there (at most LOGO_MAX).
LOGO_MAX = 4.6 * IN
from collections import Counter
ecount = Counter()
for f in shell:
    for k_ in range(len(f)):
        ecount[tuple(sorted((f[k_], f[(k_ + 1) % len(f)])))] += 1
obst = {v_ for e_, c_ in ecount.items() if c_ == 1 for v_ in e_}
for p_ in h.data.polygons:
    if h.data.materials[p_.material_index].name != "M_Helmet_Shell":
        obst |= set(p_.vertices)
O = np.array([HV[i] for i in obst])
O = O[O[:, 0] > 0.02]                                                  # this side's (the right; the logo mirrors)
# and the openings themselves: wherever a ray from the side meets no shell (the ear hole, the vents, past the rim)
holes = [(yy_, zz_) for yy_ in np.arange(-0.14, 0.12, 0.003) for zz_ in np.arange(-0.04, 0.18, 0.003)
         if (lambda r_: r_[0] is None or r_[0].x < 0.02)(hb.ray_cast(Vector((0.3, yy_, zz_)), Vector((-1, 0, 0)), 0.3))]
Oyz = np.vstack([O[:, 1:], np.array(holes)]) if holes else O[:, 1:]
best_c, best_r = None, 0.0
for yy_ in np.arange(-0.12, 0.10, 0.004):
    for zz_ in np.arange(0.0, 0.16, 0.004):
        hit = hb.ray_cast(Vector((0.3, yy_, zz_)), Vector((-1, 0, 0)), 0.3)
        if hit[0] is None or hit[1].x < 0.6:                            # on the side, facing out
            continue
        r_ = float(np.min(np.hypot(Oyz[:, 0] - yy_, Oyz[:, 1] - zz_)))
        if r_ > best_r:
            best_c, best_r = np.array(hit[0]), r_
logo_size = min(LOGO_MAX, 2 * best_r * 0.95 / 1.0) if best_c is not None else LOGO_MAX
print(f"TRIM helmet logo: old centre {ue(np.array(side[0])) if side[0] else None}, clear patch centre "
      f"{ue(best_c) if best_c is not None else None}, clear radius {best_r / IN:.2f} in -> logo {logo_size / IN:.2f} in")
if best_c is not None:
    side = (Vector(best_c), None, None, None)
results["HELMET"] = {"logo_centre_cm": ue(np.array(side[0])) if side[0] else None, "logo_size_cm": round(logo_size * 100, 2),
                     "back_number_cm": ue(np.array(back[0]) + np.array([0, 0.004, 0])) if back[0] else None,
                     "back_normal": ue_dir(np.array(back[1])) if back[0] else None}
print("TRIM helmet", results["HELMET"])
json.dump(results, open(OUT_JSON, "w"), indent=2)
print("TRIM wrote", OUT_JSON)
