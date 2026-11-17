#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballPlayerVisual.h"
#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "FootballGameDirector.generated.h"

class ACameraActor;
class UStaticMeshComponent;
class UTextRenderComponent;

// A whole game in 3D: runs fsim::Game snap by snap (11-on-11 plays, kicks resolved by the sim's
// rules), shows each play with mannequins and a 3D ball, and keeps a scoreboard and play-by-play.
// The sim decides everything; this actor reads input, picks the human's play, and draws.
//
// You are the Home team (blue) on offense: before each snap pick the play (the AI's call is the
// default) and where the QB starts his eyes, then snap it. You're the QB, then the ball carrier.
// Your defence and the Away team's drives are AI (watch, or fast-forward).
//
// Pre-snap: D-pad left/right (or arrows) change the play, LB (or Q) cycles the eyes
// (middle / left / right), A (or Space) snaps it. Live: as the pass-play view - stick moves,
// tap A/B/X/Y/RB (J K L U I) to throw (LT touch, RT lob); with the ball A juke, B spin, X stiff-arm,
// Y truck, RB dive. Start (T): watch the AI play both sides. Hold Y (F) while watching: fast-forward.
// Back (R): new game.
// Command line: -FootballWatch, -FootballSeed=<n>, -FootballShot=<png> -FootballShotTime=<s>.
UCLASS()
class FOOTBALL_API AFootballGameDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballGameDirector();

	UPROPERTY(EditAnywhere, Category = "Game") bool bWatchAI = false;
	UPROPERTY(EditAnywhere, Category = "Game") int64 Seed = 2026;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	enum class EStage : uint8 { PreSnap, Live, Result, Over };
	static constexpr int32 MaxBodies = 22;
	static constexpr int32 NumCalls = 11; // six pass concepts, then five runs

	struct FSnapshot
	{
		FFootballBodyPose Body[MaxBodies];
		FVector Ball = FVector::ZeroVector;
		FVector BallVelocity = FVector::ZeroVector;
		fsim::BallState BallState = fsim::BallState::Held;
		int32 Holder = 0;
	};

	void NewGame();
	void NextSnap();                 // ask the game for the next play; kicks resolve on the way
	void Snap();                     // build the play from the call and go live
	void StepSim(APlayerController* PC);
	void PreSnapInput(APlayerController* PC);
	FSnapshot Capture() const;
	void BuildField();
	void ShowPlay();                 // pose the visuals for a new play
	void UpdateBall(float Alpha);
	void UpdateLabels();
	void UpdateCamera(float DeltaSeconds);
	void ShowHud() const;
	void HandleCapture();
	void PullLog();
	bool HumanOnOffense() const;
	FString CallName(int32 Choice) const;

	TUniquePtr<fsim::Game> Game;
	TUniquePtr<fsim::PassPlay> Play;
	fsim::PassSetup Call;
	int32 Choice = 0;                // the human's pick (0-5 passes, 6-10 runs)
	fsim::EyesStart Eyes = fsim::EyesStart::Middle;
	EStage Stage = EStage::PreSnap;
	float StageTime = 0.f;
	FSnapshot Prev, Curr;
	double Accumulator = 0.0;
	float PlayTime = 0.f;
	int32 NumBodies = 22;
	int32 LogSeen = 0;
	TArray<FString> Ticker;          // the last few play-by-play lines
	fsim::GameState SnapState;       // the situation at this snap (for the HUD and field)

	FString ShotPath;
	float ShotTime = 3.f;
	bool bShotTaken = false;

	UPROPERTY() TArray<TObjectPtr<AFootballPlayerVisual>> Visuals;
	UPROPERTY() TArray<TObjectPtr<UTextRenderComponent>> Labels;
	UPROPERTY() TArray<TObjectPtr<AActor>> FieldActors;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> BallMesh;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> LandingRing;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> EyesRing;
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	FVector CameraFocus = FVector::ZeroVector;
};
