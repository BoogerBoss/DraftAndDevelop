"""Matte cloth and a knit on M_PlayerTeam (Rob 2026-12-07: the team colours are "very shiny"; add texture).

Meshy's roughness maps give the uniform about 0.42 everywhere (smoother than the skin's 0.57): a satin look. This edits
the existing M_PlayerTeam in place (every MI_Player_* follows) and adds:
  - roughness: the jersey (Mask.R) at ClothRoughness 0.85, the pants and trim (Mask.G) at PantsRoughness 0.75, skin as Meshy
    painted it;
  - a knit (art/player_meshy/make_fabric.py: T_FabricKnit_N / _H) tiled KnitTiling 24 times per UV unit (a 3.3 in tile,
    1/5 in stitches), its normal blended over Meshy's at KnitStrength 0.35 and its height darkening the colour between
    stitches by KnitShade 0.08, on cloth only (first try 40 / 0.6 / 0.15 read as fine stripes up close). Retune: tune_fabric.py.
Make the textures first (Blender), then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Runs once: a material that already has KnitTiling is left alone.
"""
import unreal

ART = "E:/football/art/player_meshy"
DST = "/Game/Art/MeshyPlayer"
TEX_DST = DST + "/Textures"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty
ST = unreal.MaterialSamplerType
TC = unreal.TextureCompressionSettings


def log(*a):
    unreal.log("FABRIC: " + " ".join(str(x) for x in a))


mat = unreal.load_asset(DST + "/Materials/M_PlayerTeam")
if "KnitTiling" in [str(n) for n in mel.get_scalar_parameter_names(mat)]:
    log("M_PlayerTeam already has the knit; nothing to do")
    raise SystemExit

# --- the knit textures -------------------------------------------------------------------------------------------
tex = {}
for key, name, comp, srgb in (("n", "T_FabricKnit_N", TC.TC_NORMALMAP, False), ("h", "T_FabricKnit_H", TC.TC_GRAYSCALE, False)):
    t = unreal.AssetImportTask()
    t.filename = f"{ART}/textures/{name}.png"
    t.destination_path = TEX_DST
    t.destination_name = name
    t.automated = True
    t.replace_existing = True
    at.import_asset_tasks([t])
    tx = unreal.load_asset(f"{TEX_DST}/{name}")
    tx.set_editor_property("srgb", srgb)
    tx.set_editor_property("compression_settings", comp)
    if key == "n":
        tx.set_editor_property("flip_green_channel", True)       # OpenGL map
    eal.save_loaded_asset(tx)
    tex[key] = tx
    log("texture", tx.get_path_name())


def node(cls, x, y):
    return mel.create_material_expression(mat, cls, x, y)


def scalar(name, v, x, y):
    n = node(unreal.MaterialExpressionScalarParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", v)
    return n


def tex_param(name, texture, stype, x, y):
    n = node(unreal.MaterialExpressionTextureSampleParameter2D, x, y)
    n.set_editor_property("texture", texture)
    n.set_editor_property("sampler_type", stype)
    n.set_editor_property("parameter_name", name)
    return n


def op(cls, a, b, x, y, a_out="", b_out=""):
    n = node(cls, x, y)
    mel.connect_material_expressions(a, a_out, n, "A")
    mel.connect_material_expressions(b, b_out, n, "B")
    return n


def lerp(a, b, alpha, x, y, a_out="", b_out="", alpha_out=""):
    n = node(unreal.MaterialExpressionLinearInterpolate, x, y)
    mel.connect_material_expressions(a, a_out, n, "A")
    mel.connect_material_expressions(b, b_out, n, "B")
    mel.connect_material_expressions(alpha, alpha_out, n, "Alpha")
    return n


def const(v, x, y):
    if isinstance(v, tuple):
        n = node(unreal.MaterialExpressionConstant3Vector, x, y)
        n.set_editor_property("constant", unreal.LinearColor(*v, 1))
    else:
        n = node(unreal.MaterialExpressionConstant, x, y)
        n.set_editor_property("r", v)
    return n


# What the material has now: its colour and normal (kept, then built on).
old_colour = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)
X, Y = 200, 1400   # the new nodes sit below the old graph

# The same parameters by name as the existing samplers: each MI's per-body texture reaches these too.
mask = tex_param("MaskTex", unreal.load_asset(f"{TEX_DST}/T_Player_Mask"), ST.SAMPLERTYPE_LINEAR_COLOR, -1600, Y)
rough = tex_param("RoughnessTex", unreal.load_asset(f"{TEX_DST}/T_Player_Roughness"), ST.SAMPLERTYPE_MASKS, -1600, Y + 300)
nrm = tex_param("NormalTex", unreal.load_asset(f"{TEX_DST}/T_Player_N"), ST.SAMPLERTYPE_NORMAL, -1600, Y + 600)

# knit UVs
uv = node(unreal.MaterialExpressionTextureCoordinate, -1600, Y + 900)
tiling = scalar("KnitTiling", 24.0, -1600, Y + 1000)
knit_uv = op(unreal.MaterialExpressionMultiply, uv, tiling, -1400, Y + 950)
knit_n = tex_param("KnitNormalTex", tex["n"], ST.SAMPLERTYPE_NORMAL, -1200, Y + 900)
knit_h = tex_param("KnitHeightTex", tex["h"], ST.SAMPLERTYPE_LINEAR_GRAYSCALE, -1200, Y + 1200)
for k in (knit_n, knit_h):
    mel.connect_material_expressions(knit_uv, "", k, "UVs")

# cloth = saturate(R + G)
cloth = op(unreal.MaterialExpressionAdd, mask, mask, -1300, Y, "R", "G")
cloth_s = node(unreal.MaterialExpressionSaturate, -1150, Y)
mel.connect_material_expressions(cloth, "", cloth_s, "")

# roughness
r_cloth = lerp(rough, scalar("ClothRoughness", 0.85, -1300, Y + 200), mask, -1000, Y + 300, "R", "", "R")
r_all = lerp(r_cloth, scalar("PantsRoughness", 0.75, -1000, Y + 450), mask, -800, Y + 350, "", "", "G")
mel.connect_material_property(r_all, "", MP.MP_ROUGHNESS)

# normal: the knit, scaled toward flat by KnitStrength on cloth, laid over Meshy's (whiteout: xy added, z multiplied)
strength = op(unreal.MaterialExpressionMultiply, scalar("KnitStrength", 0.35, -1000, Y + 800), cloth_s, -850, Y + 800)
knit_scaled = lerp(const((0.0, 0.0, 1.0), -1000, Y + 700), knit_n, strength, -700, Y + 750, "", "RGB", "")
a_xy = node(unreal.MaterialExpressionComponentMask, -500, Y + 600)
a_xy.set_editor_property("r", True); a_xy.set_editor_property("g", True)
mel.connect_material_expressions(nrm, "RGB", a_xy, "")
b_xy = node(unreal.MaterialExpressionComponentMask, -500, Y + 750)
b_xy.set_editor_property("r", True); b_xy.set_editor_property("g", True)
mel.connect_material_expressions(knit_scaled, "", b_xy, "")
a_z = node(unreal.MaterialExpressionComponentMask, -500, Y + 900)
a_z.set_editor_property("r", False); a_z.set_editor_property("g", False); a_z.set_editor_property("b", True)   # a new mask starts with R and G on
mel.connect_material_expressions(nrm, "RGB", a_z, "")
b_z = node(unreal.MaterialExpressionComponentMask, -500, Y + 1000)
b_z.set_editor_property("r", False); b_z.set_editor_property("g", False); b_z.set_editor_property("b", True)
mel.connect_material_expressions(knit_scaled, "", b_z, "")
xy = op(unreal.MaterialExpressionAdd, a_xy, b_xy, -300, Y + 650)
z = op(unreal.MaterialExpressionMultiply, a_z, b_z, -300, Y + 950)
blended = op(unreal.MaterialExpressionAppendVector, xy, z, -150, Y + 800)
nn = node(unreal.MaterialExpressionNormalize, 0, Y + 800)
mel.connect_material_expressions(blended, "", nn, "")
mel.connect_material_property(nn, "", MP.MP_NORMAL)

# colour: darker between stitches, on cloth: colour * lerp(1, lerp(1 - KnitShade, 1, height), cloth)
one_minus = op(unreal.MaterialExpressionSubtract, const(1.0, -1000, Y + 1300), scalar("KnitShade", 0.08, -1000, Y + 1400),
               -850, Y + 1350)
by_h = lerp(one_minus, const(1.0, -850, Y + 1450), knit_h, -650, Y + 1350, "", "", "R")
shade = lerp(const(1.0, -650, Y + 1250), by_h, cloth_s, -450, Y + 1300)
colour = op(unreal.MaterialExpressionMultiply, old_colour, shade, -250, Y + 1300)
mel.connect_material_property(colour, "", MP.MP_BASE_COLOR)

mel.layout_material_expressions(mat)
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("M_PlayerTeam: matte cloth and knit added")
