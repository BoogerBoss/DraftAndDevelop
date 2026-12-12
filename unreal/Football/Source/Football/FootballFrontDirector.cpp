#include "FootballFrontDirector.h"
#include "FootballCrowd.h"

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
#include "Widgets/SWeakWidget.h"

#include "FootballFrontWidget.h"
#include "FootballGameDirector.h"

AFootballFrontDirector::AFootballFrontDirector()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFootballFrontDirector::BeginPlay()
{
	Super::BeginPlay();
	Front = std::make_unique<fmgmt::Front>();

	Screen = SNew(SFootballFront).Front(Front.get());
	if (GEngine && GEngine->GameViewport)
	{
		ScreenHost = SNew(SWeakWidget).PossiblyNullContent(Screen);
		GEngine->GameViewport->AddViewportWidgetContent(ScreenHost.ToSharedRef(), 10);
	}
	ShowScreen(true);

	const TCHAR* Cmd = FCommandLine::Get();
	FParse::Value(Cmd, TEXT("FootballFrontAuto="), AutoStops);
	FParse::Value(Cmd, TEXT("FootballShot="), ShotPath);
	FParse::Value(Cmd, TEXT("FootballShotTime="), ShotTime);
	FParse::Value(Cmd, TEXT("FootballTeam="), AutoTeam);
	FParse::Value(Cmd, TEXT("FootballMatchTime="), MatchTime);
	bAutoPlay = FParse::Param(Cmd, TEXT("FootballFrontPlay"));
	if (AutoStops >= 0 || !ShotPath.IsEmpty())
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
	if (ScreenHost.IsValid() && GEngine && GEngine->GameViewport) GEngine->GameViewport->RemoveViewportWidgetContent(ScreenHost.ToSharedRef());
	ScreenHost.Reset();
	Screen.Reset();
	Front.reset(); // stops the worker; a running Continue ends at the end of its day
	Super::EndPlay(EndPlayReason);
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

void AFootballFrontDirector::ShowScreen(bool bShow)
{
	if (Screen.IsValid()) Screen->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->bShowMouseCursor = bShow;
		if (bShow)
		{
			FInputModeUIOnly Mode;
			Mode.SetWidgetToFocus(Screen);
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

void AFootballFrontDirector::EndMatch(bool bFinished)
{
	if (!Match) return;
	FootballCrowd::SetSold(-1.f);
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
