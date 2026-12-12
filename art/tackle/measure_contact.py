# Measures when each paired tackle's hit really lands: the first frame the tackler's chest (spine_04) is within
# CHEST_TOUCH of the tackled man's (bodies touching; the recordings' closest is 0.26-0.43 m bone to bone). Until
# 2026-12-09 the table's contact was the first frame the tackled man's root moved, 0.05-0.55 s before the hit, with the
# chests still 1.5-3.8 ft apart: the game lined the pair up there and they never met (Rob: "they don't make chest to
# chest contact").
#
#   D:\Blender-5.3.1\blender.exe -b --factory-startup -P art/tackle/measure_contact.py
#
# In:  art/tackle/source/M_relaxed_ragdoll_tackle_run_<D>_Lfoot_<A|V>.fbx (the originals), art/tackle/fbx/M_tackle_*.fbx
#      (the variants, art/tackle/make_tackle_variants.py).
# Out: art/tackle/contact_times.json, by the tackler's clip: {"ContactTime", "EndTime", "Was"} (EndTime moved with the
#      contact, at most the clip's end); art/tackle/variants.json's ContactTime and EndTime updated to match.
#      unreal/Football/Scripts/set_tackle_contact.py puts them in DT_ContactPairs.
import bpy
import json
import os

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "source")
FBX = os.path.join(HERE, "fbx")
CHEST_TOUCH = 0.5  # m, chest bone to chest bone
ORIGINAL = {"F": (0.95, 1.5), "B": (0.95, 1.5), "L": (0.95, 1.5), "R": (1.05, 1.6)}  # make_contact_pairs.py: hit, hit + 0.55

variants_path = os.path.join(HERE, "variants.json")
variants = json.load(open(variants_path))
by_attacker = {v["Attacker"]: v for v in variants}

pairs = [(os.path.join(SRC, f"M_relaxed_ragdoll_tackle_run_{d}_Lfoot"), f"M_relaxed_ragdoll_tackle_run_{d}_Lfoot_A", *ORIGINAL[d])
         for d in "FBLR"]
for v in variants:
    pairs.append((os.path.join(FBX, v["Attacker"][:-2]), v["Attacker"], v["ContactTime"], v["EndTime"]))

out = {}
for base, attacker, was, was_end in pairs:
    bpy.ops.wm.read_factory_settings(use_empty=True)
    arms = {}
    for h in "AV":
        before = set(bpy.data.objects)
        bpy.ops.import_scene.fbx(filepath=f"{base}_{h}.fbx")
        arms[h] = [o for o in bpy.data.objects if o not in before and o.type == "ARMATURE"][0]
    sc = bpy.context.scene
    fps = sc.render.fps / sc.render.fps_base
    f0, f1 = [int(x) for x in arms["A"].animation_data.action.frame_range]
    hit = None
    for f in range(f0, f1 + 1):
        sc.frame_set(f)
        c = [arms[h].matrix_world @ arms[h].pose.bones["spine_04"].head for h in "AV"]
        if (c[0] - c[1]).length < CHEST_TOUCH:
            hit = (f - f0) / fps
            break
    length = (f1 - f0) / fps
    if hit is None:
        print(f"CONTACT {attacker}: chests never within {CHEST_TOUCH} m, kept {was}")
        hit = was
    end = round(min(length, was_end + (hit - was)), 3)
    out[attacker] = {"ContactTime": round(hit, 3), "EndTime": end, "Was": was}
    if attacker in by_attacker:
        by_attacker[attacker]["ContactTime"] = round(hit, 3)
        by_attacker[attacker]["EndTime"] = end
    print(f"CONTACT {attacker:40s} {was:.3f} -> {hit:.3f}  end {was_end:.3f} -> {end:.3f}  (clip {length:.3f})")

json.dump(out, open(os.path.join(HERE, "contact_times.json"), "w"), indent=1)
json.dump(variants, open(variants_path, "w"), indent=1)
print("CONTACT wrote", len(out))
