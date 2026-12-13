#pragma once

#include "CoreMinimal.h"
#include "footballsim/vec.h"

class AActor;
class UMaterialInstanceDynamic;
class UStaticMeshComponent;
class UWorld;
struct FFootballStadium;

// Shared presentation helpers: the practice field and sim <-> Unreal units.
namespace FootballField
{
// Sim: metres, x downfield, y to the left. Unreal: cm, X forward, Y right.
inline FVector ToUE(fsim::Vec2 P, float Z = 0.f) { return FVector(float(P.x) * 100.f, float(-P.y) * 100.f, Z); }
inline FVector ToUE3(fsim::Vec3 P) { return FVector(float(P.x) * 100.f, float(-P.y) * 100.f, float(P.z) * 100.f); }
inline float YawOf(fsim::Vec2 Facing) { return FMath::RadiansToDegrees(FMath::Atan2(float(-Facing.y), float(Facing.x))); }

// A flat colour material on the engine's basic-shape material.
UMaterialInstanceDynamic* MakeColour(UObject* Outer, const FLinearColor& Colour);

// The ball: the regulation football (art/ball/make_ball.py, Scripts/import_ball.py: 11 1/8 in long, laces on +Z, long
// axis on X) at its own size; without it, the old stretched brown sphere.
void SetupBall(UStaticMeshComponent* Ball, UObject* Outer);

// Turf, sidelines, yard lines every 5 yards from MinYard to MaxYard (line of scrimmage in blue),
// and optionally the QB's spot 7 yards deep.
void Spawn(UWorld* World, int32 MinYard, int32 MaxYard, bool bQbSpot);

// How the game's field looks (stadium plan steps 1-2, docs/design/stadium-plan.md), from the command line; the surface from
// the ground (step 6: teams.json's stadium surface, SetSurface) unless -FootballTurf= says: -FootballOldField the old field of boxes; -FootballCollegeHashes; -FootballTurf=artificial;
// -FootballWear=<0..1.5> (default 0.45), -FootballWet=<0..1>, -FootballStripes=<0..0.3> (default 0.14).
struct FFieldStyle
{
	bool bPainted = true;        // the turf material with the marks painted in (M_Turf); false: the old boxes
	bool bCollegeHashes = false; // hashes 60 ft in from the sidelines instead of the NFL's 70 ft 9 in
	bool bArtificial = false;    // artificial turf: flatter, more even colour
	float Wear = 0.45f;          // how worn between the hashes, the goal mouths and before the benches
	float Wet = 0.f;             // rain: darker and shinier
	float Stripes = 0.14f;      // the mowing bands' strength
};
const FFieldStyle& Style();
// The ground's surface (step 6): artificial turf or grass, unless -FootballTurf= picked one.
void SetSurface(bool bArtificial);
// How far through the game (0 kickoff .. 1 the end; stadium v2 step 7): the turf built for each snap wears more as the game
// goes (unless -FootballWear= fixed it), soaks up the rain and keeps its snow, by the game's weather (FootballWeather).
void SetGameProgress(float T);
// (jersey v2 step 6) How far through the game (as last set), and how wet the players are: out in the rain they soak faster
// than the turf (0.45 at kickoff to 1 by the end), snow dampens them (0.25 to 0.5); -FootballWet= fixes it.
float GameProgress();
float PlayersWet();

// The whole field for one snap of a game, drawn relative to the ball (the line of scrimmage at
// X = 0, the offense going +X): end zones in the two teams' colours, goalposts (padded) on both end lines, the line of
// scrimmage in blue and the line to gain in yellow (bScrimmageLines: not for kickoffs and punts). Painted (Style()): the
// turf material carries every mark of NFL Rule 1 - the 6 ft border, goal lines, a line every 5 yards, the 1-yard ticks
// at the border and the hashes, the try line, the numbers and arrows, the coaches' yellow line - and orange pylons
// stand at the end zones' corners; the old way: a box per line every 5 yards. Yardline is measured from the offense's
// own goal line. Returns the actors so they can be cleared next snap.
TArray<AActor*> SpawnGame(UWorld* World, int32 Yardline, int32 ToGo, const FLinearColor& OwnEndZone, const FLinearColor& TheirEndZone,
						  bool bScrimmageLines = true);

// The painting on the turf for one snap (step 1 of the 3D roadmap): the yard numbers every 10 yards on both sides (only
// on the old field; the painted turf has them), the teams' names across their end zones, and (Midfield non-empty) a
// name at midfield. Same frame as SpawnGame.
struct FFieldPaint
{
	FString OwnEndZone, TheirEndZone; // the names painted in the offense's own end zone and the far one
	FString Midfield;                 // the home team's name at midfield (when there's no logo)
	FLinearColor MidfieldColour = FLinearColor(0.9f, 0.9f, 0.9f);
	int32 MidfieldLogo = -1;          // (step 6) the home logo at midfield instead (its place in the logo atlas; M_FieldLogo)
	FLinearColor LogoPrimary = FLinearColor(0.05f, 0.25f, 0.9f), LogoSecondary = FLinearColor(0.9f, 0.9f, 0.9f);
	bool bHomeOffense = true;         // which way the snap's frame faces: the logo reads from the press box side either way
};
void PaintGame(UWorld* World, int32 Yardline, const FFieldPaint& Paint, TArray<AActor*>& Out);

// The stadium (step 1): a bowl of stands round the field - a lower and an upper deck of concrete tiers with a crowd
// in them (home colours mostly), the apron round the turf, and light towers - spawned once, centred on midfield. The
// field is drawn around each snap (the ball at X = 0, the offense going +X), so PlaceStadium moves the bowl with it:
// midfield to its spot, turned so the home end stays the home end.
// Ground (step 6, FootballStadiums): the team's stadium file - decks, capacity, roof, seats, lights, boards, what's around;
// null: the plain ground.
AActor* SpawnStadium(UWorld* World, const FLinearColor& HomeColour, const FLinearColor& AwayColour, const FFootballStadium* Ground = nullptr);
void PlaceStadium(AActor* Stadium, int32 Yardline, bool bHomeOffense);

// The chain crew and sideline cameras (stadium v2 step 4), in the snap's frame (the ball at X = 0, the offense going +X):
// on the visitors' sideline the rear rod (10 yards short of the line to gain), the forward rod at the line to gain, the chain
// between, the down box at the ball with its number, a crew member at each; two camera operators either side of the ball.
// Goal to go: the down box only. Down 0 or ToGo >= 100 (a kick): nothing (nullptr).
AActor* SpawnChains(UWorld* World, int32 Yardline, int32 ToGo, int32 Down, bool bHomeOffense);
}
