"""Crowd v3 (stadium v2 step 6), without re-importing the fans:

  - MPC_Crowd gains HomeLeave / AwayLeave (each side's share of fans gone home in a blowout, 0..1) and Flash (how busy the
    camera flashes are: 0 by day, a trickle at night, a burst on a big moment).
  - M_Fan's custom node reads HomeLeave / AwayLeave: a fan whose random number is under its side's share is gone (sunk out of
    sight). The same change is in make_crowd_assets.py for a full rebuild.
  - /Game/Art/Stadium/Crowd/M_Flag: lit, two-sided, on an instanced cube (the flag: long along local X from the pole, thin in
    Y): it waves (local Y, more toward the free end). Custom data 0-2 the colour, 3-5 the stripe across its middle, 6 a seed.
  - /Game/Art/Stadium/Crowd/M_Flash: unlit, masked, on an instanced cube: a phone's flash, on for a frame or two now and
    then (MPC Flash: how often). Custom data 0 a seed.

Headless: UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script=<this file> -unattended -nosplash -nullrhi
"""
import unreal

DIR = "/Game/Art/Stadium/Crowd"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty

# The collection.
mpc = eal.load_asset(f"{DIR}/MPC_Crowd")
params = list(mpc.get_editor_property("scalar_parameters"))
have = {str(p.get_editor_property("parameter_name")) for p in params}
for n in ("HomeLeave", "AwayLeave", "Flash"):
    if n not in have:
        p = unreal.CollectionScalarParameter()
        p.set_editor_property("parameter_name", n)
        p.set_editor_property("default_value", 0.0)
        params.append(p)
mpc.set_editor_property("scalar_parameters", params)
eal.save_loaded_asset(mpc)

# The fan material.
fan = eal.load_asset(f"{DIR}/M_Fan")
custom = None
for prop in (MP.MP_WORLD_POSITION_OFFSET,):
    todo = [mel.get_material_property_input_node(fan, prop)]
    seen = set()
    while todo:
        n = todo.pop()
        if n is None or n.get_name() in seen: continue
        seen.add(n.get_name())
        if isinstance(n, unreal.MaterialExpressionCustom): custom = n
        todo.extend(i for i in mel.get_inputs_for_material_expression(fan, n) if i)
code = custom.get_editor_property("code")
if "HL :" not in code:
    code = code.replace("Col = col;\nreturn P;", "Col = col;\n// (v2 step 6) A blowout: the losing side's leavers (that side's share, HL / AL) gone - sunk into the concrete.\nif (frac(side) < 0.1 && frac(r * 11.3) < (side > 1.5 ? 0.0 : side < 0.5 ? HL : AL)) P += float3(0.0, 0.0, -400.0); // (side 0.25 / 1.25: the sideline's, who stay)\nreturn P;")
    assert "HL :" in code, "fan code not patched"
    custom.set_editor_property("code", code)
    ins = list(custom.get_editor_property("inputs"))
    for n in ("HL", "AL"):
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        ins.append(ci)
    custom.set_editor_property("inputs", ins)
    for n, full, y in (("HL", "HomeLeave", 1400), ("AL", "AwayLeave", 1480)):
        cp = mel.create_material_expression(fan, unreal.MaterialExpressionCollectionParameter, -1100, y)
        cp.set_editor_property("collection", mpc)
        cp.set_editor_property("parameter_name", full)
        assert mel.connect_material_expressions(cp, "", custom, n), n
    mel.recompile_material(fan)
    eal.save_loaded_asset(fan)
code = custom.get_editor_property("code")
if "frac(side) < 0.1" not in code:  # (the sideline people stay: their side is 0.25 / 1.25)
    code = code.replace("if (frac(r * 11.3) < (side > 1.5", "if (frac(side) < 0.1 && frac(r * 11.3) < (side > 1.5")
    custom.set_editor_property("code", code)
    mel.recompile_material(fan)
    eal.save_loaded_asset(fan)
unreal.log("make_crowd_v3: M_Fan patched")


def new_material(name):
    path = f"{DIR}/{name}"
    if eal.does_asset_exist(path):
        eal.delete_asset(path)
    m = at.create_asset(name, DIR, unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("used_with_instanced_static_meshes", True)
    return m


def custom_node(m, code, out_type, inputs, x, y):
    c = mel.create_material_expression(m, unreal.MaterialExpressionCustom, x, y)
    c.set_editor_property("code", code)
    c.set_editor_property("output_type", out_type)
    ins = []
    for n in inputs:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        ins.append(ci)
    c.set_editor_property("inputs", ins)
    return c


def data(m, i, x, y):
    d = mel.create_material_expression(m, unreal.MaterialExpressionPerInstanceCustomData, x, y)
    d.set_editor_property("data_index", i)
    return d


F1, F3 = unreal.CustomMaterialOutputType.CMOT_FLOAT1, unreal.CustomMaterialOutputType.CMOT_FLOAT3

# The flag.
flag = new_material("M_Flag")
flag.set_editor_property("two_sided", True)
wp = mel.create_material_expression(flag, unreal.MaterialExpressionWorldPosition, -1400, 0)
lp = mel.create_material_expression(flag, unreal.MaterialExpressionTransformPosition, -1200, 0)
lp.set_editor_property("transform_source_type", unreal.MaterialPositionTransformSource.TRANSFORMPOSSOURCE_WORLD)
lp.set_editor_property("transform_type", unreal.MaterialPositionTransformSource.TRANSFORMPOSSOURCE_INSTANCE)
mel.connect_material_expressions(wp, "", lp, "")
axis = mel.create_material_expression(flag, unreal.MaterialExpressionConstant3Vector, -1400, 150)
axis.set_editor_property("constant", unreal.LinearColor(0, 1, 0, 0))
ay = mel.create_material_expression(flag, unreal.MaterialExpressionTransform, -1200, 150)
ay.set_editor_property("transform_source_type", unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_INSTANCE)
ay.set_editor_property("transform_type", unreal.MaterialVectorCoordTransform.TRANSFORM_WORLD)
mel.connect_material_expressions(axis, "", ay, "")
tm = mel.create_material_expression(flag, unreal.MaterialExpressionTime, -1400, 250)
wave = custom_node(flag, """
const float x = saturate((LP.x + 50.0) / 100.0);
const float w = sin(T * 5.0 + x * 5.0 + Seed * 6.283) * 0.7 + sin(T * 8.3 + x * 9.0 + Seed * 3.1) * 0.3;
return normalize(AY) * w * x * 28.0;
""", F3, ["LP", "AY", "T", "Seed"], -900, 100)
mel.connect_material_expressions(lp, "", wave, "LP")
mel.connect_material_expressions(ay, "", wave, "AY")
mel.connect_material_expressions(tm, "", wave, "T")
mel.connect_material_expressions(data(flag, 6, -1200, 350), "", wave, "Seed")
mel.connect_material_property(wave, "", MP.MP_WORLD_POSITION_OFFSET)
col = custom_node(flag, """
return abs(LP.z) < 16.0 ? float3(S0, S1, S2) : float3(C0, C1, C2);
""", F3, ["LP", "C0", "C1", "C2", "S0", "S1", "S2"], -900, 400)
mel.connect_material_expressions(lp, "", col, "LP")
for i, pin in enumerate(["C0", "C1", "C2", "S0", "S1", "S2"]):
    mel.connect_material_expressions(data(flag, i, -1200, 450 + 70 * i), "", col, pin)
mel.connect_material_property(col, "", MP.MP_BASE_COLOR)
rough = mel.create_material_expression(flag, unreal.MaterialExpressionConstant, -400, 600)
rough.set_editor_property("r", 0.75)
mel.connect_material_property(rough, "", MP.MP_ROUGHNESS)
mel.recompile_material(flag)
eal.save_loaded_asset(flag)

# The flash.
flash = new_material("M_Flash")
flash.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
flash.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
tm = mel.create_material_expression(flash, unreal.MaterialExpressionTime, -900, 0)
fp = mel.create_material_expression(flash, unreal.MaterialExpressionCollectionParameter, -900, 100)
fp.set_editor_property("collection", mpc)
fp.set_editor_property("parameter_name", "Flash")
on = custom_node(flash, """
const float k = frac(T * 1.7 + Seed * 17.13);
return k < 0.04 * F ? 1.0 : 0.0;
""", F1, ["T", "Seed", "F"], -600, 0)
mel.connect_material_expressions(tm, "", on, "T")
mel.connect_material_expressions(data(flash, 0, -900, 200), "", on, "Seed")
mel.connect_material_expressions(fp, "", on, "F")
mel.connect_material_property(on, "", MP.MP_OPACITY_MASK)
e = mel.create_material_expression(flash, unreal.MaterialExpressionConstant3Vector, -600, 200)
e.set_editor_property("constant", unreal.LinearColor(60.0, 60.0, 64.0, 1.0))
mel.connect_material_property(e, "", MP.MP_EMISSIVE_COLOR)
mel.recompile_material(flash)
eal.save_loaded_asset(flash)
unreal.log("make_crowd_v3: M_Flag, M_Flash built")
