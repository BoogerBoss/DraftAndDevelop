# Imports the diving tackle's ten variants (art/moves/dive_variants/fbx/Move_Dive*.fbx, made by
# art/moves/make_dive_variants.py; Rob 2026-12-10: variety in the tackler's dive) onto the UE5 mannequin's skeleton, the
# one every player body is skinned to, into /Game/Animation/Moves/DiveVariants, replacing what's there. Headless:
#   UnrealEditor-Cmd <uproject> -run=pythonscript -script=<this>
# The game picks one at random for each dive (FootballPlayerVisual.cpp, kDiveVariants).
import glob
import os

import unreal

PROJECT = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
SRC = os.path.normpath(os.path.join(PROJECT, "..", "..", "art", "moves", "dive_variants", "fbx"))
DEST = "/Game/Animation/Moves/DiveVariants"
SKELETON = "/Game/Characters/Mannequins/Meshes/SK_Mannequin.SK_Mannequin"

skeleton = unreal.load_asset(SKELETON)
if not skeleton:
    raise RuntimeError("Football dive variants: no skeleton at " + SKELETON)
paths = sorted(glob.glob(os.path.join(SRC, "Move_Dive*.fbx")))
if len(paths) != 10:
    raise RuntimeError("Football dive variants: expected 10 FBX in %s, found %d" % (SRC, len(paths)))
tasks = []
for path in paths:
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
            unreal.log_warning("Football dive variants: no %s (%s)" % (k, e))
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
n = 0
for t in tasks:
    for p in t.imported_object_paths:
        a = unreal.load_asset(p)
        if isinstance(a, unreal.AnimSequence):
            n += 1
            unreal.log("Football dive variant: %s %.2f s on %s" % (p, a.get_play_length(), a.get_editor_property("skeleton").get_name()))
unreal.log("Football dive variants: %d of %d imported" % (n, len(tasks)))
