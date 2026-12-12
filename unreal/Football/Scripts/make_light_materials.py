"""The stadium's glowing materials (stadium plan step 3): fixture panels and the video boards.

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash

/Game/Art/Stadium/M_Glow   unlit: Colour x Intensity as emission (a light fixture that reads as on; bloom gives the glare).
/Game/Art/Stadium/M_Board  unlit: the Screen texture (a render target the game draws the score into) x Intensity. Its UV
                           can be turned by the game (Flip: x flips U, y flips V, z swaps U and V) to fit the mesh.
Both rebuilt from scratch each run.
"""
import unreal

DIR = "/Game/Art/Stadium"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def new_material(name):
    path = f"{DIR}/{name}"
    if eal.does_asset_exist(path):
        eal.delete_asset(path)
    m = at.create_asset(name, DIR, unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    return m


def param(m, cls, name, value, x, y):
    n = mel.create_material_expression(m, cls, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", value)
    return n


# M_Glow (on instanced meshes: the fixtures are one instanced component)
g = new_material("M_Glow")
g.set_editor_property("used_with_instanced_static_meshes", True)
col = param(g, unreal.MaterialExpressionVectorParameter, "Colour", unreal.LinearColor(1, 1, 1, 1), -600, 0)
inten = param(g, unreal.MaterialExpressionScalarParameter, "Intensity", 10.0, -600, 200)
mul = mel.create_material_expression(g, unreal.MaterialExpressionMultiply, -300, 100)
mel.connect_material_expressions(col, "", mul, "A")
mel.connect_material_expressions(inten, "", mul, "B")
mel.connect_material_property(mul, "", MP.MP_EMISSIVE_COLOR)
mel.recompile_material(g)
eal.save_loaded_asset(g)

# M_Board
b = new_material("M_Board")
b.set_editor_property("used_with_instanced_static_meshes", True)  # the ribbon boards are one instanced component (step 5)
tc = mel.create_material_expression(b, unreal.MaterialExpressionTextureCoordinate, -1200, 0)
flip = param(b, unreal.MaterialExpressionVectorParameter, "Flip", unreal.LinearColor(0, 0, 0, 0), -1200, 150)
uv = mel.create_material_expression(b, unreal.MaterialExpressionCustom, -900, 50)
uv.set_editor_property("code", "float2 t = F.z > 0.5 ? UV.yx : UV; if (F.x > 0.5) t.x = 1 - t.x; if (F.y > 0.5) t.y = 1 - t.y; return t;")
uv.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT2)
ins = []
for n in ("UV", "F"):
    ci = unreal.CustomInput()
    ci.set_editor_property("input_name", n)
    ins.append(ci)
uv.set_editor_property("inputs", ins)
mel.connect_material_expressions(tc, "", uv, "UV")
mel.connect_material_expressions(flip, "", uv, "F")
tex = mel.create_material_expression(b, unreal.MaterialExpressionTextureSampleParameter2D, -600, 0)
tex.set_editor_property("parameter_name", "Screen")
tex.set_editor_property("texture", unreal.load_asset("/Engine/EngineResources/DefaultTexture.DefaultTexture"))
mel.connect_material_expressions(uv, "", tex, "UVs")
binten = param(b, unreal.MaterialExpressionScalarParameter, "Intensity", 4.0, -600, 250)
bmul = mel.create_material_expression(b, unreal.MaterialExpressionMultiply, -300, 100)
mel.connect_material_expressions(tex, "RGB", bmul, "A")
mel.connect_material_expressions(binten, "", bmul, "B")
mel.connect_material_property(bmul, "", MP.MP_EMISSIVE_COLOR)
mel.recompile_material(b)
eal.save_loaded_asset(b)
unreal.log("LIGHT_MATERIALS: done")
