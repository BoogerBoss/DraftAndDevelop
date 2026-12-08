"""Set M_PlayerTeam's fabric defaults (add_fabric_to_player_material.py's parameters) without rebuilding it.

  set FABRIC=KnitTiling=24,KnitStrength=0.35   (any of KnitTiling, KnitStrength, KnitShade, ClothRoughness, PantsRoughness)
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
"""
import os
import unreal

mel = unreal.MaterialEditingLibrary
mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
want = dict((k, float(v)) for k, v in (kv.split("=") for kv in os.environ.get("FABRIC", "").split(",") if kv))
for e in mel.get_material_expressions(mat):
    if isinstance(e, unreal.MaterialExpressionScalarParameter):
        name = str(e.get_editor_property("parameter_name"))
        if name in want:
            e.set_editor_property("default_value", want[name])
            unreal.log("FABRIC_TUNE %s = %g" % (name, want[name]))
mel.recompile_material(mat)
unreal.EditorAssetLibrary.save_loaded_asset(mat)
