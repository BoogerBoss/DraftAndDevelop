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
export([kit], OUT)
export([cut_ob], os.path.join(os.path.dirname(OUT), os.path.basename(OUT).replace("SKM_MeshyKit_", "SKM_MeshyBodyCut_")))
bpy.data.objects.remove(body, do_unlink=True)
bpy.ops.wm.save_as_mainfile(filepath=OUT.replace(".fbx", ".blend"))
