#pragma once

#include "CoreMinimal.h"
#include "footballsim/vec.h"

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
}
