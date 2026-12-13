"""The fitted helmet on the WR, RB and LB bodies, close up from the front and the side: a check of
art/player_meshy/fit_helmet.py's numbers as the game uses them (AFootballPlayerVisual::PlaceHelmet: the helmet's place in
the mesh's component space, made relative to the head bone's reference pose and attached to it).

  UnrealEditor.exe Football.uproject "-ExecCmds=py <this file>" -windowed -ResX=1280 -ResY=720
    -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False
Writes E:/football/art/player_meshy/shots/unreal_helmets_front.png and _side.png (env SHOT_NAME, SHOT_DZ, SHOT_DIST:
other names and framings) and quits. Throwaway level; saves nothing.
"""
import json
import os
import time
import unreal

SHOTS = "E:/football/art/player_meshy/shots/"
NAME = os.environ.get("SHOT_NAME", "unreal_helmets")     # shots <NAME>_front.png / _side.png
DZ = float(os.environ.get("SHOT_DZ", "2"))                # camera height from the WR's head bone, cm (-45: the chest)
DIST = float(os.environ.get("SHOT_DIST", "520"))          # camera distance, cm
FIT = json.load(open("E:/football/art/player_meshy/fbx/helmet_fit.json"))
BODIES = ["WR", "RB", "LB", "OL", "QB", "DL"]
IDLE = "/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle"
HELMET = "/Game/Art/Equipment/Helmet/SM_FootballHelmet"
CRIMSON, GOLD = unreal.LinearColor(0.45, 0.02, 0.03, 1), unreal.LinearColor(0.75, 0.5, 0.08, 1)

unreal.SystemLibrary.execute_console_command(None, "r.TextureStreaming 0")
les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
if not les.new_level("/Temp/Helmets_%d" % int(time.time())):
    unreal.log_error("HELMETS: no throwaway level; quitting")
    unreal.SystemLibrary.quit_editor()


def spawn(cls, loc, rot=(0, 0, 0)):
    return eas.spawn_actor_from_class(cls, unreal.Vector(*loc), unreal.Rotator(*rot))


sun = spawn(unreal.DirectionalLight, (0, 0, 500), (0, -40, 210))
sun.light_component.set_editor_property("intensity", 6.0)
sun.light_component.set_editor_property("atmosphere_sun_light", True)
spawn(unreal.SkyAtmosphere, (0, 0, 0))
sky = spawn(unreal.SkyLight, (0, 0, 300))
sky.light_component.set_editor_property("real_time_capture", True)

heads = {}
for row, yaw in (("front", -90), ("side", 0)):   # -90: facing the camera at +X; 0: facing +Y, the camera sees his side
    for i, body in enumerate(BODIES):
        x = 0 if row == "front" else -2000
        a = spawn(unreal.SkeletalMeshActor, (x, (i - 1) * 90, 0), (0, 0, yaw))
        c = a.skeletal_mesh_component
        c.set_skeletal_mesh_asset(unreal.load_asset("/Game/Art/MeshyPlayer/SKM_Meshy" + body))
        f = FIT[body]
        helmet_cs = unreal.Transform(unreal.Vector(*f["location_cm"]),
                                     unreal.Rotator(f["tilt_about_x_deg_unreal"], 0, 0),   # roll = about X
                                     unreal.Vector(f["scale"], f["scale"], f["scale"]))
        bone_cs = c.get_socket_transform("head", unreal.RelativeTransformSpace.RTS_COMPONENT)
        hm = spawn(unreal.StaticMeshActor, (0, 0, 0))
        h = hm.static_mesh_component
        h.set_mobility(unreal.ComponentMobility.MOVABLE)
        h.set_static_mesh(unreal.load_asset(HELMET))
        h.attach_to_component(c, "head", unreal.AttachmentRule.KEEP_RELATIVE, unreal.AttachmentRule.KEEP_RELATIVE,
                              unreal.AttachmentRule.KEEP_RELATIVE, False)
        h.set_relative_transform(unreal.MathLibrary.make_relative_transform(helmet_cs, bone_cs), False, False)
        for slot, col in (("M_Helmet_Shell", CRIMSON), ("M_Helmet_Facemask", GOLD)):
            k = h.get_material_index(slot)
            if k >= 0:
                h.create_dynamic_material_instance(k, h.get_material(k)).set_vector_parameter_value("TeamColour", col)
        if row == "front":
            heads[body] = c

cams = {}
for row, x in (("front", 0), ("side", -2000)):
    cam = spawn(unreal.CameraActor, (x + DIST, 0, 170), (0, -3, 180))
    cam.camera_component.set_editor_property("field_of_view", 30.0)
    cams[row] = cam

state = {"ticks": 0, "shots": [(SHOTS + NAME + "_front.png", cams["front"]),
                               (SHOTS + NAME + "_side.png", cams["side"])]}


def tick(dt):
    state["ticks"] += 1
    t = state["ticks"]
    if t == 60:   # aim at head height once the pose is evaluated
        z = heads["WR"].get_socket_location("head").z
        for row, cam in cams.items():
            p = cam.get_actor_location()
            cam.set_actor_location(unreal.Vector(p.x, 0, z + DZ), False, False)
    pending = [s for s in state["shots"] if not os.path.exists(s[0])]
    if t % 300 == 0 and pending:
        unreal.AutomationLibrary.take_high_res_screenshot(1800, 700, pending[0][0], pending[0][1])
    if (not pending and t % 300 == 120) or t > 4000:
        unreal.log("HELMETS: done")
        unreal.unregister_slate_post_tick_callback(handle)
        unreal.SystemLibrary.quit_editor()


handle = unreal.register_slate_post_tick_callback(tick)
