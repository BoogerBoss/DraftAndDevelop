# Builds Content/Animation/Contact/DT_ContactPairs: the paired contact table (FFootballContactPair rows), loaded with the
# Game Animation Sample's eight pairs (tackles and shoves from the front, behind, left and right). Rob adds rows by hand
# in the editor afterwards (docs/handoffs/animation-review.md, "Adding a pair"); re-running this script rebuilds the
# table from scratch, so it asks before replacing one that exists (pass --replace).
#   UnrealEditor-Cmd.exe <uproject> -run=pythonscript -script="<this file> --replace"
import json, sys
import unreal

PATH, NAME = '/Game/Animation/Contact', 'DT_ContactPairs'
CLIP = PATH + '/M_relaxed_ragdoll_%s'

def clip(n):
    return '%s.%s' % (CLIP % n, (CLIP % n).split('/')[-1])

rows = []
# (direction letter, direction, the hit: the first frame the two chests touch (art/tackle/measure_contact.py; until
# 2026-12-09 the first frame the victim's root moved, 0.05-0.15 s before the hit: the pairs lined up short of contact))
for d, name, hit in [('F', 'Front', 1.1), ('B', 'Back', 0.933), ('L', 'Left', 1.067), ('R', 'Right', 1.1)]:
    rows.append({'Name': 'Tackle_%s_01' % name, 'Attacker': clip('tackle_run_%s_Lfoot_A' % d), 'Victim': clip('tackle_run_%s_Lfoot_V' % d),
                 'Kind': 'Tackle', 'Direction': name, 'ContactTime': hit, 'EndTime': hit + 0.55, 'bAttackerGoesDown': True})
for d, name, hit in [('F', 'Front', 0.65), ('B', 'Back', 0.6), ('L', 'Left', 0.7), ('R', 'Right', 0.6)]:
    rows.append({'Name': 'Shove_%s_01' % name, 'Attacker': clip('shove_stand_%s_A' % d), 'Victim': clip('shove_stand_%s_V' % d),
                 'Kind': 'Shove', 'Direction': name, 'ContactTime': hit, 'EndTime': 1.2, 'bAttackerGoesDown': False})

eal = unreal.EditorAssetLibrary
full = '%s/%s' % (PATH, NAME)
if eal.does_asset_exist(full):
    if '--replace' not in sys.argv and '--replace' not in ' '.join(sys.argv):
        raise SystemExit('DT_ContactPairs exists: pass --replace to rebuild it (Rob\'s own rows would be lost)')
    eal.delete_asset(full)
factory = unreal.DataTableFactory()
factory.set_editor_property('struct', unreal.FootballContactPair.static_struct())
table = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NAME, PATH, unreal.DataTable, factory)
ok = unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(table, json.dumps(rows))
eal.save_asset(full)
unreal.log('make_contact_pairs: %s, %d rows, filled %s' % (full, len(rows), ok))
