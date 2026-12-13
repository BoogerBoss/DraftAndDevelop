#pragma once

// The management front end (-FootballMode=front): owns an fmgmt::Front (the franchise, run by management and the sim on
// the front's own worker thread) and puts the management UI over the viewport: a Common UI root (UFootballMgmtRoot)
// whose screen stack holds the shell (UFootballShellScreen: the league / team pick, then the shell - ui-spec.md).
// Game day: "Play the game" hands your game out of the Continue (Front::play_game / take_match); this spawns the 3D
// match (AFootballGameDirector, managed) with the screen hidden and game input, and when you acknowledge the final
// hands the finished game back (finish_match) - the rest of the day sims and the Continue goes on to Monday's recap.
// Checks without a human: -FootballFrontAuto=N builds a league (-FootballLeague=default-32 | stage4-8, default the small
// one; -FootballSeed=<n>), picks -FootballTeam=<id> (default the first team), presses Continue N times, and with
// -FootballShot=<abs path.png> takes a screenshot -FootballShotTime seconds (default 1) after the last stop, then exits.
// Data: -FootballData=<dir> names management's data folder; a packaged game finds its staged copy
// (<project>/FootballData) by itself; otherwise the repo's data/.
// -FootballFrontGo=<Section>/<Screen> opens that place before the shot (e.g. Team/Hub, League/Standings);
// -FootballFrontContinue presses the shell's Continue after the N stops (a day at a time to the next stop) and shoots
// once it has stopped. -FootballFrontFix (M8): each pop-up gets its first button (the staff's fix, this once; a hint: Got it).
// -FootballFrontPlay: on game day the check plays the game instead (the AI watching itself for -FootballMatchTime
// seconds, default 4, a shot <png>_match.png, then sim the rest); that counts as one of the N.

#include <memory>

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "footballmgmt/front.h"

#include "FootballFrontDirector.generated.h"

class AFootballGameDirector;
class UFootballMgmtRoot;
class UFootballShellScreen;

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
	void CreateUI(); // the Common UI root and the shell (once the player controller is there)
public:
	// Management's data folder for this run ("" = management's default). Used for every league built here.
	static std::string DataDir();
	// M7: a crash last time (the note crash_report.h left), said once a run; "" when none
	static std::string CrashNote();
	static std::string SavesDir(); // -FootballSaves=<dir>, else <project>/Saved/FootballSaves (a packaged game: Documents/Football/Saves)
	// M1: the 3D match is on in the editor and off in a packaged game (game day sims your game: watch only);
	// -FootballMatch3D / -FootballNo3D override
	static bool Match3D();
private:

	std::unique_ptr<fmgmt::Front> Front;
	UPROPERTY() TObjectPtr<UFootballMgmtRoot> Root;
	UPROPERTY() TObjectPtr<UFootballShellScreen> ShellScreen;
	UPROPERTY() TObjectPtr<class UFootballMatchScreen> MatchScreen; // over the shell while your game is played
	UPROPERTY() TObjectPtr<AFootballGameDirector> Match;

	// the check without a human
	int AutoStops = -1;
	int AutoDone = 0;
	bool bAutoPlay = false;
	bool bAutoWatch = false, bWatched = false; // M2: -FootballFrontWatch, the check watches its first regular-season game
	float MatchTime = 4.f;
	float MatchFor = 0.f;
	bool bMatchShot = false;
	FString AutoTeam;
	FString ShotPath;
	float ShotTime = 1.f;
	float SettledFor = 0.f;
	bool bShotTaken = false;
	FString GoTo;              // -FootballFrontGo
	FString GoArgs;            // -FootballFrontArgs
	bool bAutoContinue = false; // -FootballFrontContinue
	int32 WatchReplay = -1, WatchTries = 0, FixesDone = 0; // M8: the replay before the check's watch, and its tries
	bool bAutoFix = false;      // M8: -FootballFrontFix, the check answers each pop-up with its first button (the staff's fix)
	FString SaveAs;             // -FootballFrontSave=<name>: save once the stops are done (then -FootballFrontLoad=<name>)
	FString Press;              // -FootballFrontPress=<label>: press the page's first button with that label (after -FootballFrontGo)
	FString LoadSave;           // -FootballFrontLoad=<name or path>: loaded on the first tick
	float PressWait = 0.f;
	FString PressOn;            // the -FootballFrontGo screen the press waits for
	bool bStartShot = false;    // -FootballFrontStart: no league built, shoot the start screen
	int AutoContinueState = 0;  // 0 not yet, 1 stepping, 2 stopped
};
