#include "FootballGameDirector.h"

#include "Camera/CameraActor.h"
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
const FLinearColor HomeColour(0.05f, 0.25f, 0.9f);
const FLinearColor AwayColour(0.9f, 0.22f, 0.05f);
const TCHAR* const TeamNames[2] = {TEXT("HOME"), TEXT("AWAY")};

bool Pressed(APlayerController* PC, const FKey& A, const FKey& B) { return PC && (PC->WasInputKeyJustPressed(A) || PC->WasInputKeyJustPressed(B)); }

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
	BallMesh->SetRelativeScale3D(FVector(0.28f, 0.18f, 0.18f));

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
}

void AFootballGameDirector::BeginPlay()
{
	Super::BeginPlay();
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballWatch"))) bWatchAI = true;
	if (FParse::Param(FCommandLine::Get(), TEXT("FootballHomeOnly"))) bPlayBothOffenses = false;
	FParse::Value(FCommandLine::Get(), TEXT("FootballSeed="), Seed);
	FParse::Value(FCommandLine::Get(), TEXT("FootballShot="), ShotPath);
	FParse::Value(FCommandLine::Get(), TEXT("FootballShotTime="), ShotTime);

	if (UStaticMesh* Sphere = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")))
	{
		BallMesh->SetStaticMesh(Sphere);
		BallMesh->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(0.32f, 0.13f, 0.04f)));
	}
	if (UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder")))
	{
		LandingRing->SetStaticMesh(Cylinder);
		LandingRing->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(0.95f, 0.95f, 0.6f)));
		EyesRing->SetStaticMesh(Cylinder);
		EyesRing->SetMaterial(0, FootballField::MakeColour(this, FLinearColor(1.f, 1.f, 1.f)));
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	for (int32 i = 0; i < MaxBodies; ++i)
	{
		AFootballPlayerVisual* V = GetWorld()->SpawnActor<AFootballPlayerVisual>(Params);
		V->SetBodyScale(i >= 13 ? 1.12f : 1.0f); // linemen are bigger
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
}

void AFootballGameDirector::NewGame()
{
	fsim::GameSetup GS;
	GS.seed = uint64(Seed);
	GS.teams[0].name = "Home";
	GS.teams[1].name = "Away";
	Game = MakeUnique<fsim::Game>(GS);
	LogSeen = 0;
	Ticker.Reset();
	NextSnap();
}

bool AFootballGameDirector::HumanOnOffense() const
{
	return !bWatchAI && Game && (bPlayBothOffenses || Game->state().offense == 0);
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
	Call = Game->setup_for_next();
	PullLog();
	if (Game->over())
	{
		Stage = EStage::Over;
		StageTime = 0.f;
		return;
	}
	SnapState = Game->state();
	Choice = Call.run >= 0 ? NumPass() + Call.run : Call.play;
	Eyes = fsim::EyesStart::Middle;
	Play = MakeUnique<fsim::PassPlay>(Call); // the formation, shown before the snap
	BuildField();
	ShowPlay();
	Stage = EStage::PreSnap;
	StageTime = 0.f;
}

void AFootballGameDirector::Snap()
{
	if (HumanOnOffense())
	{
		Call = Game->call_offense(Choice < NumPass() ? Choice : 0, Choice >= NumPass() ? Choice - NumPass() : -1, Eyes);
	}
	Play = MakeUnique<fsim::PassPlay>(Call);
	ShowPlay();
	Stage = EStage::Live;
	StageTime = 0.f;
}

void AFootballGameDirector::BuildField()
{
	for (AActor* A : FieldActors)
	{
		if (A) A->Destroy();
	}
	FieldActors.Reset();
	const bool bHome = SnapState.offense == 0;
	for (AActor* A : FootballField::SpawnGame(GetWorld(), SnapState.yardline, SnapState.distance, bHome ? HomeColour : AwayColour,
											   bHome ? AwayColour : HomeColour))
	{
		FieldActors.Add(A);
	}
}

void AFootballGameDirector::ShowPlay()
{
	NumBodies = int32(Play->world().bodies().size());
	for (int32 i = 0; i < MaxBodies; ++i)
	{
		AFootballPlayerVisual* V = Visuals[i];
		V->SetActorHiddenInGame(i >= NumBodies);
		const bool bOffenseBody = i < 6 || (i >= 13 && i < 18);
		const bool bHomeBody = bOffenseBody == (SnapState.offense == 0);
		V->SetTeam(bHomeBody); // blue disc = Home, orange = Away, whoever has the ball
	}
	Curr = Capture();
	Prev = Curr;
	Accumulator = 0.0;
}

void AFootballGameDirector::PullLog()
{
	const auto& Log = Game->log();
	for (int32 k = LogSeen; k < int32(Log.size()); ++k)
	{
		const fsim::PlayLog& L = Log[size_t(k)];
		const int32 Clock = FMath::Max(0, int32(L.clock));
		Ticker.Add(FString::Printf(TEXT("Q%d %d:%02d  %s"), L.quarter, Clock / 60, Clock % 60, ANSI_TO_TCHAR(L.text.c_str())));
	}
	LogSeen = int32(Log.size());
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
		P.Velocity = ToUE(B.vel);
		P.Drive = ToUE(B.drive_force);
		P.MaxDrive = float(fsim::max_drive_force(B));
		P.Stability = float(B.stability);
		P.Posture = uint8(B.posture);
		// The tackled carrier falls forward (the sim's fall: the ball goes down ahead of his hips):
		// his ragdoll starts with a downfield push sized to it.
		if (B.is_down() && B.id == Play->carrier() && Play->fall_forward() > 0)
		{
			P.Velocity = ToUE(fsim::Vec2{fsim::Scalar(1.5) + fsim::Scalar(1.5) * Play->fall_forward(), 0});
		}
	}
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
	if (Pressed(PC, EKeys::Gamepad_FaceButton_Bottom, EKeys::SpaceBar)) Snap();
}

void AFootballGameDirector::StepSim(APlayerController* PC)
{
	if (!HumanOnOffense() || !PC)
	{
		Play->step(nullptr);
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
	}
	Prev = Curr;
	Curr = Capture();
}

void AFootballGameDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Game || !Play) return;
	PlayTime += DeltaSeconds;
	StageTime += DeltaSeconds;

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (Pressed(PC, EKeys::Gamepad_Special_Right, EKeys::T)) bWatchAI = !bWatchAI;
	if (Pressed(PC, EKeys::Gamepad_Special_Left, EKeys::R))
	{
		NewGame();
		return;
	}
	// Fast-forward while watching the AI (the Away team's drives, or the whole game).
	const bool bFast = !HumanOnOffense() && PC && (PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Top) || PC->IsInputKeyDown(EKeys::F));
	const float Speed = bFast ? 4.f : 1.f;

	switch (Stage)
	{
	case EStage::PreSnap:
		if (HumanOnOffense()) PreSnapInput(PC);
		else if (StageTime * Speed > 1.2f) Snap();
		break;
	case EStage::Live:
		Accumulator = FMath::Min(Accumulator + DeltaSeconds * Speed, 0.25 * Speed);
		while (Accumulator >= fsim::kTickDt && !Play->over())
		{
			StepSim(PC);
			Accumulator -= fsim::kTickDt;
		}
		if (Play->over())
		{
			Game->apply(Play->report());
			PullLog();
			Stage = EStage::Result;
			StageTime = 0.f;
		}
		break;
	case EStage::Result:
		if (StageTime * Speed > 2.5f) NextSnap();
		break;
	case EStage::Over:
		break;
	}

	const float Alpha = Stage == EStage::Live ? float(FMath::Clamp(Accumulator / fsim::kTickDt, 0.0, 1.0)) : 1.f;
	for (int32 i = 0; i < NumBodies; ++i)
	{
		Visuals[i]->ApplyPose(Lerp(Prev.Body[i], Curr.Body[i], Alpha), DeltaSeconds);
	}
	FootballMoveCue::Show(Play->contact(), Play->world(), Visuals, NumBodies, DeltaSeconds); // the carrier's juke, spin, stiff-arm...
	for (const fsim::Link& L : Play->world().links())
	{
		if (L.a < NumBodies && L.b < NumBodies)
		{
			const bool bADefends = Play->world().body(L.a).side == fsim::Side::Defense;
			Visuals[bADefends ? int32(L.a) : int32(L.b)]->ReachFor(Visuals[bADefends ? int32(L.b) : int32(L.a)], DeltaSeconds);
		}
	}
	UpdateBall(Alpha);
	UpdateLabels();
	UpdateCamera(DeltaSeconds);
	ShowHud();
	HandleCapture();
}

void AFootballGameDirector::UpdateBall(float Alpha)
{
	if (Curr.BallState == fsim::BallState::Held && Curr.Holder >= 0)
	{
		AFootballPlayerVisual* V = Visuals[Curr.Holder];
		BallMesh->SetWorldLocationAndRotation(V->GetHandLocation() + V->GetActorForwardVector() * 8.f, V->GetActorRotation());
	}
	else
	{
		const FVector Pos = FMath::Lerp(Prev.Ball, Curr.Ball, Alpha);
		const FVector Vel = Curr.BallVelocity;
		const FRotator Rot = Curr.BallState == fsim::BallState::InFlight && !Vel.IsNearlyZero() ? Vel.Rotation() : FRotator::ZeroRotator;
		BallMesh->SetWorldLocationAndRotation(Pos + FVector(0, 0, 9.f), Rot);
	}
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
	FVector Focus = Curr.Body[0].Location;
	if (Curr.BallState == fsim::BallState::InFlight) Focus = Curr.Ball;
	else if (Curr.Holder > 0) Focus = Curr.Body[Curr.Holder].Location;
	Focus.Z = 0.f;
	CameraFocus = Stage == EStage::PreSnap && StageTime < 0.05f ? Focus : FMath::VInterpTo(CameraFocus, Focus, DeltaSeconds, 2.5f);
	const FVector Loc(CameraFocus.X - 1650.f, CameraFocus.Y * 0.5f, 950.f);
	const FVector LookAt(CameraFocus.X + 1000.f, CameraFocus.Y * 0.6f, 0.f);
	Camera->SetActorLocationAndRotation(Loc, (LookAt - Loc).Rotation());
}

void AFootballGameDirector::ShowHud() const
{
	if (!GEngine) return;
	const fsim::GameState& G = Game->state();
	const fsim::GameState& S = Stage == EStage::Over ? G : SnapState;

	// Scoreboard.
	const int32 Clock = FMath::Max(0, int32(S.clock));
	const FString Period = S.quarter >= 5 ? TEXT("OT") : FString::Printf(TEXT("Q%d"), S.quarter);
	const int32 Yl = S.yardline;
	const FString Spot = Yl == 50 ? TEXT("midfield") : (Yl < 50 ? FString::Printf(TEXT("own %d"), Yl) : FString::Printf(TEXT("opp %d"), 100 - Yl));
	const FString ToGo = Yl + S.distance >= 100 ? TEXT("goal") : FString::FromInt(S.distance);
	GEngine->AddOnScreenDebugMessage(20, 0.f, FColor::White,
		FString::Printf(TEXT("HOME %d   AWAY %d      %s %d:%02d      %s ball, %s & %s at %s      timeouts %d-%d"), G.score[0], G.score[1], *Period,
			Clock / 60, Clock % 60, TeamNames[S.offense], *Ordinal(S.down), *ToGo, *Spot, G.timeouts[0], G.timeouts[1]),
		true, FVector2D(1.6f, 1.6f));

	switch (Stage)
	{
	case EStage::PreSnap:
		if (HumanOnOffense())
		{
			GEngine->AddOnScreenDebugMessage(21, 0.f, FColor(250, 199, 117),
				FString::Printf(TEXT("YOUR CALL (%s):  < %s >      QB eyes start: %s      A / Space: snap it"), TeamNames[S.offense], *CallName(Choice),
					Choice < NumPass() ? EyesName(Eyes) : TEXT("-")),
				true, FVector2D(1.8f, 1.8f));
			GEngine->AddOnScreenDebugMessage(22, 0.f, FColor(200, 200, 200),
				TEXT("D-pad / arrows: change play    LB / Q: eyes middle-left-right    Start / T: watch the AI    Back / R: new game"));
			// The play art: the designed read (the QB's first read and the shell he sees).
			if (Play && !Play->read_plan().empty())
				GEngine->AddOnScreenDebugMessage(26, 0.f, FColor(160, 210, 255), FString::Printf(TEXT("Read: %s"), ANSI_TO_TCHAR(Play->read_plan().c_str())));
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(21, 0.f, FColor(200, 200, 200),
				FString::Printf(TEXT("%s offense: %s   %s"), TeamNames[S.offense], *CallName(Call.run >= 0 ? NumPass() + Call.run : Call.play),
					bWatchAI ? TEXT("[watching - Start / T to take over]") : TEXT("[your defence is AI - hold Y / F to fast-forward]")));
		}
		break;
	case EStage::Live:
		if (HumanOnOffense() && Call.run < 0)
		{
			GEngine->AddOnScreenDebugMessage(22, 0.f, FColor(200, 200, 200),
				TEXT("Throw: tap A/B/X/Y/RB (LT touch, RT lob)    With the ball: R-stick L/R juke, up truck   A stiff-arm  B spin  X dive"));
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
	case EStage::Over:
	{
		const auto& St = Game->stats();
		GEngine->AddOnScreenDebugMessage(23, 0.f, FColor(250, 199, 117),
			FString::Printf(TEXT("FINAL   HOME %d  AWAY %d"), G.score[0], G.score[1]), true, FVector2D(3.f, 3.f));
		for (int32 t = 0; t < 2; ++t)
		{
			const fsim::TeamStats& T = St[size_t(t)];
			GEngine->AddOnScreenDebugMessage(25 + t, 0.f, FColor::White,
				FString::Printf(TEXT("%s: %d/%d passing, %d yds, %d INT, %d sacks | %d rushes, %d yds | %d first downs, %d/%d on 3rd down"),
					TeamNames[t], T.completions, T.pass_att, T.pass_yards, T.interceptions, T.sacks, T.rush_att, T.rush_yards, T.first_downs,
					T.third_conv, T.third_att));
		}
		GEngine->AddOnScreenDebugMessage(27, 0.f, FColor(200, 200, 200), TEXT("Back / R: new game"));
		break;
	}
	}

	// Play-by-play: the last few lines.
	for (int32 i = 0; i < Ticker.Num(); ++i)
	{
		GEngine->AddOnScreenDebugMessage(30 + i, 0.f, FColor(170, 170, 170), Ticker[Ticker.Num() - 1 - i]);
	}
}

void AFootballGameDirector::HandleCapture()
{
	if (ShotPath.IsEmpty()) return;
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
