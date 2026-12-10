"""Facemask styles by position (uniform-plan.md, extras): two more helmets from the prepped one, same shell and
materials, only the facemask changed.

  blender -b football-helmet/ue_ready/SM_FootballHelmet.blend --python football-helmet/tools/make_facemasks.py

The helmet's facemask is 11 bars (Blender space, metres, the face toward -Y): a brow bar, a mouth bar, a chin bar,
the chin cup, the side bars, the clips and two short verticals between the mouth and chin bars.
- Open (QB, receivers, DBs, kickers): the two short verticals taken out - the open "skill" mask.
- Standard (RB, TE, LB): the helmet as it is.
- Cage (the linemen): a centre bar from the brow bar to the chin cup and the two verticals run on up to the brow bar -
  the closed lineman's cage. New bars follow the existing bars' centre lines, the same thickness, in the facemask's
  material (UVs on one facemask texel, so they take the same colour).
Writes ue_ready/SM_FootballHelmet_Open.fbx and SM_FootballHelmet_Cage.fbx (the prep script's FBX settings).
"""
import bmesh
import bpy
from mathutils import Vector

OUT = bpy.path.abspath("//")
SRC = bpy.data.objects["SM_FootballHelmet"]
MASK = [m.name for m in SRC.data.materials].index("M_Helmet_Facemask")
BAR_R = 0.0052   # the facemask's bars are about 0.4 in across


def parts(bm):
    """The facemask's loose parts: (faces, min, max)."""
    seen, out = set(), []
    for f in bm.faces:
        if f.material_index != MASK or f.index in seen:
            continue
        stack, comp = [f], []
        seen.add(f.index)
        while stack:
            g = stack.pop()
            comp.append(g)
            for e in g.edges:
                for h in e.link_faces:
                    if h.material_index == MASK and h.index not in seen:
                        seen.add(h.index)
                        stack.append(h)
        vs = {v.co.copy().freeze() for g in comp for v in g.verts}
        out.append((comp, Vector([min(v[i] for v in vs) for i in range(3)]), Vector([max(v[i] for v in vs) for i in range(3)])))
    return out


def is_short_vertical(p):
    _, lo, hi = p
    return (hi.x - lo.x) < 0.04 and 0.03 < abs((lo.x + hi.x) / 2) < 0.08 and lo.z < -0.1 and hi.z < 0.0 and hi.y < -0.15


def section(bm, comp, x, tol=0.004):
    """The centre of a bar's cut at x (the mean of its vertices within tol of x), or None."""
    vs = {v for f in comp for v in f.verts if abs(v.co.x - x) < tol}
    if not vs:
        return None
    return sum((v.co for v in vs), Vector()) / len(vs)


def bar(points, uv):
    """A round bar through the points (a smooth curve, BAR_R thick) as a mesh object in the facemask material."""
    cu = bpy.data.curves.new("bar", "CURVE")
    cu.dimensions = "3D"
    cu.bevel_depth = BAR_R
    cu.bevel_resolution = 3
    cu.use_fill_caps = True
    sp = cu.splines.new("BEZIER")
    sp.bezier_points.add(len(points) - 1)
    for bp, p in zip(sp.bezier_points, points):
        bp.co = p
        bp.handle_left_type = bp.handle_right_type = "AUTO"
    ob = bpy.data.objects.new("bar", cu)
    bpy.context.scene.collection.objects.link(ob)
    dg = bpy.context.evaluated_depsgraph_get()
    me = bpy.data.meshes.new_from_object(ob.evaluated_get(dg))
    bpy.data.objects.remove(ob)
    me.materials.clear()
    for m in SRC.data.materials:
        me.materials.append(m)
    for p in me.polygons:
        p.material_index = MASK
        p.use_smooth = True
    if not me.uv_layers:
        me.uv_layers.new()
    for l in me.uv_layers[0].data:
        l.uv = uv
    return me


def variant(name, edit):
    ob = SRC.copy()
    ob.data = SRC.data.copy()
    ob.name = name
    bpy.context.scene.collection.objects.link(ob)
    bm = bmesh.new()
    bm.from_mesh(ob.data)
    bm.faces.ensure_lookup_table()
    extra = edit(bm)
    bm.to_mesh(ob.data)
    bm.free()
    for me in extra:
        tmp = bpy.data.objects.new("tmp", me)
        bpy.context.scene.collection.objects.link(tmp)
        bpy.ops.object.select_all(action="DESELECT")
        tmp.select_set(True)
        ob.select_set(True)
        bpy.context.view_layer.objects.active = ob
        bpy.ops.object.join()
    bpy.ops.object.select_all(action="DESELECT")
    ob.select_set(True)
    bpy.context.view_layer.objects.active = ob
    bpy.ops.export_scene.fbx(
        filepath=f"{OUT}/{name}.fbx", use_selection=True, object_types={"MESH"},
        apply_unit_scale=True, apply_scale_options="FBX_SCALE_NONE", mesh_smooth_type="FACE",
        axis_forward="-Z", axis_up="Y", use_mesh_modifiers=True, path_mode="STRIP")
    print("FACEMASK", name, "faces", len(ob.data.polygons))


def open_mask(bm):
    ps = parts(bm)
    gone = [p for p in ps if is_short_vertical(p)]
    print("OPEN: removing", len(gone), "short verticals")
    bmesh.ops.delete(bm, geom=list({f for p in gone for f in p[0]}), context="FACES")
    return []


def cage(bm):
    ps = parts(bm)
    uv_layer = bm.loops.layers.uv.active
    uv = next(iter(ps[0][0])).loops[0][uv_layer].uv.copy()
    # the horizontal bars, top to bottom, by their height at the middle
    across = [p for p in ps if (p[2].x - p[1].x) > 0.1 or (abs(p[1].x + p[2].x) < 0.01 and (p[2].x - p[1].x) > 0.08)]
    verts = [p for p in ps if is_short_vertical(p)]
    # only the front bars (not the chin cup behind them, not the clips above the brow bar)
    front = lambda c: c is not None and c.y < -0.17 and c.z < 0.07
    centre = sorted([c for c in (section(bm, p[0], 0.0) for p in across) if front(c)], key=lambda c: -c.z)
    # the brow bar: the highest crossing at the middle, then the bars below it, the chin cup last
    print("CAGE: centre sections", [tuple(round(x, 3) for x in c) for c in centre])
    bars = [bar(centre, uv)]
    for p in verts:
        x = (p[1].x + p[2].x) / 2
        cuts = sorted([c for c in (section(bm, q[0], x, 0.005) for q in across) if front(c)], key=lambda c: -c.z)
        top = [c for c in cuts if c.z > p[2].z - 0.015]
        if len(top) >= 2:
            print("CAGE: vertical at x", round(x, 3), "up through", [tuple(round(a, 3) for a in c) for c in top])
            bars.append(bar(top, uv))
    return bars


variant("SM_FootballHelmet_Open", open_mask)
variant("SM_FootballHelmet_Cage", cage)
print("FACEMASKS_DONE")
