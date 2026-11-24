using UnrealBuildTool;

public class FootballEditorTarget : TargetRules
{
	public FootballEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Football");
		// Management's libraries (linked by the Football module) are built by CMake first.
		PreBuildSteps.Add("call \"$(ProjectDir)/Scripts/build_mgmt.bat\"");
	}
}
