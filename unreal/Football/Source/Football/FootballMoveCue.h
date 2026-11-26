#pragma once

#include "CoreMinimal.h"
#include "FootballField.h"
#include "FootballPlayerVisual.h"
#include "footballsim/contact.h"
#include "footballsim/world.h"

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
		if (Carrier != fsim::kNoBody && int32(Carrier) < N)
		{
			const fsim::Body& C = W.body(Carrier);
			if (B.id == Carrier) P.Role = 1;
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

// Step 3: a man knocked down (not the carrier or his tacklers) this frame: the nearest opponent on his feet within
// 1.8 m gets the two-hand shove at him (upper body).
inline void Shoves(const fsim::World& W, const TArray<TObjectPtr<AFootballPlayerVisual>>& Visuals, int32 NumBodies)
{
	const int32 N = FMath::Min(NumBodies, FMath::Min(Visuals.Num(), int32(W.bodies().size())));
	for (int32 i = 0; i < N; ++i)
	{
		if (!Visuals[i] || !Visuals[i]->TakeJustFell()) continue;
		const fsim::Body& V = W.body(fsim::BodyId(i));
		int32 By = -1;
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
		if (By >= 0 && Visuals[By]) Visuals[By]->PlayShove(FootballField::ToUE(V.pos - W.body(fsim::BodyId(By)).pos));
	}
}
} // namespace FootballMoveCue
