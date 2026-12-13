"""Two teams' uniforms close up, dressed by the game's own code (AFootballPlayerVisual::PreviewUniform: body by slot,
home colours or road whites, stripes, numbers, the team's helmet with its logo).

  UnrealEditor.exe Football.uproject "-ExecCmds=py <this file>" -windowed -ResX=1280 -ResY=720
    -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False
Env UNIFORM_HOME / UNIFORM_AWAY: team ids from data/league/teams.json (default DC at home, TOR on the road).
Writes D:/football/art/player_meshy/shots/uniforms_[SHOT_TAG]front.png, back, side, masks, close and quits. Throwaway level.
"""
import json
import os
import time
import unreal

REPO = os.environ.get("UNIFORM_REPO") or os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")).replace("\\", "/")  # this checkout
SHOTS = os.environ.get("UNIFORM_OUT", REPO + "/art/player_meshy/shots").rstrip("/") + "/"   # (jersey_set.py: its own folder)


def strip_comments(text):
    """The league's files allow // comments outside strings (JSONC)."""
    out, in_str, i = [], False, 0
    while i < len(text):
        c = text[i]
        if in_str:
            out.append(c)
            if c == "\\":
                out.append(text[i + 1]); i += 1
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True; out.append(c)
        elif text.startswith("//", i):
            while i < len(text) and text[i] != "\n":
                i += 1
            continue
        else:
            out.append(c)
        i += 1
    return "".join(out)


TEAMS = {t["slot"]: t for t in json.loads(strip_comments(open(REPO + "/data/league/teams.json", encoding="utf-8").read()))["identities"]}
LOGOS = [l["id"] for l in json.load(open(REPO + "/data/league/logos.json", encoding="utf-8"))["logos"]]
HOME = TEAMS[os.environ.get("UNIFORM_HOME", "DC")]
AWAY = TEAMS[os.environ.get("UNIFORM_AWAY", "TOR")]
WHITE = unreal.LinearColor(0.85, 0.85, 0.85, 1)


def lin(hexstr):
    c = [int(hexstr[i:i + 2], 16) / 255 for i in (1, 3, 5)]
    c = [x / 12.92 if x <= 0.04045 else ((x + 0.055) / 1.055) ** 2.4 for x in c]
    return unreal.LinearColor(c[0], c[1], c[2], 1)


def lum(c):
    return 0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b


def dress(team, home):
    """FootballGameDirector::Dress: home in its primary, the road side in white unless the home jersey is light."""
    p, s = lin(team["primary"]), lin(team["secondary"])
    other = lin((AWAY if home else HOME)["primary"])
    jersey = p if home or lum(other) > 0.5 else WHITE
    trim = s if jersey is p else p
    logo = LOGOS.index(team["logo"]) if team.get("logo") in LOGOS else -1
    return jersey, trim, p, s, logo


les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
if not les.new_level("/Temp/Uniforms_%d" % int(time.time())):
    unreal.SystemLibrary.quit_editor()
unreal.SystemLibrary.execute_console_command(None, "r.TextureStreaming 0")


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
floor.set_actor_scale3d(unreal.Vector(200, 200, 1))
floor.static_mesh_component.set_material(0, unreal.load_asset("/Engine/BasicShapes/BasicShapeMaterial"))

NAMES = {12: "Nordquist", 88: "Okafor", 22: "Bellamy", 54: "Castellanos", 72: "Van der Berg", 94: "Ruiz"}
# (slot, number): the QB, a WR, the RB, an LB, a lineman, a defensive tackle (2026-12-08)
ROSTER = [(0, 12), (1, 88), (5, 22), (10, 54), (13, 72), (18, 94)]
GROUPS = {"front": (0, 0), "back": (-3000, 180), "side": (-6000, 90), "close": (-12000, 0), "heads": (-15000, 0),
          "ol": (-18000, 0), "detail": (-21000, 0), "detail_back": (-24000, 180)}   # x of the row, actor yaw (an actor faces +X; the camera is at +X)
for name, (x, yaw) in GROUPS.items():
    lineup = [(HOME, True, s, n) for s, n in ROSTER] + [(AWAY, False, s, n) for s, n in ROSTER]
    if name == "side":
        lineup = [(HOME, True, 10, 54), (AWAY, False, 1, 88)]
    if name == "heads":   # the helmets' fit: WR, RB, LB at home, faces three-quarter
        lineup = [(HOME, True, 1, 88), (HOME, True, 5, 22), (HOME, True, 10, 54), (HOME, True, 13, 72), (HOME, True, 18, 94)]
    if name == "ol":      # the lineman close up: at home from the front, on the road from behind
        cs, cn = (int(x) for x in os.environ.get("CLOSE_SLOT", "13,72").split(","))   # another body: CLOSE_SLOT=0,12
        lineup = [(HOME, True, cs, cn), (AWAY, False, cs, cn)]
    if name in ("detail", "detail_back"):   # (jersey v2) the cloth up close: the home LB's chest and the road WR's back
        lineup = [(HOME, True, 10, 54)] if name == "detail" else [(AWAY, False, 1, 88)]
    if name == "close":   # three-quarter close-ups: the home LB from the front, the road WR from behind
        lineup = [(HOME, True, 10, 54), (AWAY, False, 1, 88)]
    for i, (team, home, slot, num) in enumerate(lineup):
        y = (i - (len(lineup) - 1) / 2) * (95 if name != "side" else 70)
        if name in ("close", "ol"):
            y = -40 if i == 0 else 40
            yaw = 30 if i == 0 else 150
        if name == "heads":
            y, yaw = 4000 + (i - 2) * 55, 25   # off to the side: out of the other cameras' view
        a = spawn(unreal.FootballPlayerVisual, (x, y, 0), (0, 0, yaw))
        jersey, trim, p, s, logo = dress(team, home)
        a.preview_uniform(slot, home, jersey, trim, num, p, s, logo)
        if hasattr(a, "set_lettering"):   # (jersey v2 step 3) the font, the numbers' outline and a name on the back
            whites = jersey is not p
            outline = s if whites else (WHITE if lum(jersey) < 0.35 else unreal.LinearColor(0.02, 0.02, 0.03, 1))
            a.set_lettering(int(os.environ.get("UNIFORM_FONT", "0")), outline, outline, 1, NAMES.get(num, ""),
                            unreal.LinearColor(0, 0, 0, 0))
        if hasattr(a, "preview_team_kit") and "UNIFORM_V1" not in os.environ:   # (jersey v2 step 4) the team's set from data/uniforms
            a.preview_team_kit(team["slot"], int(os.environ.get("UNIFORM_SET", "0")) if home else 1, num, NAMES.get(num, ""))

# (jersey v2 step 5) the wrinkles: three home players held in a pose - a catch with the arms up, the throw, bent over in
# a tackle - so the pose-driven folds and the pull over the pads show (AFootballPlayerVisual::UpdateWrinkles each tick)
POSED = []
GROUPS["poses"] = (-27000, 0)
for i, (slot, num, anim, frac, yaw) in enumerate([(10, 54, "/Game/Animation/Moves/Move_Catch", 0.5, 20),
                                                   (0, 12, "/Game/Animation/QB/QB_ThrowRokoko", 0.42, 0),
                                                   (13, 72, "/Game/Animation/Moves/Move_DiveTackle", 0.22, -20)]):
    a = spawn(unreal.FootballPlayerVisual, (-27000, (i - 1) * 110, 0), (0, 0, yaw))
    jersey, trim, p_, s_, logo = dress(HOME, True)
    a.preview_uniform(slot, True, jersey, trim, num, p_, s_, logo)
    if hasattr(a, "preview_team_kit"):
        a.preview_team_kit(HOME["slot"], 0, num, NAMES.get(num, ""))
    sk = a.get_component_by_class(unreal.SkeletalMeshComponent)
    clip = unreal.load_asset(anim)
    if sk and clip:
        sk.set_update_animation_in_editor(True)
        sk.play_animation(clip, False)
        sk.set_play_rate(0.0)
        sk.set_position(clip.get_play_length() * frac, False)
        POSED.append(a)

# (jersey v2 step 6) wear and weather: the home LB clean, after a game of grass, and soaked with mud; the road WR muddy
# from behind
GROUPS["wear"] = (-30000, 0)
for i, (home, slot, num, dirt, wet, grass, yaw) in enumerate([(True, 10, 54, (0, 0, 0, 0), 0.0, True, 15),
                                                              (True, 10, 54, (0.8, 0.3, 0.9, 0.3), 0.0, True, 0),
                                                              (True, 10, 54, (0.9, 0.6, 1.0, 0.5), 0.9, False, -15),
                                                              (False, 1, 88, (0.2, 0.9, 0.8, 0.4), 0.6, False, 180)]):
    team = HOME if home else AWAY
    a = spawn(unreal.FootballPlayerVisual, (-30000, (i - 1.5) * 95, 0), (0, 0, yaw))
    jersey, trim, p_, s_, logo = dress(team, home)
    a.preview_uniform(slot, home, jersey, trim, num, p_, s_, logo)
    if hasattr(a, "preview_team_kit"):
        a.preview_team_kit(team["slot"], 0 if home else 1, num, NAMES.get(num, ""))
    if hasattr(a, "preview_wear"):
        a.preview_wear(unreal.LinearColor(*dirt), wet, grass)

# the facemask styles (make_facemasks.py) side by side in the home team's colours, three-quarter view: open (QB,
# receivers, DBs), standard (backs, TEs, LBs), the lineman's cage
GROUPS["masks"] = (-9000, 0)
hp, hs = lin(HOME["primary"]), lin(HOME["secondary"])
for i, name in enumerate(("SM_FootballHelmet_Open", "SM_FootballHelmet", "SM_FootballHelmet_Cage")):
    h = spawn(unreal.StaticMeshActor, (-9000, (i - 1) * 45, 150), (0, 0, -60))
    h.static_mesh_component.set_static_mesh(unreal.load_asset(f"/Game/Art/Equipment/Helmet/{name}"))
    for slot, col in ((0, hp), (1, hs)):
        mid = h.static_mesh_component.create_dynamic_material_instance(slot)
        mid.set_vector_parameter_value("TeamColour", col)
        if slot == 0:
            mid.set_vector_parameter_value("StripeColour", hs)
            mid.set_scalar_parameter_value("LogoIndex", float(dress(HOME, True)[4]))

cams = {}
for name, (x, _) in GROUPS.items():
    dist, z, fov = {"side": (300, 175, 30), "masks": (220, 150, 40), "close": (330, 150, 34), "ol": (360, 150, 34), "heads": (330, 172, 30), "detail": (110, 135, 30), "detail_back": (110, 140, 30), "poses": (520, 120, 36), "wear": (560, 120, 36)}.get(name, (1100, 120, 50))
    cam = spawn(unreal.CameraActor, (x + dist, 4000 if name == "heads" else 0, z), (0, -4 if name not in ("side", "masks", "heads") else -2, 180))
    cam.camera_component.set_editor_property("field_of_view", fov)
    cams[name] = cam

TAG = os.environ.get("SHOT_TAG", "")   # e.g. A_ -> uniforms_A_front.png (the directions' shots side by side)
shots = [(SHOTS + f"uniforms_{TAG}{n}.png", c) for n, c in cams.items()]
for f, _ in shots:
    if os.path.exists(f):
        os.remove(f)
state = {"t": 0}


def tick(dt):
    state["t"] += 1
    for a in POSED:
        if hasattr(a, "update_wrinkles"):
            a.update_wrinkles()
    pending = [s for s in shots if not os.path.exists(s[0])]
    if state["t"] % 300 == 0 and pending:
        unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, pending[0][0], pending[0][1])
    if (not pending and state["t"] % 300 == 120) or state["t"] > 5000:
        unreal.log("UNIFORMS: done")
        unreal.unregister_slate_post_tick_callback(handle)
        unreal.SystemLibrary.quit_editor()


handle = unreal.register_slate_post_tick_callback(tick)
