#pragma once

#include "CoreMinimal.h"
#include "footballsim/vec.h"

class AActor;
class UMaterialInstanceDynamic;
class UStaticMeshComponent;
class UWorld;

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

// The whole field for one snap of a game, drawn relative to the ball (the line of scrimmage at
// X = 0, the offense going +X): end zones in the two teams' colours, a line every 5 yards (goal
// lines heavier), goalposts on both end lines, the line of scrimmage in blue and the line to gain
// in yellow (bScrimmageLines: not for kickoffs and punts). Yardline is measured from the offense's
// own goal line. Returns the actors so they can be cleared next snap.
TArray<AActor*> SpawnGame(UWorld* World, int32 Yardline, int32 ToGo, const FLinearColor& OwnEndZone, const FLinearColor& TheirEndZone,
						  bool bScrimmageLines = true);

// The painting on the turf for one snap (step 1 of the 3D roadmap): the yard numbers every 10 yards on both sides, the
// teams' names across their end zones, and (Midfield non-empty) a name at midfield. Same frame as SpawnGame.
struct FFieldPaint
{
	FString OwnEndZone, TheirEndZone; // the names painted in the offense's own end zone and the far one
	FString Midfield;                 // the home team's mark at midfield (its name until the logo library is on main)
	FLinearColor MidfieldColour = FLinearColor(0.9f, 0.9f, 0.9f);
};
void PaintGame(UWorld* World, int32 Yardline, const FFieldPaint& Paint, TArray<AActor*>& Out);

// The stadium (step 1): a bowl of stands round the field - a lower and an upper deck of concrete tiers with a crowd
// in them (home colours mostly), the apron round the turf, and light towers - spawned once, centred on midfield. The
// field is drawn around each snap (the ball at X = 0, the offense going +X), so PlaceStadium moves the bowl with it:
// midfield to its spot, turned so the home end stays the home end.
AActor* SpawnStadium(UWorld* World, const FLinearColor& HomeColour, const FLinearColor& AwayColour);
void PlaceStadium(AActor* Stadium, int32 Yardline, bool bHomeOffense);
}
