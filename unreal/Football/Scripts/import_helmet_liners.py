"""The helmet's padding per body (art/player_meshy/make_helmet_liner.py -> football-helmet/ue_ready/SM_HelmetLiner_<BODY>.fbx)
into /Game/Art/Equipment/Helmet, with M_HelmetLiner: dark foam (near-black, matte, a little sheen), made here once.

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Env LINER_BODIES (default "WR,RB,LB,OL"). Safe to re-run.
"""
import os
import unreal

SRC = r"E:/football/football-helmet/ue_ready"
DST = "/Game/Art/Equipment/Helmet"
MAT = DST + "/Materials/M_HelmetLiner"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def log(*a):
    unreal.log("LINER_IMPORT: " + " ".join(str(x) for x in a))


if eal.does_asset_exist(MAT):
    mat = unreal.load_asset(MAT)
else:
    mat = at.create_asset("M_HelmetLiner", DST + "/Materials", unreal.Material, unreal.MaterialFactoryNew())
    col = mel.create_material_expression(mat, unreal.MaterialExpressionConstant3Vector, -400, 0)
    col.set_editor_property("constant", unreal.LinearColor(0.018, 0.018, 0.02, 1))
    rough = mel.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 200)
    rough.set_editor_property("r", 0.8)
    mel.connect_material_property(col, "", unreal.MaterialProperty.MP_BASE_COLOR)
    mel.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    mat.set_editor_property("two_sided", True)
    mel.recompile_material(mat)
    eal.save_loaded_asset(mat)
    log("made", MAT)

for b in [x.strip().upper() for x in os.environ.get("LINER_BODIES", "WR,RB,LB,OL").split(",") if x.strip()]:
    name = f"SM_HelmetLiner_{b}"
    t = unreal.AssetImportTask()
    t.filename, t.destination_path = f"{SRC}/{name}.fbx", DST
    t.automated, t.replace_existing, t.save = True, True, False
    at.import_asset_tasks([t])
    mesh = unreal.load_asset(f"{DST}/{name}")
    for i in range(len(mesh.get_editor_property("static_materials"))):
        mesh.set_material(i, mat)
    eal.save_loaded_asset(mesh)
    log(name, "imported")
for folder in (DST, DST + "/Materials"):
    p = f"{folder}/M_Helmet_Liner"
    if eal.does_asset_exist(p):
        eal.delete_asset(p)
        log("removed placeholder", p)
