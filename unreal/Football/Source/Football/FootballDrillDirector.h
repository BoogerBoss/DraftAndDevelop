#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballPlayerVisual.h"
#include "footballsim/drill.h"
#include "FootballDrillDirector.generated.h"

class ACameraActor;
class AFootballPlayerVisual;

// Runs the M4 pass-rush drill (the real sim, at a fixed 60 Hz) and shows it with two
// characters. The sim decides everything; this actor only reads input and draws.
//
// Controller: left stick move, RT sprint, A bull rush (RT+A long arm), B swim/rip, X spin,
// Y toggle watching AI vs AI, Back restart. Keyboard: WASD, Shift, J/K/L, T, R.
// Command line: -FootballWatch (AI rusher), -FootballShot=<file.png> -FootballShotTime=<s>
// (screenshot then quit, for automated checks). -FootballGifDir=<dir> -FootballGifFrames=<n>
// saves one PNG per frame (run with -benchmark -fps=30 for a fixed time step), then quits.
UCLASS()
class FOOTBALL_API AFootballDrillDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballDrillDirector();
	virtual ~AFootballDrillDirector() override;

	UPROPERTY(EditAnywhere, Category = "Drill") int32 BlockerRating = 78;
	UPROPERTY(EditAnywhere, Category = "Drill") int32 RusherRating = 78;
	UPROPERTY(EditAnywhere, Category = "Drill") bool bWatchAI = false;
	UPROPERTY(EditAnywhere, Category = "Drill") int64 Seed = 2026;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	struct FSnapshot
	{
		FFootballBodyPose Body[2];
		bool bLinked = false;
	};

	void NewRep();
	void StepSim(APlayerController* PC);
	FSnapshot Capture() const;
	void ShowHud() const;
	bool KeyPressed(APlayerController* PC, const FKey& Key) const;

	TUniquePtr<fsim::PassRushDrill> Drill;
	FSnapshot Prev, Curr;
	double Accumulator = 0.0;
	int32 Rep = 0;
	int32 RusherWins = 0;
	int32 BlockerWins = 0;
	float OverTime = 0.f;
	float PlayTime = 0.f;
	FString ShotPath;
	float ShotTime = 3.f;
	bool bShotTaken = false;
	// Frame capture for GIFs: -FootballGifDir=<dir> -FootballGifFrames=<n> -FootballGifStart=<s>
	FString GifDir;
	int32 GifFrames = 0;
	int32 GifFramesTaken = 0;
	float GifStart = 0.3f;

	UPROPERTY() TObjectPtr<AFootballPlayerVisual> BlockerVisual;
	UPROPERTY() TObjectPtr<AFootballPlayerVisual> RusherVisual;
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
};
