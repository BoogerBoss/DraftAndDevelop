"""Export the built MetaHuman position bodies to FBX, for fitting the kit to them in Blender
(art/metahuman_kit/make_kit.py; metahuman-plan.md step 3).

Full editor (a commandlet export of a skeletal mesh crashed for the mannequin):
  UnrealEditor.exe Football.uproject -ExecutePythonScript="<this file>" -unattended -nosplash
Env MH_BODIES=MH_Pos_WR,... (default the four position bodies). Writes art/metahuman_kit/source/<name>_Body.fbx and
<name>_Face.fbx (the face mesh carries the neck and the top of the traps: the jersey's collar is fitted to it).
"""
import os
import unreal

OUT = "E:/football/art/metahuman_kit/source"
NAMES = [n.strip() for n in os.environ.get("MH_BODIES", "MH_Pos_WR,MH_Pos_RB,MH_Pos_QB,MH_Pos_OL").split(",") if n.strip()]


def log(*a):
    unreal.log("MH_EXPORT: " + " ".join(str(x) for x in a))


try:
    os.makedirs(OUT, exist_ok=True)
    for n, part in [(n, p) for n in NAMES for p in ("Body", "Face")]:
        path = f"/Game/MetaHumans/{n}/{part}/SKM_{n}_{part}Mesh"
        mesh = unreal.load_asset(path)
        if not mesh:
            log("missing", path)
            continue
        task = unreal.AssetExportTask()
        task.object = mesh
        task.filename = f"{OUT}/{n}_{part}.fbx"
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
        log(n, "->", task.filename, ok, os.path.getsize(task.filename) if os.path.exists(task.filename) else 0)
    log("DONE")
finally:
    unreal.SystemLibrary.quit_editor()
