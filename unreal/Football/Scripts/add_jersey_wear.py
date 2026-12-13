"""Jersey v2 step 6: wear and weather on M_PlayerTeam - grass stains and mud that build over the game, rain soaking in.

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Edits M_PlayerTeam in place; a rerun refreshes the code only.

Two custom nodes share one piece of code (Mode 0 colour, 1 roughness), laid last over the colour and the roughness:
  - WearDirt (x front, y back, z knees, w all over; 0..1, AFootballPlayerVisual::TickDirt / PushWear): where a point sits
    on the body in its rest pose picks its share - the jersey's front or back, the pants and socks round the knees, a little
    everywhere - and a cloudy noise (smears stretched along the body, as a slide leaves them) turns the share into patches:
    the more dirt, the more of the noise shows. The patch takes the soil's colour (WearSoil.rgb: grass going to mud as
    the field soaks, black crumb on artificial turf), thinner at its edges;
  - WearSoil.a, the rain on him (FootballField::PlayersWet): the cloth darker (to 0.6 of its colour) and a little more
    saturated, its roughness down toward 0.5 (a wet sheen); the skin's left alone.
WearOn: 0 (-FootballJerseyV1) leaves it all as before.
"""
import unreal

eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("JERSEY_WEAR: " + " ".join(str(x) for x in a))


CODE = """// jersey v2 wear
struct FN
{
    float hash(float3 p) { p = frac(p * 0.3183099 + 0.1); p *= 17.0; return frac(p.x * p.y * p.z * (p.x + p.y + p.z)); }
    float noise(float3 x)
    {
        float3 i = floor(x), f = frac(x);
        f = f * f * (3.0 - 2.0 * f);
        return lerp(lerp(lerp(hash(i), hash(i + float3(1, 0, 0)), f.x), lerp(hash(i + float3(0, 1, 0)), hash(i + float3(1, 1, 0)), f.x), f.y),
                    lerp(lerp(hash(i + float3(0, 0, 1)), hash(i + float3(1, 0, 1)), f.x), lerp(hash(i + float3(0, 1, 1)), hash(i + float3(1, 1, 1)), f.x), f.y), f.z);
    }
    float fbm(float3 x) { return 0.5 * noise(x) + 0.3 * noise(x * 2.03 + 7.1) + 0.2 * noise(x * 4.11 + 3.3); }
};
FN fn;
float3 none = Mode > 0.5 ? Rough.xxx : C;
if (On < 0.5) return none;
float3 P = Pos;
float hem = Body.x, chest = Body.y, neck = Body.z;
float cy = 0.5 * (ShL.y + ShR.y);
float cloth = saturate((Mask.r + Mask.g) * 2.0);
float wet = Soil.a;
float front = smoothstep(cy - 3.0, cy + 3.0, P.y);
float knee = Leg.z;
// each region's share of the dirt
float torso = Mask.r * step(hem - 2.0, P.z) * (1 - smoothstep(neck - 12.0, neck - 4.0, P.z));
float share = torso * (front * Dirt.x + (1 - front) * Dirt.y);
float kneeZone = (1 - smoothstep(9.0, 16.0, abs(P.z - knee))) * step(P.z, hem);
share = max(share, kneeZone * cloth * Dirt.z * (0.55 + 0.45 * front));
float thighs = Mask.g * step(P.z, hem) * smoothstep(knee, knee + 10.0, P.z);
share = max(share, thighs * (front * Dirt.x * 0.6 + (1 - front) * Dirt.y * 0.6));
share = max(share, cloth * Dirt.w);
// the patches: smears stretched along the body (slides), the more dirt the more of the noise shows
float n = fn.fbm(P * float3(0.32, 0.32, 0.12) + float3(3.7, 1.3, 0.0));
n = saturate((n - 0.5) * 2.6 + 0.5);                                   // value noise bunches round 0.5: spread it
float fine = fn.noise(P * 1.3);
float m = saturate((n - (1.0 - 0.55 * share)) * 5.0) * (0.6 + 0.4 * fine);
if (Mode > 0.5)
{
    float r = Rough;
    r = lerp(r, 0.95, m * 0.6);                       // dry soil: dull
    r = lerp(r, 0.6, wet * cloth * 0.6);               // wet cloth: a sheen
    return r.xxx;
}
float3 c = saturate(C);                           // (the cloth's colour can run past 1 before the engine clips it)
// the rain: darker, a touch more saturated
float l = dot(c, float3(0.3, 0.59, 0.11));
float3 soaked = lerp(l.xxx, c, 1.12) * lerp(0.78, 0.6, saturate(l));   // light cloth greys most (white goes see-through grey)
c = lerp(c, max(soaked, 0), wet * cloth);
// the soil, shaded by the cloth under it
float shade = saturate(l * 3.0 + 0.35);
c = lerp(c, Soil.rgb * shade * (1 - 0.3 * wet), m * cloth * lerp(0.4, 0.85, saturate(l * 2.0)));   // shows on whites, barely on dark
return c;"""

INPUTS = ["Mode", "C", "Rough", "Pos", "Mask", "Body", "ShL", "ShR", "Leg", "Dirt", "Soil", "On"]


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
existing = [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 wear" in e.get_editor_property("code")]
if existing:
    for e in existing:
        e.set_editor_property("code", CODE)
    log("code refreshed", len(existing))
else:
    X, Y = 2400, 6000
    pos_i = None
    for e in mel.get_material_expressions(mat):
        if isinstance(e, unreal.MaterialExpressionVertexInterpolator):
            src = mel.get_inputs_for_material_expression(mat, e)
            if src and isinstance(src[0], unreal.MaterialExpressionPreSkinnedPosition):
                pos_i = e
    assert pos_i, "the rest-pose interpolator is missing"
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    params = {}
    y = Y - 600
    for nm, kind, dv in (("WearOn", "s", 0.0), ("WearDirt", "v", (0, 0, 0, 0)), ("WearSoil", "v", (0.06, 0.08, 0.03, 0))):
        if kind == "s":
            p = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, X, y)
            p.set_editor_property("default_value", dv)
        else:
            p = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, X, y)
            p.set_editor_property("default_value", unreal.LinearColor(*dv))
        p.set_editor_property("parameter_name", nm)
        params[nm] = p
        y += 120
    old_colour = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)
    old_rough = mel.get_material_property_input_node(mat, MP.MP_ROUGHNESS)

    def wear(mode, yy):
        cn = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, X + 600, yy)
        cn.set_editor_property("code", CODE)
        cn.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
        ins = []
        for i in INPUTS:
            ci = unreal.CustomInput(); ci.set_editor_property("input_name", i); ins.append(ci)
        cn.set_editor_property("inputs", ins)
        m = mel.create_material_expression(mat, unreal.MaterialExpressionConstant, X + 300, yy)
        m.set_editor_property("r", float(mode))
        mel.connect_material_expressions(m, "", cn, "Mode")
        mel.connect_material_expressions(old_colour, "", cn, "C")
        mel.connect_material_expressions(old_rough, "", cn, "Rough")
        mel.connect_material_expressions(pos_i, "", cn, "Pos")
        mel.connect_material_expressions(mask, "RGBA", cn, "Mask")
        for nm, inp in (("FitBody", "Body"), ("FitShoulderL", "ShL"), ("FitShoulderR", "ShR"), ("KitLeg", "Leg")):
            mel.connect_material_expressions(find(mat, unreal.MaterialExpressionVectorParameter, nm), "RGBA", cn, inp)
        mel.connect_material_expressions(params["WearDirt"], "RGBA", cn, "Dirt")
        mel.connect_material_expressions(params["WearSoil"], "RGBA", cn, "Soil")
        mel.connect_material_expressions(params["WearOn"], "", cn, "On")
        return cn

    col = wear(0, Y)
    rough = wear(1, Y + 400)
    mel.connect_material_property(col, "", MP.MP_BASE_COLOR)
    rmask = mel.create_material_expression(mat, unreal.MaterialExpressionComponentMask, X + 1000, Y + 400)
    rmask.set_editor_property("r", True); rmask.set_editor_property("g", False); rmask.set_editor_property("b", False)
    mel.connect_material_expressions(rough, "", rmask, "")
    mel.connect_material_property(rmask, "", MP.MP_ROUGHNESS)
    log("wear added")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
