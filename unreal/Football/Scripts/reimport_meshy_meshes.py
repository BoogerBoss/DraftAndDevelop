"""Re-import only the Meshy bodies' meshes (Direction B, after art/player_meshy/subdivide_body.py), keeping each body's
material instance, skeleton and physics asset.

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Env MESHY_BODIES (default "WR,RB,LB"). import_meshy_bodies.py would remake the material instances (and lose TrimTex).
"""
import os
import unreal

at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
manny = unreal.load_asset("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple")
for TAG in [b.strip().upper() for b in os.environ.get("MESHY_BODIES", "WR,RB,LB").split(",") if b.strip()]:
    mi = unreal.load_asset(f"/Game/Art/MeshyPlayer/Materials/MI_Player_{TAG}")
    ui = unreal.FbxImportUI()
    ui.import_mesh, ui.import_as_skeletal, ui.import_animations = True, True, False
    ui.import_materials, ui.import_textures = False, False
    ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
    ui.skeleton = manny.get_editor_property("skeleton")
    ui.skeletal_mesh_import_data.set_editor_property("convert_scene", True)
    ui.skeletal_mesh_import_data.set_editor_property("import_morph_targets", False)
    t = unreal.AssetImportTask()
    t.filename = f"E:/football/art/player_meshy/fbx/SKM_Meshy{TAG}.fbx"
    t.destination_path, t.destination_name = "/Game/Art/MeshyPlayer", f"SKM_Meshy{TAG}"
    t.automated, t.replace_existing, t.save, t.options = True, True, False, ui
    at.import_asset_tasks([t])
    mesh = unreal.load_asset(f"/Game/Art/MeshyPlayer/SKM_Meshy{TAG}")
    slots = list(mesh.get_editor_property("materials"))
    for s in slots:
        s.set_editor_property("material_interface", mi)
    mesh.set_editor_property("materials", slots)
    mesh.set_editor_property("physics_asset", manny.get_editor_property("physics_asset"))
    eal.save_loaded_asset(mesh)
    unreal.log(f"MESHY_MESHES: SKM_Meshy{TAG} re-imported, MI_Player_{TAG} kept")
