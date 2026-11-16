#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FootballDrillGameMode.generated.h"

// No pawn to fly around: the player controller just feeds the drill. Spawns the drill director
// if the level doesn't already have one, so any map with a floor and lights can host the drill.
UCLASS()
class FOOTBALL_API AFootballDrillGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFootballDrillGameMode();
	virtual void StartPlay() override;
};
