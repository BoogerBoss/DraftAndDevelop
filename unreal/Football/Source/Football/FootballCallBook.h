#pragma once

// The call screen's cards from the sim's own play data (3D roadmap step 4): every pass concept and designed run in the
// library (data/plays, fsim::play_library) with its diagram - the formation's spots, each eligible's route from
// fsim::route_path, the line's blocks, a run's path to its hole, a pull, the play-action fake - and the defence's calls
// (Cover 0-4, Tampa 2, the robber blitz, a fire zone) with their shells drawn simply.

#include "CoreMinimal.h"

#include "FootballPlayCall.h"
#include "footballsim/passplay.h"

namespace FootballCallBook
{
// Offense: passes (Choice = the playbook index) then runs (Choice = NumPass + the run index), sorted by formation and
// kind (run, quick, dropback, play-action, screen). The filters to go with them, "All" first.
TArray<FFootballCallCard> Offense();
TArray<FString> OffenseFilters();

// Defence: the calls a user can make; Choice indexes DefenceCall().
struct FDefenceCall
{
	const TCHAR* Name;
	fsim::Coverage Coverage;
	bool bBlitz;      // Cover 1's robber blitz
	const TCHAR* Kind; // Man, Zone, Blitz
	const TCHAR* Shell;
	const TCHAR* Detail;
};
const TArray<FDefenceCall>& DefenceCalls();
TArray<FFootballCallCard> Defence();
TArray<FString> DefenceFilters();
// The card for the AI's own call (to start the screen on it): -1 if it isn't one of the list.
int32 DefenceChoiceOf(fsim::Coverage Coverage, bool bBlitz);
}
