"""Direction B - the clean read (docs/handoffs/uniform-research.md).

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
- Re-imports the cleaned shade textures (art/player_meshy/clean_shade.py) over T_<BODY>_Shade.
- M_PlayerTeam: Meshy's baked normal map pulled toward flat by part (ClothNormal on the jersey and pants, SkinNormal on
  skin) before the knit is laid over it: the map was baked to hide the low-poly facets, and on the subdivided bodies
  (art/player_meshy/subdivide_body.py) it overshoots into dark wedges at the seams. The knit stays (KnitStrength).
- M_PlayerTeam: a lighter knit (KnitStrength, KnitShade): the panels read as one clean colour from the broadcast camera.
- MI_Helmet_Shell: Roughness SHELL_ROUGH, the painted, clear-coated shell of a real helmet (glossier: a stronger silhouette).
"""
import unreal

ART = "E:/football/art/player_meshy"
TEX_DST = "/Game/Art/MeshyPlayer/Textures"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("CLEAN_READ: " + " ".join(str(x) for x in a))


for b in ("WR", "RB", "LB", "Player"):
    t = unreal.AssetImportTask()
    t.filename = f"{ART}/textures/T_{b.upper() if b != 'Player' else 'Player'}_Shade.png"
    t.destination_path, t.destination_name = TEX_DST, f"T_{b}_Shade"
    t.automated, t.replace_existing = True, True
    at.import_asset_tasks([t])
    tx = unreal.load_asset(f"{TEX_DST}/T_{b}_Shade")
    tx.set_editor_property("srgb", False)
    tx.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_GRAYSCALE)
    eal.save_loaded_asset(tx)
    log("shade", tx.get_path_name())


def custom(mat, code, inputs, x, y):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, x, y)
    n.set_editor_property("code", code)
    n.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in inputs:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", i)
        ins.append(ci)
    n.set_editor_property("inputs", ins)
    return n


def find(mat, cls, name):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and str(e.get_editor_property("parameter_name")) == name:
            return e
    return None


def scalar(mat, name, v, x, y):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", v)
    return n


CLOTH, SKIN = 0.7, 0.3   # how far toward flat Meshy's baked normal goes (the subdivided bodies need less of it)
FLAT = """float k = saturate(Mask.r + Mask.g) * Cloth + Mask.b * Skin;
return normalize(lerp(N, float3(0, 0, 1), saturate(k)));"""

mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
nrm_all = [e for e in mel.get_material_expressions(mat) if isinstance(e, unreal.MaterialExpressionTextureSampleParameter2D)
           and str(e.get_editor_property("parameter_name")) == "NormalTex"]   # two: the first graph's and the knit's copy
nrm_names = {e.get_name() for e in nrm_all}
flat = next((e for e in mel.get_material_expressions(mat) if isinstance(e, unreal.MaterialExpressionCustom)
             and "Cloth" in e.get_editor_property("code") and "Skin" in e.get_editor_property("code")), None)
feeds = nrm_names | ({flat.get_name()} if flat else set())
masks = [e for e in mel.get_material_expressions(mat) if isinstance(e, unreal.MaterialExpressionComponentMask)
         and any(i and i.get_name() in feeds for i in mel.get_inputs_for_material_expression(mat, e))]   # into the knit's whiteout
src = {i.get_name() for m in masks for i in mel.get_inputs_for_material_expression(mat, m) if i}
if flat:
    src |= {i.get_name() for i in mel.get_inputs_for_material_expression(mat, flat) if i}
nrm_tex = next(e for e in nrm_all if e.get_name() in src)
if flat is None:
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    cl = scalar(mat, "ClothNormal", CLOTH, -2000, 6000)
    sk = scalar(mat, "SkinNormal", SKIN, -2000, 6080)
    flat = custom(mat, FLAT, ["N", "Mask", "Cloth", "Skin"], -1700, 6000)
    mel.connect_material_expressions(mask, "RGBA", flat, "Mask")
    mel.connect_material_expressions(cl, "", flat, "Cloth")
    mel.connect_material_expressions(sk, "", flat, "Skin")
    log("M_PlayerTeam: normal flattening added")
else:
    out = mel.get_material_property_input_node(mat, MP.MP_NORMAL)
    if out and out.get_name() == flat.get_name():   # the first version flattened the final normal (the knit too)
        knit_out = mel.get_inputs_for_material_expression(mat, flat)[0]
        mel.connect_material_property(knit_out, "", MP.MP_NORMAL)
    for e in mel.get_material_expressions(mat):
        if isinstance(e, unreal.MaterialExpressionScalarParameter) and str(e.get_editor_property("parameter_name")) in ("ClothNormal", "SkinNormal"):
            e.set_editor_property("default_value", CLOTH if "Cloth" in str(e.get_editor_property("parameter_name")) else SKIN)
mel.connect_material_expressions(nrm_tex, "RGB", flat, "N")
for m in masks:
    mel.connect_material_expressions(flat, "", m, "")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("M_PlayerTeam: Meshy's normal flattened before the knit,", len(masks), "inputs; cloth", CLOTH, "skin", SKIN)

KNIT = {"KnitStrength": 0.22, "KnitShade": 0.05}   # were 0.35 / 0.08
SHELL_ROUGH = 0.16
for e in mel.get_material_expressions(mat):
    if isinstance(e, unreal.MaterialExpressionScalarParameter) and str(e.get_editor_property("parameter_name")) in KNIT:
        e.set_editor_property("default_value", KNIT[str(e.get_editor_property("parameter_name"))])
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("M_PlayerTeam: knit", KNIT)
shell = unreal.load_asset("/Game/Art/Equipment/Helmet/Materials/MI_Helmet_Shell")
log("shell roughness was", mel.get_material_instance_scalar_parameter_value(shell, "Roughness"))
mel.set_material_instance_scalar_parameter_value(shell, "Roughness", SHELL_ROUGH)
mel.update_material_instance(shell)
eal.save_loaded_asset(shell)
log("MI_Helmet_Shell: roughness", SHELL_ROUGH)
