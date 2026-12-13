#include "FootballCrowd.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "FootballField.h"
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
	// (v2 step 6) The extras.
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	auto Plain = [&](UMaterialInterface* M, int32 Floats) {
		UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(Root);
		C->SetMobility(EComponentMobility::Movable);
		C->SetupAttachment(Root->GetRootComponent());
		C->SetStaticMesh(Cube);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(false);
		C->bAffectDistanceFieldLighting = false;
		C->NumCustomDataFloats = Floats;
		C->SetMaterial(0, M);
		C->RegisterComponent();
		return C;
	};
	if (Cube)
	{
		Signs[0] = Plain(FootballField::MakeColour(Root, FLinearColor(0.85f, 0.85f, 0.82f)), 0);
		Signs[1] = Plain(FootballField::MakeColour(Root, Home), 0);
		Signs[2] = Plain(FootballField::MakeColour(Root, Away), 0);
		Ink = Plain(FootballField::MakeColour(Root, FLinearColor(0.03f, 0.03f, 0.05f)), 0);
		Poles = Plain(FootballField::MakeColour(Root, FLinearColor(0.5f, 0.5f, 0.52f)), 0);
		if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/Crowd/M_Flag.M_Flag")))
		{
			Flags = Plain(M, 7);
			Flags->SetEvaluateWorldPositionOffset(true);
		}
		if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/Crowd/M_Flash.M_Flash"))) Flashes = Plain(M, 1);
	}
	Extras = FRandomStream(23);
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
	Extra(At, Yaw, bUpper, bAway, bStanding);
}

void FootballCrowd::FBuilder::Extra(const FVector& At, float Yaw, bool bUpper, bool bAway, bool bStanding)
{
	const FRotator Face(0.f, Yaw, 0.f);
	const FVector Fwd = Face.Vector();
	const float Head = bStanding ? 175.f : 130.f; // (the fan's head over the row's floor)
	const float P = Extras.FRand();
	// A sign held over the head, about one fan in 70 (fewer up top): a board 2.3 x 1.5 ft, most white with a line of writing.
	if (Signs[0] && P < (bUpper ? 0.006f : 0.014f))
	{
		const float Kind = Extras.FRand();
		UInstancedStaticMeshComponent* Board = Kind < 0.6f ? Signs[0] : bAway ? Signs[2] : Signs[1];
		const FVector C = At + Fwd * 12.f + FVector(0.f, 0.f, Head + 30.f);
		const float Tilt = Extras.FRandRange(-8.f, 8.f);
		Board->AddInstance(FTransform(FRotator(0.f, Yaw, Tilt), C, FVector(0.02f, 0.7f, 0.45f)), false);
		if (Kind < 0.6f)
			for (int32 L = 0; L < 2; ++L)
				Ink->AddInstance(FTransform(FRotator(0.f, Yaw, Tilt), C + Fwd * 1.5f + FVector(0.f, 0.f, L == 0 ? 7.f : -9.f),
											FVector(0.01f, Extras.FRandRange(0.4f, 0.6f), 0.09f)), false);
	}
	// A flag on a pole: the standing sections (one in 60) and the odd one elsewhere in the lower bowl.
	else if (Flags && P < 0.014f + (bStanding ? 0.017f : (bUpper ? 0.f : 0.0012f)))
	{
		const FVector Base = At + Fwd * 10.f + FVector(0.f, 0.f, Head - 40.f);
		Poles->AddInstance(FTransform(Face, Base + FVector(0.f, 0.f, 130.f), FVector(0.04f, 0.04f, 2.6f)), false);
		const FRotator Fly(0.f, Yaw + 90.f + Extras.FRandRange(-30.f, 30.f), 0.f);
		const FVector Flag = Base + FVector(0.f, 0.f, 210.f) + Fly.Vector() * 75.f;
		const int32 I = Flags->AddInstance(FTransform(Fly, Flag, FVector(1.5f, 0.03f, 0.95f)), false);
		const FLinearColor C = bAway ? AwayCol : HomeCol, S = Extras.FRand() < 0.5f ? FLinearColor(0.85f, 0.85f, 0.85f) : C * 0.4f;
		const float D[7] = {C.R, C.G, C.B, S.R, S.G, S.B, Extras.FRand()};
		Flags->SetCustomData(I, MakeArrayView(D, 7), false);
	}
	// A phone out, about one fan in 150: its flash goes off now and then at night.
	else if (Flashes && !bUpper && P > 0.993f)
	{
		const int32 I = Flashes->AddInstance(FTransform(Face, At + Fwd * 25.f + FVector(0.f, 0.f, Head - 10.f), FVector(0.07f)), false);
		Flashes->SetCustomData(I, {Extras.FRand()}, false);
	}
}

void FootballCrowd::FBuilder::Person(const FVector& At, float Yaw, const FLinearColor& Shirt, int32 Side, bool bStanding, float Scale)
{
	const float P = Rng.FRand();
	UInstancedStaticMeshComponent* C = Near[P < 0.45f ? 0 : P < 0.7f ? 1 : 2];
	const int32 I = C->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), At, FVector(Scale)), false);
	const float Data[7] = {float(Side) + (Side < 2 ? 0.25f : 0.f), Rng.FRand(), Rng.FRand(), bStanding ? 1.f : 0.f, Shirt.R, Shirt.G, Shirt.B}; // (+0.25: never leave, v2 step 6)
	C->SetCustomData(I, MakeArrayView(Data, 7), false);
}

void FootballCrowd::FBuilder::Finish()
{
	for (UInstancedStaticMeshComponent* C : {Near[0], Near[1], Near[2], Far, Signs[0], Signs[1], Signs[2], Ink, Poles, Flags, Flashes})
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

namespace
{
void SetScalar(UWorld* World, const TCHAR* Name, float V, float& Was)
{
	UMaterialParameterCollection* C = Mpc();
	if (!World || !C || FMath::Abs(V - Was) < 0.002f) return;
	UKismetMaterialLibrary::SetScalarParameterValue(World, C, Name, V);
	Was = V;
}
}

void FootballCrowd::SetLeave(UWorld* World, float Home, float Away)
{
	static float Was[2] = {-1.f, -1.f};
	SetScalar(World, TEXT("HomeLeave"), FMath::Clamp(Home, 0.f, 1.f), Was[0]);
	SetScalar(World, TEXT("AwayLeave"), FMath::Clamp(Away, 0.f, 1.f), Was[1]);
}

void FootballCrowd::SetFlash(UWorld* World, float Busy)
{
	static float Was = -1.f;
	SetScalar(World, TEXT("Flash"), FMath::Max(0.f, Busy), Was);
}
