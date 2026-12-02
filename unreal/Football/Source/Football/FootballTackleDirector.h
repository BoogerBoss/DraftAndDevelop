#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballLookAhead.h"
#include "FootballPlayerVisual.h"
#include "footballsim/tackledrill.h"
#include "FootballTackleDirector.generated.h"

class ACameraActor;
class UStaticMeshComponent;

// Build stage 2 in 3D: the open-field tackling drill (ball carrier vs one to three tacklers),
// shown up close from the side so the contact reads: grabs, drag-downs, broken tackles, falls.
// Run with -FootballMode=tackle. -FootballSlowMo=<0..1> slows the clock (for recordings).
// Controller: you carry: right stick left / right juke, up truck (Z / C, V); A stiff-arm, B spin,
// X dive; Start: watch AI.
UCLASS()
class FOOTBALL_API AFootballTackleDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballTackleDirector();

	UPROPERTY(EditAnywhere, Category = "Drill") bool bWatchAI = false;
	UPROPERTY(EditAnywhere, Category = "Drill") int64 Seed = 2026;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	static constexpr int32 MaxBodies = 4;

	struct FSnapshot
	{
		FFootballBodyPose Body[MaxBodies];
	};

	void NewRep();
	void StepSim(APlayerController* PC);
	FSnapshot Capture() const;
	void UpdateCamera(float DeltaSeconds);
	void ShowHud() const;
	void HandleCapture(float RealDelta);

	TUniquePtr<fsim::TackleDrill> Drill;
	int32 NumBodies = 2;
	FSnapshot Prev, Curr;
	double Accumulator = 0.0;
	int32 Rep = 0;
	float OverTime = 0.f;
	float SlowMo = 1.f;
	float PlayTime = 0.f;
	FVector CameraFocus = FVector::ZeroVector;
	// The carrier held: a copy of the drill run on to see when he goes down, so the tackle's animation starts at the
	// grip, as in the game (FootballMoveCue::EarlyPairs).
	FFootballLookAhead LookAhead;
	fsim::Input HeldInput;
	bool bHeldHuman = false;

	FString GifDir;
	int32 GifFrames = 0;
	int32 GifFramesTaken = 0;
	float GifStart = 0.3f;

	UPROPERTY() TArray<TObjectPtr<AFootballPlayerVisual>> Visuals;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> BallMesh;
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	bool bTacklersLow = false;
	bool bElusive = false;
};
