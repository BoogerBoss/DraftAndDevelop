"""Prep the free Fab football helmet for Unreal.

Run:
  blender -b --factory-startup --python prep_helmet_for_ue.py -- <in.fbx> <out_dir>

- Splits the mesh into 3 material slots: Shell, Facemask (bars), Trim (bumper, pads, clips, straps)
- Rescales to a real helmet (about 0.30 m wide), pivot near the head-bone position
- Exports SM_FootballHelmet.fbx (1 Blender m = 100 UE cm) and a .blend for hand edits
"""
import bpy, sys, bmesh
from mathutils import Vector, Matrix

fbx_in, out_dir = sys.argv[sys.argv.index("--") + 1:][:2]
TARGET_WIDTH_M = 0.30

bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=fbx_in)
meshes = [o for o in bpy.context.scene.objects if o.type == 'MESH']
for o in bpy.context.scene.objects:
    o.select_set(o.type == 'MESH')
bpy.context.view_layer.objects.active = meshes[0]
bpy.ops.object.join()
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)

# split into loose pieces to classify
bpy.ops.object.mode_set(mode='EDIT'); bpy.ops.mesh.select_all(action='SELECT')
bpy.ops.mesh.separate(type='LOOSE'); bpy.ops.object.mode_set(mode='OBJECT')
parts = [o for o in bpy.context.scene.objects if o.type == 'MESH']

mats = {}
for key in ("Shell", "Facemask", "Trim"):
    m = bpy.data.materials.new(f"M_Helmet_{key}")
    mats[key] = m

def stats(o):
    bm = bmesh.new(); bm.from_mesh(o.data)
    vol = abs(bm.calc_volume()); area = sum(f.calc_area() for f in bm.faces); bm.free()
    pts = [v.co for v in o.data.vertices]
    mn = Vector([min(p[i] for p in pts) for i in range(3)])
    mx = Vector([max(p[i] for p in pts) for i in range(3)])
    return area, (vol / area if area else 0.0), mn, mx

info = {o: stats(o) for o in parts}
shell = max(parts, key=lambda o: info[o][0])
counts = {"Shell": 0, "Facemask": 0, "Trim": 0}
for o in parts:
    area, th, mn, mx = info[o]
    c = (mn + mx) / 2
    if o is shell:
        k = "Shell"
    elif 0.022 < th < 0.032 and c.y < -0.8:   # tube-thickness pieces in front of face = facemask bars
        k = "Facemask"
    else:
        k = "Trim"
    counts[k] += 1
    o.data.materials.clear(); o.data.materials.append(mats[k])
print("CLASS_COUNTS", counts)

# rejoin into one mesh with 3 slots
for o in parts:
    o.select_set(True)
bpy.context.view_layer.objects.active = shell
bpy.ops.object.join()
helmet = bpy.context.view_layer.objects.active
helmet.name = helmet.data.name = "SM_FootballHelmet"
# ensure slot order Shell, Facemask, Trim
want = [mats["Shell"], mats["Facemask"], mats["Trim"]]
old = list(helmet.data.materials)
face_slot = [want.index(old[p.material_index]) for p in helmet.data.polygons]
helmet.data.materials.clear()          # note: this resets every face to slot 0
for m in want:
    helmet.data.materials.append(m)
for p, idx in zip(helmet.data.polygons, face_slot):
    p.material_index = idx

# scale + pivot (shell centre in X/Y, ~30% up the shell = roughly where the head bone sits)
_, _, smn, smx = info[shell]
scale = TARGET_WIDTH_M / (smx.x - smn.x)
pivot = Vector(((smn.x + smx.x) / 2, (smn.y + smx.y) / 2, smn.z + 0.30 * (smx.z - smn.z)))
helmet.data.transform(Matrix.Translation(-pivot))
helmet.data.transform(Matrix.Scale(scale, 4))
helmet.location = (0, 0, 0)

pts = [v.co for v in helmet.data.vertices]
mn = Vector([min(p[i] for p in pts) for i in range(3)]); mx = Vector([max(p[i] for p in pts) for i in range(3)])
helmet.data.calc_loop_triangles()
print("FINAL_SIZE_M", tuple(round(x, 3) for x in (mx - mn)), "TRIS", len(helmet.data.loop_triangles), "SCALE", round(scale, 5))

bpy.ops.object.select_all(action='DESELECT'); helmet.select_set(True)
bpy.ops.export_scene.fbx(
    filepath=f"{out_dir}/SM_FootballHelmet.fbx", use_selection=True, object_types={'MESH'},
    apply_unit_scale=True, apply_scale_options='FBX_SCALE_NONE', mesh_smooth_type='FACE',
    axis_forward='-Z', axis_up='Y', use_mesh_modifiers=True, path_mode='STRIP')
bpy.ops.wm.save_as_mainfile(filepath=f"{out_dir}/SM_FootballHelmet.blend")
print("EXPORTED")
