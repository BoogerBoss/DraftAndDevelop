#pragma once

#include "CoreMinimal.h"
#include "footballsim/vec.h"

class AActor;
class UMaterialInstanceDynamic;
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
}
