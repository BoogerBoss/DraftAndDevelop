#include "FootballField.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"

UMaterialInstanceDynamic* FootballField::MakeColour(UObject* Outer, const FLinearColor& Colour)
{
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!Base) return nullptr;
	UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Base, Outer);
	Mid->SetVectorParameterValue(TEXT("Color"), Colour);
	return Mid;
}

TArray<AActor*> FootballField::SpawnGame(UWorld* World, int32 Yardline, int32 ToGo, const FLinearColor& OwnEndZone, const FLinearColor& TheirEndZone)
{
	TArray<AActor*> Out;
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (!World || !Cube) return Out;
	auto Place = [&](const FVector& Loc, const FVector& Scale, const FLinearColor& Colour, bool bSolid) {
		AStaticMeshActor* A = World->SpawnActor<AStaticMeshActor>(Loc, FRotator::ZeroRotator);
		A->SetMobility(EComponentMobility::Movable);
		UStaticMeshComponent* C = A->GetStaticMeshComponent();
		C->SetStaticMesh(Cube);
		A->SetActorScale3D(Scale);
		if (bSolid) C->SetCollisionProfileName(TEXT("BlockAll"));
		else C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetMaterial(0, MakeColour(A, Colour));
		Out.Add(A);
	};
	const float Yard = 91.44f;
	const float HalfWidth = 2438.f;
	auto X = [&](float FieldYard) { return (FieldYard - float(Yardline)) * Yard; }; // offense's own goal = 0
	// Turf from end line to end line (with collision, for ragdolls), and the end zones.
	const float Len = 120.f * Yard;
	Place(FVector(X(50.f), 0.f, -47.f), FVector(Len / 100.f + 4.f, 70.f, 0.98f), FLinearColor(0.05f, 0.22f, 0.07f), true);
	Place(FVector(X(-5.f), 0.f, 2.2f), FVector(10.f * Yard / 100.f, HalfWidth / 50.f, 0.01f), OwnEndZone, false);
	Place(FVector(X(105.f), 0.f, 2.2f), FVector(10.f * Yard / 100.f, HalfWidth / 50.f, 0.01f), TheirEndZone, false);
	for (int32 Yd = 0; Yd <= 100; Yd += 5)
	{
		const bool bGoal = Yd == 0 || Yd == 100;
		Place(FVector(X(float(Yd)), 0.f, 2.6f), FVector(bGoal ? 0.25f : 0.1f, HalfWidth / 50.f, 0.01f), FLinearColor(0.85f, 0.85f, 0.85f), false);
	}
	for (const float Side : {-1.f, 1.f})
	{
		Place(FVector(X(50.f), Side * HalfWidth, 2.6f), FVector(Len / 100.f, 0.15f, 0.01f), FLinearColor(0.9f, 0.9f, 0.9f), false);
	}
	// Line of scrimmage (blue) and line to gain (yellow; not when it's goal to go).
	Place(FVector(0.f, 0.f, 3.0f), FVector(0.12f, HalfWidth / 50.f, 0.01f), FLinearColor(0.1f, 0.3f, 1.f), false);
	if (Yardline + ToGo < 100)
	{
		Place(FVector(float(ToGo) * Yard, 0.f, 3.0f), FVector(0.12f, HalfWidth / 50.f, 0.01f), FLinearColor(1.f, 0.85f, 0.1f), false);
	}
	return Out;
}

void FootballField::Spawn(UWorld* World, int32 MinYard, int32 MaxYard, bool bQbSpot)
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (!World || !Cube || !Cylinder) return;

	auto Place = [&](UStaticMesh* M, const FVector& Loc, const FVector& Scale, const FLinearColor& Colour, bool bSolid) {
		AStaticMeshActor* A = World->SpawnActor<AStaticMeshActor>(Loc, FRotator::ZeroRotator);
		A->SetMobility(EComponentMobility::Movable);
		UStaticMeshComponent* C = A->GetStaticMeshComponent();
		C->SetStaticMesh(M);
		A->SetActorScale3D(Scale);
		if (bSolid) C->SetCollisionProfileName(TEXT("BlockAll"));
		else C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetMaterial(0, MakeColour(A, Colour));
	};

	// Turf (with collision, for ragdolls) sitting just above the template map's floor.
	Place(Cube, FVector(1500.f, 0, -47.f), FVector(140.f, 70.f, 0.98f), FLinearColor(0.05f, 0.22f, 0.07f), true);

	const float Yard = 91.44f;
	const float HalfWidth = 2438.f; // 53 1/3 yards
	for (int32 Yd = MinYard; Yd <= MaxYard; Yd += 5)
	{
		const FLinearColor C = Yd == 0 ? FLinearColor(0.1f, 0.3f, 1.f) : FLinearColor(0.85f, 0.85f, 0.85f);
		Place(Cube, FVector(Yd * Yard, 0.f, 2.6f), FVector(0.1f, HalfWidth / 50.f, 0.01f), C, false);
	}
	const float Length = (MaxYard - MinYard) * Yard;
	const float MidX = (MaxYard + MinYard) * 0.5f * Yard;
	for (const float Side : {-1.f, 1.f})
	{
		Place(Cube, FVector(MidX, Side * HalfWidth, 2.6f), FVector(Length / 100.f, 0.15f, 0.01f), FLinearColor(0.9f, 0.9f, 0.9f), false);
	}
	if (bQbSpot)
	{
		Place(Cylinder, FVector(-7.f * Yard, 0.f, 2.6f), FVector(0.8f, 0.8f, 0.01f), FLinearColor(0.9f, 0.9f, 0.9f), false);
	}
}
