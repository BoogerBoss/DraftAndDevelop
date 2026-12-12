# Makes variants of the four paired tackle clips (the Game Animation Sample's: the tackler's half _A and the tackled
# man's half _V, recorded together in one space), for more variety in the game's tackles (Rob 2026-11-30).
#
#   D:\Blender-5.3.1\blender.exe -b --factory-startup -P art/tackle/make_tackle_variants.py -- [--preview DIR] [--only F] [--noexport]
#
# In:  art/tackle/source/M_relaxed_ragdoll_tackle_run_<D>_Lfoot_<A|V>.fbx (unreal/Football/Scripts/export_tackles.py),
#      D = F (head on), B (from behind), L, R (from his left, right).
# Out: art/tackle/fbx/M_tackle_<D>_<Variant>_<A|V>.fbx, 60 fps, the root's motion kept (the game reads it for the push);
#      art/tackle/variants.json: each pair's direction, contact time and end (for the contact table);
#      with --preview, DIR/tackle_variants.gif: each tackle's variants side by side, as stick figures.
#
# Variants (each applied to both halves at once, so they stay in step and in contact):
#   Mirror    left for right (a tackle from his left becomes one from his right, a head-on one comes off the other
#             shoulder): every bone from its mirror bone, reflected across the line of the run.
#   BigHit    past the hit the clip runs 1.3x faster, the man hit is driven 1.35x as far and his upper body snaps
#             back with it (up to 14 degrees, over 0.45 s).
#   DragDown  past the hit 0.8x speed, both men travel 0.55x as far, and the man hit folds forward over the tackle
#             (up to 10 degrees): a wrap and pull down rather than a blow.
#   MirrorBigHit, MirrorDragDown: both.
import bpy
import json
import math
import os
import sys
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "source")
OUT = os.path.join(HERE, "fbx")
FPS = 60
SRC_FPS = 30
# The hit in each source pair (s; DT_ContactPairs, measured from the clips: the first frame the victim's root is pushed).
CONTACT = {"F": 0.95, "B": 0.95, "L": 0.95, "R": 1.05}
END_AFTER = 0.55  # the table's end: this long past the hit (at the source's pace)
MIRROR_DIR = {"F": "F", "B": "B", "L": "R", "R": "L"}
DIR_NAME = {"F": "Front", "B": "Back", "L": "Left", "R": "Right"}

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
PREVIEW = argv[argv.index("--preview") + 1] if "--preview" in argv else None
ONLY = argv[argv.index("--only") + 1] if "--only" in argv else None
NOEXPORT = "--noexport" in argv


class Variant:
    def __init__(self, name, mirror=False, pace=1.0, push_v=1.0, push_a=1.0, lean=0.0, lean_peak=0.15, lean_out=0.45):
        self.name, self.mirror, self.pace = name, mirror, pace
        self.push_v, self.push_a = push_v, push_a
        self.lean, self.lean_peak, self.lean_out = lean, lean_peak, lean_out


BIG = dict(pace=1.3, push_v=1.35, push_a=1.0, lean=14.0)
DRAG = dict(pace=0.8, push_v=0.55, push_a=0.55, lean=-10.0, lean_peak=0.3, lean_out=0.8)
VARIANTS = [Variant("Original"), Variant("Mirror", mirror=True), Variant("BigHit", **BIG), Variant("DragDown", **DRAG),
            Variant("MirrorBigHit", mirror=True, **BIG), Variant("MirrorDragDown", mirror=True, **DRAG)]

S = Matrix.Diagonal((-1.0, 1.0, 1.0, 1.0))  # the reflection (world X: across the run's line, the source's Y)


def mirror_name(n):
    if n.endswith("_l"): return n[:-2] + "_r"
    if n.endswith("_r"): return n[:-2] + "_l"
    return n


def upd(): bpy.context.view_layer.update()


# ---------------------------------------------------------------------------------------------------------------
# Loading a pair and sampling it

SOURCE = {}
MODES = {}  # each half's rotation modes as imported (use_source)


def use_source(arms):
    """Back to the source clip, with the rotation modes it was imported with (write_action switches the rig and its
    bones to quaternions; left so, the source's Euler keys would be ignored and every later variant lose the rig's
    turn - the man hit facing the tackler's way), and every bone back at rest first: the source doesn't key the added
    "root" bone, so the last variant's root pose would stay on it and be counted twice (each later variant's body left
    at the clip's start, the two men never meeting)."""
    for h, a in arms.items():
        for pb in a.pose.bones:
            pb.location, pb.rotation_quaternion, pb.scale = (0.0, 0.0, 0.0), (1.0, 0.0, 0.0, 0.0), (1.0, 1.0, 1.0)
            pb.rotation_euler = (0.0, 0.0, 0.0)
        a.animation_data.action = SOURCE[h]
        a.rotation_mode = MODES[h][0]
        for pb in a.pose.bones: pb.rotation_mode = MODES[h][1].get(pb.name, pb.rotation_mode)


def add_root_bone(arm):
    """Blender's importer makes the clip's root bone the rig object itself (its motion on the object); Unreal wants it
    as the bone "root" (the game reads the root's travel for the push and the line-up). A root bone at the rig's
    origin (rest: the rig's own axes), parent of the bones that had none; the motion goes on it (write_action)."""
    bpy.context.view_layer.objects.active = arm
    bpy.ops.object.mode_set(mode="EDIT")
    eb = arm.data.edit_bones
    tops = [b for b in eb if b.parent is None]
    root = eb.new("root")
    root.head, root.tail, root.roll = (0.0, 0.0, 0.0), (0.0, 30.0, 0.0), 0.0
    for b in tops: b.parent = root
    bpy.ops.object.mode_set(mode="OBJECT")


def load_pair(d):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    arms = {}
    for half in "AV":
        before = set(bpy.data.objects)
        bpy.ops.import_scene.fbx(filepath=os.path.join(SRC, "M_relaxed_ragdoll_tackle_run_%s_Lfoot_%s.fbx" % (d, half)),
                                 automatic_bone_orientation=False)
        arm = next(o for o in bpy.data.objects if o not in before and o.type == "ARMATURE")
        arm.name = half
        arms[half] = arm
        SOURCE[half] = arm.animation_data.action  # every variant samples this, not what the last one wrote
        add_root_bone(arm)
        MODES[half] = (arm.rotation_mode, {pb.name: pb.rotation_mode for pb in arm.pose.bones})
    sc = bpy.context.scene
    sc.render.fps = FPS
    return arms


def sample(arms, t):
    """The pair at source time t (s): each half's root (object) world matrix and every bone's armature-space matrix."""
    f = 1.0 + t * SRC_FPS
    bpy.context.scene.frame_set(int(math.floor(f)), subframe=f - math.floor(f))
    out = {}
    for h, a in arms.items():
        out[h] = (a.matrix_world.copy(), {pb.name: pb.matrix.copy() for pb in a.pose.bones})
    return out


def clip_length(arms):
    act = SOURCE["A"]
    return (act.frame_range[1] - 1.0) / SRC_FPS


# ---------------------------------------------------------------------------------------------------------------
# A variant, frame by frame

def descendants(arm, root):
    out = []
    def walk(b):
        out.append(b.name)
        for c in b.children: walk(c)
    walk(arm.data.bones[root])
    return out


def smooth(u): u = min(1.0, max(0.0, u)); return u * u * (3 - 2 * u)


def bump(x, peak, out):
    """0 before 0, up to 1 at peak, back to 0 by out (eased)."""
    if x <= 0 or x >= out: return 0.0
    return smooth(x / peak) if x < peak else 1.0 - smooth((x - peak) / (out - peak))


def build(arms, d, v):
    """The variant's frames: [(t_out, {half: (O, {bone: A})})] and its contact and end times."""
    use_source(arms)
    c = CONTACT[d]
    L = clip_length(arms)
    t_end = c + (L - c) / v.pace
    n = int(round(t_end * FPS))
    ref = sample(arms, c)
    root_c = {h: ref[h][0].to_translation() for h in "AV"}
    end = sample(arms, L)
    push = end["V"][0].to_translation() - root_c["V"]
    push.z = 0.0
    push_dir = push.normalized() if push.length > 1e-3 else Vector((0, -1, 0))
    upper = set(descendants(arms["V"], "spine_01"))
    frames = []
    for i in range(n + 1):
        t = i / FPS
        ts = t if t <= c else min(L, c + (t - c) * v.pace)
        s = sample(arms, ts)
        out = {}
        for h in "AV":
            O, A = s[h]
            k = v.push_v if h == "V" else v.push_a
            if ts > c and k != 1.0:
                dlt = O.to_translation() - root_c[h]
                dlt.z = 0.0
                O = Matrix.Translation(dlt * (k - 1.0)) @ O
            A = dict(A)
            if h == "V" and v.lean and ts > c:
                ang = math.radians(v.lean) * bump(ts - c, v.lean_peak, v.lean_out)
                if ang:
                    axis_w = Vector((0, 0, 1)).cross(push_dir)  # + leans his top the way he's driven
                    Rw = Matrix.Rotation(ang, 4, axis_w)
                    Oi = O.inverted()
                    piv = A["spine_01"].to_translation()
                    # In armature space: the world rotation conjugated by the root's.
                    R3 = (Oi.to_3x3().normalized() @ Rw.to_3x3() @ O.to_3x3().normalized()).to_4x4()
                    M = Matrix.Translation(piv) @ R3 @ Matrix.Translation(-piv)
                    for b in upper: A[b] = M @ A[b]
            out[h] = (O, A)
        if v.mirror:
            for h in "AV":
                O, A = out[h]
                out[h] = (S @ O @ S, {b: S @ A[mirror_name(b)] @ S @ CORR[h][b] for b in A})
        frames.append((t, out))
    return frames, c, c + END_AFTER / v.pace


# ---------------------------------------------------------------------------------------------------------------
# Writing the frames as each half's new action, and exporting

def write_action(arm, frames, h, name):
    act = bpy.data.actions.new(name)
    arm.animation_data_create()
    arm.animation_data.action = act
    for pb in arm.pose.bones: pb.rotation_mode = "QUATERNION"
    arm.rotation_mode = "QUATERNION"
    bones = [b for b in arm.data.bones]
    # Parents first.
    order = []
    def walk(b):
        order.append(b)
        for c in b.children: walk(c)
    for b in bones:
        if b.parent is None: walk(b)
    # The rig stays put (its import scale only); the root bone carries the motion: everything in the rig's space is
    # the moving root's times what it was.
    STILL = Matrix.Diagonal((0.01, 0.01, 0.01, 1.0))
    for i, (t, out) in enumerate(frames):
        O, A0 = out[h]
        Root = STILL.inverted() @ O
        A = {n: Root @ m for n, m in A0.items()}
        A["root"] = Root
        arm.location, arm.rotation_quaternion, arm.scale = (0, 0, 0), (1, 0, 0, 0), (0.01, 0.01, 0.01)
        for path in ("location", "rotation_quaternion", "scale"): arm.keyframe_insert(path, frame=i)
        for b in order:
            pb = arm.pose.bones[b.name]
            R = b.matrix_local
            if b.parent is None:
                basis = R.inverted() @ A[b.name]
            else:
                Rp = b.parent.matrix_local
                basis = (Rp.inverted() @ R).inverted() @ A[b.parent.name].inverted() @ A[b.name]
            l, q, s = basis.decompose()
            pb.location, pb.rotation_quaternion, pb.scale = l, q, s
            for path in ("location", "rotation_quaternion", "scale"): pb.keyframe_insert(path, frame=i)
    return act


def export(arm, path, nframes):
    sc = bpy.context.scene
    sc.frame_start, sc.frame_end = 0, nframes
    # Named "Armature", the rig's own node is dropped by Unreal's importer (the bone "root" is the skeleton's root).
    keep = arm.name
    for o in bpy.data.objects:
        if o is not arm and o.name == "Armature": o.name = "Armature_other"
    arm.name = "Armature"
    bpy.ops.object.select_all(action="DESELECT")
    arm.select_set(True)
    bpy.context.view_layer.objects.active = arm
    bpy.ops.export_scene.fbx(filepath=path, use_selection=True, object_types={"ARMATURE"}, add_leaf_bones=False,
                             bake_anim=True, bake_anim_use_all_actions=False, bake_anim_use_nla_strips=False,
                             bake_anim_force_startend_keying=True, bake_anim_simplify_factor=0.0,
                             armature_nodetype="NULL", use_armature_deform_only=False)
    arm.name = keep


# ---------------------------------------------------------------------------------------------------------------
# Stick-figure previews

STICKS = [("pelvis", "spine_03"), ("spine_03", "spine_05"), ("spine_05", "neck_01"), ("neck_01", "head"),
          ("clavicle_l", "upperarm_l"), ("upperarm_l", "lowerarm_l"), ("lowerarm_l", "hand_l"),
          ("clavicle_r", "upperarm_r"), ("upperarm_r", "lowerarm_r"), ("lowerarm_r", "hand_r"),
          ("spine_05", "clavicle_l"), ("spine_05", "clavicle_r"),
          ("pelvis", "thigh_l"), ("thigh_l", "calf_l"), ("calf_l", "foot_l"), ("foot_l", "ball_l"),
          ("pelvis", "thigh_r"), ("thigh_r", "calf_r"), ("calf_r", "foot_r"), ("foot_r", "ball_r")]


def render_frames(frames, d, vname, look, centre, dirn):
    """PNGs of every 4th frame (15 a second): the tackler red, the man tackled blue, seen side on to the run."""
    import bmesh
    scn = bpy.data.scenes.new("prev_%s_%s" % (d, vname))
    scn.render.engine = "BLENDER_WORKBENCH"
    scn.render.resolution_x, scn.render.resolution_y = 480, 300
    scn.display.shading.light = "FLAT"
    scn.display.shading.color_type = "OBJECT"
    scn.world = bpy.data.worlds.new("w")
    scn.world.color = (0.93, 0.93, 0.9)
    meshes = {}
    for nm, col in (("A", (0.75, 0.15, 0.1, 1)), ("V", (0.1, 0.25, 0.75, 1)), ("ground", (0.35, 0.6, 0.35, 1)), ("lines", (0.97, 0.97, 0.97, 1))):
        me = bpy.data.meshes.new(nm)
        ob = bpy.data.objects.new(nm + "_ob", me)
        ob.color = col
        scn.collection.objects.link(ob)
        meshes[nm] = me
    cu = bpy.data.curves.new("label", "FONT")
    cu.size = 0.11
    cu.body = "%s, %s" % (DIR_NAME[d], vname)
    lab = bpy.data.objects.new("label", cu)
    lab.color = (0, 0, 0, 1)
    scn.collection.objects.link(lab)
    cam_d = bpy.data.cameras.new("cam")
    cam_d.lens = 50.0
    cam = bpy.data.objects.new("cam", cam_d)
    scn.collection.objects.link(cam)
    scn.camera = cam
    # Side on to the run (look: the run's direction, flat): the camera on its right, looking across it.
    # Raised three-quarter view: from the run's right, 35 degrees back toward the tackler's start, 20 up (a mirror
    # then shows as the other shoulder, not a picture identical side on).
    side = Vector((look.y, -look.x, 0.0))
    a, e, dist = math.radians(35.0), math.radians(20.0), 11.0
    flat = (side * math.cos(a) - look * math.sin(a)).normalized()
    target = centre + Vector((0, 0, 0.8))
    cam.location = target + flat * dist * math.cos(e) + Vector((0, 0, dist * math.sin(e)))
    cam.rotation_euler = (target - cam.location).to_track_quat("-Z", "Y").to_euler()
    lab.parent = cam
    lab.location = (-1.7, 0.92, -5.0)  # top left of the picture
    g = bmesh.new()
    bmesh.ops.create_cube(g, size=2.0, matrix=Matrix.Translation(centre + Vector((0, 0, -0.03))) @ Matrix.Diagonal((8, 8, 0.02, 1)))
    g.to_mesh(meshes["ground"])
    g.free()
    ln = bmesh.new()
    for k in range(-8, 9):  # yard lines across the run, to read the travel
        p = centre + look * (k * 0.9144)
        bmesh.ops.create_cube(ln, size=2.0, matrix=Matrix.Translation(p) @ look.to_track_quat("Y", "Z").to_matrix().to_4x4() @ Matrix.Diagonal((8, 0.025, 0.012, 1)))
    ln.to_mesh(meshes["lines"])
    ln.free()
    pngs = []
    for i in range(0, len(frames), 4):
        _, out = frames[i]
        for h in "AV":
            O, A = out[h]
            bm = bmesh.new()
            for a, b in STICKS:
                pa, pb_ = O @ A[a].to_translation(), O @ A[b].to_translation()
                dd = pb_ - pa
                if dd.length < 1e-4: continue
                r = 0.035
                m = Matrix.Translation((pa + pb_) * 0.5) @ dd.to_track_quat("Z", "Y").to_matrix().to_4x4() @ Matrix.Diagonal((r, r, dd.length * 0.5, 1))
                bmesh.ops.create_cube(bm, size=2.0, matrix=m)
            hd = O @ A["head"].to_translation()
            bmesh.ops.create_uvsphere(bm, u_segments=10, v_segments=6, radius=0.11, matrix=Matrix.Translation(hd + Vector((0, 0, 0.08))))
            bm.to_mesh(meshes[h])
            bm.free()
        png = os.path.join(dirn, "%s_%s_%04d.png" % (d, vname, i // 4))
        scn.render.image_settings.file_format = "PNG"
        scn.render.filepath = png
        bpy.ops.render.render(write_still=True, scene=scn.name)
        pngs.append(png)
    return pngs


# ---------------------------------------------------------------------------------------------------------------

table = []
previews = {}
for d in "FBLR":
    if ONLY and d not in ONLY: continue
    arms = load_pair(d)
    # The mirror's per-bone fix (bone-local): each bone's rest from its mirror bone's reflected rest.
    CORR = {}
    for h, a in arms.items():
        R = {b.name: b.matrix_local for b in a.data.bones}
        CORR[h] = {n: (S @ R[mirror_name(n)] @ S).inverted() @ R[n] for n in R}
    # The run's direction (the tackler's, from his start to the hit) and the middle of the action, for the camera.
    s0, sc_ = sample(arms, 0.0), sample(arms, CONTACT[d])
    run = sc_["A"][0] @ sc_["A"][1]["pelvis"].to_translation() - s0["A"][0] @ s0["A"][1]["pelvis"].to_translation()
    run.z = 0.0
    look = run.normalized() if run.length > 0.1 else Vector((0, -1, 0))
    centre = sc_["V"][0] @ sc_["V"][1]["pelvis"].to_translation()
    centre.z = 0.0
    for v in VARIANTS:
        frames, c, e = build(arms, d, v)
        dd = MIRROR_DIR[d] if v.mirror else d
        nm = "M_tackle_%s_%s" % (d, v.name)
        if v.name != "Original":
            table.append({"Name": "Tackle_%s_%s" % (DIR_NAME[d], v.name), "Attacker": nm + "_A", "Victim": nm + "_V",
                          "Direction": DIR_NAME[dd], "ContactTime": round(c, 3), "EndTime": round(e, 3),
                          "Length": round(frames[-1][0], 3)})
            if not NOEXPORT:
                os.makedirs(OUT, exist_ok=True)
                for h in "AV":
                    write_action(arms[h], frames, h, nm + "_" + h)
                    export(arms[h], os.path.join(OUT, nm + "_" + h + ".fbx"), len(frames) - 1)
        if PREVIEW:
            dirn = os.path.join(PREVIEW, "_frames")
            os.makedirs(dirn, exist_ok=True)
            previews[(d, v.name)] = render_frames(frames, d, v.name, look, centre, dirn)  # one camera for all six
        print("TACKLE %s %s: %.2f s, hit at %.2f" % (d, v.name, frames[-1][0], c))

if not ONLY:
    with open(os.path.join(HERE, "variants.json"), "w") as f:
        json.dump(table, f, indent=1)

if PREVIEW:
    # The frames of each tackle's variants, in order (art/tackle/preview_gif.py lays them out side by side as a GIF).
    with open(os.path.join(PREVIEW, "manifest.json"), "w") as f:
        json.dump([{"tackle": DIR_NAME[d], "variants": [previews[(d, v.name)] for v in VARIANTS]}
                   for d in "FBLR" if not ONLY or d in ONLY], f)
    print("TACKLE preview frames in %s" % PREVIEW)
