"""The MetaHuman test: dress MH_TestPlayer in the Meshy jersey shell (leader pose) and the Fab helmet, shoot it beside
the Meshy player, then time 22 on the field for Manny, Meshy and the MetaHuman.

  UnrealEditor.exe Football.uproject "-ExecCmds=py <this file>" -windowed -ResX=1280 -ResY=720
    "-ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False"
Needs create_metahuman.py (the built MetaHuman under /Game/MetaHumans) and import_meshy_jersey.py. Writes
E:/football/art/player_meshy/mh_*.png; the timings go to the log as "MH_TEST:" lines (each phase also runs ProfileGPU).
Env MH_NAME picks the built character (e.g. MH_TestPlayerM; shots then get its name as a prefix: mh_<name>_look.png),
MH_SKIP_TIMING=1 stops after the shots. MH_LINEUP=MH_Pos_WR,MH_Pos_RB,... instead shoots those built characters
in a row beside the Meshy player (mh_lineup*.png), logs each one's height and shoulder width from its bones
("MH_TEST: SIZE" lines), and stops. The preset's own clothes are hidden (MH_KEEP_OUTFIT=1 shows them). Env MH_YAW_HELMET / MH_PITCH_HELMET / MH_HELMET_UP turn and lift the helmet on the head (degrees / cm); MH_HELMET_SCALE sizes it (default 0.80).
Builds a throwaway level in memory; saves nothing.
"""
import os
import time
import unreal

OUT = "E:/football/art/player_meshy"
MH_DIR = "/Game/MetaHumans"
MEESHY = "/Game/Art/MeshyPlayer"
MI = f"{MEESHY}/Materials/MI_Player_CrimsonGold"
HELMET = "/Game/Art/Equipment/Helmet/SM_FootballHelmet"
IDLE = "/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle"
MANNY = "/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple"
HELMET_YAW = float(os.environ.get("MH_YAW_HELMET", "0"))
HELMET_PITCH = float(os.environ.get("MH_PITCH_HELMET", "0"))
HELMET_UP = float(os.environ.get("MH_HELMET_UP", "3"))   # at 0.80 the shell must sit 3 cm (1.2") higher to clear the skull
HELMET_SCALE = float(os.environ.get("MH_HELMET_SCALE", "0.80"))   # Fab helmet at 0.80: ~9.8" wide, ~1.6x a MetaHuman head (as a real helmet)


def log(*a):
    unreal.log("MH_TEST: " + " ".join(str(x) for x in a))


cmd = unreal.SystemLibrary.execute_console_command
cmd(None, "r.TextureStreaming 0")
cmd(None, "t.MaxFPS 0")
cmd(None, "r.VSync 0")
les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
ues = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)
eal = unreal.EditorAssetLibrary
if not les.new_level("/Temp/MHTest_%d" % int(time.time())):
    log("no throwaway level; quitting")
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

# --- assets ---------------------------------------------------------------------------------------------------------
mh_bp = None
MH_NAME = os.environ.get("MH_NAME", "")   # which built character (folder under /Game/MetaHumans); first found if unset
for p in eal.list_assets(f"{MH_DIR}/{MH_NAME}" if MH_NAME else MH_DIR, recursive=True):
    if "/Common/" in p:
        continue
    if os.path.basename(p.split(".")[0]).startswith("BP_"):
        mh_bp = unreal.load_asset(p)
        break
log("metahuman blueprint", mh_bp.get_path_name() if mh_bp else None)
jersey = unreal.load_asset(f"{MEESHY}/SKM_MeshyJersey")
meshy = unreal.load_asset(f"{MEESHY}/SKM_MeshyPlayer")
manny = unreal.load_asset(MANNY)
helmet = unreal.load_asset(HELMET)
idle = unreal.load_asset(IDLE)
mi = unreal.load_asset(MI)
# MH_KIT=meshy: the Meshy uniform fitted to each body (fit_meshy_kit.py); else the pushed-skin kit (make_kit.py)
KIT_STYLE = os.environ.get("MH_KIT", "meshy")
KIT_PREFIX, CUT_PREFIX = ("SKM_MeshyKit_", "SKM_MeshyBodyCut_") if KIT_STYLE == "meshy" else ("SKM_Kit_", "SKM_BodyCut_")
kit_mi = unreal.load_asset("/Game/Art/MetaHumanKit/MI_MeshyKit_CrimsonGold" if KIT_STYLE == "meshy"
                           else "/Game/Art/MetaHumanKit/MI_Kit_CrimsonGold")
YAW = -90.0   # the mannequin-skeleton imports face +Y; cameras below look down -X at them from +X


def skel_comps(actor):
    return list(actor.get_components_by_class(unreal.SkeletalMeshComponent))


def body_of(actor):
    comps = skel_comps(actor)
    for c in comps:
        if c.get_name().lower() == "body":
            return c
    return comps[0] if comps else None


def play_idle(comp):
    if os.environ.get("MH_NO_IDLE"):   # reference pose: tells a pose problem from a fit problem
        return False
    try:
        comp.set_animation_mode(unreal.AnimationMode.ANIMATION_SINGLE_NODE)
        comp.play_animation(idle, True)
        comp.set_update_animation_in_editor(True)   # this level is an editor world: animate it (a swapped mesh needs it)
        return True
    except Exception as e:   # an incompatible skeleton: stays in its reference pose
        log("idle failed on", comp.get_name(), e)
        return False


def plain(mesh, loc, material=None):
    a = spawn(unreal.SkeletalMeshActor, loc, (0, 0, YAW))
    c = a.skeletal_mesh_component
    c.set_skeletal_mesh_asset(mesh)
    if material:
        c.set_material(0, material)
    play_idle(c)
    return [a]


def dressed_mh(loc, first=False, yaw=0.0, kit=None, outfit=None):
    a = eas.spawn_actor_from_object(mh_bp, unreal.Vector(*loc), unreal.Rotator(0, 0, yaw))
    body = body_of(a)
    comps = skel_comps(a)
    if first:
        log("metahuman components",
            [(c.get_name(), c.get_skeletal_mesh_asset().get_path_name() if c.get_skeletal_mesh_asset() else None)
             for c in comps])
        sk = body.get_skeletal_mesh_asset() if body else None
        log("body skeleton", sk.get_editor_property("skeleton").get_path_name() if sk else None)
    # the preset's own clothes (DefaultGarment shirt + shorts) draw over the jersey shell: hide them
    # unless MH_KEEP_OUTFIT=1
    prims = list(a.get_components_by_class(unreal.PrimitiveComponent))
    if first:
        log("all primitive components", [(c.get_name(), c.get_class().get_name()) for c in prims])
    if not os.environ.get("MH_KEEP_OUTFIT"):
        for c in prims:
            sk = c.get_skeletal_mesh_asset() if isinstance(c, unreal.SkeletalMeshComponent) else None
            cls = c.get_class().get_name()
            if (sk and "/Clothing/" in sk.get_path_name()) or "Cloth" in cls or "Outfit" in cls:
                c.set_visibility(False, True)
                c.set_hidden_in_game(True, True)
                if first:
                    log("hid preset outfit", c.get_name(), cls, sk.get_path_name() if sk else "")
    for c in prims:   # under a helmet the scalp hair would poke through: hide it (beard, brows and lashes stay)
        if c.get_name() == "Hair":
            c.set_visibility(False, True)
            c.set_hidden_in_game(True, True)
    if body and kit and not os.environ.get("MH_FULL_BODY"):
        # the body with the skin under the kit cut away (make_kit.py): posed skin can't poke through what isn't there
        cut_path = kit.get_path_name().split(".")[0].replace(KIT_PREFIX, CUT_PREFIX)
        if eal.does_asset_exist(cut_path):
            body.set_skeletal_mesh_asset(unreal.load_asset(cut_path))
            if first:
                log("wearing the cut body", cut_path)
    played = play_idle(body) if body else False
    if first:
        log("idle on the metahuman body:", played)
    # the jersey shell: its own actor, snapped onto the body and driven by its pose
    j = spawn(unreal.SkeletalMeshActor, loc)
    jc = j.skeletal_mesh_component
    jc.set_skeletal_mesh_asset(kit or jersey)   # the fitted kit (step 3) if there is one, else the Meshy jersey shell
    for k in range(max(1, len(jc.get_materials()))):
        jc.set_material(k, kit_mi if kit else mi)
    j.attach_to_component(body, "", unreal.AttachmentRule.SNAP_TO_TARGET, unreal.AttachmentRule.SNAP_TO_TARGET,
                          unreal.AttachmentRule.SNAP_TO_TARGET, False)
    jc.set_leader_pose_component(body, True)
    if outfit:   # Unreal's fit (outfit_fit_test.py): a Chaos outfit on a cloth component, in place of our kit mesh
        jc.set_visibility(False, True)
        try:
            # BP_OutfitHolder (outfit_fit_test.py): an actor with one Chaos cloth component, given the outfit
            oa = eas.spawn_actor_from_class(
                eal.load_blueprint_class("/Game/Art/MetaHumanKit/Outfit/BP_OutfitHolder"), unreal.Vector(*loc))
            oa.get_component_by_class(unreal.ChaosClothComponent).set_asset(outfit)
            cc = oa.get_component_by_class(unreal.ChaosClothComponent)
            oa.attach_to_component(body, "", unreal.AttachmentRule.SNAP_TO_TARGET, unreal.AttachmentRule.SNAP_TO_TARGET,
                                   unreal.AttachmentRule.SNAP_TO_TARGET, False)
            cc.set_leader_pose_component(body, True)
            log("outfit actor", oa.get_class().get_name(), "asset", cc.get_asset().get_name() if cc.get_asset() else None)
            log("outfit on", outfit.get_name(), "component", cc.get_name())
        except Exception as e:
            log("outfit failed", outfit.get_name(), e)
    # the helmet on the head bone: placed in the world, then attached keeping it there
    head_comp = next((c for c in comps if c.get_name().lower() == "face"), body)
    hloc = body.get_socket_location("head")
    h = spawn(unreal.StaticMeshActor, (hloc.x, hloc.y, hloc.z + HELMET_UP),
              (0, HELMET_PITCH, a.get_actor_rotation().yaw + HELMET_YAW))
    h.static_mesh_component.set_static_mesh(helmet)
    h.set_actor_scale3d(unreal.Vector(HELMET_SCALE, HELMET_SCALE, HELMET_SCALE))
    h.static_mesh_component.set_mobility(unreal.ComponentMobility.MOVABLE)
    h.attach_to_component(head_comp, "head", unreal.AttachmentRule.KEEP_WORLD, unreal.AttachmentRule.KEEP_WORLD,
                          unreal.AttachmentRule.KEEP_WORLD, False)
    return [a, j, h]


if not (mh_bp and jersey and helmet):
    log("missing assets: blueprint", bool(mh_bp), "jersey", bool(jersey), "helmet", bool(helmet), "; quitting")
    unreal.SystemLibrary.quit_editor()

# --- lineup mode: several built characters in a row beside the Meshy player --------------------------------------
LINEUP = [n.strip() for n in os.environ.get("MH_LINEUP", "").split(",") if n.strip()]


def size_of(label, comp):
    """Height (head bone above the feet) and shoulder width (upper arm to upper arm), in feet/inches."""
    def p(b):
        return comp.get_socket_location(b)
    try:
        head, la, ra = p("head"), p("upperarm_l"), p("upperarm_r")
        foot = min(p("foot_l").z, p("foot_r").z, comp.get_owner().get_actor_location().z)
        h = (head.z - foot) / 2.54
        w = ((la.x - ra.x) ** 2 + (la.y - ra.y) ** 2 + (la.z - ra.z) ** 2) ** 0.5 / 2.54
        log("SIZE %-10s head height %d'%04.1f\"  shoulder joints %.1f in apart" % (label, h // 12, h % 12, w))
    except Exception as e:
        log("SIZE", label, "unreadable", e)


if LINEUP:
    row = []
    spacing = 110
    names = ["Meshy"] + LINEUP
    y0 = -(len(names) - 1) * spacing / 2
    for i, n in enumerate(names):
        y = y0 + i * spacing
        if n == "Meshy":
            acts = plain(meshy, (0, y, 0), mi)
            size_of("Meshy", acts[0].skeletal_mesh_component)
        else:
            n, _, outfit_name = n.partition("@")   # NAME@OUTFIT: Unreal's fitted outfit asset instead of our kit
            bp_path = f"{MH_DIR}/{n}/BP_{n}"
            mh_bp = unreal.load_asset(bp_path)
            if not mh_bp:
                log("no blueprint", bp_path)
                continue
            outfit = unreal.load_asset(f"/Game/Art/MetaHumanKit/Outfit/{outfit_name}") if outfit_name else None
            kit_path = f"/Game/Art/MetaHumanKit/{KIT_PREFIX}{n}"
            kit = unreal.load_asset(kit_path) if eal.does_asset_exist(kit_path) else None
            log("kit for", n, kit.get_path_name() if kit else "none (Meshy jersey shell)")
            acts = dressed_mh((0, y, 0), first=(i == 1), yaw=YAW, kit=kit, outfit=outfit)   # face the camera like Meshy
            size_of(n, body_of(acts[0]))
        row += acts
    width = len(names) * spacing
    SHOTS = [
        ("mh_lineup.png", (width * 1.15 + 150, 0, 120), (0, -3, 180), 50.0),
        ("mh_lineup_34.png", (width * 1.2 + 100, width * 0.95, 150), (0, -6, 215), 50.0),
        ("mh_lineup_back.png", (-(width * 1.15 + 150), 0, 120), (0, -3, 0), 50.0),
    ]
    for f, *_ in SHOTS:
        if os.path.exists(f"{OUT}/{f}"):
            os.remove(f"{OUT}/{f}")
    lcams = []
    for f, loc, rot, fov in SHOTS:
        c = spawn(unreal.CameraActor, loc, rot)
        c.camera_component.set_editor_property("field_of_view", fov)
        lcams.append((f"{OUT}/{f}", c))
    lst = {"t": 0, "i": 0}

    def ltick(dt):
        lst["t"] += 1
        if lst["t"] == 120:   # does each kit follow its body's pose? (the hands should match)
            for a in row:
                if isinstance(a, unreal.SkeletalMeshActor) and a.get_attach_parent_actor():
                    kc = a.skeletal_mesh_component
                    bc = kc.get_attach_parent()
                    try:
                        kh, bh = kc.get_socket_location("hand_l"), bc.get_socket_location("hand_l")
                        log("FOLLOW", kc.get_skeletal_mesh_asset().get_name(), "kit hand z %.1f body hand z %.1f" % (kh.z, bh.z),
                            "kit bones", kc.get_num_bones(), "body bones", bc.get_num_bones(),
                            "leader", kc.get_editor_property("leader_pose_component").get_name()
                            if kc.get_editor_property("leader_pose_component") else None)
                    except Exception as e:
                        log("FOLLOW check failed", e)
        if lst["i"] < len(lcams):
            f, cam = lcams[lst["i"]]
            if os.path.exists(f):
                lst["i"] += 1
            elif lst["t"] % 300 == 0:
                unreal.AutomationLibrary.take_high_res_screenshot(1600, 900, f, cam)
            if lst["t"] < 6000:
                return
        log("lineup shots done")
        log("DONE")
        unreal.unregister_slate_post_tick_callback(lhandle)
        unreal.SystemLibrary.quit_editor()

    lhandle = unreal.register_slate_post_tick_callback(ltick)


# --- stage 1: the look (a dressed MetaHuman beside the Meshy player) -------------------------------------------------
look = [] if LINEUP else dressed_mh((0, -60, 0), first=True)
# the MetaHuman blueprint faces +X? log it so the camera can be put right
if look:
    log("metahuman actor rotation", look[0].get_actor_rotation(), "forward", look[0].get_actor_forward_vector())
    look += plain(meshy, (0, 60, 0), mi)
    look += dressed_mh((0, -180, 0))   # a second, turned for a profile
    look[-3].set_actor_rotation(unreal.Rotator(0, 0, 90), False)

PFX = f"mh_{MH_NAME}_" if MH_NAME else "mh_"
SHOTS = [   # file, camera location, camera rotation (roll, pitch, yaw), fov
    (PFX + "look.png", (420, 0, 120), (0, -4, 180), 50.0),
    (PFX + "look_close.png", (160, -60, 175), (0, -8, 180), 40.0),
    (PFX + "look_34.png", (260, 180, 150), (0, -8, 215), 50.0),
] if not LINEUP else []   # lineup mode: its own shots above; leave the look shots on disk alone
for f, *_ in SHOTS:
    if os.path.exists(f"{OUT}/{f}"):
        os.remove(f"{OUT}/{f}")
cams = []
for f, loc, rot, fov in SHOTS:
    c = spawn(unreal.CameraActor, loc, rot)
    c.camera_component.set_editor_property("field_of_view", fov)
    cams.append((f"{OUT}/{f}", c))


def formation(kind):
    """22 players in two lines of 11 a yard and a half apart, the lines 3 yards apart."""
    out = []
    for side in range(2):
        for i in range(11):
            loc = (side * 275, (i - 5) * 140, 0)
            if kind == "manny":
                out += plain(manny, loc)
            elif kind == "meshy":
                out += plain(meshy, loc, mi)
            else:
                out += dressed_mh(loc)
    return out


PHASES = ["manny", "meshy", "metahuman", "meshy"]
WARM, MEASURE = 600, 600
st = {"t": 0, "shot": 0, "phase": -1, "actors": [], "start": 0, "dts": [], "results": []}


def begin_phase(i):
    for a in st["actors"]:
        eas.destroy_actor(a)
    st["actors"] = formation(PHASES[i])
    st["phase"], st["start"], st["dts"] = i, st["t"], []
    ues.set_level_viewport_camera_info(unreal.Vector(-1000, 0, 420), unreal.Rotator(0, -16, 0))
    log("phase", PHASES[i], "spawned", len(st["actors"]), "actors")


def tick(dt):
    st["t"] += 1
    t = st["t"]
    if st["shot"] < len(cams):   # stage 1: the shots, retried until each file lands
        f, cam = cams[st["shot"]]
        if os.path.exists(f):
            st["shot"] += 1
        elif t % 300 == 0:
            unreal.AutomationLibrary.take_high_res_screenshot(1600, 900, f, cam)
        if t > 6000:
            log("shots timed out")
            st["shot"] = len(cams)
        return
    if st["phase"] < 0 and os.environ.get("MH_SKIP_TIMING"):
        log("shots done; timing skipped")
        log("DONE")
        unreal.unregister_slate_post_tick_callback(handle)
        unreal.SystemLibrary.quit_editor()
        return
    if st["phase"] < 0:
        for a in look:
            eas.destroy_actor(a)
        look.clear()
        begin_phase(0)
        return
    since = t - st["start"]
    if since > WARM:
        st["dts"].append(dt)
    if since == WARM + MEASURE // 2:
        cmd(None, "ProfileGPU")
    if since >= WARM + MEASURE:
        d = sorted(st["dts"])
        mean = sum(d) / len(d) * 1000
        med = d[len(d) // 2] * 1000
        p95 = d[int(len(d) * 0.95)] * 1000
        st["results"].append((PHASES[st["phase"]], mean, med, p95))
        log(f"RESULT {PHASES[st['phase']]}: frame mean {mean:.2f} ms, median {med:.2f} ms, 95th {p95:.2f} ms")
        if st["phase"] + 1 < len(PHASES):
            begin_phase(st["phase"] + 1)
        else:
            for r in st["results"]:
                log("SUMMARY %-10s mean %.2f median %.2f p95 %.2f ms" % r)
            log("DONE")
            unreal.unregister_slate_post_tick_callback(handle)
            unreal.SystemLibrary.quit_editor()


if not LINEUP:   # lineup mode has its own tick
    handle = unreal.register_slate_post_tick_callback(tick)
