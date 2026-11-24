#include "FootballFrontDirector.h"

#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "Widgets/SWeakWidget.h"

#include "FootballFrontWidget.h"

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
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->bShowMouseCursor = true;
		FInputModeUIOnly Mode;
		Mode.SetWidgetToFocus(Screen);
		PC->SetInputMode(Mode);
	}

	const TCHAR* Cmd = FCommandLine::Get();
	FParse::Value(Cmd, TEXT("FootballFrontAuto="), AutoStops);
	FParse::Value(Cmd, TEXT("FootballShot="), ShotPath);
	FParse::Value(Cmd, TEXT("FootballShotTime="), ShotTime);
	FParse::Value(Cmd, TEXT("FootballTeam="), AutoTeam);
	if (AutoStops >= 0 || !ShotPath.IsEmpty())
	{
		fmgmt::FrontOptions O;
		O.config = "stage4-8";
		FString League;
		if (FParse::Value(Cmd, TEXT("FootballLeague="), League)) O.config = TCHAR_TO_UTF8(*League);
		uint64 Seed = 0;
		if (FParse::Value(Cmd, TEXT("FootballSeed="), Seed)) O.seed = Seed;
		Front->new_league(O);
		AutoStops = FMath::Max(AutoStops, 0);
	}
}

void AFootballFrontDirector::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (ScreenHost.IsValid() && GEngine && GEngine->GameViewport) GEngine->GameViewport->RemoveViewportWidgetContent(ScreenHost.ToSharedRef());
	ScreenHost.Reset();
	Screen.Reset();
	Front.reset(); // stops the worker; a running Continue ends at the end of its day
	Super::EndPlay(EndPlayReason);
}

void AFootballFrontDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (AutoStops >= 0) TickAuto(DeltaSeconds);
}

void AFootballFrontDirector::TickAuto(float DeltaSeconds)
{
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
		Front->advance();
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
