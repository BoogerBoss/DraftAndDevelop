"""Fit a football kit (jersey with shoulder pads, pants, socks and cleats) to one MetaHuman body (metahuman-plan.md
step 3, first pass).

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/metahuman_kit/make_kit.py -- <abs body.fbx> <abs out kit.fbx>

The body comes from unreal/Football/Scripts/export_metahuman_bodies.py. Every kit piece is built from the body's own
surface: its faces are copied and pushed out along the normals (more over the shoulder pads), so the kit fits that
body and keeps its bone weights - in UE it rides the body by leader pose with nothing to retarget.
If <name>_Face.fbx sits beside the body, the face mesh's neck and traps (above the body's top edge) become the jersey's
yoke, with a neck roll up from the neckline. Also writes SKM_BodyCut_<name>.fbx beside the kit: the body without the
skin the kit covers, worn in its place (the body's corrective joints would push skin through the kit when posed).
Colour comes from the team material (M_PlayerTeam) through a tiny mask (textures/T_Kit_Mask.png, written here too):
every face's UVs sit on one texel block - red = the team's primary colour, green = its secondary.
Sizes below in metres (the body is in Blender metres after the FBX import's 0.01 scale).
"""
import bpy, bmesh, sys, os
import numpy as np
from mathutils import Vector
from mathutils.kdtree import KDTree

argv = sys.argv[sys.argv.index("--") + 1:]
SRC, OUT = argv[0], argv[1]
ROOT = os.path.dirname(os.path.abspath(__file__))

JERSEY_OFF = 0.018          # the jersey off the skin (~3/4"): room for the body's pose correctives
PAD_OFF, PAD_R = 0.065, 0.15 # shoulder pad: extra lift at the shoulder cap, and how far it spreads
PLATE_OFF = 0.022           # pad plates over the upper chest and back
PANTS_OFF = 0.020            # the idle pose's thigh correctives poked through at 0.010
PANTS_OVER = 0.030          # pants where they go over the tucked-in jersey
SOCK_OFF = 0.008
SLEEVE = 0.55               # sleeve length, as a share of the upper arm (from the shoulder joint: about mid-biceps)
TUCK = 0.08                 # how far the jersey goes down inside the pants
TRIM = 0.035
NECK_ROLL = 0.035           # the neck roll's height above the neckline (~1.4")
FRONT_DROP = 0.035          # the neckline sits this much lower at the front than at the back (~1.4")

# --- the mask texture: R block (primary), G block (secondary) -----------------------------------------------------
UV_R, UV_G = (0.25, 0.5), (0.75, 0.25)
mask_path = os.path.join(ROOT, "textures", "T_Kit_Mask.png")
shade_path = os.path.join(ROOT, "textures", "T_Kit_Shade.png")
os.makedirs(os.path.dirname(mask_path), exist_ok=True)
N = 64
px = np.zeros((N, N, 4), np.float32)
px[..., 3] = 1
px[:, : N // 2, 0] = 1                  # u < 0.5: primary
px[: N // 2, N // 2:, 1] = 1            # u >= 0.5, v < 0.5: secondary (row 0 = v 0)
px[N // 2:, N // 2:, 0] = 1             # u >= 0.5, v >= 0.5: unused, primary
img = bpy.data.images.new("T_Kit_Mask", N, N)
img.pixels.foreach_set(px.ravel())
img.filepath_raw = mask_path
img.file_format = "PNG"
img.save()
sh = np.full((N, N, 4), 0.5, np.float32)
sh[..., 3] = 1
img2 = bpy.data.images.new("T_Kit_Shade", N, N)
img2.pixels.foreach_set(sh.ravel())
img2.filepath_raw = shade_path
img2.file_format = "PNG"
img2.save()

# --- the body ---------------------------------------------------------------------------------------------------------
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=SRC)
arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
body = next(o for o in bpy.data.objects if o.type == "MESH")
MW = body.matrix_world
MWI = MW.inverted()
S = MW.to_scale().x                     # local units per world metre is 1/S


def bone(n, tail=False):
    b = arm.data.bones[n]
    return arm.matrix_world @ (b.tail_local if tail else b.head_local)


me = body.data
nv = len(me.vertices)
P = np.array([tuple(MW @ v.co) for v in me.vertices])
NRM = np.array([tuple((MW.to_3x3() @ v.normal).normalized()) for v in me.vertices])
# The body mesh is patches that meet at seams with doubled vertices: treat co-located vertices as one ("weld"), or
# each patch pushes out on its own and the seams split (cracks, ledges).
_, GID = np.unique(np.round(P, 5), axis=0, return_inverse=True)
GID = GID.ravel()
NG = GID.max() + 1


def weld_mean(a):
    """Per vertex, the mean of a over its welded group."""
    sums = np.zeros((NG,) + a.shape[1:])
    np.add.at(sums, GID, a)
    cnt = np.bincount(GID, minlength=NG).reshape((NG,) + (1,) * (a.ndim - 1))
    return (sums / cnt)[GID]


NRM = weld_mean(NRM)
NRM /= np.linalg.norm(NRM, axis=1, keepdims=True)

# The body's halves don't all wind the same way, so a normal can point into the body. Outward is away from the
# nearest bone: flip any normal that disagrees.
SEGS = [("pelvis", "spine_02"), ("spine_02", "spine_04"), ("spine_04", "neck_01"), ("neck_01", "head")]
for sd in ("l", "r"):
    SEGS += [("clavicle_" + sd, "upperarm_" + sd), ("upperarm_" + sd, "lowerarm_" + sd), ("lowerarm_" + sd, "hand_" + sd),
             ("pelvis", "thigh_" + sd), ("thigh_" + sd, "calf_" + sd), ("calf_" + sd, "foot_" + sd), ("foot_" + sd, "ball_" + sd)]


def _bone_pos(n):
    b = arm.data.bones[n]
    return np.array(arm.matrix_world @ b.head_local)


best_d = np.full(nv, np.inf)
RAD = np.zeros_like(P)
for a_n, b_n in SEGS:
    A, B = _bone_pos(a_n), _bone_pos(b_n)
    AB = B - A
    t = np.clip(((P - A) @ AB) / max(AB @ AB, 1e-9), 0, 1)
    C = A + t[:, None] * AB
    d = np.linalg.norm(P - C, axis=1)
    closer = d < best_d
    best_d[closer] = d[closer]
    RAD[closer] = (P - C)[closer]
# The body's patches (connected pieces of the unwelded mesh) each wind one way: flip a whole patch when most of its
# normals point in toward the bones (a per-vertex test misjudges spots like the inner thigh, nearer the other leg)
parent_v = np.arange(nv)
def _root(x):
    while parent_v[x] != x:
        parent_v[x] = parent_v[parent_v[x]]
        x = parent_v[x]
    return x
for e in me.edges:
    a, b = _root(e.vertices[0]), _root(e.vertices[1])
    if a != b:
        parent_v[a] = b
patch = np.array([_root(i) for i in range(nv)])
vote = np.einsum("ij,ij->i", NRM, RAD) >= 0
flip = np.zeros(nv, bool)
for pid in np.unique(patch):
    m = patch == pid
    if vote[m].mean() < 0.5:
        flip[m] = True
NRM[flip] *= -1
NRM = weld_mean(NRM)
NRM /= np.maximum(np.linalg.norm(NRM, axis=1, keepdims=True), 1e-9)
print(f"KIT normals flipped to point out: {int(flip.sum())} of {nv} ({len(np.unique(patch))} patches)")
gi = {g.index: g.name for g in body.vertex_groups}
W = {}
for v in me.vertices:
    for g in v.groups:
        W.setdefault(gi[g.group], np.zeros(nv))[v.index] = g.weight


def wsum(*prefixes):
    out = np.zeros(nv)
    for n, w in W.items():
        if n.startswith(prefixes):
            out += w
    return out


head_w = wsum("neck_01", "neck_02", "head")
larm_w = wsum("lowerarm", "wrist", "hand", "thumb", "index", "middle", "ring", "pinky")
uarm_w = wsum("upperarm")
thigh_w = wsum("thigh")
leg_low_w = wsum("calf", "foot", "ball") + sum((w for n, w in W.items() if "toe" in n), np.zeros(nv))

pelvis = bone("pelvis")
waist_z = bone("spine_02").z            # pants top
hem_z = waist_z - TUCK
knee_z = bone("calf_l").z
ankle_z = bone("foot_l").z


def upperarm_t(side):
    a, b = bone(f"upperarm_{side}"), bone(f"lowerarm_{side}")
    ax = np.array(b - a)
    L = np.linalg.norm(ax)
    return ((P - np.array(a)) @ (ax / L)) / L


t_l, t_r = upperarm_t("l"), upperarm_t("r")
sh_l0, sh_r0 = np.array(bone("upperarm_l")), np.array(bone("upperarm_r"))
side_l = np.linalg.norm(P - sh_l0, axis=1) < np.linalg.norm(P - sh_r0, axis=1)   # nearer shoulder = that arm
t_arm = np.where(side_l, t_l, t_r)
on_arm = (uarm_w + larm_w) > 0.5

# the neckline: the body mesh stops well short of the neck (the face mesh carries the neck and the top of the traps),
# so the jersey takes every body face up to that edge and the collar (make_piece) builds the rest in to the neck
neck0 = np.array(bone("neck_01"))
jersey_v = (P[:, 2] >= hem_z) & (larm_w < 0.3) & (thigh_w < 0.4) & ~(on_arm & (t_arm > SLEEVE))
pants_v = (P[:, 2] <= waist_z + 0.01) & (P[:, 2] >= knee_z - 0.07) & (larm_w + uarm_w < 0.3)
pants_v &= (thigh_w + wsum("pelvis", "spine_01") + leg_low_w) > 0.5
sock_v = (P[:, 2] <= knee_z - 0.03) & (leg_low_w + thigh_w > 0.5)

# --- offsets ----------------------------------------------------------------------------------------------------------
sh_l, sh_r = np.array(bone("upperarm_l")), np.array(bone("upperarm_r"))
d_sh = np.minimum(np.linalg.norm(P - sh_l, axis=1), np.linalg.norm(P - sh_r, axis=1))
pad = PAD_OFF * np.exp(-(d_sh / PAD_R) ** 2)
chest_top, chest_low = sh_l[2] + 0.06, sh_l[2] - 0.24
inside = np.abs(P[:, 0]) < abs(sh_l[0]) + 0.02
band = np.clip((P[:, 2] - chest_low) / 0.14, 0, 1) * np.clip((chest_top - P[:, 2]) / 0.06, 0, 1)
band = band * band * (3 - 2 * band)     # smoothstep: the plate swells in, no ledge
plate = PLATE_OFF * band * inside * (head_w < 0.2)
jersey_off = JERSEY_OFF + np.maximum(pad, plate) * ~(on_arm & (t_arm > 0.6))

# smooth the jersey offset over the (welded) surface so the pads swell instead of stepping
gnbr = [set() for _ in range(NG)]
for e in me.edges:
    a, b = GID[e.vertices[0]], GID[e.vertices[1]]
    if a != b:
        gnbr[a].add(b)
        gnbr[b].add(a)
gnbr = [np.array(sorted(n), int) for n in gnbr]
g_off = weld_mean(jersey_off)[np.unique(GID, return_index=True)[1]]
for _ in range(40):
    g_off = np.array([0.5 * g_off[g] + 0.5 * g_off[n].mean() if len(n) else g_off[g] for g, n in enumerate(gnbr)])
jersey_off = g_off[GID]
jersey_off = np.maximum(jersey_off, JERSEY_OFF)

pants_off = np.where(P[:, 2] > hem_z - 0.01, PANTS_OVER, PANTS_OFF)
jersey_v = weld_mean(jersey_v.astype(float)) > 0.999   # a welded group is in a piece only if all of it is
pants_v = weld_mean(pants_v.astype(float)) > 0.999
sock_v = weld_mean(sock_v.astype(float)) > 0.999


def pushed(offset, flatten=0):
    """Body positions pushed out along the welded normals; flatten > 0 then relaxes the shape where the offset is
    above the jersey's base (the pads), so a pad is a plate over the chest instead of following the muscles (and
    folding where the normals converge under the pecs)."""
    D = P + NRM * offset[:, None]
    first = np.unique(GID, return_index=True)[1]
    G = D[first]
    w = np.clip((offset[first] - JERSEY_OFF) / 0.015, 0, 1)[:, None]
    Pg, Ng, og = P[first], NRM[first], offset[first]
    floor = np.minimum(og, JERSEY_OFF + 0.8 * (og - JERSEY_OFF))   # smoothing may not sink a point below this
    for _ in range(flatten):
        avg = np.array([G[n].mean(0) if len(n) else G[g] for g, n in enumerate(gnbr)])
        G = G + 0.6 * w * (avg - G)
        h = np.einsum("ij,ij->i", G - Pg, Ng)
        G = G + Ng * np.maximum(0, floor - h)[:, None]
    return G[GID]


def make_piece(name, vmask, pos, uv_of_face):
    keep = {p.index for p in me.polygons if all(vmask[i] for i in p.vertices)}
    bm = bmesh.new()
    bm.from_mesh(me)
    src = bm.verts.layers.int.new("src")
    for v in bm.verts:
        v[src] = v.index                 # the body vertex each kit vertex comes from
    bm.faces.ensure_lookup_table()
    bmesh.ops.delete(bm, geom=[f for f in bm.faces if f.index not in keep], context="FACES")
    bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context="VERTS")
    orig = {v: v[src] for v in bm.verts}
    for v in bm.verts:
        i = orig[v]
        v.co = MWI @ Vector(pos[i])
    uvl = bm.loops.layers.uv.active
    for f in bm.faces:
        c = MW @ f.calc_center_median()
        uv = uv_of_face(c, f)
        for l in f.loops:
            l[uvl].uv = uv
    # face direction: out, away from the body (by the welded outward normals of its vertices)
    for f in bm.faces:
        if f.index < 0:
            continue
        out = sum((Vector(NRM[orig[v]]) for v in f.verts if v in orig), Vector())
        if (MW.to_3x3() @ f.normal).dot(out) < 0:
            f.normal_flip()
    new_me = me.copy()                 # a copy of the body mesh keeps its vertex group names (the skin weights)
    new_me.name = name
    bm.to_mesh(new_me)
    bm.free()
    ob = body.copy()
    ob.data = new_me
    ob.name = name
    bpy.context.collection.objects.link(ob)
    print(f"KIT {name}: {len(new_me.polygons)} faces, {len(new_me.vertices)} vertices")
    return ob


def jersey_uv(c, f):
    # cuffs: near the sleeve end; measured on the face centre against the arm axes
    for side in ("l", "r"):
        a, b = np.array(bone(f"upperarm_{side}")), np.array(bone(f"lowerarm_{side}"))
        ax = b - a
        L = np.linalg.norm(ax)
        t = (np.array(c) - a) @ (ax / L) / L
        radial = np.linalg.norm((np.array(c) - a) - ((np.array(c) - a) @ (ax / L)) * (ax / L))
        if SLEEVE - TRIM / L < t <= SLEEVE + 0.02 and radial < 0.12:
            return UV_G
    return UV_R


pieces = [
    make_piece("Kit_Jersey", jersey_v, pushed(jersey_off, flatten=25), jersey_uv),
    make_piece("Kit_Pants", pants_v, pushed(pants_off), lambda c, f: UV_G),
    make_piece("Kit_Socks", sock_v, pushed(np.full(nv, SOCK_OFF)),
               lambda c, f: UV_G if c.z < ankle_z + 0.03 else UV_R),   # cleats in the second colour
]

# --- the yoke and collar: the face mesh carries the neck and the top of the traps, so the jersey copies that part
# of it too (pushed out like the rest) up to a neckline round the neck; then a neck roll stands up from the neckline
FACE = SRC.replace("_Body.fbx", "_Face.fbx")
jersey_ob = pieces[0]
if os.path.exists(FACE):
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=FACE)
    new_obs = set(bpy.data.objects) - before
    face = next(o for o in new_obs if o.type == "MESH")
    fme = face.data
    FW = face.matrix_world
    PF = np.array([tuple(FW @ v.co) for v in fme.vertices])
    NF = np.array([tuple((FW.to_3x3() @ v.normal).normalized()) for v in fme.vertices])
    _, FGID = np.unique(np.round(PF, 5), axis=0, return_inverse=True)
    FGID = FGID.ravel()
    sums = np.zeros((FGID.max() + 1, 3))
    np.add.at(sums, FGID, NF)
    NF = sums[FGID]
    NF /= np.maximum(np.linalg.norm(NF, axis=1, keepdims=True), 1e-9)
    neck = np.array(bone("neck_01"))
    rel = PF[:, :2] - neck[:2]
    rr = np.linalg.norm(rel, axis=1)
    radial = rel / np.maximum(rr[:, None], 1e-6)
    NF[np.einsum("ij,ij->i", NF[:, :2], radial) < 0] *= -1          # outward = away from the neck axis
    front = np.clip(-radial[:, 1], 0, 1)                             # 1 straight in front (-y), 0 at the sides/back
    neckline = neck[2] + 0.005 - FRONT_DROP * front
    yoke_v = (PF[:, 2] < neckline) & (PF[:, 2] > 1.0)
    # offset: the body jersey's (pads included) where the two meshes meet, easing to the plain jersey up the neck
    kd = KDTree(nv)
    for i in range(nv):
        kd.insert(P[i], i)
    kd.balance()
    fo = np.full(len(PF), JERSEY_OFF)
    for i in np.where(yoke_v)[0]:
        _, j, d = kd.find(PF[i])
        if jersey_v[j]:
            fo[i] = JERSEY_OFF + np.clip(1 - d / 0.06, 0, 1) * (jersey_off[j] - JERSEY_OFF)
    fpos = PF + NF * fo[:, None]
    bm = bmesh.new()
    bm.from_mesh(fme)
    fsrc = bm.verts.layers.int.new("fsrc")
    for v in bm.verts:
        v[fsrc] = v.index                       # the face vertex each yoke vertex comes from
    bm.faces.ensure_lookup_table()
    bmesh.ops.delete(bm, geom=[f for f in bm.faces if not all(yoke_v[v.index] for v in f.verts)], context="FACES")
    bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context="VERTS")
    FWI = FW.inverted()
    for v in bm.verts:
        v.co = FWI @ Vector(fpos[v[fsrc]])
    yme = fme.copy()
    yme.name = "Kit_Yoke"
    bm.to_mesh(yme)
    bm.free()
    yob = face.copy()
    yob.data = yme
    yob.name = "Kit_Yoke"
    bpy.context.collection.objects.link(yob)
    # weights: the facial bones aren't on the body skeleton; keep the body bones, renormalised, else the neck
    body_bones = {bb.name for bb in arm.data.bones}
    for vg in list(yob.vertex_groups):
        if vg.name not in body_bones:
            yob.vertex_groups.remove(vg)
    if "neck_01" not in yob.vertex_groups:
        yob.vertex_groups.new(name="neck_01")
    for v in yme.vertices:
        tot = sum(g.weight for g in v.groups)
        if tot < 1e-4:
            yob.vertex_groups["neck_01"].add([v.index], 1.0, "REPLACE")
        else:
            for g in v.groups:
                g.weight /= tot
    # one UV layer, all on the jersey colour, under the jersey's layer name
    while len(yme.uv_layers) > 1:
        yme.uv_layers.remove(yme.uv_layers[-1])
    yme.uv_layers[0].name = jersey_ob.data.uv_layers.active.name
    for l in yme.uv_layers[0].data:
        l.uv = UV_R
    yme.materials.clear()
    for f in yme.polygons:
        f.material_index = 0
        c = FW @ f.center
        r = Vector((c.x - neck[0], c.y - neck[1], 0))
        if (FW.to_3x3() @ f.normal).dot(r) < 0:                     # faces out
            f.flip()
    print(f"KIT yoke from the face mesh: {len(yme.polygons)} faces")
    for o in new_obs:
        bpy.data.objects.remove(o, do_unlink=True)
    bpy.ops.object.select_all(action="DESELECT")
    yob.select_set(True)
    jersey_ob.select_set(True)
    bpy.context.view_layer.objects.active = jersey_ob
    bpy.ops.object.join()
    jm = jersey_ob.data
    bm = bmesh.new()
    bm.from_mesh(jm)
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.008 / S)   # stitch the yoke to the jersey
    # the neck roll: up from the neckline (the open edge loop nearest the neck and highest)
    bnd = [e for e in bm.edges if len(e.link_faces) == 1]
    parent = {}

    def root(x):
        while parent.get(x, x) != x:
            x = parent[x]
        return x
    for e in bnd:
        a_, b_ = root(e.verts[0].index), root(e.verts[1].index)
        if a_ != b_:
            parent[a_] = b_
    loops = {}
    for e in bnd:
        loops.setdefault(root(e.verts[0].index), []).append(e)

    def score(es):
        ps = [MW @ v.co for e in es for v in e.verts]
        c = sum(ps, Vector()) / len(ps)
        return Vector((c.x - neck[0], c.y - neck[1])).length - c.z
    neck_loop = min(loops.values(), key=score)
    edge_vs = {v for e in neck_loop for v in e.verts}
    ext = bmesh.ops.extrude_edge_only(bm, edges=neck_loop)
    roll_vs = [g for g in ext["geom"] if isinstance(g, bmesh.types.BMVert)]
    for rv in roll_vs:
        e0 = next(e for e in rv.link_edges if e.other_vert(rv) in edge_vs)
        w = MW @ e0.other_vert(rv).co
        out_dir = Vector((w.x - neck[0], w.y - neck[1], 0)).normalized()
        rv.co = MWI @ (w + Vector((0, 0, NECK_ROLL)) + out_dir * 0.004)
    uvl = bm.loops.layers.uv.active
    for f in {f for v in roll_vs for f in v.link_faces}:
        for l in f.loops:
            l[uvl].uv = UV_G
    bm.to_mesh(jm)
    bm.free()
    print(f"KIT neck roll on a {len(neck_loop)}-edge neckline; jersey now {len(jm.polygons)} faces")
else:
    print("KIT no face mesh at", FACE, "- no yoke or collar")

# --- the cut body: the body with the skin under the kit taken out ---------------------------------------------------
# The MetaHuman body bends its skin with corrective joints the kit can't match exactly, so posed skin pokes through
# the kit (the idle's thighs). As MetaHuman does under its own outfits, drop the body faces the kit covers: any face
# inside a kit piece by at least HIDE_RINGS rings of vertices (the kit's edges overlap the skin a little).
HIDE_RINGS = 2
covered = jersey_v | pants_v | sock_v
first_g = np.unique(GID, return_index=True)[1]
cg = covered[first_g].copy()
for _ in range(HIDE_RINGS):   # erode on the welded surface: a group stays only if all its neighbours are covered
    cg = np.array([cg[g] and all(cg[n]) for g, n in enumerate(gnbr)])
hidden_v = cg[GID]
cut_me = me.copy()
cut_me.name = "BodyCut"
bm = bmesh.new()
bm.from_mesh(cut_me)
bm.faces.ensure_lookup_table()
drop = [f for f in bm.faces if all(hidden_v[v.index] for v in f.verts)]
bmesh.ops.delete(bm, geom=drop, context="FACES")
bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context="VERTS")
bm.to_mesh(cut_me)
bm.free()
cut_ob = body.copy()
cut_ob.data = cut_me
cut_ob.name = "BodyCut"
bpy.context.collection.objects.link(cut_ob)
print(f"KIT cut body: dropped {len(drop)} of {len(me.polygons)} faces")
CUT_OUT = os.path.join(os.path.dirname(OUT), os.path.basename(OUT).replace("SKM_Kit_", "SKM_BodyCut_"))
bpy.data.objects.remove(body, do_unlink=True)
bpy.ops.object.select_all(action="DESELECT")
arm.select_set(True)
cut_ob.select_set(True)
bpy.context.view_layer.objects.active = arm
os.makedirs(os.path.dirname(CUT_OUT), exist_ok=True)
bpy.ops.export_scene.fbx(filepath=CUT_OUT, use_selection=True, object_types={"ARMATURE", "MESH"}, add_leaf_bones=False,
                         bake_anim=False, armature_nodetype="NULL", use_armature_deform_only=False,
                         mesh_smooth_type="FACE", use_mesh_modifiers=False, path_mode="STRIP")
print("KIT wrote", CUT_OUT)
bpy.data.objects.remove(cut_ob, do_unlink=True)
bpy.ops.object.select_all(action="DESELECT")
arm.select_set(True)
for p in pieces:
    p.select_set(True)
bpy.context.view_layer.objects.active = arm
os.makedirs(os.path.dirname(OUT), exist_ok=True)
bpy.ops.export_scene.fbx(filepath=OUT, use_selection=True, object_types={"ARMATURE", "MESH"}, add_leaf_bones=False,
                         bake_anim=False, armature_nodetype="NULL", use_armature_deform_only=False,
                         mesh_smooth_type="FACE", use_mesh_modifiers=False, path_mode="STRIP")
bpy.ops.wm.save_as_mainfile(filepath=OUT.replace(".fbx", ".blend"))
print("KIT wrote", OUT)
