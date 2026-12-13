#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballCoast.h"
#include "FootballLookAhead.h"
#include "FootballQbAnim.h"
#include "FootballPlayerVisual.h"
#include "FootballStadiums.h"
#include "FootballTeams.h"
#include "footballcall/booth.h"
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
// You play the Home team (blue), both ways (rulebook 38). On offense: before each snap pick the play
// (the AI's call is the default) and where the QB starts his eyes, then snap it; you're the QB, then
// the ball carrier. On defence the AI coordinator makes the call (shown); you pick the defender you
// play and say when you're ready, the AI offense snaps it, and you play him.
// -FootballOffenseOnly: the old way - you call and play every offensive snap for both teams, the
// defences are AI.
//
// Offense pre-snap: D-pad left/right (or arrows) change the play, LB (or Q) cycles the eyes
// (middle / left / right), A (or Space) snaps it. Live: as the pass-play view - stick moves,
// tap A/B/X/Y/RB (J K L U I) to throw (LT touch, RT lob); with the ball right stick left / right
// jukes that way, right stick up trucks (Z / C, V), A stiff-arm, B spin, X dive.
// Defence pre-snap: B (K) alone - the next defender in line; B with the left stick held - the
// nearest defender that way; D-pad up/down (arrows) set the switch delay (off / 0.15 / 0.3 / 0.5 s);
// A (Space) ready. Live: he plays his job until you touch the stick, then he's yours; RT (Shift)
// sprint, B (K) switch to the man nearest the ball, X (L) dive, ball in the air: Y (U) go for the
// pick, X (L) swat it, A (J) hit the receiver as it gets there (#112).
// Start (T): watch the AI play both sides. Hold Y (F) while watching: fast-forward.
// Back (R): new game.
// Game day (the franchise's handoff, FootballFrontDirector): Manage() before BeginPlay gives the director your game as
// management built it - both real teams, your side, the names. You play your side (its offense, and its defence as
// Home does in a plain game); Back (R) sims the rest of the game instead of starting a new one, and at the final
// A (Space) hands the finished game back.
// Command line: -FootballWatch, -FootballOffenseOnly, -FootballSeed=<n>, -FootballSwitchDelay=<s> (0 off),
// -FootballShot=<png> -FootballShotTime=<s>. -FootballDefenceBot: a scripted user on defence (captures):
// Home's offense is AI; your man runs at the ball after 0.8 s, switches when it's thrown, dives at
// the carrier; review frames (-FootballGifDir) are taken only on the defensive snaps.
// Kick checks: -FootballShotKicks=<n> -FootballShotKickAt=<s> take a shot <s> into each of the first
// n kicks (<png> gets _k1, _k2...), then quit; -FootballSpeed=<x> runs the snaps between faster.
UCLASS()
class FOOTBALL_API AFootballGameDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballGameDirector();

	UPROPERTY(EditAnywhere, Category = "Game") bool bWatchAI = false;
	// You play every offense for both teams, defences AI (true), or Home both ways (false, the default).
	UPROPERTY(EditAnywhere, Category = "Game") bool bOffenseOnly = false;
	// After a switch in play: seconds before the stick takes the new man (0: at once). Pre-snap D-pad up/down.
	UPROPERTY(EditAnywhere, Category = "Game") float SwitchDelay = 0.3f;
	UPROPERTY(EditAnywhere, Category = "Game") int64 Seed = 2026;

	// Game day: play this game (spawn deferred, call before FinishSpawning). Done runs once the final is
	// acknowledged (or straight away under -FootballFrontAuto); read the game and its tracker there.
	void Manage(const fsim::GameSetup& Setup, int32 YourSide, const FString& HomeName, const FString& AwayName, TFunction<void()> Done);
	// Game day: the commentary booth's knowledge of this game (real names, backgrounds, season memory; #110).
	void ManageBooth(const fcall::BoothInfo& Info)
	{
		ManagedBooth = Info;
		bManagedBooth = true;
	}
	// Play Now (the main menu, step 2): these two teams' names and colours on the sim's even default rosters; QuitToMenu
	// runs when the pause menu or the final goes back to the menu (spawn deferred, call before FinishSpawning).
	void PlayNow(const FFootballTeamInfo& Home, const FFootballTeamInfo& Away, TFunction<void()> QuitToMenu);
	const fsim::Game* GetGame() const { return Game.Get(); }
	const fmgmt::SimGameTracker* GetTracker() const { return Tracker.Get(); }
	// The AI plays the rest of the game at once (from wherever it stands); the final shows.
	void SimRest();
	// The same without drawing anything (a franchise game left early, the screens going away): the play in progress
	// finishes AI against AI, then the sim plays on from that score, clock, possession, spot, down, timeouts, energy,
	// injuries and momentum; the tracker keeps every play you played (audit F8, Rob 2026-12-09).
	void FinishByAI();
	bool IsOver() const { return Stage == EStage::Over; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

private:
	enum class EStage : uint8 { PreSnap, Live, Result, Kick, KickDone, Over, Replay };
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
	void PreSnapDefenceInput(APlayerController* PC);
	fsim::Input ReadPad(APlayerController* PC, bool bDefence) const; // the controller as a sim input this tick
	fsim::Input DefenceBot();        // -FootballDefenceBot: a scripted user defender
	bool HumanOnDefense() const;
	FString UserJob() const;
	FSnapshot Capture() const;
	void BuildField();
	void ShowPlay();                 // pose the visuals for a new play
	void UpdateBall(float Alpha);
	void UpdateLabels();
	void UpdateCamera(float DeltaSeconds);
	void ShowHud();                  // the HUD (FootballUI), or the debug text under -FootballDebugHud
	void ShowDebugHud() const;
	void FillHud(struct FFootballHudState& H);
	void OpenPause();
	void ShowSummary(bool bFinal);   // halftime / the final (FootballUI)
	void SetTeams(const FFootballTeamInfo& Home, const FFootballTeamInfo& Away);
	bool Blocked() const;            // a menu is up: the game waits
	FString PlayerName(int32 Team, int32 Person) const;
	void HandleCapture();
	void PullLog(int32 UpTo = -1);   // the play-by-play into the ticker (up to a line index; -1 all)
	void FeedBooth();                // the commentary booth (#110): new play records, a kick's once it has been shown
	void PumpBooth(float GameSeconds); // the booth's lines into the ticker at their times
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
	TUniquePtr<fsim::GameSetup> ManagedSetup; // (on the heap, like SnapReport)
	TFunction<void()> OnDone;
	bool bDoneSent = false;
	int32 HumanTeam = 0;             // the side you play when not playing both
	FString Names[2] = {TEXT("HOME"), TEXT("AWAY")};
	// The teams' look (step 2): abbreviations for the score bug, colours for the field, bug and (step 6) jerseys.
	FFootballTeamInfo TeamInfo[2] = {FootballTeams::DefaultHome(), FootballTeams::DefaultAway()};
	FString Abbrev[2] = {TEXT("HOME"), TEXT("AWAY")};
	FLinearColor TeamColour[2] = {FLinearColor(0.05f, 0.25f, 0.9f), FLinearColor(0.9f, 0.22f, 0.05f)};
	bool bPlayNow = false;
	TFunction<void()> OnQuitToMenu;
	bool bHalftimeShown = false, bFinalShown = false;
	float PauseAt = -1.f, FinalAt = -1.f; // -FootballPauseAt / -FootballFinalAt (captures)
	bool bPauseOpened = false, bFinalForced = false;
	int32 LastQuarterSeen = 1;
	fcall::BoothInfo NameInfo; // the names the booth uses (the box score's leaders)
	TUniquePtr<fsim::PassPlay> Play;
	// The snap's setup, on the heap (the full rating card, #92, made it big enough to push the director past the 64 KB
	// Unreal allows a class's size in its reflection data); Call names it as before.
	TUniquePtr<fsim::PassSetup> CallStore = MakeUnique<fsim::PassSetup>();
	fsim::PassSetup& Call = *CallStore;
	int32 Choice = 0;                // the human's pick (0-5 passes, 6-10 runs)
	fsim::EyesStart Eyes = fsim::EyesStart::Middle;
	EStage Stage = EStage::PreSnap;
	float StageTime = 0.f;
	FSnapshot Prev, Curr;
	// Animation step 2: each body's path (the past from the sim, the future from a copy run ahead with the stick held).
	FFootballLookAhead LookAhead;
	FFootballCoast Coast; // after the whistle: men still up pull up over a second or two (presentation)
	FFootballQbAnim QbAnim; // the QB's drop and throw clips (presentation)
	// #184 Unreal item 6: hit as he throws - the rusher's arms on him (HitThrowBy, for HitThrowFor s), the QB jolted, the
	// ball wobbling in its flight (BallWobble: on until it lands or is caught).
	bool bHitThrowShown = false, bBallWobble = false;
	int32 HitThrowBy = -1;
	float HitThrowFor = 0.f, WobbleTime = 0.f;
	void TickHitThrow(float DeltaSeconds);
	FFootballBallHandOff BallHandOff; // the drawn ball leaves the drawn hand
	fsim::Input HeldInput;
	bool bHeldHuman = false;
	fsim::Input HeldDefence;
	bool bHeldDefence = false;
	int32 UserDefender = -1;         // the body you play on defence (picked pre-snap; the sim switches it in play)
	bool bDefenceBot = false;
	bool bOffenseBot = false; // -FootballOffenseBot (captures): snaps, hands off the stick, throws to the first read at BotThrowAt
	float BotThrowAt = 2.4f;  // s after the snap (-FootballBotThrowAt=<s>)
	bool bBotSwitched = false;
	double Accumulator = 0.0;
	float PlayTime = 0.f;
	int32 NumBodies = 22;
	int32 LogSeen = 0;
	// #93: the injury pop-up - the game log's injury lines (on the play, the tent's call, aggravated), each shown for a few
	// seconds; how far through the log it has looked.
	mutable int32 PopupSeen = 0;
	mutable FString PopupText;
	mutable double PopupUntil = 0;
	TArray<FString> Ticker;          // the last few play-by-play lines
	// The commentary booth (#110): its lines replace the plain play-by-play in the ticker (-FootballPlainTicker keeps it).
	bool bPlainTicker = false;
	fcall::BoothInfo ManagedBooth;          // game day: management's names and backgrounds (else made-up names)
	bool bManagedBooth = false;
	TUniquePtr<fcall::RuleSet> BoothRules;  // the line files (data/commentary), loaded once
	TUniquePtr<fcall::Booth> Booth;
	int32 RecordsFed = 0, KickRecordsFed = 0, KicksShown = 0, BoothLinesShown = 0;
	int32 SnapRecord = -1;                  // the record of the snap just applied, and its detail (also the banner's first down and the flag: F16, F17)
	TUniquePtr<fsim::PassReport> SnapReport; // (on the heap: the class stays under the 64 KB reflection limit)
	const fsim::PlayRecord* SnapPlayRecord() const;
	std::vector<fsim::PlayEvent> SnapEvents;
	FString SnapCallName;
	// Each booth line waits for its moment (a broadcast's order: the set-up before the snap, the call as the play
	// ends, the result a beat later, the analyst after): game seconds on the booth's own clock.
	struct FBoothLine
	{
		FString Text;
		double ShowAt = 0.0;
		int32 Index = -1;        // booth plan 7a: its place in the booth's lines (to tell the booth it was cut)
		int32 Snap = -1;         // the play it is about
		bool bDroppable = false; // optional, and its rule doesn't survive the snap: dropped if the next snap starts first
	};
	int32 BoothLinesDropped = 0; // booth plan 7b (the log's count)
	TArray<FBoothLine> BoothQueue;
	double BoothClock = 0.0;
	fsim::GameState SnapState;       // the situation at this snap (for the HUD and field)

	FString ShotPath;
	FString GifDir;
	int32 GifFrames = 0, GifFramesTaken = 0;
	float GifStart = 0.f;
	float GifEvery = 0.f, NextGifAt = 0.f; // -FootballGifEvery
	float HalftimeAt = -1.f;               // when halftime came up (unattended runs go on after 8 s)
	FString CrowdCam;         // -FootballCrowdCam=side|away|end|press|tunnel|sky|skyend|outside: (crowd and bowl review) close on the lower deck's fans
	bool bStadiumCam = false; // -FootballStadiumCam: (lighting review) a wide fixed view of the stands, rim lights and far board
	bool bCloseCam = false;   // -FootballCloseCam: (animation review) a low close camera on the ball - its catcher, its carrier
	bool bGifCarries = false; // -FootballGifCarries: frames only while someone carries the ball, and a second after the whistle
	TArray<uint64> GifAround; // -FootballGifAround=f1,f2,...: frames only from 0.75 s before to 1.75 s after each engine frame (fixed timestep)
	float GifTail = 0.f;      // ... seconds of the whistle filmed so far
	float ShotTime = 3.f;
	bool bShotTaken = false;
	int32 ShotKicks = 0;             // kick checks: shots wanted, one per kick
	int32 ShotsDone = 0;
	float ShotKickAt = 2.f;
	bool bKickShotPending = false;
	float ExitAt = -1.f;
	float SimSpeed = 1.f;            // sim seconds a shown second this frame (fast-forward; paired contact paces by it)
	float SnapSpeed = 1.f;           // -FootballSpeed: the watched snaps between kicks

	UPROPERTY() TArray<TObjectPtr<AFootballPlayerVisual>> Visuals;
	UPROPERTY() TArray<TObjectPtr<UTextRenderComponent>> Labels;
	UPROPERTY() TArray<TObjectPtr<AActor>> FieldActors;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> BallMesh;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> LandingRing;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> EyesRing;
	UPROPERTY() TObjectPtr<UStaticMeshComponent> UserRing; // under the defender you play
	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	UPROPERTY() TObjectPtr<AActor> Stadium; // the bowl (spawned once, moved with the field each snap)
	bool bNoStadium = false;                // -FootballNoStadium
	FFootballStadium Ground;                // (step 6) the home team's ground: its stadium file (read at the first snap)
	bool bGroundSet = false;

	// Step 3, the pace between plays (rulebook 45). The break: the offense leaves the huddle and the defence its spots and
	// both jog to the formation (BreakDur s), then the play clock (real seconds, 25 at the break; -1 off) runs and the
	// AI snaps at AiSnapAt left (or at once when you say you're set: bHurry). Your offense snaps itself at 0.
	static constexpr float BreakDur = 1.6f;
	float BreakTime = BreakDur;
	float PlayClock = -1.f;
	float AiSnapAt = 9.f;
	bool bHurry = false;        // on defence, A: you're set, the AI snaps now
	bool bSnapQueued = false;   // your A during the break: snap once he's set
	void StartBreak();
	bool AiSnapNow() const;     // the AI offense's snap, by the play clock
	void RequestSnap();         // your A on offense
	FVector HuddleSpot(int32 Body) const;
	// The fourth-down call (your offense): go, punt or a field goal from a menu before the snap.
	bool bFourthAsked = false;
	void AskFourthDown();
	// The incompletion's bounce (presentation): from where the ball came down, a few hops along its line.
	bool bBounce = false;
	FVector BounceFrom = FVector::ZeroVector, BounceVel = FVector::ZeroVector;
	FVector BounceAt(float T, FRotator& Rot) const;
	// The result's banner (and the whistle) wait for a falling carrier to land.
	float ResultDelay = 0.f;
	// Pace measure (the report): real seconds since the kickoff and snaps shown.
	double RealSeconds = 0.0;
	int32 SnapsShown = 0;
	int32 QuarterMinutes = 2;   // this game's quarters (Settings, -FootballQuarterMinutes=N; 15 = a full game)
	bool bPaceLogged = false;
	// Step 4: the call screen over the field before the snap (yours on offense and on defence).
	void OpenCallScreen();
	FString CallSituation() const;
	// Step 5: sounds from the play's events, and the crowd's level.
	void EventSounds(const std::vector<fsim::PlayEvent>& Events, const fsim::World& W, int32 OffenseTeam); // OffenseTeam: the team on Side::Offense
	void CrowdTick(float DeltaSeconds);
	int32 EventsHeard = 0;
	bool bWhistled = false;
	float CrowdSwell = 0.f;
	// The fans' big moment (step 4): the side cheering and for how much longer.
	void FanMoment(int32 CheeringSide, float Seconds);
	int32 FanCheering = -1;
	float FanHold = 0.f;
	int32 FanIntoSide = -1;          // (stadium v2 step 6) a side's fans into it after a play (a first down, a stop), for FanIntoHold s
	float FanIntoHold = 0.f;
	bool bPlayTurnover = false; // this play's ball changed hands (an interception, the defence's fumble recovery)
	// Step 6, presentation: each body's uniform (the disc, the jersey and trim, the number), and the instant replay - the
	// last live play's snapshots, played again after a big play (BigPlay) or from the pause menu; A skips.
	void Dress(AFootballPlayerVisual* V, int32 Side, int32 Number, int32 Body = -1, bool bKick = false) const;
	mutable TMap<int32, FLinearColor> DirtBy;   // (jersey v2 step 6) each player's grass and mud, by side * 1000 + number
	bool BigPlay() const;            // a touchdown, a turnover or a gain of 20 yards or more (-FootballNoReplay: never)
	void StartReplay(bool bFromPause);
	void TickReplay(float DeltaSeconds, APlayerController* PC);
	TArray<FSnapshot> ReplayFrames;  // a snapshot each sim tick of the last live play
	fsim::GameState ReplaySnap;      // its situation (the field it was on)
	float ReplayT = 0.f, ReplayAlpha = 0.f;
	bool bReplayShown = false, bReplayFromPause = false;
	TArray<FSnapshot> SavedFrames;   // the snap you paused on (Prev, Curr), put back after a replay from the pause menu
	fsim::GameState SavedSnapState;  // (on the heap: the actor's size must stay under 64 KB for its reflected bools)
	FVector CameraFocus = FVector::ZeroVector;

	// Kicks being shown before the next snap.
	TUniquePtr<fsim::KickPlay> Kick;
	TArray<fsim::KickRecord> PendingKicks;
	int32 KickIndex = 0;
	int32 KicksSeen = 0;
	float KickTime = 0.f;            // a field goal's clock (s from the snap)
	int32 KickTeam = 0;              // the kicking team
};
