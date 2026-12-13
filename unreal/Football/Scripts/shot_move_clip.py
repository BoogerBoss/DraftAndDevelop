"""A clip as a strip of frozen moments in profile on a Meshy body, with another clip's strip under it for comparison
(Rob 2026-12-08: the new hurdle over the old one).

  UnrealEditor.exe Football.uproject "-ExecCmds=py <this file>" -windowed -ResX=1280 -ResY=720
    -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False
Env: MOVE_CLIPS "asset@from@to;asset@from@to" (seconds; one row each, top first), MOVE_BODY (default RB: SKM_Meshy<BODY>),
MOVE_N (moments a row, default 8), MOVE_SHOT (the png). Throwaway level; saves nothing; quits.
"""
import os
import time
import unreal

ROWS = [r.split("@") for r in os.environ.get("MOVE_CLIPS", "").split(";") if r]
BODY = "/Game/Art/MeshyPlayer/SKM_Meshy%s" % os.environ.get("MOVE_BODY", "RB")
N = int(os.environ.get("MOVE_N", "8"))
OUT = os.environ.get("MOVE_SHOT", "E:/football/art/moves/shots/move.png")
os.makedirs(os.path.dirname(OUT), exist_ok=True)

unreal.SystemLibrary.execute_console_command(None, "r.TextureStreaming 0")
les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
if not les.new_level("/Temp/MoveClip_%d" % int(time.time())):
    unreal.log_error("MOVE: no throwaway level; quitting")
    unreal.SystemLibrary.quit_editor()


def spawn(cls, loc, rot=(0, 0, 0)):
    return eas.spawn_actor_from_class(cls, unreal.Vector(*loc), unreal.Rotator(*rot))


sun = spawn(unreal.DirectionalLight, (0, 0, 500), (0, -40, 210))
sun.light_component.set_editor_property("intensity", 6.0)
sun.light_component.set_editor_property("atmosphere_sun_light", True)
spawn(unreal.SkyAtmosphere, (0, 0, 0))
sky = spawn(unreal.SkyLight, (0, 0, 300))
sky.light_component.set_editor_property("real_time_capture", True)
floor = spawn(unreal.StaticMeshActor, (0, 0, 0))
floor.static_mesh_component.set_static_mesh(unreal.load_asset("/Engine/BasicShapes/Plane"))
floor.set_actor_scale3d(unreal.Vector(80, 80, 1))
floor.static_mesh_component.set_material(0, unreal.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))

GAP, ROW = 150.0, 4000.0   # cm between moments; rows far apart, a camera each (out_<row>.png)
shots = []
for r, (clip, t0, t1) in enumerate(ROWS):
    anim = unreal.load_asset(clip)
    t0, t1 = float(t0), min(float(t1), anim.get_play_length())
    for k in range(N):
        t = t0 + (t1 - t0) * k / max(1, N - 1)
        x = (k - (N - 1) / 2) * GAP
        # the mesh faces the actor's +Y (the mannequin's forward); yaw -90 turns it to +X: profile to a camera at -Y
        a = spawn(unreal.SkeletalMeshActor, (x, r * ROW, 0), (0, 0, -90))
        c = a.skeletal_mesh_component
        c.set_skeletal_mesh_asset(unreal.load_asset(BODY))
        c.override_animation_data(anim, False, False, t, 0.0)
    cam = spawn(unreal.CameraActor, (0, r * ROW - 1450, 110), (0, -2, 90))
    cam.camera_component.set_editor_property("field_of_view", 50.0)
    shots.append((OUT.replace(".png", "_%d.png" % r), cam))
state = {"ticks": 0}


def tick(dt):
    state["ticks"] += 1
    t = state["ticks"]
    pending = [s for s in shots if not os.path.exists(s[0])]
    if t % 300 == 0 and pending:
        unreal.AutomationLibrary.take_high_res_screenshot(2400, 700, pending[0][0], pending[0][1])
    if (not pending and t % 300 == 120) or t > 4000:
        unreal.log("MOVE_SHOT: done")
        unreal.unregister_slate_post_tick_callback(handle)
        unreal.SystemLibrary.quit_editor()


handle = unreal.register_slate_post_tick_callback(tick)
