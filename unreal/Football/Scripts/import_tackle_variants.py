# Imports the tackle variants (art/tackle/fbx/M_tackle_*.fbx, made by art/tackle/make_tackle_variants.py) onto the UE5
# mannequin's skeleton into /Game/Animation/Contact/Variants, and adds their rows to DT_ContactPairs from
# art/tackle/variants.json (rows of the same name replaced; every other row, Rob's included, kept). Headless:
#   UnrealEditor-Cmd <uproject> -run=pythonscript -script=<this>
# Picking (FFootballContactPair Result): a big hit plays on the sim's big hits, a drag-down on its arm tackles; the
# mirrors and the originals on everything else.
import glob
import json
import os
import unreal

SRC = "D:/football/art/tackle/fbx"
TABLE_JSON = "D:/football/art/tackle/variants.json"
DEST = "/Game/Animation/Contact/Variants"
TABLE = "/Game/Animation/Contact/DT_ContactPairs"
SKELETON = "/Game/Characters/Mannequins/Meshes/SK_Mannequin.SK_Mannequin"

skeleton = unreal.load_asset(SKELETON)
tasks = []
for path in sorted(glob.glob(os.path.join(SRC, "M_tackle_*.fbx"))):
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
            unreal.log_warning("Football tackle import: no %s (%s)" % (k, e))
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
unreal.log("Football tackle import: %d clips" % len(tasks))

# The rows.
RESULT = {"BigHit": "BigHit", "DragDown": "ArmTackle"}
with open(TABLE_JSON) as f:
    variants = json.load(f)
table = unreal.load_asset(TABLE)
old = json.loads(unreal.DataTableFunctionLibrary.export_data_table_to_json_string(table))
names = {v["Name"] for v in variants}
rows = [r for r in old if r.get("Name") not in names]
kept = len(rows)

def ref(n):
    return "%s/%s.%s" % (DEST, n, n)

for v in variants:
    kind = v["Name"].split("_")[-1]
    result = next((RESULT[k] for k in RESULT if kind.endswith(k)), "Any")
    rows.append({"Name": v["Name"], "Attacker": ref(v["Attacker"]), "Victim": ref(v["Victim"]), "Kind": "Tackle",
                 "Direction": v["Direction"], "ContactTime": v["ContactTime"], "EndTime": v["EndTime"],
                 "bAttackerGoesDown": True, "Result": result})
ok = unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(table, json.dumps(rows))
unreal.EditorAssetLibrary.save_asset(TABLE)
unreal.log("Football tackle rows: %d kept, %d variants, filled %s" % (kept, len(variants), ok))
