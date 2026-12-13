#include "FootballFrontDirector.h"
#include "FootballCrowd.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "HAL/PlatformTime.h"
#include "Misc/CommandLine.h"
#include "Misc/CoreDelegates.h"
#include "HAL/PlatformOutputDevices.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

#include "Football.h"
#include "FootballGameDirector.h"
#include "FootballMgmtScreens.h"
#include "FootballMgmtShell.h"
#include "footballmgmt/crash_report.h"

AFootballFrontDirector::AFootballFrontDirector()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFootballFrontDirector::BeginPlay()
{
	Super::BeginPlay();
	Front = std::make_unique<fmgmt::Front>();
	Front->set_saves_dir(SavesDir(), DataDir()); // the start screen's load list, the Saves page
	// M7: the App settings beside the saves folder (a packaged game: Documents/Football/settings.json)
	Front->set_settings_file(std::string(TCHAR_TO_UTF8(*FPaths::Combine(FPaths::GetPath(UTF8_TO_TCHAR(SavesDir().c_str())), TEXT("settings.json")))));
	// M7 crash reports, local only: a minidump and the log into Documents/Football/Crashes; nothing is sent
	static bool bHooked = false;
	if (!bHooked)
	{
		bHooked = true;
		FCoreDelegates::OnHandleSystemError.AddStatic([] {
			const std::string Docs = fmgmt::game_documents_dir();
			const FString Log = FPlatformOutputDevices::GetAbsoluteLogFilename();
			fmgmt::crash_write(Docs.empty() ? std::string() : Docs + "/Crashes", std::string(TCHAR_TO_UTF8(*Log)), "Football", nullptr);
		});
	}
	CrashNote(); // read (and marked as said) before anything else can crash
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballCrashTest"))) // the crash-report check: a deliberate crash
		UE_LOG(LogTemp, Fatal, TEXT("FootballCrashTest: a deliberate crash (the M7 crash-report check)"));
	// the UI comes on the first tick: Common UI's input routing for the local player isn't ready during start-up, and a
	// screen activated before it can't register its Back action

	const TCHAR* Cmd = FCommandLine::Get();
	FParse::Value(Cmd, TEXT("FootballFrontAuto="), AutoStops);
	FParse::Value(Cmd, TEXT("FootballShot="), ShotPath);
	FParse::Value(Cmd, TEXT("FootballShotTime="), ShotTime);
	FParse::Value(Cmd, TEXT("FootballTeam="), AutoTeam);
	FParse::Value(Cmd, TEXT("FootballMatchTime="), MatchTime);
	bAutoPlay = FParse::Param(Cmd, TEXT("FootballFrontPlay"));
	bAutoWatch = FParse::Param(Cmd, TEXT("FootballFrontWatch"));
	FParse::Value(Cmd, TEXT("FootballFrontGo="), GoTo);
	FParse::Value(Cmd, TEXT("FootballFrontArgs="), GoArgs, false); // a built screen's own settings: "view=Scores;box=..."
	bAutoContinue = FParse::Param(Cmd, TEXT("FootballFrontContinue"));
	bAutoFix = FParse::Param(Cmd, TEXT("FootballFrontFix"));
	FParse::Value(Cmd, TEXT("FootballFrontSave="), SaveAs);
	FParse::Value(Cmd, TEXT("FootballFrontPress="), Press, false);
	bStartShot = FParse::Param(Cmd, TEXT("FootballFrontStart"));
	if (bStartShot) AutoStops = FMath::Max(AutoStops, 0); // the check ticks, nothing to sim
	if (FParse::Value(Cmd, TEXT("FootballFrontLoad="), LoadSave))
	{
		// a save by name (in the saves folder) or by path: loaded instead of a new league (on the first tick, once the
		// engine is up, as a player's load would be)
		// (M1: whole-World saves are .sav; an older replay save keeps its .json)
		if (!LoadSave.EndsWith(TEXT(".sav")) && !LoadSave.EndsWith(TEXT(".json")))
		{
			const FString Dir = UTF8_TO_TCHAR(SavesDir().c_str());
			const FString Sav = FPaths::Combine(Dir, LoadSave + TEXT(".sav"));
			LoadSave = FPaths::FileExists(Sav) ? Sav : FPaths::Combine(Dir, LoadSave + TEXT(".json"));
		}
		AutoStops = FMath::Max(AutoStops, 0);
	}
	else if (!bStartShot && (AutoStops >= 0 || !ShotPath.IsEmpty()))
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
		// Left early (the window closing): the sim finishes it from where you left, never from the kickoff (F8)
		HandBack(Match);
		if (IsValid(Match)) Match->Destroy();
		Match = nullptr;
	}
	if (Root) Root->RemoveFromParent();
	Root = nullptr;
	ShellScreen = nullptr;
	UE_LOG(LogTemp, Display, TEXT("Front: closing (%hs)"), Front ? Front->snapshot().busyText.c_str() : "");
	const double Closing = FPlatformTime::Seconds();
	Front.reset(); // stops the worker; a running Continue ends at the end of its day
	UE_LOG(LogTemp, Display, TEXT("Front: closed in %.1f s"), FPlatformTime::Seconds() - Closing);
	Super::EndPlay(EndPlayReason);
}

bool AFootballFrontDirector::Match3D()
{
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballNo3D"))) return false;
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballMatch3D"))) return true;
#if WITH_EDITOR
	return true;
#else
	return false;
#endif
}

std::string AFootballFrontDirector::SavesDir()
{
	// -FootballSaves=<dir>; else, in the editor, <project>/Saved/FootballSaves, and in a packaged game the player's
	// documents folder (M1: Documents/Football/Saves, kept when the game is reinstalled)
	FString Dir;
	if (!FParse::Value(FCommandLine::Get(), TEXT("FootballSaves="), Dir))
	{
#if WITH_EDITOR
		Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("FootballSaves")); // the editor and its -game runs
#else
		Dir = FPaths::Combine(FPlatformProcess::UserDir(), TEXT("Football"), TEXT("Saves"));
#endif
	}
	return std::string(TCHAR_TO_UTF8(*FPaths::ConvertRelativePathToFull(Dir)));
}

std::string AFootballFrontDirector::CrashNote()
{
	static const std::string Note = [] {
		const std::string Docs = fmgmt::game_documents_dir();
		return Docs.empty() ? std::string() : fmgmt::crash_pending(Docs + "/Crashes");
	}();
	return Note;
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
	// The stands (bowl extras): this game's gate from management's business model.
	FootballCrowd::SetSold(float(M->fill));
	UE_LOG(LogTemp, Log, TEXT("Football match: %s - seats sold %.0f%%"), UTF8_TO_TCHAR(M->title.c_str()), M->fill >= 0 ? 100.0 * M->fill : 100.0);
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

void AFootballFrontDirector::HandBack(AFootballGameDirector* D)
{
	// A game left early (audit F8, Rob 2026-12-09: "absolutely not" a replay from the kickoff): the AI finishes the
	// play in progress and the sim plays on from that state - score, clock, possession, spot, down and distance,
	// timeouts, energy, injuries, momentum - and the box score keeps every play you played. Only a game that never got
	// going (no game yet) goes back to management to be played from the kickoff.
	const fsim::Game* G = IsValid(D) ? D->GetGame() : nullptr;
	if (G && D->GetTracker() && !G->over()) D->FinishByAI();
	if (G && G->over() && D->GetTracker()) Front->finish_match(*G, *D->GetTracker());
	else Front->cancel_match();
}

void AFootballFrontDirector::EndMatch(bool bFinished)
{
	if (!Match) return;
	FootballCrowd::SetSold(-1.f); // (the stands back to the ground's own crowd)
	(void)bFinished; // finished or left early, the game goes back as played (F8)
	HandBack(Match);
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
	if (!LoadSave.IsEmpty())
	{
		Front->load_game(TCHAR_TO_UTF8(*LoadSave));
		UE_LOG(LogTemp, Display, TEXT("Front: loading %s"), *LoadSave);
		LoadSave.Empty();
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
	// -FootballFrontFix: a pop-up over the screen gets its first button (at most 400 a run)
	// (a staff pop-up: the staff's fix, this once; a hint: Got it), so the run gets to game day
	if (bAutoFix && V.chosen && !V.busy && !V.popups.empty() && !V.popups.front().buttons.empty() && FixesDone < 400)
	{
		Front->page_act(V.popups.front().buttons.front().action);
		++FixesDone;
		SettledFor = 0.f;
		return;
	}
	// -FootballFrontFix: a watch stopped on the way (a pop-up held the days to game day) is pressed again once the
	// pop-up has its answer, until a game has been watched (a new replay) or 200 tries
	if (bAutoFix && bAutoWatch && bWatched && V.chosen && V.popups.empty() && V.replayId == WatchReplay && WatchTries < 200)
		bWatched = false;
	if (bAutoWatch && !bWatched && V.chosen && !V.busy && V.home.game.hasGame && V.home.game.week >= 1)
	{
		WatchReplay = V.replayId;
		++WatchTries;
		for (const fmgmt::FrontTodo& T : V.todos)
			if (T.decision) Front->todo_accept(T.id);
		Front->watch_game(); // M2: then the shell shows it, and the shot catches it at 1x
		bWatched = true;
		AutoDone = AutoStops;
		SettledFor = 0.f;
		return;
	}
	if (V.chosen && AutoDone < AutoStops)
	{
		++AutoDone;
		// Like proto_cli --walk: accept every open decision first (a held Continue - empty starting spots on the
		// depth chart - is cleared by its to-do, which hands the chart to the head coach).
		for (const fmgmt::FrontTodo& T : V.todos)
			if (T.decision) Front->todo_accept(T.id);
		if (bAutoPlay && V.canPlay && Match3D()) Front->play_game();
		else Front->advance();
		return;
	}
	// the check's own Continue, a day at a time (the shell's), then the place to shoot
	TSharedPtr<SFootballShell> Shell = ShellScreen ? ShellScreen->GetShell() : nullptr;
	if (bAutoContinue && V.chosen && Shell.IsValid() && AutoContinueState < 2)
	{
		if (AutoContinueState == 0)
		{
			Shell->Continue(); // ignored while the shell's view is still busy: pressed again next tick until it steps
			if (Shell->IsStepping()) AutoContinueState = 1;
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
		PressOn = Scr;
		if (!GoArgs.IsEmpty()) Shell->PageAct("arg:" + std::string(TCHAR_TO_UTF8(*GoArgs)));
		GoTo.Empty();
		SettledFor = 0.f;
	}
	if (!Press.IsEmpty() && GoTo.IsEmpty() && Shell.IsValid() && V.chosen && V.page.screen == TCHAR_TO_UTF8(*PressOn) && (PressWait += DeltaSeconds) >= 1.f)
	{
		// a second on the page first: the shell runs a command only once its own view of the page is settled
		// the check's click: the first button on the page (a buttons row or a table cell) with that label
		const std::string Want = TCHAR_TO_UTF8(*Press);
		std::string Action;
		for (const fmgmt::ui::Popup& Pu : V.popups) // the staff pop-up over the page first
			for (const fmgmt::ui::Button& Bt : Pu.buttons)
				if (Action.empty() && Bt.label == Want && Bt.enabled) Action = Bt.action;
		for (const fmgmt::ui::Block& B : V.page.blocks)
		{
			for (const fmgmt::ui::Button& Bt : B.buttons)
				if (Action.empty() && Bt.label == Want && Bt.enabled) Action = Bt.action;
			for (const auto& Row : B.rows)
				for (const fmgmt::ui::Cell& C : Row)
				{
					for (const fmgmt::ui::Button& Bt : C.buttons)
						if (Action.empty() && Bt.label == Want && Bt.enabled) Action = Bt.action;
					// "go:..." : the first clickable cell whose action starts so (a name opening his page)
					if (Action.empty() && Want.rfind("go:", 0) == 0 && C.action.rfind(Want, 0) == 0) Action = C.action;
				}
		}
		UE_LOG(LogTemp, Display, TEXT("FootballFrontPress %s on %hs/%hs: %hs"), *Press, V.page.section.c_str(), V.page.screen.c_str(),
			Action.empty() ? "no such button" : Action.c_str());
		if (!Action.empty()) Shell->PageAct(Action);
		Press.Empty();
		SettledFor = 0.f;
		return;
	}
	if (bStartShot && !ShotPath.IsEmpty() && !V.ready)
	{
		// the start screen (no league): its load list comes from the saves folder
		SettledFor += DeltaSeconds;
		if (!bShotTaken && SettledFor >= ShotTime) { FScreenshotRequest::RequestScreenshot(ShotPath, true, false); bShotTaken = true; }
		else if (bShotTaken && SettledFor >= ShotTime + 1.f) FPlatformMisc::RequestExit(false, TEXT("FootballShot"));
		return;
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
