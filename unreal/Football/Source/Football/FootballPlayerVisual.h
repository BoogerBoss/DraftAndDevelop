#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "FootballPlayerVisual.generated.h"

// The QB's throw: Rob's Rokoko capture (QB_ThrowRokoko, art/qb/rokoko_qb.py; Rob 2026-12-03: every throw);
// -FootballMixamoThrow: the Mixamo one (QB_ThrowMocap, art/qb/mocap_throw.py); -FootballKeyedThrow: the hand-keyed QB_Throw.
enum class EFootballQbThrow : uint8 { Keyed, Mixamo, Rokoko };
inline EFootballQbThrow FootballQbThrow()
{
	static const EFootballQbThrow t = FParse::Param(FCommandLine::Get(), TEXT("FootballKeyedThrow")) ? EFootballQbThrow::Keyed
		: FParse::Param(FCommandLine::Get(), TEXT("FootballMixamoThrow")) ? EFootballQbThrow::Mixamo : EFootballQbThrow::Rokoko;
	return t;
}
// The shotgun 1-step drop from the same capture (QB_Drop_Gun1R); -FootballKeyedDrops: the hand-keyed QB_Drop_Gun1.
inline bool FootballRokokoDrops()
{
	static const bool b = !FParse::Param(FCommandLine::Get(), TEXT("FootballKeyedDrops"));
	return b;
}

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
	bool bHeld = false;                       // the carrier, and a defender has hold of him
	// His capsule (player capsules Part 6): tilt 0 upright .. 1 flat, lying along LieDir (world, his head that way, his
	// hips at Location), the line from the hips to the head's end HalfLen cm long.
	float Tilt = 0.f;
	FVector LieDir = FVector::ForwardVector;
	float HalfLen = 0.f;
	float FlyLeft = 0.f; // a diver's flight (Part 4): seconds until the game lands him (0: not flying)
	float StepOver = 0.f; // stepping over a body (Part 3): how high his stride must clear, cm (0: nothing underfoot)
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
	// The uniform (3D roadmap step 6): the mannequin painted in the jersey colour (its joints in the trim) and the number
	// on his chest and back. Number < 0: none. On the Meshy body (the default) the jersey and trim go
	// on its team material and the number on its jersey.
	void SetUniform(const FLinearColor& Jersey, const FLinearColor& Trim, int32 Number);
	// The same with the team's own helmet (uniform-plan.md, 2026-12-07): shell and stripe colours and its logo (the place in
	// data/league/logos.json, -1 none) - the road whites keep the team's helmet.
	void SetUniform(const FLinearColor& Jersey, const FLinearColor& Trim, int32 Number, const FLinearColor& HelmetShell,
					const FLinearColor& HelmetTrim, int32 Logo);
	void SetBodyScale(float Scale);
	// Close-up checks from editor scripts (Scripts/shot_uniforms.py): the body for a slot, dressed, standing in its
	// reference pose (no game running). Home: the team disc's side.
	// Jersey v2 step 3 (Scripts/add_jersey_lettering.py): the lettering after SetUniform - the team's font (0 block,
	// 1 condensed, 2 serif, 3 modern), the numbers' outlines (Outlines 0-2; the second in Outline2), the name on the back
	// (A-Z, ' . -; up to 12 letters, longer is cut) and a name plate behind it (a = 1 on).
	// Jersey v2 step 4 (Scripts/add_jersey_kit.py): a team's uniform set from data/uniforms after SetUniform: pants, socks,
	// collar, the sleeve, pants and sock stripes, the numbers' colour and the helmet (shell, facemask, stripe, logo, finish).
	void SetKit(const struct FUniformKit& Kit, int32 Logo);
	// Jersey v2 step 7 (Scripts/add_jersey_gear.py): his own gear, rolled from Key (side * 1000 + number) so it's the same
	// all game and no two look alike - glove colour, arm sleeves (both, one, forearms), the cleats' colour, a towel at his
	// waist, a smoked visor - weighted by position (the QB nearly always wears a towel, linemen seldom wear sleeves).
	void SetGear(int32 Key, const struct FUniformKit& Kit);
	// Jersey v2 step 6 (Scripts/add_jersey_wear.py): the grass and mud he's picked up - x his front, y his back, z his knees,
	// w all over, 0..1 - built while he's on the ground (TickDirt) and kept with him through the game by the director
	// (DirtKey: his side and number); plus the rain on him (FootballField::PlayersWet).
	FLinearColor Dirt = FLinearColor(0.f, 0.f, 0.f, 0.f);
	int32 DirtKey = -1;
	// For the lineup shots: his dirt and wetness set directly (bGrass false: mud).
	UFUNCTION(BlueprintCallable, Category = "Football|Preview")
	void PreviewWear(FLinearColor InDirt, float Wet, bool bGrass);
	// Jersey v2 step 5: the pose behind the wrinkles, from the skeleton (ApplyPose each frame; the lineup's posed shots).
	UFUNCTION(BlueprintCallable, Category = "Football|Preview")
	void UpdateWrinkles();
	void TickDirt(bool bDown, float DeltaSeconds);
	void PushWear(float Wet, bool bGrass, bool bArtificial);
	bool bLineman = false;
	// For the lineup shots (Scripts/shot_uniforms.py), after PreviewUniform: team TeamId's set (0 home, 1 away, 2 alternate)
	// from data/uniforms with the name on the back; false if the team has no file.
	UFUNCTION(BlueprintCallable, Category = "Football|Preview")
	bool PreviewTeamKit(const FString& TeamId, int32 Set, int32 Number, const FString& Name);
	UFUNCTION(BlueprintCallable, Category = "Football|Preview")
	void SetLettering(int32 Font, FLinearColor Outline, FLinearColor Outline2, int32 Outlines, const FString& Name, FLinearColor Plate);
	UFUNCTION(BlueprintCallable, Category = "Football|Preview")
	void PreviewUniform(int32 Slot, bool bHome, FLinearColor Jersey, FLinearColor Trim, int32 Number, FLinearColor HelmetShell,
						FLinearColor HelmetTrim, int32 Logo);
	// Meshy's per-size bodies (2026-12-07; Scripts/import_meshy_bodies.py): the body for a play's body slot (0 QB, 1-4 A B X Y,
	// 5 the back, 6-12 the back seven, 13-17 the line, 18-21 the rushers), scaled to the position's height. The
	// receivers (1-4) and the defensive backs (6-9) wear the lean WR body, the back the compact RB body, the linebackers
	// (10-12) the LB body, the QB, the line and the rushers their own. Off with -FootballMannyPlayer, or when the body isn't
	// imported. Role: who this snap's personnel puts in a receiver's place (the director, each snap): a tight end wears the
	// LB body at 6'5" (Rob 2026-12-08: until the TE's own body comes), the fullback the RB body. Only reloads on a change.
	enum class EBodyRole : uint8 { BySlot, TightEnd, Fullback };
	void SetBodyForSlot(int32 Slot, EBodyRole As = EBodyRole::BySlot);
	// #184 Unreal items 1-4 (player capsules Part 6): the player drawn to his own size - his height (the drawn height
	// matches his capsule), his build from his weight (wider and deeper for his height), his arms to his arm length and
	// his hands to his hand size. From the sim's body each play (m, kg, m; hand in inches, <= 0 unsent: average).
	void SetBodySize(float HeightM, float MassKg, float ArmM, float HandIn);
	// #184 Unreal item 5: a left-handed thrower - every clip mirrored, the ball in his left hand.
	void SetLeftHanded(bool bLeft);
	bool IsLeftHanded() const { return bLeftHanded; }
	FVector GetHandLocation() const;
	// Where the held ball is drawn: 8 cm ahead of the right wrist (the way he faces), or in the mocap throw, in his palm.
	FVector GetBallLocation() const;
	void ApplyPose(const FFootballBodyPose& Pose, float DeltaSeconds);
	// Animation step 2: the body's path for motion matching (world space, -1 s .. +1 s: the actor's location and yaw;
	// FootballLookAhead). bValid false: no path (pre-snap): step 1's clips play.
	void SetPath(const FTransformTrajectory& Path, bool bValid);
	// Hands on the opponent's chest while the sim says the hands are locked.
	void ReachFor(const AFootballPlayerVisual* Opponent, float DeltaSeconds);
	// A pass coming to him (the director, from the look-ahead, each frame while the ball is in the air): his hands go up
	// from the waist up, timed to close on the ball SecondsToCatch from now (sim time), then pull it in.
	void ShowCatch(float SecondsToCatch);
	// A jolt to the upper body (a punch landing, a move hitting), world-space impulse in N*s.
	void Jolt(const FVector& Impulse);
	// The ball carrier's move as a procedural cue (until real animations): Move is fsim::CarrierMove
	// (1 juke, 2 spin, 3 stiff-arm, 4 truck, 5 dive), Progress 0..1 through it, Side +1 his left,
	// ToTackler the world direction to the nearest opponent. Call after ApplyPose each frame.
	// JukeKind (fsim::JukeKind: 0 dead leg, 1 jump cut, 2 hurdle, 3 stop and go): a hurdle plays the jump (step 3).
	void ShowMove(uint8 Move, float Progress, int32 Side, const FVector& ToTackler, float DeltaSeconds, uint8 JukeKind = 0);
	// Step 3: he knocked a man down (a pancake, a shove): the two-hand shove at him, upper body. ToVictim world, cm.
	void PlayShove(const FVector& ToVictim);
	// Step 3: he went down this frame: the director looks for who put him there. Role: his FFootballBodyPose::Role then.
	bool TakeJustFell(uint8* OutRole = nullptr)
	{
		const bool b = bJustFell;
		bJustFell = false;
		if (OutRole) *OutRole = JustFellRole;
		return b;
	}
	// Paired contact: his half of a recorded pair (FFootballContactPair), started on the same frame as the other man's,
	// from just before the hit. Warp (actor-local cm) and WarpYaw (degrees): how far the mesh slides and turns by the
	// hit so the pair lines up (the attacker; zero for the victim); presentation only. bGoesDown: he plays to the end and
	// the ragdoll takes him (else he plays to just past the hit and blends back out). bUpper: from the spine up.
	// Started at the grip (Rate, Lead, FallAt; animation-review.md "Starting at the grip"): his half from Lead before the
	// hit at Rate, timed so the clip reaches FallAt as the sim puts the carrier down; the director re-times it each frame.
	void PlayPair(UAnimSequence* Clip, float ContactTime, float EndTime, bool bGoesDown, const FVector& Warp, float WarpYaw, bool bUpper,
				  float Rate = 1.2f, float Lead = 0.3f, float FallAt = 0.f, float BlendIn = 0.06f);
	bool InPair() const { return Act.Kind == EAction::Pair; }
	// A pair started at the grip, before the sim put him down: its clip time, the fall's, the other man; re-timing
	// (clip seconds a second), the line-up as the sim turns him, and blending it out (the look-ahead changed its mind).
	bool InEarlyPair() const { return InPair() && Act.Fall > 0.f; }
	float PairTime() const { return Act.T; }
	float PairFall() const { return Act.Fall; }
	FString ActClipName() const { return Act.Clip ? Act.Clip->GetName() : FString(); } // (review logs)
	void SetPairPartnerClip(UAnimSequence* Clip) { if (InPair()) Act.Partner = Clip; } // the attacker: travel with the victim's half
	void PairPartnerDown() { if (InPair()) Act.bPartnerDown = true; } // the attacker: the man he tackled is down
	// The hit's direction (world, flat) and the recording's (clip-space yaw of the tackler's run in): the clip's push
	// is turned from the one to the other.
	void SetPairHit(float ClipYaw, const FVector& Dir) { if (InPair()) { Act.ClipHitYaw = ClipYaw; Act.HitDir = Dir.GetSafeNormal2D(); } }
	static FVector RootAt(const UAnimSequence* Clip, float T); // a clip's root at T (clip space, cm)
	int32 PairWith() const { return InPair() ? PairPartner : -1; }
	void SetPairPartner(int32 Other) { PairPartner = Other; }
	void RetimePair(float Rate) { if (InPair()) Act.Rate = Rate; }
	void SetPairWarp(const FVector& Warp, float WarpYaw);
	void EndPair(float Blend);
	// The fall came: from here his half plays at the usual pace (the early timing is done).
	void PairFell(float Rate, float StayUp = 0.3f)
	{
		if (!InPair()) return;
		Act.Rate = Rate;
		Act.Fall = 0.f;
		Act.UpTo = Act.T + StayUp;
	}
	// The carrier's facing when a grip on him formed (last frame's yaw, before the sim squared him up to the man
	// holding him); GripYaw: that facing for the man By, else his facing now.
	void NoteGrip(int32 By, const FVector& ByVelocity)
	{
		if (GripBy >= 0) return; // the first grip counts
		GripBy = By;
		GripFacing = PrevYaw;
		GripHitVel = ByVelocity;
	}
	// The way the man By was going as he got hold (world cm/s, flat; zero if it wasn't him): the hit's direction.
	FVector GripVel(int32 By) const { return By == GripBy ? GripHitVel : FVector::ZeroVector; }
	void ClearGrip() { GripBy = -1; bEarlyPairDropped = false; }
	// An early pair's line-up (the recording's offset, and the way he faced at the grip), kept to re-line it each frame
	// as the sim turns and moves the two men; and whether one was dropped on this grip (no second try until it's let go).
	void SetPairLineUp(const FVector& Offset, float OffsetYaw, float VictimYaw) { LineUpOffset = Offset; LineUpYaw = OffsetYaw; LineUpVictimYaw = VictimYaw; }
	FVector PairOffset() const { return LineUpOffset; }
	float PairOffsetYaw() const { return LineUpYaw; }
	float PairVictimYaw() const { return LineUpVictimYaw; }
	bool bEarlyPairDropped = false;
	float GripYaw(int32 By) const { return By == GripBy ? GripFacing : float(GetActorRotation().Yaw); }
	// The QB's drop and throw (hand keyed, art/qb/make_qb_anims.py; FFootballQbAnim drives them): clip Which (QbClipThrow
	// the throw, else a drop in QbDrops' order) at Time, sent by the director every frame it should show; a frame without
	// it, it blends out. bUpper: from the spine up (he's moving). Turn: degrees the drawn body turns from the sim's
	// facing (the throw squares him to the target; presentation only). A change of clip, or a jump in one, fades from the
	// pose he's in (no pop); once no clip is sent the turn eases back to his facing.
	static constexpr int32 QbClipThrow = 6;
	static constexpr int32 QbClipShuffle = 7;
	void ShowQb(int32 Which, float Time, bool bUpper, float Turn, float Blend = 0.15f);
	// No clip, but the drawn body kept turned Turn degrees from his facing this frame (eased to it): he's stood still after
	// the throw, still squared to where it went, while the sim's facing is still the way he last moved.
	void HoldQbTurn(float Turn) { QbTurnHold = Turn; bQbTurnHeld = true; }
	bool InQbClip() const { return Act.Kind == EAction::Qb; }
	bool IsRagdolled() const { return bRagdoll; }
	// Free to play a pair half now (not on the ground, not getting up, not already in one).
	bool CanPair() const;

	USkeletalMeshComponent* GetBodyMesh() const { return Mesh; }

protected:
	virtual void BeginPlay() override;

private:
	void EnableUpperBodyPhysics();
	// Push: the chest's shove (m/s, the way he's toppling); Carry: the whole body's speed as it goes limp (cm/s).
	void StartRagdoll(const FVector& Push, const FVector& Carry = FVector::ZeroVector);
	// Carried through the hit (rulebook 18): from the grab his drawn speed only comes down at a tackle's rate, so his run
	// carries into the hit and the fall (the drawn body ahead of the sim's by the difference); handed to the ragdoll,
	// eased back once he's up and free. SimVel: how fast the sim moved him this frame.
	void TickCarry(const FFootballBodyPose& Pose, const FVector& SimVel, float Dt);
	void ClearCarry();
	void TickDisc(bool bTeleported, float Dt);
	// Part 6: down, the ragdoll is pulled softly onto the game's capsule - hips to his spot, head to its end.
	void PullOntoCapsule(const FFootballBodyPose& Pose);
	void PushBuild(); // ArmScale, HandScale, bLeftHanded to the anim instance
	// The body asset's own size (SetBodyForSlot): its height (cm, feet to the top of the head) and the build it was
	// made at (body mass index, kg/m2), so SetBodySize scales from it.
	float AssetHeightCm = 0.f, AssetBmi = 27.f;
	float ArmScale = 1.f, HandScale = 1.f;
	bool bLeftHanded = false;
public:
	// The man in a pair with Leader rides Leader's carry (his half stays on him); null: his own.
	float CarrySpeed() const { return float(CarryVel.Size()); } // cm/s, his drawn speed through a hit (TickCarry)
	void SetSlideLeader(AFootballPlayerVisual* Leader) { SlideLeader = Leader; }
private:
	void EndRagdoll();
	void PlayLocomotion(const FFootballBodyPose& Pose);
	bool bWasOver = false; // stepping over a body last frame (the review log's StepOver line)

	// Step 3's actions (docs/handoffs/animation-review.md): a clip over the locomotion on a timeline kept here.
	enum class EAction : uint8 { None, Fall, GetUp, Slide, Hurdle, Shove, Pair, Qb, Catch };
	struct FAction
	{
		EAction Kind = EAction::None;
		TObjectPtr<UAnimSequence> Clip = nullptr;
		float T = 0.f, End = 0.f, Rate = 1.f, Blend = 0.15f, RootZ = 0.f;
		bool bUpper = false;
		bool bFed = false;            // the hurdle: ShowMove kept it going this frame (the QB's clips: ShowQb)
		FVector Push = FVector::ZeroVector; // a fall: the ragdoll's push when the clip runs out
		// A get-up: the mesh placed on the ragdoll's spot and heading, eased back under the body as he rises.
		FVector MeshFrom = FVector::ZeroVector;
		float YawFrom = -90.f, Start = 0.f;
		// A pair: the hit's time in the clip, the warp (in by the hit; back out after it unless he goes down).
		float Contact = 0.f;
		FVector Warp = FVector::ZeroVector;
		float WarpYaw = 0.f;
		bool bGoesDown = true;
		float OutFrom = -1.f; // the warp eases out from here (-1: from the hit)
		float Fall = 0.f;     // started at the grip: the clip time the sim's knock-down should land on (0: started at it)
		float UpTo = 0.f;     // the sim still has him up past this clip time: his half blends out (the hit's past, or the fall)
		TObjectPtr<UAnimSequence> Partner = nullptr; // the tackler's half: the man he hit's clip (they travel as one through contact)
		bool bPartnerDown = false; // the tackler's half: the man he brought down is down (the play's over under him): he stays down too
		bool bPushBanked = false;
		float ClipHitYaw = 0.f;               // the recording's hit direction (clip-space yaw)
		FVector HitDir = FVector::ZeroVector; // the game's (world); zero: the push as recorded, turned with the mesh // the clip's push handed to the carry (he's blending out on his feet): no longer on the mesh
	};
	void TickPair(float DeltaSeconds, bool bDown); // false: ran out
	FVector ClipRoot(float T) const; // the clip's root at T (clip space, cm)
	FVector PairPush(float Turn) const; // the clip's root travel since the hit (LeanPivot frame, flat), the mesh turned Turn
	FVector PairPushVelocity() const;   // ... how fast it's going now (world cm/s, flat)
	void BankPairPush(); // the push so far into the carry's slide (world), off the mesh: blending out, he stays where it put him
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
	UPROPERTY(VisibleAnywhere) TObjectPtr<class UTextRenderComponent> NumberBack;
	UPROPERTY(VisibleAnywhere) TObjectPtr<class UTextRenderComponent> NumberFront;
	// The TV numbers on the sleeves (on the upper arms, facing out) and the small one on the back of the helmet.
	UPROPERTY(VisibleAnywhere) TObjectPtr<class UTextRenderComponent> NumberShoulder[2];
	UPROPERTY(VisibleAnywhere) TObjectPtr<class UTextRenderComponent> NumberHelmet;
	UPROPERTY() TArray<TObjectPtr<class UMaterialInstanceDynamic>> UniformMids;
	void PlaceNumbers(); // on the chest bone, out of the chest and the back (from the reference pose)
	// The Meshy bodies' numbers are drawn into the jersey (M_PlayerTeam, Scripts/add_numbers_to_materials.py): per number
	// (chest, back, left and right sleeve) its centre (cm, the mesh's own space) with its height in W, the way it faces
	// with how deep it prints in W, and its up. Zero height: none. Set by PlaceNumbers, sent by SetUniform.
	FLinearColor NumberAt[4], NumberFacing[4], NumberUp[4];
	// Jersey v2 step 1 (Scripts/add_jersey_fit.py): the cut by position, the pads under the jersey and the tuck, from this
	// body's landmarks in its reference pose (component space, cm) and this slot's position. Set on the material each SetUniform.
	void PlaceFit(int32 Slot, uint8 RoleIn, float HemIn);
	FLinearColor FitShoulderL = FLinearColor(0.f, 0.f, 0.f, 0.f), FitShoulderR = FLinearColor(0.f, 0.f, 0.f, 0.f), FitBody = FLinearColor(0.f, 0.f, 0.f, 0.f);
	// Jersey v2 step 5: the pose behind the wrinkles (Scripts/add_jersey_wrinkles.py), measured from the skeleton each frame.
	FLinearColor WrinkleA = FLinearColor(0.f, 0.f, 0.f, 0.f), WrinkleB = FLinearColor(0.f, 0.f, 0.f, 0.f);
	FLinearColor KitLeg = FLinearColor(10.f, 0.f, 50.f, 10.f), KitArm = FLinearColor(30.f, 0.f, 120.f, 14.f);
	bool bFitOn = false;
	// The Fab helmet on the head bone, for the bodies made bareheaded (Meshy's sizes; the first body has its own). Its
	// place comes from art/player_meshy/fit_helmet.py (fbx/helmet_fit.json): scale, its spot and tilt in the mesh's
	// component space, measured against that body's skull.
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Helmet;
	// The padding inside it, made for each body's head (art/player_meshy/make_helmet_liner.py): in the helmet's own frame.
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> HelmetLiner;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Visor;   // (jersey v2 step 7) SetGear
	// Squash: the shell's height, as a share of its width's scale (fit_helmet.py: these heads are flatter on top).
	void PlaceHelmet(float Scale, const FVector& LocationCm, float TiltDeg, float Squash = 1.f, const TCHAR* LinerPath = nullptr);
	const TCHAR* FacemaskPath = TEXT("/Game/Art/Equipment/Helmet/SM_FootballHelmet.SM_FootballHelmet");   // by slot (SetBodyForSlot)
	int32 BodySlot = -1;   // what SetBodyForSlot last put on (a repeat call changes nothing)
	EBodyRole BodyRole = EBodyRole::BySlot;
	// Shell and facemask colours; the stripe takes the facemask's, Logo -1 shows none.
	void ColourHelmet(const FLinearColor& Shell, const FLinearColor& Facemask, int32 Logo = -1);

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
	UPROPERTY() TObjectPtr<UAnimSequence> CatchClip;     // a running catch, played from the waist up (ShowCatch)
	UPROPERTY() TObjectPtr<UAnimSequence> SlideClip;
	// The QB's clips (Content/Animation/QB): the drops in QbDrops' order, the throw, the set's shuffle.
	UPROPERTY() TObjectPtr<UAnimSequence> QbClips[QbClipShuffle + 1];
	UPROPERTY() TObjectPtr<UAnimSequence> QbMocapThrow; // the mocap throw in play (Rokoko or Mixamo), the ball in his palm
	UPROPERTY() TObjectPtr<UAnimSequence> QbMixamoThrow; // QB_ThrowMocap (art/qb/mocap_throw.py)
	UPROPERTY() TObjectPtr<UAnimSequence> QbRokokoThrow; // QB_ThrowRokoko (art/qb/rokoko_qb.py)
	UPROPERTY() TObjectPtr<UAnimSequence> QbRokokoDrop[1]; // QB_Drop_Gun1R (art/qb/rokoko_qb.py)
	float QbTurn = 0.f, QbTurnHold = 0.f, QbTurnFix = 0.f; // degrees the drawn body is turned from his facing now; held
	                                                        // (HoldQbTurn); still to ease out (ShowQb)
	bool bQbTurnHeld = false;
	void FadeFromPoseNow(float Seconds);  // the anim instance fades from the pose drawn now (bone space)
	FAction Act;
	bool bJustFell = false;
	uint8 JustFellRole = 0;
	int32 GripBy = -1;
	int32 PairPartner = -1;
	FVector LineUpOffset = FVector::ZeroVector;
	float LineUpYaw = 0.f, LineUpVictimYaw = 0.f;
	float GripFacing = 0.f, PrevYaw = 0.f;
	FVector GripHitVel = FVector::ZeroVector;
	float BallTuck = 0.f; // 0 the ball in his hand, 1 tucked at his chest (the hurdle)
	bool bWasDown = false;
	FVector CarryVel = FVector::ZeroVector;   // cm/s, flat: the drawn body's speed
	FVector CarrySlide = FVector::ZeroVector; // cm, world: the drawn body ahead of the sim's
	TWeakObjectPtr<AFootballPlayerVisual> SlideLeader;
	FVector DiscOffset = FVector::ZeroVector; // the team disc from the actor (world, flat): under the drawn body
	bool bCarrying = false; // this frame his run is carrying him on (held, in a contact clip, going down)
	float RagdollTime = 0.f;
	bool bDrawnDown = false;      // limp on the ground though the sim has him up: a tackler who went down with his man
	bool bRagdollDamped = false;  // the slide along the turf damped (TickRagdollDamping)
	TArray<float> SavedDamping;   // the bodies' own linear damping, put back when he's up
	void TickRagdollDamping();
	void RestoreDamping();
	FVector LastLocation = FVector::ZeroVector;

	UAnimSequence* CurrentAnim = nullptr;
	FQuat LeanQuat = FQuat::Identity;
	int32 PhysicsSettleFrames = 0; // frames left with the upper body off physics after a jump to a new spot (ApplyPose)
	bool bRagdoll = false;
};
