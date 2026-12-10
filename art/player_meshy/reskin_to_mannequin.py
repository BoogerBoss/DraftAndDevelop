"""Re-skins the Meshy player onto the UE5 mannequin skeleton (SK_Mannequin, 88 bones), so it plays every clip the
game has: the mannequin's locomotion, the contact set, the QB drops and throw.

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/reskin_to_mannequin.py -- <abs art/player_meshy> [body]

body: player (default; source/meshy_player.fbx -> fbx/SKM_MeshyPlayer.fbx), or wr / rb / ... (source/meshy_<body>_rigged.fbx
-> fbx/SKM_Meshy<BODY>.fbx). Two rigs are read: the first player's 24-bone rig (mitten hands), and Meshy's Auto-Rig
(2026-12-07: "mixamorig:" names, three bones a finger, and a mid-limb helper bone on some limbs, merged into its limb).
Also reads ../qb/source/MM_Idle.fbx (the mannequin's skeleton, A-pose). Prints fit checks.

1. Scale: the Meshy body is scaled so its hip joints sit at the mannequin's hip height (leg length is what the clips'
   strides and foot locks assume).
2. Pose: each Meshy limb bone turns (its own skin weights, linear blend) until it points where the mannequin's does,
   so the body stands in the mannequin's A-pose. Lengths and widths are Meshy's own.
3. Bones: the mannequin's 88 bones are moved to the Meshy body's joints, keeping the mannequin's orientations (that
   is what makes the clips' rotations land right).
4. Weights: each Meshy weight is handed to the mannequin bones that cover the same part: an arm's to the arm and its
   two twist bones by position along the arm, the trunk's to pelvis / spine_01-05 by height, the neck's to the neck
   bones, the whole head to the head bone, the hand's
   (a mitten: palm, a thumb lump and one block of fingers) to the hand and the four fingers' bones placed inside it.
"""
import bpy, sys, os, math
import numpy as np
from mathutils import Vector, Matrix, Quaternion

argv = sys.argv[sys.argv.index("--") + 1:]
ROOT = argv[0]
BODY = argv[1] if len(argv) > 1 else "player"
MESHY = os.path.join(ROOT, "source", "meshy_player.fbx" if BODY == "player" else f"meshy_{BODY}_rigged.fbx")
MANNY = os.path.join(ROOT, "..", "qb", "source", "MM_Idle.fbx")
NAME = "SKM_MeshyPlayer" if BODY == "player" else f"SKM_Meshy{BODY.upper()}"
OUT = os.path.join(ROOT, "fbx", NAME + ".fbx")
os.makedirs(os.path.dirname(OUT), exist_ok=True)

bpy.ops.wm.read_factory_settings(use_empty=True)


def import_fbx(path):
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=path)
    return [o for o in bpy.data.objects if o not in before]


m_objs = import_fbx(MESHY)
m_arm = next(o for o in m_objs if o.type == "ARMATURE")
m_mesh = next(o for o in m_objs if o.type == "MESH")
# Auto-Rig names -> the first rig's: drop "mixamorig:", Neck -> neck (Spine/Spine1/Spine2 are all trunk either way).
for b in list(m_arm.data.bones):
    new = b.name.replace("mixamorig:", "")
    new = "neck" if new == "Neck" else new
    if new != b.name:
        old = b.name
        b.name = new
        g = m_mesh.vertex_groups.get(old)
        if g is not None:
            g.name = new
FINGERED = "LeftHandIndex1" in m_arm.data.bones
print(f"FIT body {BODY}: {len(m_arm.data.bones)} bones, {'real fingers' if FINGERED else 'mitten hands'}")
u_objs = import_fbx(MANNY)
u_arm = next(o for o in u_objs if o.type == "ARMATURE")
for o in u_objs:
    if o.type != "ARMATURE":
        bpy.data.objects.remove(o)
u_arm.animation_data_clear()
m_arm.animation_data_clear()
for pb in list(u_arm.pose.bones) + list(m_arm.pose.bones):
    pb.matrix_basis = Matrix.Identity(4)
bpy.context.view_layer.update()

# ---- rest data (world space, metres) ----------------------------------------------------------------------------
def heads(arm):
    return {b.name: np.array(arm.matrix_world @ b.head_local) for b in arm.data.bones}


def tails(arm):
    return {b.name: np.array(arm.matrix_world @ b.tail_local) for b in arm.data.bones}


MH, MT = heads(m_arm), tails(m_arm)
UH, UT = heads(u_arm), tails(u_arm)
mw = m_mesh.matrix_world
V = np.array([tuple(mw @ v.co) for v in m_mesh.data.vertices])
groups = [g.name for g in m_mesh.vertex_groups]
Wm = np.zeros((len(V), len(groups)))
for v in m_mesh.data.vertices:
    for g in v.groups:
        Wm[v.index, g.group] = g.weight
Wm /= np.maximum(Wm.sum(1, keepdims=True), 1e-9)
gi = {n: i for i, n in enumerate(groups)}
# Auto-Rig's helper bones (Bone_015 ... : mid upper arm, mid forearm, mid thigh) join their limb: the mannequin's own
# twist bones split the limb by position below.
for b in m_arm.data.bones:
    if b.name.startswith("Bone_") and b.name in gi and b.parent is not None and b.parent.name in gi:
        Wm[:, gi[b.parent.name]] += Wm[:, gi[b.name]]
        Wm[:, gi[b.name]] = 0.0

# ---- 1. scale -----------------------------------------------------------------------------------------------------
S = (UH["thigh_l"][2] + UH["thigh_r"][2]) / (MH["LeftUpLeg"][2] + MH["RightUpLeg"][2])
print(f"FIT scale {S:.4f}  meshy height {V[:, 2].max():.3f} -> {V[:, 2].max() * S:.3f} m")
V = V * S
MH = {k: v * S for k, v in MH.items()}
MT = {k: v * S for k, v in MT.items()}

# ---- 2. pose: Meshy bone -> (the Meshy joint it points at, the mannequin segment whose direction it takes) -------
CHILD = {"LeftShoulder": "LeftArm", "LeftArm": "LeftForeArm", "LeftForeArm": "LeftHand",
         "RightShoulder": "RightArm", "RightArm": "RightForeArm", "RightForeArm": "RightHand",
         "LeftUpLeg": "LeftLeg", "LeftLeg": "LeftFoot", "LeftFoot": "LeftToeBase",
         "RightUpLeg": "RightLeg", "RightLeg": "RightFoot", "RightFoot": "RightToeBase"}
if FINGERED:     # the hand aims wrist -> middle knuckle, as the mannequin's hand_ -> middle_01_ does
    CHILD.update({"LeftHand": "LeftHandMiddle1", "RightHand": "RightHandMiddle1"})
AIM = {"LeftShoulder": ("clavicle_l", "upperarm_l"), "LeftArm": ("upperarm_l", "lowerarm_l"),
       "LeftForeArm": ("lowerarm_l", "hand_l"), "LeftHand": ("hand_l", "middle_01_l"),
       "RightShoulder": ("clavicle_r", "upperarm_r"), "RightArm": ("upperarm_r", "lowerarm_r"),
       "RightForeArm": ("lowerarm_r", "hand_r"), "RightHand": ("hand_r", "middle_01_r"),
       "LeftUpLeg": ("thigh_l", "calf_l"), "LeftLeg": ("calf_l", "foot_l"), "LeftFoot": ("foot_l", "ball_l"),
       "RightUpLeg": ("thigh_r", "calf_r"), "RightLeg": ("calf_r", "foot_r"), "RightFoot": ("foot_r", "ball_r")}


def rot_between(a, b):
    a = Vector(a).normalized()
    b = Vector(b).normalized()
    return np.array(a.rotation_difference(b).to_matrix())


# The first Meshy player stood with his head pushed forward: neck base to helmet centre leaned 28 degrees, the
# mannequin's about 16. Every clip kept that, and he looked hunched beside the mannequin (Rob 2026-12-03). The neck turns
# back about its base, carrying the head, by however much this body leans past 16 (the first player: 12; the front is
# -Y; a turn about +X by a negative angle takes up towards +Y, back).
NECK_TARGET_DEG = 16.0
_hd0 = V[Wm[:, gi["Head"]] > 0.5].mean(0) - MH["neck"]
NECK_LEAN0 = math.degrees(math.atan2(-_hd0[1], _hd0[2]))
NECK_BACK_DEG = max(0.0, NECK_LEAN0 - NECK_TARGET_DEG)
print(f"FIT neck lean as modelled {NECK_LEAN0:.1f} deg, turned back {NECK_BACK_DEG:.1f}")


def rot_x(deg):
    c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))
    return np.array([[1, 0, 0], [0, c, -s], [0, s, c]])


R = {}       # world rotation of each Meshy bone
T = {}       # world translation: x' = R x + T
order = [b.name for b in m_arm.data.bones]   # parents before children
for b in m_arm.data.bones:
    n = b.name
    p = b.parent.name if b.parent else None
    Rp = R[p] if p else np.eye(3)
    Tp = T[p] if p else np.zeros(3)
    h_new = Rp @ MH[n] + Tp
    Rb = Rp
    if n == "neck":
        Rb = rot_x(-NECK_BACK_DEG) @ Rp
    if n in AIM:
        end = MH[CHILD[n]] if n in CHILD else MT[n]
        d_now = Rp @ (end - MH[n])
        u0, u1 = AIM[n]
        Rb = rot_between(d_now, UH[u1] - UH[u0]) @ Rp
    R[n] = Rb
    T[n] = h_new - Rb @ MH[n]

Vp = np.zeros_like(V)
for n, i in gi.items():
    w = Wm[:, i:i + 1]
    if w.any():
        Vp += w * (V @ R[n].T + T[n])
J = {n: R[n] @ MH[n] + T[n] for n in MH}     # posed Meshy joints
_hd = Vp[Wm[:, gi["Head"]] > 0.5].mean(0) - J["neck"]
print(f"FIT neck base to helmet centre: {math.degrees(math.atan2(-_hd[1], _hd[2])):.1f} deg forward of vertical"
      f" (mannequin about 16)")

# ---- 3. the mannequin's bones at the Meshy joints ------------------------------------------------------------------
PAIR = {"thigh": "UpLeg", "calf": "Leg", "foot": "Foot", "ball": "ToeBase",
        "clavicle": "Shoulder", "upperarm": "Arm", "lowerarm": "ForeArm", "hand": "Hand"}
D = {}       # displacement mannequin -> Meshy, at the paired joints
for u, m in PAIR.items():
    for s, side in (("l", "Left"), ("r", "Right")):
        D[f"{u}_{s}"] = J[side + m] - UH[f"{u}_{s}"]
D["pelvis"] = (D["thigh_l"] + D["thigh_r"]) / 2
D["shoulders"] = (D["clavicle_l"] + D["clavicle_r"]) / 2
D["pelvis"][0] = D["shoulders"][0] = 0.0
z_p, z_s = UH["pelvis"][2], UH["clavicle_l"][2]


def disp(name):
    if name in D:
        return D[name]
    side = name[-1] if name[-2:] in ("_l", "_r") else None
    if name.startswith("spine_") or name == "pelvis":
        t = np.clip((UH[name][2] - z_p) / (z_s - z_p), 0, 1)
        return D["pelvis"] * (1 - t) + D["shoulders"] * t
    if name.startswith(("neck", "head")):
        return D["shoulders"]
    for limb, a, b in (("upperarm_twist", "upperarm", "lowerarm"), ("lowerarm_twist", "lowerarm", "hand"),
                       ("thigh_twist", "thigh", "calf"), ("calf_twist", "calf", "foot")):
        if name.startswith(limb):
            A, B = UH[f"{a}_{side}"], UH[f"{b}_{side}"]
            t = np.clip((UH[name] - A) @ (B - A) / ((B - A) @ (B - A)), 0, 1)
            return D[f"{a}_{side}"] * (1 - t) + D[f"{b}_{side}"] * t
    if side and any(name.startswith(f) for f in ("thumb", "index", "middle", "ring", "pinky")):
        return D[f"hand_{side}"]
    if name.startswith("ik_foot_") and name != "ik_foot_root":
        return D["foot_" + name[-1]]
    if name.startswith("ik_hand_") and name not in ("ik_hand_root", "ik_hand_gun"):
        return D["hand_" + name[-1]]
    if name == "ik_hand_gun":
        return D["hand_r"]
    return np.zeros(3)      # root-level helpers (ik roots, interaction, centre of mass) stay on the ground


NH = {n: UH[n] + disp(n) for n in UH}

# ---- 3b. the hands: Meshy's glove is a mitten (a thumb lump and one block of fingers), not five fingers. The four
# fingers' bones go inside the block: spread across its width (index to pinky, the mannequin's side order), their
# knuckles along its length. Orientations stay the mannequin's, so a clip's grip curls the block (each finger an equal
# share of it). The thumb stays
# where the mannequin has it and gets no weight (the thumb lump rides the hand). ------------------------------------
FINGERS = ("index", "middle", "ring", "pinky")
U_KNUCKLE = (0.40, 0.62, 0.80)      # _01 _02 _03 along the glove, wrist (0) to tip (1)
U_META = 0.12
MITTEN = {}


def glove_frame(s, side):
    ids = np.where(Wm[:, gi[side + "Hand"]] > 0.5)[0]
    P = Vp[ids]
    w0 = NH[f"hand_{s}"]
    axis = P[np.argmax(np.linalg.norm(P - w0, axis=1))] - w0          # wrist to the farthest point
    tip = np.percentile((P - w0) @ (axis / np.linalg.norm(axis)), 98)
    axis = axis / np.linalg.norm(axis)
    across = NH[f"index_metacarpal_{s}"] - NH[f"pinky_metacarpal_{s}"]
    across = across - (across @ axis) * axis
    across /= np.linalg.norm(across)
    normal = np.cross(axis, across)
    u = ((P - w0) @ axis) / tip
    lat = (P - w0) @ across
    nrm = (P - w0) @ normal
    blk = u > 0.45
    lo, hi = np.percentile(lat[blk], 8), np.percentile(lat[blk], 92)
    mid_n = np.median(nrm[blk])
    return dict(ids=ids, w0=w0, axis=axis, across=across, normal=normal, tip=tip, lo=lo, hi=hi, n=mid_n)


for s, side in (("l", "Left"), ("r", "Right")):
    if FINGERED:     # real fingers: each mannequin finger bone on its Meshy joint, the metacarpals a quarter of the way
        for fn in ("thumb",) + FINGERS:      # from the wrist to the first knuckle
            for j in range(3):
                NH[f"{fn}_0{j + 1}_{s}"] = J[f"{side}Hand{fn.capitalize()}{j + 1}"]
            if fn != "thumb":
                NH[f"{fn}_metacarpal_{s}"] = NH[f"hand_{s}"] + 0.25 * (J[f"{side}Hand{fn.capitalize()}1"] - NH[f"hand_{s}"])
        continue
    f = glove_frame(s, side)
    MITTEN[s] = f
    for k, fn in enumerate(FINGERS):        # index at the index side (+across), pinky at the other
        lat = f["hi"] - (k + 0.5) / 4 * (f["hi"] - f["lo"])
        f[fn] = lat
        for j, uk in enumerate(U_KNUCKLE):
            NH[f"{fn}_0{j + 1}_{s}"] = f["w0"] + f["axis"] * uk * f["tip"] + f["across"] * lat + f["normal"] * f["n"]
        NH[f"{fn}_metacarpal_{s}"] = f["w0"] + f["axis"] * U_META * f["tip"] + f["across"] * lat * 0.6 + f["normal"] * f["n"]
    print(f"FIT glove_{s}: length {f['tip'] * 100:.1f} cm, finger block width {(f['hi'] - f['lo']) * 100:.1f} cm")

bpy.context.view_layer.objects.active = u_arm
for o in bpy.context.selected_objects:
    o.select_set(False)
u_arm.select_set(True)
bpy.ops.object.mode_set(mode="EDIT")
inv = u_arm.matrix_world.inverted()
for eb in u_arm.data.edit_bones:
    off = inv @ Vector(NH[eb.name]) - eb.head
    eb.head += off
    eb.tail += off
bpy.ops.object.mode_set(mode="OBJECT")
NH = heads(u_arm)

# Fit report: each paired bone should sit on its Meshy joint.
for u in ("thigh_l", "calf_l", "foot_l", "upperarm_l", "lowerarm_l", "hand_l"):
    print(f"FIT {u:12s} bone {NH[u].round(3)}  meshy joint {(UH[u] + D[u]).round(3)}")

# ---- 4. weights ----------------------------------------------------------------------------------------------------
UB = [b.name for b in u_arm.data.bones]
ub = {n: i for i, n in enumerate(UB)}
W = np.zeros((len(Vp), len(UB)))


def seg_end(name):
    kids = [c.name for c in u_arm.data.bones[name].children]
    prefer = {"upperarm": "lowerarm", "lowerarm": "hand", "thigh": "calf", "calf": "foot", "foot": "ball",
              "hand": "middle_metacarpal"}
    base = name[:-2]
    if base in prefer:
        return NH[prefer[base] + name[-2:]]
    if kids:
        return NH[kids[0]]
    t = NH[name] + (np.array(u_arm.matrix_world @ u_arm.data.bones[name].tail_local) - NH[name])
    return t


def seg_dist(P, a, b):
    ab = b - a
    t = np.clip(((P - a) @ ab) / max(ab @ ab, 1e-12), 0, 1)
    return np.linalg.norm(P - (a + np.outer(t, ab)), axis=1)


def hats(x, nodes):
    """Partition of unity over sorted 1-D nodes: linear between neighbours, flat beyond the ends."""
    out = np.zeros((len(x), len(nodes)))
    for k in range(len(nodes)):
        if k == 0:
            out[:, 0] = x <= nodes[0]
        if k == len(nodes) - 1:
            out[:, k] += x >= nodes[-1]
        if k < len(nodes) - 1:
            a, b = nodes[k], nodes[k + 1]
            inside = (x > a) & (x < b) if k > 0 else (x > a) & (x < b)
            t = (x - a) / (b - a)
            out[:, k] += np.where(inside, 1 - t, 0)
            out[:, k + 1] += np.where(inside, t, 0)
    return out


def along(bones, start, end):
    """Weights over bones (main bone then its twists) by position along start->end."""
    A, B = NH[start], NH[end]
    t_nodes = [float(np.clip((NH[b] - A) @ (B - A) / ((B - A) @ (B - A)), 0, 1)) for b in bones]
    order_ = np.argsort(t_nodes)
    t = (Vp - A) @ (B - A) / ((B - A) @ (B - A))
    h = hats(t, [t_nodes[k] for k in order_])
    res = np.zeros((len(Vp), len(bones)))
    res[:, order_] = h
    return res


def give(src_groups, bones, split):
    w = sum(Wm[:, gi[g]] for g in src_groups if g in gi)
    if not np.any(w):
        return
    for k, b in enumerate(bones):
        W[:, ub[b]] += w * split[:, k]


for s, side in (("l", "Left"), ("r", "Right")):
    give([side + "Shoulder"], [f"clavicle_{s}"], np.ones((len(Vp), 1)))
    ua = [f"upperarm_{s}", f"upperarm_twist_01_{s}", f"upperarm_twist_02_{s}"]
    give([side + "Arm"], ua, along(ua, f"upperarm_{s}", f"lowerarm_{s}"))
    la = [f"lowerarm_{s}", f"lowerarm_twist_02_{s}", f"lowerarm_twist_01_{s}"]
    give([side + "ForeArm"], la, along(la, f"lowerarm_{s}", f"hand_{s}"))
    th = [f"thigh_{s}", f"thigh_twist_01_{s}", f"thigh_twist_02_{s}"]
    give([side + "UpLeg"], th, along(th, f"thigh_{s}", f"calf_{s}"))
    ca = [f"calf_{s}", f"calf_twist_02_{s}", f"calf_twist_01_{s}"]
    give([side + "Leg"], ca, along(ca, f"calf_{s}", f"foot_{s}"))
    give([side + "Foot"], [f"foot_{s}"], np.ones((len(Vp), 1)))
    give([side + "ToeBase"], [f"ball_{s}"], np.ones((len(Vp), 1)))
    if FINGERED:     # real fingers: palm to the hand, each finger joint to its mannequin bone
        give([side + "Hand"], [f"hand_{s}"], np.ones((len(Vp), 1)))
        for fn in ("thumb",) + FINGERS:
            for j in range(3):
                give([f"{side}Hand{fn.capitalize()}{j + 1}"], [f"{fn}_0{j + 1}_{s}"], np.ones((len(Vp), 1)))
        continue
    # Hand (the mitten, 3b): the palm and thumb lump on the hand; the finger block, beyond the first knuckle line,
    # shared by the four fingers and along each finger's three bones by length.
    f = MITTEN[s]
    u = ((Vp - f["w0"]) @ f["axis"]) / f["tip"]
    lat = (Vp - f["w0"]) @ f["across"]
    nodes = [U_KNUCKLE[0] - 0.06] + list(U_KNUCKLE)              # palm -> _01 -> _02 -> _03
    along_h = hats(u, nodes)                                       # [:,0] palm share
    # The block is one piece of geometry: each of the four fingers takes an equal share, so it bends as one (split by
    # side position, neighbouring fingers curling by different amounts tear it into strips).
    across_h = np.full((len(Vp), len(FINGERS)), 1.0 / len(FINGERS))
    # The thumb lump: off the index side of the finger block and short of the knuckles stays on the hand.
    thumb = (lat > f["hi"] + 0.01) & (u < U_KNUCKLE[1])
    hb = [f"hand_{s}"]
    cols = [along_h[:, 0] + thumb * (1 - along_h[:, 0])]
    for k, fn in enumerate(FINGERS):
        for j in range(3):
            hb.append(f"{fn}_0{j + 1}_{s}")
            cols.append(along_h[:, j + 1] * across_h[:, k] * (~thumb))
    give([side + "Hand"], hb, np.stack(cols, 1))

# Trunk by height over pelvis .. spine_05; the neck over the two neck bones; the whole head (helmet, facemask, chin) on
# the head bone alone. (Split by height, the lower helmet and the face followed the neck bones: the clips bend the
# neck forward and tilt the head back to keep the eyes level, and the face only got the bend - every player looked
# down and hunched, Rob 2026-12-03.)
trunk_g = ["Hips", "Spine02", "Spine01", "Spine", "Spine1", "Spine2"]
trunk_b = ["pelvis", "spine_01", "spine_02", "spine_03", "spine_04", "spine_05"]
give(trunk_g, trunk_b, hats(Vp[:, 2], [NH[b][2] for b in trunk_b]))
neck_b = ["spine_05", "neck_01", "neck_02"]
give(["neck"], neck_b, hats(Vp[:, 2], [NH[b][2] for b in neck_b]))
give(["Head", "head_end", "headfront"], ["head"], np.ones((len(Vp), 1)))

# Keep the 8 largest per vertex, drop slivers, normalise.
W[W < 0.01] = 0
if W.shape[1] > 8:
    small = np.argsort(W, 1)[:, :-8]
    np.put_along_axis(W, small, 0.0, 1)
tot = W.sum(1, keepdims=True)
print(f"FIT unweighted vertices: {(tot[:, 0] == 0).sum()}")
W = W / np.maximum(tot, 1e-9)

# ---- hand check: how close the glove's fingers are to the finger bones ---------------------------------------------
for s in ("l", "r"):
    fing = [n for n in UB if n.endswith("_" + s) and n.split("_")[0] in ("thumb", "index", "middle", "ring", "pinky")]
    idx = np.where(W[:, [ub[n] for n in fing]].sum(1) > 0.5)[0]
    if len(idx):
        dd = np.min(np.stack([seg_dist(Vp[idx], NH[b], seg_end(b)) for b in fing], 1), 1)
        print(f"FIT hand_{s}: {len(idx)} finger vertices, distance to nearest finger bone median {np.median(dd) * 100:.1f} cm,"
              f" p95 {np.percentile(dd, 95) * 100:.1f} cm")

# ---- build the new mesh object on the mannequin armature -----------------------------------------------------------
me = m_mesh.data.copy()
me.name = NAME
obj = bpy.data.objects.new(NAME, me)
bpy.context.scene.collection.objects.link(obj)
obj.parent = u_arm
obj.matrix_parent_inverse = Matrix.Identity(4)
loc = u_arm.matrix_world.inverted()
me.vertices.foreach_set("co", np.array([tuple(loc @ Vector(p)) for p in Vp]).ravel())
obj.vertex_groups.clear()
vg = {n: obj.vertex_groups.new(name=n) for n in UB}
for k, n in enumerate(UB):
    nz = np.nonzero(W[:, k])[0]
    for i in nz:
        vg[n].add([int(i)], float(W[i, k]), "REPLACE")
mod = obj.modifiers.new("Armature", "ARMATURE")
mod.object = u_arm
for o in (m_arm, m_mesh):
    bpy.data.objects.remove(o)
# smooth shading (Meshy exports flat faces; the moved vertices make its stored normals wrong anyway)
if me.has_custom_normals:
    me.normals_split_custom_set([(0.0, 0.0, 0.0)] * len(me.loops))
me.shade_smooth()
me.update()

bpy.ops.object.select_all(action="DESELECT")
u_arm.select_set(True)
obj.select_set(True)
bpy.context.view_layer.objects.active = u_arm
bpy.ops.export_scene.fbx(filepath=OUT, use_selection=True, object_types={"ARMATURE", "MESH"}, add_leaf_bones=False,
                         bake_anim=False, armature_nodetype="NULL", use_armature_deform_only=False,
                         mesh_smooth_type="FACE", use_mesh_modifiers=False, path_mode="STRIP")
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(ROOT, "fbx", NAME + ".blend"))
print("FIT wrote", OUT)
