# A Meshy (Mixamo-rig) animation retargeted onto the UE5 mannequin, for the game's moves (Rob 2026-12-08: the hurdle).
#
#   E:\Blender\blender.exe -b --factory-startup -P art/moves/retarget_meshy_clip.py -- <source fbx> <name> [--mirror]
#
# In:  a Meshy "animated, without skin" download (its 52-bone "mixamorig:" rig), e.g. art/moves/source/meshy_hurdle.fbx.
# Out: art/moves/fbx/Move_<name>.fbx (60 fps, in place: the pelvis keeps its height and lean but never travels; the sim
#      moves the body), and prints the clip's phases (take-off, top, landing) and the foot it leaves the ground from.
#      --bind <fbx>: see below. --mirror: the same move left for right (the other take-off foot). --follow: turned frame by frame, not once, so
#      a move along a curve (the catch) faces -Y all the way (its hips' heading, smoothed over a third of a second).
# How (as art/qb/mocap_throw.py): the mannequin stood in the Meshy rig's bind pose gives each bone's fixed offset; each
# frame copies the Meshy bones' world rotations through it, turned so the move faces -Y (the mannequin's forward); the
# pelvis follows the hips' height (scaled to the mannequin's); the legs are put back on the Meshy feet with two-bone IK,
# knees toward the Meshy knees. Mirrored: each bone takes its other side's turn from the bind pose, reflected left for right.
import math
import os
import sys
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
QB = os.path.join(HERE, "..", "qb")
args = sys.argv[sys.argv.index("--") + 1:]
CLIP_SRC, NAME, MIRROR, FOLLOW = os.path.abspath(args[0]), args[1], "--mirror" in args, "--follow" in args
# --bind <fbx>: the rig's true bind pose from a skinned download of the same body (an animation-only download's "rest" is
# often just its first frame). Default: the DL's (every move so far was made on him).
BIND = os.path.abspath(args[args.index("--bind") + 1]) if "--bind" in args else     os.path.normpath(os.path.join(HERE, "..", "player_meshy", "source", "meshy_dl_rigged.fbx"))
CLIP_OUT = os.path.join(HERE, "fbx")

# The mannequin and make_qb_anims.py's helpers (ARM, PB, BASE, two_bone, set_world_rot, key_frame...), no clips built.
sys.argv = [sys.argv[0], "--", "--only", "NONE"]
__file__ = os.path.abspath(os.path.join(QB, "make_qb_anims.py"))   # its paths (the idle) are by its own folder
exec(open(__file__, encoding="utf-8").read())

import bpy
before = set(bpy.data.objects)
bpy.ops.import_scene.fbx(filepath=CLIP_SRC)
MIX = next(o for o in bpy.data.objects if o not in before and o.type == "ARMATURE")
for o in bpy.data.objects:
    if o not in before and o.type == "MESH": o.hide_render = True
MP = MIX.pose.bones
MW = MIX.matrix_world
before = set(bpy.data.objects)
bpy.ops.import_scene.fbx(filepath=BIND)
BIND_ARM = next(o for o in bpy.data.objects if o not in before and o.type == "ARMATURE")
for o in bpy.data.objects:
    if o not in before: o.hide_render = True
if BIND_ARM.animation_data: BIND_ARM.animation_data.action = None
ACT = MIX.animation_data.action
F0, F1 = (float(x) for x in ACT.frame_range)
SRC_FPS = SC.render.fps / SC.render.fps_base

MAP = [("pelvis", "Hips", None), ("spine_01", "Spine", None), ("spine_02", "Spine", None), ("spine_03", "Spine1", None),
       ("spine_04", "Spine2", None), ("spine_05", "Spine2", None), ("neck_01", "Neck", None), ("neck_02", "Neck", None),
       ("head", "Head", None)]
for s, S in (("l", "Left"), ("r", "Right")):
    MAP += [("clavicle_" + s, S + "Shoulder", ("upperarm_" + s, S + "Arm")), ("upperarm_" + s, S + "Arm", ("lowerarm_" + s, S + "ForeArm")),
            ("lowerarm_" + s, S + "ForeArm", ("hand_" + s, S + "Hand")), ("hand_" + s, S + "Hand", ("middle_01_" + s, S + "HandMiddle1"))]
    for fing, F in (("index", "Index"), ("middle", "Middle"), ("ring", "Ring"), ("pinky", "Pinky"), ("thumb", "Thumb")):
        for k in (1, 2, 3):
            nxt = ("%s_%02d_%s" % (fing, k + 1, s), "%sHand%s%d" % (S, F, k + 1)) if k < 3 else None
            MAP.append(("%s_%02d_%s" % (fing, k, s), "%sHand%s%d" % (S, F, k), nxt))
    MAP += [("thigh_" + s, S + "UpLeg", ("calf_" + s, S + "Leg")), ("calf_" + s, S + "Leg", ("foot_" + s, S + "Foot")),
            ("foot_" + s, S + "Foot", ("ball_" + s, S + "ToeBase")), ("ball_" + s, S + "ToeBase", None)]
MAP = [(a, "mixamorig:" + b, (c[0], "mixamorig:" + c[1]) if c else None) for a, b, c in MAP
       if a in PB and "mixamorig:" + b in MP and (not c or "mixamorig:" + c[1] in MP)]

AW = ARM.matrix_world.to_3x3().normalized()
AK = ARM.matrix_world.to_scale().x


def other(b):  # the Meshy bone on the other side
    return b.replace("Left", "@").replace("Right", "Left").replace("@", "Right")


def rest(b): return MW @ BIND_ARM.data.bones[b].matrix_local   # the bind pose, in the clip's frame


def raw_now(b): return MW @ MP[b].matrix


MX = Matrix.Diagonal((-1.0, 1.0, 1.0))


def now_rot(b):
    """The bone's world rotation this frame; mirrored: its other side's turn from the bind pose, reflected in X."""
    if not MIRROR: return raw_now(b).to_3x3().normalized()
    o = other(b)
    d = raw_now(o).to_3x3().normalized() @ rest(o).to_3x3().normalized().inverted()
    return (MX @ d @ MX) @ rest(b).to_3x3().normalized()


def now_pos(b):
    if not MIRROR: return raw_now(b).to_translation()
    p = raw_now(other(b)).to_translation()
    return Vector((-p.x, p.y, p.z))


# 1. The mannequin in the Meshy bind pose: each bone's offset.
for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
upd()
for n, b, aim in MAP:
    if not aim: continue
    want = AW.inverted() @ (rest(aim[1]).to_translation() - rest(b).to_translation())
    have = head(aim[0]) - head(n)
    if want.length < 1e-6 or have.length < 1e-6: continue
    set_world_rot(n, have.rotation_difference(want).to_matrix() @ PB[n].matrix.to_3x3())
OFF = {n: rest(b).to_3x3().normalized().inverted() @ (AW @ PB[n].matrix.to_3x3().normalized()) for n, b, _ in MAP}
SCALE = (ARM.matrix_world @ BASE["pelvis"].to_translation()).z / rest("mixamorig:Hips").to_translation().z


TURN = {}   # --follow: source frame -> its turn to -Y


def set_src(t):
    global RF
    f = math.floor(t)
    SC.frame_set(int(f), subframe=t - f)
    if FOLLOW and TURN:
        a, b = TURN[min(max(int(f), int(F0)), int(F1))], TURN[min(int(f) + 1, int(F1))]
        RF = Matrix.Rotation(a + (b - a) * (t - f), 3, "Z")


# 2. Which way the move faces (square to the hips and shoulders, the whole clip) -> -Y.
set_src(F0)
d = Vector((0, 0, 0))   # forward = (his left - his right) x up, hips and shoulders, over the whole clip
for f in range(int(F0), int(F1) + 1):
    set_src(f)
    for a, b in (("LeftUpLeg", "RightUpLeg"), ("LeftArm", "RightArm")):
        d += (now_pos("mixamorig:" + a) - now_pos("mixamorig:" + b)).cross(Vector((0, 0, 1)))
d.z = 0
set_src(F0)
FACE = Vector((0, -1)).angle_signed(d.to_2d().normalized())
RF = Matrix.Rotation(FACE, 3, "Z")
if FOLLOW:
    heads = {}
    for f in range(int(F0), int(F1) + 1):
        set_src(f)
        v = Vector((0, 0, 0))
        for a, b in (("LeftUpLeg", "RightUpLeg"), ("LeftArm", "RightArm")):
            v += (now_pos("mixamorig:" + a) - now_pos("mixamorig:" + b)).cross(Vector((0, 0, 1)))
        heads[f] = v.to_2d().normalized()
    W = int(round(SRC_FPS / 6))   # +-1/6 s
    for f in heads:
        v = sum((heads[g] for g in range(f - W, f + W + 1) if g in heads), Vector((0, 0)))
        TURN[f] = Vector((0, -1)).angle_signed(v.normalized())
    set_src(F0)
HIPS0 = now_pos("mixamorig:Hips").copy()
HIPS_REST_Z = rest("mixamorig:Hips").to_translation().z
# The clip's ground: some downloads float (the diving tackle runs 13 in up). The lowest the feet get over the whole clip
# against how high they stand in the bind pose; the pelvis comes down by the difference.
FEET = ["mixamorig:%s%s" % (S, b) for S in ("Left", "Right") for b in ("Foot", "ToeBase")]
low = min(min(now_pos(b).z for b in FEET) for f in range(int(F0), int(F1) + 1) if set_src(f) is None)
GROUND = low - min(rest(b).to_translation().z for b in FEET)
set_src(F0)


def to_arm(v): return AW.inverted() @ (RF @ v) * (SCALE / AK)


def pose_at(t):
    set_src(t)
    for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
    upd()
    hips = now_pos("mixamorig:Hips")
    for n, b, _ in MAP:
        R = AW.inverted() @ RF @ now_rot(b) @ OFF[n]
        if n == "pelvis":
            rel = Vector((0.0, 0.0, hips.z - GROUND - HIPS_REST_Z))   # in place: only its height, off the clip's ground
            set_world_rot(n, R, at=BASE["pelvis"].to_translation() + to_arm(rel))
        else:
            set_world_rot(n, R)
    for s, S in (("l", "Left"), ("r", "Right")):
        foot_rot = PB["foot_" + s].matrix.to_3x3()
        ankle = head("pelvis") + to_arm(now_pos("mixamorig:%sFoot" % S) - hips)
        knee = head("pelvis") + to_arm(now_pos("mixamorig:%sLeg" % S) - hips)
        mid = (head("thigh_" + s) + ankle) / 2
        two_bone("thigh_" + s, "calf_" + s, "foot_" + s, ankle, (knee - mid).normalized(), ("thigh", "calf"))
        set_world_rot("foot_" + s, foot_rot)


# 3. Bake at 60 fps.
new_action("Move_" + NAME)
n = int(round((F1 - F0) / SRC_FPS * FPS))
for f in range(n + 1):
    pose_at(F0 + f * SRC_FPS / FPS)
    key_frame(f)

# 4. Its phases, from the mannequin's feet: take-off = the last foot leaves the ground, landing = the first comes back.
def feet_z(f):
    SC.frame_set(f); upd()
    return {s: min((ARM.matrix_world @ head(b)).z for b in ("ball_" + s, "foot_" + s)) for s in "lr"}

Z = [feet_z(f) for f in range(n + 1)]
ground = min(min(z.values()) for z in Z)
AIR = 0.05  # m off the ground
air = [min(z.values()) > ground + AIR for z in Z]
take = next((f for f in range(n + 1) if air[f]), None)
land = next((f for f in range(take or 0, n + 1) if not air[f]), None) if take is not None else None
def pelvis_z(f):
    SC.frame_set(f); upd()
    return (ARM.matrix_world @ head("pelvis")).z

top = max(range(n + 1), key=pelvis_z)
off = None
if take:
    zl, zr = Z[take - 1]["l"], Z[take - 1]["r"]
    off = "left" if zl < zr else "right"
print("MOVE %s: %.2f s at 60 fps, faced %+.0f deg%s, scale %.3f, mirrored %s" % (NAME, n / FPS, math.degrees(FACE),
      " (followed: %+.0f to %+.0f)" % (math.degrees(min(TURN.values())), math.degrees(max(TURN.values()))) if TURN else "", SCALE, MIRROR))
print("MOVE %s: take-off %.2f s (off the %s foot), top of the pelvis %.2f s, landing %.2f s; feet up to %.0f in" %
      (NAME, (take or 0) / FPS, off, top / FPS, (land or 0) / FPS, max(min(z.values()) - ground for z in Z) / 0.0254))
print("MOVE %s: %d unreachable feet; the clip's ground %+.1f in" % (NAME, SHORT["n"], GROUND / 0.0254))

# 5. A check: each limb and the trunk point the way the Meshy ones do (degrees apart, worst over the clip).
SEGS = [("pelvis", "neck_01", "Hips", "Neck"), ("thigh_l", "calf_l", "LeftUpLeg", "LeftLeg"), ("calf_l", "foot_l", "LeftLeg", "LeftFoot"),
        ("thigh_r", "calf_r", "RightUpLeg", "RightLeg"), ("calf_r", "foot_r", "RightLeg", "RightFoot"),
        ("upperarm_l", "lowerarm_l", "LeftArm", "LeftForeArm"), ("upperarm_r", "lowerarm_r", "RightArm", "RightForeArm")]
worst = {}
for f in range(0, n + 1, 4):
    set_src(F0 + f * SRC_FPS / FPS)   # (one scene clock: the source's frame first, then the clip's)
    theirs_all = {A: RF @ (now_pos("mixamorig:" + B) - now_pos("mixamorig:" + A)) for _, _, A, B in SEGS}
    SC.frame_set(f); upd()
    for a, b, A, B in SEGS:
        mine = ARM.matrix_world.to_3x3() @ (head(b) - head(a))
        theirs = theirs_all[A]
        ang = math.degrees(mine.angle(theirs))
        worst[a] = max(worst.get(a, 0), ang)
print("MOVE %s: worst angle off the source: %s" % (NAME, ", ".join("%s %.0f" % (k, v) for k, v in worst.items())))

SC.render.fps, SC.render.fps_base = FPS, 1.0
SC.frame_start, SC.frame_end = 0, n
os.makedirs(CLIP_OUT, exist_ok=True)
bpy.ops.object.select_all(action="DESELECT")
ARM.select_set(True)
bpy.context.view_layer.objects.active = ARM
bpy.ops.export_scene.fbx(filepath=os.path.join(CLIP_OUT, "Move_" + NAME + ".fbx"), use_selection=True, object_types={"ARMATURE"},
                         add_leaf_bones=False, bake_anim=True, bake_anim_use_all_actions=False,
                         bake_anim_use_nla_strips=False, bake_anim_force_startend_keying=True, bake_anim_simplify_factor=0.0,
                         armature_nodetype="NULL", use_armature_deform_only=False)
print("MOVE wrote", os.path.join(CLIP_OUT, "Move_" + NAME + ".fbx"))
