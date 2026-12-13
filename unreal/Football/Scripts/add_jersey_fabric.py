"""Jersey v2 step 2: real fabric on M_PlayerTeam - mesh and twill, stitched seams, a little sheen.

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Edits M_PlayerTeam in place; a rerun refreshes the code only.

Three custom nodes share one piece of code (FABRIC, Mode 0 colour, 1 roughness, 2 normal) laid over what the material
already makes (Meshy's folds, the knit of add_fabric_to_player_material.py, the stripes and numbers). All of it is drawn
from the rest pose (PreSkinnedLocalPosition, cm), so every body gets the same weave at the same size:
  - the jersey's body panels (chest, back, sides): an athletic mesh, a hole every 0.18 in on a staggered grid, the holes
    0.08 in across and darker (the shade under the cloth); the shoulders and sleeves above the pads' edge (the yoke) a plain
    smoother knit with no holes; faded out by distance (screen-space size) so far away it averages to the plain colour;
  - the pants: a twill, fine diagonal ribs 0.06 in apart, smoother and with a little sheen (roughness 0.55 against the
    jersey's 0.85, and a soft brightening at grazing angles);
  - stitched seams: the side seams under each arm, the shoulder seams from the collar to the shoulder, the raglan seams
    from the armpit up to the collar front and back, the collar band, the pants' side seams and waistband: each a double
    row of short dashes (0.12 in stitches), darker and pressed in.
The landmarks come from the fit (FitShoulderL / R, FitBody: add_jersey_fit.py); FabricOn 1 on (-FootballJerseyV1: 0).
"""
import unreal

eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("JERSEY_FABRIC: " + " ".join(str(x) for x in a))


FABRIC = """// jersey v2 fabric
float3 none = Mode == 2 ? float3(0, 0, 1) : (Mode == 1 ? Rough.xxx : float3(1, 1, 1));
if (On < 0.5) return none;
float jersey = Mask.r, pants = Mask.g;
if (jersey + pants < 0.05) return none;
float3 P = Pos, N = normalize(Nor);
float sh = 0.5 * (ShL.z + ShR.z), halfw = max(abs(ShL.x), 1.0), neck = Body.z, hem = Body.x;
// which way to draw: a planar map from the face the surface turns to (front/back: x-z, sides: y-z, top: x-y)
float3 a = abs(N);
float2 q = a.y >= a.x && a.y >= a.z ? P.xz : (a.x >= a.z ? P.yz : P.xy);
float px = length(fwidth(P));                          // cm a pixel covers here: the detail fades as it gets smaller than that
// the mesh: staggered holes 0.457 cm apart, 0.2 cm across
float pitch = 0.457;
float2 g = q / pitch;
float row = floor(g.y);
g.x += 0.5 * fmod(abs(row), 2.0);
float2 c = frac(g) - 0.5;
float hole = 1 - smoothstep(0.17, 0.26, length(c));
float meshFade = 1 - smoothstep(0.08, 0.25, px);
float yoke = smoothstep(sh - 9.0, sh - 4.0, P.z) * smoothstep(0.55, 0.8, abs(P.x) / halfw)
           + smoothstep(sh + 2.0, sh + 6.0, P.z);           // the shoulders and the sleeves above the pads' line
float panel = jersey * saturate(1 - yoke);
float meshH = panel * hole * meshFade;
// the lettering (Cover, from the lettering node; 0 for the colour pass): tackle twill sewn on - no holes, its own fine
// diagonal weave, raised about a millimetre so its edge catches the light
float cover = saturate(Cover);
meshH *= 1 - cover;
float twl = cover * (0.5 - 0.5 * cos(frac((q.x - q.y) / 0.12) * 6.2832)) * (1 - smoothstep(0.03, 0.1, px));
// the twill: diagonal ribs 0.15 cm apart
float tw = frac((q.x + q.y) / 0.15);
float twill = pants * (0.5 - 0.5 * cos(tw * 6.2832)) * (1 - smoothstep(0.03, 0.12, px));
// seams: distance (cm) to each seam line, a double row of dashes
float seam = 1e3;
float side = abs(abs(P.x) - 0.92 * halfw * saturate((P.z - hem) / max(sh - hem, 1.0) * 0.25 + 0.75));
if (P.z < sh - 10.0 && P.z > hem - 2.0) seam = min(seam, side * 2.0);                       // the side seams (a narrow band)
float shy = P.x > 0 ? ShL.y : ShR.y;
if (abs(P.x) > 9.0 && abs(P.x) < halfw && P.z > sh - 6.0 && N.z > 0.35) seam = min(seam, abs(P.y - shy));   // the shoulder seams across the top
float rag = abs(abs(P.x) - lerp(0.86 * halfw, 0.46 * halfw, saturate((P.z - (sh - 10.0)) / max(neck - sh + 10.0, 1.0))));
if (P.z > sh - 10.0 && P.z < neck - 4.0 && a.x < 0.85) seam = min(seam, rag);             // the raglan seams, front and back
if (P.z > neck - 9.0) seam = min(seam, abs(P.z - (neck - 7.0)) + (jersey > 0.5 ? 0 : 1e3));  // the collar band
seam = min(seam, pants > 0.5 ? min(abs(P.z - (hem - 3.5)), 1e3) : 1e3);                      // the waistband
float s1 = 1 - smoothstep(0.03, 0.09, abs(seam - 0.25)), s2 = 1 - smoothstep(0.03, 0.09, abs(seam + 0.25 - 0.5));
float along = frac((q.x * 0.7 + q.y) / 0.3);
float dash = smoothstep(0.1, 0.2, along) * (1 - smoothstep(0.65, 0.75, along));
float stitch = saturate((s1 + s2) * dash) * (1 - smoothstep(0.06, 0.2, px)) * saturate(jersey + pants);
float groove = (1 - smoothstep(0.0, 0.5, seam)) * saturate(jersey + pants);
if (Mode == 0)
    return float3(1, 1, 1) * (1 - 0.35 * meshH) * (1 - 0.06 * twill) * (1 - 0.25 * stitch) * (1 - 0.08 * groove * (1 - smoothstep(0.1, 0.4, px)));
if (Mode == 1)
{
    float r = Rough;
    r = lerp(r, 0.55, pants);                                    // the pants' sheen
    r = lerp(r, 0.95, meshH);                                    // the holes: no shine
    r = lerp(r, 0.45, cover);                                    // the twill: a soft satin shine
    r = lerp(r, 0.8, panel * 0.0 + yoke * jersey * 0.25);        // the yoke's plain knit a shade smoother
    return r.xxx;
}
// the normal: the height of all three, as a bump in the surface's own (tangent) frame from its screen derivatives
float h = -0.6 * meshH + 0.25 * twill - 0.5 * stitch - 0.8 * groove + 0.45 * cover + 0.12 * twl;
float2 duvx = ddx(UV), duvy = ddy(UV);
float hx = ddx(h), hy = ddy(h);
float det = duvx.x * duvy.y - duvx.y * duvy.x;
if (abs(det) < 1e-12) return float3(0, 0, 1);
float dhdu = (hx * duvy.y - hy * duvx.y) / det, dhdv = (hy * duvx.x - hx * duvy.x) / det;
float k = 0.0009;   // height units to UV slope (UV units are about a metre of body)
return normalize(float3(-dhdu * k, dhdv * k, 1));"""


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
existing = [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 fabric" in e.get_editor_property("code")]
if existing:
    for e in existing:
        e.set_editor_property("code", FABRIC)
    log("code refreshed", len(existing))
else:
    def node(cls, x, y):
        return mel.create_material_expression(mat, cls, x, y)

    X, Y = 600, 6000
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    # the rest pose (the numbers' interpolated copies)
    interps = [e for e in mel.get_material_expressions(mat) if isinstance(e, unreal.MaterialExpressionVertexInterpolator)]
    pos_i = nor_i = None
    for e in interps:
        src = mel.get_inputs_for_material_expression(mat, e)
        if src and isinstance(src[0], unreal.MaterialExpressionPreSkinnedPosition):
            pos_i = e
        elif src and isinstance(src[0], unreal.MaterialExpressionPreSkinnedNormal):
            nor_i = e
    assert pos_i and nor_i, "the numbers' rest-pose interpolators are missing (add_numbers_to_materials.py first)"
    shl = find(mat, unreal.MaterialExpressionVectorParameter, "FitShoulderL")
    shr = find(mat, unreal.MaterialExpressionVectorParameter, "FitShoulderR")
    body = find(mat, unreal.MaterialExpressionVectorParameter, "FitBody")
    assert shl and shr and body, "the fit's parameters are missing (add_jersey_fit.py first)"
    on = node(unreal.MaterialExpressionScalarParameter, X, Y - 100)
    on.set_editor_property("parameter_name", "FabricOn")
    on.set_editor_property("default_value", 0.0)
    uv = node(unreal.MaterialExpressionTextureCoordinate, X, Y - 200)

    old_colour = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)
    old_rough = mel.get_material_property_input_node(mat, MP.MP_ROUGHNESS)
    old_normal = mel.get_material_property_input_node(mat, MP.MP_NORMAL)

    def fabric(mode, y):
        cn = node(unreal.MaterialExpressionCustom, X + 600, y)
        cn.set_editor_property("code", FABRIC)
        cn.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
        ins = []
        for i in ("Mode", "Mask", "Pos", "Nor", "UV", "Rough", "ShL", "ShR", "Body", "On", "Cover"):
            ci = unreal.CustomInput()
            ci.set_editor_property("input_name", i)
            ins.append(ci)
        cn.set_editor_property("inputs", ins)
        m = node(unreal.MaterialExpressionConstant, X, y)
        m.set_editor_property("r", float(mode))
        mel.connect_material_expressions(m, "", cn, "Mode")
        mel.connect_material_expressions(mask, "RGBA", cn, "Mask")
        mel.connect_material_expressions(pos_i, "", cn, "Pos")
        mel.connect_material_expressions(nor_i, "", cn, "Nor")
        mel.connect_material_expressions(uv, "", cn, "UV")
        mel.connect_material_expressions(old_rough, "", cn, "Rough")
        mel.connect_material_expressions(shl, "RGBA", cn, "ShL")
        mel.connect_material_expressions(shr, "RGBA", cn, "ShR")
        mel.connect_material_expressions(body, "RGBA", cn, "Body")
        mel.connect_material_expressions(on, "", cn, "On")
        mel.connect_material_expressions(m, "", cn, "Cover") if mode == 0 else None   # add_jersey_twill.py wires the lettering in
        return cn

    f_col, f_rough, f_nrm = fabric(0, Y), fabric(1, Y + 400), fabric(2, Y + 800)
    col = node(unreal.MaterialExpressionMultiply, X + 1000, Y)
    mel.connect_material_expressions(old_colour, "", col, "A")
    mel.connect_material_expressions(f_col, "", col, "B")
    mel.connect_material_property(col, "", MP.MP_BASE_COLOR)
    rmask = node(unreal.MaterialExpressionComponentMask, X + 1000, Y + 400)
    rmask.set_editor_property("r", True); rmask.set_editor_property("g", False); rmask.set_editor_property("b", False)
    mel.connect_material_expressions(f_rough, "", rmask, "")
    mel.connect_material_property(rmask, "", MP.MP_ROUGHNESS)
    # whiteout blend of the fabric's bump over the normal the material makes
    blend = node(unreal.MaterialExpressionCustom, X + 1000, Y + 800)
    blend.set_editor_property("code", "float3 a = normalize(A), b = normalize(B); return normalize(float3(a.xy + b.xy, a.z * b.z));")
    blend.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in ("A", "B"):
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
    blend.set_editor_property("inputs", ins)
    mel.connect_material_expressions(old_normal, "", blend, "A")
    mel.connect_material_expressions(f_nrm, "", blend, "B")
    mel.connect_material_property(blend, "", MP.MP_NORMAL)
    # the pants' sheen: a soft brightening at grazing angles on the pants
    fres = node(unreal.MaterialExpressionFresnel, X + 1000, Y + 1200)
    sheen = node(unreal.MaterialExpressionCustom, X + 1300, Y + 1200)
    sheen.set_editor_property("code", "return C * (1 + On * 0.25 * Mask.g * F);")
    sheen.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in ("C", "F", "Mask", "On"):
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
    sheen.set_editor_property("inputs", ins)
    mel.connect_material_expressions(col, "", sheen, "C")
    mel.connect_material_expressions(fres, "", sheen, "F")
    mel.connect_material_expressions(mask, "RGBA", sheen, "Mask")
    mel.connect_material_expressions(on, "", sheen, "On")
    mel.connect_material_property(sheen, "", MP.MP_BASE_COLOR)
    log("fabric added")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
