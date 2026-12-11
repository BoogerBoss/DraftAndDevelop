#pragma once

#include "CoreMinimal.h"
#include "FootballField.h"
#include "FootballContactPairs.h"
#include "FootballLookAhead.h"
#include "FootballPlayerVisual.h"
#include "footballsim/contact.h"
#include "footballsim/world.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

// Shows the ball carrier's current move (juke, spin, stiff-arm, truck, dive) on his visual as a
// procedural cue, until real animations exist. The sim decides the move and its timing; this only
// draws it. Call after the visuals' ApplyPose for the frame.
namespace FootballMoveCue
{
inline void Show(const fsim::ContactSystem* C, const fsim::World& W, const TArray<TObjectPtr<AFootballPlayerVisual>>& Visuals,
				 int32 NumBodies, float DeltaSeconds)
{
	if (!C || C->move() == fsim::CarrierMove::None) return;
	const int32 Carrier = int32(C->carrier());
	if (Carrier < 0 || Carrier >= NumBodies || Carrier >= Visuals.Num()) return;
	// The stiff-arm goes at the nearest opponent on his feet.
	const fsim::Body& Me = W.body(C->carrier());
	FVector ToTackler = FVector::ZeroVector;
	double Best = 1e9;
	for (const fsim::Body& B : W.bodies())
	{
		if (B.side == Me.side || B.is_down()) continue;
		const double D = fsim::length(B.pos - Me.pos);
		if (D < Best)
		{
			Best = D;
			ToTackler = FootballField::ToUE(B.pos - Me.pos).GetSafeNormal();
		}
	}
	Visuals[Carrier]->ShowMove(uint8(C->move()), float(C->move_progress()), C->move_side(), ToTackler, DeltaSeconds, uint8(C->juke_kind()));
}

// Animation step 3: what the contact clips need, read off the sim for each body (nothing goes back): where the nearest
// opponent on his feet is, who carries the ball and who's tackling him, when the sim stands a fallen man up, the slide.
inline void FillContact(const fsim::World& W, fsim::BodyId Carrier, bool bSlid, FFootballBodyPose* Poses, int32 NumBodies)
{
	const int32 N = FMath::Min(NumBodies, int32(W.bodies().size()));
	for (int32 i = 0; i < N; ++i)
	{
		const fsim::Body& B = W.body(fsim::BodyId(i));
		FFootballBodyPose& P = Poses[i];
		double Best = 1e9;
		P.ToOpponent = FVector::ZeroVector;
		for (const fsim::Body& O : W.bodies())
		{
			if (O.side == B.side || O.is_down() || int32(O.id) >= N) continue;
			const double D = fsim::length(O.pos - B.pos);
			if (D < Best)
			{
				Best = D;
				P.ToOpponent = FootballField::ToUE(O.pos - B.pos);
			}
		}
		P.Role = 0;
		P.bHeld = false;
		if (Carrier != fsim::kNoBody && int32(Carrier) < N)
		{
			const fsim::Body& C = W.body(Carrier);
			if (B.id == Carrier)
			{
				P.Role = 1;
				for (const fsim::Link& L : W.links()) P.bHeld = P.bHeld || L.a == Carrier || L.b == Carrier;
			}
			else if (B.side != C.side)
			{
				bool bHolding = fsim::length(B.pos - C.pos) < 1.5;
				for (const fsim::Link& L : W.links()) bHolding = bHolding || (L.a == B.id && L.b == Carrier) || (L.b == B.id && L.a == Carrier);
				if (bHolding) P.Role = 2;
			}
		}
		P.GetUpIn = B.is_down() ? float(double(B.params.get_up_time) - double(B.fallen_ticks) * double(fsim::kTickDt)) : -1.f;
		P.bSlid = bSlid && B.id == Carrier;
	}
}

// Paired contact (step 3's follow-up): a man who went down this frame and the man who put him there play the two halves
// of one recorded pair (FFootballContactPair, picked from the sim's facts), started on the same frame, the attacker's
// mesh slid and turned by the hit so the pair lines up (presentation only; capped: too far apart, today's unpaired
// clips play). The carrier: his tackler (the sim's tackle credit, else the nearest holding him). Anyone else: the
// nearest opponent on his feet within 1.8 m, a shove. C: the play's contact system (null: no carrier).
namespace PairTuning
{
constexpr double MaxWarpCm = 160.0;     // the attacker's mesh slides at most this far to line the pair up (110 until the
										// table's hits moved to the chests touching, 2026-12-09: the line-up is now chest
										// to chest, about 1-2 ft closer than before)
constexpr float MaxWarpYaw = 75.f;      // ... and turns at most this much
constexpr double ShoverRunning = 150.0; // cm/s: a shover moving faster plays his half from the spine up (legs keep running)
// Started at the grip (the sim's grip, struggle and fall take 0.5-1 s; the look-ahead says when he goes down):
constexpr float GripLead = 0.3f;   // s of clip before the hit at most (the approach and line-up)
constexpr float MinLead = 0.2f;    // ... and at least (2026-12-09: 0.05 slid him the last 5 ft into the chest in two frames; the
								   // clip's fall may land a little after the sim's, the re-pace holds it)
constexpr float FallAfter = 0.25f; // the clip time past the hit the sim's knock-down lands on (the victim tipping over)
constexpr float MinRate = 0.7f;    // the clips' pace, clip seconds a second: no slower (if the fall is further off, the wrap holds)
constexpr float MaxRate = 1.4f;    // ... and no faster
constexpr float HoldRate = 0.2f;   // at the clip's fall, the sim's not yet: nearly hold (0.1 s of clip past it, it blends out)
constexpr float WrapRate = 0.12f;  // a long struggle (the fall further off than MinRate covers): the clip just past the hit, nearly held
constexpr float WrapAt = 0.06f;    // ... this far past the hit (the two wrapped up)
constexpr float AtFallRate = 1.2f; // once he's down: the rest of the fall at this pace, at least ...
constexpr float ClipRunCm = 450.f; // ... and faster for a faster hit: the clips' tackles were recorded at a jog (the tackler
								   // about 4 m/s, the victim standing): his drawn speed over this, the pace ...
constexpr float FastFallRate = 1.7f; // ... up to this
// Contact step 2 (the contact group): the pair follows the sim's link line no faster than this (the sim squares a held
// man up at 570-920 deg/s), and each mesh's slide catches up no faster than this; never dropped for a gap - past
// MaxWarpCm, the rest of it is shared by the two (each takes half). (Was: past DropOver 2 x the caps the halves blended out.)
constexpr float UnitTurnDegPerS = 270.f;
constexpr float UnitCatchUpCmPerS = 450.f;
}

// The sim's link line, attacker to victim (world yaw; drawn at the actors, which stand on the sim's men).
inline bool LinkYaw(const AFootballPlayerVisual* VVis, const AFootballPlayerVisual* AVis, float& OutYaw)
{
	const FVector D = VVis->GetActorLocation() - AVis->GetActorLocation();
	if (D.Size2D() < 5.0) return false;
	OutYaw = float(D.Rotation().Yaw);
	return true;
}

inline EFootballPairDirection PairDirection(const fsim::Body& Victim, const fsim::Body& Attacker)
{
	const fsim::Vec2 To = Attacker.pos - Victim.pos;
	const double Fwd = double(To.x * Victim.facing.x + To.y * Victim.facing.y);
	// The sim's left of his facing: (-fy, fx).
	const double Left = double(-To.x * Victim.facing.y + To.y * Victim.facing.x);
	if (FMath::Abs(Fwd) >= FMath::Abs(Left)) return Fwd >= 0.0 ? EFootballPairDirection::Front : EFootballPairDirection::Back;
	return Left >= 0.0 ? EFootballPairDirection::Left : EFootballPairDirection::Right;
}

// The same from the drawn bodies, with the victim facing VictimYaw (degrees).
inline EFootballPairDirection PairDirectionAt(const FVector& VictimLoc, float VictimYaw, const FVector& AttackerLoc)
{
	const FVector L = FRotator(0.f, VictimYaw, 0.f).UnrotateVector(AttackerLoc - VictimLoc); // X his front, Y his right
	if (FMath::Abs(L.X) >= FMath::Abs(L.Y)) return L.X >= 0.0 ? EFootballPairDirection::Front : EFootballPairDirection::Back;
	return L.Y < 0.0 ? EFootballPairDirection::Left : EFootballPairDirection::Right;
}

inline EFootballPairMove PairMove(fsim::CarrierMove M)
{
	switch (M)
	{
	case fsim::CarrierMove::Juke: return EFootballPairMove::Juke;
	case fsim::CarrierMove::Spin: return EFootballPairMove::Spin;
	case fsim::CarrierMove::StiffArm: return EFootballPairMove::StiffArm;
	case fsim::CarrierMove::Truck: return EFootballPairMove::Truck;
	case fsim::CarrierMove::Dive: return EFootballPairMove::Dive;
	default: return EFootballPairMove::None;
	}
}

// Lines the pair up and starts both halves; false (nothing started) when they're too far from the recording.
// VictimYaw: the way the victim faced as the contact began (the sim squares a man up to whoever holds him, so by the
// time he falls he faces his tackler whichever way the tackler came from): his drawn body turns back to it for the hit.
// Where the recording wants the attacker, against where he's drawn: the slide (world), the turn, and the victim's
// turn back to VictimYaw.
struct FPairGap
{
	FVector Gap = FVector::ZeroVector; // world, cm
	float YawGap = 0.f, VictimTurn = 0.f;
};
inline FPairGap PairGapNow(const AFootballPlayerVisual* VVis, const AFootballPlayerVisual* AVis, const FVector& Offset, float OffsetYaw, float VictimYaw)
{
	FPairGap G;
	const FTransform VT(FRotator(0.f, VictimYaw, 0.f), VVis->GetActorLocation()), AT = AVis->GetActorTransform();
	G.VictimTurn = FRotator::NormalizeAxis(VictimYaw - float(VVis->GetActorRotation().Yaw));
	G.Gap = VT.TransformPosition(Offset) - AT.GetLocation();
	G.Gap.Z = 0.0;
	G.YawGap = FRotator::NormalizeAxis(VictimYaw + OffsetYaw - float(AT.Rotator().Yaw));
	return G;
}

inline bool StartPair(AFootballPlayerVisual* VVis, AFootballPlayerVisual* AVis, const FFootballContactPair& Row, const FVector& Offset,
					  float OffsetYaw, bool bAttackerUpper, float VictimYaw, float Rate = 1.2f, float Lead = 0.3f, float FallAt = 0.f,
					  const FVector& HitDir = FVector::ZeroVector)
{
	// Where the recording has the attacker, from the victim (actor frame: X his front, Y his right).
	const FTransform VT(FRotator(0.f, VictimYaw, 0.f), VVis->GetActorLocation()), AT = AVis->GetActorTransform();
	const float VictimTurn = FRotator::NormalizeAxis(VictimYaw - float(VVis->GetActorRotation().Yaw));
	const FVector Want = VT.TransformPosition(Offset);
	FVector Gap = Want - AT.GetLocation();
	Gap.Z = 0.0;
	const float WantYaw = float(VT.Rotator().Yaw) + OffsetYaw;
	const float YawGap = FRotator::NormalizeAxis(WantYaw - float(AT.Rotator().Yaw));
	if (bAttackerUpper) Gap = FVector::ZeroVector; // a shove from the spine up: his legs stay with the sim
	if (Gap.Size() > PairTuning::MaxWarpCm || (!bAttackerUpper && FMath::Abs(YawGap) > PairTuning::MaxWarpYaw))
	{
		UE_LOG(LogTemp, Verbose, TEXT("Football pair: frame %llu %s <- %s too far (%.0f cm %.0f deg): unpaired"), uint64(GFrameCounter),
			   *VVis->GetName(), *AVis->GetName(), Gap.Size(), YawGap);
		return false;
	}
	const float End = Row.EndTime > 0.f ? Row.EndTime : Row.ContactTime + 0.55f;
	// The victim's half was recorded standing still until the hit (Rob 2026-11-30: "is the animation slow compared to the
	// running?"): his own run fades into it over the lead, reaching the clip at the hit.
	const float VictimBlend = FMath::Clamp(FMath::Min(Lead, Row.ContactTime) / FMath::Max(Rate, 0.1f), 0.06f, PairTuning::GripLead);
	VVis->PlayPair(Row.Victim, Row.ContactTime, End, true, FVector::ZeroVector, VictimTurn, false, Rate, Lead, FallAt, VictimBlend);
	AVis->PlayPair(Row.Attacker, Row.ContactTime, End, Row.bAttackerGoesDown && !bAttackerUpper, AT.InverseTransformVector(Gap),
				   bAttackerUpper ? 0.f : YawGap, bAttackerUpper, Rate, Lead, FallAt);
	if (!bAttackerUpper) AVis->SetPairPartnerClip(Row.Victim); // through contact he travels with the man he hit
	if (!HitDir.IsNearlyZero())
	{
		// The push the way the tackler was really going: the recording's run in, the tackler's root over the 0.15 s to the hit.
		const FVector In = AFootballPlayerVisual::RootAt(Row.Attacker, Row.ContactTime) - AFootballPlayerVisual::RootAt(Row.Attacker, Row.ContactTime - 0.15f);
		if (In.Size2D() > 1.f)
		{
			const float ClipYaw = float(In.GetSafeNormal2D().Rotation().Yaw);
			VVis->SetPairHit(ClipYaw, HitDir);
			if (!bAttackerUpper) AVis->SetPairHit(ClipYaw, HitDir);
		}
	}
	VVis->SetPairLineUp(Offset, OffsetYaw, VictimYaw);
	VVis->SetSlideLeader(nullptr);
	AVis->SetSlideLeader(bAttackerUpper ? nullptr : VVis); // his half rides the victim's carry (rulebook 18); a shove from the spine up: his legs stay on the sim
	const FVector From = VT.InverseTransformPosition(AT.GetLocation()); // the attacker from the victim (X his front, Y his right)
	UE_LOG(LogTemp, Verbose, TEXT("Football pair: frame %llu %s <- %s  %s / %s  gap %.0f cm %.0f deg  (attacker at %.0f front, %.0f right)%s"),
		   uint64(GFrameCounter), *VVis->GetName(), *AVis->GetName(), *Row.Victim->GetName(), *Row.Attacker->GetName(), Gap.Size(), YawGap,
		   From.X, From.Y, FallAt > 0.f ? *FString::Printf(TEXT("  at the grip, lead %.2f pace %.2f"), Lead, Rate) : TEXT(""));
	return true;
}

// The facts for picking a tackle pair: the victim V brought down by A, with the contact system's stats and move.
// Whether a row's line-up (the recording's attacker from the victim) can be reached from where the two are drawn now.
// (Review logs) where an actor is on screen, in viewport pixels.
inline FVector2D ScreenOf(const AActor* A)
{
	FVector2D P(-1.0, -1.0);
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(A, 0)) PC->ProjectWorldLocationToScreen(A->GetActorLocation(), P);
	return P;
}

inline TFunction<bool(const FVector&, float)> LinesUpFn(const AFootballPlayerVisual* VVis, const AFootballPlayerVisual* AVis, float VictimYaw)
{
	return [VVis, AVis, VictimYaw](const FVector& Offset, float OffsetYaw) {
		const FPairGap G = PairGapNow(VVis, AVis, Offset, OffsetYaw, VictimYaw);
		return G.Gap.Size() <= PairTuning::MaxWarpCm && FMath::Abs(G.YawGap) <= PairTuning::MaxWarpYaw;
	};
}

// The hit's direction (world, flat): the way the tackler was going as he got hold (moving), else from him to his man.
inline FVector HitDirection(const AFootballPlayerVisual* VVis, const AFootballPlayerVisual* AVis, int32 Ai)
{
	const FVector V = VVis->GripVel(Ai);
	if (V.Size2D() > 150.0) return V.GetSafeNormal2D();
	return (VVis->GetActorLocation() - AVis->GetActorLocation()).GetSafeNormal2D();
}

// HitDir (non-zero): the side picked from where the tackler came from (Rob 2026-11-30: "the person being tackled doesn't
// change direction based on where he is hit from" - by the grip the sim has squared the two up, so where the tackler
// stands then is nearly always in front); zero: from where he stands.
inline FFootballPairFacts TackleFacts(const fsim::Body& V, const fsim::Body& A, const AFootballPlayerVisual* VVis, const AFootballPlayerVisual* AVis,
									  float VictimYaw, const fsim::ContactStats& St, fsim::CarrierMove Move, float Speed,
									  const FVector& HitDir = FVector::ZeroVector)
{
	FFootballPairFacts F;
	F.Kind = EFootballPairKind::Tackle;
	F.Direction = HitDir.IsNearlyZero() ? PairDirectionAt(VVis->GetActorLocation(), VictimYaw, AVis->GetActorLocation())
										: PairDirectionAt(VVis->GetActorLocation(), VictimYaw, VVis->GetActorLocation() - HitDir * 100.0);
	F.Speed = Speed;
	F.Result = St.pile >= 2 ? EFootballPairResult::Gang
			 : St.big_hits > 0 ? EFootballPairResult::BigHit
			 : St.wraps > 0 ? (St.broken > 0 ? EFootballPairResult::AfterBreak : EFootballPairResult::Wrap)
			 : EFootballPairResult::ArmTackle;
	F.Move = PairMove(Move);
	const double Ratio = double(A.params.mass) / FMath::Max(1.0, double(V.params.mass));
	F.Size = Ratio > 1.1 ? EFootballPairSize::AttackerBigger : (Ratio < 1.0 / 1.1 ? EFootballPairSize::VictimBigger : EFootballPairSize::Even);
	return F;
}

inline bool Holding(const fsim::World& W, fsim::BodyId A, fsim::BodyId B)
{
	for (const fsim::Link& L : W.links())
		if ((L.a == A && L.b == B) || (L.a == B && L.b == A)) return true;
	return false;
}

// Paired tackles from the grip (Rob 2026-11-26: "the two players meet then they stop then it's a tackle"). The sim
// takes 0.5-1 s from the grip to the fall (the struggle, the tackle rolls, forward progress), so a pair started at the
// fall arrives late. While the carrier is held, the look-ahead (Fc) runs the play on to see whether and when he goes
// down; the pair is picked from those facts and started now, paced (MinRate..MaxRate) so the clip reaches its fall as
// the sim puts him down; the fall further off than the slowest pace covers, the hit plays and the wrap holds. Re-paced every frame
// from a fresh look; the look says he breaks free (or the two drift too far apart), both halves blend out. The picture
// never shows a fall the sim didn't make: past its fall, still up, the halves blend out (PlayerVisual) and the fall,
// when it comes, pairs the old way. TimeScale: sim seconds a shown second (the director's fast-forward).
inline void EarlyPairs(const fsim::World& W, const TArray<TObjectPtr<AFootballPlayerVisual>>& Visuals, int32 N, const fsim::ContactSystem* C,
					   const FFootballDownForecast* Fc, float TimeScale)
{
	if (!C || int32(C->carrier()) >= N || !Visuals[int32(C->carrier())]) return;
	const int32 Vi = int32(C->carrier());
	AFootballPlayerVisual* VVis = Visuals[Vi];
	const fsim::Body& V = W.body(C->carrier());
	if (V.is_down() || VVis->IsRagdolled()) return;
	const bool bLook = Fc && Fc->bValid && Fc->Carrier == Vi;
	const float Left = bLook && Fc->DownIn >= 0 ? float(Fc->DownIn) * float(fsim::kTickDt) / FMath::Max(TimeScale, 0.01f) : -1.f; // shown s to the fall
	if (VVis->InEarlyPair())
	{
		const int32 Ai = VVis->PairWith();
		AFootballPlayerVisual* AVis = Ai >= 0 && Ai < N ? Visuals[Ai].Get() : nullptr;
		auto Drop = [&](const TCHAR* Why) {
			UE_LOG(LogTemp, Verbose, TEXT("Football pair: frame %llu %s early pair dropped (%s)"), uint64(GFrameCounter), *VVis->GetName(), Why);
			VVis->EndPair(0.2f);
			if (AVis && AVis->PairWith() == Vi) AVis->EndPair(0.2f);
			VVis->bEarlyPairDropped = true;
		};
		if (!AVis || !AVis->InPair())
			return Drop(*FString::Printf(TEXT("the tackler's half ended: %s ragdoll %d down %d"), AVis ? *AVis->GetName() : TEXT("-"), AVis ? AVis->IsRagdolled() : -1,
										 Ai >= 0 && Ai < N ? int(W.body(fsim::BodyId(Ai)).is_down()) : -1));
		if (Left < 0.f) return Drop(bLook ? TEXT("he breaks free") : TEXT("let go"));
		// Re-line, as one unit (contact step 2): the pair turns with the sim's link line, turn-limited; the victim keeps
		// his angle to it from the grip; the attacker where the recording has him from the victim as drawn.
		AFootballPlayerVisual::FPairUnit& U = VVis->Unit;
		const float Dt = FMath::Max(float(FApp::GetDeltaTime()), 0.f);
		if (!U.bOn)
		{
			float Y = 0.f;
			if (!LinkYaw(VVis, AVis, Y)) Y = VVis->PairVictimYaw();
			U.bOn = true;
			U.Yaw = Y;
			U.RelYaw = FRotator::NormalizeAxis(VVis->PairVictimYaw() - Y);
			U.VWarp = FVector::ZeroVector;
			U.AWarp = PairGapNow(VVis, AVis, VVis->PairOffset(), VVis->PairOffsetYaw(), VVis->PairVictimYaw()).Gap;
		}
		float SimYaw = U.Yaw;
		LinkYaw(VVis, AVis, SimYaw);
		U.Yaw = FRotator::NormalizeAxis(U.Yaw + FMath::Clamp(FRotator::NormalizeAxis(SimYaw - U.Yaw), -PairTuning::UnitTurnDegPerS * Dt, PairTuning::UnitTurnDegPerS * Dt));
		const float VictimYaw = FRotator::NormalizeAxis(U.Yaw + U.RelYaw);
		const FPairGap G = PairGapNow(VVis, AVis, VVis->PairOffset(), VVis->PairOffsetYaw(), VictimYaw);
		// The gap past the cap, shared: the victim slides back half of it, the attacker the rest.
		const FVector Over = G.Gap - G.Gap.GetClampedToMaxSize(PairTuning::MaxWarpCm);
		const FVector VWant = -Over * 0.5, AWant = G.Gap; // the attacker's, from the victim's sim spot
		const double Step = PairTuning::UnitCatchUpCmPerS * Dt;
		U.VWarp += (VWant - U.VWarp).GetClampedToMaxSize(Step);
		U.AWarp += (AWant - U.AWarp).GetClampedToMaxSize(Step);
		VVis->SetPairWarp(VVis->GetActorTransform().InverseTransformVector(U.VWarp), G.VictimTurn);
		// The attacker's slide is from the victim's drawn spot (his own slide included).
		AVis->SetPairWarp(AVis->GetActorTransform().InverseTransformVector(U.AWarp + U.VWarp), G.YawGap);
		// Re-pace: the clip's fall on the sim's.
		// (At the clip's fall and he's still up - a late fall: nearly hold there; just past it, the halves blend out.)
		// (The fall further off than the slowest pace covers - a long struggle: the hit at full pace, then held wrapped up
		// just past it until the fall is near enough to pace.)
		const float ToGo = VVis->PairFall() - VVis->PairTime();
		const float Need = ToGo / FMath::Max(Left, 1e-3f);
		const float Wrap = VVis->PairFall() - PairTuning::FallAfter + PairTuning::WrapAt;
		const float Rate = ToGo <= 0.f ? PairTuning::HoldRate
						 : Need >= PairTuning::MinRate ? FMath::Min(Need, PairTuning::MaxRate)
						 : VVis->PairTime() < Wrap ? 1.f : PairTuning::WrapRate;
		VVis->RetimePair(Rate);
		AVis->RetimePair(Rate);
		return;
	}
	if (bLook) UE_LOG(LogTemp, VeryVerbose, TEXT("Football pair: frame %llu %s held, down in %d ticks (%.2f s)%s%s"), uint64(GFrameCounter), *VVis->GetName(),
					  Fc->DownIn, Left, VVis->InPair() ? TEXT(" in pair") : TEXT(""), VVis->bEarlyPairDropped ? TEXT(" dropped") : TEXT(""));
	if (VVis->InPair() || VVis->bEarlyPairDropped || Left < 0.f) return;
	// Started at the grip however far off the fall is (Rob 2026-11-30: "they slow down and wander for a second then the
	// animation kicks in"): a long struggle holds the clip wrapped up just past the hit (re-pace above).
	// Who brings him down: of the men holding him now, the one the sim credits (the tackle, else the assist), else the
	// first holding him.
	int32 Ai = -1;
	for (fsim::BodyId T : {Fc->Stats.tackle_by, Fc->Stats.assist_by})
		if (Ai < 0 && T != fsim::kNoBody && int32(T) < N && Holding(W, C->carrier(), T)) Ai = int32(T);
	for (int32 j = 0; j < N && Ai < 0; ++j)
		if (W.body(fsim::BodyId(j)).side != V.side && Holding(W, C->carrier(), fsim::BodyId(j))) Ai = j;
	if (Ai < 0 || !Visuals[Ai] || !Visuals[Ai]->CanPair() || !VVis->CanPair() || W.body(fsim::BodyId(Ai)).is_down()) return;
	AFootballPlayerVisual* AVis = Visuals[Ai];
	const float VictimYaw = VVis->GripYaw(Ai);
	const FVector HitDir = HitDirection(VVis, AVis, Ai);
	FFootballPairFacts F = TackleFacts(V, W.body(fsim::BodyId(Ai)), VVis, AVis, VictimYaw, Fc->Stats, Fc->Move, Fc->Speed, HitDir);
	FVector Off;
	float OffYaw = 0.f;
	// (A look first: too far apart at the grip, try again next frame - the sim squares them up - without spending a pick.)
	// (The side he came from too far from where he stands now: the side he stands on.)
	const auto LinesUp = LinesUpFn(VVis, AVis, VictimYaw);
	auto Fits = [&](const FFootballPairFacts& Facts) { return FFootballPairPicker::Get().Pick(Facts, Off, OffYaw, false, LinesUp) != nullptr; };
	if (!Fits(F))
	{
		F.Direction = PairDirectionAt(VVis->GetActorLocation(), VictimYaw, AVis->GetActorLocation());
		if (!Fits(F)) return;
	}
	const FFootballContactPair* Row = FFootballPairPicker::Get().Pick(F, Off, OffYaw, true, LinesUp);
	if (!Row) return;
	UE_LOG(LogTemp, Log, TEXT("Football tackle facts at %llu: result %d dir %d (pile %d hits %d wraps %d arms %d) -> %s screen %.0f %.0f"), uint64(GFrameCounter), int32(F.Result), int32(F.Direction),
		   Fc->Stats.pile, Fc->Stats.big_hits, Fc->Stats.wraps, Fc->Stats.arm_tackles, *Row->Victim->GetName(), ScreenOf(VVis).X, ScreenOf(VVis).Y);
	// The lead: at pace 1 if the fall allows (GripLead at most, a little at least), then the pace that lands the fall.
	const float Lead = FMath::Clamp(Left - PairTuning::FallAfter, PairTuning::MinLead, FMath::Min(PairTuning::GripLead, Row->ContactTime));
	const float Need = (Lead + PairTuning::FallAfter) / Left;
	const float Rate = Need < PairTuning::MinRate ? 1.f : FMath::Min(Need, PairTuning::MaxRate);
	if (StartPair(VVis, AVis, *Row, Off, OffYaw, false, VictimYaw, Rate, Lead, Row->ContactTime + PairTuning::FallAfter, HitDir))
	{
		VVis->SetPairPartner(Ai);
		AVis->SetPairPartner(Vi);
		VVis->Unit.bOn = false; // the unit starts from the line-up next frame
	}
	else VVis->bEarlyPairDropped = true; // too far apart now: the fall pairs the old way
}

inline void Shoves(const fsim::World& W, const TArray<TObjectPtr<AFootballPlayerVisual>>& Visuals, int32 NumBodies,
				   const fsim::ContactSystem* C = nullptr, const FFootballDownForecast* Fc = nullptr, float TimeScale = 1.f)
{
	const int32 N = FMath::Min(NumBodies, FMath::Min(Visuals.Num(), int32(W.bodies().size())));
	FFootballPairPicker& Picker = FFootballPairPicker::Get();
	// The carrier's facing as each grip on him formed (before the sim squares him up to the man holding him).
	if (C && int32(C->carrier()) < N && Visuals[int32(C->carrier())])
	{
		AFootballPlayerVisual* CV = Visuals[int32(C->carrier())];
		const fsim::BodyId Cid = C->carrier();
		bool bLinked = false;
		for (const fsim::Link& L : W.links())
		{
			if (L.a != Cid && L.b != Cid) continue;
			bLinked = true;
			const fsim::BodyId By = L.a == Cid ? L.b : L.a;
			CV->NoteGrip(int32(By), FootballField::ToUE(W.body(By).vel));
		}
		if (!bLinked && !W.body(Cid).is_down()) CV->ClearGrip();
		// Everyone holding him rides his carry through the hit and the fall (rulebook 18), until he's limp on the ground
		// or up and free (PlayerVisual lets go then).
		for (int32 j = 0; j < N; ++j)
			if (j != int32(Cid) && Visuals[j] && !Visuals[j]->InPair() && Holding(W, Cid, fsim::BodyId(j))) Visuals[j]->SetSlideLeader(CV);
	}
	EarlyPairs(W, Visuals, N, C, Fc, TimeScale);
	// (Review logs) how close the two chests are drawn through a pair (the recordings touch at about 0.3-0.5 m).
	for (int32 i = 0; i < N; ++i)
	{
		const int32 j = Visuals[i] ? Visuals[i]->PairWith() : -1;
		if (j <= i || j >= N || !Visuals[j] || Visuals[j]->PairWith() != i) continue;
		const FVector Ci = Visuals[i]->GetBodyMesh()->GetBoneLocation(TEXT("spine_04"));
		const FVector Cj = Visuals[j]->GetBodyMesh()->GetBoneLocation(TEXT("spine_04"));
		UE_LOG(LogTemp, Verbose, TEXT("Football pair chests: frame %llu %s %s clip %.2f gap %.0f cm"), uint64(GFrameCounter), *Visuals[i]->GetName(),
			   *Visuals[j]->GetName(), Visuals[i]->PairTime(), (Ci - Cj).Size());
	}
	for (int32 i = 0; i < N; ++i)
	{
		uint8 Role = 0;
		if (!Visuals[i] || !Visuals[i]->TakeJustFell(&Role)) continue;
		if (Role == 2) continue; // a tackler going down: his half comes with the carrier's
		const fsim::Body& V = W.body(fsim::BodyId(i));
		int32 By = -1;
		if (Role == 1)
		{
			if (!C) continue;
			// Already in a pair started at the grip: the fall's here, the rest at the usual pace.
			if (Visuals[i]->InEarlyPair())
			{
				const int32 Ai = Visuals[i]->PairWith();
				const float FallRate = FMath::Clamp(Visuals[i]->CarrySpeed() / PairTuning::ClipRunCm, PairTuning::AtFallRate, PairTuning::FastFallRate);
				Visuals[i]->PairFell(FallRate);
				if (Ai >= 0 && Ai < N && Visuals[Ai] && Visuals[Ai]->PairWith() == i)
				{
					Visuals[Ai]->PairFell(FallRate);
					Visuals[Ai]->PairPartnerDown(); // he stays down with him
				}
				UE_LOG(LogTemp, Verbose, TEXT("Football pair: frame %llu %s down, clip at %.2f, %.0f cm/s, pace %.2f"), uint64(GFrameCounter),
					   *Visuals[i]->GetName(), Visuals[i]->PairTime(), Visuals[i]->CarrySpeed(), FallRate);
				continue;
			}
			if (Visuals[i]->InPair()) continue;
			// The carrier: who the sim credits with the tackle, else the nearest man holding him.
			const fsim::BodyId T = C->stats().tackle_by;
			if (T != fsim::kNoBody && int32(T) < N) By = int32(T);
			double Best = 2.0;
			for (int32 j = 0; By < 0 && j < N; ++j)
			{
				const fsim::Body& O = W.body(fsim::BodyId(j));
				if (O.side == V.side) continue;
				bool bHolding = false;
				for (const fsim::Link& L : W.links()) bHolding = bHolding || (L.a == O.id && L.b == V.id) || (L.b == O.id && L.a == V.id);
				const double D = fsim::length(O.pos - V.pos);
				if (bHolding && D < Best)
				{
					Best = D;
					By = j;
				}
			}
			if (By < 0 || !Visuals[By] || Visuals[By]->IsRagdolled() || Visuals[By]->InPair()) continue;
			const fsim::Body& A = W.body(fsim::BodyId(By));
			const float VictimYaw = Visuals[i]->GripYaw(By);
			const FVector HitDir = HitDirection(Visuals[i], Visuals[By], By);
			FFootballPairFacts F = TackleFacts(V, A, Visuals[i], Visuals[By], VictimYaw, C->stats(), C->move(), float(fsim::length(V.vel)), HitDir);
			FVector Off;
			float OffYaw = 0.f;
			bool bStarted = false;
			const auto LinesUp = LinesUpFn(Visuals[i], Visuals[By], VictimYaw);
			if (const FFootballContactPair* Row = Picker.Pick(F, Off, OffYaw, true, LinesUp))
				bStarted = StartPair(Visuals[i], Visuals[By], *Row, Off, OffYaw, false, VictimYaw, 1.2f, 0.3f, 0.f, HitDir);
			if (!bStarted)
			{
				// The side he came from too far from where he stands: the side he stands on.
				F.Direction = PairDirectionAt(Visuals[i]->GetActorLocation(), VictimYaw, Visuals[By]->GetActorLocation());
				if (const FFootballContactPair* Row = Picker.Pick(F, Off, OffYaw, true, LinesUp))
					bStarted = StartPair(Visuals[i], Visuals[By], *Row, Off, OffYaw, false, VictimYaw, 1.2f, 0.3f, 0.f, HitDir);
			}
			if (bStarted) UE_LOG(LogTemp, Log, TEXT("Football tackle facts at %llu: late, result %d -> %s screen %.0f %.0f"), uint64(GFrameCounter), int32(F.Result), *Visuals[i]->ActClipName(), ScreenOf(Visuals[i]).X, ScreenOf(Visuals[i]).Y);
			if (bStarted) Visuals[By]->PairPartnerDown(); // he stays down with him
			continue;
		}
		// Anyone else knocked down: the nearest opponent on his feet within 1.8 m shoved him.
		double Best = 1.8;
		for (int32 j = 0; j < N; ++j)
		{
			const fsim::Body& O = W.body(fsim::BodyId(j));
			if (O.side == V.side || O.is_down()) continue;
			const double D = fsim::length(O.pos - V.pos);
			if (D < Best)
			{
				Best = D;
				By = j;
			}
		}
		if (By < 0 || !Visuals[By]) continue;
		const fsim::Body& A = W.body(fsim::BodyId(By));
		bool bPaired = false;
		if (!Visuals[By]->InPair() && !Visuals[By]->IsRagdolled())
		{
			FFootballPairFacts F;
			F.Kind = EFootballPairKind::Shove;
			F.Direction = PairDirection(V, A);
			F.Speed = float(fsim::length(V.vel));
			FVector Off;
			float OffYaw = 0.f;
			if (const FFootballContactPair* Row = Picker.Pick(F, Off, OffYaw))
				bPaired = StartPair(Visuals[i], Visuals[By], *Row, Off, OffYaw, fsim::length(A.vel) * 100.0 > PairTuning::ShoverRunning,
									float(Visuals[i]->GetActorRotation().Yaw));
		}
		if (!bPaired) Visuals[By]->PlayShove(FootballField::ToUE(V.pos - A.pos)); // today's unpaired shove
	}
}
} // namespace FootballMoveCue
