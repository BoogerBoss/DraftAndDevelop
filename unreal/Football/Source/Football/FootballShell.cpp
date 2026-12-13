#include "FootballShell.h"
#include "FootballLighting.h"

#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

#include "FootballField.h"
#include "FootballFrontDirector.h"
#include "FootballGameDirector.h"
#include "FootballTeams.h"
#include "FootballUI.h"

#define LOCTEXT_NAMESPACE "FootballShell"

AFootballShell::AFootballShell()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bTickEvenWhenPaused = true;
}

bool AFootballShell::WantsMenu()
{
	const TCHAR* Cmd = FCommandLine::Get();
	if (FParse::Param(Cmd, TEXT("FootballMenu"))) return true;
	if (FParse::Param(Cmd, TEXT("FootballNoMenu"))) return false;
	// Switches that only change how things look or where data is: still the menu. Anything else - a capture, a bot, a
	// mode - skips it, so every check run as before.
	static const TCHAR* const Passive[] = {TEXT("FootballData"), TEXT("FootballDebugHud"), TEXT("FootballMeshyPlayer"), TEXT("FootballMannyPlayer"), TEXT("FootballPlainTicker"),
										   TEXT("FootballNoStadium"), TEXT("FootballMixamoThrow"), TEXT("FootballKeyedThrow"), TEXT("FootballKeyedDrops"),
										   TEXT("FootballOldField"), TEXT("FootballCollegeHashes"), TEXT("FootballTurf"), TEXT("FootballWear"),
										   TEXT("FootballWet"), TEXT("FootballStripes"), TEXT("FootballLight"), TEXT("FootballMegaLights"),
										   TEXT("FootballFrameStats"), TEXT("FootballOldCrowd"), TEXT("FootballCrowdSeat"), TEXT("FootballCrowdFill"),
										   TEXT("FootballCrowdStill"), TEXT("FootballCrowdCam"), TEXT("FootballCrowdMood"), TEXT("FootballOldBowl"),
										   TEXT("FootballStadium"), TEXT("FootballRoof")};
	TArray<FString> Tokens, Switches;
	FCommandLine::Parse(Cmd, Tokens, Switches);
	for (const FString& S : Switches)
	{
		if (!S.StartsWith(TEXT("Football"))) continue;
		FString Name = S;
		int32 Eq = INDEX_NONE;
		if (Name.FindChar(TEXT('='), Eq)) Name.LeftInline(Eq);
		bool bPassive = false;
		for (const TCHAR* P : Passive) bPassive = bPassive || Name.Equals(P, ESearchCase::IgnoreCase);
		if (!bPassive) return false;
	}
	return true;
}

void AFootballShell::BeginPlay()
{
	Super::BeginPlay();
	FootballLighting::ApplyToWorld(GetWorld()); // the light preset (stadium plan step 3)
	const TCHAR* Cmd = FCommandLine::Get();
	FParse::Value(Cmd, TEXT("FootballShot="), ShotPath);
	FParse::Value(Cmd, TEXT("FootballShotTime="), ShotTime);
	const TArray<FFootballTeamInfo>& Teams = FootballTeams::All();
	FString Home, Away;
	FParse::Value(Cmd, TEXT("FootballHome="), Home);
	FParse::Value(Cmd, TEXT("FootballAway="), Away);
	for (int32 i = 0; i < Teams.Num(); ++i)
	{
		if (Teams[i].Id.Equals(Home, ESearchCase::IgnoreCase)) HomeIndex = i;
		if (Teams[i].Id.Equals(Away, ESearchCase::IgnoreCase)) AwayIndex = i;
	}
	if (Teams.Num() > 1 && HomeIndex == AwayIndex) AwayIndex = (HomeIndex + 1) % Teams.Num();

	FActorSpawnParameters P;
	P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Camera = GetWorld()->SpawnActor<ACameraActor>(FVector(0.f, -9000.f, 3000.f), FRotator(-18.f, 90.f, 0.f), P);
	Camera->GetCameraComponent()->SetFieldOfView(60.f);
	ShowBackdrop(true);
	ShowMain();

	FString Go;
	FParse::Value(Cmd, TEXT("FootballMenuGo="), Go);
	if (Go.Equals(TEXT("teams"), ESearchCase::IgnoreCase)) ShowTeams();
	else if (Go.Equals(TEXT("settings"), ESearchCase::IgnoreCase)) FootballUI::PushSettings(GetWorld());
	else if (Go.Equals(TEXT("play"), ESearchCase::IgnoreCase)) StartGame();
	FootballUI::PlayMusic(GetWorld(), true);
}

void AFootballShell::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ShowBackdrop(false);
	if (IsValid(Camera)) Camera->Destroy();
	Super::EndPlay(EndPlayReason);
}

void AFootballShell::ShowBackdrop(bool bShow)
{
	for (AActor* A : Backdrop)
		if (IsValid(A)) A->Destroy();
	Backdrop.Reset();
	if (!bShow) return;
	// The field at midfield in the home team's colours, the stadium round it.
	const TArray<FFootballTeamInfo>& Teams = FootballTeams::All();
	const FFootballTeamInfo H = Teams.IsValidIndex(HomeIndex) ? Teams[HomeIndex] : FootballTeams::DefaultHome();
	const FFootballTeamInfo A = Teams.IsValidIndex(AwayIndex) ? Teams[AwayIndex] : FootballTeams::DefaultAway();
	const FFootballStadium Ground = FootballStadiums::For(H); // (step 6) the home team's ground
	if (Ground.bSurfaceSet) FootballField::SetSurface(Ground.bArtificial);
	const FLinearColor Zone = Ground.bEndZonesTeams ? H.Primary : Ground.EndZoneColour;
	for (AActor* Act : FootballField::SpawnGame(GetWorld(), 50, 10, Zone, Zone, false)) Backdrop.Add(Act);
	FootballField::FFieldPaint Paint;
	Paint.OwnEndZone = H.Name;
	Paint.TheirEndZone = H.Name;
	Paint.Midfield = H.Name;
	Paint.MidfieldColour = H.Primary;
	if (Ground.Midfield == FFootballStadium::EMidfield::Logo && H.Logo >= 0)
	{
		Paint.MidfieldLogo = H.Logo;
		Paint.LogoPrimary = H.Primary;
		Paint.LogoSecondary = H.Secondary;
	}
	TArray<AActor*> Painted;
	FootballField::PaintGame(GetWorld(), 50, Paint, Painted);
	Backdrop.Append(Painted);
	if (AActor* S = FootballField::SpawnStadium(GetWorld(), H.Primary, A.Primary, &Ground))
	{
		FootballField::PlaceStadium(S, 50, true);
		Backdrop.Add(S);
	}
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) PC->SetViewTarget(Camera);
}

void AFootballShell::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Time += DeltaSeconds;
	if (!bInGame && Camera)
	{
		// A slow drift round the bowl behind the menu.
		Orbit += DeltaSeconds * 2.5f;
		const float A = FMath::DegreesToRadians(Orbit - 90.f);
		const FVector Loc(FMath::Cos(A) * 8500.f, FMath::Sin(A) * 6200.f, 2600.f);
		Camera->SetActorLocationAndRotation(Loc, (FVector(0.f, 0.f, -200.f) - Loc).Rotation());
	}
	if (!ShotPath.IsEmpty())
	{
		if (!bShotTaken && Time >= ShotTime)
		{
			FScreenshotRequest::RequestScreenshot(ShotPath, true, false);
			bShotTaken = true;
		}
		else if (bShotTaken && Time >= ShotTime + 1.f && !bInGame)
		{
			FPlatformMisc::RequestExit(false, TEXT("FootballShot"));
		}
	}
}

void AFootballShell::ShowMain()
{
	FootballUI::PopAll(GetWorld());
	FootballUI::PushMenu(GetWorld(), [this](UFootballMenu& M) {
		TArray<FFootballMenuEntry> E;
		E.Add({LOCTEXT("PlayNow", "Play Now"), [this]() { ShowTeams(); }});
		E.Add({LOCTEXT("Franchise", "Franchise"), [this]() { StartFranchise(); }});
		E.Add({LOCTEXT("Settings", "Settings"), [this]() { FootballUI::PushSettings(GetWorld()); }});
		E.Add({LOCTEXT("Quit", "Quit"), [this]() { UKismetSystemLibrary::QuitGame(this, GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit, false); }});
		M.Setup(LOCTEXT("Title", "FOOTBALL"), LOCTEXT("Sub", "Football League of America"), MoveTemp(E), nullptr, false);
		M.SetFooter(LOCTEXT("MainFooter", "A / Enter: select    B / Esc: back    D-pad / arrows: move"));
	});
}

void AFootballShell::ShowTeams()
{
	const TArray<FFootballTeamInfo>& Teams = FootballTeams::All();
	if (Teams.Num() < 2)
	{
		StartGame(); // (no league file: the plain Home and Away)
		return;
	}
	FootballUI::PushMenu(GetWorld(), [this](UFootballMenu& M) {
		const TArray<FFootballTeamInfo>& T = FootballTeams::All();
		auto Step = [this](int32& Index, int32 Other, int32 Dir) {
			const int32 N = FootballTeams::All().Num();
			Index = (Index + Dir + N) % N;
			if (Index == Other) Index = (Index + Dir + N) % N;
			ShowBackdrop(true);
		};
		TArray<FFootballMenuEntry> E;
		FFootballMenuEntry Away;
		Away.Label = LOCTEXT("Away", "Away");
		Away.OnStep = [this, Step](int32 D) { Step(AwayIndex, HomeIndex, D); };
		Away.Value = [this]() { return FText::FromString(FootballTeams::All()[AwayIndex].FullName); };
		Away.ValueColour = [this]() { return FootballTeams::All()[AwayIndex].Primary * 0.6f + FLinearColor(0.4f, 0.4f, 0.4f); };
		E.Add(Away);
		FFootballMenuEntry Home;
		Home.Label = LOCTEXT("Home", "Home");
		Home.OnStep = [this, Step](int32 D) { Step(HomeIndex, AwayIndex, D); };
		Home.Value = [this]() { return FText::FromString(FootballTeams::All()[HomeIndex].FullName); };
		Home.ValueColour = [this]() { return FootballTeams::All()[HomeIndex].Primary * 0.6f + FLinearColor(0.4f, 0.4f, 0.4f); };
		E.Add(Home);
		FFootballMenuEntry Quarters;
		Quarters.Label = LOCTEXT("Quarters", "Quarter length");
		Quarters.OnStep = [](int32 D) {
			FFootballSettings& S = FFootballSettings::Get();
			const TArray<int32>& C = FFootballSettings::QuarterChoices();
			S.QuarterMinutes = C[(C.IndexOfByKey(S.QuarterMinutes) + D + C.Num()) % C.Num()];
			S.Save();
		};
		Quarters.Value = []() { return FText::Format(LOCTEXT("Minutes", "{0} min"), FFootballSettings::Get().QuarterMinutes); };
		E.Add(Quarters);
		E.Add({LOCTEXT("Play", "Play"), [this]() { StartGame(); }});
		M.Setup(LOCTEXT("PlayNowTitle", "PLAY NOW"), LOCTEXT("PlayNowSub", "Pick the teams. You play the home side, both ways."), MoveTemp(E),
				[this]() { ShowMain(); }, false);
		M.SetFooter(LOCTEXT("TeamsFooter", "Left / right: change    A: select    B: back"));
	});
}

void AFootballShell::StartGame()
{
	FootballUI::PopAll(GetWorld());
	FootballUI::PlayMusic(GetWorld(), false);
	ShowBackdrop(false);
	bInGame = true;
	const TArray<FFootballTeamInfo>& Teams = FootballTeams::All();
	const FFootballTeamInfo H = Teams.IsValidIndex(HomeIndex) ? Teams[HomeIndex] : FootballTeams::DefaultHome();
	const FFootballTeamInfo A = Teams.IsValidIndex(AwayIndex) ? Teams[AwayIndex] : FootballTeams::DefaultAway();
	Game = GetWorld()->SpawnActorDeferred<AFootballGameDirector>(AFootballGameDirector::StaticClass(), FTransform::Identity);
	Game->PlayNow(H, A, [this]() { BackToMenu(); });
	Game->FinishSpawning(FTransform::Identity);
}

void AFootballShell::StartFranchise()
{
	FootballUI::PopAll(GetWorld());
	FootballUI::PlayMusic(GetWorld(), false);
	ShowBackdrop(false);
	bInGame = true;
	Front = GetWorld()->SpawnActor<AFootballFrontDirector>();
}

void AFootballShell::BackToMenu()
{
	if (IsValid(Game)) Game->Destroy();
	Game = nullptr;
	bInGame = false;
	ShowBackdrop(true);
	ShowMain();
	FootballUI::PlayMusic(GetWorld(), true);
}

#undef LOCTEXT_NAMESPACE
