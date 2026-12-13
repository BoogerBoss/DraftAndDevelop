"""Jersey v2 step 8, close-up: the numbers and names as tackle twill sewn onto the jersey - no mesh holes through them,
their own fine weave, a satin shine and a raised edge. The lettering node (add_jersey_lettering.py) reports its coverage
as a second output, Cover; this wires it into the fabric's roughness and normal passes (add_jersey_fabric.py), whose
code takes it in. Run after both (it reruns their code refresh first).

Headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
"""
import os
import runpy
import unreal

mel = unreal.MaterialEditingLibrary
eal = unreal.EditorAssetLibrary
HERE = os.path.dirname(os.path.abspath(__file__))


def log(*a):
    unreal.log("JERSEY_TWILL: " + " ".join(str(x) for x in a))


def customs(mat, tag):
    return [e for e in mel.get_material_expressions(mat)
            if isinstance(e, unreal.MaterialExpressionCustom) and tag in e.get_editor_property("code")]


# the two scripts' code (and the lettering's Cover output) first
runpy.run_path(os.path.join(HERE, "add_jersey_fabric.py"), run_name="__main__")
runpy.run_path(os.path.join(HERE, "add_jersey_lettering.py"), run_name="__main__")

mat = unreal.load_asset("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam")
letter = customs(mat, "jersey v2 lettering")[0]
assert any(str(o.get_editor_property("output_name")) == "Cover" for o in letter.get_editor_property("additional_outputs"))
for f in customs(mat, "jersey v2 fabric"):
    ins = list(f.get_editor_property("inputs"))
    srcs = mel.get_inputs_for_material_expression(mat, f)
    mode = srcs[0].get_editor_property("r") if isinstance(srcs[0], unreal.MaterialExpressionConstant) else -1
    if "Cover" not in [str(i.get_editor_property("input_name")) for i in ins]:
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", "Cover"); ins.append(ci)
        f.set_editor_property("inputs", ins)
    if mode == 0:
        mel.connect_material_expressions(srcs[0], "", f, "Cover")    # the colour pass feeds the lettering: no loop
    else:
        mel.connect_material_expressions(letter, "Cover", f, "Cover")
    log("fabric mode", mode, "wired")
# The body's own normal map (its printed knit) flattens under the lettering too, where the fabric's bump is blended over it.
BLEND = "float3 a = normalize(A), b = normalize(B); return normalize(float3(a.xy + b.xy, a.z * b.z));"
BLEND_TWILL = """// jersey v2 twill blend
float3 a = normalize(lerp(normalize(A), float3(0, 0, 1), saturate(Cover) * 0.9)), b = normalize(B);
return normalize(float3(a.xy + b.xy, a.z * b.z));"""
fabrics = customs(mat, "jersey v2 fabric")
for e in [e for e in mel.get_material_expressions(mat) if isinstance(e, unreal.MaterialExpressionCustom)]:
    code = e.get_editor_property("code")
    if code != BLEND and "jersey v2 twill blend" not in code:
        continue
    if not any(x in fabrics for x in mel.get_inputs_for_material_expression(mat, e)):
        continue
    e.set_editor_property("code", BLEND_TWILL)
    ins = list(e.get_editor_property("inputs"))
    if "Cover" not in [str(i.get_editor_property("input_name")) for i in ins]:
        ci = unreal.CustomInput(); ci.set_editor_property("input_name", "Cover"); ins.append(ci)
        e.set_editor_property("inputs", ins)
    mel.connect_material_expressions(letter, "Cover", e, "Cover")
    log("the body's normal flattened under the lettering")
# The normal now reads the lettering, so nothing on the lettering's colour path may read the pixel normal: the pants'
# sheen (a Fresnel, add_jersey_fabric.py) takes the vertex normal - it's a broad grazing-angle glow, no bump needed.
for fr in [e for e in mel.get_material_expressions(mat) if isinstance(e, unreal.MaterialExpressionFresnel)]:
    if any(isinstance(x, unreal.MaterialExpressionVertexNormalWS) for x in mel.get_inputs_for_material_expression(mat, fr)):
        continue
    vn = mel.create_material_expression(mat, unreal.MaterialExpressionVertexNormalWS, -400, 7400)
    mel.connect_material_expressions(vn, "", fr, "Normal")
    log("fresnel on the vertex normal")
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("saved")
