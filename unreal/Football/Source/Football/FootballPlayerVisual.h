#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballPlayerVisual.generated.h"

class UAnimSequence;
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
	// Hands on the opponent's chest while the sim says the hands are locked.
	void ReachFor(const AFootballPlayerVisual* Opponent, float DeltaSeconds);
	// A jolt to the upper body (a punch landing, a move hitting), world-space impulse in N*s.
	void Jolt(const FVector& Impulse);
	// The ball carrier's move as a procedural cue (until real animations): Move is fsim::CarrierMove
	// (1 juke, 2 spin, 3 stiff-arm, 4 truck, 5 dive), Progress 0..1 through it, Side +1 his left,
	// ToTackler the world direction to the nearest opponent. Call after ApplyPose each frame.
	void ShowMove(uint8 Move, float Progress, int32 Side, const FVector& ToTackler, float DeltaSeconds);

	USkeletalMeshComponent* GetBodyMesh() const { return Mesh; }

protected:
	virtual void BeginPlay() override;

private:
	void EnableUpperBodyPhysics();
	void StartRagdoll(const FVector& Push);
	void EndRagdoll();
	void PlayLocomotion(const FFootballBodyPose& Pose);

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

	UAnimSequence* CurrentAnim = nullptr;
	FQuat LeanQuat = FQuat::Identity;
	bool bRagdoll = false;
};
