#pragma once

#include "CoreMinimal.h"

class AActor;
class UWorld;
class UMaterialInterface;
struct FFootballHudState;

// The stadium's lighting (stadium plan step 3, docs/design/stadium-plan.md). Everything is dynamic: the stadium is moved to
// follow each snap (FootballField::PlaceStadium), so its lights, fixtures and boards ride along on it.
//
// Switches:
//   -FootballLight=day|dusk|night|sunset|old   the preset (default day; sunset: day into night over the game, v2 step 5); old = the
//                                       map's lighting as it was before step 3, no banks
//   -FootballMegaLights                 MegaLights on (Unreal's many-lights path; experimental, needs ray tracing data): each
//                                       rim bank becomes 24 real spot lights instead of one big soft light
//   -FootballFrameStats=<s>             log the average frame, game, render and GPU times over <s> seconds after a 5 s settle
namespace FootballLighting
{
enum class EPreset : uint8
{
	Old,
	Day,
	Dusk,
	Night,
	Indoor // under a shut roof (step 6): the banks at full, no sun, little fog
};
EPreset Preset();
// -FootballLight=sunset (stadium v2 step 5): the game starts in late-afternoon sun, is at dusk a quarter in and night by the
// third quarter (Preset() says Dusk: everything is built as for dusk; the sun, sky, fog and night glows follow the game).
bool Sunset();
// The game's progress (0 kickoff .. 1 the end; the director, every frame): the sunset preset's look follows it.
void SetGameProgress(UWorld* World, float T);
// A glow that brightens from dusk to night (a material's scalar: its dusk and night values), for the sunset preset; else ignored.
void TrackGlow(class UMaterialInstanceDynamic* Mid, FName Param, float Dusk, float Night);
// A shut roof (a dome, a retractable shut): the indoor preset, unless -FootballLight= picked one; re-applies the world's
// lighting when it changes (called by FootballField::SpawnStadium for each ground).
void SetIndoor(UWorld* World, bool bIndoor);
bool MegaLights();
const TCHAR* PresetName(EPreset P);

// The map's sun, sky light, fog and post-process set for the preset (once, at the start; Old leaves them alone).
void ApplyToWorld(UWorld* World);

// Where a ground's lights and boards go (FootballField::SpawnStadium fills it from the bowl and the stadium file).
struct FStadiumRig
{
	float BackY = 0.f, BackZ = 0.f; // the upper deck's back on the long sides (cm from midfield) and its wall's top
	float EndX = 0.f;               // the upper deck's back at the ends
	TArray<FTransform> TowerHeads;  // the light towers' heads (X outward); empty: no towers
	bool bRimFixtures = true;       // the dark canopies with rows of fixtures on the long sides' rims
	bool bTowerBanks = false;       // the field's light from the towers' heads (else from the rims, or under the roof)
	bool bUnderRoof = false;        // banks and fixtures under the roof's front edge on the long sides
	float RoofFrontY = 0.f, RoofFrontZ = 0.f; // ... that edge (its Y on the long sides, its underside)
	float TopZ = 9000.f;            // the soft light over the field
	int32 BoardPlace = 0;           // 0 over each end, 1 over the +X end, 2 hung over midfield (four faces)
	float BoardWidth = 4800.f;      // the end boards' width (a centre board's long faces 0.6 of it, its ends 0.35)
	float BoardX = 0.f, BoardZ = 0.f; // the end boards' centre (X: +/-)
	bool bBoardLegs = true;         // legs and a catwalk under the end boards (not when they hang from a roof)
	float CentreZ = 0.f, HangTo = 0.f; // a centre board's middle, and the roof its cables go up to
};

// The stadium's lights (called by FootballField::SpawnStadium once it has built the bowl): big soft shadowed lights standing
// in for the light banks (on the rims of the long sides, under a roof's front edge, or on the towers) and one high over the
// field; rows of glowing fixtures where the banks are and on the towers' heads; the video boards.
void DressStadium(AActor* Stadium, const FStadiumRig& Rig);

// The ribbon boards (step 5): a band of panels round the bowl's deck fronts, each a transform for the engine's 1 m plane (its
// +Z facing the field, X along the band, scaled to the panel), all showing one repeating panel: the two teams in their
// colours with their scores, and the clock. UpdateBoards redraws it with the big boards.
void DressRibbons(AActor* Stadium, const TArray<FTransform>& Panels);

// A warm glow for lit windows (the suites, the press box, the tunnel's lights), as bright as the preset's night needs;
// nullptr with the old lighting. Floor: the least emission, for a light that must still read by day (the press box).
UMaterialInterface* WindowGlow(UObject* Outer, float Floor = 0.f);

// The boards show the score bug: the two teams in their colours with their scores, the timeouts, the period and clock, the
// down and the spot; a home moment's animated card, an away score's plain card, the replay card (stadium v2 step 3). Redrawn
// only when what they show changes (15 times a second while a card animates).
void UpdateBoards(AActor* Stadium, const FFootballHudState& H);

// -FootballFrameStats: started once by the game director.
void StartFrameStats();
}
