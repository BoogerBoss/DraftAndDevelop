# Exports the UE5 mannequin's idle clip (its skeleton comes with it; exporting SKM_Manny_Simple itself crashes the
# exporter headless) to FBX, for keying new clips in Blender
# (art/qb/make_qb_anims.py). Headless: UnrealEditor-Cmd <uproject> -run=pythonscript -script=<this>
import unreal

OUT = "E:/football/art/qb/source"

def export(asset_path, filename):
    asset = unreal.load_asset(asset_path)
    task = unreal.AssetExportTask()
    task.object = asset
    task.filename = OUT + "/" + filename
    task.automated = True
    task.prompt = False
    task.replace_identical = True
    opts = unreal.FbxExportOption()
    opts.ascii = False
    opts.export_morph_targets = False
    opts.level_of_detail = False
    opts.collision = False
    opts.export_preview_mesh = False
    task.options = opts
    ok = unreal.Exporter.run_asset_export_task(task)
    unreal.log("Football export %s -> %s: %s" % (asset_path, task.filename, ok))

#export("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple", "SKM_Manny_Simple.fbx")
export("/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle.MM_Idle", "MM_Idle.fbx")
