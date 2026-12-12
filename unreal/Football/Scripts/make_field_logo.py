"""The midfield logo's material (stadium plan step 6): one cell of the league's logo atlas painted on the turf.

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash

/Game/Art/Stadium/M_FieldLogo  lit, masked: the atlas (/Game/Art/MeshyPlayer/Textures/T_LogoAtlas, make_logo_atlas.py:
                               8 x 8 cells of 256 px, the primary drawn red and the secondary green) at LogoIndex, red as
                               Primary, green as Secondary, black cut away; matt like paint on grass. On the engine's
                               1 m plane, its UV across the cell. Rebuilt from scratch each run.
"""
import unreal

DIR = "/Game/Art/Stadium"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("FIELD_LOGO: " + " ".join(str(x) for x in a))


def param(m, cls, name, value, x, y):
    n = mel.create_material_expression(m, cls, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", value)
    return n


def custom(mat, code, inputs, x, y, out):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, x, y)
    n.set_editor_property("code", code)
    n.set_editor_property("output_type", out)
    ins = []
    for i in inputs:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", i)
        ins.append(ci)
    n.set_editor_property("inputs", ins)
    return n


atlas = unreal.load_asset("/Game/Art/MeshyPlayer/Textures/T_LogoAtlas")
path = f"{DIR}/M_FieldLogo"
if eal.does_asset_exist(path):
    eal.delete_asset(path)
m = at.create_asset("M_FieldLogo", DIR, unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
m.set_editor_property("opacity_mask_clip_value", 0.5)

uv = mel.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -1200, 0)
tex = mel.create_material_expression(m, unreal.MaterialExpressionTextureObjectParameter, -1200, 120)
tex.set_editor_property("parameter_name", "LogoAtlas")
if atlas:
    tex.set_editor_property("texture", atlas)
idx = param(m, unreal.MaterialExpressionScalarParameter, "LogoIndex", 0.0, -1200, 260)
pri = param(m, unreal.MaterialExpressionVectorParameter, "Primary", unreal.LinearColor(0.05, 0.25, 0.9, 1), -1200, 360)
sec = param(m, unreal.MaterialExpressionVectorParameter, "Secondary", unreal.LinearColor(0.9, 0.9, 0.9, 1), -1200, 480)

sample = """float2 cell = float2(fmod(Index, 8), floor(Index / 8));
float4 l = Texture2DSample(Atlas, AtlasSampler, (cell + (12 + saturate(UV) * 232) / 256) / 8);"""
colour = custom(m, sample + """
float s = max(l.r + l.g, 0.001);
return (Primary * l.r + Secondary * l.g) / s;""", ["UV", "Atlas", "Index", "Primary", "Secondary"], -700, 0,
                unreal.CustomMaterialOutputType.CMOT_FLOAT3)
mask = custom(m, sample + """
return saturate((l.r + l.g) * 1.6);""", ["UV", "Atlas", "Index"], -700, 300, unreal.CustomMaterialOutputType.CMOT_FLOAT1)
for n in (colour, mask):
    mel.connect_material_expressions(uv, "", n, "UV")
    mel.connect_material_expressions(tex, "", n, "Atlas")
    mel.connect_material_expressions(idx, "", n, "Index")
mel.connect_material_expressions(pri, "", colour, "Primary")
mel.connect_material_expressions(sec, "", colour, "Secondary")
# Paint on grass: a little darker than the colour as given, matt.
dim = mel.create_material_expression(m, unreal.MaterialExpressionMultiply, -400, 0)
mel.connect_material_expressions(colour, "", dim, "A")
dim.set_editor_property("const_b", 0.8)
rough = mel.create_material_expression(m, unreal.MaterialExpressionConstant, -400, 200)
rough.set_editor_property("r", 0.9)
mel.connect_material_property(dim, "", MP.MP_BASE_COLOR)
mel.connect_material_property(rough, "", MP.MP_ROUGHNESS)
mel.connect_material_property(mask, "", MP.MP_OPACITY_MASK)
mel.recompile_material(m)
eal.save_loaded_asset(m)
log("M_FieldLogo built; atlas", "found" if atlas else "MISSING")
