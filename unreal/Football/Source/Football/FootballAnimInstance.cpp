#include "FootballAnimInstance.h"

#include "Animation/AnimNodeBase.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimationPoseData.h"
#include "AnimationRuntime.h"
#include "BonePose.h"
#include "PoseSearch/PoseSearchDatabase.h"
#include "PoseSearch/PoseSearchLibrary.h"
#include "PoseSearch/PoseSearchResult.h"
#include "PoseSearch/PoseSearchIndex.h"
#include "PoseSearch/PoseSearchRole.h"
#include "TwoBoneIK.h"

#include <atomic>

namespace
{
constexpr float CrossfadeSeconds = 0.15f;
// Foot locking (cm, cm/s; component space is the mesh's, before its scale).
constexpr float PlantHeight = 14.f;      // the clip's foot bone at or under this: on the ground
constexpr float LiftHeight = 19.f;       // ... over this: lifted, let go
constexpr float PlantSpeed = 70.f;       // the foot (clip plus the body's motion) barely moving in the world
constexpr float MaxStretch = 22.f;       // world cm from the clip's foot before a pinned foot lets go
constexpr float LockBlendSeconds = 0.1f;
constexpr float TeleportDistance = 150.f; // a jump this far in a frame (a new play): drop the locks
// Motion matching (step 2).
constexpr float MatchBlendSeconds = 0.2f;  // a new clip blends in over this
constexpr float MinSwitchSeconds = 0.2f;   // ... and stays at least this long (no flicker between near-equal picks)
constexpr float WalkBelow = 250.f;         // cm/s: the walk databases under this, run under SprintAbove, else sprint
constexpr float SprintAbove = 520.f;
constexpr float StillBelow = 35.f;         // cm/s now and over the next second: standing (the idle clip)
constexpr float MinRate = 0.75f, MaxRate = 1.6f; // the stride: play rate = the body's speed / the clip's

// The sample's sparse standing databases (retargeted onto the UE5 mannequin; Scripts/retarget_locomotion.py).
const TCHAR* const DatabaseRoot = TEXT("/Game/Characters/UEFN_Mannequin/Animations/MotionMatchingData/Databases/Sparse/");
const TCHAR* const Gaits[3] = {TEXT("Walk"), TEXT("Run"), TEXT("Sprint")};
const TCHAR* const Kinds[4] = {TEXT("Loops"), TEXT("Starts"), TEXT("Stops"), TEXT("Pivots")};

struct FDatabases
{
	TArray<TObjectPtr<const UObject>> ByGait[3];
	bool bTried = false;
	bool bOk = false;
};
FDatabases& LoadedDatabases()
{
	static FDatabases D;
	if (!D.bTried && IsInGameThread())
	{
		D.bTried = true;
		const bool bOff = FParse::Param(FCommandLine::Get(), TEXT("FootballNoMatching")) || FParse::Param(FCommandLine::Get(), TEXT("FootballOldAnim"));
		int32 Found = 0;
		for (int32 g = 0; g < 3 && !bOff; ++g)
		{
			for (const TCHAR* K : Kinds)
			{
				const FString Name = FString::Printf(TEXT("PSD_Sparse_Stand_%s_%s"), Gaits[g], K);
				UPoseSearchDatabase* Db = LoadObject<UPoseSearchDatabase>(nullptr, *(FString(DatabaseRoot) + Name + TEXT(".") + Name));
				if (Db)
				{
					Db->AddToRoot();
					D.ByGait[g].Add(Db);
					++Found;
				}
			}
		}
		D.bOk = Found == 12;
		UE_LOG(LogTemp, Log, TEXT("Football animation: motion matching %s (%d of 12 databases)"), D.bOk ? TEXT("on") : TEXT("off"), Found);
	}
	return D;
}
} // namespace

bool UFootballAnimInstance::MatchingAvailable() { return LoadedDatabases().bOk; }

namespace
{
std::atomic<int32> GSearches{0}, GSwitches{0}, GStill{0}, GGait[3] = {};
} // namespace

FString UFootballAnimInstance::TakeStats()
{
	const FString S = FString::Printf(TEXT("searches %d, clip switches %d, standing %d, walk %d, run %d, sprint %d (player-frames)"), GSearches.exchange(0),
									  GSwitches.exchange(0), GStill.exchange(0), GGait[0].exchange(0), GGait[1].exchange(0), GGait[2].exchange(0));
	return S;
}

void UFootballAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	LoadedDatabases();
	if (!IdleClip) IdleClip = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle.MM_Idle"));
}

void FFootballAnimProxy::PreUpdate(UAnimInstance* InAnimInstance, float DeltaSeconds)
{
	FAnimInstanceProxy::PreUpdate(InAnimInstance, DeltaSeconds);
	UFootballAnimInstance* A = CastChecked<UFootballAnimInstance>(InAnimInstance);
	WantClip = A->WantClip;
	Rate = A->Rate;
	bFeetOn = A->bFeetOn;
	bResetFeet = bResetFeet || A->bResetFeet;
	A->bResetFeet = false;
	IdleClip = A->IdleClip;
	WantAction = A->ActionClip;
	WantActionTime = A->ActionTime;
	ActionBlendSeconds = A->ActionBlend;
	bActionUpper = A->bActionUpper;
	bActionCut = A->bActionCut;
	ActionRootZ = A->ActionRootZ;
	ArmScale = A->ArmScale;
	HandScale = A->HandScale;
	bMirror = A->bMirror;
	StepOver = A->StepOver;
	if (A->FromSerial != FromSerial)
	{
		FromSerial = A->FromSerial;
		FromPose = A->FromPose;
		FromSeconds = A->FromSeconds;
		FromWeight = 1.f;
	}
	const FDatabases& D = LoadedDatabases();
	bMatching = D.bOk && A->bHavePath;
	if (bMatching)
	{
		Trajectory = A->Trajectory;
		for (int32 g = 0; g < 3; ++g) Databases[g] = D.ByGait[g];
	}
}

void FFootballAnimProxy::SwitchTo(const UAnimSequence* Clip, double Time, bool bLoop, float Blend)
{
	Previous = Current;
	Current.Clip = Clip;
	Current.Time = Time;
	Current.bLoop = bLoop;
	BlendSeconds = Blend;
	BlendAlpha = Previous.Clip ? 0.f : 1.f;
	SinceSwitch = 0.f;
}

float FFootballAnimProxy::ClipSpeed(const FClipState& S) const
{
	if (!S.Clip) return 0.f;
	const double Len = double(S.Clip->GetPlayLength());
	const double T0 = FMath::Clamp(S.Time, 0.0, FMath::Max(0.0, Len - 0.1));
	const FTransform Delta = S.Clip->ExtractRootMotionFromRange(T0, FMath::Min(Len, T0 + 0.1), FAnimExtractContext());
	return float(Delta.GetTranslation().Size2D() / 0.1);
}

// Pick the clip whose coming motion fits the body's path (Pose Search over the gait's databases).
void FFootballAnimProxy::MotionMatch(float DeltaSeconds)
{
	using namespace UE::PoseSearch;
	const FTransformTrajectorySample Now = Trajectory.GetSampleAtTime(0.f);
	const FTransformTrajectorySample Soon = Trajectory.GetSampleAtTime(0.3f, true);
	const FTransformTrajectorySample Later = Trajectory.GetSampleAtTime(1.f, true);
	const float Speed = float((Soon.Position - Now.Position).Size2D() / 0.3);
	const float FarSpeed = float((Later.Position - Now.Position).Size2D());
	SinceSwitch += DeltaSeconds;
	if (Speed < StillBelow && FarSpeed < StillBelow)
	{
		++GStill;
		if (Current.Clip != IdleClip && IdleClip && SinceSwitch > MinSwitchSeconds) SwitchTo(IdleClip, 0.0, true, 0.3f);
		Current.Rate = 1.f;
		return;
	}
	const int32 Gait = Speed < WalkBelow ? 0 : (Speed < SprintAbove ? 1 : 2);
	++GGait[Gait];
	TArray<const UObject*, TInlineAllocator<4>> Assets;
	for (const TObjectPtr<const UObject>& Db : Databases[Gait]) Assets.Add(Db.Get());
	if (Assets.IsEmpty() || !bHistoryInit) return;

	PoseHistory.SetTrajectory(Trajectory);
	++GSearches;
	const UObject* Context = GetAnimInstanceObject();
	const FRole Role = DefaultRole;
	const IPoseHistory* History = &PoseHistory;
	FPoseSearchContinuingProperties Continuing;
	Continuing.PlayingAsset = Current.Clip != IdleClip ? Current.Clip.Get() : nullptr;
	Continuing.PlayingAssetAccumulatedTime = float(Current.Time);
	const FSearchResult Result = UPoseSearchLibrary::MotionMatch(MakeArrayView(&Context, 1), MakeArrayView(&Role, 1), MakeArrayView(&History, 1),
																 MakeArrayView(Assets.GetData(), Assets.Num()), Continuing, FPoseSearchFutureProperties(), FPoseSearchEvent());
	if (Result.IsValid() && !Result.bIsContinuingPoseSearch && SinceSwitch > MinSwitchSeconds)
	{
		const UAnimSequence* Clip = Cast<UAnimSequence>(Result.GetCurrentResultAnimationAsset());
		const FSearchIndexAsset* IndexAsset = Result.GetSearchIndexAsset();
		if (Clip && IndexAsset && !IndexAsset->IsMirrored())
		{
			SwitchTo(Clip, Result.GetAssetTime(), IndexAsset->IsLooping(), MatchBlendSeconds);
			++GSwitches;
		}
	}
	// The stride: the clip plays at the body's speed (within limits); turning and stopping clips at their own pace.
	const float Own = ClipSpeed(Current);
	Current.Rate = Own > 80.f ? FMath::Clamp(Speed / Own, MinRate, MaxRate) : 1.f;
}

void FFootballAnimProxy::Update(float DeltaSeconds)
{
	LastDelta = FMath::Max(DeltaSeconds, 1e-4f);
	FromWeight = FMath::Max(0.f, FromWeight - DeltaSeconds / FromSeconds);
	auto Advance = [&](FClipState& S) {
		if (!S.Clip) return;
		const double Len = FMath::Max(double(S.Clip->GetPlayLength()), 1e-3);
		S.Time += double(DeltaSeconds) * double(S.Rate);
		if (S.bLoop)
		{
			S.Time = FMath::Fmod(S.Time, Len);
			if (S.Time < 0.0) S.Time += Len;
		}
		else
		{
			S.Time = FMath::Clamp(S.Time, 0.0, Len);
		}
	};
	if (bMatching)
	{
		MotionMatch(DeltaSeconds);
	}
	else if (WantClip != Current.Clip)
	{
		// Step 1: keep the stride's phase across the change (the pack's clips start on the same foot).
		const double Phase = Current.Clip ? Current.Time / FMath::Max(double(Current.Clip->GetPlayLength()), 1e-3) : 0.0;
		SwitchTo(WantClip, WantClip ? Phase * double(WantClip->GetPlayLength()) : 0.0, true, CrossfadeSeconds);
	}
	if (!bMatching) Current.Rate = Rate;
	Previous.Rate = Current.Rate;
	Advance(Current);
	Advance(Previous);
	BlendAlpha = FMath::Min(1.f, BlendAlpha + DeltaSeconds / FMath::Max(BlendSeconds, 1e-3f));

	// Step 3's action: follows the game thread's clip and time; blends out on the last one it had.
	if (WantAction)
	{
		if (WantAction != ActionClip && ActionWeight > 0.5f && bActionCut) ActionWeight = 0.5f; // a new action over an old one: a quicker cut
		ActionClip = WantAction;
		ActionTime = WantActionTime;
		bActionUpperNow = bActionUpper;
		ActionRootZNow = ActionRootZ;
	}
	const float Step = DeltaSeconds / FMath::Max(ActionBlendSeconds, 1e-3f);
	ActionWeight = FMath::Clamp(ActionWeight + (WantAction ? Step : -Step), 0.f, 1.f);
	if (ActionWeight <= 0.f) ActionClip = nullptr;
}

void FFootballAnimProxy::SampleClip(const FClipState& State, FPoseContext& Out) const
{
	if (!State.Clip)
	{
		Out.ResetToRefPose();
		return;
	}
	FAnimationPoseData PoseData(Out);
	State.Clip->GetAnimationPose(PoseData, FAnimExtractContext(State.Time, false, {}, State.bLoop));
}

bool FFootballAnimProxy::Evaluate(FPoseContext& Output)
{
	SampleClip(Current, Output);
	if (BlendAlpha < 1.f && Previous.Clip)
	{
		FPoseContext Old(this);
		SampleClip(Previous, Old);
		FPoseContext Blended(this);
		FAnimationPoseData OldData(Old), NewData(Output), OutData(Blended);
		FAnimationRuntime::BlendTwoPosesTogether(NewData, OldData, BlendAlpha, OutData);
		Output = Blended;
	}
	// The root stays where the sim puts the body: the clips' root motion is dropped.
	if (Output.Pose.GetNumBones() > 0) Output.Pose[FCompactPoseBoneIndex(0)] = FTransform::Identity;
	BlendAction(Output);
	if (bMirror) MirrorNow(Output); // (before the ragdoll's pose fades out: that one is already his)
	BlendFromPoseNow(Output);

	// The pose history motion matching compares against (step 2).
	if (bMatching || bHistoryInit)
	{
		if (!bHistoryInit) PoseHistory.Initialize_AnyThread(2, 0.04f);
		FCSPose<FCompactPose> CSPose;
		CSPose.InitPose(Output.Pose);
		UE::PoseSearch::FComponentSpacePoseProvider Provider(CSPose);
		PoseHistory.EvaluateComponentSpace_AnyThread(LastDelta, Provider, false, 0.f, 1.f, 1.f, !bHistoryInit, !bHistoryInit, TArray<FBoneIndexType>(),
													 Output.Curve, TConstArrayView<FName>()
#if WITH_EDITORONLY_DATA
														 ,
													 GetComponentTransform()
#endif
		);
		bHistoryInit = true;
	}
	SolveFeet(Output);
	BuildNow(Output);
	return true;
}

// #184 Unreal item 5: a left-handed thrower plays every clip mirrored (the clips are all right-handed). Each bone
// trades places with its _l / _r twin, reflected across his middle (the mesh's X: the mannequin faces +Y).
void FFootballAnimProxy::MirrorNow(FPoseContext& Output)
{
	const FBoneContainer& Bones = Output.Pose.GetBoneContainer();
	const int32 N = Output.Pose.GetNumBones();
	if (N == 0) return;
	if (MirrorFor != Bones.GetSerialNumber() || MirrorBones.Num() != N)
	{
		MirrorFor = Bones.GetSerialNumber();
		MirrorBones.SetNum(N);
		MirrorRefRotations.SetNum(N);
		const FReferenceSkeleton& Ref = Bones.GetReferenceSkeleton();
		for (FCompactPoseBoneIndex I : Output.Pose.ForEachBoneIndex())
		{
			MirrorBones[I.GetInt()] = I;
			const FString Name = Ref.GetBoneName(Bones.MakeMeshPoseIndex(I).GetInt()).ToString();
			FString Other;
			if (Name.EndsWith(TEXT("_l"))) Other = Name.LeftChop(2) + TEXT("_r");
			else if (Name.EndsWith(TEXT("_r"))) Other = Name.LeftChop(2) + TEXT("_l");
			if (!Other.IsEmpty())
			{
				const int32 M = Bones.GetPoseBoneIndexForBoneName(FName(*Other));
				if (M != INDEX_NONE)
				{
					const FCompactPoseBoneIndex C = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(M));
					if (C != INDEX_NONE) MirrorBones[I.GetInt()] = C;
				}
			}
			// The reference pose's rotations in component space (parents come first).
			const FCompactPoseBoneIndex Parent = Bones.GetParentBoneIndex(I);
			const FQuat Local = Output.Pose.GetRefPose(I).GetRotation();
			MirrorRefRotations[I] = Parent == INDEX_NONE ? Local : MirrorRefRotations[Parent] * Local;
		}
	}
	FAnimationRuntime::MirrorPose(Output.Pose, EAxis::X, MirrorBones, MirrorRefRotations);
}

// #184 Unreal items 3-4: his arms drawn to his arm length - the forearm and the hand set out from their parents x
// ArmScale (the bones lengthen, the skin follows) - and his hands to his hand size (the hand and its fingers x HandScale).
void FFootballAnimProxy::BuildNow(FPoseContext& Output) const
{
	if ((FMath::IsNearlyEqual(ArmScale, 1.f) && FMath::IsNearlyEqual(HandScale, 1.f)) || Output.Pose.GetNumBones() == 0) return;
	const FBoneContainer& Bones = Output.Pose.GetBoneContainer();
	static const FName Fore[2] = {TEXT("lowerarm_l"), TEXT("lowerarm_r")};
	static const FName Hand[2] = {TEXT("hand_l"), TEXT("hand_r")};
	for (int32 s = 0; s < 2; ++s)
	{
		const int32 F = Bones.GetPoseBoneIndexForBoneName(Fore[s]);
		const int32 H = Bones.GetPoseBoneIndexForBoneName(Hand[s]);
		if (F != INDEX_NONE)
		{
			const FCompactPoseBoneIndex C = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(F));
			if (C != INDEX_NONE) Output.Pose[C].ScaleTranslation(ArmScale);
		}
		if (H != INDEX_NONE)
		{
			const FCompactPoseBoneIndex C = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(H));
			if (C != INDEX_NONE)
			{
				Output.Pose[C].ScaleTranslation(ArmScale);
				Output.Pose[C].SetScale3D(Output.Pose[C].GetScale3D() * HandScale);
			}
		}
	}
}

// Step 3: the action clip over the locomotion, the whole body or from spine_01 up. Its root: only the height kept (by
// ActionRootZNow: the hurdle's jump), never its travel or turn (the sim moves the body).
void FFootballAnimProxy::BlendAction(FPoseContext& Output)
{
	if (!ActionClip || ActionWeight <= 0.f || Output.Pose.GetNumBones() == 0) return;
	FPoseContext Act(this);
	FAnimationPoseData ActData(Act);
	ActionClip->GetAnimationPose(ActData, FAnimExtractContext(double(ActionTime), false, {}, false));
	const FCompactPoseBoneIndex RootI(0);
	const double RootZ = Act.Pose[RootI].GetLocation().Z * double(ActionRootZNow);
	Act.Pose[RootI] = FTransform(FVector(0.0, 0.0, RootZ));
	const FBoneContainer& Bones = Output.Pose.GetBoneContainer();
	int32 SpineI = INDEX_NONE;
	if (bActionUpperNow)
	{
		const int32 Mesh = Bones.GetPoseBoneIndexForBoneName(TEXT("spine_01"));
		if (Mesh != INDEX_NONE) SpineI = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(Mesh)).GetInt();
		if (SpineI == INDEX_NONE) return;
	}
	const float W = FMath::SmoothStep(0.f, 1.f, ActionWeight);
	TArray<bool, TInlineAllocator<128>> Upper;
	Upper.SetNumZeroed(Output.Pose.GetNumBones());
	for (FCompactPoseBoneIndex I : Output.Pose.ForEachBoneIndex())
	{
		bool bOn = true;
		if (bActionUpperNow)
		{
			const FCompactPoseBoneIndex Parent = Bones.GetParentBoneIndex(I);
			bOn = I.GetInt() == SpineI || (Parent.GetInt() >= 0 && Upper[Parent.GetInt()]);
			Upper[I.GetInt()] = bOn;
		}
		if (bOn) Output.Pose[I].BlendWith(Act.Pose[I], W);
	}
	Output.Pose.NormalizeRotations();
}

// A starting pose (a ragdoll's, at a get-up) over everything, fading out: the hand-over shows no jump.
void FFootballAnimProxy::BlendFromPoseNow(FPoseContext& Output) const
{
	if (FromWeight <= 0.f || FromPose.IsEmpty() || Output.Pose.GetNumBones() == 0) return;
	const FBoneContainer& Bones = Output.Pose.GetBoneContainer();
	const float W = FMath::SmoothStep(0.f, 1.f, FromWeight);
	for (FCompactPoseBoneIndex I : Output.Pose.ForEachBoneIndex())
	{
		const int32 M = Bones.MakeMeshPoseIndex(I).GetInt();
		if (FromPose.IsValidIndex(M)) Output.Pose[I].BlendWith(FromPose[M], W);
	}
	Output.Pose.NormalizeRotations();
}

// Each foot the clip plants is pinned to the spot it touched down on, the leg solved to it (two-bone IK), until the
// clip lifts it or the body has moved too far from it. Blended in and out over LockBlendSeconds.
void FFootballAnimProxy::SolveFeet(FPoseContext& Output)
{
	const FBoneContainer& Bones = Output.Pose.GetBoneContainer();
	if (!bFeetInit)
	{
		Feet[0].Foot = TEXT("foot_l"), Feet[0].Calf = TEXT("calf_l"), Feet[0].Thigh = TEXT("thigh_l");
		Feet[1].Foot = TEXT("foot_r"), Feet[1].Calf = TEXT("calf_r"), Feet[1].Thigh = TEXT("thigh_r");
		bFeetInit = true;
	}
	const FTransform& ToWorld = GetComponentTransform();
	FCSPose<FCompactPose> CS;
	CS.InitPose(Output.Pose);
	TArray<FBoneTransform> Solved;
	for (FFootLock& F : Feet)
	{
		const int32 FootMesh = Bones.GetPoseBoneIndexForBoneName(F.Foot);
		const int32 CalfMesh = Bones.GetPoseBoneIndexForBoneName(F.Calf);
		const int32 ThighMesh = Bones.GetPoseBoneIndexForBoneName(F.Thigh);
		if (FootMesh == INDEX_NONE || CalfMesh == INDEX_NONE || ThighMesh == INDEX_NONE) continue;
		const FCompactPoseBoneIndex FootI = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(FootMesh));
		const FCompactPoseBoneIndex CalfI = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(CalfMesh));
		const FCompactPoseBoneIndex ThighI = Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(ThighMesh));
		if (FootI == INDEX_NONE || CalfI == INDEX_NONE || ThighI == INDEX_NONE) continue;

		FTransform Thigh = CS.GetComponentSpaceTransform(ThighI);
		FTransform Calf = CS.GetComponentSpaceTransform(CalfI);
		FTransform Foot = CS.GetComponentSpaceTransform(FootI);
		const FVector AnimWorld = ToWorld.TransformPosition(Foot.GetLocation());

		if (bResetFeet || !bFeetOn || (F.bHaveLast && FVector::Dist(AnimWorld, F.LastWorld) > TeleportDistance))
		{
			F.bLocked = false;
			F.Alpha = 0.f;
			F.bHaveLast = false;
		}
		const float WorldSpeed = F.bHaveLast ? float(FVector::Dist(AnimWorld, F.LastWorld)) / LastDelta : 1e6f;
		F.LastWorld = AnimWorld;
		F.bHaveLast = true;
		if (!bFeetOn) continue;

		const float Height = float(Foot.GetLocation().Z);
		if (!F.bLocked && Height < PlantHeight && WorldSpeed < PlantSpeed)
		{
			F.bLocked = true;
			F.LockWorld = AnimWorld;
		}
		if (F.bLocked && (Height > LiftHeight || FVector::Dist(F.LockWorld, AnimWorld) > MaxStretch)) F.bLocked = false;
		const float Step = LastDelta / LockBlendSeconds;
		F.Alpha = FMath::Clamp(F.Alpha + (F.bLocked ? Step : -Step), 0.f, 1.f);
		// Stepping over a body: the swinging foot (off the ground in the clip) lifts to clear it, more the higher the clip
		// already has it (a planted foot stays down) - in component space (the mesh's scale).
		const float Lift = StepOver > 0.f && !F.bLocked ? StepOver * FMath::Clamp((Height - PlantHeight) / 12.f, 0.f, 1.f) / FMath::Max(0.1f, float(ToWorld.GetScale3D().Z)) : 0.f;
		if (F.Alpha <= 0.f && Lift <= 0.f) continue;

		// The pinned spot, at the clip's height (the ground stays where the clip puts it), into component space.
		FVector Target = ToWorld.InverseTransformPosition(F.LockWorld);
		Target.Z = Foot.GetLocation().Z;
		Target = F.Alpha > 0.f ? FMath::Lerp(Foot.GetLocation(), Target, F.Alpha) : Foot.GetLocation();
		Target.Z += Lift;
		// The knee keeps pointing where the clip points it.
		const FVector Mid = (Thigh.GetLocation() + Foot.GetLocation()) * 0.5;
		const FVector KneeDir = (Calf.GetLocation() - Mid).GetSafeNormal();
		const FVector JointTarget = Calf.GetLocation() + KneeDir * 40.0;
		AnimationCore::SolveTwoBoneIK(Thigh, Calf, Foot, JointTarget, Target, false, 1.0, 1.0);
		Solved.Add(FBoneTransform(ThighI, Thigh));
		Solved.Add(FBoneTransform(CalfI, Calf));
		Solved.Add(FBoneTransform(FootI, Foot));
	}
	bResetFeet = false;
	if (Solved.Num() == 0) return;
	Solved.Sort(FCompareBoneTransformIndex());
	CS.SafeSetCSBoneTransforms(Solved);
	FCSPose<FCompactPose>::ConvertComponentPosesToLocalPoses(MoveTemp(CS), Output.Pose);
}
