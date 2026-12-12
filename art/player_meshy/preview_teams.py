"""Renders the Meshy player in the original paint and in team colours, side by side, through the same maths as
the Unreal material M_PlayerTeam (see make_team_masks.py).

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/preview_teams.py -- <art/player_meshy abs path> <out.png>
"""
import bpy, sys, os, math
import numpy as np

argv = sys.argv[sys.argv.index("--") + 1:]
root, out = argv[0], argv[1]
tex = os.path.join(root, "textures")
src = os.path.join(root, "source")

# name, primary, secondary, skin tint (linear RGB)
TEAMS = [
    ("original", None, None, None),
    ("crimson/gold", (0.42, 0.010, 0.020), (0.80, 0.52, 0.10), (1.0, 1.0, 1.0)),
    ("green/white", (0.010, 0.11, 0.035), (0.80, 0.80, 0.80), (0.55, 0.45, 0.38)),
    ("white/orange (away)", (0.80, 0.80, 0.80), (0.90, 0.22, 0.02), (1.0, 1.0, 1.0)),
]

bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=os.path.join(src, "meshy_player.fbx"))
body = next(o for o in bpy.data.objects if o.type == "MESH")
sc = bpy.context.scene
sc.render.engine = "BLENDER_EEVEE"
sc.render.resolution_x, sc.render.resolution_y = 520, 820
sc.render.film_transparent = False
world = bpy.data.worlds.new("w")
sc.world = world
world.use_nodes = True
world.node_tree.nodes["Background"].inputs[0].default_value = (0.35, 0.37, 0.4, 1)
world.node_tree.nodes["Background"].inputs[1].default_value = 1.2
sun = bpy.data.objects.new("sun", bpy.data.lights.new("sun", "SUN"))
sc.collection.objects.link(sun)
sun.rotation_euler = (0.8, 0.15, 0.6)
sun.data.energy = 3.5
cam = bpy.data.objects.new("cam", bpy.data.cameras.new("cam"))
sc.collection.objects.link(cam)
sc.camera = cam
a = math.radians(25)
cam.location = (3.4 * math.sin(a), -3.4 * math.cos(a), 1.0)
cam.rotation_euler = (math.radians(88), 0, a)
sc.frame_set(1)


def image(name, colour):
    im = bpy.data.images.load(os.path.join(tex if name.startswith("T_") else src, name + ".png"), check_existing=True)
    im.colorspace_settings.name = colour
    return im


mat = body.data.materials[0]
mat.use_nodes = True
nt = mat.node_tree
bsdf = next(n for n in nt.nodes if n.type == "BSDF_PRINCIPLED")
orig_link = next((l for l in nt.links if l.to_socket == bsdf.inputs["Base Color"]), None)
orig_socket = orig_link.from_socket if orig_link else None
if orig_socket is None:
    t = nt.nodes.new("ShaderNodeTexImage")
    t.image = image("meshy_player_basecolor", "sRGB")
    orig_socket = t.outputs["Color"]


def tex_node(name):
    n = nt.nodes.new("ShaderNodeTexImage")
    n.image = image(name, "Non-Color")
    return n


mask = tex_node("T_Player_Mask")
shade = tex_node("T_Player_Shade")
sep = nt.nodes.new("ShaderNodeSeparateColor")
nt.links.new(mask.outputs["Color"], sep.inputs[0])


def rgb(v):
    n = nt.nodes.new("ShaderNodeRGB")
    n.outputs[0].default_value = (*v, 1)
    return n


def mix(op, a_sock, b_sock):
    n = nt.nodes.new("ShaderNodeMix")
    n.data_type = "RGBA"
    n.blend_type = op
    n.inputs["Factor"].default_value = 1.0
    nt.links.new(a_sock, n.inputs[6])
    nt.links.new(b_sock, n.inputs[7])
    return n.outputs[2]


def scalar_to_col(sock):
    n = nt.nodes.new("ShaderNodeCombineColor")
    for i in range(3):
        nt.links.new(sock, n.inputs[i])
    return n.outputs[0]


def math_node(op, a_in, b_in):
    n = nt.nodes.new("ShaderNodeMath")
    n.operation = op
    for i, v in enumerate((a_in, b_in)):
        if isinstance(v, (int, float)):
            n.inputs[i].default_value = v
        else:
            nt.links.new(v, n.inputs[i])
    return n.outputs[0]


prim_c, sec_c, skin_c = rgb((1, 1, 1)), rgb((1, 1, 1)), rgb((1, 1, 1))
R, G, B = sep.outputs[0], sep.outputs[1], sep.outputs[2]
shade2 = math_node("MULTIPLY", shade.outputs["Color"], 2.0)
tint = mix("ADD", mix("MULTIPLY", prim_c.outputs[0], scalar_to_col(R)),
           mix("MULTIPLY", sec_c.outputs[0], scalar_to_col(G)))
tint = mix("MULTIPLY", tint, scalar_to_col(shade2))
keep = math_node("SUBTRACT", math_node("SUBTRACT", 1.0, R), G)
skinmix = nt.nodes.new("ShaderNodeMix")
skinmix.data_type = "RGBA"
nt.links.new(B, skinmix.inputs["Factor"])
skinmix.inputs[6].default_value = (1, 1, 1, 1)
nt.links.new(skin_c.outputs[0], skinmix.inputs[7])
kept = mix("MULTIPLY", mix("MULTIPLY", orig_socket, scalar_to_col(keep)), skinmix.outputs[2])
final = mix("ADD", kept, tint)

shots = []
for name, p, s, k in TEAMS:
    if p is None:
        nt.links.new(orig_socket, bsdf.inputs["Base Color"])
    else:
        nt.links.new(final, bsdf.inputs["Base Color"])
        prim_c.outputs[0].default_value = (*p, 1)
        sec_c.outputs[0].default_value = (*s, 1)
        skin_c.outputs[0].default_value = (*k, 1)
    path = out + f"_{len(shots)}.png"
    sc.render.filepath = path
    bpy.ops.render.render(write_still=True)
    shots.append(path)

# Side by side.
arrs = []
for p in shots:
    im = bpy.data.images.load(p)
    a_ = np.empty(im.size[0] * im.size[1] * 4, np.float32)
    im.pixels.foreach_get(a_)
    arrs.append(a_.reshape(im.size[1], im.size[0], 4))
strip = np.concatenate(arrs, 1)
res = bpy.data.images.new("strip", strip.shape[1], strip.shape[0], alpha=True)
res.pixels.foreach_set(strip.ravel())
res.filepath_raw = out
res.file_format = "PNG"
res.save()
for p in shots:
    os.remove(p)
print("wrote", out, [t[0] for t in TEAMS])
