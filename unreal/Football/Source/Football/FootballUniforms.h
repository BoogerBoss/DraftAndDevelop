#pragma once

#include "CoreMinimal.h"
#include "FootballTeams.h"

// Jersey v2 step 4 (Rob 2026-12-13): each team's three uniform sets from data/uniforms/<slot>.json (format in that folder's
// README), resolved to colours with the team's own primary and secondary.
struct FUniformKit
{
	bool bValid = false;
	int32 Font = 0;                 // 0 block, 1 condensed, 2 serif, 3 modern
	FLinearColor Jersey = FLinearColor::White, Numbers = FLinearColor::Black, Outline = FLinearColor::Black;
	bool bOutline = false;
	FLinearColor Pants = FLinearColor::White, PantsStripe = FLinearColor::White;
	bool bPantsStripe = false;
	FLinearColor Socks = FLinearColor::White, SockStripe = FLinearColor::White;
	bool bSockStripe = false;
	int32 SleeveStyle = 0;          // 0 none, 1 single, 2 double, 3 triple, 4 tv, 5 sash, 6 fade
	FLinearColor Sleeve = FLinearColor::White, Sleeve2 = FLinearColor::White;
	FLinearColor Collar = FLinearColor::White;
	FLinearColor Nameplate = FLinearColor::Black;
	bool bNameplate = false;
	FLinearColor Shell = FLinearColor::White, Facemask = FLinearColor::Gray, HelmetStripe = FLinearColor::Gray;
	int32 HelmetStripeStyle = 1;    // 0 none, 1 single, 2 double, 3 wide
	bool bLogo = true;
	int32 Finish = 0;               // 0 gloss, 1 matte, 2 chrome
};

namespace FootballUniforms
{
// One team's set by index (0 home, 1 away, 2 alternate), for previews; bValid false without a file.
FUniformKit Set(const FFootballTeamInfo& Team, int32 Index);
// The sets a game's two sides wear: home its home set (its alternate about one game in eight, from the seed;
// -FootballUniform=home|away|alternate forces it), the road side its away set, or its other set that differs most when the
// two jerseys are too close. A side without a data file gets bValid = false (the old look).
void Pick(const FFootballTeamInfo& Home, const FFootballTeamInfo& Away, int64 Seed, FUniformKit& OutHome, FUniformKit& OutAway);
}
