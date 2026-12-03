"""Common UI's input data (docs/design/unreal-ui-plan.md, step 0): the UI's Confirm and Back actions as a data table.

Run headless (the editor closed):
  UnrealEditor-Cmd.exe Football.uproject -run=pythonscript -script="<this file>"
Makes /Game/UI/Input/DT_UIActions (rows Confirm, Back) and BP_UIInputData (a UCommonUIInputData pointing at them);
DefaultGame.ini names BP_UIInputData as Common UI's input data. Re-running replaces the rows.
"""
import json
import unreal

PATH, NAME = "/Game/UI/Input", "DT_UIActions"
ROWS = [
    {"Name": "Confirm", "DisplayName": "Select", "NavBarPriority": 0,
     "KeyboardInputTypeInfo": {"Key": "Enter"},
     "DefaultGamepadInputTypeInfo": {"Key": "Gamepad_FaceButton_Bottom"},
     "TouchInputTypeInfo": {"Key": "Touch1"}},
    {"Name": "Back", "DisplayName": "Back", "NavBarPriority": 1,
     "KeyboardInputTypeInfo": {"Key": "Escape"},
     "DefaultGamepadInputTypeInfo": {"Key": "Gamepad_FaceButton_Right"},
     "TouchInputTypeInfo": {"Key": "Touch1"}},
]


def main():
    eal = unreal.EditorAssetLibrary
    full = f"{PATH}/{NAME}"
    if eal.does_asset_exist(full):
        dt = eal.load_asset(full)
    else:
        f = unreal.DataTableFactory()
        f.set_editor_property("struct", unreal.CommonInputActionDataBase.static_struct())
        dt = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NAME, PATH, unreal.DataTable, f)
    if not unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(dt, json.dumps(ROWS)):
        raise RuntimeError("UI_INPUT: rows not filled")
    eal.save_asset(full, only_if_is_dirty=False)
    names = [str(n) for n in unreal.DataTableFunctionLibrary.get_data_table_row_names(dt)]
    unreal.log_warning(f"UI_INPUT: {full} rows {names}")

    # the input data: a Blueprint of UCommonUIInputData, its Confirm and Back the table's rows
    bp_path = f"{PATH}/BP_UIInputData"
    if eal.does_asset_exist(bp_path):
        bp = eal.load_asset(bp_path)
    else:
        f = unreal.BlueprintFactory()
        f.set_editor_property("parent_class", unreal.CommonUIInputData)
        bp = unreal.AssetToolsHelpers.get_asset_tools().create_asset("BP_UIInputData", PATH, unreal.Blueprint, f)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    cdo = unreal.get_default_object(bp.generated_class())
    for prop, row in (("default_click_action", "Confirm"), ("default_back_action", "Back")):
        h = unreal.DataTableRowHandle()
        h.set_editor_property("data_table", dt)
        h.set_editor_property("row_name", row)
        cdo.set_editor_property(prop, h)
    eal.save_asset(bp_path, only_if_is_dirty=False)
    unreal.log_warning(f"UI_INPUT: {bp_path} click {cdo.get_editor_property('default_click_action').get_editor_property('row_name')}")


main()
