"""The city round a ground (stadium v2 step 1): the towers' material and the traffic.

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash -nullrhi

/Game/Art/Stadium/M_Building   lit, on instanced cubes. Walls in the instance's colour with a grid of windows on every side
    face (glass by day; at night a share of them lit), roofs darker. Per-instance custom data (FootballField.cpp sets it):
    0-2 the wall colour, 3 a seed (window size, curtain wall or not, which windows are lit), 4 flip (+1, or -1 on the mirrored
    copy, so a pair works out the same windows in the world), 5-7 the box's width, depth and height (cm), 8 the lit share at
    night (below 0: no windows - a roof box, a mast). Parameter Glow: the lit windows' strength (0 by day); far windows
    brighter (x3 by 1.5 km), as they shrink below a pixel.
    The windows come from the instance's own space, so they stay put when the stadium slides and turns with the ball.
/Game/Art/Stadium/M_Traffic    unlit, masked, on instanced cubes laid along a street: cars' lights moving along it (the
    instance's local X). Custom data: 0 the lane's length (cm), 1 car spacing (cm), 2 speed (cm/s), 3 phase, 4 share of
    slots with a car. Parameters Colour, Intensity.
Both rebuilt from scratch each run.
"""
import unreal

DIR = "/Game/Art/Stadium"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def new_material(name, unlit=False):
    path = f"{DIR}/{name}"
    if eal.does_asset_exist(path):
        eal.delete_asset(path)
    m = at.create_asset(name, DIR, unreal.Material, unreal.MaterialFactoryNew())
    if unlit:
        m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("used_with_instanced_static_meshes", True)
    return m


def custom(m, code, out_type, inputs, x, y):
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


def local_position(m, x, y):
    wp = mel.create_material_expression(m, unreal.MaterialExpressionWorldPosition, x - 300, y)
    t = mel.create_material_expression(m, unreal.MaterialExpressionTransformPosition, x, y)
    t.set_editor_property("transform_source_type", unreal.MaterialPositionTransformSource.TRANSFORMPOSSOURCE_WORLD)
    t.set_editor_property("transform_type", unreal.MaterialPositionTransformSource.TRANSFORMPOSSOURCE_INSTANCE)
    mel.connect_material_expressions(wp, "", t, "")
    return t


def data(m, index, x, y):
    d = mel.create_material_expression(m, unreal.MaterialExpressionPerInstanceCustomData, x, y)
    d.set_editor_property("data_index", index)
    return d


def scalar(m, name, value, x, y):
    n = mel.create_material_expression(m, unreal.MaterialExpressionScalarParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", value)
    return n


# ---- M_Building -------------------------------------------------------------------------------------------------
# The shared part: where this pixel is on the box (metres from its own middle, flipped on the mirrored copy), whether it
# is a window, and whether that window is lit.
WINDOWS = """
float3 n = normalize(N);
float x = P.x / 100 * W * Flip, y = P.y / 100 * D * Flip, z = (P.z / 100 + 0.5) * H;
float nx = n.x * Flip, ny = n.y * Flip;
float side = abs(n.z) < 0.5 ? 1 : 0;
bool alongY = abs(nx) > abs(ny);
float along = alongY ? y : x;
float face = alongY ? (nx > 0 ? 0 : 1) : (ny > 0 ? 2 : 3);
float C = lerp(260, 430, frac(Seed * 7.13));
float F = 380;
bool glassy = frac(Seed * 3.71) > 0.62;
float fu = frac(along / C), fv = frac(z / F);
float2 cell = float2(floor(along / C), floor(z / F));
bool pane = glassy ? (fu > 0.04 && fu < 0.96 && fv > 0.12) : (fu > 0.15 && fu < 0.85 && fv > 0.32 && fv < 0.86);
float win = (side > 0 && Lit >= 0 && z > 480 && z < H - 140 && pane) ? 1 : 0;
float h = frac(sin(dot(float3(cell, face) + Seed * 17.0, float3(12.9898, 78.233, 37.719))) * 43758.5453);
float lit = (win > 0 && h < Lit) ? 1 : 0;
"""
BASE = WINDOWS + """
float3 glass = glassy ? float3(0.03, 0.045, 0.06) : float3(0.02, 0.025, 0.03);
float3 wall = Colour * (side > 0 ? 1.0 : 0.55);
return lerp(wall, glass, win);
"""
EMIT = WINDOWS + """
float h2 = frac(h * 91.7);
float3 warm = float3(1.0, 0.78, 0.5), cool = float3(0.75, 0.85, 1.0);
// far windows are a pixel or less and average out dim: brighter with distance (x3 by 1.5 km) so a skyline still reads.
float far = 1 + 2 * saturate((Depth - 30000) / 120000);
return lit * lerp(warm, cool, h2 > 0.75 ? 1 : 0) * (0.55 + 0.45 * frac(h * 13.1)) * Glow * far;
"""
ROUGH = WINDOWS + "return lerp(0.85, 0.12, win);"
INPUTS = ["P", "N", "Colour", "Seed", "Flip", "W", "D", "H", "Lit"]
INPUTS_EMIT = INPUTS + ["Glow", "Depth"]

b = new_material("M_Building")
lp = local_position(b, -1400, -200)
nws = mel.create_material_expression(b, unreal.MaterialExpressionVertexNormalWS, -1700, 0)
nl = mel.create_material_expression(b, unreal.MaterialExpressionTransform, -1400, 0)
nl.set_editor_property("transform_source_type", unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_WORLD)
nl.set_editor_property("transform_type", unreal.MaterialVectorCoordTransform.TRANSFORM_INSTANCE)
mel.connect_material_expressions(nws, "", nl, "")
d = [data(b, i, -1700, 200 + 90 * i) for i in range(9)]
col = mel.create_material_expression(b, unreal.MaterialExpressionAppendVector, -1400, 250)
rg = mel.create_material_expression(b, unreal.MaterialExpressionAppendVector, -1550, 250)
mel.connect_material_expressions(d[0], "", rg, "A")
mel.connect_material_expressions(d[1], "", rg, "B")
mel.connect_material_expressions(rg, "", col, "A")
mel.connect_material_expressions(d[2], "", col, "B")
glow = scalar(b, "Glow", 0.0, -1400, 1100)
depth = mel.create_material_expression(b, unreal.MaterialExpressionPixelDepth, -1400, 1250)
F3 = unreal.CustomMaterialOutputType.CMOT_FLOAT3
F1 = unreal.CustomMaterialOutputType.CMOT_FLOAT1
for i, (code, out, prop, ins) in enumerate([(BASE, F3, MP.MP_BASE_COLOR, INPUTS), (EMIT, F3, MP.MP_EMISSIVE_COLOR, INPUTS_EMIT),
                                            (ROUGH, F1, MP.MP_ROUGHNESS, INPUTS)]):
    c = custom(b, code, out, ins, -900, -200 + 400 * i)
    mel.connect_material_expressions(lp, "", c, "P")
    mel.connect_material_expressions(nl, "", c, "N")
    mel.connect_material_expressions(col, "", c, "Colour")
    for name, k in (("Seed", 3), ("Flip", 4), ("W", 5), ("D", 6), ("H", 7), ("Lit", 8)):
        mel.connect_material_expressions(d[k], "", c, name)
    if "Glow" in ins:
        mel.connect_material_expressions(glow, "", c, "Glow")
        mel.connect_material_expressions(depth, "", c, "Depth")
    mel.connect_material_property(c, "", prop)
mel.recompile_material(b)
eal.save_loaded_asset(b)

# ---- M_Traffic --------------------------------------------------------------------------------------------------
TRAFFIC = """
float along = (P.x / 100 + 0.5) * L;
float s = along / Spacing - T * Speed / Spacing + Phase;
float k = floor(s);
float h = frac(sin(k * 12.9898 + Phase * 78.233) * 43758.5453);
return (frac(s) < 420.0 / Spacing && h < Share) ? 1 : 0;
"""
t = new_material("M_Traffic", unlit=True)
t.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
tlp = local_position(t, -1100, -200)
time_ = mel.create_material_expression(t, unreal.MaterialExpressionTime, -1100, 0)
td = [data(t, i, -1100, 150 + 90 * i) for i in range(5)]
mask = custom(t, TRAFFIC, F1, ["P", "T", "L", "Spacing", "Speed", "Phase", "Share"], -700, 0)
mel.connect_material_expressions(tlp, "", mask, "P")
mel.connect_material_expressions(time_, "", mask, "T")
for name, k in (("L", 0), ("Spacing", 1), ("Speed", 2), ("Phase", 3), ("Share", 4)):
    mel.connect_material_expressions(td[k], "", mask, name)
mel.connect_material_property(mask, "", MP.MP_OPACITY_MASK)
tc = mel.create_material_expression(t, unreal.MaterialExpressionVectorParameter, -700, 300)
tc.set_editor_property("parameter_name", "Colour")
tc.set_editor_property("default_value", unreal.LinearColor(1, 0.9, 0.7, 1))
ti = scalar(t, "Intensity", 30.0, -700, 450)
tm = mel.create_material_expression(t, unreal.MaterialExpressionMultiply, -400, 350)
mel.connect_material_expressions(tc, "", tm, "A")
mel.connect_material_expressions(ti, "", tm, "B")
mel.connect_material_property(tm, "", MP.MP_EMISSIVE_COLOR)
mel.recompile_material(t)
eal.save_loaded_asset(t)
unreal.log("CITY_MATERIALS: done")
