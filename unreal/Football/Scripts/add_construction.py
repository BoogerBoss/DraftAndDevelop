"""Direction A - real construction (docs/handoffs/uniform-research.md): the jersey made the way real ones are.

Make the zones first: Blender art/player_meshy/make_trim.py (textures/T_<BODY>_Zones.png: R mesh side panels, G the
"dazzle" shoulder yoke, B the collar). Then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Edits M_PlayerTeam once (a material that already has ZoneTex is left alone; the code refreshes):
- the collar in the trim colour (a rib-knit band), the mesh side panels a little darker with fine perforations;
- roughness by zone: the dazzle yoke shinier (DazzleRoughness), the mesh flatter (MeshRoughness);
- a fibre sheen at grazing angles (ClothSheen; the Cloth shading model's fuzz input isn't reachable from Python, so it is
  done in the colour), less on the dazzle, some on the pants.
"""
import unreal

ART = "E:/football/art/player_meshy"
TEX_DST = "/Game/Art/MeshyPlayer/Textures"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty
BODIES = ["WR", "RB", "LB", "Player"]


def log(*a):
    unreal.log("CONSTRUCTION: " + " ".join(str(x) for x in a))


def import_tex(path, name):
    t = unreal.AssetImportTask()
    t.filename, t.destination_path, t.destination_name = path, TEX_DST, name
    t.automated, t.replace_existing = True, True
    at.import_asset_tasks([t])
    tx = unreal.load_asset(f"{TEX_DST}/{name}")
    tx.set_editor_property("srgb", False)
    tx.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_DEFAULT)
    eal.save_loaded_asset(tx)
    return tx


zones = {b: import_tex(f"{ART}/textures/T_{b.upper()}_Zones.png", f"T_{b}_Zones") for b in BODIES}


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


COLOUR = """float3 c = Base;
float j = Mask.r;
// the collar: a rib-knit band in the trim colour (fine vertical ribs)
float rib = 0.9 + 0.1 * sin(UV.x * 6.2832 * 900);
c = lerp(c, Secondary * Shade * 2 * rib, Z.b * j);
// the mesh side panels: a little darker, with perforations (fading out where they'd be smaller than a pixel)
float2 g = UV * 700;
float2 f = frac(g + float2(0.5 * floor(g.y), 0)) - 0.5;
float hole = 1 - smoothstep(0.18, 0.26, length(f));
float fade = saturate(1.5 - 6 * max(fwidth(g.x), fwidth(g.y)));
c *= 1 - Z.r * j * (0.07 + 0.35 * hole * fade);
// the fibre sheen a knit has at grazing angles (the Cloth shading model's fuzz, which Python can't wire): the colour
// lifted toward the rim, less on the dazzle, some on the pants
float rim = pow(1 - saturate(dot(Parameters.WorldNormal, Parameters.CameraVector)), 3);
float sheen = rim * (Sheen * j * (1 - 0.6 * Z.g) + 0.6 * Sheen * Mask.g);
return c * (1 + 1.2 * sheen) + 0.03 * sheen;"""
ROUGH = """float j = Mask.r;
float r = lerp(Rough, Dazzle, Z.g * j);
return lerp(r, MeshR, Z.r * j);"""

mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
if "ZoneTex" in [str(n) for n in mel.get_texture_parameter_names(mat)]:
    log("M_PlayerTeam already has the zones")
    for e in mel.get_material_expressions(mat):
        if isinstance(e, unreal.MaterialExpressionCustom):
            code = e.get_editor_property("code")
            for marker, new in (("rib-knit", COLOUR), ("MeshR", ROUGH)):
                if marker in code:
                    e.set_editor_property("code", new)
    mel.recompile_material(mat)
    eal.save_loaded_asset(mat)
    log("code refreshed")
else:
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    shade = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "ShadeTex")
    secondary = find(mat, unreal.MaterialExpressionVectorParameter, "Secondary")
    zt = mel.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -1600, 4900)
    zt.set_editor_property("texture", zones["Player"])
    zt.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
    zt.set_editor_property("parameter_name", "ZoneTex")
    uv = mel.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate, -1600, 5100)
    # colour: after everything (the knit multiply's output), before the base colour pin
    final = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)
    sh = scalar(mat, "ClothSheen", 0.5, -600, 5000)
    col = custom(mat, COLOUR, ["Base", "Z", "Mask", "Shade", "Secondary", "UV", "Sheen"], -200, 4900)
    mel.connect_material_expressions(sh, "", col, "Sheen")
    mel.connect_material_expressions(final, "", col, "Base")
    mel.connect_material_expressions(zt, "RGB", col, "Z")
    mel.connect_material_expressions(mask, "RGBA", col, "Mask")
    mel.connect_material_expressions(shade, "R", col, "Shade")
    mel.connect_material_expressions(secondary, "", col, "Secondary")
    mel.connect_material_expressions(uv, "", col, "UV")
    mel.connect_material_property(col, "", MP.MP_BASE_COLOR)
    # roughness by zone
    rough = mel.get_material_property_input_node(mat, MP.MP_ROUGHNESS)
    dz = scalar(mat, "DazzleRoughness", 0.5, -600, 5300)
    mr = scalar(mat, "MeshRoughness", 0.95, -600, 5380)
    rn = custom(mat, ROUGH, ["Rough", "Z", "Mask", "Dazzle", "MeshR"], -200, 5300, unreal.CustomMaterialOutputType.CMOT_FLOAT1)
    mel.connect_material_expressions(rough, "", rn, "Rough")
    mel.connect_material_expressions(zt, "RGB", rn, "Z")
    mel.connect_material_expressions(mask, "RGBA", rn, "Mask")
    mel.connect_material_expressions(dz, "", rn, "Dazzle")
    mel.connect_material_expressions(mr, "", rn, "MeshR")
    mel.connect_material_property(rn, "", MP.MP_ROUGHNESS)
    mel.recompile_material(mat)
    eal.save_loaded_asset(mat)
    log("M_PlayerTeam: zones, roughness, sheen added")
for b in ("WR", "RB", "LB"):
    mi = unreal.load_asset(f"/Game/Art/MeshyPlayer/Materials/MI_Player_{b}")
    mel.set_material_instance_texture_parameter_value(mi, "ZoneTex", zones[b])
    mel.update_material_instance(mi)
    eal.save_loaded_asset(mi)
    log("MI_Player_" + b, "ZoneTex set")
