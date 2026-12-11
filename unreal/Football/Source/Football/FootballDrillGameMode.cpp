#include "FootballDrillGameMode.h"

#include "EngineUtils.h"
#include "FootballDrillDirector.h"
#include "FootballFrontDirector.h"
#include "FootballGameDirector.h"
#include "FootballPassPlayDirector.h"
#include "FootballTackleDirector.h"
#include "FootballBumpDirector.h"
#include "FootballShell.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

AFootballDrillGameMode::AFootballDrillGameMode()
{
	DefaultPawnClass = nullptr;
}

// What to run: a full game by default; -FootballMode=pass (one pass play after another, 7-on-7 or
// with -FootballEleven 11-on-11), -FootballMode=drill (pass-rush drill) or -FootballMode=tackle
// (open-field tackling), -FootballMode=front (the management front end: run a franchise, the sim plays every game).
// A plain launch (no -Football switch that captures or tests, or -FootballMenu) opens the main menu (AFootballShell).
// A director already placed in the level wins.
void AFootballDrillGameMode::StartPlay()
{
	Super::StartPlay();
	for (TActorIterator<AFootballDrillDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballPassPlayDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballTackleDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballGameDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballFrontDirector> It(GetWorld()); It; ++It) return;
	for (TActorIterator<AFootballShell> It(GetWorld()); It; ++It) return;

	FString Mode;
	FParse::Value(FCommandLine::Get(), TEXT("FootballMode="), Mode);
	if (Mode.Equals(TEXT("front"), ESearchCase::IgnoreCase)) GetWorld()->SpawnActor<AFootballFrontDirector>();
	else if (Mode.Equals(TEXT("drill"), ESearchCase::IgnoreCase)) GetWorld()->SpawnActor<AFootballDrillDirector>();
	else if (Mode.Equals(TEXT("tackle"), ESearchCase::IgnoreCase)) GetWorld()->SpawnActor<AFootballTackleDirector>();
	else if (Mode.Equals(TEXT("bump"), ESearchCase::IgnoreCase)) GetWorld()->SpawnActor<AFootballBumpDirector>(); // the collision test: today vs active ragdoll
	else if (Mode.Equals(TEXT("pass"), ESearchCase::IgnoreCase) || FParse::Param(FCommandLine::Get(), TEXT("FootballEleven")))
		GetWorld()->SpawnActor<AFootballPassPlayDirector>();
	else if (Mode.IsEmpty() && AFootballShell::WantsMenu()) GetWorld()->SpawnActor<AFootballShell>(); // a plain launch: the main menu
	else GetWorld()->SpawnActor<AFootballGameDirector>();
}
