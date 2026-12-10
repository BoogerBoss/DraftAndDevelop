"""Prepare Rob's Meshy jersey-over-pads model for fitting (metahuman-plan.md step 3).

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/pads/prep_jersey_pads.py -- <abs art/pads>

Reads jersey_pads_source.fbx (Meshy, 2026-12-07: ~2.9 million faces, no UVs, in a unit box, front = -y, up = +z) and
writes jersey_pads.blend: one mesh, cut down to about TARGET faces (a game-sized model), named "JerseyPads". Run once
per new source; art/metahuman_kit/fit_meshy_kit.py fits the result to each body.
"""
import bpy, sys, os

ROOT = sys.argv[sys.argv.index("--") + 1]
TARGET = 20000

bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=os.path.join(ROOT, "jersey_pads_source.fbx"))
ob = next(o for o in bpy.data.objects if o.type == "MESH")
n0 = len(ob.data.polygons)
bpy.context.view_layer.objects.active = ob
ob.select_set(True)
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
m = ob.modifiers.new("dec", "DECIMATE")
m.ratio = TARGET / n0
m.use_collapse_triangulate = True
bpy.ops.object.modifier_apply(modifier="dec")
# Keep only the outer surface: the model has thickness (an inner wall), and fitting pushes the inner wall off the skin
# and through the outer one. From each face, look straight away from the wearer's centre line (the torso's axis, or
# the arm's inside a sleeve): the inner wall finds the outer wall a wall's thickness away; the outer wall finds open
# air (or, under a sleeve, the torso - but then it has its own inner wall right behind it). Works at the openings too, where the wall turns over the rim. Winding doesn't matter.
import bmesh
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree
WALL = 0.06                              # the thickest wall, in the model's units (it's ~1.9 wide)
bm = bmesh.new()
bm.from_mesh(ob.data)
bm.faces.ensure_lookup_table()
bvh = BVHTree.FromBMesh(bm)
V = np.array([tuple(v.co) for v in bm.verts])
mx = np.abs(V[:, 0]).max()
hem, top = V[:, 2].min(), V[np.abs(V[:, 0]) < 0.12 * mx, 2].max()
yc = V[:, 1].mean()
segs = [(np.array((0, yc, hem)), np.array((0, yc, top)))]
for sg in (1, -1):
    tip = V[(V[:, 0] * sg) > mx - 0.04]
    t = tip.mean(0)
    segs.append((np.array((sg * 0.3 * mx, yc, t[2] + 0.12)), t))


def away(c):
    best, bd = None, 1e9
    for a, b in segs:
        ab = b - a
        tt = np.clip((c - a) @ ab / (ab @ ab), 0, 1)
        q = a + tt * ab
        d = np.linalg.norm(c - q)
        if d < bd:
            best, bd = c - q, d
    return best / max(bd, 1e-9)


inner = []
for f in bm.faces:
    c = np.array(f.calc_center_median())
    d = Vector(away(c))
    out_hit = bvh.ray_cast(Vector(c) + d * 1e-4, d, WALL)[0] is not None
    in_hit = bvh.ray_cast(Vector(c) - d * 1e-4, -d, WALL)[0] is not None
    if out_hit and not in_hit:   # wall outside it, open space inside it: the inner wall (an outer face near the
        inner.append(f)          # torso sees the torso outside, but its own inner wall right behind it)
bmesh.ops.delete(bm, geom=inner, context="FACES")
bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context="VERTS")
# every face facing out (decimation leaves some turned in, and those draw dark): away from the nearest centre line
nflip = 0
bm.normal_update()
for f in bm.faces:
    c = np.array(f.calc_center_median())
    if np.dot(np.array(f.normal), away(c)) < 0:
        f.normal_flip()
        nflip += 1
print(f"PREP turned {nflip} faces to face out")
bm.to_mesh(ob.data)
bm.free()
print(f"PREP dropped {len(inner)} inner faces")
ob.name = ob.data.name = "JerseyPads"
for o in list(bpy.data.objects):
    if o is not ob:
        bpy.data.objects.remove(o, do_unlink=True)
print(f"PREP jersey: {n0} -> {len(ob.data.polygons)} faces")
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(ROOT, "jersey_pads.blend"))
