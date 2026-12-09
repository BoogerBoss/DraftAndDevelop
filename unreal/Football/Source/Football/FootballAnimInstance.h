#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimInstanceProxy.h"
#include "Animation/TrajectoryTypes.h"
#include "PoseSearch/PoseSearchHistory.h"
#include "FootballAnimInstance.generated.h"

class UAnimSequence;
class UPoseSearchDatabase;

// The pose of one player, built in C++ (no Animation Blueprint: a graph can't be built or reviewed from code).
// Presentation only: nothing here moves the body or reaches the sim. (docs/handoffs/animation-step1-plan.md)
// - Step 1: the clip plays crossfaded on a change; each foot the clip plants is pinned where it touched down (two-bone
//   IK), so it doesn't slide while the body keeps following the sim.
// - Step 2: motion matching. Given the body's path (the last second from the sim, the next from the look-ahead copy;
//   FootballLookAhead), Pose Search picks the clip and frame from the Game Animation Sample's standing locomotion
//   (walk, run, sprint: loops, starts, stops, pivots; retargeted onto the UE5 mannequin) whose motion fits it best. The
//   clip's root is held in place (the sim moves the body) and its play rate follows the body's speed (stride).
struct FFootballAnimProxy : public FAnimInstanceProxy
{
	FFootballAnimProxy() = default;
	explicit FFootballAnimProxy(UAnimInstance* Instance) : FAnimInstanceProxy(Instance) {}

	virtual void PreUpdate(UAnimInstance* InAnimInstance, float DeltaSeconds) override;
	virtual void Update(float DeltaSeconds) override;
	virtual bool Evaluate(FPoseContext& Output) override;

private:
	struct FClipState
	{
		TObjectPtr<const UAnimSequence> Clip = nullptr;
		double Time = 0.0;
		float Rate = 1.f;
		bool bLoop = true;
	};
	struct FFootLock
	{
		FName Foot, Calf, Thigh;
		bool bLocked = false;
		float Alpha = 0.f;            // 0 the clip's foot, 1 pinned
		FVector LockWorld = FVector::ZeroVector;
		FVector LastWorld = FVector::ZeroVector;
		bool bHaveLast = false;
	};
	void SampleClip(const FClipState& State, FPoseContext& Out) const;
	void BlendAction(FPoseContext& Output);
	void SolveFeet(FPoseContext& Output);
	void MirrorNow(FPoseContext& Output);     // a left-handed thrower: the pose mirrored left for right (#184 Unreal item 5)
	void BuildNow(FPoseContext& Output) const; // his arm length and hand size (#184 Unreal items 3-4)
	void MotionMatch(float DeltaSeconds);
	void SwitchTo(const UAnimSequence* Clip, double Time, bool bLoop, float Blend);
	float ClipSpeed(const FClipState& S) const; // cm/s of the clip's root around its time

	// From the game thread each frame (PreUpdate).
	TObjectPtr<UAnimSequence> WantClip = nullptr;
	float Rate = 1.f;
	bool bFeetOn = true;
	bool bResetFeet = false;
	bool bMatching = false;
	FTransformTrajectory Trajectory;
	TArray<TObjectPtr<const UObject>> Databases[3]; // walk, run, sprint
	TObjectPtr<UAnimSequence> IdleClip = nullptr;
	// Step 3's action (a tackle, a shove, a get-up, the hurdle, the slide) over the locomotion: the game thread owns its
	// timeline (sends the clip and time each frame); here it blends in and out.
	TObjectPtr<const UAnimSequence> WantAction = nullptr;
	float WantActionTime = 0.f, ActionBlendSeconds = 0.15f, ActionRootZ = 0.f;
	bool bActionUpper = false, bActionCut = true;
	TObjectPtr<const UAnimSequence> ActionClip = nullptr;
	float ActionTime = 0.f, ActionWeight = 0.f;
	bool bActionUpperNow = false;
	float ActionRootZNow = 0.f;
	// The pose to start from (BlendFromPose), fading out.
	TArray<FTransform> FromPose;
	float FromWeight = 0.f, FromSeconds = 0.3f;
	uint32 FromSerial = 0;
	void BlendFromPoseNow(FPoseContext& Output) const;

	// His build (SetBuild): the forearm and hand bones set out x ArmScale, the hands x HandScale; mirrored if bMirror.
	float ArmScale = 1.f, HandScale = 1.f;
	bool bMirror = false;
	float StepOver = 0.f; // cm his swinging foot must clear (SetStepOver)
	TArray<FCompactPoseBoneIndex> MirrorBones; // each bone's other-side twin (itself if none), for the bone container
	TCustomBoneIndexArray<FQuat, FCompactPoseBoneIndex> MirrorRefRotations;
	uint16 MirrorFor = 0; // the bone container's serial they were made for

	FClipState Current, Previous;
	float BlendAlpha = 1.f, BlendSeconds = 0.15f;
	float SinceSwitch = 1.f;
	float LastDelta = 1.f / 60.f;
	FFootLock Feet[2];
	bool bFeetInit = false;
	UE::PoseSearch::FPoseHistory PoseHistory;
	bool bHistoryInit = false;
};

UCLASS(Transient, NotBlueprintable)
class FOOTBALL_API UFootballAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	// Step 1's locomotion: a looping clip at a play rate (the visual matches it to the sim's speed). Used when
	// motion matching is off (-FootballNoMatching) or its data didn't load.
	void SetLocomotion(UAnimSequence* Clip, float PlayRate)
	{
		WantClip = Clip;
		Rate = PlayRate;
	}
	// Step 2: the body's path (world space, -1 s .. +1 s, the actor's location and yaw). bValid false: no path this
	// frame (pre-snap, a kick being set up): the locomotion clip plays instead.
	void SetTrajectory(const FTransformTrajectory& InTrajectory, bool bValid)
	{
		Trajectory = InTrajectory;
		bHavePath = bValid;
	}
	// Step 3: an action clip over the locomotion this frame, at Time (s into the clip), blended in over BlendSeconds.
	// bUpperOnly: from the spine up (the legs keep running). RootZ: how much of the clip's root height to keep (the
	// hurdle's jump); otherwise the root stays where the sim puts the body. Not called in a frame: it blends out.
	// bCut: a new clip over an old action cuts quicker (half-way out at once); off when the change is faded otherwise
	// (BlendFromPose: the QB's clips).
	void SetAction(UAnimSequence* Clip, float Time, float BlendSeconds, bool bUpperOnly = false, float RootZ = 0.f, bool bCut = true)
	{
		bActionCut = bCut;
		ActionClip = Clip;
		ActionTime = Time;
		ActionBlend = BlendSeconds;
		bActionUpper = bUpperOnly;
		ActionRootZ = RootZ;
	}
	void ClearAction(float BlendSeconds)
	{
		ActionClip = nullptr;
		ActionBlend = BlendSeconds;
	}
	// Start from this pose (bone-local transforms in the mesh's bone order: a ragdoll's last pose) and fade it out
	// over Seconds into whatever plays: a get-up begins exactly as he lies, with no pop.
	void BlendFromPose(const TArray<FTransform>& MeshLocal, float Seconds)
	{
		FromPose = MeshLocal;
		FromSeconds = FMath::Max(Seconds, 0.01f);
		++FromSerial;
	}
	// His build (#184 Unreal items 3-5): arm length (the forearm and hand set out x InArmScale), hand size (the hands
	// x InHandScale), and a left-handed thrower (the whole pose mirrored left for right: the throw comes from his left).
	void SetBuild(float InArmScale, float InHandScale, bool bInMirror)
	{
		ArmScale = InArmScale;
		HandScale = InHandScale;
		bMirror = bInMirror;
	}
	// Stepping over a body (player capsules Parts 3 and 6): the swinging foot lifts to clear Cm (0: nothing underfoot).
	void SetStepOver(float Cm) { StepOver = Cm; }
	// Foot locking off while the body is ragdolled or doing a scripted move; a reset when he's teleported.
	void SetFeetLocking(bool bOn) { bFeetOn = bOn; }
	void ResetFeet() { bResetFeet = true; }
	// Is motion matching available (its data loaded)?
	static bool MatchingAvailable();
	// Counters for the log (all players): searches, clip switches, frames standing, frames by gait (walk, run, sprint).
	static FString TakeStats();

protected:
	virtual void NativeInitializeAnimation() override;
	virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override { return new FFootballAnimProxy(this); }
	virtual void DestroyAnimInstanceProxy(FAnimInstanceProxy* InProxy) override { delete InProxy; }

private:
	friend struct FFootballAnimProxy;
	UPROPERTY(Transient) TObjectPtr<UAnimSequence> WantClip = nullptr;
	UPROPERTY(Transient) TObjectPtr<UAnimSequence> IdleClip = nullptr;
	UPROPERTY(Transient) TObjectPtr<UAnimSequence> ActionClip = nullptr;
	float ActionTime = 0.f, ActionBlend = 0.15f, ActionRootZ = 0.f;
	bool bActionUpper = false, bActionCut = true;
	float Rate = 1.f;
	float ArmScale = 1.f, HandScale = 1.f;
	bool bMirror = false;
	float StepOver = 0.f;
	bool bFeetOn = true;
	bool bResetFeet = false;
	bool bHavePath = false;
	FTransformTrajectory Trajectory;
	TArray<FTransform> FromPose;
	float FromSeconds = 0.3f;
	uint32 FromSerial = 0;
};
