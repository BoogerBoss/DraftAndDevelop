#include "FootballGameDirector.h"
#include "FootballCrowd.h"
#include "FootballLighting.h"
#include "FootballWeather.h"
#include "FootballUniforms.h"

#include "Camera/CameraActor.h"
#include "FootballAnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

#include "FootballField.h"
#include "FootballUI.h"
#include "FootballCallBook.h"
#include "FootballAudio.h"
#include "FootballPlayCall.h"
#include "Kismet/KismetSystemLibrary.h"
#include "FootballMoveCue.h"
#include "footballcall/broadcast.h"
#include "footballsim/physics.h"
#include "footballsim/playbook.h"
#include "footballmgmt/sim_tracker.h"

using FootballField::ToUE;
using FootballField::ToUE3;
using FootballField::YawOf;

namespace
{
// A kick's result from the game's own record, not its log line (audit F17: the wording of a line isn't a contract).
struct FKickOutcome
{
	FString Banner; // GOOD / NO GOOD (a field goal or try), TOUCHDOWN (a return), MUFFED; "" none
	bool bScore = false, bBad = false;
};
FKickOutcome KickOutcome(const fsim::KickRecord& K)
{
	FKickOutcome O;
	if (K.field_goal || K.extra_point)
	{
		O.bScore = K.fg.good;
		O.bBad = !K.fg.good;
		O.Banner = K.fg.good ? TEXT("GOOD") : TEXT("NO GOOD");
	}
	else if (K.result == fsim::KickResult::ReturnTD)
	{
		O.bScore = true;
		O.Banner = TEXT("TOUCHDOWN");
	}
	else if (K.result == fsim::KickResult::MuffLost)
	{
		O.bBad = true;
		O.Banner = TEXT("MUFFED");
	}
	else if (K.result == fsim::KickResult::Blocked)
	{
		O.bBad = true;
	}
	return O;
}

FFootballBodyPose Lerp(const FFootballBodyPose& A, const FFootballBodyPose& B, float T)
{
	FFootballBodyPose P = B;
	P.Location = FMath::Lerp(A.Location, B.Location, T);
	P.Yaw = A.Yaw + FMath::FindDeltaAngleDegrees(A.Yaw, B.Yaw) * T;
	P.Velocity = FMath::Lerp(A.Velocity, B.Velocity, T);
	P.Drive = FMath::Lerp(A.Drive, B.Drive, T);
	P.Stability = FMath::Lerp(A.Stability, B.Stability, T);
	return P;
}

const TCHAR* const ButtonNames[5] = {TEXT("A"), TEXT("B"), TEXT("X"), TEXT("Y"), TEXT("RB")};
const FColor ButtonColours[5] = {FColor(93, 202, 165), FColor(226, 75, 74), FColor(55, 138, 221), FColor(239, 159, 39), FColor(200, 200, 200)};

bool Pressed(APlayerController* PC, const FKey& A, const FKey& B) { return PC && (PC->WasInputKeyJustPressed(A) || PC->WasInputKeyJustPressed(B)); }
// Step 6: a jersey number for each body slot (the sim's bodies carry no numbers; Play Now's rosters have no players):
// a play - the QB, A, B, X, Y, the back, the back seven, the line, the rushers; a kick - a special-teams set.
int32 JerseyNumber(int32 Body, bool bKick)
{
	static const int32 Play[22] = {12, 11, 84, 17, 81, 28, 24, 21, 29, 33, 42, 54, 52, 72, 66, 55, 63, 77, 91, 97, 94, 99};
	static const int32 Kick[22] = {3, 44, 38, 26, 47, 35, 49, 22, 57, 31, 46, 6, 25, 39, 45, 27, 53, 36, 48, 23, 59, 30};
	return Body >= 0 && Body < 22 ? (bKick ? Kick : Play)[Body] : -1;
}

FString Ordinal(int32 Down)
{
	static const TCHAR* const Names[] = {TEXT("1st"), TEXT("2nd"), TEXT("3rd"), TEXT("4th")};
	return Names[FMath::Clamp(Down, 1, 4) - 1];
}

const TCHAR* EyesName(fsim::EyesStart E)
{
	switch (E)
	{
	case fsim::EyesStart::Left: return TEXT("left");
	case fsim::EyesStart::Right: return TEXT("right");
	default: return TEXT("middle");
	}
}
} // namespace

AFootballGameDirector::AFootballGameDirector()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ball"));
	BallMesh->SetupAttachment(RootComponent);
	BallMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	LandingRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LandingRing"));
	LandingRing->SetupAttachment(RootComponent);
	LandingRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	LandingRing->SetRelativeScale3D(FVector(1.0f, 1.0f, 0.01f));
	LandingRing->SetCastShadow(false);

	EyesRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EyesRing"));
	EyesRing->SetupAttachment(RootComponent);
	EyesRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EyesRing->SetRelativeScale3D(FVector(1.6f, 1.6f, 0.01f));
	EyesRing->SetCastShadow(false);

	UserRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("UserRing"));
	UserRing->SetupAttachment(RootComponent);
	UserRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	UserRing->SetRelativeScale3D(FVector(1.3f, 1.3f, 0.01f));
	UserRing->SetCastShadow(false);
	UserRing->SetVisibility(false);
}

void AFootballGameDirector::BeginPlay()
{
	Super::BeginPlay();
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballPlainTicker"))) bPlainTicker = true;
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballNoStadium"))) bNoStadium = true; // (the bare field, as before step 1)
	FootballLighting::ApplyToWorld(GetWorld()); // the light preset (stadium plan step 3; -FootballLight=old: as it was)
	FootballLighting::StartFrameStats();
	if (bManaged)
	{
		// Game day: the front director owns the command line's checks (shots, exit); only the replay speed applies
		FParse::Value(FCommandLine::Get(), TEXT("FootballSpeed="), SnapSpeed);
	}
	// Menu captures (step 2): the pause menu at <s>; sim the rest at <s> (the final screen).
	FParse::Value(FCommandLine::Get(), TEXT("FootballPauseAt="), PauseAt);
	FParse::Value(FCommandLine::Get(), TEXT("FootballFinalAt="), FinalAt);
	if (bManaged)
	{
		// Game day: the league's look for the two names management sent.
		FFootballTeamInfo T[2] = {FootballTeams::DefaultHome(), FootballTeams::DefaultAway()};
		for (int32 Side = 0; Side < 2; ++Side)
		{
			T[Side].FullName = T[Side].Name = T[Side].City = Names[Side];
			T[Side].Id = Names[Side].Left(3).ToUpper();
			for (const FFootballTeamInfo& L : FootballTeams::All())
				if (L.FullName == Names[Side] || L.Name == Names[Side]) T[Side] = L;
		}
		SetTeams(T[0], T[1]); // (the names stay management's)
	}
	else
	{
		if (FParse::Param(FCommandLine::Get(), TEXT("FootballWatch"))) bWatchAI = true;
		// -FootballHome=<slot> -FootballAway=<slot>: the league's teams (their look and ground) for a watch or drill game.
		FString HomeId, AwayId;
		const bool bHomeId = FParse::Value(FCommandLine::Get(), TEXT("FootballHome="), HomeId);
		const bool bAwayId = FParse::Value(FCommandLine::Get(), TEXT("FootballAway="), AwayId);
		if (!bPlayNow && (bHomeId || bAwayId))
		{
			FFootballTeamInfo T[2] = {TeamInfo[0], TeamInfo[1]};
			for (const FFootballTeamInfo& L : FootballTeams::All())
			{
				if (bHomeId && L.Id.Equals(HomeId, ESearchCase::IgnoreCase)) T[0] = L;
				if (bAwayId && L.Id.Equals(AwayId, ESearchCase::IgnoreCase)) T[1] = L;
			}
			SetTeams(T[0], T[1]);
			Names[0] = T[0].FullName;
			Names[1] = T[1].FullName;
		}
		// (-FootballHomeOnly was the old way to play only Home: that's now the default, both ways.)
		if (FParse::Param(FCommandLine::Get(), TEXT("FootballOffenseOnly"))) bOffenseOnly = true;
		if (FParse::Param(FCommandLine::Get(), TEXT("FootballDefenceBot"))) bDefenceBot = true;
		if (FParse::Param(FCommandLine::Get(), TEXT("FootballOffenseBot"))) bOffenseBot = true;
		FParse::Value(FCommandLine::Get(), TEXT("FootballBotThrowAt="), BotThrowAt);
		FParse::Value(FCommandLine::Get(), TEXT("FootballSwitchDelay="), SwitchDelay);
		SwitchDelay = FMath::Clamp(SwitchDelay, 0.f, 2.f);
		FParse::Value(FCommandLine::Get(), TEXT("FootballSeed="), Seed);
		FParse::Value(FCommandLine::Get(), TEXT("FootballShot="), ShotPath);
		// Frame sequences for review videos (as the pass viewer): -FootballGifDir=<dir> -FootballGifFrames=N -FootballGifStart=<s>.
		FParse::Value(FCommandLine::Get(), TEXT("FootballGifDir="), GifDir);
		FParse::Value(FCommandLine::Get(), TEXT("FootballGifFrames="), GifFrames);
		FParse::Value(FCommandLine::Get(), TEXT("FootballGifStart="), GifStart);
		FParse::Value(FCommandLine::Get(), TEXT("FootballGifEvery="), GifEvery); // a frame every <s> (a drive's strip), not every frame
		// -FootballGifCarries: only the runs (and the carries after catches) to their tackles, for reviewing contact.
		bGifCarries = FParse::Param(FCommandLine::Get(), TEXT("FootballGifCarries"));
		bCloseCam = FParse::Param(FCommandLine::Get(), TEXT("FootballCloseCam"));
		bStadiumCam = FParse::Param(FCommandLine::Get(), TEXT("FootballStadiumCam"));
		FParse::Value(FCommandLine::Get(), TEXT("FootballCrowdCam="), CrowdCam);
		FString Around;
		if (FParse::Value(FCommandLine::Get(), TEXT("FootballGifAround="), Around, false))
		{
			TArray<FString> Parts;
			Around.ParseIntoArray(Parts, TEXT(","));
			for (const FString& P : Parts) GifAround.Add(FCString::Strtoui64(*P, nullptr, 10));
		}
		FParse::Value(FCommandLine::Get(), TEXT("FootballShotTime="), ShotTime);
		FParse::Value(FCommandLine::Get(), TEXT("FootballShotKicks="), ShotKicks);
		FParse::Value(FCommandLine::Get(), TEXT("FootballShotKickAt="), ShotKickAt);
		FParse::Value(FCommandLine::Get(), TEXT("FootballSpeed="), SnapSpeed);
	}

	FootballField::SetupBall(BallMesh, this);
	if (UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder")))
	{
		LandingRing->SetStaticMesh(Cylinder);
		LandingRing->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(0.95f, 0.95f, 0.6f)));
		EyesRing->SetStaticMesh(Cylinder);
		EyesRing->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(1.f, 1.f, 1.f)));
		UserRing->SetStaticMesh(Cylinder);
		UserRing->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(1.f, 0.85f, 0.1f)));
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	for (int32 i = 0; i < MaxBodies; ++i)
	{
		AFootballPlayerVisual* V = GetWorld()->SpawnActor<AFootballPlayerVisual>(Params);
		V->SetBodyScale(i >= 13 ? 1.12f : 1.0f); // linemen are bigger
		V->SetBodyForSlot(i);                    // receivers and DBs lean, the back compact (Meshy's sizes)
		Visuals.Add(V);
	}
	for (int32 i = 0; i < 5; ++i)
	{
		UTextRenderComponent* T = NewObject<UTextRenderComponent>(this);
		T->SetupAttachment(RootComponent);
		T->RegisterComponent();
		T->SetHorizontalAlignment(EHTA_Center);
		T->SetVerticalAlignment(EVRTA_TextCenter);
		T->SetWorldSize(70.f);
		T->SetTextRenderColor(ButtonColours[i]);
		Labels.Add(T);
	}

	Camera = GetWorld()->SpawnActor<ACameraActor>(FVector(-2600.f, 0.f, 1300.f), FRotator(-26.f, 0.f, 0.f), Params);
	Camera->GetCameraComponent()->SetFieldOfView(70.f);
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) PC->SetViewTarget(Camera);

	NewGame();
	CameraFocus = Curr.Body[0].Location;
	if (UFootballAudio* A = UFootballAudio::Get(this)) A->Crowd(true); // step 5: the crowd under the game
}

void AFootballGameDirector::Manage(const fsim::GameSetup& Setup, int32 YourSide, const FString& HomeName, const FString& AwayName, TFunction<void()> Done)
{
	bManaged = true;
	ManagedSetup = MakeUnique<fsim::GameSetup>(Setup);
	HumanTeam = FMath::Clamp(YourSide, 0, 1);
	bOffenseOnly = false; // your side, both ways
	Names[0] = HomeName;
	Names[1] = AwayName;
	OnDone = MoveTemp(Done);
}

void AFootballGameDirector::PlayNow(const FFootballTeamInfo& Home, const FFootballTeamInfo& Away, TFunction<void()> QuitToMenu)
{
	bPlayNow = true;
	SetTeams(Home, Away);
	Names[0] = Home.FullName;
	Names[1] = Away.FullName;
	OnQuitToMenu = MoveTemp(QuitToMenu);
}

void AFootballGameDirector::SetTeams(const FFootballTeamInfo& Home, const FFootballTeamInfo& Away)
{
	TeamInfo[0] = Home;
	TeamInfo[1] = Away;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		Abbrev[Side] = TeamInfo[Side].Id.ToUpper();
		// The away side in white when the two colours are too close to tell apart (as the NFL's road whites).
		TeamColour[Side] = FootballTeams::JerseyColour(TeamInfo[Side], TeamInfo[1 - Side], Side == 1);
	}
}

bool AFootballGameDirector::Blocked() const
{
	// (The call screen doesn't stop the game: the play clock runs under it.)
	return FootballUI::MenuOpen(GetWorld()) && !FootballUI::PlayCallOpen(GetWorld());
}

FString AFootballGameDirector::PlayerName(int32 Team, int32 Person) const
{
	if (NameInfo.last_name)
	{
		const std::string N = NameInfo.last_name(Team, Person);
		if (!N.empty()) return UTF8_TO_TCHAR(N.c_str());
	}
	return UTF8_TO_TCHAR(fsim::person_name(Person).c_str());
}

void AFootballGameDirector::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// The screens this game put up (the shell or the front puts up its own next).
	if (UFootballUIRoot* R = FootballUI::Root(GetWorld()))
	{
		if (R->Hud()) R->Hud()->SetVisibility(ESlateVisibility::Collapsed);
		FootballUI::PopAll(GetWorld());
	}
	// What BeginPlay spawned (a game-day match comes and goes inside one map)
	for (AFootballPlayerVisual* V : Visuals)
		if (IsValid(V)) V->Destroy();
	Visuals.Reset();
	for (AActor* A : FieldActors)
		if (IsValid(A)) A->Destroy();
	FieldActors.Reset();
	if (IsValid(Stadium)) Stadium->Destroy();
	Stadium = nullptr;
	if (IsValid(Camera)) Camera->Destroy();
	Camera = nullptr;
	Super::EndPlay(EndPlayReason);
}

const fsim::PlayRecord* AFootballGameDirector::SnapPlayRecord() const
{
	if (!Game || SnapRecord < 0 || SnapRecord >= int32(Game->plays().size())) return nullptr;
	return &Game->plays()[size_t(SnapRecord)];
}

void AFootballGameDirector::SimRest()
{
	if (!Game || !Tracker || Game->over()) return;
	FinishByAI();
	KicksSeen = int32(Game->kicks().size());
	PendingKicks.Reset();
	if (!Play) Play = MakeUnique<fsim::PassPlay>(Call); // Tick wants a play to draw (sim the rest during the opening kickoff)
	ShowNextSnap(); // the game is over: the final
}

void AFootballGameDirector::FinishByAI()
{
	if (!Game || !Tracker || Game->over()) return;
	if (Stage == EStage::Live && Play && !Play->over())
	{
		while (!Play->over()) Play->step(nullptr); // the AI finishes the play in progress
	}
	if (Stage == EStage::Live && Play && Play->over())
	{
		Game->apply(Play->report());
		Tracker->observe(*Game);
		fmgmt::sim_rest_of_game(*Game, *Tracker);
	}
	else
	{
		fmgmt::sim_rest_of_game(*Game, *Tracker, Game->pending() ? &Call : nullptr);
	}
}

void AFootballGameDirector::NewGame()
{
	fsim::GameSetup GS;
	if (bManaged)
	{
		GS = *ManagedSetup;
		FFootballPairPicker::Get().Seed(int64(GS.seed)); // paired contact: ties broken the same way in a replay
	}
	else
	{
		GS.seed = uint64(Seed);
		FFootballPairPicker::Get().Seed(Seed); // paired contact: ties broken the same way in a replay
		GS.teams[0].name = TCHAR_TO_UTF8(*TeamInfo[0].Name);
		GS.teams[1].name = TCHAR_TO_UTF8(*TeamInfo[1].Name);
	}
	// Step 3: a game played in 3D has short quarters (Settings, 2 minutes by default; -FootballQuarterMinutes=N, 15 a full
	// game) and the accelerated runoff between snaps (rulebook 45). The sim's own games keep 15 minutes.
	QuarterMinutes = FFootballSettings::Get().QuarterMinutes;
	FParse::Value(FCommandLine::Get(), TEXT("FootballQuarterMinutes="), QuarterMinutes);
	if (QuarterMinutes > 0 && QuarterMinutes < 15) GS.rules.short_quarters(fsim::Scalar(QuarterMinutes * 60), fsim::kShortQuarterRunoff);
	RealSeconds = 0.0;
	bPaceLogged = false;
	SnapsShown = 0;
	bFourthAsked = false;
	Game = MakeUnique<fsim::Game>(GS);
	bHalftimeShown = bFinalShown = false;
	LastQuarterSeen = 1;
	PopupSeen = 0; // #93
	PopupText.Reset();
	Tracker = MakeUnique<fmgmt::SimGameTracker>(*Game);
	LogSeen = 0;
	KicksSeen = 0;
	Kick.Reset();
	Ticker.Reset();
	// The commentary booth (#110): the line files from the repo's data/commentary (loaded once), made-up names until
	// management feeds real ones.
	if (!BoothRules && !bPlainTicker)
	{
		// (The data folder the module found: the repo's data/, or a packaged game's staged FootballData.)
		const FString Dir = FPaths::Combine(UTF8_TO_TCHAR(fsim::play_data_dir().c_str()), TEXT("commentary"));
		BoothRules = MakeUnique<fcall::RuleSet>(fcall::load_rules(TCHAR_TO_UTF8(*Dir)));
		for (const std::string& E : BoothRules->errors()) UE_LOG(LogTemp, Warning, TEXT("Commentary: %s"), UTF8_TO_TCHAR(E.c_str()));
		if (BoothRules->rules().empty()) bPlainTicker = true; // no line files: the plain play-by-play
	}
	Booth.Reset();
	RecordsFed = KickRecordsFed = KicksShown = BoothLinesShown = 0;
	BoothQueue.Reset();
	BoothClock = 0.0;
	SnapRecord = -1;
	if (!bPlainTicker)
	{
		fcall::BoothInfo Info;
		if (bManaged && bManagedBooth)
		{
			Info = ManagedBooth; // the real teams and players
		}
		else
		{
			Info.team = {TCHAR_TO_UTF8(*TeamInfo[0].Name), TCHAR_TO_UTF8(*TeamInfo[1].Name)};
			Info.city = {TCHAR_TO_UTF8(*TeamInfo[0].City), TCHAR_TO_UTF8(*TeamInfo[1].City)};
			Info.seed = uint64(Seed);
			fcall::placeholder_names(Info);
		}
		Info.quarter_seconds = double(GS.rules.quarter_seconds); // (the booth's time left, win probability)
		NameInfo = Info;
		Booth = MakeUnique<fcall::Booth>(*BoothRules, Info);
		Booth->open();
		FeedBooth();
	}
	NextSnap();
}

bool AFootballGameDirector::HumanOnOffense() const
{
	return !bWatchAI && !bDefenceBot && Game && (bOffenseOnly || Game->state().offense == HumanTeam); // (the defence bot: your offense is AI)
}

// Your defence (rulebook 38; Home in a plain game): the snap's offense is the other side. (By the snap's state, so the camera and
// the HUD hold through the result even when the ball changes hands.)
bool AFootballGameDirector::HumanOnDefense() const
{
	return !bWatchAI && Game && !bOffenseOnly && SnapState.offense == 1 - HumanTeam;
}

// What the defender you play has on this call: his job (the back seven) or the rush.
FString AFootballGameDirector::UserJob() const
{
	if (!Play) return FString();
	const int32 Id = Stage == EStage::Live ? int32(Play->user_defender()) : UserDefender;
	for (int32 i = 0; i < 7; ++i)
		if (int32(Play->defender(i)) == Id) return ANSI_TO_TCHAR(fsim::to_string(Play->job(i)));
	return TEXT("rush the passer");
}

FString AFootballGameDirector::CallName(int32 C) const
{
	if (C < NumPass()) return ANSI_TO_TCHAR(fsim::playbook()[size_t(C)].name);
	return ANSI_TO_TCHAR(fsim::run_book()[size_t(C - NumPass())].name);
}

// The game's next play. Fourth-down kicks, kneels, quarters and the end of the game are resolved
// by the sim on the way; whatever it decided lands in the play-by-play.
void AFootballGameDirector::NextSnap()
{
	// Your fourth down (step 3): go, punt or kick - your call, before the sim's chart decides.
	if (!bFourthAsked && HumanOnOffense() && !bOffenseBot && !Game->over() && !Game->pending() && Game->state().down == 4)
	{
		AskFourthDown();
		return;
	}
	bFourthAsked = false;
	Call = Game->setup_for_next();
	Tracker->observe(*Game);
	// Kicks the game played since the last snap (in apply() after the last play, or just now): show
	// them first.
	PendingKicks.Reset();
	const auto& Kicks = Game->kicks();
	for (int32 k = KicksSeen; k < int32(Kicks.size()); ++k) PendingKicks.Add(Kicks[size_t(k)]);
	KicksSeen = int32(Kicks.size());
	if (PendingKicks.Num() > 0)
	{
		KickIndex = 0;
		StartKick();
		return;
	}
	ShowNextSnap();
}

void AFootballGameDirector::ShowNextSnap()
{
	Kick.Reset();
	PullLog();
	if (Game->over())
	{
		Stage = EStage::Over;
		StageTime = 0.f;
		return;
	}
	SnapState = Game->state();
	// Halftime (step 2): the score by quarter and the box score before the second half's first snap.
	if (SnapState.quarter >= 3 && LastQuarterSeen <= 2 && !bHalftimeShown)
	{
		bHalftimeShown = true;
		ShowSummary(false);
		HalftimeAt = PlayTime;
	}
	LastQuarterSeen = SnapState.quarter;
	Choice = Call.run >= 0 ? NumPass() + Call.run : Call.play;
	Eyes = fsim::EyesStart::Middle;
	Play = MakeUnique<fsim::PassPlay>(Call); // the formation, shown before the snap
	if (Booth) // the booth's set-up for the snap about to happen
	{
		// Whatever the last play still had waiting: a call the play needed shows now; an optional line about an earlier
		// play is dropped (booth plan 7b: a line about play N never starts after play N+1 snaps), and a dropped story
		// can come back at a later set-up (7c).
		for (const FBoothLine& L : BoothQueue)
		{
			if (L.bDroppable)
			{
				Booth->cut(size_t(L.Index));
				++BoothLinesDropped;
				UE_LOG(LogTemp, Log, TEXT("Booth: dropped a line about play %d at the next snap (%d so far): %s"), L.Snap, BoothLinesDropped, *L.Text);
				continue;
			}
			Ticker.Add(L.Text);
		}
		BoothQueue.Reset();
		// What the defense shows, for the analyst's read: only when the AI's call stands (you calling the offense can
		// change the personnel after this).
		const fcall::PreSnapLook Look = fcall::look_of(Call, Play->report());
		Booth->presnap(Game->state(), HumanOnOffense() ? nullptr : &Look);
		FeedBooth();
	}
	// On defence: keep the man you played last snap (bodies keep their slots), else the middle linebacker.
	if (HumanOnDefense())
	{
		const bool bValid = UserDefender >= 0 && UserDefender < int32(Play->world().bodies().size()) &&
							Play->world().body(fsim::BodyId(UserDefender)).side == fsim::Side::Defense;
		if (!bValid) UserDefender = int32(Play->default_user_defender());
	}
	BuildField();
	ShowPlay();
	Stage = EStage::PreSnap;
	StageTime = 0.f;
	StartBreak();
	OpenCallScreen(); // step 4: your call, over the field
}

void AFootballGameDirector::Snap()
{
	EventsHeard = 0;
	bWhistled = false;
	if (UFootballAudio* A = UFootballAudio::Get(this))
	{
		const FVector Qb(-5.f * 91.44f, 0.f, 0.f);
		A->Play(TEXT("Cadence"), &Qb); // "Set... hut!"
	}
	if (FootballUI::PlayCallOpen(GetWorld())) FootballUI::PopAll(GetWorld()); // (the play clock ran out on the call screen)
	if (HumanOnOffense())
	{
		Call = Game->call_offense(Choice < NumPass() ? Choice : 0, Choice >= NumPass() ? Choice - NumPass() : -1, Eyes);
	}
	Play = MakeUnique<fsim::PassPlay>(Call);
	if (HumanOnDefense() && UserDefender >= 0) Play->control_defender(fsim::BodyId(UserDefender), fsim::Scalar(SwitchDelay));
	ShowPlay();
	ReplayFrames.Reset();
	ReplayFrames.Add(Curr);
	ReplaySnap = SnapState;
	bReplayShown = false;
	LookAhead.Reset();
	LookAhead.RecordTick(Play->world(), NumBodies);
	Stage = EStage::Live;
	StageTime = 0.f;
}

void AFootballGameDirector::BuildField()
{
	BuildFieldFor(SnapState.offense, SnapState.yardline, SnapState.distance, true);
}

void AFootballGameDirector::BuildFieldFor(int32 Offense, int32 Yardline, int32 ToGo, bool bScrimmageLines)
{
	for (AActor* A : FieldActors)
	{
		if (A) A->Destroy();
	}
	FieldActors.Reset();
	const bool bHome = Offense == 0;
	if (!bGroundSet)
	{
		// The home team's ground (stadium plan step 6): its stadium file and teams.json's roof, surface and capacity.
		Ground = FootballStadiums::For(TeamInfo[0]);
		bGroundSet = true;
		if (Ground.bSurfaceSet) FootballField::SetSurface(Ground.bArtificial);
		FootballWeather::Choose(Ground, Seed); // (stadium v2 step 5) the game's weather from the ground's climate
		FootballLighting::ApplyToWorld(GetWorld());
	}
	using FS = FFootballStadium;
	// The end zones: each in its defending team's colour (the plain ground), or both in the ground's.
	const FLinearColor OwnZone = Ground.bEndZonesTeams ? TeamColour[bHome ? 0 : 1] : Ground.EndZoneColour;
	const FLinearColor TheirZone = Ground.bEndZonesTeams ? TeamColour[bHome ? 1 : 0] : Ground.EndZoneColour;
	for (AActor* A : FootballField::SpawnGame(GetWorld(), Yardline, ToGo, OwnZone, TheirZone, bScrimmageLines))
	{
		FieldActors.Add(A);
	}
	// The painting (yard numbers, the words in the end zones, midfield) and the stadium round it (3D roadmap step 1).
	FootballField::FFieldPaint Paint;
	const FString HomeEnd = Ground.EndZoneText == FS::EEndZoneText::CityName ? Ground.City : TeamInfo[0].Name; // the end home defends
	switch (Ground.EndZoneText)
	{
	case FS::EEndZoneText::Teams:
		Paint.OwnEndZone = TeamInfo[bHome ? 0 : 1].Name;
		Paint.TheirEndZone = TeamInfo[bHome ? 1 : 0].Name;
		break;
	case FS::EEndZoneText::None: break;
	default:
		Paint.OwnEndZone = bHome ? HomeEnd : TeamInfo[0].Name;
		Paint.TheirEndZone = bHome ? TeamInfo[0].Name : HomeEnd;
		break;
	}
	if (Ground.Midfield != FS::EMidfield::None) Paint.Midfield = TeamInfo[0].Name;
	Paint.MidfieldColour = FMath::Lerp(TeamInfo[0].Primary, FLinearColor::White, 0.35f);
	if (Ground.Midfield == FS::EMidfield::Logo && TeamInfo[0].Logo >= 0)
	{
		Paint.MidfieldLogo = TeamInfo[0].Logo;
		Paint.LogoPrimary = TeamInfo[0].Primary;
		Paint.LogoSecondary = TeamInfo[0].Secondary;
	}
	Paint.bHomeOffense = bHome;
	TArray<AActor*> Painted;
	FootballField::PaintGame(GetWorld(), Yardline, Paint, Painted);
	FieldActors.Append(Painted);
	if (!bNoStadium && !IsValid(Stadium)) Stadium = FootballField::SpawnStadium(GetWorld(), TeamColour[0], TeamColour[1], &Ground);
	FootballField::PlaceStadium(Stadium, Yardline, bHome);
	// The chain crew and sideline cameras (stadium v2 step 4).
	if (bScrimmageLines && !bNoStadium)
		if (AActor* Chains = FootballField::SpawnChains(GetWorld(), Yardline, ToGo, SnapState.down, bHome)) FieldActors.Add(Chains);
}

// #184 Unreal items 1-5 (player capsules Part 6): each visual drawn to the man the sim has in its body this play - his
// height, weight, arm length and hand size (unsent: 9.5 in) - and a left-handed QB throwing lefty.
static void SizeBodies(const fsim::World& W, int32 NumBodies, TArray<TObjectPtr<AFootballPlayerVisual>>& Visuals, int32 Qb, bool bQbLefty)
{
	for (int32 i = 0; i < NumBodies && i < Visuals.Num(); ++i)
	{
		const fsim::BodyParams& P = W.body(fsim::BodyId(i)).params;
		Visuals[i]->SetBodySize(float(P.height), float(P.mass), float(P.arm), float(P.hand_in));
		Visuals[i]->SetLeftHanded(i == Qb && bQbLefty);
	}
}

// #184 Unreal item 6 (the sim's item 110, rulebook: a rusher hit him as his arm came forward): the nearest rusher's arms
// go on him through the release, the QB is jolted the way he was hit, and the ball goes out wobbling.
void AFootballGameDirector::TickHitThrow(float DeltaSeconds)
{
	const int32 Qb = int32(Play->qb());
	if (!bHitThrowShown && Play->report().hit_throw && Qb < NumBodies)
	{
		bHitThrowShown = true;
		bBallWobble = true;
		UE_LOG(LogTemp, Verbose, TEXT("Football action: frame %llu QB HitThrow"), uint64(GFrameCounter)); // (review: film --around HitThrow)
		WobbleTime = 0.f;
		const fsim::World& W = Play->world();
		const fsim::Vec2 QbAt = W.body(fsim::BodyId(Qb)).pos;
		float Best = 1e9f;
		for (int32 i = 0; i < NumBodies; ++i)
		{
			const fsim::Body& B = W.body(fsim::BodyId(i));
			if (B.side != fsim::Side::Defense) continue;
			const float D = float(fsim::length(B.pos - QbAt));
			if (D < Best) { Best = D; HitThrowBy = i; }
		}
		if (HitThrowBy >= 0)
		{
			HitThrowFor = 0.5f;
			const FVector Dir = (Visuals[Qb]->GetActorLocation() - Visuals[HitThrowBy]->GetActorLocation()).GetSafeNormal2D();
			Visuals[Qb]->Jolt(Dir * 120.f + FVector(0, 0, -20.f));
		}
	}
	if (HitThrowFor > 0.f && HitThrowBy >= 0 && Qb < NumBodies)
	{
		Visuals[HitThrowBy]->ReachFor(Visuals[Qb], DeltaSeconds);
		HitThrowFor -= DeltaSeconds * SimSpeed;
	}
}

void AFootballGameDirector::ShowPlay()
{
	NumBodies = int32(Play->world().bodies().size());
	bHitThrowShown = bBallWobble = false;
	HitThrowBy = -1;
	HitThrowFor = 0.f;
	// This snap's personnel: the tight ends (in-line, flexed, the wing) and the fullback stand in receivers' places; each
	// wears his own body there (SetBodyForSlot only reloads a body that changed).
	using ERole = AFootballPlayerVisual::EBodyRole;
	TArray<ERole> Roles;
	Roles.Init(ERole::BySlot, MaxBodies);
	auto Mark = [&](int32 Receiver, ERole As) {
		if (Receiver < 0) return;
		const int32 Body = int32(Play->receiver(Receiver));
		if (Body >= 0 && Body < MaxBodies) Roles[Body] = As;
	};
	Mark(Play->tight_end(), ERole::TightEnd);
	Mark(Play->second_tight_end(), ERole::TightEnd);
	Mark(Play->flexed_tight_end(), ERole::TightEnd);
	Mark(Play->wing(), ERole::TightEnd);
	Mark(Play->fullback(), ERole::Fullback);
	FString RoleLog;
	for (int32 i = 0; i < NumBodies && i < MaxBodies; ++i)
		if (Roles[i] != ERole::BySlot) RoleLog += FString::Printf(TEXT(" %d=%s"), i, Roles[i] == ERole::TightEnd ? TEXT("TE") : TEXT("FB"));
	UE_LOG(LogTemp, Log, TEXT("Football bodies: personnel %d,%s"), Play->setup().personnel, RoleLog.IsEmpty() ? TEXT(" no TE/FB") : *RoleLog);
	for (int32 i = 0; i < NumBodies && i < MaxBodies; ++i) Visuals[i]->SetBodyForSlot(i, Roles[i]); // the body first: SizeBodies scales from it
	static const bool bForceLefty = FParse::Param(FCommandLine::Get(), TEXT("FootballLefty")); // (review: every QB left-handed)
	SizeBodies(Play->world(), FMath::Min(NumBodies, MaxBodies), Visuals, int32(Play->qb()), bForceLefty || Play->setup().qb.hand < 0);
	for (int32 i = 0; i < MaxBodies; ++i)
	{
		AFootballPlayerVisual* V = Visuals[i];
		V->SetActorHiddenInGame(i >= NumBodies);
		const bool bOffenseBody = i < 6 || (i >= 13 && i < 18);
		const bool bHomeBody = bOffenseBody == (SnapState.offense == 0);
		Dress(V, bHomeBody ? 0 : 1, JerseyNumber(i, false), i); // the disc: blue = Home, orange = Away; the uniform (step 6)
	}
	Curr = Capture();
	Prev = Curr;
	Accumulator = 0.0;
	QbAnim.Reset();
}

// The booth's records, in order: each with the situation after it (the next record's, or the game's now). A kick's
// record waits until the kick has been shown (FinishKick), so its call doesn't give the result away.
void AFootballGameDirector::FeedBooth()
{
	if (!Booth) return;
	const auto& Plays = Game->plays();
	while (RecordsFed < int32(Plays.size()))
	{
		const fsim::PlayRecord& R = Plays[size_t(RecordsFed)];
		const bool bShownKick = R.kind == fsim::PlayKind::Kickoff || R.kind == fsim::PlayKind::Punt || R.kind == fsim::PlayKind::FieldGoal ||
								R.kind == fsim::PlayKind::ExtraPoint;
		if (bShownKick && KickRecordsFed >= KicksShown) break;
		fcall::After A;
		if (RecordsFed + 1 < int32(Plays.size()))
		{
			const fsim::PlayRecord& N = Plays[size_t(RecordsFed + 1)];
			A.quarter = N.quarter;
			A.clock = N.clock / 10.0;
			A.offense = N.offense;
			A.down = N.down;
			A.distance = N.distance;
			A.yardline = N.yardline;
			A.score[size_t(N.offense)] = N.score_off;
			A.score[size_t(1 - N.offense)] = N.score_def;
			A.momentum = N.momentum; // #90: momentum after the play, for the booth's line before the next snap
			A.has_momentum = true;
		}
		else
		{
			const fsim::GameState& S = Game->state();
			A.quarter = S.quarter;
			A.clock = double(S.clock);
			A.offense = S.offense;
			A.down = S.down;
			A.distance = S.distance;
			A.yardline = S.yardline;
			A.score = S.score;
			A.momentum = Game->momentum_level();
			A.has_momentum = true;
			A.over = S.over;
		}
		A.injuries = fcall::injuries_of(*Game); // who went down, and whether he's back (#93)
		fcall::SnapDetail D;
		const bool bSnap = RecordsFed == SnapRecord;
		if (bSnap)
		{
			D.report = SnapReport.Get();
			D.events = &SnapEvents;
			D.play_name = TCHAR_TO_UTF8(*SnapCallName);
		}
		Booth->record(R, A, bSnap ? &D : nullptr);
		KickRecordsFed += bShownKick ? 1 : 0;
		++RecordsFed;
	}
	if (Game->over() && RecordsFed == int32(Plays.size()) && BoothLinesShown >= 0)
	{
		const fsim::GameState& S = Game->state();
		fcall::After A;
		A.quarter = S.quarter;
		A.clock = double(S.clock);
		A.score = S.score;
		A.over = true;
		Booth->close(A);
		BoothLinesShown = -BoothLinesShown - 1; // closed (the lines so far are still shown below)
	}
	// Its new lines, each at its moment: a line's time is from the snap, and the snap's record arrives as the play
	// ends, so a line of the snap just played waits (its time - the play's length); everything else shows now.
	double PlayEnd = 5.0;
	if (!SnapEvents.empty()) PlayEnd = double(SnapEvents.back().tick - SnapEvents.front().tick) / 60.0 + 0.3;
	const auto& Lines = Booth->lines();
	const int32 Shown = BoothLinesShown >= 0 ? BoothLinesShown : -BoothLinesShown - 1;
	double Last = BoothQueue.Num() > 0 ? BoothQueue.Last().ShowAt : BoothClock;
	for (int32 k = Shown; k < int32(Lines.size()); ++k)
	{
		const fcall::Line& L = Lines[size_t(k)];
		const std::string Who = L.speaker == fcall::Speaker::PlayByPlay ? std::string("Quinn")
		                        : L.speaker == fcall::Speaker::Analyst  ? std::string("Harmon")
		                                                                 : std::string("Referee");
		// (The game leaves seconds between snaps, not a broadcast's 35: the waits are kept within 2 s.)
		const double Wait = L.snap == SnapRecord && L.slot != "set-up" ? FMath::Clamp(L.at - PlayEnd, 0.0, 2.0) : 0.0;
		Last = FMath::Max(Last, BoothClock + Wait); // (in order: never ahead of a line queued before it)
		BoothQueue.Add({FString::Printf(TEXT("%s: %s"), UTF8_TO_TCHAR(Who.c_str()), UTF8_TO_TCHAR(L.text.c_str())), Last, k, L.snap,
		                L.optional && !L.survives_snap});
	}
	BoothLinesShown = BoothLinesShown >= 0 ? int32(Lines.size()) : -int32(Lines.size()) - 1;
	PumpBooth(0.f);
}

void AFootballGameDirector::PumpBooth(float GameSeconds)
{
	BoothClock += GameSeconds;
	int32 Due = 0;
	while (Due < BoothQueue.Num() && BoothQueue[Due].ShowAt <= BoothClock) Ticker.Add(BoothQueue[Due++].Text);
	if (Due > 0) BoothQueue.RemoveAt(0, Due);
	while (Ticker.Num() > 5) Ticker.RemoveAt(0);
}

void AFootballGameDirector::PullLog(int32 UpTo)
{
	if (Booth)
	{
		FeedBooth(); // the booth's lines instead of the plain play-by-play
		return;
	}
	const auto& Log = Game->log();
	const int32 End = UpTo < 0 ? int32(Log.size()) : FMath::Min(UpTo, int32(Log.size()));
	for (int32 k = LogSeen; k < End; ++k)
	{
		const fsim::PlayLog& L = Log[size_t(k)];
		const int32 Clock = FMath::Max(0, int32(L.clock));
		Ticker.Add(FString::Printf(TEXT("Q%d %d:%02d  %s"), L.quarter, Clock / 60, Clock % 60, ANSI_TO_TCHAR(L.text.c_str())));
	}
	LogSeen = FMath::Max(LogSeen, End);
	while (Ticker.Num() > 5) Ticker.RemoveAt(0);
}

AFootballGameDirector::FSnapshot AFootballGameDirector::Capture() const
{
	FSnapshot S;
	const fsim::World& W = Play->world();
	for (int32 i = 0; i < NumBodies; ++i)
	{
		const fsim::Body& B = W.body(fsim::BodyId(i));
		FFootballBodyPose& P = S.Body[i];
		P.Location = ToUE(B.pos);
		P.Yaw = YawOf(B.facing);
		P.Velocity = ToUE(B.is_down() ? B.fall_vel : B.vel); // down: the way he fell (the hit's momentum)
		P.Drive = ToUE(B.drive_force);
		P.MaxDrive = float(fsim::max_drive_force(B));
		P.Stability = float(B.stability);
		P.Posture = uint8(B.posture);
		P.Tilt = float(B.tilt); // player capsules Part 6: the capsule he lies along
		P.LieDir = ToUE(B.lie_dir).GetSafeNormal2D();
		P.HalfLen = float(B.shadow_half()) * 100.f;
		P.FlyLeft = float(B.fly_ticks) * float(fsim::kTickDt);
		P.StepOver = B.over_body && B.over_id != fsim::kNoBody ? float(W.body(B.over_id).top()) * 100.f + 8.f : 0.f;
		// The tackled carrier falling forward past the ball's carry (the sim's fall: the ball goes down ahead of his
		// hips): at least a downfield push sized to it, keeping the hit's sideways momentum. Stopped or driven back
		// (the fall only the 0.3 m carry, or none), he goes the way the hit took him.
		if (B.is_down() && B.id == Play->carrier() && Play->fall_forward() > fsim::Scalar(0.31))
		{
			const fsim::Vec2 V = B.fall_vel;
			P.Velocity = ToUE(fsim::Vec2{std::max<fsim::Scalar>(V.x, fsim::Scalar(0.9) + fsim::Scalar(0.9) * Play->fall_forward()), V.y});
		}
	}
	FootballMoveCue::FillContact(W, Play->contact() ? Play->contact()->carrier() : Play->carrier(), Play->over() && Play->report().slid, S.Body, NumBodies); // animation step 3
	const fsim::Ball& Ball = Play->ball();
	S.Ball = ToUE3(Ball.pos);
	S.BallVelocity = ToUE3(Ball.vel);
	S.BallState = Ball.state;
	S.Holder = Ball.holder == fsim::kNoBody ? -1 : int32(Ball.holder);
	return S;
}

// Before the snap the human picks the play and where the QB starts his eyes.
void AFootballGameDirector::PreSnapInput(APlayerController* PC)
{
	const int32 Old = Choice;
	if (Pressed(PC, EKeys::Gamepad_DPad_Right, EKeys::Right)) Choice = (Choice + 1) % NumCalls();
	if (Pressed(PC, EKeys::Gamepad_DPad_Left, EKeys::Left)) Choice = (Choice + NumCalls() - 1) % NumCalls();
	if (Pressed(PC, EKeys::Gamepad_LeftShoulder, EKeys::Q))
	{
		Eyes = Eyes == fsim::EyesStart::Middle ? fsim::EyesStart::Left : (Eyes == fsim::EyesStart::Left ? fsim::EyesStart::Right : fsim::EyesStart::Middle);
	}
	if (Choice != Old)
	{
		// Show the new call's formation (the back lines up away from a run's hole).
		fsim::PassSetup Preview = Call;
		Preview.run = Choice >= NumPass() ? Choice - NumPass() : -1;
		if (Choice < NumPass()) Preview.play = Choice;
		Play = MakeUnique<fsim::PassPlay>(Preview);
		ShowPlay();
	}
	if (Pressed(PC, EKeys::Gamepad_FaceButton_Bottom, EKeys::SpaceBar)) RequestSnap();
	if (Pressed(PC, EKeys::Gamepad_Special_Left, EKeys::Tab)) OpenCallScreen(); // the call screen again
}

// Before the snap on defence: pick your man and the switch delay, then say you're ready.
void AFootballGameDirector::PreSnapDefenceInput(APlayerController* PC)
{
	if (Pressed(PC, EKeys::Gamepad_FaceButton_Right, EKeys::K))
	{
		// B with the stick held: the nearest defender that way; alone: the next in line.
		const fsim::Vec2 Stick = ReadPad(PC, true).move();
		const fsim::BodyId From = fsim::BodyId(UserDefender);
		const bool bAim = fsim::length(Stick) > 0.4;
		const fsim::BodyId To = bAim ? Play->defender_toward(From, Stick) : Play->next_defender(From);
		UserDefender = int32(To == From ? Play->next_defender(From) : To);
	}
	static const float Delays[] = {0.f, 0.15f, 0.3f, 0.5f};
	int32 D = 0;
	for (int32 k = 0; k < 4; ++k)
		if (FMath::Abs(SwitchDelay - Delays[k]) < FMath::Abs(SwitchDelay - Delays[D])) D = k;
	if (Pressed(PC, EKeys::Gamepad_DPad_Up, EKeys::Up)) SwitchDelay = Delays[FMath::Min(D + 1, 3)];
	if (Pressed(PC, EKeys::Gamepad_DPad_Down, EKeys::Down)) SwitchDelay = Delays[FMath::Max(D - 1, 0)];
	if (Pressed(PC, EKeys::Gamepad_FaceButton_Bottom, EKeys::SpaceBar)) bHurry = true; // ready: the offense snaps it once set
	if (Pressed(PC, EKeys::Gamepad_Special_Left, EKeys::Tab)) OpenCallScreen(); // the call screen again
}

// The controller this tick as a sim input. The camera looks up the field (+x) on offense and defence
// alike (behind the QB), so stick up = the offense's downfield, stick right = sim -y.
fsim::Input AFootballGameDirector::ReadPad(APlayerController* PC, bool bDefence) const
{
	if (!PC) return fsim::Input{};
	float SX = PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftX);
	float SY = PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftY);
	if (PC->IsInputKeyDown(EKeys::D)) SX += 1.f;
	if (PC->IsInputKeyDown(EKeys::A)) SX -= 1.f;
	if (PC->IsInputKeyDown(EKeys::W)) SY += 1.f;
	if (PC->IsInputKeyDown(EKeys::S)) SY -= 1.f;
	uint16 Buttons = fsim::kButtonNone;
	if (PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis) > 0.1f || PC->IsInputKeyDown(EKeys::LeftShift)) Buttons |= fsim::kButtonSprint;
	if (PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftTriggerAxis) > 0.1f || PC->IsInputKeyDown(EKeys::LeftControl)) Buttons |= fsim::kButtonSixth;
	const FKey Pads[5] = {EKeys::Gamepad_FaceButton_Bottom, EKeys::Gamepad_FaceButton_Right, EKeys::Gamepad_FaceButton_Left,
						  EKeys::Gamepad_FaceButton_Top, EKeys::Gamepad_RightShoulder};
	const FKey Keys[5] = {EKeys::J, EKeys::K, EKeys::L, EKeys::U, EKeys::I};
	for (int32 i = 0; i < 5; ++i)
	{
		if (PC->IsInputKeyDown(Pads[i]) || PC->IsInputKeyDown(Keys[i])) Buttons |= fsim::kReceiverButtons[i];
	}
	if (!bDefence)
	{
		// Ball carrier: right stick left / right jukes, up trucks (keyboard Z / C, V).
		Buttons |= fsim::carrier_gestures(PC->GetInputAnalogKeyState(EKeys::Gamepad_RightX), PC->GetInputAnalogKeyState(EKeys::Gamepad_RightY));
		if (PC->IsInputKeyDown(EKeys::Z)) Buttons |= fsim::kButtonJukeLeft;
		if (PC->IsInputKeyDown(EKeys::C)) Buttons |= fsim::kButtonJukeRight;
		if (PC->IsInputKeyDown(EKeys::V)) Buttons |= fsim::kButtonTruck;
	}
	fsim::Vec2 Stick(SY, -SX);
	if (fsim::length(Stick) < 0.15) Stick = {};
	return fsim::Input::from_stick(Stick, Buttons);
}

// -FootballDefenceBot (captures, no controller): your man plays his job for 0.8 s, then runs at the
// ball; B the moment it's thrown (the man nearest it), Y as it comes down near him, X when he's
// within a couple of metres of the carrier.
fsim::Input AFootballGameDirector::DefenceBot()
{
	const fsim::BodyId Me = Play->user_defender();
	if (Me == fsim::kNoBody) return fsim::Input{};
	const fsim::World& W = Play->world();
	const fsim::Body& B = W.body(Me);
	const bool bAir = Play->phase() == fsim::PlayPhase::BallInAir;
	fsim::Vec2 Spot = Play->ball().holder != fsim::kNoBody ? W.body(Play->ball().holder).pos : fsim::Vec2{Play->ball().pos.x, Play->ball().pos.y};
	if (bAir) Spot = {Play->ball_target().x, Play->ball_target().y};
	uint16 Buttons = fsim::kButtonSprint;
	const int32 Tick = int32(W.tick());
	if (Tick < 2) bBotSwitched = false;
	if (bAir && !bBotSwitched)
	{
		bBotSwitched = true;
		Buttons |= fsim::kButtonSecondary;
	}
	const fsim::Scalar Dist = fsim::length(Spot - B.pos);
	if (bAir && Dist < 3 && Tick % 12 == 0) Buttons |= fsim::kButtonFourth;
	if (!bAir && Play->contact() && Dist < 2.2 && Tick % 20 == 0) Buttons |= fsim::kButtonTertiary;
	if (W.time() < 0.8 && Play->phase() == fsim::PlayPhase::Dropback) return fsim::Input{};
	return fsim::Input::from_stick(Dist > 0.3 ? fsim::normalized_or(Spot - B.pos, {}) : fsim::Vec2{}, Buttons);
}

void AFootballGameDirector::StepSim(APlayerController* PC)
{
	const bool bOff = HumanOnOffense() && (PC || bOffenseBot);
	const bool bDef = HumanOnDefense() && (PC || bDefenceBot);
	bHeldHuman = false;
	bHeldDefence = false;
	if (bDef)
	{
		const fsim::Input D = bDefenceBot ? DefenceBot() : ReadPad(PC, true);
		Play->step(nullptr, &D);
		HeldDefence = D;
		bHeldDefence = true;
	}
	else if (bOff)
	{
		// (-FootballOffenseBot: the stick left alone - your drop - and the first read's button at 2.4 s.)
		const fsim::Input In = bOffenseBot ? fsim::Input::from_stick({}, Play->world().time() >= BotThrowAt ? fsim::kReceiverButtons[0] : fsim::kButtonNone) : ReadPad(PC, false);
		Play->step(&In);
		HeldInput = In;
		bHeldHuman = true;
	}
	else
	{
		Play->step(nullptr);
	}
	LookAhead.RecordTick(Play->world(), NumBodies);
	Prev = Curr;
	Curr = Capture();
	EventSounds(Play->events(), Play->world(), Game->state().offense); // step 5
	if (ReplayFrames.Num() < 60 * 40) ReplayFrames.Add(Curr); // step 6: the replay
}

void AFootballGameDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Game || (!Play && Stage != EStage::Kick && Stage != EStage::KickDone)) return;
	PlayTime += DeltaSeconds;
	if (Stage != EStage::Over) RealSeconds += DeltaSeconds;
	CrowdTick(DeltaSeconds);
	StageTime += DeltaSeconds;

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	// A menu up (pause, halftime, the final): the game holds still under it.
	if (Blocked())
	{
		// Nobody to press "Second half" (watching, the bots, a capture): it goes on by itself after 8 s.
		const bool bUnattended = bWatchAI || bOffenseBot || bDefenceBot || !ShotPath.IsEmpty() || !GifDir.IsEmpty();
		if (bUnattended && HalftimeAt >= 0.f && PlayTime - HalftimeAt > 8.f)
		{
			HalftimeAt = -1.f;
			FootballUI::PopAll(GetWorld());
		}
		UpdateCamera(DeltaSeconds);
		ShowHud();
		HandleCapture();
		return;
	}
	// Start / Esc: the pause menu (step 2; watching the AI and a new game moved into it - T and R still work).
	if (Pressed(PC, EKeys::Gamepad_Special_Right, EKeys::Escape) && Stage != EStage::Over)
	{
		OpenPause();
		return;
	}
	if (PC && PC->WasInputKeyJustPressed(EKeys::T)) bWatchAI = !bWatchAI;
	if (PC && PC->WasInputKeyJustPressed(EKeys::R))
	{
		if (bManaged) SimRest();
		else NewGame();
		return;
	}
	// Fast-forward while watching the AI (the Away team's drives, or the whole game).
	const bool bKickStage = Stage == EStage::Kick || Stage == EStage::KickDone;
	const bool bHuman = HumanOnOffense() || HumanOnDefense(); // (on defence Y is a ball button, not fast-forward)
	const bool bFast = (bKickStage || !bHuman) && PC && (PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Top) || PC->IsInputKeyDown(EKeys::F));
	const float Speed = bFast ? 4.f : (bKickStage || bHuman ? 1.f : SnapSpeed);
	SimSpeed = Speed;
	if (Booth) PumpBooth(DeltaSeconds * Speed);

	switch (Stage)
	{
	case EStage::PreSnap:
	{
		// The break to the line, then the play clock (step 3).
		BreakTime += DeltaSeconds * Speed;
		const bool bSet = BreakTime >= BreakDur;
		if (bSet && PlayClock > 0.f) PlayClock = FMath::Max(0.f, PlayClock - DeltaSeconds * Speed);
		if (HumanOnOffense() && bOffenseBot)
		{
			if (bSet && AiSnapNow()) Snap();
		}
		else if (HumanOnOffense())
		{
			if (!FootballUI::PlayCallOpen(GetWorld())) PreSnapInput(PC);
			// Your A once he's set; at 0 on the play clock it's snapped with the call as it stands (a held question:
			// a delay-of-game flag instead).
			if (Stage == EStage::PreSnap && bSet && (bSnapQueued || PlayClock == 0.f)) Snap();
		}
		else
		{
			if (HumanOnDefense() && !bDefenceBot && !FootballUI::PlayCallOpen(GetWorld())) PreSnapDefenceInput(PC);
			if (Stage == EStage::PreSnap && bSet && AiSnapNow()) Snap();
		}
		break;
	}
	case EStage::Live:
		Accumulator = FMath::Min(Accumulator + DeltaSeconds * Speed, 0.25 * Speed);
		while (Accumulator >= fsim::kTickDt && !Play->over())
		{
			StepSim(PC);
			Accumulator -= fsim::kTickDt;
		}
		if (Play->over())
		{
			// The booth's detail for this snap's record (the first one apply makes).
			SnapRecord = int32(Game->plays().size());
			SnapReport = MakeUnique<fsim::PassReport>(Play->report());
			SnapEvents = Play->events();
			SnapCallName = CallName(Choice);
			// Step 3: a carrier falling forward lands before the whistle and the banner; an incompletion bounces.
			const bool bCarried = SnapReport->outcome == fsim::PassOutcome::Run || SnapReport->outcome == fsim::PassOutcome::Complete;
			ResultDelay = bCarried && Play->fall_forward() > fsim::Scalar(0.31) ? 0.6f : 0.f;
			bBounce = SnapReport->outcome == fsim::PassOutcome::Incomplete && Curr.BallState != fsim::BallState::Held;
			BounceFrom = Curr.Ball;
			BounceVel = Curr.BallVelocity;
			++SnapsShown;
			Game->apply(Play->report());
			Tracker->observe(*Game);
			// The play's lines - not yet those of any kick it led to (the try, the kickoff): those
			// show when the kick is shown.
			PullLog(int32(Game->kicks().size()) > KicksSeen ? int32(Game->kicks()[size_t(KicksSeen)].log_begin) : -1);
			Stage = EStage::Result;
			StageTime = 0.f;
		}
		break;
	case EStage::Result:
		if (!bWhistled && StageTime * Speed >= ResultDelay)
		{
			bWhistled = true;
			if (UFootballAudio* A = UFootballAudio::Get(this))
			{
				const fsim::PlayRecord* Rec = SnapPlayRecord();
				const bool bFlag = Rec && Rec->foul != 0; // a flag on the snap, from its record (F17: was the log's wording)
				A->Play(bFlag ? TEXT("WhistleFlag") : TEXT("Whistle"), &Curr.Ball);
			}
		}
		if (StageTime * Speed > 2.5f + ResultDelay)
		{
			if (!bReplayShown && BigPlay()) StartReplay(false); // step 6: a touchdown, a turnover, 20 yards or more
			else NextSnap();
		}
		break;
	case EStage::Replay:
		TickReplay(DeltaSeconds, PC);
		break;
	case EStage::Kick:
		if (Pressed(PC, EKeys::Gamepad_FaceButton_Bottom, EKeys::SpaceBar))
		{
			// Skip to the end of the kick.
			StepKick(60.f);
			Prev = Curr;
		}
		else
		{
			StepKick(DeltaSeconds * Speed);
		}
		break;
	case EStage::KickDone:
		if (StageTime * Speed > 2.2f || Pressed(PC, EKeys::Gamepad_FaceButton_Bottom, EKeys::SpaceBar))
		{
			if (++KickIndex < PendingKicks.Num()) StartKick();
			else ShowNextSnap();
		}
		break;
	case EStage::Over:
		if (!bFinalShown && !bPaceLogged)
		{
			bPaceLogged = true;
			const auto& St = Game->stats();
			UE_LOG(LogTemp, Log, TEXT("Pace: %d-minute quarters, %d snaps shown, offensive snaps %d / %d, %d-%d, %.1f real minutes"), QuarterMinutes,
				   SnapsShown, St[0].plays, St[1].plays, Game->state().score[0], Game->state().score[1], RealSeconds / 60.0);
			if (FParse::Param(FCommandLine::Get(), TEXT("FootballExitAtFinal"))) FPlatformMisc::RequestExit(false, TEXT("FootballExitAtFinal")); // (pace runs)
		}
		if (!bFinalShown && !FootballUI::DebugHud())
		{
			bFinalShown = true;
			ShowSummary(true); // its button hands the game back (game day), or goes to the menu / a new game
			break;
		}
		if (bManaged && !bDoneSent && Pressed(PC, EKeys::Gamepad_FaceButton_Bottom, EKeys::SpaceBar))
		{
			bDoneSent = true;
			if (OnDone) OnDone(); // the front director takes the game and destroys this actor
			return;
		}
		break;
	}

	if (Stage == EStage::Kick || Stage == EStage::KickDone)
	{
		const float KickAlpha = Stage == EStage::Kick && Kick ? float(FMath::Clamp(Accumulator / fsim::kTickDt, 0.0, 1.0)) : 1.f;
		DrawPlayers(KickAlpha, DeltaSeconds);
		PlaceBall(KickAlpha);
		LandingRing->SetVisibility(false);
		EyesRing->SetVisibility(false);
		for (UTextRenderComponent* T : Labels) T->SetVisibility(false);
		UpdateCamera(DeltaSeconds);
		ShowHud();
		HandleCapture();
		return;
	}

	const float Alpha = Stage == EStage::Live ? float(FMath::Clamp(Accumulator / fsim::kTickDt, 0.0, 1.0)) : Stage == EStage::Replay ? ReplayAlpha : 1.f;
	DrawPlayers(Alpha, DeltaSeconds);
	UpdateBall(Alpha);
	UpdateLabels();
	if ((Stage == EStage::PreSnap && BreakTime < BreakDur) || Stage == EStage::Replay)
		for (UTextRenderComponent* T : Labels) T->SetVisibility(false); // (back once they're set)
	UpdateCamera(DeltaSeconds);
	ShowHud();
	HandleCapture();
}

void AFootballGameDirector::DrawPlayers(float Alpha, float DeltaSeconds)
{
	// Animation step 2: the look-ahead (a copy of the play or kick run 0.6 s ahead; nothing goes back into the sim).
	bool bPaths = UFootballAnimInstance::MatchingAvailable();
	bool bLooked = true;
	if (bPaths && Stage == EStage::Live && Play && !Play->over()) LookAhead.Predict(*Play, bHeldHuman ? &HeldInput : nullptr, NumBodies, bHeldDefence ? &HeldDefence : nullptr);
	else if (bPaths && Stage == EStage::Kick && Kick && !Kick->over()) LookAhead.Predict(*Kick, NumBodies);
	else bLooked = false;
	bPaths = bPaths && (Stage == EStage::Live || Stage == EStage::Result || (Kick && (Stage == EStage::Kick || Stage == EStage::KickDone)));
	// The world being shown: the kick's, the play's - none for a field goal (only the ball moves).
	const bool bFieldGoal = (Stage == EStage::Kick || Stage == EStage::KickDone) && !Kick;
	// After the whistle: men still on their feet pull up over a second or two instead of stopping dead (FFootballCoast).
	const bool bWhistle = !bFieldGoal && (Stage == EStage::Result || Stage == EStage::KickDone);
	if (!bWhistle) Coast.Stop();
	else if (!Coast.IsActive())
		Coast.Start(NumBodies, [&](int32 i) -> const FFootballBodyPose& { return Curr.Body[i]; }, Visuals, Kick ? Kick->world() : Play->world(), Curr.Holder);
	Coast.Tick(DeltaSeconds * SimSpeed, Curr.Ball);
	for (int32 i = 0; i < NumBodies; ++i)
	{
		FFootballBodyPose P = Lerp(Prev.Body[i], Curr.Body[i], Alpha);
		Coast.Apply(i, P, nullptr);
		if (Stage == EStage::PreSnap && BreakTime < BreakDur && Play)
		{
			// The break (step 3): from the huddle to his spot, quick in the middle, settling at the end.
			const float U = FMath::Clamp(BreakTime / BreakDur, 0.f, 1.f);
			const float E = U * U * (3.f - 2.f * U);
			const FVector From = HuddleSpot(i);
			const FVector To = P.Location;
			FVector At = FMath::Lerp(From, To, E);
			At.Z = To.Z;
			const FVector Run = (To - From) * (6.f * U * (1.f - U) / BreakDur);
			P.Location = At;
			P.Velocity = FVector(Run.X, Run.Y, 0.f);
			if (U < 0.8f && Run.SizeSquared2D() > 400.f) P.Yaw = Run.Rotation().Yaw;
		}
		Visuals[i]->ApplyPose(P, DeltaSeconds);
		FTransformTrajectory Path;
		const bool bPath = bPaths && LookAhead.Trajectory(i, P.Location, P.Yaw, Path);
		if (bPath) Coast.Apply(i, P, &Path);
		Visuals[i]->SetPath(Path, bPath);
	}
	if (bFieldGoal || Stage == EStage::Replay) return;
	const fsim::World& W = Kick ? Kick->world() : Play->world();
	FootballMoveCue::Show(Kick ? Kick->contact() : Play->contact(), W, Visuals, NumBodies, DeltaSeconds); // the carrier's juke, spin, stiff-arm...
	FootballMoveCue::Shoves(W, Visuals, NumBodies, Kick ? Kick->contact() : Play->contact(), bLooked ? &LookAhead.Down() : nullptr, SimSpeed); // animation step 3: who knocked a man down
	// A pass on its way: the man who'll catch it gets his hands up to meet it (the look-ahead's copy saw the catch).
	if (!Kick && bLooked && Stage == EStage::Live)
	{
		const FFootballCatchForecast& C = LookAhead.CatchAhead();
		if (C.bValid && C.CatchIn >= 0 && C.Catcher >= 0 && C.Catcher < NumBodies) Visuals[C.Catcher]->ShowCatch(float(C.CatchIn) / 60.f);
	}
	if (!Kick && Stage == EStage::Live && int32(Play->qb()) < NumBodies) QbAnim.Tick(*Play, Visuals[int32(Play->qb())], DeltaSeconds * SimSpeed); // the QB's drop and throw
	if (!Kick && Stage == EStage::Live) TickHitThrow(DeltaSeconds);
	for (const fsim::Link& L : W.links())
	{
		if (L.a < NumBodies && L.b < NumBodies)
		{
			const bool bADefends = W.body(L.a).side == fsim::Side::Defense;
			Visuals[bADefends ? int32(L.a) : int32(L.b)]->ReachFor(Visuals[bADefends ? int32(L.b) : int32(L.a)], DeltaSeconds);
		}
	}
}

void AFootballGameDirector::UpdateBall(float Alpha)
{
	PlaceBall(Alpha);
	const bool bInAir = Stage == EStage::Live && Play->phase() == fsim::PlayPhase::BallInAir;
	LandingRing->SetVisibility(bInAir);
	if (bInAir)
	{
		const fsim::Vec3 T = Play->ball_target();
		LandingRing->SetWorldLocation(ToUE(fsim::Vec2{T.x, T.y}, 3.f));
	}
	// Your QB's eyes while he holds the ball: where the defence sees him looking.
	const bool bEyes = HumanOnOffense() && Stage == EStage::Live && Play->phase() == fsim::PlayPhase::Dropback && Call.run < 0;
	EyesRing->SetVisibility(bEyes);
	if (bEyes) EyesRing->SetWorldLocation(ToUE(Play->eye_spot(), 3.f));
	// The defender you play: a gold ring - small while he's still finding his feet after a switch
	// (the switch delay), full size once the stick has him.
	const bool bUser = HumanOnDefense() && (Stage == EStage::PreSnap || Stage == EStage::Live);
	const int32 Me = Stage == EStage::Live ? int32(Play->user_defender()) : UserDefender;
	const bool bRing = bUser && Me >= 0 && Me < NumBodies;
	UserRing->SetVisibility(bRing);
	if (bRing)
	{
		const FVector At = FMath::Lerp(Prev.Body[Me].Location, Curr.Body[Me].Location, Alpha);
		UserRing->SetWorldLocation(FVector(At.X, At.Y, 4.f));
		const float S = Stage == EStage::Live && Play->user_waiting() ? 0.8f : (Stage == EStage::Live && Play->user_live() ? 1.5f : 1.2f);
		UserRing->SetRelativeScale3D(FVector(S, S, 0.01f));
	}
}

void AFootballGameDirector::PlaceBall(float Alpha)
{
	if (Stage == EStage::Result && bBounce)
	{
		FRotator R = FRotator::ZeroRotator;
		const FVector At = BounceAt(StageTime * SimSpeed, R);
		BallMesh->SetWorldLocationAndRotation(At + FVector(0, 0, 9.f), R);
		return;
	}
	// (After the whistle the ball stays in the hand of a carrier still on his feet as he pulls up.)
	if (Curr.Holder >= 0 && (Curr.BallState == fsim::BallState::Held || Coast.Moving(Curr.Holder)))
	{
		AFootballPlayerVisual* V = Visuals[Curr.Holder];
		const FVector At = V->GetBallLocation();
		BallHandOff.Held(At);
		BallMesh->SetWorldLocationAndRotation(At, V->GetActorRotation());
	}
	else
	{
		const FVector Pos = FMath::Lerp(Prev.Ball, Curr.Ball, Alpha);
		const FVector Vel = Curr.BallVelocity;
		const bool bFlight = Curr.BallState == fsim::BallState::InFlight;
		FRotator Rot = bFlight && !Vel.IsNearlyZero() ? Vel.Rotation() : FRotator::ZeroRotator;
		// Hit as he threw (#184 Unreal item 6): no spiral - the nose wobbles round its flight (about 3 times a second).
		if (bFlight && bBallWobble)
		{
			WobbleTime += GetWorld()->GetDeltaSeconds() * SimSpeed;
			const float Phase = WobbleTime * 2.f * PI * 3.f;
			Rot.Pitch += 22.f * FMath::Sin(Phase);
			Rot.Yaw += 22.f * FMath::Cos(Phase);
		}
		else if (!bFlight) bBallWobble = false;
		BallMesh->SetWorldLocationAndRotation(BallHandOff.Free(Pos + FVector(0, 0, 9.f), bFlight, GetWorld()->GetDeltaSeconds() * SimSpeed), Rot);
	}
}

// ---------------------------------------------------------------------------------------------
// Kicks. A kickoff or punt is drawn in the kick's own frame (the receivers' goal line at X = 0,
// the returner running +X); a field goal in the kicking team's (the line of scrimmage at X = 0).

void AFootballGameDirector::StartKick()
{
	const fsim::KickRecord& K = PendingKicks[KickIndex];
	PullLog(int32(K.log_begin)); // the ticker stops before this kick's result
	SnapState = K.before;
	KickTeam = K.kicking;
	bPlayTurnover = false;
	if (K.field_goal)
	{
		Kick.Reset();
		NumBodies = 22;
		const int32 Yl = FMath::Clamp(100 - FMath::RoundToInt(float(K.fg_distance) - 17.f), 1, 99);
		SnapState.offense = KickTeam;
		SnapState.yardline = Yl;
		BuildFieldFor(KickTeam, Yl, 100, true);
		PoseFieldGoal(0.f, Curr);
		if (UFootballAudio* A = UFootballAudio::Get(this))
		{
			const FVector At(-7.f * 91.44f, 0.f, 0.f);
			A->Play(TEXT("Kick"), &At);
		}
	}
	else
	{
		Kick = MakeUnique<fsim::KickPlay>(K.setup);
		EventsHeard = 0;
		LookAhead.Reset();
		LookAhead.RecordTick(Kick->world(), int32(Kick->world().bodies().size()));
		NumBodies = FMath::Min(MaxBodies, int32(Kick->world().bodies().size()));
		SizeBodies(Kick->world(), NumBodies, Visuals, -1, false);
		BuildFieldFor(1 - KickTeam, 0, 100, false);
		Curr = CaptureKick();
	}
	for (int32 i = 0; i < MaxBodies; ++i)
	{
		AFootballPlayerVisual* V = Visuals[i];
		V->SetActorHiddenInGame(i >= NumBodies);
		// A field goal: the kicking team are bodies 0-10. A kickoff or punt: the kicking team is the
		// sim's Defense (they tackle).
		const bool bKicking = Kick ? (i < NumBodies && Kick->world().body(fsim::BodyId(i)).side == fsim::Side::Defense) : i <= 10;
		Dress(V, bKicking == (KickTeam == 0) ? 0 : 1, JerseyNumber(i, true), i, true);
	}
	Prev = Curr;
	Accumulator = 0.0;
	KickTime = 0.f;
	bKickShotPending = ShotKicks > ShotsDone;
	Stage = EStage::Kick;
	StageTime = 0.f;
}

// Dt > 1 s: skip to the end.
void AFootballGameDirector::StepKick(float Dt)
{
	if (Kick)
	{
		Accumulator = Dt > 1.f ? 1e6 : FMath::Min(Accumulator + Dt, 1.0);
		while (Accumulator >= fsim::kTickDt && !Kick->over())
		{
			Prev = Curr;
			Kick->step();
			LookAhead.RecordTick(Kick->world(), NumBodies);
			Curr = CaptureKick();
			Accumulator -= fsim::kTickDt;
			if (Dt <= 1.f) EventSounds(Kick->events(), Kick->world(), 1 - KickTeam); // (not when skipped; the returners are its offense)
		}
		if (Kick->over()) FinishKick();
		return;
	}
	KickTime = Dt > 1.f ? 30.f : KickTime + Dt;
	Prev = Curr;
	if (PoseFieldGoal(KickTime, Curr)) FinishKick();
}

void AFootballGameDirector::FinishKick()
{
	if (UFootballAudio* A = UFootballAudio::Get(this)) A->Play(TEXT("Whistle"));
	Accumulator = 0.0;
	Stage = EStage::KickDone;
	StageTime = 0.f;
	++KicksShown; // the booth may call it now
	PullLog(KickIndex + 1 < PendingKicks.Num() ? int32(PendingKicks[KickIndex + 1].log_begin) : -1);
}

AFootballGameDirector::FSnapshot AFootballGameDirector::CaptureKick() const
{
	FSnapshot S;
	const fsim::World& W = Kick->world();
	for (int32 i = 0; i < NumBodies; ++i)
	{
		const fsim::Body& B = W.body(fsim::BodyId(i));
		FFootballBodyPose& P = S.Body[i];
		P.Location = ToUE(B.pos);
		P.Yaw = YawOf(B.facing);
		P.Velocity = ToUE(B.is_down() ? B.fall_vel : B.vel); // down: the way he fell (the hit's momentum)
		P.Drive = ToUE(B.drive_force);
		P.MaxDrive = float(fsim::max_drive_force(B));
		P.Stability = float(B.stability);
		P.Posture = uint8(B.posture);
		P.Tilt = float(B.tilt); // player capsules Part 6: the capsule he lies along
		P.LieDir = ToUE(B.lie_dir).GetSafeNormal2D();
		P.HalfLen = float(B.shadow_half()) * 100.f;
		P.FlyLeft = float(B.fly_ticks) * float(fsim::kTickDt);
		P.StepOver = B.over_body && B.over_id != fsim::kNoBody ? float(W.body(B.over_id).top()) * 100.f + 8.f : 0.f;
	}
	FootballMoveCue::FillContact(W, Kick->contact() ? Kick->contact()->carrier() : fsim::kNoBody, false, S.Body, NumBodies); // animation step 3
	const fsim::Ball& Ball = Kick->ball();
	S.Ball = ToUE3(Ball.pos);
	S.BallVelocity = ToUE3(Ball.vel);
	S.BallState = Ball.state;
	S.Holder = Ball.state == fsim::BallState::Held && Ball.holder != fsim::kNoBody ? int32(Ball.holder) : -1;
	return S;
}

// The field goal as the sim kicked it: the field-goal unit lines up on the hash, the snap to the
// hold 7 yd back, the kicker's approach, and at 1.3 s (an NFL operation time) the ball off his foot
// with the sim's launch - flying until it's well past the uprights or comes down. The rush surges
// a yard; nobody else moves (the sim plays only the ball).
bool AFootballGameDirector::PoseFieldGoal(float T, FSnapshot& S) const
{
	const fsim::KickRecord& K = PendingKicks[KickIndex];
	const float Yd = 0.9144f;
	const float H = float(K.fg_hash); // m, the field's y
	auto Put = [&](int32 i, float Xyd, float Yyd, float Yaw, fsim::Vec2 Vel) {
		FFootballBodyPose& P = S.Body[i];
		P = FFootballBodyPose();
		P.Location = ToUE(fsim::Vec2{fsim::Scalar(Xyd * Yd), fsim::Scalar(H + Yyd * Yd)});
		P.Yaw = Yaw;
		P.Velocity = ToUE(Vel);
	};
	const float Launch = 1.3f;
	// The kicker (body 0): from 2 yd back and 1.6 across, to the ball, 0.6-1.3 s.
	const float Run = FMath::Clamp((T - 0.6f) / (Launch - 0.6f), 0.f, 1.f);
	const bool bRunning = T > 0.6f && T < Launch;
	const fsim::Vec2 RunVel = bRunning ? fsim::Vec2{fsim::Scalar(2.f * Yd / 0.7f), fsim::Scalar(-1.4f * Yd / 0.7f)} : fsim::Vec2{};
	Put(0, FMath::Lerp(-9.6f, -7.6f, Run), FMath::Lerp(1.6f, 0.2f, Run), 0.f, RunVel);
	Put(1, -7.f, -0.7f, 0.f, {}); // the holder
	const float Line[9][2] = {{-0.4f, 0.f}, {-0.4f, 1.f}, {-0.4f, -1.f}, {-0.4f, 2.f}, {-0.4f, -2.f}, {-0.4f, 3.f}, {-0.4f, -3.f}, {-1.2f, 4.3f}, {-1.2f, -4.3f}};
	for (int32 i = 0; i < 9; ++i) Put(2 + i, Line[i][0], Line[i][1], 0.f, {});
	// The rush: a yard's surge after the snap.
	const float Surge = FMath::Clamp((T - 0.15f) / 0.7f, 0.f, 1.f);
	const fsim::Vec2 SurgeVel = T > 0.15f && T < 0.85f ? fsim::Vec2{fsim::Scalar(-Yd / 0.7f), 0} : fsim::Vec2{};
	for (int32 i = 0; i < 11; ++i)
	{
		const float Y = i < 9 ? float(i - 4) : (i == 9 ? 6.f : -6.f);
		Put(11 + i, (i < 9 ? 0.8f : 1.5f) - Surge, Y, 180.f, SurgeVel);
	}
	// The ball.
	S.Holder = -1;
	const fsim::Vec3 Hold{fsim::Scalar(-7.f * Yd), fsim::Scalar(H), fsim::Scalar(0.2f)};
	if (T < Launch)
	{
		const fsim::Vec3 SnapAt{0, fsim::Scalar(H), fsim::Scalar(0.3f)};
		const float A = FMath::Clamp((T - 0.1f) / 0.3f, 0.f, 1.f);
		S.Ball = ToUE3(SnapAt + (Hold - SnapAt) * fsim::Scalar(A));
		S.BallVelocity = FVector::ZeroVector;
		S.BallState = fsim::BallState::Dead;
		return false;
	}
	// Blocked: a low ball off a hand that dies a few yards on.
	const fsim::Vec3 V = K.fg.blocked ? fsim::Vec3{4, fsim::Scalar(0.8f), 3} : K.fg.launch_vel;
	const float Dt = T - Launch;
	const float G = float(fsim::kGravity);
	fsim::Vec3 P{Hold.x + V.x * fsim::Scalar(Dt), Hold.y + V.y * fsim::Scalar(Dt), Hold.z + V.z * fsim::Scalar(Dt) - fsim::Scalar(0.5f * G * Dt * Dt)};
	const float Uprights = (float(K.fg_distance) - 7.f) * Yd; // m from the line of scrimmage
	const bool bDone = Dt > 0.2f && (P.z <= 0 || float(P.x) > Uprights + 10.f);
	if (P.z < 0) P.z = 0;
	S.Ball = ToUE3(P);
	S.BallVelocity = ToUE3(fsim::Vec3{V.x, V.y, V.z - fsim::Scalar(G * Dt)});
	S.BallState = bDone ? fsim::BallState::Dead : fsim::BallState::InFlight;
	return bDone;
}

// Button icons over the receivers' heads while you're the QB on a pass play.
void AFootballGameDirector::UpdateLabels()
{
	const bool bShow = HumanOnOffense() && Call.run < 0 && Choice < NumPass() &&
					   (Stage == EStage::PreSnap || (Stage == EStage::Live && Play->phase() == fsim::PlayPhase::Dropback));
	const FVector CamLoc = Camera ? Camera->GetActorLocation() : FVector::ZeroVector;
	for (int32 i = 0; i < 5; ++i)
	{
		UTextRenderComponent* T = Labels[i];
		T->SetVisibility(bShow);
		if (!bShow) continue;
		const AFootballPlayerVisual* V = Visuals[int32(Play->receiver(i))];
		const FVector At = V->GetActorLocation() + FVector(0, 0, 250.f);
		T->SetText(FText::FromString(ButtonNames[i]));
		T->SetWorldLocationAndRotation(At, (CamLoc - At).Rotation());
	}
}

// Behind the QB, high enough to see the whole field; once the ball is out, drift with it.
void AFootballGameDirector::UpdateCamera(float DeltaSeconds)
{
	if (bStadiumCam && IsValid(Stadium))
	{
		// Lighting review (-FootballStadiumCam): high in the near end's stands, looking down the field at the far rim lights and
		// video board (the stadium sits on midfield, turned with the possession).
		const FVector Mid = Stadium->GetActorLocation();
		const FVector Loc = Mid + FVector(-9500.f, -2500.f, 2600.f);
		Camera->SetActorLocationAndRotation(Loc, (Mid + FVector(7000.f, 0.f, 1200.f) - Loc).Rotation());
		return;
	}
	if (!CrowdCam.IsEmpty() && IsValid(Stadium))
	{
		// Crowd review (-FootballCrowdCam=side|away|end): close on the lower deck, in the stadium's own frame (it turns with
		// the possession): side = the +Y sideline's stands, away = the visitors' corner, end = the standing end.
		const FTransform& T = Stadium->GetActorTransform();
		FVector From(0.f, 2300.f, 350.f), To(900.f, 4700.f, 650.f);
		if (CrowdCam == TEXT("away")) { From = FVector(3600.f, -900.f, 450.f); To = FVector(6400.f, -4100.f, 700.f); }
		if (CrowdCam == TEXT("end")) { From = FVector(-5200.f, 600.f, 450.f); To = FVector(-7800.f, -500.f, 700.f); }
		if (CrowdCam == TEXT("press")) { From = FVector(-1500.f, 2000.f, 500.f); To = FVector(0.f, -6400.f, 2000.f); }
		if (CrowdCam == TEXT("tunnel")) { From = FVector(-4300.f, 900.f, 250.f); To = FVector(-7400.f, 0.f, 250.f); }
		// sky / skyend: high over one rim, looking out across the far stands at what's beyond (the skyline, the water).
		if (CrowdCam == TEXT("sky")) { From = FVector(0.f, -7000.f, 9000.f); To = FVector(0.f, 60000.f, 1500.f); }
		if (CrowdCam == TEXT("skyend")) { From = FVector(-11000.f, 0.f, 9000.f); To = FVector(70000.f, 0.f, 1500.f); }
		// outside: 300 m off the +Y side and 60 m up, looking back at the bowl (its outside wall, ramps, rim; v2 step 2).
		if (CrowdCam == TEXT("outside")) { From = FVector(-9000.f, 30000.f, 6000.f); To = FVector(0.f, 0.f, 2200.f); }
		// endzone: over the goal line, looking down into one end zone (its painted name; v2 step 7).
		if (CrowdCam == TEXT("endzone")) { From = FVector(-2900.f, 0.f, 1700.f); To = FVector(-5000.f, 0.f, 0.f); }
		// ring: from the -Y sideline across at the +Y side's upper deck front (the ring of honour; v2 step 8).
		if (CrowdCam == TEXT("ring")) { From = FVector(-1200.f, -2600.f, 700.f); To = FVector(600.f, 6000.f, 1900.f); }
		const FVector Loc = T.TransformPosition(From);
		Camera->SetActorLocationAndRotation(Loc, (T.TransformPosition(To) - Loc).Rotation());
		return;
	}
	const bool bKickStage = Stage == EStage::Kick || Stage == EStage::KickDone;
	if (bKickStage && !Kick)
	{
		// A field goal: fixed, behind and above the holder, looking down the ball's line at the uprights.
		const fsim::KickRecord& K = PendingKicks[KickIndex];
		const FVector Hold(-7.f * 91.44f, -float(K.fg_hash) * 100.f, 0.f);
		const float Uprights = (float(K.fg_distance) - 7.f) * 91.44f;
		const FVector Loc(Hold.X - 1500.f, Hold.Y * 0.8f, 650.f);
		const FVector LookAt(Hold.X + (Uprights - Hold.X) * 0.55f, 0.f, 250.f);
		Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
		return;
	}
	if (bKickStage)
	{
		// A kickoff or punt: behind the returner, high, looking up the field at the ball coming down
		// and the coverage coming at him; then with the ball carrier (or the ball, if it's left to roll).
		FVector Focus = Curr.Body[int32(Kick->returner())].Location;
		if (Curr.Holder > 0) Focus = Curr.Body[Curr.Holder].Location;
		else if (Curr.BallState == fsim::BallState::Dead) Focus = Curr.Ball;
		Focus.Z = 0.f;
		// Step 6: a kickoff opens wide - from high on the sideline, both teams and the ball's flight in one shot - then
		// cuts to the usual view behind the returner.
		if (Stage == EStage::Kick && PendingKicks[KickIndex].setup.type == fsim::KickType::Kickoff && StageTime < 2.2f)
		{
			const FVector Mid = (Curr.Ball + Focus) * 0.5f;
			CameraFocus = Focus;
			const FVector Loc(Mid.X - 900.f, -5200.f, 2600.f);
			Camera->SetActorLocationAndRotation(Loc, (FVector(Mid.X, Mid.Y * 0.5f, 0.f) - Loc).Rotation());
			return;
		}
		CameraFocus = Stage == EStage::Kick && StageTime < 0.05f ? Focus : FMath::VInterpTo(CameraFocus, Focus, DeltaSeconds, 2.5f);
		// (In front of the goalposts on the end line - 10 yd deep - not behind them.)
		const FVector Loc(FMath::Max(CameraFocus.X - 2100.f, -10.f * 91.44f + 150.f), CameraFocus.Y * 0.6f, 1300.f);
		const FVector LookAt(CameraFocus.X + 1700.f, CameraFocus.Y * 0.7f, 0.f);
		Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
		return;
	}
	if (Stage == EStage::Replay)
	{
		// The replay (step 6): the broadcast angle - high on the sideline, level with the ball, following it.
		FVector Ball = Curr.BallState == fsim::BallState::InFlight || Curr.Holder < 0 ? Curr.Ball : Curr.Body[Curr.Holder].Location;
		Ball.Z = 0.f;
		CameraFocus = StageTime < 0.05f ? Ball : FMath::VInterpTo(CameraFocus, Ball, DeltaSeconds, 3.f);
		const FVector Loc(CameraFocus.X - 500.f, -4300.f, 1700.f);
		Camera->SetActorLocationAndRotation(Loc, (FVector(CameraFocus.X, CameraFocus.Y * 0.6f, 60.f) - Loc).Rotation());
		return;
	}
	if (Stage == EStage::Result && SnapReport && SnapReport->touchdown && StageTime * SimSpeed >= ResultDelay)
	{
		// A touchdown (step 6): cut to a low shot from the end zone, on the scorer.
		FVector At = Curr.Holder >= 0 ? Curr.Body[Curr.Holder].Location : Curr.Ball;
		At.Z = 0.f;
		const float Dir = At.X >= 0.f ? 1.f : -1.f;
		const FVector Loc = At + FVector(Dir * 750.f, -380.f, 170.f);
		Camera->SetActorLocationAndRotation(Loc, (At + FVector(0.f, 0.f, 110.f) - Loc).Rotation());
		CameraFocus = FVector(Curr.Ball.X, Curr.Ball.Y, 0.f);
		return;
	}
	FVector Focus = Curr.Body[0].Location;
	if (Curr.BallState == fsim::BallState::InFlight) Focus = Curr.Ball;
	else if (Curr.Holder > 0) Focus = Curr.Body[Curr.Holder].Location;
	// After the whistle stay on the ball where the play ended (a QB's slide, a man getting up), not the centre.
	if (Stage == EStage::Result || Curr.BallState == fsim::BallState::Dead) Focus = Curr.Ball;
	Focus.Z = 0.f;
	const bool bJump = Stage == EStage::PreSnap && StageTime < 0.05f;
	if (bCloseCam && Stage != EStage::PreSnap)
	{
		// Animation review (capsules Part 6 and the catch clip): on the ball - its thrower, its carrier; once the ball is thrown, frame its catcher (the look-ahead's forecast) before it gets there.
		const FFootballCatchForecast& C = LookAhead.CatchAhead();
		if (Curr.BallState == fsim::BallState::InFlight && C.bValid && C.Catcher >= 0 && C.Catcher < NumBodies)
			Focus = FVector(Curr.Body[C.Catcher].Location.X, Curr.Body[C.Catcher].Location.Y, 0.f);
		CameraFocus = bJump ? Focus : FMath::VInterpTo(CameraFocus, Focus, DeltaSeconds, 3.f);
		const FVector Loc = CameraFocus + FVector(-650.f, CameraFocus.Y > 0.f ? 820.f : -820.f, 330.f);
		Camera->SetActorLocationAndRotation(Loc, (CameraFocus + FVector(0.f, 0.f, 90.f) - Loc).Rotation());
		return;
	}
	CameraFocus = bJump ? Focus : FMath::VInterpTo(CameraFocus, Focus, DeltaSeconds, 2.5f);
	// Offense and defence alike (Rob 2026-12-02): behind the QB, looking up the field.
	const FVector Loc(CameraFocus.X - 1650.f, CameraFocus.Y * 0.5f, 950.f);
	const FVector LookAt(CameraFocus.X + 1000.f, CameraFocus.Y * 0.6f, 0.f);
	Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
}

void AFootballGameDirector::ShowHud()
{
	if (FootballUI::DebugHud())
	{
		ShowDebugHud();
		return;
	}
	UFootballUIRoot* R = FootballUI::Root(GetWorld());
	if (!R || !R->Hud() || !Game) return;
	FFootballHudState H;
	FillHud(H);
	FootballLighting::UpdateBoards(Stadium, H); // the video boards show the score bug (redrawn when it changes)
	{
		// (stadium v2 step 5) the rain or snow round the camera; the sunset preset's light follows the game.
		FootballWeather::Follow(GetWorld());
		const fsim::GameState& Gs = Game->state();
		const float Qs = FMath::Max(1.f, float(Game->rules().quarter_seconds));
		FootballLighting::SetGameProgress(GetWorld(), (float(FMath::Min(Gs.quarter, 4) - 1) + 1.f - float(Gs.clock) / Qs) / 4.f);
		FootballField::SetGameProgress((float(FMath::Min(Gs.quarter, 4) - 1) + 1.f - float(Gs.clock) / Qs) / 4.f); // (v2 step 7: the turf wears)
	}
	R->Hud()->SetVisibility(ESlateVisibility::HitTestInvisible);
	R->Hud()->Show(H);
}

void AFootballGameDirector::ShowDebugHud() const
{
	if (!GEngine) return;
	const fsim::GameState& G = Game->state();
	const fsim::GameState& S = Stage == EStage::Over ? G : SnapState;

	// Scoreboard.
	const int32 Clock = FMath::Max(0, int32(S.clock));
	// (A playoff game's later overtime periods: OT2, OT3, ...)
	const FString Period = S.quarter >= 6 ? FString::Printf(TEXT("OT%d"), S.quarter - 4) : S.quarter == 5 ? FString(TEXT("OT")) : FString::Printf(TEXT("Q%d"), S.quarter);
	const int32 Yl = S.yardline;
	const FString Spot = Yl == 50 ? TEXT("midfield") : (Yl < 50 ? FString::Printf(TEXT("own %d"), Yl) : FString::Printf(TEXT("opp %d"), 100 - Yl));
	const FString ToGo = Yl + S.distance >= 100 ? TEXT("goal") : FString::FromInt(S.distance);
	if (Stage == EStage::Kick || Stage == EStage::KickDone)
	{
		// During a kick: the score as it stood (once it's done, as it stands before the next kick).
		const bool bAfter = Stage == EStage::KickDone;
		const fsim::GameState& At = !bAfter ? S : (KickIndex + 1 < PendingKicks.Num() ? PendingKicks[KickIndex + 1].before : G);
		GEngine->AddOnScreenDebugMessage(20, 0.f, FColor::White,
			FString::Printf(TEXT("%s %d   %s %d      %s %d:%02d      timeouts %d-%d"), *Names[0], At.score[0], *Names[1], At.score[1], *Period, Clock / 60, Clock % 60,
				At.timeouts[0], At.timeouts[1]),
			true, FVector2D(1.6f, 1.6f));
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(20, 0.f, FColor::White,
			FString::Printf(TEXT("%s %d   %s %d      %s %d:%02d      %s ball, %s & %s at %s      timeouts %d-%d"), *Names[0], G.score[0], *Names[1], G.score[1], *Period,
				Clock / 60, Clock % 60, *Names[S.offense], *Ordinal(S.down), *ToGo, *Spot, G.timeouts[0], G.timeouts[1]),
			true, FVector2D(1.6f, 1.6f));
	}

	switch (Stage)
	{
	case EStage::PreSnap:
		if (HumanOnOffense())
		{
			GEngine->AddOnScreenDebugMessage(21, 0.f, FColor(250, 199, 117),
				FString::Printf(TEXT("YOUR CALL (%s):  < %s >      QB eyes start: %s      A / Space: snap it"), *Names[S.offense], *CallName(Choice),
					Choice < NumPass() ? EyesName(Eyes) : TEXT("-")),
				true, FVector2D(1.8f, 1.8f));
			GEngine->AddOnScreenDebugMessage(22, 0.f, FColor(200, 200, 200),
				bManaged ? TEXT("D-pad / arrows: change play    LB / Q: eyes middle-left-right    Start / T: watch the AI    Back / R: sim the rest")
						 : TEXT("D-pad / arrows: change play    LB / Q: eyes middle-left-right    Start / T: watch the AI    Back / R: new game"));
			// The play art: the designed read (the QB's first read and the shell he sees).
			if (Play && !Play->read_plan().empty())
				GEngine->AddOnScreenDebugMessage(26, 0.f, FColor(160, 210, 255), FString::Printf(TEXT("Read: %s"), ANSI_TO_TCHAR(Play->read_plan().c_str())));
		}
		else if (HumanOnDefense())
		{
			FString DefCall = FString::Printf(TEXT("%s, %s front"), ANSI_TO_TCHAR(fsim::to_string(Call.coverage)), ANSI_TO_TCHAR(fsim::to_string(Call.front)));
			if (Call.blitz) DefCall += TEXT(", robber blitz");
			GEngine->AddOnScreenDebugMessage(21, 0.f, FColor(250, 199, 117),
				FString::Printf(TEXT("YOUR DEFENCE (HOME): coach's call %s      you: %s      A / Space: ready"), *DefCall, *UserJob()),
				true, FVector2D(1.8f, 1.8f));
			const FString Delay = SwitchDelay <= 0.f ? FString(TEXT("off")) : FString::Printf(TEXT("%.2f s"), SwitchDelay);
			GEngine->AddOnScreenDebugMessage(22, 0.f, FColor(200, 200, 200),
				FString::Printf(TEXT("B / K: next defender (hold the stick: the one that way)    D-pad up/down: switch delay %s    Start / T: watch    Back / R: new game"), *Delay));
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(21, 0.f, FColor(200, 200, 200),
				FString::Printf(TEXT("%s offense: %s   %s"), *Names[S.offense], *CallName(Call.run >= 0 ? NumPass() + Call.run : Call.play),
					bWatchAI ? TEXT("[watching - Start / T to take over]") : TEXT("[your defence is AI - hold Y / F to fast-forward]")));
		}
		break;
	case EStage::Live:
		if (HumanOnOffense() && Call.run < 0)
		{
			GEngine->AddOnScreenDebugMessage(22, 0.f, FColor(200, 200, 200),
				TEXT("Throw: tap A/B/X/Y/RB (LT touch, RT lob)    With the ball: R-stick L/R juke, up truck   A stiff-arm  B spin  X dive"));
		}
		else if (HumanOnDefense())
		{
			const TCHAR* State = Play->user_waiting() ? TEXT("switching...") : (Play->user_live() ? TEXT("yours") : TEXT("on his job - move the stick to take him"));
			GEngine->AddOnScreenDebugMessage(22, 0.f, FColor(200, 200, 200),
				FString::Printf(TEXT("You: %s (%s)    RT sprint   B switch to the ball   X dive   ball in the air: Y pick, X swat, A hit him"), *UserJob(), State));
		}
		break;
	case EStage::Result:
	{
		const fsim::PassReport& R = Play->report();
		FString Big;
		FColor C = FColor::White;
		if (R.touchdown) { Big = TEXT("TOUCHDOWN!"); C = FColor(93, 202, 165); }
		else if (R.fumbled && R.defense_recovered) { Big = TEXT("FUMBLE - TURNOVER"); C = FColor(226, 75, 74); }
		else if (R.outcome == fsim::PassOutcome::Interception) { Big = TEXT("INTERCEPTED"); C = FColor(226, 75, 74); }
		else if (R.outcome == fsim::PassOutcome::Sack) { Big = FString::Printf(TEXT("SACK  %+.0f"), float(R.yards)); C = FColor(226, 75, 74); }
		else if (R.outcome == fsim::PassOutcome::Complete || R.outcome == fsim::PassOutcome::Run) { Big = FString::Printf(TEXT("%+.0f YARDS"), float(R.yards)); }
		else if (R.dropped) { Big = TEXT("DROPPED"); C = FColor(239, 159, 39); }
		else if (R.broken_up) { Big = TEXT("BROKEN UP"); C = FColor(239, 159, 39); }
		else { Big = TEXT("INCOMPLETE"); C = FColor(200, 200, 200); }
		GEngine->AddOnScreenDebugMessage(23, 0.f, C, Big, true, FVector2D(3.f, 3.f));
		FString Def = FString::Printf(TEXT("Defence was in %s"), ANSI_TO_TCHAR(fsim::to_string(Call.coverage)));
		if (Call.blitz) Def += TEXT(", robber blitz");
		GEngine->AddOnScreenDebugMessage(24, 0.f, FColor(200, 200, 200), Def);
		break;
	}
	case EStage::Kick:
	case EStage::KickDone:
	{
		const fsim::KickRecord& K = PendingKicks[KickIndex];
		const TCHAR* Kicker = *Names[K.kicking];
		FString What;
		if (K.extra_point) What = FString::Printf(TEXT("EXTRA POINT - %s"), Kicker);
		else if (K.field_goal) What = FString::Printf(TEXT("FIELD GOAL - %s from %d yards"), Kicker, FMath::RoundToInt(float(K.fg_distance)));
		else if (K.setup.type == fsim::KickType::Kickoff) What = FString::Printf(TEXT("KICKOFF - %s kick to %s"), Kicker, *Names[1 - K.kicking]);
		else What = FString::Printf(TEXT("PUNT - %s punt to %s"), Kicker, *Names[1 - K.kicking]);
		GEngine->AddOnScreenDebugMessage(21, 0.f, FColor(250, 199, 117), What, true, FVector2D(1.8f, 1.8f));
		GEngine->AddOnScreenDebugMessage(22, 0.f, FColor(200, 200, 200), TEXT("Hold Y / F: fast-forward    A / Space: skip"));
		if (Stage == EStage::KickDone)
		{
			// The game's own line for it.
			const auto& Log = Game->log();
			const bool bHasLine = K.log_begin < Log.size();
			FString Line = bHasLine ? FString(ANSI_TO_TCHAR(Log[K.log_begin].text.c_str())) : FString();
			const FKickOutcome O = KickOutcome(K); // (F17: from the kick's record, not the line's words)
			const bool bScore = O.bScore, bBad = O.bBad;
			const FColor C = bBad ? FColor(226, 75, 74) : (bScore ? FColor(93, 202, 165) : FColor::White);
			GEngine->AddOnScreenDebugMessage(23, 0.f, C, Line, true, FVector2D(2.2f, 2.2f));
		}
		break;
	}
	case EStage::Over:
	{
		const auto& St = Game->stats();
		GEngine->AddOnScreenDebugMessage(23, 0.f, FColor(250, 199, 117),
			FString::Printf(TEXT("FINAL   %s %d  %s %d"), *Names[0], G.score[0], *Names[1], G.score[1]), true, FVector2D(3.f, 3.f));
		for (int32 t = 0; t < 2; ++t)
		{
			const fsim::TeamStats& T = St[size_t(t)];
			GEngine->AddOnScreenDebugMessage(25 + t, 0.f, FColor::White,
				FString::Printf(TEXT("%s: %d/%d passing, %d yds, %d INT, %d sacks | %d rushes, %d yds | %d first downs, %d/%d on 3rd down"),
					*Names[t], T.completions, T.pass_att, T.pass_yards, T.interceptions, T.sacks, T.rush_att, T.rush_yards, T.first_downs,
					T.third_conv, T.third_att));
		}
		GEngine->AddOnScreenDebugMessage(27, 0.f, FColor(200, 200, 200), bManaged ? TEXT("A / Space: back to the season") : TEXT("Back / R: new game"));
		break;
	}
	}

	// #90 momentum: who it's with, the level's word and a bar (left: the away team, right: home).
	if (Game)
	{
		static const TCHAR* Words[6] = {TEXT("Even"), TEXT("Stirring"), TEXT("Building"), TEXT("Rolling"), TEXT("Surging"), TEXT("On fire")};
		const int32 Lvl = Game->momentum_level();
		const int32 M = FMath::Clamp(int32(FMath::RoundToInt(float(Game->momentum()) / 10.f)), -10, 10);
		FString Bar;
		for (int32 k = -10; k <= 10; ++k) Bar += k == 0 ? TEXT("|") : ((M < 0 && k >= M && k < 0) || (M > 0 && k <= M && k > 0)) ? TEXT("=") : TEXT("-");
		const FString Who = Lvl == 0 ? FString(TEXT("Momentum: even")) : FString::Printf(TEXT("Momentum: %s, %s (%d)"), *Names[Lvl > 0 ? 0 : 1], Words[FMath::Abs(Lvl)], FMath::Abs(Lvl));
		GEngine->AddOnScreenDebugMessage(19, 0.f, Lvl == 0 ? FColor(200, 200, 200) : FColor(255, 214, 120),
			FString::Printf(TEXT("%s   %s [%s] %s"), *Who, *Names[1], *Bar, *Names[0]), true, FVector2D(1.2f, 1.2f));
	}
	// #93 the injury pop-up: the newest injury line in the log, held for 5 s.
	if (Game)
	{
		const auto& Log = Game->log();
		for (; PopupSeen < int32(Log.size()); ++PopupSeen)
		{
			const std::string& T = Log[size_t(PopupSeen)].text;
			if (T.rfind("Injured on the play", 0) == 0 || T.rfind("Aggravated", 0) == 0 || T.find("playing hurt") != std::string::npos ||
				T.find("won't return") != std::string::npos)
			{
				PopupText = UTF8_TO_TCHAR(T.c_str());
				PopupUntil = GetWorld() ? GetWorld()->GetRealTimeSeconds() + 5.0 : 0.0;
			}
		}
		if (!PopupText.IsEmpty() && GetWorld() && GetWorld()->GetRealTimeSeconds() < PopupUntil)
			GEngine->AddOnScreenDebugMessage(18, 0.f, FColor(255, 110, 110), PopupText, true, FVector2D(1.6f, 1.6f));
	}

	// Play-by-play: the last few lines.
	for (int32 i = 0; i < Ticker.Num(); ++i)
	{
		GEngine->AddOnScreenDebugMessage(30 + i, 0.f, FColor(170, 170, 170), Ticker[Ticker.Num() - 1 - i]);
	}
}

void AFootballGameDirector::HandleCapture()
{
	// Menu captures (step 2): the pause menu, or the final (sim the rest), at a set time.
	if (PauseAt >= 0.f && !bPauseOpened && PlayTime >= PauseAt && !Blocked())
	{
		bPauseOpened = true;
		OpenPause();
	}
	if (FinalAt >= 0.f && !bFinalForced && PlayTime >= FinalAt)
	{
		bFinalForced = true;
		SimRest();
	}
	// (With -FootballDefenceBot frames are taken only on the defensive snaps.)
	bool bGifNow = !bDefenceBot || (HumanOnDefense() && (Stage == EStage::PreSnap || Stage == EStage::Live || Stage == EStage::Result));
	if (bOffenseBot) bGifNow = HumanOnOffense() && Stage == EStage::Live; // (the offense bot: your snaps, live)
	if (GifEvery > 0.f) bGifNow = true; // (a strip: every stage, the break and the play clock too)
	if (bGifCarries)
	{
		// While a man carries the ball, then the first second after the whistle (the fall); kicks left out.
		const bool bCarry = Stage == EStage::Live && Play && !Play->over() && Play->contact() != nullptr;
		if (bCarry) GifTail = 0.f;
		else if (Stage == EStage::Result && GifTail >= 0.f && GifTail < 1.f) GifTail += GetWorld()->GetDeltaSeconds();
		else if (Stage != EStage::Result) GifTail = -1.f; // nothing carried this snap: no tail
		bGifNow = bGifNow && (bCarry || (Stage == EStage::Result && GifTail >= 0.f && GifTail < 1.f));
	}
	if (!GifAround.IsEmpty())
	{
		bGifNow = false;
		for (uint64 F : GifAround) bGifNow = bGifNow || (GFrameCounter + 45 >= F && GFrameCounter <= F + 105);
		if (GFrameCounter > FMath::Max(GifAround) + 120) FPlatformMisc::RequestExit(false, TEXT("FootballGif"));
	}
	if (!GifDir.IsEmpty() && PlayTime >= GifStart && bGifNow && (GifEvery <= 0.f || PlayTime >= NextGifAt))
	{
		NextGifAt = PlayTime + GifEvery;
		if (GifFramesTaken < GifFrames)
		{
			FScreenshotRequest::RequestScreenshot(FPaths::Combine(GifDir, FString::Printf(TEXT("frame_%05d.png"), GifFramesTaken)), true, false);
			UE_LOG(LogTemp, Log, TEXT("Football gif frame %d at %llu"), GifFramesTaken, uint64(GFrameCounter));
			++GifFramesTaken;
		}
		else
		{
			FPlatformMisc::RequestExit(false, TEXT("FootballGif"));
		}
	}
	if (ShotPath.IsEmpty()) return;
	if (ShotKicks > 0)
	{
		// Kick checks: one shot into each kick.
		if (bKickShotPending && Stage == EStage::Kick && StageTime >= ShotKickAt)
		{
			bKickShotPending = false;
			++ShotsDone;
			FScreenshotRequest::RequestScreenshot(FPaths::GetBaseFilename(ShotPath, false) + FString::Printf(TEXT("_k%d.png"), ShotsDone), true, false);
			if (ShotsDone >= ShotKicks) ExitAt = PlayTime + 1.f;
		}
		if (ExitAt > 0.f && PlayTime >= ExitAt) FPlatformMisc::RequestExit(false, TEXT("FootballShot"));
		return;
	}
	if (!bShotTaken && PlayTime >= ShotTime)
	{
		FScreenshotRequest::RequestScreenshot(ShotPath, true, false);
		bShotTaken = true;
	}
	else if (bShotTaken && PlayTime >= ShotTime + 1.0f)
	{
		FPlatformMisc::RequestExit(false, TEXT("FootballShot"));
	}
}

// ---------------------------------------------------------------------------------------------
// The HUD, the pause menu, halftime and the final (3D roadmap step 2; FootballUI).

// The video boards' moment for a play (stadium v2 step 3): its word and the side it's for; empty for an ordinary play.
static FString BoardMomentOf(const fsim::PassReport& R, const fsim::GameState& S, int32& Team)
{
	const int32 Off = S.offense, Def = 1 - S.offense;
	const bool bTurnover = (R.fumbled && R.defense_recovered) || R.outcome == fsim::PassOutcome::Interception;
	const bool bCarried = R.outcome == fsim::PassOutcome::Complete || R.outcome == fsim::PassOutcome::Run;
	if (R.touchdown) { Team = bTurnover ? Def : Off; return TEXT("TOUCHDOWN"); }
	if (R.outcome == fsim::PassOutcome::Interception) { Team = Def; return TEXT("INTERCEPTION"); }
	if (R.fumbled && R.defense_recovered) { Team = Def; return TEXT("FUMBLE"); }
	if (R.outcome == fsim::PassOutcome::Sack) { Team = Def; return TEXT("SACK"); }
	if (bCarried && FMath::RoundToInt(float(R.yards)) >= S.distance) { Team = Off; return TEXT("FIRST DOWN"); }
	Team = -1;
	return FString();
}

void AFootballGameDirector::FillHud(FFootballHudState& H)
{
	const fsim::GameState& G = Game->state();
	const bool bKickStage = Stage == EStage::Kick || Stage == EStage::KickDone;
	const fsim::GameState& S = Stage == EStage::Over ? G : SnapState;
	const fsim::GameState& Board = bKickStage ? (Stage == EStage::KickDone && KickIndex + 1 < PendingKicks.Num() ? PendingKicks[KickIndex + 1].before
																			   : (Stage == EStage::KickDone ? G : S))
											  : G;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		H.Abbrev[Side] = Abbrev[Side];
		H.Colour[Side] = TeamColour[Side];
		H.Score[Side] = Board.score[Side];
		H.Timeouts[Side] = G.timeouts[Side];
	}
	H.Possession = bKickStage || Stage == EStage::Over ? -1 : S.offense;
	static const TCHAR* const Periods[] = {TEXT("1ST"), TEXT("2ND"), TEXT("3RD"), TEXT("4TH")};
	const int32 Q = (Stage == EStage::PreSnap || Stage == EStage::Over) ? G.quarter : S.quarter;
	H.Period = Q >= 6 ? FString::Printf(TEXT("OT%d"), Q - 4) : Q == 5 ? FString(TEXT("OT")) : FString(Periods[FMath::Clamp(Q, 1, 4) - 1]);
	if (Stage == EStage::Over) H.Period = TEXT("FINAL");
	const int32 Clock = FMath::Max(0, FMath::CeilToInt(float(Stage == EStage::Live ? S.clock : G.clock)));
	H.Clock = FString::Printf(TEXT("%d:%02d"), Clock / 60, Clock % 60);
	H.bClockRunning = G.clock_running;
	if (!bKickStage && Stage != EStage::Over)
	{
		const int32 Yl = S.yardline;
		const FString ToGo = Yl + S.distance >= 100 ? FString(TEXT("GOAL")) : FString::FromInt(S.distance);
		H.Down = FString::Printf(TEXT("%s & %s"), *Ordinal(S.down).ToUpper(), *ToGo);
		H.Spot = Yl == 50 ? FString(TEXT("50")) : FString::Printf(TEXT("%s %d"), *Abbrev[Yl < 50 ? S.offense : 1 - S.offense], Yl < 50 ? Yl : 100 - Yl);
	}

	H.PlayClock = Stage == EStage::PreSnap && PlayClock >= 0.f ? FMath::CeilToInt(PlayClock) : -1;
	const bool bYours = HumanOnOffense() || HumanOnDefense();
	switch (Stage)
	{
	case EStage::PreSnap:
		if (HumanOnOffense())
		{
			H.Situation = Choice < NumPass() ? FString::Printf(TEXT("YOUR CALL:  %s    QB eyes: %s"), *CallName(Choice), EyesName(Eyes))
											 : FString::Printf(TEXT("YOUR CALL:  %s"), *CallName(Choice));
			H.Prompts = BreakTime < BreakDur ? TEXT("A: hurry to the line    Start: pause") : TEXT("View / Tab: call screen    D-pad: change play    LB: QB eyes    A: snap    Start: pause");
		}
		else if (HumanOnDefense())
		{
			FString DefCall = FString::Printf(TEXT("%s, %s front"), ANSI_TO_TCHAR(fsim::to_string(Call.coverage)), ANSI_TO_TCHAR(fsim::to_string(Call.front)));
			if (Call.blitz) DefCall += TEXT(", robber blitz");
			H.Situation = FString::Printf(TEXT("DEFENCE:  %s    YOU: %s"), *DefCall, *UserJob());
			const FString Delay = SwitchDelay <= 0.f ? FString(TEXT("off")) : FString::Printf(TEXT("%.2f s"), SwitchDelay);
			H.Prompts = FString::Printf(TEXT("B: next defender (hold the stick: that way)    D-pad up/down: switch delay %s    A: set (they snap)    View / Tab: call    Start: pause"), *Delay);
		}
		else
		{
			H.Situation = FString::Printf(TEXT("%s OFFENSE:  %s"), *Abbrev[S.offense], *CallName(Call.run >= 0 ? NumPass() + Call.run : Call.play));
			H.Prompts = TEXT("Hold Y: fast-forward    Start: pause");
		}
		break;
	case EStage::Live:
		if (HumanOnOffense() && Call.run < 0)
			H.Prompts = TEXT("Throw: A/B/X/Y/RB (LT touch, RT lob)    With the ball: R-stick juke / truck   A stiff-arm   B spin   X dive");
		else if (HumanOnOffense())
			H.Prompts = TEXT("R-stick juke / truck    A stiff-arm    B spin    X dive    RT sprint");
		else if (HumanOnDefense())
		{
			const TCHAR* State = Play->user_waiting() ? TEXT("switching...") : (Play->user_live() ? TEXT("yours") : TEXT("on his job - move the stick to take him"));
			H.Situation = FString::Printf(TEXT("YOU: %s (%s)"), *UserJob(), State);
			H.Prompts = TEXT("RT sprint    B switch    X dive    ball in the air: Y pick, X swat, A hit him");
		}
		break;
	case EStage::Result:
	{
		if (StageTime * SimSpeed < ResultDelay) break; // (he's still falling)
		const fsim::PassReport& R = Play->report();
		// Green and red only for good and bad for you (your side's play); neutral white when you're watching.
		const int32 You = bOffenseOnly ? S.offense : HumanTeam;
		const bool bForYou = bYours && !bWatchAI;
		const bool bOffenseIsYou = S.offense == You;
		auto Tone = [&](bool bGoodForOffense) {
			if (!bForYou) return FLinearColor::White;
			return (bGoodForOffense == bOffenseIsYou) ? FootballStyle::Good : FootballStyle::Bad;
		};
		const bool bTurnover = (R.fumbled && R.defense_recovered) || R.outcome == fsim::PassOutcome::Interception;
		if (R.touchdown && !bTurnover) { H.Banner = TEXT("TOUCHDOWN"); H.BannerColour = Tone(true); }
		else if (R.touchdown) { H.Banner = TEXT("DEFENSIVE TOUCHDOWN"); H.BannerColour = Tone(false); }
		else if (R.fumbled && R.defense_recovered) { H.Banner = TEXT("FUMBLE - TURNOVER"); H.BannerColour = Tone(false); }
		else if (R.outcome == fsim::PassOutcome::Interception) { H.Banner = TEXT("INTERCEPTED"); H.BannerColour = Tone(false); }
		else if (R.outcome == fsim::PassOutcome::Sack) { H.Banner = FString::Printf(TEXT("SACK  %+.0f"), float(R.yards)); H.BannerColour = Tone(false); }
		else if (R.outcome == fsim::PassOutcome::Complete || R.outcome == fsim::PassOutcome::Run)
		{
			const int32 Yds = FMath::RoundToInt(float(R.yards));
			H.Banner = Yds == 0 ? FString(TEXT("NO GAIN")) : FString::Printf(TEXT("%+d YARDS"), Yds);
			// the sim's own first down (F16: the rounded gain against the distance said so on 9.5 yards on 3rd and 10, and
			// on a gain a penalty wiped out)
			const fsim::PlayRecord* Rec = SnapPlayRecord();
			if (Rec && Rec->first_down && Rec->counted) { H.Banner = FString::Printf(TEXT("FIRST DOWN  %+d"), Yds); H.BannerColour = Tone(true); }
			else if (Yds < 0) H.BannerColour = Tone(false);
		}
		else if (R.dropped) H.Banner = TEXT("DROPPED");
		else if (R.broken_up) H.Banner = TEXT("BROKEN UP");
		else H.Banner = TEXT("INCOMPLETE");
		FString Def = FString::Printf(TEXT("Defence in %s"), ANSI_TO_TCHAR(fsim::to_string(Call.coverage)));
		if (Call.blitz) Def += TEXT(", robber blitz");
		H.BannerSub = Def;
		H.BoardMoment = BoardMomentOf(R, S, H.BoardTeam);
		break;
	}
	case EStage::Replay:
		H.Banner = TEXT("REPLAY");
		H.bBoardReplay = true;
		if (SnapReport)
		{
			int32 Team = -1;
			H.BoardLine = BoardMomentOf(*SnapReport, S, Team);
			const int32 Yds = FMath::RoundToInt(float(SnapReport->yards));
			if (H.BoardLine.IsEmpty() || H.BoardLine == TEXT("FIRST DOWN")) H.BoardLine = FString::Printf(TEXT("%s  %+d YARDS"), *Abbrev[S.offense], Yds);
			H.BoardTeam = Team >= 0 ? Team : S.offense;
		}
		H.BannerColour = FLinearColor::White;
		H.Prompts = TEXT("A: skip");
		break;
	case EStage::Kick:
	case EStage::KickDone:
	{
		const fsim::KickRecord& K = PendingKicks[KickIndex];
		const FString& Kicker = Abbrev[K.kicking];
		if (K.extra_point) H.Situation = FString::Printf(TEXT("EXTRA POINT - %s"), *Kicker);
		else if (K.field_goal) H.Situation = FString::Printf(TEXT("FIELD GOAL - %s from %d yards"), *Kicker, FMath::RoundToInt(float(K.fg_distance)));
		else if (K.setup.type == fsim::KickType::Kickoff) H.Situation = FString::Printf(TEXT("KICKOFF - %s kick to %s"), *Kicker, *Abbrev[1 - K.kicking]);
		else H.Situation = FString::Printf(TEXT("PUNT - %s punt to %s"), *Kicker, *Abbrev[1 - K.kicking]);
		H.Prompts = TEXT("Hold Y: fast-forward    A: skip    Start: pause");
		if (Stage == EStage::KickDone)
		{
			const auto& Log = Game->log();
			const FString Line = K.log_begin < Log.size() ? FString(UTF8_TO_TCHAR(Log[K.log_begin].text.c_str())) : FString();
			const FKickOutcome O = KickOutcome(K); // the result from the kick's record (F17), the line only shown
			if (!O.Banner.IsEmpty()) H.Banner = O.Banner;
			if (K.field_goal || K.extra_point)
			{
				H.BannerColour = FLinearColor::White;
				if (O.bScore) { H.BoardMoment = K.field_goal ? TEXT("FIELD GOAL") : TEXT("EXTRA POINT"); H.BoardTeam = K.kicking; } // (stadium v2 step 3: the boards)
			}
			else if (K.result == fsim::KickResult::ReturnTD) { H.BoardMoment = TEXT("TOUCHDOWN"); H.BoardTeam = 1 - K.kicking; }
			H.BannerSub = Line;
		}
		break;
	}
	case EStage::Over: break;
	}

	H.Ticker = Ticker;
	if (!PopupText.IsEmpty() && GetWorld() && GetWorld()->GetRealTimeSeconds() < PopupUntil) H.Injury = PopupText;
	{
		// #93 the injury pop-up: the newest injury line in the log, held for 5 s.
		const auto& Log = Game->log();
		for (; PopupSeen < int32(Log.size()); ++PopupSeen)
		{
			const std::string& T = Log[size_t(PopupSeen)].text;
			if (T.rfind("Injured on the play", 0) == 0 || T.rfind("Aggravated", 0) == 0 || T.find("playing hurt") != std::string::npos ||
				T.find("won't return") != std::string::npos)
			{
				PopupText = UTF8_TO_TCHAR(T.c_str());
				PopupUntil = GetWorld() ? GetWorld()->GetRealTimeSeconds() + 5.0 : 0.0;
			}
		}
	}
	static const TCHAR* Words[6] = {TEXT("Even"), TEXT("Stirring"), TEXT("Building"), TEXT("Rolling"), TEXT("Surging"), TEXT("On fire")};
	const int32 Lvl = Game->momentum_level();
	H.Momentum = Lvl;
	H.MomentumWord = Lvl == 0 ? FString(TEXT("MOMENTUM  EVEN")) : FString::Printf(TEXT("MOMENTUM  %s  %s"), *Abbrev[Lvl > 0 ? 0 : 1], Words[FMath::Abs(Lvl)]);
	H.bVisible = Stage != EStage::Over;
}

void AFootballGameDirector::OpenPause()
{
	if (Blocked() || !Game) return;
	FootballUI::Sound(GetWorld(), TEXT("UI_Confirm"));
	FootballUI::PushMenu(GetWorld(), [this](UFootballMenu& M) {
		UFootballMenu* Self = &M;
		TArray<FFootballMenuEntry> E;
		E.Add({NSLOCTEXT("FootballGame", "Resume", "Resume"), [Self]() { Self->DeactivateWidget(); }});
		// A timeout: yours, before the snap.
		const int32 You = bOffenseOnly ? int32(SnapState.offense) : HumanTeam;
		if (!bWatchAI && Stage == EStage::PreSnap)
		{
			FFootballMenuEntry T;
			T.Label = NSLOCTEXT("FootballGame", "Timeout", "Timeout");
			T.Value = [this, You]() { return FText::Format(NSLOCTEXT("FootballGame", "Left", "{0} left"), Game ? Game->state().timeouts[You] : 0); };
			T.OnPress = [this, Self, You]() {
				if (Game && Game->call_timeout(You))
				{
					PullLog();
					FootballUI::Sound(GetWorld(), TEXT("Whistle"));
					Self->DeactivateWidget();
				}
			};
			E.Add(T);
		}
		if (Stage == EStage::PreSnap && ReplayFrames.Num() > 30)
			E.Add({NSLOCTEXT("FootballGame", "Replay", "Instant replay"), [this, Self]() {
					   Self->DeactivateWidget();
					   StartReplay(true);
				   }});
		FFootballMenuEntry Watch;
		Watch.Label = NSLOCTEXT("FootballGame", "Watch", "Watch the AI");
		Watch.OnStep = [this](int32) { bWatchAI = !bWatchAI; };
		Watch.Value = [this]() { return bWatchAI ? NSLOCTEXT("FootballGame", "On", "On") : NSLOCTEXT("FootballGame", "Off", "Off"); };
		E.Add(Watch);
		if (bManaged)
			E.Add({NSLOCTEXT("FootballGame", "SimRest", "Sim the rest"), [this, Self]() {
					   Self->DeactivateWidget();
					   SimRest();
				   }});
		else
			E.Add({NSLOCTEXT("FootballGame", "Restart", "Restart game"), [this, Self]() {
					   Self->DeactivateWidget();
					   NewGame();
				   }});
		E.Add({NSLOCTEXT("FootballGame", "Settings", "Settings"), [this]() { FootballUI::PushSettings(GetWorld()); }});
		if (OnQuitToMenu)
			E.Add({NSLOCTEXT("FootballGame", "QuitMenu", "Quit to menu"), [this]() {
					   TFunction<void()> Quit = OnQuitToMenu;
					   FootballUI::PopAll(GetWorld());
					   Quit(); // (destroys this director)
				   }});
		else if (!bManaged)
			E.Add({NSLOCTEXT("FootballGame", "QuitGame", "Quit game"), [this]() {
					   UKismetSystemLibrary::QuitGame(this, GetWorld()->GetFirstPlayerController(), EQuitPreference::Quit, false);
				   }});
		const fsim::GameState& G = Game->state();
		M.Setup(NSLOCTEXT("FootballGame", "Paused", "PAUSED"),
				FText::FromString(FString::Printf(TEXT("%s %d  -  %s %d"), *Abbrev[1], G.score[1], *Abbrev[0], G.score[0])), MoveTemp(E),
				[Self]() { Self->DeactivateWidget(); }, true);
	});
}

void AFootballGameDirector::ShowSummary(bool bFinal)
{
	if (!Game || !Tracker || FootballUI::DebugHud()) return;
	FFootballSummaryData D;
	const fsim::GameState& G = Game->state();
	D.Title = bFinal ? NSLOCTEXT("FootballGame", "Final", "FINAL") : NSLOCTEXT("FootballGame", "Half", "HALFTIME");
	for (int32 Side = 0; Side < 2; ++Side)
	{
		D.Abbrev[Side] = Abbrev[Side];
		D.Name[Side] = Names[Side];
		D.Colour[Side] = TeamColour[Side];
		D.Score[Side] = G.score[Side];
		for (int32 q = 0; q < 5; ++q) D.Quarters[Side][q] = Tracker->quarters()[Side][q];
	}
	D.bOvertime = G.quarter >= 5;
	const auto& St = Game->stats();
	auto Row = [&](const TCHAR* Label, TFunctionRef<FString(const fsim::TeamStats&)> F) { D.TeamRows.Add(TPair<FString, TPair<FString, FString>>(FString(Label), TPair<FString, FString>(F(St[0]), F(St[1])))); };
	Row(TEXT("First downs"), [](const fsim::TeamStats& T) { return FString::FromInt(T.first_downs); });
	Row(TEXT("Total yards"), [](const fsim::TeamStats& T) { return FString::FromInt(T.pass_yards + T.rush_yards); });
	Row(TEXT("Passing"), [](const fsim::TeamStats& T) { return FString::Printf(TEXT("%d/%d, %d"), T.completions, T.pass_att, T.pass_yards); });
	Row(TEXT("Rushing"), [](const fsim::TeamStats& T) { return FString::Printf(TEXT("%d-%d"), T.rush_att, T.rush_yards); });
	Row(TEXT("Turnovers"), [](const fsim::TeamStats& T) { return FString::FromInt(T.interceptions + T.fumbles_lost); });
	Row(TEXT("3rd down"), [](const fsim::TeamStats& T) { return FString::Printf(TEXT("%d/%d"), T.third_conv, T.third_att); });
	Row(TEXT("Penalties"), [](const fsim::TeamStats& T) { return FString::Printf(TEXT("%d-%d"), T.penalties, T.penalty_yards); });
	Row(TEXT("Possession"), [](const fsim::TeamStats& T) {
		const int32 S = FMath::RoundToInt(float(T.possession_time));
		return FString::Printf(TEXT("%d:%02d"), S / 60, S % 60);
	});
	// The leaders: each team's passer, top rusher and top receiver.
	for (int32 Side = 1; Side >= 0; --Side)
	{
		auto Best = [&](TFunctionRef<int32(const fsim::StatLine&)> F) {
			int32 Who = -1, Most = 0;
			for (int32 p = 0; p < fsim::kPeople; ++p)
				if (F(Game->player_line(Side, p)) > Most) Most = F(Game->player_line(Side, p)), Who = p;
			return Who;
		};
		FString L = FString::Printf(TEXT("%-4s"), *Abbrev[Side]);
		const int32 Qb = Best([](const fsim::StatLine& S) { return S.pass_att; });
		if (Qb >= 0)
		{
			const fsim::StatLine& S = Game->player_line(Side, Qb);
			L += FString::Printf(TEXT("   Pass: %s %d/%d, %d yds%s"), *PlayerName(Side, Qb), S.completions, S.pass_att, S.pass_yards,
								 S.pass_td > 0 ? *FString::Printf(TEXT(", %d TD"), S.pass_td) : TEXT(""));
		}
		const int32 Rb = Best([](const fsim::StatLine& S) { return S.rush_yards > 0 ? S.rush_yards : 0; });
		if (Rb >= 0)
		{
			const fsim::StatLine& S = Game->player_line(Side, Rb);
			L += FString::Printf(TEXT("   Rush: %s %d-%d"), *PlayerName(Side, Rb), S.rush_att, S.rush_yards);
		}
		const int32 Wr = Best([](const fsim::StatLine& S) { return S.rec_yards > 0 ? S.rec_yards : 0; });
		if (Wr >= 0)
		{
			const fsim::StatLine& S = Game->player_line(Side, Wr);
			L += FString::Printf(TEXT("   Rec: %s %d-%d"), *PlayerName(Side, Wr), S.receptions, S.rec_yards);
		}
		D.Leaders.Add(L);
	}
	if (!bFinal)
	{
		D.ButtonText = NSLOCTEXT("FootballGame", "SecondHalf", "Second half");
		D.OnContinue = [this]() { FootballUI::PopAll(GetWorld()); };
	}
	else if (bManaged)
	{
		D.ButtonText = NSLOCTEXT("FootballGame", "BackSeason", "Back to the season");
		D.OnContinue = [this]() {
			if (bDoneSent) return;
			bDoneSent = true;
			FootballUI::PopAll(GetWorld());
			if (OnDone) OnDone(); // the front director takes the game and destroys this actor
		};
	}
	else
	{
		D.ButtonText = OnQuitToMenu ? NSLOCTEXT("FootballGame", "MainMenu", "Main menu") : NSLOCTEXT("FootballGame", "PlayAgain", "Play again");
		D.OnContinue = [this]() {
			FootballUI::PopAll(GetWorld());
			if (OnQuitToMenu)
			{
				TFunction<void()> Quit = OnQuitToMenu;
				Quit(); // (destroys this director)
			}
			else NewGame();
		};
		if (OnQuitToMenu)
		{
			D.SecondButtonText = NSLOCTEXT("FootballGame", "PlayAgain2", "Play again");
			D.OnSecond = [this]() {
				FootballUI::PopAll(GetWorld());
				NewGame();
			};
		}
	}
	FootballUI::Sound(GetWorld(), bFinal ? TEXT("Crowd_Roar") : TEXT("Whistle"));
	FootballUI::PushSummary(GetWorld(), [&D](UFootballSummary& W) { W.Setup(D); });
}

// ---------------------------------------------------------------------------------------------
// Step 3: the pace between plays (rulebook 45).

void AFootballGameDirector::StartBreak()
{
	BreakTime = 0.f;
	bHurry = bSnapQueued = false;
	const bool bClock = FFootballSettings::Get().bPlayClock && !bWatchAI && !FParse::Param(FCommandLine::Get(), TEXT("FootballNoPlayClock"));
	PlayClock = bClock ? 25.f : -1.f;
	// When the AI snaps: hurrying late in a half (behind or level in the fourth), milking when ahead late, else with 9 left.
	const fsim::GameState& S = Game->state();
	const float Ts = float(Game->rules().time_scale());
	const int32 Lead = S.score[S.offense] - S.score[1 - S.offense];
	const bool bLate2 = S.quarter == 2 && S.clock < 120.f * Ts;
	const bool bLate4 = S.quarter >= 4 && S.clock < 120.f * Ts && Lead <= 0;
	if (bLate2 || bLate4) AiSnapAt = 19.f;
	else if (S.quarter >= 4 && Lead > 0 && S.clock < 300.f * Ts) AiSnapAt = 2.f;
	else AiSnapAt = 9.f;
}

bool AFootballGameDirector::AiSnapNow() const
{
	if (bHurry) return true;
	if (PlayClock < 0.f) return StageTime * SimSpeed > BreakDur + 0.4f; // no play clock (watching, or off): the old pace
	return PlayClock <= AiSnapAt;
}

void AFootballGameDirector::RequestSnap()
{
	bSnapQueued = true;
	BreakTime = FMath::Max(BreakTime, BreakDur - 0.35f); // (hurry the last steps)
}

// Where a man breaks from: the offense's huddle 9 yards behind the ball, the defence 6 yards off it - rings round each.
FVector AFootballGameDirector::HuddleSpot(int32 Body) const
{
	const fsim::World& W = Play->world();
	const bool bOff = W.body(fsim::BodyId(Body)).side == fsim::Side::Offense;
	int32 Rank = 0, Count = 0;
	for (int32 j = 0; j < NumBodies; ++j)
	{
		if ((W.body(fsim::BodyId(j)).side == fsim::Side::Offense) != bOff) continue;
		if (j < Body) ++Rank;
		++Count;
	}
	const float Ang = 2.f * PI * float(Rank) / float(FMath::Max(1, Count));
	const float R = bOff ? 230.f : 380.f;
	const FVector C = bOff ? FVector(-9.f * 91.44f, 0.f, 0.f) : FVector(6.f * 91.44f, 0.f, 0.f);
	return C + FVector(FMath::Cos(Ang) * R, FMath::Sin(Ang) * R, 0.f);
}

// The incompletion's bounce: down to the ground if it was still up, then hops of 45% the height and 60% the run, then a
// roll to a stop. (Presentation: the sim's ball is dead where it came down.)
FVector AFootballGameDirector::BounceAt(float T, FRotator& Rot) const
{
	constexpr float G = 980.f;
	FVector H(BounceVel.X, BounceVel.Y, 0.f);
	H *= 0.4f;
	if (H.Size() > 900.f) H = H.GetSafeNormal() * 900.f;
	if (H.Size() < 80.f) H = FVector(120.f, 0.f, 0.f);
	const float Yaw = H.Rotation().Yaw;
	Rot = FRotator(0.f, Yaw, 540.f * (1.f - FMath::Exp(-1.6f * T)) + 25.f);
	FVector P(BounceFrom.X, BounceFrom.Y, 0.f);
	float t = T;
	// Still in the air: fall to the ground first.
	const float Z0 = FMath::Max(0.f, float(BounceFrom.Z) - 9.f);
	if (Z0 > 5.f)
	{
		const float Vz = float(BounceVel.Z);
		const float D = (Vz + FMath::Sqrt(Vz * Vz + 2.f * G * Z0)) / G;
		const FVector Hf(BounceVel.X, BounceVel.Y, 0.f);
		if (t <= D) return P + Hf * t + FVector(0.f, 0.f, Z0 + Vz * t - 0.5f * G * t * t);
		P += Hf * D;
		t -= D;
	}
	float Up = 260.f;
	for (int32 k = 0; k < 4; ++k)
	{
		const float D = 2.f * Up / G;
		if (t <= D) return P + H * t + FVector(0.f, 0.f, Up * t - 0.5f * G * t * t);
		P += H * D;
		t -= D;
		Up *= 0.45f;
		H *= 0.6f;
	}
	const float Roll = FMath::Min(t, 0.8f);
	return P + H * (Roll - 0.5f * Roll * Roll / 0.8f);
}

void AFootballGameDirector::AskFourthDown()
{
	const fsim::GameState& S = Game->state();
	const int32 FgYards = 100 - S.yardline + 17;
	const FString ToGo = S.yardline + S.distance >= 100 ? FString(TEXT("GOAL")) : FString::FromInt(S.distance);
	const FString Spot = S.yardline == 50 ? FString(TEXT("midfield"))
										  : FString::Printf(TEXT("%s %d"), *Abbrev[S.yardline < 50 ? S.offense : 1 - S.offense], S.yardline < 50 ? S.yardline : 100 - S.yardline);
	TWeakObjectPtr<AFootballGameDirector> Self(this);
	auto Pick = [Self](fsim::FourthCall C) {
		if (!Self.IsValid() || !Self->Game) return;
		Self->Game->set_fourth_call(C);
		Self->bFourthAsked = true;
		FootballUI::PopAll(Self->GetWorld());
		Self->NextSnap();
	};
	FootballUI::Sound(GetWorld(), TEXT("Whistle"));
	FootballUI::PushMenu(GetWorld(), [&](UFootballMenu& M) {
		TArray<FFootballMenuEntry> E;
		E.Add({NSLOCTEXT("FootballGame", "GoForIt", "Go for it"), [Pick]() { Pick(fsim::FourthCall::Go); }});
		E.Add({NSLOCTEXT("FootballGame", "Punt", "Punt"), [Pick]() { Pick(fsim::FourthCall::Punt); }});
		FFootballMenuEntry Fg;
		Fg.Label = NSLOCTEXT("FootballGame", "FieldGoal", "Field goal");
		Fg.OnPress = [Pick]() { Pick(fsim::FourthCall::FieldGoal); };
		Fg.Value = [FgYards]() { return FText::FromString(FString::Printf(TEXT("%d yards"), FgYards)); };
		Fg.ValueColour = [FgYards]() { return FgYards <= 45 ? FootballStyle::Good : (FgYards <= 55 ? FootballStyle::Warn : FootballStyle::Bad); };
		E.Add(Fg);
		E.Add({NSLOCTEXT("FootballGame", "CoachCall", "Coach's call"), [Pick]() { Pick(fsim::FourthCall::Auto); }});
		M.Setup(FText::FromString(FString::Printf(TEXT("4TH & %s"), *ToGo)), FText::FromString(FString::Printf(TEXT("At %s - your call"), *Spot)), MoveTemp(E),
				[Pick]() { Pick(fsim::FourthCall::Auto); }, true);
	});
}

// ---------------------------------------------------------------------------------------------
// Step 4: the play-call screen (FootballPlayCall; the cards from FootballCallBook).

FString AFootballGameDirector::CallSituation() const
{
	if (!Game) return FString();
	const fsim::GameState& S = Game->state();
	const FString ToGo = S.yardline + S.distance >= 100 ? FString(TEXT("GOAL")) : FString::FromInt(S.distance);
	const FString Spot = S.yardline == 50 ? FString(TEXT("50")) : FString::Printf(TEXT("%s %d"), *Abbrev[S.yardline < 50 ? S.offense : 1 - S.offense], S.yardline < 50 ? S.yardline : 100 - S.yardline);
	static const TCHAR* const Q[] = {TEXT("1ST"), TEXT("2ND"), TEXT("3RD"), TEXT("4TH")};
	const int32 Clock = FMath::Max(0, FMath::CeilToInt(float(S.clock)));
	FString Line = FString::Printf(TEXT("%s & %s   %s      %s %d:%02d      %s %d  %s %d"), *Ordinal(S.down).ToUpper(), *ToGo, *Spot,
								   S.quarter >= 5 ? TEXT("OT") : Q[FMath::Clamp(S.quarter, 1, 4) - 1], Clock / 60, Clock % 60, *Abbrev[1], S.score[1], *Abbrev[0], S.score[0]);
	if (PlayClock >= 0.f) Line += FString::Printf(TEXT("      PLAY CLOCK :%02d"), FMath::CeilToInt(PlayClock));
	return Line;
}

void AFootballGameDirector::OpenCallScreen()
{
	if (Stage != EStage::PreSnap || bWatchAI || FootballUI::MenuOpen(GetWorld()) || FParse::Param(FCommandLine::Get(), TEXT("FootballNoCallScreen"))) return;
	TWeakObjectPtr<AFootballGameDirector> Self(this);
	auto Situation = [Self]() { return Self.IsValid() ? Self->CallSituation() : FString(); };
	if (HumanOnOffense() && !bOffenseBot)
	{
		FootballUI::PushPlayCall(GetWorld(), [&](UFootballPlayCall& W) {
			W.Setup(FString::Printf(TEXT("%s OFFENSE"), *Abbrev[Game->state().offense]), FootballCallBook::Offense(), FootballCallBook::OffenseFilters(), Choice, Situation,
					[Self](int32 Picked) {
						if (!Self.IsValid() || Self->Stage != EStage::PreSnap) return;
						Self->Choice = Picked;
						// Show the call's formation (the back lines up away from a run's hole); the QB's eyes stay.
						fsim::PassSetup Preview = Self->Call;
						Preview.run = Picked >= Self->NumPass() ? Picked - Self->NumPass() : -1;
						if (Picked < Self->NumPass()) Preview.play = Picked;
						Self->Play = MakeUnique<fsim::PassPlay>(Preview);
						Self->ShowPlay();
					},
					nullptr);
		});
	}
	else if (HumanOnDefense() && !bDefenceBot)
	{
		FootballUI::PushPlayCall(GetWorld(), [&](UFootballPlayCall& W) {
			W.Setup(FString::Printf(TEXT("%s DEFENCE"), *Abbrev[1 - Game->state().offense]), FootballCallBook::Defence(), FootballCallBook::DefenceFilters(),
					FootballCallBook::DefenceChoiceOf(Call.coverage, Call.blitz), Situation,
					[Self](int32 Picked) {
						if (!Self.IsValid() || Self->Stage != EStage::PreSnap || !FootballCallBook::DefenceCalls().IsValidIndex(Picked)) return;
						const FootballCallBook::FDefenceCall& D = FootballCallBook::DefenceCalls()[Picked];
						Self->Call = Self->Game->call_defense(D.Coverage, D.bBlitz);
						Self->Play = MakeUnique<fsim::PassPlay>(Self->Call); // the new shell
						const fsim::World& W2 = Self->Play->world();
						const bool bValid = Self->UserDefender >= 0 && Self->UserDefender < int32(W2.bodies().size()) &&
											W2.body(fsim::BodyId(Self->UserDefender)).side == fsim::Side::Defense;
						if (!bValid) Self->UserDefender = int32(Self->Play->default_user_defender());
						Self->ShowPlay();
					},
					nullptr);
		});
	}
}

// ---------------------------------------------------------------------------------------------
// Step 5: the game's sounds from the play's events (FootballAudio; the cues in data/sounds/cues.json).

void AFootballGameDirector::EventSounds(const std::vector<fsim::PlayEvent>& Events, const fsim::World& W, int32 OffenseTeam)
{
	UFootballAudio* A = UFootballAudio::Get(this);
	if (!A) return;
	for (; EventsHeard < int32(Events.size()); ++EventsHeard)
	{
		const fsim::PlayEvent& E = Events[size_t(EventsHeard)];
		const FVector At = ToUE(E.at, 100.f);
		switch (E.kind)
		{
		case fsim::PlayEventKind::Snap: A->Play(TEXT("Snap"), &At); bPlayTurnover = false; break;
		case fsim::PlayEventKind::Recovery: if (E.value == 1) bPlayTurnover = true; break;
		case fsim::PlayEventKind::Interception: bPlayTurnover = true; [[fallthrough]];
		case fsim::PlayEventKind::Catch:
		case fsim::PlayEventKind::Fielded: A->Play(TEXT("Catch"), &At); break;
		case fsim::PlayEventKind::Kick: A->Play(TEXT("Kick"), &At); break;
		case fsim::PlayEventKind::FirstContact:
		case fsim::PlayEventKind::Tackle:
		case fsim::PlayEventKind::Sack:
		case fsim::PlayEventKind::BrokenTackle:
		case fsim::PlayEventKind::Fumble:
		{
			// Pads, by how hard they met: the two men's closing speed (m/s) over 6.
			float Closing = 4.f;
			if (E.actor != fsim::kNoBody && E.other != fsim::kNoBody && size_t(E.actor) < W.bodies().size() && size_t(E.other) < W.bodies().size())
				Closing = float(fsim::length(W.body(E.actor).vel - W.body(E.other).vel));
			const float Hit = FMath::Clamp(Closing / 6.f, 0.35f, 1.4f);
			const bool bBig = Hit > 1.f || E.kind == fsim::PlayEventKind::Sack || E.kind == fsim::PlayEventKind::Fumble;
			A->Play(bBig ? TEXT("PadsBig") : TEXT("Pads"), &At, bBig ? FMath::Min(Hit, 1.2f) : Hit);
			break;
		}
		case fsim::PlayEventKind::Touchdown:
			A->Play(TEXT("Crowd_Roar"));
			CrowdSwell = 2.f;
		{
			// The scorer's team, from his side in this play (the returners are a kick's offense); else whoever has it.
			int32 Scorer = OffenseTeam ^ (bPlayTurnover ? 1 : 0);
			if (E.actor != fsim::kNoBody && size_t(E.actor) < W.bodies().size())
				Scorer = W.body(E.actor).side == fsim::Side::Offense ? OffenseTeam : 1 - OffenseTeam;
			FanMoment(Scorer, 5.f);
		}
			break;
		case fsim::PlayEventKind::PlayOver:
			if (E.value >= 200) // a gain of 20 yards or more
			{
				A->Play(TEXT("Crowd_Roar"), nullptr, 0.6f);
				CrowdSwell = FMath::Max(CrowdSwell, 1.5f);
				FanMoment(OffenseTeam ^ (bPlayTurnover ? 1 : 0), 3.5f);
			}
			else if (Play)
			{
				// (stadium v2 step 6) Every play gets its reaction: a turnover or a sack sets the defence's fans off (the other
				// side's in dismay); a first down, or a stop on third or fourth down, gets its side's fans up and clapping.
				const fsim::PassReport& R = Play->report();
				const int32 Def = 1 - OffenseTeam;
				const bool bCarried = R.outcome == fsim::PassOutcome::Complete || R.outcome == fsim::PassOutcome::Run;
				if (bPlayTurnover) FanMoment(Def, 4.f);
				else if (R.outcome == fsim::PassOutcome::Sack) FanMoment(Def, 3.f);
				else if (bCarried && FMath::RoundToInt(float(R.yards)) >= SnapState.distance) { FanIntoSide = OffenseTeam; FanIntoHold = 2.5f; }
				else if (SnapState.down >= 3) { FanIntoSide = Def; FanIntoHold = 2.5f; }
			}
			break;
		default: break;
		}
	}
}

// The crowd: the home fans loud when their defence is on the field on third down and hushed for their own offense's
// snap; momentum (#90) toward the home side lifts them, toward the visitors quiets them; a swell after a big play.
void AFootballGameDirector::CrowdTick(float DeltaSeconds)
{
	UFootballAudio* A = UFootballAudio::Get(this);
	if (!Game) return; // (no audio, -nosound: the fans still react - v2 step 6 fix)
	CrowdSwell = FMath::Max(0.f, CrowdSwell - DeltaSeconds * 0.35f);
	float Level = 1.f + 0.06f * float(Game->momentum_level());
	const fsim::GameState& S = Game->state();
	if (Stage == EStage::PreSnap && S.down == 3) Level = S.offense == 1 ? 1.6f : 0.55f;
	if (A)
	{
		A->SetCrowd(FMath::Max(Level, CrowdSwell) * Ground.Loud); // (step 6: how loud the ground is)
		A->Tick(DeltaSeconds);
	}

	// The fans (step 4): each side's mood. A big moment holds for a few seconds (the cheering side wild, the other in
	// dismay); otherwise on third down before the snap the defence's fans are into it (up and clapping), and a side with
	// momentum (3 or more its way) is into it; else calm.
	using FootballCrowd::EMood;
	EMood Mood[2] = {EMood::Calm, EMood::Calm};
	const int32 Mo = Game->momentum_level();
	if (Mo >= 3) Mood[0] = EMood::Into;
	if (Mo <= -3) Mood[1] = EMood::Into;
	if (Stage == EStage::PreSnap && S.down == 3) Mood[1 - S.offense] = EMood::Into;
	FanIntoHold = FMath::Max(0.f, FanIntoHold - DeltaSeconds);
	if (FanIntoHold > 0.f && FanIntoSide >= 0 && int32(Mood[FanIntoSide]) < int32(EMood::Into)) Mood[FanIntoSide] = EMood::Into;
	FanHold = FMath::Max(0.f, FanHold - DeltaSeconds);
	if (FanHold > 0.f && FanCheering >= 0)
	{
		Mood[FanCheering] = EMood::Wild;
		Mood[1 - FanCheering] = EMood::Dismay;
	}
	// Review: -FootballCrowdMood=H,A forces both sides' moods (-1 dismay, 0 calm, 1 into it, 2 wild); cycling through all
	// four every 4 s with -FootballCrowdMood=cycle.
	static const FString Forced = [] { FString V; FParse::Value(FCommandLine::Get(), TEXT("FootballCrowdMood="), V, false); return V; }(); // (false: past the comma - v2 step 6 fix)
	if (Forced == TEXT("cycle"))
	{
		const int32 K = int32(GetWorld()->GetTimeSeconds() / 4.f) % 4;
		Mood[0] = EMood(K == 3 ? -1 : K);
		Mood[1] = EMood(K == 3 ? 2 : K == 2 ? -1 : K);
	}
	else if (!Forced.IsEmpty())
	{
		FString L, R;
		if (Forced.Split(TEXT(","), &L, &R))
		{
			Mood[0] = EMood(FMath::Clamp(FCString::Atoi(*L), -1, 2));
			Mood[1] = EMood(FMath::Clamp(FCString::Atoi(*R), -1, 2));
		}
	}
	FootballCrowd::SetMood(GetWorld(), Mood[0], Mood[1]);

	// (stadium v2 step 6) A blowout empties the losing side's seats: from 17 points down, more the bigger the margin (half of
	// them gone at 31) and the later it is (a fifth through the third quarter, then from a third to all of that by the end);
	// visiting fans, who travelled, leave at 0.6 of the rate. -FootballCrowdLeave=H,A forces the shares.
	{
		const float Qs = FMath::Max(1.f, float(Game->rules().quarter_seconds));
		const float Through = 1.f - FMath::Clamp(float(S.clock) / Qs, 0.f, 1.f);
		const float When = S.quarter >= 4 ? 0.35f + 0.65f * Through : S.quarter == 3 ? 0.2f * Through : 0.f;
		const int32 Margin = S.score[0] - S.score[1];
		const float Share = 0.5f * FMath::Clamp((FMath::Abs(Margin) - 17.f) / 14.f, 0.f, 1.f) * When;
		float Leave[2] = {Margin < 0 ? Share : 0.f, Margin > 0 ? Share * 0.6f : 0.f};
		static const FString ForcedLeave = [] { FString V; FParse::Value(FCommandLine::Get(), TEXT("FootballCrowdLeave="), V, false); return V; }(); // (false: past the comma)
		FString Lh, La;
		if (ForcedLeave.Split(TEXT(","), &Lh, &La)) { Leave[0] = FCString::Atof(*Lh); Leave[1] = FCString::Atof(*La); }
		FootballCrowd::SetLeave(GetWorld(), Leave[0], Leave[1]);
	}
	// The phones' flashes at night: a trickle, a burst on a big moment.
	{
		const FootballLighting::EPreset Pre = FootballLighting::Preset();
		const bool bDark = Pre == FootballLighting::EPreset::Night || Pre == FootballLighting::EPreset::Dusk || Pre == FootballLighting::EPreset::Indoor;
		FootballCrowd::SetFlash(GetWorld(), bDark ? (FanHold > 0.f ? 1.f : 0.15f) : 0.f);
	}
}

void AFootballGameDirector::FanMoment(int32 CheeringSide, float Seconds)
{
	FanCheering = CheeringSide;
	FanHold = FMath::Max(FanHold, Seconds);
	if (Game)
		UE_LOG(LogTemp, Log, TEXT("Football fans: %s cheering for %.1f s (score home %d, away %d)"), CheeringSide == 0 ? TEXT("home") : TEXT("away"),
			Seconds, Game->state().score[0], Game->state().score[1]);
}

// ---------------------------------------------------------------------------------------------
// Step 6: presentation - the uniforms, the instant replay.

// Jersey v2 step 3: who wears a play's body slot (the sim's starters by place; fsim::kPerson*): the name on his back.
// Substitutes and the special-teams units aren't tracked here: a kick's bodies wear no name.
static int32 PersonForBody(int32 Body)
{
	if (Body == 0) return fsim::kPersonQB;
	if (Body >= 1 && Body <= 5) return fsim::kPersonReceiver + (Body - 1);
	if (Body >= 6 && Body <= 12) return fsim::kPersonDefender + (Body - 6);
	if (Body >= 13 && Body <= 17) return fsim::kPersonLine + (Body - 13);
	if (Body >= 18 && Body <= 21) return fsim::kPersonRush + (Body - 18);
	return -1;
}

void AFootballGameDirector::Dress(AFootballPlayerVisual* V, int32 Side, int32 Number, int32 Body, bool bKick) const
{
	V->SetTeam(Side == 0);
	// Home in its colour, the road side in white (uniform-plan.md 2026-12-07): on whites the team's primary is the trim
	// (pants, stripes, numbers), else its secondary. The helmet is the team's own either way: shell primary, facemask
	// secondary, its logo on the sides.
	const FFootballTeamInfo& T = TeamInfo[Side];
	// Jersey v2 step 4: the team's set from data/uniforms when it has a file (FootballUniforms::Pick).
	// (jersey v2 step 6) His dirt stays with him (side and number) when the body is handed to someone else next snap.
	if (V->DirtKey >= 0) DirtBy.Add(V->DirtKey, V->Dirt);
	V->DirtKey = Side * 1000 + Number;
	V->Dirt = DirtBy.FindRef(V->DirtKey);
	FUniformKit Kits[2];
	FootballUniforms::Pick(TeamInfo[0], TeamInfo[1], Seed, Kits[0], Kits[1]);
	const FUniformKit& K = Kits[Side];
	const int32 Person = bKick ? -1 : PersonForBody(Body);
	const FString Name = Person >= 0 ? PlayerName(Side, Person) : FString();
	if (K.bValid && !FParse::Param(FCommandLine::Get(), TEXT("FootballJerseyV1")))
	{
		V->SetUniform(K.Jersey, K.Pants, Number, K.Shell, K.HelmetStripe, K.bLogo ? T.Logo : -1);
		V->SetKit(K, T.Logo);
		V->SetGear(V->DirtKey, K);
		V->SetLettering(K.Font, K.Outline, K.Outline, K.bOutline ? 1 : 0, Name, FLinearColor(K.Nameplate.R, K.Nameplate.G, K.Nameplate.B, K.bNameplate ? 1.f : 0.f));
		return;
	}
	V->SetKit(FUniformKit(), -1);
	V->SetGear(V->DirtKey, FUniformKit());
	const FLinearColor Jersey = FootballTeams::UniformJersey(T, TeamInfo[1 - Side], Side == 1);
	const bool bWhites = !Jersey.Equals(T.Primary, 0.01f);
	V->SetUniform(Jersey, bWhites ? T.Primary : T.Secondary, Number, T.Primary, T.Secondary, T.Logo);
	// The lettering (step 3; step 4 reads each team's from data/uniforms): the numbers outlined in the other team colour
	// on whites, else white on a dark jersey and near black on a light one; the player's name on his back.
	const FLinearColor Outline = bWhites ? T.Secondary : Jersey.GetLuminance() < 0.35f ? FootballTeams::RoadWhite : FLinearColor(0.02f, 0.02f, 0.03f);
	V->SetLettering(0, Outline, Outline, 1, Name, FLinearColor(0.f, 0.f, 0.f, 0.f));
}

bool AFootballGameDirector::BigPlay() const
{
	static const bool bNoReplay = FParse::Param(FCommandLine::Get(), TEXT("FootballNoReplay"));
	if (!SnapReport || bNoReplay) return false;
	const fsim::PassReport& R = *SnapReport;
	const bool bTurnover = (R.fumbled && R.defense_recovered) || R.outcome == fsim::PassOutcome::Interception;
	const bool bCarried = R.outcome == fsim::PassOutcome::Complete || R.outcome == fsim::PassOutcome::Run;
	return R.touchdown || bTurnover || (bCarried && R.yards >= fsim::Scalar(20));
}

// The last live play again, slower, from the broadcast angle: after a big play (from the result) or from the pause
// menu before the next snap (the field put back where that play was, then back to this snap).
void AFootballGameDirector::StartReplay(bool bFromPause)
{
	if (ReplayFrames.Num() < 2)
	{
		if (!bFromPause) NextSnap();
		return;
	}
	bReplayShown = true;
	bReplayFromPause = bFromPause;
	if (bFromPause)
	{
		SavedFrames = {Prev, Curr};
		SavedSnapState = SnapState;
		SnapState = ReplaySnap;
		BuildField();
		for (int32 i = 0; i < NumBodies; ++i)
		{
			const bool bOffenseBody = i < 6 || (i >= 13 && i < 18);
			Dress(Visuals[i], bOffenseBody == (ReplaySnap.offense == 0) ? 0 : 1, JerseyNumber(i, false), i);
		}
	}
	ReplayT = 0.f;
	ReplayAlpha = 0.f;
	Prev = ReplayFrames[0];
	Curr = ReplayFrames[1];
	Stage = EStage::Replay;
	StageTime = 0.f;
	UE_LOG(LogTemp, Log, TEXT("Replay: %d frames (%.1f s of play)%s"), ReplayFrames.Num(), ReplayFrames.Num() * float(fsim::kTickDt),
		   bFromPause ? TEXT(", from the pause menu") : TEXT(""));
}

void AFootballGameDirector::TickReplay(float DeltaSeconds, APlayerController* PC)
{
	static constexpr float Rate = 0.7f; // a little slower than the play
	ReplayT += DeltaSeconds * Rate;
	const float F = ReplayT / float(fsim::kTickDt);
	const int32 K = FMath::FloorToInt(F);
	const bool bSkip = StageTime > 0.25f && Pressed(PC, EKeys::Gamepad_FaceButton_Bottom, EKeys::SpaceBar);
	if (bSkip || K + 1 >= ReplayFrames.Num())
	{
		Prev = Curr = ReplayFrames.Last();
		if (bReplayFromPause)
		{
			SnapState = SavedSnapState;
			BuildField();
			ShowPlay(); // (this snap's sides and numbers again)
			Prev = SavedFrames[0];
			Curr = SavedFrames[1];
			Stage = EStage::PreSnap;
			StageTime = 0.f;
		}
		else NextSnap();
		return;
	}
	Prev = ReplayFrames[K];
	Curr = ReplayFrames[K + 1];
	ReplayAlpha = F - float(K);
}
