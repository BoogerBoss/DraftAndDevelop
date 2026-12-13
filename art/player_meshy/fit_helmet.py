"""Fit the Fab helmet (football-helmet/ue_ready/SM_FootballHelmet.fbx) to a re-skinned Meshy body's head, by measurement.

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/fit_helmet.py -- <abs art/player_meshy> <body> [<body>...]

Rob 2026-12-07: "try doing the helmet" (after two by-eye fits came out too big, 2026-12-04/05). No eyeballing here:
  - the skull: the head bone's vertices from the skull base up, minus the face (in front of the head's centre and below
    the brow, 3.7 in under the crown);
  - for a helmet of scale s, raised dz, moved forward/back dy and tilted, every skull point is checked by casting a ray from
    the head's centre out through it: it pokes through when shell or pad lies between the centre and it (a ray that
    leaves by an ear hole or the open bottom is fine: real helmets have them);
  - the smallest helmet with nothing poking through (at most POKE_MAX of the points) wins - the smallest one that clears
    the head is the snug one - placed (height, front/back, tilt) where the typical gap from skull to pads is least.
Writes fbx/helmet_fit.json (per body: scale, the helmet's place and tilt in the mannequin's component space, Unreal
units: cm, X right, Y forward, Z up) and renders shots/helmet_<body>_front/side/back.png.
"""
import bpy, sys, os, json, math
import numpy as np
from mathutils import Vector, Matrix
from mathutils.bvhtree import BVHTree

argv = sys.argv[sys.argv.index("--") + 1:]
ROOT, BODIES = argv[0], [b.lower() for b in argv[1:]]
HELMET = os.path.join(ROOT, "..", "..", "football-helmet", "ue_ready", "SM_FootballHelmet.fbx")
IN = 0.0254
LIFT_MAX = 0.4 * 0.0254     # Direction C: how far the ear hole may sit above / below the ear (m)
NOSE_MIN = 1.25             # in: the least the facemask may stand off the nose tip (Direction C)
# Snug fit (Rob 2026-12-08: "helmets 1, 2, 3"): the helmets floated - the crown pads 0.3-0.85 in over the scalp. Real pads
# press on the head: the skull must clear the SHELL by a compressed pad's thickness (the pads themselves may sink into
# it), the shell's front rim sits RIM_IN above the brow, and the facemask NOSE_MIN..NOSE_MAX off the nose (guide: 1.5 in).
PAD_MIN = 0.55              # in: the least room between skull and the shell's inside (a pad squashed to about half)
RIM_IN = (0.5, 1.25)        # in: the shell's front rim above the brow (the fitting guide: about 1 in over the eyebrows)
NOSE_MAX = 1.8              # in: the most the facemask may stand off the nose tip
SQUASH = (1.0, 0.96, 0.92, 0.88)   # the shell's height may be squashed this much (these heads are flatter on top than
                            # the helmet is tall inside: at full height the crown pads floated 0.5-1.1 in over the scalp)
RIM_LOCAL = None            # the shell's front rim at the centre line, in the helmet's own frame (set in load_helmet)
POKE_MAX = 0.005            # share of skull points allowed through the shell or pads (rounding at the mesh's facets)
CROWN_GAP = None
                            # head (without it the LB's helmet rode 2.4 in up, clearing his ears instead)
OUT_JSON = os.path.join(ROOT, "fbx", "helmet_fit.json")


def load_helmet():
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=HELMET)
    h = next(o for o in bpy.data.objects if o not in before and o.type == "MESH")
    me = h.data
    V = [h.matrix_world @ v.co for v in me.vertices]
    polys = [tuple(p.vertices) for p in me.polygons if me.materials[p.material_index].name != "M_Helmet_Facemask"]
    shell = [tuple(p.vertices) for p in me.polygons if me.materials[p.material_index].name == "M_Helmet_Shell"]
    global RIM_LOCAL, SHELL
    SV = np.array([tuple(V[i]) for f in shell for i in f])
    fr = SV[(np.abs(SV[:, 0]) < 0.6 * IN) & (SV[:, 1] < -0.02)]     # the front (the helmet faces -y)
    RIM_LOCAL = fr[np.argmin(fr[:, 2])]
    SHELL = BVHTree.FromPolygons(V, shell)
    return h, BVHTree.FromPolygons(V, polys)


def head_points(arm, obj):
    hb = arm.data.bones["head"]
    head0 = arm.matrix_world @ hb.head_local
    g = obj.vertex_groups["head"].index
    mw = obj.matrix_world
    P = np.array([tuple(mw @ v.co) for v in obj.data.vertices if any(x.group == g and x.weight > 0.5 for x in v.groups)])
    top = P[:, 2].max()
    c = np.array([0.0, np.median(P[:, 1]), (top + head0.z) / 2])
    brow = top - 3.7 * IN
    face = (P[:, 1] < c[1]) & (P[:, 2] < brow)
    # the ears (out at the sides below the brow) sit in the helmet's ear holes: not part of the skull the shell must clear
    half = (P[:, 0].max() - P[:, 0].min()) / 2
    ears = (np.abs(P[:, 0]) > 0.75 * half) & (P[:, 2] < brow)
    skull = P[(P[:, 2] > head0.z) & ~face & ~ears]
    return P, skull, c, np.array(head0), top


def to_local(P, t, R, s, sz):
    """World points into the helmet's own frame (placed at t, tilted R, scaled s across and s * sz up)."""
    return ((P - t) @ R) / np.array([s, s, s * sz])


def to_world(Pl, t, R, s, sz):
    return t + R @ (np.asarray(Pl) * np.array([s, s, s * sz]))


def score(bvh, skull, c, s, dy, dz, tilt, sz=1.0):
    """Helmet placed at c + (0, dy, dz), scaled s (s * sz up), tilted about X by tilt deg. Return (share poking through
    - closer to the shell's inside than PAD_MIN -, median room skull to shell where a ray meets it within 3 in)."""
    R = np.array(Matrix.Rotation(math.radians(tilt), 3, "X"))
    t = c + np.array([0.0, dy, dz])
    Pl = to_local(skull, t, R, s, sz)
    Cl = to_local(c, t, R, s, sz)
    poke, gaps = 0, []
    for p, pw in zip(Pl, skull):
        d = p - Cl
        n = np.linalg.norm(d)
        if n < 1e-6:
            continue
        d = d / n
        hit = SHELL.ray_cast(Vector(Cl), Vector(d), 3 * n)
        if hit[0] is None:                       # out by a hole (the ear hole, the open bottom): fine
            gaps.append(3 * IN)
            continue
        room = np.linalg.norm(to_world(hit[0], t, R, s, sz) - c) - np.linalg.norm(pw - c)
        if room < PAD_MIN * IN:
            poke += 1
            continue
        gaps.append(min(room, 3 * IN))
    return poke / len(Pl), float(np.median(gaps)) if gaps else 9.0


def crown_room(scalp, t, R, s, sz):
    """Room from the top of the scalp straight up to the shell's inside (m)."""
    pl = to_local(scalp, t, R, s, sz)
    up = (R.T @ np.array([0.0, 0.0, 1.0])) / np.array([s, s, s * sz])
    hit = SHELL.ray_cast(Vector(pl), Vector(up / np.linalg.norm(up)), 1.0)
    return np.linalg.norm(to_world(hit[0], t, R, s, sz) - scalp) if hit[0] is not None else 9.0


def ear_hole(bvh):
    """The helmet's ear hole centre (its own frame): rays from outside the right side, heading in, that reach the middle
    without meeting shell or pads pass through the hole."""
    pts = []
    for y in np.arange(-0.03, 0.10, 0.004):        # behind the face opening (the helmet faces -y)
        for z in np.arange(-0.06, 0.06, 0.004):
            hit = bvh.ray_cast(Vector((0.3, y, z)), Vector((-1, 0, 0)), 0.3)
            # a hole: the ray reaches the middle without meeting shell or pads (the window is behind the face opening, above the open bottom)
            if hit[0] is None:
                pts.append((y, z))
    return np.median(np.array(pts), axis=0) if pts else None


def fit(bvh, skull, c, ear, H, fm=None, nose=None, brow=None):
    """Ear hole over the ear (y, z), then the smallest size whose shell clears the skull by PAD_MIN, with the front rim
    RIM_IN over the brow and the facemask NOSE_MIN..NOSE_MAX off the nose. The hole may sit up to LIFT_MAX above or below
    the ear's centre and 1.2 in ahead or behind. Ties go to the tighter fit, then the least crown room (the top pads on
    the scalp: a squashed shell), then the hole nearer the ear."""
    rng = np.random.default_rng(1)
    pts = skull[rng.choice(len(skull), min(400, len(skull)), replace=False)]
    scalp = skull[np.argmax(skull[:, 2])]
    best, bkey = None, None
    for sz in SQUASH:
        for tilt in (-9.0, -6.0, -3.0, 0.0, 3.0):
            R = np.array(Matrix.Rotation(math.radians(tilt), 3, "X"))
            for slide in np.arange(-1.2, 1.21, 0.4) * IN:
                for lift in np.arange(-LIFT_MAX, LIFT_MAX + 1e-6, 0.2 * IN):
                    for s in np.arange(0.62, 1.11, 0.01):
                        if bkey is not None and round(s, 2) > bkey[0]:
                            break
                        t = ear + [0, slide, lift] - R @ (np.array([0.0, H[0], H[1]]) * np.array([s, s, s * sz]))
                        poke, gap = score(bvh, pts, c, s, t[1] - c[1], t[2] - c[2], tilt, sz)
                        if poke > POKE_MAX:
                            continue
                        if brow is not None:
                            rim = to_world(RIM_LOCAL, t, R, s, sz)[2] - brow
                            if not RIM_IN[0] * IN <= rim <= RIM_IN[1] * IN:
                                continue
                        if fm is not None:
                            g_ = nose_gap(fm, nose, t, s, tilt, sz)
                            if g_ is not None and not NOSE_MIN <= g_ <= NOSE_MAX:
                                continue
                        crown = crown_room(scalp, t, R, s, sz)
                        if crown < PAD_MIN * IN:
                            continue
                        key = (round(s, 2), round(crown / IN, 1), round(gap / IN, 1), round((abs(slide) + abs(lift)) / IN, 1))
                        if bkey is None or key < bkey:
                            best, bkey = (float(s), t, sz, tilt, gap, slide, lift, crown), key
                        break
    return best


def face_landmarks(P, top):
    """The nose tip (the most forward point of the face's middle, 3.5-6.5 in under the crown) and the brow (2.0 in above
    the nose tip: nasion to tip about 2 in, the brow ridge just above the nasion)."""
    mid = P[(np.abs(P[:, 0]) < 0.5 * IN) & (P[:, 2] < top - 3.5 * IN) & (P[:, 2] > top - 6.5 * IN)]
    nose = mid[np.argmin(mid[:, 1])]                # the face looks toward -y
    return nose, nose[2] + 2.0 * IN


def facemask_front(path):
    """The facemask's bars, for the gap to the nose (a BVH of the facemask only)."""
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=path)
    h = next(o for o in bpy.data.objects if o not in before and o.type == "MESH")
    me = h.data
    V = [h.matrix_world @ v.co for v in me.vertices]
    polys = [tuple(p.vertices) for p in me.polygons if me.materials[p.material_index].name.startswith("M_Helmet_Facemask")]
    bpy.data.objects.remove(h)
    return BVHTree.FromPolygons(V, polys)


def nose_gap(fm, nose, t, s, tilt, sz=1.0):
    """How far the facemask's bars stand in front of the nose tip (in), or None."""
    R = np.array(Matrix.Rotation(math.radians(tilt), 3, "X"))
    nl = to_local(nose, t, R, s, sz)
    hits = [fm.ray_cast(Vector(nl + np.array([dx, 0, dz])), Vector((0, -1, 0)), 0.3)
            for dx in (-0.02, 0, 0.02) for dz in np.arange(-0.04, 0.041, 0.005)]
    hits = [h[3] for h in hits if h[0] is not None]
    return min(hits) * s / IN if hits else None


def render(arm, obj, helmet, body, place):
    sc = bpy.context.scene
    sc.render.engine = "BLENDER_EEVEE"
    sc.render.resolution_x = sc.render.resolution_y = 600
    w = bpy.data.worlds.new("w"); sc.world = w; w.use_nodes = True
    w.node_tree.nodes["Background"].inputs[0].default_value = (0.55, 0.58, 0.62, 1)
    sun = bpy.data.objects.new("sun", bpy.data.lights.new("sun", "SUN")); sc.collection.objects.link(sun)
    sun.data.energy = 3.5; sun.rotation_euler = (math.radians(50), 0, math.radians(-30))
    cam = bpy.data.objects.new("cam", bpy.data.cameras.new("cam")); sc.collection.objects.link(cam); sc.camera = cam
    cam.data.type = "ORTHO"; cam.data.ortho_scale = 0.62
    tgt = Vector(place["c"]) + Vector((0, 0, -0.06))
    for name, off in (("front", (0, -1, 0)), ("side", (1, 0, 0)), ("back", (0, 1, 0))):
        cam.location = tgt + Vector(off) * 2
        cam.rotation_euler = (-Vector(off)).to_track_quat("-Z", "Y").to_euler()
        sc.render.filepath = os.path.join(ROOT, "shots", f"helmet_{body}_{name}.png")
        bpy.ops.render.render(write_still=True)


results = json.load(open(OUT_JSON)) if os.path.exists(OUT_JSON) else {}
for body in BODIES:
    TAG = body.upper()
    bpy.ops.wm.open_mainfile(filepath=os.path.join(ROOT, "fbx", f"SKM_Meshy{TAG}.blend"))
    arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
    obj = next(o for o in bpy.data.objects if o.type == "MESH")
    P, skull, c, head0, top = head_points(arm, obj)
    w_in = (P[:, 0].max() - P[:, 0].min()) / IN
    l_in = (P[:, 1].max() - P[:, 1].min()) / IN
    print(f"HELMET {TAG}: head {w_in:.1f} in wide, {l_in:.1f} in front to back, {len(skull)} skull points")
    helmet, bvh = load_helmet()
    H = ear_hole(bvh)
    # the ears: the head's outermost sides between the nose tip and 2 in above it (an ear runs from about the nose's base to
    # the brow; everything lower at the sides is jaw and neck, which pulled the old guess about 1 in down)
    nose_z = face_landmarks(P, top)[0][2]
    side = P[(np.abs(P[:, 0]) > 0.75 * (P[:, 0].max() - P[:, 0].min()) / 2)
             & (P[:, 2] > nose_z - 0.5 * IN) & (P[:, 2] < nose_z + 2.0 * IN)]
    ear = np.array([0.0, np.median(side[:, 1]), np.median(side[:, 2])])
    print(f"HELMET {TAG}: ear hole {H / IN} in (helmet frame), ear {ear / IN} in")
    fm = facemask_front(HELMET)
    best = fit(bvh, skull, c, ear, H, fm, *face_landmarks(P, top))
    if best is None:
        print(f"HELMET {TAG}: no fit found"); continue
    s, t, sz, tilt, gap, slide, lift, crown = best
    print(f"HELMET {TAG}: ear hole {slide / IN:+.1f} in behind the ear, {lift / IN:+.1f} in above it")
    dy, dz = (t - c)[1], (t - c)[2]
    print(f"HELMET {TAG}: scale {s:.2f} (shell {11.8 * s:.1f} in wide), centre {dz / IN:+.2f} in up, {-dy / IN:+.2f} in forward,"
          f" tilt {tilt:+.0f} deg, height x{sz:.2f}, typical room skull to shell {gap / IN:.2f} in, crown room {crown / IN:.2f} in")
    # the facemask's gap to the nose tip (the fitting guide: about two finger-widths, 1.5 in) - reported
    nose, _ = face_landmarks(P, top)
    gap_nose = nose_gap(fm, nose, t, s, tilt, sz)
    print(f"HELMET {TAG}: facemask {gap_nose if gap_nose is None else round(gap_nose, 2)} in in front of the nose tip")
    helmet.scale = (s, s, s * sz)
    helmet.rotation_euler = (math.radians(tilt), 0, 0)
    helmet.location = Vector(t)
    render(arm, obj, helmet, body, {"c": t.tolist()})
    # Unreal component space (FBX import: X = x, Y = -y, Z = z, cm); a turn about X flips sign with the Y mirror.
    results[TAG] = {"scale": round(s, 3), "location_cm": [round(t[0] * 100, 2), round(-t[1] * 100, 2), round(t[2] * 100, 2)],
                    "tilt_about_x_deg_unreal": -tilt, "squash": sz, "shell_room_in_median": round(gap / IN, 2),
                    "crown_room_in": round(crown / IN, 2),
                    "head_width_in": round(w_in, 2), "facemask_nose_gap_in": gap_nose and round(gap_nose, 2),
                    "ear_hole_lift_in": round(lift / IN, 2),
                    "rim_over_brow_in": round((to_world(RIM_LOCAL, t, np.array(Matrix.Rotation(math.radians(tilt), 3, "X")), s, sz)[2]
                                               - face_landmarks(P, top)[1]) / IN, 2)}
    json.dump(results, open(OUT_JSON, "w"), indent=2)
print("HELMET wrote", OUT_JSON)
