# Exports the four paired tackle clips (each pair: the tackler's half _A and the tackled man's half _V; the Game
# Animation Sample's, recorded together in one space) to FBX, for making variants in Blender
# (art/tackle/make_tackle_variants.py). Headless: UnrealEditor-Cmd <uproject> -run=pythonscript -script=<this>
import os
import unreal

OUT = "D:/football/art/tackle/source"
os.makedirs(OUT, exist_ok=True)

for d in "FBLR":
    for half in "AV":
        name = "M_relaxed_ragdoll_tackle_run_%s_Lfoot_%s" % (d, half)
        asset = unreal.load_asset("/Game/Animation/Contact/" + name)
        task = unreal.AssetExportTask()
        task.object = asset
        task.filename = "%s/%s.fbx" % (OUT, name)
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
        unreal.log("Football tackle export %s -> %s: %s" % (name, task.filename, ok))
