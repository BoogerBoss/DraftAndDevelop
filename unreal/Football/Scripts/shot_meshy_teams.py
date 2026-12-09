"""Screenshot of the Meshy player in each team instance (a check for import_meshy_player.py).

  UnrealEditor.exe Football.uproject -ExecutePythonScript="<this file>" -windowed -ResX=1280 -ResY=720
    (add -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False when the
    window may sit behind others: the editor otherwise runs at a few frames a second and the shots take minutes)
Writes D:/football/art/player_meshy/unreal_teams.png and quits. Builds a throwaway level in memory; saves nothing.
Set YAW below if the players face away from the camera.
"""
import os
import time
import unreal

OUT = "D:/football/art/player_meshy/unreal_teams.png"
DST = "/Game/Art/MeshyPlayer"
TEAMS = ["MI_Player_Navy", "MI_Player_CrimsonGold", "MI_Player_GreenWhite", "MI_Player_OrangeAway"]
YAW = -90.0   # the import faces +Y; the camera looks down -X

unreal.SystemLibrary.execute_console_command(None, "r.TextureStreaming 0")   # full-resolution textures in the shot
les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
if not les.new_level("/Temp/MeshyShot_%d" % int(time.time())):   # a fresh name each run
    unreal.log_error("MESHY: no throwaway level; quitting")
    unreal.SystemLibrary.quit_editor()


def spawn(cls, loc, rot=(0, 0, 0)):
    return eas.spawn_actor_from_class(cls, unreal.Vector(*loc), unreal.Rotator(*rot))


sun = spawn(unreal.DirectionalLight, (0, 0, 500), (0, -40, 210))   # roll, pitch, yaw: from behind the camera
sun.light_component.set_editor_property("intensity", 6.0)
sun.light_component.set_editor_property("atmosphere_sun_light", True)
spawn(unreal.SkyAtmosphere, (0, 0, 0))
sky = spawn(unreal.SkyLight, (0, 0, 300))
sky.light_component.set_editor_property("real_time_capture", True)
floor = spawn(unreal.StaticMeshActor, (0, 0, 0))
floor.static_mesh_component.set_static_mesh(unreal.load_asset("/Engine/BasicShapes/Plane"))
floor.set_actor_scale3d(unreal.Vector(20, 20, 1))
floor.static_mesh_component.set_material(0, unreal.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))

mesh = unreal.load_asset(f"{DST}/SK_MeshyPlayer")
for i, name in enumerate(TEAMS):
    a = spawn(unreal.SkeletalMeshActor, (0, (i - 1.5) * 110, 0), (0, 0, YAW))
    c = a.skeletal_mesh_component
    c.set_skeletal_mesh_asset(mesh)
    c.set_material(0, unreal.load_asset(f"{DST}/Materials/{name}"))

cam = spawn(unreal.CameraActor, (520, 0, 120), (0, -4, 180))
cam.camera_component.set_editor_property("field_of_view", 60.0)

state = {"ticks": 0}


def tick(dt):
    state["ticks"] += 1
    t = state["ticks"]
    if t % 300 == 0 and not os.path.exists(OUT):   # first at 300: let shaders, textures and the sky capture settle;
        unreal.AutomationLibrary.take_high_res_screenshot(1600, 900, OUT, cam)   # again if the request was dropped
    if (os.path.exists(OUT) and t % 300 == 120) or t > 3000:
        unreal.log("MESHY_SHOT: done " + OUT)
        unreal.unregister_slate_post_tick_callback(handle)
        unreal.SystemLibrary.quit_editor()


handle = unreal.register_slate_post_tick_callback(tick)
