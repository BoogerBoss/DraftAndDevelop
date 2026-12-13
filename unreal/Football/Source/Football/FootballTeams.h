#pragma once

#include "CoreMinimal.h"

class FJsonObject;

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
	int32 Logo = -1;   // its logo's place in data/league/logos.json (the helmet's logo atlas, Scripts/make_logo_atlas.py); -1 none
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
// The uniform's jersey on the field: the home side in its primary, the road side in white (its primary the trim) - unless
// the home jersey is itself light, when the road side wears its primary.
FLinearColor UniformJersey(const FFootballTeamInfo& Team, const FFootballTeamInfo& Other, bool bAway);
// The road whites' white (linear).
inline const FLinearColor RoadWhite(0.85f, 0.85f, 0.85f);
FLinearColor FromHex(const FString& Hex, const FLinearColor& Fallback);
// A data file (path under the data folder, e.g. "stadiums/NY.json"; // comments allowed); null if missing or unreadable.
TSharedPtr<FJsonObject> ReadData(const FString& RelPath);
}
