"""The crowd (stadium plan step 4): import the fans and their bake, build the fan material and the crowd's mood collection.

Make the fans first:  "D:/Blender-5.3.1/blender.exe" -b --factory-startup -P art/stadium/crowd/make_fans.py
Then headless:        UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash

/Game/Art/Stadium/Crowd/SM_Fan_A, _B, _C, _Far   the fans (no collision, no Nanite, room for the animation in their bounds)
/Game/Art/Stadium/Crowd/T_FanVAT_Pos, _Nrm      the bake (16-bit float, nearest, no mips)
/Game/Art/Stadium/Crowd/MPC_Crowd               the crowd's mood, per side: HomeMood / AwayMood (-1 dismay, 0 calm,
                                                1 into it, 2 on their feet), the one before (HomePrev / AwayPrev) and
                                                when it changed (HomeT / AwayT, game seconds)
/Game/Art/Stadium/Crowd/M_Fan                   plays each fan's clip from the bake in the vertex shader

Per-instance data (7 floats, FootballField's crowd): 0 side (0 home, 1 away, 2 neither: always calm - v2 step 4's sideline crew; 0.25 / 1.25 a side's sideline people, who never leave), 1 a random number (which clip a mood gives
this fan, skin and trouser colour, cap or not, speed), 2 the fan's phase (its loop's start, and how late a change reaches
it), 3 standing section (1: stands when calm), 4-6 shirt colour (linear).
Which clip a mood gives: -1 groan (6 in 10) or sit; 0 sit (standing section: stand); 1 clap (65 in 100, sitting or
standing as they are) or as calm; 2 cheer (half) or arms up (half). A change blends from the old clip over about half a
second, reaching each fan up to 0.35 s late.
"""
import json
import unreal

SRC = "D:/football/art/stadium/crowd/out"
DIR = "/Game/Art/Stadium/Crowd"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty
layout = json.load(open(f"{SRC}/fans_bake.json"))


def log(*a):
    unreal.log_warning("CROWD_ASSETS: " + " ".join(str(x) for x in a))


def import_file(file, name):
    t = unreal.AssetImportTask()
    t.filename, t.destination_path, t.destination_name = f"{SRC}/{file}", DIR, name
    t.automated, t.replace_existing, t.save = True, True, False
    at.import_asset_tasks([t])
    a = unreal.load_asset(f"{DIR}/{name}")
    log("imported", name, a)
    return a


# The fans.
meshes = {}
for kind in ("A", "B", "C", "Far"):
    m = import_file(f"SM_Fan_{kind}.fbx", f"SM_Fan_{kind}")
    if isinstance(m, unreal.StaticMesh):
        m.set_editor_property("positive_bounds_extension", unreal.Vector(60, 60, 80))
        m.set_editor_property("negative_bounds_extension", unreal.Vector(60, 60, 10))
        try:
            ns = m.get_editor_property("nanite_settings")
            ns.set_editor_property("enabled", False)
            m.set_editor_property("nanite_settings", ns)
        except Exception as e:
            log("nanite", e)
        lib = getattr(unreal, "EditorStaticMeshLibrary", None)
        if lib:
            log("mesh", kind, "uv channels", lib.get_num_uv_channels(m, 0), "verts", lib.get_number_verts(m, 0))
        eal.save_loaded_asset(m)
    meshes[kind] = m

# The bake.
TC = unreal.TextureCompressionSettings
vat = {}
for which in ("Pos", "Nrm"):
    tx = import_file(f"T_FanVAT_{which}.exr", f"T_FanVAT_{which}")
    tx.set_editor_property("srgb", False)
    tx.set_editor_property("compression_settings", TC.TC_HDR)
    tx.set_editor_property("filter", unreal.TextureFilter.TF_NEAREST)
    tx.set_editor_property("mip_gen_settings", unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
    tx.set_editor_property("never_stream", True)
    tx.set_editor_property("address_x", unreal.TextureAddress.TA_CLAMP)
    tx.set_editor_property("address_y", unreal.TextureAddress.TA_CLAMP)
    eal.save_loaded_asset(tx)
    vat[which] = tx

# The mood collection.
mpc_path = f"{DIR}/MPC_Crowd"
if eal.does_asset_exist(mpc_path):
    eal.delete_asset(mpc_path)
mpc = at.create_asset("MPC_Crowd", DIR, unreal.MaterialParameterCollection, unreal.MaterialParameterCollectionFactoryNew())
params = []
for n in ("HomeMood", "HomePrev", "HomeT", "AwayMood", "AwayPrev", "AwayT", "HomeLeave", "AwayLeave", "Flash"):  # (v2 step 6: leave, flash)
    p = unreal.CollectionScalarParameter()
    p.set_editor_property("parameter_name", n)
    p.set_editor_property("default_value", 0.0)
    params.append(p)
mpc.set_editor_property("scalar_parameters", params)
eal.save_loaded_asset(mpc)

# The material.
mat_path = f"{DIR}/M_Fan"
if eal.does_asset_exist(mat_path):
    eal.delete_asset(mat_path)
mat = at.create_asset("M_Fan", DIR, unreal.Material, unreal.MaterialFactoryNew())
mat.set_editor_property("used_with_instanced_static_meshes", True)
mat.set_editor_property("tangent_space_normal", False)


def node(cls, x, y):
    return mel.create_material_expression(mat, cls, x, y)


W, ROWS, FR = layout["width"], layout["rows"], layout["frames"]
DUR = layout["loop_seconds"]
CODE = r"""
struct FanFns
{
    float Clip(float m, float r, float st)
    {
        if (m < -0.5) return r < 0.6 ? 6.0 : 0.0;
        if (m < 0.5) return st > 0.5 ? 2.0 : 0.0;
        if (m < 1.5) return r < 0.65 ? (st > 0.5 ? 3.0 : 1.0) : (st > 0.5 ? 2.0 : 0.0);
        return r < 0.5 ? 4.0 : 5.0;
    }
    float Dur(float c)
    {
        return c < 0.5 ? %(d0)f : c < 1.5 ? %(d1)f : c < 2.5 ? %(d2)f : c < 3.5 ? %(d3)f : c < 4.5 ? %(d4)f : c < 5.5 ? %(d5)f : %(d6)f;
    }
};
FanFns F;
const float side = CD0, r = CD1, phase = CD2, st = CD3;
const float mood = side > 1.5 ? 0.0 : side < 0.5 ? HM : AM;
const float prev = side > 1.5 ? 0.0 : side < 0.5 ? HP : AP;
const float t0 = side < 0.5 ? HT : AT;
const float w = saturate((T - t0 - phase * 0.35) / 0.45);
const float speed = 0.9 + 0.2 * frac(r * 7.13);
float3 P = 0, N = 0;
for (int k = 0; k < 2; ++k)
{
    const float c = k == 0 ? F.Clip(prev, r, st) : F.Clip(mood, r, st);
    const float ft = frac(T * speed / F.Dur(c) + phase) * %(fr)d.0;
    const float f0 = floor(ft), a = ft - f0, f1 = fmod(f0 + 1.0, %(fr)d.0);
    const float v0 = (c * %(fr)d.0 + f0 + 0.5) / %(rows)d.0, v1 = (c * %(fr)d.0 + f1 + 0.5) / %(rows)d.0;
    const float3 p = lerp(Texture2DSampleLevel(PosTex, PosTexSampler, float2(UV.x, v0), 0).xyz, Texture2DSampleLevel(PosTex, PosTexSampler, float2(UV.x, v1), 0).xyz, a);
    const float3 n = lerp(Texture2DSampleLevel(NrmTex, NrmTexSampler, float2(UV.x, v0), 0).xyz, Texture2DSampleLevel(NrmTex, NrmTexSampler, float2(UV.x, v1), 0).xyz, a);
    const float kw = k == 0 ? 1.0 - w : w;
    P += p * kw;
    N += n * kw;
}
Nrm = normalize(N);
// Colours: the shirt from the instance, skin and trousers from the fan's random number, a cap in the shirt colour or black.
const float s = frac(r * 3.71), q = frac(r * 5.37);
float3 skin = s < 0.2 ? float3(0.65, 0.45, 0.33) : s < 0.4 ? float3(0.52, 0.33, 0.22) : s < 0.6 ? float3(0.36, 0.22, 0.14) : s < 0.8 ? float3(0.22, 0.13, 0.08) : float3(0.72, 0.55, 0.42);
float3 pants = q < 0.35 ? float3(0.06, 0.09, 0.16) : q < 0.65 ? float3(0.03, 0.03, 0.035) : q < 0.85 ? float3(0.30, 0.25, 0.16) : float3(0.15, 0.15, 0.16);
const float3 shirt = float3(CD4, CD5, CD6);
const float3 cap = frac(r * 9.1) < 0.5 ? shirt : float3(0.03, 0.03, 0.04);
float3 col = pants;
col = lerp(col, shirt, VC.r);
col = lerp(col, skin, VC.g);
col = lerp(col, cap, VC.b);
Col = col;
// (v2 step 6) A blowout: the losing side's leavers (that side's share, HL / AL) gone - sunk into the concrete.
if (frac(side) < 0.1 && frac(r * 11.3) < (side > 1.5 ? 0.0 : side < 0.5 ? HL : AL)) P += float3(0.0, 0.0, -400.0); // (side 0.25 / 1.25: the sideline's, who stay)
return P;
""" % {"fr": FR, "rows": ROWS, **{f"d{i}": DUR[i] for i in range(7)}}

cust = node(unreal.MaterialExpressionCustom, -700, 0)
cust.set_editor_property("code", CODE)
cust.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
names = ["UV", "VC", "T", "HM", "HP", "HT", "AM", "AP", "AT", "PosTex", "NrmTex"] + [f"CD{i}" for i in range(7)] + ["HL", "AL"]
ins = []
for n in names:
    ci = unreal.CustomInput()
    ci.set_editor_property("input_name", n)
    ins.append(ci)
cust.set_editor_property("inputs", ins)
outs = []
for n in ("Nrm", "Col"):
    co = unreal.CustomOutput()
    co.set_editor_property("output_name", n)
    co.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    outs.append(co)
cust.set_editor_property("additional_outputs", outs)

uv = node(unreal.MaterialExpressionTextureCoordinate, -1100, -300)
uv.set_editor_property("coordinate_index", 1)
mel.connect_material_expressions(uv, "", cust, "UV")
vc = node(unreal.MaterialExpressionVertexColor, -1100, -200)
mel.connect_material_expressions(vc, "", cust, "VC")
tm = node(unreal.MaterialExpressionTime, -1100, -100)
mel.connect_material_expressions(tm, "", cust, "T")
y = 0
for n in ("HM", "HP", "HT", "AM", "AP", "AT", "HL", "AL"):
    full = {"HM": "HomeMood", "HP": "HomePrev", "HT": "HomeT", "AM": "AwayMood", "AP": "AwayPrev", "AT": "AwayT", "HL": "HomeLeave", "AL": "AwayLeave"}[n]
    cp = node(unreal.MaterialExpressionCollectionParameter, -1100, y)
    cp.set_editor_property("collection", mpc)
    cp.set_editor_property("parameter_name", full)
    mel.connect_material_expressions(cp, "", cust, n)
    y += 80
for which, pin in (("Pos", "PosTex"), ("Nrm", "NrmTex")):
    to = node(unreal.MaterialExpressionTextureObjectParameter, -1100, y)
    to.set_editor_property("parameter_name", f"VAT{which}")
    to.set_editor_property("texture", vat[which])
    to.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
    mel.connect_material_expressions(to, "", cust, pin)
    y += 120
for i in range(7):
    cd = node(unreal.MaterialExpressionPerInstanceCustomData, -1100, y)
    cd.set_editor_property("data_index", i)
    mel.connect_material_expressions(cd, "", cust, f"CD{i}")
    y += 80


def to_world(src_pin, x, yy):
    t = node(unreal.MaterialExpressionTransform, x, yy)
    t.set_editor_property("transform_source_type", unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL)
    t.set_editor_property("transform_type", unreal.MaterialVectorCoordTransform.TRANSFORM_WORLD)
    mel.connect_material_expressions(cust, src_pin, t, "")
    return t


wpo = to_world("", -350, 0)
mel.connect_material_property(wpo, "", MP.MP_WORLD_POSITION_OFFSET)
nw = to_world("Nrm", -350, 150)
for src, prop, yy in ((nw, MP.MP_NORMAL, 150), (cust, MP.MP_BASE_COLOR, 300)):
    vi = node(unreal.MaterialExpressionVertexInterpolator, -150, yy)
    pin = "" if src is nw else "Col"
    ok = mel.connect_material_expressions(src, pin, vi, "VS") or mel.connect_material_expressions(src, pin, vi, "")
    log("interpolator", prop, ok)
    mel.connect_material_property(vi, "PS", prop) or mel.connect_material_property(vi, "", prop)
rough = node(unreal.MaterialExpressionConstant, -150, 450)
rough.set_editor_property("r", 0.8)
mel.connect_material_property(rough, "", MP.MP_ROUGHNESS)
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("material", mat.get_path_name(), "expressions", len(mel.get_material_expressions(mat)))
