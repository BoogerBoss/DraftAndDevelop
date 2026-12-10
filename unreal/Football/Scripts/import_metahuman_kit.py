"""Import the fitted MetaHuman kits (art/metahuman_kit/make_kit.py) onto the MetaHuman body skeleton, with a team
material (metahuman-plan.md step 3).

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Env MH_KITS=MH_Pos_WR,... (default the four position bodies). Reads art/metahuman_kit/fbx/SKM_Kit_<name>.fbx (and
SKM_MeshyKit_<name>.fbx, the fitted Meshy uniform, with MI_MeshyKit_CrimsonGold), their cut bodies, and
textures/T_Kit_Mask.png + T_Kit_Shade.png. Writes /Game/Art/MetaHumanKit/: SKM_Kit_<name>, the two textures, and
MI_Kit_CrimsonGold (a child of the Meshy player's MI_Player_CrimsonGold, so the team colours come from the same place,
with the kit's mask and shade). Safe to re-run: replaces what it made.
"""
import os
import unreal

ART = "D:/football/art/metahuman_kit"
DST = "/Game/Art/MetaHumanKit"
SKEL = "/Game/MetaHumans/Common/Female/Medium/NormalWeight/Body/metahuman_base_skel"
TEAM_MI = "/Game/Art/MeshyPlayer/Materials/MI_Player_CrimsonGold"
NAMES = [n.strip() for n in os.environ.get("MH_KITS", "MH_Pos_WR,MH_Pos_RB,MH_Pos_QB,MH_Pos_OL").split(",") if n.strip()]
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def log(*a):
    unreal.log("KIT_IMPORT: " + " ".join(str(x) for x in a))


def task(path, name, options=None):
    t = unreal.AssetImportTask()
    t.filename = path
    t.destination_path = DST
    t.destination_name = name
    t.automated = True
    t.replace_existing = True
    t.save = False
    if options:
        t.options = options
    at.import_asset_tasks([t])
    return [eal.load_asset(p) for p in t.imported_object_paths]


tex = {}
for key, name, comp in (("mask", "T_Kit_Mask", unreal.TextureCompressionSettings.TC_VECTOR_DISPLACEMENTMAP),
                        ("shade", "T_Kit_Shade", unreal.TextureCompressionSettings.TC_GRAYSCALE)):
    t = next(o for o in task(f"{ART}/textures/{name}.png", name) if isinstance(o, unreal.Texture2D))
    t.set_editor_property("srgb", False)
    t.set_editor_property("compression_settings", comp)
    t.set_editor_property("mip_gen_settings", unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
    t.set_editor_property("filter", unreal.TextureFilter.TF_NEAREST)
    eal.save_loaded_asset(t)
    tex[key] = t
    log("texture", t.get_path_name())

mi_path = f"{DST}/MI_Kit_CrimsonGold"
mi = eal.load_asset(mi_path) if eal.does_asset_exist(mi_path) else at.create_asset(
    "MI_Kit_CrimsonGold", DST, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
mi.set_editor_property("parent", unreal.load_asset(TEAM_MI))
mel.set_material_instance_texture_parameter_value(mi, "MaskTex", tex["mask"])
mel.set_material_instance_texture_parameter_value(mi, "ShadeTex", tex["shade"])
ov = mi.get_editor_property("base_property_overrides")   # draw both sides: the inside of sleeves, hems and collar
ov.set_editor_property("override_two_sided", True)
ov.set_editor_property("two_sided", True)
mi.set_editor_property("base_property_overrides", ov)
mel.update_material_instance(mi)
eal.save_loaded_asset(mi)
log("material", mi.get_path_name())

# the Meshy uniform fitted to each body (fit_meshy_kit.py) keeps Meshy's UVs: the Meshy player's own team material,
# drawn two-sided (the uniform is an open shell)
mmi_path = f"{DST}/MI_MeshyKit_CrimsonGold"
mmi = eal.load_asset(mmi_path) if eal.does_asset_exist(mmi_path) else at.create_asset(
    "MI_MeshyKit_CrimsonGold", DST, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
mmi.set_editor_property("parent", unreal.load_asset(TEAM_MI))
ov = mmi.get_editor_property("base_property_overrides")
ov.set_editor_property("override_two_sided", True)
ov.set_editor_property("two_sided", True)
mmi.set_editor_property("base_property_overrides", ov)
mel.update_material_instance(mmi)
eal.save_loaded_asset(mmi)

skel = unreal.load_asset(SKEL)
STYLES = [("SKM_Kit_", "SKM_BodyCut_", mi), ("SKM_MeshyKit_", "SKM_MeshyBodyCut_", mmi)]
for n, (kpre, cpre, kmi) in [(n, st) for n in NAMES for st in STYLES]:
    fbx = f"{ART}/fbx/{kpre}{n}.fbx"
    if not os.path.exists(fbx):
        log("missing", fbx)
        continue
    ui = unreal.FbxImportUI()
    ui.import_mesh = True
    ui.import_as_skeletal = True
    ui.import_animations = False
    ui.import_materials = False
    ui.import_textures = False
    ui.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
    ui.skeleton = skel
    ui.skeletal_mesh_import_data.set_editor_property("import_morph_targets", False)
    mesh = next((o for o in task(fbx, f"{kpre}{n}", ui) if isinstance(o, unreal.SkeletalMesh)), None)
    if not mesh:
        log("import failed", fbx)
        continue
    slots = list(mesh.get_editor_property("materials"))
    for s in slots:
        # Rob's jersey over pads (fit_meshy_kit.py, slot "Kit_Jersey") is on the kit's mask; the rest on the style's own
        jersey_slot = "jersey" in str(s.get_editor_property("material_slot_name")).lower()
        s.set_editor_property("material_interface", mi if jersey_slot else kmi)
    mesh.set_editor_property("materials", slots)
    eal.save_loaded_asset(mesh)
    b = mesh.get_bounds()
    log(n, mesh.get_path_name(), "slots", len(slots),
        "size in %.0f x %.0f x %.0f" % (b.box_extent.x * 2 / 2.54, b.box_extent.y * 2 / 2.54, b.box_extent.z * 2 / 2.54))

    # the cut body (make_kit.py): the body without the skin under the kit, worn in place of the MetaHuman's own body
    # mesh; it takes that mesh's materials, slot by slot name
    cut_fbx = f"{ART}/fbx/{cpre}{n}.fbx"
    orig = unreal.load_asset(f"/Game/MetaHumans/{n}/Body/SKM_{n}_BodyMesh")
    if not os.path.exists(cut_fbx) or not orig:
        log("no cut body for", n)
        continue
    ui.skeletal_mesh_import_data.set_editor_property("import_morph_targets", False)
    cut = next((o for o in task(cut_fbx, f"{cpre}{n}", ui) if isinstance(o, unreal.SkeletalMesh)), None)
    if not cut:
        log("cut body import failed", cut_fbx)
        continue
    src = {str(s.get_editor_property("material_slot_name")): s.get_editor_property("material_interface")
           for s in orig.get_editor_property("materials")}
    src_list = [s.get_editor_property("material_interface") for s in orig.get_editor_property("materials")]
    cslots = list(cut.get_editor_property("materials"))
    for i, s in enumerate(cslots):
        name = str(s.get_editor_property("material_slot_name"))
        m = src.get(name) or next((v for k, v in src.items() if k.lower() in name.lower() or name.lower() in k.lower()),
                                  None) or (src_list[i] if i < len(src_list) else None)
        s.set_editor_property("material_interface", m)
        log("cut body slot", name, "->", m.get_name() if m else None)
    cut.set_editor_property("materials", cslots)
    eal.save_loaded_asset(cut)
    log(n, cut.get_path_name(), "orig slots", list(src))
log("DONE")
