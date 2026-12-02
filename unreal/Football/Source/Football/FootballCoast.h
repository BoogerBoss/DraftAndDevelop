#pragma once

#include "CoreMinimal.h"
#include "Animation/TrajectoryTypes.h"

#include "FootballPlayerVisual.h"
#include "footballsim/world.h"

// After the whistle (Rob 2026-11-26: "everyone stops at once and it is jarring"): the sim stops when the play is
// dead, but men on their feet don't. Each one still up carries on the way he was going and pulls up over a second or
// two (harder the faster he was going: Decel), turning to the ball as he slows. Presentation only, nothing goes back
// into the sim: the next snap places everyone where the sim says. Men on the ground, in a pair's clip, or holding the
// carrier stay put; two men locked in a block drift together. Men don't walk through each other (kept MinGap apart).
class FFootballCoast
{
public:
	static constexpr float Decel = 600.f;    // cm/s^2: his speed over this is the pull-up's length (s)
	static constexpr float MaxStop = 1.8f;   // s: the longest pull-up
	static constexpr float MinGap = 65.f;    // cm between two men
	static constexpr float TurnRate = 160.f; // deg/s: turning to the ball as he slows

	bool IsActive() const { return bActive; }
	void Stop() { bActive = false; }

	// Starts the pull-up from the last poses (W: the play's world, for who holds whom; Holder: the carrier, -1 none).
	template <class PoseAt>
	void Start(int32 InNum, PoseAt&& Pose, const TArray<TObjectPtr<AFootballPlayerVisual>>& Visuals, const fsim::World& W, int32 Holder)
	{
		Num = FMath::Min(InNum, MaxBodies);
		bActive = true;
		Time = 0.f;
		for (int32 i = 0; i < Num; ++i)
		{
			FMan& M = Men[i];
			const FFootballBodyPose& P = Pose(i);
			M = FMan();
			M.From = P.Location;
			M.Yaw = P.Yaw;
			M.V0 = FVector(P.Velocity.X, P.Velocity.Y, 0.f);
			const AFootballPlayerVisual* V = i < Visuals.Num() ? Visuals[i].Get() : nullptr;
			M.bMoves = P.Posture != uint8(fsim::Posture::Fallen) && V && !V->IsRagdolled() && !V->InPair();
		}
		// Linked men: holding the carrier, stay with him; locked in a block, drift together (their mean).
		for (const fsim::Link& L : W.links())
		{
			const int32 A = int32(L.a), B = int32(L.b);
			if (A >= Num || B >= Num) continue;
			if (A == Holder || B == Holder)
			{
				Men[A == Holder ? B : A].bMoves = Men[A == Holder ? B : A].bMoves && Men[Holder].bMoves;
				continue;
			}
			const FVector Mean = (Men[A].V0 + Men[B].V0) * 0.5f;
			Men[A].V0 = Mean;
			Men[B].V0 = Mean;
		}
		for (int32 i = 0; i < Num; ++i)
		{
			FMan& M = Men[i];
			if (!M.bMoves) M.V0 = FVector::ZeroVector;
			M.Stop = FMath::Min(M.V0.Size() / Decel, MaxStop);
		}
		int32 Moving = 0;
		float Far = 0.f;
		for (int32 i = 0; i < Num; ++i)
			if (Men[i].Stop > 0.05f)
			{
				++Moving;
				Far = FMath::Max(Far, Offset(Men[i], Men[i].Stop).Size());
			}
		UE_LOG(LogTemp, Verbose, TEXT("Football whistle: %d of %d still moving, pulling up over up to %.0f cm"), Moving, Num, Far);
	}

	// Advance (shown seconds, scaled for fast-forward); Ball: where to turn to.
	void Tick(float Dt, const FVector& Ball)
	{
		if (!bActive) return;
		Time += Dt;
		for (int32 i = 0; i < Num; ++i)
		{
			FMan& M = Men[i];
			if (!M.bMoves) continue;
			// Turn to the ball as he slows (the slower, the more).
			const float Slow = M.Stop > 0.f ? FMath::Clamp(Time / M.Stop, 0.f, 1.f) : 1.f;
			const FVector To = Ball - Where(i);
			if (To.SizeSquared2D() > 400.f * 400.f || Slow >= 1.f)
			{
				const float Want = float(To.Rotation().Yaw);
				const float Step = TurnRate * Dt * Slow * Slow;
				M.Yaw = M.Yaw + FMath::Clamp(FRotator::NormalizeAxis(Want - M.Yaw), -Step, Step);
			}
		}
		// Keep men apart (the movers give way).
		for (int32 i = 0; i < Num; ++i)
			for (int32 j = i + 1; j < Num; ++j)
			{
				if (!Men[i].bMoves && !Men[j].bMoves) continue;
				FVector D = Where(i) - Where(j);
				D.Z = 0.f;
				const float Dist = D.Size();
				if (Dist >= MinGap || Dist < 1.f) continue;
				const FVector Fix = D / Dist * (MinGap - Dist);
				const float Wi = Men[i].bMoves ? (Men[j].bMoves ? 0.5f : 1.f) : 0.f;
				Men[i].Push += Fix * Wi;
				Men[j].Push -= Fix * (1.f - Wi);
			}
	}

	// Body i's pose now (from the pose the sim left him in) and his path for motion matching (Path: from the look-ahead,
	// its future replaced by the pull-up and its past corrected for it).
	void Apply(int32 i, FFootballBodyPose& P, FTransformTrajectory* Path) const
	{
		if (!bActive || i >= Num || !Men[i].bMoves) return;
		const FMan& M = Men[i];
		P.Location = Where(i);
		P.Yaw = M.Yaw;
		P.Velocity = M.V0 * Speed(M, Time);
		P.Drive = FVector::ZeroVector;
		if (!Path) return;
		const FVector Off = Offset(M, Time);
		for (FTransformTrajectorySample& S : Path->Samples)
		{
			const float T = S.TimeInSeconds;
			if (T > 0.f)
			{
				S.Position = FVector(P.Location.X, P.Location.Y, S.Position.Z) + (Offset(M, Time + T) - Off);
				S.Facing = FQuat(FRotator(0.f, M.Yaw, 0.f));
			}
			else if (T < 0.f)
			{
				// (The look-ahead's past ends at the whistle and was shifted to here: within the pull-up, the pull-up's;
				// before it, back where it was.)
				if (-T <= Time) S.Position = FVector(P.Location.X, P.Location.Y, S.Position.Z) - (Off - Offset(M, Time + T));
				else S.Position -= Off + M.Push;
			}
		}
	}

	bool Moving(int32 i) const { return bActive && i >= 0 && i < Num && Men[i].bMoves; }

private:
	static constexpr int32 MaxBodies = 22;
	struct FMan
	{
		FVector From = FVector::ZeroVector, V0 = FVector::ZeroVector, Push = FVector::ZeroVector;
		float Yaw = 0.f, Stop = 0.f;
		bool bMoves = false;
	};
	// Easing off quickly at first, then jogging to a stop: speed (1 - t/Stop)^2, so a sprinter carries on about a third
	// of his speed x the pull-up (9 m/s: 1.5 s, 4.5 m).
	static float Speed(const FMan& M, float T)
	{
		if (M.Stop <= 0.f) return 0.f;
		const float R = FMath::Max(0.f, 1.f - T / M.Stop);
		return R * R;
	}
	static FVector Offset(const FMan& M, float T)
	{
		if (M.Stop <= 0.f) return FVector::ZeroVector;
		const float R = 1.f - FMath::Clamp(T, 0.f, M.Stop) / M.Stop;
		return M.V0 * (M.Stop / 3.f * (1.f - R * R * R));
	}
	FVector Where(int32 i) const { return Men[i].From + Offset(Men[i], Time) + Men[i].Push; }

	FMan Men[MaxBodies];
	int32 Num = 0;
	float Time = 0.f;
	bool bActive = false;
};
