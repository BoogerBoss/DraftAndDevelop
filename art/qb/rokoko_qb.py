# The QB's Rokoko clips (Rob 2026-12-03): his own capture (art/qb/source/Rokoko_DropBackAndThrow.fbx, Rokoko's Newton
# rig, 30 fps: a drop from a shotgun crouch, one long step back and a gather, about 1.3 yd, then a walk-up and a throw) on the UE5 mannequin.
#
#   D:\Blender-5.3.1\blender.exe -b --factory-startup -P art/qb/rokoko_qb.py
#
# Out: art/qb/fbx/QB_Drop_Gun1R.fbx (the take's drop fitted to the shotgun 1-step drop),
#      QB_ThrowRokoko.fbx (the throw, for every throw), all 60 fps; unreal/Football/Source/Football/FootballQbRokoko.h
#      (the drops' travel tables, as FootballQbClips.h's, and the throw's release and length).
# How: as mocap_throw.py - the mannequin stood in the source rig's T-pose gives each bone's offset, then each frame
# copies the source bones' world rotations through them, the take turned to face -Y (downfield). Then:
#   - the drop: its travel along the drop line scaled so the set lands at the sim's depth, his stance kept; in place,
#     the pelvis's travel
#     back written to the table the game plays it by; his sideways drift taken out;
#   - the feet: each plant (a foot slower than FOOT_STILL and near its floor) pinned where it landed, so planted feet
#     don't slide (the capture's did, up to 2 mph); the ankle's height mapped from the source floor to the
#     mannequin's;
#   - the legs put back on those feet with two-bone IK (knees toward the source's), the pelvis lowered only when a
#     foot is out of reach;
#   - the throw: from 0.4 s before the release (the hand's fastest) to 0.4 s after; the walk-up into it shortened to
#     WALK_KEEP of its length, feet pinned the same way; turned so the ball goes to -Y.
import math
import os
import sys
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
SOURCE = os.path.join(HERE, "source", "Rokoko_DropBackAndThrow.fbx")
ROKOKO_HEADER = os.path.join(REPO, "unreal", "Football", "Source", "Football", "FootballQbRokoko.h")

DROP_A, DROP_B = 4, 43        # source frames: the crouch before the first step, the set (deepest)
# m back at the set: the sim's gun 1-step (make_qb_anims.py's table). Not the 3-step (2.26 m): the take is one long
# step back (the right foot nearly 5 ft) and a gather, so stretched to 2.5 yd that step is out of the legs' reach (a
# foot pulled in up to 33 in); a 3-step needs its own take.
GUN = {"Gun1R": 0.90}
WALK_KEEP = 0.45              # of the walk-up into the throw
FOOT_STILL = 0.55             # m/s: slower than this (and near the floor) a foot is planted
FOOT_FLOOR = 0.06             # m above its lowest

sys.argv = [sys.argv[0], "--", "--only", "NONE"]
exec(open(os.path.join(HERE, "make_qb_anims.py"), encoding="utf-8").read())

import bpy
before = set(bpy.data.objects)
bpy.ops.import_scene.fbx(filepath=SOURCE)
SRC_FPS = SC.render.fps / SC.render.fps_base
SRC = next(o for o in bpy.data.objects if o not in before and o.type == "ARMATURE")
for o in bpy.data.objects:
    if o not in before and o.type == "MESH": o.hide_render = True
SP = SRC.pose.bones
SW = SRC.matrix_world

MAP = [("pelvis", "Hips", None), ("spine_01", "Spine1", None), ("spine_02", "Spine2", None), ("spine_03", "Spine3", None),
       ("spine_04", "Spine4", None), ("spine_05", "Spine4", None), ("neck_01", "Neck", None), ("neck_02", "Neck", None),
       ("head", "Head", None)]
for s, S in (("l", "Left"), ("r", "Right")):
    MAP += [("clavicle_" + s, S + "Shoulder", ("upperarm_" + s, S + "Arm")), ("upperarm_" + s, S + "Arm", ("lowerarm_" + s, S + "ForeArm")),
            ("lowerarm_" + s, S + "ForeArm", ("hand_" + s, S + "Hand")), ("hand_" + s, S + "Hand", ("middle_01_" + s, S + "Finger3Proximal"))]
    MAP += [("thumb_01_" + s, S + "Finger1Metacarpal", ("thumb_02_" + s, S + "Finger1Proximal")),
            ("thumb_02_" + s, S + "Finger1Proximal", ("thumb_03_" + s, S + "Finger1Distal")), ("thumb_03_" + s, S + "Finger1Distal", None)]
    for fing, k in (("index", 2), ("middle", 3), ("ring", 4), ("pinky", 5)):
        F = "%sFinger%d" % (S, k)
        MAP += [("%s_metacarpal_%s" % (fing, s), F + "Metacarpal", ("%s_01_%s" % (fing, s), F + "Proximal")),
                ("%s_01_%s" % (fing, s), F + "Proximal", ("%s_02_%s" % (fing, s), F + "Medial")),
                ("%s_02_%s" % (fing, s), F + "Medial", ("%s_03_%s" % (fing, s), F + "Distal")), ("%s_03_%s" % (fing, s), F + "Distal", None)]
    MAP += [("thigh_" + s, S + "Thigh", ("calf_" + s, S + "Shin")), ("calf_" + s, S + "Shin", ("foot_" + s, S + "Foot")),
            ("foot_" + s, S + "Foot", ("ball_" + s, S + "Toe")), ("ball_" + s, S + "Toe", None)]
MAP = [(a, b, c) for a, b, c in MAP if a in PB and b in SP and (c is None or (c[0] in PB and c[1] in SP))]

AW = ARM.matrix_world.to_3x3().normalized()
AMW = ARM.matrix_world
AMI = ARM.matrix_world.inverted()


def src_rest(b): return SW @ SRC.data.bones[b].matrix_local
def src_now(b): return SW @ SP[b].matrix
def src_pos(b): return (SW @ SP[b].head).copy()


def src_frame(t):
    f = math.floor(t)
    SC.frame_set(int(f), subframe=t - f)


# 1. The mannequin in the source's T-pose; each bone's offset.
for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
upd()
for n, b, aim in MAP:
    if not aim: continue
    want = AW.inverted() @ (src_rest(aim[1]).to_translation() - src_rest(b).to_translation())
    have = head(aim[0]) - head(n)
    if want.length > 1e-6 and have.length > 1e-6:
        set_world_rot(n, have.rotation_difference(want).to_matrix() @ PB[n].matrix.to_3x3())
OFF = {n: src_rest(b).to_3x3().normalized().inverted() @ (AW @ PB[n].matrix.to_3x3().normalized()) for n, b, _ in MAP}
PELVIS0 = AMW @ BASE["pelvis"].to_translation()          # the mannequin's pelvis standing, world m
SCALE = PELVIS0.z / src_rest("Hips").to_translation().z  # source m -> mannequin m
HIPS_REST_Z = src_rest("Hips").to_translation().z
ANKLE_FLOOR = {s: (AMW @ BASE["foot_" + s].to_translation()).z for s in "lr"}  # standing ankle height, world m


def turn_to(dir_world):
    """The rotation about Z that turns dir_world to -Y."""
    d = Vector((dir_world.x, dir_world.y)).normalized()
    return Matrix.Rotation(Vector((0, -1)).angle_signed(d), 3, "Z")


# 2. Sample the source: per output frame (60 fps) the turned, scaled positions of the hips, ankles and knees, and the
# bones' turned rotations.
def sample(a, b, RF, origin):
    n = int(round((b - a) / SRC_FPS * FPS))
    out = []
    for f in range(n + 1):
        t = a + f * SRC_FPS / FPS
        src_frame(t)
        def P(bn):
            v = RF @ (src_pos(bn) - origin)
            return Vector((v.x * SCALE, v.y * SCALE, src_pos(bn).z))
        out.append({"t": t, "hips": P("Hips"), "ankle": {"l": P("LeftFoot"), "r": P("RightFoot")},
                    "knee": {"l": P("LeftShin"), "r": P("RightShin")},
                    "rot": {nm: RF @ src_now(bn).to_3x3().normalized() for nm, bn, _ in MAP}})
    return out


def pin_feet(frames, label, k=1.0):
    """Each plant: the ankle held where it landed (horizontal), its height mapped to the mannequin's floor. k: the
    stretch along the drop line, taken back out when judging a foot's speed (a plant is found on the source)."""
    for s in "lr":
        zs = [fr["ankle"][s].z for fr in frames]
        floor = min(zs)
        still = []
        for i, fr in enumerate(frames):
            j = max(1, i)
            d = frames[j]["ankle"][s] - frames[j - 1]["ankle"][s]
            v = Vector((d.x, d.y / k)).length * FPS / SCALE
            still.append(v < FOOT_STILL and fr["ankle"][s].z < floor + FOOT_FLOOR)
        runs, i = [], 0
        while i < len(still):
            if still[i]:
                j = i
                while j + 1 < len(still) and still[j + 1]: j += 1
                if j - i >= 3: runs.append((i, j))
                i = j + 1
            else:
                i += 1
        for i, j in runs:
            at = frames[i]["ankle"][s].copy()
            for k in range(max(0, i - 3), min(len(frames), j + 4)):
                w = 1.0 if i <= k <= j else 1.0 - min(abs(k - i), abs(k - j)) / 4.0
                a = frames[k]["ankle"][s]
                frames[k]["ankle"][s] = Vector((a.x + (at.x - a.x) * w, a.y + (at.y - a.y) * w, a.z))
        for fr in frames:  # heights: source floor -> mannequin floor
            a = fr["ankle"][s]
            fr["ankle"][s] = Vector((a.x, a.y, ANKLE_FLOOR[s] + (a.z - floor) * SCALE))
        print("QB rokoko %s: %s foot planted %d times (%s)" % (label, s, len(runs), ", ".join("%.2f-%.2f s" % (i / FPS, j / FPS) for i, j in runs)))


LOWERED = [0.0]
PULLED = [0.0]
MAX_LOWER = 0.05  # m: the most the pelvis comes down for a foot
LOWLOG, LOWLOG_F = [], []


def pose(fr, pelvis_xy):
    """One frame: rotations copied, the pelvis at pelvis_xy (world m, turned frame) and the source's height, the legs on
    the ankles (world m; x, y relative to the same frame as pelvis_xy)."""
    for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
    upd()
    hz = PELVIS0.z + (fr["hips"].z - HIPS_REST_Z) * SCALE

    def place_pelvis(drop):
        w = Vector((PELVIS0.x + pelvis_xy.x, PELVIS0.y + pelvis_xy.y, hz - drop))
        set_world_rot("pelvis", AW.inverted() @ fr["rot"]["pelvis"] @ OFF["pelvis"], at=AMI @ w)

    place_pelvis(0.0)
    for n, b, _ in MAP:
        if n != "pelvis": set_world_rot(n, AW.inverted() @ fr["rot"][n] @ OFF[n])
    ankles = {s: Vector((PELVIS0.x + fr["ankle"][s].x, PELVIS0.y + fr["ankle"][s].y, fr["ankle"][s].z)) for s in "lr"}
    # out of reach: lower the pelvis (up to MAX_LOWER) till both feet are reached; past that the foot comes off its
    # spot toward him, lifting (a stretched plant ends early, the push-off)
    def reach(s):
        th = AMW @ head("thigh_" + s)
        return th, (LEN["thigh_" + s] + LEN["calf_" + s] - 0.5) * ARM.matrix_world.to_scale().x
    need = 0.0
    for s in "lr":
        th, R = reach(s)
        h = (ankles[s] - th).to_2d().length
        need = max(need, (th.z - ankles[s].z) - math.sqrt(max(0.0, R * R - h * h)))
    need = min(need, MAX_LOWER)
    if need > 0.0:
        LOWERED[0] = max(LOWERED[0], need)
        rots = {n: PB[n].matrix.to_3x3() for n, _, _ in MAP}
        place_pelvis(need)
        for n, _, _ in MAP:
            if n != "pelvis": set_world_rot(n, rots[n])
    for s in "lr":
        th, R = reach(s)
        d = ankles[s] - th
        if d.length > R:
            lift = 0.0
            for _ in range(8):  # pull in along the ground, lifting a little as it comes
                h = d.to_2d().length
                v = th.z - ankles[s].z + lift
                hh = math.sqrt(max(0.0, R * R - v * v))
                pull = max(0.0, h - hh)
                lift = min(0.08, pull * 0.3)
            k2 = hh / h if h > 1e-6 else 1.0
            ankles[s] = Vector((th.x + d.x * k2, th.y + d.y * k2, ankles[s].z + lift))
            PULLED[0] = max(PULLED[0], pull)
            if pull > 0.02: LOWLOG.append("%d%s:%.0f" % (len(LOWLOG_F), s, pull * 39.37))
    for s in "lr":
        foot_rot = PB["foot_" + s].matrix.to_3x3()
        knee = Vector((PELVIS0.x + fr["knee"][s].x, PELVIS0.y + fr["knee"][s].y, PELVIS0.z + (fr["knee"][s].z - HIPS_REST_Z) * SCALE))
        a = AMI @ ankles[s]
        mid = (head("thigh_" + s) + a) / 2
        two_bone("thigh_" + s, "calf_" + s, "foot_" + s, a, ((AMI @ knee) - mid).normalized(), ("thigh", "calf"))
        set_world_rot("foot_" + s, foot_rot)


def bake(name, frames, pelvis_of):
    new_action("QB_" + name)
    SHORT["n"] = 0; LOWERED[0] = 0.0; PULLED[0] = 0.0
    LOWLOG.clear(); LOWLOG_F.clear()
    for f, fr in enumerate(frames):
        pose(fr, pelvis_of(f, fr))
        LOWLOG_F.append(f)
        key_frame(f)
    SC.render.fps, SC.render.fps_base = FPS, 1.0
    export(name, len(frames) - 1)
    SC.render.fps, SC.render.fps_base = int(SRC_FPS), 1.0
    if LOWLOG: print("QB rokoko %s feet pulled in (frame+foot:in) %s" % (name, " ".join(LOWLOG)))
    print("QB rokoko %s: %.2f s, %d unreachable feet, pelvis lowered up to %.1f in, a foot pulled up to %.1f in" % (name, (len(frames) - 1) / FPS, SHORT["n"], LOWERED[0] * 39.37, PULLED[0] * 39.37))


# 3. The drops.
SC.frame_set(DROP_A)
lt, rt = src_pos("LeftThigh"), src_pos("RightThigh")
left = lt - rt; left.z = 0; left.normalize()
facing = left.cross(Vector((0, 0, 1)))
RF_DROP = turn_to(facing)
origin = src_pos("Hips"); origin.z = 0
base_frames = sample(DROP_A, DROP_B, RF_DROP, origin)
natural = max(fr["hips"].y for fr in base_frames)  # m back (turned: back is +Y)
print("QB rokoko drop: %.2f m back at the set (%.1f yd), %.2f s" % (natural, natural * 1.0936, (DROP_B - DROP_A) / SRC_FPS))
lines = []
for name, D in GUN.items():
    k = D / natural
    frames = sample(DROP_A, DROP_B, RF_DROP, origin)
    h0, f0 = frames[0]["hips"].y, {s: frames[0]["ankle"][s].y for s in "lr"}
    for fr in frames:  # stretch the travel along the drop line (his stance as it is)
        dh = (fr["hips"].y - h0) * (k - 1.0)
        fr["hips"].y += dh
        for s in "lr":
            fr["ankle"][s].y = f0[s] + (fr["ankle"][s].y - f0[s]) * k
            fr["knee"][s].y += dh
    pin_feet(frames, name, k)
    travel = []
    for fr in frames:  # in place: the pelvis's travel (and sideways drift) off everything
        cx, cy = fr["hips"].x, fr["hips"].y
        travel.append(max(0.0, cy))
        for s in "lr":
            fr["ankle"][s].x -= cx; fr["ankle"][s].y -= cy
            fr["knee"][s].x -= cx; fr["knee"][s].y -= cy
    for i in range(1, len(travel)): travel[i] = max(travel[i], travel[i - 1])  # the table only goes back
    bake("Drop_" + name, frames, lambda f, fr: Vector((0.0, 0.0)))
    samples = [travel[min(len(travel) - 1, j * (FPS // 30))] for j in range(int((len(frames) - 1) / FPS * 30) + 1)]
    lines.append((name, (len(frames) - 1) / FPS, travel[-1], samples, k))

# 4. The throw.
best = (0, 0.0)
for f in range(50, 90):
    SC.frame_set(f - 1); a = src_pos("RightHand") - src_pos("Hips")
    SC.frame_set(f); b = src_pos("RightHand") - src_pos("Hips")
    v = (b - a).length * SRC_FPS
    if v > best[1]: best = (f, v)
REL = best[0]
SC.frame_set(REL - 3); a = src_pos("RightHand")
SC.frame_set(REL + 1); b = src_pos("RightHand")
RF_THROW = turn_to(b - a)
TA, TB = REL - 0.4 * SRC_FPS, REL + 0.4 * SRC_FPS
SC.frame_set(int(TA))
origin = src_pos("Hips"); origin.z = 0
frames = sample(TA, TB, RF_THROW, origin)
for fr in frames:  # the walk-up shortened
    fr["hips"].x *= WALK_KEEP; fr["hips"].y *= WALK_KEEP
    for s in "lr":
        for key in ("ankle", "knee"):
            fr[key][s].x *= WALK_KEEP; fr[key][s].y *= WALK_KEEP
pin_feet(frames, "throw")
walk = frames[-1]["hips"].to_2d().length
bake("ThrowRokoko", frames, lambda f, fr: fr["hips"].to_2d())
t_rel = (REL - TA) / SRC_FPS
SC.render.fps = FPS
SC.frame_set(int(round(t_rel * FPS))); upd()
hr = AMW @ head("hand_r")
print("QB rokoko throw: release at source frame %d (hand %.1f mph), %.2f s into the clip; hand at release %.1f ft up; carried %.1f ft forward" %
      (REL, best[1] * 2.237, t_rel, hr.z * 3.281, walk * 3.281))

# 5. The table.
out = ["#pragma once", "",
       "// Generated by art/qb/rokoko_qb.py: don't edit. Rob's Rokoko capture on the mannequin (Content/Animation/QB): the",
       "// shotgun 1-step drop (as QbDrops' entries: travel m back every 1/30 s) and the throw.",
       "", '#include "FootballQbClips.h"', ""]
for name, length, dist, samples, k in lines:
    out.append("inline constexpr float QbTravel_%s[] = {%s}; // the take x%.2f" % (name, ", ".join("%.3ff" % v for v in samples), k))
out.append("inline constexpr FFootballQbDrop QbRokokoDrops[] = {")
for name, length, dist, samples, k in lines:
    out.append("\t{TEXT(\"QB_Drop_%s\"), %.3ff, %.3ff, int32(sizeof(QbTravel_%s) / sizeof(float)), QbTravel_%s}," % (name, length, dist, name, name))
out.append("};")
out.append("// Their places in QbDrops: the gun's 1-step.")
out.append("inline constexpr int32 QbRokokoDropAt[] = {QbDropGun + 0};")
out.append("inline constexpr float QbRokokoThrowRelease = %.3ff; // s into QB_ThrowRokoko the ball leaves his hand" % t_rel)
out.append("inline constexpr float QbRokokoThrowLength = %.3ff;" % ((len(frames) - 1) / FPS))
out.append("")
with open(ROKOKO_HEADER, "w", newline="\n") as fh:
    fh.write("\n".join(out))
print("QB rokoko: wrote", ROKOKO_HEADER)
