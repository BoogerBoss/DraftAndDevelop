#pragma once

#include "CoreMinimal.h"

class AActor;
class UWorld;
class UInstancedStaticMeshComponent;

// The crowd (stadium plan step 4): low-poly fans in the bowl's seats, each playing a clip from a baked vertex animation
// (art/stadium/crowd/make_fans.py, Scripts/make_crowd_assets.py: M_Fan), tinted by team, staggered, and reacting to the
// crowd's mood per side. Three near fans in the lower deck, a boxier far fan in the upper deck. -FootballOldCrowd: the
// box fans as before; -FootballCrowdSeat=<cm> seat spacing (default 55; 60k fans at about 30), -FootballCrowdFill=<0..1>
// (default 0.88), -FootballCrowdStill (no animation: every fan sits in its rest pose, for frame-time comparison).
namespace FootballCrowd
{
	// Moods, per side: the material's clips choose from these (see Scripts/make_crowd_assets.py).
	enum class EMood : int32 { Dismay = -1, Calm = 0, Into = 1, Wild = 2 };

	// The new crowd is on (the switch and the assets both there).
	bool Enabled();
	float SeatSpacing();
	float Fill();
	// The game's share of seats sold (management's gate for this game, 0..1; -1 none: a full house), for the next stadium
	// built. -FootballCrowdFill wins over it.
	void SetSold(float Share);

	// The crowd's ISMs on the stadium (made once, by FootballField::SpawnStadium).
	struct FBuilder
	{
		FBuilder(AActor* Root, const FLinearColor& Home, const FLinearColor& Away);
		// One seat: At on the row's floor, Yaw the way the fan faces, bUpper the upper deck (far fans), bAway an away fan,
		// bStanding a standing section.
		void Seat(const FVector& At, float Yaw, bool bUpper, bool bAway, bool bStanding);
		// One person on the field's level (stadium v2 step 4: the benches, coaches, cheerleaders, chain crew, camera operators):
		// a near fan in Shirt; Side 0 home, 1 away (each reacts with its side's mood), 2 neither (always calm); bStanding as Seat.
		void Person(const FVector& At, float Yaw, const FLinearColor& Shirt, int32 Side, bool bStanding, float Scale = 1.f);
		void Finish();
		int32 Count = 0;

	private:
		UInstancedStaticMeshComponent* Near[3] = {};
		UInstancedStaticMeshComponent* Far = nullptr;
		// (v2 step 6) Signs held up (white boards with a dark line of writing, or in the side's colour), flags on poles in the
		// standing sections and here and there (M_Flag, waving), phones' flashes (M_Flash: busy at night, MPC Flash).
		UInstancedStaticMeshComponent* Signs[3] = {};
		UInstancedStaticMeshComponent* Ink = nullptr;
		UInstancedStaticMeshComponent* Poles = nullptr;
		UInstancedStaticMeshComponent* Flags = nullptr;
		UInstancedStaticMeshComponent* Flashes = nullptr;
		FRandomStream Extras;
		void Extra(const FVector& At, float Yaw, bool bUpper, bool bAway, bool bStanding);
		FLinearColor HomeCol, AwayCol;
		FRandomStream Rng;
	};

	// Each side's mood now (writes MPC_Crowd only when one changes; Home and Away are each side's fans, not the field's).
	void SetMood(UWorld* World, EMood Home, EMood Away);
	// (v2 step 6) Each side's share of its fans gone home (0..1: a blowout), and how busy the phones' flashes are (0 none, 0.15
	// a night's trickle, 1 a big moment's burst). Written to MPC_Crowd only when they change.
	void SetLeave(UWorld* World, float Home, float Away);
	void SetFlash(UWorld* World, float Busy);
}
