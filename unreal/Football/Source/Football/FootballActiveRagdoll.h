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
// How much of it shows (Rob 2026-12-11, the hunch fix): the muscles always simulate at full strength, but away from
// contact only a low layer of the physics is shown (BaseShow, -FootballMuscleBase=<0..1>): he keeps weight and sway
// without folding over the clip (shown in full, the bodies' lag read as a hunch). Near contact (SetNear, the visual's
// list) or on any contact it doesn't list (Touch: a body hit by another body, the ball through him) it ramps up to all of
// it; a bump or a fall shows all of it. -FootballMuscleAlways: all of it all the time (the UI session's 0f528c4).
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
	// He's going down: the pelvis lets go, the muscles fade to the bracing floor; the arms let free (bReachL/R) catch the
	// fall (a tackler keeps his wrap, a carrier his ball arm).
	void Fall(bool bReachL = true, bool bReachR = true);
	void Disable();            // off: the physics asset's own limits, masses and damping back (the caller sets up the rest)
	bool IsOn() const { return bOn; }
	bool IsFalling() const { return bOn && State == EState::Fall; }
	bool IsPelvisFree() const { return bOn && !bPinned; } // the mesh rides the pelvis: the player mustn't move it
	void NewSpot(); // put somewhere new (the next snap): his bodies start from his new pose at rest, not whipped onto it
	static float BaseShow();                  // the always-on share shown away from contact
	void SetNear(bool bInContact);            // the visual's listed contact, every frame
	void Touch(float Strength, float Hold);   // contact it doesn't list: up to Strength (0..1) of the ramp for Hold s
	float GetShow() const { return Show; }
	void TraceBodies(const TCHAR* When); // -FootballFlingTrace: every body's speed and depth in the turf, logged

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	enum class EState : uint8 { Up, Bump, Fall };
	void PinPelvis(bool bPin);
	void ApplyLimits(float Scale);
	void LegsOnTurf(bool bOn);
	void SetMuscles(float Legs, float Body, float ArmL = -1.f, float ArmR = -1.f, float Neck = -1.f); // -1: as Body
	void CatchFall(float Rest, float Dt); // the catch-fall: hands to the turf ahead, brace, give; the head up
	bool AnimPelvis(FTransform& Out);
	void DrivePelvis(const FTransform& Want, float Dt);
	void ShiftBodies(const FTransform& From, const FTransform& To);
	void ResetToAnim();
	void BeginSettle();
	void EndSettle();
	void ApplyShow(float Dt);
	UFUNCTION() void OnBodyHit(UPrimitiveComponent* HitComp, AActor* Other, UPrimitiveComponent* OtherComp, FVector NormalImpulse,
							   const FHitResult& Hit);

	UPROPERTY() TObjectPtr<USkeletalMeshComponent> Mesh;
	UPROPERTY() TObjectPtr<UPhysicalAnimationComponent> Muscles;
	bool bOn = false, bPinned = false, bLegsOnTurf = true;
	EState State = EState::Up;
	float Since = 0.f, Hard = 0.f;
	float PelvisStrength = 1.f, GravityHeld = 1.f;
	float LegsNow = -1.f, BodyNow = -1.f, ArmLNow = -1.f, ArmRNow = -1.f, NeckNow = -1.f;
	// The catch-fall: which arms reach, the way he's falling, and when a hand met the turf (-1: not yet).
	bool bReach[2] = {true, true};
	FVector FallDir = FVector::ZeroVector;
	float PlantedAt = -1.f;
	FVector PlantedHand[2] = {FVector::ZeroVector, FVector::ZeroVector};
	FVector WantWas = FVector::ZeroVector;
	bool bWantWas = false;
	int32 Checks = 0, Life = 0;
	FTransform MeshWhenAttached = FTransform::Identity;
	FTransform MeshRel = FTransform::Identity; // the mesh on its parent, as it was last pinned
	FTransform FallGap = FTransform::Identity; // the body's pelvis from the clip's, as the fall began
	bool bMeasureGap = false;
	bool bFreeAttached = false; // the pelvis let go with the mesh attached (put back when it's pinned again)
	// The thrown-body fix: last frame's clip pelvis (a jump), the pinned pelvis's place and speed (a release starts there),
	// the freed pelvis's target anchored where it was let go, bodies to start from the animated pose.
	FTransform WantPrev = FTransform::Identity, PinnedWas = FTransform::Identity;
	FVector PinnedVel = FVector::ZeroVector, PinnedSpin = FVector::ZeroVector, AnchorOff = FVector::ZeroVector;
	FQuat AnchorRot = FQuat::Identity;
	bool bWantPrev = false, bPinnedWas = false, bAnchored = false;
	bool bResetAgain = false; // ResetToAnim once more next tick
	int32 SettleLeft = 0; // frames left following the picture as kinematic bodies (BeginSettle)
	ECollisionEnabled::Type SettleCollision = ECollisionEnabled::QueryAndPhysics; // put back after a settle
	FVector TraceWantWas = FVector::ZeroVector, TraceMeshWas = FVector::ZeroVector, TraceActorWas = FVector::ZeroVector; // -FootballFlingTrace
	int32 TraceFrames = 0;
	bool bNear = false;
	float Fade = 0.f, Show = -1.f, Applied = -1.f, TouchLevel = 0.f, TouchLeft = 0.f;
};
