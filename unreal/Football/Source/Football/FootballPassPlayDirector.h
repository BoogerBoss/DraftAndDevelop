#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballPlayerVisual.h"
#include "footballsim/passplay.h"
#include "FootballPassPlayDirector.generated.h"

class ACameraActor;
class UStaticMeshComponent;
class UTextRenderComponent;

// Build stage 1 in 3D: runs the 7-on-7 pass play sim at a fixed 60 Hz and shows it with twelve
// mannequins and a 3D ball, camera behind the quarterback following the ball. The sim decides
// everything; this actor reads input and draws.
//
// Controller: you're the QB, then the ball carrier. Tap A/B/X/Y/RB to throw to that receiver
// (hold RT for a touch pass), left stick moves. Start: watch AI vs AI. Back: restart.
// Keyboard: J K L U I throw, WASD move, Shift touch/sprint, T watch, R restart.
// Command line: -FootballWatch, -FootballShot=<png> -FootballShotTime=<s>,
// -FootballGifDir=<dir> -FootballGifFrames=<n> -FootballGifStart=<s> (with -benchmark -fps=30).
UCLASS()
class FOOTBALL_API AFootballPassPlayDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballPassPlayDirector();

	UPROPERTY(EditAnywhere, Category = "Play") bool bWatchAI = false;
	UPROPERTY(EditAnywhere, Category = "Play") int64 Seed = 2026;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	static constexpr int32 NumBodies = 13; // QB, 5 receivers, 7 defenders (sim ids 0..12)

	struct FSnapshot
	{
		FFootballBodyPose Body[NumBodies];
		FVector Ball = FVector::ZeroVector;
		FVector BallVelocity = FVector::ZeroVector;
		fsim::BallState BallState = fsim::BallState::Held;
		int32 Holder = 0;
	};

	void NewPlay();
	void StepSim(APlayerController* PC);
	FSnapshot Capture() const;
	void UpdateBall(float Alpha);
	void UpdateLabels();
	void UpdateCamera(float DeltaSeconds);
	void ShowHud() const;
	void HandleCapture();

	TUniquePtr<fsim::PassPlay> Play;
	FSnapshot Prev, Curr;
	double Accumulator = 0.0;
	int32 PlayIndex = 0;
	int32 Completions = 0;
	int32 Attempts = 0;
	float TotalYards = 0.f;
	float OverTime = 0.f;
	float PlayTime = 0.f;

	FString ShotPath;
	float ShotTime = 3.f;
	bool bShotTaken = false;
	FString GifDir;
	int32 GifFrames = 0;
	int32 GifFramesTaken = 0;
	float GifStart = 0.3f;

	UPROPERTY() TArray<TObjectPtr<AFootballPlayerVisual>> Visuals;
	UPROPERTY() TArray<TObjectPtr<UTextRenderComponent>> Labels;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> BallMesh;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> LandingRing;
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	FVector CameraFocus = FVector::ZeroVector;
};
