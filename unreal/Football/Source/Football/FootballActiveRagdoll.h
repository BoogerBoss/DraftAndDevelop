#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FootballActiveRagdoll.generated.h"

class UPhysicalAnimationComponent;
class USkeletalMeshComponent;

// The active ragdoll (Rob 2026-12-11, from the collision test, -FootballMode=bump): every bone of the player is simulated
// and pulled toward the animated pose by muscles, by body part, so a bump is felt through the whole body and a fall is a
// body bracing, not a limp one.
// - On his feet the pelvis plays the clip exactly (pinned, kinematic) and the rest of him hangs on it by the muscles
//   (a pelvis floating on a drive left him leaning ~30 deg off the clip).
// - A bump he stays up through (Bump) lets the pelvis go into the world: the muscles dip, a spring-damper pulls the pelvis
//   back to the clip's, and once he's caught up it's pinned again.
// - A fall (Fall) lets the pelvis go and fades the muscles to a bracing floor, never to zero; on the ground they relax
//   further, to a lying floor.
// The clip's pose is read from the mesh's own animated pose (its bone-space pose, before physics blends into it), on a
// tick after the mesh's animation, as the engine's own physical animation does.
// -FootballLimpRagdoll: the game as it was (upper body on springs, a faller goes limp).
UCLASS()
class FOOTBALL_API UFootballActiveRagdoll : public UActorComponent
{
	GENERATED_BODY()

public:
	UFootballActiveRagdoll();
	static bool Wanted(); // on unless -FootballLimpRagdoll

	void Setup(USkeletalMeshComponent* InMesh, UPhysicalAnimationComponent* InMuscles);
	void Enable(float MassKg); // on his feet: every body on muscles, the pelvis pinned to the clip
	void Bump(float Hard);     // a hit he stays up through, Hard 0..1
	void Fall();               // he's going down: the pelvis lets go, the muscles fade to the bracing floor
	void Disable();            // off: the physics asset's own limits, masses and damping back (the caller sets up the rest)
	bool IsOn() const { return bOn; }
	bool IsFalling() const { return bOn && State == EState::Fall; }
	bool IsPelvisFree() const { return bOn && !bPinned; } // the mesh rides the pelvis: the player mustn't move it

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	enum class EState : uint8 { Up, Bump, Fall };
	void PinPelvis(bool bPin);
	void ApplyLimits(float Scale);
	void LegsOnTurf(bool bOn);
	void SetMuscles(float Legs, float Body);
	bool AnimPelvis(FTransform& Out);
	void DrivePelvis(const FTransform& Want, float Dt);

	UPROPERTY() TObjectPtr<USkeletalMeshComponent> Mesh;
	UPROPERTY() TObjectPtr<UPhysicalAnimationComponent> Muscles;
	bool bOn = false, bPinned = false, bLegsOnTurf = true;
	EState State = EState::Up;
	float Since = 0.f, Hard = 0.f;
	float PelvisStrength = 1.f, GravityHeld = 1.f;
	float LegsNow = -1.f, BodyNow = -1.f;
	FVector WantWas = FVector::ZeroVector;
	bool bWantWas = false;
	int32 Checks = 0, Life = 0;
	FTransform MeshWhenAttached = FTransform::Identity;
	FTransform MeshRel = FTransform::Identity; // the mesh on its parent, as it was last pinned
	FTransform FallGap = FTransform::Identity; // the body's pelvis from the clip's, as the fall began
	bool bMeasureGap = false;
	bool bFreeAttached = false; // the pelvis let go with the mesh attached (put back when it's pinned again)
};
