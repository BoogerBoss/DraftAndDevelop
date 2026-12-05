"""Import the Meshy jersey-and-pads shell (art/player_meshy/cut_jersey.py) onto the UE5 mannequin skeleton, for the
MetaHuman test: the shell rides a MetaHuman body by leader pose (same bone names).

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Needs import_meshy_player.py run first (the team material instances). Writes /Game/Art/MeshyPlayer/SKM_MeshyJersey.
"""
import unreal

ART = "E:/football/art/player_meshy"
DST = "/Game/Art/MeshyPlayer"
eal = unreal.EditorAssetLibrary

manny = unreal.load_asset("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple")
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

t = unreal.AssetImportTask()
t.filename = f"{ART}/fbx/SKM_MeshyJersey.fbx"
t.destination_path = DST
t.destination_name = "SKM_MeshyJersey"
t.automated = True
t.replace_existing = True
t.save = False
t.options = ui
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
mesh = next(o for o in (eal.load_asset(p) for p in t.imported_object_paths) if isinstance(o, unreal.SkeletalMesh))
mi = unreal.load_asset(f"{DST}/Materials/MI_Player_CrimsonGold")
slots = list(mesh.get_editor_property("materials"))
for s in slots:
    s.set_editor_property("material_interface", mi)
mesh.set_editor_property("materials", slots)
eal.save_loaded_asset(mesh)
b = mesh.get_bounds()
unreal.log(f"JERSEY_IMPORT: {mesh.get_path_name()} slots {len(slots)} bounds_cm "
           f"{b.box_extent.x * 2:.1f} {b.box_extent.y * 2:.1f} {b.box_extent.z * 2:.1f}")
unreal.log("JERSEY_IMPORT: DONE")
