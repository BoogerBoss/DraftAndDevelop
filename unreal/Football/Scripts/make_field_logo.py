"""The midfield logo's material (stadium plan step 6): one cell of the league's logo atlas painted on the turf; and the
turf names' atlas and material (M_FieldName, bowl extras; the atlas from art/stadium/make_field_names.py).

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


# The turf names (bowl extras): the atlas from art/stadium/make_field_names.py, imported as /Game/Art/Stadium/T_FieldNames
# (a linear mask), and M_FieldName: lit, masked, the cell NameIndex (Cols across, each CellV of the texture's height),
# the middle Used of its width across the plane's U, white cut to Colour; matt like paint on grass.
import os

png = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "art", "stadium", "turf", "T_FieldNames.png"))
task = unreal.AssetImportTask()
task.set_editor_property("filename", png)
task.set_editor_property("destination_path", DIR)
task.set_editor_property("destination_name", "T_FieldNames")
task.set_editor_property("replace_existing", True)
task.set_editor_property("automated", True)
task.set_editor_property("save", False)
at.import_asset_tasks([task])
names = unreal.load_asset(f"{DIR}/T_FieldNames")
if names:
    names.set_editor_property("srgb", False)
    names.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_DEFAULT)
    eal.save_loaded_asset(names)

path = f"{DIR}/M_FieldName"
if eal.does_asset_exist(path):
    eal.delete_asset(path)
n = at.create_asset("M_FieldName", DIR, unreal.Material, unreal.MaterialFactoryNew())
n.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED)
n.set_editor_property("opacity_mask_clip_value", 0.5)
uv2 = mel.create_material_expression(n, unreal.MaterialExpressionTextureCoordinate, -1200, 0)
tex2 = mel.create_material_expression(n, unreal.MaterialExpressionTextureObjectParameter, -1200, 120)
tex2.set_editor_property("parameter_name", "Names")
if names:
    tex2.set_editor_property("texture", names)
ni = param(n, unreal.MaterialExpressionScalarParameter, "NameIndex", 0.0, -1200, 260)
cols = param(n, unreal.MaterialExpressionScalarParameter, "Cols", 4.0, -1200, 340)
cellv = param(n, unreal.MaterialExpressionScalarParameter, "CellV", 120.0 / 4096.0, -1200, 420)
used = param(n, unreal.MaterialExpressionScalarParameter, "Used", 1.0, -1200, 500)
col = param(n, unreal.MaterialExpressionVectorParameter, "Colour", unreal.LinearColor(0.9, 0.9, 0.9, 1), -1200, 600)
m2 = custom(n, """float2 cell = float2(fmod(Index, Cols), floor(Index / Cols));
float u = (cell.x + 0.5 + (0.5 - saturate(UV.x)) * Used) / Cols; // (the plane's U runs against the reading)
float v = (cell.y + saturate(UV.y)) * CellV;
return Texture2DSample(Names, NamesSampler, float2(u, v)).r;""", ["UV", "Names", "Index", "Cols", "CellV", "Used"], -700, 300,
            unreal.CustomMaterialOutputType.CMOT_FLOAT1)
for src, pin in ((uv2, "UV"), (tex2, "Names"), (ni, "Index"), (cols, "Cols"), (cellv, "CellV"), (used, "Used")):
    mel.connect_material_expressions(src, "", m2, pin)
dim2 = mel.create_material_expression(n, unreal.MaterialExpressionMultiply, -400, 0)
mel.connect_material_expressions(col, "", dim2, "A")
dim2.set_editor_property("const_b", 0.8)
rough2 = mel.create_material_expression(n, unreal.MaterialExpressionConstant, -400, 200)
rough2.set_editor_property("r", 0.9)
mel.connect_material_property(dim2, "", MP.MP_BASE_COLOR)
mel.connect_material_property(rough2, "", MP.MP_ROUGHNESS)
mel.connect_material_property(m2, "", MP.MP_OPACITY_MASK)
mel.recompile_material(n)
eal.save_loaded_asset(n)
log("M_FieldName built; names atlas", "found" if names else "MISSING")
