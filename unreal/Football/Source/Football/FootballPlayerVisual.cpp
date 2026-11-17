#include "FootballPlayerVisual.h"

#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const FName UpperBodyRoot(TEXT("spine_01"));
const FName ChestBone(TEXT("spine_04"));
const FName NeckBone(TEXT("neck_01"));
const FName HandL(TEXT("hand_l"));
const FName HandR(TEXT("hand_r"));
const FName ShoulderL(TEXT("upperarm_l"));
const FName ShoulderR(TEXT("upperarm_r"));

// Tip the body toward a local direction (the same convention as the drive lean).
FQuat Tilt(const FVector& LocalDir, float Degrees)
{
	const FVector Axis = FVector::CrossProduct(FVector::UpVector, LocalDir.GetSafeNormal2D()).GetSafeNormal();
	return Axis.IsNearlyZero() ? FQuat::Identity : FQuat(Axis, FMath::DegreesToRadians(Degrees));
}
constexpr float MaxLeanDegrees = 16.f;
constexpr uint8 PostureFallen = 2;
}

AFootballPlayerVisual::AFootballPlayerVisual()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	LeanPivot = CreateDefaultSubobject<USceneComponent>(TEXT("LeanPivot"));
	LeanPivot->SetupAttachment(Root);

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(LeanPivot);
	Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f)); // mannequin faces +Y
	Mesh->SetRelativeScale3D(FVector(1.1f));               // linemen are big
	Mesh->SetCollisionProfileName(TEXT("Ragdoll"));
	Mesh->SetGenerateOverlapEvents(false);

	PhysicalAnimation = CreateDefaultSubobject<UPhysicalAnimationComponent>(TEXT("PhysicalAnimation"));

	TeamDisc = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TeamDisc"));
	TeamDisc->SetupAttachment(Root);
	TeamDisc->SetRelativeLocation(FVector(0.f, 0.f, 3.f));
	TeamDisc->SetRelativeScale3D(FVector(0.9f, 0.9f, 0.02f));
	TeamDisc->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TeamDisc->SetCastShadow(false);

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MannyMesh(
		TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
	if (MannyMesh.Succeeded()) Mesh->SetSkeletalMesh(MannyMesh.Object);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (Cylinder.Succeeded()) TeamDisc->SetStaticMesh(Cylinder.Object);

	static ConstructorHelpers::FObjectFinder<UAnimSequence> Idle(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle.MM_Idle"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> Fwd(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Fwd.MF_Unarmed_Jog_Fwd"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> Bwd(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Bwd.MF_Unarmed_Jog_Bwd"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> Left(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Left.MF_Unarmed_Jog_Left"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> Right(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Right.MF_Unarmed_Jog_Right"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> WFwd(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Walk/MF_Unarmed_Walk_Fwd.MF_Unarmed_Walk_Fwd"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> WBwd(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Walk/MF_Unarmed_Walk_Bwd.MF_Unarmed_Walk_Bwd"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> WLeft(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Walk/MF_Unarmed_Walk_Left.MF_Unarmed_Walk_Left"));
	static ConstructorHelpers::FObjectFinder<UAnimSequence> WRight(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Walk/MF_Unarmed_Walk_Right.MF_Unarmed_Walk_Right"));
	WalkFwd = WFwd.Object;
	WalkBwd = WBwd.Object;
	WalkLeft = WLeft.Object;
	WalkRight = WRight.Object;
	IdleAnim = Idle.Object;
	JogFwd = Fwd.Object;
	JogBwd = Bwd.Object;
	JogLeft = Left.Object;
	JogRight = Right.Object;
}

void AFootballPlayerVisual::BeginPlay()
{
	Super::BeginPlay();
	Mesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	if (IdleAnim)
	{
		Mesh->PlayAnimation(IdleAnim, true);
		CurrentAnim = IdleAnim;
	}
	PhysicalAnimation->SetSkeletalMeshComponent(Mesh);
	EnableUpperBodyPhysics();
}

void AFootballPlayerVisual::SetBodyScale(float Scale)
{
	Mesh->SetRelativeScale3D(FVector(Scale));
}

FVector AFootballPlayerVisual::GetHandLocation() const
{
	return Mesh->GetBoneLocation(HandR);
}

void AFootballPlayerVisual::SetTeam(bool bOffense)
{
	if (UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Base, this);
		Mid->SetVectorParameterValue(TEXT("Color"), bOffense ? FLinearColor(0.05f, 0.25f, 0.9f) : FLinearColor(0.9f, 0.22f, 0.05f));
		TeamDisc->SetMaterial(0, Mid);
	}
}

// Legs and pelvis stay on the animation (and so on the sim); everything above spine_01 is
// simulated, pulled toward the animated pose with springs.
void AFootballPlayerVisual::EnableUpperBodyPhysics()
{
	FPhysicalAnimationData Data;
	Data.bIsLocalSimulation = true;
	Data.OrientationStrength = 14000.f;    // firm: the animation pose wins, physics only adds a little give
	Data.AngularVelocityStrength = 1400.f;
	Data.PositionStrength = 0.f;
	Data.VelocityStrength = 0.f;
	PhysicalAnimation->ApplyPhysicalAnimationSettingsBelow(UpperBodyRoot, Data, false);
	Mesh->SetAllBodiesBelowSimulatePhysics(UpperBodyRoot, true, false);
	// Neck and head ride the animation: a simulated head bobbles.
	Mesh->SetAllBodiesBelowSimulatePhysics(NeckBone, false, true);
}

void AFootballPlayerVisual::ApplyPose(const FFootballBodyPose& Pose, float DeltaSeconds)
{
	SetActorLocationAndRotation(Pose.Location, FRotator(0.f, Pose.Yaw, 0.f));

	if (Pose.Posture == PostureFallen)
	{
		if (!bRagdoll) StartRagdoll(Pose.Velocity * 0.01f + FVector(0, 0, -1));
		return;
	}
	if (bRagdoll) EndRagdoll();

	// Lean into the push: the drive force tips the body around the feet (slightly exaggerated).
	const FVector LocalDrive = GetActorRotation().UnrotateVector(Pose.Drive);
	const float Amount = FMath::Clamp(LocalDrive.Size() / FMath::Max(1.f, Pose.MaxDrive), 0.f, 1.f);
	FQuat Target = FQuat::Identity;
	if (Amount > 0.05f)
	{
		const FVector Axis = FVector::CrossProduct(FVector::UpVector, LocalDrive.GetSafeNormal2D()).GetSafeNormal();
		Target = FQuat(Axis, FMath::DegreesToRadians(MaxLeanDegrees * Amount));
	}
	LeanQuat = FQuat::Slerp(LeanQuat, Target, FMath::Clamp(DeltaSeconds * 8.f, 0.f, 1.f));
	LeanPivot->SetRelativeRotation(LeanQuat);

	// Losing balance: the upper body's springs go soft (but never floppy).
	PhysicalAnimation->SetStrengthMultiplyer(0.65f + 0.35f * FMath::Clamp(Pose.Stability, 0.f, 1.f));
	// A move cue from last frame is undone here; ShowMove re-applies it while the move lasts.
	Mesh->SetRelativeLocation(FVector::ZeroVector);

	PlayLocomotion(Pose);
}

void AFootballPlayerVisual::PlayLocomotion(const FFootballBodyPose& Pose)
{
	// Clip speeds at this mesh scale (m/s), so play rate keeps the feet planted.
	constexpr float WalkClipSpeed = 1.7f * 1.1f;
	constexpr float JogClipSpeed = 3.8f * 1.1f;

	const FVector LocalVel = GetActorRotation().UnrotateVector(Pose.Velocity);
	const float Speed = LocalVel.Size2D() / 100.f;

	// Hysteresis so the clip doesn't flicker at the thresholds.
	const bool bWasIdle = CurrentAnim == IdleAnim;
	const bool bWasJog = CurrentAnim == JogFwd || CurrentAnim == JogBwd || CurrentAnim == JogLeft || CurrentAnim == JogRight;
	const float IdleBelow = bWasIdle ? 0.35f : 0.2f;
	const float JogAbove = bWasJog ? 2.0f : 2.4f;

	UAnimSequence* Want = IdleAnim;
	float Rate = 1.f;
	if (Speed > IdleBelow)
	{
		const bool bJog = Speed > JogAbove;
		const bool bForwardBack = FMath::Abs(LocalVel.X) >= FMath::Abs(LocalVel.Y);
		if (bForwardBack) Want = LocalVel.X >= 0 ? (bJog ? JogFwd : WalkFwd) : (bJog ? JogBwd : WalkBwd);
		else Want = LocalVel.Y >= 0 ? (bJog ? JogRight : WalkRight) : (bJog ? JogLeft : WalkLeft);
		Rate = FMath::Clamp(Speed / (bJog ? JogClipSpeed : WalkClipSpeed), 0.4f, 2.4f);
	}
	if (Want && Want != CurrentAnim)
	{
		Mesh->PlayAnimation(Want, true);
		CurrentAnim = Want;
	}
	Mesh->SetPlayRate(Rate);
}

void AFootballPlayerVisual::ReachFor(const AFootballPlayerVisual* Opponent, float DeltaSeconds)
{
	if (bRagdoll || !Opponent) return;
	const FVector Chest = Opponent->GetBodyMesh()->GetBoneLocation(ChestBone);
	const FVector Right = GetActorRightVector();
	for (const FName Hand : {HandL, HandR})
	{
		const float Side = Hand == HandR ? 1.f : -1.f;
		const FVector Target = Chest + Right * (14.f * Side) - GetActorForwardVector() * 8.f;
		const FVector HandPos = Mesh->GetBoneLocation(Hand);
		const FVector HandVel = Mesh->GetPhysicsLinearVelocity(Hand);
		const FVector Accel = (Target - HandPos) * 30.f - HandVel * 12.f; // gentle spring toward the chest
		Mesh->AddForce(Accel.GetClampedToMaxSize(1500.f), Hand, true);
	}
}

void AFootballPlayerVisual::ShowMove(uint8 Move, float Progress, int32 Side, const FVector& ToTackler, float DeltaSeconds)
{
	if (bRagdoll || Move == 0) return;
	const float P = FMath::Clamp(Progress, 0.f, 1.f);
	const FVector Left(0.f, -float(Side), 0.f); // local: +1 = his left = Unreal -Y
	FQuat Cue = FQuat::Identity;
	FVector Offset = FVector::ZeroVector;
	switch (Move)
	{
	case 1: // juke: a hard sideways lean and step to the side he's cutting to
	{
		const float E = FMath::Sin(PI * FMath::Clamp(P / 0.45f, 0.f, 1.f));
		Cue = Tilt(Left, 24.f * E);
		Offset = Left * 30.f * E;
		break;
	}
	case 2: // spin: the whole body turns through 360 degrees
	{
		const float T = FMath::SmoothStep(0.f, 1.f, FMath::Clamp((P - 0.08f) / 0.5f, 0.f, 1.f));
		Cue = FQuat(FVector::UpVector, FMath::DegreesToRadians(-360.f * float(Side) * T));
		break;
	}
	case 3: // stiff-arm: the arm on the tackler's side shoots out at him, body leaning away
	{
		const float E = P < 0.75f ? FMath::Clamp(P / 0.1f, 0.f, 1.f) : (1.f - P) / 0.25f;
		const FVector LocalTo = GetActorRotation().UnrotateVector(ToTackler);
		const bool bLeftArm = LocalTo.Y < 0.f;
		Cue = Tilt(-LocalTo, 10.f * E);
		const FName Hand = bLeftArm ? HandL : HandR;
		const FVector Shoulder = Mesh->GetBoneLocation(bLeftArm ? ShoulderL : ShoulderR);
		const FVector Target = Shoulder + ToTackler * 70.f * E;
		const FVector Accel = (Target - Mesh->GetBoneLocation(Hand)) * 60.f - Mesh->GetPhysicsLinearVelocity(Hand) * 14.f;
		Mesh->AddForce(Accel.GetClampedToMaxSize(4000.f), Hand, true);
		break;
	}
	case 4: // truck: shoulders dropped, driving through
	{
		const float E = FMath::Sin(PI * FMath::Clamp(P / 0.65f, 0.f, 1.f));
		Cue = Tilt(FVector::ForwardVector, 30.f * E);
		Offset = FVector(0.f, 0.f, -14.f * E);
		break;
	}
	case 5: // dive: laid out forward, going down
	{
		const float E = FMath::Clamp(P / 0.6f, 0.f, 1.f);
		Cue = Tilt(FVector::ForwardVector, 70.f * E);
		Offset = FVector(0.f, 0.f, -45.f * E);
		break;
	}
	default: break;
	}
	LeanPivot->SetRelativeRotation(LeanQuat * Cue);
	Mesh->SetRelativeLocation(Offset);
}

void AFootballPlayerVisual::Jolt(const FVector& Impulse)
{
	if (bRagdoll) return;
	Mesh->AddImpulse(Impulse.GetClampedToMaxSize(120.f), ChestBone, true); // velocity change, cm/s
}

void AFootballPlayerVisual::StartRagdoll(const FVector& Push)
{
	bRagdoll = true;
	PhysicalAnimation->SetStrengthMultiplyer(0.f);
	Mesh->SetAllBodiesSimulatePhysics(true);
	Mesh->SetSimulatePhysics(true);
	Mesh->AddImpulse(Push.GetClampedToMaxSize(4.f) * 120.f, ChestBone, true);
}

void AFootballPlayerVisual::EndRagdoll()
{
	bRagdoll = false;
	Mesh->SetSimulatePhysics(false);
	Mesh->SetAllBodiesSimulatePhysics(false);
	Mesh->AttachToComponent(LeanPivot, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f));
	EnableUpperBodyPhysics();
	PhysicalAnimation->SetStrengthMultiplyer(0.5f);
}
