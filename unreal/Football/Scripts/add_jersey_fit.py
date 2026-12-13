"""Jersey v2 step 1: the cut by position, shoulder pads under the jersey, the jersey tucked into the pants (M_PlayerTeam).

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Edits M_PlayerTeam in place (every MI_Player_* follows); a rerun refreshes the code only.

A world position offset on the jersey (MaskTex red) and the pants (green), moving each vertex along its normal by how far it
sits from the body's landmarks in the rest pose (PreSkinnedLocalPosition, the asset's own space in cm, as the numbers use).
The game sets the landmarks and the cut per body (AFootballPlayerVisual::PlaceFit, from the skeleton's reference pose):
  FitShoulderL / FitShoulderR  xyz: the upper arms' heads (the shoulder joints); w: the pads' size (cm the jersey stands
                               off over the pad caps; a lineman's pads are big, a receiver's small)
  FitBody                      x: the hem's height (the jersey's bottom edge, where it tucks in), y: the chest's height
                               (spine_05), z: the neck's (neck_01), w: the cut (cm: + loose, - snug)
  FitOn                        1 on, 0 off (-FootballJerseyV1: the old look)
What it does, in cm along the normal (scaled with the body afterwards):
  - the pads: the jersey over each shoulder cap stands off by the pad size (falloff 7 in round the joint, flattened on top
    so the shoulder reads square), and the chest and back below the pads tent out by 0.6 of it down to 9 in under the
    shoulders (the jersey hangs straight from the pad's edge instead of following the chest);
  - the cut: the torso and sleeves below the pads out by the cut (a lineman's jersey hangs loose, a receiver's clings);
  - the tuck: the last 2.5 in of jersey above the hem pinched in by 0.8 cm plus the loose cut, the 2.5 in above that
    bloused out by 0.4 cm, and the pants' waistband (the first 1.5 in under the hem) out 0.3 cm: the jersey goes into the pants.
"""
import unreal

eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty
ST = unreal.MaterialSamplerType
TMVM = unreal.TextureMipValueMode


def log(*a):
    unreal.log("JERSEY_FIT: " + " ".join(str(x) for x in a))


CODE = """// jersey v2 fit
// Regions by the rest-pose position only (no texture mask): a vertex split along a UV seam must move the same on both sides.
if (On < 0.5) return float3(0, 0, 0);
float3 P = Pos;
float hem = Body.x, chest = Body.y, neck = Body.z, cut = Body.w;
float pad = ShL.w;
float sh = 0.5 * (ShL.z + ShR.z), halfw = max(abs(ShL.x), 1.0);
// the jersey: the torso from just under the hem to the collar, and each sleeve to 9 in out along the arm from the shoulder
float torso = (1 - smoothstep(0.85, 1.05, abs(P.x) / halfw)) * smoothstep(hem - 2.0, hem + 1.0, P.z) * (1 - smoothstep(neck - 9.0, neck - 5.0, P.z));
float3 S = P.x > 0 ? ShL.xyz : ShR.xyz;
float3 ax = normalize(float3(sign(P.x), 0, -0.75));            // the A-pose's arm, out and down
float t = dot(P - S, ax);
float sleeve = smoothstep(-6.0, 0.0, t) * (1 - smoothstep(18.0, 23.0, t)) * smoothstep(0.7, 0.9, abs(P.x) / halfw);
float jersey = saturate(max(torso, sleeve));
float pants = (1 - smoothstep(hem - 1.0, hem + 1.0, P.z)) * smoothstep(hem - 6.0, hem - 3.0, P.z) * (1 - smoothstep(0.9, 1.1, abs(P.x) / halfw));
float off = 0;
float cy = 0.5 * (ShL.y + ShR.y);
// the shoulder caps: distance to the nearer shoulder joint, the top flattened (a pad's square top)
float3 ds = P - S;
ds.z = ds.z > 0 ? ds.z * 0.6 : ds.z * 1.4;
float cap = 1 - smoothstep(4.0, 18.0, length(ds));
// below the pads on the chest and back: from the shoulders' height down 9 in, fading
float inner = 1 - smoothstep(0.75, 1.05, abs(P.x) / halfw);
float tent = inner * smoothstep(sh - 23.0, sh - 6.0, P.z) * (1 - smoothstep(neck - 6.0, neck + 2.0, P.z));
off += jersey * pad * max(cap, 0.6 * tent);
// the cut: the jersey below the pads
float below = 1 - smoothstep(sh - 8.0, sh + 2.0, P.z);
// an arm raised (WrinkleA, add_jersey_wrinkles.py) pulls that side tight over the pad: the cut there taken in
float raise = P.x > 0 ? Pose.x : Pose.y;
float taut = raise * smoothstep(chest - 24.0, sh - 4.0, P.z);
off += jersey * cut * below * (1 - cap) * (1 - 0.9 * taut) - jersey * taut * 0.25 * (1 - cap);
// the tuck
float above = P.z - hem;
float pinch = (1 - smoothstep(0.0, 6.35, above)) * smoothstep(-1.5, 0.0, above);
float blouse = smoothstep(4.0, 7.0, above) * (1 - smoothstep(9.0, 13.0, above));
off += torso * (-(0.8 + max(cut, 0.0)) * pinch + 0.4 * blouse);
off += pants * 0.3;
// which way 'out' is: from the spine's line for the torso and the pants, from the arm's line for a sleeve, from the
// shoulder joint over a cap (the same at a seam's two copies of a vertex, which a normal isn't)
float3 radial = float3(P.x, P.y - cy, 0);
radial = length(radial) > 0.01 ? normalize(radial) : float3(0, 1, 0);
float3 armOut = (P - S) - ax * t;
armOut = length(armOut) > 0.01 ? normalize(armOut) : radial;
float3 capOut = normalize(P - S + float3(0, 0, 4.0));
float3 dir = normalize(lerp(lerp(radial, armOut, sleeve * (1 - torso)), capOut, cap * 0.7));
return dir * off;"""


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
existing = [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 fit" in e.get_editor_property("code")]
if existing:
    existing[0].set_editor_property("code", CODE)
    for n in ("FitShoulderL", "FitShoulderR", "FitBody"):   # the landmarks need their fourth value (RGBA)
        mel.connect_material_expressions(find(mat, unreal.MaterialExpressionVectorParameter, n), "RGBA", existing[0],
                                         {"FitShoulderL": "ShL", "FitShoulderR": "ShR", "FitBody": "Body"}[n])
    if not any(isinstance(e, unreal.MaterialExpressionTransform) for e in mel.get_material_expressions(mat)):
        xf = mel.create_material_expression(mat, unreal.MaterialExpressionTransform, -1100, 6300)
        xf.set_editor_property("transform_source_type", unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL)
        xf.set_editor_property("transform_type", unreal.MaterialVectorCoordTransform.TRANSFORM_WORLD)
        mel.connect_material_expressions(existing[0], "", xf, "")
        mel.connect_material_property(xf, "", MP.MP_WORLD_POSITION_OFFSET)
        log("asset-space offset: transform added")
    log("code refreshed")
else:
    def node(cls, x, y):
        return mel.create_material_expression(mat, cls, x, y)

    def vec(name, v, x, y):
        n = node(unreal.MaterialExpressionVectorParameter, x, y)
        n.set_editor_property("parameter_name", name)
        n.set_editor_property("default_value", unreal.LinearColor(*v))
        return n

    X, Y = -1800, 6000
    old_mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    mask = node(unreal.MaterialExpressionTextureSampleParameter2D, X, Y)    # the same parameter, read in the vertex shader
    mask.set_editor_property("parameter_name", "MaskTex")
    mask.set_editor_property("texture", old_mask.get_editor_property("texture"))
    mask.set_editor_property("sampler_type", old_mask.get_editor_property("sampler_type"))
    mask.set_editor_property("mip_value_mode", TMVM.TMVM_MIP_LEVEL)
    pos = node(unreal.MaterialExpressionPreSkinnedPosition, X, Y + 300)
    nrm = node(unreal.MaterialExpressionVertexNormalWS, X, Y + 400)
    shl = vec("FitShoulderL", (20, 0, 150, 0), X, Y + 500)
    shr = vec("FitShoulderR", (-20, 0, 150, 0), X, Y + 600)
    body = vec("FitBody", (95, 140, 160, 0), X, Y + 700)
    on = node(unreal.MaterialExpressionScalarParameter, X, Y + 800)
    on.set_editor_property("parameter_name", "FitOn")
    on.set_editor_property("default_value", 0.0)
    cn = node(unreal.MaterialExpressionCustom, X + 500, Y + 300)
    cn.set_editor_property("code", CODE)
    cn.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in ("Mask", "Pos", "Nrm", "ShL", "ShR", "Body", "On", "Pose"):
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", i)
        ins.append(ci)
    cn.set_editor_property("inputs", ins)
    mel.connect_material_expressions(mask, "RGBA", cn, "Mask")
    mel.connect_material_expressions(pos, "", cn, "Pos")
    mel.connect_material_expressions(nrm, "", cn, "Nrm")
    mel.connect_material_expressions(shl, "RGBA", cn, "ShL")
    mel.connect_material_expressions(shr, "RGBA", cn, "ShR")
    mel.connect_material_expressions(body, "RGBA", cn, "Body")
    mel.connect_material_expressions(on, "", cn, "On")
    pose = find(mat, unreal.MaterialExpressionVectorParameter, "WrinkleA") or vec("WrinkleA", (0, 0, 0, 0), X, Y + 900)
    mel.connect_material_expressions(pose, "RGBA", cn, "Pose")
    xf = node(unreal.MaterialExpressionTransform, X + 650, Y + 300)
    xf.set_editor_property("transform_source_type", unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL)
    xf.set_editor_property("transform_type", unreal.MaterialVectorCoordTransform.TRANSFORM_WORLD)
    mel.connect_material_expressions(cn, "", xf, "")
    cn_out = xf
    prev = mel.get_material_property_input_node(mat, MP.MP_WORLD_POSITION_OFFSET)
    if prev:
        add = node(unreal.MaterialExpressionAdd, X + 800, Y + 300)
        mel.connect_material_expressions(prev, "", add, "A")
        mel.connect_material_expressions(cn_out, "", add, "B")
        mel.connect_material_property(add, "", MP.MP_WORLD_POSITION_OFFSET)
    else:
        mel.connect_material_property(cn_out, "", MP.MP_WORLD_POSITION_OFFSET)
    log("fit added")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
