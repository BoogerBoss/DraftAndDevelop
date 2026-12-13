"""Jersey v2 step 4: each team's uniform set from data/uniforms on M_PlayerTeam - pants, socks, collar, sleeve stripes, the
pants' and socks' stripes, each in its own colour.

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Edits M_PlayerTeam in place; a rerun refreshes the code only.

One custom node takes the place of the trim texture's stripes (add_trim_and_logos.py) when KitOn is 1: it starts from the
colour before those stripes and repaints by where a point sits on the body in its rest pose (cm; the landmarks from the fit,
add_jersey_fit.py, and KitLeg / KitArm, AFootballPlayerVisual::PlaceFit):
  - the jersey region (mask R) below the knee: the socks (KitSocks), a sock stripe band at the calf (KitSockStripe, a = 0 none,
    1 single, 2 double);
  - the sleeves (mask R, out along the arm from the shoulder): the sleeve stripes (KitSleeve, KitSleeve2; KitSleeve.a the
    style: 0 none, 1 single, 2 double, 3 triple, 4 tv - a band over the top of the shoulder, 5 sash - a diagonal band,
    6 fade - the sleeve shading into KitSleeve toward the cuff);
  - the trim region (mask G) below the hem: the pants (KitPants) with a stripe down the outside of each leg
    (KitPantsStripe, a = 0 none, 1 single, 2 double); above the hem: the collar (KitCollar);
  - the gloves (the trim texture's B, mask B) in KitGlove (step 7 gives players their own).
KitOn 0 (the default, and -FootballJerseyV1) leaves the old stripes.
"""
import unreal

eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("JERSEY_KIT: " + " ".join(str(x) for x in a))


KIT = """// jersey v2 kit
if (On < 0.5) return Old;
float3 P = Pos;
float hem = Body.x;
float sh = 0.5 * (ShL.z + ShR.z), halfw = max(abs(ShL.x), 1.0);
float s2 = Shade * 2;
float3 c = Base0;
// --- the socks and their stripe (the jersey's region below the knee) ---
float knee = Leg.z, ankle = Leg.w;
float sock = Mask.r * (1 - smoothstep(hem - 14.0, hem - 10.0, P.z));
float3 sockCol = Socks.rgb * s2;
float calf = P.z - lerp(knee, ankle, 0.35);                              // 0 a third of the way from the knee to the ankle
float ss = 0;
if (SockStripe.a > 0.5 && SockStripe.a < 1.5) ss = step(-1.3, calf) * step(calf, 1.3);
if (SockStripe.a > 1.5) ss = max(step(0.6, calf) * step(calf, 2.0), step(-2.0, calf) * step(calf, -0.6));
sockCol = lerp(sockCol, SockStripe.rgb * s2, ss);
c = lerp(c, sockCol, sock);
// --- the sleeves ---
float side = P.x > 0 ? 1 : -1;
float3 S = P.x > 0 ? ShL.xyz : ShR.xyz;
float3 E = float3(abs(Arm.x) * side, Arm.y, Arm.z);   // the elbow on this side (KitArm is the left one)
float3 ax = normalize(E - S);
float t = dot(P - S, ax);
float cuff = Arm.w;
float onSleeve = Mask.r * step(0.8 * halfw, abs(P.x)) * step(sh - 30.0, P.z) * step(-4.0, t) * step(t, cuff + 1.0);
float u = cuff - t;                                                      // in from the cuff, cm
float style = Sleeve.a;
float3 s1 = Sleeve.rgb * s2, s2c = Sleeve2.rgb * s2;
float3 sl = c;
if (style > 0.5 && style < 1.5) sl = lerp(sl, s1, step(1.4, u) * step(u, 4.2));                                    // single, 1.1 in
if (style > 1.5 && style < 2.5) { sl = lerp(sl, s1, step(1.2, u) * step(u, 2.7)); sl = lerp(sl, s2c, step(3.4, u) * step(u, 4.9)); }   // double
if (style > 2.5 && style < 3.5)                                                                                     // triple
{
    sl = lerp(sl, s1, step(1.0, u) * step(u, 2.0));
    sl = lerp(sl, s2c, step(2.7, u) * step(u, 3.7));
    sl = lerp(sl, s1, step(4.4, u) * step(u, 5.4));
}
if (style > 3.5 && style < 4.5)                                                                                     // tv: over the shoulder's top
{
    float3 d = P - S;
    float top = step(S.z - 2.0, P.z) * step(abs(d.y), 2.2) * step(t, cuff - 1.0);
    sl = lerp(sl, s1, top);
    sl = lerp(sl, s2c, step(1.2, u) * step(u, 2.8));
}
if (style > 4.5 && style < 5.5)                                                                                     // sash: a diagonal band
{
    float d = u + (P.y - S.y) * 0.55 * (P.y > S.y ? 1 : -1) - 6.0;
    sl = lerp(sl, s1, step(-2.0, d) * step(d, 2.0));
    sl = lerp(sl, s2c, step(2.6, d) * step(d, 3.6));
}
if (style > 5.5)                                                                                                    // fade
{
    float f = 1 - smoothstep(1.0, cuff - 2.0, u);
    sl = lerp(sl, lerp(s2c, s1, smoothstep(0.0, 0.6, f)), f);
}
c = lerp(c, sl, onSleeve);
// --- the collar band: the trim texture's band round the neck (its other stripes are replaced above) ---
float neckBand = Trim.r * Mask.r * step(Body.z - 16.0, P.z) * (1 - step(0.75 * halfw, abs(P.x)));
c = lerp(c, Collar.rgb * s2, neckBand);
// --- the pants and the collar (the trim region) ---
float below = 1 - smoothstep(hem - 1.0, hem + 1.0, P.z);
float3 pantsCol = Pants.rgb * s2;
float lx = abs(P.x) - Leg.x, ly = P.y - Leg.y;                          // from the leg's line (KitLeg: the thigh joint)
float outer = step(0.0, lx);
float ps = 0;
if (PantsStripe.a > 0.5 && PantsStripe.a < 1.5) ps = step(abs(ly), 1.6);
if (PantsStripe.a > 1.5) ps = step(abs(abs(ly) - 1.3), 0.55);
pantsCol = lerp(pantsCol, PantsStripe.rgb * s2, ps * outer * step(knee - 2.0, P.z));
float3 trimCol = lerp(Collar.rgb * s2, pantsCol, below);
c = lerp(c, trimCol, Mask.g);
// --- the gloves ---
float g = Trim.b * Mask.b;
c = lerp(c, Glove.a > 0.5 ? Glove.rgb * 0.85 : Old, g);
return c;"""

PARAMS = [("KitOn", None, 0.0), ("KitPants", "v", (0.5, 0.5, 0.5, 1)), ("KitSocks", "v", (0.5, 0.5, 0.5, 1)),
          ("KitCollar", "v", (0.5, 0.5, 0.5, 1)), ("KitSleeve", "v", (1, 1, 1, 0)), ("KitSleeve2", "v", (1, 1, 1, 0)),
          ("KitPantsStripe", "v", (1, 1, 1, 0)), ("KitSockStripe", "v", (1, 1, 1, 0)), ("KitGlove", "v", (1, 1, 1, 0)),
          ("KitLeg", "v", (10, 0, 50, 10)), ("KitArm", "v", (30, 0, 120, 14))]
INPUTS = ["Old", "Base0", "Mask", "Trim", "Shade", "Pos", "ShL", "ShR", "Body", "Leg", "Arm", "On", "Pants", "Socks",
          "Collar", "Sleeve", "Sleeve2", "PantsStripe", "SockStripe", "Glove"]


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
existing = [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 kit" in e.get_editor_property("code")]
if existing:
    existing[0].set_editor_property("code", KIT)
    log("code refreshed")
else:
    stripes = [e for e in mel.get_material_expressions(mat)
               if isinstance(e, unreal.MaterialExpressionCustom) and "Trim.g * Mask.g" in e.get_editor_property("code")]
    assert stripes, "the trim stripes are missing (add_trim_and_logos.py first)"
    st = stripes[0]
    st_ins = mel.get_inputs_for_material_expression(mat, st)           # Base, Mask, Trim, Primary, Secondary, Shade
    base0, mask_n, trim_n, _, _, shade_n = st_ins
    interps = [e for e in mel.get_material_expressions(mat) if isinstance(e, unreal.MaterialExpressionVertexInterpolator)]
    pos_i = None
    for e in interps:
        src = mel.get_inputs_for_material_expression(mat, e)
        if src and isinstance(src[0], unreal.MaterialExpressionPreSkinnedPosition):
            pos_i = e
    assert pos_i, "the rest-pose interpolator is missing"
    X, Y = -300, 4200
    # who took the stripes' output: rewire them to the kit afterwards
    users = []
    for e in mel.get_material_expressions(mat):
        if e == st:
            continue
        ins = mel.get_inputs_for_material_expression(mat, e)
        names = mel.get_material_expression_input_names(e)
        for k, src in enumerate(ins):
            if src == st:
                users.append((e, names[k]))
    cn = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, X + 500, Y)
    cn.set_editor_property("code", KIT)
    cn.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in INPUTS:
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
    cn.set_editor_property("inputs", ins)
    mel.connect_material_expressions(st, "", cn, "Old")
    mel.connect_material_expressions(base0, "", cn, "Base0")
    mel.connect_material_expressions(mask_n, "RGBA", cn, "Mask")
    mel.connect_material_expressions(trim_n, "RGB", cn, "Trim")
    mel.connect_material_expressions(shade_n, "R", cn, "Shade")
    mel.connect_material_expressions(pos_i, "", cn, "Pos")
    for nm, inp in (("FitShoulderL", "ShL"), ("FitShoulderR", "ShR"), ("FitBody", "Body")):
        mel.connect_material_expressions(find(mat, unreal.MaterialExpressionVectorParameter, nm), "RGBA", cn, inp)
    y = Y
    for nm, kind, dv in PARAMS:
        y += 120
        if kind is None:
            p = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, X, y)
            p.set_editor_property("default_value", dv)
        else:
            p = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, X, y)
            p.set_editor_property("default_value", unreal.LinearColor(*dv))
        p.set_editor_property("parameter_name", nm)
        inp = {"KitOn": "On", "KitLeg": "Leg", "KitArm": "Arm"}.get(nm, nm[3:])
        mel.connect_material_expressions(p, "" if kind is None else "RGBA", cn, inp)
    for e, nm in users:
        mel.connect_material_expressions(cn, "", e, nm)
    if mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR) == st:
        mel.connect_material_property(cn, "", MP.MP_BASE_COLOR)
    log("kit added; rewired", len(users))
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
