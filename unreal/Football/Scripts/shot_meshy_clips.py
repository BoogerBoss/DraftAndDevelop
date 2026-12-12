"""The Meshy player on the mannequin skeleton beside the mannequin, frozen at the same moment of game clips: a check
that the re-skin (art/player_meshy/reskin_to_mannequin.py) plays the clips right.

  UnrealEditor.exe Football.uproject "-ExecCmds=py <this file>" -windowed -ResX=1280 -ResY=720
    (add -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False when the
    window may sit behind others: the editor otherwise runs at a few frames a second and the shots take minutes)
Writes D:/football/art/player_meshy/unreal_clips.png (and _close.png) and quits. Throwaway level; saves nothing.
"""
import os
import time
import unreal

BODY = os.environ.get("MESHY_BODY", "")   # e.g. WR / RB / LB: SKM_Meshy<BODY> (import_meshy_bodies.py), shots named after it
OUT = "D:/football/art/player_meshy/unreal_clips%s.png" % ("_" + BODY if BODY else "")
CLOSE = OUT.replace(".png", "_close.png")
MANNY = "/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple"
MESHY = "/Game/Art/MeshyPlayer/SKM_Meshy%s" % (BODY or "Player")
# MESHY_SIDE=1 in the environment: the standing and running clips in profile (posture check), to <OUT>_side.png.
SIDE = os.environ.get("MESHY_SIDE") == "1"
if SIDE:
    OUT = OUT.replace(".png", "_side.png")
    CLOSE = OUT.replace(".png", "_close.png")
CLIPS = [  # (asset, fraction of its length)
    ("/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Fwd", 0.3),
    ("/Game/Animation/QB/QB_ThrowMocap", 0.45),
    ("/Game/Animation/Contact/M_relaxed_ragdoll_tackle_run_F_Lfoot_A", 0.35),
]
if SIDE:
    CLIPS = [("/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle", 0.0),
             ("/Game/Characters/Mannequins/Anims/Unarmed/Walk/MF_Unarmed_Walk_Fwd", 0.25),
             ("/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Fwd", 0.3)]

unreal.SystemLibrary.execute_console_command(None, "r.TextureStreaming 0")
les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
if not les.new_level("/Temp/MeshyClips_%d" % int(time.time())):   # a fresh name each run
    unreal.log_error("MESHY: no throwaway level; quitting")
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
floor.set_actor_scale3d(unreal.Vector(30, 30, 1))
floor.static_mesh_component.set_material(0, unreal.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))

hand = None
for i, (clip, frac) in enumerate(CLIPS):
    anim = unreal.load_asset(clip)
    t = anim.get_play_length() * frac
    for j, mesh in enumerate((MANNY, MESHY)):
        y = (i - 1) * 260 + (j - 0.5) * 110
        a = spawn(unreal.SkeletalMeshActor, (0, y, 0), (0, 0, 0 if SIDE else -90))   # roll, pitch, yaw: the mannequin faces +Y; turn it to the camera
        c = a.skeletal_mesh_component
        c.set_skeletal_mesh_asset(unreal.load_asset(mesh))
        c.override_animation_data(anim, False, False, t, 0.0)
        if i == 1 and j == 1:
            hand = c

cam = spawn(unreal.CameraActor, (620, 0, 130), (0, -6, 180))
cam.camera_component.set_editor_property("field_of_view", 70.0)
close = spawn(unreal.CameraActor, (0, 0, 0))
close.camera_component.set_editor_property("field_of_view", 30.0)

state = {"ticks": 0, "shots": [(OUT, cam), (CLOSE, close)]}


def tick(dt):
    state["ticks"] += 1
    t = state["ticks"]
    if t == 60 and hand:   # aim the close camera at the QB's right hand once the pose has been evaluated
        p = hand.get_socket_location("hand_r")
        close.set_actor_location(unreal.Vector(p.x + 160, p.y + 40, p.z + 20), False, False)
        close.set_actor_rotation(unreal.MathLibrary.find_look_at_rotation(close.get_actor_location(), p), False)
    pending = [s for s in state["shots"] if not os.path.exists(s[0])]
    if t % 300 == 0 and pending:
        unreal.AutomationLibrary.take_high_res_screenshot(1600, 900, pending[0][0], pending[0][1])
    if (not pending and t % 300 == 120) or t > 4000:
        unreal.log("MESHY_CLIPS: done")
        unreal.unregister_slate_post_tick_callback(handle)
        unreal.SystemLibrary.quit_editor()


handle = unreal.register_slate_post_tick_callback(tick)
