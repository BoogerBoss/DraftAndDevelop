"""Stadium v2 step 4: M_Fan's side 2 (neither side: always calm) without re-importing the fans. The same change as
make_crowd_assets.py's CODE. Headless: UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script=<this file>."""
import unreal

mel = unreal.MaterialEditingLibrary
mat = unreal.EditorAssetLibrary.load_asset("/Game/Art/Stadium/Crowd/M_Fan")
seen, todo, custom = set(), [], []
for prop in (unreal.MaterialProperty.MP_WORLD_POSITION_OFFSET, unreal.MaterialProperty.MP_BASE_COLOR, unreal.MaterialProperty.MP_NORMAL):
    n = mel.get_material_property_input_node(mat, prop)
    if n: todo.append(n)
while todo:
    n = todo.pop()
    if n is None or n.get_name() in seen: continue
    seen.add(n.get_name())
    if isinstance(n, unreal.MaterialExpressionCustom): custom.append(n)
    todo.extend(i for i in mel.get_inputs_for_material_expression(mat, n) if i)
old = ["const float mood = side < 0.5 ? HM : AM;", "const float prev = side < 0.5 ? HP : AP;"]
new = ["const float mood = side > 1.5 ? 0.0 : side < 0.5 ? HM : AM;", "const float prev = side > 1.5 ? 0.0 : side < 0.5 ? HP : AP;"]
changed = 0
for c in custom:
    code = c.get_editor_property("code")
    if old[0] in code:
        for a, b in zip(old, new): code = code.replace(a, b)
        c.set_editor_property("code", code); changed += 1
unreal.log("patch_fan_side: %d custom nodes, %d changed" % (len(custom), changed))
if changed:
    mel.recompile_material(mat)
    unreal.EditorAssetLibrary.save_asset("/Game/Art/Stadium/Crowd/M_Fan")
