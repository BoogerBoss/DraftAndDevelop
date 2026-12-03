#include "Football.h"

#include "Misc/CommandLine.h"
#include "Misc/Paths.h"
#include "Modules/ModuleManager.h"

#include "footballsim/playbook.h"

#include <string>

DEFINE_LOG_CATEGORY(LogFootball);

// The game module. On startup it tells the sim where the play library is (#138, rulebook 44): -FootballData=<dir>, else
// in a packaged game the copy staged beside the project (Football.Build.cs stages data/ as FootballData), else the sim's
// default, the repo's data/ (FSIM_DATA_DIR, set in Football.Build.cs: the editor and builds on this machine).
class FFootballModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override
	{
		FDefaultGameModuleImpl::StartupModule();
		FString Dir;
		if (!FParse::Value(FCommandLine::Get(), TEXT("FootballData="), Dir) && !WITH_EDITOR)
		{
			const FString Staged = FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectDir(), TEXT("FootballData")));
			if (FPaths::FileExists(FPaths::Combine(Staged, TEXT("plays"), TEXT("library.json")))) Dir = Staged;
		}
		if (!Dir.IsEmpty()) fsim::set_play_data_dir(std::string(TCHAR_TO_UTF8(*Dir)));
		UE_LOG(LogFootball, Log, TEXT("Play library: %hs/plays"), fsim::play_data_dir().c_str());
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FFootballModule, Football, "Football");
