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
	Visuals[Carrier]->ShowMove(uint8(C->move()), float(C->move_progress()), C->move_side(), ToTackler, DeltaSeconds);
}
} // namespace FootballMoveCue
