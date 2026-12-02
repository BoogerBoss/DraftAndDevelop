#include "FootballTackleDirector.h"

#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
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
#include "FootballMoveCue.h"
#include "footballsim/physics.h"

using FootballField::ToUE;
using FootballField::YawOf;

namespace
{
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

// Reps that put people in contact: head-on and angle layouts, one to three tacklers.
struct FRepPlan
{
	fsim::TackleLayout Layout;
	int32 Tacklers;
};
const FRepPlan Plans[] = {{fsim::TackleLayout::HeadOn, 1}, {fsim::TackleLayout::HeadOn, 2}, {fsim::TackleLayout::Angle, 2},
						  {fsim::TackleLayout::HeadOn, 3}, {fsim::TackleLayout::Angle, 3}, {fsim::TackleLayout::Pursuit, 3}};
}

AFootballTackleDirector::AFootballTackleDirector()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ball"));
	BallMesh->SetupAttachment(RootComponent);
	BallMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BallMesh->SetRelativeScale3D(FVector(0.28f, 0.18f, 0.18f));
}

void AFootballTackleDirector::BeginPlay()
{
	Super::BeginPlay();
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballWatch"))) bWatchAI = true;
	FParse::Value(FCommandLine::Get(), TEXT("FootballSlowMo="), SlowMo);
	SlowMo = FMath::Clamp(SlowMo, 0.05f, 1.f);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifDir="), GifDir);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifFrames="), GifFrames);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifStart="), GifStart);
	// Animation step 3 review: -FootballTacklersLow - every tackler goes low (willingness 10), so the carrier's jukes
	// are hurdles; -FootballElusive - the carrier avoids contact (seeks contact 10): more jukes.
	bTacklersLow = FParse::Param(FCommandLine::Get(), TEXT("FootballTacklersLow"));
	bElusive = FParse::Param(FCommandLine::Get(), TEXT("FootballElusive"));

	FootballField::Spawn(GetWorld(), -10, 45, false);
	if (UStaticMesh* Sphere = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")))
	{
		BallMesh->SetStaticMesh(Sphere);
		BallMesh->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(0.32f, 0.13f, 0.04f)));
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	for (int32 i = 0; i < MaxBodies; ++i)
	{
		AFootballPlayerVisual* V = GetWorld()->SpawnActor<AFootballPlayerVisual>(Params);
		V->SetTeam(i == 0);
		V->SetBodyScale(1.0f);
		Visuals.Add(V);
	}
	Camera = GetWorld()->SpawnActor<ACameraActor>(FVector(0, 900.f, 300.f), FRotator(-12.f, -90.f, 0.f), Params);
	Camera->GetCameraComponent()->SetFieldOfView(60.f);
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) PC->SetViewTarget(Camera);

	NewRep();
	CameraFocus = Curr.Body[0].Location;
}

void AFootballTackleDirector::NewRep()
{
	const FRepPlan& P = Plans[Rep % UE_ARRAY_COUNT(Plans)];
	fsim::TackleDrillSetup S;
	S.layout = P.Layout;
	S.tacklers.assign(size_t(P.Tacklers), fsim::TacklerRatings{});
	if (bTacklersLow)
		for (fsim::TacklerRatings& T : S.tacklers) T.willingness = 10;
	if (bElusive) S.carrier.seeks_contact = 10;
	S.seed = uint64(Seed) * 1000003ull + uint64(Rep);
	Drill = MakeUnique<fsim::TackleDrill>(S);
	NumBodies = 1 + P.Tacklers;
	for (int32 i = 0; i < MaxBodies; ++i) Visuals[i]->SetActorHiddenInGame(i >= NumBodies);
	Curr = Capture();
	Prev = Curr;
	Accumulator = 0.0;
	OverTime = 0.f;
	LookAhead.Reset();
	bHeldHuman = false;
}

AFootballTackleDirector::FSnapshot AFootballTackleDirector::Capture() const
{
	FSnapshot S;
	const fsim::World& W = Drill->world();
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
	}
	FootballMoveCue::FillContact(W, Drill->contact().carrier(), false, S.Body, NumBodies); // animation step 3
	return S;
}

void AFootballTackleDirector::StepSim(APlayerController* PC)
{
	if (bWatchAI || !PC)
	{
		bHeldHuman = false;
		Drill->step(nullptr);
	}
	else
	{
		// Side-on camera: stick right = downfield (+x), stick up = toward the far side (+y).
		float SX = PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftX);
		float SY = PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftY);
		if (PC->IsInputKeyDown(EKeys::D)) SX += 1.f;
		if (PC->IsInputKeyDown(EKeys::A)) SX -= 1.f;
		if (PC->IsInputKeyDown(EKeys::W)) SY += 1.f;
		if (PC->IsInputKeyDown(EKeys::S)) SY -= 1.f;
		// Jog unless RT (Shift) is held.
		uint16 Buttons = fsim::kButtonNone;
		if (PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis) > 0.1f || PC->IsInputKeyDown(EKeys::LeftShift)) Buttons |= fsim::kButtonSprint;
		const FKey Pads[5] = {EKeys::Gamepad_FaceButton_Bottom, EKeys::Gamepad_FaceButton_Right, EKeys::Gamepad_FaceButton_Left,
							  EKeys::Gamepad_FaceButton_Top, EKeys::Gamepad_RightShoulder};
		const FKey Keys[5] = {EKeys::J, EKeys::K, EKeys::L, EKeys::U, EKeys::I};
		for (int32 i = 0; i < 5; ++i)
		{
			if (PC->IsInputKeyDown(Pads[i]) || PC->IsInputKeyDown(Keys[i])) Buttons |= fsim::kReceiverButtons[i];
		}
		// Right stick left / right jukes to the runner's left / right, up trucks (keyboard Z / C, V).
		Buttons |= fsim::carrier_gestures(PC->GetInputAnalogKeyState(EKeys::Gamepad_RightX), PC->GetInputAnalogKeyState(EKeys::Gamepad_RightY));
		if (PC->IsInputKeyDown(EKeys::Z)) Buttons |= fsim::kButtonJukeLeft;
		if (PC->IsInputKeyDown(EKeys::C)) Buttons |= fsim::kButtonJukeRight;
		if (PC->IsInputKeyDown(EKeys::V)) Buttons |= fsim::kButtonTruck;
		fsim::Vec2 Stick(SX, SY);
		if (fsim::length(Stick) < 0.15) Stick = {};
		const fsim::Input In = fsim::Input::from_stick(Stick, Buttons);
		HeldInput = In;
		bHeldHuman = true;
		Drill->step(&In);
	}
	Prev = Curr;
	Curr = Capture();
}

void AFootballTackleDirector::Tick(float RealDelta)
{
	Super::Tick(RealDelta);
	if (!Drill) return;
	const float DeltaSeconds = RealDelta * SlowMo;
	PlayTime += RealDelta;

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC && (PC->WasInputKeyJustPressed(EKeys::Gamepad_Special_Right) || PC->WasInputKeyJustPressed(EKeys::T))) bWatchAI = !bWatchAI;
	if (PC && (PC->WasInputKeyJustPressed(EKeys::Gamepad_Special_Left) || PC->WasInputKeyJustPressed(EKeys::R)))
	{
		Rep = 0;
		NewRep();
	}

	if (Drill->over())
	{
		OverTime += DeltaSeconds;
		if (OverTime > 1.6f)
		{
			++Rep;
			NewRep();
		}
	}
	else
	{
		Accumulator = FMath::Min(Accumulator + DeltaSeconds, 0.25);
		while (Accumulator >= fsim::kTickDt && !Drill->over())
		{
			StepSim(PC);
			Accumulator -= fsim::kTickDt;
		}
	}

	const float Alpha = Drill->over() ? 1.f : float(FMath::Clamp(Accumulator / fsim::kTickDt, 0.0, 1.0));
	for (int32 i = 0; i < NumBodies; ++i) Visuals[i]->ApplyPose(Lerp(Prev.Body[i], Curr.Body[i], Alpha), DeltaSeconds);
	FootballMoveCue::Show(&Drill->contact(), Drill->world(), Visuals, NumBodies, DeltaSeconds); // the carrier's juke, spin, stiff-arm...
	const bool bLooked = !Drill->over();
	if (bLooked) LookAhead.Predict(*Drill, bHeldHuman ? &HeldInput : nullptr, NumBodies);
	FootballMoveCue::Shoves(Drill->world(), Visuals, NumBodies, &Drill->contact(), bLooked ? &LookAhead.Down() : nullptr); // animation step 3
	for (const fsim::Link& L : Drill->world().links())
	{
		const int32 Grabber = L.a == 0 ? int32(L.b) : int32(L.a);
		if (Grabber < NumBodies) Visuals[Grabber]->ReachFor(Visuals[0], DeltaSeconds);
	}
	BallMesh->SetWorldLocationAndRotation(Visuals[0]->GetHandLocation() + Visuals[0]->GetActorForwardVector() * 8.f, Visuals[0]->GetActorRotation());

	UpdateCamera(RealDelta);
	ShowHud();
	HandleCapture(RealDelta);
}

// Low, from the near sideline, a little behind the carrier: the contact reads side-on.
void AFootballTackleDirector::UpdateCamera(float DeltaSeconds)
{
	FVector Focus = Curr.Body[0].Location;
	Focus.Z = 0.f;
	CameraFocus = FMath::VInterpTo(CameraFocus, Focus, DeltaSeconds, 4.f);
	const FVector Loc(CameraFocus.X - 250.f, CameraFocus.Y + 1150.f, 330.f);
	const FVector LookAt(CameraFocus.X + 250.f, CameraFocus.Y, 90.f);
	Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
}

void AFootballTackleDirector::ShowHud() const
{
	if (!GEngine) return;
	const fsim::ContactSystem& C = Drill->contact();
	const fsim::ContactStats& S = Drill->over() ? Drill->report().contact : C.stats();
	const FRepPlan& P = Plans[Rep % UE_ARRAY_COUNT(Plans)];
	GEngine->AddOnScreenDebugMessage(21, 0.f, FColor(250, 199, 117),
		FString::Printf(TEXT("OPEN-FIELD TACKLING   rep %d: %s, %d tackler%s   %s"), Rep + 1, ANSI_TO_TCHAR(fsim::to_string(P.Layout)), P.Tacklers,
			P.Tacklers > 1 ? TEXT("s") : TEXT(""), SlowMo < 1.f ? TEXT("[slow motion]") : TEXT("")));
	FString Line = FString::Printf(TEXT("tries %d   missed %d   arm tackles %d   wraps %d   broken %d   big hits %d"), S.attempts, S.misses,
		S.arm_tackles, S.wraps, S.broken, S.big_hits);
	if (!Drill->over() && C.move() != fsim::CarrierMove::None) Line += FString::Printf(TEXT("   MOVE: %s"), ANSI_TO_TCHAR(fsim::to_string(C.move())));
	if (!Drill->over() && C.wrapped_by() > 0) Line += FString::Printf(TEXT("   WRAPPED UP x%d"), C.wrapped_by());
	GEngine->AddOnScreenDebugMessage(22, 0.f, FColor::White, Line);
	if (Drill->over())
	{
		const fsim::TackleReport& R = Drill->report();
		GEngine->AddOnScreenDebugMessage(23, 0.f, FColor::Green,
			FString::Printf(TEXT("%s: %+.1f yards (%.1f after contact)%s"), ANSI_TO_TCHAR(fsim::to_string(R.outcome)), float(R.yards),
				float(R.yards_after_contact), R.contact.fumbled ? TEXT("   FUMBLE") : TEXT("")),
			true, FVector2D(1.6f, 1.6f));
	}
}

void AFootballTackleDirector::HandleCapture(float RealDelta)
{
	(void)RealDelta;
	if (GifDir.IsEmpty() || PlayTime < GifStart) return;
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
