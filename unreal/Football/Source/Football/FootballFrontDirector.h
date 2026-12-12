#pragma once

// The management front end (-FootballMode=front): owns an fmgmt::Front (the franchise, run by management and the sim on
// the front's own worker thread) and puts its screen (SFootballFront) over the viewport.
// Game day: "Play the game" hands your game out of the Continue (Front::play_game / take_match); this spawns the 3D
// match (AFootballGameDirector, managed) with the screen hidden and game input, and when you acknowledge the final
// hands the finished game back (finish_match) - the rest of the day sims and the Continue goes on to Monday's recap.
// Checks without a human: -FootballFrontAuto=N builds a league (-FootballLeague=default-32 | stage4-8, default the small
// one; -FootballSeed=<n>), picks -FootballTeam=<id> (default the first team), presses Continue N times, and with
// -FootballShot=<abs path.png> takes a screenshot -FootballShotTime seconds (default 1) after the last stop, then exits.
// Data: -FootballData=<dir> names management's data folder; a packaged game finds its staged copy
// (<project>/FootballData) by itself; otherwise the repo's data/.
// -FootballFrontPlay: on game day the check plays the game instead (the AI watching itself for -FootballMatchTime
// seconds, default 4, a shot <png>_match.png, then sim the rest); that counts as one of the N.

#include <memory>

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "footballmgmt/front.h"

#include "FootballFrontDirector.generated.h"

class AFootballGameDirector;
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
	void StartMatch(std::shared_ptr<const fmgmt::FrontMatch> M);
	void EndMatch(bool bFinished); // back to the screen: the game to the front (left early: the sim finishes it from there)
	void HandBack(AFootballGameDirector* D); // the game to management, finished by the sim from where it stands (F8)
	void ShowScreen(bool bShow);
public:
	// Management's data folder for this run ("" = management's default). Used for every league built here.
	static std::string DataDir();
private:

	std::unique_ptr<fmgmt::Front> Front;
	TSharedPtr<SFootballFront> Screen;
	TSharedPtr<SWidget> ScreenHost;
	UPROPERTY() TObjectPtr<AFootballGameDirector> Match;

	// the check without a human
	int AutoStops = -1;
	int AutoDone = 0;
	bool bAutoPlay = false;
	float MatchTime = 4.f;
	float MatchFor = 0.f;
	bool bMatchShot = false;
	FString AutoTeam;
	FString ShotPath;
	float ShotTime = 1.f;
	float SettledFor = 0.f;
	bool bShotTaken = false;
};
