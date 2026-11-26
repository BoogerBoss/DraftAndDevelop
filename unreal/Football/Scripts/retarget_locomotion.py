# Animation step 2 (docs/handoffs/animation-step1-plan.md): the Game Animation Sample's standing locomotion onto the
# UE5 mannequin. Run headless, with the Football editor closed:
#   UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script=<this file>
# 1. Retargets the clips the 12 sparse standing databases use (UEFN mannequin -> SKM_Manny_Simple, through the sample's
#    RTG_UEFN_to_UE5_Mannequin) into /Game/Animation/Locomotion.
# 2. Points every reference at the retargeted clips (consolidate: the UEFN originals are replaced and removed).
# 3. Points the databases' schemas at the UE5 mannequin skeleton.
import unreal

MM = '/Game/Characters/UEFN_Mannequin/Animations/MotionMatchingData'
DATABASES = [MM + '/Databases/Sparse/PSD_Sparse_Stand_%s_%s' % (g, k) for g in ('Walk', 'Run', 'Sprint') for k in ('Loops', 'Pivots', 'Starts', 'Stops')]
SCHEMAS = [MM + '/Schemas/PSS_Default', MM + '/Schemas/PSS_Stop']
OUT = '/Game/Animation/Locomotion'

eal = unreal.EditorAssetLibrary
log = unreal.log


def load(p):
    a = eal.load_asset(p)
    if not a:
        raise RuntimeError('missing ' + p)
    return a


src_mesh = load('/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin')
tgt_mesh = load('/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple')
rtg = load('/Game/Characters/UE5_Mannequins/Rigs/RTG_UEFN_to_UE5_Mannequin')
tgt_skeleton = tgt_mesh.get_editor_property('skeleton')

# The clips: every animation sequence the databases reference.
reg = unreal.AssetRegistryHelpers.get_asset_registry()
clips = {}
for db in DATABASES:
    load(db)
    for dep in reg.get_dependencies(db, unreal.AssetRegistryDependencyOptions()) or []:
        dep = str(dep)
        if '/Animations/' in dep and 'MotionMatchingData' not in dep:
            a = eal.load_asset(dep)
            if isinstance(a, unreal.AnimSequence):
                clips[dep] = a
log('retarget_locomotion: %d clips' % len(clips))

inputs = unreal.IKRetargetBatchOperationInputs()
inputs.set_editor_property('assets_to_retarget', [eal.find_asset_data(p) for p in clips])
inputs.set_editor_property('source_mesh', src_mesh)
inputs.set_editor_property('target_mesh', tgt_mesh)
inputs.set_editor_property('ik_retarget_asset', rtg)
inputs.set_editor_property('target_path', OUT)
inputs.set_editor_property('use_source_path', False)
inputs.set_editor_property('include_referenced_assets', False)
inputs.set_editor_property('overwrite_existing_files', True)
made = unreal.IKRetargetBatchOperation.run_batch_retarget(inputs)
log('retarget_locomotion: retargeted %d' % len(made))

# Map each original to its copy (same name, new folder) and move every reference over.
made_by_name = {}
for ad in made:
    made_by_name[str(ad.asset_name)] = eal.load_asset(str(ad.package_name))
moved = 0
for path, old in clips.items():
    name = path.split('/')[-1]
    new = made_by_name.get(name)
    if not new:
        unreal.log_warning('retarget_locomotion: no copy for ' + path)
        continue
    if eal.consolidate_assets(new, [old]):
        moved += 1
log('retarget_locomotion: consolidated %d' % moved)

# The schemas: the UE5 mannequin's skeleton.
for sp in SCHEMAS:
    s = load(sp)
    roled = s.get_editor_property('skeletons')
    for r in roled:
        r.set_editor_property('skeleton', tgt_skeleton)
    s.set_editor_property('skeletons', roled)
    eal.save_loaded_asset(s, only_if_is_dirty=False)

for db in DATABASES:
    eal.save_loaded_asset(load(db), only_if_is_dirty=False)
for a in made_by_name.values():
    eal.save_loaded_asset(a, only_if_is_dirty=False)
log('retarget_locomotion: done')
