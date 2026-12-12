"""The crowd's fans (stadium plan step 4): low-poly people and their clips, baked into vertex animation textures (VAT).

  "D:/Blender-5.3.1/blender.exe" -b --factory-startup -P art/stadium/crowd/make_fans.py

Writes art/stadium/crowd/out/:
  SM_Fan_A.fbx, SM_Fan_B.fbx, SM_Fan_C.fbx   three near fans (A slim, B heavy, C slim in a cap), about 300-400 vertices each
  SM_Fan_Far.fbx                             the far fan (boxes, about 120 vertices) for the upper deck
  T_FanVAT_Pos.exr, T_FanVAT_Nrm.exr         the bake: one column per vertex of all four meshes side by side, one row per
                                             frame (7 clips x 30 frames); Pos = the offset from the rest pose (cm, Unreal's
                                             axes), Nrm = the normal (Unreal's axes)
  fans_preview.png                           every clip at a quarter of its loop, the near fans side by side
  fans_bake.json                             the layout (columns per mesh, clips, frames, loop seconds) for the material

Why not Unreal's AnimToTexture: it bakes a skeletal mesh's animation sequences inside the editor; there is no fan skeletal
mesh or crowd clip in the project, so the fans are made here, rigid parts on a hand-written skeleton (no Blender armature:
the pose maths below is the whole rig), and baked the same way (per-vertex offsets and normals per frame).

Each mesh's vertices carry:
  UV1.x   its column in the bake ((index + 0.5) / width), so the material finds its row whatever Unreal does to the mesh
  colour  masks: R shirt (and sleeves), G skin, B cap; none of them = trousers and shoes
The rest pose (what the mesh is, and what a fan shows where the animation is switched off) is the first frame of SIT_IDLE.
Model space: metres, X forward (the way the fan faces), Y left, Z up, the origin on the floor under the hips. Unreal gets
X forward, Y right (the FBX exporter mirrors Y), so the bake writes (x, -y, z) x 100.
"""
import json
import math
import os
import sys

import bmesh
import bpy
import numpy as np
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "out")
FRAMES = 30
CLIPS = ["SIT_IDLE", "SIT_CLAP", "STAND_IDLE", "STAND_CLAP", "CHEER", "ARMS_UP", "GROAN"]
LOOP = {"SIT_IDLE": 4.0, "SIT_CLAP": 1.0, "STAND_IDLE": 3.0, "STAND_CLAP": 1.0, "CHEER": 1.2, "ARMS_UP": 0.9, "GROAN": 3.0}

SHIRT, SKIN, CAP, PANTS = (1, 0, 0), (0, 1, 0), (0, 0, 1), (0, 0, 0)


# ---------------------------------------------------------------------------------------------------------------------
# The skeleton: bone -> (parent, offset in the parent's frame). Limbs hang along their own -Z; spine and head go up +Z.
BONES = {
    "pelvis": (None, (0, 0, 0)),
    "spine": ("pelvis", (0, 0, 0.08)),
    "head": ("spine", (0, 0, 0.50)),
    "upperarm_l": ("spine", (0, 0.19, 0.44)),
    "upperarm_r": ("spine", (0, -0.19, 0.44)),
    "forearm_l": ("upperarm_l", (0, 0, -0.30)),
    "forearm_r": ("upperarm_r", (0, 0, -0.30)),
    "thigh_l": ("pelvis", (0, 0.10, 0)),
    "thigh_r": ("pelvis", (0, -0.10, 0)),
    "shin_l": ("thigh_l", (0, 0, -0.45)),
    "shin_r": ("thigh_r", (0, 0, -0.45)),
}
ORDER = list(BONES)


def rot(pitch=0.0, roll=0.0, yaw=0.0):
    """Degrees, applied roll, then pitch, then yaw (each about the parent's axes). Roll about X (positive swings a hanging
    left limb out to the left), pitch about Y (negative swings a hanging limb forward and up; positive leans the spine
    forward), yaw about Z (positive turns a forward-pointing limb to the left)."""
    return (Matrix.Rotation(math.radians(yaw), 4, "Z") @ Matrix.Rotation(math.radians(pitch), 4, "Y")
            @ Matrix.Rotation(math.radians(roll), 4, "X"))


def pose_matrices(pose):
    """pose: {"root": (x, y, z), bone: (pitch, roll, yaw)} -> {bone: world matrix}."""
    out = {}
    for b in ORDER:
        parent, off = BONES[b]
        r = rot(*pose.get(b, (0, 0, 0)))
        if parent is None:
            m = Matrix.Translation(Vector(pose["root"])) @ r
        else:
            m = out[parent] @ Matrix.Translation(Vector(off)) @ r
        out[b] = m
    return out


# ---------------------------------------------------------------------------------------------------------------------
# The clips: each a function of t in [0, 1) (one loop) -> a pose. Mirror helpers keep left and right in step.
def S(t, k=1.0, ph=0.0):
    return math.sin(2 * math.pi * (k * t + ph))


def seated(p, lean=8.0):
    p["root"] = (0.0, 0.0, 0.47)
    p["spine"] = (lean, 0, 0)
    for s in ("l", "r"):
        p["thigh_" + s] = (-90.0, 4.0 if s == "l" else -4.0, 0)
        p["shin_" + s] = (90.0, 0, 0)
    return p


def standing(p, bob=0.0, knees=0.0):
    p["root"] = (0.0, 0.0, 0.92 + bob - 0.45 * (1 - math.cos(math.radians(knees))) * 2)
    p["spine"] = (3.0, 0, 0)
    for s in ("l", "r"):
        p["thigh_" + s] = (-knees, 3.0 if s == "l" else -3.0, 0)
        p["shin_" + s] = (2 * knees, 0, 0)
    return p


def arms(p, shoulder_pitch, shoulder_roll, elbow, inward=0.0):
    """Both arms alike, mirrored; inward: degrees each forward-pointing arm turns toward the middle (a clap)."""
    p["upperarm_l"] = (shoulder_pitch, shoulder_roll, -inward)
    p["upperarm_r"] = (shoulder_pitch, -shoulder_roll, inward)
    p["forearm_l"] = (elbow, 0, 0)
    p["forearm_r"] = (elbow, 0, 0)
    return p


def clip_pose(name, t):
    p = {}
    if name == "SIT_IDLE":
        seated(p, 8.0 + 1.5 * S(t))
        arms(p, -25.0, 6.0, -65.0 + 2 * S(t, 1, 0.2))
        p["head"] = (-4.0, 0, 6 * S(t, 1, 0.1))
    elif name == "SIT_CLAP":
        seated(p, 10.0)
        c = 0.5 + 0.5 * S(t, 2)                        # two claps a loop: 1 = apart, 0 = hands together
        arms(p, -62.0, 0.0, -45.0, inward=4.0 + 24.0 * (1 - c))
    elif name == "STAND_IDLE":
        standing(p)
        p["spine"] = (3.0, 2.0 * S(t), 0)
        arms(p, -6.0, 8.0, -12.0)
        p["head"] = (0, 0, 8 * S(t, 1, 0.3))
    elif name == "STAND_CLAP":
        standing(p, bob=0.01 * S(t, 2))
        c = 0.5 + 0.5 * S(t, 2)
        arms(p, -68.0, 0.0, -45.0, inward=4.0 + 24.0 * (1 - c))
    elif name == "CHEER":
        standing(p, bob=0.025 * (0.5 + 0.5 * S(t, 2)))
        w = 22.0 * S(t)                                 # both arms up, waving side to side together
        p["upperarm_l"] = (-160.0, 18.0 + w, 0)
        p["upperarm_r"] = (-160.0, -18.0 + w, 0)
        p["forearm_l"] = (-15.0, 0, 0)
        p["forearm_r"] = (-15.0, 0, 0)
        p["head"] = (-12.0, 0, 0)
    elif name == "ARMS_UP":
        j = max(0.0, S(t))                              # a jump each loop, crouch between
        standing(p, bob=0.14 * j, knees=18.0 * max(0.0, -S(t)))
        arms(p, -172.0, 12.0, -5.0)
        p["head"] = (-15.0, 0, 0)
    elif name == "GROAN":
        seated(p, 24.0 + 4.0 * S(t))
        arms(p, -150.0, 38.0, -125.0)                   # hands on the head
        p["head"] = (12.0, 0, 10 * S(t, 1, 0.25))
    return p


# ---------------------------------------------------------------------------------------------------------------------
# The bodies: parts in their bone's frame.
def cyl(bm, r0x, r0y, r1x, r1y, z0, z1, sides, x0=0.0):
    """A tapered elliptic tube from z0 to z1 with caps; returns its new verts."""
    vs = []
    for z, rx, ry in ((z0, r0x, r0y), (z1, r1x, r1y)):
        for i in range(sides):
            a = 2 * math.pi * (i + 0.5) / sides
            vs.append(bm.verts.new((x0 + rx * math.cos(a), ry * math.sin(a), z)))
    for i in range(sides):
        j = (i + 1) % sides
        bm.faces.new((vs[i], vs[j], vs[sides + j], vs[sides + i]))
    bm.faces.new(vs[:sides][::-1])
    bm.faces.new(vs[sides:])
    return vs


def ball(bm, r, cz, segs, rings, sx=1.0, sy=1.0, sz=1.0, cx=0.0):
    ret = bmesh.ops.create_uvsphere(bm, u_segments=segs, v_segments=rings, radius=r)
    for v in ret["verts"]:
        v.co = Vector((cx + v.co.x * sx, v.co.y * sy, cz + v.co.z * sz))
    return ret["verts"]


def box(bm, cx, cy, cz, sx, sy, sz):
    ret = bmesh.ops.create_cube(bm, size=1.0)
    for v in ret["verts"]:
        v.co = Vector((cx + v.co.x * sx, cy + v.co.y * sy, cz + v.co.z * sz))
    return ret["verts"]


def build_parts(kind):
    """-> list of (bone, bmesh, mask): the body of one kind (A slim, B heavy, C slim with a cap, Far boxes)."""
    far = kind == "Far"
    heavy = 1.28 if kind == "B" else 1.0
    n = 4 if far else 7
    parts = []

    def part(bone, mask, fn):
        bm = bmesh.new()
        fn(bm)
        parts.append((bone, bm, mask))

    if far:
        part("pelvis", PANTS, lambda bm: box(bm, 0, 0, 0.04, 0.22, 0.32, 0.18))
        part("spine", SHIRT, lambda bm: box(bm, 0, 0, 0.29, 0.22, 0.40, 0.44))
        part("head", SKIN, lambda bm: box(bm, 0, 0, 0.17, 0.18, 0.17, 0.22))
        for s in ("l", "r"):
            part("upperarm_" + s, SHIRT, lambda bm: box(bm, 0, 0, -0.15, 0.10, 0.10, 0.30))
            part("forearm_" + s, SKIN, lambda bm: box(bm, 0, 0, -0.15, 0.08, 0.08, 0.32))
            part("thigh_" + s, PANTS, lambda bm: box(bm, 0, 0, -0.22, 0.14, 0.14, 0.46))
            part("shin_" + s, PANTS, lambda bm: box(bm, 0.03, 0, -0.23, 0.16, 0.11, 0.46))
        return parts

    part("pelvis", PANTS, lambda bm: cyl(bm, 0.12 * heavy, 0.17 * heavy, 0.12 * heavy, 0.17 * heavy, -0.06, 0.12, n))
    part("spine", SHIRT, lambda bm: cyl(bm, 0.115 * heavy, 0.17 * heavy, 0.12 * heavy, 0.205 * heavy, 0.0, 0.47, n))
    part("spine", SHIRT, lambda bm: ball(bm, 0.06, 0.44, 6, 3, sx=1.6 * heavy, sy=3.6 * heavy, sz=0.9))  # shoulders
    part("head", SKIN, lambda bm: cyl(bm, 0.05, 0.05, 0.05, 0.05, -0.02, 0.09, 6))
    part("head", SKIN, lambda bm: ball(bm, 0.105, 0.19, 8, 5, sz=1.12, sy=0.92))
    if kind == "C":
        part("head", CAP, lambda bm: cyl(bm, 0.11, 0.105, 0.10, 0.095, 0.22, 0.30, 8))
        part("head", CAP, lambda bm: box(bm, 0.12, 0, 0.225, 0.11, 0.17, 0.02))   # the brim, forward
    for s in ("l", "r"):
        part("upperarm_" + s, SHIRT, lambda bm: cyl(bm, 0.055 * heavy, 0.055 * heavy, 0.048 * heavy, 0.048 * heavy, -0.30, 0.02, 6))
        part("forearm_" + s, SKIN, lambda bm: cyl(bm, 0.043, 0.043, 0.036, 0.036, -0.25, 0.0, 6))
        part("forearm_" + s, SKIN, lambda bm: ball(bm, 0.048, -0.29, 6, 3, sy=0.7))
        part("thigh_" + s, PANTS, lambda bm: cyl(bm, 0.062 * heavy, 0.062 * heavy, 0.08 * heavy, 0.08 * heavy, -0.45, 0.02, n))
        part("shin_" + s, PANTS, lambda bm: cyl(bm, 0.045, 0.045, 0.058, 0.058, -0.42, 0.0, 6))
        part("shin_" + s, PANTS, lambda bm: box(bm, 0.07, 0, -0.43, 0.26, 0.10, 0.07))  # the shoe, forward
    return parts


def body(kind):
    """-> (verts local [(bone, co, normal)], faces [index tuples], masks [rgb per vert])."""
    verts, faces, masks = [], [], []
    for bone, bm, mask in build_parts(kind):
        bm.normal_update()
        base = len(verts)
        idx = {}
        for i, v in enumerate(bm.verts):
            idx[v] = base + i
            verts.append((bone, v.co.copy(), v.normal.copy()))
            masks.append(mask)
        for f in bm.faces:
            faces.append(tuple(idx[v] for v in f.verts))
        bm.free()
    return verts, faces, masks


def posed(verts, pose):
    m = pose_matrices(pose)
    P = np.empty((len(verts), 3), np.float32)
    N = np.empty((len(verts), 3), np.float32)
    for i, (bone, co, nrm) in enumerate(verts):
        w = m[bone]
        P[i] = (w @ co)[:]
        N[i] = (w.to_3x3() @ nrm).normalized()[:]
    return P, N


# ---------------------------------------------------------------------------------------------------------------------
def make_object(name, P, faces, masks, col0, width):
    me = bpy.data.meshes.new(name)
    me.from_pydata([tuple(p) for p in P], [], faces)
    me.validate()
    uv0 = me.uv_layers.new(name="UVMap")
    uv1 = me.uv_layers.new(name="VAT")
    for loop in me.loops:
        uv0.data[loop.index].uv = (0.5, 0.5)
        uv1.data[loop.index].uv = ((col0 + loop.vertex_index + 0.5) / width, 0.5)
    ca = me.color_attributes.new(name="Mask", type="BYTE_COLOR", domain="CORNER")
    for loop in me.loops:
        r, g, b = masks[loop.vertex_index]
        ca.data[loop.index].color = (r, g, b, 1.0)
    me.color_attributes.active_color = ca
    ob = bpy.data.objects.new(name, me)
    bpy.context.scene.collection.objects.link(ob)
    return ob


def save_exr(path, arr):
    """arr: H x W x 4 float32, row 0 = the texture's top row."""
    H, W, _ = arr.shape
    img = bpy.data.images.new(os.path.basename(path), W, H, alpha=True, float_buffer=True)
    img.colorspace_settings.name = "Non-Color"
    img.pixels.foreach_set(arr[::-1].astype(np.float32).ravel())   # Blender's rows go bottom-up
    sc = bpy.context.scene
    st = sc.render.image_settings
    st.file_format = "OPEN_EXR"
    st.color_depth = "16"
    st.color_mode = "RGBA"
    st.exr_codec = "ZIP"
    img.save_render(path, scene=sc)
    bpy.data.images.remove(img)


def preview(objs_kinds, path):
    """Every clip at a quarter of its loop for the three near fans, as a quick Workbench render."""
    sc = bpy.context.scene
    obs = []
    for ci, clip in enumerate(CLIPS):
        for ki, (kind, verts, faces, masks) in enumerate(objs_kinds):
            P, _ = posed(verts, clip_pose(clip, 0.25))
            ob = make_object(f"pv_{clip}_{kind}", P + np.array([0.0, -(ci * 3.9 + ki * 0.9), 0.0], np.float32), faces, masks, 0, 1)
            obs.append(ob)
    cam = bpy.data.cameras.new("pv")
    co = bpy.data.objects.new("pv", cam)
    sc.collection.objects.link(co)
    co.location = (12.0, -12.6, 1.0)
    co.rotation_euler = (math.radians(90), 0, math.radians(90))
    cam.type = "ORTHO"
    cam.ortho_scale = 27.5
    sc.camera = co
    sc.render.engine = "BLENDER_WORKBENCH"
    sc.display.shading.color_type = "VERTEX"
    sc.render.resolution_x, sc.render.resolution_y = 2000, 300
    st = sc.render.image_settings
    st.file_format = "PNG"
    st.color_depth = "8"
    st.color_mode = "RGB"
    sc.render.filepath = path
    bpy.ops.render.render(write_still=True)
    for ob in obs:
        bpy.data.objects.remove(ob)
    bpy.data.objects.remove(co)


def main():
    os.makedirs(OUT, exist_ok=True)
    for ob in list(bpy.data.objects):
        bpy.data.objects.remove(ob)
    kinds = ["A", "B", "C", "Far"]
    bodies = [(k,) + body(k) for k in kinds]
    width = sum(len(v) for _, v, _, _ in bodies)
    rows = len(CLIPS) * FRAMES
    pos = np.zeros((rows, width, 4), np.float32)
    nrm = np.zeros((rows, width, 4), np.float32)
    layout = {"width": width, "rows": rows, "frames": FRAMES, "clips": CLIPS, "loop_seconds": [LOOP[c] for c in CLIPS], "meshes": {}}
    col = 0
    to_ue = np.array([100.0, -100.0, 100.0], np.float32)
    for kind, verts, faces, masks in bodies:
        rest, _ = posed(verts, clip_pose("SIT_IDLE", 0.0))
        for ci, clip in enumerate(CLIPS):
            for f in range(FRAMES):
                P, N = posed(verts, clip_pose(clip, f / FRAMES))
                r = ci * FRAMES + f
                pos[r, col:col + len(verts), :3] = (P - rest) * to_ue
                pos[r, col:col + len(verts), 3] = 1.0
                nrm[r, col:col + len(verts), :3] = N * np.array([1.0, -1.0, 1.0], np.float32)
                nrm[r, col:col + len(verts), 3] = 1.0
        ob = make_object("SM_Fan_" + kind, rest, faces, masks, col, width)
        bpy.ops.object.select_all(action="DESELECT")
        ob.select_set(True)
        bpy.context.view_layer.objects.active = ob
        bpy.ops.export_scene.fbx(filepath=os.path.join(OUT, f"SM_Fan_{kind}.fbx"), use_selection=True, object_types={"MESH"},
                                 apply_unit_scale=True, apply_scale_options="FBX_SCALE_UNITS", mesh_smooth_type="FACE",
                                 colors_type="LINEAR")
        layout["meshes"][kind] = {"first_column": col, "vertices": len(verts), "triangles": sum(len(f) - 2 for f in faces)}
        print(f"FANS {kind}: {len(verts)} verts, {layout['meshes'][kind]['triangles']} tris, columns {col}..{col + len(verts) - 1}")
        col += len(verts)
        bpy.data.objects.remove(ob)
    save_exr(os.path.join(OUT, "T_FanVAT_Pos.exr"), pos)
    save_exr(os.path.join(OUT, "T_FanVAT_Nrm.exr"), nrm)
    # Check the bake reads back as written (no colour management on the way).
    chk = bpy.data.images.load(os.path.join(OUT, "T_FanVAT_Pos.exr"))
    back = np.array(chk.pixels[:], np.float32).reshape(rows, width, 4)[::-1]
    err = float(np.abs(back[..., :3] - pos[..., :3]).max())
    print(f"FANS bake {width} x {rows}, max offset {float(np.abs(pos[..., :3]).max()):.1f} cm, read-back error {err:.3f} cm")
    with open(os.path.join(OUT, "fans_bake.json"), "w") as f:
        json.dump(layout, f, indent=1)
    preview([b for b in bodies if b[0] != "Far"] + [b for b in bodies if b[0] == "Far"], os.path.join(OUT, "fans_preview.png"))
    print("FANS done")


main()
