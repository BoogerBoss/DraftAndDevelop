# Ten variations of the diving tackle (Rob 2026-12-10: variety in the tackler's dive), made from the retargeted dive
# art/moves/fbx/Move_DiveTackle.fbx (read only, never written) by editing its keys. Headless:
#
#   D:\Blender-5.3.1\blender.exe -b --factory-startup -P art/moves/make_dive_variants.py
#   ... -- --only Dive03_Layout       one variant      ... -- --src <fbx>   another source dive
#
# Out: art/moves/dive_variants/fbx/Move_Dive<NN>_<Name>.fbx (60 fps, in place like the source, the mannequin's 88
#      bones) and art/moves/dive_variants/dive_variants.json: each one's length, its launch and chest-down, and the
#      window the game plays (the source's 0.70-1.35 s carried through its retiming), which FootballPlayerVisual.cpp's
#      kDiveVariants table copies. Unreal: Scripts/import_dive_variants.py.
#
# The source (in place, facing -Y): the gather to frame 49 (0.8 s), the launch, flat out and the chest down at 73
# (1.2 s), the slide to 179. What a variant can change, each against that:
#   speed   - the gather, the flight and the slide each played faster or slower (a piecewise time warp; every frame
#             re-sampled from the source's curves, so nothing jumps)
#   pitch   - the dive's angle: the body laid out flatter (+) or driven down steeper (-), over the flight only
#   yaw     - the dive's direction: the body turned left (+) or right (-) from the launch on (a dive across the man)
#   lift    - the launch height: the flight's arc raised (+) or lowered (-), in cm at its top
#   reach   - the arms: thrown forward toward where the body points (0..1) and the elbows straightened (0..1)
#   twist   - the body twisted through the spine (degrees, + to the left), a shoulder leading
#   mirror  - left for right: the same move off the other foot (every bone takes its other side's pose, reflected)
# A body part never ends lower than the source has it at the same moment (the ground stays the ground): where an edit
# would push one through, the whole body is lifted by the difference.
import json
import math
import os
import sys

import bpy
from bpy_extras import anim_utils
from mathutils import Matrix, Quaternion, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
SRC = os.path.abspath(args[args.index("--src") + 1]) if "--src" in args else os.path.join(HERE, "fbx", "Move_DiveTackle.fbx")
ONLY = args[args.index("--only") + 1] if "--only" in args else None
OUT = os.path.join(HERE, "dive_variants")
FPS = 60
LAUNCH, DOWN = 49.0, 73.0           # the source's launch and chest-down frames
WINDOW = (0.70, 1.35)                # the window of the source the game plays (s), FootballPlayerVisual's BeginFall

# name, gather speed, flight speed, slide speed, pitch, yaw, lift, arm reach, elbows straight, twist, mirror
VARIANTS = [
    ("Dive01_Quick",      1.35, 1.15, 1.00,   0,   0,   0, 0.3, 0.3,   0, False),  # a quicker trigger, a snappier flight
    ("Dive02_Hang",       1.00, 0.72, 1.00,   8,   0,  24, 0.4, 0.5,   0, False),  # longer in the air, a higher arc
    ("Dive03_Layout",     1.00, 0.90, 0.90,  20,   0,  12, 0.9, 0.9,   0, False),  # laid out flat, arms full stretch
    ("Dive04_Steep",      1.10, 1.30, 1.10, -20,   0, -14, 0.2, 0.2,   0, False),  # driven down at the legs, low and fast
    ("Dive05_AcrossL",    1.00, 1.00, 1.00,   4,  35,   4, 0.5, 0.4,  18, False),  # across the man to the left
    ("Dive06_AcrossR",    1.00, 1.00, 1.00,   4,  35,   4, 0.5, 0.4,  18, True),   # the same, mirrored: to the right
    ("Dive07_LungeL",     0.85, 0.95, 1.00,   8,  15,   6, 0.8, 0.7,  30, False),  # a late lunge, left shoulder first
    ("Dive08_LungeR",     0.85, 0.95, 1.00,   8,  15,   6, 0.8, 0.7,  30, True),   # the same, mirrored
    ("Dive09_Mirror",     1.00, 1.00, 1.00,   0,   0,   0, 0.0, 0.0,   0, True),   # the source, off the other foot
    ("Dive10_Desperate",  1.15, 0.85, 0.85,  16,  -8,  10, 1.0, 1.0, -12, False),  # a full-length reach from behind
]


def smoothstep(u):
    u = min(1.0, max(0.0, u))
    return u * u * (3 - 2 * u)


# ---------------------------------------------------------------- the mannequin's true rest (for the mirror)
# The dive's FBX carries a crouched bind pose, not the mannequin's: the symmetric rest comes from the mannequin's idle
# (art/qb/source/MM_Idle.fbx, exported from the engine's SK_Mannequin), each bone's armature-space frame at rest.
MM = os.path.normpath(os.path.join(HERE, "..", "qb", "source", "MM_Idle.fbx"))
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=MM, automatic_bone_orientation=False)
_mm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
REST_MM = {b.name: b.matrix_local.copy() for b in _mm.data.bones}

# ---------------------------------------------------------------- the source
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.scene.render.fps = FPS
bpy.ops.import_scene.fbx(filepath=SRC, automatic_bone_orientation=False)
ARM = next(o for o in bpy.data.objects if o.type == "ARMATURE")
SRC_ACT = ARM.animation_data.action
CB = anim_utils.action_get_channelbag_for_slot(SRC_ACT, ARM.animation_data.action_slot)
F0, F1 = (int(round(v)) for v in SRC_ACT.frame_range)
BONES = list(ARM.data.bones)                       # parents before children (Blender keeps the hierarchy order)
NAMES = [b.name for b in BONES]
for b in BONES:
    assert b.parent is None or NAMES.index(b.parent.name) < NAMES.index(b.name), b.name
for pb in ARM.pose.bones:
    pb.rotation_mode = "QUATERNION"

CURVES = {}                                        # bone -> {"location": [fc x3], "rotation_quaternion": [x4], "scale": [x3]}
for fc in CB.fcurves:
    if not fc.data_path.startswith("pose.bones["):
        continue
    bone = fc.data_path.split('"')[1]
    prop = fc.data_path.rsplit(".", 1)[1]
    CURVES.setdefault(bone, {}).setdefault(prop, {})[fc.array_index] = fc
for bone, props in CURVES.items():
    assert "rotation_euler" not in props, "the source keys Euler rotations: " + bone

REST = {b.name: b.matrix_local.copy() for b in BONES}
REST_REL = {b.name: (REST[b.parent.name].inverted() @ REST[b.name]) if b.parent else REST[b.name] for b in BONES}
PARENT = {b.name: b.parent.name if b.parent else None for b in BONES}
CHILDREN = {n: [] for n in NAMES}
for n in NAMES:
    if PARENT[n]:
        CHILDREN[PARENT[n]].append(n)


def subtree(n):
    out, stack = [], [n]
    while stack:
        x = stack.pop()
        out.append(x)
        stack.extend(CHILDREN[x])
    return out


def basis_at(t):
    """Each bone's local (basis) matrix in the source at frame t (fractional: the curves evaluated between keys)."""
    out = {}
    for n in NAMES:
        p = CURVES.get(n, {})
        loc = Vector([p["location"][i].evaluate(t) if "location" in p and i in p["location"] else 0.0 for i in range(3)])
        if "rotation_quaternion" in p:
            q = Quaternion([p["rotation_quaternion"][i].evaluate(t) if i in p["rotation_quaternion"] else (1.0 if i == 0 else 0.0) for i in range(4)])
            q.normalize()
        else:
            q = Quaternion()
        sc = Vector([p["scale"][i].evaluate(t) if "scale" in p and i in p["scale"] else 1.0 for i in range(3)])
        out[n] = Matrix.LocRotScale(loc, q, sc)
    return out


def fk(basis):
    """Armature-space pose matrices from local ones."""
    A = {}
    for n in NAMES:
        A[n] = (A[PARENT[n]] @ REST_REL[n] @ basis[n]) if PARENT[n] else (REST_REL[n] @ basis[n])
    return A


def ik(A):
    """Local (basis) matrices from armature-space ones: the inverse of fk."""
    out = {}
    for n in NAMES:
        parent = A[PARENT[n]] if PARENT[n] else Matrix.Identity(4)
        out[n] = REST_REL[n].inverted() @ parent.inverted() @ A[n]
    return out


def head(A, n):
    return A[n].to_translation()


def lowest(A):
    """The lowest point of the body (bone heads; the ik helper bones and the root helpers aren't body)."""
    return min(head(A, n).z for n in NAMES if not n.startswith("ik_") and n not in ("interaction", "center_of_mass"))


# Mirror: reflect across the armature's left-right axis (the one the _l and _r hands sit apart on), each bone taking
# its other side's pose: A'(b) = S A(other) F_b, F_b the fixed axis flip between the two sides' frames at rest
# (S REST(other) F_b = REST(b) on the mannequin's true rest).
_hl, _hr = REST_MM["hand_l"].to_translation(), REST_MM["hand_r"].to_translation()
LAT = max(range(3), key=lambda i: abs(_hl[i] - _hr[i]))
REFLECT = Matrix.Identity(4)
REFLECT[LAT][LAT] = -1.0
UP = 2                                             # armature Z is up (the pelvis rises on the launch)


def other_side(n):
    for a, b in (("_l", "_r"), ("_r", "_l")):
        if n.endswith(a) and n[:-2] + b in REST:
            return n[:-2] + b
        if ("_" + a[1] + "_") in n:
            m = n.replace("_" + a[1] + "_", "_" + b[1] + "_")
            if m in REST:
                return m
    return n


FLIP = {}
for n in NAMES:                                    # the mannequin must be symmetric for the mirror to hold
    assert n in REST_MM, "the mannequin's idle has no " + n
    m = other_side(n)
    if n == "ik_hand_gun":                         # one-sided (the gun hand's helper): reflected where it is
        FLIP[n] = REFLECT.copy()
        continue
    d = (REFLECT @ REST_MM[m]).to_translation() - REST_MM[n].to_translation()
    assert d.length < 0.5, "the mannequin's rest isn't symmetric at " + n
    F = ((REFLECT @ REST_MM[m]).to_3x3().inverted() @ REST_MM[n].to_3x3())
    for i in range(3):                             # an axis flip: every entry -1, 0 or 1
        for j in range(3):
            assert min(abs(F[i][j]), abs(abs(F[i][j]) - 1)) < 0.02, "no clean flip at %s: %s" % (n, F)
            F[i][j] = float(round(F[i][j]))
    FLIP[n] = F.to_4x4()


def mirrored(A):
    return {n: REFLECT @ A[other_side(n)] @ FLIP[n] for n in NAMES}


def about(pivot, R3):
    """A 4x4 turning R3 about the point pivot."""
    return Matrix.Translation(pivot) @ R3.to_4x4() @ Matrix.Translation(-pivot)


def turn_subtree(A, n, M):
    for d in subtree(n):
        A[d] = M @ A[d]


def turn_all(A, M):
    for n in NAMES:
        A[n] = M @ A[n]


# ---------------------------------------------------------------- the time warp
def warp_for(gather, flight, slide):
    """New frame -> source frame. The gather, flight and slide each run at their speed (1.25 = 25% faster)."""
    l = F0 + (LAUNCH - F0) / gather
    d = l + (DOWN - LAUNCH) / flight
    end = d + (F1 - DOWN) / slide
    knots = [(F0, F0), (l, LAUNCH), (d, DOWN), (end, F1)]

    def src(f):
        for (a0, b0), (a1, b1) in zip(knots, knots[1:]):
            if f <= a1 or (a1, b1) == knots[-1]:
                u = (f - a0) / (a1 - a0)
                return b0 + (b1 - b0) * min(1.0, max(0.0, u))
        return F1

    def new(fs):  # source frame -> new frame
        for (a0, b0), (a1, b1) in zip(knots, knots[1:]):
            if fs <= b1:
                return a0 + (a1 - a0) * (fs - b0) / (b1 - b0)
        return end
    return src, new, end


# ---------------------------------------------------------------- one variant
def build(v):
    name, gather, flight, slide, pitch, yaw, lift, reach, straight, twist, mirror = v
    src, new, end = warp_for(gather, flight, slide)
    frames = list(range(F0, int(math.floor(end)) + 1))
    keys = {n: {"location": [], "rotation_quaternion": [], "scale": []} for n in NAMES}
    lowest_gap = 0.0
    prev_q = {}
    for f in frames:
        t = src(f)
        A0 = fk(basis_at(t))
        A = mirrored(mirrored(A0)) if mirror is None else mirrored(A0) if mirror else dict(A0)  # None: mirrored twice (a check)
        floor = lowest(A0)
        # where the move is: 0 before the launch, 1 from the chest down on; the flight's arc peaks between
        u = smoothstep((t - (LAUNCH - 6)) / (DOWN - LAUNCH + 6))
        arc = math.sin(math.pi * min(1.0, max(0.0, (t - LAUNCH) / (DOWN - LAUNCH))))
        pel = head(A, "pelvis")
        if pitch:   # the body's angle in flight, about the left-right axis through the pelvis
            axis = Vector((0, 0, 0)); axis[LAT] = 1.0
            sign = -1.0 if LAT == 0 else 1.0                       # + lifts the head (forward, toward -Y) and lays him out
            turn_all(A, about(pel, Matrix.Rotation(math.radians(sign * pitch * arc), 3, axis)))
        if yaw:     # the dive's direction, held once he's turned
            ground = Vector(pel); ground[UP] = 0.0
            turn_all(A, about(ground, Matrix.Rotation(math.radians(yaw * u * (-1 if mirror else 1)), 3, "Z")))
        if lift:
            turn_all(A, Matrix.Translation(Vector((0, 0, lift * arc))))
        if twist:   # a shoulder leading, through the spine, held from the launch on
            ang = math.radians(twist * u * (-1 if mirror else 1)) / 4
            for sb, nxt in (("spine_02", "spine_03"), ("spine_03", "spine_04"), ("spine_04", "spine_05"), ("spine_05", "neck_01")):
                axis = (head(A, nxt) - head(A, sb)).normalized()   # along the spine, bone to bone
                turn_subtree(A, sb, about(head(A, sb), Matrix.Rotation(ang, 3, axis)))
        if reach or straight:   # the arms thrown forward where the body points, the elbows opened
            w = smoothstep((t - (LAUNCH - 10)) / 16.0) * (1.0 - 0.5 * smoothstep((t - DOWN - 20) / 40.0))
            body = (head(A, "head") - head(A, "pelvis")).normalized()
            for s in ("l", "r"):
                ua, la, hd = "upperarm_" + s, "lowerarm_" + s, "hand_" + s
                if reach:
                    sh = head(A, ua)
                    cur = (head(A, hd) - sh).normalized()
                    q = cur.rotation_difference(body)
                    q = Quaternion().slerp(q, reach * w * 0.8)
                    turn_subtree(A, ua, about(sh, q.to_matrix()))
                if straight:
                    el = head(A, la)
                    up_dir = (el - head(A, ua)).normalized()
                    lo_dir = (head(A, hd) - el).normalized()
                    bend = up_dir.angle(lo_dir)
                    ax = lo_dir.cross(up_dir)
                    if bend > 0.05 and ax.length > 1e-6:
                        turn_subtree(A, la, about(el, Matrix.Rotation(bend * straight * w * 0.7, 3, ax.normalized())))
        # the ground: never lower than the source at this moment
        gap = floor - lowest(A)
        if gap > 0:
            turn_all(A, Matrix.Translation(Vector((0, 0, gap))))
            lowest_gap = max(lowest_gap, gap)
        B = ik(A)
        for n in NAMES:
            loc, q, sc = B[n].decompose()
            if n in prev_q and prev_q[n].dot(q) < 0:              # keep quaternions on one side (no flips between keys)
                q = -q
            prev_q[n] = q
            keys[n]["location"].append(loc)
            keys[n]["rotation_quaternion"].append(q)
            keys[n]["scale"].append(sc)

    # a fresh action with the keys written straight into its curves
    act = bpy.data.actions.new(name)
    slot = act.slots.new(id_type="OBJECT", name=ARM.name)
    ARM.animation_data.action = act
    ARM.animation_data.action_slot = slot
    cb = act.layers.new("Layer").strips.new(type="KEYFRAME").channelbag(slot, ensure=True)
    for n in NAMES:
        for prop, size in (("location", 3), ("rotation_quaternion", 4), ("scale", 3)):
            vals = keys[n][prop]
            for i in range(size):
                fc = cb.fcurves.new('pose.bones["%s"].%s' % (n, prop), index=i, group_name=n)
                fc.keyframe_points.add(len(frames))
                co = []
                for f, val in zip(frames, vals):
                    co += [f - F0, val[i]]                # from frame 0: the exporter counts time from 0, as the source does
                fc.keyframe_points.foreach_set("co", co)
                fc.keyframe_points.foreach_set("interpolation", [1] * len(frames))  # LINEAR, as the source
                fc.update()
    scn = bpy.context.scene
    scn.frame_start, scn.frame_end = 0, frames[-1] - F0
    os.makedirs(os.path.join(OUT, "fbx"), exist_ok=True)
    path = os.path.join(OUT, "fbx", "Move_" + name + ".fbx")
    for o in bpy.data.objects:
        o.select_set(o == ARM)
    bpy.context.view_layer.objects.active = ARM
    bpy.ops.export_scene.fbx(filepath=path, use_selection=True, object_types={"ARMATURE"},
                             add_leaf_bones=False, bake_anim=True, bake_anim_use_all_actions=False,
                             bake_anim_use_nla_strips=False, bake_anim_force_startend_keying=True,
                             bake_anim_simplify_factor=0.0, armature_nodetype="NULL", use_armature_deform_only=False)
    ARM.animation_data.action = SRC_ACT
    to_s = lambda fr: round((fr - F0) / FPS, 3)
    info = {"name": name, "fbx": os.path.relpath(path, HERE).replace("\\", "/"), "frames": len(frames),
            "length": to_s(frames[-1]), "launch": to_s(new(LAUNCH)), "chestDown": to_s(new(DOWN)),
            "from": to_s(new(F0 + WINDOW[0] * FPS)), "to": to_s(new(F0 + WINDOW[1] * FPS)),
            "gather": gather, "flight": flight, "slide": slide, "pitch": pitch, "yaw": yaw, "lift": lift,
            "reach": reach, "straight": straight, "twist": twist, "mirror": mirror, "liftedForGround": round(lowest_gap, 1)}
    print("DIVE %-18s %3d frames  launch %.2f s  down %.2f s  window %.2f-%.2f s  ground lift %.1f cm" % (
        name, len(frames), info["launch"], info["chestDown"], info["from"], info["to"], lowest_gap))
    return info


# ---------------------------------------------------------------- run
before = os.path.getmtime(SRC)
if "--identity" in args:                           # a check: the source through the whole pipeline, nothing edited
    VARIANTS.append(("Check_Identity", 1.0, 1.0, 1.0, 0, 0, 0, 0.0, 0.0, 0, False))
    VARIANTS.append(("Check_Twice", 1.0, 1.0, 1.0, 0, 0, 0, 0.0, 0.0, 0, None))
done = [build(v) for v in VARIANTS if ONLY in (None, v[0])]
assert os.path.getmtime(SRC) == before, "the source dive was touched"
jp = os.path.join(OUT, "dive_variants.json")
old = []
if ONLY and os.path.exists(jp):
    old = [d for d in json.load(open(jp, encoding="utf-8")) if d["name"] != ONLY]
allv = sorted(old + done, key=lambda d: d["name"])
src_info = {"source": os.path.relpath(SRC, HERE).replace("\\", "/"), "window": list(WINDOW), "launch": round((LAUNCH - F0) / FPS, 3),
            "chestDown": round((DOWN - F0) / FPS, 3)}
json.dump(allv, open(jp, "w", encoding="utf-8"), indent=1)
json.dump(src_info, open(os.path.join(OUT, "source.json"), "w", encoding="utf-8"), indent=1)
print("DIVE wrote %d variants to %s" % (len(done), os.path.join(OUT, "fbx")))
