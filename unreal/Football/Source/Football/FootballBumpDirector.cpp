#include "FootballBumpDirector.h"

#include "Animation/AnimSequence.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "FootballField.h"
#include "FootballPlayerVisual.h"
#include "GameFramework/PlayerController.h"
#include "PhysicsEngine/BodySetup.h"
#include "PhysicsEngine/ConstraintInstance.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "UnrealClient.h"

namespace
{
// The script, the same in both lanes. Speeds in cm/s: a jog (8 mph), a run (13 mph), a full sprint (20 mph).
constexpr float Speeds[3] = {360.f, 580.f, 890.f};
const TCHAR* const SpeedNames[3] = {TEXT("JOG  8 mph"), TEXT("RUN  13 mph"), TEXT("FULL SPRINT  20 mph")};
constexpr float ContactTime = 0.8f; // s into the rep
constexpr float ContactGap = 100.f; // cm between the two pelvises at contact (chests and arms meet)
constexpr float RepLength = 3.6f;
constexpr float StopIn = 0.35f;     // s: a man who stays up is stopped by the hit in this long
constexpr float LimpAfter = 0.35f;  // s: today, the canned clip plays this long before the faller goes limp (as BeginFall)
// Lanes: today far (+Y), the active ragdoll near (-Y), apart along X so the run-ups never cross.
const FVector TodayAt(-330.f, 150.f, 0.f);
const FVector ActiveAt(330.f, -150.f, 0.f);

// Active ragdoll muscles at full strength (FPhysicalAnimationData: orientation / angular-velocity strength, and for the
// pelvis position / velocity strength in the world). The legs and pelvis near fully animated, the upper body softer;
// the spine as the game's springs today, the arms softer still so they give on contact.
struct FMuscle { float Orient, AngVel, Pos, Vel; };
constexpr FMuscle LegsM{40000.f, 4000.f, 0.f, 0.f};
constexpr FMuscle SpineM{22000.f, 2600.f, 0.f, 0.f};
constexpr FMuscle ArmsM{12000.f, 1500.f, 0.f, 0.f};
constexpr FMuscle NeckM{26000.f, 3000.f, 0.f, 0.f};
constexpr float BraceFloor = 0.25f;   // a faller's muscles fade to this, never to zero
constexpr float FadeIn = 0.35f;       // s: ... over this long
constexpr float PelvisLetGo = 0.2f;   // s: a faller's pelvis lets go of its place in the world over this long
constexpr float TargetMassKg = 105.f; // a pro player; the physics asset's own masses are scaled to it
constexpr float BodyAngDamping = 1.5f;

// Launch overrides for trying settings without a rebuild: -FootballBumpPelvis=X, -FootballBumpMuscle=X scale them.
float PelvisScale = 1.f, MuscleScale = 1.f;
// The run check's knobs: -FootballBumpDamp=X (each body's angular damping), -FootballBumpTurf=1 (legs on the turf).
float AngDamping = BodyAngDamping;
bool bTurf = false;
// Every joint limit on the active body times this: the physics asset's own (thigh swing 55, spine 10 deg a joint) cut a
// running stride short, the feet 10-13 in off the clip; twice them is as good as free (and free blew him apart).
// -FootballBumpLimits=X overrides (0 frees them).
float LimitScale = 2.f;
// Up and running, the active ragdoll's pelvis is pinned to the clip and the rest of him is on muscles; a hit lets it go
// into physics (a floating pelvis held by our drive left him leaning 26-31 deg off the clip in a plain run).
// -FootballBumpFloat: the old floating pelvis, to compare.
bool bFloatPelvis = false;
constexpr float RepinAfter = 0.7f;  // s after the hit: a man who stayed up gets his pelvis pinned back once it's near the clip's
constexpr float RepinLatest = 1.4f; // ... or by this long, wherever it is

FPhysicalAnimationData Data(const FMuscle& M, float Scale, bool bWorld)
{
	Scale *= bWorld ? PelvisScale : MuscleScale;
	FPhysicalAnimationData D;
	D.bIsLocalSimulation = !bWorld;
	D.OrientationStrength = M.Orient * Scale;
	D.AngularVelocityStrength = M.AngVel * Scale;
	D.PositionStrength = M.Pos * Scale;
	D.VelocityStrength = M.Vel * Scale;
	return D;
}

UAnimSequence* Clip(const TCHAR* Path)
{
	return LoadObject<UAnimSequence>(nullptr, Path);
}

UTextRenderComponent* MakeText(AActor* Owner, const TCHAR* Name, const FVector& At, float Size, const FColor& Colour)
{
	UTextRenderComponent* T = NewObject<UTextRenderComponent>(Owner, Name);
	T->SetupAttachment(Owner->GetRootComponent());
	T->RegisterComponent();
	T->SetWorldLocation(At);
	T->SetWorldRotation(FRotator(0.f, -90.f, 0.f)); // reads from -Y, where the camera is
	T->SetHorizontalAlignment(EHTA_Center);
	T->SetWorldSize(Size);
	T->SetTextRenderColor(Colour);
	return T;
}
}

AFootballBumpDirector::AFootballBumpDirector()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void AFootballBumpDirector::BeginPlay()
{
	Super::BeginPlay();
	FParse::Value(FCommandLine::Get(), TEXT("FootballBumpSpeed="), OnlySpeed);
	FParse::Value(FCommandLine::Get(), TEXT("FootballGifDir="), GifDir);
	if (OnlySpeed >= 0) Rep = FMath::Clamp(OnlySpeed, 0, 2);
	FParse::Value(FCommandLine::Get(), TEXT("FootballBumpPelvis="), PelvisScale);
	FParse::Value(FCommandLine::Get(), TEXT("FootballBumpMuscle="), MuscleScale);
	FParse::Value(FCommandLine::Get(), TEXT("FootballBumpDamp="), AngDamping);
	bTurf = FParse::Param(FCommandLine::Get(), TEXT("FootballBumpTurf"));
	FParse::Value(FCommandLine::Get(), TEXT("FootballBumpLimits="), LimitScale);
	bFloatPelvis = FParse::Param(FCommandLine::Get(), TEXT("FootballBumpFloat"));
	bRunOnly = FParse::Param(FCommandLine::Get(), TEXT("FootballBumpRun"));

	FootballField::Spawn(GetWorld(), -10, 30, false);
	RunClip = Clip(TEXT("/Game/Animation/Locomotion/M_Neutral_Run_Loop_F.M_Neutral_Run_Loop_F"));
	SprintClip = Clip(TEXT("/Game/Animation/Locomotion/M_Neutral_Sprint_Loop_F.M_Neutral_Sprint_Loop_F"));
	HitVictim = Clip(TEXT("/Game/Animation/Contact/M_relaxed_ragdoll_tackle_run_F_Lfoot_V.M_relaxed_ragdoll_tackle_run_F_Lfoot_V"));
	HitTackler = Clip(TEXT("/Game/Animation/Contact/M_relaxed_ragdoll_tackle_run_F_Lfoot_A.M_relaxed_ragdoll_tackle_run_F_Lfoot_A"));
	UE_LOG(LogTemp, Display, TEXT("FootballBump clips: run %d sprint %d victim %d tackler %d"), RunClip != nullptr, SprintClip != nullptr,
		   HitVictim != nullptr, HitTackler != nullptr);

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Camera = GetWorld()->SpawnActor<ACameraActor>(FVector(0.f, -1050.f, 230.f), FRotator::ZeroRotator, Params);
	Camera->SetActorRotation((FVector(0.f, 0.f, 90.f) - Camera->GetActorLocation()).Rotation());
	Camera->GetCameraComponent()->SetFieldOfView(65.f);
	Camera->GetCameraComponent()->PostProcessSettings.bOverride_MotionBlurAmount = true; // stills that show the pose
	Camera->GetCameraComponent()->PostProcessSettings.MotionBlurAmount = 0.f;
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) PC->SetViewTarget(Camera);

	Title = MakeText(this, TEXT("Title"), FVector(0.f, 0.f, 270.f), 34.f, FColor::White);
	LabelToday = MakeText(this, TEXT("LabelToday"), TodayAt + FVector(0.f, 0.f, 215.f), 24.f, FColor(255, 200, 120));
	LabelToday->SetText(FText::FromString(bRunOnly ? TEXT("THE CLIP") : TEXT("TODAY: goes limp")));
	LabelActive = MakeText(this, TEXT("LabelActive"), ActiveAt + FVector(0.f, 0.f, 215.f), 24.f, FColor(140, 220, 255));
	LabelActive->SetText(FText::FromString(bRunOnly ? TEXT("ACTIVE") : TEXT("ACTIVE: muscles")));
	NewRep();
}

void AFootballBumpDirector::NewRep()
{
	for (FRunner& R : Runners)
		if (R.V) R.V->Destroy();
	Runners.Reset();
	RepTime = 0.f;
	bContact = false;
	const float S = Speeds[Rep];
	Title->SetText(FText::FromString(SpeedNames[Rep]));
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	for (int32 Lane = 0; Lane < 2; ++Lane)
		for (int32 Who = 0; Who < (bRunOnly ? 1 : 2); ++Who)
		{
			FRunner R;
			R.bActive = Lane == 1;
			R.bCarrier = Who == 0;
			R.Dir = R.bCarrier ? 1.f : -1.f;
			R.Speed = S;
			// The script: at a jog nobody goes down; at a run the carrier does; at a sprint both do.
			R.bFalls = Rep == 2 || (Rep == 1 && R.bCarrier);
			// (The run check: level with each other, 6 ft apart.)
			const FVector Centre = bRunOnly ? FVector(R.bActive ? -120.f : 120.f, R.bActive ? -60.f : 60.f, 0.f) : R.bActive ? ActiveAt : TodayAt;
			R.Start = Centre - FVector(R.Dir * (ContactGap * 0.5f + S * ContactTime), 0.f, 0.f);
			R.V = GetWorld()->SpawnActor<AFootballPlayerVisual>(AFootballPlayerVisual::StaticClass(), R.Start,
																FRotator(0.f, R.bCarrier ? 0.f : 180.f, 0.f), Params);
			R.V->SetTeam(R.bCarrier);
			R.V->SetBodyScale(1.f);
			R.V->SetActiveRagdoll(false); // this test sets up both lanes itself (its active lane is the game's ragdoll's first try)
			USkeletalMeshComponent* M = R.V->GetBodyMesh();
			if (bRunOnly && !R.bActive)
			{
				M->SetAllBodiesSimulatePhysics(false); // the clip as drawn: no springs at all
				M->SetAllBodiesPhysicsBlendWeight(0.f);
			}
			M->SetAnimationMode(EAnimationMode::AnimationSingleNode);
			UAnimSequence* Loop = Rep == 2 && SprintClip ? SprintClip.Get() : RunClip.Get();
			if (R.bActive)
			{
				USkeletalMeshComponent* G = NewObject<USkeletalMeshComponent>(R.V, TEXT("Ghost"));
				G->SetSkeletalMeshAsset(M->GetSkeletalMeshAsset());
				G->SetupAttachment(M->GetAttachParent());
				G->SetRelativeTransform(M->GetRelativeTransform());
				G->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				G->SetHiddenInGame(true);
				G->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
				G->bEnableUpdateRateOptimizations = false; // a pose every frame (it was updating every other one)
				M->bEnableUpdateRateOptimizations = false;
				G->RegisterComponent();
				G->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				R.Ghost = G;
				static bool bLogged = false;
				if (!bLogged) { bLogged = true; LogPhysicsAsset(R.V); } // the asset as it comes, before the changes below
				// Every body simulated, the whole pose physics; mass to a pro's, damping in the joints.
				M->SetAllBodiesBelowSimulatePhysics(TEXT("pelvis"), true, true);
				M->SetAllBodiesBelowPhysicsBlendWeight(TEXT("pelvis"), 1.f, false, true);
				float Total = 0.f;
				for (FBodyInstance* B : M->Bodies) if (B) Total += B->GetBodyMass();
				for (FBodyInstance* B : M->Bodies)
					if (B)
					{
						B->SetMassScale(B->MassScale * TargetMassKg / FMath::Max(1.f, Total));
						B->AngularDamping = AngDamping;
						B->UpdateDampingProperties();
					}
				R.MassKg = TargetMassKg;
				if (LimitScale != 1.f)
					for (FConstraintInstance* C : M->Constraints)
						if (C)
						{
							auto Set = [&](EAngularConstraintMotion Mo, float Lim, auto&& Fn) {
								if (Mo == ACM_Locked) return;
								if (LimitScale <= 0.f) Fn(ACM_Free, Lim);
								else Fn(ACM_Limited, FMath::Min(179.f, Lim * LimitScale));
							};
							Set(C->GetAngularSwing1Motion(), C->GetAngularSwing1Limit(), [&](EAngularConstraintMotion Mo, float L) { C->SetAngularSwing1Limit(Mo, L); });
							Set(C->GetAngularSwing2Motion(), C->GetAngularSwing2Limit(), [&](EAngularConstraintMotion Mo, float L) { C->SetAngularSwing2Limit(Mo, L); });
							Set(C->GetAngularTwistMotion(), C->GetAngularTwistLimit(), [&](EAngularConstraintMotion Mo, float L) { C->SetAngularTwistLimit(Mo, L); });
						}
				SetActiveMuscles(R, 1.f, 1.f, 1.f);
				LegsOnTurf(R, bTurf);
				if (!bFloatPelvis) PinPelvis(R, true);
			}
			Play(R, Loop, true, Rep == 0 ? 0.8f : Rep == 1 ? 1.1f : 1.15f);
			Runners.Add(R);
		}
}

void AFootballBumpDirector::SetActiveMuscles(FRunner& R, float Pelvis, float Legs, float Body)
{
	UPhysicalAnimationComponent* P = R.V->GetPhysicalAnimation();
	P->SetStrengthMultiplyer(1.f);
	P->ApplyPhysicalAnimationSettingsBelow(TEXT("pelvis"), Data(SpineM, Body, false), false);
	P->ApplyPhysicalAnimationSettings(TEXT("pelvis"), FPhysicalAnimationData()); // the pelvis is ours (DrivePelvis)
	R.PelvisStrength = Pelvis;
	P->ApplyPhysicalAnimationSettingsBelow(TEXT("thigh_l"), Data(LegsM, Legs, false), true);
	P->ApplyPhysicalAnimationSettingsBelow(TEXT("thigh_r"), Data(LegsM, Legs, false), true);
	P->ApplyPhysicalAnimationSettingsBelow(TEXT("clavicle_l"), Data(ArmsM, Body, false), true);
	P->ApplyPhysicalAnimationSettingsBelow(TEXT("clavicle_r"), Data(ArmsM, Body, false), true);
	P->ApplyPhysicalAnimationSettingsBelow(TEXT("neck_01"), Data(NeckM, Body, false), true);
}

// Up and running, the active ragdoll's legs don't touch the turf: the pelvis muscle carries him (it stands for the
// balance he'd keep), the legs follow the clip, and a foot dragged along the grass can't trip him. Going down, they do.
void AFootballBumpDirector::LegsOnTurf(FRunner& R, bool bOn)
{
	if (R.bLegsOnTurf == bOn) return;
	R.bLegsOnTurf = bOn;
	USkeletalMeshComponent* M = R.V->GetBodyMesh();
	const FName Legs[6] = {TEXT("thigh_l"), TEXT("calf_l"), TEXT("foot_l"), TEXT("thigh_r"), TEXT("calf_r"), TEXT("foot_r")};
	for (const FName& L : Legs)
		if (FBodyInstance* B = M->GetBodyInstance(L))
		{
			B->SetResponseToChannel(ECC_WorldStatic, bOn ? ECR_Block : ECR_Ignore);
			B->SetResponseToChannel(ECC_WorldDynamic, bOn ? ECR_Block : ECR_Ignore);
		}
}

// Pinned, the pelvis plays the clip exactly (kinematic) and the muscles hang the rest of him on it; let go, it's a
// body in the world again, carried by DrivePelvis, at the speed its neighbour had.
void AFootballBumpDirector::PinPelvis(FRunner& R, bool bPin)
{
	USkeletalMeshComponent* M = R.V->GetBodyMesh();
	FBodyInstance* PB = M->GetBodyInstance(TEXT("pelvis"));
	if (!PB) return;
	R.bPelvisPinned = bPin;
	if (bPin)
	{
		PB->SetInstanceSimulatePhysics(false);
		PB->PhysicsBlendWeight = 0.f;
		return;
	}
	const FBodyInstance* Spine = M->GetBodyInstance(TEXT("spine_01"));
	const FVector Vel = Spine ? Spine->GetUnrealWorldVelocity() : FVector(R.Dir * R.Speed, 0.f, 0.f);
	const FVector Spin = Spine ? Spine->GetUnrealWorldAngularVelocityInRadians() : FVector::ZeroVector;
	PB->SetInstanceSimulatePhysics(true);
	PB->PhysicsBlendWeight = 1.f;
	PB->SetLinearVelocity(Vel, false);
	PB->SetAngularVelocityInRadians(Spin, false);
	R.bGhostWas = false;
}

void AFootballBumpDirector::Contact(FRunner& R)
{
	USkeletalMeshComponent* M = R.V->GetBodyMesh();
	if (R.bActive && R.bPelvisPinned) PinPelvis(R, false); // the hit takes him out of the clip's hands
	if (!R.bFalls) return;
	// The canned reaction the game plays on a tackle: in both lanes (today as the drawn pose, active as the muscles' target).
	UAnimSequence* Hit = R.bCarrier ? HitVictim.Get() : HitTackler.Get();
	if (Hit) Play(R, Hit, false, 1.f, 0.6f);
}

void AFootballBumpDirector::Play(FRunner& R, UAnimSequence* Anim, bool bLoop, float Rate, float From)
{
	for (USkeletalMeshComponent* M : {R.V->GetBodyMesh(), R.Ghost.Get()})
		if (M && Anim)
		{
			M->PlayAnimation(Anim, bLoop);
			M->SetPosition(From, false);
			M->SetPlayRate(Rate);
		}
}

// The pelvis muscle: a spring-damper toward the unseen copy's pelvis (place, speed and turn), strong enough at full
// strength to carry his whole weight (the legs don't stand on the turf while he's up), with gravity held by GravityHeld.
void AFootballBumpDirector::DrivePelvis(FRunner& R, float Dt)
{
	USkeletalMeshComponent* M = R.V->GetBodyMesh();
	FBodyInstance* B = M->GetBodyInstance(TEXT("pelvis"));
	if (!B || !R.Ghost || Dt <= 0.f) return;
	const FTransform Now = B->GetUnrealWorldTransform();
	const FTransform Want = R.Ghost->GetBoneTransform(R.Ghost->GetBoneIndex(TEXT("pelvis")));
	const FVector WantVel = R.bGhostWas ? (Want.GetLocation() - R.GhostWas) / Dt : FVector(R.Dir * R.Speed, 0.f, 0.f);
	R.GhostWas = Want.GetLocation();
	R.bGhostWas = true;
	const float S = R.PelvisStrength * PelvisScale;
	const float Kp = 400.f * S, Kd = 40.f * FMath::Sqrt(S); // 1/s^2, 1/s: critically damped at 20 rad/s
	FVector Acc = Kp * (Want.GetLocation() - Now.GetLocation()) + Kd * (WantVel - B->GetUnrealWorldVelocity());
	Acc.Z += 980.f * R.GravityHeld;
	// The same acceleration on every part: the body is carried as one (pushing the whole weight through the pelvis
	// alone made the damping overshoot every frame and shook him apart).
	for (FBodyInstance* Part : M->Bodies)
		if (Part) Part->AddForce(Acc, false, true);
	FQuat Err = Want.GetRotation() * Now.GetRotation().Inverse();
	Err.EnforceShortestArcWith(FQuat::Identity);
	FVector Axis;
	float Angle;
	Err.ToAxisAndAngle(Axis, Angle);
	if (Angle > PI) Angle -= 2.f * PI;
	const FVector AngAcc = (300.f * S * Angle) * Axis - 35.f * FMath::Sqrt(S) * B->GetUnrealWorldAngularVelocityInRadians();
	// ... and turned as one about the pelvis: each part gets the turn and the push that turn gives it where it is (the
	// pelvis alone couldn't steer the torso and legs hanging on it: he cartwheeled).
	const FVector Pivot = Now.GetLocation();
	for (FBodyInstance* Part : M->Bodies)
		if (Part)
		{
			Part->AddTorqueInRadians(AngAcc, false, true);
			Part->AddForce(FVector::CrossProduct(AngAcc, Part->GetCOMPosition() - Pivot), false, true);
		}
}

void AFootballBumpDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const float Dt = FMath::Min(DeltaSeconds, 1.f / 30.f);
	RepTime += Dt;
	if (!bRunOnly && !bContact && RepTime >= ContactTime)
	{
		bContact = true;
		ContactAt = RepTime;
		for (FRunner& R : Runners) Contact(R);
	}
	const float Since = bContact ? RepTime - ContactAt : -1.f;
	for (FRunner& R : Runners)
	{
		USkeletalMeshComponent* M = R.V->GetBodyMesh();
		const FVector Pelvis = M->GetBoneLocation(TEXT("pelvis"));
		const FVector Chest = M->GetBoneLocation(TEXT("spine_04"));
		if (bContact && Since == 0.f && R.bActive)
			UE_LOG(LogTemp, Display, TEXT("FootballBumpLag %s %s: pelvis %.0f in up, %.0f in behind his spot"), SpeedNames[Rep],
				   R.bCarrier ? TEXT("carrier") : TEXT("tackler"), Pelvis.Z / 2.54f, float(-(Pelvis.X - R.V->GetActorLocation().X) * R.Dir) / 2.54f);
		if (bContact)
		{
			R.PelvisLow = FMath::Min(R.PelvisLow, float(Pelvis.Z));
			R.ChestOff = FMath::Max(R.ChestOff, float(FVector::Dist2D(Chest, R.V->GetActorLocation() + FVector(0.f, 0.f, 0.f))));
			R.Knocked = FMath::Max(R.Knocked, float(-(Pelvis.X - (R.bActive ? ActiveAt : TodayAt).X) * R.Dir) - ContactGap * 0.5f);
		}
		// Moving: the sim's body goes on at speed until the hit, then a man who stays up is stopped.
		if (bContact) R.Speed = FMath::Max(0.f, R.Speed - Speeds[Rep] / StopIn * Dt);
		if (!R.bLimp) R.V->SetActorLocation(R.V->GetActorLocation() + FVector(R.Dir * R.Speed * Dt, 0.f, 0.f));
		if (bContact && !R.bFalls)
			for (USkeletalMeshComponent* C : {M, R.Ghost.Get()})
				if (C) C->SetPlayRate(FMath::Max(0.25f, R.Speed / Speeds[Rep]) * (Rep == 0 ? 0.8f : 1.1f));
		if (R.bActive && !R.bPelvisPinned) DrivePelvis(R, Dt);
		if (R.bActive && RepTime > 0.5f) Measure(R);

		if (!bContact) continue;
		if (!R.bActive)
		{
			// Today: a faller plays the canned clip, then goes limp with the speed he had (StartRagdoll).
			if (R.bFalls && !R.bLimp && Since >= LimpAfter)
			{
				R.bLimp = true;
				R.V->GetPhysicalAnimation()->SetStrengthMultiplyer(0.f);
				M->SetAllBodiesSimulatePhysics(true);
				M->SetAllBodiesPhysicsBlendWeight(1.f);
				M->SetSimulatePhysics(true);
				M->SetAllPhysicsLinearVelocity(FVector(R.Dir * Speeds[Rep] * 0.3f, 0.f, 0.f));
				M->AddImpulse(FVector(-R.Dir * (R.bCarrier ? 1.f : -1.f) * 300.f, 0.f, -120.f), TEXT("spine_04"), true);
				M->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
			}
			if (R.bLimp && Since >= LimpAfter + 0.25f)
				for (FBodyInstance* B : M->Bodies)
					if (B && B->LinearDamping < 4.f) { B->LinearDamping = 4.f; B->UpdateDampingProperties(); }
			continue;
		}
		// Active: the muscles dip on the hit and come back for a man who stays up (more the harder the hit); a faller's
		// pelvis lets go of the world and the rest fade to the bracing floor - he braces and tucks as he goes down.
		if (R.bFalls)
		{
			const float Pel = FMath::Clamp(1.f - Since / PelvisLetGo, 0.f, 1.f);
			const float Rest = FMath::Lerp(1.f, BraceFloor, FMath::Clamp(Since / FadeIn, 0.f, 1.f));
			SetActiveMuscles(R, Pel, Rest, Rest);
			R.GravityHeld = Pel;
			LegsOnTurf(R, true);
			R.Speed = 0.f;
		}
		else
		{
			const float Dip = Rep == 0 ? 0.6f : 0.45f; // the body's muscles at the hit
			const float Back = FMath::Clamp((Since - 0.1f) / 0.6f, 0.f, 1.f);
			const float Body = Since < 0.1f ? FMath::Lerp(1.f, Dip, Since / 0.1f) : FMath::Lerp(Dip, 1.f, Back);
			const float Pel = Since < 0.1f ? FMath::Lerp(1.f, 0.35f, Since / 0.1f) : FMath::Lerp(0.35f, 1.f, Back);
			SetActiveMuscles(R, Pel, FMath::Lerp(1.f, Body, 0.5f), Body);
			// Where the hit put him is where he is: his place follows the pelvis (no snapping back).
			// (By the pelvis's miss from the copy's, not to the pelvis: the clip's pelvis isn't over his spot, and chasing
			// it walked him off for good.)
			const FVector Miss = Pelvis - R.Ghost->GetBoneLocation(TEXT("pelvis"));
			FVector A = R.V->GetActorLocation() + FVector(Miss.X, Miss.Y, 0.f) * FMath::Min(1.f, 8.f * Dt);
			R.V->SetActorLocation(A);
			// Back in the clip's hands once he's caught up with it.
			if (!bFloatPelvis && !R.bPelvisPinned && Since >= RepinAfter)
			{
				const float Deg = FMath::RadiansToDegrees(M->GetBoneQuaternion(TEXT("pelvis")).AngularDistance(R.Ghost->GetBoneQuaternion(TEXT("pelvis"))));
				if ((Miss.Size() < 3.f * 2.54f && Deg < 10.f) || Since >= RepinLatest)
				{
					UE_LOG(LogTemp, Display, TEXT("FootballBumpRepin %s %s at %.2f s: pelvis jumps %.1f in, %.0f deg"), SpeedNames[Rep],
						   R.bCarrier ? TEXT("carrier") : TEXT("tackler"), Since, Miss.Size() / 2.54f, Deg);
					PinPelvis(R, true);
				}
			}
		}
	}

	if (bRunOnly && Runners.Num() > 0)
	{
		// The camera rides along with them.
		float X = 0.f;
		for (const FRunner& R : Runners) X += R.V->GetActorLocation().X;
		X /= Runners.Num();
		Camera->SetActorLocation(FVector(X, -650.f, 140.f));
		Camera->SetActorRotation((FVector(X, 0.f, 95.f) - Camera->GetActorLocation()).Rotation());
		Title->SetWorldLocation(FVector(X, 300.f, 250.f));
		LabelToday->SetWorldLocation(FVector(X + 150.f, 60.f, 215.f));
		LabelActive->SetWorldLocation(FVector(X - 120.f, -60.f, 215.f));
	}
	if (!GifDir.IsEmpty() && (Frame++ % 2) == 0)
		FScreenshotRequest::RequestScreenshot(FPaths::Combine(GifDir, FString::Printf(TEXT("frame_%05d.png"), Shots++)), false, false);

	if (RepTime >= RepLength)
	{
		Report();
		if (OnlySpeed >= 0 || Rep == 2)
		{
			if (!GifDir.IsEmpty())
				if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) PC->ConsoleCommand(TEXT("quit"));
			Rep = OnlySpeed >= 0 ? OnlySpeed : 0;
		}
		else ++Rep;
		NewRep();
	}
}

// How far the active body's hands, feet and head are from the clip's: in the world, and in the pose (each measured from
// his own pelvis, so a body carried off its spot as a whole doesn't count).
void AFootballBumpDirector::Measure(FRunner& R)
{
	USkeletalMeshComponent* M = R.V->GetBodyMesh();
	if (!R.Ghost) return;
	const FName Ends[5] = {TEXT("foot_l"), TEXT("foot_r"), TEXT("hand_l"), TEXT("hand_r"), TEXT("head")};
	const FVector P = M->GetBoneLocation(TEXT("pelvis")), GP = R.Ghost->GetBoneLocation(TEXT("pelvis"));
	for (const FName& E : Ends)
	{
		const FVector A = M->GetBoneLocation(E), G = R.Ghost->GetBoneLocation(E);
		const double W = FVector::Dist(A, G), Po = FVector::Dist(A - P, G - GP);
		R.ErrWorld += W;
		R.ErrPose += Po;
		R.ErrMax = FMath::Max(R.ErrMax, Po);
		const int32 I = &E - Ends;
		R.ErrEnd[I] += Po;
		if (R.bPrevEnds) R.ErrLag += FVector::Dist(A - P, R.PrevEnds[I]);
		R.PrevEnds[I] = G - GP;
		++R.ErrN;
	}
	R.bPrevEnds = true;
	R.ErrPelvis += FVector::Dist(P, GP);
	const FQuat Q = M->GetBoneQuaternion(TEXT("pelvis")), GQ = R.Ghost->GetBoneQuaternion(TEXT("pelvis"));
	const double Deg = FMath::RadiansToDegrees(Q.AngularDistance(GQ));
	R.ErrTilt += Deg;
	R.ErrTiltMax = FMath::Max(R.ErrTiltMax, Deg);
}

void AFootballBumpDirector::Report() const
{
	for (const FRunner& R : Runners)
		if (R.bActive && R.ErrN > 0)
			UE_LOG(LogTemp, Display, TEXT("FootballBumpRun %s by end: feet %.1f / %.1f, hands %.1f / %.1f, head %.1f in"), SpeedNames[Rep],
				   R.ErrEnd[0] / (R.ErrN / 5) / 2.54, R.ErrEnd[1] / (R.ErrN / 5) / 2.54, R.ErrEnd[2] / (R.ErrN / 5) / 2.54,
				   R.ErrEnd[3] / (R.ErrN / 5) / 2.54, R.ErrEnd[4] / (R.ErrN / 5) / 2.54);
	for (const FRunner& R : Runners)
		if (R.bActive && R.ErrN > 0)
			UE_LOG(LogTemp, Display, TEXT("FootballBumpRun %s: pelvis off the clip's %.1f in, turned %.0f deg (worst %.0f); hands/feet/head %.1f in in the world, %.1f in in the pose (worst %.1f in), %.1f in from the clip's pose a frame before"),
				   SpeedNames[Rep], R.ErrPelvis / (R.ErrN / 5) / 2.54, R.ErrTilt / (R.ErrN / 5), R.ErrTiltMax, R.ErrWorld / R.ErrN / 2.54, R.ErrPose / R.ErrN / 2.54, R.ErrMax / 2.54, R.ErrLag / R.ErrN / 2.54);
	for (const FRunner& R : Runners)
		UE_LOG(LogTemp, Display, TEXT("FootballBump %s %s %s%s: lowest pelvis %.0f in, chest off its spot %.0f in, knocked back %.0f in"),
			   SpeedNames[Rep], R.bActive ? TEXT("active") : TEXT("today"), R.bCarrier ? TEXT("carrier") : TEXT("tackler"),
			   R.bFalls ? TEXT(" (falls)") : TEXT(""), R.PelvisLow / 2.54f, R.ChestOff / 2.54f, FMath::Max(0.f, R.Knocked) / 2.54f);
}

void AFootballBumpDirector::LogPhysicsAsset(AFootballPlayerVisual* V) const
{
	USkeletalMeshComponent* M = V->GetBodyMesh();
	UPhysicsAsset* PA = M->GetPhysicsAsset();
	UE_LOG(LogTemp, Display, TEXT("FootballBump physics asset %s: %d bodies, %d joints"), PA ? *PA->GetPathName() : TEXT("none"), M->Bodies.Num(),
		   M->Constraints.Num());
	float Total = 0.f;
	for (const FBodyInstance* B : M->Bodies)
		if (B && B->BodySetup.IsValid())
		{
			Total += B->GetBodyMass();
			UE_LOG(LogTemp, Display, TEXT("FootballBump body %s: %.1f kg (scale %.2f), damping lin %.2f ang %.2f"), *B->BodySetup->BoneName.ToString(),
				   B->GetBodyMass(), B->MassScale, B->LinearDamping, B->AngularDamping);
		}
	UE_LOG(LogTemp, Display, TEXT("FootballBump total mass %.1f kg"), Total);
	auto Motion = [](EAngularConstraintMotion Mo) { return Mo == ACM_Free ? TEXT("free") : Mo == ACM_Limited ? TEXT("limited") : TEXT("locked"); };
	for (const FConstraintInstance* C : M->Constraints)
		if (C)
			UE_LOG(LogTemp, Display, TEXT("FootballBump joint %s: swing1 %s %.0f, swing2 %s %.0f, twist %s %.0f deg; soft swing %d (stiff %.0f damp %.0f)"),
				   *C->JointName.ToString(), Motion(C->GetAngularSwing1Motion()), C->GetAngularSwing1Limit(), Motion(C->GetAngularSwing2Motion()),
				   C->GetAngularSwing2Limit(), Motion(C->GetAngularTwistMotion()), C->GetAngularTwistLimit(), C->ProfileInstance.ConeLimit.bSoftConstraint,
				   C->ProfileInstance.ConeLimit.Stiffness, C->ProfileInstance.ConeLimit.Damping);
}
