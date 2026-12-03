"""Build the game map /Game/Maps/Stadium (3D roadmap step 1): the sky, the sun, a sky light, fog, post-process and
the ground out to the horizon. The field, its painting and the bowl of stands are drawn by the game itself
(FootballField: the field is redrawn round each snap, so the stands move with it).

Headless:
  UnrealEditor-Cmd.exe <uproject> -run=pythonscript -script=<this file>
"""
import unreal

MAP = "/Game/Maps/Stadium"


def log(*a):
    unreal.log("STADIUM_MAP: " + " ".join(str(x) for x in a))


def spawn(cls, loc=(0, 0, 0), rot=(0, 0, 0), label=None):
    a = unreal.EditorLevelLibrary.spawn_actor_from_class(cls, unreal.Vector(*loc), unreal.Rotator(*rot))
    if label:
        a.set_actor_label(label)
    return a


def main():
    eal = unreal.EditorAssetLibrary
    if eal.does_asset_exist(MAP):
        log("replacing", MAP)
        eal.delete_asset(MAP)
    world = unreal.EditorLoadingAndSavingUtils.new_blank_map(False)
    log("new map", world)

    # The sun: late afternoon, from behind the home sideline, driving the sky atmosphere.
    sun = spawn(unreal.DirectionalLight, (0, 0, 2000), (0, -38, -35), "Sun")
    lc = sun.get_component_by_class(unreal.DirectionalLightComponent)
    lc.set_mobility(unreal.ComponentMobility.MOVABLE)
    lc.set_editor_property("intensity", 9.0)
    lc.set_editor_property("atmosphere_sun_light", True)
    lc.set_editor_property("light_color", unreal.Color(255, 244, 228, 255))

    spawn(unreal.SkyAtmosphere, (0, 0, 0), (0, 0, 0), "SkyAtmosphere")

    sky = spawn(unreal.SkyLight, (0, 0, 1500), (0, 0, 0), "SkyLight")
    sc = sky.get_component_by_class(unreal.SkyLightComponent)
    sc.set_mobility(unreal.ComponentMobility.MOVABLE)
    sc.set_editor_property("real_time_capture", True)
    sc.set_editor_property("intensity", 1.0)

    fog = spawn(unreal.ExponentialHeightFog, (0, 0, -100), (0, 0, 0), "Fog")
    fc = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
    fc.set_editor_property("fog_density", 0.004)
    fc.set_editor_property("fog_height_falloff", 0.15)

    try:
        spawn(unreal.VolumetricCloud, (0, 0, 0), (0, 0, 0), "Clouds")
    except Exception as e:  # (not essential)
        log("no clouds:", e)

    # Post-process: unbound, a fixed exposure (the project has auto exposure off) and a little grading.
    pp = spawn(unreal.PostProcessVolume, (0, 0, 0), (0, 0, 0), "PostProcess")
    pp.set_editor_property("unbound", True)
    s = pp.get_editor_property("settings")
    s.set_editor_property("override_auto_exposure_method", True)
    s.set_editor_property("auto_exposure_method", unreal.AutoExposureMethod.AEM_MANUAL)
    s.set_editor_property("override_auto_exposure_apply_physical_camera_exposure", True)
    s.set_editor_property("auto_exposure_apply_physical_camera_exposure", False)
    s.set_editor_property("override_auto_exposure_bias", True)
    s.set_editor_property("auto_exposure_bias", 0.0)  # with auto exposure off and a 9 lux sun, as the old maps were lit
    s.set_editor_property("override_bloom_intensity", True)
    s.set_editor_property("bloom_intensity", 0.4)
    s.set_editor_property("override_vignette_intensity", True)
    s.set_editor_property("vignette_intensity", 0.25)
    s.set_editor_property("override_color_saturation", True)
    s.set_editor_property("color_saturation", unreal.Vector4(1.08, 1.08, 1.08, 1.0))
    pp.set_editor_property("settings", s)

    # The ground out to the horizon (below the game's apron and turf).
    cube = unreal.load_asset("/Engine/BasicShapes/Plane.Plane")
    ground = spawn(unreal.StaticMeshActor, (0, 0, -120), (0, 0, 0), "Ground")
    gc = ground.static_mesh_component
    gc.set_static_mesh(cube)
    ground.set_actor_scale3d(unreal.Vector(2000, 2000, 1))
    base = unreal.load_asset("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")
    mi_path = "/Game/Maps/MI_StadiumGround"
    if eal.does_asset_exist(mi_path):
        mi = unreal.load_asset(mi_path)
    else:
        at = unreal.AssetToolsHelpers.get_asset_tools()
        mi = at.create_asset("MI_StadiumGround", "/Game/Maps", unreal.MaterialInstanceConstant,
                             unreal.MaterialInstanceConstantFactoryNew())
    unreal.MaterialEditingLibrary.set_material_instance_parent(mi, base)
    unreal.MaterialEditingLibrary.set_material_instance_vector_parameter_value(mi, "Color", unreal.LinearColor(0.06, 0.07, 0.06, 1))
    eal.save_loaded_asset(mi)
    gc.set_material(0, mi)

    ok = unreal.EditorLoadingAndSavingUtils.save_map(world, MAP)
    log("saved", MAP, ok)


main()
