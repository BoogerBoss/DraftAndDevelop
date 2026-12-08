"""Unreal's own outfit fitting, tried on the WR (metahuman-plan.md step 3; Rob, 2026-12-07: "try Unreal's fitting").

  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>" -unattended -nosplash

Unreal's MetaHuman clothing (Chaos Outfit Asset + Mesh Resizing) does not make the first fit from a raw model: it takes
a garment already fitted to one MetaHuman body (the "source size") and resizes it to another body. So:
  1. CA_Jersey_<SRC>: a cloth asset (render mesh only, no simulation) from our fitted kit on the source body
     (SKM_MeshyKit_<SRC>, fit_meshy_kit.py), through a two-node Dataflow (Skeletal Mesh Import -> Cloth Terminal).
  2. OA_Jersey_<SRC>: a resizable outfit - the engine's MakeResizableOutfitTemplate with that cloth asset and the
     source body.
  3. OA_Jersey_<SRC>_to_<DST>: the engine's ResizeOutfitTemplate with that outfit and the target body: Unreal's fit.
Env OUTFIT_SRC (default MH_Pos_RB), OUTFIT_DST (default MH_Pos_WR). Writes /Game/Art/MetaHumanKit/Outfit/. Safe to
re-run: replaces what it made. Logs every Dataflow variable it finds, so a template change shows up.
"""
import os
import unreal

SRC = os.environ.get("OUTFIT_SRC", "MH_Pos_RB")
DST = os.environ.get("OUTFIT_DST", "MH_Pos_WR")
OUT = "/Game/Art/MetaHumanKit/Outfit"
at = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary
DFL = unreal.DataflowBlueprintLibrary
DFE = unreal.DataflowEditorBlueprintLibrary


def log(*a):
    unreal.log("OUTFIT: " + " ".join(str(x) for x in a))


def fresh(name, cls, factory):
    path = f"{OUT}/{name}"
    if eal.does_asset_exist(path):
        eal.delete_asset(path)
    return at.create_asset(name, OUT, cls, factory)


def copy_template(src, name):
    path = f"{OUT}/{name}"
    if eal.does_asset_exist(path):
        eal.delete_asset(path)
    obj = unreal.load_asset(src)
    if obj is None:
        log("template not found", src)
        return None
    return at.duplicate_asset(name, OUT, obj)


def set_dataflow(asset, df):
    for prop in ("dataflow_asset", "dataflow"):
        try:
            asset.set_editor_property(prop, df)
            log("dataflow set via", prop)
            return True
        except Exception:
            pass
    try:   # 5.6+: the asset keeps a DataflowInstance
        inst = asset.get_editor_property("dataflow_instance")
        inst.set_editor_property("dataflow_asset", df)
        asset.set_editor_property("dataflow_instance", inst)
        log("dataflow set via dataflow_instance")
        return True
    except Exception as e:
        log("could not set the dataflow on", asset.get_name(), e)
        return False


def variables(asset):
    if asset is None:
        return []
    try:
        vs = DFL.get_dataflow_variable_list(asset)
        out = []
        for v in vs:
            try:
                out.append(str(v.get_editor_property("variable_name")))
            except Exception:
                out.append(str(v))
        return out
    except Exception as e:
        return [f"(failed: {e})"]


kit = unreal.load_asset(f"/Game/Art/MetaHumanKit/SKM_MeshyKit_{SRC}")
src_body = unreal.load_asset(f"/Game/MetaHumans/{SRC}/Body/SKM_{SRC}_BodyMesh")
dst_body = unreal.load_asset(f"/Game/MetaHumans/{DST}/Body/SKM_{DST}_BodyMesh")
log("kit", kit, "source body", src_body, "target body", dst_body)

# --- 1. the cloth asset ------------------------------------------------------------------------------------------------
# the engine's "skeletal mesh cloth" template: its Get Skeletal Mesh nodes (render and sim) both take our kit
cdf = copy_template("/ChaosClothAsset/DF_SkeletalMeshClothTemplate", f"DF_Jersey_{SRC}")
assert cdf is not None, "no DF_SkeletalMeshClothTemplate"
for node in ("SkeletalMesh_RENDER", "SkeletalMesh_SIM"):
    log("set", node, DFE.set_dataflow_node_property(cdf, node, "SkeletalMesh", kit.get_path_name()))
eal.save_loaded_asset(cdf)
cloth = fresh(f"CA_Jersey_{SRC}", unreal.ChaosClothAsset, unreal.ChaosClothAssetFactory())
set_dataflow(cloth, cdf)
log("cloth regenerate", DFL.regenerate_asset_from_dataflow(cloth))
eal.save_loaded_asset(cloth)
# --- 2. the resizable outfit ---------------------------------------------------------------------------------------------
# our own two-node graph: Make Sized Outfit (the garment's source size: the cloth asset and the body it was fitted on;
# adding it computes the resizing weights) -> Outfit Terminal. (The engine's MakeResizableOutfitTemplate feeds its
# sources from a struct-typed variable, which Python can't set.)
mdf = fresh(f"DF_MakeResizable_{SRC}", unreal.Dataflow, unreal.DataflowAssetFactory())
mk = DFE.add_dataflow_node(mdf, "FChaosOutfitAssetMakeSizedOutfitNode", "MakeSizedOutfit", unreal.Vector2D(0, 0))
ot = DFE.add_dataflow_node(mdf, "FChaosOutfitAssetTerminalNode", "OutfitAssetTerminal", unreal.Vector2D(400, 0))
log("outfit graph nodes", mk, ot)
src_text = ('((Value=(Array=((SourceAsset="{cloth}",SizeName="{size}",SourceBodyParts=("{body}"),'
            'NumResizingInterpolationPoints=1000)))))').format(
    cloth=cloth.get_path_name(), size=SRC, body=src_body.get_path_name())
log("sources", DFE.set_dataflow_node_property(mdf, mk, "SizedOutfitSources", src_text))
log("connect", DFE.connect_dataflow_nodes(mdf, mk, "Outfit", ot, "Outfit"))
eal.save_loaded_asset(mdf)
outfit = fresh(f"OA_Jersey_{SRC}", unreal.ChaosOutfitAsset, unreal.ChaosOutfitAssetFactory())
set_dataflow(outfit, mdf)
log("outfit regenerate", DFL.regenerate_asset_from_dataflow(outfit))
eal.save_loaded_asset(outfit)

# --- 3. Unreal's fit: the outfit resized to the target body ----------------------------------------------------------
rdf = copy_template("/ChaosOutfitAsset/ResizeOutfitTemplate", f"DF_Resize_{SRC}_to_{DST}")
assert rdf is not None, "no ResizeOutfitTemplate"
fitted = fresh(f"OA_Jersey_{SRC}_to_{DST}", unreal.ChaosOutfitAsset, unreal.ChaosOutfitAssetFactory())
set_dataflow(fitted, rdf)
# (no variables() here: the engine crashes listing an object variable that is still unset)
log("override ResizableOutfit", DFL.override_dataflow_variable_object(fitted, "ResizableOutfit", outfit))
log("override TargetBody", DFL.override_dataflow_variable_object(fitted, "TargetBody", dst_body)
    or DFL.override_dataflow_variable_object_array(fitted, "TargetBody", [dst_body]))
log("fitted regenerate", DFL.regenerate_asset_from_dataflow(fitted))
eal.save_loaded_asset(fitted)
# --- 4. a holder to show it: an actor blueprint with one Chaos cloth component (shot_metahuman_test.py sets its asset)
hp = f"{OUT}/BP_OutfitHolder"
if not eal.does_asset_exist(hp):
    bf = unreal.BlueprintFactory()
    bf.set_editor_property("parent_class", unreal.Actor)
    hbp = at.create_asset("BP_OutfitHolder", OUT, unreal.Blueprint, bf)
    sds = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    root = sds.k2_gather_subobject_data_for_blueprint(hbp)[0]
    h, why = sds.add_new_subobject(unreal.AddNewSubobjectParams(
        parent_handle=root, new_class=unreal.ChaosClothComponent, blueprint_context=hbp))
    sds.rename_subobject(h, "Cloth")
    unreal.BlueprintEditorLibrary.compile_blueprint(hbp)
    eal.save_loaded_asset(hbp)
    log("holder blueprint", hp, why)
for a in (cloth, outfit, fitted):
    try:
        b = a.get_bounds() if hasattr(a, "get_bounds") else None
        log(a.get_name(), "bounds", b)
    except Exception as e:
        log(a.get_name(), "bounds failed", e)
log("DONE")
