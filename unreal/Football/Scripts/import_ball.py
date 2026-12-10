"""Import the regulation football (art/ball/make_ball.py) and its materials.

Run headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Writes /Game/Art/Ball: SM_Football, T_Football_BaseColor, T_Football_Normal, M_Football (leather), M_FootballLaces.
Safe to re-run: existing assets are replaced. Logs the mesh's size in inches (11 1/8 long, 6.7 wide expected).
"""
import unreal

SRC = r"D:/football/art/ball"
DST = "/Game/Art/Ball"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
ST = unreal.MaterialSamplerType
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("BALL_IMPORT: " + " ".join(str(x) for x in a))


def import_file(path, name=None, options=None):
    t = unreal.AssetImportTask()
    t.filename = path
    t.destination_path = DST
    if name:
        t.destination_name = name
    t.automated = True
    t.replace_existing = True
    t.save = False
    if options:
        t.options = options
    at.import_asset_tasks([t])
    return [eal.load_asset(p) for p in t.imported_object_paths]


tex = {}
for key, name, srgb, comp in (("base", "T_Football_BaseColor", True, unreal.TextureCompressionSettings.TC_DEFAULT),
                              ("normal", "T_Football_Normal", False, unreal.TextureCompressionSettings.TC_NORMALMAP)):
    t = next(o for o in import_file(f"{SRC}/{name}.png", name) if isinstance(o, unreal.Texture2D))
    t.set_editor_property("srgb", srgb)
    t.set_editor_property("compression_settings", comp)
    if key == "normal":
        t.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_WORLD_NORMAL_MAP)
    eal.save_loaded_asset(t)
    tex[key] = t
    log("texture", t.get_path_name())

opts = unreal.FbxImportUI()
opts.import_mesh = True
opts.import_materials = False
opts.import_textures = False
opts.import_as_skeletal = False
opts.static_mesh_import_data.combine_meshes = True
opts.static_mesh_import_data.auto_generate_collision = False
mesh = next(o for o in import_file(f"{SRC}/SM_Football.fbx", "SM_Football", opts) if isinstance(o, unreal.StaticMesh))


def material(name):
    path = f"{DST}/{name}"
    if eal.does_asset_exist(path):
        eal.delete_asset(path)
    return at.create_asset(name, DST, unreal.Material, unreal.MaterialFactoryNew())


leather = material("M_Football")
b = mel.create_material_expression(leather, unreal.MaterialExpressionTextureSample, -500, -200)
b.set_editor_property("texture", tex["base"])
mel.connect_material_property(b, "RGB", MP.MP_BASE_COLOR)
n = mel.create_material_expression(leather, unreal.MaterialExpressionTextureSample, -500, 150)
n.set_editor_property("texture", tex["normal"])
n.set_editor_property("sampler_type", ST.SAMPLERTYPE_NORMAL)
mel.connect_material_property(n, "RGB", MP.MP_NORMAL)
r = mel.create_material_expression(leather, unreal.MaterialExpressionConstant, -300, 450)
r.set_editor_property("r", 0.62)
mel.connect_material_property(r, "", MP.MP_ROUGHNESS)
mel.recompile_material(leather)
eal.save_loaded_asset(leather)

laces = material("M_FootballLaces")
c = mel.create_material_expression(laces, unreal.MaterialExpressionConstant3Vector, -400, -100)
c.set_editor_property("constant", unreal.LinearColor(0.82, 0.82, 0.8, 1))
mel.connect_material_property(c, "", MP.MP_BASE_COLOR)
r2 = mel.create_material_expression(laces, unreal.MaterialExpressionConstant, -300, 150)
r2.set_editor_property("r", 0.75)
mel.connect_material_property(r2, "", MP.MP_ROUGHNESS)
mel.recompile_material(laces)
eal.save_loaded_asset(laces)

# slots by the Blender material names (M_FootballLeather, M_FootballLaces)
mats = mesh.get_editor_property("static_materials")
for i, sm in enumerate(mats):
    slot = str(sm.get_editor_property("material_slot_name"))
    mesh.set_material(i, laces if "Lace" in slot else leather)
    log("slot", i, slot, "->", "laces" if "Lace" in slot else "leather")
eal.save_loaded_asset(mesh)
box = mesh.get_bounding_box()
size = [(box.max.x - box.min.x) / 2.54, (box.max.y - box.min.y) / 2.54, (box.max.z - box.min.z) / 2.54]
log("mesh", mesh.get_path_name(), "size in inches (x, y, z): %.2f %.2f %.2f" % tuple(size))
log("DONE")
