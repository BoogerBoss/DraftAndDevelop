#pragma once

#include "CoreMinimal.h"
#include "Animation/TrajectoryTypes.h"

#include "footballsim/kickplay.h"
#include "footballsim/passplay.h"
#include "footballsim/tackledrill.h"

// Animation step 2 (docs/handoffs/animation-step1-plan.md, option B): each body's path for motion matching. The last
// second comes from what the sim did; the next second from a copy of the play run ahead (PassPlay::clone / KickPlay::
// clone) with the human's stick held as it is now. The copy is thrown away: nothing goes back into the sim, and what
// is shown stays live (no delay). A wrong guess (a new stick input, a juke) is corrected on the next look-ahead.
// Paired contact's timing (animation-review.md, "Starting at the grip"): while the carrier is held, the same copy is
// run on (up to ForecastTicks) to see whether and when the sim puts him down, and the facts as he goes. Presentation
// only, like the paths.
struct FFootballDownForecast
{
	bool bValid = false;   // the carrier is held now and this was looked at this frame
	int32 Carrier = -1;
	int32 DownIn = -1;     // sim ticks until he's down; -1: not within the look (he breaks free, or later)
	fsim::ContactStats Stats; // as he goes down
	fsim::CarrierMove Move = fsim::CarrierMove::None;
	float Speed = 0.f;     // m/s as he goes down
};

// A pass in the air (Rob 2026-12-08, the catch clip): who catches it and when, from the same copy run on. Presentation
// only: the catcher's hands go up to meet it.
struct FFootballCatchForecast
{
	bool bValid = false;   // the ball is in the air now and this was looked at this frame
	int32 Catcher = -1;    // the body that catches it (a receiver, or a defender picking it off); -1: nobody within the look
	int32 CatchIn = -1;    // sim ticks until he has it
};

class FFootballLookAhead
{
public:
	static constexpr int32 MaxBodies = 22;
	static constexpr int32 HistoryTicks = 60;    // 1 s of the past
	static constexpr int32 AheadTicks = 36;      // 0.6 s run ahead; to 1 s by the last velocity
	static constexpr float SampleStep = 0.1f;    // trajectory samples every 0.1 s, -1 s .. +1 s
	static constexpr int32 ForecastTicks = 90;   // the carrier held: run on to 1.5 s to see him go down
	static constexpr int32 CatchTicks = 40;      // a pass in the air: run on to 0.67 s to see it caught

	void Reset()
	{
		Count = 0;
		Head = 0;
		for (FBodyFuture& F : Future) F = FBodyFuture();
		Forecast = FFootballDownForecast();
		Catch = FFootballCatchForecast();
	}
	// The carrier's fall as last looked ahead (bValid false: not held, or no look-ahead this frame).
	const FFootballDownForecast& Down() const { return Forecast; }
	// The pass in the air as last looked ahead.
	const FFootballCatchForecast& CatchAhead() const { return Catch; }

	// After each sim tick: where every body is now (UE units: cm, yaw in degrees).
	void RecordTick(const fsim::World& W, int32 NumBodies);

	// The look-ahead from this play (a copy is made and run AheadTicks; Held: the human's input, nullptr for AI;
	// HeldDefence: the user defender's, held the same way).
	void Predict(const fsim::PassPlay& Play, const fsim::Input* Held, int32 NumBodies, const fsim::Input* HeldDefence = nullptr);
	void Predict(const fsim::KickPlay& Kick, int32 NumBodies);
	void Predict(const fsim::TackleDrill& Drill, const fsim::Input* Held, int32 NumBodies); // the tackle drill: the forecast is what it uses

	// Body i's path, -1 s .. +1 s, around Now (the shown location and yaw). World space, the actor's (feet, yaw).
	bool Trajectory(int32 Body, const FVector& NowLocation, float NowYaw, FTransformTrajectory& Out) const;

private:
	struct FSample
	{
		FVector Location = FVector::ZeroVector;
		float Yaw = 0.f;
	};
	struct FBodyFuture
	{
		bool bValid = false;
		FSample At[AheadTicks / 6 + 1]; // every 0.1 s from the prediction's start: 0, 0.1 ... 0.6 s
		FVector EndVelocity = FVector::ZeroVector; // cm/s at the end of the run ahead
	};
	template <class PlayT, class StepFn>
	void PredictImpl(const PlayT& Play, StepFn&& Step, int32 NumBodies);

	FSample History[HistoryTicks][MaxBodies];
	int32 Count = 0, Head = 0;
	FBodyFuture Future[MaxBodies];
	FFootballDownForecast Forecast;
	FFootballCatchForecast Catch;
};
