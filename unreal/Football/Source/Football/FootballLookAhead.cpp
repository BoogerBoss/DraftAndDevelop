#include "FootballLookAhead.h"

#include "FootballField.h"
#include "footballsim/kickplay.h"

using namespace FootballField;

namespace
{
const fsim::ContactSystem* ContactOf(const fsim::PassPlay& P) { return P.contact(); }
const fsim::ContactSystem* ContactOf(const fsim::KickPlay& K) { return K.contact(); }
const fsim::ContactSystem* ContactOf(const fsim::TackleDrill& D) { return &D.contact(); }
// Passes only: the ball in the air, and who has it once it's caught (kicks and the drill: never).
bool BallInAir(const fsim::PassPlay& P) { return P.phase() == fsim::PlayPhase::BallInAir; }
int32 CaughtBy(const fsim::PassPlay& P) { return P.phase() == fsim::PlayPhase::AfterCatch ? int32(P.carrier()) : -1; }
template <class T> bool BallInAir(const T&) { return false; }
template <class T> int32 CaughtBy(const T&) { return -1; }
} // namespace

void FFootballLookAhead::RecordTick(const fsim::World& W, int32 NumBodies)
{
	const int32 N = FMath::Min(NumBodies, MaxBodies);
	FSample* Row = History[Head];
	for (int32 i = 0; i < N && i < int32(W.bodies().size()); ++i)
	{
		const fsim::Body& B = W.body(fsim::BodyId(i));
		Row[i].Location = ToUE(B.pos);
		Row[i].Yaw = YawOf(B.facing);
	}
	Head = (Head + 1) % HistoryTicks;
	Count = FMath::Min(Count + 1, HistoryTicks);
}

template <class PlayT, class StepFn>
void FFootballLookAhead::PredictImpl(const PlayT& Play, StepFn&& Step, int32 NumBodies)
{
	const int32 N = FMath::Min(NumBodies, MaxBodies);
	auto Ahead = Play.clone();
	auto Take = [&](int32 Slot) {
		const fsim::World& W = Ahead->world();
		for (int32 i = 0; i < N && i < int32(W.bodies().size()); ++i)
		{
			const fsim::Body& B = W.body(fsim::BodyId(i));
			Future[i].At[Slot].Location = ToUE(B.pos);
			Future[i].At[Slot].Yaw = YawOf(B.facing);
			Future[i].EndVelocity = ToUE(B.vel);
			Future[i].bValid = true;
		}
	};
	Take(0);
	// The carrier held now (a grip on him): run on to see whether and when he goes down.
	Forecast = FFootballDownForecast();
	const fsim::ContactSystem* C0 = ContactOf(Play);
	if (C0 && !C0->over())
	{
		const fsim::BodyId Car = C0->carrier();
		for (const fsim::Link& L : Play.world().links())
			if ((L.a == Car || L.b == Car) && Play.world().body(L.a).side != Play.world().body(L.b).side) Forecast.bValid = true;
		Forecast.Carrier = int32(Car);
	}
	Catch = FFootballCatchForecast();
	Catch.bValid = BallInAir(Play);
	bool bLanded = false;   // the copy's ball came down uncaught
	int32 Slot = 0;
	int32 Ticks = Forecast.bValid ? FMath::Max(AheadTicks, ForecastTicks) : AheadTicks;
	if (Catch.bValid) Ticks = FMath::Max(Ticks, CatchTicks);
	for (int32 t = 1; t <= Ticks; ++t)
	{
		if (!Ahead->over()) Step(*Ahead);
		if (t <= AheadTicks && t % 6 == 0) Take(++Slot);
		if (Forecast.bValid && Forecast.DownIn < 0)
		{
			const fsim::ContactSystem* C = ContactOf(*Ahead);
			if (C && C->down())
			{
				Forecast.DownIn = t;
				Forecast.Stats = C->stats();
				Forecast.Move = C->move();
				Forecast.Speed = float(fsim::length(Ahead->world().body(C->carrier()).vel));
			}
		}
		if (Catch.bValid && Catch.CatchIn < 0 && !bLanded)
		{
			const int32 By = CaughtBy(*Ahead);
			if (By >= 0) { Catch.Catcher = By; Catch.CatchIn = t; }
			else if (!BallInAir(*Ahead)) bLanded = true;
		}
		const bool bCatchSeen = !Catch.bValid || Catch.CatchIn >= 0 || bLanded || t >= CatchTicks;
		if (t >= AheadTicks && bCatchSeen && (!Forecast.bValid || Forecast.DownIn >= 0 || Ahead->over())) break;
	}
}

void FFootballLookAhead::Predict(const fsim::PassPlay& Play, const fsim::Input* Held, int32 NumBodies, const fsim::Input* HeldDefence)
{
	const fsim::Input In = Held ? *Held : fsim::Input{};
	const fsim::Input Def = HeldDefence ? *HeldDefence : fsim::Input{};
	const bool bHuman = Held != nullptr;
	const bool bDef = HeldDefence != nullptr;
	PredictImpl(Play, [&](fsim::PassPlay& P) { P.step(bHuman ? &In : nullptr, bDef ? &Def : nullptr); }, NumBodies);
}

void FFootballLookAhead::Predict(const fsim::KickPlay& Kick, int32 NumBodies)
{
	PredictImpl(Kick, [](fsim::KickPlay& K) { K.step(); }, NumBodies);
}

void FFootballLookAhead::Predict(const fsim::TackleDrill& Drill, const fsim::Input* Held, int32 NumBodies)
{
	const fsim::Input In = Held ? *Held : fsim::Input{};
	const bool bHuman = Held != nullptr;
	PredictImpl(Drill, [&](fsim::TackleDrill& D) { D.step(bHuman ? &In : nullptr); }, NumBodies);
}

bool FFootballLookAhead::Trajectory(int32 Body, const FVector& NowLocation, float NowYaw, FTransformTrajectory& Out) const
{
	if (Body < 0 || Body >= MaxBodies || !Future[Body].bValid) return false;
	Out.Samples.Reset();
	auto Add = [&](float Time, const FVector& Loc, float Yaw) {
		FTransformTrajectorySample S;
		S.TimeInSeconds = Time;
		S.Position = FVector(Loc.X, Loc.Y, NowLocation.Z);
		S.Facing = FQuat(FRotator(0.f, Yaw, 0.f));
		Out.Samples.Add(S);
	};
	// The past: every 0.1 s back to 1 s (as far as recorded), shifted so the newest matches what's shown now.
	const int32 Newest = (Head + HistoryTicks - 1) % HistoryTicks;
	const FVector Shift = Count > 0 ? NowLocation - History[Newest][Body].Location : FVector::ZeroVector;
	for (int32 k = 10; k >= 1; --k)
	{
		const int32 Back = k * 6;
		if (Back >= Count) continue;
		const FSample& S = History[(Head + HistoryTicks - 1 - Back) % HistoryTicks][Body];
		Add(-SampleStep * float(k), S.Location + Shift, S.Yaw);
	}
	Add(0.f, NowLocation, NowYaw);
	// The future: the run-ahead copy, from where the body is shown now; past 0.6 s, its last velocity.
	const FBodyFuture& F = Future[Body];
	const FVector Base = NowLocation - F.At[0].Location;
	constexpr int32 Slots = AheadTicks / 6;
	for (int32 k = 1; k <= 10; ++k)
	{
		if (k <= Slots)
		{
			Add(SampleStep * float(k), F.At[k].Location + Base, F.At[k].Yaw);
		}
		else
		{
			const float Extra = SampleStep * float(k - Slots);
			Add(SampleStep * float(k), F.At[Slots].Location + Base + F.EndVelocity * Extra, F.At[Slots].Yaw);
		}
	}
	return true;
}
