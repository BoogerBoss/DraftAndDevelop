"""Uniform trim (uniform-plan.md step 2, Rob 2026-12-07): sleeve and pants stripes on M_PlayerTeam, a centre stripe and
the team's logo on the helmet (M_FootballHelmet).

Make the art first:
  Blender: art/player_meshy/make_trim.py -- <abs art/player_meshy> wr rb lb player   (textures/T_<BODY>_Trim.png)
  py unreal/Football/Scripts/make_logo_atlas.py                                       (textures/T_LogoAtlas.png)
Then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Each material is edited once (a material that already has the new parameter is left alone); the textures re-import.

M_PlayerTeam: TrimTex (R sleeve stripes, G pants stripe, B gloves) - the sleeve stripes in Secondary over the jersey, the pants
  stripe in Primary over the pants, both shaded like the cloth (ShadeTex x 2). The parent's default is the first
  player's map; each MI_Player_<BODY> sets its own.
M_FootballHelmet (only where ShellDecals = 1: MI_Helmet_Shell): in the helmet's own space (cm, X right, Y forward, Z up;
  art/player_meshy/fbx/trim.json) a centre stripe StripeHalf either side of X = 0 above StripeMinZ in StripeColour, and on
  both sides the logo (LogoIndex in the atlas, -1 none) LogoSize across centred at (LogoY, LogoZ), its red in TeamColour,
  its green in StripeColour. The game sets TeamColour, StripeColour and LogoIndex per team.
"""
import json
import unreal

ART = "E:/football/art/player_meshy"
TEX_DST = "/Game/Art/MeshyPlayer/Textures"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty
TC = unreal.TextureCompressionSettings
TRIM = json.load(open(f"{ART}/fbx/trim.json"))
BODIES = ["WR", "RB", "LB", "OL", "QB", "DL", "Player"]


def log(*a):
    unreal.log("TRIM_IMPORT: " + " ".join(str(x) for x in a))


def import_tex(path, name, comp, srgb=False, mips=True):
    t = unreal.AssetImportTask()
    t.filename, t.destination_path, t.destination_name = path, TEX_DST, name
    t.automated, t.replace_existing = True, True
    at.import_asset_tasks([t])
    tx = unreal.load_asset(f"{TEX_DST}/{name}")
    tx.set_editor_property("srgb", srgb)
    tx.set_editor_property("compression_settings", comp)
    eal.save_loaded_asset(tx)
    log("texture", tx.get_path_name())
    return tx


trims = {b: import_tex(f"{ART}/textures/T_{b.upper()}_Trim.png", f"T_{b}_Trim", TC.TC_DEFAULT) for b in BODIES}
atlas = import_tex(f"{ART}/textures/T_LogoAtlas.png", "T_LogoAtlas", TC.TC_DEFAULT)


def custom(mat, code, inputs, x, y, out=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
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


# The stripes and gloves: R sleeve stripes in Secondary on the jersey, G the pants stripe in Primary on the pants (both
# shaded like the cloth), B gloves in Primary over the bare hands (flat: the hands' shading is the skin's, darker).
STRIPES = """float s = Trim.r * Mask.r;
float p = Trim.g * Mask.g;
float g = Trim.b * Mask.b;
float3 c = lerp(Base, Secondary * Shade * 2, s);
c = lerp(c, Primary * Shade * 2, p);
return lerp(c, Primary * 0.85, g);"""

# ---- M_PlayerTeam: the stripes ----------------------------------------------------------------------------------
mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
if "TrimTex" in [str(n) for n in mel.get_texture_parameter_names(mat)]:
    log("M_PlayerTeam already has the stripes")
    for e in mel.get_material_expressions(mat):   # a rerun: the node's code again (gloves added 2026-12-07)
        if isinstance(e, unreal.MaterialExpressionCustom) and "Trim.g * Mask.g" in e.get_editor_property("code"):
            e.set_editor_property("code", STRIPES)
            mel.recompile_material(mat)
            eal.save_loaded_asset(mat)
            log("M_PlayerTeam: stripes code refreshed")
else:
    knit_mul = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)      # colour x knit shade (add_fabric_...)
    before = mel.get_inputs_for_material_expression(mat, knit_mul)[0]           # the team colour before the knit
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    shade = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "ShadeTex")
    primary = find(mat, unreal.MaterialExpressionVectorParameter, "Primary")
    secondary = find(mat, unreal.MaterialExpressionVectorParameter, "Secondary")
    trim = mel.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -1600, 3200)
    trim.set_editor_property("texture", trims["Player"])
    trim.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
    trim.set_editor_property("parameter_name", "TrimTex")
    st = custom(mat, STRIPES, ["Base", "Mask", "Trim", "Primary", "Secondary", "Shade"], -600, 3200)
    mel.connect_material_expressions(before, "", st, "Base")
    mel.connect_material_expressions(mask, "RGBA", st, "Mask")
    mel.connect_material_expressions(trim, "RGB", st, "Trim")
    mel.connect_material_expressions(primary, "", st, "Primary")
    mel.connect_material_expressions(secondary, "", st, "Secondary")
    mel.connect_material_expressions(shade, "R", st, "Shade")
    mel.connect_material_expressions(st, "", knit_mul, "A")
    mel.recompile_material(mat)
    eal.save_loaded_asset(mat)
    log("M_PlayerTeam: stripes added")
for b in ("WR", "RB", "LB", "OL", "QB", "DL"):
    mi = unreal.load_asset(f"/Game/Art/MeshyPlayer/Materials/MI_Player_{b}")
    if mi:
        mel.set_material_instance_texture_parameter_value(mi, "TrimTex", trims[b])
        mel.update_material_instance(mi)
        eal.save_loaded_asset(mi)
        log("MI_Player_" + b, "TrimTex set")

# ---- M_FootballHelmet: the stripe and the logo -------------------------------------------------------------------
H = TRIM["HELMET"]
hmat = unreal.load_asset("/Game/Art/Equipment/Helmet/Materials/M_FootballHelmet")
if "ShellDecals" in [str(n) for n in mel.get_scalar_parameter_names(hmat)]:
    log("M_FootballHelmet already has the decals")
else:
    base = mel.get_material_property_input_node(hmat, MP.MP_BASE_COLOR)
    team = find(hmat, unreal.MaterialExpressionVectorParameter, "TeamColour")
    pos = mel.create_material_expression(hmat, unreal.MaterialExpressionLocalPosition, -900, 1000)
    sc = mel.create_material_expression(hmat, unreal.MaterialExpressionVectorParameter, -900, 1100)
    sc.set_editor_property("parameter_name", "StripeColour")
    sc.set_editor_property("default_value", unreal.LinearColor(0.9, 0.9, 0.9, 1))
    tex = mel.create_material_expression(hmat, unreal.MaterialExpressionTextureObjectParameter, -900, 1300)
    tex.set_editor_property("parameter_name", "LogoAtlas")
    tex.set_editor_property("texture", atlas)
    params = [("ShellDecals", 0.0), ("LogoIndex", -1.0), ("StripeHalf", 2.4), ("StripeMinZ", -2.0),
              ("LogoY", H["logo_centre_cm"][1]), ("LogoZ", H["logo_centre_cm"][2]), ("LogoSize", H["logo_size_cm"]),
              ("LogoMinX", 9.0)]
    nodes = {k: scalar(hmat, k, v, -900, 1500 + 80 * i) for i, (k, v) in enumerate(params)}
    code = """float3 c = Base;
if (Decals < 0.5) return c;
// the centre stripe, front to back over the top (soft edge one pixel wide)
float w = fwidth(P.x) + 0.01;
c = lerp(c, Stripe, (1 - smoothstep(Half - w, Half + w, abs(P.x))) * step(MinZ, P.z));
if (Index < 0 || abs(P.x) < MinX) return c;
// the logo on each side, reading the right way round from outside (u to the viewer's right, v down)
float side = P.x > 0 ? 1 : -1;
float2 uv = float2(-side * (P.y - LogoY), -(P.z - LogoZ)) / Size + 0.5;
if (any(uv < 0) || any(uv > 1)) return c;
float2 cell = float2(fmod(Index, 8), floor(Index / 8));
float4 l = Texture2DSample(Atlas, AtlasSampler, (cell + (12 + uv * 232) / 256) / 8);
c = lerp(c, Team, l.r);
return lerp(c, Stripe, l.g);"""
    cn = custom(hmat, code, ["Base", "P", "Team", "Stripe", "Atlas", "Decals", "Index", "Half", "MinZ", "LogoY", "LogoZ",
                             "Size", "MinX"], -300, 1000)
    mel.connect_material_expressions(base, "", cn, "Base")
    mel.connect_material_expressions(pos, "", cn, "P")
    mel.connect_material_expressions(team, "", cn, "Team")
    mel.connect_material_expressions(sc, "", cn, "Stripe")
    mel.connect_material_expressions(tex, "", cn, "Atlas")
    for k, inp in (("ShellDecals", "Decals"), ("LogoIndex", "Index"), ("StripeHalf", "Half"), ("StripeMinZ", "MinZ"),
                   ("LogoY", "LogoY"), ("LogoZ", "LogoZ"), ("LogoSize", "Size"), ("LogoMinX", "MinX")):
        mel.connect_material_expressions(nodes[k], "", cn, inp)
    mel.connect_material_property(cn, "", MP.MP_BASE_COLOR)
    mel.recompile_material(hmat)
    eal.save_loaded_asset(hmat)
    log("M_FootballHelmet: stripe and logo added")
shell = unreal.load_asset("/Game/Art/Equipment/Helmet/Materials/MI_Helmet_Shell")
mel.set_material_instance_scalar_parameter_value(shell, "ShellDecals", 1.0)
# the logo's spot and size as make_trim.py last measured them (Direction C: centred in the side's clear patch)
for k, v in (("LogoY", H["logo_centre_cm"][1]), ("LogoZ", H["logo_centre_cm"][2]), ("LogoSize", H["logo_size_cm"])):
    mel.set_material_instance_scalar_parameter_value(shell, k, v)
mel.update_material_instance(shell)
eal.save_loaded_asset(shell)
log("MI_Helmet_Shell: decals on, logo at", H["logo_centre_cm"], "size", H["logo_size_cm"])
