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
//   -FootballLight=day|dusk|night|old   the preset (default day); old = the map's lighting as it was before step 3, no banks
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
	Night
};
EPreset Preset();
bool MegaLights();
const TCHAR* PresetName(EPreset P);

// The map's sun, sky light, fog and post-process set for the preset (once, at the start; Old leaves them alone).
void ApplyToWorld(UWorld* World);

// The stadium's lights (called by FootballField::SpawnStadium once it has built the bowl): two big soft shadowed lights on
// the roof rims of the long sides and one high over the field, standing in for the light banks; rows of glowing fixtures
// on the rims and the towers' heads; a video board over each end of the upper deck. BackY / BackZ: the upper deck's back
// (cm from midfield) and its top; EndX: the deck's back at the ends; TowerHeads: the light towers' heads (X outward).
void DressStadium(AActor* Stadium, float BackY, float BackZ, float EndX, const TArray<FTransform>& TowerHeads);

// The ribbon boards (step 5): a band of panels round the bowl's deck fronts, each a transform for the engine's 1 m plane (its
// +Z facing the field, X along the band, scaled to the panel), all showing one repeating panel: the two teams in their
// colours with their scores, and the clock. UpdateBoards redraws it with the big boards.
void DressRibbons(AActor* Stadium, const TArray<FTransform>& Panels);

// A warm glow for lit windows (the suites, the press box, the tunnel's lights), as bright as the preset's night needs;
// nullptr with the old lighting.
UMaterialInterface* WindowGlow(UObject* Outer);

// The boards show the score bug: the two teams in their colours with their scores, the period and clock, the down. Redrawn
// only when what they show changes.
void UpdateBoards(AActor* Stadium, const FFootballHudState& H);

// -FootballFrameStats: started once by the game director.
void StartFrameStats();
}
