"""Import the prepped football helmet and build its team-colour materials.

Run headless:
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash
Safe to re-run: existing assets are replaced.
"""
import unreal

SRC = r"E:/football/football-helmet/ue_ready"
DST = "/Game/Art/Equipment/Helmet"
TEX_DST = DST + "/Textures"
MAT_DST = DST + "/Materials"

at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def log(*a):
    unreal.log("HELMET_IMPORT: " + " ".join(str(x) for x in a))


def import_file(path, dest, name=None):
    t = unreal.AssetImportTask()
    t.filename = path
    t.destination_path = dest
    if name:
        t.destination_name = name
    t.automated = True
    t.replace_existing = True
    t.save = False
    at.import_asset_tasks([t])
    return [eal.load_asset(p) for p in t.imported_object_paths]


# --- textures -------------------------------------------------------------
tex = {}
for key, fname, srgb, comp in [
    ("base", "T_FootballHelmet_BaseColor", True, unreal.TextureCompressionSettings.TC_DEFAULT),
    ("normal", "T_FootballHelmet_N", False, unreal.TextureCompressionSettings.TC_NORMALMAP),
    ("metal", "T_FootballHelmet_Metallic", False, unreal.TextureCompressionSettings.TC_MASKS),
    ("ao", "T_FootballHelmet_AO", False, unreal.TextureCompressionSettings.TC_MASKS),
]:
    objs = import_file(f"{SRC}/Textures/{fname}.png", TEX_DST, fname)
    t = next(o for o in objs if isinstance(o, unreal.Texture2D))
    t.set_editor_property("srgb", srgb)
    t.set_editor_property("compression_settings", comp)
    if key == "normal":
        t.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_WORLD_NORMAL_MAP)
    eal.save_loaded_asset(t)
    tex[key] = t
    log("texture", t.get_path_name())

# --- mesh -----------------------------------------------------------------
objs = import_file(f"{SRC}/SM_FootballHelmet.fbx", DST)
mesh = next(o for o in objs if isinstance(o, unreal.StaticMesh))
log("mesh", mesh.get_path_name(), "imported objects:", [o.get_name() for o in objs])

# --- master material ------------------------------------------------------
mat_path = f"{MAT_DST}/M_FootballHelmet"
if eal.does_asset_exist(mat_path):
    eal.delete_asset(mat_path)
mat = at.create_asset("M_FootballHelmet", MAT_DST, unreal.Material, unreal.MaterialFactoryNew())


def node(cls, x, y):
    return mel.create_material_expression(mat, cls, x, y)


def tex_node(t, x, y, stype):
    n = node(unreal.MaterialExpressionTextureSampleParameter2D, x, y)
    n.set_editor_property("texture", t)
    n.set_editor_property("sampler_type", stype)
    return n

ST = unreal.MaterialSamplerType
base = tex_node(tex["base"], -900, -300, ST.SAMPLERTYPE_COLOR); base.set_editor_property("parameter_name", "BaseColorTex")
nrm = tex_node(tex["normal"], -900, 100, ST.SAMPLERTYPE_NORMAL); nrm.set_editor_property("parameter_name", "NormalTex")
met = tex_node(tex["metal"], -900, 400, ST.SAMPLERTYPE_MASKS); met.set_editor_property("parameter_name", "MetallicTex")
ao = tex_node(tex["ao"], -900, 700, ST.SAMPLERTYPE_MASKS); ao.set_editor_property("parameter_name", "AOTex")

# Team colour as a "screen" blend: 1 - (1 - tex) * (1 - TeamColour)
# The source shell/facemask are black, so they take the team colour exactly; white logos stay white.
# TeamColour = black leaves the texture untouched (used for trim).
team = node(unreal.MaterialExpressionVectorParameter, -900, -600)
team.set_editor_property("parameter_name", "TeamColour")
team.set_editor_property("default_value", unreal.LinearColor(0, 0, 0, 1))
inv_t = node(unreal.MaterialExpressionOneMinus, -600, -300)
inv_c = node(unreal.MaterialExpressionOneMinus, -600, -600)
mul = node(unreal.MaterialExpressionMultiply, -400, -450)
scr = node(unreal.MaterialExpressionOneMinus, -200, -450)
mel.connect_material_expressions(base, "RGB", inv_t, "")
mel.connect_material_expressions(team, "", inv_c, "")
mel.connect_material_expressions(inv_t, "", mul, "A")
mel.connect_material_expressions(inv_c, "", mul, "B")
mel.connect_material_expressions(mul, "", scr, "")
mel.connect_material_property(scr, "", unreal.MaterialProperty.MP_BASE_COLOR)

rough = node(unreal.MaterialExpressionScalarParameter, -400, 250)
rough.set_editor_property("parameter_name", "Roughness")
rough.set_editor_property("default_value", 0.35)
mel.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
mel.connect_material_property(nrm, "RGB", unreal.MaterialProperty.MP_NORMAL)
mel.connect_material_property(met, "R", unreal.MaterialProperty.MP_METALLIC)
mel.connect_material_property(ao, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)
mel.recompile_material(mat)
eal.save_loaded_asset(mat)
log("material", mat.get_path_name())

# --- instances (example team: red shell, white facemask) -----------------
def make_mi(name, colour, roughness):
    p = f"{MAT_DST}/{name}"
    if eal.does_asset_exist(p):
        eal.delete_asset(p)
    mi = at.create_asset(name, MAT_DST, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    mel.set_material_instance_parent(mi, mat)
    mel.set_material_instance_vector_parameter_value(mi, "TeamColour", colour)
    mel.set_material_instance_scalar_parameter_value(mi, "Roughness", roughness)
    mel.update_material_instance(mi)
    eal.save_loaded_asset(mi)
    return mi

mis = {
    "M_Helmet_Shell": make_mi("MI_Helmet_Shell", unreal.LinearColor(0.55, 0.02, 0.02, 1), 0.25),
    "M_Helmet_Facemask": make_mi("MI_Helmet_Facemask", unreal.LinearColor(0.9, 0.9, 0.9, 1), 0.4),
    "M_Helmet_Trim": make_mi("MI_Helmet_Trim", unreal.LinearColor(0, 0, 0, 1), 0.6),
}

# assign by slot name (importer names slots after the Blender materials)
# the editor subsystem is None in headless commandlets; fall back to the static library
sm_sub = unreal.get_editor_subsystem(unreal.StaticMeshEditorSubsystem) or unreal.EditorStaticMeshLibrary
mats = list(mesh.get_editor_property("static_materials"))
for i, sm in enumerate(mats):
    slot = str(sm.material_slot_name)
    key = next((k for k in mis if slot.startswith(k)), None)
    if key:
        mesh.set_material(i, mis[key])
    log("slot", i, slot, "->", key)

# --- LODs -----------------------------------------------------------------
# Nanite handles level of detail automatically (works on moving/attached static meshes too).
# Classic reduction LODs (set_lods) fail in headless commandlets, so Nanite is the default here.
ns = mesh.get_editor_property("nanite_settings")
ns.set_editor_property("enabled", True)
mesh.set_editor_property("nanite_settings", ns)
n = "nanite"
eal.save_loaded_asset(mesh)

# the importer also made placeholder materials from the FBX slot names; nothing uses them now
for junk in ("M_Helmet_Shell", "M_Helmet_Facemask", "M_Helmet_Trim"):
    for folder in (DST, MAT_DST):
        p = f"{folder}/{junk}"
        if eal.does_asset_exist(p):
            eal.delete_asset(p)
            log("removed placeholder", p)
log("final slots", [(str(m.material_slot_name), m.material_interface.get_name() if m.material_interface else None)
                    for m in mesh.get_editor_property("static_materials")])

b = mesh.get_bounding_box()
size = b.max - b.min
log("bounds_cm", round(size.x, 1), round(size.y, 1), round(size.z, 1))
for lod in range(sm_sub.get_lod_count(mesh)):
    log("lod", lod, "verts", sm_sub.get_number_verts(mesh, lod))
log("DONE lods=", n)

