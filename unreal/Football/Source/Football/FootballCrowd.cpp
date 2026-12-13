#include "FootballCrowd.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialParameterCollection.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace
{
const TCHAR* kDir = TEXT("/Game/Art/Stadium/Crowd/");

UMaterialParameterCollection* Mpc()
{
	static TWeakObjectPtr<UMaterialParameterCollection> C;
	if (!C.IsValid()) C = LoadObject<UMaterialParameterCollection>(nullptr, TEXT("/Game/Art/Stadium/Crowd/MPC_Crowd.MPC_Crowd"));
	return C.Get();
}

UStaticMesh* Mesh(const TCHAR* Kind)
{
	const FString P = FString::Printf(TEXT("%sSM_Fan_%s.SM_Fan_%s"), kDir, Kind, Kind);
	return LoadObject<UStaticMesh>(nullptr, *P);
}

// A shirt: the side's colour, a darker one of it, or everyday clothes (white, black, grey, brown) - mostly the colours.
FLinearColor Shirt(FRandomStream& Rng, const FLinearColor& Team)
{
	const float P = Rng.FRand();
	if (P < 0.50f) return Team;
	if (P < 0.68f) return Team * 0.55f;
	if (P < 0.80f) return FLinearColor(0.80f, 0.80f, 0.80f);
	if (P < 0.90f) return FLinearColor(0.05f, 0.05f, 0.06f);
	if (P < 0.95f) return FLinearColor(0.30f, 0.30f, 0.32f);
	return FLinearColor(0.40f, 0.28f, 0.18f);
}
}

bool FootballCrowd::Enabled()
{
	static const bool b = !FParse::Param(FCommandLine::Get(), TEXT("FootballOldCrowd")) && Mesh(TEXT("A")) &&
		LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/Crowd/M_Fan.M_Fan"));
	return b;
}

float FootballCrowd::SeatSpacing()
{
	float V = 55.f;
	FParse::Value(FCommandLine::Get(), TEXT("FootballCrowdSeat="), V);
	return FMath::Clamp(V, 20.f, 200.f);
}

namespace
{
float GSold = -1.f; // SetSold: the game's share of seats sold, -1 none
}

void FootballCrowd::SetSold(float Share)
{
	GSold = Share;
}

float FootballCrowd::Fill()
{
	// A sellout looks as before (88% of seats with someone in them: no-shows, people in the concourse); fewer tickets sold,
	// fewer fans in the same proportion.
	float V = GSold >= 0.f ? 0.88f * FMath::Clamp(GSold, 0.f, 1.f) : 0.88f;
	FParse::Value(FCommandLine::Get(), TEXT("FootballCrowdFill="), V);
	return FMath::Clamp(V, 0.f, 1.f);
}

FootballCrowd::FBuilder::FBuilder(AActor* Root, const FLinearColor& Home, const FLinearColor& Away)
	: HomeCol(Home), AwayCol(Away), Rng(11)
{
	UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/Crowd/M_Fan.M_Fan"));
	const bool bStill = FParse::Param(FCommandLine::Get(), TEXT("FootballCrowdStill"));
	auto Make = [&](const TCHAR* Kind, float CullFrom) {
		UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(Root);
		C->SetMobility(EComponentMobility::Movable);
		C->SetupAttachment(Root->GetRootComponent());
		C->SetStaticMesh(Mesh(Kind));
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(false);
		C->bAffectDistanceFieldLighting = false;
		C->NumCustomDataFloats = 7;
		if (!bStill) C->SetMaterial(0, Mat);
		C->SetEvaluateWorldPositionOffset(!bStill);
		C->RegisterComponent();
		return C;
	};
	Near[0] = Make(TEXT("A"), 0.f);
	Near[1] = Make(TEXT("B"), 0.f);
	Near[2] = Make(TEXT("C"), 0.f);
	Far = Make(TEXT("Far"), 0.f);
}

void FootballCrowd::FBuilder::Seat(const FVector& At, float Yaw, bool bUpper, bool bAway, bool bStanding)
{
	const float P = Rng.FRand();
	UInstancedStaticMeshComponent* C = bUpper ? Far : Near[P < 0.45f ? 0 : P < 0.7f ? 1 : 2];
	const float Scale = Rng.FRandRange(0.92f, 1.06f);
	const int32 I = C->AddInstance(FTransform(FRotator(0.f, Yaw + Rng.FRandRange(-6.f, 6.f), 0.f), At, FVector(Scale)), false);
	const FLinearColor S = Shirt(Rng, bAway ? AwayCol : HomeCol);
	const float Data[7] = {bAway ? 1.f : 0.f, Rng.FRand(), Rng.FRand(), bStanding ? 1.f : 0.f, S.R, S.G, S.B};
	C->SetCustomData(I, MakeArrayView(Data, 7), false);
	++Count;
}

void FootballCrowd::FBuilder::Person(const FVector& At, float Yaw, const FLinearColor& Shirt, int32 Side, bool bStanding, float Scale)
{
	const float P = Rng.FRand();
	UInstancedStaticMeshComponent* C = Near[P < 0.45f ? 0 : P < 0.7f ? 1 : 2];
	const int32 I = C->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), At, FVector(Scale)), false);
	const float Data[7] = {float(Side), Rng.FRand(), Rng.FRand(), bStanding ? 1.f : 0.f, Shirt.R, Shirt.G, Shirt.B};
	C->SetCustomData(I, MakeArrayView(Data, 7), false);
}

void FootballCrowd::FBuilder::Finish()
{
	for (UInstancedStaticMeshComponent* C : {Near[0], Near[1], Near[2], Far})
		if (C) C->MarkRenderStateDirty();
	if (Count > 0) UE_LOG(LogTemp, Log, TEXT("Football crowd: %d fans (seat %.0f cm, fill %.2f)"), Count, SeatSpacing(), Fill()); // (Person alone: the sideline, quiet)
}

void FootballCrowd::SetMood(UWorld* World, EMood Home, EMood Away)
{
	static TWeakObjectPtr<UWorld> Last;
	static int32 Now[2] = {0, 0};
	UMaterialParameterCollection* C = Mpc();
	if (!World || !C || !Enabled()) return;
	if (Last.Get() != World)
	{
		Last = World;
		Now[0] = Now[1] = 0;
	}
	const float T = World->GetTimeSeconds();
	const int32 Want[2] = {int32(Home), int32(Away)};
	const TCHAR* Names[2][3] = {{TEXT("HomeMood"), TEXT("HomePrev"), TEXT("HomeT")}, {TEXT("AwayMood"), TEXT("AwayPrev"), TEXT("AwayT")}};
	for (int32 S = 0; S < 2; ++S)
	{
		if (Want[S] == Now[S]) continue;
		UKismetMaterialLibrary::SetScalarParameterValue(World, C, Names[S][1], float(Now[S]));
		UKismetMaterialLibrary::SetScalarParameterValue(World, C, Names[S][0], float(Want[S]));
		UKismetMaterialLibrary::SetScalarParameterValue(World, C, Names[S][2], T);
		Now[S] = Want[S];
	}
}
