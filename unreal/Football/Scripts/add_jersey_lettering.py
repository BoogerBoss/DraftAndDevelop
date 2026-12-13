"""Jersey v2 step 3: numbers and names - each team's font, outlined numbers on the front, back and sleeves, the name on the
back (M_PlayerTeam).

Make the lettering first:  py unreal/Football/Scripts/make_glyph_atlas.py      (art/player_meshy/textures/T_Glyphs.png)
Then headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
A rerun refreshes the code. Rewrites the numbers' node (add_numbers_to_materials.py: the same spots, NumC / NumN / NumV,
printed in the rest pose so they bend and crease with the jersey) to read the glyph atlas instead of the single digit strip:
  Font          0 block, 1 condensed, 2 serif, 3 modern (data/uniforms/<team>.json "font")
  NumberInk     the numbers' fill (as before)
  NumOutline    rgb the outline round the numbers, a 1 one outline / 2 two (the second in NumOutline2), 0 none
  NumOutline2   rgb the second outline
  NameA/B/C     the name on the back, 12 letters (A=0 .. Z=25, ' 26, . 27, - 28; -1 none), 4 to a vector
  NamePlate     rgb a plate behind the name (a sewn name bar), a 1 on / 0 the letters straight on the jersey
The name sits above the back number, 2.5 in letters, its centre 1 in over the number's top (the back number was set 5 in
under the collar for it, make_trim.py), as wide as it needs up to the panel; the letters in the numbers' fill.
"""
import unreal

ART_TEX = "/Game/Art/MeshyPlayer/Textures"
REPO_TEX = None
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def log(*a):
    unreal.log("JERSEY_LETTERS: " + " ".join(str(x) for x in a))


import os
HERE = os.path.dirname(os.path.abspath(__file__)) if "__file__" in globals() else None
REPO = os.environ.get("UNIFORM_REPO") or (os.path.normpath(os.path.join(HERE, "..", "..", "..")) if HERE else "D:/football")
t = unreal.AssetImportTask()
t.filename, t.destination_path, t.destination_name = f"{REPO}/art/player_meshy/textures/T_Glyphs.png", ART_TEX, "T_Glyphs"
t.automated, t.replace_existing = True, True
at.import_asset_tasks([t])
glyphs = unreal.load_asset(f"{ART_TEX}/T_Glyphs")
glyphs.set_editor_property("srgb", False)
glyphs.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_DEFAULT)
glyphs.set_editor_property("mip_gen_settings", unreal.TextureMipGenSettings.TMGS_FROM_TEXTURE_GROUP)
eal.save_loaded_asset(glyphs)
log("texture", glyphs.get_path_name())

# The atlas (make_glyph_atlas.py): 4096 x 2048, font f's band at y 512 f, digits 256 x 256 cells, letters 128 x 256 below.
# INK: a glyph's ink height in its cell. Per font: a digit's advance (two-digit spacing) and a letter's, as shares of the
# cell's height, and how much the font is squeezed across (the jersey's numbers are narrower than the type).
CODE = """// jersey v2 lettering
float3 c = Base;
float3 Nrm = normalize(Nor);
float3 dx = ddx(Pos), dy = ddy(Pos);
const float INK = 0.74;
int f = (int)clamp(round(Font), 0, 3);
float SQUEEZE[4] = {0.80, 0.95, 0.82, 0.86};
float ADV[4] = {0.62, 0.50, 0.64, 0.58};
float LADV[4] = {0.40, 0.33, 0.40, 0.38};
float sq = SQUEEZE[f];
float3 fill = 0, out1 = 0, out2 = 0;   // coverage of each layer (max over glyphs)
// a glyph cell: x0 its left in the atlas (px), w its width (px), uv in the cell
#define TAP(X0, W, UV, GX, GY) { float2 a = float2((X0 + (UV).x * (W)) / 4096.0, (f * 512.0 + (Y0) + (UV).y * 256.0) / 2048.0); \\
    float3 s = Texture2DSampleGrad(Glyphs, GlyphsSampler, a, (GX) * float2((W) / 4096.0, 256.0 / 2048.0), (GY) * float2((W) / 4096.0, 256.0 / 2048.0)).rgb; \\
    fill = max(fill, s.rrr); out1 = max(out1, s.ggg); out2 = max(out2, s.bbb); }
if (Number >= 0)
{
    int n = (int)round(Number);
    int tens = n >= 10 ? (n / 10) % 10 : -1, ones = n % 10;
    float digits = tens >= 0 ? 2 : 1;
    float4 Cs[4] = {C0, C1, C2, C3};
    float4 Ns[4] = {N0, N1, N2, N3};
    float3 Vs[4] = {V0.xyz, V1.xyz, V2.xyz, V3.xyz};
    [unroll] for (int i = 0; i < 4; ++i)
    {
        float h = Cs[i].w;
        if (h <= 0) continue;
        float ch = h * 0.92 / INK;                 // the cell's height: the ink as tall as the old digits' (0.92 of h)
        float cw = ch * sq;                        // one cell's width on the jersey
        float adv = ch * ADV[f] * sq / 0.8;        // centre to centre of two digits
        float3 N = Ns[i].xyz, V = Vs[i], U = cross(V, -N);
        float3 d = Pos - Cs[i].xyz;
        if (dot(d, N) < -Ns[i].w || dot(Nrm, N) < 0.5) continue;
        float x = dot(d, U), y = dot(d, V);
        float gxx = dot(dx, U), gyx = dot(dy, U), gxy = -dot(dx, V), gyy = -dot(dy, V);
        [unroll] for (int k = 0; k < 2; ++k)
        {
            int digit = k == 0 ? (tens >= 0 ? tens : ones) : ones;
            if (k == 1 && tens < 0) continue;
            float cx = digits > 1 ? (k == 0 ? -0.5 : 0.5) * adv : 0;
            float2 uv = float2((x - cx) / cw + 0.5, 0.5 - y / ch);
            if (any(uv < 0) || any(uv > 1)) continue;
            float Y0 = 0;
            TAP(digit * 256.0, 256.0, uv, float2(gxx / cw, gxy / ch), float2(gyx / cw, gyy / ch));
        }
    }
    // the name, above the back number (spot 1)
    if (C1.w > 0)
    {
        float codes[12] = {NameA.x, NameA.y, NameA.z, NameA.w, NameB.x, NameB.y, NameB.z, NameB.w, NameC.x, NameC.y, NameC.z, NameC.w};
        int len = 0;
        [unroll] for (int j = 0; j < 12; ++j) if (codes[j] >= 0) len = j + 1;
        if (len > 0)
        {
            float3 N = N1.xyz, V = V1.xyz, U = cross(V, -N);
            float lh = 6.35 / INK;                                  // 2.5 in letters
            float lw = lh * 0.5 * sq;                               // a letter cell (128 x 256) on the jersey
            float ladv = lh * LADV[f] * sq / 0.8;
            float fit = min(1.0, 28.0 / (ladv * len));             // a long name narrows to 11 in across the shoulders
            ladv *= fit; lw *= fit;
            float3 centre = C1.xyz + V * (C1.w * 0.46 + 2.54 + 3.2);
            float3 d = Pos - centre;
            if (dot(d, N) > -N1.w && dot(Nrm, N) > 0.5)
            {
                float x = dot(d, U), y = dot(d, V);
                float gxx = dot(dx, U), gyx = dot(dy, U), gxy = -dot(dx, V), gyy = -dot(dy, V);
                float halfLen = 0.5 * ladv * len;
                // the plate: a rounded bar 0.5 in round the letters
                if (NamePlate.a > 0.5)
                {
                    float2 q = abs(float2(x, y)) - float2(halfLen + 1.3, 3.2 + 1.3);
                    float bar = 1 - smoothstep(-0.15, 0.15, max(q.x, q.y));
                    c = lerp(c, NamePlate.rgb * Shade * 2, bar * Mask.r);
                }
                int j = (int)floor((x + halfLen) / ladv);
                [unroll] for (int o = -1; o <= 1; ++o)
                {
                    int jj = j + o;
                    if (jj < 0 || jj >= len) continue;
                    float code = codes[jj];
                    if (code < 0 || code > 28.5) continue;   // -1 none, 99 a space
                    float cx = -halfLen + (jj + 0.5) * ladv;
                    float2 uv = float2((x - cx) / lw + 0.5, 0.5 - y / lh);
                    if (any(uv < 0) || any(uv > 1)) continue;
                    float Y0 = 256;
                    TAP(round(code) * 128.0, 128.0, uv, float2(gxx / lw, gxy / lh), float2(gyx / lw, gyy / lh));
                }
            }
        }
    }
}
float m = Mask.r;
float3 col = c;
if (Outline.a > 1.5) col = lerp(col, Outline2.rgb * Shade * 2, out2.r * m);
if (Outline.a > 0.5) col = lerp(col, Outline.rgb * Shade * 2, out1.r * m);
col = lerp(col, Ink * Shade * 2, fill.r * m);
Cover = saturate(max(fill.r, max(Outline.a > 0.5 ? out1.r : 0, Outline.a > 1.5 ? out2.r : 0)) * m);   // (jersey v2 twill)
return col;"""

NEW_INPUTS = ["Font", "Glyphs", "Outline", "Outline2", "NameA", "NameB", "NameC", "NamePlate"]


def find(mat, cls, name=None):
    for e in mel.get_material_expressions(mat):
        if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
            return e
    return None


mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
node = None
for e in mel.get_material_expressions(mat):
    if isinstance(e, unreal.MaterialExpressionCustom):
        code = e.get_editor_property("code")
        if "jersey v2 lettering" in code or "Cs[4]" in code:
            node = e
            break
assert node, "the numbers' node is missing (add_numbers_to_materials.py first)"
names = [str(i.get_editor_property("input_name")) for i in node.get_editor_property("inputs")]
if "Glyphs" not in names:
    # keep the old inputs' wiring: rename Digits (the old strip) out of the way, add the new ones at the end
    ins = list(node.get_editor_property("inputs"))
    for n in NEW_INPUTS:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        ins.append(ci)
    node.set_editor_property("inputs", ins)
    X, Y = -1700, 5200

    def vec(name, v, y):
        p = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, X, y)
        p.set_editor_property("parameter_name", name)
        p.set_editor_property("default_value", unreal.LinearColor(*v))
        return p

    font = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, X, Y)
    font.set_editor_property("parameter_name", "Font")
    font.set_editor_property("default_value", 0.0)
    tex = mel.create_material_expression(mat, unreal.MaterialExpressionTextureObjectParameter, X, Y + 100)
    tex.set_editor_property("parameter_name", "GlyphAtlas")
    tex.set_editor_property("texture", glyphs)
    src = {"Font": font, "Glyphs": tex,
           "Outline": vec("NumOutline", (0, 0, 0, 0), Y + 250), "Outline2": vec("NumOutline2", (0, 0, 0, 0), Y + 350),
           "NameA": vec("NameA", (-1, -1, -1, -1), Y + 450), "NameB": vec("NameB", (-1, -1, -1, -1), Y + 550),
           "NameC": vec("NameC", (-1, -1, -1, -1), Y + 650), "NamePlate": vec("NamePlate", (0, 0, 0, 0), Y + 750)}
    node.set_editor_property("code", CODE)
    for n, p in src.items():
        mel.connect_material_expressions(p, "" if n in ("Font", "Glyphs") else "RGBA", node, n)
    log("inputs added")
node.set_editor_property("code", CODE)
if not any(str(o.get_editor_property("output_name")) == "Cover" for o in node.get_editor_property("additional_outputs")):
    co = unreal.CustomOutput()
    co.set_editor_property("output_name", "Cover")
    co.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT1)
    node.set_editor_property("additional_outputs", [co])
    log("Cover output added")
# The lettering goes last (sewn on top: solid twill, no mesh holes, no knit through it): the colour that fed it now feeds
# what it fed, and it takes the material's final colour instead.
MP = unreal.MaterialProperty
final = mel.get_material_property_input_node(mat, MP.MP_BASE_COLOR)
worn = any(isinstance(e, unreal.MaterialExpressionCustom) and "jersey v2 wear" in e.get_editor_property("code")
           for e in mel.get_material_expressions(mat))   # the gear and the wear go over it since steps 6-7
if final != node and not worn:
    base_src = mel.get_inputs_for_material_expression(mat, node)[0]          # input 0 is Base
    for e in mel.get_material_expressions(mat):
        if e == node:
            continue
        ins = mel.get_inputs_for_material_expression(mat, e)
        names_e = mel.get_material_expression_input_names(e)
        for k, src in enumerate(ins):
            if src == node:
                mel.connect_material_expressions(base_src, "", e, names_e[k])
    mel.connect_material_expressions(final, "", node, "Base")
    mel.connect_material_property(node, "", MP.MP_BASE_COLOR)
    log("moved last")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
