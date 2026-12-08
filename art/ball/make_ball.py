"""A regulation NFL football, built in Blender (Rob, 2026-12-07: "build the regulation ball in Blender").

  E:\\Blender\\blender.exe -b --factory-startup --python art/ball/make_ball.py

Writes art/ball/SM_Football.fbx, art/ball/football.blend and preview renders art/ball/ball_*.png. Prints the ball's
measurements beside the NFL's.

The NFL's ball (Official Playing Rules, Rule 2): 11 to 11 1/4 in tip to tip, 28 to 28 1/2 in long circumference
(around the tips), 21 to 21 1/4 in short circumference (around the middle). Built at the middle of each range:
11 1/8 in, 28 1/4 in, 21 1/8 in.

Shape (Rob, 2026-12-07: pointed, tip angle checked): no rule or paper gives a football's outline or tip angle (the
rules give only the three measurements; physics papers call it "a prolate spheroid, more pointed"). Measured off a
real ball instead (Meshy image-to-3D of a photo, both its side outlines scaled to the same width): it follows two
circular arcs ("lens") to within 2% of the width out to 80% of the way to the tip, its sides coming in at about 45
degrees to the long axis over the last inch (a point of about 90 degrees; these arcs: 49, about 98), the very point
blunted. So: the arcs through the regulation length and width, the point rounded by a 0.3 in fillet. The long
circumference (around the tips) then measures 27.4 in, under the rule's 28 to 28 1/2: a pointed ball this long and
this wide can't reach it (an ellipse gets 28.5 but looks like a rugby ball), so the tape is taken to run over the
seams and laces. BALL_SHAPE=power with BALL_TIP: the earlier trial shapes. Four leather panels, their seams in shallow grooves (one on top, under
the laces), eight cross laces over a long lace. Long axis along X (Unreal's forward), the laces on +Z, the origin at
the centre. Built in metres, so Unreal imports it at its real size (about 28 cm long).
"""
import math
import os

import bmesh
import bpy

IN = 0.0254   # metres per inch
LENGTH = 11.125 * IN
LONG_C = 28.25 * IN
SHORT_C = 21.125 * IN
A = LENGTH / 2
R = SHORT_C / (2 * math.pi)

AROUND = 64        # segments around the long axis (16 a panel)
ALONG = 56         # rings tip to tip, packed toward the tips
SEAM_DEPTH = 0.06 * IN
SEAM_WIDTH = 0.08 * IN    # the groove's half width (a Gaussian's sigma)

LACES = 8
LACE_PITCH = 0.62 * IN    # centre to centre along the ball (as painted on the real ball: Meshy source)
LACE_LEN = 1.36 * IN      # across the seam
LACE_W = 0.24 * IN
LACE_T = 0.07 * IN        # how far a lace stands off the leather
LONG_LACE_LEN = LACE_PITCH * (LACES - 1) + 0.5 * IN
LONG_LACE_W = 0.14 * IN

HERE = os.path.dirname(os.path.abspath(__file__))


TIP = float(os.environ.get("BALL_TIP", "0.65"))
SHAPE = os.environ.get("BALL_SHAPE", "lens")    # "lens" (the ball): two circular arcs, tips rounded; "power": trials
TIP_ROUND = float(os.environ.get("BALL_TIP_ROUND", "0.3")) * IN   # the radius rounding the point
TAG = os.environ.get("BALL_TAG", "")             # a trial: renders ball_<tag>_*.png only, no fbx or blend
RHO = (A * A + R * R) / (2 * R)                   # the lens's arc radius
FC = math.sqrt((RHO - TIP_ROUND) ** 2 - (RHO - R) ** 2)   # the fillet's centre (on the axis)
FX = FC * RHO / (RHO - TIP_ROUND)                 # where the arc hands over to the fillet
LENS_STRETCH = (FC + TIP_ROUND) / A               # the fillet shortens the ball a hair: stretch it back


def profile(x, p):
    if SHAPE == "lens":
        # the arcs, their point rounded by a fillet circle tangent to both (centre on the axis at FC), then
        # stretched back to the full length
        x = abs(x) * LENS_STRETCH
        if x <= FX:
            return max(0.0, math.sqrt(max(0.0, RHO * RHO - x * x)) - (RHO - R))
        return math.sqrt(max(0.0, TIP_ROUND * TIP_ROUND - (x - FC) ** 2))
    u = min(1.0, abs(x / A) ** p)
    return R * (1.0 - u) ** TIP


def long_circumference(q, n=4000):
    total = 0.0
    prev = (-A, 0.0)
    for i in range(1, n + 1):
        s = math.pi * i / n
        x = -A * math.cos(s)
        p = (x, profile(x, q))
        total += math.dist(prev, p)
        prev = p
    return 2 * total


def solve_q():
    lo, hi = 1.5, 6.0   # circumference rises with p
    for _ in range(60):
        mid = (lo + hi) / 2
        if long_circumference(mid) < LONG_C:
            lo = mid
        else:
            hi = mid
    return (lo + hi) / 2


Q = solve_q() if SHAPE != "lens" else 0.0


def seam_factor(theta, x):
    """1 on the leather, a little less in a seam groove; seams at 0, 90, 180, 270 degrees (90 = top, +Z)."""
    r = profile(x, Q)
    d = min(abs(((theta - k * math.pi / 2) + math.pi) % (2 * math.pi) - math.pi) for k in range(4)) * r
    fade = min(1.0, r / (0.6 * IN))   # the seams meet at the tips: let the groove die out there
    return 1.0 - fade * (SEAM_DEPTH / max(r, 1e-6)) * math.exp(-0.5 * (d / SEAM_WIDTH) ** 2)


def surface(x, theta, lift=0.0):
    r = profile(x, Q) * seam_factor(theta, x) + lift
    return (x, r * math.cos(theta), r * math.sin(theta))


def material(name, rgb, rough):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    b = m.node_tree.nodes.get("Principled BSDF")
    b.inputs["Base Color"].default_value = (*rgb, 1.0)
    b.inputs["Roughness"].default_value = rough
    m.diffuse_color = (*rgb, 1.0)
    return m


def build_leather():
    bm = bmesh.new()
    uv = bm.loops.layers.uv.new("UVMap")
    rings = []
    for i in range(1, ALONG):
        s = math.pi * i / ALONG
        x = -A * math.cos(s)
        rings.append([bm.verts.new(surface(x, 2 * math.pi * j / AROUND)) for j in range(AROUND)])
    tip0 = bm.verts.new((-A, 0, 0))
    tip1 = bm.verts.new((A, 0, 0))

    def v_of(x):
        return (x + A) / LENGTH

    def put_uv(face, coords):
        for loop, c in zip(face.loops, coords):
            loop[uv].uv = c


    for i in range(len(rings) - 1):
        a, b = rings[i], rings[i + 1]
        va, vb = v_of(a[0].co.x), v_of(b[0].co.x)
        for j in range(AROUND):
            k = (j + 1) % AROUND
            f = bm.faces.new((a[j], a[k], b[k], b[j]))
            u0 = j / AROUND   # one unbroken wrap: the baked leather (bake_leather) needs every face its own texels
            u1 = (j + 1) / AROUND
            put_uv(f, ((u0, va), (u1, va), (u1, vb), (u0, vb)))
    for ring, tip, flip in ((rings[0], tip0, True), (rings[-1], tip1, False)):
        vr = v_of(ring[0].co.x)
        vt = v_of(tip.co.x)
        for j in range(AROUND):
            k = (j + 1) % AROUND
            u0 = j / AROUND   # one unbroken wrap: the baked leather (bake_leather) needs every face its own texels
            u1 = (j + 1) / AROUND
            if flip:
                f = bm.faces.new((tip, ring[k], ring[j]))
                put_uv(f, (((u0 + u1) / 2, vt), (u1, vr), (u0, vr)))
            else:
                f = bm.faces.new((ring[j], ring[k], tip))
                put_uv(f, ((u0, vr), (u1, vr), ((u0 + u1) / 2, vt)))
    bm.normal_update()
    for f in bm.faces:   # outward
        c = f.calc_center_median()
        if f.normal.dot(c) < 0:
            f.normal_flip()
        f.smooth = True
    return bm


def lace_strip(bm, uv, xs, thetas, half_w, along_x):
    """A lace: a small box that follows the leather. along_x: the strip runs along the ball at angle thetas[0];
    else it runs around the ball at x = xs[0]."""
    n = len(thetas) if not along_x else len(xs)
    cols = []
    for i in range(n):
        if along_x:
            x, th = xs[i], thetas[0]
            r = profile(x, Q)
            dth = half_w / r
            pts = [(x, th - dth), (x, th + dth)]
        else:
            x, th = xs[0], thetas[i]
            pts = [(x - half_w, th), (x + half_w, th)]
        lift = LACE_T * (0.45 if along_x else 1.0)
        bottom = [surface(px, pt, -0.01 * IN) for px, pt in pts]
        top = [surface(px, pt, lift) for px, pt in pts]
        cols.append([bm.verts.new(p) for p in (bottom[0], top[0], top[1], bottom[1])])
    faces = []
    for i in range(n - 1):
        a, b = cols[i], cols[i + 1]
        for k in range(3):
            faces.append(bm.faces.new((a[k], b[k], b[k + 1], a[k + 1])))
    faces.append(bm.faces.new(tuple(reversed(cols[0]))))
    faces.append(bm.faces.new(tuple(cols[-1])))
    for f in faces:
        for loop in f.loops:
            loop[uv].uv = (0.5, 0.5)
    return faces


def build_laces():
    bm = bmesh.new()
    uv = bm.loops.layers.uv.new("UVMap")
    top = math.pi / 2
    x0 = -LACE_PITCH * (LACES - 1) / 2
    for i in range(LACES):
        x = x0 + i * LACE_PITCH
        r = profile(x, Q)
        half = (LACE_LEN / 2) / r
        thetas = [top - half + 2 * half * k / 10 for k in range(11)]
        lace_strip(bm, uv, [x], thetas, LACE_W / 2, along_x=False)
    xs = [-LONG_LACE_LEN / 2 + LONG_LACE_LEN * k / 20 for k in range(21)]
    lace_strip(bm, uv, xs, [top], LONG_LACE_W / 2, along_x=True)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    for f in bm.faces:
        f.smooth = False
    return bm


def mesh_object(name, bm, mat):
    me = bpy.data.meshes.new(name)
    bm.to_mesh(me)
    bm.free()
    me.materials.append(mat)
    ob = bpy.data.objects.new(name, me)
    bpy.context.scene.collection.objects.link(ob)
    return ob


def measure(ob):
    """Measured off the built leather mesh (laces left out, as a ball is measured over its leather)."""
    me = ob.data
    xs = [v.co.x for v in me.vertices]
    length = max(xs) - min(xs)
    # short circumference: the middle ring
    mid = min(me.vertices, key=lambda v: abs(v.co.x))
    ring = sorted((v for v in me.vertices if abs(v.co.x - mid.co.x) < 1e-7), key=lambda v: math.atan2(v.co.z, v.co.y))
    short = sum((ring[i].co - ring[(i + 1) % len(ring)].co).length for i in range(len(ring)))
    # long circumference: through the tips, half way between two seams (off the grooves)
    th = math.pi / 4
    pts = [(-A, 0.0)] + [(x, -profile(x, Q)) for x in [-A * math.cos(math.pi * i / 400) for i in range(1, 400)]]
    pts += [(A, 0.0)] + [(x, profile(x, Q)) for x in [A * math.cos(math.pi * i / 400) for i in range(1, 400)]]
    long_c = sum(math.dist(pts[i], pts[(i + 1) % len(pts)]) for i in range(len(pts)))
    diam = 2 * max(math.hypot(v.co.y, v.co.z) for v in me.vertices)
    return length, long_c, short, diam


def render_previews():
    sc = bpy.context.scene
    sc.render.engine = "BLENDER_EEVEE" if "BLENDER_EEVEE" in {e.identifier for e in
                                                              bpy.types.RenderSettings.bl_rna.properties["engine"].enum_items} else "BLENDER_EEVEE_NEXT"
    sc.render.resolution_x, sc.render.resolution_y = 1200, 800
    sc.render.film_transparent = False
    world = bpy.data.worlds.new("W")
    world.use_nodes = True
    world.node_tree.nodes["Background"].inputs[0].default_value = (0.75, 0.8, 0.86, 1)
    world.node_tree.nodes["Background"].inputs[1].default_value = 0.6
    sc.world = world
    sun = bpy.data.objects.new("Sun", bpy.data.lights.new("Sun", "SUN"))
    sun.data.energy = 4.0
    sun.rotation_euler = (math.radians(40), math.radians(10), math.radians(30))
    sc.collection.objects.link(sun)
    cam = bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam"))
    cam.data.type = "ORTHO"
    cam.data.ortho_scale = 0.36
    sc.collection.objects.link(cam)
    sc.camera = cam
    shots = {
        "side": ((0, -1.0, 0), (math.radians(90), 0, 0)),
        "top": ((0, 0, 1.0), (0, 0, 0)),
        "end": ((1.0, 0, 0), (math.radians(90), 0, math.radians(90))),
        "34": ((0.55, -0.7, 0.45), None),
    }
    for name, (loc, rot) in shots.items():
        cam.location = loc
        if rot is None:
            d = -cam.location
            cam.rotation_euler = d.to_track_quat("-Z", "Y").to_euler()
            cam.data.type = "PERSP"
            cam.data.lens = 85
        else:
            cam.rotation_euler = rot
            cam.data.type = "ORTHO"
        sc.render.filepath = os.path.join(HERE, f"ball_{TAG + '_' if TAG else ''}{name}.png")
        bpy.ops.render.render(write_still=True)


SOURCE = os.path.join(HERE, "source")   # Rob's Meshy ball (image-to-3D of a real one): its leather is baked onto ours
BAKE_SIZE = 2048


def load_image(path, non_color=False):
    im = bpy.data.images.load(path)
    if non_color:
        im.colorspace_settings.name = "Non-Color"
    return im


def textured(mat, base_img, normal_img):
    """Base colour and normal map on a Principled material."""
    nt = mat.node_tree
    b = nt.nodes["Principled BSDF"]
    tc = nt.nodes.new("ShaderNodeTexImage")
    tc.image = base_img
    nt.links.new(tc.outputs["Color"], b.inputs["Base Color"])
    tn = nt.nodes.new("ShaderNodeTexImage")
    tn.image = normal_img
    nm = nt.nodes.new("ShaderNodeNormalMap")
    nt.links.new(tn.outputs["Color"], nm.inputs["Color"])
    nt.links.new(nm.outputs["Normal"], b.inputs["Normal"])


def meshy_ball_on_ours():
    """Rob's Meshy ball, moved onto ours: its long axis on X, its laces on +Z, each axis scaled to our length and
    width (its depth came out squashed). Returns the object, or None if the source isn't there."""
    import numpy as np
    fbx = os.path.join(SOURCE, "meshy_ball.fbx")
    if not os.path.exists(fbx):
        print("BALL no Meshy source, plain leather")
        return None
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=fbx)
    obs = [o for o in bpy.data.objects if o not in before]
    ob = next(o for o in obs if o.type == "MESH")
    me = ob.data
    n = len(me.vertices)
    co = np.empty(n * 3)
    me.vertices.foreach_get("co", co)
    co = co.reshape(-1, 3)
    mw = np.array(ob.matrix_world)
    P = co @ mw[:3, :3].T + mw[:3, 3]
    # which vertices are white (the laces): sample the base colour at each loop's UV
    img = load_image(os.path.join(SOURCE, "meshy_ball_basecolor.png"))
    w, h = img.size
    px = np.array(img.pixels[:], dtype=np.float32).reshape(h, w, 4)
    uv = np.empty(len(me.loops) * 2)
    me.uv_layers.active.data.foreach_get("uv", uv)
    uv = uv.reshape(-1, 2)
    lv = np.empty(len(me.loops), dtype=np.int64)
    me.loops.foreach_get("vertex_index", lv)
    col = px[np.clip((uv[:, 1] * h).astype(int), 0, h - 1), np.clip((uv[:, 0] * w).astype(int), 0, w - 1), :3]
    white = np.zeros(n, bool)
    white[lv[col.min(1) > 0.75]] = True
    # principal axes, long first; scale each to ours, then turn the laces to the top
    c = (P.max(0) + P.min(0)) / 2
    X = P - c
    _, V = np.linalg.eigh(np.cov(X.T))
    V = V[:, ::-1]
    Q = X @ V
    Q -= (Q.max(0) + Q.min(0)) / 2
    ext = Q.max(0) - Q.min(0)
    Q *= np.array([LENGTH, 2 * R, 2 * R]) / ext
    lace = Q[white].mean(0)
    turn = math.pi / 2 - math.atan2(lace[2], lace[1])
    cs, sn = math.cos(turn), math.sin(turn)
    y, z = Q[:, 1] * cs - Q[:, 2] * sn, Q[:, 1] * sn + Q[:, 2] * cs
    out = np.stack([Q[:, 0], y, z], 1)
    print("BALL meshy laces: %d white verts, centre %.2f in along, turned %.0f deg" % (
        white.sum(), lace[0] / IN, math.degrees(turn)))
    for o in obs:
        if o is not ob:
            bpy.data.objects.remove(o)
    ob.parent = None
    ob.matrix_world = ((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1))
    me.vertices.foreach_set("co", out.ravel())
    me.update()
    # its own material: colour and normal map from the source files
    mat = bpy.data.materials.new("M_MeshyBall")
    mat.use_nodes = True
    textured(mat, img, load_image(os.path.join(SOURCE, "meshy_ball_normal.png"), True))
    me.materials.clear()
    me.materials.append(mat)
    return ob


def bake_leather(leather, src):
    """Meshy's leather (colour and pebble grain) baked onto our leather's UVs; writes T_Football_*.png."""
    sc = bpy.context.scene
    sc.render.engine = "CYCLES"
    sc.cycles.device = "CPU"
    sc.cycles.samples = 4
    bk = sc.render.bake
    bk.use_selected_to_active = True
    bk.cage_extrusion = 0.4 * IN
    bk.max_ray_distance = 1.0 * IN
    bk.margin = 16
    mat = leather.data.materials[0]
    nt = mat.node_tree
    out = {}
    for name, kind, non_color in (("BaseColor", "DIFFUSE", False), ("Normal", "NORMAL", True)):
        img = bpy.data.images.new(f"T_Football_{name}", BAKE_SIZE, BAKE_SIZE)
        if non_color:
            img.colorspace_settings.name = "Non-Color"
        node = nt.nodes.new("ShaderNodeTexImage")
        node.image = img
        nt.nodes.active = node
        bpy.ops.object.select_all(action="DESELECT")
        src.select_set(True)
        leather.select_set(True)
        bpy.context.view_layer.objects.active = leather
        if kind == "DIFFUSE":
            bk.use_pass_direct = bk.use_pass_indirect = False
            bk.use_pass_color = True
            bpy.ops.object.bake(type="DIFFUSE", pass_filter={"COLOR"})
        else:
            bk.normal_space = "TANGENT"
            bpy.ops.object.bake(type="NORMAL")
        img.filepath_raw = os.path.join(HERE, f"T_Football_{name}.png")
        img.file_format = "PNG"
        img.save()
        nt.nodes.remove(node)
        out[name] = img
        print("BALL baked", name)
    bpy.data.objects.remove(src)
    textured(mat, out["BaseColor"], out["Normal"])


def main():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    leather = mesh_object("Football", build_leather(), material("M_FootballLeather", (0.16, 0.06, 0.022), 0.6))
    laces = mesh_object("Football_Laces", build_laces(), material("M_FootballLaces", (0.9, 0.9, 0.88), 0.7))
    length, long_c, short, diam = measure(leather)
    tris = sum(len(p.vertices) - 2 for o in (leather, laces) for p in o.data.polygons)
    print("BALL p %.4f q %.2f" % (Q, TIP))
    print("BALL length %.3f in (NFL 11 to 11.25)" % (length / IN))
    print("BALL long circumference %.3f in (NFL 28 to 28.5)" % (long_c / IN))
    print("BALL short circumference %.3f in (NFL 21 to 21.25)" % (short / IN))
    print("BALL widest %.3f in, length / widest %.3f, triangles %d" % (diam / IN, length / diam, tris))
    src = None if os.environ.get("BALL_NO_BAKE") else meshy_ball_on_ours()
    if src:
        bake_leather(leather, src)
    # one mesh for the game (two material slots), parented under nothing, origin at the centre
    bpy.ops.object.select_all(action="DESELECT")
    laces.select_set(True)
    leather.select_set(True)
    bpy.context.view_layer.objects.active = leather
    bpy.ops.object.join()
    if TAG:
        render_previews()
        return
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(HERE, "football.blend"))
    bpy.ops.export_scene.fbx(filepath=os.path.join(HERE, "SM_Football.fbx"), use_selection=True,
                             apply_unit_scale=True, apply_scale_options="FBX_SCALE_UNITS", mesh_smooth_type="FACE",
                             object_types={"MESH"})
    render_previews()
    print("BALL done")


main()
