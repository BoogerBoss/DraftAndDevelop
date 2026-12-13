"""Jersey v2 step 7: each player's own gear on M_PlayerTeam - arm sleeves and the cleats' colour (the gloves are the
kit's KitGlove, set per player; the visor is a mesh, AFootballPlayerVisual::SetGear).

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Edits M_PlayerTeam in place (before the wear, so dirt lies over the gear); a rerun refreshes the code only.

GearSleeve (rgb, a = 0 none, 1 both arms, 2 the left arm, 3 the right arm, 4 both forearms): a compression sleeve over the
skin (mask B) from the jersey's cuff (or the elbow for forearms) to the wrist, measured along the arm in the rest pose (the
kit's KitArm: the elbow, the cuff); GearCleat (rgb, a = 1 on): the shoes (no mask, below the ankle) in that colour, shaded
by the body's shade map; GearTowel (rgb, a = 1 on): a towel tucked in at the front of the waist on his right, down
the thigh (drawn on the pants, so it moves with the leg). GearOn: FabricOn.
"""
import unreal

eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("JERSEY_GEAR: " + " ".join(str(x) for x in a))


CODE = """// jersey v2 gear
if (On < 0.5) return C;
float3 P = Pos;
float3 c = C;
float halfw = max(abs(ShL.x), 1.0);
float side = P.x > 0 ? 1 : -1;
float3 S = P.x > 0 ? ShL.xyz : ShR.xyz;
float3 E = float3(abs(Arm.x) * side, Arm.y, Arm.z);
float upper = length(E - S);
float3 ax = normalize(E - S);
float t = dot(P - S, ax);
float wrist = upper * 1.95;
float st = Sleeve.a;
float from = st > 3.5 ? upper - 3.0 : Arm.w - 1.5;
float armOk = (st > 0.5 && st < 1.5) || st > 3.5 || (st > 1.5 && st < 2.5 && side > 0) || (st > 2.5 && st < 3.5 && side < 0);
float onArm = Mask.b * step(0.75 * halfw, abs(P.x)) * step(from, t) * step(t, wrist) * (armOk ? 1 : 0) * (1 - Glove);
// a compression knit: fine ribs round the arm (fading out where a pixel covers more than a rib), a hem at each end
float px = length(fwidth(P));
float3 rd = normalize(cross(ax, float3(0, 0, 1)) + 1e-4);
float rib = 0.5 - 0.5 * cos(dot(P - S, rd) * 6.2832 / 0.18 + dot(P - S, cross(ax, rd)) * 6.2832 / 0.18);
float ribs = 1 - 0.1 * rib * (1 - smoothstep(0.04, 0.12, px));
float hemBand = 1 - 0.18 * (1 - smoothstep(0.6, 1.0, min(t - from, wrist - t)));
c = lerp(c, Sleeve.rgb * Shade * 2.0 * ribs * hemBand, onArm);
// the cleats: no mask, at the feet
float shoe = (1 - saturate((Mask.r + Mask.g + Mask.b) * 3.0)) * step(P.z, Leg.w + 4.0);
c = lerp(c, Cleat.rgb * Shade * 1.7, shoe * Cleat.a);
// the towel: tucked in at the front of the waist on his right, hanging down the thigh (pants, front)
float tx = P.x + abs(Leg.x) * 1.05;
float drop = Body.x + 2.0 - P.z;
float tw = 4.5 + drop * 0.05;
float hem = 22.0 + 0.8 * sin(P.x * 0.9) + 0.4 * sin(P.x * 2.3);
float towel = Towel.a * step(0.5, Mask.g) * step(abs(tx), tw) * step(0.0, drop) * step(drop, hem) * step(Leg.y - 2.0, P.y);
float terry = 0.85 + 0.15 * frac(sin(dot(floor(P * 3.0), float3(12.9898, 78.233, 37.719))) * 43758.5453);
float fold = 0.8 + 0.2 * cos(tx * 0.9);
c = lerp(c, Towel.rgb * Shade * 1.8 * terry * fold, towel);
return c;"""

INPUTS = ["C", "Pos", "Mask", "Shade", "Glove", "ShL", "ShR", "Arm", "Leg", "Body", "Sleeve", "Cleat", "Towel", "On"]


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
existing = [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 gear" in e.get_editor_property("code")]
if existing:
    cn = existing[0]
    cn.set_editor_property("code", CODE)
    have = [str(i.get_editor_property("input_name")) for i in cn.get_editor_property("inputs")]
    if have != INPUTS:
        old = mel.get_inputs_for_material_expression(mat, cn)
        srcs = dict(zip(have, old))
        ins = []
        for i in INPUTS:
            ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
        cn.set_editor_property("inputs", ins)
        for i in have:
            if srcs.get(i):
                out = "RGBA" if isinstance(srcs[i], (unreal.MaterialExpressionVectorParameter, unreal.MaterialExpressionTextureSampleParameter2D)) and i in ("Mask", "ShL", "ShR", "Arm", "Leg", "Sleeve", "Cleat") else ""
                if i == "Shade": out = "R"
                if i == "Glove": out = "B"
                mel.connect_material_expressions(srcs[i], out, cn, i)
        mel.connect_material_expressions(find(mat, unreal.MaterialExpressionVectorParameter, "FitBody"), "RGBA", cn, "Body")
        p = find(mat, unreal.MaterialExpressionVectorParameter, "GearTowel")
        if not p:
            p = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, 1800, 5560)
            p.set_editor_property("parameter_name", "GearTowel")
            p.set_editor_property("default_value", unreal.LinearColor(0, 0, 0, 0))
        mel.connect_material_expressions(p, "RGBA", cn, "Towel")
        log("inputs rewired:", ", ".join(INPUTS))
    log("code refreshed")
else:
    wear = [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 wear" in e.get_editor_property("code")]
    assert wear, "the wear is missing (add_jersey_wear.py first)"
    src = mel.get_inputs_for_material_expression(mat, wear[0])[1]       # what feeds the wear's C (input 1)
    X, Y = 1800, 5200
    pos_i = None
    for e in mel.get_material_expressions(mat):
        if isinstance(e, unreal.MaterialExpressionVertexInterpolator):
            s_ = mel.get_inputs_for_material_expression(mat, e)
            if s_ and isinstance(s_[0], unreal.MaterialExpressionPreSkinnedPosition):
                pos_i = e
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    shade = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "ShadeTex")
    trim = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "TrimTex")
    cn = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, X + 500, Y)
    cn.set_editor_property("code", CODE)
    cn.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in INPUTS:
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
    cn.set_editor_property("inputs", ins)
    mel.connect_material_expressions(src, "", cn, "C")
    mel.connect_material_expressions(pos_i, "", cn, "Pos")
    mel.connect_material_expressions(mask, "RGBA", cn, "Mask")
    mel.connect_material_expressions(shade, "R", cn, "Shade")
    mel.connect_material_expressions(trim, "B", cn, "Glove")
    for nm, inp in (("FitShoulderL", "ShL"), ("FitShoulderR", "ShR"), ("KitArm", "Arm"), ("KitLeg", "Leg"), ("FitBody", "Body")):
        mel.connect_material_expressions(find(mat, unreal.MaterialExpressionVectorParameter, nm), "RGBA", cn, inp)
    y = Y
    for nm, inp in (("GearSleeve", "Sleeve"), ("GearCleat", "Cleat"), ("GearTowel", "Towel")):
        y += 120
        p = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, X, y)
        p.set_editor_property("parameter_name", nm)
        p.set_editor_property("default_value", unreal.LinearColor(0, 0, 0, 0))
        mel.connect_material_expressions(p, "RGBA", cn, inp)
    mel.connect_material_expressions(find(mat, unreal.MaterialExpressionScalarParameter, "FabricOn"), "", cn, "On")
    for w in wear:
        mel.connect_material_expressions(cn, "", w, "C")
    log("gear added before the wear")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
