# Animation step 3 (docs/handoffs/animation-review.md): the Game Animation Sample's contact clips onto the UE5
# mannequin - tackles, shoves and get-ups, the hurdle and the feet-first slide. Run headless, with the editor closed,
# after copying the clips (below) from the sample into the same folders under Content/:
#   UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script=<this file>
# 1. Retargets them (UEFN mannequin -> SKM_Manny_Simple, through RTG_UEFN_to_UE5_Mannequin) into /Game/Animation/Contact.
# 2. Deletes the copied UEFN originals (nothing references them).
import unreal

A = '/Game/Characters/UEFN_Mannequin/Animations/'
CLIPS = ['Traversal/Hurdle/M_Neutral_Traversal_Hurdle_1_0_run_F_Lfoot', 'Traversal/Hurdle/M_Neutral_Traversal_Hurdle_1_0_run_F_Rfoot',
         'Slide/M_Neutral_Slide_FootOut_Into_Lfoot', 'Slide/M_Neutral_Slide_FootOut_Into_Rfoot',
         'Ragdoll/M_ragdoll_getup_stand_F', 'Ragdoll/M_ragdoll_getup_stand_B', 'Ragdoll/M_ragdoll_getup_run_F', 'Ragdoll/M_ragdoll_getup_run_B']
for d in 'FBLR':
    for r in 'AV':
        CLIPS.append('Interactions/Tackle/M_relaxed_ragdoll_tackle_run_%s_Lfoot_%s' % (d, r))
        CLIPS.append('Interactions/Shoves/M_relaxed_ragdoll_shove_stand_%s_%s' % (d, r))
OUT = '/Game/Animation/Contact'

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

paths = [A + c for c in CLIPS]
for p in paths:
    load(p)
inputs = unreal.IKRetargetBatchOperationInputs()
inputs.set_editor_property('assets_to_retarget', [eal.find_asset_data(p) for p in paths])
inputs.set_editor_property('source_mesh', src_mesh)
inputs.set_editor_property('target_mesh', tgt_mesh)
inputs.set_editor_property('ik_retarget_asset', rtg)
inputs.set_editor_property('target_path', OUT)
inputs.set_editor_property('use_source_path', False)
inputs.set_editor_property('include_referenced_assets', False)
inputs.set_editor_property('overwrite_existing_files', True)
made = unreal.IKRetargetBatchOperation.run_batch_retarget(inputs)
log('retarget_contact: retargeted %d of %d' % (len(made), len(paths)))
for ad in made:
    a = eal.load_asset(str(ad.package_name))
    log('retarget_contact: %s %.2f s' % (ad.asset_name, a.get_play_length()))
    eal.save_loaded_asset(a, only_if_is_dirty=False)
for p in paths:
    eal.delete_asset(p)
log('retarget_contact: done')
