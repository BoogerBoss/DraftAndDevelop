"""The weather (stadium v2 step 5): the falling rain and snow.

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash -nullrhi

/Game/Art/Stadium/M_Precip   translucent, unlit, two-sided, on the engine's cylinder: FootballWeather puts three round the
    camera (7, 15 and 30 yards out). On each shell's side, columns of falling streaks (rain, about 11 to 17 yd/s) or wobbling
    flakes (snow, about 1.2 to 2 yd/s), laid out in centimetres round the shell (its radius) so near and far shells read the
    same size in the world; some slots empty; faded at the shell's top and bottom; nothing on the end caps.
    Parameters: Kind (0 rain, 1 snow), Radius (cm), Size (the streak and slot scale), Opacity, Brightness, Colour.
Rebuilt from scratch each run.
"""
import unreal

DIR = "/Game/Art/Stadium"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty

path = f"{DIR}/M_Precip"
if eal.does_asset_exist(path):
    eal.delete_asset(path)
m = at.create_asset("M_Precip", DIR, unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
m.set_editor_property("two_sided", True)


def node(cls, x, y):
    return mel.create_material_expression(m, cls, x, y)


def scalar(name, value, x, y):
    p = node(unreal.MaterialExpressionScalarParameter, x, y)
    p.set_editor_property("parameter_name", name)
    p.set_editor_property("default_value", value)
    return p


CODE = r"""
float3 d = WP - OP;
if (abs(Nz) > 0.5) return 0.0;
const float snow = Kind > 0.5 ? 1.0 : 0.0;
const float u = atan2(d.y, d.x) * Radius;
const float v = d.z;
const float cw = lerp(22.0, 45.0, snow) * Size;
const float L = lerp(300.0, 90.0, snow) * Size;
const float col = floor(u / cw);
const float h1 = frac(sin(col * 12.9898) * 43758.5453);
const float h2 = frac(sin(col * 78.233) * 12345.678);
const float h3 = frac(sin(col * 39.425) * 24634.6345);
const float speed = snow > 0.5 ? (110.0 + 70.0 * h1) : (1000.0 + 500.0 * h1);
const float y = (v + T * speed) / L + h2;
const float row = floor(y);
const float f = frac(y);
const float h4 = frac(sin(col * 7.13 + row * 3.7) * 9631.17);
float x = frac(u / cw) - 0.5;
float mk = 0.0;
if (snow > 0.5)
{
    x += 0.28 * sin(T * (1.2 + h3) + h1 * 6.283 + row);
    const float r = length(float2(x * cw, (f - 0.5) * L));
    mk = sqrt(saturate(1.0 - r / (2.2 * Size)));
}
else
{
    const float w = saturate(1.0 - abs(x * cw) / (0.5 * Size + 0.3));
    mk = f < 0.3 ? w * (f / 0.3) : 0.0;
}
mk *= h4 < lerp(0.6, 0.75, snow) ? 1.0 : 0.0;
mk *= saturate((1.0 - abs(d.z) / 1400.0) * 3.0);
return mk;
"""
c = node(unreal.MaterialExpressionCustom, -400, 0)
c.set_editor_property("code", CODE)
c.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT1)
names = ["WP", "OP", "T", "Kind", "Radius", "Size", "Nz"]
ins = []
for n in names:
    ci = unreal.CustomInput()
    ci.set_editor_property("input_name", n)
    ins.append(ci)
c.set_editor_property("inputs", ins)

wp = node(unreal.MaterialExpressionWorldPosition, -900, -200)
op = node(unreal.MaterialExpressionObjectPositionWS, -900, -120)
tm = node(unreal.MaterialExpressionTime, -900, -40)
kind = scalar("Kind", 0.0, -900, 40)
rad = scalar("Radius", 650.0, -900, 120)
size = scalar("Size", 1.0, -900, 200)
nrm = node(unreal.MaterialExpressionVertexNormalWS, -1100, 280)
nz = node(unreal.MaterialExpressionComponentMask, -900, 280)
nz.set_editor_property("r", False); nz.set_editor_property("g", False); nz.set_editor_property("b", True)
mel.connect_material_expressions(nrm, "", nz, "")
for src, pin in [(wp, "WP"), (op, "OP"), (tm, "T"), (kind, "Kind"), (rad, "Radius"), (size, "Size"), (nz, "Nz")]:
    mel.connect_material_expressions(src, "", c, pin)

opac = scalar("Opacity", 0.4, -400, 200)
mo = node(unreal.MaterialExpressionMultiply, -150, 150)
mel.connect_material_expressions(c, "", mo, "A")
mel.connect_material_expressions(opac, "", mo, "B")
mel.connect_material_property(mo, "", MP.MP_OPACITY)

colour = node(unreal.MaterialExpressionVectorParameter, -400, -250)
colour.set_editor_property("parameter_name", "Colour")
colour.set_editor_property("default_value", unreal.LinearColor(0.75, 0.8, 0.88, 1.0))
bright = scalar("Brightness", 0.75, -400, -150)
me = node(unreal.MaterialExpressionMultiply, -150, -200)
mel.connect_material_expressions(colour, "", me, "A")
mel.connect_material_expressions(bright, "", me, "B")
mel.connect_material_property(me, "", MP.MP_EMISSIVE_COLOR)

mel.recompile_material(m)
eal.save_asset(path)
unreal.log("make_weather_materials: M_Precip built")
