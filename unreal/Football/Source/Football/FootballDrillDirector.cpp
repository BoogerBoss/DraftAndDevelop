#include "FootballDrillDirector.h"

#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

#include "Football.h"
#include "FootballField.h"
#include "footballsim/drill.h"
#include "footballsim/physics.h"

namespace
{
using FootballField::ToUE;
using FootballField::YawOf;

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
}

AFootballDrillDirector::AFootballDrillDirector()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

AFootballDrillDirector::~AFootballDrillDirector() = default;

void AFootballDrillDirector::BeginPlay()
{
	Super::BeginPlay();

	if (FParse::Param(FCommandLine::Get(), TEXT("FootballWatch"))) bWatchAI = true;
	FParse::Value(FCommandLine::Get(), TEXT("FootballShot="), ShotPath);
	FParse::Value(FCommandLine::Get(), TEXT("FootballShotTime="), ShotTime);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifDir="), GifDir);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifFrames="), GifFrames);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifStart="), GifStart);

	FootballField::Spawn(GetWorld(), -20, 15, true);

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	BlockerVisual = GetWorld()->SpawnActor<AFootballPlayerVisual>(Params);
	RusherVisual = GetWorld()->SpawnActor<AFootballPlayerVisual>(Params);
	BlockerVisual->SetTeam(true);
	RusherVisual->SetTeam(false);

	// Behind the quarterback, high, looking up the field toward the edge rush.
	Camera = GetWorld()->SpawnActor<ACameraActor>(FVector(-1500.f, 260.f, 560.f), FRotator(-22.f, 4.f, 0.f), Params);
	Camera->GetCameraComponent()->SetFieldOfView(58.f);
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->SetViewTarget(Camera);
	}

	NewRep();
}

void AFootballDrillDirector::NewRep()
{
	fsim::DrillSetup S;
	S.blocker = fsim::LinemanRatings::tackle(BlockerRating);
	S.rusher = fsim::LinemanRatings::edge_rusher(RusherRating);
	S.seed = uint64(Seed) * 1000003ull + uint64(Rep);
	Drill = MakeUnique<fsim::PassRushDrill>(S);
	Curr = Capture();
	Prev = Curr;
	Accumulator = 0.0;
	OverTime = 0.f;
}

AFootballDrillDirector::FSnapshot AFootballDrillDirector::Capture() const
{
	FSnapshot S;
	const fsim::World& W = Drill->world();
	const fsim::BodyId Ids[2] = {Drill->blocker(), Drill->rusher()};
	for (int32 i = 0; i < 2; ++i)
	{
		const fsim::Body& B = W.body(Ids[i]);
		FFootballBodyPose& P = S.Body[i];
		P.Location = ToUE(B.pos);
		P.Yaw = YawOf(B.facing);
		P.Velocity = ToUE(B.is_down() ? B.fall_vel : B.vel); // down: the way he fell (the hit's momentum)
		P.Drive = ToUE(B.drive_force);
		P.MaxDrive = float(fsim::max_drive_force(B));
		P.Stability = float(B.stability);
		P.Posture = uint8(B.posture);
	}
	S.bLinked = Drill->engaged();
	return S;
}

bool AFootballDrillDirector::KeyPressed(APlayerController* PC, const FKey& Key) const
{
	return PC && PC->WasInputKeyJustPressed(Key);
}

void AFootballDrillDirector::StepSim(APlayerController* PC)
{
	const int32 MovesBefore = Drill->report().moves;
	const fsim::Counter CounterBefore = Drill->active_counter();
	const bool bHandsOutBefore = Drill->blocker_hands_out();

	if (bWatchAI || !PC)
	{
		Drill->step(nullptr);
	}
	else
	{
		// The camera looks up the field (+x): stick up = downfield, stick right = sim -y.
		float SX = PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftX);
		float SY = PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftY);
		if (PC->IsInputKeyDown(EKeys::D)) SX += 1.f;
		if (PC->IsInputKeyDown(EKeys::A)) SX -= 1.f;
		if (PC->IsInputKeyDown(EKeys::W)) SY += 1.f;
		if (PC->IsInputKeyDown(EKeys::S)) SY -= 1.f;
		uint16 Buttons = fsim::kButtonNone;
		if (PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis) > 0.1f || PC->IsInputKeyDown(EKeys::LeftShift)) Buttons |= fsim::kButtonSprint;
		if (PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom) || PC->IsInputKeyDown(EKeys::J)) Buttons |= fsim::kButtonPrimary;
		if (PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Right) || PC->IsInputKeyDown(EKeys::K)) Buttons |= fsim::kButtonSecondary;
		if (PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Left) || PC->IsInputKeyDown(EKeys::L)) Buttons |= fsim::kButtonTertiary;
		fsim::Vec2 Stick(SY, -SX);
		if (fsim::length(Stick) < 0.15) Stick = {};
		const fsim::Input In = fsim::Input::from_stick(Stick, Buttons);
		Drill->step(&In);
	}

	Prev = Curr;
	Curr = Capture();

	// Jolts: a punch landing on the rusher, a move hitting the blocker.
	const fsim::Vec2 BtoR = fsim::normalized_or(Drill->world().body(Drill->rusher()).pos - Drill->world().body(Drill->blocker()).pos, {1, 0});
	if (!bHandsOutBefore && Drill->blocker_hands_out()) RusherVisual->Jolt(ToUE(BtoR) * 1.0f);
	if (Drill->report().moves > MovesBefore) BlockerVisual->Jolt(ToUE(BtoR) * -0.7f);
	if (CounterBefore == fsim::Counter::None && Drill->active_counter() != fsim::Counter::None) RusherVisual->Jolt(ToUE(BtoR) * 0.7f);
}

void AFootballDrillDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Drill) return;
	PlayTime += DeltaSeconds;

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (KeyPressed(PC, EKeys::Gamepad_FaceButton_Top) || KeyPressed(PC, EKeys::T)) bWatchAI = !bWatchAI;
	if (KeyPressed(PC, EKeys::Gamepad_Special_Left) || KeyPressed(PC, EKeys::R))
	{
		Rep = 0;
		RusherWins = BlockerWins = 0;
		NewRep();
	}

	if (Drill->over())
	{
		OverTime += DeltaSeconds;
		if (OverTime > 2.0f)
		{
			++Rep;
			NewRep();
		}
	}
	else
	{
		Accumulator += DeltaSeconds;
		Accumulator = FMath::Min(Accumulator, 0.25);
		while (Accumulator >= fsim::kTickDt && !Drill->over())
		{
			StepSim(PC);
			Accumulator -= fsim::kTickDt;
			if (Drill->over()) (fsim::rusher_won(Drill->report().outcome) ? RusherWins : BlockerWins)++;
		}
	}

	const float Alpha = float(FMath::Clamp(Accumulator / fsim::kTickDt, 0.0, 1.0));
	BlockerVisual->ApplyPose(Lerp(Prev.Body[0], Curr.Body[0], Alpha), DeltaSeconds);
	RusherVisual->ApplyPose(Lerp(Prev.Body[1], Curr.Body[1], Alpha), DeltaSeconds);
	if (Curr.bLinked)
	{
		BlockerVisual->ReachFor(RusherVisual, DeltaSeconds);
		RusherVisual->ReachFor(BlockerVisual, DeltaSeconds);
	}

	ShowHud();

	if (!GifDir.IsEmpty() && PlayTime >= GifStart)
	{
		if (GifFramesTaken < GifFrames)
		{
			FScreenshotRequest::RequestScreenshot(FPaths::Combine(GifDir, FString::Printf(TEXT("frame_%04d.png"), GifFramesTaken)), true, false);
			++GifFramesTaken;
		}
		else
		{
			FPlatformMisc::RequestExit(false, TEXT("FootballGif"));
		}
	}

	if (!ShotPath.IsEmpty())
	{
		if (!bShotTaken && PlayTime >= ShotTime)
		{
			FScreenshotRequest::RequestScreenshot(ShotPath, false, false);
			bShotTaken = true;
		}
		else if (bShotTaken && PlayTime >= ShotTime + 1.0f)
		{
			FPlatformMisc::RequestExit(false, TEXT("FootballShot"));
		}
	}
}

void AFootballDrillDirector::ShowHud() const
{
	if (!GEngine) return;
	const fsim::DrillReport& R = Drill->report();
	const FColor Gold(250, 199, 117);
	GEngine->AddOnScreenDebugMessage(1, 0.f, Gold,
		FString::Printf(TEXT("PASS RUSH DRILL   rep %d   rusher %d - %d blocker   %s"), Rep + 1, RusherWins, BlockerWins,
			bWatchAI ? TEXT("[watching AI vs AI - Y/T to play]") : TEXT("[you rush - Y/T to watch]")));
	GEngine->AddOnScreenDebugMessage(2, 0.f, FColor::White,
		TEXT("Stick move   RT sprint   A bull rush (RT+A long arm)   B swim (stick inside = inside)   X spin   Back restart"));

	FString Line;
	if (Drill->over())
	{
		Line = FString::Printf(TEXT("%s: %s%s%s"), fsim::rusher_won(R.outcome) ? TEXT("RUSHER WINS") : TEXT("BLOCKER WINS"),
			ANSI_TO_TCHAR(fsim::to_string(R.outcome)), R.winning_move != fsim::RushMove::None ? TEXT(" - ") : TEXT(""),
			R.winning_move != fsim::RushMove::None ? ANSI_TO_TCHAR(fsim::to_string(R.winning_move)) : TEXT(""));
	}
	else
	{
		Line = FString::Printf(TEXT("t = %.2f s"), float(Drill->world().time()));
		if (Drill->move().move != fsim::RushMove::None) Line += FString::Printf(TEXT("   move: %s"), ANSI_TO_TCHAR(fsim::to_string(Drill->move().move)));
		if (Drill->active_counter() != fsim::Counter::None) Line += FString::Printf(TEXT("   counter: %s"), ANSI_TO_TCHAR(fsim::to_string(Drill->active_counter())));
		if (Drill->engaged() && Drill->blocker_hands_out()) Line += TEXT("   HANDS OUT - swim now!");
		if (Drill->engaged() && Drill->blocker_lean() > 0.6) Line += TEXT("   HE'S LEANING - spin!");
	}
	GEngine->AddOnScreenDebugMessage(3, 0.f, FColor::Green, Line);
}
