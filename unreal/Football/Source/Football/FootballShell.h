#pragma once

// The game's front door (3D roadmap step 2): a plain launch opens the main menu over the stadium.
//   Play Now  - pick home and away from the default league's teams, then a game (AFootballGameDirector).
//   Franchise - the management front end (-FootballMode=front's flow, AFootballFrontDirector).
//   Settings  - quarter length, volumes, the play clock, camera (FFootballSettings).
//   Quit.
// The game's pause menu "Quit to menu" comes back here. Any capture or test switch (-FootballWatch, -FootballShot,
// -FootballOffenseBot...) skips the menu and plays as before; -FootballMenu forces it.
// Checks without a human: -FootballMenuGo=teams|settings|play opens that screen (play: starts the picked game at once);
// with -FootballShot=<png> -FootballShotTime=<s> a shot then exit; -FootballHome=<id> -FootballAway=<id> pick the teams.

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "FootballShell.generated.h"

class ACameraActor;
class AFootballGameDirector;
class AFootballFrontDirector;

UCLASS()
class FOOTBALL_API AFootballShell : public AActor
{
	GENERATED_BODY()

public:
	AFootballShell();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;
	// Should a plain launch open the menu? (No capture or test switch on the command line, or -FootballMenu.)
	static bool WantsMenu();

private:
	void ShowMain();
	void ShowTeams();
	void StartGame();
	void StartFranchise();
	void BackToMenu();          // from the game's pause menu or final
	void ShowBackdrop(bool bShow);

	int32 HomeIndex = 0, AwayIndex = 1;
	float Orbit = 0.f;
	bool bInGame = false;
	FString ShotPath;
	float ShotTime = 3.f, Time = 0.f;
	bool bShotTaken = false;
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	UPROPERTY() TArray<TObjectPtr<AActor>> Backdrop; // the field and stadium behind the menu
	UPROPERTY() TObjectPtr<AFootballGameDirector> Game;
	UPROPERTY() TObjectPtr<AFootballFrontDirector> Front;
};
