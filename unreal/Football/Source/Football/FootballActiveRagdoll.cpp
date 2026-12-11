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
const FName PelvisBone(TEXT("pelvis"));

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
	Mesh->SetAllBodiesBelowSimulatePhysics(PelvisBone, true, true);
	Mesh->SetAllBodiesBelowPhysicsBlendWeight(PelvisBone, 1.f, false, true);
	// His weight (the asset's masses scaled to it) and damping in the joints. Both idempotent: Enable runs again after
	// every get-up.
	float Total = 0.f;
	for (FBodyInstance* B : Mesh->Bodies) if (B) Total += B->GetBodyMass();
	for (FBodyInstance* B : Mesh->Bodies)
		if (B)
		{
			B->SetMassScale(B->MassScale * FMath::Max(40.f, MassKg) / FMath::Max(1.f, Total));
			B->AngularDamping = BodyAngDamping;
			B->UpdateDampingProperties();
		}
	ApplyLimits(LimitScale);
	LegsNow = BodyNow = -1.f;
	SetMuscles(1.f, 1.f);
	LegsOnTurf(false);
	PinPelvis(true);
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
	State = EState::Up;
	LegsOnTurf(true);
	ApplyLimits(1.f);
	for (FBodyInstance* B : Mesh->Bodies)
		if (B)
		{
			B->SetMassScale(1.f);
			if (const UBodySetup* BS = Cast<UBodySetup>(B->BodySetup.Get())) B->AngularDamping = BS->DefaultInstance.AngularDamping;
			B->UpdateDampingProperties();
		}
	if (FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone)) PB->SetInstanceSimulatePhysics(false);
	bPinned = false;
}

void UFootballActiveRagdoll::SetMuscles(float Legs, float Body)
{
	if (FMath::Abs(Legs - LegsNow) < 0.01f && FMath::Abs(Body - BodyNow) < 0.01f) return;
	LegsNow = Legs;
	BodyNow = Body;
	Muscles->ApplyPhysicalAnimationSettingsBelow(PelvisBone, Data(SpineM, Body), false);
	Muscles->ApplyPhysicalAnimationSettings(PelvisBone, FPhysicalAnimationData()); // the pelvis is ours: pinned, or DrivePelvis
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("thigh_l"), Data(LegsM, Legs), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("thigh_r"), Data(LegsM, Legs), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("clavicle_l"), Data(ArmsM, Body), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("clavicle_r"), Data(ArmsM, Body), true);
	Muscles->ApplyPhysicalAnimationSettingsBelow(TEXT("neck_01"), Data(NeckM, Body), true);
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

void UFootballActiveRagdoll::PinPelvis(bool bPin)
{
	FBodyInstance* PB = Mesh->GetBodyInstance(PelvisBone);
	if (!PB) return;
	bPinned = bPin;
	bWantWas = false;
	if (bPin)
	{
		PB->SetInstanceSimulatePhysics(false);
		PB->PhysicsBlendWeight = 0.f;
		// The mesh back where the player puts it (free, it rode the pelvis); the pinned pelvis jumps the last of the gap.
		if (bFreeAttached && Mesh->GetAttachParent()) Mesh->SetRelativeTransform(MeshRel);
		bFreeAttached = false;
		return;
	}
	// Let go at the speed the body around it has (a kinematic body has none of its own).
	const FBodyInstance* Spine = Mesh->GetBodyInstance(TEXT("spine_01"));
	const FVector Vel = Spine ? Spine->GetUnrealWorldVelocity() : FVector::ZeroVector;
	const FVector Spin = Spine ? Spine->GetUnrealWorldAngularVelocityInRadians() : FVector::ZeroVector;
	// Still attached: the pelvis is the mesh's root body, and by default the engine detaches a mesh whose root body starts
	// simulating - a man bumped on his feet was left behind by his player (the drive chased a target that stopped moving
	// and blew him apart).
	PB->SetInstanceSimulatePhysics(true, false, true);
	bFreeAttached = Mesh->GetAttachParent() != nullptr;
	PB->PhysicsBlendWeight = 1.f;
	PB->SetLinearVelocity(Vel, false);
	PB->SetAngularVelocityInRadians(Spin, false);
}

void UFootballActiveRagdoll::Bump(float InHard)
{
	if (!bOn || State == EState::Fall) return;
	Hard = State == EState::Bump ? FMath::Max(Hard, FMath::Clamp(InHard, 0.f, 1.f)) : FMath::Clamp(InHard, 0.f, 1.f);
	UE_LOG(LogTemp, Verbose, TEXT("FootballActiveRagdoll bump at %llu %s (%.2f)"), uint64(GFrameCounter), *GetOwner()->GetName(), InHard);
	State = EState::Bump;
	Since = 0.f;
	if (bPinned) PinPelvis(false);
}

void UFootballActiveRagdoll::Fall()
{
	if (!bOn) return;
	// The pose he falls toward can jump off the body (the clip held as the ragdoll takes over turned the pelvis 15-30 deg):
	// the pelvis is driven from where it is, the gap kept (measured on the next tick, again whenever Fall is called).
	bMeasureGap = true;
	if (State == EState::Fall) return;
	UE_LOG(LogTemp, Verbose, TEXT("FootballActiveRagdoll fall at %llu %s"), uint64(GFrameCounter), *GetOwner()->GetName());
	State = EState::Fall;
	Since = 0.f;
	if (bPinned) PinPelvis(false);
	LegsOnTurf(true);
	if (Muscles) Muscles->SetStrengthMultiplyer(1.f);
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
			if (B && B->BodySetup.IsValid() && float(B->GetUnrealWorldVelocity().Size()) > Fast) { Fast = float(B->GetUnrealWorldVelocity().Size()); Which = B->BodySetup->BoneName; }
		static int32 Flings = 0;
		if (Fast <= 3600.f) ++Life;
		if (Fast > 3600.f && Flings < 40 && ++Life > 30)
		{
			++Flings;
			UE_LOG(LogTemp, Display, TEXT("FootballActiveRagdoll fling at %llu %s: %s at %.0f mph, state %d since %.2f s, pinned %d, attached %d"), uint64(GFrameCounter),
				   *GetOwner()->GetName(), *Which.ToString(), Fast / 44.7f, int32(State), Since, bPinned, Mesh->GetAttachParent() != nullptr);
		}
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
			DrivePelvis(Want, Dt);
			const FTransform Now = Mesh->GetBodyInstance(PelvisBone)->GetUnrealWorldTransform();
			const float Off = float(FVector::Dist(Now.GetLocation(), Want.GetLocation()));
			const float Deg = FMath::RadiansToDegrees(Now.GetRotation().AngularDistance(Want.GetRotation()));
			if (Since >= RepinLatest || (Since >= RepinAfter && Off < RepinCm && Deg < RepinDeg))
			{
				UE_LOG(LogTemp, Verbose, TEXT("FootballActiveRagdoll %s: pinned again at %.2f s, the pelvis jumps %.1f in, %.0f deg"), *GetOwner()->GetName(),
					   Since, Off / 2.54f, Deg);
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
	SetMuscles(Rest, Rest);
	if (PelvisStrength > 0.f) DrivePelvis(Want, Dt);
}
