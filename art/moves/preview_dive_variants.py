# A look at the diving-tackle variants beside the source dive, on the game's player body (art/player_meshy's LB), as
# filmstrips: a row a dive, a column a moment of it (0.2 s before the launch, the launch, mid-flight, the chest down,
# 0.4 s into the slide; each dive's own times). Headless:
#
#   D:\Blender-5.3.1\blender.exe -b --factory-startup -P art/moves/preview_dive_variants.py -- <out dir> [--view side|top]
#
# Out: <out dir>/dives_<view>_a.png (the source and variants 1-5) and _b.png (the source and 6-10). Side: the dive's
# angle, height and reach; top: its direction (the across and lunge dives) and the twist. Grey: the source; orange: a
# variant; blue: a mirrored one (off the other foot).
import json
import os
import sys

import bpy
from mathutils import Vector

HERE = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[sys.argv.index("--") + 1:]
OUT = os.path.abspath(args[0])
VIEW = args[args.index("--view") + 1] if "--view" in args else "side"
BODY = os.path.normpath(os.path.join(HERE, "..", "player_meshy", "fbx", "SKM_MeshyLB.fbx"))
FPS = 60
AT = 200                                          # the one frame rendered: each copy's clip is shifted to its moment
os.makedirs(OUT, exist_ok=True)

info = json.load(open(os.path.join(HERE, "dive_variants", "dive_variants.json"), encoding="utf-8"))
src = json.load(open(os.path.join(HERE, "dive_variants", "source.json"), encoding="utf-8"))
SOURCE = {"name": "Source", "path": os.path.join(HERE, src["source"]), "launch": src["launch"], "chestDown": src["chestDown"], "mirror": False}
DIVES = [SOURCE] + [dict(d, path=os.path.join(HERE, "dive_variants", "fbx", os.path.basename(d["fbx"]))) for d in info]
MOMENTS = [("-0.2 s", lambda d: d["launch"] - 0.2), ("launch", lambda d: d["launch"]),
           ("flight", lambda d: (d["launch"] + d["chestDown"]) / 2), ("chest down", lambda d: d["chestDown"]),
           ("slide", lambda d: d["chestDown"] + 0.4)]
# the screen's right and up on the world, and the cell size along them (a dive lies about 2.3 m along -Y)
if VIEW == "side":
    RIGHT, UP, CW, RH, LOOK = Vector((0, 1, 0)), Vector((0, 0, 1)), 2.9, 2.2, Vector((1, 0, 0.12))
else:
    RIGHT, UP, CW, RH, LOOK = Vector((1, 0, 0)), Vector((0, 1, 0)), 2.2, 3.0, Vector((0, 0, 1))


def imported(path):
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=path, automatic_bone_orientation=False)
    return [o for o in bpy.data.objects if o not in before]


def colour(d):
    return (0.72, 0.72, 0.75, 1) if d["name"] == "Source" else (0.2, 0.42, 0.8, 1) if d["mirror"] else (0.85, 0.42, 0.16, 1)


def label(text, at, size, scn):
    c = bpy.data.curves.new("lab", "FONT")
    c.body = text
    c.size = size
    o = bpy.data.objects.new("lab", c)
    scn.collection.objects.link(o)
    o.location = at
    o.color = (0.05, 0.05, 0.05, 1)
    o.visible_shadow = False
    return o


def sheet(dives, png):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scn = bpy.context.scene
    scn.render.fps = FPS
    labels = []
    for r, d in enumerate(dives):
        for c, (mname, when) in enumerate(MOMENTS):
            cell = RIGHT * (c * CW) - UP * (r * RH)
            drv = next(o for o in imported(d["path"]) if o.type == "ARMATURE")
            holder = bpy.data.objects.new("cell", None)      # the clip keys the armature object's own place: a parent moves it
            scn.collection.objects.link(holder)
            holder.location = cell
            drv.parent = holder
            act = drv.animation_data.action
            drv.animation_data.action = None
            strip = drv.animation_data.nla_tracks.new().strips.new(d["name"], int(round(AT - when(d) * FPS)), act)
            strip.extrapolation = "HOLD"
            drv.hide_render = True
            objs = imported(BODY)
            arm = next(o for o in objs if o.type == "ARMATURE")
            arm.location = cell
            for pb in arm.pose.bones:
                if pb.name in drv.pose.bones:
                    k = pb.constraints.new("COPY_TRANSFORMS")
                    k.target, k.subtarget = drv, pb.name
            for o in objs:
                if o.type == "MESH":
                    o.color = colour(d)
            if VIEW == "side":                                # a strip of ground under each row
                bpy.ops.mesh.primitive_plane_add(size=1, location=cell + Vector((-0.6, 0, -0.01)))
                g = bpy.context.object
                g.scale = (1.6, CW, 1)
                g.color = (0.45, 0.58, 0.4, 1)
            if r == 0:
                labels.append(label(mname, cell + UP * 1.75 - RIGHT * 0.6, 0.3, scn))
        labels.append(label(d["name"].replace("_", " "), RIGHT * (-1.9 - (0.4 if VIEW == "side" else 0.6)) - UP * (r * RH - 0.6), 0.26, scn))
    if VIEW == "top":
        bpy.ops.mesh.primitive_plane_add(size=200, location=(0, 0, -0.01))
        bpy.context.object.color = (0.45, 0.58, 0.4, 1)
    rows, cols = len(dives), len(MOMENTS)
    centre = RIGHT * ((cols - 1) * CW / 2 - 0.9) - UP * ((rows - 1) * RH / 2 - 0.5) + Vector((0, 0, 0.5 if VIEW == "side" else 0))
    cam = bpy.data.objects.new("cam", bpy.data.cameras.new("cam"))
    scn.collection.objects.link(cam)
    cam.data.type = "ORTHO"
    w, h = cols * CW + 2.6, rows * RH + 1.2
    cam.data.ortho_scale = max(w, h)
    cam.location = centre + LOOK.normalized() * 40
    cam.rotation_euler = (centre - cam.location).to_track_quat("-Z", "Y").to_euler()
    if VIEW == "top":
        cam.rotation_euler = (0, 0, 0)
    scn.camera = cam
    for o in labels:
        o.rotation_euler = cam.rotation_euler
    scn.render.engine = "BLENDER_WORKBENCH"
    scn.display.shading.color_type = "OBJECT"
    scn.display.shading.light = "STUDIO"
    scn.display.shading.show_shadows = VIEW == "top"
    scn.display.shading.show_cavity = True
    scn.render.resolution_x = 1800
    scn.render.resolution_y = int(1800 * h / w) if w >= h else 1800
    if h > w:
        scn.render.resolution_x = int(1800 * w / h)
    scn.render.image_settings.file_format = "PNG"
    scn.frame_set(AT)
    scn.render.filepath = png
    bpy.ops.render.render(write_still=True)
    print("PREVIEW", png)


sheet(DIVES[:6], os.path.join(OUT, "dives_%s_a.png" % VIEW))
sheet(DIVES[:1] + DIVES[6:], os.path.join(OUT, "dives_%s_b.png" % VIEW))
