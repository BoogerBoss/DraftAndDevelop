#include "FootballFrontDirector.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

#include "Football.h"
#include "FootballGameDirector.h"
#include "FootballMgmtScreens.h"
#include "FootballShell.h"

AFootballFrontDirector::AFootballFrontDirector()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFootballFrontDirector::BeginPlay()
{
	Super::BeginPlay();
	Front = std::make_unique<fmgmt::Front>();
	Front->set_saves_dir(SavesDir(), DataDir()); // the start screen's load list, the Saves page
	// the UI comes on the first tick: Common UI's input routing for the local player isn't ready during start-up, and a
	// screen activated before it can't register its Back action

	const TCHAR* Cmd = FCommandLine::Get();
	FParse::Value(Cmd, TEXT("FootballFrontAuto="), AutoStops);
	FParse::Value(Cmd, TEXT("FootballShot="), ShotPath);
	FParse::Value(Cmd, TEXT("FootballShotTime="), ShotTime);
	FParse::Value(Cmd, TEXT("FootballTeam="), AutoTeam);
	FParse::Value(Cmd, TEXT("FootballMatchTime="), MatchTime);
	bAutoPlay = FParse::Param(Cmd, TEXT("FootballFrontPlay"));
	FParse::Value(Cmd, TEXT("FootballFrontGo="), GoTo);
	FParse::Value(Cmd, TEXT("FootballFrontArgs="), GoArgs, false); // a built screen's own settings: "view=Scores;box=..."
	bAutoContinue = FParse::Param(Cmd, TEXT("FootballFrontContinue"));
	FParse::Value(Cmd, TEXT("FootballFrontSave="), SaveAs);
	FString LoadSave;
	if (FParse::Value(Cmd, TEXT("FootballFrontLoad="), LoadSave))
	{
		// a save by name (in the saves folder) or by path: loaded instead of a new league
		if (!LoadSave.EndsWith(TEXT(".json"))) LoadSave = FPaths::Combine(UTF8_TO_TCHAR(SavesDir().c_str()), LoadSave + TEXT(".json"));
		Front->load_game(TCHAR_TO_UTF8(*LoadSave));
		AutoStops = FMath::Max(AutoStops, 0);
	}
	else if (AutoStops >= 0 || !ShotPath.IsEmpty())
	{
		fmgmt::FrontOptions O;
		O.config = "stage4-8";
		FString League;
		if (FParse::Value(Cmd, TEXT("FootballLeague="), League)) O.config = TCHAR_TO_UTF8(*League);
		uint64 Seed = 0;
		if (FParse::Value(Cmd, TEXT("FootballSeed="), Seed)) O.seed = Seed;
		O.dataDir = DataDir();
		Front->new_league(O);
		AutoStops = FMath::Max(AutoStops, 0);
	}
}

void AFootballFrontDirector::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (Match)
	{
		Front->cancel_match(); // the sim plays it; the worker isn't left waiting
		if (IsValid(Match)) Match->Destroy();
		Match = nullptr;
	}
	if (Root) Root->RemoveFromParent();
	Root = nullptr;
	ShellScreen = nullptr;
	Front.reset(); // stops the worker; a running Continue ends at the end of its day
	Super::EndPlay(EndPlayReason);
}

std::string AFootballFrontDirector::SavesDir()
{
	// -FootballSaves=<dir>, else <project>/Saved/FootballSaves
	FString Dir;
	if (!FParse::Value(FCommandLine::Get(), TEXT("FootballSaves="), Dir)) Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("FootballSaves"));
	return std::string(TCHAR_TO_UTF8(*FPaths::ConvertRelativePathToFull(Dir)));
}

std::string AFootballFrontDirector::DataDir()
{
	// -FootballData=<dir>, else the copy a packaged game ships beside the project (Football.Build.cs stages
	// data/ there), else "" - management's default, the repo's data/ (the editor and builds on this machine).
	FString Dir;
	if (!FParse::Value(FCommandLine::Get(), TEXT("FootballData="), Dir) && !WITH_EDITOR)
	{
		// Game builds only: building the game target copies data/ there too, and the editor must keep reading the
		// live data/, never that copy.
		const FString Staged = FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectDir(), TEXT("FootballData")));
		if (FPaths::DirectoryExists(FPaths::Combine(Staged, TEXT("league")))) Dir = Staged;
	}
	return Dir.IsEmpty() ? std::string() : std::string(TCHAR_TO_UTF8(*Dir));
}

void AFootballFrontDirector::CreateUI()
{
	if (Root) return;
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return; // Tick tries again
	Root = CreateWidget<UFootballMgmtRoot>(PC, UFootballMgmtRoot::StaticClass());
	if (!Root) return;
	Root->AddToViewport(10); // builds the root's stack
	fmgmt::Front* F = Front.get();
	if (UCommonActivatableWidgetStack* Stack = Root->GetStack())
		ShellScreen = Stack->AddWidget<UFootballShellScreen>(UFootballShellScreen::StaticClass());
	if (ShellScreen) ShellScreen->SetFront(F);
	UE_LOG(LogFootball, Log, TEXT("Front UI: root %d, stack %d, shell screen %d (active %d)"), Root != nullptr, Root->GetStack() != nullptr, ShellScreen != nullptr,
		ShellScreen ? ShellScreen->IsActivated() : 0);
	ShowScreen(true);
}

void AFootballFrontDirector::ShowScreen(bool bShow)
{
	// Common UI: for the match an empty screen goes on top of the shell (the stack shows only the top one, and it asks
	// for the game's input); after it, closing that screen brings the shell back, active, as it was
	if (Root && Root->GetStack())
	{
		if (!bShow && !MatchScreen) MatchScreen = Root->GetStack()->AddWidget<UFootballMatchScreen>(UFootballMatchScreen::StaticClass());
		else if (bShow && MatchScreen)
		{
			MatchScreen->DeactivateWidget();
			MatchScreen = nullptr;
		}
	}
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->bShowMouseCursor = bShow;
		if (bShow)
		{
			FInputModeUIOnly Mode;
			if (ShellScreen) Mode.SetWidgetToFocus(ShellScreen->TakeWidget());
			PC->SetInputMode(Mode);
		}
		else
		{
			PC->SetInputMode(FInputModeGameOnly());
		}
	}
}

void AFootballFrontDirector::StartMatch(std::shared_ptr<const fmgmt::FrontMatch> M)
{
	const FTransform At = FTransform::Identity;
	AFootballGameDirector* D = GetWorld()->SpawnActorDeferred<AFootballGameDirector>(AFootballGameDirector::StaticClass(), At, this);
	if (!D)
	{
		Front->cancel_match();
		return;
	}
	TWeakObjectPtr<AFootballFrontDirector> Self(this);
	D->Manage(M->setup, M->you, UTF8_TO_TCHAR(M->home.c_str()), UTF8_TO_TCHAR(M->away.c_str()), [Self]() {
		if (Self.IsValid()) Self->EndMatch(true);
	});
	D->ManageBooth(M->booth); // the commentary booth's names and backgrounds (#110)
	if (AutoStops >= 0) D->bWatchAI = true; // the check: the AI plays your side too
	D->FinishSpawning(At);
	Match = D;
	MatchFor = 0.f;
	bMatchShot = false;
	ShowScreen(false);
}

void AFootballFrontDirector::EndMatch(bool bFinished)
{
	if (!Match) return;
	const fsim::Game* G = Match->GetGame();
	if (bFinished && G && G->over() && Match->GetTracker()) Front->finish_match(*G, *Match->GetTracker());
	else Front->cancel_match();
	Match->Destroy();
	Match = nullptr;
	SettledFor = 0.f;
	ShowScreen(true);
}

void AFootballFrontDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Root) CreateUI();
	if (!Match)
	{
		if (std::shared_ptr<const fmgmt::FrontMatch> M = Front->take_match()) StartMatch(M);
	}
	if (AutoStops >= 0) TickAuto(DeltaSeconds);
}

void AFootballFrontDirector::TickAuto(float DeltaSeconds)
{
	if (Match)
	{
		// The check's match: a look at it, then sim the rest and hand it back
		MatchFor += DeltaSeconds;
		if (!bMatchShot && MatchFor >= MatchTime)
		{
			if (!ShotPath.IsEmpty()) FScreenshotRequest::RequestScreenshot(FPaths::GetBaseFilename(ShotPath, false) + TEXT("_match.png"), true, false);
			bMatchShot = true;
		}
		else if (bMatchShot && MatchFor >= MatchTime + 1.f)
		{
			if (!Match->IsOver()) Match->SimRest();
			else if (MatchFor >= MatchTime + 2.f) EndMatch(true);
		}
		return;
	}
	const fmgmt::FrontView V = Front->snapshot();
	if (V.busy) { SettledFor = 0.f; return; }
	if (V.ready && !V.chosen && V.error.empty())
	{
		std::string Id = V.teams.empty() ? std::string() : V.teams.front().id;
		if (!AutoTeam.IsEmpty()) Id = TCHAR_TO_UTF8(*AutoTeam);
		Front->choose_team(Id);
		return;
	}
	if (V.chosen && AutoDone < AutoStops)
	{
		++AutoDone;
		if (bAutoPlay && V.canPlay) Front->play_game();
		else Front->advance();
		return;
	}
	// the check's own Continue, a day at a time (the shell's), then the place to shoot
	TSharedPtr<SFootballShell> Shell = ShellScreen ? ShellScreen->GetShell() : nullptr;
	if (bAutoContinue && V.chosen && Shell.IsValid() && AutoContinueState < 2)
	{
		if (AutoContinueState == 0)
		{
			Shell->Continue();
			AutoContinueState = 1;
		}
		else if (!Shell->IsStepping())
			AutoContinueState = 2;
		SettledFor = 0.f;
		return;
	}
	if (!SaveAs.IsEmpty() && V.chosen)
	{
		Front->save(TCHAR_TO_UTF8(*SaveAs)); // -FootballFrontSave=<name>
		SaveAs.Empty();
		SettledFor = 0.f;
		return;
	}
	if (!GoTo.IsEmpty() && Shell.IsValid() && V.chosen && Shell->SeenLoads() == V.loads)
	{
		FString Sec, Scr;
		if (!GoTo.Split(TEXT("/"), &Sec, &Scr)) { Sec = GoTo; Scr = TEXT("Hub"); }
		Shell->Go(TCHAR_TO_UTF8(*Sec), TCHAR_TO_UTF8(*Scr));
		if (!GoArgs.IsEmpty()) Shell->PageAct("arg:" + std::string(TCHAR_TO_UTF8(*GoArgs)));
		GoTo.Empty();
		SettledFor = 0.f;
	}
	if (ShotPath.IsEmpty() || !(V.chosen || !V.error.empty())) return;
	SettledFor += DeltaSeconds;
	if (!bShotTaken && SettledFor >= ShotTime)
	{
		FScreenshotRequest::RequestScreenshot(ShotPath, true, false);
		bShotTaken = true;
	}
	else if (bShotTaken && SettledFor >= ShotTime + 1.f)
	{
		FPlatformMisc::RequestExit(false, TEXT("FootballShot"));
	}
}
