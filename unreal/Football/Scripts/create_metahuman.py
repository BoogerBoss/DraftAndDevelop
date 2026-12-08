"""Create an athletic MetaHuman test player and assemble it for UE.

Needs the full editor (editor subsystems are not available in commandlets):
  UnrealEditor.exe Football.uproject -ExecutePythonScript="<this file>" -unattended

Environment:
  MH_SURVEY=1      list the Core Data presets (/MetaHumanCharacter/Optional/Presets) with their body measurements, then quit
  MH_NAME=<name>   the character to make or reuse (default MH_TestPlayer)
  MH_PRESET=<name> start a new character as a copy of that preset (face, skin, body); a comma list ranks those
                   presets on masculine/feminine against MH_TestPlayer (the female-body test) and copies the furthest
  MH_PROBE_WARDROBE=<name>  list that character's wardrobe slot selections, then quit
  MH_STRIP_CLOTHES=1  select nothing in the clothing slots before building (whole body, no T-shirt or shorts)
  MH_BUILD_ONLY=1  body, rig and textures already saved by an earlier run: just assemble
  MH_POSITIONS=WR,RB,QB,OL  build those position bodies (POSITIONS below) in one editor session, each a copy of
                   MH_PRESET (default Bruce, so only the body differs) named MH_Pos_<key>; MH_NAME is ignored
Needs the MetaHuman Creator Core Data (engine install option) for presets, the male bodies and texture synthesis.
"""
import os, unreal, traceback

NAME = os.environ.get("MH_NAME", "MH_TestPlayer")
PRESET = os.environ.get("MH_PRESET", "")
CHAR_DIR = "/Game/Characters/MetaHumans"
BUILD_DIR = "/Game/MetaHumans"
PRESET_DIR = "/MetaHumanCharacter/Optional/Presets"

# a pro skill-position build: 6'2" (188 cm), broad shoulders and chest, solid legs (cm; names as UE 5.8 reports them)
TARGETS = {"height": 188.0, "across_shoulder": 48.0, "chest": 112.0, "waist": 86.0,
           "bicep": 40.0, "thigh": 64.0, "neck": 44.0}
# Position body templates (metahuman-plan.md step 2). Heights and girths in inches, turned into cm below; the
# sliders muscularity [-2..2], fat [-3..3] and masculine/feminine [-2 male .. 2] are unitless. Girths are the body
# under the kit (the jersey shell adds the pads). Weights are what we aim to look like, judged by eye: the MetaHuman
# API has no weight.
IN = 2.54
POSITIONS = {
    "WR": {"weight_lb": 195, "height": 72, "across_shoulder": 18.0, "chest": 41, "waist": 31.5, "bicep": 14.5,
           "thigh": 23.5, "neck": 15.5, "muscularity": 1.2, "fat": -1.2},
    "RB": {"weight_lb": 230, "height": 72, "across_shoulder": 19.0, "chest": 45, "waist": 34.5, "bicep": 16.0,
           "thigh": 27, "neck": 17.5, "muscularity": 1.7, "fat": -0.5},
    "QB": {"weight_lb": 245, "height": 76, "across_shoulder": 19.5, "chest": 45, "waist": 35.5, "bicep": 15.5,
           "thigh": 26, "neck": 17, "muscularity": 1.2, "fat": -0.3},
    "OL": {"weight_lb": 315, "height": 77, "across_shoulder": 20.5, "chest": 52, "waist": 45, "bicep": 17.5,
           "thigh": 30, "neck": 19, "muscularity": 1.0, "fat": 1.6},
}
SLIDERS = {"muscularity", "fat", "masculine/feminine"}


def position_targets(key):
    t = {k: (v if k in SLIDERS else v * IN) for k, v in POSITIONS[key].items() if k != "weight_lb"}
    t["masculine/feminine"] = -1.8
    return t


SURVEY_KEYS = ["masculine/feminine", "muscularity", "fat", "height", "across_shoulder", "chest", "waist", "hip",
               "bust_span", "underbust"]


def log(*a):
    unreal.log("MH_CREATE: " + " ".join(str(x) for x in a))


def constraint_map(mh, character):
    return {str(c.name).lower().replace(" ", "_"): c for c in mh.get_body_constraints(character)}


def survey_one(mh, character):
    """Log one character's body measurements; returns its masculine/feminine value (None if unreadable)."""
    if not mh.try_add_object_to_edit(character):
        log("SURVEY", character.get_name(), "could not open")
        return None
    try:
        cmap = constraint_map(mh, character)
        vals = []
        for k in SURVEY_KEYS:
            c = cmap.get(k)
            if c:
                vals.append("%s=%.1f[%.0f..%.0f]%s" % (k, c.target_measurement, c.min_measurement,
                                                       c.max_measurement, "*" if c.is_active else ""))
        log("SURVEY", character.get_name(), "fixed_body=%s" % character.get_editor_property("fixed_body_type"),
            " ".join(vals))
        mf = cmap.get("masculine/feminine")
        return mf.target_measurement if mf else None
    finally:
        mh.remove_object_to_edit(character)


def survey(mh, eal, names=None):
    """names: preset names to look at (all presets when None). Returns {name: masculine/feminine value}."""
    out = {}
    paths = [f"{PRESET_DIR}/{n}" for n in names] if names else sorted(eal.list_assets(PRESET_DIR, recursive=False))
    for p in paths:
        preset = eal.load_asset(p)
        if isinstance(preset, unreal.MetaHumanCharacter):
            out[preset.get_name()] = survey_one(mh, preset)
    return out


def pick_preset(mh, eal, candidates):
    """The candidate furthest from the 3 Dec test player (built on the female body) on masculine/feminine."""
    ref_path = f"{CHAR_DIR}/MH_TestPlayer"
    ref = survey_one(mh, eal.load_asset(ref_path)) if eal.does_asset_exist(ref_path) else None
    vals = {k: v for k, v in survey(mh, eal, candidates).items() if v is not None}
    if ref is None or not vals:
        log("cannot rank candidates (reference", ref, "values", vals, "); using", candidates[0])
        return candidates[0]
    best = max(vals, key=lambda k: abs(vals[k] - ref))
    log("female reference masculine/feminine", ref, "; candidates", vals, "; picked", best)
    return best


def log_body(mh, character, tag):
    """Every constraint after the fit: inactive ones read back the fitted body's own measurement."""
    cmap = constraint_map(mh, character)
    log("BODY", tag, " ".join("%s=%.1f%s" % (k, c.target_measurement, "*" if c.is_active else "")
                              for k, c in sorted(cmap.items())))


def wardrobe_slots(character):
    """The character's build-palette instance and its slot selections (wardrobe: outfit, hair, beard...)."""
    coll = character.get_editor_property("internal_collection")
    inst = coll.get_editor_property("default_instance")
    return inst, list(inst.get_slot_selection_data())


def strip_clothes(character):
    """Select nothing in the preset's clothing slots, so the build keeps the whole body (it cuts away skin under
    clothes) and brings no T-shirt or shorts. Grooms (hair, beard, brows) stay."""
    inst, data = wardrobe_slots(character)
    for d in data:
        sel = d.get_editor_property("selection")
        slot = str(sel.get_editor_property("slot_name"))
        if any(k in slot.lower() for k in ("outfit", "cloth", "garment", "skeletalmesh", "skeletal_mesh")):
            inst.set_single_slot_selection(slot, unreal.MetaHumanPaletteItemKey())
            log("stripped slot", slot)


def make_one(mh, eal, at, name, preset, targets):
    path = f"{CHAR_DIR}/{name}"
    if "," in preset and not eal.does_asset_exist(path):   # a list: rank them, take the most masculine
        preset = pick_preset(mh, eal, [n.strip() for n in preset.split(",") if n.strip()])
    if eal.does_asset_exist(path):
        character = eal.load_asset(path)
        log("reusing", path)
    elif preset:
        character = eal.duplicate_asset(f"{PRESET_DIR}/{preset}", path)
        if not character:
            raise RuntimeError(f"could not copy preset {preset}")
        log("copied preset", preset, "to", path)
    else:
        character = at.create_asset(asset_name=name, package_path=CHAR_DIR,
                                    asset_class=unreal.MetaHumanCharacter,
                                    factory=unreal.new_object(type=unreal.MetaHumanCharacterFactoryNew))
        log("created", character.get_path_name())

    if not mh.try_add_object_to_edit(character):
        raise RuntimeError("could not open character for editing")
    try:
        if os.environ.get("MH_BUILD_ONLY"):
            log("build only")
        else:
            cmap = constraint_map(mh, character)
            log("body constraints:", sorted(cmap))
            log_body(mh, character, name + " before")
            for k, v in targets.items():
                if k in cmap:
                    cmap[k].is_active = True
                    cmap[k].target_measurement = v
                    log("set", k, round(v, 1))
                else:
                    log("no constraint named", k)
            mh.set_body_constraints(character, list(cmap.values()))
            mh.commit_body_state(character)
            log_body(mh, character, name + " after")
            eal.save_loaded_asset(character)
            log("body committed")

            # Assembly needs a rigged character; auto-rigging runs on Epic's cloud service
            # (requires being signed in to an Epic account in the editor).
            rig = unreal.MetaHumanCharacterAutoRiggingRequestParams()
            rig.blocking = True
            rig.report_progress = False
            rig.rig_type = unreal.MetaHumanRigType.JOINTS_ONLY
            mh.request_auto_rigging(character, rig)
            log("auto-rig requested")

            tex = unreal.MetaHumanCharacterTextureRequestParams()
            tex.blocking = True
            tex.report_progress = False
            mh.request_texture_sources(character, tex)
            log("texture sources requested; high-res textures:", character.get_editor_property("has_high_resolution_textures"))
            eal.save_loaded_asset(character)

        if os.environ.get("MH_STRIP_CLOTHES"):
            strip_clothes(character)
        bp = unreal.MetaHumanCharacterEditorBuildParameters()
        bp.pipeline_type = unreal.MetaHumanDefaultPipelineType.OPTIMIZED
        bp.pipeline_quality = unreal.MetaHumanQualityLevel.MEDIUM
        bp.absolute_build_path = BUILD_DIR
        bp.common_folder_path = BUILD_DIR + "/Common"
        bp.enable_wardrobe_item_validation = False
        try:
            mh.build_meta_human(character=character, params=bp)
            log("build_meta_human returned")
        except RuntimeError as e:   # UE 5.8 logs control-rig "Cannot break link" errors while copying the common
            log("build_meta_human logged errors (saving anyway):", str(e).splitlines()[0])   # rigs; the build goes on
    finally:
        if mh.is_object_added_for_editing(character):
            mh.remove_object_to_edit(character)

    unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
    found = [a for a in eal.list_assets(f"{BUILD_DIR}/{name}", recursive=True)]
    log("built assets:", name, len(found))


def main():
    eal = unreal.EditorAssetLibrary
    at = unreal.AssetToolsHelpers.get_asset_tools()
    mh = unreal.get_editor_subsystem(unreal.MetaHumanCharacterEditorSubsystem)
    if os.environ.get("MH_SURVEY"):
        survey(mh, eal)
        return
    if os.environ.get("MH_PROBE_WARDROBE"):   # list one character's wardrobe slots, change nothing
        ch = eal.load_asset(f"{CHAR_DIR}/{os.environ.get('MH_PROBE_WARDROBE')}")
        inst, data = wardrobe_slots(ch)
        for d in data:
            log("SLOT", d)
        log("PROPS", [p for p in dir(inst) if not p.startswith("_")][:80])
        return
    positions = [p.strip().upper() for p in os.environ.get("MH_POSITIONS", "").split(",") if p.strip()]
    if positions:
        for key in positions:
            if key not in POSITIONS:
                log("unknown position", key, "; known", sorted(POSITIONS))
                continue
            make_one(mh, eal, at, f"MH_Pos_{key}", PRESET or "Bruce", position_targets(key))
            log("POSITION DONE", key)
        return
    make_one(mh, eal, at, NAME, PRESET, TARGETS)


try:
    main()
    log("DONE")
except Exception:
    for line in traceback.format_exc().splitlines():
        unreal.log_error("MH_CREATE: " + line)
    log("FAILED")
finally:
    unreal.SystemLibrary.quit_editor()
