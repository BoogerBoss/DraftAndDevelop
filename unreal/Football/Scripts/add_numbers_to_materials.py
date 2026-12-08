"""Jersey and helmet numbers drawn into the materials (Rob 2026-12-07: "the numbers can't be adhered to the body?"),
replacing the flat text cards that stood off the jersey.

Make the digits first:  py unreal/Football/Scripts/make_digit_atlas.py      (art/player_meshy/textures/T_Digits.png)
Then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Each material is edited once (one that already has the Number parameter is left alone); the texture re-imports.

M_PlayerTeam: up to four numbers (chest, back, both sleeves) projected onto the body in its rest pose
  (PreSkinnedLocalPosition, the mesh's own space before the skeleton moves it): a number stays where it was printed
  and bends, stretches and creases with the jersey, shaded by the jersey's own folds (ShadeTex x 2) and knit. Only on
  the jersey (MaskTex red). Per number i: NumC<i> = centre (cm, the asset's space) and height in alpha (0 = off),
  NumN<i> = the way the number faces and in alpha how deep behind its centre it still prints, NumV<i> = its up. The
  game sets these per body (AFootballPlayerVisual::PlaceNumbers) and Number (-1 none) and NumberInk per player.
M_FootballHelmet: one number low on the back of the shell (the helmet's own space, cm before its scale), HelmetNumber
  (-1 none) and HelmetNumberInk set per player.
"""
import unreal

ART = "E:/football/art/player_meshy"
TEX_DST = "/Game/Art/MeshyPlayer/Textures"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
MP = unreal.MaterialProperty


def log(*a):
    unreal.log("NUMBERS_IMPORT: " + " ".join(str(x) for x in a))


t = unreal.AssetImportTask()
t.filename, t.destination_path, t.destination_name = f"{ART}/textures/T_Digits.png", TEX_DST, "T_Digits"
t.automated, t.replace_existing = True, True
at.import_asset_tasks([t])
digits = unreal.load_asset(f"{TEX_DST}/T_Digits")
digits.set_editor_property("srgb", False)
digits.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_VECTOR_DISPLACEMENTMAP)
eal.save_loaded_asset(digits)
log("texture", digits.get_path_name())


def custom(mat, code, inputs, x, y):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionCustom, x, y)
    n.set_editor_property("code", code)
    n.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    ins = []
    for i in inputs:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", i)
        ins.append(ci)
    n.set_editor_property("inputs", ins)
    return n


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


def scalar(mat, name, v, x, y):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", v)
    return n


def vector(mat, name, v, x, y):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", unreal.LinearColor(*v))
    return n


def texobj(mat, name, x, y):
    n = mel.create_material_expression(mat, unreal.MaterialExpressionTextureObjectParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("texture", digits)
    return n


# The digit lookup shared by both materials: number n's box is h tall and ASPECT h a digit wide (T_Digits' cells, 0.8,
# squeezed: a two-digit number about 1.3 times as wide as it is tall, as jerseys have it); uv in
# the box (u right, v down), gx / gy its screen gradients.
DIGIT = """const float ASPECT = 0.65;
int n = (int)round(Number);
int tens = n >= 10 ? (n / 10) % 10 : -1;
int ones = n % 10;
float digits = tens >= 0 ? 2 : 1;
"""
SAMPLE = """float k = uv.x * digits;
int digit = (tens >= 0 && k < 1) ? tens : ones;
float2 sc = float2(digits / 10, 1);
ink = max(ink, Texture2DSampleGrad(Digits, DigitsSampler, float2((digit + frac(k)) / 10, uv.y), gx * sc, gy * sc).r);
"""

PLAYER_CODE = ("float3 c = Base;\nif (Number < 0) return c;\n" + DIGIT + """float3 Nrm = normalize(Nor);
float3 dx = ddx(Pos), dy = ddy(Pos);
float4 Cs[4] = {C0, C1, C2, C3};
float4 Ns[4] = {N0, N1, N2, N3};
float3 Vs[4] = {V0.xyz, V1.xyz, V2.xyz, V3.xyz};
float sh = 0;
float3 t = 0;   // T_Digits: r the face, g the face and its outline, b the stitching (tackle twill)
[unroll] for (int i = 0; i < 4; ++i)
{
    float h = Cs[i].w;
    if (h <= 0) continue;
    float3 N = Ns[i].xyz, V = Vs[i], U = cross(V, -N);   // U: to the right as you look at the number
    float w = h * ASPECT * digits;
    float3 d = Pos - Cs[i].xyz;
    float2 uv = float2(dot(d, U) / w + 0.5, 0.5 - dot(d, V) / h);
    if (any(uv < 0) || any(uv > 1) || dot(d, N) < -Ns[i].w || dot(Nrm, N) < 0.5) continue;   // not round the sides, where it would stretch
    float2 gx = float2(dot(dx, U) / w, -dot(dx, V) / h), gy = float2(dot(dy, U) / w, -dot(dy, V) / h);
    float k = uv.x * digits;
    int digit = (tens >= 0 && k < 1) ? tens : ones;
    float2 sc = float2(digits / 10, 1);
    t = max(t, Texture2DSampleGrad(Digits, DigitsSampler, float2((digit + frac(k)) / 10, uv.y), gx * sc, gy * sc).rgb);
    // the twill stands off the jersey: a soft shadow just below and right of the outline (light from above)
    float2 o = uv - float2(0.012 / digits, 0.03);
    float ko = o.x * digits;
    int dg = (tens >= 0 && ko < 1) ? tens : ones;
    if (all(o > 0) && all(o < 1))
        sh = max(sh, Texture2DSampleGrad(Digits, DigitsSampler, float2((dg + frac(ko)) / 10, o.y), gx * sc * 3, gy * sc * 3).g);
}
c *= 1 - 0.3 * saturate(sh - t.g) * Mask.r;
// the outline layer, the face over it (both shaded like the cloth), the stitching a darker thread round each edge
c = lerp(c, Outline * Shade * 2, t.g * Mask.r);
c = lerp(c, Ink * Shade * 2.1, t.r * Mask.r);
return c * (1 - 0.35 * t.b * Mask.r);""")
HELMET_CODE = ("float3 c = Base;\nif (Number < 0) return c;\n" + DIGIT + """float3 N = normalize(Nn.xyz), V = normalize(float3(0, 0, 1) - N * N.z), U = cross(V, -N);
float h = C.w, w = h * ASPECT * digits;
float3 d = P - C.xyz;
float2 uv = float2(dot(d, U) / w + 0.5, 0.5 - dot(d, V) / h);
if (any(uv < 0) || any(uv > 1) || dot(d, N) < -Nn.w) return c;
float3 dx = ddx(P), dy = ddy(P);
float2 gx = float2(dot(dx, U) / w, -dot(dx, V) / h), gy = float2(dot(dy, U) / w, -dot(dy, V) / h);
float ink = 0;
""" + SAMPLE + "return lerp(c, Ink, ink);")


def refresh(mat, marker, code):
    """A rerun: the number node's code again (the materials' nodes and wiring stay)."""
    for e in mel.get_material_expressions(mat):
        if isinstance(e, unreal.MaterialExpressionCustom) and marker in e.get_editor_property("code"):
            e.set_editor_property("code", code)
            mel.recompile_material(mat)
            eal.save_loaded_asset(mat)
            log(mat.get_name(), "number code refreshed")
            return


# ---- M_PlayerTeam --------------------------------------------------------------------------------------------------
mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
if "Number" in [str(n) for n in mel.get_scalar_parameter_names(mat)]:
    log("M_PlayerTeam already has the numbers")
    if "NumberOutline" in [str(n) for n in mel.get_vector_parameter_names(mat)]:
        refresh(mat, "Cs[4]", PLAYER_CODE)
    else:
        # the tackle-twill number (an Outline input): the node again with its old wiring plus the outline colour
        old = next(e for e in mel.get_material_expressions(mat)
                   if isinstance(e, unreal.MaterialExpressionCustom) and "Cs[4]" in e.get_editor_property("code"))
        ins = mel.get_inputs_for_material_expression(mat, old)
        names = ["Base", "Pos", "Nor", "Mask", "Shade", "Number", "Ink", "Digits",
                 "C0", "N0", "V0", "C1", "N1", "V1", "C2", "N2", "V2", "C3", "N3", "V3"]
        pins = {"Mask": "RGBA", "Shade": "R"}
        knit_mul = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)
        mel.delete_material_expression(mat, old)
        outline = vector(mat, "NumberOutline", (0.02, 0.02, 0.03, 1), -1400, 3920)
        cn = custom(mat, PLAYER_CODE, names + ["Outline"], -600, 3600)
        for n, e in zip(names, ins):
            pin = pins.get(n, "RGBA" if n[0] in "CN" and n[1:].isdigit() else "")
            mel.connect_material_expressions(e, pin, cn, n)
        mel.connect_material_expressions(outline, "", cn, "Outline")
        mel.connect_material_expressions(cn, "", knit_mul, "A")
        mel.recompile_material(mat)
        eal.save_loaded_asset(mat)
        log("M_PlayerTeam: tackle-twill numbers (outline input added)")
else:
    knit_mul = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)
    before = mel.get_inputs_for_material_expression(mat, knit_mul)[0]     # the stripes (add_trim_and_logos.py)
    mask = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "MaskTex")
    shade = find(mat, unreal.MaterialExpressionTextureSampleParameter2D, "ShadeTex")
    pos = mel.create_material_expression(mat, unreal.MaterialExpressionPreSkinnedPosition, -1400, 3600)
    nor = mel.create_material_expression(mat, unreal.MaterialExpressionPreSkinnedNormal, -1400, 3700)
    pos_i = mel.create_material_expression(mat, unreal.MaterialExpressionVertexInterpolator, -1200, 3600)
    nor_i = mel.create_material_expression(mat, unreal.MaterialExpressionVertexInterpolator, -1200, 3700)
    mel.connect_material_expressions(pos, "", pos_i, "")
    mel.connect_material_expressions(nor, "", nor_i, "")
    number = scalar(mat, "Number", -1.0, -1400, 3800)
    ink = vector(mat, "NumberInk", (0.9, 0.9, 0.9, 1), -1400, 3880)
    outline = vector(mat, "NumberOutline", (0.02, 0.02, 0.03, 1), -1400, 3920)
    atlas = texobj(mat, "DigitAtlas", -1400, 3960)
    vecs = {}
    for i in range(4):
        vecs[f"NumC{i}"] = vector(mat, f"NumC{i}", (0, 0, 0, 0), -1400, 4100 + 240 * i)
        vecs[f"NumN{i}"] = vector(mat, f"NumN{i}", (0, 1, 0, 8), -1400, 4180 + 240 * i)
        vecs[f"NumV{i}"] = vector(mat, f"NumV{i}", (0, 0, 1, 0), -1400, 4260 + 240 * i)
    code = PLAYER_CODE
    cn = custom(mat, code, ["Base", "Pos", "Nor", "Mask", "Shade", "Number", "Ink", "Digits",
                            "C0", "N0", "V0", "C1", "N1", "V1", "C2", "N2", "V2", "C3", "N3", "V3", "Outline"], -600, 3600)
    mel.connect_material_expressions(outline, "", cn, "Outline")
    mel.connect_material_expressions(before, "", cn, "Base")
    mel.connect_material_expressions(pos_i, "", cn, "Pos")
    mel.connect_material_expressions(nor_i, "", cn, "Nor")
    mel.connect_material_expressions(mask, "RGBA", cn, "Mask")
    mel.connect_material_expressions(shade, "R", cn, "Shade")
    mel.connect_material_expressions(number, "", cn, "Number")
    mel.connect_material_expressions(ink, "", cn, "Ink")
    mel.connect_material_expressions(atlas, "", cn, "Digits")
    for i in range(4):
        mel.connect_material_expressions(vecs[f"NumC{i}"], "RGBA", cn, f"C{i}")
        mel.connect_material_expressions(vecs[f"NumN{i}"], "RGBA", cn, f"N{i}")
        mel.connect_material_expressions(vecs[f"NumV{i}"], "", cn, f"V{i}")
    mel.connect_material_expressions(cn, "", knit_mul, "A")
    mel.recompile_material(mat)
    eal.save_loaded_asset(mat)
    log("M_PlayerTeam: numbers added")

# ---- M_FootballHelmet: the number on the back of the shell ----------------------------------------------------------
hmat = unreal.load_asset("/Game/Art/Equipment/Helmet/Materials/M_FootballHelmet")
if "HelmetNumber" in [str(n) for n in mel.get_scalar_parameter_names(hmat)]:
    log("M_FootballHelmet already has the number")
    refresh(hmat, "Nn.w", HELMET_CODE)
else:
    base = mel.get_material_property_input_node(hmat, MP.MP_BASE_COLOR)      # the stripe and logo node
    pos = find(hmat, unreal.MaterialExpressionLocalPosition)
    number = scalar(hmat, "HelmetNumber", -1.0, -900, 2400)
    ink = vector(hmat, "HelmetNumberInk", (0.9, 0.9, 0.9, 1), -900, 2480)
    atlas = texobj(hmat, "DigitAtlas", -900, 2560)
    # trim.json HELMET back_number_cm (0, -18, 8.89), facing back and a little up; 8 cm tall before the helmet's scale
    # (about 0.8: 2.5 in).
    c = vector(hmat, "HelmetNumC", (0.0, -18.4, 8.89, 8.0), -900, 2700)
    nrm = vector(hmat, "HelmetNumN", (0.0, -0.9962, 0.0872, 4.0), -900, 2780)
    code = HELMET_CODE
    cn = custom(hmat, code, ["Base", "P", "Number", "Ink", "Digits", "C", "Nn"], -300, 2400)
    mel.connect_material_expressions(base, "", cn, "Base")
    mel.connect_material_expressions(pos, "", cn, "P")
    mel.connect_material_expressions(number, "", cn, "Number")
    mel.connect_material_expressions(ink, "", cn, "Ink")
    mel.connect_material_expressions(atlas, "", cn, "Digits")
    mel.connect_material_expressions(c, "RGBA", cn, "C")
    mel.connect_material_expressions(nrm, "RGBA", cn, "Nn")
    mel.connect_material_property(cn, "", MP.MP_BASE_COLOR)
    mel.recompile_material(hmat)
    eal.save_loaded_asset(hmat)
    log("M_FootballHelmet: number added")
