"""Turf v2 (stadium v2 step 7), headless, on the materials as they stand (no textures re-imported):
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash -nullrhi

- M_Turf: the Snow parameter (a white cover, trampled through where the field wears, swept off the lines). The same code
  is in make_turf_material.py, which builds M_Turf from scratch; this only swaps the shading node's code and adds the input.
- M_FieldName: rebuilt with the letters' outline (Outline, OutlineWidth), by make_field_logo.py's own M_FieldName section
  (the atlas already imported).
"""
import os
import re
import unreal

eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
HERE = os.path.dirname(os.path.abspath(__file__))

# M_Turf: the new shading code from make_turf_material.py
src = open(os.path.join(HERE, "make_turf_material.py"), encoding="utf-8").read()
shade_code = re.search(r'SHADE = r"""(.*?)"""', src, re.S).group(1)
turf = unreal.load_asset("/Game/Art/Stadium/M_Turf")
node = None
for e in mel.get_material_expressions(turf) if hasattr(mel, "get_material_expressions") else []:
    if isinstance(e, unreal.MaterialExpressionCustom) and "mowing" in e.get_editor_property("code"):
        node = e
if node is None:
    raise RuntimeError("make_turf_v2: M_Turf's shading node not found")
node.set_editor_property("code", shade_code)
names = [i.get_editor_property("input_name") for i in node.get_editor_property("inputs")]
if "Snow" not in [str(n) for n in names]:
    ins = list(node.get_editor_property("inputs"))
    ci = unreal.CustomInput()
    ci.set_editor_property("input_name", "Snow")
    ins.append(ci)
    node.set_editor_property("inputs", ins)
    p = mel.create_material_expression(turf, unreal.MaterialExpressionScalarParameter, -1000, 2000)
    p.set_editor_property("parameter_name", "Snow")
    p.set_editor_property("default_value", 0.0)
    mel.connect_material_expressions(p, "", node, "Snow")
mel.recompile_material(turf)
eal.save_loaded_asset(turf)
unreal.log("make_turf_v2: M_Turf patched")

# M_FieldName: make_field_logo.py's helpers and its M_FieldName section, the atlas loaded rather than imported
src = open(os.path.join(HERE, "make_field_logo.py"), encoding="utf-8").read()
head = src[:src.index("\n\n\n", src.index("def custom("))]
tail = src[src.index("NAME_CODE = "):]
exec(head + '\nnames = unreal.load_asset(f"{DIR}/T_FieldNames")\n' + tail, {"__name__": "make_turf_v2_names"})
unreal.log("make_turf_v2: M_FieldName rebuilt")
