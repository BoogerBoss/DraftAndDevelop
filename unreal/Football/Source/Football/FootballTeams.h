#pragma once

#include "CoreMinimal.h"

// The league's teams for the 3D game's menus and look (3D roadmap steps 2 and 6): the default league's names and colours,
// read from data/league/teams.json (the data folder the module found: the repo's data/, or a packaged game's
// FootballData). Play Now plays them with the sim's even default rosters; only the names and colours come from here.
struct FFootballTeamInfo
{
	FString Id;        // "NY"
	FString City;      // "New York"
	FString Name;      // "Skyline"
	FString FullName;  // "New York Skyline"
	FLinearColor Primary = FLinearColor(0.05f, 0.25f, 0.9f);
	FLinearColor Secondary = FLinearColor(0.9f, 0.9f, 0.9f);
};

namespace FootballTeams
{
// Every team, in the file's order (empty if the file can't be read).
const TArray<FFootballTeamInfo>& All();
// The plain game's two sides when no teams were picked (blue Home, orange Away, as before).
FFootballTeamInfo DefaultHome();
FFootballTeamInfo DefaultAway();
// The away side's jersey: white with its primary as the trim when the two primaries are too close to tell apart (as the
// NFL's road whites), else its primary.
FLinearColor JerseyColour(const FFootballTeamInfo& Team, const FFootballTeamInfo& Other, bool bAway);
FLinearColor FromHex(const FString& Hex, const FLinearColor& Fallback);
}
