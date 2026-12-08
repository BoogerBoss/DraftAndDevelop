"""The facemask styles (football-helmet/tools/make_facemasks.py): SM_FootballHelmet_Open and _Cage next to the helmet,
with the helmet's own material instances by slot (shell, facemask, trim) and Nanite, as import_helmet.py does.

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Safe to re-run.
"""
import unreal

SRC = r"E:/football/football-helmet/ue_ready"
DST = "/Game/Art/Equipment/Helmet"
MAT_DST = DST + "/Materials"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
MIS = {k: unreal.load_asset(f"{MAT_DST}/MI_{k[2:]}") for k in ("M_Helmet_Shell", "M_Helmet_Facemask", "M_Helmet_Trim")}


def log(*a):
    unreal.log("FACEMASK_IMPORT: " + " ".join(str(x) for x in a))


for name in ("SM_FootballHelmet_Open", "SM_FootballHelmet_Cage"):
    t = unreal.AssetImportTask()
    t.filename, t.destination_path = f"{SRC}/{name}.fbx", DST
    t.automated, t.replace_existing, t.save = True, True, False
    at.import_asset_tasks([t])
    mesh = unreal.load_asset(f"{DST}/{name}")
    for i, sm in enumerate(list(mesh.get_editor_property("static_materials"))):
        slot = str(sm.material_slot_name)
        key = next((k for k in MIS if slot.startswith(k)), None)
        if key:
            mesh.set_material(i, MIS[key])
        log(name, "slot", i, slot, "->", key)
    ns = mesh.get_editor_property("nanite_settings")
    ns.set_editor_property("enabled", True)
    mesh.set_editor_property("nanite_settings", ns)
    eal.save_loaded_asset(mesh)
    log(name, "imported")

# the importer's placeholder materials from the FBX slot names (the helmet's instances are used instead)
for junk in MIS:
    for folder in (DST, MAT_DST):
        p = f"{folder}/{junk}"
        if eal.does_asset_exist(p):
            eal.delete_asset(p)
            log("removed placeholder", p)
