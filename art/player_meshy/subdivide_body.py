"""Direction B - the clean read: a rounder Meshy body (docs/handoffs/uniform-research.md).

  D:/Blender-5.3.1/blender.exe -b art/player_meshy/fbx/SKM_Meshy<BODY>.blend --python art/player_meshy/subdivide_body.py -- <abs out.fbx>

Meshy's bodies are about 10,000 triangles; under a low sun the flat triangles show through as facets on the arms and the
jersey (smooth vertex normals do not hide a lumpy low-poly surface). Each triangle is split once (simple subdivision: 4x
the triangles, the UVs and skin weights interpolated linearly by Blender, so the masks and paint land as before), then the
new points are lifted onto a curved surface by Phong tessellation: a new point is the average of its projections onto
the tangent planes at its triangle's corners (ALPHA of the way). The original vertices do not move, so the body does not
shrink (Catmull-Clark did, and the layers under the jersey poked through as dark wedges). Exports the FBX as
reskin_to_mannequin.py does; the .blend is not touched.
"""
import bpy, sys
import numpy as np
from mathutils import kdtree

out = sys.argv[sys.argv.index("--") + 1]
ALPHA = 0.75                     # 0 flat, 1 full Phong (0.75 is the usual)
arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
obj = next(o for o in bpy.data.objects if o.type == "MESH")
me = obj.data
nv = len(me.vertices)
P = np.zeros(nv * 3); me.vertices.foreach_get("co", P); P = P.reshape(-1, 3)
N = np.zeros(nv * 3); me.vertices.foreach_get("normal", N); N = N.reshape(-1, 3)
tris = [tuple(p.vertices) for p in me.polygons]
assert all(len(t) == 3 for t in tris), "expects a triangulated mesh"


def phong(p, ids):
    q = sum(p - np.dot(p - P[i], N[i]) * N[i] for i in ids) / len(ids)
    return (1 - ALPHA) * p + ALPHA * q


src = []                         # every new point's source: an edge's midpoint or a triangle's centre
for t in tris:
    for a, b in ((t[0], t[1]), (t[1], t[2]), (t[2], t[0])):
        src.append(((P[a] + P[b]) / 2, (a, b)))
    src.append((P[list(t)].mean(0), t))
tree = kdtree.KDTree(len(src) + nv)
for j, (c, _) in enumerate(src):
    tree.insert(c, j)
for i in range(nv):
    tree.insert(P[i], len(src) + i)
tree.balance()

bpy.context.view_layer.objects.active = obj
sub = obj.modifiers.new("Sub", "SUBSURF")
sub.subdivision_type = "SIMPLE"
sub.levels = 1
sub.render_levels = 1
sub.uv_smooth = "NONE"
bpy.ops.object.modifier_move_to_index(modifier="Sub", index=0)
bpy.ops.object.modifier_apply(modifier="Sub")
me = obj.data
Q = np.zeros(len(me.vertices) * 3); me.vertices.foreach_get("co", Q); Q = Q.reshape(-1, 3)
moved = kept = miss = 0
for i in range(len(Q)):
    _, j, d = tree.find(Q[i])
    if d > 1e-3:
        miss += 1
    elif j >= len(src):
        kept += 1
    else:
        Q[i] = phong(Q[i], src[j][1])
        moved += 1
me.vertices.foreach_set("co", Q.ravel())
me.update()
me.shade_smooth()
print(f"SUBDIV {obj.name}: tris {sum(len(p.vertices) - 2 for p in me.polygons)}, kept {kept}, lifted {moved}, unmatched {miss}")
bpy.ops.object.select_all(action="DESELECT")
arm.select_set(True)
obj.select_set(True)
bpy.context.view_layer.objects.active = arm
bpy.ops.export_scene.fbx(filepath=out, use_selection=True, object_types={"ARMATURE", "MESH"}, add_leaf_bones=False,
                         bake_anim=False, armature_nodetype="NULL", use_armature_deform_only=False,
                         mesh_smooth_type="FACE", use_mesh_modifiers=False, path_mode="STRIP")
print("SUBDIV wrote", out)
