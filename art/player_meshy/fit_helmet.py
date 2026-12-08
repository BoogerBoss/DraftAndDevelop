"""Fit the Fab helmet (football-helmet/ue_ready/SM_FootballHelmet.fbx) to a re-skinned Meshy body's head, by measurement.

  E:/Blender/blender.exe -b --factory-startup --python art/player_meshy/fit_helmet.py -- <abs art/player_meshy> <body> [<body>...]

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
    polys = [tuple(p.vertices) for p in me.polygons if not me.materials[p.material_index].name.startswith("M_Helmet_Facemask")]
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


def score(bvh, skull, c, s, dy, dz, tilt):
    """Helmet placed at c + (0, dy, dz), scaled s, tilted about X by tilt deg. Return (share poking through, median gap
    skull to pads where a ray meets them within 3 in)."""
    R = np.array(Matrix.Rotation(math.radians(tilt), 3, "X"))
    t = c + np.array([0.0, dy, dz])
    Pl = ((skull - t) @ R) / s                    # skull points in the helmet's own frame (R orthonormal: R^-1 = R^T)
    Cl = ((c - t) @ R) / s
    poke, gaps, crown = 0, [], []
    ztop = Pl[:, 2].max()
    for p in Pl:
        d = p - Cl
        n = np.linalg.norm(d)
        if n < 1e-6:
            continue
        d = d / n
        hit = bvh.ray_cast(Vector(Cl), Vector(d), n)          # anything between the centre and the point: poking through
        if hit[0] is not None:
            poke += 1
            continue
        out = bvh.ray_cast(Vector(p), Vector(d), 3 * IN / s)
        # a ray that meets nothing within 3 in counts as a 3 in gap: a helmet riding high leaves the crown out in the
        # open, and that must cost (ignoring those rays let the LB's helmet float 2.4 in up)
        g = out[3] * s if out[0] is not None else 3 * IN
        gaps.append(g)
        if p[2] > ztop - 1.5 * IN / s:
            crown.append(g)
    return poke / len(Pl), float(np.median(gaps)) + float(np.median(crown))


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


def fit(bvh, skull, c, ear, H):
    """Ear hole over the ear (y, z), then the smallest size whose shell and pads clear the skull."""
    rng = np.random.default_rng(1)
    pts = skull[rng.choice(len(skull), min(400, len(skull)), replace=False)]
    best = None
    for tilt in (-9.0, -6.0, -3.0, 0.0, 3.0):
        R = np.array(Matrix.Rotation(math.radians(tilt), 3, "X"))
        for slide in np.arange(-1.2, 1.21, 0.2) * IN:      # the ear hole may sit a little ahead of or behind the ear
            for s in np.arange(0.70, 1.11, 0.01):
                t = ear + [0, slide, 0] - s * (R @ np.array([0.0, H[0], H[1]]))
                poke, gap = score(bvh, pts, c, s, t[1] - c[1], t[2] - c[2], tilt)
                if poke <= POKE_MAX:
                    if best is None or (round(s, 2), abs(slide), gap) < (round(best[0], 2), abs(best[5]), best[4]):
                        best = (float(s), t, 0.0, tilt, gap, slide)
                    break
    return best


def face_landmarks(P, top):
    """The nose tip (the most forward point of the face's middle, 3.5-6.5 in under the crown) and the brow (2.0 in above
    the nose tip: nasion to tip about 2 in, the brow ridge just above the nasion)."""
    mid = P[(np.abs(P[:, 0]) < 0.5 * IN) & (P[:, 2] < top - 3.5 * IN) & (P[:, 2] > top - 6.5 * IN)]
    nose = mid[np.argmin(mid[:, 1])]                # the face looks toward -y
    return nose, nose[2] + 2.0 * IN


def front_rim(bvh):
    """The helmet's front edge over the face (its own frame): the highest point of the face opening at the middle - rays
    from in front, heading back, that reach the helmet's centre without meeting shell or pads."""
    zs = [z for z in np.arange(-0.08, 0.16, 0.002)
          if bvh.ray_cast(Vector((0, -0.3, z)), Vector((0, 1, 0)), 0.3)[0] is None]
    return max(zs) if zs else None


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


def nose_gap(fm, nose, t, s, tilt):
    """How far the facemask's bars stand in front of the nose tip (in), or None."""
    R = np.array(Matrix.Rotation(math.radians(tilt), 3, "X"))
    nl = ((nose - t) @ R) / s
    hits = [fm.ray_cast(Vector(nl + np.array([dx, 0, dz])), Vector((0, -1, 0)), 0.3)
            for dx in (-0.02, 0, 0.02) for dz in np.arange(-0.04, 0.041, 0.005)]
    hits = [h[3] for h in hits if h[0] is not None]
    return min(hits) * s / IN if hits else None


def fit_guide(bvh, skull, c, ear, H, rim_z, brow_z, fm=None, nose=None):
    """Direction A - the fitting guide: ear hole centred on the ear, the front edge 1 in above the brow (tilt and height
    follow from those two), then the smallest helmet that clears the skull."""
    rng = np.random.default_rng(1)
    pts = skull[rng.choice(len(skull), min(400, len(skull)), replace=False)]
    best = None
    for tilt in np.arange(-12.0, 9.1, 1.5):
      R = np.array(Matrix.Rotation(math.radians(tilt), 3, "X"))
      for slide in np.arange(-0.75, 0.76, 0.25) * IN:    # the ear within 3/4 in of the hole's centre, along and up
       for lift in np.arange(-0.5, 0.51, 0.25) * IN:
        for s in np.arange(0.70, 1.11, 0.01):
            t = ear + np.array([0.0, slide, lift]) - s * (R @ np.array([0.0, H[0], H[1]]))
            # the rim's height: the front edge (0, y at the face, rim_z) in the world
            rim = t + s * (R @ np.array([0.0, -0.12, rim_z]))
            err = rim[2] - (brow_z + 1.0 * IN)
            if abs(err) > 0.3 * IN:
                continue
            poke, gap = score(bvh, pts, c, s, t[1] - c[1], t[2] - c[2], tilt)
            if poke <= POKE_MAX:
                ng = nose_gap(fm, nose, t, s, tilt) if fm is not None else None
                miss = abs(ng - 1.5) if ng is not None else 3.0      # the facemask about 1.5 in off the nose
                key = (round(s, 2), round(miss + abs(err) / IN, 2))
                if best is None or key < best[7]:
                    best = (float(s), t, 0.0, tilt, gap, slide, err, key)
                break
    return best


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
    side = P[(np.abs(P[:, 0]) > 0.75 * (P[:, 0].max() - P[:, 0].min()) / 2) & (P[:, 2] < top - 3.7 * IN)]
    ear = np.array([0.0, np.median(side[:, 1]), np.median(side[:, 2])])
    print(f"HELMET {TAG}: ear hole {H / IN} in (helmet frame), ear {ear / IN} in")
    nose, brow_z = face_landmarks(P, top)
    rim_z = front_rim(bvh)
    print(f"HELMET {TAG}: nose tip {nose / IN} in, brow {brow_z / IN:.2f} in, helmet front edge {rim_z / IN:.2f} in (own frame)")
    if os.environ.get("FIT_MODE") == "guide":
        best = fit_guide(bvh, skull, c, ear, H, rim_z, brow_z, facemask_front(HELMET), nose)
        if best is not None:
            print(f"HELMET {TAG}: front edge {(best[6] / IN) + 1.0:.2f} in above the brow")
            best = best[:6]
    else:
        best = fit(bvh, skull, c, ear, H)
    if best is None:
        print(f"HELMET {TAG}: no fit found"); continue
    s, t, _, tilt, gap, slide = best
    print(f"HELMET {TAG}: ear hole {slide / IN:+.1f} in behind the ear")
    dy, dz = (t - c)[1], (t - c)[2]
    print(f"HELMET {TAG}: scale {s:.2f} (shell {11.8 * s:.1f} in wide), centre {dz / IN:+.2f} in up, {-dy / IN:+.2f} in forward,"
          f" tilt {tilt:+.0f} deg, typical gap skull to pads {gap / IN:.2f} in")
    # the facemask's gap to the nose tip (the guide: about two finger-widths, 1.5 in)
    gap_nose = nose_gap(facemask_front(HELMET), nose, t, s, tilt)
    print(f"HELMET {TAG}: facemask {gap_nose if gap_nose is None else round(gap_nose, 2)} in in front of the nose tip")
    helmet.scale = (s, s, s)
    helmet.rotation_euler = (math.radians(tilt), 0, 0)
    helmet.location = Vector(t)
    render(arm, obj, helmet, body, {"c": t.tolist()})
    # Unreal component space (FBX import: X = x, Y = -y, Z = z, cm); a turn about X flips sign with the Y mirror.
    results[TAG] = {"scale": round(s, 3), "location_cm": [round(t[0] * 100, 2), round(-t[1] * 100, 2), round(t[2] * 100, 2)],
                    "tilt_about_x_deg_unreal": -tilt, "pads_gap_in_median": round(gap / IN, 2),
                    "head_width_in": round(w_in, 2), "facemask_to_nose_in": gap_nose and round(gap_nose, 2),
                    "mode": os.environ.get("FIT_MODE", "snug")}
    json.dump(results, open(OUT_JSON, "w"), indent=2)
print("HELMET wrote", OUT_JSON)
