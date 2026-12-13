#include "FootballPlayerVisual.h"
#include "FootballUniforms.h"
#include "FootballField.h"

#include "FootballAnimInstance.h"
#include "FootballQbClips.h"
#include "FootballQbRokoko.h"

#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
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
const FName NumberBone(TEXT("spine_05")); // the jersey number's bone (3D roadmap step 6)
const FName HandL(TEXT("hand_l"));
const float PairStayUp = 0.3f; // s past the hit an attacker the sim keeps on his feet plays before blending out
const float GetUpFromRagdoll = 0.35f; // s: the ragdoll's pose fading into the get-up clip
const FName HandR(TEXT("hand_r"));
const FName ShoulderL(TEXT("upperarm_l"));
const FName ShoulderR(TEXT("upperarm_r"));
const FName ClavicleL(TEXT("clavicle_l"));
const FName ClavicleR(TEXT("clavicle_r"));
// Animation step 1, the floatiness fix: how much of the upper body is physics (the rest is the clip straight off).
constexpr float UpperBodyPhysicsWeight = 0.6f;
// The jersey number: cm out from the chest bone to the back's and the chest's surface (3D roadmap step 6).
constexpr float NumberBackOut = 17.f;
constexpr float NumberFrontOut = 19.f;
// -FootballOldAnim: the look before step 1 (one clip at a time, the old springs, no foot locking), to compare.
bool OldLook()
{
	static const bool bOld = FParse::Param(FCommandLine::Get(), TEXT("FootballOldAnim"));
	return bOld;
}

// The Meshy football player (art/player_meshy, re-skinned onto the mannequin skeleton), in team colours from
// M_PlayerTeam: the default since 2026-12-03. -FootballMannyPlayer: the old mannequin with its numbered plates instead.
bool MeshyLook()
{
	static const bool b = !FParse::Param(FCommandLine::Get(), TEXT("FootballMannyPlayer"));
	return b;
}
const TCHAR* const MeshyBodyPath = TEXT("/Game/Art/MeshyPlayer/SKM_MeshyPlayer.SKM_MeshyPlayer");
const TCHAR* const MeshyMaterialPath = TEXT("/Game/Art/MeshyPlayer/Materials/M_PlayerTeam.M_PlayerTeam");

// Tip the body toward a local direction (the same convention as the drive lean).
FQuat Tilt(const FVector& LocalDir, float Degrees)
{
	const FVector Axis = FVector::CrossProduct(FVector::UpVector, LocalDir.GetSafeNormal2D()).GetSafeNormal();
	return Axis.IsNearlyZero() ? FQuat::Identity : FQuat(Axis, FMath::DegreesToRadians(Degrees));
}
constexpr float MaxLeanDegrees = 16.f;
constexpr uint8 PostureFallen = 2;
// Carried through the hit (rulebook 18, "Falling with the hit"; Rob 2026-11-30: "a complete and blatant stop of
// momentum"): the sim takes half his speed on the frame he's grabbed and has him down a fifth of a second later. From
// the grab (held, in a contact clip, or going down) his drawn body's speed only comes down at CarryDecel - the run
// carries into the hit and through the fall - and the drawn body runs ahead of the sim's by the difference (at most
// CarrySlideMax), handed to the ragdoll; back on his feet and let go, it eases back under him.
constexpr float CarryDecel = 2800.f;   // cm/s^2: from a full sprint (8 m/s) to nothing in 0.29 s, 1.1 m (Rob 2026-11-30: a little too much)
constexpr float CarrySlideMax = 130.f; // cm
constexpr float CarryMaxSpeed = 1100.f; // cm/s
constexpr float CarryCreep = 25.f;
// Limp on the turf (Rob 2026-11-30: "limp bodies carry speed too long"): free for the fall itself, then the slide is
// damped (speed falls by about 1/e every 0.25 s: from 5 m/s, about 1.2 m more).
constexpr float RagdollSlideAfter = 0.25f; // s limp before the damping
constexpr float RagdollDamping = 4.f;      // 1/s
// A tackler who went down with his man (Rob 2026-11-30: "the end of the tackle animation the player immediately is
// standing again but should remain on the ground"): limp this long though the sim has him up, then his get-up.
constexpr float DrawnDownFor = 1.0f;      // cm/s: up and free, the gap closes at least this fast

// Animation step 3: the contact clips (Content/Animation/Contact; Scripts/retarget_contact.py). The windows below (s
// into each clip) were measured from the clips (root and pelvis height): where the hit lands, the jump leaves the
// ground, the slide drops, he's back on his feet.
const TCHAR* const ContactDir = TEXT("/Game/Animation/Contact/");
constexpr float GetUpLead = 0.9f;          // s: a get-up starts this long before the sim stands him up...
constexpr float GetUpAfter = 0.25f;        // ... and its clip finishes this long after
constexpr float TeleportCm = 150.f;        // a jump this far in a frame (a new play): the action is dropped
// The chest's front in spine_05's own frame (the mannequin standing): face down when it points at the ground.
const FVector ChestFrontLocal(0.124, 0.978, -0.171);

UAnimSequence* LoadClip(const TCHAR* Name)
{
	const FString Path = FString(ContactDir) + Name + TEXT(".") + Name;
	ConstructorHelpers::FObjectFinder<UAnimSequence> F(*Path);
	return F.Succeeded() ? F.Object : nullptr;
}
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

	// The number (3D roadmap step 6), front and back, on the upper spine so it turns, leans and falls with him.
	auto MakeNumber = [this](const TCHAR* Name, float Size) {
		UTextRenderComponent* Num = CreateDefaultSubobject<UTextRenderComponent>(Name);
		Num->SetupAttachment(Mesh, NumberBone);
		Num->SetHorizontalAlignment(EHTA_Center);
		Num->SetVerticalAlignment(EVRTA_TextCenter);
		Num->SetWorldSize(Size);
		Num->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Num->SetCastShadow(false);
		Num->SetText(FText::GetEmpty());
		return Num;
	};
	NumberBack = MakeNumber(TEXT("NumberBack"), 30.f);
	NumberFront = MakeNumber(TEXT("NumberFront"), 18.f);
	NumberShoulder[0] = MakeNumber(TEXT("NumberShoulderL"), 7.f);   // 2.75 in tall
	NumberShoulder[1] = MakeNumber(TEXT("NumberShoulderR"), 7.f);
	NumberHelmet = MakeNumber(TEXT("NumberHelmet"), 8.f);   // inside the helmet's scale (about 0.8): 2.5 in tall

	Helmet = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Helmet"));
	Helmet->SetupAttachment(Mesh, TEXT("head"));
	Helmet->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Helmet->SetGenerateOverlapEvents(false);
	Helmet->SetVisibility(false);
	HelmetLiner = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HelmetLiner"));
	HelmetLiner->SetupAttachment(Helmet);
	HelmetLiner->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HelmetLiner->SetGenerateOverlapEvents(false);
	HelmetLiner->SetVisibility(false);

	Visor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Visor"));
	Visor->SetupAttachment(Helmet);
	Visor->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Visor->SetGenerateOverlapEvents(false);
	Visor->SetCastShadow(false);
	Visor->SetVisibility(false);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded()) Visor->SetStaticMesh(Cube.Object);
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

	// Step 3: F B L R = the other man in front, behind, on his left, on his right.
	const TCHAR* Dirs[4] = {TEXT("F"), TEXT("B"), TEXT("L"), TEXT("R")};
	for (int32 i = 0; i < 4; ++i)
	{
		TackledBy[i] = LoadClip(*FString::Printf(TEXT("M_relaxed_ragdoll_tackle_run_%s_Lfoot_V"), Dirs[i]));
		ShovedBy[i] = LoadClip(*FString::Printf(TEXT("M_relaxed_ragdoll_shove_stand_%s_V"), Dirs[i]));
	}
	// The tackler diving in (Rob 2026-12-08): Meshy's diving tackle, retargeted (art/moves/retarget_meshy_clip.py), in place:
	// the launch (0.8 s), flat out, the chest down (1.17), the slide. Before it, a contact clip's dive.
	{
		ConstructorHelpers::FObjectFinder<UAnimSequence> D(TEXT("/Game/Animation/Moves/Move_DiveTackle.Move_DiveTackle"));
		TackleDive = D.Succeeded() ? D.Object.Get() : LoadClip(TEXT("M_relaxed_ragdoll_tackle_run_F_Lfoot_A"));
		ConstructorHelpers::FObjectFinder<UAnimSequence> C(TEXT("/Game/Animation/Moves/Move_Catch.Move_Catch"));
		CatchClip = C.Succeeded() ? C.Object : nullptr;
	}
	ShoveAt = LoadClip(TEXT("M_relaxed_ragdoll_shove_stand_F_A"));
	GetUpFaceDown = LoadClip(TEXT("M_ragdoll_getup_stand_F"));
	GetUpFaceUp = LoadClip(TEXT("M_ragdoll_getup_stand_B"));
	// The hurdle (Rob 2026-12-08): Meshy's running leap over an obstacle, retargeted (art/moves/retarget_meshy_clip.py;
	// Scripts/import_moves.py), in place, 0.87 s: off the left foot, and the same mirrored off the right. Before it, the
	// engine's traversal hurdle (a vault, a hand down on the ground).
	{
		ConstructorHelpers::FObjectFinder<UAnimSequence> L(TEXT("/Game/Animation/Moves/Move_Hurdle_OffL.Move_Hurdle_OffL"));
		ConstructorHelpers::FObjectFinder<UAnimSequence> R(TEXT("/Game/Animation/Moves/Move_Hurdle_OffR.Move_Hurdle_OffR"));
		HurdleClip[0] = L.Succeeded() ? L.Object : nullptr;
		HurdleClip[1] = R.Succeeded() ? R.Object : nullptr;
	}
	SlideClip = LoadClip(TEXT("M_Neutral_Slide_FootOut_Into_Lfoot"));
	// The QB's drops and throw (art/qb/make_qb_anims.py, imported by Scripts/import_qb_anims.py).
	for (int32 i = 0; i <= QbClipShuffle; ++i)
	{
		const FString Name = i < QbClipThrow ? FString(QbDrops[i].Name) : FString(i == QbClipThrow ? TEXT("QB_Throw") : TEXT("QB_Shuffle"));
		ConstructorHelpers::FObjectFinder<UAnimSequence> F(*FString::Printf(TEXT("/Game/Animation/QB/%s.%s"), *Name, *Name));
		QbClips[i] = F.Succeeded() ? F.Object : nullptr;
	}
	ConstructorHelpers::FObjectFinder<UAnimSequence> Mocap(TEXT("/Game/Animation/QB/QB_ThrowMocap.QB_ThrowMocap"));
	QbMixamoThrow = Mocap.Succeeded() ? Mocap.Object : nullptr;
	ConstructorHelpers::FObjectFinder<UAnimSequence> Rokoko(TEXT("/Game/Animation/QB/QB_ThrowRokoko.QB_ThrowRokoko"));
	QbRokokoThrow = Rokoko.Succeeded() ? Rokoko.Object : nullptr;
	for (int32 k = 0; k < UE_ARRAY_COUNT(QbRokokoDrops); ++k)
	{
		const FString Name = QbRokokoDrops[k].Name;
		ConstructorHelpers::FObjectFinder<UAnimSequence> F(*FString::Printf(TEXT("/Game/Animation/QB/%s.%s"), *Name, *Name));
		QbRokokoDrop[k] = F.Succeeded() ? F.Object : nullptr;
	}
}

void AFootballPlayerVisual::BeginPlay()
{
	Super::BeginPlay();
	if (MeshyLook())
		if (USkeletalMesh* Body = LoadObject<USkeletalMesh>(nullptr, MeshyBodyPath)) Mesh->SetSkeletalMeshAsset(Body);
	QbMocapThrow = FootballQbThrow() == EFootballQbThrow::Rokoko ? QbRokokoThrow : FootballQbThrow() == EFootballQbThrow::Mixamo ? QbMixamoThrow : nullptr;
	if (QbMocapThrow) QbClips[QbClipThrow] = QbMocapThrow;
	if (FootballRokokoDrops())
		for (int32 k = 0; k < UE_ARRAY_COUNT(QbRokokoDrops); ++k)
			if (QbRokokoDrop[k]) QbClips[QbRokokoDropAt[k]] = QbRokokoDrop[k];
	if (OldLook())
	{
		Mesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
		if (IdleAnim) Mesh->PlayAnimation(IdleAnim, true);
		CurrentAnim = IdleAnim;
		PhysicalAnimation->SetSkeletalMeshComponent(Mesh);
		EnableUpperBodyPhysics();
		return;
	}
	// The pose is built in C++ (FootballAnimInstance: crossfades, foot locking), no Animation Blueprint.
	Mesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
	Mesh->SetAnimInstanceClass(UFootballAnimInstance::StaticClass());
	CurrentAnim = IdleAnim;
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance())) A->SetLocomotion(IdleAnim, 1.f);
	PhysicalAnimation->SetSkeletalMeshComponent(Mesh);
	EnableUpperBodyPhysics();
	PlaceNumbers();
}

// The number's place on the chest bone, worked out from the reference pose (component space: the mannequin faces +Y, up
// +Z): the back number out of his back (-Y), the front one out of his chest, a little lower. A text render reads from
// its +X side, so each is turned to look out of the body.
void AFootballPlayerVisual::PlaceNumbers()
{
	const USkeletalMesh* Asset = Mesh->GetSkeletalMeshAsset();
	if (!Asset) return;
	const FReferenceSkeleton& Ref = Asset->GetRefSkeleton();
	int32 Bone = Ref.FindBoneIndex(NumberBone);
	if (Bone == INDEX_NONE) return;
	FTransform BoneCs = FTransform::Identity;
	for (int32 B = Bone; B != INDEX_NONE; B = Ref.GetParentIndex(B)) BoneCs = BoneCs * Ref.GetRefBonePose()[B];
	// Each Meshy body's jersey, measured (art/player_meshy/make_trim.py -> fbx/trim.json, 2026-12-07): how far its chest and
	// back stand out of spine_05 (the furthest point under each number's face), and the sleeve numbers' spots - on the shoulder above the sleeve
	// stripes, on the arm's outer side (component space, cm; the directions are the mannequin's A-pose, shared by all).
	// The mannequin look keeps the old fixed offsets.
	// Direction C (make_trim.py, 2026-12-07): each chest and back number tailored to its panel - the front's top 2.5 in under
	// the collar's V, the back's 5 in under the back of the collar (room for a name bar), 8 in and 10 in tall unless the panel
	// is too narrow; Down: the centre under spine_05 (cm). All four sit centred across within 0.1 in, so no sideways offset.
	struct FBodyNumbers { const TCHAR* Body; float FrontOut, BackOut; FVector L, R; float FrontDown, BackDown, FrontH, BackH; };
	static const FBodyNumbers Bodies[] = {
		{TEXT("SKM_MeshyWR"), 12.93f, 17.18f, FVector(29.57f, -2.23f, 162.97f), FVector(-29.68f, -2.22f, 162.79f), 1.65f, 2.99f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyWR_v1"), 12.93f, 17.18f, FVector(29.57f, -2.23f, 162.97f), FVector(-29.68f, -2.22f, 162.79f), 1.65f, 2.99f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyRB"), 18.49f, 15.83f, FVector(32.92f, -4.21f, 150.25f), FVector(-32.98f, -4.20f, 150.14f), 3.06f, 5.6f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyLB"), 13.53f, 19.51f, FVector(33.01f, 0.71f, 150.33f), FVector(-33.94f, 0.95f, 147.91f), 5.9f, 8.27f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyOL"), 21.41f, 18.89f, FVector(35.75f, -5.53f, 151.15f), FVector(-34.35f, -5.41f, 147.63f), 8.19f, 10.35f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyQB"), 15.17f, 13.07f, FVector(26.97f, -4.58f, 144.74f), FVector(-27.62f, -4.60f, 145.29f), 8.45f, 11.96f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyDL"), 17.53f, 15.04f, FVector(30.73f, -3.96f, 142.71f), FVector(-32.11f, -3.94f, 142.31f), 2.53f, 5.75f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyPlayer"), 17.84f, 16.68f, FVector(33.78f, -4.98f, 150.53f), FVector(-33.62f, -5.04f, 151.66f), 14.f, 8.f, 20.3f, 25.4f},   // old body: its panel doesn't measure
	};
	const FBodyNumbers* Body = nullptr;
	for (const FBodyNumbers& B : Bodies)
		if (Asset->GetName() == B.Body) Body = &B;
	constexpr float Gap = 1.f;   // the number's face off the jersey (cm)
	auto Place = [&](UTextRenderComponent* Num, float Out, float Down, float Yaw) {
		const FVector At = BoneCs.GetLocation() + FVector(0.f, Out, -Down);
		const FTransform Cs(FRotator(0.f, Yaw, 0.f), At);
		Num->SetRelativeTransform(Cs.GetRelativeTransform(BoneCs));
	};
	Place(NumberBack, Body ? -(Body->BackOut + Gap) : -NumberBackOut, Body ? Body->BackDown : 8.f, -90.f);
	Place(NumberFront, Body ? Body->FrontOut + Gap : NumberFrontOut, Body ? Body->FrontDown : 14.f, 90.f);
	for (int32 I = 0; I < 4; ++I) NumberAt[I] = NumberFacing[I] = NumberUp[I] = FLinearColor(0.f, 0.f, 0.f, 0.f);
	if (!Body) return;
	// The numbers in the jersey (Rob 2026-12-07: printed on, not standing off it): the same spots, on the surface. Chest 8 in
	// tall, back 10 in (the league's minimums); each prints through the body's curve up to 4 in behind its centre (the
	// chest's sides, the stomach) but only where the jersey faces it.
	const FVector Spine = BoneCs.GetLocation();
	auto Lc = [](const FVector& V, float W) { return FLinearColor(float(V.X), float(V.Y), float(V.Z), W); };
	NumberAt[0] = Lc(Spine + FVector(0.f, Body->FrontOut, -Body->FrontDown), Body->FrontH);
	NumberFacing[0] = FLinearColor(0.f, 1.f, 0.f, 10.f);
	NumberAt[1] = Lc(Spine + FVector(0.f, -Body->BackOut, -Body->BackDown), Body->BackH);
	NumberFacing[1] = FLinearColor(0.f, -1.f, 0.f, 10.f);
	NumberUp[0] = NumberUp[1] = FLinearColor(0.f, 0.f, 1.f, 0.f);
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const FName ArmBone = Side == 0 ? FName(TEXT("upperarm_l")) : FName(TEXT("upperarm_r"));
		const int32 Arm = Ref.FindBoneIndex(ArmBone);
		if (Arm == INDEX_NONE) continue;
		FTransform ArmCs = FTransform::Identity;
		for (int32 B = Arm; B != INDEX_NONE; B = Ref.GetParentIndex(B)) ArmCs = ArmCs * Ref.GetRefBonePose()[B];
		const FVector Out(Side == 0 ? 0.7976f : -0.7976f, -0.0208f, 0.6028f);
		const FVector Up(Side == 0 ? -0.6032f : 0.6032f, -0.0274f, 0.7971f);
		const FTransform Cs(FRotationMatrix::MakeFromXZ(Out, Up).ToQuat(), (Side == 0 ? Body->L : Body->R) + Out * 0.6f);
		NumberShoulder[Side]->AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform, ArmBone);
		NumberShoulder[Side]->SetRelativeTransform(Cs.GetRelativeTransform(ArmCs));
		// In the jersey: 2.75 in tall, printing up to 1.5 in round the arm.
		NumberAt[2 + Side] = Lc(Side == 0 ? Body->L : Body->R, 7.f);
		NumberFacing[2 + Side] = Lc(Out, 4.f);
		NumberUp[2 + Side] = Lc(Up, 0.f);
	}
}

void AFootballPlayerVisual::SetUniform(const FLinearColor& Jersey, const FLinearColor& Trim, int32 Number)
{
	SetUniform(Jersey, Trim, Number, Jersey, Trim, -1);
}

void AFootballPlayerVisual::SetUniform(const FLinearColor& Jersey, const FLinearColor& Trim, int32 Number,
									   const FLinearColor& HelmetShell, const FLinearColor& HelmetTrim, int32 Logo)
{
	const bool bShow = Number >= 0;
	const FText Text = bShow ? FText::AsNumber(Number) : FText::GetEmpty();
	// The mannequin: the number in the jersey colour - its chest and back plates keep their own light or dark finish
	// (Paint Tint colours the limbs and trim), so the team colour is what reads on them; near black for a white jersey.
	// The Meshy body (its printed numbers painted out, art/player_meshy/clean_decals.py): on the jersey itself, so in the
	// trim colour as real jerseys have it, or white / near black when the trim is too close to the jersey to read.
	FLinearColor Ink = Jersey.GetLuminance() > 0.6f ? FLinearColor(0.02f, 0.02f, 0.03f) : Jersey;
	if (MeshyLook())
	{
		const float Gap = FMath::Abs(Trim.GetLuminance() - Jersey.GetLuminance());
		Ink = Gap > 0.15f ? Trim : Jersey.GetLuminance() > 0.3f ? FLinearColor(0.02f, 0.02f, 0.03f) : FLinearColor(0.9f, 0.9f, 0.9f);
	}
	// A measured Meshy body has its numbers drawn into the jersey (PlaceNumbers); the text cards are for the rest.
	const bool bPrinted = MeshyLook() && NumberAt[0].A > 0.f;
	for (UTextRenderComponent* Num : {NumberBack.Get(), NumberFront.Get(), NumberShoulder[0].Get(), NumberShoulder[1].Get()})
	{
		const bool bSleeve = Num == NumberShoulder[0] || Num == NumberShoulder[1];
		Num->SetText(Text);
		Num->SetTextRenderColor(Ink.ToFColor(false));   // the text material reads the colour as linear: no sRGB step (with it dark trims came out pale)
		Num->SetVisibility(bShow && !bPrinted && (!bSleeve || MeshyLook()));
	}
	// The helmet's number on its shell: the helmet's trim colour, or white / near black when that's too close to the shell.
	const bool bHelmetNumber = bShow && Helmet->IsVisible();
	const float HelmetGap = FMath::Abs(HelmetTrim.GetLuminance() - HelmetShell.GetLuminance());
	const FLinearColor HelmetInk = HelmetGap > 0.15f ? HelmetTrim
		: HelmetShell.GetLuminance() > 0.3f ? FLinearColor(0.02f, 0.02f, 0.03f) : FLinearColor(0.9f, 0.9f, 0.9f);
	NumberHelmet->SetText(Text);
	NumberHelmet->SetTextRenderColor(HelmetInk.ToFColor(false));
	NumberHelmet->SetVisibility(bHelmetNumber && !bPrinted);
	if (MeshyLook())
	{
		// The league's colours on M_PlayerTeam: Primary the jersey (and socks, gloves, helmet shell), Secondary the
		// trim (pants, stripes, facemask). SetTeam made the instance (with its own defaults for the drill modes).
		if (UMaterialInstanceDynamic* Mid = Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(0)))
		{
			Mid->SetVectorParameterValue(TEXT("Primary"), Jersey);
			Mid->SetVectorParameterValue(TEXT("Secondary"), Trim);
			Mid->SetScalarParameterValue(TEXT("Number"), bShow && bPrinted ? float(Number) : -1.f);
			Mid->SetVectorParameterValue(TEXT("NumberInk"), Ink);
			Mid->SetScalarParameterValue(TEXT("FitOn"), bFitOn ? 1.f : 0.f);
			Mid->SetScalarParameterValue(TEXT("FabricOn"), bFitOn ? 1.f : 0.f);   // jersey v2 step 2 (add_jersey_fabric.py): with the fit, off with -FootballJerseyV1
			Mid->SetVectorParameterValue(TEXT("FitShoulderL"), FitShoulderL);
			Mid->SetVectorParameterValue(TEXT("FitShoulderR"), FitShoulderR);
			Mid->SetVectorParameterValue(TEXT("FitBody"), FitBody);
			for (int32 I = 0; I < 4; ++I)
			{
				Mid->SetVectorParameterValue(*FString::Printf(TEXT("NumC%d"), I), NumberAt[I]);
				Mid->SetVectorParameterValue(*FString::Printf(TEXT("NumN%d"), I), NumberFacing[I]);
				Mid->SetVectorParameterValue(*FString::Printf(TEXT("NumV%d"), I), NumberUp[I]);
			}
		}
		ColourHelmet(HelmetShell, HelmetTrim, Logo);
		// The helmet's number on its shell's material (M_FootballHelmet, the back of the shell).
		const int32 ShellSlot = Helmet->GetStaticMesh() ? Helmet->GetMaterialIndex(TEXT("M_Helmet_Shell")) : INDEX_NONE;
		if (UMaterialInstanceDynamic* Shell = ShellSlot != INDEX_NONE ? Cast<UMaterialInstanceDynamic>(Helmet->GetMaterial(ShellSlot)) : nullptr)
		{
			Shell->SetScalarParameterValue(TEXT("HelmetNumber"), bHelmetNumber && bPrinted ? float(Number) : -1.f);
			Shell->SetVectorParameterValue(TEXT("HelmetNumberInk"), HelmetInk);
		}
		return;
	}
	// The mannequin's two materials ("Paint Tint"): the body in the jersey, the joints in the trim.
	if (UniformMids.Num() == 0)
		for (int32 Slot = 0; Slot < Mesh->GetNumMaterials(); ++Slot)
			UniformMids.Add(Mesh->CreateDynamicMaterialInstance(Slot));
	for (int32 Slot = 0; Slot < UniformMids.Num(); ++Slot)
		if (UniformMids[Slot]) UniformMids[Slot]->SetVectorParameterValue(TEXT("Paint Tint"), Slot == 0 ? Jersey : Trim);
}

void AFootballPlayerVisual::SetKit(const FUniformKit& Kit, int32 Logo)
{
	static const bool bOld = FParse::Param(FCommandLine::Get(), TEXT("FootballJerseyV1"));
	UMaterialInstanceDynamic* Mid = MeshyLook() ? Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(0)) : nullptr;
	if (!Mid) return;
	const bool bOn = Kit.bValid && !bOld && bFitOn;
	Mid->SetScalarParameterValue(TEXT("KitOn"), bOn ? 1.f : 0.f);
	if (!bOn) return;
	auto Styled = [](const FLinearColor& C, float Style) { return FLinearColor(C.R, C.G, C.B, Style); };
	Mid->SetVectorParameterValue(TEXT("KitPants"), Kit.Pants);
	Mid->SetVectorParameterValue(TEXT("KitSocks"), Kit.Socks);
	Mid->SetVectorParameterValue(TEXT("KitCollar"), Kit.Collar);
	Mid->SetVectorParameterValue(TEXT("KitSleeve"), Styled(Kit.Sleeve, float(Kit.SleeveStyle)));
	Mid->SetVectorParameterValue(TEXT("KitSleeve2"), Kit.Sleeve2);
	Mid->SetVectorParameterValue(TEXT("KitPantsStripe"), Styled(Kit.PantsStripe, Kit.bPantsStripe ? 1.f : 0.f));
	Mid->SetVectorParameterValue(TEXT("KitSockStripe"), Styled(Kit.SockStripe, Kit.bSockStripe ? 1.f : 0.f));
	Mid->SetVectorParameterValue(TEXT("KitGlove"), Styled(Kit.Jersey, 1.f));
	Mid->SetVectorParameterValue(TEXT("KitLeg"), KitLeg);
	Mid->SetVectorParameterValue(TEXT("KitArm"), KitArm);
	Mid->SetVectorParameterValue(TEXT("NumberInk"), Kit.Numbers);
	// The helmet: the shell, the facemask, the stripe in its own colour and width, the logo, the shine.
	ColourHelmet(Kit.Shell, Kit.Facemask, Kit.bLogo ? Logo : -1);
	const int32 ShellSlot = Helmet->GetStaticMesh() ? Helmet->GetMaterialIndex(TEXT("M_Helmet_Shell")) : INDEX_NONE;
	if (UMaterialInstanceDynamic* Shell = ShellSlot != INDEX_NONE ? Cast<UMaterialInstanceDynamic>(Helmet->GetMaterial(ShellSlot)) : nullptr)
	{
		static const float Half[4] = {0.f, 2.4f, 1.2f, 4.5f};   // none, single, double (thin for now), wide: cm either side
		Shell->SetVectorParameterValue(TEXT("StripeColour"), Kit.HelmetStripe);
		Shell->SetScalarParameterValue(TEXT("StripeHalf"), Half[FMath::Clamp(Kit.HelmetStripeStyle, 0, 3)]);
		static const float Rough[3] = {0.22f, 0.62f, 0.08f};    // gloss, matte, chrome
		Shell->SetScalarParameterValue(TEXT("Roughness"), Rough[FMath::Clamp(Kit.Finish, 0, 2)]);
	}
}

void AFootballPlayerVisual::SetGear(int32 Key, const FUniformKit& Kit)
{
	static const bool bOld = FParse::Param(FCommandLine::Get(), TEXT("FootballJerseyV1"));
	Visor->SetVisibility(false);
	UMaterialInstanceDynamic* Mid = MeshyLook() ? Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(0)) : nullptr;
	if (!Mid) return;
	if (bOld || !Kit.bValid || !bFitOn)
	{
		Mid->SetVectorParameterValue(TEXT("GearSleeve"), FLinearColor(0.f, 0.f, 0.f, 0.f));
		Mid->SetVectorParameterValue(TEXT("GearCleat"), FLinearColor(0.f, 0.f, 0.f, 0.f));
		Mid->SetVectorParameterValue(TEXT("GearTowel"), FLinearColor(0.f, 0.f, 0.f, 0.f));
		return;
	}
	FRandomStream R(Key * 7919 + 101);
	const FLinearColor Black(0.015f, 0.015f, 0.017f), White = FootballTeams::RoadWhite;
	const bool bQB = BodySlot == 0, bSkill = BodySlot >= 1 && BodySlot <= 9, bLine = BodySlot >= 13;
	auto Pick = [&](std::initializer_list<TPair<float, FLinearColor>> Options) {
		float Total = 0.f;
		for (const auto& O : Options) Total += O.Key;
		float X = R.FRand() * Total;
		for (const auto& O : Options) { if ((X -= O.Key) <= 0.f) return O.Value; }
		return Options.begin()->Value;
	};
	// The gloves: his jersey's colour, the numbers', white or black.
	const FLinearColor Glove = Pick({{0.4f, Kit.Jersey}, {0.25f, Kit.Numbers}, {0.2f, White}, {0.15f, Black}});
	Mid->SetVectorParameterValue(TEXT("KitGlove"), FLinearColor(Glove.R, Glove.G, Glove.B, 1.f));
	// Arm sleeves: skill players often, linemen seldom; both arms, one, or the forearms.
	const float SleeveOdds = bSkill ? 0.55f : bLine ? 0.2f : 0.35f;
	float Style = 0.f;
	if (R.FRand() < SleeveOdds) Style = float(R.RandRange(0, 9) < 5 ? 1 : R.RandRange(0, 9) < 6 ? 4 : R.RandRange(2, 3));
	const FLinearColor Sleeve = Pick({{0.45f, Kit.Jersey}, {0.3f, Black}, {0.25f, White}});
	Mid->SetVectorParameterValue(TEXT("GearSleeve"), FLinearColor(Sleeve.R, Sleeve.G, Sleeve.B, Style));
	// The cleats: black, white, or a team colour.
	const FLinearColor Cleat = Pick({{0.5f, Black}, {0.3f, White}, {0.2f, Kit.Numbers}});
	Mid->SetVectorParameterValue(TEXT("GearCleat"), FLinearColor(Cleat.R, Cleat.G, Cleat.B, 1.f));
	// A towel tucked in at the front of the waist on his right (drawn on the pants): white, now and then his jersey's colour.
	const float TowelOdds = bQB ? 0.8f : bSkill ? 0.35f : 0.1f;
	const FLinearColor TowelC = R.FRand() < 0.8f ? FLinearColor(0.8f, 0.8f, 0.78f) : Kit.Jersey;
	Mid->SetVectorParameterValue(TEXT("GearTowel"), FLinearColor(TowelC.R, TowelC.G, TowelC.B, R.FRand() < TowelOdds ? 1.f : 0.f));
	// A smoked visor inside the facemask (helmet space: +Y forward, cm), over the eyes.
	static const bool bAllVisors = FParse::Param(FCommandLine::Get(), TEXT("FootballVisorAll"));
	if (Helmet->IsVisible() && (R.FRand() < (bLine ? 0.1f : 0.25f) || bAllVisors))
	{
		Visor->AttachToComponent(Helmet, FAttachmentTransformRules::KeepRelativeTransform);
		Visor->SetRelativeTransform(FTransform(FRotator(-10.f, 0.f, 0.f), FVector(0.f, 15.5f, 1.4f), FVector(0.2f, 0.004f, 0.048f)));
		// The facemask's own glossy paint, near black: a smoked shield with the sky in it.
		const int32 MaskSlot = Helmet->GetMaterialIndex(TEXT("M_Helmet_Facemask"));
		UMaterialInterface* Paint = MaskSlot != INDEX_NONE ? Helmet->GetMaterial(MaskSlot) : nullptr;
		if (UMaterialInstanceDynamic* PaintMid = Cast<UMaterialInstanceDynamic>(Paint)) Paint = PaintMid->Parent;
		UMaterialInstanceDynamic* VM = Paint ? Visor->CreateDynamicMaterialInstance(0, Paint) : nullptr;
		if (VM)
		{
			// plain maps (no scuffs or stamped detail from the facemask's atlas): smooth, non-metal, glossy
			static UTexture* WhiteTex = LoadObject<UTexture>(nullptr, TEXT("/Engine/EngineResources/WhiteSquareTexture.WhiteSquareTexture"));
			static UTexture* BlackTex = LoadObject<UTexture>(nullptr, TEXT("/Engine/EngineResources/Black.Black"));
			static UTexture* Flat = LoadObject<UTexture>(nullptr, TEXT("/Engine/EngineMaterials/FlatNormal.FlatNormal"));
			if (WhiteTex) VM->SetTextureParameterValue(TEXT("AOTex"), WhiteTex);
			if (BlackTex) { VM->SetTextureParameterValue(TEXT("MetallicTex"), BlackTex); VM->SetTextureParameterValue(TEXT("BaseColorTex"), BlackTex); }
			if (Flat) VM->SetTextureParameterValue(TEXT("NormalTex"), Flat);
			VM->SetVectorParameterValue(TEXT("TeamColour"), FLinearColor(0.006f, 0.007f, 0.01f));
			VM->SetScalarParameterValue(TEXT("Roughness"), 0.06f);
		}
		Visor->SetVisibility(true);
	}
}

bool AFootballPlayerVisual::PreviewTeamKit(const FString& TeamId, int32 Set, int32 Number, const FString& Name)
{
	for (const FFootballTeamInfo& T : FootballTeams::All())
	{
		if (T.Id != TeamId) continue;
		const FUniformKit K = FootballUniforms::Set(T, Set);
		if (!K.bValid) return false;
		SetUniform(K.Jersey, K.Pants, Number, K.Shell, K.HelmetStripe, K.bLogo ? T.Logo : -1);
		SetKit(K, T.Logo);
		SetLettering(K.Font, K.Outline, K.Outline, K.bOutline ? 1 : 0, Name, FLinearColor(K.Nameplate.R, K.Nameplate.G, K.Nameplate.B, K.bNameplate ? 1.f : 0.f));
		SetGear((Set == 1 ? 1000 : 0) + Number, K);
		return true;
	}
	return false;
}

void AFootballPlayerVisual::SetLettering(int32 Font, FLinearColor Outline, FLinearColor Outline2, int32 Outlines, const FString& Name,
										 FLinearColor Plate)
{
	static const bool bOld = FParse::Param(FCommandLine::Get(), TEXT("FootballJerseyV1"));
	UMaterialInstanceDynamic* Mid = MeshyLook() ? Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(0)) : nullptr;
	if (!Mid) return;
	if (bOld) { Font = 0; Outlines = 0; Plate.A = 0.f; }
	Mid->SetScalarParameterValue(TEXT("Font"), float(FMath::Clamp(Font, 0, 3)));
	Mid->SetVectorParameterValue(TEXT("NumOutline"), FLinearColor(Outline.R, Outline.G, Outline.B, float(FMath::Clamp(Outlines, 0, 2))));
	Mid->SetVectorParameterValue(TEXT("NumOutline2"), Outline2);
	// The letters as atlas cells: A-Z 0-25, ' 26, . 27, - 28; a space is a blank cell (-2: skipped but keeps its width)
	float Codes[12];
	for (float& C : Codes) C = -1.f;
	const FString Up = bOld ? FString() : Name.ToUpper();
	int32 N = 0;
	for (int32 I = 0; I < Up.Len() && N < 12; ++I)
	{
		const TCHAR Ch = Up[I];
		if (Ch >= 'A' && Ch <= 'Z') Codes[N++] = float(Ch - 'A');
		else if (Ch == TEXT('\'')) Codes[N++] = 26.f;
		else if (Ch == '.') Codes[N++] = 27.f;
		else if (Ch == '-') Codes[N++] = 28.f;
		else if (Ch == ' ' && N > 0) Codes[N++] = 99.f;   // past the atlas: an empty cell
	}
	Mid->SetVectorParameterValue(TEXT("NameA"), FLinearColor(Codes[0], Codes[1], Codes[2], Codes[3]));
	Mid->SetVectorParameterValue(TEXT("NameB"), FLinearColor(Codes[4], Codes[5], Codes[6], Codes[7]));
	Mid->SetVectorParameterValue(TEXT("NameC"), FLinearColor(Codes[8], Codes[9], Codes[10], Codes[11]));
	Mid->SetVectorParameterValue(TEXT("NamePlate"), Plate);
}

void AFootballPlayerVisual::PreviewUniform(int32 Slot, bool bHome, FLinearColor Jersey, FLinearColor Trim, int32 Number,
										   FLinearColor HelmetShell, FLinearColor HelmetTrim, int32 Logo)
{
	if (USkeletalMesh* Body = LoadObject<USkeletalMesh>(nullptr, MeshyBodyPath)) Mesh->SetSkeletalMeshAsset(Body);
	PlaceNumbers();
	SetBodyForSlot(Slot);
	SetTeam(bHome);
	SetUniform(Jersey, Trim, Number, HelmetShell, HelmetTrim, Logo);
	TeamDisc->SetVisibility(false);
}

void AFootballPlayerVisual::SetBodyScale(float Scale)
{
	Mesh->SetRelativeScale3D(FVector(Scale));
}

void AFootballPlayerVisual::SetBodyForSlot(int32 Slot, EBodyRole As)
{
	if (!MeshyLook()) return;
	// Each body and where its helmet sits (art/player_meshy/fit_helmet.py -> fbx/helmet_fit.json; component space, cm).
	struct FBodyKind { const TCHAR* Path; float HelmetScale; FVector HelmetAt; float HelmetTilt; float HelmetSquash; const TCHAR* Liner; };
	// Scale, place, tilt about X (deg). Fitted 2026-12-07: the ear hole over the ear, then the smallest helmet that clears the skull.
	// Direction C (tight): the ear hole may sit 0.4 in above or below the ear, and the facemask must stand 1.25 in or more off the
	// nose (fit_helmet.py): RB and LB come out smaller and snugger, facemasks 1.53 / 1.45 in off the nose; the WR is unchanged (2.14 in).
// Snug (2026-12-08, Rob's helmet items 1-3): the shell clears the skull by a squashed pad (0.55 in) instead of floating on
	// it, the front rim 0.5-1.25 in over the brow, the facemask 1.25-1.8 in off the nose, and the shell's height squashed
	// (these heads are flatter on top than the helmet is tall inside) where that still clears. Facemasks 1.66 / 1.54 / 1.34 /
	// 1.3 in off the nose (WR / RB / LB / OL), rims 0.5-0.8 in over the brow; the padding (about 1 in) fills the rest.
#define HELMET_WR 0.78f, FVector(0.f, -0.78f, 187.75f), 0.f, 1.00f
#define HELMET_RB 0.79f, FVector(0.f, 0.05f, 175.57f), 6.f, 1.00f
#define HELMET_LB 0.74f, FVector(0.f, 1.06f, 171.83f), 6.f, 1.00f
#define HELMET_OL 0.78f, FVector(0.f, -2.05f, 172.46f), 0.f, 0.96f
#define HELMET_QB 0.75f, FVector(0.f, -0.98f, 168.75f), -3.f, 1.00f   // the QB (2026-12-08): facemask 1.79 in off the nose
#define HELMET_DL 0.75f, FVector(0.f, 1.27f, 165.63f), 9.f, 0.96f   // the defensive tackle (2026-12-08): facemask 1.56 in off the nose, crown room 0.87 in
#define LINER(B) TEXT("/Game/Art/Equipment/Helmet/SM_HelmetLiner_" #B ".SM_HelmetLiner_" #B)
	// The WR with its waist filled out (art/player_meshy/fix_wr_waist.py, Rob 2026-12-13); -FootballOldWR: Meshy's as it was.
	static const bool bOldWR = FParse::Param(FCommandLine::Get(), TEXT("FootballOldWR"));
	static const FBodyKind WR = {bOldWR ? TEXT("/Game/Art/MeshyPlayer/SKM_MeshyWR_v1.SKM_MeshyWR_v1")
		: TEXT("/Game/Art/MeshyPlayer/SKM_MeshyWR.SKM_MeshyWR"), HELMET_WR, LINER(WR)};
	static const FBodyKind RB = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyRB.SKM_MeshyRB"), HELMET_RB, LINER(RB)};
	static const FBodyKind LB = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyLB.SKM_MeshyLB"), HELMET_LB, LINER(LB)};
	static const FBodyKind OL = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyOL.SKM_MeshyOL"), HELMET_OL, LINER(OL)};
	static const FBodyKind QB = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyQB.SKM_MeshyQB"), HELMET_QB, LINER(QB)};
	static const FBodyKind DL = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyDL.SKM_MeshyDL"), HELMET_DL, LINER(DL)};
#undef LINER
#undef HELMET_WR
#undef HELMET_RB
#undef HELMET_LB
#undef HELMET_OL
#undef HELMET_QB
#undef HELMET_DL
	// Heights from the bodies' Meshy prompts (Rob 2026-12-07): the WR 6'1", the RB 5'10", the LB 6'3"; corners and safeties 6'0".
	const FBodyKind* Kind = nullptr;
	float HeightIn = 0.f;
	if (Slot == 0) { Kind = &QB; HeightIn = 75.f; }   // the QB (Meshy's, 2026-12-08) at 6'3"
	else if (As == EBodyRole::TightEnd) { Kind = &LB; HeightIn = 77.f; }   // a tight end: the LB body at 6'5" until the TE's comes
	else if (As == EBodyRole::Fullback) { Kind = &RB; HeightIn = 72.f; }   // the fullback: the RB body at 6'0"
	else if (Slot >= 1 && Slot <= 4) { Kind = &WR; HeightIn = 73.f; }
	else if (Slot >= 6 && Slot <= 9) { Kind = &WR; HeightIn = 72.f; }
	else if (Slot == 5) { Kind = &RB; HeightIn = 70.f; }
	else if (Slot >= 10 && Slot <= 12) { Kind = &LB; HeightIn = 75.f; }
	// The offensive line (Meshy's lineman, 2026-12-08) at 6'5"; the defensive line (Meshy's defensive tackle, 2026-12-08) at 6'4".
	else if (Slot >= 13 && Slot <= 17) { Kind = &OL; HeightIn = 77.f; }
	else if (Slot >= 18 && Slot <= 21) { Kind = &DL; HeightIn = 76.f; }
	// The facemask by position (football-helmet/tools/make_facemasks.py): open for the QB, receivers and DBs, the
	// lineman's cage for the linemen, the standard one (two short verticals) for the backs, tight ends and linebackers.
	FacemaskPath = As == EBodyRole::BySlot && (Slot <= 4 || (Slot >= 6 && Slot <= 9))
		? TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet_Open.SM_FootballHelmet_Open")
		: Slot >= 13 ? TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet_Cage.SM_FootballHelmet_Cage")
		: TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet.SM_FootballHelmet");
	if (!Kind) return;
	USkeletalMesh* Body = LoadObject<USkeletalMesh>(nullptr, Kind->Path);
	if (!Body) return;
	if (Mesh->GetSkeletalMeshAsset() == Body && BodySlot == Slot && BodyRole == As) return;   // already on
	BodySlot = Slot;
	BodyRole = As;
	Mesh->SetSkeletalMeshAsset(Body);
	// The asset stands as tall as its bounds (feet on the ground, A-pose: the head is the top).
	const float AssetIn = float(Body->GetBounds().BoxExtent.Z) * 2.f / 2.54f;
	if (AssetIn > 1.f) Mesh->SetRelativeScale3D(FVector(HeightIn / AssetIn));
	AssetHeightCm = AssetIn * 2.54f;
	// The build each body was made at (its Meshy prompt's height and a weight for it: the WR 6'1" 200 lb, the RB 5'10"
	// 210 lb, the LB 6'3" 240 lb), as body mass index.
	// The QB, line and rushers (2026-12-08) at typical builds for their prompts: the QB 6'3" 225 lb, the lineman 6'5" 315 lb,
	// the defensive tackle 6'4" 305 lb.
	AssetBmi = Kind == &WR ? 26.4f : Kind == &RB ? 30.1f : Kind == &QB ? 28.1f : Kind == &OL ? 37.4f : Kind == &DL ? 37.1f : 30.0f;
	// A new mesh means new physics bodies and a new reference pose: the springs and the numbers again.
	PhysicalAnimation->SetSkeletalMeshComponent(Mesh);
	EnableUpperBodyPhysics();
	PlaceNumbers();
	PlaceHelmet(Kind->HelmetScale, Kind->HelmetAt, Kind->HelmetTilt, Kind->HelmetSquash, Kind->Liner);
	// The jersey's hem over the hip joints, as each body's masks were cut (art/player_meshy/make_blank_masks.py; uniform-plan.md):
	// 7 in for the WR, RB and LB, 4.5 in for the OL and the QB, 0.4 in for the DL (his jersey hangs untucked in the model).
	PlaceFit(Slot, uint8(As), Kind == &OL || Kind == &QB ? 4.5f : Kind == &DL ? 0.4f : 7.f);
}

void AFootballPlayerVisual::PlaceFit(int32 Slot, uint8 RoleIn, float HemIn)
{
	static const bool bOld = FParse::Param(FCommandLine::Get(), TEXT("FootballJerseyV1"));
	bFitOn = false;
	const USkeletalMesh* Asset = Mesh->GetSkeletalMeshAsset();
	if (bOld || !Asset) return;
	const FReferenceSkeleton& Ref = Asset->GetRefSkeleton();
	auto At = [&](const TCHAR* Name, FVector& Out) {
		const int32 Bone = Ref.FindBoneIndex(Name);
		if (Bone == INDEX_NONE) return false;
		FTransform Cs = FTransform::Identity;
		for (int32 B = Bone; B != INDEX_NONE; B = Ref.GetParentIndex(B)) Cs = Cs * Ref.GetRefBonePose()[B];
		Out = Cs.GetLocation();
		return true;
	};
	FVector L, R, Chest, Neck, Hip;
	if (!At(TEXT("upperarm_l"), L) || !At(TEXT("upperarm_r"), R) || !At(TEXT("spine_05"), Chest) || !At(TEXT("neck_01"), Neck)
		|| !At(TEXT("thigh_l"), Hip)) return;
	// The cut and the pads by position (Rob 2026-12-13, jersey v2: linemen broad, receivers and DBs snug): the pads' size
	// is how far the jersey stands off over the shoulder caps, the cut how far the torso and sleeves hang off (+) or cling (-), cm.
	const EBodyRole As = EBodyRole(RoleIn);
	float Pad = 1.6f, Cut = 0.f;                                                    // the QB: small pads, a plain cut
	if (As == EBodyRole::TightEnd) { Pad = 2.6f; Cut = 0.4f; }
	else if (As == EBodyRole::Fullback) { Pad = 2.4f; Cut = 0.2f; }
	else if ((Slot >= 1 && Slot <= 4) || (Slot >= 6 && Slot <= 9)) { Pad = 1.1f; Cut = -0.6f; }   // receivers, corners, safeties
	else if (Slot == 5) { Pad = 2.0f; Cut = -0.2f; }                               // the back
	else if (Slot >= 10 && Slot <= 12) { Pad = 2.8f; Cut = 0.3f; }                 // linebackers: the biggest pads
	else if (Slot >= 13) { Pad = 2.4f; Cut = 1.2f; }                               // the line, both sides: broad and loose
	bLineman = Slot >= 13;
	FitShoulderL = FLinearColor(float(L.X), float(L.Y), float(L.Z), Pad);
	FitShoulderR = FLinearColor(float(R.X), float(R.Y), float(R.Z), Pad);
	FitBody = FLinearColor(float(Hip.Z) + HemIn * 2.54f, float(Chest.Z), float(Neck.Z), Cut);
	// The kit's landmarks (step 4): the leg's line, the knee and ankle; the elbow and the sleeve's cuff (cm out along the arm).
	FVector Knee, Ankle, Elbow;
	if (At(TEXT("calf_l"), Knee) && At(TEXT("foot_l"), Ankle) && At(TEXT("lowerarm_l"), Elbow))
	{
		KitLeg = FLinearColor(FMath::Abs(float(Hip.X)), float(Hip.Y), float(Knee.Z), float(Ankle.Z));
		KitArm = FLinearColor(float(Elbow.X), float(Elbow.Y), float(Elbow.Z), 0.45f * float(FVector::Dist(Elbow, L)));
	}
	bFitOn = true;
}

void AFootballPlayerVisual::PlaceHelmet(float Scale, const FVector& LocationCm, float TiltDeg, float Squash, const TCHAR* LinerPath)
{
	UStaticMesh* Shell = LoadObject<UStaticMesh>(nullptr, FacemaskPath);
	if (!Shell) Shell = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet.SM_FootballHelmet"));
	const USkeletalMesh* Asset = Mesh->GetSkeletalMeshAsset();
	if (!Shell || !Asset) return;
	const FReferenceSkeleton& Ref = Asset->GetRefSkeleton();
	const int32 Bone = Ref.FindBoneIndex(TEXT("head"));
	if (Bone == INDEX_NONE) return;
	FTransform BoneCs = FTransform::Identity;
	for (int32 B = Bone; B != INDEX_NONE; B = Ref.GetParentIndex(B)) BoneCs = BoneCs * Ref.GetRefBonePose()[B];
	const FTransform HelmetCs(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(TiltDeg)), LocationCm, FVector(Scale, Scale, Scale * Squash));
	Helmet->SetStaticMesh(Shell);
	Helmet->AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform, TEXT("head"));
	Helmet->SetRelativeTransform(HelmetCs.GetRelativeTransform(BoneCs));
	Helmet->SetVisibility(true);
	// The padding, in the helmet's own frame (no offset); none for a body without one.
	UStaticMesh* Liner = LinerPath ? LoadObject<UStaticMesh>(nullptr, LinerPath) : nullptr;
	HelmetLiner->SetStaticMesh(Liner);
	HelmetLiner->AttachToComponent(Helmet, FAttachmentTransformRules::KeepRelativeTransform);
	HelmetLiner->SetRelativeTransform(FTransform::Identity);
	HelmetLiner->SetVisibility(Liner != nullptr);
	// The number low on the back of the shell (trim.json, the helmet's own space: cm, before its scale), facing back.
	NumberHelmet->AttachToComponent(Helmet, FAttachmentTransformRules::KeepRelativeTransform);
	NumberHelmet->SetRelativeTransform(FTransform(FRotationMatrix::MakeFromXZ(FVector(0.1133f, -0.9898f, 0.0861f), FVector::ZAxisVector).ToQuat(),
												  FVector(0.f, -18.4f, 8.89f)));
}

void AFootballPlayerVisual::ColourHelmet(const FLinearColor& ShellColour, const FLinearColor& Facemask, int32 Logo)
{
	if (!Helmet->IsVisible() || !Helmet->GetStaticMesh()) return;
	// M_FootballHelmet's TeamColour (Scripts/import_helmet.py): the shell in the jersey, the facemask in the trim; the
	// trim slot (bumpers, pads, straps) keeps its own.
	const int32 ShellSlot = Helmet->GetMaterialIndex(TEXT("M_Helmet_Shell"));
	const int32 MaskSlot = Helmet->GetMaterialIndex(TEXT("M_Helmet_Facemask"));
	for (const int32 I : {ShellSlot, MaskSlot})
	{
		if (I == INDEX_NONE) continue;
		UMaterialInstanceDynamic* Mid = Cast<UMaterialInstanceDynamic>(Helmet->GetMaterial(I));
		if (!Mid) Mid = Helmet->CreateDynamicMaterialInstance(I);
		if (!Mid) continue;
		Mid->SetVectorParameterValue(TEXT("TeamColour"), I == ShellSlot ? ShellColour : Facemask);
		// The shell's stripe and logo (Scripts/add_trim_and_logos.py): the stripe and the logo's second colour the
		// facemask's, the logo's first the shell's.
		if (I == ShellSlot)
		{
			Mid->SetVectorParameterValue(TEXT("StripeColour"), Facemask);
			Mid->SetScalarParameterValue(TEXT("LogoIndex"), float(Logo));
		}
	}
}

void AFootballPlayerVisual::SetBodySize(float HeightM, float MassKg, float ArmM, float HandIn)
{
	if (HeightM <= 0.5f) return;
	if (AssetHeightCm <= 1.f)
		if (const USkeletalMesh* Body = Mesh->GetSkeletalMeshAsset())
		{
			// The first body (QB, tight ends, linemen; or the mannequin): its height from its bounds, made at 6'2" 225 lb.
			AssetHeightCm = float(Body->GetBounds().BoxExtent.Z) * 2.f;
			AssetBmi = 28.9f;
		}
	if (AssetHeightCm <= 1.f) return;
	// Height: the whole body (his drawn height is his capsule's). Build: his weight for his height against the body's,
	// across and front to back only (the square root: half the mass difference in each), kept within x0.85 .. x1.30.
	const float Tall = HeightM * 100.f / AssetHeightCm;
	const float Bmi = MassKg / (HeightM * HeightM);
	const float Wide = FMath::Clamp(FMath::Sqrt(Bmi / AssetBmi), 0.85f, 1.30f);
	Mesh->SetRelativeScale3D(FVector(Tall * Wide, Tall * Wide, Tall));
	// Arms against the body's own proportions (the sim's unsent arm: 0.44 x his height), within x0.9 .. x1.1; hands
	// against 9.5 in.
	ArmScale = ArmM > 0.f ? FMath::Clamp(ArmM / (0.44f * HeightM), 0.9f, 1.1f) : 1.f;
	HandScale = HandIn > 0.f ? FMath::Clamp(HandIn / 9.5f, 0.85f, 1.15f) : 1.f;
	PushBuild();
}

void AFootballPlayerVisual::SetLeftHanded(bool bLeft)
{
	if (bLeftHanded == bLeft) return;
	bLeftHanded = bLeft;
	PushBuild();
}

void AFootballPlayerVisual::PushBuild()
{
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance())) A->SetBuild(ArmScale, HandScale, bLeftHanded);
}

FVector AFootballPlayerVisual::GetHandLocation() const
{
	// In the hurdle the clip's arms swing free: the ball stays tucked at his chest (his throwing side) instead.
	const FVector Hand = Mesh->GetBoneLocation(bLeftHanded ? HandL : HandR);
	if (BallTuck <= 0.f) return Hand;
	const FTransform Chest = Mesh->GetBoneTransform(Mesh->GetBoneIndex(ChestBone));
	const FVector Tuck = Chest.GetLocation() + GetActorForwardVector() * 14.f + GetActorRightVector() * (bLeftHanded ? -12.f : 12.f) - FVector(0, 0, 8.f);
	return FMath::Lerp(Hand, Tuck, FMath::SmoothStep(0.f, 1.f, BallTuck));
}

FVector AFootballPlayerVisual::GetBallLocation() const
{
	const FVector Ahead = GetHandLocation() + GetActorForwardVector() * 8.f;
	if (!(Act.Kind == EAction::Qb && QbMocapThrow && Act.Clip == QbMocapThrow) || BallTuck > 0.f) return Ahead;
	// The mocap throw turns the hand as a real one does: the ball goes in the palm. The palm's centre is 60% of the way
	// from the wrist to the middle knuckle; its normal (fingers x index-to-pinky, for the right hand out of the palm)
	// carries the ball's centre PalmBall cm off it.
	// (A lefty: the left hand's bones, and the normal turned the other way - the cross product flips with the hand.)
	static const FName Middle[2] = {TEXT("middle_01_r"), TEXT("middle_01_l")}, Index[2] = {TEXT("index_01_r"), TEXT("index_01_l")},
					   Pinky[2] = {TEXT("pinky_01_r"), TEXT("pinky_01_l")};
	static constexpr float PalmBall = 7.f;
	const int32 L = bLeftHanded ? 1 : 0;
	const FVector W = Mesh->GetBoneLocation(bLeftHanded ? HandL : HandR), M = Mesh->GetBoneLocation(Middle[L]);
	const FVector Across = Mesh->GetBoneLocation(Index[L]) - Mesh->GetBoneLocation(Pinky[L]);
	const FVector Normal = FVector::CrossProduct(M - W, Across).GetSafeNormal() * (bLeftHanded ? -1.f : 1.f);
	return FMath::Lerp(W, M, 0.6f) + Normal * PalmBall;
}

void AFootballPlayerVisual::SetTeam(bool bOffense)
{
	if (UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Base, this);
		Mid->SetVectorParameterValue(TEXT("Color"), bOffense ? FLinearColor(0.05f, 0.25f, 0.9f) : FLinearColor(0.9f, 0.22f, 0.05f));
		TeamDisc->SetMaterial(0, Mid);
	}
	// The Meshy body's uniform (linear colours) until SetUniform gives the league's: Home crimson with gold pants, Away
	// white with green (the drill and tackle modes keep these).
	if (MeshyLook())
		// Each Meshy body's own material (M_PlayerTeam with that body's textures), else the parent.
		if (UMaterialInterface* Team = [this]() -> UMaterialInterface* {
				const USkeletalMesh* Asset = Mesh->GetSkeletalMeshAsset();
				if (Asset && Asset->GetMaterials().Num() > 0 && Asset->GetMaterials()[0].MaterialInterface)
					return Asset->GetMaterials()[0].MaterialInterface;
				return LoadObject<UMaterialInterface>(nullptr, MeshyMaterialPath);
			}())
		{
			UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Team, this);
			Mid->SetVectorParameterValue(TEXT("Primary"), bOffense ? FLinearColor(0.42f, 0.010f, 0.020f) : FLinearColor(0.80f, 0.80f, 0.80f));
			Mid->SetVectorParameterValue(TEXT("Secondary"), bOffense ? FLinearColor(0.80f, 0.52f, 0.10f) : FLinearColor(0.010f, 0.11f, 0.035f));
			Mesh->SetMaterial(0, Mid);
			ColourHelmet(bOffense ? FLinearColor(0.42f, 0.010f, 0.020f) : FLinearColor(0.80f, 0.80f, 0.80f),
						 bOffense ? FLinearColor(0.80f, 0.52f, 0.10f) : FLinearColor(0.010f, 0.11f, 0.035f));
		}
}

// Legs and pelvis stay on the animation (and so on the sim); everything above spine_01 is
// simulated, pulled toward the animated pose with springs.
// Animation step 1 (the floatiness fix): the springs are firmer (spine 14000 -> 22000, arms 26000, neck and head
// 30000, damping up with them); the neck and head are simulated too, so they ride the chest instead of floating on
// the clip; and physics is only UpperBodyPhysicsWeight of the pose.
void AFootballPlayerVisual::EnableUpperBodyPhysics()
{
	if (OldLook())
	{
		FPhysicalAnimationData Data;
		Data.bIsLocalSimulation = true;
		Data.OrientationStrength = 14000.f;
		Data.AngularVelocityStrength = 1400.f;
		PhysicalAnimation->ApplyPhysicalAnimationSettingsBelow(UpperBodyRoot, Data, false);
		Mesh->SetAllBodiesBelowSimulatePhysics(UpperBodyRoot, true, false);
		Mesh->SetAllBodiesBelowSimulatePhysics(NeckBone, false, true);
		Mesh->SetAllBodiesBelowPhysicsBlendWeight(UpperBodyRoot, 1.f, false, true);
		Mesh->SetAllBodiesBelowPhysicsBlendWeight(NeckBone, 0.f, false, true);
		return;
	}
	auto Springs = [](float Orientation, float Damping) {
		FPhysicalAnimationData D;
		D.bIsLocalSimulation = true;
		D.OrientationStrength = Orientation;
		D.AngularVelocityStrength = Damping;
		D.PositionStrength = 0.f;
		D.VelocityStrength = 0.f;
		return D;
	};
	PhysicalAnimation->ApplyPhysicalAnimationSettingsBelow(UpperBodyRoot, Springs(22000.f, 2600.f), false);
	PhysicalAnimation->ApplyPhysicalAnimationSettingsBelow(ClavicleL, Springs(26000.f, 3000.f), true);
	PhysicalAnimation->ApplyPhysicalAnimationSettingsBelow(ClavicleR, Springs(26000.f, 3000.f), true);
	PhysicalAnimation->ApplyPhysicalAnimationSettingsBelow(NeckBone, Springs(30000.f, 3400.f), true);
	Mesh->SetAllBodiesBelowSimulatePhysics(UpperBodyRoot, true, false);
	Mesh->SetAllBodiesBelowPhysicsBlendWeight(UpperBodyRoot, UpperBodyPhysicsWeight, false, false);
}

// Jersey v2 step 5: how far each arm is raised, how far he's bent over and each knee bent (0..1), from the pose drawn
// last frame, into WrinkleA / WrinkleB on the jersey's material. An arm hanging as in the rest pose reads 0, straight up 1;
// the chest tipped 60 degrees off the pelvis's up reads 1; a knee bent 100 degrees reads 1.
void AFootballPlayerVisual::UpdateWrinkles()
{
	if (!bFitOn || !MeshyLook() || !Mesh->GetSkeletalMeshAsset()) return;
	UMaterialInstanceDynamic* Mid = Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(0));
	if (!Mid) return;
	auto Loc = [&](const TCHAR* Bone) { return Mesh->GetBoneLocation(Bone, EBoneSpaces::ComponentSpace); };
	const FQuat Chest = Mesh->GetBoneQuaternion(TEXT("spine_05"), EBoneSpaces::ComponentSpace);
	const FQuat Pelvis = Mesh->GetBoneQuaternion(TEXT("pelvis"), EBoneSpaces::ComponentSpace);
	// "Up" for the chest: the component's up carried by the chest's turn from its rest pose (the rest chest is upright).
	static const FName ChestName(TEXT("spine_05")), PelvisName(TEXT("pelvis"));
	const FReferenceSkeleton& Ref = Mesh->GetSkeletalMeshAsset()->GetRefSkeleton();
	auto RestQ = [&](FName Bone) {
		FTransform Cs = FTransform::Identity;
		for (int32 B = Ref.FindBoneIndex(Bone); B != INDEX_NONE; B = Ref.GetParentIndex(B)) Cs = Cs * Ref.GetRefBonePose()[B];
		return Cs.GetRotation();
	};
	static TMap<const USkeletalMesh*, TPair<FQuat, FQuat>> RestCache;
	const TPair<FQuat, FQuat>* Rest = RestCache.Find(Mesh->GetSkeletalMeshAsset());
	if (!Rest) Rest = &RestCache.Add(Mesh->GetSkeletalMeshAsset(), TPair<FQuat, FQuat>(RestQ(ChestName), RestQ(PelvisName)));
	const FVector ChestUp = (Chest * Rest->Key.Inverse()).RotateVector(FVector::UpVector);
	const FVector PelvisUp = (Pelvis * Rest->Value.Inverse()).RotateVector(FVector::UpVector);
	auto Raise = [&](const TCHAR* Upper, const TCHAR* Lower) {
		const FVector Dir = (Loc(Lower) - Loc(Upper)).GetSafeNormal();
		return FMath::Clamp((FVector::DotProduct(Dir, ChestUp) + 0.6f) / 1.5f, 0.f, 1.f);
	};
	auto Bend = [&](const TCHAR* A, const TCHAR* B, const TCHAR* C) {
		const FVector U = (Loc(B) - Loc(A)).GetSafeNormal(), V = (Loc(C) - Loc(B)).GetSafeNormal();
		return FMath::Clamp(FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(U, V), -1.f, 1.f))) / 100.f, 0.f, 1.f);
	};
	const float Over = FMath::Clamp(FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(ChestUp, PelvisUp), -1.f, 1.f))) / 60.f, 0.f, 1.f);
	WrinkleA = FLinearColor(Raise(TEXT("upperarm_l"), TEXT("lowerarm_l")), Raise(TEXT("upperarm_r"), TEXT("lowerarm_r")), Over, 0.f);
	WrinkleB = FLinearColor(Bend(TEXT("thigh_l"), TEXT("calf_l"), TEXT("foot_l")), Bend(TEXT("thigh_r"), TEXT("calf_r"), TEXT("foot_r")), 0.f, 0.f);
	Mid->SetVectorParameterValue(TEXT("WrinkleA"), WrinkleA);
	Mid->SetVectorParameterValue(TEXT("WrinkleB"), WrinkleB);
}

// Jersey v2 step 6: on the ground (fallen, or a rag doll) the side he lies on picks up grass or mud - face down his front,
// on his back his back, either way his knees, a little all over; linemen's knees and everyone's whole kit dirty a little more
// as the game goes on (in the shader, from the progress).
void AFootballPlayerVisual::TickDirt(bool bDown, float DeltaSeconds)
{
	if (!bDown || !Mesh->GetSkeletalMeshAsset()) return;
	const FVector Front = Mesh->GetBoneQuaternion(TEXT("spine_05")).RotateVector(ChestFrontLocal);
	const float Down = float(-Front.Z);   // 1 face down, -1 on his back
	const float Rate = 0.5f * DeltaSeconds;
	Dirt.R = FMath::Min(1.f, Dirt.R + Rate * FMath::Clamp((Down + 0.2f) * 1.5f, 0.f, 1.f));
	Dirt.G = FMath::Min(1.f, Dirt.G + Rate * FMath::Clamp((-Down + 0.2f) * 1.5f, 0.f, 1.f));
	Dirt.B = FMath::Min(1.f, Dirt.B + Rate * 0.8f);
	Dirt.A = FMath::Min(1.f, Dirt.A + Rate * 0.12f);
}

void AFootballPlayerVisual::PushWear(float Wet, bool bGrass, bool bArtificial)
{
	static const bool bOld = FParse::Param(FCommandLine::Get(), TEXT("FootballJerseyV1"));
	UMaterialInstanceDynamic* Mid = MeshyLook() ? Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(0)) : nullptr;
	if (!Mid) return;
	const bool bOn = bFitOn && !bOld;
	Mid->SetScalarParameterValue(TEXT("WearOn"), bOn ? 1.f : 0.f);
	if (!bOn) return;
	// The soil: grass stains (green going brown), mud as the field soaks, the black crumb of artificial turf.
	const FLinearColor Grass(0.055f, 0.085f, 0.022f), Mud(0.075f, 0.050f, 0.028f), Crumb(0.018f, 0.018f, 0.020f);
	const FLinearColor Soil = bArtificial ? Crumb : bGrass ? FMath::Lerp(Grass, Mud, FMath::Clamp(Wet * 1.2f, 0.f, 1.f)) : Mud;
	// The game's own share: everyone's kit a touch dirtier as it goes, linemen's knees and fronts most (they live down there).
	const float T = FootballField::GameProgress();
	FLinearColor D = Dirt;
	D.A = FMath::Max(D.A, 0.18f * T);
	if (bLineman) { D.B = FMath::Max(D.B, 0.6f * T); D.R = FMath::Max(D.R, 0.3f * T); }
	Mid->SetVectorParameterValue(TEXT("WearDirt"), D);
	Mid->SetVectorParameterValue(TEXT("WearSoil"), FLinearColor(Soil.R, Soil.G, Soil.B, Wet));
}

void AFootballPlayerVisual::PreviewWear(FLinearColor InDirt, float Wet, bool bGrass)
{
	Dirt = InDirt;
	PushWear(Wet, bGrass, false);
}

void AFootballPlayerVisual::ApplyPose(const FFootballBodyPose& Pose, float DeltaSeconds)
{
	UpdateWrinkles();
	TickDirt(Pose.Posture == PostureFallen || bRagdoll, DeltaSeconds);
	PushWear(FootballField::PlayersWet(), !FootballField::Style().bArtificial, FootballField::Style().bArtificial);
	PrevYaw = float(GetActorRotation().Yaw);
	const bool bTeleported = FVector::Dist(Pose.Location, LastLocation) > TeleportCm;
	// A jump to a new spot (a new play) moves the physics bodies with him, and the simulated upper body comes off
	// physics for two frames so it restarts from the new pose; otherwise the springs drag the skin across the field.
	SetActorLocationAndRotation(Pose.Location, FRotator(0.f, Pose.Yaw, 0.f), false, nullptr,
		bTeleported ? ETeleportType::ResetPhysics : ETeleportType::None);
	if (bTeleported && !bRagdoll)
	{
		Mesh->SetAllBodiesBelowSimulatePhysics(UpperBodyRoot, false, true);
		PhysicsSettleFrames = 2;
	}
	else if (PhysicsSettleFrames > 0 && --PhysicsSettleFrames == 0 && !bRagdoll) EnableUpperBodyPhysics();
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	const bool bActions = A && !OldLook();
	// How fast the sim moved him this frame (flat; the drawn speed the carry starts from).
	FVector SimVel = bTeleported || DeltaSeconds <= 0.f ? FVector::ZeroVector : (Pose.Location - LastLocation) / DeltaSeconds;
	SimVel.Z = 0.f;
	LastLocation = Pose.Location;
	if (bTeleported) ClearCarry();
	if (Act.Kind != EAction::None && bTeleported)
	{
		StopAction(0.f);
		Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f));
		QbTurn = QbTurnFix = 0.f;
	}
	if (A) A->SetStepOver(Pose.StepOver); // Part 6: his stride clears a body underfoot
	if (Pose.StepOver > 0.f && !bWasOver) // (review: the film tool finds it by "StepOver")
		UE_LOG(LogTemp, Verbose, TEXT("Football action: frame %llu %s StepOver %.0fcm"), uint64(GFrameCounter), *GetName(), Pose.StepOver);
	bWasOver = Pose.StepOver > 0.f;
	// The ball tucked at his chest through a hurdle, eased in and out (GetHandLocation).
	BallTuck = FMath::Clamp(BallTuck + (Act.Kind == EAction::Hurdle ? 1.f : -1.f) * DeltaSeconds * 6.f, 0.f, 1.f);
	// The hurdle lasts while ShowMove feeds it, the QB's clips while ShowQb does.
	if (Act.Kind == EAction::Hurdle && !Act.bFed) StopAction(0.15f);
	if (Act.Kind == EAction::Qb && !Act.bFed) StopAction(0.3f);
	Act.bFed = false;
	// Out of the QB's clips his drawn body turns back to his facing (or to a held turn) over a few tenths, not in a frame.
	if (Act.Kind == EAction::None && (QbTurn != 0.f || bQbTurnHeld))
	{
		const float Goal = bQbTurnHeld ? QbTurnHold : 0.f;
		QbTurn += FRotator::NormalizeAxis(Goal - QbTurn) * FMath::Min(1.f, DeltaSeconds * 7.f);
		if (!bQbTurnHeld && FMath::Abs(QbTurn) < 0.5f) QbTurn = 0.f;
		Mesh->SetRelativeRotation(FRotator(0.f, -90.f + QbTurn, 0.f));
	}
	bQbTurnHeld = false;
	TickCarry(Pose, SimVel, DeltaSeconds);
	TickDisc(bTeleported, DeltaSeconds);

	// Step 3: the slide (the play is over; he gives himself up feet first and stays down).
	if (bActions && Pose.bSlid && Pose.Role == 1 && Pose.Posture != PostureFallen && !bRagdoll && SlideClip)
	{
		if (Act.Kind != EAction::Slide) StartAction(EAction::Slide, SlideClip, 0.5f, 1.6f, 1.f, 0.12f);
		TickAction(DeltaSeconds); // holds at the end: lying back in the slide
		LeanQuat = FQuat::Identity;
		LeanPivot->SetRelativeRotation(LeanQuat);
		Mesh->SetRelativeLocation(FVector::ZeroVector);
		PlayLocomotion(Pose);
		A->SetFeetLocking(false);
		return;
	}
	if (Act.Kind == EAction::Slide) StopAction(0.2f);

	// Player capsules Parts 4 and 6: a diver flies - the dive clip from his launch on a body that really moves (the
	// game carries him on), timed to land as the game lands him; down, the ragdoll takes him on from there.
	if (Pose.FlyLeft > 0.f && Pose.Posture != PostureFallen && bActions && !bRagdoll && Act.Kind != EAction::Pair && Act.Kind != EAction::GetUp)
	{
		if (!(Act.Kind == EAction::Fall && Act.Clip == TackleDive))
			StartAction(EAction::Fall, TackleDive, 0.75f, 1.5f, 0.75f / FMath::Max(0.2f, Pose.FlyLeft), 0.08f);
		if (A) A->SetFeetLocking(false);
		TickAction(DeltaSeconds);
		return;
	}

	if (Pose.Posture == PostureFallen)
	{
		if (!bWasDown)
		{
			bWasDown = true;
			bJustFell = true;
			JustFellRole = Pose.Role;
			bEarlyPairDropped = false; // the grip that dropped one is over
			if (bActions && !bRagdoll && Act.Kind != EAction::GetUp && Act.Kind != EAction::Pair && !(Act.Kind == EAction::Fall && Act.Clip == TackleDive)) BeginFall(Pose);
		}
		if (A) A->SetFeetLocking(false);
		if (Act.Kind == EAction::Fall)
		{
			// Step 3: the hit's clip first (the stagger, the legs going), then the ragdoll takes him the rest of the way.
			// All the while his run carries him on, slowing (TickCarry).
			if (!TickAction(DeltaSeconds))
			{
				const FVector Push = Act.Push;
				StopAction(0.f);
				StartRagdoll(Push, CarryVel);
			}
			return;
		}
		if (Act.Kind == EAction::Pair)
		{
			// His half of the pair, then the ragdoll from where the recording leaves him - both carried on by his run (the
			// man with him rides the same carry: SetSlideLeader).
			if (!TickAction(DeltaSeconds))
			{
				const FVector Push = Pose.Velocity * 0.01f + FVector(0, 0, -1);
				const FVector Going = CarryVel + PairPushVelocity(); // the run's carry and the hit's drive, as the clip leaves him
				StopAction(0.f);
				StartRagdoll(Push, Going);
			}
			else TickPair(DeltaSeconds, true);
			return;
		}
		if (Act.Kind == EAction::GetUp)
		{
			TickGetUp(DeltaSeconds, true); // the sim still has him down (the play may be over: its clock stopped): he stays up
			return;
		}
		if (!bRagdoll) StartRagdoll(Pose.Velocity * 0.01f + FVector(0, 0, -1), CarryVel);
		bDrawnDown = false; // the sim has him down now: its get-up timing
		RagdollTime += DeltaSeconds;
		TickRagdollDamping();
		PullOntoCapsule(Pose);
		// Step 3: the get-up, timed to finish as the sim stands him up.
		if (bActions && Pose.GetUpIn >= 0.f && Pose.GetUpIn < GetUpLead && RagdollTime > 0.3f) BeginGetUp(Pose);
		return;
	}
	bWasDown = false;
	if (Act.Kind == EAction::Fall) StopAction(0.1f); // stood back up before the clip ran out
	if (bRagdoll && bDrawnDown)
	{
		// Down with the man he tackled, though the sim has him up: a moment on the ground, then he gets up.
		RagdollTime += DeltaSeconds;
		TickRagdollDamping();
		if (bTeleported || !bActions) { bDrawnDown = false; EndRagdoll(); }
		else if (RagdollTime < DrawnDownFor) return;
		else
		{
			bDrawnDown = false;
			FFootballBodyPose Up = Pose;
			Up.GetUpIn = 0.4f;
			BeginGetUp(Up);
		}
	}
	if (bRagdoll) EndRagdoll();

	// Lean into the push: the drive force tips the body around the feet (slightly exaggerated).
	const FVector LocalDrive = GetActorRotation().UnrotateVector(Pose.Drive);
	const float Amount = FMath::Clamp(LocalDrive.Size() / FMath::Max(1.f, Pose.MaxDrive), 0.f, 1.f);
	FQuat Target = FQuat::Identity;
	if (Amount > 0.05f && Act.Kind != EAction::GetUp && Act.Kind != EAction::Pair)
	{
		const FVector Axis = FVector::CrossProduct(FVector::UpVector, LocalDrive.GetSafeNormal2D()).GetSafeNormal();
		Target = FQuat(Axis, FMath::DegreesToRadians(MaxLeanDegrees * Amount));
	}
	LeanQuat = FQuat::Slerp(LeanQuat, Target, FMath::Clamp(DeltaSeconds * 8.f, 0.f, 1.f));
	LeanPivot->SetRelativeRotation(LeanQuat);

	// Losing balance: the upper body's springs go soft (but never floppy).
	PhysicalAnimation->SetStrengthMultiplyer(0.65f + 0.35f * FMath::Clamp(Pose.Stability, 0.f, 1.f));
	// A move cue from last frame is undone here; ShowMove re-applies it while the move lasts. (A get-up moves the mesh
	// itself, back under the body.)
	if (Act.Kind != EAction::GetUp) Mesh->SetRelativeLocation(FVector::ZeroVector);

	PlayLocomotion(Pose);
	if (Act.Kind == EAction::GetUp) TickGetUp(DeltaSeconds, false);
	else if (Act.Kind == EAction::Shove && !TickAction(DeltaSeconds)) StopAction(0.2f);
	else if (Act.Kind == EAction::Catch && !TickAction(DeltaSeconds)) StopAction(0.3f); // caught: the pull-in plays out
	else if (Act.Kind == EAction::Pair)
	{
		// On his feet in the sim: his half plays to just past the hit (PlayPair set the end), then blends out.
		// (A tackle row's attacker goes down with him, but only if the sim puts him down: kept up, he stops just past the hit.)
		// (Started at the grip: just past the fall the look-ahead expected - he didn't go down then: back out.)
		if (Act.bGoesDown && Act.T > Act.UpTo && !Act.bPartnerDown)
		{
			Act.bGoesDown = false;
			Act.OutFrom = Act.T;
			Act.End = Act.T + 0.2f; // the warp eases back out meanwhile (TickPair)
		}
		if (TickAction(DeltaSeconds)) TickPair(DeltaSeconds, false);
		else if (Act.bGoesDown && Act.bPartnerDown)
		{
			// He went down with his man: limp where the clip leaves him (the sim has him up; the play's over).
			const FVector Going = CarryVel + PairPushVelocity();
			StopAction(0.f);
			StartRagdoll(FVector(0, 0, -1), Going);
			bDrawnDown = true;
			return;
		}
		else
		{
			Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f));
			StopAction(0.25f);
		}
	}
	if (A && (Act.Kind == EAction::GetUp || Act.Kind == EAction::Hurdle || (Act.Kind == EAction::Pair && !Act.bUpper))) A->SetFeetLocking(false);
}

// The team disc stays under the drawn body (Rob 2026-11-30: "the little circles don't follow their body through the
// tackle"): on his feet, under the run's carry; in a tackle clip, a fall, the ragdoll or the get-up, under his pelvis
// (last frame's pose), eased over a few frames so it never jumps.
void AFootballPlayerVisual::TickDisc(bool bTeleported, float Dt)
{
	FVector Want = CarrySlide;
	if (bRagdoll || Act.Kind == EAction::Pair || Act.Kind == EAction::Fall || Act.Kind == EAction::GetUp)
		Want = Mesh->GetBoneLocation(TEXT("pelvis")) - GetActorLocation();
	Want.Z = 0.f;
	if (bTeleported) DiscOffset = FVector::ZeroVector;
	else DiscOffset += (Want - DiscOffset) * FMath::Min(1.f, Dt * 20.f);
	TeamDisc->SetRelativeLocation(GetActorTransform().InverseTransformVectorNoScale(DiscOffset) + FVector(0.f, 0.f, 3.f));
}

void AFootballPlayerVisual::StartAction(EAction Kind, UAnimSequence* Clip, float From, float To, float Rate, float Blend, bool bUpper, float RootZ)
{
	if (Act.Kind == EAction::Qb && Kind != EAction::Qb) Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f)); // the throw's turn
	if (Kind != EAction::Qb) QbTurn = 0.f;
	Act = FAction();
	Act.Kind = Clip ? Kind : EAction::None;
	Act.Clip = Clip;
	Act.T = Act.Start = From;
	Act.End = To;
	Act.Rate = Rate;
	Act.Blend = Blend;
	Act.bUpper = bUpper;
	Act.RootZ = RootZ;
	static const TCHAR* const Names[] = {TEXT("none"), TEXT("fall"), TEXT("get-up"), TEXT("slide"), TEXT("hurdle"), TEXT("shove"), TEXT("pair"), TEXT("qb"), TEXT("catch")};
	UE_LOG(LogTemp, Verbose, TEXT("Football action: frame %llu %s %s %s"), uint64(GFrameCounter), *GetName(), Names[uint8(Act.Kind)], Clip ? *Clip->GetName() : TEXT("-"));
}

void AFootballPlayerVisual::ShowQb(int32 Which, float Time, bool bUpper, float Turn, float Blend)
{
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	if (!A || OldLook() || bRagdoll || Which < 0 || Which > QbClipShuffle || !QbClips[Which]) return;
	// A fall, a pair, a get-up... wins (a shove from the waist up gives way).
	if (Act.Kind != EAction::None && Act.Kind != EAction::Qb && Act.Kind != EAction::Shove) return;
	const bool bWasQb = Act.Kind == EAction::Qb;
	if (!bWasQb || Act.Clip != QbClips[Which] || Act.bUpper != bUpper)
	{
		// From one QB clip to the next (drop -> set -> shuffle -> throw...): the poses meet where the clips are made to,
		// elsewhere the drawn pose fades into the new clip, never a cut.
		if (bWasQb) FadeFromPoseNow(FMath::Max(Blend, 0.12f));
		StartAction(EAction::Qb, QbClips[Which], Time, Time, 1.f, Blend, bUpper);
	}
	else
	{
		// A jump in the clip (the shuffle loops: round its end is no jump).
		float Jump = FMath::Abs(Time - Act.T);
		if (Which == QbClipShuffle) Jump = FMath::Min(Jump, QbShuffleLength - Jump);
		if (Jump > 0.1f) FadeFromPoseNow(FMath::Max(Blend, 0.12f));
	}
	Act.T = Act.End = Time;
	Act.bFed = true;
	A->SetAction(Act.Clip, Time, Act.Blend, bUpper, 0.f, !bWasQb);
	// In a clip the drawn body follows Turn; into one while still coming round from the last, the difference eases out.
	if (!bWasQb) QbTurnFix = FRotator::NormalizeAxis(QbTurn - Turn);
	QbTurnFix *= 1.f - FMath::Min(1.f, GetWorld()->GetDeltaSeconds() * 7.f);
	QbTurn = Turn + QbTurnFix;
	Mesh->SetRelativeRotation(FRotator(0.f, -90.f + QbTurn, 0.f));
}

void AFootballPlayerVisual::FadeFromPoseNow(float Seconds)
{
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	if (!A) return;
	const TArray<FTransform> Now = Mesh->GetBoneSpaceTransforms();
	if (!Now.IsEmpty()) A->BlendFromPose(Now, Seconds);
}

bool AFootballPlayerVisual::TickAction(float DeltaSeconds)
{
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	if (!A || !Act.Clip) return false;
	Act.T = FMath::Min(Act.T + DeltaSeconds * Act.Rate, Act.End);
	A->SetAction(Act.Clip, Act.T, Act.Blend, Act.bUpper, Act.RootZ);
	return Act.T < Act.End;
}

void AFootballPlayerVisual::StopAction(float Blend)
{
	const bool bFeet = Act.Kind != EAction::Shove && Act.Kind != EAction::None;
	Act = FAction();
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance()))
	{
		A->ClearAction(Blend);
		if (bFeet) A->ResetFeet();
	}
}

UAnimSequence* AFootballPlayerVisual::ByDirection(const TObjectPtr<UAnimSequence> (&Clips)[4], const FVector& ToOpponent) const
{
	const FVector L = GetActorRotation().UnrotateVector(ToOpponent); // X his front, Y his right
	int32 i = 0;
	if (L.Size2D() > 1.f)
	{
		if (FMath::Abs(L.X) >= FMath::Abs(L.Y)) i = L.X >= 0.f ? 0 : 1;
		else i = L.Y < 0.f ? 2 : 3;
	}
	return Clips[i] ? Clips[i].Get() : Clips[0].Get();
}

// Step 3: he's going down. The clip of the hit from where the man is (the carrier tackled, a tackler diving in with
// him, anyone else knocked over), its last half second or so; then the ragdoll.
void AFootballPlayerVisual::BeginFall(const FFootballBodyPose& Pose)
{
	const FVector Push = Pose.Velocity * 0.01f + FVector(0, 0, -1);
	if (Pose.Role == 1)
	{
		UAnimSequence* Clip = ByDirection(TackledBy, Pose.ToOpponent);
		const float From = Clip == TackledBy[3] ? 0.9f : 0.8f; // the hit lands (R a beat later)
		StartAction(EAction::Fall, Clip, From, From + 0.55f, 1.3f, 0.08f);
	}
	else if (Pose.Role == 2)
	{
		StartAction(EAction::Fall, TackleDive, 0.7f, 1.35f, 1.4f, 0.08f); // the launch, the dive, the chest down
	}
	else
	{
		UAnimSequence* Clip = ByDirection(ShovedBy, Pose.ToOpponent);
		StartAction(EAction::Fall, Clip, Clip == ShovedBy[2] ? 0.65f : 0.55f, 1.2f, 1.4f, 0.08f);
	}
	Act.Push = Push;
	if (Act.Kind == EAction::None) return;
	LeanQuat = FQuat::Identity;
	LeanPivot->SetRelativeRotation(LeanQuat);
	Mesh->SetRelativeLocation(FVector::ZeroVector);
	TickAction(0.f);
}

// Step 3: from the ragdoll into the get-up: face down or up (where his chest points), the mesh laid on the ragdoll's
// spot with its head the way his head lies, then eased back under the body as he rises.
void AFootballPlayerVisual::BeginGetUp(const FFootballBodyPose& Pose)
{
	const FVector Front = Mesh->GetBoneQuaternion(TEXT("spine_05")).RotateVector(ChestFrontLocal);
	const bool bFaceDown = Front.Z < 0.f;
	UAnimSequence* Clip = bFaceDown ? GetUpFaceDown : GetUpFaceUp;
	if (!Clip) return;
	const FVector Pelvis = Mesh->GetBoneLocation(TEXT("pelvis"));
	const FVector Head = Mesh->GetBoneLocation(TEXT("head"));
	const float HeadYaw = float((Head - Pelvis).GetSafeNormal2D().Rotation().Yaw);
	// The clips lie head along the mesh's +Y (face down) or -Y (face up); the mesh's +Y is its yaw + 90.
	const float MeshYaw = bFaceDown ? HeadYaw - 90.f : HeadYaw + 90.f;

	// The ragdoll's pose, bone by bone in the world, to start the clip from (no pop at the hand-over).
	const int32 NumBones = Mesh->GetNumBones();
	TArray<FTransform> WorldPose;
	WorldPose.SetNum(NumBones);
	for (int32 b = 0; b < NumBones; ++b) WorldPose[b] = Mesh->GetBoneTransform(b);

	bRagdoll = false;
	RestoreDamping();
	Mesh->SetSimulatePhysics(false);
	Mesh->SetAllBodiesSimulatePhysics(false);
	Mesh->AttachToComponent(LeanPivot, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	LeanQuat = FQuat::Identity;
	LeanPivot->SetRelativeRotation(LeanQuat);
	FVector Local = GetActorTransform().InverseTransformPosition(Pelvis);
	Local.Z = 0.f;
	const float From = bFaceDown ? 0.6f : 0.7f, To = bFaceDown ? 2.5f : 2.1f; // still lying .. on his feet
	StartAction(EAction::GetUp, Clip, From, To, FMath::Clamp((To - From) / (Pose.GetUpIn + GetUpAfter), 1.f, 2.6f), 0.08f);
	Act.MeshFrom = Local;
	Act.YawFrom = FRotator::NormalizeAxis(MeshYaw - float(GetActorRotation().Yaw));
	Mesh->SetRelativeLocationAndRotation(Act.MeshFrom, FRotator(0.f, Act.YawFrom, 0.f));
	Mesh->SetAllBodiesPhysicsBlendWeight(0.f);
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance()); A && Mesh->GetSkinnedAsset())
	{
		// Each bone relative to its parent, under the mesh where it now sits.
		const FReferenceSkeleton& Ref = Mesh->GetSkinnedAsset()->GetRefSkeleton();
		const FTransform Comp = Mesh->GetComponentTransform();
		TArray<FTransform> CS, BoneLocal;
		CS.SetNum(NumBones);
		BoneLocal.SetNum(NumBones);
		for (int32 b = 0; b < NumBones; ++b)
		{
			CS[b] = WorldPose[b].GetRelativeTransform(Comp);
			CS[b].SetScale3D(FVector::OneVector);
		}
		for (int32 b = 0; b < NumBones; ++b)
		{
			const int32 P = Ref.GetParentIndex(b);
			BoneLocal[b] = P >= 0 ? CS[b].GetRelativeTransform(CS[P]) : CS[b];
			BoneLocal[b].SetScale3D(FVector::OneVector);
		}
		A->BlendFromPose(BoneLocal, GetUpFromRagdoll);
	}
	EnableUpperBodyPhysics();
	PhysicalAnimation->SetStrengthMultiplyer(0.5f);
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance()))
	{
		A->SetFeetLocking(false);
		A->ResetFeet();
	}
	TickAction(0.f);
}

void AFootballPlayerVisual::TickGetUp(float DeltaSeconds, bool bHold)
{
	const bool bMore = TickAction(DeltaSeconds);
	const float Done = (Act.T - Act.Start) / FMath::Max(Act.End - Act.Start, 1e-3f);
	const float E = FMath::SmoothStep(0.45f, 0.95f, Done); // he's rising: back under the body, facing its way
	const float Yaw = Act.YawFrom + FRotator::NormalizeAxis(-90.f - Act.YawFrom) * E;
	Mesh->SetRelativeLocationAndRotation(FMath::Lerp(Act.MeshFrom, FVector::ZeroVector, E), FRotator(0.f, Yaw, 0.f));
	if (!bMore)
	{
		Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f));
		if (!bHold) StopAction(0.2f); // held: standing at the clip's end until the sim stands him up
	}
}

// Paired contact: his half of the pair from PairLead before the hit, both men started on the same frame.
void AFootballPlayerVisual::PlayPair(UAnimSequence* Clip, float ContactTime, float EndTime, bool bGoesDown, const FVector& Warp, float WarpYaw, bool bUpper,
								   float Rate, float Lead, float FallAt, float BlendIn)
{
	if (!Clip || OldLook() || bRagdoll || Act.Kind == EAction::GetUp) return;
	const float From = FMath::Max(0.f, ContactTime - Lead);
	const float To = bGoesDown ? FMath::Max(EndTime, ContactTime + 0.1f) : FMath::Max(ContactTime, FallAt) + PairStayUp;
	StartAction(EAction::Pair, Clip, From, FMath::Min(To, Clip->GetPlayLength()), Rate, BlendIn, bUpper);
	Act.Fall = FallAt;
	Act.UpTo = FallAt > 0.f ? FallAt + 0.1f : ContactTime + PairStayUp;
	Act.Contact = ContactTime;
	Act.Warp = Warp;
	Act.WarpYaw = WarpYaw;
	Act.bGoesDown = bGoesDown;
	LeanQuat = FQuat::Identity;
	LeanPivot->SetRelativeRotation(LeanQuat);
	TickAction(0.f);
	TickPair(0.f, bGoesDown);
}

// The warp: in by the hit (eased), held while he goes down; back out after the hit if he stays up.
// From the hit on, the clip's own travel too (Rob 2026-11-30: "the player being hit still isn't pushed anywhere, he
// falls straight down, even though the defender is flying in"): the recording drives the victim on the way the tackler
// was going and carries the tackler through; on top of the sim's spot and the run's carry, eased out with the warp if
// he stays up.
void AFootballPlayerVisual::TickPair(float /*DeltaSeconds*/, bool /*bDown*/)
{
	float W = FMath::SmoothStep(Act.Start, FMath::Max(Act.Contact, Act.Start + 0.01f), Act.T);
	const float Out = Act.OutFrom >= 0.f ? Act.OutFrom : Act.Contact;
	// Blending out on his feet: the push stays where it took him (the carry closes it as he moves), never slid back.
	if (!Act.bGoesDown && Act.T > Out)
	{
		BankPairPush();
		W = 1.f - FMath::SmoothStep(Out, Act.End, Act.T);
	}
	const float Turn = Act.WarpYaw * W;
	Mesh->SetRelativeLocationAndRotation(Act.Warp * W + PairPush(Turn), FRotator(0.f, -90.f + Turn, 0.f));
}

// The tackler's half travels with the man he hit (Rob 2026-11-30: "the tackler goes right through the ball carrier,
// not slowing down at all through contact"): the recordings' tackler flies on past a man standing still (about 2 m
// further than him by the clip's end); here he moves as the victim's half does, with only PairThrough of his own
// travel beyond it (he lands on him, not past him).
constexpr float PairThrough = 0.25f;
constexpr float PairPushScale = 0.6f; // of the recorded push (Rob 2026-11-30: "still a little too much movement from each player")

FVector AFootballPlayerVisual::RootAt(const UAnimSequence* Clip, float T)
{
	return Clip ? Clip->ExtractRootTrackTransform(FAnimExtractContext(double(FMath::Clamp(T, 0.f, Clip->GetPlayLength()))), nullptr).GetLocation() : FVector::ZeroVector;
}

FVector AFootballPlayerVisual::ClipRoot(float T) const
{
	auto RootOf = [T](const UAnimSequence* C) { return RootAt(C, T); };
	if (!Act.Clip) return FVector::ZeroVector;
	const FVector Own = RootOf(Act.Clip);
	if (!Act.Partner) return Own;
	const FVector With = RootOf(Act.Partner);
	return With + (Own - With) * PairThrough;
}

void AFootballPlayerVisual::BankPairPush()
{
	if (Act.Kind != EAction::Pair || Act.bPushBanked) return;
	const FVector Push = PairPush(Act.WarpYaw); // LeanPivot frame (no lean in a pair: the actor's)
	Act.bPushBanked = true;
	SlideLeader = nullptr; // his own carry from here
	CarrySlide += GetActorTransform().TransformVectorNoScale(Push);
	CarrySlide = CarrySlide.GetClampedToMaxSize(400.f);
	LeanPivot->SetRelativeLocation(GetActorTransform().InverseTransformVectorNoScale(CarrySlide));
}

FVector AFootballPlayerVisual::PairPush(float Turn) const
{
	if (Act.Kind != EAction::Pair || Act.bUpper || Act.bPushBanked || Act.T <= Act.Contact) return FVector::ZeroVector;
	const FVector Clip = (ClipRoot(Act.T) - ClipRoot(Act.Contact)) * PairPushScale;
	// The way the tackler was going (Rob 2026-11-30: "the person being tackled doesn't change direction based on where
	// he is hit from"): the recording's push turned from its hit direction to the game's; else as recorded.
	FVector D = Act.HitDir.IsNearlyZero()
		? FRotator(0.f, -90.f + Turn, 0.f).RotateVector(Clip)
		: GetActorTransform().InverseTransformVectorNoScale(FRotator(0.f, float(Act.HitDir.Rotation().Yaw) - Act.ClipHitYaw, 0.f).RotateVector(Clip));
	D.Z = 0.f;
	return D;
}

FVector AFootballPlayerVisual::PairPushVelocity() const
{
	if (Act.Kind != EAction::Pair || Act.bUpper || Act.T <= Act.Contact) return FVector::ZeroVector;
	const float Back = FMath::Min(0.05f, Act.T - Act.Contact);
	if (Back <= 0.f) return FVector::ZeroVector;
	const FVector Clip = (ClipRoot(Act.T) - ClipRoot(Act.T - Back)) * (Act.Rate / Back * PairPushScale);
	FVector V = Act.HitDir.IsNearlyZero() ? Mesh->GetComponentTransform().TransformVectorNoScale(Clip)
										  : FRotator(0.f, float(Act.HitDir.Rotation().Yaw) - Act.ClipHitYaw, 0.f).RotateVector(Clip);
	V.Z = 0.f;
	return V;
}

bool AFootballPlayerVisual::CanPair() const
{
	return !bRagdoll && Act.Kind != EAction::GetUp && Act.Kind != EAction::Pair && Act.Kind != EAction::Fall && !OldLook();
}

void AFootballPlayerVisual::SetPairWarp(const FVector& Warp, float WarpYaw)
{
	if (!InPair()) return;
	Act.Warp = Warp;
	Act.WarpYaw = WarpYaw;
	TickPair(0.f, Act.bGoesDown);
}

void AFootballPlayerVisual::EndPair(float Blend)
{
	if (!InPair()) return;
	BankPairPush();
	Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f));
	StopAction(Blend);
}

void AFootballPlayerVisual::PlayShove(const FVector& ToVictim)
{
	if (bRagdoll || Act.Kind != EAction::None || !ShoveAt || OldLook()) return;
	StartAction(EAction::Shove, ShoveAt, 0.15f, 0.95f, 1.4f, 0.1f, true);
	TickAction(0.f);
}

void AFootballPlayerVisual::SetPath(const FTransformTrajectory& Path, bool bValid)
{
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	if (!A) return;
	if (!bValid || bRagdoll)
	{
		A->SetTrajectory(FTransformTrajectory(), false);
		return;
	}
	// Pose Search reads the mesh's facing: the mannequin faces +Y, so the mesh sits at -90 yaw in the actor.
	FTransformTrajectory MeshPath = Path;
	const FQuat MeshYaw(FRotator(0.f, -90.f, 0.f));
	for (FTransformTrajectorySample& S : MeshPath.Samples) S.Facing = S.Facing * MeshYaw;
	A->SetTrajectory(MeshPath, true);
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
	if (OldLook())
	{
		if (Want && Want != CurrentAnim)
		{
			Mesh->PlayAnimation(Want, true);
			CurrentAnim = Want;
		}
		Mesh->SetPlayRate(Rate);
		return;
	}
	if (Want) CurrentAnim = Want;
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance()))
	{
		A->SetLocomotion(CurrentAnim, Rate); // crossfaded on a change (FootballAnimInstance)
		A->SetFeetLocking(true);
	}
}

void AFootballPlayerVisual::ReachFor(const AFootballPlayerVisual* Opponent, float DeltaSeconds)
{
	if (bRagdoll || !Opponent || (Act.Kind == EAction::Pair && !Act.bUpper)) return;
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

// The running catch (art/moves/source/meshy_catch.fbx): his hands up and together by 1.65 s, on the ball at 2.2 (at his
// head), pulled in to his chest by 2.6. Fed from 0.55 s out, the clip's catch held on the sim's.
namespace
{
constexpr float CatchFrom = 1.65f, CatchAt = 2.2f, CatchTo = 2.6f;
}

void AFootballPlayerVisual::ShowCatch(float SecondsToCatch)
{
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	if (!A || OldLook() || bRagdoll || !CatchClip || SecondsToCatch > CatchAt - CatchFrom) return;
	if (Act.Kind != EAction::None && Act.Kind != EAction::Catch) return; // a fall, a hurdle, a grip... wins
	const float T = FMath::Clamp(CatchAt - FMath::Max(0.f, SecondsToCatch), CatchFrom, CatchTo);
	if (Act.Kind != EAction::Catch) StartAction(EAction::Catch, CatchClip, T, CatchTo, 1.f, 0.25f, true, 0.f);
	Act.T = FMath::Max(Act.T, T); // never backwards
	Act.bFed = true;
	A->SetAction(Act.Clip, Act.T, Act.Blend, true, 0.f);
}

void AFootballPlayerVisual::ShowMove(uint8 Move, float Progress, int32 Side, const FVector& ToTackler, float DeltaSeconds, uint8 JukeKind)
{
	if (bRagdoll || Move == 0) return;
	if (Act.Kind == EAction::Fall || Act.Kind == EAction::GetUp || Act.Kind == EAction::Slide || Act.Kind == EAction::Pair) return;
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	if (A) A->SetFeetLocking(false);
	const float P = FMath::Clamp(Progress, 0.f, 1.f);
	// Step 3: the hurdle (a juke over a tackler going low) is the jump, timed on the move's first 80%: the clip (in place,
	// the leap in the pelvis) held at its gather a moment, then take-off (0.07 s), over (0.33), down (0.57), running on
	// (0.87): take-off near 18% of the way, the top 45%, the landing 69% - where the old clip had them.
	if (Move == 1 && JukeKind == 2 && A && !OldLook() && HurdleClip[0] && HurdleClip[1])
	{
		if (Act.Kind != EAction::Hurdle) StartAction(EAction::Hurdle, HurdleClip[Side > 0 ? 0 : 1], 0.f, 0.87f, 1.f, 0.1f, false, 0.8f);
		Act.T = FMath::Max(0.f, FMath::Lerp(-0.1f, 0.87f, FMath::Clamp(P / 0.8f, 0.f, 1.f)));
		Act.bFed = true;
		A->SetAction(Act.Clip, Act.T, Act.Blend, false, Act.RootZ);
		return;
	}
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

void AFootballPlayerVisual::StartRagdoll(const FVector& Push, const FVector& Carry)
{
	bRagdoll = true;
	RagdollTime = 0.f;
	bRagdollDamped = false;
	PhysicalAnimation->SetStrengthMultiplyer(0.f);
	Mesh->SetAllBodiesSimulatePhysics(true);
	Mesh->SetAllBodiesPhysicsBlendWeight(1.f);
	Mesh->SetSimulatePhysics(true);
	// Limp, he keeps going the way the hit took him (the turf's friction stops him), toppling that way.
	Mesh->SetAllPhysicsLinearVelocity(FVector(Carry.X, Carry.Y, 0.f));
	Mesh->AddImpulse(Push.GetClampedToMaxSize(4.f) * 120.f, ChestBone, true);
	// The ragdoll's bodies are in the world now: off the pivot where they are (EndRagdoll / the get-up re-attach it), so
	// clearing the carry's offset doesn't drag them back.
	Mesh->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	ClearCarry();
}

// Carried through the hit (rulebook 18; the constants up top). The drawn body's speed is CarryVel; it runs ahead of
// the sim's body by CarrySlide (world cm, on LeanPivot).
void AFootballPlayerVisual::TickCarry(const FFootballBodyPose& Pose, const FVector& SimVel, float Dt)
{
	bCarrying = false;
	if (bRagdoll || Act.Kind == EAction::GetUp)
	{
		CarryVel = SimVel; // the ragdoll's bodies carry it now; the get-up lays the mesh where the ragdoll left it
		return;
	}
	AFootballPlayerVisual* Lead = SlideLeader.Get();
	if (Lead && (Lead == this || Lead->IsRagdolled() || !(Lead->bCarrying || Lead->InPair()))) // he's down and limp, or up and free: on his own now
	{
		SlideLeader = nullptr;
		Lead = nullptr;
	}
	const bool bDown = Pose.Posture == PostureFallen;
	if (Lead)
	{
		// The man in a pair with him, or holding him, goes where he goes (they're locked together).
		CarryVel = Lead->CarryVel;
		CarrySlide = Lead->CarrySlide;
		bCarrying = true;
	}
	else if (InPair() || Act.Kind == EAction::Fall || bDown || (Pose.Role == 1 && Pose.bHeld))
	{
		CarryVel += (SimVel - CarryVel).GetClampedToMaxSize(CarryDecel * Dt);
		CarryVel = CarryVel.GetClampedToMaxSize(CarryMaxSpeed);
		// (No further than CarrySlideMax by the run; a banked push past it isn't cut short, it closes as he moves.)
		const float Was = float(CarrySlide.Size());
		CarrySlide = (CarrySlide + (CarryVel - SimVel) * Dt).GetClampedToMaxSize(FMath::Max(CarrySlideMax, Was));
		bCarrying = true;
		// (Held or down, it stays: easing it back would drag the pile backwards.)
	}
	else if (!CarrySlide.IsZero())
	{
		// Up and free: the gap closes as he moves (half of his speed goes into it), never as a slide of a man standing
		// still - at most CarryCreep then.
		CarryVel = SimVel;
		const float Close = (0.5f * float(SimVel.Size()) + CarryCreep) * Dt;
		const float Left = float(CarrySlide.Size()) - Close;
		CarrySlide = Left > 0.f ? CarrySlide.GetSafeNormal() * Left : FVector::ZeroVector;
	}
	else CarryVel = SimVel;
	LeanPivot->SetRelativeLocation(GetActorTransform().InverseTransformVectorNoScale(CarrySlide));
}

void AFootballPlayerVisual::ClearCarry()
{
	CarrySlide = FVector::ZeroVector;
	CarryVel = FVector::ZeroVector;
	SlideLeader = nullptr;
	LeanPivot->SetRelativeLocation(FVector::ZeroVector);
}

// Player capsules Part 6: a fallen body lies along its capsule. The ragdoll starts from the game's slide (its push and
// carry) and is pulled onto that line - the pelvis toward his hips' spot, the head toward the end he fell toward - on
// a soft spring across the turf only (gravity lays him down), as much as the game has him tipped. Its own slide (the
// picture running ahead of the game) gives way to the game's.
void AFootballPlayerVisual::PullOntoCapsule(const FFootballBodyPose& Pose)
{
	if (!bRagdoll || Pose.Tilt < 0.3f) return;
	static const FName Pelvis(TEXT("pelvis")), Head(TEXT("head"));
	const float K = 10.f * Pose.Tilt, D = 5.f;
	auto Pull = [&](const FName Bone, const FVector& To) {
		const FVector At = Mesh->GetBoneLocation(Bone);
		FVector A = (To - At) * K - Mesh->GetPhysicsLinearVelocity(Bone) * D;
		A.Z = 0.f;
		Mesh->AddForce(A.GetClampedToMaxSize(1500.f), Bone, true);
	};
	Pull(Pelvis, Pose.Location);
	Pull(Head, Pose.Location + Pose.LieDir.GetSafeNormal2D() * FMath::Max(Pose.HalfLen, 60.f));
}

void AFootballPlayerVisual::TickRagdollDamping()
{
	if (bRagdollDamped || RagdollTime < RagdollSlideAfter) return;
	bRagdollDamped = true;
	SavedDamping.SetNum(Mesh->Bodies.Num());
	for (int32 i = 0; i < Mesh->Bodies.Num(); ++i)
	{
		FBodyInstance* B = Mesh->Bodies[i];
		if (!B) continue;
		SavedDamping[i] = B->LinearDamping;
		B->LinearDamping = RagdollDamping;
		B->UpdateDampingProperties();
	}
}

void AFootballPlayerVisual::RestoreDamping()
{
	if (!bRagdollDamped) return;
	bRagdollDamped = false;
	for (int32 i = 0; i < Mesh->Bodies.Num() && i < SavedDamping.Num(); ++i)
	{
		FBodyInstance* B = Mesh->Bodies[i];
		if (!B) continue;
		B->LinearDamping = SavedDamping[i];
		B->UpdateDampingProperties();
	}
}

void AFootballPlayerVisual::EndRagdoll()
{
	bRagdoll = false;
	RestoreDamping();
	Mesh->SetSimulatePhysics(false);
	Mesh->SetAllBodiesSimulatePhysics(false);
	Mesh->AttachToComponent(LeanPivot, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f));
	Mesh->SetAllBodiesPhysicsBlendWeight(0.f);
	EnableUpperBodyPhysics();
	PhysicalAnimation->SetStrengthMultiplyer(0.5f);
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance())) A->ResetFeet();
}
