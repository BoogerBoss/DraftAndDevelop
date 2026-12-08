"""Import the placeholder sounds (roadmap step 5) as /Game/Audio/Placeholder/PH_*: the .wav files that
tools/sound/make_placeholders.py writes to art/sounds/placeholder. The crowd bed and the menu music loop.

Headless:
  UnrealEditor-Cmd.exe <uproject> -run=pythonscript -script=<this file>
"""
import os
import unreal

DEST = "/Game/Audio/Placeholder"
LOOPING = {"PH_CrowdBed", "PH_MenuMusic"}


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    src = os.path.normpath(os.path.join(here, "..", "..", "..", "art", "sounds", "placeholder"))
    files = sorted(f for f in os.listdir(src) if f.lower().endswith(".wav"))
    tasks = []
    for f in files:
        t = unreal.AssetImportTask()
        t.filename = os.path.join(src, f)
        t.destination_path = DEST
        t.automated = True
        t.replace_existing = True
        t.save = True
        tasks.append(t)
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
    for f in files:
        name = os.path.splitext(f)[0]
        path = f"{DEST}/{name}"
        w = unreal.EditorAssetLibrary.load_asset(path)
        if not w:
            unreal.log_error(f"SOUNDS: missing {path}")
            continue
        if name in LOOPING:
            w.set_editor_property("looping", True)
        unreal.EditorAssetLibrary.save_loaded_asset(w)
        unreal.log(f"SOUNDS: imported {path}")


main()
