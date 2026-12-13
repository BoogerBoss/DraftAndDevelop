#pragma once

#include "CoreMinimal.h"

struct FFootballTeamInfo;

// Each team's ground (stadium plan step 6, docs/design/stadium-plan.md): data/stadiums/<slot>.json holds how it looks (decks,
// suites, seats, facade, end zones, midfield, video board, lights, what's around it, the crowd); the build facts - roof,
// surface, capacity - stay in data/league/teams.json (the slot's "stadium"), which management reads too. Format in
// data/stadiums/README.md. A team without a file plays in the plain ground (the step 5 bowl as it was).
struct FFootballStadium
{
	enum class ERoof : uint8 { Open, Canopy, Retractable, Dome };
	enum class EBoard : uint8 { Ends, OneEnd, Centre };
	enum class ELights : uint8 { Both, Rim, Towers };
	enum class EAround : uint8 { None, City, Trees, Hills, Mountains, Water, Desert, Plain };
	enum class EEndZoneText : uint8 { Teams, Name, CityName, None };
	enum class EMidfield : uint8 { Name, Logo, None };
	enum class EStanding : uint8 { HomeEnd, None, BothEnds };
	enum class ESeatPattern : uint8 { Mixed, Decks, Sections, Fade };   // (v2 step 8) how several seat colours are laid out
	enum class ERoofStyle : uint8 { Steel, White, Glass, Team };         // (v2 step 8) what the roof is made of
	struct FHonour { FString Name; int32 Number = 0; };                  // (v2 step 8) a ring of honour's name and number

	FString Slot;                    // the team whose ground it is ("" the plain ground)
	FString Name;                    // "Five Boroughs Stadium"
	FString City, TeamName;          // its team's, for the end zones' words
	int32 Logo = -1;                 // its team's logo (the atlas's place), for midfield
	FLinearColor Primary = FLinearColor(0.05f, 0.25f, 0.9f), Secondary = FLinearColor(0.9f, 0.9f, 0.9f);

	ERoof Roof = ERoof::Open;
	bool bRoofClosed = false;        // a retractable roof shut (-FootballRoof=open|closed overrides)
	bool bSurfaceSet = false, bArtificial = false;
	int32 Capacity = 0;              // seats; 0: the step 5 rows (about 54,000)
	int32 Decks = 3;                 // 2: a lower and an upper deck; 3: lower, club, upper
	bool bSuites = true;             // a ring of suites behind the club deck (3 decks) or between the two
	TArray<FLinearColor> SeatColours; // one: every seat; several: laid out by SeatPattern (empty: a dark shade of the home colour)
	ESeatPattern SeatPattern = ESeatPattern::Mixed; // several colours: scattered seat by seat, a colour a deck, sections, rows fading up
	ERoofStyle RoofStyle = ERoofStyle::Steel;       // a roof's look: grey steel, white fabric, glass panels, the team's colour
	TArray<FString> Banners;         // (v2 step 8) title years, a banner each at the -X end
	TArray<FHonour> Ring;            // (v2 step 8) the ring of honour along the +Y side's upper deck front
	FLinearColor Facade = FLinearColor(0.12f, 0.13f, 0.16f);
	FLinearColor Concrete = FLinearColor(0.30f, 0.30f, 0.32f);
	bool bEndZonesTeams = true;      // each end zone in the colour of the team defending it (as before); else EndZoneColour both
	FLinearColor EndZoneColour = FLinearColor(0.05f, 0.25f, 0.9f);
	EEndZoneText EndZoneText = EEndZoneText::Teams;
	EMidfield Midfield = EMidfield::Name;
	EBoard Board = EBoard::Ends;
	float BoardWidth = 4800.f;       // cm
	ELights Lights = ELights::Both;
	EAround Around = EAround::None;
	// The city's shape (stadium v2 step 1, the file's "skyline"; city and water grounds): the tallest tower, how built-up the blocks
	// are, and where downtown lies (its bearing from midfield: 0 beyond the +X end, 90 off the +Y sideline; its mirror too).
	float SkyTallest = 22000.f;      // cm
	float SkyDensity = 1.f;          // 0.3 (spread out) .. 1.5 (packed)
	float SkyBearing = 90.f;         // degrees
	float SkyDistance = 120000.f;    // cm, midfield to downtown's middle
	FString Climate = TEXT("mild");    // (v2 step 5) cold, wet, mild, warm, dry: the weather its games roll from (FootballWeather)
	float AwayShare = 0.06f;         // the visitors' share of the lower seats
	float Loud = 1.f;                // the crowd's sound, times
	EStanding Standing = EStanding::HomeEnd;

	bool Covered() const { return Roof == ERoof::Dome || (Roof == ERoof::Retractable && bRoofClosed); }
	bool HasRoof() const { return Roof != ERoof::Open; }
};

namespace FootballStadiums
{
// The home team's ground (data/stadiums/<Home.Id>.json and teams.json's slot); -FootballStadium=<ID> plays in that team's
// ground instead, -FootballStadium=plain in the plain one; -FootballRoof=open|closed opens or shuts a retractable roof.
FFootballStadium For(const FFootballTeamInfo& Home);
// The plain ground: the step 5 bowl, each end zone in its team's colour, the home name at midfield.
FFootballStadium Plain();
const TCHAR* RoofName(FFootballStadium::ERoof Roof);
}
