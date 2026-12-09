# The QB's mocap throw (Rob 2026-12-03, a trial beside the hand-keyed QB_Throw): the one throw in Rob's Mixamo take
# (art/qb/source/Football_Quarterback_mixamo.fbx, its release at 24.3 s) retargeted onto the UE5 mannequin.
#
#   D:\Blender-5.3.1\blender.exe -b --factory-startup -P art/qb/mocap_throw.py
#
# Out: art/qb/fbx/QB_ThrowMocap.fbx (60 fps, in place, thrown at -Y as QB_Throw is) and
#      unreal/Football/Source/Football/FootballQbMocap.h (its release and length).
# How: the mannequin is first stood in the Mixamo rig's T-pose (each limb bone turned the least that points it as the
# Mixamo bone points), which gives each bone's fixed offset from its Mixamo bone; each frame then copies the Mixamo
# bones' world rotations through those offsets, the whole take turned so the throw goes to -Y. The pelvis follows the
# hips (scaled to the mannequin's height; across the ground from the clip's first frame), and the legs are put back
# on the Mixamo feet with two-bone IK (the legs' lengths differ), knees toward the Mixamo knees.
import math
import os
import sys
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
MOCAP = os.path.join(HERE, "source", "Football_Quarterback_mixamo.fbx")
MOCAP_HEADER = os.path.join(REPO, "unreal", "Football", "Source", "Football", "FootballQbMocap.h")

# The take's throw (Mixamo frames, 24 fps): the ball comes off the chest at ~568, the stride and cock ~576, the release
# at 584 (the right hand's fastest, 7.2 m/s), the follow-through to ~596 (after it he raises a fist by his head: cut). The clip starts START frames in so the windup
# the game has to fit into the sim's (0.25 s at a 75 release) is 0.4 s, not 0.67.
START, RELEASE_F, END = 574.0, 584.0, 596.0
MIX_FPS = 24.0

# Load the mannequin and make_qb_anims.py's helpers (ARM, PB, BASE, two_bone, set_world_rot, key_frame, export...)
# without building any of its clips.
sys.argv = [sys.argv[0], "--", "--only", "NONE"]
exec(open(os.path.join(HERE, "make_qb_anims.py"), encoding="utf-8").read())

import bpy
before = set(bpy.data.objects)
bpy.ops.import_scene.fbx(filepath=MOCAP)
MIX = next(o for o in bpy.data.objects if o not in before and o.type == "ARMATURE")
for o in bpy.data.objects:
    if o not in before and o.type == "MESH": o.hide_render = True
MP = MIX.pose.bones
MW = MIX.matrix_world

# Mannequin bone <- Mixamo bone (rotation copied), and for the limbs the child each aims at (for the T-pose).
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
MAP = [(a, "mixamorig:" + b, (c[0], "mixamorig:" + c[1]) if c else None) for a, b, c in MAP if a in PB]

AW = ARM.matrix_world.to_3x3().normalized()
AK = ARM.matrix_world.to_scale().x  # world m per armature unit


def mix_rest(b):  # Mixamo bone's bind pose, world
    return MW @ MIX.data.bones[b].matrix_local


def mix_now(b):
    return MW @ MP[b].matrix


# 1. The mannequin in the Mixamo T-pose.
for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
upd()
for n, b, aim in MAP:
    if not aim: continue
    want = AW.inverted() @ (mix_rest(aim[1]).to_translation() - mix_rest(b).to_translation())
    have = head(aim[0]) - head(n)
    if want.length < 1e-6 or have.length < 1e-6: continue
    set_world_rot(n, have.rotation_difference(want).to_matrix() @ PB[n].matrix.to_3x3())
OFF = {n: mix_rest(b).to_3x3().normalized().inverted() @ (AW @ PB[n].matrix.to_3x3().normalized()) for n, b, _ in MAP}
SCALE = (ARM.matrix_world @ BASE["pelvis"].to_translation()).z / mix_rest("mixamorig:Hips").to_translation().z

# 2. The throw's direction (the hand's travel into the release) -> -Y.
SC.frame_set(int(RELEASE_F) - 4); a = mix_now("mixamorig:RightHand").to_translation()
SC.frame_set(int(RELEASE_F) + 2); b = mix_now("mixamorig:RightHand").to_translation()
d = Vector((b.x - a.x, b.y - a.y, 0)).normalized()
FACE = Vector((0, -1, 0)).to_2d().angle_signed(d.to_2d())  # turn the take by this about Z
RF = Matrix.Rotation(FACE, 3, "Z")


def set_mix_frame(t):
    f = math.floor(t)
    SC.frame_set(int(f), subframe=t - f)


set_mix_frame(START)
HIPS0 = mix_now("mixamorig:Hips").to_translation().copy()
HIPS_REST_Z = mix_rest("mixamorig:Hips").to_translation().z


def to_arm(v_world_rel):  # a world offset in the turned, scaled take -> armature units
    return AW.inverted() @ (RF @ v_world_rel) * (SCALE / AK)


def pose_at(t):
    set_mix_frame(t)
    for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
    upd()
    hips = mix_now("mixamorig:Hips").to_translation()
    for n, b, _ in MAP:
        R = AW.inverted() @ RF @ mix_now(b).to_3x3().normalized() @ OFF[n]
        if n == "pelvis":
            rel = Vector((hips.x - HIPS0.x, hips.y - HIPS0.y, hips.z - HIPS_REST_Z))
            set_world_rot(n, R, at=BASE["pelvis"].to_translation() + to_arm(rel))
        else:
            set_world_rot(n, R)
    # the legs back onto the Mixamo feet, knees toward the Mixamo knees
    for s, S in (("l", "Left"), ("r", "Right")):
        foot_rot = PB["foot_" + s].matrix.to_3x3()
        ankle = head("pelvis") + to_arm(mix_now("mixamorig:%sFoot" % S).to_translation() - hips)
        knee = head("pelvis") + to_arm(mix_now("mixamorig:%sLeg" % S).to_translation() - hips)
        mid = (head("thigh_" + s) + ankle) / 2
        two_bone("thigh_" + s, "calf_" + s, "foot_" + s, ankle, (knee - mid).normalized(), ("thigh", "calf"))
        set_world_rot("foot_" + s, foot_rot)


# 3. Bake at 60 fps.
new_action("QB_ThrowMocap")
n = int(round((END - START) / MIX_FPS * FPS))
for f in range(n + 1):
    pose_at(START + f * MIX_FPS / FPS)
    key_frame(f)
release = (RELEASE_F - START) / MIX_FPS
length = n / FPS
SC.frame_set(int(round(release * FPS))); upd()
hr = ARM.matrix_world @ head("hand_r")
print("QB mocap: %.2f s, release at %.2f s; hand at release %.2f m up, %.2f m ahead, %.2f m right; turned %.0f deg; scale %.3f; %d unreachable feet" %
      (length, release, hr.z, -hr.y, -hr.x, math.degrees(FACE), SCALE, SHORT["n"]))
lowest = min(((ARM.matrix_world @ head(x)).z for f in range(0, n + 1, 3) for x in ("ball_l", "ball_r") if SC.frame_set(f) is None), default=0)
print("QB mocap: lowest ball of the foot %.3f m (the base idle stands it at %.3f)" % (lowest, (ARM.matrix_world @ BASE["ball_l"].to_translation()).z))
SC.render.fps, SC.render.fps_base = FPS, 1.0  # (the Mixamo import set the scene to its 24 fps; the keys are at 60)
export("ThrowMocap", n)
with open(MOCAP_HEADER, "w", newline="\r\n") as fh:
    fh.write("#pragma once\n\n// Generated by art/qb/mocap_throw.py: don't edit. QB_ThrowMocap (Content/Animation/QB): the mocap throw, a trial\n"
             "// beside QB_Throw (the default; -FootballKeyedThrow plays QB_Throw).\n"
             "inline constexpr float QbMocapThrowRelease = %.3ff; // s into QB_ThrowMocap the ball leaves his hand\n"
             "inline constexpr float QbMocapThrowLength = %.3ff;\n" % (release, length))
