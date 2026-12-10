"""Fit the Meshy player's uniform (jersey over pads, pants, socks, cleats) to one MetaHuman body (metahuman-plan.md
step 3, second approach: real uniform shapes instead of the pushed-out skin of make_kit.py).

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/metahuman_kit/fit_meshy_kit.py -- <abs body.fbx> <abs out.fbx>

Reads art/player_meshy/fbx/SKM_MeshyPlayer.blend (the Meshy player on mannequin bone names) and its mask texture, and
the MetaHuman body from export_metahuman_bodies.py. Writes <out> (SKM_MeshyKit_<name>.fbx) and beside it
SKM_MeshyBodyCut_<name>.fbx (the body with the skin under the uniform taken out, worn in its place in UE).
  1. Cut: keep Meshy's uniform faces - drop any face with skin (the mask's blue channel), the helmet and head, and the
     hands and forearms.
  2. Fit: every bone is a segment from its joint to the next joint down the limb. A uniform point is moved, bone by bone
     (blended by Meshy's own weights), from the Meshy segment to the MetaHuman's: along the segment in proportion to
     its length, across it by the difference in build (the MetaHuman's skin radius against Meshy's), so the pads
     keep their thickness.
  3. Clear: any point closer to the MetaHuman's skin than CLEAR is pushed out to it.
  4. Weights: copied from the nearest MetaHuman skin, so the uniform rides the body's bones in UE (leader pose).
Sizes in metres (both meshes are in Blender metres).
"""
import bpy, bmesh, sys, os
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree

argv = sys.argv[sys.argv.index("--") + 1:]
SRC, OUT = argv[0], argv[1]
HERE = os.path.dirname(os.path.abspath(__file__))
MESHY = os.path.join(HERE, "..", "player_meshy")

CLEAR = 0.015               # the uniform at least this far off the skin (~0.6")
MAX_BUILD = 0.015           # the build difference across a bone is capped at this (~0.6") either way
SKIN_IN = 0.020             # Meshy's skin is taken to be this far inside its uniform shell (for the build difference)
HIDE_RINGS = 2              # the cut body keeps this many rings of skin under the uniform's edges
RAY = 0.15                  # body skin is under the uniform if the uniform is within this along the skin's normal
NEAR = 0.03                 # ... or if the uniform is this close outside it (~1.2")
CLOSE_RINGS = 2             # holes in the covered skin up to about this many rings across are closed

# --- Meshy ----------------------------------------------------------------------------------------------------------
bpy.ops.wm.open_mainfile(filepath=os.path.join(MESHY, "fbx", "SKM_MeshyPlayer.blend"))
m_arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
m_ob = next(o for o in bpy.data.objects if o.type == "MESH")
m_me = m_ob.data
m_nv = len(m_me.vertices)
MP = np.array([tuple(m_ob.matrix_world @ v.co) for v in m_me.vertices])
m_gi = {g.index: g.name for g in m_ob.vertex_groups}
MWt = {}
for v in m_me.vertices:
    for g in v.groups:
        MWt.setdefault(m_gi[g.group], np.zeros(m_nv))[v.index] = g.weight


def m_wsum(prefixes):
    out = np.zeros(m_nv)
    for n, w in MWt.items():
        if n.startswith(prefixes):
            out += w
    return out


mask = bpy.data.images.load(os.path.join(MESHY, "textures", "T_Player_Mask.png"))
mw_, mh_ = mask.size
mp = np.empty(mw_ * mh_ * 4, np.float32)
mask.pixels.foreach_get(mp)
mp = mp.reshape(mh_, mw_, 4)
uvd = m_me.uv_layers.active.data


def sample(uv):
    return mp[min(int(uv[1] % 1.0 * mh_), mh_ - 1), min(int(uv[0] % 1.0 * mw_), mw_ - 1)]


head_w = m_wsum(("head", "neck_02"))
hand_w = m_wsum(("lowerarm", "hand", "thumb", "index", "middle", "ring", "pinky"))
keep_f = np.zeros(len(m_me.polygons), bool)
for i, p in enumerate(m_me.polygons):
    vs = list(p.vertices)
    skin = sample(np.mean([uvd[li].uv for li in p.loop_indices], 0))[2]   # at the face centre (a corner can sit on a skin texel next door)
    if skin > 0.25 or np.mean(head_w[vs]) > 0.4 or np.mean(hand_w[vs]) > 0.4:
        continue
    keep_f[i] = True
print(f"MKIT Meshy: kept {keep_f.sum()} of {len(keep_f)} faces as uniform")

# Rob's jersey over pads (art/pads, prep_jersey_pads.py), when there is one, replaces Meshy's jersey: Meshy keeps only
# its pants, socks and cleats, up to the top of the pants (the highest gold, secondary-colour, faces at the trunk)
JERSEY = os.path.join(HERE, "..", "pads", "jersey_pads.blend")
USE_JERSEY = os.path.exists(JERSEY) and os.environ.get("MKIT_JERSEY", "1") != "0"
m_fc = np.array([MP[list(p.vertices)].mean(0) for p in m_me.polygons])
m_col = np.array([sample(np.mean([uvd[li].uv for li in p.loop_indices], 0))[:2] for p in m_me.polygons])
gold_trunk = keep_f & (np.abs(m_fc[:, 0]) < 0.15) & (m_col[:, 1] > m_col[:, 0] + 0.2)
belt_m = float(np.percentile(m_fc[gold_trunk, 2], 98))
if USE_JERSEY:
    keep_f &= m_fc[:, 2] < belt_m + 0.005
    print(f"MKIT jersey from {JERSEY}: Meshy keeps {keep_f.sum()} faces below its pants top ({belt_m * 39.37:.1f} in)")


def m_bone(n):
    return np.array(m_arm.matrix_world @ m_arm.data.bones[n].head_local)


m_bones = {b.name for b in m_arm.data.bones}

# --- the MetaHuman body ---------------------------------------------------------------------------------------------
before = set(bpy.data.objects)
bpy.ops.import_scene.fbx(filepath=SRC)
new = set(bpy.data.objects) - before
arm = next(o for o in new if o.type == "ARMATURE")
body = next(o for o in new if o.type == "MESH")
MW = body.matrix_world
me = body.data
nv = len(me.vertices)
P = np.array([tuple(MW @ v.co) for v in me.vertices])


def h_bone(n):
    return np.array(arm.matrix_world @ arm.data.bones[n].head_local)


# welded outward normals (as make_kit.py: the body's patches meet at doubled vertices; outward = away from the bones)
NRM = np.array([tuple((MW.to_3x3() @ v.normal).normalized()) for v in me.vertices])
_, GID = np.unique(np.round(P, 5), axis=0, return_inverse=True)
GID = GID.ravel()
NG = GID.max() + 1


def weld_mean(a):
    sums = np.zeros((NG,) + a.shape[1:])
    np.add.at(sums, GID, a)
    cnt = np.bincount(GID, minlength=NG).reshape((NG,) + (1,) * (a.ndim - 1))
    return (sums / cnt)[GID]


NRM = weld_mean(NRM)
NRM /= np.maximum(np.linalg.norm(NRM, axis=1, keepdims=True), 1e-9)
gnbr = [set() for _ in range(NG)]
for e in me.edges:
    a, b = GID[e.vertices[0]], GID[e.vertices[1]]
    if a != b:
        gnbr[a].add(b)
        gnbr[b].add(a)
gnbr = [np.array(sorted(n), int) for n in gnbr]

# --- segments: each bone from its joint to the next joint down the limb -----------------------------------------------
CHAIN = {"pelvis": "spine_02", "spine_01": "spine_03", "spine_02": "spine_04", "spine_03": "spine_05",
         "spine_04": "neck_01", "spine_05": "neck_01", "neck_01": "head", "neck_02": "head"}
for sd in ("l", "r"):
    CHAIN.update({f"clavicle_{sd}": f"upperarm_{sd}", f"upperarm_{sd}": f"lowerarm_{sd}",
                  f"upperarm_twist_01_{sd}": f"lowerarm_{sd}", f"upperarm_twist_02_{sd}": f"lowerarm_{sd}",
                  f"lowerarm_{sd}": f"hand_{sd}", f"lowerarm_twist_01_{sd}": f"hand_{sd}",
                  f"lowerarm_twist_02_{sd}": f"hand_{sd}", f"thigh_{sd}": f"calf_{sd}",
                  f"thigh_twist_01_{sd}": f"calf_{sd}", f"thigh_twist_02_{sd}": f"calf_{sd}",
                  f"calf_{sd}": f"foot_{sd}", f"calf_twist_01_{sd}": f"foot_{sd}", f"calf_twist_02_{sd}": f"foot_{sd}",
                  f"foot_{sd}": f"ball_{sd}"})
h_names = {b.name for b in arm.data.bones}


def seg(bone_fn, n):
    a = bone_fn(n)
    c = CHAIN.get(n)
    if c is None:
        return a, None
    return a, bone_fn(c)


def radius_near(points, a, b, sel_r=0.25):
    """Median distance of the points that are nearest to segment a-b (within sel_r of it), from its line."""
    ab = b - a
    L2 = max(ab @ ab, 1e-9)
    t = np.clip(((points - a) @ ab) / L2, 0.15, 0.85)
    d = np.linalg.norm(points - (a + t[:, None] * ab), axis=1)
    return d


def rot_between(u, v):
    u = Vector(u).normalized()
    v = Vector(v).normalized()
    return np.array(u.rotation_difference(v).to_matrix())


# the uniform's points (only those in kept faces matter, but map all)
kept_v = np.zeros(m_nv, bool)
for i, p in enumerate(m_me.polygons):
    if keep_f[i]:
        kept_v[list(p.vertices)] = True

# per bone: Meshy segment -> MetaHuman segment, and the build difference across it
XF = {}
seg_names = [n for n in CHAIN if n in m_bones and n in h_names and CHAIN[n] in m_bones and CHAIN[n] in h_names]
# radius of each segment's surroundings: Meshy uniform points and MetaHuman skin points that are nearest this segment
m_best = np.full(m_nv, np.inf); m_seg = np.full(m_nv, -1)
h_best = np.full(nv, np.inf); h_seg = np.full(nv, -1)
for k, n in enumerate(seg_names):
    a, b = seg(m_bone, n)
    ab = b - a
    t = np.clip(((MP - a) @ ab) / max(ab @ ab, 1e-9), 0, 1)
    d = np.linalg.norm(MP - (a + t[:, None] * ab), axis=1)
    c = d < m_best; m_best[c] = d[c]; m_seg[c] = k
    a, b = seg(h_bone, n)
    ab = b - a
    t = np.clip(((P - a) @ ab) / max(ab @ ab, 1e-9), 0, 1)
    d = np.linalg.norm(P - (a + t[:, None] * ab), axis=1)
    c = d < h_best; h_best[c] = d[c]; h_seg[c] = k
for k, n in enumerate(seg_names):
    ma, mb = seg(m_bone, n)
    ha, hb = seg(h_bone, n)
    um, uh = mb - ma, hb - ha
    Lm, Lh = np.linalg.norm(um), np.linalg.norm(uh)
    rm = m_best[(m_seg == k) & kept_v]
    rh = h_best[h_seg == k]
    # build difference: the MetaHuman's skin radius against Meshy's (its uniform shell less SKIN_IN)
    dr = (np.median(rh) - (np.median(rm) - SKIN_IN)) if len(rm) > 20 and len(rh) > 20 else 0.0
    dr = float(np.clip(dr, -MAX_BUILD, MAX_BUILD))   # the ends of a limb (cleats, pads) skew the medians
    XF[n] = (ma, um / max(Lm, 1e-9), Lh / max(Lm, 1e-9), ha, rot_between(um, uh), dr)
    print(f"MKIT seg {n:22s} length x{Lh / max(Lm, 1e-9):.2f}  build {dr * 39.37:+.1f} in")


def map_point(p, n):
    ma, u, s_len, ha, R, dr = XF[n]
    q = p - ma
    t = q @ u
    perp = q - t * u
    r = np.linalg.norm(perp)
    perp2 = perp * (max(r + dr, 0.3 * r) / r) if r > 1e-6 else perp
    return ha + R @ (t * s_len * u + perp2)


# rigid fallback for bones without a segment (fingers, ball, head): the nearest mapped ancestor's transform
def owner(n):
    b = m_arm.data.bones.get(n)
    while b is not None:
        if b.name in XF:
            return b.name
        b = b.parent
    return "pelvis"


FP = MP.copy()
for i in np.where(kept_v)[0]:
    acc = np.zeros(3)
    tot = 0.0
    for g in m_me.vertices[i].groups:
        if g.weight < 1e-3:
            continue
        n = owner(m_gi[g.group])
        acc += g.weight * map_point(MP[i], n)
        tot += g.weight
    if tot > 0:
        FP[i] = acc / tot

# --- clear the skin -----------------------------------------------------------------------------------------------
bm = bmesh.new()
bm.from_mesh(me)
bm.transform(MW)
bvh_body = BVHTree.FromBMesh(bm)
bm.free()
pushed = 0
for it in range(3):
    for i in np.where(kept_v)[0]:
        loc, nrm, fi, d = bvh_body.find_nearest(Vector(FP[i]))
        if loc is None:
            continue
        # outward at that skin point: the welded normal of the nearest body vertex
        j = min(me.polygons[fi].vertices, key=lambda k: np.linalg.norm(P[k] - np.array(loc)))
        out = NRM[j]
        h = (FP[i] - np.array(loc)) @ out
        if h < CLEAR:
            FP[i] = FP[i] + out * (CLEAR - h)
            pushed += it == 0
print(f"MKIT pushed {pushed} uniform points off the skin")

# --- Rob's jersey over pads, fitted to this body --------------------------------------------------------------------
# Scaled per axis: height from the back of the collar (at the base of the neck) to the hem (over the pants top), width
# and depth from the chest with room for the pads; then each sleeve turned about the shoulder joint down the arm, and
# anything near the skin or the neck pushed out.
JGAP = 0.035                # room between the chest and the jersey at chest height (the pads' plates), each side (~1.4")
JGAP_WAIST = 0.02           # ... and at the hem (~0.8")
OVERLAP = 0.07              # the jersey's hem comes down over the pants top and its waistband (~2.8")
jersey_ob = None
if USE_JERSEY:
    with bpy.data.libraries.load(JERSEY) as (src_lib, dst_lib):
        dst_lib.objects = ["JerseyPads"]
    jo = dst_lib.objects[0]
    bpy.context.collection.objects.link(jo)
    JM = np.array([tuple(jo.matrix_world @ v.co) for v in jo.data.vertices])
    mx = np.abs(JM[:, 0]).max()
    # Landmarks, model and body, matched piece by piece in height: the hem over the pants top, the armpit to the
    # armpit, the pads' top over the top of the shoulder (the jersey's shoulder line is the pads', so it has to sit on
    # the body's), the back of the collar just above it. Each height then gets its own width (the torso without the
    # arms) and its own front and back depth, with room for the pads.
    hem_m = JM[:, 2].min()
    top_m = JM[:, 2].max()
    armpit_m = JM[np.abs(JM[:, 0]) > 0.6 * mx, 2].min()                        # the sleeves' lowest point
    shoulder_m = JM[(np.abs(JM[:, 0]) > 0.35 * mx) & (np.abs(JM[:, 0]) < 0.55 * mx), 2].max()
    neck0 = h_bone("neck_01")
    ua_x = abs(h_bone("upperarm_l")[0])
    lower_trunk = kept_v & (np.abs(MP[:, 0]) < 0.15)
    pants_top = np.percentile(FP[lower_trunk, 2], 99) if lower_trunk.any() else h_bone("spine_02")[2]
    hem_t = pants_top - OVERLAP
    shoulder_b = P[(np.abs(P[:, 0]) > 0.5 * ua_x) & (np.abs(P[:, 0]) < 1.05 * ua_x), 2].max()
    shoulder_t = shoulder_b + JGAP

    def torso_half(Pz, lim):
        """|x| of the torso's side in one height band: up to the first wide gap (the arm beyond it)."""
        ax = np.sort(np.abs(Pz[:, 0]))
        if len(ax) < 3:
            return None
        g = np.diff(ax)
        big = np.where(g > lim)[0]
        return ax[big[0]] if len(big) else ax[-1]

    # the body's armpit: the lowest height where the skin runs unbroken from the middle out past the shoulder joint
    armpit_b = h_bone("upperarm_l")[2] - 0.17
    for z in np.arange(h_bone("spine_03")[2], shoulder_b, 0.005):
        bb = np.abs(P[:, 2] - z) < 0.01
        if bb.sum() > 30:
            ax = np.sort(np.abs(P[bb, 0]))
            th = torso_half(P[bb], 0.03)
            if th is not None and th >= ax[-1] and ax[-1] > ua_x:
                armpit_b = z
                break
    # a big man's arm rests on his side well below the armpit: keep it 5.5-8 in under the shoulder joint
    armpit_b = float(np.clip(armpit_b, h_bone("upperarm_l")[2] - 0.21, h_bone("upperarm_l")[2] - 0.14))
    armpit_t = armpit_b - 0.01                                    # the sleeve's seam a little under the armpit
    collar_t = max(shoulder_t + 0.01, neck0[2] + 0.005)
    zm_k = np.array([hem_m, armpit_m, shoulder_m, top_m])
    zt_k = np.array([hem_t, armpit_t, shoulder_t, collar_t])
    if not np.all(np.diff(zt_k) > 0):
        zt_k = np.array([hem_t, hem_t + (zm_k[1] - hem_m) / (top_m - hem_m) * (collar_t - hem_t),
                         shoulder_t, collar_t])
    ZT = np.interp(JM[:, 2], zm_k, zt_k)

    arm_gi = {g.index for g in body.vertex_groups if g.name.split("_")[0] in ("upperarm", "lowerarm", "hand") or g.name.startswith(("index", "middle", "ring", "pinky", "thumb"))}
    arm_v = np.array([sum(g.weight for g in v.groups if g.group in arm_gi) > 0.3 for v in me.vertices])
    # per-height width and depth: bands in the model's heights, each matched to the body at its mapped height
    zb = np.linspace(hem_m + 0.02, shoulder_m, 16)
    rows = []
    for z in zb:
        zt = np.interp(z, zm_k, zt_k)
        bm_ = np.abs(JM[:, 2] - z) < 0.02
        bb = np.abs(P[:, 2] - zt) < 0.01
        frac = np.clip((zt - hem_t) / (shoulder_t - hem_t), 0, 1)
        gap = JGAP_WAIST + (JGAP - JGAP_WAIST) * min(1.0, frac / 0.6)
        if z < armpit_m:
            hm = np.abs(JM[bm_, 0]).max() if bm_.any() else None
        else:
            hm = None
        hb = np.abs(P[bb & ~arm_v, 0]).max() if zt < armpit_b and (bb & ~arm_v).any() else None
        cm_ = bm_ & (np.abs(JM[:, 0]) < 0.3 * mx)
        cb = bb & (np.abs(P[:, 0]) < 0.8 * ua_x) & ~arm_v
        if cm_.sum() < 5 or cb.sum() < 5:
            continue
        ym0, ym1 = JM[cm_, 1].min(), JM[cm_, 1].max()
        yb0, yb1 = P[cb, 1].min(), P[cb, 1].max()
        ycm, ycb = (ym0 + ym1) / 2, (yb0 + yb1) / 2
        if os.environ.get("MKIT_DEBUG"):
            print(f"MKIT band z_m {z:.3f} z_t {zt:.3f}: half model {hm} body {hb}  y model {ym0:.3f}..{ym1:.3f} "
                  f"body {yb0:.3f}..{yb1:.3f}")
        rows.append((z, (hb + gap) / hm if hm and hb else np.nan, ycm, ycb,
                     (ycb - (yb0 - gap)) / (ycm - ym0), ((yb1 + gap) - ycb) / (ym1 - ycm)))
    R_ = np.array(rows)
    # one width and one front and back depth for the whole jersey (the loosest any height needs), so the model keeps
    # its own shape - the pads' flare over the chest, the taper to the waist; only the centre line follows the body
    R_[:, 1] = np.nanmax(R_[:, 1])
    R_[:, 4] = np.percentile(R_[:, 4], 90)
    R_[:, 5] = np.percentile(R_[:, 5], 90)
    sxc = R_[:, 1]
    last = np.where(~np.isnan(sxc))[0]
    sxc[last[-1] + 1:] = sxc[last[-1]]                           # above the armpit: the armpit's width
    sxc = np.interp(R_[:, 0], R_[last, 0], sxc[last])
    for c in (1, 2, 3, 4, 5):                                   # a little smoothing between bands
        col = sxc if c == 1 else R_[:, c]
        col = np.convolve(np.pad(col, 1, mode="edge"), np.ones(3) / 3, mode="valid")
        R_[:, c] = col
    zz = np.clip(JM[:, 2], R_[0, 0], R_[-1, 0])
    vx = np.interp(zz, R_[:, 0], R_[:, 1])
    vycm = np.interp(zz, R_[:, 0], R_[:, 2])
    vycb = np.interp(zz, R_[:, 0], R_[:, 3])
    vsf = np.interp(zz, R_[:, 0], R_[:, 4])
    vsb = np.interp(zz, R_[:, 0], R_[:, 5])
    dy = JM[:, 1] - vycm
    JP = np.column_stack([JM[:, 0] * vx, vycb + dy * np.where(dy < 0, vsf, vsb), ZT])
    sx, sy, sz = float(np.nanmedian(R_[:, 1])), float(np.median(R_[:, 4] + R_[:, 5]) / 2), \
        float((collar_t - hem_t) / (top_m - hem_m))
    yc_b = float(np.median(R_[:, 3]))
    print("MKIT jersey width by height (hem to shoulder): " + " ".join(f"{v:.2f}" for v in R_[:, 1]))
    print("MKIT jersey front/back depth by height: " + " ".join(f"{a:.2f}/{b:.2f}" for a, b in R_[:, 4:6]))
    print(f"MKIT jersey: hem {hem_t * 39.37:.1f} in, armpit {armpit_t * 39.37:.1f} in, shoulder top {shoulder_b * 39.37:.1f}"
          f" in (pads {shoulder_t * 39.37:.1f} in), collar {collar_t * 39.37:.1f} in")
    # sleeves: turn each about its shoulder joint from the model's sleeve line to the arm's
    for sd, sgn in (("l", 1), ("r", -1)):
        pivot = h_bone(f"upperarm_{sd}")
        arm_dir = h_bone(f"lowerarm_{sd}") - pivot
        arm_dir /= np.linalg.norm(arm_dir)
        tip = (JP[:, 0] * sgn) > (JP[:, 0] * sgn).max() - 0.04          # the sleeve's end
        S = JP[tip].mean(0)
        sl = S - pivot
        L = np.linalg.norm(sl)
        sdir = sl / L
        R = rot_between(sdir, arm_dir)
        axis = np.cross(sdir, arm_dir)
        ang = np.arccos(np.clip(sdir @ arm_dir, -1, 1))
        side = (JP[:, 0] * sgn) > 0
        t = ((JP - pivot) @ sdir) / L
        w = np.clip((t - 0.15) / 0.6, 0, 1)
        w = w * w * (3 - 2 * w) * side
        w *= np.clip((JP[:, 2] - (armpit_t - 0.01)) / 0.03, 0, 1)   # the sleeve only: not the side panel below the armpit
        k = axis / max(np.linalg.norm(axis), 1e-9)
        for i in np.where(w > 0)[0]:
            a = ang * w[i]
            q = JP[i] - pivot
            # Rodrigues: rotate q about k by a
            JP[i] = pivot + q * np.cos(a) + np.cross(k, q) * np.sin(a) + k * (k @ q) * (1 - np.cos(a))
        print(f"MKIT jersey sleeve {sd}: turned {np.degrees(ang):.0f} deg down the arm")
    # clear the skin (body) and the neck (face mesh: its neck sits above the body's top edge)
    FACE = SRC.replace("_Body.fbx", "_Face.fbx")
    neck_r = None
    if os.path.exists(FACE):
        before_f = set(bpy.data.objects)
        bpy.ops.import_scene.fbx(filepath=FACE)
        new_f = set(bpy.data.objects) - before_f
        fo = next(o for o in new_f if o.type == "MESH")
        PFc = np.array([tuple(fo.matrix_world @ v.co) for v in fo.data.vertices])
        for o in new_f:
            bpy.data.objects.remove(o, do_unlink=True)
        rr_f = np.linalg.norm(PFc[:, :2] - neck0[:2], axis=1)
        body_top = P[:, 2].max()
        zs = np.arange(body_top - 0.03, neck0[2] + 0.08, 0.01)
        # the neck's own radius at each height (the median of the face mesh's points close round the neck bone; the
        # traps further out are the body's job)
        neck_r = []
        for z in zs:
            m = (np.abs(PFc[:, 2] - z) < 0.006) & (rr_f < 0.09)
            neck_r.append((z, float(np.median(rr_f[m])) if m.sum() > 5 else None))
    # graph of the jersey's vertices, for smoothing the pushes (one point pushed alone leaves a lump)
    E = np.array([tuple(e.vertices) for e in jo.data.edges])
    deg = np.bincount(E.ravel(), minlength=len(JP)).astype(float)

    def smooth(D, n):
        for _ in range(n):
            acc = np.zeros_like(D)
            np.add.at(acc, E[:, 0], D[E[:, 1]])
            np.add.at(acc, E[:, 1], D[E[:, 0]])
            D = 0.5 * D + 0.5 * acc / np.maximum(deg, 1)[:, None]
        return D

    # the fitted pants: the jersey's hem lies outside their waistband
    lower_faces = [p for i, p in enumerate(m_me.polygons) if keep_f[i]]
    bvh_lower = BVHTree.FromPolygons([tuple(FP[k]) for k in range(m_nv)], [tuple(p.vertices) for p in lower_faces])
    pants_zone = pants_top + 0.02

    def push_needed(JP):
        D = np.zeros_like(JP)
        for i in range(len(JP)):
            loc, nrm, fi, d = bvh_body.find_nearest(Vector(JP[i]))
            if loc is not None:
                j = min(me.polygons[fi].vertices, key=lambda k: np.linalg.norm(P[k] - np.array(loc)))
                h = (JP[i] - np.array(loc)) @ NRM[j]
                need = CLEAR - h
                if JP[i][2] < pants_zone:
                    kl = bvh_lower.find_nearest(Vector(JP[i]), 0.08)[0]
                    if kl is not None:
                        need = max(need, (np.array(kl) - JP[i]) @ NRM[j] + 0.008)
                if need > 0:
                    D[i] = NRM[j] * need
            if neck_r is not None and JP[i][2] > zs[0]:
                zi = min(range(len(neck_r)), key=lambda k: abs(neck_r[k][0] - JP[i][2]))
                nr = neck_r[zi][1]
                rel = JP[i][:2] - neck0[:2]
                r = np.linalg.norm(rel)
                if nr is not None and 1e-6 < r < nr + CLEAR:
                    D[i][:2] += rel / r * (nr + CLEAR - r)
        return D

    # Pushes go straight out from a centre line - the torso's axis at that height (the neck's above the body's top), or
    # the upper arm's inside a sleeve - so neighbouring points move the same way and keep their order: no folds. The
    # first thing a ray from the centre line meets is the skin (or the pants at the waist); the point must lie beyond it.
    arm_segs = [(h_bone(f"upperarm_{sd}"), h_bone(f"lowerarm_{sd}")) for sd in ("l", "r")]
    neck_z0 = zs[0] if neck_r is not None else 1e9

    def centre(c):
        q = np.array((0.0, yc_b, c[2])) if c[2] < neck_z0 else np.array((neck0[0], neck0[1], c[2]))
        best, bd, torso = q, np.linalg.norm(c - q), True
        for a, b in arm_segs:
            ab = b - a
            t = np.clip((c - a) @ ab / (ab @ ab), 0, 1)
            qa = a + t * ab
            da = np.linalg.norm(c - qa)
            if da < bd:
                best, bd, torso = qa, da, False
        return best, bd, torso

    def radial_need(JP):
        R = np.zeros(len(JP))
        DIR = np.zeros_like(JP)
        for i in range(len(JP)):
            q, r, torso = centre(JP[i])
            if r < 1e-6:
                continue
            d = (JP[i] - q) / r
            DIR[i] = d
            need = 0.0
            hit = bvh_body.ray_cast(Vector(q), Vector(d), 0.6)
            if hit[0] is not None:
                need = hit[3] + CLEAR
            if torso and JP[i][2] < pants_zone:
                hp = bvh_lower.ray_cast(Vector(q), Vector(d), 0.6)
                if hp[0] is not None:
                    need = max(need, hp[3] + 0.008)
            if torso and neck_r is not None and JP[i][2] >= neck_z0:
                zi = min(range(len(neck_r)), key=lambda k: abs(neck_r[k][0] - JP[i][2]))
                if neck_r[zi][1] is not None:
                    need = max(need, neck_r[zi][1] + CLEAR)
            R[i] = max(0.0, need - r)
        return R, DIR

    jpushed = 0
    PUSH = os.environ.get("MKIT_PUSH", "normal")
    if PUSH == "radial":
        for it in range(3):
            R, DIR = radial_need(JP)
            jpushed += int((R > 0).sum()) if it == 0 else 0
            Rs = np.maximum(R, smooth(R[:, None], 6)[:, 0])     # spread each push to its neighbours, never below it
            JP = JP + DIR * Rs[:, None]
    elif PUSH == "normal":
        for it in range(4):   # smoothed pushes (a little over, as smoothing spreads them thin) ...
            D = push_needed(JP)
            jpushed += int((np.abs(D).sum(1) > 0).sum()) if it == 0 else 0
            JP = JP + smooth(D, 12) * 1.5
    if PUSH != "none":
        JP = JP + push_needed(JP)   # ... then a last hard pass so nothing is left inside
    print(f"MKIT jersey: pushed {jpushed} points off the skin and neck")
    # the jersey mesh in the body's space, on the kit's mask: jersey colour, trim at the collar and the sleeve ends
    jme = jo.data.copy()
    jme.name = "Jersey"
    for i, v in enumerate(jme.vertices):
        v.co = MW.inverted() @ Vector(JP[i])
    while jme.uv_layers:
        jme.uv_layers.remove(jme.uv_layers[0])
    uvl = jme.uv_layers.new(name=m_me.uv_layers.active.name)
    trim = np.zeros(len(JP), bool)
    trim |= (JP[:, 2] > collar_t - 0.03) & (np.linalg.norm(JP[:, :2] - neck0[:2], axis=1) < 0.13)
    for sd, sgn in (("l", 1), ("r", -1)):
        pivot = h_bone(f"upperarm_{sd}")
        arm_dir = h_bone(f"lowerarm_{sd}") - pivot
        arm_dir /= np.linalg.norm(arm_dir)
        along = (JP - pivot) @ arm_dir
        trim |= ((JP[:, 0] * sgn) > abs(pivot[0])) & (along > along[(JP[:, 0] * sgn) > abs(pivot[0])].max() - 0.025)
    # colour from the Meshy player's own mask (one material for the whole uniform): the middle of a solid block of
    # primary (red channel) and of secondary (green channel) texels
    def solid_texel(ch):
        good = (mp[..., ch] > 0.95) & (mp[..., [c for c in (0, 1, 2) if c != ch]].max(-1) < 0.05)
        k = 3
        ok = good.copy()
        for dy in range(-k, k + 1):
            for dx in range(-k, k + 1):
                ok &= np.roll(np.roll(good, dy, 0), dx, 1)
        ys, xs = np.nonzero(ok)
        if not len(ys):
            raise RuntimeError(f"no solid block of channel {ch} in the Meshy mask")
        i = len(ys) // 2
        return ((xs[i] + 0.5) / mw_, (ys[i] + 0.5) / mh_)
    JUV_R, JUV_G = solid_texel(0), solid_texel(1)
    for poly in jme.polygons:
        uv = JUV_G if np.mean(trim[list(poly.vertices)]) > 0.5 else JUV_R
        for li in poly.loop_indices:
            uvl.data[li].uv = uv
    jme.materials.clear()
    jme.materials.append(m_me.materials[0])
    jersey_ob = bpy.data.objects.new("Jersey", jme)
    bpy.context.collection.objects.link(jersey_ob)
    bpy.data.objects.remove(jo, do_unlink=True)
    print(f"MKIT jersey: {len(jme.polygons)} faces, {int(trim.sum())} trim points")

# --- the uniform mesh on the MetaHuman skeleton ---------------------------------------------------------------------
um = m_me.copy()
um.name = "MeshyKit"
bm = bmesh.new()
bm.from_mesh(um)
src = bm.verts.layers.int.new("src")
for v in bm.verts:
    v[src] = v.index
bm.faces.ensure_lookup_table()
bmesh.ops.delete(bm, geom=[f for f in bm.faces if not keep_f[f.index]], context="FACES")
bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context="VERTS")
MWI = MW.inverted()
for v in bm.verts:
    v.co = MWI @ Vector(FP[v[src]])
bm.to_mesh(um)
bm.free()
kit = bpy.data.objects.new("MeshyKit", um)
bpy.context.collection.objects.link(kit)
kit.parent = body.parent
kit.matrix_parent_inverse = body.matrix_parent_inverse.copy()
kit.matrix_basis = body.matrix_basis.copy()
kit.vertex_groups.clear()
mod = kit.modifiers.new("Armature", "ARMATURE")
mod.object = arm

if jersey_ob is not None:   # one skeletal mesh: Meshy's lower half (its material) and the jersey (the kit's mask)
    jersey_ob.parent = kit.parent
    jersey_ob.matrix_parent_inverse = kit.matrix_parent_inverse.copy()
    jersey_ob.matrix_basis = kit.matrix_basis.copy()
    bpy.ops.object.select_all(action="DESELECT")
    jersey_ob.select_set(True)
    kit.select_set(True)
    bpy.context.view_layer.objects.active = kit
    bpy.ops.object.join()
    um = kit.data

# weights from the nearest MetaHuman skin
for vg in body.vertex_groups:
    kit.vertex_groups.new(name=vg.name)
dt = kit.modifiers.new("Weights", "DATA_TRANSFER")
dt.object = body
dt.use_vert_data = True
dt.data_types_verts = {"VGROUP_WEIGHTS"}
dt.vert_mapping = "POLYINTERP_NEAREST"
dt.layers_vgroup_select_src = "ALL"
dt.layers_vgroup_select_dst = "NAME"
bpy.context.view_layer.objects.active = kit
bpy.ops.object.select_all(action="DESELECT")
kit.select_set(True)
bpy.ops.object.modifier_move_to_index(modifier="Weights", index=0)
bpy.ops.object.modifier_apply(modifier="Weights")
empty = [vg for vg in kit.vertex_groups if not any(g.group == vg.index for v in um.vertices for g in v.groups)]
for vg in empty:
    kit.vertex_groups.remove(vg)
print(f"MKIT uniform: {len(um.polygons)} faces, {len(um.vertices)} vertices, {len(kit.vertex_groups)} bones weighted")

# --- the cut body: skin with the uniform close outside it goes ------------------------------------------------------
bm = bmesh.new()
bm.from_mesh(um)
bm.transform(MW)
bvh_kit = BVHTree.FromBMesh(bm)
bm.free()
covered = np.zeros(nv, bool)
for i in range(nv):
    o = Vector(P[i] + NRM[i] * 0.001)
    loc, _, _, d = bvh_kit.ray_cast(o, Vector(NRM[i]), RAY)
    if loc is None:   # a ray can slip between the uniform's faces: a uniform surface just outside the skin counts too
        loc2, _, _, d2 = bvh_kit.find_nearest(o, NEAR)
        loc = loc2 if loc2 is not None and (np.array(loc2) - P[i]) @ NRM[i] > 0 else None
    covered[i] = loc is not None
# the pants and socks cover the whole leg by design: all leg skin below the waist goes, so a gap in Meshy's shell
# (the tops of its socks sat under the knee pads) shows the inside of the sock, not skin
gi_b = {g.index: g.name for g in body.vertex_groups}
leg_w = np.zeros(nv)
for v in me.vertices:
    for g in v.groups:
        if gi_b[g.group].startswith(("thigh", "calf", "foot", "ball")) or "toe" in gi_b[g.group]:
            leg_w[v.index] += g.weight
covered |= (leg_w > 0.5) & (P[:, 2] < h_bone("spine_01")[2])
first_g = np.unique(GID, return_index=True)[1]
cg = weld_mean(covered.astype(float))[first_g] > 0.999
for _ in range(CLOSE_RINGS):   # close small holes in the covered skin (grow, then shrink back below)
    cg = np.array([cg[g] or (len(n) > 0 and cg[n].mean() >= 0.5) for g, n in enumerate(gnbr)])
# skin that can see out - straight out along its normal, past the uniform - stays, whatever the tests above said: the
# chest inside the V of the collar, the top of the shoulders beside the neck
seen = np.zeros(nv, bool)
for i in np.where(covered | cg[GID])[0]:
    if P[i, 2] < h_bone("spine_03")[2]:
        continue
    o = Vector(P[i] + NRM[i] * 0.001)
    seen[i] = bvh_kit.ray_cast(o, Vector(NRM[i]), 1.0)[0] is None
sg = weld_mean(seen.astype(float))[first_g] > 0
for _ in range(3):   # and a few rings round it, so no strip of missing skin borders it
    sg = np.array([sg[g] or (len(n) > 0 and sg[n].any()) for g, n in enumerate(gnbr)])
cg &= ~sg
print(f"MKIT cut body: {int(seen.sum())} skin points see out past the uniform (kept)")
for _ in range(HIDE_RINGS):
    cg = np.array([cg[g] and all(cg[n]) for g, n in enumerate(gnbr)])
hidden = cg[GID]
for lo, hi in ((0.0, 0.2), (0.2, 0.45), (0.45, 0.65), (0.65, 0.95), (0.95, 1.25), (1.25, 1.6)):
    m = (P[:, 2] >= lo) & (P[:, 2] < hi)
    print(f"MKIT cut body {lo:.2f}-{hi:.2f} m: under the uniform {covered[m].mean():.0%}, removed {hidden[m].mean():.0%}")
cut_me = me.copy()
cut_me.name = "BodyCut"
bm = bmesh.new()
bm.from_mesh(cut_me)
bm.faces.ensure_lookup_table()
drop = [f for f in bm.faces if all(hidden[v.index] for v in f.verts)]
bmesh.ops.delete(bm, geom=drop, context="FACES")
bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context="VERTS")
bm.to_mesh(cut_me)
bm.free()
cut_ob = body.copy()
cut_ob.data = cut_me
cut_ob.name = "BodyCut"
bpy.context.collection.objects.link(cut_ob)
print(f"MKIT cut body: dropped {len(drop)} of {len(me.polygons)} faces")


def export(objs, path):
    bpy.ops.object.select_all(action="DESELECT")
    arm.select_set(True)
    for o in objs:
        o.select_set(True)
    bpy.context.view_layer.objects.active = arm
    bpy.ops.export_scene.fbx(filepath=path, use_selection=True, object_types={"ARMATURE", "MESH"},
                             add_leaf_bones=False, bake_anim=False, armature_nodetype="NULL",
                             use_armature_deform_only=False, mesh_smooth_type="FACE", use_mesh_modifiers=False,
                             path_mode="STRIP")
    print("MKIT wrote", path)


os.makedirs(os.path.dirname(OUT), exist_ok=True)
bpy.data.objects.remove(m_ob, do_unlink=True)
bpy.data.objects.remove(m_arm, do_unlink=True)
arm.name = "root"   # the body's armature came in as "root.001" beside the Meshy one; the FBX would carry it as a bone
export([kit], OUT)
export([cut_ob], os.path.join(os.path.dirname(OUT), os.path.basename(OUT).replace("SKM_MeshyKit_", "SKM_MeshyBodyCut_")))
bpy.data.objects.remove(body, do_unlink=True)
bpy.ops.wm.save_as_mainfile(filepath=OUT.replace(".fbx", ".blend"))
