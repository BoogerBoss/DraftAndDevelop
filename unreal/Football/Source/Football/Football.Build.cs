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
			"PoseSearch",
			"Slate",
			"Json",
			// The game's screens (3D roadmap step 2): Common UI, written in C++.
			"UMG",
			"CommonUI",
			"CommonInput",
			"GameplayTags",
			"SlateCore",
			"RenderCore",
			"RHI"
		});

		// The pure C++ sim (repo root sim/) is compiled into this module, so the game runs the
		// exact same code as the tests, debug view and tuner. sim/ never depends on Unreal.
		string SimRoot = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "..", "..", "sim"));
		PublicIncludePaths.Add(Path.Combine(SimRoot, "include"));
		PrivateIncludePaths.Add(Path.Combine(SimRoot, "src"));
		// The sim's play library (#138, data/plays/): its default home is the repo's data/ (the module's startup points a
		// packaged game at its staged FootballData).
		string SimData = Path.GetFullPath(Path.Combine(SimRoot, "..", "data")).Replace('\\', '/');
		PrivateDefinitions.Add("FSIM_DATA_DIR=\"" + SimData + "\"");

		// The commentary booth (#110, repo root commentary/): compiled in the same way, one wrapper each in
		// Commentary/. Its JSON reader reports a bad line file by throwing, so exceptions are on here.
		string CallRoot = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "..", "..", "commentary"));
		PublicIncludePaths.Add(Path.Combine(CallRoot, "include"));
		PrivateIncludePaths.Add(Path.Combine(CallRoot, "src"));
		bEnableExceptions = true;

		// The commentary booth (#110) is compiled here too (Commentary/); footballmgmt_play's booth feed uses its symbols,
		// as management uses the sim's, so footballcall.lib is not linked either.
		// Management (repo root mgmt/) is linked as CMake-built static libraries, not compiled here: the module sees
		// only footballmgmt/front.h (plain view structs, no exceptions leave it, its own worker thread owns the World).
		// The targets' pre-build step (Scripts/build_mgmt.bat) builds them; the sim symbols they need come from the
		// sim compiled above, so footballsim.lib is not linked.
		string RepoRoot = Path.GetFullPath(Path.Combine(SimRoot, ".."));
		PublicIncludePaths.Add(Path.Combine(RepoRoot, "mgmt", "include"));
		string MgmtLibs = Path.Combine(RepoRoot, "build", "all", "mgmt", "Release");
		PublicAdditionalLibraries.Add(Path.Combine(MgmtLibs, "footballmgmt_play.lib"));
		PublicAdditionalLibraries.Add(Path.Combine(MgmtLibs, "footballmgmt.lib"));

		// Management's data (the repo's data/: league configs, rules, names...) ships with a packaged game as loose
		// files beside the project, $(ProjectDir)/FootballData (not cooked: management reads JSON with its own code).
		// The front director looks there first; the editor reads the repo's data/ directly. Game targets only, so an
		// editor build never makes a stale copy.
		if (Target.Type == TargetRules.TargetType.Game || Target.Type == TargetRules.TargetType.Client)
		{
			string DataRoot = Path.Combine(RepoRoot, "data");
			foreach (string File in Directory.EnumerateFiles(DataRoot, "*", SearchOption.AllDirectories))
			{
				string Rel = Path.GetRelativePath(DataRoot, File).Replace(Path.DirectorySeparatorChar, '/');
				RuntimeDependencies.Add("$(ProjectDir)/FootballData/" + Rel, File, StagedFileType.NonUFS);
			}
			// the UI's font, icon font and button pictures (UIAssets/: Inter, Font Awesome, Kenney's Input Prompts),
			// read from disk by FootballUIStyle; loose files, not imported (the editor reads them in place)
			string UIRoot = Path.Combine(ModuleDirectory, "..", "..", "UIAssets");
			if (Directory.Exists(UIRoot))
				foreach (string File in Directory.EnumerateFiles(UIRoot, "*", SearchOption.AllDirectories))
				{
					string Rel = Path.GetRelativePath(UIRoot, File).Replace(Path.DirectorySeparatorChar, '/');
					RuntimeDependencies.Add("$(ProjectDir)/UIAssets/" + Rel, File, StagedFileType.NonUFS);
				}
		}
	}
}
