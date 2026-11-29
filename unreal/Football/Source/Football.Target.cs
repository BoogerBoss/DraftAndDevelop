using UnrealBuildTool;

public class FootballTarget : TargetRules
{
	public FootballTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Football");
		// Management's libraries (linked by the Football module) are built by CMake first.
		PreBuildSteps.Add("call \"$(ProjectDir)/Scripts/build_mgmt.bat\"");
	}
}
