"""Import the Meshy player (art/player_meshy) and build its team-colour material.

Masks first (Blender, from the repo root):
  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/make_team_masks.py -- <abs source basecolor.png> <abs art/player_meshy/textures>
Then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Safe to re-run: existing assets are replaced.

M_PlayerTeam (all linear colour):
  tint  = (Mask.R * Primary + Mask.G * Secondary) * Shade * 2
  final = BaseColor * (1 - Mask.R - Mask.G) * lerp(1, SkinTint, Mask.B) + tint
Mask.R = the navy parts of the paint (jersey, socks, gloves, helmet shell), Mask.G = the white/grey parts (pants,
numbers, stripes, facemask), Mask.B = skin. One MI per team sets Primary / Secondary (and SkinTint per player).
"""
import unreal

ART = "D:/football/art/player_meshy"
DST = "/Game/Art/MeshyPlayer"
TEX_DST = DST + "/Textures"
MAT_DST = DST + "/Materials"

at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
TC = unreal.TextureCompressionSettings
ST = unreal.MaterialSamplerType


def log(*a):
    unreal.log("MESHY_IMPORT: " + " ".join(str(x) for x in a))


def import_task(path, dest, name=None, options=None):
    t = unreal.AssetImportTask()
    t.filename = path
    t.destination_path = dest
    if name:
        t.destination_name = name
    t.automated = True
    t.replace_existing = True
    t.save = False
    if options:
        t.options = options
    at.import_asset_tasks([t])
    return [eal.load_asset(p) for p in t.imported_object_paths]


# --- textures -------------------------------------------------------------
tex = {}
for key, path, name, srgb, comp, flip in [
    ("base", f"{ART}/source/meshy_player_basecolor.png", "T_Player_BaseColor", True, TC.TC_DEFAULT, False),
    ("normal", f"{ART}/source/meshy_player_normal.png", "T_Player_N", False, TC.TC_NORMALMAP, True),  # OpenGL map
    ("rough", f"{ART}/source/meshy_player_roughness.png", "T_Player_Roughness", False, TC.TC_MASKS, False),
    ("metal", f"{ART}/source/meshy_player_metallic.png", "T_Player_Metallic", False, TC.TC_MASKS, False),
    ("mask", f"{ART}/textures/T_Player_Mask.png", "T_Player_Mask", False, TC.TC_BC7, False),
    ("shade", f"{ART}/textures/T_Player_Shade.png", "T_Player_Shade", False, TC.TC_GRAYSCALE, False),
]:
    objs = import_task(path, TEX_DST, name)
    t = next(o for o in objs if isinstance(o, unreal.Texture2D))
    t.set_editor_property("srgb", srgb)
    t.set_editor_property("compression_settings", comp)
    if flip:
        t.set_editor_property("flip_green_channel", True)
    if key == "normal":
        t.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_CHARACTER_NORMAL_MAP)
    elif key in ("base",):
        t.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_CHARACTER)
    else:
        t.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_CHARACTER_SPECULAR)
    eal.save_loaded_asset(t)
    tex[key] = t
    log("texture", t.get_path_name())

# --- mesh (own skeleton for now; re-skinning onto the UE5 mannequin is a later step) -------------------
ui = unreal.FbxImportUI()
ui.import_mesh = True
ui.import_as_skeletal = True
ui.import_animations = True
ui.import_materials = False
ui.import_textures = False
ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
ui.skeletal_mesh_import_data.set_editor_property("convert_scene", True)
ui.skeletal_mesh_import_data.set_editor_property("import_morph_targets", False)
ui.anim_sequence_import_data.set_editor_property("use_default_sample_rate", False)
ui.anim_sequence_import_data.set_editor_property("custom_sample_rate", 60)
objs = import_task(f"{ART}/source/meshy_player.fbx", DST, "SK_MeshyPlayer", ui)
mesh = next(o for o in objs if isinstance(o, unreal.SkeletalMesh))
log("imported", [(o.get_name(), o.get_class().get_name()) for o in objs])

# --- master material ------------------------------------------------------
mat_path = f"{MAT_DST}/M_PlayerTeam"
if eal.does_asset_exist(mat_path):
    eal.delete_asset(mat_path)
mat = at.create_asset("M_PlayerTeam", MAT_DST, unreal.Material, unreal.MaterialFactoryNew())
mat.set_editor_property("used_with_skeletal_mesh", True)


def node(cls, x, y):
    return mel.create_material_expression(mat, cls, x, y)


def tex_param(key, pname, stype, x, y):
    n = node(unreal.MaterialExpressionTextureSampleParameter2D, x, y)
    n.set_editor_property("texture", tex[key])
    n.set_editor_property("sampler_type", stype)
    n.set_editor_property("parameter_name", pname)
    return n


def colour_param(pname, c, x, y):
    n = node(unreal.MaterialExpressionVectorParameter, x, y)
    n.set_editor_property("parameter_name", pname)
    n.set_editor_property("default_value", unreal.LinearColor(*c, 1))
    return n


def op(cls, a, b, x, y, a_out="", b_out=""):
    n = node(cls, x, y)
    mel.connect_material_expressions(a, a_out, n, "A")
    mel.connect_material_expressions(b, b_out, n, "B")
    return n


base = tex_param("base", "BaseColorTex", ST.SAMPLERTYPE_COLOR, -1600, -700)
mask = tex_param("mask", "MaskTex", ST.SAMPLERTYPE_LINEAR_COLOR, -1600, -300)
shade = tex_param("shade", "ShadeTex", ST.SAMPLERTYPE_LINEAR_GRAYSCALE, -1600, 100)
nrm = tex_param("normal", "NormalTex", ST.SAMPLERTYPE_NORMAL, -1600, 400)
rough = tex_param("rough", "RoughnessTex", ST.SAMPLERTYPE_MASKS, -1600, 700)
metal = tex_param("metal", "MetallicTex", ST.SAMPLERTYPE_MASKS, -1600, 1000)
# Defaults = the original paint's navy and white, so the parent material looks like the source model.
primary = colour_param("Primary", (0.0016, 0.0060, 0.0200), -1200, -1000)
secondary = colour_param("Secondary", (0.50, 0.50, 0.50), -1200, -850)
skin = colour_param("SkinTint", (1.0, 1.0, 1.0), -1200, -550)

tint_p = op(unreal.MaterialExpressionMultiply, primary, mask, -900, -950, "", "R")
tint_s = op(unreal.MaterialExpressionMultiply, secondary, mask, -900, -800, "", "G")
tint = op(unreal.MaterialExpressionAdd, tint_p, tint_s, -700, -900)
shade2 = node(unreal.MaterialExpressionMultiply, -900, 100)
mel.connect_material_expressions(shade, "R", shade2, "A")
shade2.set_editor_property("const_b", 2.0)
tint = op(unreal.MaterialExpressionMultiply, tint, shade2, -500, -900)

keep = node(unreal.MaterialExpressionOneMinus, -900, -350)
mel.connect_material_expressions(mask, "R", keep, "")
keep = op(unreal.MaterialExpressionSubtract, keep, mask, -750, -350, "", "G")
skin_l = node(unreal.MaterialExpressionLinearInterpolate, -900, -550)
skin_l.set_editor_property("const_a", 1.0)
mel.connect_material_expressions(skin, "", skin_l, "B")
mel.connect_material_expressions(mask, "B", skin_l, "Alpha")
kept = op(unreal.MaterialExpressionMultiply, base, keep, -550, -500, "RGB", "")
kept = op(unreal.MaterialExpressionMultiply, kept, skin_l, -400, -500)
final = op(unreal.MaterialExpressionAdd, kept, tint, -250, -700)

mel.connect_material_property(final, "", unreal.MaterialProperty.MP_BASE_COLOR)
mel.connect_material_property(nrm, "RGB", unreal.MaterialProperty.MP_NORMAL)
mel.connect_material_property(rough, "R", unreal.MaterialProperty.MP_ROUGHNESS)
mel.connect_material_property(metal, "R", unreal.MaterialProperty.MP_METALLIC)
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("material", mat.get_path_name())

# --- team instances (linear colours; same teams as art/player_meshy/preview_teams.py) --------------
TEAMS = [
    ("MI_Player_Navy", (0.0016, 0.0060, 0.0200), (0.50, 0.50, 0.50), (1.0, 1.0, 1.0)),
    ("MI_Player_CrimsonGold", (0.42, 0.010, 0.020), (0.80, 0.52, 0.10), (1.0, 1.0, 1.0)),
    ("MI_Player_GreenWhite", (0.010, 0.11, 0.035), (0.80, 0.80, 0.80), (0.55, 0.45, 0.38)),
    ("MI_Player_OrangeAway", (0.80, 0.80, 0.80), (0.90, 0.22, 0.02), (1.0, 1.0, 1.0)),
]
mis = {}
for name, p, s, k in TEAMS:
    path = f"{MAT_DST}/{name}"
    if eal.does_asset_exist(path):
        eal.delete_asset(path)
    mi = at.create_asset(name, MAT_DST, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    mel.set_material_instance_parent(mi, mat)
    mel.set_material_instance_vector_parameter_value(mi, "Primary", unreal.LinearColor(*p, 1))
    mel.set_material_instance_vector_parameter_value(mi, "Secondary", unreal.LinearColor(*s, 1))
    mel.set_material_instance_vector_parameter_value(mi, "SkinTint", unreal.LinearColor(*k, 1))
    mel.update_material_instance(mi)
    eal.save_loaded_asset(mi)
    mis[name] = mi
    log("instance", mi.get_path_name())

# --- the mesh wears the crimson/gold team by default ----------------------
slots = list(mesh.get_editor_property("materials"))
for s in slots:
    s.set_editor_property("material_interface", mis["MI_Player_CrimsonGold"])
mesh.set_editor_property("materials", slots)
eal.save_loaded_asset(mesh)
for o in objs:
    eal.save_loaded_asset(o)

skel = mesh.get_editor_property("skeleton")
b = mesh.get_bounds()
log("mesh", mesh.get_path_name(), "skeleton", skel.get_path_name() if skel else None,
    "slots", len(slots), "bounds_cm", round(b.box_extent.x * 2, 1), round(b.box_extent.y * 2, 1),
    round(b.box_extent.z * 2, 1))

# --- the same body on the UE5 mannequin skeleton (art/player_meshy/reskin_to_mannequin.py): plays every clip --------
MANNY = "/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple"
manny = unreal.load_asset(MANNY)
ui = unreal.FbxImportUI()
ui.import_mesh = True
ui.import_as_skeletal = True
ui.import_animations = False
ui.import_materials = False
ui.import_textures = False
ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
ui.skeleton = manny.get_editor_property("skeleton")
ui.skeletal_mesh_import_data.set_editor_property("convert_scene", True)
ui.skeletal_mesh_import_data.set_editor_property("import_morph_targets", False)
objs = import_task(f"{ART}/fbx/SKM_MeshyPlayer.fbx", DST, "SKM_MeshyPlayer", ui)
body = next(o for o in objs if isinstance(o, unreal.SkeletalMesh))
slots = list(body.get_editor_property("materials"))
for s in slots:
    s.set_editor_property("material_interface", mis["MI_Player_CrimsonGold"])
body.set_editor_property("materials", slots)
body.set_editor_property("physics_asset", manny.get_editor_property("physics_asset"))   # upper-body physics
eal.save_loaded_asset(body)
b = body.get_bounds()
log("body", body.get_path_name(), "skeleton", body.get_editor_property("skeleton").get_path_name(),
    "physics", body.get_editor_property("physics_asset").get_path_name(), "imported", [o.get_name() for o in objs],
    "bounds_cm", round(b.box_extent.x * 2, 1), round(b.box_extent.y * 2, 1), round(b.box_extent.z * 2, 1))
log("DONE")
