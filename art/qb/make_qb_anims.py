# Keys the quarterback's clips by hand (well, by numbers) on the UE5 mannequin skeleton, for the game's QB
# (docs/handoffs/animation-review.md "QB drops and the throw").
#
#   D:\Blender-5.3.1\blender.exe -b --factory-startup -P art/qb/make_qb_anims.py -- [--preview DIR] [--only NAME]
#
# In:  art/qb/source/MM_Idle.fbx (the mannequin's idle, exported by unreal/Football/Scripts/export_mannequin.py; its
#      first frame is the base pose every clip starts from: fingers, twist bones and so on stay as the idle has them).
# Out: art/qb/fbx/QB_<name>.fbx (the drops, the throw, the set's shuffle; one clip each, 60 fps, in place: the root never moves, the sim moves the body);
#      unreal/Football/Source/Football/FootballQbClips.h (each drop's travel by clip time, so the game plays a drop by
#      how far the sim has taken the QB back and his planted feet stay planted; the throw's release time);
#      with --preview, an mp4 of each clip on a stick figure (side and top views).
#
# How a clip is built: the body is posed from a few curves per frame, not keyed bone by bone:
#   - the pelvis: where it is (depth back from the start, side to side, height), its yaw and lean;
#   - the chest's yaw and lean (spread over the five spine bones) and where the head looks (over the neck);
#   - each foot: where the ball of the foot is, its yaw and heel lift (two-bone IK for the leg, knee toward the toes);
#   - each wrist, in the chest's frame from its shoulder (two-bone IK for the arm, elbow toward a pole).
# Directions: the mannequin faces -Y (downfield in the game), +X is his left, +Z up; yaw + turns him to his left.
# A drop is laid out in the world (feet planted where they land) and then shifted by the pelvis's travel, so the clip is
# in place; the travel table lets the game undo that.
import bpy
import math
import os
import sys
from mathutils import Matrix, Vector, Quaternion

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
SRC = os.path.join(HERE, "source", "MM_Idle.fbx")
OUT = os.path.join(HERE, "fbx")
HEADER = os.path.join(REPO, "unreal", "Football", "Source", "Football", "FootballQbClips.h")
FPS = 60

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
PREVIEW = argv[argv.index("--preview") + 1] if "--preview" in argv else None
ONLY = argv[argv.index("--only") + 1] if "--only" in argv else None


# ---------------------------------------------------------------------------------------------------------------
# Small maths

def rz(deg): return Matrix.Rotation(math.radians(deg), 3, "Z")
def rx(deg): return Matrix.Rotation(math.radians(deg), 3, "X")
def ry(deg): return Matrix.Rotation(math.radians(deg), 3, "Y")
def smooth(u): u = min(1.0, max(0.0, u)); return u * u * (3 - 2 * u)
def lerp(a, b, u): return a + (b - a) * u


def track(keys, t):
    """keys: [(t, value)], value a float or a tuple; smooth (eased) between keys, held outside."""
    if t <= keys[0][0]: return keys[0][1]
    if t >= keys[-1][0]: return keys[-1][1]
    for (t0, v0), (t1, v1) in zip(keys, keys[1:]):
        if t0 <= t <= t1:
            u = smooth((t - t0) / max(1e-6, t1 - t0))
            if isinstance(v0, tuple): return tuple(lerp(a, b, u) for a, b in zip(v0, v1))
            return lerp(v0, v1, u)
    return keys[-1][1]


def frame_of(d, n):
    d = d.normalized(); n = (n - d * n.dot(d)).normalized()
    return Matrix((d, n, d.cross(n))).transposed()  # columns d, n, d x n


# ---------------------------------------------------------------------------------------------------------------
# The skeleton

bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=SRC, automatic_bone_orientation=False)
ARM = next(o for o in bpy.data.objects if o.type == "ARMATURE")
IDLE = ARM.animation_data.action
SC = bpy.context.scene
SC.frame_set(SC.frame_start)
PB = ARM.pose.bones
for pb in PB: pb.rotation_mode = "QUATERNION"
BASE_BASIS = {pb.name: pb.matrix_basis.copy() for pb in PB}
ARM.animation_data.action = None
for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
bpy.context.view_layer.update()
BASE = {pb.name: pb.matrix.copy() for pb in PB}  # armature space, cm
SC.render.fps = FPS


def upd(): bpy.context.view_layer.update()
def head(n): return PB[n].matrix.to_translation()
def brot(n): return BASE[n].to_3x3()


def set_world_rot(n, R3, at=None):
    M = PB[n].matrix
    h = M.to_translation() if at is None else at
    N = R3.to_4x4(); N.translation = h
    PB[n].matrix = N
    upd()


def turn(n, R3):
    set_world_rot(n, R3 @ PB[n].matrix.to_3x3())


def spread(bones, Q_rel):
    q = Q_rel.to_quaternion()
    part = Quaternion().slerp(q, 1.0 / len(bones)).to_matrix()
    for b in bones: turn(b, part)


LEN = {}
for side in "lr":
    LEN["thigh_" + side] = (BASE["calf_" + side].to_translation() - BASE["thigh_" + side].to_translation()).length
    LEN["calf_" + side] = (BASE["foot_" + side].to_translation() - BASE["calf_" + side].to_translation()).length
    LEN["upperarm_" + side] = (BASE["lowerarm_" + side].to_translation() - BASE["upperarm_" + side].to_translation()).length
    LEN["lowerarm_" + side] = (BASE["hand_" + side].to_translation() - BASE["lowerarm_" + side].to_translation()).length
# Hinges (base world): the knee folds back (+X with the formula below), the elbow forward (-X).
HINGE = {"thigh": Vector((1, 0, 0)), "calf": Vector((1, 0, 0)), "upperarm": Vector((-1, 0, 0)), "lowerarm": Vector((-1, 0, 0))}
# The ball of the foot from the ankle, in the base pose.
ANKLE_FROM_BALL = {s: BASE["foot_" + s].to_translation() - BASE["ball_" + s].to_translation() for s in "lr"}
FOOT_BASE_YAW = {}
for s in "lr":
    d = BASE["ball_" + s].to_translation() - BASE["foot_" + s].to_translation()
    FOOT_BASE_YAW[s] = math.degrees(math.atan2(-d.x, -d.y))  # 0 = toes straight to -Y; + toward +X (his left)
SHORT = {"n": 0}


def two_bone(upper, lower, end, target, pole, kind):
    """Aims upper and lower so the end bone's head reaches target (clamped), bending toward pole."""
    H = head(upper)
    a, b = LEN[upper], LEN[lower]
    to = target - H
    c = to.length
    if c > a + b - 0.5:
        SHORT["n"] += 1
        c = a + b - 0.5
    c = max(c, abs(a - b) + 1.0)
    u = to.normalized()
    v = pole - u * pole.dot(u)
    v = v.normalized() if v.length > 1e-4 else Vector((0, -1, 0))
    along = (a * a - b * b + c * c) / (2 * c)
    perp = math.sqrt(max(0.0, a * a - along * along))
    K = H + u * along + v * perp
    A = H + u * c
    n_des = (K - H).cross(A - K)
    hk = HINGE[kind[0]]
    # upper
    R_up = PB[upper].matrix.to_3x3() @ brot(upper).inverted()
    d_cur = head(lower) - H
    n_cur = R_up @ hk
    if n_des.length < 1e-4: n_des = n_cur
    set_world_rot(upper, frame_of(K - H, n_des) @ frame_of(d_cur, n_cur).inverted() @ PB[upper].matrix.to_3x3())
    # lower
    R_lo = PB[lower].matrix.to_3x3() @ brot(lower).inverted()
    d_cur = head(end) - head(lower)
    n_cur = R_lo @ HINGE[kind[1]]
    set_world_rot(lower, frame_of(A - K, n_des) @ frame_of(d_cur, n_cur).inverted() @ PB[lower].matrix.to_3x3())


# ---------------------------------------------------------------------------------------------------------------
# Posing one frame

class Pose:
    def __init__(self):
        self.pelvis = Vector((0, 0, 0))   # offset from the base pelvis, cm (x left, y back(+), z up)
        self.pelvis_yaw = 0.0; self.pelvis_lean = 0.0; self.pelvis_roll = 0.0
        self.chest_yaw = 0.0; self.chest_lean = 0.0; self.chest_roll = 0.0
        self.look_yaw = 0.0; self.look_pitch = 0.0
        self.feet = {}   # side -> (ball pos Vector cm, yaw deg, heel lift deg)
        self.wrists = {}  # side -> (offset from that shoulder in the chest frame (left, fwd, up) cm, elbow pole (l, f, u))
        self.shrug = {"l": 0.0, "r": 0.0}  # clavicle raise, deg


def chest_vec(Q, v):  # chest frame (left, fwd, up) -> armature
    return Q @ Vector((v[0], -v[1], v[2]))


LASTYAW = [0.0]
SWINGING = ["--"]


def leg_to(s, leg, swivel):
    """One leg's IK to its ankle, the knee turned swivel deg out of its pole round the hip-ankle line."""
    ankle, pole, Rf, _ = leg
    if swivel:
        axis = (ankle - head("thigh_" + s)).normalized()
        pole = Matrix.Rotation(math.radians(swivel), 3, axis) @ pole
    two_bone("thigh_" + s, "calf_" + s, "foot_" + s, ankle, pole, ("thigh", "calf"))
    set_world_rot("foot_" + s, Rf @ brot("foot_" + s))


# When the legs would pass through each other the knee of the foot in the air turns out round its hip-ankle line
# (a swinging leg comes round the planted one, as a body does), up to KNEE_SWING deg; only if that can't clear them
# does the planted knee give too, up to KNEE_PLANT deg. The smallest turn that clears them wins.
KNEE_SWING, KNEE_PLANT = 70.0, 25.0
KNEE_CLEAR = 1.0  # cm between the capsules


def clear_knees(legs):
    gap, _ = leg_gap()
    if gap >= KNEE_CLEAR: return
    n0 = SHORT["n"]  # (the tries don't count as unreachable targets: the swivel doesn't change the reach)
    air = [s for s in "lr" if legs[s][3]]
    order = air + [s for s in "lr" if s not in air]
    best = (gap, {})
    for s in order:
        lim = KNEE_SWING if s in air else KNEE_PLANT
        base = dict(best[1])
        tries = sorted([a for a in range(-int(lim), int(lim) + 1, 5) if a], key=abs)
        for a in tries:
            leg_to(s, legs[s], a)
            g, _ = leg_gap()
            if g > best[0] + 0.05: best = (g, dict(base, **{s: a}))
            if g >= KNEE_CLEAR: break
        leg_to(s, legs[s], best[1].get(s, 0.0))
        if best[0] >= KNEE_CLEAR: break
    SHORT["n"] = n0
    SWIVELS.append(max([abs(v) for v in best[1].values()] or [0.0]))


SWIVELS = []


def apply(p):
    LASTYAW[0] = p.pelvis_yaw
    for pb in PB: pb.matrix_basis = BASE_BASIS[pb.name]
    upd()
    Qp = rz(p.pelvis_yaw) @ rx(p.pelvis_lean) @ ry(p.pelvis_roll)
    N = (Qp @ brot("pelvis")).to_4x4()
    N.translation = BASE["pelvis"].to_translation() + p.pelvis
    PB["pelvis"].matrix = N
    upd()
    Qc = rz(p.chest_yaw) @ rx(p.chest_lean) @ ry(p.chest_roll)
    spread(["spine_01", "spine_02", "spine_03", "spine_04", "spine_05"], Qc @ Qp.inverted())
    Qh = rz(p.look_yaw) @ rx(p.look_pitch)
    spread(["neck_01", "neck_02", "head"], Qh @ Qc.inverted())
    # legs
    legs = {}
    for s, (ball, yaw, heel) in p.feet.items():
        Rf = rz(yaw - FOOT_BASE_YAW[s]) @ rx(heel)
        ankle = ball + rz(yaw - FOOT_BASE_YAW[s]) @ rx(heel) @ ANKLE_FROM_BALL[s]
        toes = rz(yaw) @ Vector((0, -1, 0))
        legs[s] = (ankle, toes + Vector((0, 0, 0.15)), Rf, ball.z > 0.5)
        leg_to(s, legs[s], 0.0)
    if len(legs) == 2: clear_knees(legs)
    # arms
    for s in "lr":
        if p.shrug[s]:
            axis = chest_vec(Qc, (0, -1 if s == "r" else 1, 0))  # +Y raises the right, -Y the left (base)
            turn("clavicle_" + s, Matrix.Rotation(math.radians(p.shrug[s]), 3, axis))
    for s, (off, pole) in p.wrists.items():
        target = head("upperarm_" + s) + chest_vec(Qc, off)
        two_bone("upperarm_" + s, "lowerarm_" + s, "hand_" + s, target, chest_vec(Qc, pole), ("upperarm", "lowerarm"))


def seg_dist(p1, q1, p2, q2):
    """The closest the segments p1-q1 and p2-q2 come (cm)."""
    d1, d2, r = q1 - p1, q2 - p2, p1 - p2
    a, e, f = d1.dot(d1), d2.dot(d2), d2.dot(r)
    c, b = d1.dot(r), d1.dot(d2)
    den = a * e - b * b
    s = min(1.0, max(0.0, (b * f - c * e) / den)) if den > 1e-9 else 0.0
    t = (b * s + f) / e
    if t < 0.0: t, s = 0.0, min(1.0, max(0.0, -c / a))
    elif t > 1.0: t, s = 1.0, min(1.0, max(0.0, (b - c) / a))
    return ((p1 + d1 * s) - (p2 + d2 * t)).length


# The legs as capsules (cm radius: the mannequin's thigh, shin, foot) for the clearance check.
LEG_PARTS = [("thigh", "calf", 8.0), ("calf", "foot", 6.0), ("foot", "ball", 5.0)]
CLEAR = {"worst": 99.0, "frames": 0, "at": None}


def leg_gap():
    """The closest the legs' capsules come (cm; below 0 they overlap) and which parts."""
    worst, pair = 99.0, None
    for a, b, ra in LEG_PARTS:
        for c, d, rb in LEG_PARTS:
            gap = seg_dist(head(a + "_l"), head(b + "_l"), head(c + "_r"), head(d + "_r")) - ra - rb
            if gap < worst: worst, pair = gap, (a, c)
    return worst, pair


def check_legs(f):
    """How far the legs' capsules are apart this frame (below 0: one leg passes through the other)."""
    worst, pair = leg_gap()
    if worst < 0.0: CLEAR["frames"] += 1; CLEAR["sum"] = CLEAR.get("sum", 0.0) - worst
    if os.environ.get("QB_LEGDBG"):
        fw = rz(LASTYAW[0]) @ Vector((0, -1, 0)); lf = rz(LASTYAW[0]) @ Vector((1, 0, 0))
        P = head("pelvis")
        def bf(n): v = head(n) - P; return "%5.0f/%5.0f/%4.0f" % (v.dot(fw), v.dot(lf), v.z)
        print("LEG %s f%3d gap %6.1f %-12s yaw %5.0f | hipL %s hipR %s | kneeL %s kneeR %s | ankL %s ankR %s" % (SWINGING[0], f, worst, pair, LASTYAW[0], bf("thigh_l"), bf("thigh_r"), bf("calf_l"), bf("calf_r"), bf("foot_l"), bf("foot_r")))
    if worst < CLEAR["worst"]: CLEAR["worst"], CLEAR["at"] = worst, (f, pair)


def key_frame(f):
    check_legs(f)
    for pb in PB:
        pb.keyframe_insert("location", frame=f)
        pb.keyframe_insert("rotation_quaternion", frame=f)


# ---------------------------------------------------------------------------------------------------------------
# Carrying the ball: both hands on it, high at the right chest (a QB's ball position on his drop).

CARRY = {"r": ((10.0, 22.0, -12.0), (-0.6, 0.0, -1.0)), "l": ((-24.0, 24.0, -10.0), (0.6, 0.0, -1.0))}


# ---------------------------------------------------------------------------------------------------------------
# Drops. Steps: a list of (foot, mid-stance time s, offset back from the pelvis at mid-stance m, side x m, yaw deg,
# stance length s). The feet start planted at the start stance. The pelvis's travel: a trapezoid of speed from t0 to t1.

class Drop:
    def __init__(self, name, D, t0, t1, end, steps, open_yaw=-90.0, set_yaw=-50.0, start=None):
        self.name, self.D, self.t0, self.t1, self.end, self.steps = name, D, t0, t1, end, steps
        self.open_yaw, self.set_yaw = (float(OPEN) if OPEN else open_yaw), set_yaw
        self.start = start or {"l": (0.15, 0.0, 0.0), "r": (-0.15, 0.0, 0.0)}  # side -> (x, back, yaw)
        ta, td = min(0.25, (t1 - t0) * 0.35), min(0.32, (t1 - t0) * 0.4)
        self.ta, self.td = ta, td
        self.vmax = D / ((t1 - t0) - 0.5 * ta - 0.5 * td)

    def travel(self, t):  # m back
        t0, t1, ta, td, v = self.t0, self.t1, self.ta, self.td, self.vmax
        if t <= t0: return 0.0
        if t >= t1: return self.D
        if t < t0 + ta: return 0.5 * v * (t - t0) ** 2 / ta
        s = 0.5 * v * ta
        if t < t1 - td: return s + v * (t - t0 - ta)
        r = t1 - t
        return self.D - 0.5 * v * r * r / td


def lay_feet(drop):
    """Each foot's stances in the world: [(t_on, t_off, x, back, yaw)]."""
    st = {s: [(-1.0, None, drop.start[s][0], drop.start[s][1], drop.start[s][2])] for s in "lr"}
    for foot, mid, off, x, yaw, length in drop.steps:
        st[foot].append((mid - length * 0.5, mid + length * 0.5, x, drop.travel(mid) + off, yaw))
    # each stance ends when that foot's next swing starts: swing time is between stances
    for s in "lr":
        seq = st[s]
        for i in range(len(seq) - 1):
            nxt_on = seq[i + 1][0]
            off = seq[i][1]
            # a foot lifts so its swing takes 0.18 - 0.3 s (shorter when the next stance comes quickly)
            swing = min(0.30, max(0.16, (nxt_on - (seq[i][0] if seq[i][0] > 0 else 0.0)) * 0.6))
            lift = nxt_on - swing if off is None else min(off, nxt_on - 0.12)
            seq[i] = (seq[i][0], lift, seq[i][2], seq[i][3], seq[i][4])
        seq[-1] = (seq[-1][0], 1e9, seq[-1][2], seq[-1][3], seq[-1][4])
    return st


def foot_at(seq, t):
    for i, (on, off, x, back, yaw) in enumerate(seq):
        if t <= off:
            if i > 0 and t < on:  # swinging in from the last stance
                p = seq[i - 1]
                u = (t - p[1]) / max(1e-3, on - p[1])
                e = smooth(u)
                pos = Vector((lerp(p[2], x, e), lerp(p[3], back, e), 0.0))
                lift = 0.11 * math.sin(math.pi * min(1.0, u))
                yawv = lerp(p[4], yaw, smooth(min(1.0, u * 1.4)))
                heel = 28.0 * (1 - u) * min(1.0, u * 4) + 0.0
                return pos, yawv, heel, lift
            return Vector((x, back, 0.0)), yaw, 0.0, 0.0
    on, off, x, back, yaw = seq[-1]
    return Vector((x, back, 0.0)), yaw, 0.0, 0.0


def swing_of(seq, t):
    """(from, to, u) while the foot swings between two stances at t, else None (m, world)."""
    for i, (on, off, x, back, yaw) in enumerate(seq):
        if t <= off:
            if i > 0 and t < on:
                p = seq[i - 1]
                return Vector((p[2], p[3], 0.0)), Vector((x, back, 0.0)), (t - p[1]) / max(1e-3, on - p[1])
            return None
    return None


# A swinging foot goes round the planted one, not through it: where its straight path passes the planted foot (side
# on to his facing), it is at least CROSS_GAP in front of it or behind it (the side it is on there; the left crosses
# in front). Legs as thick as the mannequin's need about this much between the feet for the thighs and shins to clear.
CROSS_GAP = float(os.environ.get("QB_GAP", "0.36"))
OPEN = os.environ.get("QB_OPEN")
SWIVEL = float(os.environ.get("QB_SWIVEL", "20"))  # deg of extra hip turn a metre the left foot is crossed past the right
SWIVEL_CHEST = float(os.environ.get("QB_SWIVEL_CHEST", "0.33"))  # the share of it the shoulders take (the spine twists the rest)
CROSS_X = [float(v) for v in os.environ.get("QB_CROSSX", "0.06,-0.04").split(",")]  # the right's and left's footprints, m to his left


def round_the_planted(a, b, u, planted, fw):
    """The swinging foot's spot (world m) at u of its swing from a to b, bowed round the planted foot."""
    side = Vector((-fw.y, fw.x, 0.0))
    lat = lambda q: (q - planted).dot(side)
    la, lb = lat(a), lat(b)
    if la * lb > 0.0 and min(abs(la), abs(lb)) > CROSS_GAP: return None  # never passes it
    us = min(0.95, max(0.05, la / (la - lb))) if abs(la - lb) > 1e-6 else 0.5
    at = a.lerp(b, smooth(us))
    f0 = (at - planted).dot(fw)
    sgn = 1.0 if f0 > 0.0 else -1.0
    need = sgn * CROSS_GAP - f0
    if need * sgn <= 0.0: return None  # already clear
    w = math.sin(0.5 * math.pi * u / us) ** 2 if u <= us else math.sin(0.5 * math.pi * (1.0 - u) / (1.0 - us)) ** 2
    return fw * (need * w)


def build_drop(drop):
    st = lay_feet(drop)
    n = int(round(drop.end * FPS))
    travel = []
    for f in range(n + 1):
        t = f / FPS
        tr = drop.travel(t)
        travel.append(tr)
        p = Pose()
        # pelvis: travel (in place: subtracted below), sinks into the drop, dips at each stance, sits at the set
        dip = 0.0
        for foot, mid, off, x, yaw, length in drop.steps:
            dip += 2.5 * math.exp(-((t - mid) / 0.06) ** 2)
        lx = 0.5 * (foot_at(st["l"], t)[0].x + foot_at(st["r"], t)[0].x)
        p.pelvis = Vector((lx * 100.0 * 0.6, 0.0, -track([(0, 2.0), (0.15, 7.0), (drop.t1, 8.0), (drop.end, 6.0)], t) - dip))
        first_mid = drop.steps[0][1]
        p.pelvis_yaw = track([(0.0, 0.0), (first_mid, drop.open_yaw), (drop.t1 - 0.1, drop.open_yaw), (drop.end, drop.set_yaw)], t)
        # the hips swivel into each crossover: while the left foot is crossed past the right (further back on the drop
        # line) the left hip comes round in front, so the crossed thigh passes in front of the other, not through it
        crossed = foot_at(st["l"], t)[0].y - foot_at(st["r"], t)[0].y
        swivel = SWIVEL * max(-0.4, min(1.0, crossed)) * (1.0 - smooth((t - drop.t1 + 0.1) / 0.3))
        p.pelvis_yaw -= swivel
        p.pelvis_lean = track([(0.0, 8.0), (0.2, 6.0), (drop.end, 8.0)], t)
        p.chest_yaw = track([(0.0, 0.0), (first_mid, -45.0), (drop.t1, -42.0), (drop.end, -38.0)], t) - SWIVEL_CHEST * swivel
        p.chest_lean = track([(0.0, 12.0), (0.25, 6.0), (drop.t1, 8.0), (drop.end, 5.0)], t)
        p.chest_roll = 0.0
        p.look_yaw, p.look_pitch = 0.0, -3.0
        fw = rz(p.pelvis_yaw) @ Vector((0.0, -1.0, 0.0))
        SWINGING[0] = ("L" if swing_of(st["l"], t) else "-") + ("R" if swing_of(st["r"], t) else "-")
        for s in "lr":
            pos, yaw, heel, lift = foot_at(st[s], t)
            o = "r" if s == "l" else "l"
            sw = swing_of(st[s], t)
            if sw:
                bow = round_the_planted(sw[0], sw[1], sw[2], foot_at(st[o], t)[0], fw)
                if bow: pos = pos + bow
            ball = Vector((pos.x * 100.0, (pos.y - tr) * 100.0, lift * 100.0))
            p.feet[s] = (ball, yaw, heel)
        p.wrists = dict(CARRY)
        p.shrug = {"l": 0.0, "r": 0.0}
        # the hitch settles him into the set: the throw's first frame (the feet land on its stance: uc_steps)
        w = smooth((t - drop.t1 + 0.1) / (drop.end - drop.t1 + 0.1))
        if w > 0.0: blend_into(p, SET, w)
        apply(p)
        key_frame(f)
    return travel


def blend_into(p, q, w):
    p.pelvis = p.pelvis.lerp(q.pelvis, w)
    for k in ("pelvis_yaw", "pelvis_lean", "pelvis_roll", "chest_yaw", "chest_lean", "chest_roll", "look_yaw", "look_pitch"):
        setattr(p, k, lerp(getattr(p, k), getattr(q, k), w))
    for s in "lr":
        p.shrug[s] = lerp(p.shrug[s], q.shrug[s], w)
        (a0, a1), (b0, b1) = p.wrists[s], q.wrists[s]
        p.wrists[s] = (tuple(lerp(x, y, w) for x, y in zip(a0, b0)), tuple(lerp(x, y, w) for x, y in zip(a1, b1)))


# ---------------------------------------------------------------------------------------------------------------
# The throw (from the set: sideways on to the target, the ball high; the target is straight ahead, -Y). Release at
# RELEASE s: the game plays it so the release lands on the sim's (0.25 s after the decision at 75 release speed).

RELEASE = 0.30
THROW_END = 0.95


def build_throw():
    n = int(round(THROW_END * FPS))
    for f in range(n + 1):
        apply(throw_pose(f / FPS))
        key_frame(f)


def throw_pose(t):
    """The throw at t s (0: the set)."""
    p = Pose()
    # weight back, then over the front foot through the release, the body carried a little toward the target
    fwd = track([(0.0, 4.0), (0.12, 8.0), (0.24, -6.0), (0.34, -16.0), (0.55, -24.0), (THROW_END, -20.0)], t)
    p.pelvis = Vector((track([(0, -2.0), (0.3, 2.0), (THROW_END, 0.0)], t), fwd,
                       -track([(0, 6.0), (0.12, 5.0), (0.24, 9.0), (0.4, 11.0), (THROW_END, 6.0)], t)))
    p.pelvis_yaw = track([(0.0, -55.0), (0.12, -60.0), (0.24, -10.0), (0.30, 18.0), (0.45, 35.0), (THROW_END, 25.0)], t)
    p.pelvis_lean = track([(0.0, 6.0), (0.24, 10.0), (0.40, 18.0), (THROW_END, 8.0)], t)
    p.chest_yaw = track([(0.0, -60.0), (0.14, -72.0), (0.24, -25.0), (0.30, 20.0), (0.45, 55.0), (0.6, 50.0), (THROW_END, 25.0)], t)
    p.chest_lean = track([(0.0, 4.0), (0.14, -2.0), (0.24, 2.0), (0.30, 4.0), (0.36, 14.0), (0.45, 26.0), (0.6, 24.0), (THROW_END, 8.0)], t)
    p.chest_roll = track([(0.0, 0.0), (0.14, 8.0), (0.24, 4.0), (0.32, -6.0), (THROW_END, 0.0)], t)
    p.look_yaw, p.look_pitch = 0.0, track([(0, -2.0), (0.3, 2.0), (0.5, -6.0), (THROW_END, -3.0)], t)
    # feet: back foot (right) planted, the front foot (left) strides at the target and lands at 0.14; the back
    # foot's heel comes up through the release and it swings through to square him up after it
    l_pos = track([(0.0, (8.0, -22.0, 0.0)), (0.07, (6.0, -45.0, 9.0)), (0.14, (4.0, -66.0, 0.0))], t)
    p.feet["l"] = (Vector(l_pos), track([(0.0, -35.0), (0.14, -15.0)], t), track([(0.0, 0.0), (0.04, 15.0), (0.1, 5.0), (0.14, 0.0)], t))
    if t < 0.42:
        r_pos = (-12.0, 30.0, 0.0)
        r_heel = track([(0.0, 0.0), (0.22, 0.0), (0.34, 35.0), (0.42, 45.0)], t)
    else:
        r_pos = track([(0.42, (-12.0, 30.0, 0.0)), (0.52, (-16.0, -10.0, 14.0)), (0.66, (-20.0, -40.0, 0.0))], t)
        r_heel = track([(0.42, 45.0), (0.55, 10.0), (0.66, 0.0)], t)
    p.feet["r"] = (Vector(r_pos), track([(0.0, -85.0), (0.3, -70.0), (0.66, -10.0)], t), r_heel)
    # throwing arm (wrist from the right shoulder, chest frame: left, forward, up)
    p.wrists["r"] = (track([(0.00, (8.0, 16.0, 2.0)), (0.12, (6.0, -4.0, 22.0)), (0.24, (-12.0, -24.0, 26.0)),
                            (0.30, (0.0, 20.0, 47.0)), (0.40, (24.0, 38.0, 4.0)), (0.55, (30.0, 30.0, -32.0)),
                            (THROW_END, (12.0, 14.0, -44.0))], t),
                     track([(0.00, (-0.6, -0.2, -1.0)), (0.12, (-1.0, -0.3, -0.2)), (0.24, (-1.0, 0.2, -0.3)),
                            (0.30, (-1.0, 0.0, -0.2)), (0.45, (-0.6, 0.4, -1.0)), (THROW_END, (-0.6, 0.0, -1.0))], t))
    p.shrug["r"] = track([(0.0, 0.0), (0.12, 10.0), (0.30, 18.0), (0.45, 6.0), (THROW_END, 0.0)], t)
    # glove arm: on the ball, then points at the target, then pulls in to the chest as the hips come round
    p.wrists["l"] = (track([(0.00, (-22.0, 22.0, -4.0)), (0.14, (4.0, 40.0, 8.0)), (0.30, (6.0, 14.0, -26.0)),
                            (0.55, (4.0, 10.0, -36.0)), (THROW_END, (2.0, 12.0, -44.0))], t),
                     track([(0.0, (0.6, 0.0, -1.0)), (0.14, (1.0, 0.0, -0.4)), (0.3, (1.0, -0.4, -1.0)), (THROW_END, (0.6, 0.0, -1.0))], t))
    return p


# ---------------------------------------------------------------------------------------------------------------
# The clips. Distances are the sim's (sim/src/passplay.cpp drop_depth, drop_set_time_uc): under centre the QB starts
# 1.4 yd deep and sets at 6 / 7.5 / 9.8 yd (drop_depth + drop_carry: 4.2 / 5.56 / 7.69 m back), at 0.85 / 1.30 /
# 1.70 s after the snap (he has the ball at 0.10); from the gun he catches it 5 yd deep at 0.30 s and sets at the same
# depths (0.9 / 2.26 / 4.39 m).
# Steps: (foot, mid-stance s, back of the pelvis m, side m, yaw, stance s). Right-handed: he opens to his right, the
# right foot leads, the left crosses over in front of it; the last right step plants deep and brakes, the left
# gathers under him (the hitch).

# The steps are laid out by distance, not by time (the game plays a drop by how far the sim has taken him back): the
# plants are evenly spaced from the start stance to the deep plant, at most STEP_MAX m apart, so a drop that has to go
# deep takes more, quicker steps rather than longer ones (n is the fewest; the count stays odd: the right plants deep).
STEP_MAX = float(os.environ.get("QB_STEP", "0.9"))


def time_at(D, t0, t1, back):
    """When the pelvis is back m into a drop of D m from t0 to t1 (the inverse of Drop.travel)."""
    d = Drop("_", D, t0, t1, t1, [])
    lo, hi = t0, t1
    for _ in range(40):
        mid = 0.5 * (lo + hi)
        lo, hi = (mid, hi) if d.travel(mid) < back else (lo, mid)
    return 0.5 * (lo + hi)


def uc_steps(n, t0, t1, end, D):
    out = []
    deep = D + 0.22                      # the deep plant: 0.22 m behind the pelvis as it stops
    while n > 1 and deep / n > STEP_MAX: n += 2
    first = t0 + 0.12                    # the earliest the first foot can be down again
    for k in range(n):
        foot = "r" if k % 2 == 0 else "l"
        last = k == n - 1
        off = 0.22 if last else (0.04 if foot == "r" else 0.02)
        spot = deep * (k + 1) / n        # where this foot plants, m back
        mid = max(first + 0.1 * k, time_at(D, 0.02, t1, max(0.0, spot - off)))
        if foot == "r":
            out.append(("r", mid, off, CROSS_X[0], -95.0 if not last else -85.0, 0.30 if last else 0.10))
        else:
            out.append(("l", mid, off, CROSS_X[1], -75.0, 0.10))
    # the hitch: the left foot gathers toward the line, the right settles
    # (where the throw's first frame stands: left 0.08 m left and 0.22 ahead, right 0.12 right and 0.30 back)
    out.append(("l", t1 + 0.14, -0.22, 0.08, -35.0, 0.5))
    out.append(("r", t1 + 0.26, 0.30, -0.12, -85.0, 0.5))
    return out


SET = throw_pose(0.0)  # the set: the drops end in it, the throw starts from it


# ---------------------------------------------------------------------------------------------------------------
# The shuffle: set in the pocket while the sim eases him back (past his drop, the rush pushing the pocket) or up (his
# hitch to the next read): short steps in the set stance, the ball up. One loop of two steps, SHUFFLE_D m back in
# SHUFFLE_T s, starting and ending in the set (the throw's first frame); the game plays it by how far he has moved
# (forward when he drifts back, backward when he steps up), so the planted feet stay planted.
# The left (front) foot gathers back toward the right first, then the right steps back to rebuild his base (played
# backwards, stepping up: the right gathers up, the left steps up); both feet are down most of the loop.

SHUFFLE_T = 0.60
SHUFFLE_D = 0.45
SHUFFLE_SWINGS = {"l": (0.02, 0.22), "r": (0.50, 0.70)}  # fraction of the loop each foot is in the air


def shuffle_pose(t):
    tr = SHUFFLE_D * t / SHUFFLE_T
    p = throw_pose(0.0)
    u_loop = t / SHUFFLE_T
    dip = 0.0
    for s in "lr":
        ball, yaw, heel = p.feet[s]
        a, b = SHUFFLE_SWINGS[s]
        u = min(1.0, max(0.0, (u_loop - a) / (b - a)))
        back = ball.y / 100.0 + SHUFFLE_D * smooth(u)      # the foot's spot on the ground, m back
        air = math.sin(math.pi * u) if 0.0 < u < 1.0 else 0.0
        p.feet[s] = (Vector((ball.x, (back - tr) * 100.0, 5.0 * air)), yaw, heel + 14.0 * air)
        dip += 1.2 * math.exp(-((u_loop - b) / 0.06) ** 2)  # he sinks a touch as each foot lands
    p.pelvis = p.pelvis + Vector((0.0, 0.0, -dip))
    return p


def build_shuffle():
    n = int(round(SHUFFLE_T * FPS))
    travel = []
    for f in range(n + 1):
        travel.append(SHUFFLE_D * f / n)
        apply(shuffle_pose(f / FPS))
        key_frame(f)
    return travel

CLIPS = [
    Drop("Drop_UC3", 4.2, 0.02, 0.78, 1.15, uc_steps(3, 0.02, 0.78, 1.15, 4.2)),
    Drop("Drop_UC5", 5.56, 0.02, 1.22, 1.60, uc_steps(5, 0.02, 1.22, 1.60, 5.56)),
    Drop("Drop_UC7", 7.69, 0.02, 1.62, 2.00, uc_steps(7, 0.02, 1.62, 2.00, 7.69)),
    Drop("Drop_Gun1", 0.9, 0.02, 0.38, 0.75, uc_steps(1, -0.04, 0.38, 0.75, 0.9), open_yaw=-75.0),
    Drop("Drop_Gun3", 2.26, 0.02, 0.62, 1.00, uc_steps(3, -0.06, 0.62, 1.00, 2.26)),
    Drop("Drop_Gun5", 4.39, 0.02, 0.98, 1.36, uc_steps(5, -0.08, 0.98, 1.36, 4.39)),
]


# ---------------------------------------------------------------------------------------------------------------
# Export, preview, and the C++ table

def new_action(name):
    act = bpy.data.actions.new(name)
    ARM.animation_data_create()
    ARM.animation_data.action = act
    return act


def export(name, frames):
    if os.environ.get("QB_NOEXPORT"): return
    os.makedirs(OUT, exist_ok=True)
    SC.frame_start, SC.frame_end = 0, frames
    bpy.ops.object.select_all(action="DESELECT")
    ARM.select_set(True)
    bpy.context.view_layer.objects.active = ARM
    bpy.ops.export_scene.fbx(filepath=os.path.join(OUT, "QB_" + name + ".fbx"), use_selection=True, object_types={"ARMATURE"},
                             add_leaf_bones=False, bake_anim=True, bake_anim_use_all_actions=False,
                             bake_anim_use_nla_strips=False, bake_anim_force_startend_keying=True, bake_anim_simplify_factor=0.0,
                             armature_nodetype="NULL", use_armature_deform_only=False)


STICKS = [("pelvis", "spine_03"), ("spine_03", "spine_05"), ("spine_05", "neck_01"), ("neck_01", "head"),
          ("clavicle_l", "upperarm_l"), ("upperarm_l", "lowerarm_l"), ("lowerarm_l", "hand_l"),
          ("clavicle_r", "upperarm_r"), ("upperarm_r", "lowerarm_r"), ("lowerarm_r", "hand_r"),
          ("pelvis", "thigh_l"), ("thigh_l", "calf_l"), ("calf_l", "foot_l"), ("foot_l", "ball_l"),
          ("pelvis", "thigh_r"), ("thigh_r", "calf_r"), ("calf_r", "foot_r"), ("foot_r", "ball_r")]


FRAMES = []  # (png, clip) for the preview video


def preview_scene():
    import bmesh
    scn = bpy.data.scenes.new("preview")
    scn.render.engine = "BLENDER_WORKBENCH"
    scn.render.resolution_x, scn.render.resolution_y = 960, 540
    scn.display.shading.light = "FLAT"
    scn.display.shading.color_type = "OBJECT"
    scn.world = bpy.data.worlds.new("w")
    scn.world.color = (0.93, 0.93, 0.9)
    objs = {}
    for nm, col in (("stick", (0.1, 0.15, 0.4, 1)), ("ball", (0.65, 0.25, 0.05, 1)), ("ground", (0.3, 0.55, 0.3, 1))):
        me = bpy.data.meshes.new(nm)
        ob = bpy.data.objects.new(nm, me)
        ob.color = col
        scn.collection.objects.link(ob)
        objs[nm] = me
    cu = bpy.data.curves.new("label", "FONT")
    cu.size = 0.22
    lab = bpy.data.objects.new("label", cu)
    lab.color = (0, 0, 0, 1)
    lab.location = (0, 3.3, 2.35)
    lab.rotation_euler = (math.radians(90), 0, math.radians(-90))
    scn.collection.objects.link(lab)
    cam_d = bpy.data.cameras.new("cam")
    cam_d.type = "ORTHO"
    cam_d.ortho_scale = 7.0
    cam = bpy.data.objects.new("cam", cam_d)
    scn.collection.objects.link(cam)
    scn.camera = cam
    cam.location = (-20, 0.0, 0.7)
    cam.rotation_euler = (math.radians(90), 0, math.radians(-90))  # looking at his right side; downfield is screen right
    return scn, objs, cu


def preview(name, frames, travel):
    """Each frame as a stick figure: side view above (the yard ticks move as he drops), seen from above below it."""
    import bmesh
    scn, objs, cu = PREV
    cu.body = name.replace("Drop_UC", "Under centre, ").replace("Drop_Gun", "Shotgun, ").replace("Throw", "Throw") +         (" step drop" if name.startswith("Drop") else "")
    dirn = os.path.join(PREVIEW, "_frames")
    os.makedirs(dirn, exist_ok=True)
    top = lambda v: Vector((0.0, v.y, -0.75 + v.x))
    for f in range(0, frames + 1, FPS // 30):
        SC.frame_set(f)
        upd()
        tr = travel[f] if travel else 0.0
        bm = bmesh.new()
        for a, b in STICKS:
            for view in (0, 1):
                pa, pb_ = ARM.matrix_world @ head(a), ARM.matrix_world @ head(b)
                if view: pa, pb_ = top(pa), top(pb_)
                d = pb_ - pa
                if d.length < 1e-4: continue
                r = 0.03
                m = Matrix.Translation((pa + pb_) * 0.5) @ d.to_track_quat("Z", "Y").to_matrix().to_4x4() @ Matrix.Diagonal((r, r, d.length * 0.5, 1))
                bmesh.ops.create_cube(bm, size=2.0, matrix=m)
        bm.to_mesh(objs["stick"])
        bm.free()
        h = ARM.matrix_world @ head("hand_r")
        bb = bmesh.new()
        for v in (h, top(h)):
            bmesh.ops.create_uvsphere(bb, u_segments=10, v_segments=6, radius=0.08, matrix=Matrix.Translation(v))
        bb.to_mesh(objs["ball"])
        bb.free()
        g = bmesh.new()
        bmesh.ops.create_cube(g, size=2.0, matrix=Matrix.Translation((0.5, 0, -0.03)) @ Matrix.Diagonal((0.01, 4.0, 0.02, 1)))
        for k in range(-12, 13):
            y = k * 0.9144 + (tr % 0.9144)
            bmesh.ops.create_cube(g, size=2.0, matrix=Matrix.Translation((0.5, y, -0.05)) @ Matrix.Diagonal((0.01, 0.025, 0.06, 1)))
        g.to_mesh(objs["ground"])
        g.free()
        png = os.path.join(dirn, "f_%05d.png" % len(FRAMES))
        scn.render.image_settings.file_format = "PNG"
        scn.render.filepath = png
        bpy.ops.render.render(write_still=True, scene=scn.name)
        FRAMES.append(png)


def preview_video():
    vs = bpy.data.scenes.new("video")
    vs.render.resolution_x, vs.render.resolution_y = 960, 540
    vs.render.fps = 30
    vs.render.image_settings.media_type = "VIDEO"
    vs.render.image_settings.file_format = "FFMPEG"
    vs.render.ffmpeg.format = "MPEG4"
    vs.render.ffmpeg.codec = "H264"
    vs.render.filepath = os.path.join(PREVIEW, "qb_clips.mp4")
    ed = vs.sequence_editor_create()
    coll = ed.strips if hasattr(ed, "strips") else ed.sequences
    st = coll.new_image("frames", FRAMES[0], 1, 1)
    for f in FRAMES[1:]:
        st.elements.append(os.path.basename(f))
    vs.frame_start, vs.frame_end = 1, len(FRAMES)
    bpy.ops.render.render(animation=True, scene=vs.name)


def legs_line():
    f, pair = CLEAR["at"]
    return "legs: %d frames overlap (%.0f cm-frames), closest %.1f cm (frame %d, %s / %s)" % (CLEAR["frames"], CLEAR.get("sum", 0.0), CLEAR["worst"], f, pair[0] + " l", pair[1] + " r")


PREV = preview_scene() if PREVIEW else None
TRAVEL = {}
summary = []
for drop in CLIPS:
    if ONLY and drop.name != ONLY: continue
    SHORT["n"] = 0; CLEAR.update(worst=99.0, frames=0, at=None, sum=0.0)
    new_action("QB_" + drop.name)
    frames = int(round(drop.end * FPS))
    TRAVEL[drop.name] = build_drop(drop)
    summary.append("%s: %.2f s, %.1f m back, top speed %.1f m/s, %d unreachable targets; %s" % (drop.name, drop.end, drop.D, drop.vmax, SHORT["n"], legs_line()))
    export(drop.name, frames)
    if PREVIEW: preview(drop.name, frames, TRAVEL[drop.name])
if not ONLY or ONLY == "Throw":
    SHORT["n"] = 0; CLEAR.update(worst=99.0, frames=0, at=None, sum=0.0)
    new_action("QB_Throw")
    build_throw()
    frames = int(round(THROW_END * FPS))
    summary.append("Throw: %.2f s, release at %.2f s, %d unreachable targets; %s" % (THROW_END, RELEASE, SHORT["n"], legs_line()))
    SC.frame_set(int(RELEASE * FPS)); upd()
    hr = ARM.matrix_world @ head("hand_r")
    summary.append("  hand at release: %.2f m up, %.2f m ahead, %.2f m right" % (hr.z, -hr.y, -hr.x))
    export("Throw", frames)
    if PREVIEW:
        preview("Throw", frames, None)
if not ONLY or ONLY == "Shuffle":
    SHORT["n"] = 0; CLEAR.update(worst=99.0, frames=0, at=None, sum=0.0)
    new_action("QB_Shuffle")
    tr = build_shuffle()
    frames = int(round(SHUFFLE_T * FPS))
    summary.append("Shuffle: %.2f s, %.2f m a loop, %d unreachable targets; %s" % (SHUFFLE_T, SHUFFLE_D, SHORT["n"], legs_line()))
    export("Shuffle", frames)
    if PREVIEW: preview("Shuffle", frames, tr)
if PREVIEW: preview_video()

if not ONLY and not os.environ.get("QB_NOEXPORT"):
    lines = ["#pragma once",
             "",
             "// Generated by art/qb/make_qb_anims.py: don't edit. The QB clips it keys (Content/Animation/QB), each in place:",
             "// a drop's travel (m back) every 1/30 s of the clip, so the game plays it by how far the sim has taken him back.",
             "",
             "struct FFootballQbDrop",
             "{",
             "\tconst TCHAR* Name;",
             "\tfloat Length;   // s",
             "\tfloat Distance; // m back at the set",
             "\tint32 NumTravel;",
             "\tconst float* Travel; // m back at clip time k / 30 s",
             "};",
             ""]
    for drop in CLIPS:
        tr = TRAVEL[drop.name]
        samples = [tr[min(len(tr) - 1, k * (FPS // 30))] for k in range(int(drop.end * 30) + 1)]
        lines.append("inline constexpr float QbTravel_%s[] = {%s};" % (drop.name, ", ".join("%.3ff" % v for v in samples)))
    lines.append("")
    lines.append("inline constexpr FFootballQbDrop QbDrops[] = {")
    for drop in CLIPS:
        lines.append("\t{TEXT(\"QB_%s\"), %.3ff, %.3ff, int32(sizeof(QbTravel_%s) / sizeof(float)), QbTravel_%s}," % (drop.name, drop.end, drop.D, drop.name, drop.name))
    lines.append("};")
    lines.append("// The order of QbDrops: under centre 3 / 5 / 7 steps, then the gun's 1 / 3 / 5 (fsim::Drop Quick, Rhythm, Deep).")
    lines.append("inline constexpr int32 QbDropUc = 0, QbDropGun = 3;")
    lines.append("inline constexpr float QbThrowRelease = %.3ff; // s into QB_Throw the ball leaves his hand" % RELEASE)
    lines.append("inline constexpr float QbThrowLength = %.3ff;" % THROW_END)
    lines.append("// QB_Shuffle: set, stepping back (or, played backwards, up) Distance m a loop of Length s, from the set to the set.")
    lines.append("inline constexpr float QbShuffleLength = %.3ff, QbShuffleDistance = %.3ff;" % (SHUFFLE_T, SHUFFLE_D))
    lines.append("// Where in the loop (0-1) each foot is in the air: left from, to, right from, to.")
    lines.append("inline constexpr float QbShuffleSwing[4] = {%.3ff, %.3ff, %.3ff, %.3ff};" % (SHUFFLE_SWINGS["l"] + SHUFFLE_SWINGS["r"]))
    lines.append("")
    with open(HEADER, "w", newline="\r\n") as fh:
        fh.write("\n".join(lines))

for s in summary: print("QB:", s)
