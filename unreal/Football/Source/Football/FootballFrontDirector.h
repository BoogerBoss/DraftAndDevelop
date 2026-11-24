#pragma once

// The management front end (-FootballMode=front): owns an fmgmt::Front (the franchise, run by management and the sim on
// the front's own worker thread) and puts its screen (SFootballFront) over the viewport.
// Checks without a human: -FootballFrontAuto=N builds a league (-FootballLeague=default-32 | stage4-8, default the small
// one; -FootballSeed=<n>), picks -FootballTeam=<id> (default the first team), presses Continue N times, and with
// -FootballShot=<abs path.png> takes a screenshot -FootballShotTime seconds (default 1) after the last stop, then exits.

#include <memory>

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "footballmgmt/front.h"

#include "FootballFrontDirector.generated.h"

class SFootballFront;
class SWidget;

UCLASS()
class FOOTBALL_API AFootballFrontDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballFrontDirector();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

private:
	void TickAuto(float DeltaSeconds);

	std::unique_ptr<fmgmt::Front> Front;
	TSharedPtr<SFootballFront> Screen;
	TSharedPtr<SWidget> ScreenHost;

	// the check without a human
	int AutoStops = -1;
	int AutoDone = 0;
	FString AutoTeam;
	FString ShotPath;
	float ShotTime = 1.f;
	float SettledFor = 0.f;
	bool bShotTaken = false;
};
