#include "FootballDrillGameMode.h"

#include "EngineUtils.h"
#include "FootballDrillDirector.h"
#include "FootballPassPlayDirector.h"
#include "FootballTackleDirector.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

AFootballDrillGameMode::AFootballDrillGameMode()
{
	DefaultPawnClass = nullptr;
}

// What to run: the 7-on-7 pass play by default; -FootballMode=drill (pass-rush drill) or
// -FootballMode=tackle (open-field tackling).
// A director already placed in the level wins.
void AFootballDrillGameMode::StartPlay()
{
	Super::StartPlay();
	for (TActorIterator<AFootballDrillDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballPassPlayDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballTackleDirector> It(GetWorld()); It; ++It) return;

	FString Mode;
	FParse::Value(FCommandLine::Get(), TEXT("FootballMode="), Mode);
	if (Mode.Equals(TEXT("drill"), ESearchCase::IgnoreCase)) GetWorld()->SpawnActor<AFootballDrillDirector>();
	else if (Mode.Equals(TEXT("tackle"), ESearchCase::IgnoreCase)) GetWorld()->SpawnActor<AFootballTackleDirector>();
	else GetWorld()->SpawnActor<AFootballPassPlayDirector>();
}
