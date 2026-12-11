#include "FootballPlayerVisual.h"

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
#include "FootballActiveRagdoll.h"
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
	ActiveRagdoll = CreateDefaultSubobject<UFootballActiveRagdoll>(TEXT("ActiveRagdoll"));
	bActiveRagdoll = UFootballActiveRagdoll::Wanted();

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
	TackleDive = LoadClip(TEXT("M_relaxed_ragdoll_tackle_run_F_Lfoot_A"));
	// The dive's variants and the window each plays (art/moves/dive_variants/dive_variants.json's from / to: the source
	// dive's 0.70-1.35 s carried through each one's retiming; rerun the script, copy them here).
	{
		struct FDiveRow { const TCHAR* Name; float From, To; };
		static const FDiveRow Rows[] = {
			{TEXT("Move_Dive01_Quick"), 0.52f, 1.09f},     {TEXT("Move_Dive02_Hang"), 0.70f, 1.51f},
			{TEXT("Move_Dive03_Layout"), 0.70f, 1.41f},    {TEXT("Move_Dive04_Steep"), 0.64f, 1.17f},
			{TEXT("Move_Dive05_AcrossL"), 0.70f, 1.35f},   {TEXT("Move_Dive06_AcrossR"), 0.70f, 1.35f},
			{TEXT("Move_Dive07_LungeL"), 0.82f, 1.51f},    {TEXT("Move_Dive08_LungeR"), 0.82f, 1.51f},
			{TEXT("Move_Dive09_Mirror"), 0.70f, 1.35f},    {TEXT("Move_Dive10_Desperate"), 0.61f, 1.34f},
		};
		for (const FDiveRow& R : Rows)
		{
			ConstructorHelpers::FObjectFinder<UAnimSequence> F(*FString::Printf(TEXT("/Game/Animation/Moves/DiveVariants/%s.%s"), R.Name, R.Name));
			if (!F.Succeeded()) continue;
			DiveVariants.Add(F.Object);
			DiveWindows.Add(FVector2f(R.From, R.To));
		}
	}
	ShoveAt = LoadClip(TEXT("M_relaxed_ragdoll_shove_stand_F_A"));
	GetUpFaceDown = LoadClip(TEXT("M_ragdoll_getup_stand_F"));
	GetUpFaceUp = LoadClip(TEXT("M_ragdoll_getup_stand_B"));
	HurdleClip[0] = LoadClip(TEXT("M_Neutral_Traversal_Hurdle_1_0_run_F_Lfoot"));
	HurdleClip[1] = LoadClip(TEXT("M_Neutral_Traversal_Hurdle_1_0_run_F_Rfoot"));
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
		{TEXT("SKM_MeshyRB"), 18.49f, 15.83f, FVector(32.92f, -4.21f, 150.25f), FVector(-32.98f, -4.20f, 150.14f), 3.06f, 5.6f, 20.32f, 25.4f},
		{TEXT("SKM_MeshyLB"), 13.53f, 19.51f, FVector(33.01f, 0.71f, 150.33f), FVector(-33.94f, 0.95f, 147.91f), 5.9f, 8.27f, 20.32f, 25.4f},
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

void AFootballPlayerVisual::SetBodyForSlot(int32 Slot)
{
	if (!MeshyLook()) return;
	// Each body and where its helmet sits (art/player_meshy/fit_helmet.py -> fbx/helmet_fit.json; component space, cm).
	struct FBodyKind { const TCHAR* Path; float HelmetScale; FVector HelmetAt; float HelmetTilt; };
	// Scale, place, tilt about X (deg). Fitted 2026-12-07: the ear hole over the ear, then the smallest helmet that clears the skull.
	// Direction C (tight): the ear hole may sit 0.4 in above or below the ear, and the facemask must stand 1.25 in or more off the
	// nose (fit_helmet.py): RB and LB come out smaller and snugger, facemasks 1.53 / 1.45 in off the nose; the WR is unchanged (2.14 in).
#define HELMET_WR 0.78f, FVector(0.f, 0.27f, 187.18f), 6.f
#define HELMET_RB 0.80f, FVector(0.f, -0.02f, 174.80f), 3.f
#define HELMET_LB 0.74f, FVector(0.f, 1.37f, 170.90f), 9.f
	static const FBodyKind WR = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyWR.SKM_MeshyWR"), HELMET_WR};
	static const FBodyKind RB = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyRB.SKM_MeshyRB"), HELMET_RB};
	static const FBodyKind LB = {TEXT("/Game/Art/MeshyPlayer/SKM_MeshyLB.SKM_MeshyLB"), HELMET_LB};
#undef HELMET_WR
#undef HELMET_RB
#undef HELMET_LB
	// Heights from the bodies' Meshy prompts (Rob 2026-12-07): the WR 6'1", the RB 5'10", the LB 6'3"; corners and safeties 6'0".
	const FBodyKind* Kind = nullptr;
	float HeightIn = 0.f;
	if (Slot == 1 || Slot == 3) { Kind = &WR; HeightIn = 73.f; }
	else if (Slot >= 6 && Slot <= 9) { Kind = &WR; HeightIn = 72.f; }
	else if (Slot == 5) { Kind = &RB; HeightIn = 70.f; }
	else if (Slot >= 10 && Slot <= 12) { Kind = &LB; HeightIn = 75.f; }
	// The facemask by position (football-helmet/tools/make_facemasks.py): open for the QB, receivers and DBs, the
	// lineman's cage for the linemen, the standard one (two short verticals) for the backs, tight ends and linebackers.
	FacemaskPath = Slot == 0 || Slot == 1 || Slot == 3 || (Slot >= 6 && Slot <= 9)
		? TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet_Open.SM_FootballHelmet_Open")
		: Slot >= 13 ? TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet_Cage.SM_FootballHelmet_Cage")
		: TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet.SM_FootballHelmet");
	if (!Kind) return;
	USkeletalMesh* Body = LoadObject<USkeletalMesh>(nullptr, Kind->Path);
	if (!Body) return;
	Mesh->SetSkeletalMeshAsset(Body);
	// The asset stands as tall as its bounds (feet on the ground, A-pose: the head is the top).
	const float AssetIn = float(Body->GetBounds().BoxExtent.Z) * 2.f / 2.54f;
	if (AssetIn > 1.f) Mesh->SetRelativeScale3D(FVector(HeightIn / AssetIn));
	AssetHeightCm = AssetIn * 2.54f;
	// The build each body was made at (its Meshy prompt's height and a weight for it: the WR 6'1" 200 lb, the RB 5'10"
	// 210 lb, the LB 6'3" 240 lb), as body mass index.
	AssetBmi = Kind == &WR ? 26.4f : Kind == &RB ? 30.1f : 30.0f;
	// A new mesh means new physics bodies and a new reference pose: the springs and the numbers again.
	PhysicalAnimation->SetSkeletalMeshComponent(Mesh);
	EnableUpperBodyPhysics();
	PlaceNumbers();
	PlaceHelmet(Kind->HelmetScale, Kind->HelmetAt, Kind->HelmetTilt);
}

void AFootballPlayerVisual::PlaceHelmet(float Scale, const FVector& LocationCm, float TiltDeg)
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
	const FTransform HelmetCs(FQuat(FVector::XAxisVector, FMath::DegreesToRadians(TiltDeg)), LocationCm, FVector(Scale));
	Helmet->SetStaticMesh(Shell);
	Helmet->AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform, TEXT("head"));
	Helmet->SetRelativeTransform(HelmetCs.GetRelativeTransform(BoneCs));
	Helmet->SetVisibility(true);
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
	BodyMassKg = MassKg;
	const float Bmi = MassKg / (HeightM * HeightM);
	const float Wide = FMath::Clamp(FMath::Sqrt(Bmi / AssetBmi), 0.85f, 1.30f);
	Mesh->SetRelativeScale3D(FVector(Tall * Wide, Tall * Wide, Tall));
	// Arms against the body's own proportions (the sim's unsent arm: 0.44 x his height), within x0.9 .. x1.1; hands
	// against 9.5 in.
	ArmScale = ArmM > 0.f ? FMath::Clamp(ArmM / (0.44f * HeightM), 0.9f, 1.1f) : 1.f;
	HandScale = HandIn > 0.f ? FMath::Clamp(HandIn / 9.5f, 0.85f, 1.15f) : 1.f;
	PushBuild();
	// His weight on the bodies, after the new scale (it rebuilds them): and they start from his pose at rest - re-armed
	// before it, a quarterback resized at the next snap had his calf whipped at 133 mph.
	if (ActiveRagdoll->IsOn() && !bRagdoll && Act.Kind == EAction::None)
	{
		ActiveRagdoll->Enable(BodyMassKg);
		ActiveRagdoll->NewSpot();
	}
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
	if (bActiveRagdoll)
	{
		// The active ragdoll: the whole body on muscles, the pelvis pinned to the clip (FootballActiveRagdoll).
		ActiveRagdoll->Setup(Mesh, PhysicalAnimation);
		ActiveRagdoll->Enable(BodyMassKg);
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

void AFootballPlayerVisual::SetActiveRagdoll(bool bOn)
{
	bActiveRagdoll = bOn && !OldLook();
	if (bActiveRagdoll || !ActiveRagdoll->IsOn()) return;
	ActiveRagdoll->Disable();
	Mesh->SetAllBodiesSimulatePhysics(false);
	Mesh->SetAllBodiesPhysicsBlendWeight(0.f);
	EnableUpperBodyPhysics();
}

// Contact step 2: a pair's drawn turn and the meshes' catch-up (a man's turn; a jog).
constexpr float PairTurnDegPerS = 270.f, PairCatchUpCmPerS = 450.f;

void AFootballPlayerVisual::ApplyPose(const FFootballBodyPose& Pose, float DeltaSeconds)
{
	PrevYaw = float(GetActorRotation().Yaw);
	if (bEaseMoved) // the mesh back where the game put it: this frame's placing starts from its own (not a ragdoll's)
	{
		if (!bRagdoll && Mesh->GetAttachParent() && !ActiveRagdoll->IsPelvisFree()) Mesh->SetRelativeTransform(EaseWantRel);
		bEaseMoved = false;
	}
	const bool bTeleported = FVector::Dist(Pose.Location, LastLocation) > TeleportCm;
	if (bTeleported) bEaseReset = true;
	// Put somewhere new (the next snap's spot): his simulated bodies go with him (left behind, the active ragdoll's limbs
	// snapped after its pinned pelvis at thousands of mph).
	// (Any move faster than a man runs - over 45 mph - is a teleport for the bodies: a reset a few feet away dragged the
	// pinned pelvis and yanked the rest after it at 90-180 mph.)
	const bool bJumped = bTeleported || FVector::Dist(Pose.Location, LastLocation) > FMath::Max(25.f, 2000.f * DeltaSeconds);
	SetActorLocationAndRotation(Pose.Location, FRotator(0.f, Pose.Yaw, 0.f), false, nullptr,
								bJumped ? ETeleportType::TeleportPhysics : ETeleportType::None);
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	const bool bActions = A && !OldLook();
	// How fast the sim moved him this frame (flat; the drawn speed the carry starts from).
	FVector SimVel = bTeleported || DeltaSeconds <= 0.f ? FVector::ZeroVector : (Pose.Location - LastLocation) / DeltaSeconds;
	SimVel.Z = 0.f;
	LastLocation = Pose.Location;
	// (Teleported, the offsets' reset takes the simulated bodies too: otherwise only the active ragdoll's pinned pelvis moved.)
	if (bTeleported) { ClearCarry(ETeleportType::TeleportPhysics); bUnwind = bPairShown = false; Unit.bOn = false; }
	if (bTeleported && !bRagdoll && ActiveRagdoll->IsOn()) ActiveRagdoll->NewSpot();
	if (Act.Kind != EAction::None && bTeleported)
	{
		StopAction(0.f);
		Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f), false, nullptr, ETeleportType::TeleportPhysics);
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
		if (!(Act.Kind == EAction::Fall && IsDive(Act.Clip)))
		{
			PickDive(TEXT("in flight")); // its window played over the time he has in the air
			StartAction(EAction::Fall, CurrentDive, DiveFrom, DiveTo, (DiveTo - DiveFrom) / FMath::Max(0.2f, Pose.FlyLeft), 0.08f);
		}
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
			if (bActions && !bRagdoll && Act.Kind != EAction::GetUp && Act.Kind != EAction::Pair && !(Act.Kind == EAction::Fall && IsDive(Act.Clip))) BeginFall(Pose);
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
	// The active ragdoll's contact ramp (the hunch fix, FootballActiveRagdoll::SetNear): near contact, all of the physics
	// shows; away from it, only the base layer.
	if (ActiveRagdoll->IsOn())
	{
		const float Near = Pose.ToOpponent.IsNearlyZero() ? 1.e6f : float(Pose.ToOpponent.Size2D());
		const float DriveShare = FMath::Clamp(float(Pose.Drive.Size2D()) / FMath::Max(1.f, Pose.MaxDrive), 0.f, 1.f);
		ActiveRagdoll->SetNear(Act.Kind == EAction::Pair || Act.Kind == EAction::Shove
			|| Pose.Role == 2                                       // a tackler on the carrier
			|| (Pose.Role == 1 && (Pose.bHeld || Near < 137.f))     // the carrier, a tackler on him or within 1.5 yd
			|| (Near < 120.f && DriveShare > 0.25f)                 // driving into a man (a block, a rush)
			|| Near < 75.f);                                        // brushing an opponent
	}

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
	TickUnwind(DeltaSeconds);
	if (Act.Kind != EAction::GetUp && !ActiveRagdoll->IsPelvisFree()) Mesh->SetRelativeLocation(bUnwind ? UnwindOff : FVector::ZeroVector);

	PlayLocomotion(Pose);
	if (Act.Kind == EAction::GetUp) TickGetUp(DeltaSeconds, false);
	else if (Act.Kind == EAction::Shove && !TickAction(DeltaSeconds)) StopAction(0.2f);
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
		// The hit, felt through the whole body by a man who stays up (the active ragdoll).
		if (!Act.bGoesDown && !Act.bBumped && Act.T >= Act.Contact && ActiveRagdoll->IsOn())
		{
			Act.bBumped = true;
			ActiveRagdoll->Bump(0.7f);
		}
		if (TickAction(DeltaSeconds)) TickPair(DeltaSeconds, false);
		else if (Act.bGoesDown && Act.bPartnerDown)
		{
			// He went down with his man: limp where the clip leaves him (the sim has him up; the play's over). The mesh where
			// the clip left it (it was zeroed above): pulled back without him, the active ragdoll's pinned pelvis went 5 ft from
			// the rest of him and the joints flung him at 100+ mph.
			TickPair(DeltaSeconds, true);
			const FVector Going = CarryVel + PairPushVelocity();
			StopAction(0.f);
			StartRagdoll(FVector(0, 0, -1), Going);
			bDrawnDown = true;
			return;
		}
		else
		{
			Unit.bOn = false;
			BeginUnwind();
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
	static const TCHAR* const Names[] = {TEXT("none"), TEXT("fall"), TEXT("get-up"), TEXT("slide"), TEXT("hurdle"), TEXT("shove"), TEXT("pair"), TEXT("qb")};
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
	LastActClip = Act.Clip;
	LastActT = Act.T;
	LastActRootZ = Act.RootZ;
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

// The dive this time: one of the variants at random (never the same one twice running for a man), or the one dive
// when none loaded. Random but repeatable: the stream is seeded by the man and his count of dives, so a game replayed
// frame for frame dives the same way. -FootballDive=N (1-10) plays that variant every time (captures, a look at one).
bool AFootballPlayerVisual::IsDive(const UAnimSequence* Clip) const
{
	return Clip && (Clip == TackleDive || DiveVariants.Contains(Clip));
}

void AFootballPlayerVisual::PickDive(const TCHAR* Why)
{
	++DivesStarted;
	if (DiveVariants.IsEmpty())
	{
		CurrentDive = TackleDive;
		DiveFrom = 0.75f;
		DiveTo = 1.5f;
		return;
	}
	const int32 N = DiveVariants.Num();
	int32 I = 0;
	int32 Forced = 0;
	if (FParse::Value(FCommandLine::Get(), TEXT("FootballDive="), Forced) && Forced >= 1 && Forced <= N)
		I = Forced - 1;
	else
	{
		FRandomStream R(HashCombine(GetTypeHash(GetName()), GetTypeHash(DivesStarted))); // the name's text (an FName's hash can change run to run)
		I = R.RandRange(0, N - 1);
		if (I == LastDive && N > 1) I = (I + 1 + R.RandRange(0, N - 2)) % N;
	}
	LastDive = I;
	CurrentDive = DiveVariants[I];
	DiveFrom = DiveWindows[I].X;
	DiveTo = DiveWindows[I].Y;
	UE_LOG(LogTemp, Display, TEXT("FootballDive at %llu %s, %s: %s (%.2f-%.2f s)"), uint64(GFrameCounter), *GetName(), Why, *CurrentDive->GetName(), DiveFrom, DiveTo);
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
		PickDive(TEXT("down with him"));
		StartAction(EAction::Fall, CurrentDive, DiveFrom, DiveTo, 1.4f, 0.08f); // the launch and the dive
	}
	else
	{
		UAnimSequence* Clip = ByDirection(ShovedBy, Pose.ToOpponent);
		StartAction(EAction::Fall, Clip, Clip == ShovedBy[2] ? 0.65f : 0.55f, 1.2f, 1.4f, 0.08f);
	}
	Act.Push = Push;
	if (Act.Kind == EAction::None) return;
	// The clip is the muscles' target as they fade: he braces going down. His free arms catch the fall: a tackler's stay
	// wrapped round the carrier, the carrier's ball arm stays tucked (the ball rides his throwing hand).
	if (ActiveRagdoll->IsOn())
		ActiveRagdoll->Fall(Pose.Role == 2 ? false : Pose.Role == 1 ? !bLeftHanded : true, Pose.Role == 2 ? false : Pose.Role == 1 ? bLeftHanded : true);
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
void AFootballPlayerVisual::TickPair(float DeltaSeconds, bool /*bDown*/)
{
	float W = FMath::SmoothStep(Act.Start, FMath::Max(Act.Contact, Act.Start + 0.01f), Act.T);
	const float Out = Act.OutFrom >= 0.f ? Act.OutFrom : Act.Contact;
	// Blending out on his feet: the push stays where it took him (the carry closes it as he moves), never slid back.
	if (!Act.bGoesDown && Act.T > Out)
	{
		BankPairPush();
		W = 1.f - FMath::SmoothStep(Out, Act.End, Act.T);
	}
	float Turn = Act.WarpYaw * W;
	if (ActiveRagdoll->IsPelvisFree()) return; // bumped: the mesh rides his pelvis (it's put back when pinned again)
	// Contact step 2: the drawn facing turns no faster than a man turns (the sim squares a held man up at 570-920 deg/s).
	const float ActorYaw = float(GetActorRotation().Yaw);
	const float Want = FRotator::NormalizeAxis(ActorYaw + Turn);
	PairShownYaw = bPairShown ? FRotator::NormalizeAxis(PairShownYaw + FMath::Clamp(FRotator::NormalizeAxis(Want - PairShownYaw), -PairTurnDegPerS * DeltaSeconds,
																			   PairTurnDegPerS * DeltaSeconds))
							  : Want;
	bPairShown = true;
	bUnwind = false;
	Turn = FRotator::NormalizeAxis(PairShownYaw - ActorYaw);
	Mesh->SetRelativeLocationAndRotation(Act.Warp * W + PairPush(Turn), FRotator(0.f, -90.f + Turn, 0.f));
}

// Out of a pair on his feet: the mesh turns back to his facing and slides back under him at a man's pace (contact
// step 2: no reset in a frame).
void AFootballPlayerVisual::BeginUnwind()
{
	UnwindOff = Mesh->GetRelativeLocation();
	bUnwind = bPairShown;
	if (!bUnwind) Mesh->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator(0.f, -90.f, 0.f));
}

void AFootballPlayerVisual::TickUnwind(float Dt)
{
	if (!bUnwind) return;
	if (bRagdoll || Act.Kind != EAction::None || ActiveRagdoll->IsPelvisFree())
	{
		bUnwind = bPairShown = false;
		return;
	}
	const float ActorYaw = float(GetActorRotation().Yaw);
	const float D = FRotator::NormalizeAxis(ActorYaw - PairShownYaw);
	PairShownYaw = FRotator::NormalizeAxis(PairShownYaw + FMath::Clamp(D, -PairTurnDegPerS * Dt, PairTurnDegPerS * Dt));
	const float Left = float(UnwindOff.Size()) - PairCatchUpCmPerS * Dt;
	UnwindOff = Left > 0.f ? UnwindOff.GetSafeNormal() * Left : FVector::ZeroVector;
	Mesh->SetRelativeLocationAndRotation(UnwindOff, FRotator(0.f, -90.f + FRotator::NormalizeAxis(PairShownYaw - ActorYaw), 0.f));
	if (FMath::Abs(D) < 0.5f && UnwindOff.IsZero())
	{
		bUnwind = bPairShown = false;
		Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	}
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

bool AFootballPlayerVisual::DrawnBody(FVector& OutHips, float& OutYaw) const
{
	static const FName L(TEXT("thigh_l")), R(TEXT("thigh_r"));
	if (!Mesh || Mesh->GetBoneIndex(L) == INDEX_NONE || Mesh->GetBoneIndex(R) == INDEX_NONE) return false;
	const FVector A = Mesh->GetBoneLocation(L), B = Mesh->GetBoneLocation(R);
	OutHips = (A + B) * 0.5f;
	const FVector Fwd = FVector::CrossProduct((B - A).GetSafeNormal2D(), FVector::UpVector);
	if (Fwd.IsNearlyZero()) return false;
	OutYaw = float(Fwd.Rotation().Yaw);
	return true;
}

FVector AFootballPlayerVisual::DrawnMesh() const { return Mesh ? Mesh->GetComponentLocation() : FVector::ZeroVector; }

float AFootballPlayerVisual::ContactShow() const { return ActiveRagdoll && ActiveRagdoll->IsOn() ? ActiveRagdoll->GetShow() : 0.f; }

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
	Unit.bOn = false;
	BeginUnwind(); // (was: the mesh reset in a frame - a 150 deg spin when an early pair was dropped)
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

void AFootballPlayerVisual::ShowMove(uint8 Move, float Progress, int32 Side, const FVector& ToTackler, float DeltaSeconds, uint8 JukeKind)
{
	if (bRagdoll || Move == 0) return;
	if (Act.Kind == EAction::Fall || Act.Kind == EAction::GetUp || Act.Kind == EAction::Slide || Act.Kind == EAction::Pair) return;
	UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance());
	if (A) A->SetFeetLocking(false);
	const float P = FMath::Clamp(Progress, 0.f, 1.f);
	// Step 3: the hurdle (a juke over a tackler going low) is the jump, timed on the move: the clip from the last strides
	// in (0.45 s) through take-off (0.6), over (0.8) and down (1.0) to running on (1.2), most of its height kept.
	if (Move == 1 && JukeKind == 2 && A && !OldLook() && HurdleClip[0] && HurdleClip[1])
	{
		if (Act.Kind != EAction::Hurdle) StartAction(EAction::Hurdle, HurdleClip[Side > 0 ? 0 : 1], 0.45f, 1.2f, 1.f, 0.1f, false, 0.8f);
		Act.T = FMath::Lerp(0.45f, 1.2f, FMath::Clamp(P / 0.8f, 0.f, 1.f));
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

void AFootballPlayerVisual::Touch(float Strength, float Hold)
{
	if (!bRagdoll && ActiveRagdoll->IsOn()) ActiveRagdoll->Touch(Strength, Hold);
	static int32 Logged = 0; // (review: the ball's contact arrives)
	if (!bRagdoll && ActiveRagdoll->IsOn() && Logged < 400 && ++Logged) UE_LOG(LogTemp, Display, TEXT("FootballActiveRagdoll touch (%.1f) at %llu %s, show %.2f"), Strength, uint64(GFrameCounter), *GetName(), ActiveRagdoll->GetShow());
}

void AFootballPlayerVisual::TouchCrowded(const TArray<TObjectPtr<AFootballPlayerVisual>>& Visuals, int32 Num)
{
	constexpr float Touching = 60.f; // cm between two men's centres (about 2 ft): shoulders or hips meet
	Num = FMath::Min(Num, Visuals.Num());
	for (int32 I = 0; I < Num; ++I)
		for (int32 J = I + 1; J < Num; ++J)
			if (Visuals[I] && Visuals[J] && FVector::Dist2D(Visuals[I]->GetActorLocation(), Visuals[J]->GetActorLocation()) < Touching)
			{
				Visuals[I]->Touch(0.6f);
				Visuals[J]->Touch(0.6f);
			}
}

void AFootballPlayerVisual::Jolt(const FVector& Impulse)
{
	if (bRagdoll) return;
	if (ActiveRagdoll->IsOn()) ActiveRagdoll->Bump(float(Impulse.Size()) / 120.f); // felt through the whole body
	Mesh->AddImpulse(Impulse.GetClampedToMaxSize(120.f), ChestBone, true); // velocity change, cm/s
}

void AFootballPlayerVisual::StartRagdoll(const FVector& Push, const FVector& Carry)
{
	bRagdoll = true;
	bUnwind = bPairShown = false;
	Unit.bOn = false;
	RagdollTime = 0.f;
	bRagdollDamped = false;
	if (ActiveRagdoll->IsOn())
	{
		// The active ragdoll: not limp - the muscles fade to their bracing floor (from the hit, if it began the fall), toward
		// the clip's last pose, held; the body keeps the speed it has.
		ActiveRagdoll->Fall();
		if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance()); A && LastActClip)
			A->SetAction(LastActClip, LastActT, 0.f, false, LastActRootZ);
		ActiveRagdoll->TraceBodies(TEXT("ragdoll-before"));
		Mesh->SetSimulatePhysics(true);
		Mesh->AddImpulse(Push.GetClampedToMaxSize(4.f) * 120.f, ChestBone, true);
		Mesh->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		ClearCarry();
		ActiveRagdoll->TraceBodies(TEXT("ragdoll-after"));
		return;
	}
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

// A jump: the placed mesh's speed changing faster than a man's can - by EaseJumpCmPerS in one frame (13 mph; 10 cm off
// his line at 60 fps) or its turn by EaseJumpDegPerS (12 deg a frame more than the last). He's shown going on as he was going, and the gap closes over EaseFor
// (the gap at EaseCmPerS, its turn at EaseDegPerS - about as fast as a player turns: a 150 deg gap closed in 0.12 s still
// read as a spin - EaseMin..EaseMax s), eased in and out: what games call inertialization. A gap over EaseFarCm is a new
// spot, not a jump (shown there at once). -FootballNoEase: the snaps as they were.
constexpr float EaseJumpCmPerS = 600.f, EaseJumpDegPerS = 720.f, EaseCmPerS = 600.f, EaseDegPerS = 400.f, EaseMin = 0.12f, EaseMax = 0.45f,
				EaseFarCm = 400.f;

void AFootballPlayerVisual::EaseJumps(float Dt)
{
	static const bool bOff = FParse::Param(FCommandLine::Get(), TEXT("FootballNoEase"));
	if (bOff || Dt <= 0.f) return;
	// (Not a ragdoll's mesh, nor one riding his freed pelvis through a bump: physics places those.)
	if (bRagdoll || !Mesh->GetAttachParent() || ActiveRagdoll->IsPelvisFree() || bEaseReset)
	{
		bEaseHas = bEaseReset = false;
		EaseFor = EaseTurnWas = 0.f;
		return;
	}
	const FTransform Want = Mesh->GetComponentTransform();
	const FVector WantVel = bEaseHas ? (Want.GetLocation() - EaseWantWas.GetLocation()) / Dt : FVector::ZeroVector;
	if (bEaseHas)
	{
		const float Kick = float((WantVel - EaseWantVel).Size());
		const float Turn = FMath::RadiansToDegrees(EaseWantWas.GetRotation().AngularDistance(Want.GetRotation()));
		const bool bTurnJump = Turn - EaseTurnWas > EaseJumpDegPerS * Dt;
		EaseTurnWas = Turn;
		if (Kick > EaseJumpCmPerS || bTurnJump)
		{
			// Shown going on as he was, the gap to be eased out.
			const FVector At = EaseShownWas.GetLocation() + EaseShownVel * Dt;
			const FVector Off = At - Want.GetLocation();
			if (Off.Size() > EaseFarCm) EaseFor = 0.f;
			else
			{
				EaseOff0 = Off;
				EaseRot0 = (EaseShownWas.GetRotation() * Want.GetRotation().Inverse()).GetNormalized();
				const float Deg = FMath::RadiansToDegrees(EaseRot0.AngularDistance(FQuat::Identity));
				EaseFor = FMath::Clamp(FMath::Max(float(Off.Size()) / EaseCmPerS, Deg / EaseDegPerS), EaseMin, EaseMax);
				EaseT = 0.f;
				static int32 Logged = 0;
				if (Logged < 300 && ++Logged)
					UE_LOG(LogTemp, Display, TEXT("Football ease at %llu %s: %.0f in, %.0f deg over %.2f s"), uint64(GFrameCounter), *GetName(), Off.Size() / 2.54f,
						   FMath::RadiansToDegrees(EaseRot0.AngularDistance(FQuat::Identity)), EaseFor);
			}
		}
	}
	EaseWantWas = Want;
	EaseWantVel = WantVel;
	FTransform Shown = Want;
	if (EaseFor > 0.f)
	{
		EaseT += Dt;
		const float K = 1.f - FMath::SmoothStep(0.f, 1.f, EaseT / EaseFor);
		Shown.SetLocation(Want.GetLocation() + EaseOff0 * K);
		Shown.SetRotation((FQuat::Slerp(FQuat::Identity, EaseRot0, K) * Want.GetRotation()).GetNormalized());
		if (EaseT >= EaseFor) EaseFor = 0.f;
		EaseWantRel = Mesh->GetRelativeTransform();
		Mesh->SetWorldLocationAndRotation(Shown.GetLocation(), Shown.GetRotation());
		bEaseMoved = true;
	}
	EaseShownVel = bEaseHas ? (Shown.GetLocation() - EaseShownWas.GetLocation()) / Dt : FVector::ZeroVector;
	EaseShownWas = Shown;
	bEaseHas = true;
}

void AFootballPlayerVisual::ClearCarry(ETeleportType Teleport)
{
	CarrySlide = FVector::ZeroVector;
	CarryVel = FVector::ZeroVector;
	SlideLeader = nullptr;
	LeanPivot->SetRelativeLocation(FVector::ZeroVector, false, nullptr, Teleport);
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
	// The bodies onto the mesh where it is now (a kinematic move waits for the next physics step: the active ragdoll
	// simulates them again first, and a man stood up at the next snap was yanked there from where he lay, at 90-180 mph).
	Mesh->UpdateKinematicBonesToAnim(Mesh->GetComponentSpaceTransforms(), ETeleportType::TeleportPhysics, true);
	Mesh->SetAllBodiesPhysicsBlendWeight(0.f);
	EnableUpperBodyPhysics();
	PhysicalAnimation->SetStrengthMultiplyer(0.5f);
	if (UFootballAnimInstance* A = Cast<UFootballAnimInstance>(Mesh->GetAnimInstance()))
	{
		if (ActiveRagdoll->IsOn() && Act.Kind == EAction::None) A->ClearAction(0.2f); // the fall's held pose
		A->ResetFeet();
	}
}
