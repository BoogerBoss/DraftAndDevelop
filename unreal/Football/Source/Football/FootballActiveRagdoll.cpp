#include "FootballActiveRagdoll.h"

#include "Components/SkeletalMeshComponent.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "PhysicsEngine/BodySetup.h"
#include "PhysicsEngine/ConstraintInstance.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "PhysicsEngine/PhysicsConstraintTemplate.h"

namespace
{
// The muscles at full strength (FPhysicalAnimationData, local: orientation / angular-velocity strength), as tried in the
// collision test: the legs firm, the spine as the game's springs were, the arms softer so they give on contact.
struct FMuscle { float Orient, AngVel; };
constexpr FMuscle LegsM{40000.f, 4000.f};
constexpr FMuscle SpineM{22000.f, 2600.f};
constexpr FMuscle ArmsM{12000.f, 1500.f};
constexpr FMuscle NeckM{26000.f, 3000.f};
constexpr float BodyAngDamping = 1.5f; // in every joint (the physics asset's: 0.01)
constexpr float LimitScale = 2.f;      // the physics asset's joint limits cut a running stride short (feet 10-13 in off)
// A bump he stays up through: the muscles dip (to DipSoft for a light one .. DipHard for a hard one) in DipIn, and come
// back over BackIn; the pelvis is pinned again once it's within RepinIn / RepinDeg of the clip's, after RepinAfter, or at
// RepinLatest wherever it is.
constexpr float DipSoft = 0.6f, DipHard = 0.45f, DipPelvis = 0.35f, DipIn = 0.1f, BackIn = 0.6f;
constexpr float RepinAfter = 0.7f, RepinLatest = 1.4f, RepinCm = 3.f * 2.54f, RepinDeg = 10.f;
// A fall: the pelvis lets go of the world in PelvisLetGo; the rest fade to BraceFloor in FadeIn (he braces and tucks as
// he goes down), then on the ground relax to LieFloor from LieAfter over LieIn.
constexpr float PelvisLetGo = 0.2f, BraceFloor = 0.25f, FadeIn = 0.35f, LieFloor = 0.1f, LieAfter = 1.f, LieIn = 0.6f;
// The catch-fall (Rob 2026-12-11, the Euphoria look): going down, each free hand reaches for the turf ReachCm ahead of its
// shoulder the way he's falling (and a little out), HandUpCm above it - from ReachFrom, at full pull after ReachIn: a
// spring to the spot (ReachKp, ReachKd per s), never over ReachMax (4.6 g), the arm's muscle soft (ArmsReach) so the clip
// doesn't hold it back. A hand within PlantCm of the turf has caught him (or ReachUntil, caught or not): the hands hold
// their spots and the arms stiffen to BraceArms for BraceFor - they take his weight - then give over GiveIn, down to the
// body's own. The neck holds at NeckHold till he lies (the head stays off the turf).
constexpr float ReachFrom = 0.04f, ReachIn = 0.12f, ReachCm = 45.f, ReachOutCm = 10.f, HandUpCm = 6.f;
constexpr float ReachKp = 70.f, ReachKd = 12.f, ReachMax = 4500.f, ArmsReach = 0.2f, PlantCm = 12.f, ReachUntil = 0.9f;
constexpr float BraceArms = 0.7f, BraceFor = 0.15f, GiveIn = 0.35f, NeckHold = 0.8f;
bool CatchFallOff()
{
	static const bool b = !FParse::Param(FCommandLine::Get(), TEXT("FootballCatchFall")); // opt-in while it's tried (Rob: the snaps first)
	return b;
}
const FName PelvisBone(TEXT("pelvis"));
// A jump in the picture, not motion (the thrown-body fix, 2026-12-11): the clip's pelvis moving faster than any man runs
// (JumpCmPerS, 34 mph) or turns (JumpDegPerS) in one frame - a pair's warp, a slide taken over from the man he's with,
// a pose swapped at a fall, a new spot, a frame the game ran ahead. Physics was handed these as speed: a pinned pelvis
// went there in one step at up to 174 mph and dragged the limbs, a freed one was pulled 2 m back by a stale target.
constexpr float JumpCmPerS = 1500.f, JumpDegPerS = 1440.f;
// When his bodies come back to simulating (a get-up, a new body) they follow the picture as kinematic bodies for
// SettleFrames frames, then simulate from his pose at rest (a get-up's first frames turn the pose 130 deg in a frame and
// the muscles act a frame behind the pose: simulated through it they yanked the limbs at 150 mph).
constexpr int32 SettleFrames = 6; // (2 left a get-up's calf whipped at 102 mph: its first frames still swing fast)
// Bodies placed overlapping another's (a reset onto the pose, a get-up out of a pile, a pair going down together) come
// apart at this speed, not the engine's flat-out push (the engine applies it to placed and teleported bodies only, not
// to contact in play). (3.4 mph.)
constexpr float ComeApartCmPerS = 150.f;
// How much of the physics shows (the hunch fix): away from contact BaseShowDefault of it; the contact ramp goes up over
// RampUp and back down over RampDown; a bump or a fall goes to all of it over HitIn.
constexpr float BaseShowDefault = 0.12f, RampUp = 0.15f, RampDown = 0.3f, HitIn = 0.08f;

FPhysicalAnimationData Data(const FMuscle& M, float Scale)
{
	FPhysicalAnimationData D;
	D.bIsLocalSimulation = true;
	D.OrientationStrength = M.Orient * Scale;
	D.AngularVelocityStrength = M.AngVel * Scale;
	D.PositionStrength = 0.f;
	D.VelocityStrength = 0.f;
	return D;
}
}

UFootballActiveRagdoll::UFootballActiveRagdoll()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;
}

float UFootballActiveRagdoll::BaseShow()
{
	static const float Base = [] {
		if (FParse::Param(FCommandLine::Get(), TEXT("FootballMuscleAlways"))) return 1.f;
		float B = BaseShowDefault;
		FParse::Value(FCommandLine::Get(), TEXT("FootballMuscleBase="), B);
		return FMath::Clamp(B, 0.f, 1.f);
	}();
	return Base;
}

void UFootballActiveRagdoll::SetNear(bool bInContact) { bNear = bInContact; }

void UFootballActiveRagdoll::Touch(float Strength, float Hold)
{
	if (!bOn) return;
	if (TouchLeft <= 0.f || Strength >= TouchLevel) TouchLevel = FMath::Clamp(Strength, 0.f, 1.f);
	TouchLeft = FMath::Max(TouchLeft, Hold);
}

// Any of his bodies hit by another player's (a pile after the whistle, a brush the list misses) or anything else that
// moves: felt through the ramp, harder hits more.
void UFootballActiveRagdoll::OnBodyHit(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult&)
{
	// (Not the ground: the turf is a movable box, and its touch ramped every man on it up to all of the physics.)
	if (!bOn || Other == GetOwner() || !OtherComp || OtherComp->Mobility == EComponentMobility::Static
		|| OtherComp->GetCollisionObjectType() == ECC_WorldStatic) return;
	static int32 Logged = 0; // (review: that unlisted contact arrives)
	if (Logged < 30 && ++Logged) UE_LOG(LogTemp, Display, TEXT("FootballActiveRagdoll touch at %llu %s: hit by %s (%.0f), show %.2f"), uint64(GFrameCounter), *GetOwner()->GetName(),
		*Other->GetName(), float(NormalImpulse.Size()), Show);
	Touch(FMath::Clamp(float(NormalImpulse.Size()) / 20000.f, 0.4f, 1.f), 0.4f);
}

// The share of the physics shown: all of it in a bump or a fall, else the base layer plus the contact ramp.
void UFootballActiveRagdoll::ApplyShow(float Dt)
{
	const float Base = BaseShow();
	TouchLeft = FMath::Max(0.f, TouchLeft - Dt);
	const float FadeWant = FMath::Max(bNear ? 1.f : 0.f, TouchLeft > 0.f ? TouchLevel : 0.f);
	Fade = FadeWant > Fade ? FMath::Min(FadeWant, Fade + Dt / RampUp) : FMath::Max(FadeWant, Fade - Dt / RampDown);
	const float Want = State != EState::Up ? 1.f : Base + (1.f - Base) * Fade;
	Show = Want > Show ? FMath::Min(Want, Show + Dt / (State != EState::Up ? HitIn : RampUp)) : FMath::Max(Want, Show - Dt / RampDown);
	if (FMath::Abs(Show - Applied) < 0.005f) return;
	Applied = Show;
	Mesh->SetAllBodiesBelowPhysicsBlendWeight(PelvisBone, Show, false, true);
	if (FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone)) PB->PhysicsBlendWeight = bPinned ? 0.f : Show;
}

bool UFootballActiveRagdoll::Wanted()
{
	static const bool bWanted = !FParse::Param(FCommandLine::Get(), TEXT("FootballLimpRagdoll"));
	return bWanted;
}

void UFootballActiveRagdoll::Setup(USkeletalMeshComponent* InMesh, UPhysicalAnimationComponent* InMuscles)
{
	if (Mesh) PrimaryComponentTick.RemovePrerequisite(Mesh, Mesh->PrimaryComponentTick);
	Mesh = InMesh;
	Muscles = InMuscles;
	// After the mesh's animation: its bone-space pose is then the clip's, not yet blended with physics.
	if (Mesh) PrimaryComponentTick.AddPrerequisite(Mesh, Mesh->PrimaryComponentTick);
	if (Mesh)
	{
		Mesh->SetNotifyRigidBodyCollision(true);
		Mesh->OnComponentHit.AddUniqueDynamic(this, &UFootballActiveRagdoll::OnBodyHit);
	}
}

void UFootballActiveRagdoll::Enable(float MassKg)
{
	if (!Mesh || !Muscles || Mesh->Bodies.IsEmpty()) return;
	if (bOn && State != EState::Up)
		UE_LOG(LogTemp, Verbose, TEXT("FootballActiveRagdoll up again at %llu %s"), uint64(GFrameCounter), *GetOwner()->GetName());
	bOn = true;
	State = EState::Up;
	Since = 0.f;
	PelvisStrength = GravityHeld = 1.f;
	// Bodies that weren't simulating (the first time, a ragdoll's get-up, a new body) settle onto his animated pose first
	// and start from it at rest (BeginSettle): not from wherever their last kinematic move left them, at its speed.
	bool bFresh = false;
	for (const FBodyInstance* B : Mesh->Bodies)
		if (B && B->BodySetup.IsValid() && B->BodySetup->BoneName != PelvisBone && !B->bSimulatePhysics) bFresh = true;
	if (!bFresh && SettleLeft == 0) Mesh->SetAllBodiesBelowSimulatePhysics(PelvisBone, true, true);
	Mesh->SetAllBodiesBelowPhysicsBlendWeight(PelvisBone, 1.f, false, true);
	Applied = -1.f; // ApplyShow sets the share shown again this tick
	// Hits reported on every body (bodies rebuilt since Setup - his size - lose the component's setting).
	Mesh->SetNotifyRigidBodyCollision(true);
	for (FBodyInstance* B : Mesh->Bodies) if (B) B->SetInstanceNotifyRBCollision(true);
	if (Show < 0.f) Show = BaseShow();
	// His weight (the asset's masses scaled to it) and damping in the joints. Both idempotent: Enable runs again after
	// every get-up.
	float Total = 0.f;
	for (FBodyInstance* B : Mesh->Bodies) if (B) Total += B->GetBodyMass();
	for (FBodyInstance* B : Mesh->Bodies)
		if (B)
		{
			B->SetMassScale(B->MassScale * FMath::Max(40.f, MassKg) / FMath::Max(1.f, Total));
			B->SetMaxDepenetrationVelocity(ComeApartCmPerS);
			B->AngularDamping = BodyAngDamping;
			B->UpdateDampingProperties();
		}
	ApplyLimits(LimitScale);
	LegsNow = BodyNow = ArmLNow = ArmRNow = NeckNow = -1.f;
	SetMuscles(1.f, 1.f);
	LegsOnTurf(false);
	PinPelvis(true);
	if (bFresh) BeginSettle();
}

// (A quarterback's throw cut to his stance at the next snap whipped his calf at 133 mph: the pose jumped, not the pelvis.)
void UFootballActiveRagdoll::NewSpot()
{
	if (bOn && bPinned && State == EState::Up) BeginSettle();
}

void UFootballActiveRagdoll::BeginSettle()
{
	if (SettleLeft == 0)
	{
		Mesh->SetAllBodiesBelowSimulatePhysics(PelvisBone, false, true);
		// Following the picture, he pushes no one (kinematic, a get-up's first frames swept through the man lying beside him).
		SettleCollision = Mesh->GetCollisionEnabled();
		if (SettleCollision == ECollisionEnabled::QueryAndPhysics) Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	SettleLeft = SettleFrames;
}

void UFootballActiveRagdoll::EndSettle()
{
	if (SettleLeft == 0) return;
	SettleLeft = 0;
	if (SettleCollision == ECollisionEnabled::QueryAndPhysics) Mesh->SetCollisionEnabled(SettleCollision);
	Mesh->SetAllBodiesBelowSimulatePhysics(PelvisBone, true, true);
	if (FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone)) PB->SetInstanceSimulatePhysics(false); // still pinned
	ResetToAnim();
	bResetAgain = true;
	bPinnedWas = false;
}

// Joint limits: the physics asset's own, times Scale (from the asset each time, so never compounded).
void UFootballActiveRagdoll::ApplyLimits(float Scale)
{
	const UPhysicsAsset* PA = Mesh->GetPhysicsAsset();
	if (!PA) return;
	for (FConstraintInstance* C : Mesh->Constraints)
	{
		if (!C) continue;
		for (const UPhysicsConstraintTemplate* T : PA->ConstraintSetup)
		{
			if (!T || T->DefaultInstance.JointName != C->JointName) continue;
			const FConeConstraint& Cone = T->DefaultInstance.ProfileInstance.ConeLimit;
			const FTwistConstraint& Twist = T->DefaultInstance.ProfileInstance.TwistLimit;
			auto Lim = [Scale](EAngularConstraintMotion Mo, float Deg) { return Mo == ACM_Limited ? FMath::Min(179.f, Deg * Scale) : Deg; };
			C->SetAngularSwing1Limit(Cone.Swing1Motion, Lim(Cone.Swing1Motion, Cone.Swing1LimitDegrees));
			C->SetAngularSwing2Limit(Cone.Swing2Motion, Lim(Cone.Swing2Motion, Cone.Swing2LimitDegrees));
			C->SetAngularTwistLimit(Twist.TwistMotion, Lim(Twist.TwistMotion, Twist.TwistLimitDegrees));
			break;
		}
	}
}

void UFootballActiveRagdoll::Disable()
{
	if (!bOn || !Mesh) return;
	bOn = false;
	if (SettleLeft > 0 && SettleCollision == ECollisionEnabled::QueryAndPhysics) Mesh->SetCollisionEnabled(SettleCollision);
	SettleLeft = 0;
	State = EState::Up;
	LegsOnTurf(true);
	ApplyLimits(1.f);
	for (FBodyInstance* B : Mesh->Bodies)
		if (B)
		{
			B->SetMassScale(1.f);
			B->SetOverrideMaxDepenetrationVelocity(false);
			if (const UBodySetup* BS = Cast<UBodySetup>(B->BodySetup.Get())) B->AngularDamping = BS->DefaultInstance.AngularDamping;
			B->UpdateDampingProperties();
		}
	if (FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone)) PB->SetInstanceSimulatePhysics(false);
	bPinned = false;
}

void UFootballActiveRagdoll::SetMuscles(float Legs, float Body, float ArmL, float ArmR, float Neck)
{
	if (ArmL < 0.f) ArmL = Body;
	if (ArmR < 0.f) ArmR = Body;
	if (Neck < 0.f) Neck = Body;
	auto Same = [](float A, float B) { return FMath::Abs(A - B) < 0.01f; };
	if (Same(Legs, LegsNow) && Same(Body, BodyNow) && Same(ArmL, ArmLNow) && Same(ArmR, ArmRNow) && Same(Neck, NeckNow)) return;
	LegsNow = Legs;
	BodyNow = Body;
	ArmLNow = ArmL;
	ArmRNow = ArmR;
	NeckNow = Neck;
	Muscles->ApplyPhysicalAnimationSettingsBelow(PelvisBone, Data(SpineM, Body), false);
	Muscles->ApplyPhysicalAnimationSettings(PelvisBone, FPhysicalAnimationData()); // the pelvis is ours: pinned, or DrivePelvis
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("thigh_l"), Data(LegsM, Legs), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("thigh_r"), Data(LegsM, Legs), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("clavicle_l"), Data(ArmsM, ArmL), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("clavicle_r"), Data(ArmsM, ArmR), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("neck_01"), Data(NeckM, Neck), true);
}

// Up, the legs don't touch the turf: the pinned pelvis carries him (it stands for the balance he'd keep), the legs follow
// the clip, and a foot dragged along the grass can't trip him. Going down, they do.
void UFootballActiveRagdoll::LegsOnTurf(bool bOnTurf)
{
	if (bLegsOnTurf == bOnTurf) return;
	bLegsOnTurf = bOnTurf;
	static const FName Legs[6] = {TEXT("thigh_l"), TEXT("calf_l"), TEXT("foot_l"), TEXT("thigh_r"), TEXT("calf_r"), TEXT("foot_r")};
	for (const FName& L : Legs)
		if (FBodyInstance* B = Mesh->GetBodyInstance(L))
		{
			B->SetResponseToChannel(ECC_WorldStatic, bOnTurf ? ECR_Block : ECR_Ignore);
			B->SetResponseToChannel(ECC_WorldDynamic, bOnTurf ? ECR_Block : ECR_Ignore);
		}
}

// -FootballFlingTrace: every body at a fall and for FlingTraceFor after it - speed, and how deep its lowest point is in
// the turf (TurfTopZ) - to find what throws a falling body.
namespace
{
constexpr float TurfTopZ = 2.f, FlingTraceFor = 0.4f;
bool FlingTrace()
{
	static const bool b = FParse::Param(FCommandLine::Get(), TEXT("FootballFlingTrace"));
	return b;
}
}

void UFootballActiveRagdoll::PinPelvis(bool bPin)
{
	FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone);
	if (!PB) return;
	bPinned = bPin;
	bWantWas = false;
	if (FlingTrace())
	{
		FTransform W;
		const FTransform Kept = MeshWhenAttached; // (no side effect on the game)
		const bool bW = AnimPelvis(W);
		MeshWhenAttached = Kept;
		UE_LOG(LogTemp, Display, TEXT("FlingTrace pin %d at %llu %s: pelvis body %s (%.0f mph), clip pelvis %s (%.0f cm away), mesh %s, attached %d, state %d"), bPin, uint64(GFrameCounter),
			   *GetOwner()->GetName(), *PB->GetUnrealWorldTransform().GetLocation().ToCompactString(), float(PB->GetUnrealWorldVelocity().Size()) / 44.7f,
			   bW ? *W.GetLocation().ToCompactString() : TEXT("-"), bW ? float(FVector::Dist(W.GetLocation(), PB->GetUnrealWorldTransform().GetLocation())) : -1.f,
			   *Mesh->GetComponentLocation().ToCompactString(), Mesh->GetAttachParent() != nullptr, int32(State));
	}
	if (bPin)
	{
		PB->SetInstanceSimulatePhysics(false);
		PB->PhysicsBlendWeight = 0.f;
		// The mesh back where the player puts it (free, it rode the pelvis); the pinned pelvis jumps the last of the gap.
		if (bFreeAttached && Mesh->GetAttachParent()) Mesh->SetRelativeTransform(MeshRel);
		bFreeAttached = false;
		return;
	}
	// Let go where it was pinned last frame (the picture may have moved the pinned pelvis since: the rest of him is still
	// there), at the speed it was going there (the clip's, measured while pinned; this asset has no spine_01 to read).
	// Its muscle's target starts where it is (bAnchored, next tick).
	// Still attached: the pelvis is the mesh's root body, and by default the engine detaches a mesh whose root body starts
	// simulating - a man bumped on his feet was left behind by his player (pinned back from there at 650 mph); the mesh
	// rides the pelvis till it's pinned again. A ragdoll's mesh is detached on purpose, by StartRagdoll.
	PB->SetInstanceSimulatePhysics(true, false, true);
	bFreeAttached = Mesh->GetAttachParent() != nullptr;
	PB->PhysicsBlendWeight = 1.f;
	if (bPinnedWas)
	{
		FTransform At = PinnedWas;
		At.SetScale3D(PB->GetUnrealWorldTransform().GetScale3D());
		PB->SetBodyTransform(At, ETeleportType::TeleportPhysics);
	}
	PB->SetLinearVelocity(bPinnedWas ? PinnedVel : FVector::ZeroVector, false);
	PB->SetAngularVelocityInRadians(bPinnedWas ? PinnedSpin : FVector::ZeroVector, false);
	bAnchored = false;
	bPinnedWas = false;
}

// Every simulated body (and the pelvis) moved as one from From to To - a teleport, keeping their speeds: a jump in the
// picture is no push.
void UFootballActiveRagdoll::ShiftBodies(const FTransform& From, const FTransform& To)
{
	const FQuat Turn = To.GetRotation() * From.GetRotation().Inverse();
	for (FBodyInstance* B : Mesh->Bodies)
	{
		if (!B) continue;
		FTransform T = B->GetUnrealWorldTransform();
		T.SetLocation(To.GetLocation() + Turn.RotateVector(T.GetLocation() - From.GetLocation()));
		T.SetRotation(Turn * T.GetRotation());
		B->SetBodyTransform(T, ETeleportType::TeleportPhysics);
	}
}

// Every body on his animated pose, at rest (after a settle, a pinned jump).
void UFootballActiveRagdoll::ResetToAnim()
{
	const TArray<FTransform>& Local = Mesh->GetBoneSpaceTransforms();
	if (!Mesh->GetSkinnedAsset()) return;
	const FReferenceSkeleton& Ref = Mesh->GetSkinnedAsset()->GetRefSkeleton();
	for (FBodyInstance* B : Mesh->Bodies)
	{
		if (!B || !B->BodySetup.IsValid()) continue;
		const int32 Bone = Mesh->GetBoneIndex(B->BodySetup->BoneName);
		if (Bone == INDEX_NONE || !Local.IsValidIndex(Bone)) continue;
		FTransform T = Local[Bone];
		for (int32 P = Ref.GetParentIndex(Bone); P != INDEX_NONE; P = Ref.GetParentIndex(P))
			if (Local.IsValidIndex(P)) T = T * Local[P];
		T = T * MeshWhenAttached;
		T.SetScale3D(B->GetUnrealWorldTransform().GetScale3D());
		B->SetBodyTransform(T, ETeleportType::ResetPhysics);
	}
}

void UFootballActiveRagdoll::TraceBodies(const TCHAR* When)
{
	static int32 Lines = 0;
	if (!FlingTrace() || !Mesh || Lines > 40000) return;
	FString S;
	for (const FBodyInstance* B : Mesh->Bodies)
	{
		if (!B || !B->BodySetup.IsValid()) continue;
		const float Mph = float(B->GetUnrealWorldVelocity().Size()) / 44.7f;
		const float Low = float(B->GetBodyBounds().Min.Z) - TurfTopZ;
		S += FString::Printf(TEXT(" %s=%.0fmph/%+.0fcm%s"), *B->BodySetup->BoneName.ToString(), Mph, Low, B->bSimulatePhysics ? TEXT("") : TEXT("(k)"));
		++Lines;
	}
	UE_LOG(LogTemp, Display, TEXT("FlingTrace %s at %llu %s since %.3f show %.2f legsturf %d:%s"), When, uint64(GFrameCounter), *GetOwner()->GetName(),
		   Since, Show, bLegsOnTurf, *S);
}

void UFootballActiveRagdoll::Bump(float InHard)
{
	if (!bOn || State == EState::Fall) return;
	Hard = State == EState::Bump ? FMath::Max(Hard, FMath::Clamp(InHard, 0.f, 1.f)) : FMath::Clamp(InHard, 0.f, 1.f);
	UE_LOG(LogTemp, Verbose, TEXT("FootballActiveRagdoll bump at %llu %s (%.2f)"), uint64(GFrameCounter), *GetOwner()->GetName(), InHard);
	State = EState::Bump;
	Since = 0.f;
	EndSettle();
	if (bPinned) PinPelvis(false);
}

void UFootballActiveRagdoll::Fall(bool bReachL, bool bReachR)
{
	if (!bOn) return;
	// The pose he falls toward can jump off the body (the clip held as the ragdoll takes over turned the pelvis 15-30 deg):
	// the pelvis is driven from where it is, the gap kept (measured on the next tick, again whenever Fall is called).
	bMeasureGap = true;
	if (State == EState::Fall) return;
	bReach[0] = bReachL && !CatchFallOff();
	bReach[1] = bReachR && !CatchFallOff();
	FallDir = FVector::ZeroVector;
	PlantedAt = -1.f;
	UE_LOG(LogTemp, Verbose, TEXT("FootballActiveRagdoll fall at %llu %s"), uint64(GFrameCounter), *GetOwner()->GetName());
	Since = 0.f;
	TraceBodies(TEXT("fall-before"));
	State = EState::Fall;
	EndSettle();
	if (bPinned) PinPelvis(false);
	LegsOnTurf(true);
	if (Muscles) Muscles->SetStrengthMultiplyer(1.f);
	TraceBodies(TEXT("fall-after"));
}

// The clip's pelvis in the world: its bone-space pose up the chain, on the mesh where the player puts it. With the pelvis
// free the mesh rides the pelvis (and a target measured from it ran away ahead of him, flinging him): then it's the mesh
// on its parent as it sat when the pelvis was let go, and once a ragdoll's mesh is detached, where it was last attached.
bool UFootballActiveRagdoll::AnimPelvis(FTransform& Out)
{
	const TArray<FTransform>& Local = Mesh->GetBoneSpaceTransforms();
	const int32 Pelvis = Mesh->GetBoneIndex(PelvisBone);
	if (Pelvis == INDEX_NONE || !Local.IsValidIndex(Pelvis) || !Mesh->GetSkinnedAsset()) return false;
	const FReferenceSkeleton& Ref = Mesh->GetSkinnedAsset()->GetRefSkeleton();
	FTransform T = Local[Pelvis];
	for (int32 P = Ref.GetParentIndex(Pelvis); P != INDEX_NONE; P = Ref.GetParentIndex(P))
		if (Local.IsValidIndex(P)) T = T * Local[P];
	if (const USceneComponent* Parent = Mesh->GetAttachParent())
	{
		if (bPinned) MeshRel = Mesh->GetRelativeTransform();
		MeshWhenAttached = bPinned ? Mesh->GetComponentTransform() : MeshRel * Parent->GetSocketTransform(Mesh->GetAttachSocketName());
	}
	else bFreeAttached = false;
	Out = T * MeshWhenAttached;
	Out.RemoveScaling();
	return true;
}

// The pelvis muscle while it's free: a spring-damper toward the clip's pelvis (place, speed and turn), by PelvisStrength,
// gravity held by GravityHeld - the same acceleration on every part (pushing the whole weight through the light pelvis
// shook him apart), and the turn given to the body as one about the pelvis (the pelvis alone couldn't steer the rest).
// Damped against the whole body's motion (what it pushes; the pelvis's own wobble fed back into the body), and in the
// stable form (the push allows for the frame's length: at 30 fps the plain one overshot more every frame - a bumped man's
// spin went past 10,000 deg/s in 0.7 s and blew him apart).
void UFootballActiveRagdoll::DrivePelvis(const FTransform& Want, float Dt)
{
	FBodyInstance* B = Mesh->GetBodyInstance(PelvisBone);
	if (!B || Dt <= 0.f) return;
	const FTransform Now = B->GetUnrealWorldTransform();
	const FVector WantVel = bWantWas ? (Want.GetLocation() - WantWas) / Dt : B->GetUnrealWorldVelocity();
	WantWas = Want.GetLocation();
	bWantWas = true;
	float Mass = 0.f;
	FVector Vel = FVector::ZeroVector, Spin = FVector::ZeroVector;
	for (const FBodyInstance* Part : Mesh->Bodies)
		if (Part)
		{
			const float M = Part->GetBodyMass();
			Mass += M;
			Vel += M * Part->GetUnrealWorldVelocity();
			Spin += M * Part->GetUnrealWorldAngularVelocityInRadians();
		}
	if (Mass <= 0.f) return;
	Vel /= Mass;
	Spin /= Mass;
	const float S = PelvisStrength;
	// Stable PD: a = (Kp (err - relvel dt) - Kd relvel) / (1 + Kd dt).
	const float Kp = 400.f * S, Kd = 40.f * FMath::Sqrt(S);
	const FVector RelVel = Vel - WantVel;
	FVector Acc = (Kp * (Want.GetLocation() - Now.GetLocation() - RelVel * Dt) - Kd * RelVel) / (1.f + Kd * Dt);
	Acc.Z += 980.f * GravityHeld;
	for (FBodyInstance* Part : Mesh->Bodies)
		if (Part) Part->AddForce(Acc, false, true);
	FQuat Err = Want.GetRotation() * Now.GetRotation().Inverse();
	Err.EnforceShortestArcWith(FQuat::Identity);
	FVector Axis;
	float Angle;
	Err.ToAxisAndAngle(Axis, Angle);
	if (Angle > PI) Angle -= 2.f * PI;
	const float KpA = 300.f * S, KdA = 35.f * FMath::Sqrt(S);
	const FVector AngAcc = (KpA * (Angle * Axis - Spin * Dt) - KdA * Spin) / (1.f + KdA * Dt);
	const FVector Pivot = Now.GetLocation();
	for (FBodyInstance* Part : Mesh->Bodies)
		if (Part)
		{
			Part->AddTorqueInRadians(AngAcc, false, true);
			Part->AddForce(FVector::CrossProduct(AngAcc, Part->GetCOMPosition() - Pivot), false, true);
		}
}

void UFootballActiveRagdoll::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!bOn || !Mesh || !Muscles) return;
	const float Dt = FMath::Min(DeltaTime, 1.f / 30.f);
	FTransform Want;
	if (!AnimPelvis(Want)) return;
	if (State == EState::Fall)
	{
		const FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone);
		if (bMeasureGap && PB)
		{
			FallGap = PB->GetUnrealWorldTransform().GetRelativeTransform(Want);
			FallGap.RemoveScaling();
			bWantWas = false; // no speed read from the jump
		}
		bMeasureGap = false;
		Want = FallGap * Want;
	}
	// A check that the clip's pelvis is read right: pinned, the pelvis body is the clip's (a few players, once).
	static int32 Logged = 0;
	if (bPinned && Logged < 6 && ++Checks == 120)
	{
		++Logged;
		const FTransform Body = Mesh->GetBodyInstance(PelvisBone) ? Mesh->GetBodyInstance(PelvisBone)->GetUnrealWorldTransform() : Want;
		UE_LOG(LogTemp, Display, TEXT("FootballActiveRagdoll %s: the clip's pelvis read %.1f in, %.0f deg from the pinned pelvis"), *GetOwner()->GetName(),
			   FVector::Dist(Body.GetLocation(), Want.GetLocation()) / 2.54f, FMath::RadiansToDegrees(Body.GetRotation().AngularDistance(Want.GetRotation())));
	}
	// A body thrown off (over 80 mph: a fling) is a bug: log it, with what he was doing.
	{
		float Fast = 0.f;
		FName Which;
		for (const FBodyInstance* B : Mesh->Bodies)
			if (B && B->BodySetup.IsValid() && B->bSimulatePhysics && float(B->GetUnrealWorldVelocity().Size()) > Fast) { Fast = float(B->GetUnrealWorldVelocity().Size()); Which = B->BodySetup->BoneName; }
		static int32 Flings = 0;
		if (Fast <= 3600.f) ++Life;
		if (Fast > 3600.f && Flings < 40 && ++Life > 30)
		{
			++Flings;
			UE_LOG(LogTemp, Display, TEXT("FootballActiveRagdoll fling at %llu %s: %s at %.0f mph, state %d since %.2f s, pinned %d, attached %d"), uint64(GFrameCounter),
				   *GetOwner()->GetName(), *Which.ToString(), Fast / 44.7f, int32(State), Since, bPinned, Mesh->GetAttachParent() != nullptr);
		}
	}
	ApplyShow(Dt);
	if (State == EState::Fall && Since < FlingTraceFor) TraceBodies(TEXT("tick"));
	if (FlingTrace())
	{
		// The clip's pelvis, the mesh and the actor jumping in one frame (what a pinned pelvis is dragged by).
		const FVector MeshAt = Mesh->GetComponentLocation(), ActorAt = GetOwner()->GetActorLocation();
		const float WantJump = float(FVector::Dist(Want.GetLocation(), TraceWantWas)), MeshJump = float(FVector::Dist(MeshAt, TraceMeshWas));
		static int32 Jumps = 0;
		if (TraceFrames > 0 && (WantJump > 20.f || MeshJump > 20.f) && Jumps < 400)
		{
			++Jumps;
			const FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone);
			UE_LOG(LogTemp, Display, TEXT("FlingTrace jump at %llu %s: clip pelvis %.0f cm, mesh %.0f cm, actor %.0f cm, state %d pinned %d attached %d; mesh %s pelvis body %s clip pelvis %s actor %s"), uint64(GFrameCounter),
				   *GetOwner()->GetName(), WantJump, MeshJump, float(FVector::Dist(ActorAt, TraceActorWas)), int32(State), bPinned, Mesh->GetAttachParent() != nullptr,
				   *MeshAt.ToCompactString(), PB ? *PB->GetUnrealWorldTransform().GetLocation().ToCompactString() : TEXT("-"), *Want.GetLocation().ToCompactString(), *ActorAt.ToCompactString());
		}
		TraceWantWas = Want.GetLocation();
		TraceMeshWas = MeshAt;
		TraceActorWas = ActorAt;
		++TraceFrames;
	}
	// The picture's jumps (see JumpCmPerS) and the hand-overs, before physics sees them.
	if (bResetAgain)
	{
		bResetAgain = false;
		ResetToAnim();
	}
	if (SettleLeft > 0 && --SettleLeft == 0)
	{
		SettleLeft = 1; // (EndSettle's own test)
		EndSettle();
		bWantPrev = false;
	}
	const bool bJump = bWantPrev && Dt > 0.f
		&& (FVector::Dist(Want.GetLocation(), WantPrev.GetLocation()) > JumpCmPerS * Dt
			|| FMath::RadiansToDegrees(Want.GetRotation().AngularDistance(WantPrev.GetRotation())) > JumpDegPerS * Dt);
	if (bJump)
	{
		static int32 JumpsLogged = 0;
		if (JumpsLogged < 5000 && ++JumpsLogged)
			UE_LOG(LogTemp, Display, TEXT("FootballActiveRagdoll jump at %llu %s: the clip's pelvis %.0f cm, %.0f deg in a frame (%s)"), uint64(GFrameCounter), *GetOwner()->GetName(),
				   float(FVector::Dist(Want.GetLocation(), WantPrev.GetLocation())), FMath::RadiansToDegrees(Want.GetRotation().AngularDistance(WantPrev.GetRotation())),
				   bPinned ? TEXT("pinned: onto the new pose") : TEXT("free: its target holds"));
		// Pinned: every body onto the picture's new pose, at rest - placed where the picture is, not moved by the jump (a
		// new spot has already carried the bodies with the actor: moved again they went 50 m and flew back) - and again
		// next tick (the speed a switch from kinematic carries lands a frame late).
		if (bPinned && SettleLeft > 0) BeginSettle();
		else if (bPinned)
		{
			ResetToAnim();
			bResetAgain = true;
		}
		else if (bAnchored)
		{
			// The target stays where it was: the jump goes into the anchor.
			AnchorOff -= Want.GetLocation() - WantPrev.GetLocation();
			AnchorRot = AnchorRot * WantPrev.GetRotation() * Want.GetRotation().Inverse();
		}
		bWantWas = false; // (no target speed across it)
		bPinnedWas = false;
	}
	WantPrev = Want;
	bWantPrev = true;
	if (bPinned)
	{
		// Where and how fast the pinned pelvis goes (a release starts from it).
		if (bPinnedWas && Dt > 0.f)
		{
			PinnedVel = (Want.GetLocation() - PinnedWas.GetLocation()) / Dt;
			const FQuat D = (Want.GetRotation() * PinnedWas.GetRotation().Inverse()).GetShortestArcWith(FQuat::Identity);
			FVector Axis;
			float Angle;
			D.ToAxisAndAngle(Axis, Angle);
			if (Angle > PI) Angle -= 2.f * PI;
			PinnedSpin = Axis * (Angle / Dt);
		}
		else PinnedVel = PinnedSpin = FVector::ZeroVector;
		PinnedWas = Want;
		bPinnedWas = true;
	}
	else if (!bAnchored)
	{
		// Freed: the muscle's target starts where the pelvis is, the clip's moves from there.
		const FTransform Now = Mesh->GetBodyInstance(PelvisBone)->GetUnrealWorldTransform();
		AnchorOff = Now.GetLocation() - Want.GetLocation();
		AnchorRot = Now.GetRotation() * Want.GetRotation().Inverse();
		bAnchored = true;
		bWantWas = false;
	}
	FTransform Target = Want;
	if (!bPinned)
	{
		Target.SetLocation(Want.GetLocation() + AnchorOff);
		Target.SetRotation((AnchorRot * Want.GetRotation()).GetNormalized());
	}
	if (State == EState::Up) return;
	Since += Dt;
	if (State == EState::Bump)
	{
		const float Dip = FMath::Lerp(DipSoft, DipHard, Hard);
		const float Back = FMath::Clamp((Since - DipIn) / BackIn, 0.f, 1.f);
		const float Body = Since < DipIn ? FMath::Lerp(1.f, Dip, Since / DipIn) : FMath::Lerp(Dip, 1.f, Back);
		PelvisStrength = Since < DipIn ? FMath::Lerp(1.f, DipPelvis, Since / DipIn) : FMath::Lerp(DipPelvis, 1.f, Back);
		GravityHeld = 1.f;
		SetMuscles(FMath::Lerp(1.f, Body, 0.5f), Body);
		if (!bPinned)
		{
			// A stay-up hit: the anchor goes as he comes back, so he ends on the clip.
			if (Since > DipIn)
			{
				const float K = FMath::Clamp(Dt / FMath::Max(Dt, DipIn + BackIn - Since), 0.f, 1.f);
				AnchorOff *= 1.f - K;
				AnchorRot = FQuat::Slerp(AnchorRot, FQuat::Identity, K).GetNormalized();
			}
			DrivePelvis(Target, Dt);
			const FTransform Now = Mesh->GetBodyInstance(PelvisBone)->GetUnrealWorldTransform();
			const float Off = float(FVector::Dist(Now.GetLocation(), Want.GetLocation()));
			const float Deg = FMath::RadiansToDegrees(Now.GetRotation().AngularDistance(Want.GetRotation()));
			if (Since >= RepinLatest || (Since >= RepinAfter && Off < RepinCm && Deg < RepinDeg))
			{
				UE_LOG(LogTemp, Verbose, TEXT("FootballActiveRagdoll %s: pinned again at %.2f s, the pelvis jumps %.1f in, %.0f deg"), *GetOwner()->GetName(),
					   Since, Off / 2.54f, Deg);
				ShiftBodies(Now, Want); // onto the clip as one (pinned, the pelvis would go there in a frame)
				PinPelvis(true);
			}
		}
		if (bPinned && Back >= 1.f)
		{
			State = EState::Up;
			SetMuscles(1.f, 1.f);
		}
		return;
	}
	// Falling, then down.
	PelvisStrength = GravityHeld = FMath::Clamp(1.f - Since / PelvisLetGo, 0.f, 1.f);
	float Rest = FMath::Lerp(1.f, BraceFloor, FMath::Clamp(Since / FadeIn, 0.f, 1.f));
	if (Since > LieAfter) Rest = FMath::Lerp(BraceFloor, LieFloor, FMath::Clamp((Since - LieAfter) / LieIn, 0.f, 1.f));
	if (CatchFallOff()) SetMuscles(Rest, Rest);
	else CatchFall(Rest, Dt);
	if (PelvisStrength > 0.f) DrivePelvis(Target, Dt);
}

void UFootballActiveRagdoll::CatchFall(float Rest, float Dt)
{
	static const FName Hands[2] = {TEXT("hand_l"), TEXT("hand_r")}, Forearms[2] = {TEXT("lowerarm_l"), TEXT("lowerarm_r")},
					   Shoulders[2] = {TEXT("upperarm_l"), TEXT("upperarm_r")};
	const float Neck = Since < LieAfter ? FMath::Max(Rest, NeckHold) : FMath::Lerp(NeckHold, Rest, FMath::Clamp((Since - LieAfter) / LieIn, 0.f, 1.f));
	float Arm[2] = {Rest, Rest};
	FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone);
	FBodyInstance* Head = Mesh->GetBodyInstance(TEXT("head"));
	if (PB && Head && (bReach[0] || bReach[1]) && Since >= ReachFrom)
	{
		// The way he's falling: where he's going and where he leans, along the turf; fixed once he reaches.
		if (FallDir.IsNearlyZero())
		{
			const FVector Vel = PB->GetUnrealWorldVelocity(), Lean = Head->GetCOMPosition() - PB->GetCOMPosition();
			FVector D = FVector(Vel.X, Vel.Y, 0.f) + 4.f * FVector(Lean.X, Lean.Y, 0.f);
			if (D.Size() < 50.f) D = GetOwner()->GetActorForwardVector();
			FallDir = D.GetSafeNormal2D();
		}
		// Caught: a reaching hand at the turf, or too late to.
		if (PlantedAt < 0.f)
			for (int32 S = 0; S < 2; ++S)
				if (FBodyInstance* H = bReach[S] ? Mesh->GetBodyInstance(Hands[S]) : nullptr; H && float(H->GetBodyBounds().Min.Z) - TurfTopZ < PlantCm)
					PlantedAt = Since;
		if (PlantedAt < 0.f && Since >= ReachUntil) PlantedAt = Since;
		if (PlantedAt == Since)
			for (int32 S = 0; S < 2; ++S)
				if (FBodyInstance* H = Mesh->GetBodyInstance(Hands[S])) PlantedHand[S] = FVector(H->GetCOMPosition().X, H->GetCOMPosition().Y, TurfTopZ + HandUpCm);
		const float Pull = PlantedAt < 0.f ? FMath::Clamp((Since - ReachFrom) / ReachIn, 0.f, 1.f) : (Since - PlantedAt < BraceFor ? 1.f : 0.f);
		const float Braced = PlantedAt < 0.f ? 0.f : FMath::Clamp(1.f - (Since - PlantedAt - BraceFor) / GiveIn, 0.f, 1.f);
		const FVector Chest = PB->GetCOMPosition();
		for (int32 S = 0; S < 2; ++S)
		{
			if (!bReach[S]) continue;
			FBodyInstance* H = Mesh->GetBodyInstance(Hands[S]);
			FBodyInstance* Sh = Mesh->GetBodyInstance(Shoulders[S]);
			if (!H || !Sh) continue;
			Arm[S] = PlantedAt < 0.f ? FMath::Min(Rest, ArmsReach) : FMath::Lerp(Rest, FMath::Max(Rest, BraceArms), Braced);
			if (Pull <= 0.f) continue;
			FVector Spot = PlantedHand[S];
			if (PlantedAt < 0.f)
			{
				const FVector Out = (Sh->GetCOMPosition() - Chest).GetSafeNormal2D();
				Spot = Sh->GetCOMPosition() + ReachCm * FallDir + ReachOutCm * Out;
				Spot.Z = TurfTopZ + HandUpCm;
			}
			const FVector Acc = (ReachKp * (Spot - H->GetCOMPosition()) - ReachKd * H->GetUnrealWorldVelocity()).GetClampedToMaxSize(ReachMax) * Pull;
			H->AddForce(Acc, false, true);
			if (FBodyInstance* F = Mesh->GetBodyInstance(Forearms[S])) F->AddForce(0.5f * Acc, false, true);
		}
	}
	SetMuscles(Rest, Rest, Arm[0], Arm[1], Neck);
}
