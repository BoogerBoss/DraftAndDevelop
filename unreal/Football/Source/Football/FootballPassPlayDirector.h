#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballLookAhead.h"
#include "FootballQbAnim.h"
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
// (tap = bullet, hold LT = touch, hold RT = lob), left stick moves. Start: watch AI vs AI.
// Back: restart. Keyboard: J K L U I throw, WASD move, Ctrl touch, Shift lob/sprint, T, R.
// Command line: -FootballWatch, -FootballShot=<png> -FootballShotTime=<s>,
// -FootballGifDir=<dir> -FootballGifFrames=<n> -FootballGifStart=<s> (with -benchmark -fps=30).
// A designed run instead of passes: -FootballRun=<n> (the run book: 0 inside zone left ...; 11-on-11).
// Demo throws: -FootballPlay=<n> -FootballThrowTo=<0-4> -FootballThrowAt=<s> [-FootballTouch|-FootballLob]
// [-FootballSideCam] plays one scripted throw, traces the ball's path, and holds at the end.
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
	static constexpr int32 MaxBodies = 22; // QB, 5 receivers, 7 defenders, then 5 OL + 4 DL in 11-on-11
	int32 NumBodies = 13;
	bool bEleven = false;
	int32 QbCam = 0; // -FootballQbCam=1 (side) / 2 (behind): a close camera on the QB (judging his drop and throw)
	bool bUnderCenter = false; // -FootballUnderCenter: passes from under centre (11-on-11; the QB's 3 / 5 / 7-step drops)

	struct FSnapshot
	{
		FFootballBodyPose Body[MaxBodies];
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
	// Animation step 2: each body's path (the past from the sim, the future from a copy run ahead with the stick held).
	FFootballLookAhead LookAhead;
	FFootballQbAnim QbAnim; // the QB's drop and throw clips (presentation)
	FFootballBallHandOff BallHandOff; // the drawn ball leaves the drawn hand
	fsim::Input HeldInput;
	bool bHeldHuman = false;
	double LookAheadMs = 0.0;
	int32 LookAheadFrames = 0;
	double Accumulator = 0.0;
	int32 PlayIndex = 0;
	int32 RunIndex = -1; // -FootballRun=<n>: every play is this designed run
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

	// Scripted demo throw (see the command line above).
	int32 ScriptThrowTo = -1;
	float ScriptThrowAt = 1.5f;
	bool bScriptTouch = false;
	bool bScriptLob = false;
	bool bScriptThrown = false;
	bool bSideCam = false;
	bool bCloseCam = false; // -FootballCloseCam: (animation review) low and close on the ball - its catcher, its carrier
	TArray<FVector> BallTrail;
};
