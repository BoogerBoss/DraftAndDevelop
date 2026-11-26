#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballPlayerVisual.generated.h"

class UAnimSequence;
struct FTransformTrajectory;
class UPhysicalAnimationComponent;
class USkeletalMeshComponent;
class UStaticMeshComponent;

// What one body looks like this frame, already interpolated and converted to Unreal units.
struct FFootballBodyPose
{
	FVector Location = FVector::ZeroVector; // cm, feet on the ground
	float Yaw = 0.f;                        // degrees
	FVector Velocity = FVector::ZeroVector; // cm/s
	FVector Drive = FVector::ZeroVector;    // N, the legs' push
	float MaxDrive = 1.f;                   // N
	float Stability = 1.f;                  // 0..1
	uint8 Posture = 0;                      // fsim::Posture
	// Animation step 3 (what the contact clips need; read from the sim, nothing goes back):
	FVector ToOpponent = FVector::ZeroVector; // cm, world: to the nearest opponent on his feet (zero: none)
	uint8 Role = 0;                           // 0 anyone, 1 the ball carrier, 2 a tackler on him (holding him, or within 1.5 m)
	float GetUpIn = -1.f;                     // s until the sim stands him up (down only; -1 unknown)
	bool bSlid = false;                       // the carrier slid (a QB giving himself up; the play is over)
};

// Presentation of one sim body (HANDOFF 5.3). It only shows what the sim decided:
// legs and pelvis follow the sim; the upper body is physically simulated toward the animation
// (physical animation), leans with the drive force, reaches for the opponent's chest while
// hands are locked, softens as balance drains, and ragdolls when the sim says he fell.
UCLASS()
class FOOTBALL_API AFootballPlayerVisual : public AActor
{
	GENERATED_BODY()

public:
	AFootballPlayerVisual();

	void SetTeam(bool bOffense);
	void SetBodyScale(float Scale);
	FVector GetHandLocation() const;
	void ApplyPose(const FFootballBodyPose& Pose, float DeltaSeconds);
	// Animation step 2: the body's path for motion matching (world space, -1 s .. +1 s: the actor's location and yaw;
	// FootballLookAhead). bValid false: no path (pre-snap): step 1's clips play.
	void SetPath(const FTransformTrajectory& Path, bool bValid);
	// Hands on the opponent's chest while the sim says the hands are locked.
	void ReachFor(const AFootballPlayerVisual* Opponent, float DeltaSeconds);
	// A jolt to the upper body (a punch landing, a move hitting), world-space impulse in N*s.
	void Jolt(const FVector& Impulse);
	// The ball carrier's move as a procedural cue (until real animations): Move is fsim::CarrierMove
	// (1 juke, 2 spin, 3 stiff-arm, 4 truck, 5 dive), Progress 0..1 through it, Side +1 his left,
	// ToTackler the world direction to the nearest opponent. Call after ApplyPose each frame.
	// JukeKind (fsim::JukeKind: 0 dead leg, 1 jump cut, 2 hurdle, 3 stop and go): a hurdle plays the jump (step 3).
	void ShowMove(uint8 Move, float Progress, int32 Side, const FVector& ToTackler, float DeltaSeconds, uint8 JukeKind = 0);
	// Step 3: he knocked a man down (a pancake, a shove): the two-hand shove at him, upper body. ToVictim world, cm.
	void PlayShove(const FVector& ToVictim);
	// Step 3: he went down this frame (not as the carrier): the director looks for who put him there.
	bool TakeJustFell()
	{
		const bool b = bJustFell;
		bJustFell = false;
		return b;
	}

	USkeletalMeshComponent* GetBodyMesh() const { return Mesh; }

protected:
	virtual void BeginPlay() override;

private:
	void EnableUpperBodyPhysics();
	void StartRagdoll(const FVector& Push);
	void EndRagdoll();
	void PlayLocomotion(const FFootballBodyPose& Pose);
	// Step 3's actions (docs/handoffs/animation-review.md): a clip over the locomotion on a timeline kept here.
	enum class EAction : uint8 { None, Fall, GetUp, Slide, Hurdle, Shove };
	struct FAction
	{
		EAction Kind = EAction::None;
		TObjectPtr<UAnimSequence> Clip = nullptr;
		float T = 0.f, End = 0.f, Rate = 1.f, Blend = 0.15f, RootZ = 0.f;
		bool bUpper = false;
		bool bFed = false;            // the hurdle: ShowMove kept it going this frame
		FVector Push = FVector::ZeroVector; // a fall: the ragdoll's push when the clip runs out
		// A get-up: the mesh placed on the ragdoll's spot and heading, eased back under the body as he rises.
		FVector MeshFrom = FVector::ZeroVector;
		float YawFrom = -90.f, Start = 0.f;
	};
	void StartAction(EAction Kind, UAnimSequence* Clip, float From, float To, float Rate, float Blend, bool bUpper = false, float RootZ = 0.f);
	bool TickAction(float DeltaSeconds); // advances and sends it; false when it ran out
	void StopAction(float Blend);
	void BeginFall(const FFootballBodyPose& Pose);
	void BeginGetUp(const FFootballBodyPose& Pose);
	UAnimSequence* ByDirection(const TObjectPtr<UAnimSequence> (&Clips)[4], const FVector& ToOpponent) const; // F, B, L, R
	void TickGetUp(float DeltaSeconds, bool bHold);

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> LeanPivot;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USkeletalMeshComponent> Mesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPhysicalAnimationComponent> PhysicalAnimation;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> TeamDisc;

	UPROPERTY() TObjectPtr<UAnimSequence> IdleAnim;
	UPROPERTY() TObjectPtr<UAnimSequence> WalkFwd;
	UPROPERTY() TObjectPtr<UAnimSequence> WalkBwd;
	UPROPERTY() TObjectPtr<UAnimSequence> WalkLeft;
	UPROPERTY() TObjectPtr<UAnimSequence> WalkRight;
	UPROPERTY() TObjectPtr<UAnimSequence> JogFwd;
	UPROPERTY() TObjectPtr<UAnimSequence> JogBwd;
	UPROPERTY() TObjectPtr<UAnimSequence> JogLeft;
	UPROPERTY() TObjectPtr<UAnimSequence> JogRight;

	// Step 3's clips (Content/Animation/Contact, from the Game Animation Sample, retargeted): by where the other man is,
	// F (in front) B (behind) L (his left) R (his right).
	UPROPERTY() TObjectPtr<UAnimSequence> TackledBy[4];  // the carrier hit and going down
	UPROPERTY() TObjectPtr<UAnimSequence> ShovedBy[4];   // anyone else knocked down
	UPROPERTY() TObjectPtr<UAnimSequence> TackleDive;    // the tackler going down with him
	UPROPERTY() TObjectPtr<UAnimSequence> ShoveAt;       // the two-hand shove
	UPROPERTY() TObjectPtr<UAnimSequence> GetUpFaceDown;
	UPROPERTY() TObjectPtr<UAnimSequence> GetUpFaceUp;
	UPROPERTY() TObjectPtr<UAnimSequence> HurdleClip[2]; // off the left foot, the right
	UPROPERTY() TObjectPtr<UAnimSequence> SlideClip;
	FAction Act;
	bool bJustFell = false;
	bool bWasDown = false;
	float RagdollTime = 0.f;
	FVector LastLocation = FVector::ZeroVector;

	UAnimSequence* CurrentAnim = nullptr;
	FQuat LeanQuat = FQuat::Identity;
	bool bRagdoll = false;
};
