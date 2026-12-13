# Imports the moves retargeted from Meshy (art/moves/fbx/Move_*.fbx, made by art/moves/retarget_meshy_clip.py; Rob
# 2026-12-08: the hurdle) onto the UE5 mannequin's skeleton into /Game/Animation/Moves, replacing what's there. Headless:
#   UnrealEditor-Cmd <uproject> -run=pythonscript -script=<this>
import glob
import os
import unreal

SRC = "E:/football/art/moves/fbx"
DEST = "/Game/Animation/Moves"
SKELETON = "/Game/Characters/Mannequins/Meshes/SK_Mannequin.SK_Mannequin"

skeleton = unreal.load_asset(SKELETON)
tasks = []
for path in sorted(glob.glob(os.path.join(SRC, "Move_*.fbx"))):
    ui = unreal.FbxImportUI()
    ui.import_mesh = False
    ui.import_as_skeletal = True
    ui.import_animations = True
    ui.import_materials = False
    ui.import_textures = False
    ui.skeleton = skeleton
    ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_ANIMATION
    ad = ui.anim_sequence_import_data
    for k, v in (("use_default_sample_rate", False), ("custom_sample_rate", 60), ("remove_redundant_keys", False),
                 ("import_bone_tracks", True), ("convert_scene", True)):
        try:
            ad.set_editor_property(k, v)
        except Exception as e:
            unreal.log_warning("Football moves import: no %s (%s)" % (k, e))
    t = unreal.AssetImportTask()
    t.filename = path
    t.destination_path = DEST
    t.destination_name = os.path.splitext(os.path.basename(path))[0]
    t.automated = True
    t.replace_existing = True
    t.save = True
    t.options = ui
    tasks.append(t)

unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
for t in tasks:
    for p in t.imported_object_paths:
        a = unreal.load_asset(p)
        if isinstance(a, unreal.AnimSequence):
            unreal.log("Football move clip: %s %.2f s" % (p, a.get_play_length()))
        else:
            unreal.log("Football moves import: %s (%s)" % (p, type(a).__name__))
