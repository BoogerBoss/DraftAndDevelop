# Puts each paired tackle's measured hit (art/tackle/contact_times.json, from art/tackle/measure_contact.py: the first
# frame the two chests touch) into DT_ContactPairs: ContactTime and EndTime by the row's tackler clip, and Offset /
# OffsetYaw zeroed so the game lines the pair up from the clips at the new hit. Every other row, and every other field,
# kept. Headless (editor closed):
#   UnrealEditor-Cmd <uproject> -run=pythonscript -script=<this>
import json
import unreal

TIMES = "D:/football/art/tackle/contact_times.json"
TABLE = "/Game/Animation/Contact/DT_ContactPairs"

times = json.load(open(TIMES))
table = unreal.load_asset(TABLE)
rows = json.loads(unreal.DataTableFunctionLibrary.export_data_table_to_json_string(table))
changed = 0
for r in rows:
    clip = (r.get("Attacker") or "").split(".")[-1].strip("'\"")
    t = times.get(clip)
    if not t:
        continue
    unreal.log("Football tackle contact: %s %s %.3f -> %.3f, end %.3f -> %.3f" % (
        r.get("Name"), clip, float(r.get("ContactTime", 0)), t["ContactTime"], float(r.get("EndTime", 0)), t["EndTime"]))
    r["ContactTime"] = t["ContactTime"]
    r["EndTime"] = t["EndTime"]
    r["Offset"] = {"X": 0.0, "Y": 0.0, "Z": 0.0}
    r["OffsetYaw"] = 0.0
    changed += 1
ok = unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(table, json.dumps(rows))
unreal.EditorAssetLibrary.save_asset(TABLE)
unreal.log("Football tackle contact: %d of %d rows changed, filled %s" % (changed, len(rows), ok))
