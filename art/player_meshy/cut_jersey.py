"""Cuts the jersey and shoulder-pad shell out of the re-skinned Meshy player, for dressing a MetaHuman (the MetaHuman
test: a rough stand-in for a real jersey, to judge the silhouette).

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/cut_jersey.py -- <abs art/player_meshy>

Reads fbx/SKM_MeshyPlayer.blend (reskin_to_mannequin.py) and textures/T_Player_Mask.png. Keeps the faces of the
torso, pads and sleeves: drops any face with skin in it (the mask's skin channel), the head and helmet (the head bone), the forearms and
hands, and everything below the jersey's hem. Writes fbx/SKM_MeshyJersey.fbx on the same mannequin-named skeleton.
"""
import bpy, bmesh, sys, os
import numpy as np

ROOT = sys.argv[sys.argv.index("--") + 1]
bpy.ops.wm.open_mainfile(filepath=os.path.join(ROOT, "fbx", "SKM_MeshyPlayer.blend"))
arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
body = next(o for o in bpy.data.objects if o.type == "MESH")

mask = bpy.data.images.load(os.path.join(ROOT, "textures", "T_Player_Mask.png"))
mw, mh = mask.size
mp = np.empty(mw * mh * 4, np.float32)
mask.pixels.foreach_get(mp)
mp = mp.reshape(mh, mw, 4)                 # row 0 = v 0 (bottom)


def sample(uv):
    x = min(int(uv[0] % 1.0 * mw), mw - 1)
    y = min(int(uv[1] % 1.0 * mh), mh - 1)
    return mp[y, x]


me = body.data
gi = {g.index: g.name for g in body.vertex_groups}
nv = len(me.vertices)
W = {}
for v in me.vertices:
    for g in v.groups:
        W.setdefault(gi[g.group], np.zeros(nv))[v.index] = g.weight


def wsum(prefixes):
    out = np.zeros(nv)
    for n, w in W.items():
        if n.startswith(prefixes):
            out += w
    return out


head = wsum(("head", "neck_02"))
lower = wsum(("lowerarm", "hand", "thumb", "index", "middle", "ring", "pinky"))
legs = wsum(("thigh", "calf", "foot", "ball"))
Z = np.array([(body.matrix_world @ v.co).z for v in me.vertices])

# The hem: in the trunk, the lowest height where the jersey's main colour (mask R) still rules a band of faces.
uv = me.uv_layers.active.data
face_c = np.array([sample(np.mean([uv[li].uv for li in p.loop_indices], 0)) for p in me.polygons])
face_bmax = np.array([max(sample(uv[li].uv)[2] for li in p.loop_indices) for p in me.polygons])   # skin at any corner
face_z = np.array([np.mean(Z[list(p.vertices)]) for p in me.polygons])
face_x = np.array([abs(np.mean([(body.matrix_world @ me.vertices[i].co).x for i in p.vertices])) for p in me.polygons])
trunk = face_x < 0.16
bands = np.arange(0.85, 1.35, 0.01)
share = [np.mean(face_c[trunk & (face_z >= b) & (face_z < b + 0.01), 0]) if np.any(trunk & (face_z >= b) & (face_z < b + 0.01)) else 0
         for b in bands]
hem = next(b for b, s in zip(bands, share) if s > 0.6)
print(f"JERSEY hem at {hem:.2f} m (trunk faces mostly jersey colour from there up)")

keep = np.zeros(len(me.polygons), bool)
for i, p in enumerate(me.polygons):
    vs = list(p.vertices)
    if face_z[i] < hem - 0.01:
        continue
    if np.mean(head[vs]) > 0.4 or np.mean(lower[vs]) > 0.4 or np.mean(legs[vs]) > 0.4:
        continue
    if face_c[i][2] > 0.15 or face_bmax[i] > 0.25:   # any real skin in it: Meshy's neck and armpits at the collar and
        continue                                      # sleeve edges showed as tan flaps on the MetaHuman
    keep[i] = True

bm = bmesh.new()
bm.from_mesh(me)
bm.faces.ensure_lookup_table()
bmesh.ops.delete(bm, geom=[f for f in bm.faces if not keep[f.index]], context="FACES")
loose = [v for v in bm.verts if not v.link_faces]
bmesh.ops.delete(bm, geom=loose, context="VERTS")

bm.to_mesh(me)
bm.free()
me.update()
body.name = me.name = "SKM_MeshyJersey"
print(f"JERSEY kept {keep.sum()} of {len(keep)} faces, {len(me.vertices)} vertices")

bpy.ops.object.select_all(action="DESELECT")
arm.select_set(True)
body.select_set(True)
bpy.context.view_layer.objects.active = arm
out = os.path.join(ROOT, "fbx", "SKM_MeshyJersey.fbx")
bpy.ops.export_scene.fbx(filepath=out, use_selection=True, object_types={"ARMATURE", "MESH"}, add_leaf_bones=False,
                         bake_anim=False, armature_nodetype="NULL", use_armature_deform_only=False,
                         mesh_smooth_type="FACE", use_mesh_modifiers=False, path_mode="STRIP")
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(ROOT, "fbx", "SKM_MeshyJersey.blend"))
print("JERSEY wrote", out)
