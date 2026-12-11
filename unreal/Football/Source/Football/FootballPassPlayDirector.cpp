#include "FootballPassPlayDirector.h"

#include "Camera/CameraActor.h"
#include "FootballAnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "DrawDebugHelpers.h"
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
using FootballField::ToUE3;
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

const TCHAR* const ButtonNames[5] = {TEXT("A"), TEXT("B"), TEXT("X"), TEXT("Y"), TEXT("RB")};
const FColor ButtonColours[5] = {FColor(93, 202, 165), FColor(226, 75, 74), FColor(55, 138, 221), FColor(239, 159, 39), FColor(200, 200, 200)};
}

AFootballPassPlayDirector::AFootballPassPlayDirector()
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
}

void AFootballPassPlayDirector::BeginPlay()
{
	Super::BeginPlay();

	if (FParse::Param(FCommandLine::Get(), TEXT("FootballWatch"))) bWatchAI = true;
	FParse::Value(FCommandLine::Get(), TEXT("FootballShot="), ShotPath);
	FParse::Value(FCommandLine::Get(), TEXT("FootballShotTime="), ShotTime);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifDir="), GifDir);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifFrames="), GifFrames);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifStart="), GifStart);
	FParse::Value(FCommandLine::Get(), TEXT("FootballPlay="), PlayIndex);
	FParse::Value(FCommandLine::Get(), TEXT("FootballRun="), RunIndex);
	bEleven = FParse::Param(FCommandLine::Get(), TEXT("FootballEleven"));
	bUnderCenter = FParse::Param(FCommandLine::Get(), TEXT("FootballUnderCenter"));
	FParse::Value(FCommandLine::Get(), TEXT("FootballQbCam="), QbCam);
	FParse::Value(FCommandLine::Get(), TEXT("FootballThrowTo="), ScriptThrowTo);
	FParse::Value(FCommandLine::Get(), TEXT("FootballThrowAt="), ScriptThrowAt);
	bScriptTouch = FParse::Param(FCommandLine::Get(), TEXT("FootballTouch"));
	bScriptLob = FParse::Param(FCommandLine::Get(), TEXT("FootballLob"));
	bSideCam = FParse::Param(FCommandLine::Get(), TEXT("FootballSideCam"));
	if (ScriptThrowTo >= 0) bWatchAI = false;

	FootballField::Spawn(GetWorld(), -10, 45, false);

	FootballField::SetupBall(BallMesh, this);
	if (UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder")))
	{
		LandingRing->SetStaticMesh(Cylinder);
		LandingRing->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(0.95f, 0.95f, 0.6f)));
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	for (int32 i = 0; i < MaxBodies; ++i)
	{
		AFootballPlayerVisual* V = GetWorld()->SpawnActor<AFootballPlayerVisual>(Params);
		const bool bOffense = i < 6 || (i >= 13 && i < 18);
		V->SetBodyScale(i >= 13 ? 1.12f : 1.0f); // linemen are bigger
		V->SetBodyForSlot(i);                    // receivers and DBs lean, the back compact (Meshy's sizes)
		V->SetTeam(bOffense);                    // after the body: its own team material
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
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->SetViewTarget(Camera);
	}

	NewPlay();
	CameraFocus = Curr.Body[0].Location;
}

void AFootballPassPlayDirector::NewPlay()
{
	fsim::PassSetup S;
	const int32 Book = int32(fsim::playbook().size());
	S.play = PlayIndex % Book;
	S.coverage = static_cast<fsim::Coverage>((PlayIndex / Book + PlayIndex) % fsim::kCoverageCount);
	S.seed = uint64(Seed) * 7919ull + uint64(PlayIndex);
	S.full_line = bEleven || RunIndex >= 0;
	if (RunIndex >= 0) S.run = RunIndex % int32(fsim::run_book().size());
	S.under_center = bUnderCenter;
	Play = MakeUnique<fsim::PassPlay>(S);
	NumBodies = int32(Play->world().bodies().size());
	for (int32 i = 0; i < MaxBodies; ++i) Visuals[i]->SetActorHiddenInGame(i >= NumBodies);
	Curr = Capture();
	Prev = Curr;
	LookAhead.Reset();
	LookAhead.RecordTick(Play->world(), NumBodies);
	Accumulator = 0.0;
	OverTime = 0.f;
	bScriptThrown = false;
	BallTrail.Reset();
	QbAnim.Reset();
}

AFootballPassPlayDirector::FSnapshot AFootballPassPlayDirector::Capture() const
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
		// The tackled carrier falling forward past the ball's carry (the sim's fall: the ball goes down ahead of his
		// hips): at least a downfield push sized to it, keeping the hit's sideways momentum. Stopped or driven back
		// (the fall only the 0.3 m carry, or none), he goes the way the hit took him.
		if (B.is_down() && B.id == Play->carrier() && Play->fall_forward() > fsim::Scalar(0.31))
		{
			const fsim::Vec2 V = B.fall_vel;
			P.Velocity = ToUE(fsim::Vec2{std::max<fsim::Scalar>(V.x, fsim::Scalar(1.5) + fsim::Scalar(1.5) * Play->fall_forward()), V.y});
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

void AFootballPassPlayDirector::StepSim(APlayerController* PC)
{
	if (ScriptThrowTo >= 0)
	{
		// Demo: the QB waits, then taps one receiver's button for exactly one tick.
		uint16 Buttons = fsim::kButtonNone;
		if (!bScriptThrown && Play->world().time() >= ScriptThrowAt)
		{
			Buttons = fsim::kReceiverButtons[FMath::Clamp(ScriptThrowTo, 0, 4)] | (bScriptLob ? fsim::kButtonSprint : 0)
				| (bScriptTouch ? fsim::kButtonSixth : 0);
			bScriptThrown = true;
		}
		const fsim::Input In = fsim::Input::from_stick({}, Buttons);
		Play->step(&In);
		HeldInput = In;
		bHeldHuman = true;
	}
	else if (bWatchAI || !PC)
	{
		Play->step(nullptr);
		bHeldHuman = false;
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
		if (PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftTriggerAxis) > 0.1f || PC->IsInputKeyDown(EKeys::LeftControl)) Buttons |= fsim::kButtonSixth;
		const FKey Pads[5] = {EKeys::Gamepad_FaceButton_Bottom, EKeys::Gamepad_FaceButton_Right, EKeys::Gamepad_FaceButton_Left,
							  EKeys::Gamepad_FaceButton_Top, EKeys::Gamepad_RightShoulder};
		const FKey Keys[5] = {EKeys::J, EKeys::K, EKeys::L, EKeys::U, EKeys::I};
		for (int32 i = 0; i < 5; ++i)
		{
			if (PC->IsInputKeyDown(Pads[i]) || PC->IsInputKeyDown(Keys[i])) Buttons |= fsim::kReceiverButtons[i];
		}
		// Ball carrier: right stick left / right jukes, up trucks (keyboard Z / C, V).
		Buttons |= fsim::carrier_gestures(PC->GetInputAnalogKeyState(EKeys::Gamepad_RightX), PC->GetInputAnalogKeyState(EKeys::Gamepad_RightY));
		if (PC->IsInputKeyDown(EKeys::Z)) Buttons |= fsim::kButtonJukeLeft;
		if (PC->IsInputKeyDown(EKeys::C)) Buttons |= fsim::kButtonJukeRight;
		if (PC->IsInputKeyDown(EKeys::V)) Buttons |= fsim::kButtonTruck;
		fsim::Vec2 Stick(SY, -SX);
		if (fsim::length(Stick) < 0.15) Stick = {};
		const fsim::Input In = fsim::Input::from_stick(Stick, Buttons);
		Play->step(&In);
		HeldInput = In;
		bHeldHuman = true;
	}
	LookAhead.RecordTick(Play->world(), NumBodies);
	Prev = Curr;
	Curr = Capture();
}

void AFootballPassPlayDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Play) return;
	PlayTime += DeltaSeconds;

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC && (PC->WasInputKeyJustPressed(EKeys::Gamepad_Special_Right) || PC->WasInputKeyJustPressed(EKeys::T))) bWatchAI = !bWatchAI;
	if (PC && (PC->WasInputKeyJustPressed(EKeys::Gamepad_Special_Left) || PC->WasInputKeyJustPressed(EKeys::R)))
	{
		PlayIndex = Completions = Attempts = 0;
		TotalYards = 0.f;
		NewPlay();
	}

	if (Play->over())
	{
		OverTime += DeltaSeconds;
		if (OverTime > 2.5f && ScriptThrowTo < 0)
		{
			++PlayIndex;
			NewPlay();
		}
	}
	else
	{
		Accumulator = FMath::Min(Accumulator + DeltaSeconds, 0.25);
		while (Accumulator >= fsim::kTickDt && !Play->over())
		{
			StepSim(PC);
			Accumulator -= fsim::kTickDt;
			if (Play->over())
			{
				const fsim::PassReport& R = Play->report();
				if (R.outcome != fsim::PassOutcome::Sack) ++Attempts;
				if (R.outcome == fsim::PassOutcome::Complete) ++Completions;
				TotalYards += float(R.yards);
			}
		}
	}

	const float Alpha = Play->over() ? 1.f : float(FMath::Clamp(Accumulator / fsim::kTickDt, 0.0, 1.0));
	// Animation step 2: the look-ahead (a copy of the play run 0.6 s ahead; nothing goes back into the sim).
	const bool bPaths = UFootballAnimInstance::MatchingAvailable();
	if (bPaths && !Play->over())
	{
		const double T0 = FPlatformTime::Seconds();
		LookAhead.Predict(*Play, bHeldHuman ? &HeldInput : nullptr, NumBodies);
		LookAheadMs += (FPlatformTime::Seconds() - T0) * 1000.0;
		if (++LookAheadFrames == 300)
		{
			UE_LOG(LogTemp, Log, TEXT("Football look-ahead: %.2f ms a frame (300 frames); %s"), LookAheadMs / 300.0, *UFootballAnimInstance::TakeStats());
			LookAheadMs = 0.0;
			LookAheadFrames = 0;
		}
	}
	for (int32 i = 0; i < NumBodies; ++i)
	{
		const FFootballBodyPose P = Lerp(Prev.Body[i], Curr.Body[i], Alpha);
		Visuals[i]->ApplyPose(P, DeltaSeconds);
		FTransformTrajectory Path;
		const bool bPath = bPaths && LookAhead.Trajectory(i, P.Location, P.Yaw, Path);
		Visuals[i]->SetPath(Path, bPath);
	}
	AFootballPlayerVisual::TouchCrowded(Visuals, NumBodies); // contact the visuals' own lists don't cover
	FootballMoveCue::Show(Play->contact(), Play->world(), Visuals, NumBodies, DeltaSeconds); // the carrier's juke, spin, stiff-arm...
	FootballMoveCue::Shoves(Play->world(), Visuals, NumBodies, Play->contact(), bPaths && !Play->over() ? &LookAhead.Down() : nullptr); // animation step 3: who knocked a man down
	if (!Play->over() && int32(Play->qb()) < NumBodies) QbAnim.Tick(*Play, Visuals[int32(Play->qb())], DeltaSeconds); // the QB's drop and throw
	// Hands on: tacklers wrapped around the carrier (and blockers on rushers) reach for the chest.
	for (const fsim::Link& L : Play->world().links())
	{
		if (L.a < NumBodies && L.b < NumBodies)
		{
			const bool bADefends = Play->world().body(L.a).side == fsim::Side::Defense;
			const int32 Grabber = bADefends ? int32(L.a) : int32(L.b);
			const int32 Held = bADefends ? int32(L.b) : int32(L.a);
			Visuals[Grabber]->ReachFor(Visuals[Held], DeltaSeconds);
		}
	}
	UpdateBall(Alpha);
	UpdateLabels();
	UpdateCamera(DeltaSeconds);
	ShowHud();
	HandleCapture();
}

void AFootballPassPlayDirector::UpdateBall(float Alpha)
{
	if (Curr.BallState == fsim::BallState::Held && Curr.Holder >= 0)
	{
		// In the carrier's hand, pointing the way he runs.
		AFootballPlayerVisual* V = Visuals[Curr.Holder];
		BallLastHolder = Curr.Holder;
		const FVector At = V->GetBallLocation();
		BallHandOff.Held(At);
		BallMesh->SetWorldLocationAndRotation(At, V->GetActorRotation());
	}
	else
	{
		// In flight (or where it fell): nose along the flight path (out of the drawn hand: BallHandOff).
		const FVector Pos = FMath::Lerp(Prev.Ball, Curr.Ball, Alpha);
		const FVector Vel = Curr.BallVelocity;
		const bool bFlight = Curr.BallState == fsim::BallState::InFlight;
		const FRotator Rot = bFlight && !Vel.IsNearlyZero() ? Vel.Rotation() : FRotator::ZeroRotator;
		BallMesh->SetWorldLocationAndRotation(BallHandOff.Free(Pos + FVector(0, 0, 9.f), bFlight, GetWorld()->GetDeltaSeconds()), Rot);
		// A free ball through a man is contact: his active ragdoll's ramp (as the game director).
		const FVector B = BallMesh->GetComponentLocation();
		// (Not the man it just left: the snapper, the passer, the kicker.)
		AFootballPlayerVisual* BallLeft = BallLastHolder >= 0 && BallLastHolder < Visuals.Num() ? Visuals[BallLastHolder].Get() : nullptr;
		for (AFootballPlayerVisual* V : Visuals)
			if (V && V != BallLeft && B.Z < V->GetActorLocation().Z + 215.f && FVector::Dist2D(B, V->GetActorLocation()) < 55.f) V->Touch(0.5f);
	}

	// Trace the flight so the arc stays on screen (throw demos only).
	if (ScriptThrowTo >= 0 && Curr.BallState == fsim::BallState::InFlight || (Play->over() && Curr.BallState == fsim::BallState::Dead))
	{
		const FVector P = BallMesh->GetComponentLocation();
		if (Curr.BallState == fsim::BallState::InFlight && (BallTrail.Num() == 0 || FVector::Dist(BallTrail.Last(), P) > 15.f)) BallTrail.Add(P);
	}
	for (int32 i = 1; i < BallTrail.Num(); ++i)
	{
		DrawDebugLine(GetWorld(), BallTrail[i - 1], BallTrail[i], bScriptLob ? FColor(80, 200, 255) : (bScriptTouch ? FColor(120, 230, 120) : FColor(255, 210, 60)), false, -1.f, 0, 4.f);
	}

	const bool bInAir = Play->phase() == fsim::PlayPhase::BallInAir;
	LandingRing->SetVisibility(bInAir);
	if (bInAir)
	{
		const fsim::Vec3 T = Play->ball_target();
		LandingRing->SetWorldLocation(ToUE(fsim::Vec2{T.x, T.y}, 3.f));
	}
}

// Button icons over the receivers' heads while the QB has the ball.
void AFootballPassPlayDirector::UpdateLabels()
{
	const bool bShow = Play->phase() == fsim::PlayPhase::Dropback;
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
void AFootballPassPlayDirector::UpdateCamera(float DeltaSeconds)
{
	if (QbCam > 0 && Play)
	{
		// Close on the QB: from his right (1) or from behind him (2), following him.
		const FVector Q = Curr.Body[int32(Play->qb())].Location;
		CameraFocus = FMath::VInterpTo(CameraFocus.IsZero() ? Q : CameraFocus, Q, DeltaSeconds, 4.f);
		// A long lens from a little above (over the linemen's heads at the snap).
		const FVector LookAt = CameraFocus + FVector(QbCam == 1 ? 0.f : 300.f, 0.f, 90.f);
		const FVector Loc = CameraFocus + (QbCam == 1 ? FVector(0.f, 2200.f, 650.f) : FVector(-2000.f, 0.f, 700.f));
		Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
		Camera->GetCameraComponent()->SetFieldOfView(16.f);
		return;
	}
	if (bSideCam)
	{
		// From the far sideline, square to the throw, to show the arc's height.
		const FVector Loc(600.f, 3600.f, 450.f);
		const FVector LookAt(600.f, -300.f, 250.f);
		Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
		return;
	}
	FVector Focus = Curr.Body[0].Location;
	if (Curr.BallState == fsim::BallState::InFlight) Focus = Curr.Ball;
	else if (Curr.Holder > 0) Focus = Curr.Body[Curr.Holder].Location;
	Focus.Z = 0.f;
	CameraFocus = FMath::VInterpTo(CameraFocus, Focus, DeltaSeconds, 2.5f);
	// -FootballCatchCam (review: hands at the catch): a long lens close on the ball, then its catcher, from the side.
	static const bool bCatchCam = FParse::Param(FCommandLine::Get(), TEXT("FootballCatchCam"));
	if (bCatchCam && (Curr.BallState == fsim::BallState::InFlight || Curr.Holder > 0))
	{
		CameraFocus = Focus; // on the ball itself (the eased focus trailed it off the catch)
		const FVector Loc = CameraFocus + FVector(-700.f, 1500.f, 300.f);
		const FVector LookAt = CameraFocus + FVector(0.f, 0.f, 120.f);
		Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
		Camera->GetCameraComponent()->SetFieldOfView(22.f);
		return;
	}

	const FVector Loc(CameraFocus.X - 1650.f, CameraFocus.Y * 0.5f, 950.f);
	const FVector LookAt(CameraFocus.X + 1000.f, CameraFocus.Y * 0.6f, 0.f);
	Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
}

void AFootballPassPlayDirector::ShowHud() const
{
	if (!GEngine) return;
	const fsim::PassReport& R = Play->report();
	GEngine->AddOnScreenDebugMessage(11, 0.f, FColor(250, 199, 117),
		FString::Printf(TEXT("%s   play %d: %s vs %s   %d/%d, %.0f yds   %s"), Play->setup().full_line ? TEXT("11-ON-11") : TEXT("7-ON-7"), PlayIndex + 1,
			Play->setup().run >= 0 ? ANSI_TO_TCHAR(fsim::run_book()[std::size_t(Play->setup().run)].name) : ANSI_TO_TCHAR(Play->pass_concept().name), ANSI_TO_TCHAR(fsim::to_string(Play->setup().coverage)), Completions, Attempts,
			TotalYards, bWatchAI ? TEXT("[watching AI - Start/T to play]") : TEXT("[you're the QB - Start/T to watch]")));
	GEngine->AddOnScreenDebugMessage(12, 0.f, FColor::White,
		TEXT("Throw: tap A/B/X/Y/RB (LT touch, RT lob)   With the ball: R-stick L/R juke, up truck   A stiff-arm  B spin  X dive   Back: restart"));
	FString Line;
	if (Play->over())
	{
		Line = FString::Printf(TEXT("%s, %+.0f yards%s%s%s"), ANSI_TO_TCHAR(fsim::to_string(R.outcome)), float(R.yards),
			R.touchdown ? TEXT("  TOUCHDOWN") : TEXT(""), R.dropped ? TEXT("  (dropped)") : TEXT(""),
			R.broken_up ? TEXT("  (broken up)") : TEXT(""));
	}
	else if (Play->phase() == fsim::PlayPhase::Dropback)
	{
		Line = FString::Printf(TEXT("pass clock %.1f"), float(Play->setup().pass_clock - Play->world().time()));
	}
	if (const fsim::ContactSystem* C = Play->contact())
	{
		const fsim::ContactStats& S = C->stats();
		Line += FString::Printf(TEXT("   tackles: %d tries, %d missed, %d broken%s%s"), S.attempts, S.misses, S.broken,
			C->move() != fsim::CarrierMove::None ? *FString::Printf(TEXT("   move: %s"), ANSI_TO_TCHAR(fsim::to_string(C->move()))) : TEXT(""),
			S.fumbled ? TEXT("   FUMBLE") : TEXT(""));
	}
	GEngine->AddOnScreenDebugMessage(13, 0.f, FColor::Green, Line);

	// The result, big, while the play is dead.
	if (Play->over())
	{
		FString Big;
		FColor C = FColor::White;
		if (R.touchdown) { Big = TEXT("TOUCHDOWN!"); C = FColor(93, 202, 165); }
		else if (R.fumbled) { Big = R.defense_recovered ? TEXT("FUMBLE - DEFENSE BALL") : TEXT("FUMBLE - OFFENSE RECOVERS"); C = FColor(226, 75, 74); }
		else if (R.outcome == fsim::PassOutcome::Complete) { Big = FString::Printf(TEXT("COMPLETE  %+.0f YARDS"), float(R.yards)); C = FColor(93, 202, 165); }
		else if (R.outcome == fsim::PassOutcome::Run) { Big = FString::Printf(TEXT("RUN  %+.0f YARDS"), float(R.yards)); C = FColor(93, 202, 165); }
		else if (R.outcome == fsim::PassOutcome::Interception) { Big = TEXT("INTERCEPTED"); C = FColor(226, 75, 74); }
		else if (R.outcome == fsim::PassOutcome::Sack) { Big = FString::Printf(TEXT("SACK  %+.0f YARDS"), float(R.yards)); C = FColor(226, 75, 74); }
		else if (R.dropped) { Big = TEXT("DROPPED"); C = FColor(239, 159, 39); }
		else if (R.broken_up) { Big = TEXT("BROKEN UP"); C = FColor(239, 159, 39); }
		else if (R.thrown_away) { Big = TEXT("THROWN AWAY"); C = FColor(200, 200, 200); }
		else { Big = TEXT("INCOMPLETE"); C = FColor(200, 200, 200); }
		if (R.holding) Big += TEXT("   (FLAG: HOLDING)");
		GEngine->AddOnScreenDebugMessage(15, 0.f, C, Big, true, FVector2D(3.f, 3.f));
	}
	if (ScriptThrowTo >= 0)
	{
		const FColor C = bScriptLob ? FColor(80, 200, 255) : (bScriptTouch ? FColor(120, 230, 120) : FColor(255, 210, 60));
		const TCHAR* Caption = bScriptLob ? TEXT("LOB PASS (hold RT + tap)") : (bScriptTouch ? TEXT("TOUCH PASS (hold LT + tap)") : TEXT("BULLET PASS (tap)"));
		GEngine->AddOnScreenDebugMessage(14, 0.f, C, Caption, true, FVector2D(2.5f, 2.5f));
	}
}

void AFootballPassPlayDirector::HandleCapture()
{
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
			FScreenshotRequest::RequestScreenshot(ShotPath, true, false);
			bShotTaken = true;
		}
		else if (bShotTaken && PlayTime >= ShotTime + 1.0f)
		{
			FPlatformMisc::RequestExit(false, TEXT("FootballShot"));
		}
	}
}
