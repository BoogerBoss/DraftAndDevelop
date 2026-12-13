"""The WR body's waist (Rob 2026-12-13: "so narrow waisted"; he chose the 6'1" with the waist fix as the official WR).

Meshy's WR was 11.5 in across at the lower ribs against 17 in at the hips. This fills the torso's sides out between the
hips and the shoulder pads, most at the lower ribs (+15%, to 13.4 in), nothing at the hips or under the pads; front to
back unchanged; the arms hanging beside the waist untouched (only the torso's share of each vertex moves). The skeleton
doesn't move (the change is across the body, not along a bone), and the UVs don't, so the masks, trim and numbers stand.

  blender -b --factory-startup --python art/player_meshy/fix_wr_waist.py

Reads Meshy's WR as it was (fbx/SKM_MeshyWR_v1.blend, the 10k-face body the mask and trim tools read, and
fbx/SKM_MeshyWR_v1.fbx, the 30k-face body the game wears, subdivide_body.py's) and writes fbx/SKM_MeshyWR.blend and
fbx/SKM_MeshyWR.fbx; always from v1, so it never applies twice. Then Scripts/reimport_meshy_meshes.py (MESHY_BODIES=WR).
The game's -FootballOldWR wears v1 (/Game/Art/MeshyPlayer/SKM_MeshyWR_v1).
"""
import os

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
# height off the ground (m, the body standing in the mannequin's A-pose) -> how much wider the torso's sides get
WAIST = [(1.00, 0.0), (1.10, 0.04), (1.20, 0.09), (1.30, 0.15), (1.35, 0.15), (1.42, 0.10), (1.50, 0.04), (1.56, 0.0)]
ARM_CHAIN = ("clavicle", "upperarm", "lowerarm", "hand", "thumb", "index", "middle", "ring", "pinky", "ik_hand_l", "ik_hand_r")


def waist_x(P, arm_share):
    """Widening factor across (x) for world points P (n x 3, m) whose arm-chain weight is arm_share (n)."""
    wz = np.interp(P[:, 2], [z for z, _ in WAIST], [k for _, k in WAIST])
    return 1.0 + wz * (1.0 - arm_share)


def arm_share(o):
    gname = {g.index: g.name for g in o.vertex_groups}
    A = np.zeros(len(o.data.vertices))
    W = np.zeros(len(o.data.vertices))
    for i, v in enumerate(o.data.vertices):
        for ge in v.groups:
            W[i] += ge.weight
            if gname.get(ge.group, "").startswith(ARM_CHAIN):
                A[i] += ge.weight
    return np.where(W > 0, A / np.maximum(W, 1e-9), 0.0)


def fix_meshes():
    import bpy
    from mathutils import Vector
    for o in [o for o in bpy.data.objects if o.type == "MESH"]:
        P = np.array([tuple(o.matrix_world @ v.co) for v in o.data.vertices])
        P[:, 0] *= waist_x(P, arm_share(o))
        Mi = o.matrix_world.inverted()
        for i, v in enumerate(o.data.vertices):
            v.co = Mi @ Vector(P[i])
        o.data.update()


if __name__ == "__main__":
    import bpy
    FBX = os.path.join(HERE, "fbx")
    bpy.ops.wm.open_mainfile(filepath=os.path.join(FBX, "SKM_MeshyWR_v1.blend"))
    fix_meshes()
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(FBX, "SKM_MeshyWR.blend"), copy=True)
    print("WAIST wrote SKM_MeshyWR.blend")
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=os.path.join(FBX, "SKM_MeshyWR_v1.fbx"))
    fix_meshes()
    arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
    bpy.ops.object.select_all(action="DESELECT")
    arm.select_set(True)
    for o in bpy.data.objects:
        if o.type == "MESH":
            o.select_set(True)
    bpy.context.view_layer.objects.active = arm
    bpy.ops.export_scene.fbx(filepath=os.path.join(FBX, "SKM_MeshyWR.fbx"), use_selection=True,
                             object_types={"ARMATURE", "MESH"}, add_leaf_bones=False, bake_anim=False,
                             armature_nodetype="NULL", use_armature_deform_only=False, mesh_smooth_type="FACE",
                             use_mesh_modifiers=False, path_mode="STRIP")
    print("WAIST wrote SKM_MeshyWR.fbx")
