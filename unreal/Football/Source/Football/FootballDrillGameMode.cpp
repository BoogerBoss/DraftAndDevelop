#include "FootballDrillGameMode.h"

#include "EngineUtils.h"
#include "FootballDrillDirector.h"

AFootballDrillGameMode::AFootballDrillGameMode()
{
	DefaultPawnClass = nullptr;
}

void AFootballDrillGameMode::StartPlay()
{
	Super::StartPlay();
	for (TActorIterator<AFootballDrillDirector> It(GetWorld()); It; ++It)
	{
		return; // the level placed one
	}
	GetWorld()->SpawnActor<AFootballDrillDirector>();
}
