"""Jersey v2 step 5: pose-driven wrinkles on M_PlayerTeam (no cloth physics).

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Edits M_PlayerTeam in place; a rerun refreshes the code only.

Each player's pose is measured every frame from his skeleton (AFootballPlayerVisual::UpdateWrinkles) into two parameters:
WrinkleA = (left arm raised, right arm raised, bent forward, -), WrinkleB = (left knee bent, right knee bent, -, -), each 0..1.
The folds are a height field in the rest pose (cm; the fit's landmarks), turned into a bump in the normal like the fabric's:
  - arms down: soft folds gathered under each arm, at the side seam;
  - an arm raised: the jersey pulled tight over the pad on that side - the underarm folds smooth out, the cut there is
    taken in (the fit's offset, add_jersey_fit.py, reads WrinkleA too) and long tension lines run from the pad down and in
    across the chest and back;
  - bent forward: horizontal folds bunch across the belly above the belt, the back pulled smooth;
  - a knee bent: folds across the front of the pants above the knee and behind it.
Each set of folds wobbles a little along its length so it doesn't read as a printed stripe. WrinkleOn: FabricOn.
"""
import unreal

eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("JERSEY_WRINKLES: " + " ".join(str(x) for x in a))


CODE = """// jersey v2 wrinkles
if (On < 0.5) return float3(0, 0, 1);
float3 P = Pos;
float hem = Body.x, chest = Body.y, neck = Body.z;
float sh = 0.5 * (ShL.z + ShR.z), halfw = max(abs(ShL.x), 1.0);
float cy = 0.5 * (ShL.y + ShR.y);
float side = P.x > 0 ? 1 : -1;
float raise = P.x > 0 ? A.x : A.y;
float knee = P.x > 0 ? B.x : B.y;
float jersey = Mask.r * step(hem - 1.0, P.z) * step(P.z, neck - 4.0);
float pants = Mask.g * step(P.z, hem + 1.0);
float ax = abs(P.x) / halfw;
float h = 0;
// a fold: a soft rounded ridge with a flat stretch between (not an even ripple)
#define ridge(x) (pow(0.5 + 0.5 * sin(x), 3.0))
// arms down: folds gathered under each arm (the side of the torso just below the pad)
float under = smoothstep(0.55, 0.85, ax) * (1 - smoothstep(1.05, 1.25, ax)) * smoothstep(sh - 24.0, sh - 14.0, P.z) * (1 - smoothstep(sh - 6.0, sh - 1.0, P.z));
float wob = sin(P.y * 0.35 + P.z * 0.21) * 0.9;
h += (1 - raise) * under * 0.45 * ridge(P.z * 1.3 + wob) * jersey;
// an arm raised: tension lines from the pad down and in toward the far hip, front and back
float3 S = P.x > 0 ? ShL.xyz : ShR.xyz;
float2 d = normalize(float2(-side * 0.55, -1.0));                 // down and in (x, z)
float2 q = float2(P.x - S.x, P.z - S.z);
float along = dot(q, d), across = q.x * d.y - q.y * d.x;
float zone = smoothstep(-2.0, 6.0, along) * (1 - smoothstep(22.0, 34.0, along)) * (1 - smoothstep(0.0, 0.9, ax - 0.15) * 0.0) * step(0.15, ax);
h += raise * zone * 0.35 * ridge(across * 0.9 + sin(along * 0.3) * 0.7) * jersey;
// bent forward: horizontal folds across the belly
float front = smoothstep(cy - 2.0, cy + 6.0, P.y);
float belly = smoothstep(hem + 1.0, hem + 6.0, P.z) * (1 - smoothstep(chest - 14.0, chest - 6.0, P.z)) * (1 - smoothstep(0.7, 0.95, ax));
h += A.z * belly * front * 0.55 * ridge(P.z * 1.05 + sin(P.x * 0.25) * 1.1) * jersey;
// a knee bent: folds across the pants above the knee (front) and behind it
float kz = Leg.z;
float thighBand = smoothstep(kz + 1.0, kz + 4.0, P.z) * (1 - smoothstep(kz + 10.0, kz + 16.0, P.z));
float behind = smoothstep(kz - 6.0, kz - 2.0, P.z) * (1 - smoothstep(kz + 3.0, kz + 7.0, P.z)) * (1 - front);
h += knee * (thighBand * front + behind) * 0.5 * ridge(P.z * 1.2 + sin(P.x * 0.5 + P.y * 0.3) * 0.9) * pants;
// the bump in the surface's own frame, from the screen derivatives (as the fabric)
float2 duvx = ddx(UV), duvy = ddy(UV);
float hx = ddx(h), hy = ddy(h);
float det = duvx.x * duvy.y - duvx.y * duvy.x;
if (abs(det) < 1e-12) return float3(0, 0, 1);
float dhdu = (hx * duvy.y - hy * duvx.y) / det, dhdv = (hy * duvx.x - hx * duvy.x) / det;
float k = Strength * 0.3;
return normalize(float3(-dhdu * k, dhdv * k, 1));"""

INPUTS = ["Pos", "UV", "Mask", "ShL", "ShR", "Body", "Leg", "A", "B", "On", "Strength"]


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
existing = [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 wrinkles" in e.get_editor_property("code")]
if existing:
    existing[0].set_editor_property("code", CODE)
    log("code refreshed")
else:
    X, Y = 600, 8000
    pos_i = None
    for e in mel.get_material_expressions(mat):
        if isinstance(e, unreal.MaterialExpressionVertexInterpolator):
            src = mel.get_inputs_for_material_expression(mat, e)
            if src and isinstance(src[0], unreal.MaterialExpressionPreSkinnedPosition):
                pos_i = e
    assert pos_i, "the rest-pose interpolator is missing"
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    cn = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, X + 600, Y)
    cn.set_editor_property("code", CODE)
    cn.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in INPUTS:
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
    cn.set_editor_property("inputs", ins)
    uv = mel.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate, X, Y - 100)
    mel.connect_material_expressions(pos_i, "", cn, "Pos")
    mel.connect_material_expressions(uv, "", cn, "UV")
    mel.connect_material_expressions(mask, "RGBA", cn, "Mask")
    for nm, inp in (("FitShoulderL", "ShL"), ("FitShoulderR", "ShR"), ("FitBody", "Body"), ("KitLeg", "Leg")):
        mel.connect_material_expressions(find(mat, unreal.MaterialExpressionVectorParameter, nm), "RGBA", cn, inp)
    y = Y
    for nm, inp, dv in (("WrinkleA", "A", (0, 0, 0, 0)), ("WrinkleB", "B", (0, 0, 0, 0))):
        y += 120
        p = find(mat, unreal.MaterialExpressionVectorParameter, nm)
        if not p:
            p = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, X, y)
            p.set_editor_property("parameter_name", nm)
            p.set_editor_property("default_value", unreal.LinearColor(*dv))
        mel.connect_material_expressions(p, "RGBA", cn, inp)
    mel.connect_material_expressions(find(mat, unreal.MaterialExpressionScalarParameter, "FabricOn"), "", cn, "On")
    st = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, X, y + 120)
    st.set_editor_property("parameter_name", "WrinkleStrength")
    st.set_editor_property("default_value", 0.012)
    mel.connect_material_expressions(st, "", cn, "Strength")
    old_normal = mel.get_material_property_input_node(mat, MP.MP_NORMAL)
    blend = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, X + 1000, Y)
    blend.set_editor_property("code", "float3 a = normalize(A), b = normalize(B); return normalize(float3(a.xy + b.xy, a.z * b.z));")
    blend.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in ("A", "B"):
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
    blend.set_editor_property("inputs", ins)
    mel.connect_material_expressions(old_normal, "", blend, "A")
    mel.connect_material_expressions(cn, "", blend, "B")
    mel.connect_material_property(blend, "", MP.MP_NORMAL)
    log("wrinkles added")
# the fit pulls tight on a raised arm's side: its custom node gets WrinkleA as "Pose"
fit = [e for e in mel.get_material_expressions(mat)
       if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 fit" in e.get_editor_property("code")]
if fit:
    f = fit[0]
    names = [str(i.get_editor_property("input_name")) for i in f.get_editor_property("inputs")]
    if "Pose" not in names:
        ins = list(f.get_editor_property("inputs"))
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", "Pose"); ins.append(ci)
        f.set_editor_property("inputs", ins)
        mel.connect_material_expressions(find(mat, unreal.MaterialExpressionVectorParameter, "WrinkleA"), "RGBA", f, "Pose")
        log("fit reads the pose")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
