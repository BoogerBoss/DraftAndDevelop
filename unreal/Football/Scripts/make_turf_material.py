"""The turf material (stadium plan step 2): one material on the turf box with the field's marks painted in.

Make the marks first:  py art/stadium/make_field_marks.py   (art/stadium/turf/T_FieldMarks_NFL.png, _College.png)
Then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash

Imports into /Game/Art/Stadium/Textures: the two mark masks (clamped, never streamed, so the lines are sharp from the
first frame) and the grass (Poly Haven "Leafy Grass", CC0: colour, DirectX normal, roughness; a 2 m tile). Builds
/Game/Art/Stadium/M_Turf from scratch each run (it replaces the old one).

How it shades, by world position (the turf box moves each snap; FootballField sets FieldCenter to midfield):
  marks UV   (X - midfield) / 450 ft + 0.5, Y / 229.66 ft + 0.5: the mask covers the whole turf box (make_field_marks.py)
  grass      the texture's own brightness as detail (over its average, the 1 x 1 mip) on GrassTint, plus a 9.7 m macro
             sample so the tile doesn't repeat; Artificial flattens the detail
  stripes    mowing bands every 5 yards (on the yard lines), lighter / darker by Stripes, and a touch of roughness
  wear       the mask's blue x Wear: toward the grass texture's own trampled colour (artificial: lighter, flattened)
  end zones  OwnZone behind the offense's goal line (-X), TheirZone beyond the far one
  paint      white (red channel), the coaches' yellow (green); paint is flatter and smoother than grass
  wet        Wet darkens and makes it shinier
  snow       Snow (v2 step 7) covers it white, trampled through where it wears and swept off the lines
"""
import unreal

ART = "D:/football/art/stadium/turf"
TEX = "/Game/Art/Stadium/Textures"
MAT_DIR, MAT_NAME = "/Game/Art/Stadium", "M_Turf"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("TURF_MATERIAL: " + " ".join(str(x) for x in a))


def import_tex(file, name, srgb, compression, clamp=False, never_stream=False):
    t = unreal.AssetImportTask()
    t.filename, t.destination_path, t.destination_name = f"{ART}/{file}", TEX, name
    t.automated, t.replace_existing, t.save = True, True, False
    at.import_asset_tasks([t])
    tex = unreal.load_asset(f"{TEX}/{name}")
    tex.set_editor_property("srgb", srgb)
    tex.set_editor_property("compression_settings", compression)
    if clamp:
        tex.set_editor_property("address_x", unreal.TextureAddress.TA_CLAMP)
        tex.set_editor_property("address_y", unreal.TextureAddress.TA_CLAMP)
    if never_stream:
        tex.set_editor_property("never_stream", True)
    tex.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_WORLD)
    eal.save_loaded_asset(tex)
    log("texture", tex.get_path_name())
    return tex


TC = unreal.TextureCompressionSettings
marks = import_tex("T_FieldMarks_NFL.png", "T_FieldMarks_NFL", False, TC.TC_MASKS, clamp=True, never_stream=True)
import_tex("T_FieldMarks_College.png", "T_FieldMarks_College", False, TC.TC_MASKS, clamp=True, never_stream=True)
diff = import_tex("leafy_grass/leafy_grass_diff_2k.jpg", "T_Grass_D", True, TC.TC_DEFAULT)
nrm = import_tex("leafy_grass/leafy_grass_nor_dx_2k.jpg", "T_Grass_N", False, TC.TC_NORMALMAP)
rough = import_tex("leafy_grass/leafy_grass_rough_2k.jpg", "T_Grass_R", False, TC.TC_GRAYSCALE)

path = f"{MAT_DIR}/{MAT_NAME}"
if eal.does_asset_exist(path):
    eal.delete_asset(path)
mat = at.create_asset(MAT_NAME, MAT_DIR, unreal.Material, unreal.MaterialFactoryNew())


def node(cls, x, y):
    return mel.create_material_expression(mat, cls, x, y)


def custom(code, inputs, out_type, x, y, extra=()):
    n = node(unreal.MaterialExpressionCustom, x, y)
    n.set_editor_property("code", code)
    n.set_editor_property("output_type", out_type)
    ins = []
    for i in inputs:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", i)
        ins.append(ci)
    n.set_editor_property("inputs", ins)
    outs = []
    for name, t in extra:
        co = unreal.CustomOutput()
        co.set_editor_property("output_name", name)
        co.set_editor_property("output_type", t)
        outs.append(co)
    if outs:
        n.set_editor_property("additional_outputs", outs)
    return n


def vparam(name, value, x, y):
    n = node(unreal.MaterialExpressionVectorParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", value)
    return n


def sparam(name, value, x, y):
    n = node(unreal.MaterialExpressionScalarParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", value)
    return n


def tparam(name, tex, sampler, uv, x, y, mip=None):
    n = node(unreal.MaterialExpressionTextureSampleParameter2D, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("texture", tex)
    n.set_editor_property("sampler_type", sampler)
    if mip is not None:
        n.set_editor_property("mip_value_mode", unreal.TextureMipValueMode.TMVM_MIP_LEVEL)
        n.set_editor_property("const_mip_value", mip)
    if uv is not None:
        mel.connect_material_expressions(uv, "", n, "UVs")
    return n


CM = unreal.CustomMaterialOutputType
ST = unreal.MaterialSamplerType
wp = node(unreal.MaterialExpressionWorldPosition, -1800, 0)
centre = vparam("FieldCenter", unreal.LinearColor(0, 0, 0, 0), -1800, 150)

uv_marks = custom("return float2((WP.x - C.x) / (450.0 * 30.48) + 0.5, (WP.y - C.y) / (229.66 * 30.48) + 0.5);",
                  ["WP", "C"], CM.CMOT_FLOAT2, -1500, -300)
uv_fine = custom("return WP.xy / 200.0;", ["WP"], CM.CMOT_FLOAT2, -1500, 0)
uv_macro = custom("return float2(WP.x * 0.8 + WP.y * 0.6, WP.y * 0.8 - WP.x * 0.6) / 970.0;", ["WP"], CM.CMOT_FLOAT2, -1500, 150)
for n in (uv_marks, uv_fine, uv_macro):
    mel.connect_material_expressions(wp, "", n, "WP")
mel.connect_material_expressions(centre, "", uv_marks, "C")

t_marks = tparam("Marks", marks, ST.SAMPLERTYPE_MASKS, uv_marks, -1200, -400)
t_d1 = tparam("GrassColour", diff, ST.SAMPLERTYPE_COLOR, uv_fine, -1200, -100)
t_d2 = tparam("GrassColour", diff, ST.SAMPLERTYPE_COLOR, uv_macro, -1200, 150)
t_avg = tparam("GrassColour", diff, ST.SAMPLERTYPE_COLOR, uv_fine, -1200, 400, mip=12)
t_n = tparam("GrassNormal", nrm, ST.SAMPLERTYPE_NORMAL, uv_fine, -1200, 650)
t_r = tparam("GrassRough", rough, ST.SAMPLERTYPE_LINEAR_GRAYSCALE, uv_fine, -1200, 900)

SHADE = r"""
float fx = (WP.x - C.x) / 30.48 + 150.0;   // feet from the offense's own goal line
float fy = (WP.y - C.y) / 30.48;
const float3 L = float3(0.299, 0.587, 0.114);
float avg = max(dot(Avg, L), 0.02);
float det = dot(D1, L) / avg;
float mac = dot(D2, L) / avg;
float amp = lerp(0.55, 0.22, Art);
float3 grass = Tint * lerp(1.0, det, amp) * lerp(1.0, mac, amp * 0.5);
float band = fmod(floor(fx / 15.0) + 1000.0, 2.0);   // mowing: 5-yard bands on the yard lines
grass *= lerp(1.0 - Stripe, 1.0 + Stripe, band);
float w = saturate(M.b * Wear);
float3 worn = lerp(D1 * float3(0.62, 0.55, 0.45), grass * 1.25 + 0.02, Art);
grass = lerp(grass, worn, w * lerp(1.0, 0.5, Art));
float zone = step(abs(fy), 80.0) * (step(-30.0, fx) * step(fx, 0.0) + step(300.0, fx) * step(fx, 330.0));
float3 zc = fx < 150.0 ? Own.rgb : Their.rgb;
float3 col = lerp(grass, zc * lerp(1.0, det, 0.15), zone * 0.9);
float pw = saturate(M.r), py = saturate(M.g);
float paint = lerp(1.0, det, 0.10);
col = lerp(col, 0.80 * paint, pw);
col = lerp(col, float3(0.85, 0.62, 0.04) * paint, py);
col *= lerp(1.0, 0.6, Wet);
float paintAll = saturate(pw + py);
// snow (v2 step 7): a white cover, trampled through where the field wears (the mask's blue x Wear, which grows over the game)
// and swept off the lines by the crew; a touch of the grass's own detail so it isn't flat
float sn = saturate(Snow * saturate(1.0 - w * 1.6));
float3 snowc = float3(0.80, 0.82, 0.86) * lerp(1.0, det, 0.10);
col = lerp(col, snowc, sn * (1.0 - paintAll * 0.9));
float r = lerp(R, 0.72, Art) * lerp(1.06, 0.92, band);
r = lerp(r, 0.6, paintAll);
Rough = lerp(r * lerp(1.0, 0.35, Wet), 0.75, sn);
float flat = saturate(paintAll + zone * 0.6 + Art * 0.4 + sn * 0.8);
Nrm = normalize(lerp(N, float3(0, 0, 1), flat * 0.75));
return col;
"""
shade = custom(SHADE, ["WP", "C", "M", "D1", "D2", "Avg", "N", "R", "Tint", "Own", "Their", "Wear", "Wet", "Art", "Stripe", "Snow"],
               CM.CMOT_FLOAT3, -700, 0, extra=[("Rough", CM.CMOT_FLOAT1), ("Nrm", CM.CMOT_FLOAT3)])
mel.connect_material_expressions(wp, "", shade, "WP")
mel.connect_material_expressions(centre, "", shade, "C")
mel.connect_material_expressions(t_marks, "RGB", shade, "M")
mel.connect_material_expressions(t_d1, "RGB", shade, "D1")
mel.connect_material_expressions(t_d2, "RGB", shade, "D2")
mel.connect_material_expressions(t_avg, "RGB", shade, "Avg")
mel.connect_material_expressions(t_n, "RGB", shade, "N")
mel.connect_material_expressions(t_r, "R", shade, "R")
y = 1200
for name, val in (("GrassTint", unreal.LinearColor(0.040, 0.125, 0.032, 1)), ("OwnZone", unreal.LinearColor(0.1, 0.1, 0.4, 1)),
                  ("TheirZone", unreal.LinearColor(0.4, 0.1, 0.1, 1))):
    p = vparam(name, val, -1000, y)
    mel.connect_material_expressions(p, "", shade, {"GrassTint": "Tint", "OwnZone": "Own", "TheirZone": "Their"}[name])
    y += 150
for name, val, pin in (("Wear", 0.45, "Wear"), ("Wet", 0.0, "Wet"), ("Artificial", 0.0, "Art"), ("Stripes", 0.14, "Stripe"), ("Snow", 0.0, "Snow")):
    p = sparam(name, val, -1000, y)
    mel.connect_material_expressions(p, "", shade, pin)
    y += 100

mel.connect_material_property(shade, "", MP.MP_BASE_COLOR)
mel.connect_material_property(shade, "Rough", MP.MP_ROUGHNESS)
mel.connect_material_property(shade, "Nrm", MP.MP_NORMAL)
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("material", mat.get_path_name(), "expressions", len(mel.get_material_expressions(mat)))
