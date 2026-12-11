#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballBumpDirector.generated.h"

class ACameraActor;
class AFootballPlayerVisual;
class UAnimSequence;
class UTextRenderComponent;
class USkeletalMeshComponent;

// The collision test (Rob 2026-12-11): two players run into each other head-on at a jog, a run and a full sprint, two
// pairs side by side on the same script - the far pair as the game plays it today (upper body on springs, a faller goes
// limp), the near pair as an active ragdoll (every bone simulated and pulled toward its animated pose by muscles, by body
// part; on a hit the muscles fade over a few tenths of a second to a bracing floor, never to zero). A test scene only:
// nothing in the game uses it. Run with -FootballMode=bump; -FootballBumpSpeed=N (0 jog, 1 run, 2 sprint) one speed;
// -FootballGifDir=<dir> writes frame_%05d.png every other frame and quits after the last rep.
UCLASS()
class FOOTBALL_API AFootballBumpDirector : public AActor
{
	GENERATED_BODY()

public:
	AFootballBumpDirector();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	struct FRunner
	{
		TObjectPtr<AFootballPlayerVisual> V;
		bool bActive = false;  // the active ragdoll (else today's setup)
		bool bCarrier = false; // runs +X; else the tackler, running -X
		bool bFalls = false;
		bool bLimp = false;    // today's faller, gone limp
		bool bLegsOnTurf = true;
		bool bPelvisPinned = false; // the active ragdoll's pelvis plays the clip (up and running); let go on a hit
		// The active ragdoll's pelvis muscle (ours: the engine's world-space one left him floating and trailing): an
		// unseen copy plays the same clip, and a spring-damper pulls the real pelvis to the copy's, by PelvisStrength.
		TObjectPtr<USkeletalMeshComponent> Ghost;
		float PelvisStrength = 1.f, GravityHeld = 1.f, MassKg = 0.f;
		FVector GhostWas = FVector::ZeroVector;
		bool bGhostWas = false;
		float Speed = 0.f;     // cm/s along his way, now
		float Dir = 1.f;
		float PelvisLow = 1e9f, Knocked = 0.f, ChestOff = 0.f; // measured: lowest pelvis, knock-back, torso shove
		FVector Start = FVector::ZeroVector;
		// The run check: how far his hands, feet and head are from the clip's (the unseen copy's), summed over the run.
		double ErrWorld = 0.0, ErrPose = 0.0, ErrMax = 0.0, ErrPelvis = 0.0, ErrTilt = 0.0, ErrTiltMax = 0.0;
		int32 ErrN = 0;
		double ErrLag = 0.0, ErrEnd[5] = {0, 0, 0, 0, 0};
		FVector PrevEnds[5];
		bool bPrevEnds = false;
	};

	void NewRep();
	void Contact(FRunner& R);
	void LegsOnTurf(FRunner& R, bool bOn);
	void PinPelvis(FRunner& R, bool bPin);
	void Play(FRunner& R, UAnimSequence* Anim, bool bLoop, float Rate, float From = 0.f);
	void DrivePelvis(FRunner& R, float Dt);
	void SetActiveMuscles(FRunner& R, float Pelvis, float Legs, float Body);
	void LogPhysicsAsset(AFootballPlayerVisual* V) const;
	void Report() const;
	void Measure(FRunner& R);

	TArray<FRunner> Runners;
	int32 Rep = 0, OnlySpeed = -1, Frame = 0, Shots = 0;
	float RepTime = 0.f;
	bool bContact = false;
	bool bRunOnly = false; // -FootballBumpRun: no contact; the active ragdoll runs beside the plain clip
	float ContactAt = 0.f;
	FString GifDir;

	UPROPERTY() TObjectPtr<ACameraActor> Camera;
	UPROPERTY() TObjectPtr<UTextRenderComponent> Title;
	UPROPERTY() TObjectPtr<UTextRenderComponent> LabelToday;
	UPROPERTY() TObjectPtr<UTextRenderComponent> LabelActive;
	UPROPERTY() TObjectPtr<UAnimSequence> RunClip;
	UPROPERTY() TObjectPtr<UAnimSequence> SprintClip;
	UPROPERTY() TObjectPtr<UAnimSequence> HitVictim;
	UPROPERTY() TObjectPtr<UAnimSequence> HitTackler;
};
