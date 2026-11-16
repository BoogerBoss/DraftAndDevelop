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
const FName HandL(TEXT("hand_l"));
const FName HandR(TEXT("hand_r"));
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
	Data.OrientationStrength = 1200.f;
	Data.AngularVelocityStrength = 120.f;
	Data.PositionStrength = 0.f;
	Data.VelocityStrength = 0.f;
	PhysicalAnimation->ApplyPhysicalAnimationSettingsBelow(UpperBodyRoot, Data, false);
	Mesh->SetAllBodiesBelowSimulatePhysics(UpperBodyRoot, true, false);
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

	// Losing balance: the upper body's springs go soft.
	PhysicalAnimation->SetStrengthMultiplyer(0.2f + 0.8f * FMath::Clamp(Pose.Stability, 0.f, 1.f));

	PlayLocomotion(Pose);
}

void AFootballPlayerVisual::PlayLocomotion(const FFootballBodyPose& Pose)
{
	const FVector LocalVel = GetActorRotation().UnrotateVector(Pose.Velocity);
	const float Speed = LocalVel.Size2D() / 100.f; // m/s
	UAnimSequence* Want = IdleAnim;
	if (Speed > 0.5f)
	{
		if (FMath::Abs(LocalVel.X) >= FMath::Abs(LocalVel.Y)) Want = LocalVel.X >= 0 ? JogFwd : JogBwd;
		else Want = LocalVel.Y >= 0 ? JogRight : JogLeft;
	}
	if (Want && Want != CurrentAnim)
	{
		Mesh->PlayAnimation(Want, true);
		CurrentAnim = Want;
	}
	Mesh->SetPlayRate(Want == IdleAnim ? 1.f : FMath::Clamp(Speed / 3.8f, 0.6f, 2.2f));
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
		const FVector Accel = (Target - HandPos) * 60.f - HandVel * 10.f; // spring toward the chest
		Mesh->AddForce(Accel.GetClampedToMaxSize(4000.f), Hand, true);
	}
}

void AFootballPlayerVisual::Jolt(const FVector& Impulse)
{
	if (bRagdoll) return;
	Mesh->AddImpulse(Impulse.GetClampedToMaxSize(600.f), ChestBone, true);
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
