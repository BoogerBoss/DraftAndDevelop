using System.IO;
using UnrealBuildTool;

public class Football : ModuleRules
{
	public Football(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bUseUnity = false;
		CppCompileWarningSettings.ShadowVariableWarningLevel = WarningLevel.Warning;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AnimationCore",
			"PoseSearch"
		});

		// The pure C++ sim (repo root sim/) is compiled into this module, so the game runs the
		// exact same code as the tests, debug view and tuner. sim/ never depends on Unreal.
		string SimRoot = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "..", "..", "sim"));
		PublicIncludePaths.Add(Path.Combine(SimRoot, "include"));
		PrivateIncludePaths.Add(Path.Combine(SimRoot, "src"));

		// The commentary booth (#110, repo root commentary/): compiled in the same way, one wrapper each in
		// Commentary/. Its JSON reader reports a bad line file by throwing, so exceptions are on here.
		string CallRoot = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "..", "..", "commentary"));
		PublicIncludePaths.Add(Path.Combine(CallRoot, "include"));
		PrivateIncludePaths.Add(Path.Combine(CallRoot, "src"));
		bEnableExceptions = true;
	}
}
