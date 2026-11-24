#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballPlayerVisual.h"
#include "footballsim/game.h"
#include "footballsim/kickplay.h"
#include "footballsim/passplay.h"
#include "footballmgmt/sim_tracker.h"
#include "FootballGameDirector.generated.h"

class ACameraActor;
class UStaticMeshComponent;
class UTextRenderComponent;

// A whole game in 3D: runs fsim::Game snap by snap (11-on-11 plays), shows each play with
// mannequins and a 3D ball, and keeps a scoreboard and play-by-play. The sim decides everything;
// this actor reads input, picks the human's play, and draws.
//
// Kicks: the game plays them itself (kickoffs, punts, field goals, extra points) and records each
// one; before the next snap this replays them - a kickoff or punt tick by tick with all 22 (the
// same play: the sim is deterministic), a field goal as the ball's flight from the hold. All AI;
// hold Y (F) to fast-forward, A (Space) to skip.
//
// You play offense: before each snap pick the play (the AI's call is the default) and where the QB
// starts his eyes, then snap it; you're the QB, then the ball carrier. Until defence control
// exists you call and play every offensive snap, for both teams; the defences are AI.
// -FootballHomeOnly: you only play the Home team's (blue) offense and watch the Away drives.
//
// Pre-snap: D-pad left/right (or arrows) change the play, LB (or Q) cycles the eyes
// (middle / left / right), A (or Space) snaps it. Live: as the pass-play view - stick moves,
// tap A/B/X/Y/RB (J K L U I) to throw (LT touch, RT lob); with the ball right stick left / right
// jukes that way, right stick up trucks (Z / C, V), A stiff-arm, B spin, X dive.
// Start (T): watch the AI play both sides. Hold Y (F) while watching: fast-forward.
// Back (R): new game.
// Game day (the franchise's handoff, FootballFrontDirector): Manage() before BeginPlay gives the director your game as
// management built it - both real teams, your side, the names. You play your side's offense only; Back (R) sims the
// rest of the game instead of starting a new one, and at the final A (Space) hands the finished game back.
// Command line: -FootballWatch, -FootballHomeOnly, -FootballSeed=<n>, -FootballShot=<png> -FootballShotTime=<s>.
// Kick checks: -FootballShotKicks=<n> -FootballShotKickAt=<s> take a shot <s> into each of the first
// n kicks (<png> gets _k1, _k2...), then quit; -FootballSpeed=<x> runs the snaps between faster.
UCLASS()
class FOOTBALL_API AFootballGameDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballGameDirector();

	UPROPERTY(EditAnywhere, Category = "Game") bool bWatchAI = false;
	// You play both teams' offense (true) or only Home's (false).
	UPROPERTY(EditAnywhere, Category = "Game") bool bPlayBothOffenses = true;
	UPROPERTY(EditAnywhere, Category = "Game") int64 Seed = 2026;

	// Game day: play this game (spawn deferred, call before FinishSpawning). Done runs once the final is
	// acknowledged (or straight away under -FootballFrontAuto); read the game and its tracker there.
	void Manage(const fsim::GameSetup& Setup, int32 YourSide, const FString& HomeName, const FString& AwayName, TFunction<void()> Done);
	const fsim::Game* GetGame() const { return Game.Get(); }
	const fmgmt::SimGameTracker* GetTracker() const { return Tracker.Get(); }
	// The AI plays the rest of the game at once (from wherever it stands); the final shows.
	void SimRest();
	bool IsOver() const { return Stage == EStage::Over; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

private:
	enum class EStage : uint8 { PreSnap, Live, Result, Kick, KickDone, Over };
	static constexpr int32 MaxBodies = 22;
	static int32 NumPass() { return int32(fsim::playbook().size()); }  // the pass concepts come first
	static int32 NumCalls() { return NumPass() + int32(fsim::run_book().size()); } // then the run book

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
	void PullLog(int32 UpTo = -1);   // the play-by-play into the ticker (up to a line index; -1 all)
	void ShowNextSnap();             // the prepared snap's field and formation, pre-snap
	void StartKick();                // show PendingKicks[KickIndex]
	void StepKick(float Dt);
	void FinishKick();
	FSnapshot CaptureKick() const;
	bool PoseFieldGoal(float T, FSnapshot& S) const; // true once the ball is done
	void PlaceBall(float Alpha);
	void DrawPlayers(float Alpha, float DeltaSeconds);
	void BuildFieldFor(int32 Offense, int32 Yardline, int32 ToGo, bool bScrimmageLines);
	bool HumanOnOffense() const;
	FString CallName(int32 Choice) const;

	TUniquePtr<fsim::Game> Game;
	TUniquePtr<fmgmt::SimGameTracker> Tracker; // quarter scores and key plays for the box score
	// Game day (Manage)
	bool bManaged = false;
	fsim::GameSetup ManagedSetup;
	TFunction<void()> OnDone;
	bool bDoneSent = false;
	int32 HumanTeam = 0;             // the side you play when not playing both
	FString Names[2] = {TEXT("HOME"), TEXT("AWAY")};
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
	int32 ShotKicks = 0;             // kick checks: shots wanted, one per kick
	int32 ShotsDone = 0;
	float ShotKickAt = 2.f;
	bool bKickShotPending = false;
	float ExitAt = -1.f;
	float SnapSpeed = 1.f;           // -FootballSpeed: the watched snaps between kicks

	UPROPERTY() TArray<TObjectPtr<AFootballPlayerVisual>> Visuals;
	UPROPERTY() TArray<TObjectPtr<UTextRenderComponent>> Labels;
	UPROPERTY() TArray<TObjectPtr<AActor>> FieldActors;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> BallMesh;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> LandingRing;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> EyesRing;
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	FVector CameraFocus = FVector::ZeroVector;

	// Kicks being shown before the next snap.
	TUniquePtr<fsim::KickPlay> Kick;
	TArray<fsim::KickRecord> PendingKicks;
	int32 KickIndex = 0;
	int32 KicksSeen = 0;
	float KickTime = 0.f;            // a field goal's clock (s from the snap)
	int32 KickTeam = 0;              // the kicking team
};
