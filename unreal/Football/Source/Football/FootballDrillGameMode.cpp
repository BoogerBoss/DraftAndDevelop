#include "FootballDrillGameMode.h"

#include "EngineUtils.h"
#include "FootballDrillDirector.h"
#include "FootballPassPlayDirector.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

AFootballDrillGameMode::AFootballDrillGameMode()
{
	DefaultPawnClass = nullptr;
}

// What to run: the 7-on-7 pass play by default, or -FootballMode=drill for the pass-rush drill.
// A director already placed in the level wins.
void AFootballDrillGameMode::StartPlay()
{
	Super::StartPlay();
	for (TActorIterator<AFootballDrillDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballPassPlayDirector> It(GetWorld()); It; ++It) return;

	FString Mode;
	FParse::Value(FCommandLine::Get(), TEXT("FootballMode="), Mode);
	if (Mode.Equals(TEXT("drill"), ESearchCase::IgnoreCase)) GetWorld()->SpawnActor<AFootballDrillDirector>();
	else GetWorld()->SpawnActor<AFootballPassPlayDirector>();
}
