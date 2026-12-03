#pragma once

#include "CoreMinimal.h"

#include "FootballField.h"
#include "FootballPlayerVisual.h"
#include "FootballQbClips.h"
#include "FootballQbMocap.h"
#include "FootballQbRokoko.h"
#include "footballsim/passplay.h"

// The throw clip's release and length: the one in play (FootballQbThrow).
inline float QbRelease()
{
	const EFootballQbThrow T = FootballQbThrow();
	return T == EFootballQbThrow::Rokoko ? QbRokokoThrowRelease : T == EFootballQbThrow::Mixamo ? QbMocapThrowRelease : QbThrowRelease;
}
inline float QbLength()
{
	const EFootballQbThrow T = FootballQbThrow();
	return T == EFootballQbThrow::Rokoko ? QbRokokoThrowLength : T == EFootballQbThrow::Mixamo ? QbMocapThrowLength : QbThrowLength;
}
// Drop i's clip data: the Rokoko one in its place (FootballRokokoDrops), else QbDrops'.
inline const FFootballQbDrop& QbDropAt(int32 i)
{
	if (FootballRokokoDrops())
		for (int32 k = 0; k < UE_ARRAY_COUNT(QbRokokoDropAt); ++k)
			if (QbRokokoDropAt[k] == i) return QbRokokoDrops[k];
	return QbDrops[i];
}

// The ball leaving a hand (a throw, a pitch): the sim lets it go from the body's centre (at release height), the drawn
// ball is in the drawn hand. It starts from the hand and eases onto the sim's flight over Time.
struct FFootballBallHandOff
{
	static constexpr float Time = 0.15f;
	void Held(const FVector& At)
	{
		bHeld = true;
		LastHeld = At;
		Left = 0.f;
	}
	FVector Free(const FVector& At, bool bInFlight, float Dt)
	{
		if (bHeld && bInFlight)
		{
			Offset = LastHeld - At;
			Left = Time;
		}
		bHeld = false;
		if (Left <= 0.f) return At;
		Left = FMath::Max(0.f, Left - Dt);
		return At + Offset * FMath::SmoothStep(0.f, 1.f, Left / Time);
	}

private:
	FVector Offset = FVector::ZeroVector, LastHeld = FVector::ZeroVector;
	float Left = 0.f;
	bool bHeld = false;
};

// The quarterback's drop and throw (hand keyed: art/qb/make_qb_anims.py; docs/handoffs/animation-review.md "QB drops and
// the throw"). Presentation only: it reads the play and tells the QB's visual which clip to show, and where in it.
// - The drop: from the snap, the drop for this snap (under centre 3 / 5 / 7 steps, from the gun 1 / 3 / 5, by the
//   concept's quick / rhythm / deep drop), at the clip time where the clip has gone as far back as the sim has taken him,
//   so his planted feet stay planted however the sim paces him. Once he's as deep as the clip goes, it plays on at its
//   own pace (the plant and the gather), ending in the set.
// - Set in the pocket with the ball: the throw's first frame (sideways on, the ball up by his ear). After the drop he
//   keeps it while the sim drifts him on back (the line driven back: he's still in his drop, not running) or hitches
//   him up, stepping in it (QB_Shuffle, a step for every 0.22 m he's carried, so his feet don't slide), and when he
//   stands still again later.
// - The throw: from the sim's decision, paced so the clip's release lands on the tick the sim lets the ball go, then the
//   follow-through at its own pace. On the move (running, over 1.5 m/s at the decision) from the waist up only. The drawn body
//   turns to where his eyes went (the sim turns them to the receiver as he starts the motion). After a set throw he stays
//   squared where it left him while he stands, and the follow-through fades into his stance (no snap).
// Not on runs, play-action and concepts with their own timing (screens, the bubble: their drops aren't keyed), nor once
// he leaves the drop (sideways or forward: a scramble, a slide in the pocket): the running animation plays then.
class FFootballQbAnim
{
public:
	static constexpr float SetSpeed = 0.8f;     // m/s: under this, set in the pocket
	static constexpr float UpperSpeed = 1.5f;   // m/s: a throw on the move, from the waist up
	static constexpr float LeaveSide = 1.2f;    // m sideways from where the drop started: he's left it
	static constexpr float LeaveForward = 0.5f; // m back up toward the line from his deepest: he's left it
	static constexpr float DriftSpeed = 4.5f;   // m/s: easing back slower than this past his drop (the sim overshoots its set spot
	                                            // at speed, and the rush pushes him deeper), he plays its plant and holds its set
	static constexpr float DriftSide = 1.0f;    // m/s: ... and sideways slower than this
	static constexpr float DriftDeep = 2.5f;    // m: ... and no deeper than this past the drop
	static constexpr float HitchUp = 1.5f;      // m: set, he may step up this far from his deepest (the sim's hitch: a yard a read)
	static constexpr float HitchSpeed = 2.0f;   // m/s: ... this fast
	static constexpr float OverDrop = 0.15f;    // m past the drop's depth: from the drop's plant into the set's shuffle
	static constexpr float MaxTurn = 70.f;      // degrees the drawn body may turn to the target on the move (from his run)
	static constexpr float MaxAim = 110.f;      // degrees from downfield a set throw may aim

	void Reset() { *this = FFootballQbAnim(); }

	// Each drawn frame of a live pass play (SimDt: sim seconds this frame; fast-forward scales it).
	void Tick(const fsim::PassPlay& Play, AFootballPlayerVisual* V, float SimDt)
	{
		if (!V || Play.setup().run >= 0) return; // not on designed runs
		const fsim::Body& B = Play.world().body(Play.qb());
		const float Speed = float(fsim::length(B.vel));
		if (!bStarted)
		{
			bStarted = true;
			Start = B.pos;
			const fsim::PassConcept& C = Play.pass_concept();
			Drop = (C.fake > 0 || C.set_time > 0) ? -1 : (Play.under_center() ? QbDropUc : QbDropGun) + int32(C.drop);
			State = Drop >= 0 ? EState::Drop : EState::Free;
			UE_LOG(LogTemp, Verbose, TEXT("Football QB: snap, %s"), Drop >= 0 ? QbDropAt(Drop).Name : TEXT("no drop clip"));
		}

		// The throw wins over everything: from the decision to the end of the follow-through.
		if (Play.throwing() && State != EState::Throw)
		{
			UE_LOG(LogTemp, Verbose, TEXT("Football QB: throw, ball out in %d ticks, %s, %.1f m/s"), Play.release_ticks(), Speed > UpperSpeed ? TEXT("upper body") : TEXT("full body"), Speed);
			State = EState::Throw;
			ThrowTicks = FMath::Max(1, Play.release_ticks());
			ThrowT = 0.f;
			bThrowUpper = Speed > UpperSpeed && State == EState::Free; // in his drop or set, the whole body throws
			AimYaw = WantYaw = bThrowUpper ? float(V->GetActorRotation().Yaw) : DownfieldYaw();
		}
		if (State == EState::Throw)
		{
			if (Play.throwing())
			{
				// Paced to the release: the sim's windup (ThrowTicks) covers the clip's QbRelease().
				const float Rate = QbRelease() / (float(ThrowTicks) * float(fsim::kTickDt));
				const float Left = float(Play.release_ticks()) * float(fsim::kTickDt) * Rate;
				ThrowT = FMath::Clamp(ThrowT + SimDt * Rate, QbRelease() - Left - 0.03f, QbRelease() - Left);
				// Squared up to where he's looking (his eyes went to the target with the windup): set, from downfield
				// (the clip is keyed throwing straight ahead); on the move, from the way he's running.
				const FVector To = FootballField::ToUE(Play.eye_spot()) - V->GetActorLocation();
				const float From = bThrowUpper ? float(V->GetActorRotation().Yaw) : DownfieldYaw();
				const float Limit = bThrowUpper ? MaxTurn : MaxAim;
				WantYaw = From + FMath::Clamp(FRotator::NormalizeAxis(float(To.Rotation().Yaw) - From), -Limit, Limit);
			}
			else ThrowT = FMath::Max(ThrowT, QbRelease()) + SimDt;
			// After the release he comes back round: on the move to his run, set to downfield.
			const float Goal = ThrowT < QbRelease() + 0.2f ? WantYaw : (bThrowUpper ? float(V->GetActorRotation().Yaw) : DownfieldYaw());
			AimYaw += FRotator::NormalizeAxis(Goal - AimYaw) * FMath::Min(1.f, SimDt * 10.f);
			const float Turn = FRotator::NormalizeAxis(AimYaw - float(V->GetActorRotation().Yaw));
			if (ThrowT >= QbLength() || (!Play.throwing() && Play.phase() == fsim::PlayPhase::Dropback))
			{
				State = EState::Free; // done (or the windup was cut short: a sack, a fumble)
				bThrown = !bThrowUpper;
				HoldYaw = AimYaw;
				return;
			}
			V->ShowQb(AFootballPlayerVisual::QbClipThrow, ThrowT, bThrowUpper, Turn, 0.1f);
			return;
		}
		// After a set throw, standing: the drawn body stays squared where the throw left it (the sim's facing is still the
		// way he last moved, often back toward his own goal) until he moves off.
		if (bThrown && State == EState::Free)
		{
			if (Speed < UpperSpeed) V->HoldQbTurn(FRotator::NormalizeAxis(HoldYaw - float(V->GetActorRotation().Yaw)));
			else bThrown = false;
		}
		if (Play.phase() != fsim::PlayPhase::Dropback || Play.ball().holder != Play.qb())
		{
			// Before the shotgun snap reaches him he still takes his drop's first frame (hands up for it).
			if (!(State == EState::Drop && Play.phase() == fsim::PlayPhase::Dropback && Back(B) < 0.1f)) return;
		}

		if (State == EState::Drop)
		{
			const FFootballQbDrop& D = QbDropAt(Drop);
			const float Now = Back(B);
			Deepest = FMath::Max(Deepest, Now);
			// (the clip carries him back as fast as the sim does; past its depth he may only drift)
			if (FMath::Abs(float(B.pos.y - Start.y)) > LeaveSide || Now < Deepest - LeaveForward || (Now > D.Distance && !Drifting(B, Now - D.Distance)))
			{
				UE_LOG(LogTemp, Verbose, TEXT("Football QB: left the drop at %.1f m back (%.1f m sideways, moving %.1f back %.1f across)"), Now, float(B.pos.y - Start.y), -float(B.vel.x), float(B.vel.y));
				State = EState::Free;
				return;
			}
			if (!bDeep)
			{
				DropT = ClipTimeAt(D, Deepest);
				if (Deepest >= D.Distance - 0.05f) bDeep = true;
			}
			else DropT += SimDt;
			// The clip's plant is keyed standing where its drop ends; the sim carries him on (it reaches the set spot at
			// speed and overshoots, the rush pushes him deeper): past OverDrop, he shuffles back instead of gliding.
			if (DropT >= D.Length || (bDeep && Now - D.Distance > OverDrop))
			{
				State = EState::Set;
				ShuffleS = SetTop = 0.f;
				LastBack = Now;
				UE_LOG(LogTemp, Verbose, TEXT("Football QB: set, %.1f m back, %.2f s into the drop's %.2f"), Now, DropT, D.Length);
			}
			else
			{
				V->ShowQb(Drop, DropT, false, Downfield(V), 0.12f);
				return;
			}
		}
		if (State == EState::Set)
		{
			// Out of the drop: set, held while he drifts back or hitches up a yard to his next read; anything more and he's
			// left it.
			const float Now = Back(B);
			Deepest = FMath::Max(Deepest, Now);
			SetTop = FMath::Max(SetTop, Speed);
			if (FMath::Abs(float(B.pos.y - Start.y)) > LeaveSide || Now < Deepest - HitchUp || !Drifting(B, Now - QbDropAt(Drop).Distance, HitchSpeed))
			{
				UE_LOG(LogTemp, Verbose, TEXT("Football QB: left the set at %.1f m back (%.1f m sideways, %.1f m/s; up to %.1f m/s set)"), Now, float(B.pos.y - Start.y), Speed, SetTop);
				State = EState::Free;
			}
			else
			{
				V->ShowQb(AFootballPlayerVisual::QbClipShuffle, ShuffleTime(Now, Speed, SimDt), false, Downfield(V), 0.25f);
				return;
			}
		}
		if (State == EState::Free)
		{
			// Settled again after moving in the pocket: standing tall, sideways on, the ball up (shuffling as he eases).
			const float Now = Back(B);
			if (Speed < SetSpeed && Play.ball().holder == Play.qb())
			{
				if (!bFreeSet) { ShuffleS = 0.f; LastBack = Now; }
				bFreeSet = true;
				V->ShowQb(AFootballPlayerVisual::QbClipShuffle, ShuffleTime(Now, Speed, SimDt), false, Downfield(V), 0.25f);
			}
			else bFreeSet = false;
		}
	}

private:
	enum class EState : uint8 { Drop, Set, Free, Throw };

	float Back(const fsim::Body& B) const { return float(Start.x - B.pos.x); } // m back from where he took the snap

	// Still in his drop: standing or easing straight back (not running, not sliding sideways, not stepping up faster than Up).
	static bool Drifting(const fsim::Body& B, float PastDrop, float Up = 0.5f)
	{
		return PastDrop < DriftDeep && float(fsim::length(B.vel)) < DriftSpeed && FMath::Abs(float(B.vel.y)) < DriftSide && float(B.vel.x) < Up;
	}

	// The clips are keyed facing downfield (sim +x); the sim turns his body the way he moves (on a drop: back toward
	// his own goal), so the drawn body is turned from that facing back to downfield.
	float DownfieldYaw() const
	{
		const FVector D = FootballField::ToUE(Start + fsim::Vec2{fsim::Scalar(10), fsim::Scalar(0)}) - FootballField::ToUE(Start);
		return float(D.Rotation().Yaw);
	}
	float Downfield(const AFootballPlayerVisual* V) const { return FRotator::NormalizeAxis(DownfieldYaw() - float(V->GetActorRotation().Yaw)); }

	// The clip time at which the drop has gone Back m (its travel table, linear between samples).
	static float ClipTimeAt(const FFootballQbDrop& D, float Back)
	{
		const float Step = 1.f / 30.f;
		for (int32 k = 1; k < D.NumTravel; ++k)
			if (D.Travel[k] >= Back)
			{
				const float A = D.Travel[k - 1], Bk = D.Travel[k];
				const float U = Bk > A ? (Back - A) / (Bk - A) : 1.f;
				return (float(k - 1) + FMath::Clamp(U, 0.f, 1.f)) * Step;
			}
		// As deep as it goes: the first sample that got there.
		for (int32 k = 0; k < D.NumTravel; ++k)
			if (D.Travel[k] >= D.Distance - 0.001f) return float(k) * Step;
		return D.Length;
	}

	// The set's shuffle (QB_Shuffle) at the time for how far he's moved back (Now, m) since he set: a step for every
	// QbShuffleDistance / 2 he's carried, backwards when he steps up. Stopped with a foot in the air, it finishes the step.
	float ShuffleTime(float Now, float Speed, float SimDt)
	{
		const float Moved = Now - LastBack;
		LastBack = Now;
		ShuffleS += Moved;
		if (FMath::Abs(Moved) > 1e-4f) ShuffleDir = Moved > 0.f ? 1.f : -1.f;
		float Ph = FMath::Frac(ShuffleS / QbShuffleDistance);
		if (Speed < 0.3f)
			for (int32 k = 0; k < 4; k += 2)
				if (Ph > QbShuffleSwing[k] && Ph < QbShuffleSwing[k + 1])
				{
					const float To = ShuffleDir > 0.f ? QbShuffleSwing[k + 1] : QbShuffleSwing[k];
					const float Step = SimDt / QbShuffleLength;
					Ph = ShuffleDir > 0.f ? FMath::Min(To, Ph + Step) : FMath::Max(To, Ph - Step);
					ShuffleS = (FMath::FloorToFloat(ShuffleS / QbShuffleDistance) + Ph) * QbShuffleDistance;
				}
		return Ph * QbShuffleLength;
	}

	bool bStarted = false;
	EState State = EState::Free;
	fsim::Vec2 Start{};
	int32 Drop = -1;
	float Deepest = 0.f, DropT = 0.f;
	bool bDeep = false;
	int32 ThrowTicks = 1;
	float ThrowT = 0.f, AimYaw = 0.f, WantYaw = 0.f; // world yaws: where the drawn body throws
	bool bThrowUpper = false;
	float ShuffleS = 0.f, LastBack = 0.f, ShuffleDir = 1.f, SetTop = 0.f; // m moved back since he set; m back last frame
	bool bFreeSet = false;
	bool bThrown = false; // a set throw is done: he stays squared to it while he stands
	float HoldYaw = 0.f;
};
