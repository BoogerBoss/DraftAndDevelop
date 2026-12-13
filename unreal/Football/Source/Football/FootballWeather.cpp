#include "FootballWeather.h"

#include "Camera/PlayerCameraManager.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "FootballLighting.h"
#include "FootballStadiums.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Math/RandomStream.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace
{
FootballWeather::EWeather GWeather = FootballWeather::EWeather::Clear;
TWeakObjectPtr<AActor> GShells; // the rain or snow round the camera
TWeakObjectPtr<UWorld> GShellsWorld;
}

const TCHAR* FootballWeather::Name(EWeather W)
{
	switch (W)
	{
	case EWeather::Rain: return TEXT("rain");
	case EWeather::Snow: return TEXT("snow");
	case EWeather::Fog: return TEXT("fog");
	default: return TEXT("clear");
	}
}

FootballWeather::EWeather FootballWeather::Current()
{
	return GWeather;
}

void FootballWeather::Choose(const FFootballStadium& G, int64 Seed)
{
	FString Asked = TEXT("auto");
	FParse::Value(FCommandLine::Get(), TEXT("FootballWeather="), Asked);
	Asked = Asked.ToLower();
	EWeather W = EWeather::Clear;
	if (Asked == TEXT("rain")) W = EWeather::Rain;
	else if (Asked == TEXT("snow")) W = EWeather::Snow;
	else if (Asked == TEXT("fog")) W = EWeather::Fog;
	else if (Asked == TEXT("auto") && !G.Covered())
	{
		// The climate's chances (data/stadiums/README.md): rain, snow, fog.
		float Rain = 0.14f, Snow = 0.01f, Fog = 0.05f;
		if (G.Climate == TEXT("cold")) { Rain = 0.12f; Snow = 0.10f; Fog = 0.04f; }
		else if (G.Climate == TEXT("wet")) { Rain = 0.30f; Snow = 0.02f; Fog = 0.08f; }
		else if (G.Climate == TEXT("warm")) { Rain = 0.10f; Snow = 0.f; Fog = 0.02f; }
		else if (G.Climate == TEXT("dry")) { Rain = 0.03f; Snow = 0.f; Fog = 0.f; }
		FRandomStream Rng(int32(uint32(Seed) * 2654435761u ^ 0x5eedu));
		const float P = Rng.FRand();
		W = P < Rain ? EWeather::Rain : P < Rain + Snow ? EWeather::Snow : P < Rain + Snow + Fog ? EWeather::Fog : EWeather::Clear;
	}
	// A shut roof keeps it all out (an asked-for weather too: under a dome it's still clear).
	if (G.Covered()) W = EWeather::Clear;
	GWeather = W;
	UE_LOG(LogTemp, Display, TEXT("Football weather: %s (%s climate%s)"), Name(W), *G.Climate, G.Covered() ? TEXT(", under the roof") : TEXT(""));
}

void FootballWeather::Follow(UWorld* World)
{
	if (!World) return;
	const bool bFalling = GWeather == EWeather::Rain || GWeather == EWeather::Snow;
	if (GShellsWorld.Get() != World) GShells.Reset();
	if (!bFalling)
	{
		if (GShells.IsValid()) GShells->Destroy();
		GShells.Reset();
		return;
	}
	APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(World, 0);
	if (!Cam) return;
	if (!GShells.IsValid())
	{
		UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
		UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Precip.M_Precip"));
		if (!Cylinder || !Mat) return;
		AActor* A = World->SpawnActor<AActor>(FVector::ZeroVector, FRotator::ZeroRotator);
		if (!A) return;
		USceneComponent* Root = NewObject<USceneComponent>(A, TEXT("PrecipRoot"));
		Root->SetMobility(EComponentMobility::Movable);
		A->SetRootComponent(Root);
		Root->RegisterComponent();
		// Three shells round the camera (7, 15 and 30 yards out, 30 yards tall): near streaks big and sparse, far ones fine
		// and many, so the fall has depth. Night: the banks light it (dimmer, bluer than by day).
		const bool bSnow = GWeather == EWeather::Snow;
		const FootballLighting::EPreset Pre = FootballLighting::Preset();
		const bool bDark = Pre == FootballLighting::EPreset::Night || Pre == FootballLighting::EPreset::Dusk;
		const float Radii[3] = {650.f, 1400.f, 2800.f};
		for (int32 k = 0; k < 3; ++k)
		{
			UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(A);
			C->SetMobility(EComponentMobility::Movable);
			C->SetupAttachment(Root);
			C->SetStaticMesh(Cylinder);
			C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			C->SetCastShadow(false);
			C->bAffectDistanceFieldLighting = false;
			C->SetRelativeScale3D(FVector(Radii[k] / 50.f, Radii[k] / 50.f, 2800.f / 100.f));
			UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(Mat, A);
			M->SetScalarParameterValue(TEXT("Kind"), bSnow ? 1.f : 0.f);
			M->SetScalarParameterValue(TEXT("Radius"), Radii[k]);
			M->SetScalarParameterValue(TEXT("Size"), 1.f + 0.6f * k);
			M->SetScalarParameterValue(TEXT("Opacity"), (bSnow ? 0.95f : 0.42f) * (k == 0 ? 1.f : k == 1 ? 0.8f : 0.6f));
			M->SetScalarParameterValue(TEXT("Brightness"), bSnow ? (bDark ? 0.55f : 1.2f) : (bDark ? 0.3f : 0.75f));
			C->SetMaterial(0, M);
			C->SetTranslucentSortPriority(k == 0 ? 2 : 1);
			C->RegisterComponent();
		}
		GShells = A;
		GShellsWorld = World;
	}
	GShells->SetActorLocation(Cam->GetCameraLocation());
}
