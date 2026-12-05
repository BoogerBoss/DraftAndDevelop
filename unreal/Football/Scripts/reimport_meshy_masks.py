"""Re-import the Meshy player's team mask and shade (after art/player_meshy/clean_decals.py) over the existing assets,
with import_meshy_player.py's settings. M_PlayerTeam and the team MIs pick them up as they are.

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
"""
import unreal

ART = "E:/football/art/player_meshy/textures"
DST = "/Game/Art/MeshyPlayer/Textures"
TC = unreal.TextureCompressionSettings
for name, comp in (("T_Player_Mask", TC.TC_BC7), ("T_Player_Shade", TC.TC_GRAYSCALE)):
    t = unreal.AssetImportTask()
    t.filename, t.destination_path, t.destination_name = f"{ART}/{name}.png", DST, name
    t.automated, t.replace_existing, t.save = True, True, False
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
    tex = unreal.EditorAssetLibrary.load_asset(f"{DST}/{name}")
    tex.set_editor_property("srgb", False)
    tex.set_editor_property("compression_settings", comp)
    tex.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_CHARACTER_SPECULAR)
    unreal.EditorAssetLibrary.save_loaded_asset(tex)
    unreal.log(f"MESHY_MASKS: {tex.get_path_name()} {tex.blueprint_get_size_x()}")
unreal.log("MESHY_MASKS: DONE")
