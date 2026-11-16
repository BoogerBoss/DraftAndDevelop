"""Create an athletic MetaHuman test player and assemble it for UE.

Needs the full editor (editor subsystems are not available in commandlets):
  UnrealEditor.exe Football.uproject -ExecutePythonScript="<this file>" -unattended
"""
import unreal, traceback

NAME = "MH_TestPlayer"
CHAR_DIR = "/Game/Characters/MetaHumans"
BUILD_DIR = "/Game/MetaHumans"


def log(*a):
    unreal.log("MH_CREATE: " + " ".join(str(x) for x in a))


def main():
    eal = unreal.EditorAssetLibrary
    at = unreal.AssetToolsHelpers.get_asset_tools()
    path = f"{CHAR_DIR}/{NAME}"
    if eal.does_asset_exist(path):
        character = eal.load_asset(path)
        log("reusing", path)
    else:
        character = at.create_asset(asset_name=NAME, package_path=CHAR_DIR,
                                    asset_class=unreal.MetaHumanCharacter,
                                    factory=unreal.new_object(type=unreal.MetaHumanCharacterFactoryNew))
        log("created", character.get_path_name())

    mh = unreal.get_editor_subsystem(unreal.MetaHumanCharacterEditorSubsystem)
    log("subsystem", mh)
    if not mh.try_add_object_to_edit(character):
        raise RuntimeError("could not open character for editing")
    try:
        cons = mh.get_body_constraints(character)
        cmap = {str(c.name).lower().replace(" ", "_"): c for c in cons}
        log("body constraints:", sorted(cmap))
        # a pro skill-position build: ~1.88 m, broad shoulders and chest, solid legs
        # names as reported by get_body_constraints in UE 5.8
        targets = {"height": 188.0, "across_shoulder": 48.0, "chest": 112.0, "waist": 86.0,
                   "bicep": 40.0, "thigh": 64.0, "neck": 44.0}
        for k, v in targets.items():
            if k in cmap:
                cmap[k].is_active = True
                cmap[k].target_measurement = v
                log("set", k, v)
            else:
                log("no constraint named", k)
        mh.set_body_constraints(character, list(cmap.values()))
        mh.commit_body_state(character)
        eal.save_loaded_asset(character)
        log("body committed")

        # Assembly needs a rigged character; auto-rigging runs on Epic's cloud service
        # (requires being signed in to an Epic account in the editor).
        rig = unreal.MetaHumanCharacterAutoRiggingRequestParams()
        rig.blocking = True
        rig.report_progress = False
        rig.rig_type = unreal.MetaHumanRigType.JOINTS_ONLY
        mh.request_auto_rigging(character, rig)
        log("auto-rig requested")

        tex = unreal.MetaHumanCharacterTextureRequestParams()
        tex.blocking = True
        tex.report_progress = False
        mh.request_texture_sources(character, tex)
        log("texture sources requested")
        eal.save_loaded_asset(character)

        bp = unreal.MetaHumanCharacterEditorBuildParameters()
        bp.pipeline_type = unreal.MetaHumanDefaultPipelineType.OPTIMIZED
        bp.pipeline_quality = unreal.MetaHumanQualityLevel.MEDIUM
        bp.absolute_build_path = BUILD_DIR
        bp.common_folder_path = BUILD_DIR + "/Common"
        bp.enable_wardrobe_item_validation = False
        mh.build_meta_human(character=character, params=bp)
        log("build_meta_human returned")
    finally:
        if mh.is_object_added_for_editing(character):
            mh.remove_object_to_edit(character)

    unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
    found = [a for a in eal.list_assets(BUILD_DIR, recursive=True) if "Common" not in a]
    log("built assets (non-common):", len(found))
    for a in found[:60]:
        log("  ", a)


try:
    main()
    log("DONE")
except Exception:
    for line in traceback.format_exc().splitlines():
        unreal.log_error("MH_CREATE: " + line)
    log("FAILED")
finally:
    unreal.SystemLibrary.quit_editor()
