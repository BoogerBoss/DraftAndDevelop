"""The helmet's padding, per body (Rob 2026-12-08, helmets item 3: "no inside padding" - skin and empty space showed
between the cheek and the shell and through the ear hole). Real helmets are lined with foam that presses on the head;
the Fab helmet has a few crown pads and nothing at the jaw, temples or ears.

  E:/Blender/blender.exe -b --factory-startup --python art/player_meshy/make_helmet_liner.py -- <abs art/player_meshy> <body> [...]

For each body, with its helmet placed as fit_helmet.py measured it (fbx/helmet_fit.json): every face of the shell's inside
is copied and pushed in toward the head's centre until it meets the head (pressed GRIP into it, so no seam shows), at
most MAX_IN; where it meets nothing (the open bottom at the back, over the neck) it stays a THIN_IN liner. The pushes are
smoothed over neighbours so the pads come out as soft slabs, and the side walls are kept: they are the pads' visible edges
at the face opening, the ear holes and the bottom rim.
Writes football-helmet/ue_ready/SM_HelmetLiner_<BODY>.fbx in the helmet's own frame (exported as the helmet is), so in
the game it sits on the helmet with no offset (AFootballPlayerVisual::PlaceHelmet), one material slot M_Helmet_Liner.
"""
import bpy, bmesh, sys, os, json, math
import numpy as np
from mathutils import Vector, Matrix
from mathutils.bvhtree import BVHTree

argv = sys.argv[sys.argv.index("--") + 1:]
ROOT, BODIES = argv[0], [b.upper() for b in argv[1:]]
HELMET = os.path.join(ROOT, "..", "..", "football-helmet", "ue_ready", "SM_FootballHelmet.fbx")
OUT = os.path.join(ROOT, "..", "..", "football-helmet", "ue_ready")
IN = 0.0254
MAX_IN = 2.5        # the deepest pad (a jaw pad on a narrow face)
THIN_IN = 0.3       # the liner where nothing is under it
GRIP_IN = 0.06      # pressed this far into the skin: no hairline gap between pad and head
SMOOTH = 4          # passes of neighbour averaging on the push
FIT = json.load(open(os.path.join(ROOT, "fbx", "helmet_fit.json")))

for TAG in BODIES:
    bpy.ops.wm.open_mainfile(filepath=os.path.join(ROOT, "fbx", f"SKM_Meshy{TAG}.blend"))
    obj = next(o for o in bpy.data.objects if o.type == "MESH")
    g = obj.vertex_groups["head"].index
    mw = obj.matrix_world
    # the head and neck: every vertex mostly on the head or neck bones (the pads at the back bottom rest on the neck)
    keep = {obj.vertex_groups[n].index for n in obj.vertex_groups.keys() if n.startswith(("head", "neck"))}
    me_b = obj.data
    Vb = [mw @ v.co for v in me_b.vertices]
    on = [any(x.group in keep and x.weight > 0.3 for x in v.groups) for v in me_b.vertices]
    head_bvh = BVHTree.FromPolygons(Vb, [tuple(p.vertices) for p in me_b.polygons if all(on[i] for i in p.vertices)])
    HP = np.array([tuple(Vb[i]) for i, v in enumerate(me_b.vertices) if any(x.group == g and x.weight > 0.5 for x in v.groups)])
    top = HP[:, 2].max()
    hb = next(o for o in bpy.data.objects if o.type == "ARMATURE").data.bones["head"]
    centre = Vector((0.0, float(np.median(HP[:, 1])), float((top + (next(o for o in bpy.data.objects if o.type == "ARMATURE").matrix_world @ hb.head_local).z) / 2)))

    f = FIT[TAG]
    s = f["scale"]
    t = Vector((f["location_cm"][0] / 100, -f["location_cm"][1] / 100, f["location_cm"][2] / 100))
    tilt = -f["tilt_about_x_deg_unreal"]
    sz = f.get("squash", 1.0)                      # the shell's height squash (fit_helmet.py)
    S = Matrix.Diagonal((s, s, s * sz, 1.0))
    M = Matrix.Translation(t) @ Matrix.Rotation(math.radians(tilt), 4, "X") @ S

    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=HELMET)
    h = next(o for o in bpy.data.objects if o not in before and o.type == "MESH")
    hm = h.data
    HW = h.matrix_world.copy()                     # the import's own frame (the FBX axes)
    shell_mat = next(i for i, m in enumerate(hm.materials) if m.name == "M_Helmet_Shell")

    bm = bmesh.new()
    bm.from_mesh(hm)
    bm.transform(HW)                               # the helmet's frame as fit_helmet.py uses it
    loc = (M.inverted() @ centre)                  # the head's centre in the helmet's frame
    inner = []
    for face in bm.faces:
        if face.material_index != shell_mat:
            continue
        to_c = (loc - face.calc_center_median())
        if face.normal.dot(to_c.normalized()) > 0.3:
            inner.append(face)
    drop = [fc for fc in bm.faces if fc not in set(inner)]
    bmesh.ops.delete(bm, geom=drop, context="FACES")
    print(f"LINER {TAG}: {len(bm.faces)} faces of the shell's inside")

    # the push for each vertex: toward the head's centre until it meets the head
    push = {}
    for v in bm.verts:
        w = M @ v.co
        d = (centre - w)
        n = d.length
        d.normalize()
        hit = head_bvh.ray_cast(w, d, min(n, MAX_IN * IN))
        push[v] = (hit[3] + GRIP_IN * IN) if hit[0] is not None else THIN_IN * IN
    for _ in range(SMOOTH):
        push = {v: 0.5 * push[v] + 0.5 * float(np.mean([push[e.other_vert(v)] for e in v.link_edges])) if v.link_edges else push[v]
                for v in bm.verts}
    ret = bmesh.ops.extrude_face_region(bm, geom=list(bm.faces), use_keep_orig=False)
    new_verts = [e for e in ret["geom"] if isinstance(e, bmesh.types.BMVert)]
    # the extruded copies sit where their originals were: match by position
    orig = {tuple(round(c, 7) for c in v.co): p for v, p in push.items() if v.is_valid}
    for v in new_verts:
        w = M @ v.co
        d = (centre - w).normalized()
        p = orig.get(tuple(round(c, 7) for c in v.co), THIN_IN * IN)
        v.co = M.inverted() @ (w + d * p)
    pushes = np.array(list(push.values())) / IN
    print(f"LINER {TAG}: pads {np.median(pushes):.2f} in thick (median), {np.mean(pushes > MAX_IN - 0.01):.0%} at the most,"
          f" {np.mean(np.isclose(pushes, THIN_IN, atol=0.05)):.0%} thin")
    bm.transform(HW.inverted())                    # back to the FBX's own frame, as the helmet exports
    lm = bpy.data.meshes.new(f"SM_HelmetLiner_{TAG}")
    bm.to_mesh(lm)
    bm.free()
    for p in lm.polygons:
        p.material_index = 0
    mat = bpy.data.materials.new("M_Helmet_Liner")
    lm.materials.append(mat)
    lo = bpy.data.objects.new(f"SM_HelmetLiner_{TAG}", lm)
    bpy.context.scene.collection.objects.link(lo)
    lo.matrix_world = HW
    bpy.ops.object.select_all(action="DESELECT")
    lo.select_set(True)
    bpy.context.view_layer.objects.active = lo
    path = os.path.join(OUT, f"SM_HelmetLiner_{TAG}.fbx")
    bpy.ops.export_scene.fbx(
        filepath=path, use_selection=True, object_types={"MESH"},
        apply_unit_scale=True, apply_scale_options="FBX_SCALE_NONE", mesh_smooth_type="FACE",
        axis_forward="-Z", axis_up="Y", use_mesh_modifiers=True, path_mode="STRIP")
    print("LINER wrote", path)
