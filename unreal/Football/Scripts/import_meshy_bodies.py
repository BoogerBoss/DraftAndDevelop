"""Import Meshy's per-size bodies (2026-12-07: WR and RB) on the mannequin skeleton, each with its own team material.

Before this (Blender, from the repo root), for each body:
  reskin_to_mannequin.py -- <abs art/player_meshy> <body>    -> art/player_meshy/fbx/SKM_Meshy<BODY>.fbx
  make_blank_masks.py -- <abs art/player_meshy> <body>       -> art/player_meshy/textures/T_<BODY>_Mask / _Shade
and import_meshy_player.py once (it makes M_PlayerTeam). Then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Env MESHY_BODIES (default "wr,rb,lb"). Writes /Game/Art/MeshyPlayer/SKM_Meshy<BODY>, Materials/MI_Player_<BODY> (M_PlayerTeam
with this body's textures, crimson and gold until the game sets the team) and Textures/T_<BODY>_*. Safe to re-run.
"""
import os
import unreal

ART = "D:/football/art/player_meshy"
DST = "/Game/Art/MeshyPlayer"
TEX_DST = DST + "/Textures"
MAT_DST = DST + "/Materials"
BODIES = [b.strip().lower() for b in os.environ.get("MESHY_BODIES", "wr,rb,lb").split(",") if b.strip()]

at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
TC = unreal.TextureCompressionSettings
TG = unreal.TextureGroup


def log(*a):
    unreal.log("MESHY_BODIES: " + " ".join(str(x) for x in a))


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


team = unreal.load_asset(f"{MAT_DST}/M_PlayerTeam")
manny = unreal.load_asset("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple")
assert team and manny, "run import_meshy_player.py first"

for body in BODIES:
    TAG = body.upper()
    tex = {}
    for param, path, name, srgb, comp, group, flip in [
        ("BaseColorTex", f"{ART}/source/meshy_{body}_rigged_basecolor.png", f"T_{TAG}_BaseColor", True, TC.TC_DEFAULT,
         TG.TEXTUREGROUP_CHARACTER, False),
        ("NormalTex", f"{ART}/source/meshy_{body}_rigged_normal.png", f"T_{TAG}_N", False, TC.TC_NORMALMAP,
         TG.TEXTUREGROUP_CHARACTER_NORMAL_MAP, True),   # OpenGL map, as the first player's
        ("RoughnessTex", f"{ART}/source/meshy_{body}_rigged_roughness.png", f"T_{TAG}_Roughness", False, TC.TC_MASKS,
         TG.TEXTUREGROUP_CHARACTER_SPECULAR, False),
        ("MetallicTex", f"{ART}/source/meshy_{body}_rigged_metallic.png", f"T_{TAG}_Metallic", False, TC.TC_MASKS,
         TG.TEXTUREGROUP_CHARACTER_SPECULAR, False),
        ("MaskTex", f"{ART}/textures/T_{TAG}_Mask.png", f"T_{TAG}_Mask", False, TC.TC_BC7,
         TG.TEXTUREGROUP_CHARACTER_SPECULAR, False),
        ("ShadeTex", f"{ART}/textures/T_{TAG}_Shade.png", f"T_{TAG}_Shade", False, TC.TC_GRAYSCALE,
         TG.TEXTUREGROUP_CHARACTER_SPECULAR, False),
    ]:
        t = next(o for o in import_task(path, TEX_DST, name) if isinstance(o, unreal.Texture2D))
        t.set_editor_property("srgb", srgb)
        t.set_editor_property("compression_settings", comp)
        t.set_editor_property("lod_group", group)
        if flip:
            t.set_editor_property("flip_green_channel", True)
        eal.save_loaded_asset(t)
        tex[param] = t

    mi_path = f"{MAT_DST}/MI_Player_{TAG}"
    if eal.does_asset_exist(mi_path):
        eal.delete_asset(mi_path)
    mi = at.create_asset(f"MI_Player_{TAG}", MAT_DST, unreal.MaterialInstanceConstant,
                         unreal.MaterialInstanceConstantFactoryNew())
    mel.set_material_instance_parent(mi, team)
    for param, t in tex.items():
        mel.set_material_instance_texture_parameter_value(mi, param, t)
    mel.set_material_instance_vector_parameter_value(mi, "Primary", unreal.LinearColor(0.42, 0.010, 0.020, 1))
    mel.set_material_instance_vector_parameter_value(mi, "Secondary", unreal.LinearColor(0.80, 0.52, 0.10, 1))
    mel.set_material_instance_vector_parameter_value(mi, "SkinTint", unreal.LinearColor(1, 1, 1, 1))
    mel.update_material_instance(mi)
    eal.save_loaded_asset(mi)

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
    objs = import_task(f"{ART}/fbx/SKM_Meshy{TAG}.fbx", DST, f"SKM_Meshy{TAG}", ui)
    mesh = next(o for o in objs if isinstance(o, unreal.SkeletalMesh))
    slots = list(mesh.get_editor_property("materials"))
    for s in slots:
        s.set_editor_property("material_interface", mi)
    mesh.set_editor_property("materials", slots)
    mesh.set_editor_property("physics_asset", manny.get_editor_property("physics_asset"))
    eal.save_loaded_asset(mesh)
    b = mesh.get_bounds()
    log(TAG, mesh.get_path_name(), "skeleton", mesh.get_editor_property("skeleton").get_path_name(), "slots", len(slots),
        "height in %.1f" % (b.box_extent.z * 2 / 2.54), "imported", [o.get_name() for o in objs])
log("DONE")
