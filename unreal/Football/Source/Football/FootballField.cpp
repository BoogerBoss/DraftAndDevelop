#include "FootballField.h"
#include "FootballWeather.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/TextRenderActor.h"
#include "Math/RandomStream.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Engine/Texture2D.h"
#include "FootballCrowd.h"
#include "FootballLighting.h"
#include "FootballStadiums.h"
#include "FootballTeams.h"
#include "Dom/JsonObject.h"

namespace
{
bool GTurfAsked = false; // -FootballTurf= given: the ground's surface doesn't change it
bool GWearAsked = false, GWetAsked = false; // (v2 step 7) -FootballWear= / -FootballWet= fix them for the whole game
float GProgress = 0.f;

FootballField::FFieldStyle& MutableStyle()
{
	static FootballField::FFieldStyle S = [] {
		using FFieldStyle = FootballField::FFieldStyle;
		FFieldStyle St;
		const TCHAR* Cmd = FCommandLine::Get();
		St.bPainted = !FParse::Param(Cmd, TEXT("FootballOldField"));
		St.bCollegeHashes = FParse::Param(Cmd, TEXT("FootballCollegeHashes"));
		FString Turf;
		GTurfAsked = FParse::Value(Cmd, TEXT("FootballTurf="), Turf);
		if (GTurfAsked) St.bArtificial = Turf.Equals(TEXT("artificial"), ESearchCase::IgnoreCase);
		GWearAsked = FParse::Value(Cmd, TEXT("FootballWear="), St.Wear);
		GWetAsked = FParse::Value(Cmd, TEXT("FootballWet="), St.Wet);
		FParse::Value(Cmd, TEXT("FootballStripes="), St.Stripes);
		St.Wear = FMath::Clamp(St.Wear, 0.f, 1.5f);
		St.Wet = FMath::Clamp(St.Wet, 0.f, 1.f);
		St.Stripes = FMath::Clamp(St.Stripes, 0.f, 0.3f);
		return St;
	}();
	return S;
}
} // namespace

const FootballField::FFieldStyle& FootballField::Style()
{
	return MutableStyle();
}

void FootballField::SetGameProgress(float T)
{
	GProgress = FMath::Clamp(T, 0.f, 1.f);
}

float FootballField::GameProgress()
{
	return GProgress;
}

float FootballField::PlayersWet()
{
	const FFieldStyle& St = Style();
	if (GWetAsked) return St.Wet;
	const FootballWeather::EWeather Weather = FootballWeather::Current();
	if (Weather == FootballWeather::EWeather::Rain) return 0.45f + 0.55f * GProgress;
	if (Weather == FootballWeather::EWeather::Snow) return 0.25f + 0.25f * GProgress;
	return 0.f;
}

void FootballField::SetSurface(bool bArtificial)
{
	FFieldStyle& S = MutableStyle();
	if (!GTurfAsked) S.bArtificial = bArtificial;
}

void FootballField::SetupBall(UStaticMeshComponent* Ball, UObject* Outer)
{
	if (UStaticMesh* Football = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Art/Ball/SM_Football.SM_Football")))
	{
		Ball->SetStaticMesh(Football);
		Ball->SetRelativeScale3D(FVector(1.f));
		return;
	}
	if (UStaticMesh* Sphere = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")))
	{
		Ball->SetStaticMesh(Sphere);
		Ball->SetRelativeScale3D(FVector(0.28f, 0.18f, 0.18f)); // 28 x 18 cm
		Ball->SetMaterial(0, MakeColour(Outer, FLinearColor(0.32f, 0.13f, 0.04f)));
	}
}

UMaterialInstanceDynamic* FootballField::MakeColour(UObject* Outer, const FLinearColor& Colour)
{
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!Base) return nullptr;
	UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Base, Outer);
	Mid->SetVectorParameterValue(TEXT("Color"), Colour);
	return Mid;
}

TArray<AActor*> FootballField::SpawnGame(UWorld* World, int32 Yardline, int32 ToGo, const FLinearColor& OwnEndZone, const FLinearColor& TheirEndZone,
										 bool bScrimmageLines)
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
	// Turf from end line to end line and 15 yd beyond (with collision, for ragdolls), and the end zones.
	const float Len = 120.f * Yard;
	const FFieldStyle& St = Style();
	UMaterialInterface* Turf = St.bPainted ? LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Turf.M_Turf")) : nullptr;
	Place(FVector(X(50.f), 0.f, -47.f), FVector((Len + 30.f * Yard) / 100.f, 70.f, 0.98f), FLinearColor(0.05f, 0.22f, 0.07f), true);
	if (Turf)
	{
		// The painted turf (stadium plan steps 1-2): one material shading the box's top by world position, every mark of
		// Rule 1 in its mask (art/stadium/make_field_marks.py), the end zones in the teams' colours, mowing bands, wear.
		UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Turf, Out.Last());
		Mid->SetVectorParameterValue(TEXT("FieldCenter"), FLinearColor(X(50.f), 0.f, 0.f, 0.f));
		Mid->SetVectorParameterValue(TEXT("OwnZone"), OwnEndZone);
		Mid->SetVectorParameterValue(TEXT("TheirZone"), TheirEndZone);
		// Turf v2 (stadium v2 step 7): the wear builds over the game (under half of it at kickoff, half as much again by the
		// end), rain soaks in, snow lies on it - trampled through where it wears, swept off the lines (M_Turf's Snow).
		const FootballWeather::EWeather Weather = FootballWeather::Current();
		const float T = GProgress;
		const float Wear = GWearAsked ? St.Wear : St.Wear * (0.45f + 1.1f * T);
		const float Wet = GWetAsked ? St.Wet : Weather == FootballWeather::EWeather::Rain ? 0.35f + 0.5f * T : Weather == FootballWeather::EWeather::Snow ? 0.2f : St.Wet;
		Mid->SetScalarParameterValue(TEXT("Wear"), Wear);
		Mid->SetScalarParameterValue(TEXT("Wet"), Wet);
		Mid->SetScalarParameterValue(TEXT("Snow"), Weather == FootballWeather::EWeather::Snow && !St.bArtificial ? 0.6f + 0.3f * T : Weather == FootballWeather::EWeather::Snow ? 0.35f : 0.f);
		Mid->SetScalarParameterValue(TEXT("Stripes"), St.Stripes);
		Mid->SetScalarParameterValue(TEXT("Artificial"), St.bArtificial ? 1.f : 0.f);
		if (St.bArtificial) Mid->SetVectorParameterValue(TEXT("GrassTint"), FLinearColor(0.035f, 0.15f, 0.04f));
		if (St.bCollegeHashes)
			if (UTexture2D* College = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Art/Stadium/Textures/T_FieldMarks_College.T_FieldMarks_College")))
				Mid->SetTextureParameterValue(TEXT("Marks"), College);
		Cast<AStaticMeshActor>(Out.Last())->GetStaticMeshComponent()->SetMaterial(0, Mid);
		// The pylons: orange, 4 x 4 in, 18 in tall, at the inside corners of each end zone (goal line and end line on
		// both sidelines).
		const FLinearColor Orange(1.f, 0.22f, 0.02f);
		for (const float Line : {X(0.f), X(-10.f), X(100.f), X(110.f)})
		{
			const float Into = Line < X(50.f) ? -1.f : 1.f; // toward the end zone's inside
			const float AtX = (Line == X(0.f) || Line == X(100.f)) ? Line + Into * 5.f : Line - Into * 5.f;
			for (const float Side : {-1.f, 1.f})
				Place(FVector(AtX, Side * (HalfWidth + 5.f), 2.f + 23.f), FVector(0.10f, 0.10f, 0.46f), Orange, false);
		}
	}
	else
	{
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
	}
	// Goalposts on the end lines: the crossbar 10 ft up, uprights 18 ft 6 in apart and 35 ft above
	// the bar, on a post set back 2 yd (the gooseneck). Painted field: the post padded 6 ft up in the end zone's colour.
	const FLinearColor Gold(0.95f, 0.8f, 0.1f);
	for (const float EndLine : {X(-10.f), X(110.f)})
	{
		const float Back = EndLine < X(50.f) ? -1.f : 1.f;
		Place(FVector(EndLine + Back * 2.f * Yard, 0.f, 152.f), FVector(0.15f, 0.15f, 3.05f), Gold, false);
		if (Turf)
			Place(FVector(EndLine + Back * 2.f * Yard, 0.f, 2.f + 91.5f), FVector(0.46f, 0.46f, 1.83f),
				  (Back < 0.f ? OwnEndZone : TheirEndZone) * 0.6f, false);
		Place(FVector(EndLine + Back * Yard, 0.f, 300.f), FVector(2.f * Yard / 100.f, 0.12f, 0.12f), Gold, false);
		Place(FVector(EndLine, 0.f, 305.f), FVector(0.12f, 5.64f, 0.12f), Gold, false);
		for (const float Side : {-1.f, 1.f})
		{
			Place(FVector(EndLine, Side * 282.f, 305.f + 533.f), FVector(0.1f, 0.1f, 10.67f), Gold, false);
		}
	}
	if (!bScrimmageLines) return Out;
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

// ---------------------------------------------------------------------------------------------
// The painting and the stadium (3D roadmap step 1).

namespace
{
const float kYard = 91.44f;
const float kSuiteHeight = 650.f; // the suites' glass, two storeys (step 5)
const float kHalfWidth = 2438.f; // 53 1/3 yards

ATextRenderActor* PaintText(UWorld* World, const FString& Text, const FVector& At, const FVector& Up, float Size, const FLinearColor& Colour)
{
	ATextRenderActor* A = World->SpawnActor<ATextRenderActor>(At, FRotationMatrix::MakeFromXZ(FVector::UpVector, Up).Rotator());
	if (!A) return nullptr;
	UTextRenderComponent* T = A->GetTextRender();
	T->SetText(FText::FromString(Text));
	T->SetHorizontalAlignment(EHTA_Center);
	T->SetVerticalAlignment(EVRTA_TextCenter);
	T->SetWorldSize(Size);
	T->SetTextRenderColor(Colour.ToFColor(true));
	T->SetCastShadow(false);
	T->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	return A;
}

// The turf names (bowl extras): the atlas art/stadium/make_field_names.py bakes (T_FieldNames, M_FieldName) and its index
// data/stadiums/field-names.json, read once.
struct FNameAtlas
{
	TMap<FString, int32> Cell;
	TArray<float> Used;
	float Cols = 4.f, CellV = 0.f, Aspect = 8.f, Caps = 86.f / 120.f; // cells a row; a cell's share of the height; width / height; capitals / cell
};
const FNameAtlas& NameAtlas()
{
	static const FNameAtlas A = [] {
		FNameAtlas R;
		const TSharedPtr<FJsonObject> J = FootballTeams::ReadData(TEXT("stadiums/field-names.json"));
		const TArray<TSharedPtr<FJsonValue>>* Names = nullptr;
		const TArray<TSharedPtr<FJsonValue>>* Used = nullptr;
		const TArray<TSharedPtr<FJsonValue>>* Size = nullptr;
		const TArray<TSharedPtr<FJsonValue>>* CellPx = nullptr;
		if (!J || !J->TryGetArrayField(TEXT("names"), Names) || !J->TryGetArrayField(TEXT("used"), Used) || !J->TryGetArrayField(TEXT("size"), Size) ||
			!J->TryGetArrayField(TEXT("cell"), CellPx) || Names->Num() != Used->Num() || Size->Num() < 2 || CellPx->Num() < 2)
			return R;
		R.Cols = float(J->GetNumberField(TEXT("cols")));
		const float W = float((*CellPx)[0]->AsNumber()), H = float((*CellPx)[1]->AsNumber());
		R.CellV = H / float((*Size)[1]->AsNumber());
		R.Aspect = W / H;
		R.Caps = 86.f / H;
		for (int32 i = 0; i < Names->Num(); ++i)
		{
			R.Cell.Add((*Names)[i]->AsString(), i);
			R.Used.Add(float((*Used)[i]->AsNumber()));
		}
		return R;
	}();
	return A;
}

// A name painted flat on the turf from the atlas: its capitals CapHeight tall, its top toward Up, at most MaxWidth long
// (shrunk to fit); nullptr when it isn't in the atlas (then it is text, as before).
AStaticMeshActor* PaintName(UWorld* World, const FString& Text, const FVector& At, const FVector& Up, float CapHeight, float MaxWidth, const FLinearColor& Colour,
	const FLinearColor& Outline = FLinearColor(0.015f, 0.015f, 0.02f)) // (v2 step 7: the letters' outline)
{
	const FNameAtlas& A = NameAtlas();
	const int32* Index = A.Cell.Find(Text.ToUpper());
	UMaterialInterface* Mat = Index ? LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_FieldName.M_FieldName")) : nullptr;
	UStaticMesh* Plane = Mat ? LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")) : nullptr;
	if (!Plane) return nullptr;
	float H = CapHeight / A.Caps;
	float W = H * A.Aspect * A.Used[*Index];
	if (W > MaxWidth) H *= MaxWidth / W, W = MaxWidth;
	AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(At, FRotationMatrix::MakeFromXZ(Up, FVector::UpVector).Rotator());
	if (!Actor) return nullptr;
	Actor->SetMobility(EComponentMobility::Movable);
	UStaticMeshComponent* C = Actor->GetStaticMeshComponent();
	C->SetStaticMesh(Plane);
	C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	C->SetCastShadow(false);
	UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(Mat, Actor);
	M->SetScalarParameterValue(TEXT("NameIndex"), float(*Index));
	M->SetScalarParameterValue(TEXT("Cols"), A.Cols);
	M->SetScalarParameterValue(TEXT("CellV"), A.CellV);
	M->SetScalarParameterValue(TEXT("Used"), A.Used[*Index]);
	M->SetVectorParameterValue(TEXT("Colour"), Colour);
	M->SetVectorParameterValue(TEXT("Outline"), Outline);
	C->SetMaterial(0, M);
	Actor->SetActorScale3D(FVector(H / 100.f, W / 100.f, 1.f));
	return Actor;
}

// The city round a city or waterfront ground (stadium v2 step 1). Out to about 1.2 km past the rim: a street grid (140 m blocks,
// 18 m streets) with street lights and moving traffic at dusk and night, a parking plaza round the bowl, and on every block
// buildings whose height follows the stadium file's skyline (a downtown at its bearing and distance, the tallest tower,
// how packed); setbacks, roof boxes and masts on the tall ones. Beyond, lower towers to the haze. Water: the city only off
// the sidelines, the ends open onto the water. Every building is a cube in M_Building (walls, a window grid, a share lit at
// night; make_city_materials.py), placed in mirrored pairs like the rest; the traffic is M_Traffic on long thin boxes.
template <typename FShapes>
void BuildCity(AActor* Root, USceneComponent* Scene, const FFootballStadium& G, float Outer, float OuterX, FShapes& Shapes, FRandomStream& Rng)
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UMaterialInterface* BuildingMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Building.M_Building"));
	UMaterialInterface* TrafficMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Traffic.M_Traffic"));
	UMaterialInterface* GlowMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Glow.M_Glow"));
	if (!Cube || !Cylinder) return;
	const bool bWater = G.Around == FFootballStadium::EAround::Water;
	const FootballLighting::EPreset Pre = FootballLighting::Preset();
	const bool bNight = Pre == FootballLighting::EPreset::Night, bDusk = Pre == FootballLighting::EPreset::Dusk;
	const bool bLit = bNight || bDusk;

	if (bWater)
	{
		UInstancedStaticMeshComponent* Sea = Shapes(Cube, FLinearColor(0.012f, 0.03f, 0.045f));
		// (v2) over the land, not under it (it was hidden but for the horizon): from 250 m past the bowl to the land's 4 km edge,
		// where the frame's water tiles take over.
		const float X0 = Outer + 25000.f, X1 = 400000.f;
		for (const float S : {-1.f, 1.f})
			Sea->AddInstance(FTransform(FRotator::ZeroRotator, FVector(S * (X0 + X1) * 0.5f, 0.f, -15.f), FVector((X1 - X0) / 100.f, 8000.f, 0.2f)), false);
	}

	// The buildings: one instanced cube, nine custom floats each (M_Building's header).
	UInstancedStaticMeshComponent* Blocks = Shapes(Cube, FLinearColor(0.2f, 0.2f, 0.2f));
	Blocks->SetNumCustomDataFloats(9);
	if (BuildingMat)
	{
		UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(BuildingMat, Root);
		M->SetScalarParameterValue(TEXT("Glow"), bNight ? 2.2f : bDusk ? 0.9f : 0.f);
		FootballLighting::TrackGlow(M, TEXT("Glow"), 0.9f, 2.2f); // (the sunset preset: brighter as night falls)
		Blocks->SetMaterial(0, M);
	}
	const FLinearColor Walls[] = {{0.30f, 0.30f, 0.31f}, {0.42f, 0.38f, 0.32f}, {0.12f, 0.14f, 0.17f}, {0.22f, 0.12f, 0.09f},
								  {0.50f, 0.49f, 0.46f}, {0.08f, 0.09f, 0.11f}, {0.35f, 0.33f, 0.30f}};
	// A box standing on the ground at (X, Y) (bottom at Z0), W x D x H cm, and its mirror. Lit < 0: no windows.
	auto Building = [&](float X, float Y, float Z0, float Yaw, float W, float D, float H, const FLinearColor& C, float Lit) {
		const float Seed = Rng.FRand();
		const FVector S(W / 100.f, D / 100.f, H / 100.f);
		for (int32 m = 0; m < 2; ++m)
		{
			const float F = m == 0 ? 1.f : -1.f;
			const int32 I = Blocks->AddInstance(FTransform(FRotator(0.f, Yaw + (m ? 180.f : 0.f), 0.f), FVector(X * F, Y * F, Z0 + H * 0.5f), S), false);
			Blocks->SetCustomData(I, {C.R, C.G, C.B, Seed, F, W, D, H, Lit}, false);
		}
	};
	UInstancedStaticMeshComponent* Masts = nullptr;
	if (bLit && GlowMat)
	{
		Masts = Shapes(Cube, FLinearColor::White);
		UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(GlowMat, Root);
		M->SetVectorParameterValue(TEXT("Colour"), FLinearColor(1.f, 0.05f, 0.03f));
		M->SetScalarParameterValue(TEXT("Intensity"), 12.f);
		Masts->SetMaterial(0, M);
	}
	// A building with its roofline: a setback on the taller ones, a roof box, a mast (a red light on top at night) on towers.
	auto Tower = [&](float X, float Y, float Yaw, float W, float D, float H) {
		const FLinearColor C = Walls[Rng.RandHelper(UE_ARRAY_COUNT(Walls))];
		const float Lit = Rng.FRandRange(0.18f, 0.45f);
		float Top = H;
		if (H > 6000.f && Rng.FRand() < 0.5f)
		{
			const float Low = H * Rng.FRandRange(0.55f, 0.8f), S = Rng.FRandRange(0.55f, 0.8f);
			Building(X, Y, -70.f, Yaw, W, D, Low + 70.f, C, Lit);
			Building(X, Y, Low, Yaw, W * S, D * S, H - Low, C, Lit);
			W *= S, D *= S;
		}
		else
			Building(X, Y, -70.f, Yaw, W, D, H + 70.f, C, Lit);
		const FLinearColor Roof(0.18f, 0.18f, 0.19f);
		if (H > 2500.f) Building(X, Y, Top, Yaw, W * Rng.FRandRange(0.25f, 0.45f), D * Rng.FRandRange(0.25f, 0.45f), Rng.FRandRange(350.f, 800.f), Roof, -1.f);
		if (H > 16000.f && Rng.FRand() < 0.45f)
		{
			const float M = H * Rng.FRandRange(0.08f, 0.16f);
			Building(X, Y, Top, Yaw, 90.f, 90.f, M, Roof, -1.f);
			if (Masts)
				for (int32 m = 0; m < 2; ++m)
					Masts->AddInstance(FTransform(FRotator::ZeroRotator, FVector(m ? -X : X, m ? -Y : Y, Top + M + 60.f), FVector(1.6f)), false);
		}
	};

	// Where the grid goes: past the plaza, inside the city's edge, and (water) off the sidelines.
	const float Pitch = 14000.f, Street = 1800.f;
	const float Plaza = OuterX + 9000.f, Edge = FMath::Max(OuterX + 110000.f, G.SkyDistance + 70000.f); // (the grid reaches past downtown)
	auto InCity = [&](float X, float Y) {
		const float R = FMath::Sqrt(X * X + Y * Y);
		if (R < Plaza || R > Edge) return false;
		return !bWater || FMath::Abs(Y) > FMath::Abs(X) * 0.84f; // (water: within 50 degrees of the sideline's normal)
	};

	// The plaza: an asphalt disc under the bowl, parked cars round it.
	Shapes(Cylinder, FLinearColor(0.035f, 0.036f, 0.04f))->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0.f, 0.f, -22.f), FVector(Plaza / 50.f, Plaza / 50.f, 0.06f)), false);
	{
		const FLinearColor Paint[] = {{0.5f, 0.5f, 0.52f}, {0.04f, 0.04f, 0.045f}, {0.35f, 0.04f, 0.03f}, {0.08f, 0.12f, 0.3f}, {0.6f, 0.6f, 0.6f}, {0.2f, 0.2f, 0.22f}};
		TArray<UInstancedStaticMeshComponent*> Cars;
		for (const FLinearColor& P : Paint) Cars.Add(Shapes(Cube, P));
		for (float Y = 0.f; Y < Plaza; Y += 1700.f)
			for (int32 Row = 0; Row < 2; ++Row)
				for (float X = -Plaza; X < Plaza; X += 270.f)
				{
					const float Yr = Y + Row * 520.f;
					const float R = FMath::Sqrt(X * X + Yr * Yr);
					if ((FMath::Abs(X) < OuterX + 1500.f && Yr < Outer + 1500.f) || R > Plaza - 600.f || Rng.FRand() > 0.7f) continue;
					if (Yr == 0.f && X < 0.f) continue;
					UInstancedStaticMeshComponent* C = Cars[Rng.RandHelper(Cars.Num())];
					for (int32 m = 0; m < 2; ++m)
						C->AddInstance(FTransform(FRotator(0.f, 90.f, 0.f), FVector(m ? -X : X, m ? -Yr : Yr, 55.f), FVector(4.5f, 1.9f, 1.5f)), false);
				}
	}

	// The streets: every grid line, cut into the runs that lie in the city; each with lights along both kerbs and two lanes of
	// traffic. (The grid is symmetric through midfield, so every line is placed once; it is its own mirror's partner.)
	UInstancedStaticMeshComponent* Roads = Shapes(Cube, FLinearColor(0.022f, 0.023f, 0.026f));
	UInstancedStaticMeshComponent* Lamps = nullptr;
	UInstancedStaticMeshComponent* Lanes[2] = {nullptr, nullptr};
	if (bLit && GlowMat)
	{
		Lamps = Shapes(Cube, FLinearColor::White);
		UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(GlowMat, Root);
		M->SetVectorParameterValue(TEXT("Colour"), FLinearColor(1.f, 0.62f, 0.3f));
		M->SetScalarParameterValue(TEXT("Intensity"), bNight ? 9.f : 4.f);
		Lamps->SetMaterial(0, M);
	}
	if (bLit && TrafficMat)
		for (int32 k = 0; k < 2; ++k)
		{
			Lanes[k] = Shapes(Cube, FLinearColor::White);
			Lanes[k]->SetNumCustomDataFloats(5);
			UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(TrafficMat, Root);
			M->SetVectorParameterValue(TEXT("Colour"), k == 0 ? FLinearColor(1.f, 0.92f, 0.75f) : FLinearColor(1.f, 0.06f, 0.03f));
			M->SetScalarParameterValue(TEXT("Intensity"), k == 0 ? 25.f : 14.f);
			Lanes[k]->SetMaterial(0, M);
		}
	const int32 N = FMath::CeilToInt(Edge / Pitch);
	for (int32 Axis = 0; Axis < 2; ++Axis)
		for (int32 k = -N; k < N; ++k)
		{
			const float C = (k + 0.5f) * Pitch;
			// Walk the line in 10 m steps and keep the runs inside the city.
			float RunStart = 0.f;
			bool bIn = false;
			for (float T = -Edge; T <= Edge + 1000.f; T += 1000.f)
			{
				const bool bHere = T <= Edge && (Axis == 0 ? InCity(C, T) : InCity(T, C));
				if (bHere && !bIn) RunStart = T;
				if (!bHere && bIn && T - RunStart > 3000.f)
				{
					const float Len = T - RunStart, Mid = RunStart + Len * 0.5f;
					const FVector At = Axis == 0 ? FVector(C, Mid, -20.f) : FVector(Mid, C, -20.f);
					const float Yaw = Axis == 0 ? 90.f : 0.f;
					Roads->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), At, FVector(Len / 100.f, Street / 100.f, 0.1f)), false);
					const FVector Side = Axis == 0 ? FVector(1.f, 0.f, 0.f) : FVector(0.f, 1.f, 0.f);
					const FVector Along = Axis == 0 ? FVector(0.f, 1.f, 0.f) : FVector(1.f, 0.f, 0.f);
					if (Lamps)
						for (float S = 400.f; S < Len - 400.f; S += 3200.f)
							for (int32 Kerb = -1; Kerb <= 1; Kerb += 2)
								Lamps->AddInstance(FTransform(FRotator::ZeroRotator, At + Along * (S - Len * 0.5f) + Side * (Kerb * (Street * 0.5f + 150.f)) + FVector(0.f, 0.f, 820.f), FVector(0.7f)), false);
					for (int32 L = 0; L < 2; ++L)
						if (Lanes[L])
						{
							// Lane 0 (headlights) one way on one side, lane 1 (tail lights) the other way on the other.
							const int32 I = Lanes[L]->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), At + Side * (L ? -420.f : 420.f) + FVector(0.f, 0.f, 70.f), FVector(Len / 100.f, 1.6f, 1.1f)), false);
							Lanes[L]->SetCustomData(I, {Len, float(Rng.FRandRange(2200.f, 4200.f)), (L ? -1.f : 1.f) * float(Rng.FRandRange(1100.f, 1600.f)), Rng.FRand() * 10.f, float(Rng.FRandRange(0.35f, 0.7f))}, false);
						}
				}
				bIn = bHere;
			}
		}

	// The blocks: half the grid (the other half is the mirror), each built up by how near downtown it lies.
	const FVector2D Down = FVector2D(FMath::Cos(FMath::DegreesToRadians(G.SkyBearing)), FMath::Sin(FMath::DegreesToRadians(G.SkyBearing))) * G.SkyDistance;
	const float Sigma = 32000.f, Use = Pitch - Street - 600.f;
	UInstancedStaticMeshComponent* Parks = Shapes(Cube, FLinearColor(0.03f, 0.065f, 0.025f));
	for (int32 j = 0; j <= N; ++j)
		for (int32 i = -N; i <= N; ++i)
		{
			if (j == 0 && i <= 0) continue;
			const float X = i * Pitch, Y = j * Pitch, Hf = Use * 0.5f;
			if (!InCity(X, Y) || !InCity(X - Hf, Y - Hf) || !InCity(X + Hf, Y - Hf) || !InCity(X - Hf, Y + Hf) || !InCity(X + Hf, Y + Hf)) continue;
			const FVector2D P(X, Y);
			const float W = FMath::Max(FMath::Exp(-FVector2D::DistSquared(P, Down) / (2.f * Sigma * Sigma)), FMath::Exp(-FVector2D::DistSquared(P, -Down) / (2.f * Sigma * Sigma)));
			if (Rng.FRand() < 0.08f / G.SkyDensity)
			{
				Parks->AddInstance(FTransform(FRotator::ZeroRotator, FVector(X, Y, -18.f), FVector(Use / 100.f, Use / 100.f, 0.1f)), false);
				Parks->AddInstance(FTransform(FRotator::ZeroRotator, FVector(-X, -Y, -18.f), FVector(Use / 100.f, Use / 100.f, 0.1f)), false);
				continue;
			}
			const float TowerH = G.SkyTallest * FMath::Pow(W, 1.3f) * Rng.FRandRange(0.5f, 1.f);
			if (TowerH > 7000.f)
			{
				// Downtown: a tower (or two) on a podium.
				const int32 Count = TowerH < G.SkyTallest * 0.6f && Rng.FRand() < 0.4f ? 2 : 1;
				Building(X, Y, -70.f, 0.f, Use, Use, Rng.FRandRange(1200.f, 2200.f), Walls[Rng.RandHelper(UE_ARRAY_COUNT(Walls))], 0.3f);
				for (int32 t = 0; t < Count; ++t)
				{
					const float S = Count == 1 ? Rng.FRandRange(0.45f, 0.7f) : Rng.FRandRange(0.32f, 0.45f);
					const float Ox = Count == 1 ? 0.f : (t ? 1.f : -1.f) * Use * 0.24f;
					Tower(X + Ox, Y, 0.f, Use * S, Use * S * Rng.FRandRange(0.7f, 1.f), TowerH * (t ? Rng.FRandRange(0.6f, 0.9f) : 1.f));
				}
				continue;
			}
			// Elsewhere: up to four buildings, one a quarter, lower further out.
			const float Far = (P.Size() - Plaza) / (Edge - Plaza);
			for (int32 q = 0; q < 4; ++q)
			{
				if (Rng.FRand() > 0.55f + 0.35f * G.SkyDensity - 0.3f * Far) continue;
				const float Qx = X + ((q & 1) ? 0.25f : -0.25f) * Use, Qy = Y + ((q & 2) ? 0.25f : -0.25f) * Use;
				const float Bw = Use * 0.5f * Rng.FRandRange(0.6f, 0.92f), Bd = Use * 0.5f * Rng.FRandRange(0.6f, 0.92f);
				const float H = FMath::Max(TowerH, Rng.FRandRange(900.f, 3200.f) * (0.6f + 0.5f * G.SkyDensity) * (1.f - 0.5f * Far));
				Tower(Qx, Qy, 0.f, Bw, Bd, H);
			}
		}

	// Beyond the grid: lower towers out to the haze (water: off the sidelines only).
	for (int32 i = 0; i < (bWater ? 30 : 60); ++i)
	{
		const float A = FMath::DegreesToRadians(bWater ? Rng.FRandRange(50.f, 130.f) : Rng.FRandRange(0.f, 180.f));
		const float D = Rng.FRandRange(Edge + 8000.f, Edge + 90000.f);
		const float W = Rng.FRandRange(2500.f, 6000.f);
		Tower(FMath::Cos(A) * D, FMath::Sin(A) * D, Rng.FRandRange(0.f, 90.f), W, W * Rng.FRandRange(0.6f, 1.2f), Rng.FRandRange(1500.f, 7000.f) * (0.5f + 0.5f * G.SkyDensity));
	}
	Blocks->MarkRenderStateDirty();
	for (UInstancedStaticMeshComponent* L : Lanes)
		if (L) L->MarkRenderStateDirty();
	UE_LOG(LogTemp, Display, TEXT("Football city: %d building boxes, %d street runs, %d lamps, tallest %.0f m, downtown %.0f deg at %.0f m"),
		   Blocks->GetInstanceCount(), Roads->GetInstanceCount(), Lamps ? Lamps->GetInstanceCount() : 0, G.SkyTallest / 100.f, G.SkyBearing, G.SkyDistance / 100.f);
}

// What's round a ground (step 6, the stadium file's "around"): the land under and beyond the bowl and, past it, a city, woods,
// hills, mountains, water or desert. The stadium turns 180 degrees with the ball (PlaceStadium), so everything is placed in
// pairs mirrored through midfield: the view out stays the same whichever way the play goes. Seen only from high, wide views
// (and over a low rim); no shadows.
void BuildSurroundings(AActor* Root, USceneComponent* Scene, const FFootballStadium& G, float Outer, float OuterX)
{
	using EA = FFootballStadium::EAround;
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Cone = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
	UStaticMesh* Sphere = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (!Cube || !Cone || !Sphere) return;
	auto Shapes = [&](UStaticMesh* Mesh, const FLinearColor& Colour) {
		UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(Root);
		C->SetMobility(EComponentMobility::Movable);
		C->SetupAttachment(Scene);
		C->SetStaticMesh(Mesh);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(false);
		C->SetMaterial(0, FootballField::MakeColour(Root, Colour));
		C->RegisterComponent();
		return C;
	};
	// One at (X, Y) and its mirror at (-X, -Y). Size in cm (the engine shapes are 100 cm; a cone's or sphere's middle at Z).
	auto Pair = [](UInstancedStaticMeshComponent* C, float X, float Y, float Z, float Yaw, const FVector& Size) {
		C->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), FVector(X, Y, Z), Size / 100.f), false);
		C->AddInstance(FTransform(FRotator(0.f, Yaw + 180.f, 0.f), FVector(-X, -Y, Z), Size / 100.f), false);
	};
	FRandomStream Rng(int32(GetTypeHash(G.Slot)) + 5);
	// A spot RMin..RMax from midfield in the half-turn A0..A1 (degrees; mirrored for the other half).
	auto Spot = [&](float RMin, float RMax, float A0 = 0.f, float A1 = 180.f) {
		const float A = FMath::DegreesToRadians(Rng.FRandRange(A0, A1));
		const float D = Rng.FRandRange(RMin, RMax);
		return FVector2D(FMath::Cos(A) * D, FMath::Sin(A) * D);
	};

	// The land: pavement round a city ground (its streets on it, v2), sand in the desert, grass elsewhere; 8 km across, its top
	// 25 cm under the apron.
	const FLinearColor Land = G.Around == EA::City || G.Around == EA::Water ? FLinearColor(0.07f, 0.07f, 0.072f)
							  : G.Around == EA::Desert ? FLinearColor(0.30f, 0.22f, 0.13f)
													   : FLinearColor(0.035f, 0.07f, 0.03f);
	Shapes(Cube, Land)->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0.f, 0.f, -75.f), FVector(8000.f, 8000.f, 1.f)), false);
	// (v2) a frame of four tiles from 4 km out to 30 km, a little lower; never one huge box, whose far corners would ruin the depth
	// of everything near the camera (the field went grey). Water grounds: the end tiles are the water.
	{
		const FLinearColor Sea(0.012f, 0.03f, 0.045f);
		UInstancedStaticMeshComponent* Far = Shapes(Cube, Land);
		UInstancedStaticMeshComponent* Ends = G.Around == EA::Water ? Shapes(Cube, Sea) : Far;
		for (const float S : {-1.f, 1.f})
		{
			Ends->AddInstance(FTransform(FRotator::ZeroRotator, FVector(S * 1700000.f, 0.f, -90.f), FVector(26000.f, 60000.f, 1.f)), false);
			Far->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0.f, S * 1700000.f, -90.f), FVector(8000.f, 26000.f, 1.f)), false);
		}
	}

	switch (G.Around)
	{
	case EA::City:
	case EA::Water:
		BuildCity(Root, Scene, G, Outer, OuterX, Shapes, Rng);
		break;
	case EA::Trees:
	case EA::Plain:
	{
		// Woods round the ground (the plain: a few trees, a farm or two, flat to the horizon).
		const bool bWoods = G.Around == EA::Trees;
		UInstancedStaticMeshComponent* Leaves[2] = {Shapes(Sphere, FLinearColor(0.02f, 0.06f, 0.025f)), Shapes(Sphere, FLinearColor(0.035f, 0.075f, 0.03f))};
		for (int32 i = 0; i < (bWoods ? 700 : 80); ++i)
		{
			const FVector2D P = Spot(Outer + 6000.f, Outer + (bWoods ? 90000.f : 150000.f));
			const float H = Rng.FRandRange(900.f, 2000.f), W = H * Rng.FRandRange(0.7f, 1.1f);
			Pair(Leaves[i % 2], P.X, P.Y, H * 0.5f, 0.f, FVector(W, W, H));
		}
		if (!bWoods)
		{
			UInstancedStaticMeshComponent* Barns = Shapes(Cube, FLinearColor(0.25f, 0.07f, 0.05f));
			for (int32 i = 0; i < 8; ++i)
			{
				const FVector2D P = Spot(Outer + 30000.f, Outer + 200000.f);
				Pair(Barns, P.X, P.Y, 400.f, Rng.FRandRange(0.f, 90.f), FVector(2400.f, 1200.f, 900.f));
			}
		}
		break;
	}
	case EA::Hills:
	case EA::Mountains:
	{
		// Hills: green rounded ridges a few km out. Mountains: a ring of peaks 30-90 km out, snow on the tall ones, the haze
		// of the fog on them; a few trees nearer.
		const bool bPeaks = G.Around == EA::Mountains;
		UInstancedStaticMeshComponent* Body = bPeaks ? Shapes(Cone, FLinearColor(0.10f, 0.11f, 0.13f)) : Shapes(Sphere, FLinearColor(0.04f, 0.07f, 0.035f));
		UInstancedStaticMeshComponent* Snow = Shapes(Cone, FLinearColor(0.8f, 0.82f, 0.85f));
		for (int32 i = 0; i < (bPeaks ? 40 : 30); ++i)
		{
			const FVector2D P = bPeaks ? Spot(3000000.f, 9000000.f) : Spot(Outer + 150000.f, Outer + 500000.f);
			if (bPeaks)
			{
				const float H = Rng.FRandRange(150000.f, 400000.f), W = H * Rng.FRandRange(2.2f, 3.5f);
				Pair(Body, P.X, P.Y, H * 0.5f - 70.f, Rng.FRandRange(0.f, 90.f), FVector(W, W * Rng.FRandRange(0.7f, 1.2f), H));
				if (H > 250000.f) Pair(Snow, P.X, P.Y, H - 0.13f * H - 70.f, 0.f, FVector(W * 0.26f, W * 0.26f, H * 0.26f));
			}
			else
			{
				const float H = Rng.FRandRange(8000.f, 25000.f), W = Rng.FRandRange(60000.f, 160000.f);
				Pair(Body, P.X, P.Y, -70.f, Rng.FRandRange(0.f, 180.f), FVector(W, W * Rng.FRandRange(0.4f, 0.8f), 2.f * H));
			}
		}
		UInstancedStaticMeshComponent* Leaves = Shapes(Sphere, FLinearColor(0.02f, 0.06f, 0.025f));
		for (int32 i = 0; i < 200; ++i)
		{
			const FVector2D P = Spot(Outer + 8000.f, Outer + 60000.f);
			const float H = Rng.FRandRange(900.f, 2000.f);
			Pair(Leaves, P.X, P.Y, H * 0.5f, 0.f, FVector(H * 0.8f, H * 0.8f, H));
		}
		break;
	}
	case EA::Desert:
	{
		// Mesas and buttes, flat-topped, red-brown, 5-40 km out.
		UInstancedStaticMeshComponent* Rock[2] = {Shapes(Cube, FLinearColor(0.28f, 0.12f, 0.06f)), Shapes(Cube, FLinearColor(0.34f, 0.18f, 0.09f))};
		for (int32 i = 0; i < 30; ++i)
		{
			const FVector2D P = Spot(500000.f, 4000000.f);
			const float H = Rng.FRandRange(10000.f, 40000.f), W = Rng.FRandRange(30000.f, 200000.f);
			Pair(Rock[i % 2], P.X, P.Y, H * 0.5f - 70.f, Rng.FRandRange(0.f, 90.f), FVector(W, W * Rng.FRandRange(0.3f, 0.8f), H));
		}
		break;
	}
	default: break;
	}
}

} // namespace

void FootballField::PaintGame(UWorld* World, int32 Yardline, const FFieldPaint& Paint, TArray<AActor*>& Out)
{
	if (!World) return;
	auto X = [&](float FieldYard) { return (FieldYard - float(Yardline)) * kYard; };
	const FLinearColor White(0.9f, 0.9f, 0.9f);
	// The numbers: 6 ft tall, their tops 9 yards in from the sideline, the bottom toward it (as painted on an NFL field).
	// The painted turf has its own (with the arrows); text only on the old field.
	const bool bPaintedTurf = Style().bPainted && LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Turf.M_Turf"));
	for (int32 Yd = 10; Yd <= 90 && !bPaintedTurf; Yd += 10)
	{
		const int32 Shown = Yd <= 50 ? Yd : 100 - Yd;
		for (const float Side : {-1.f, 1.f})
		{
			const float Y = Side * (kHalfWidth - 10.f * kYard);
			if (ATextRenderActor* A = PaintText(World, FString::FromInt(Shown), FVector(X(float(Yd)), Y, 3.2f), FVector(0.f, -Side, 0.f), 183.f, White))
				Out.Add(A);
		}
	}
	// The end zones: each name across its end zone, reading from the field of play. On the painted turf it is paint (bowl
	// extras: the names atlas), its capitals 4 yards tall, at most 44 yards long; else text.
	const float NameSize = 4.f * kYard;
	auto EndName = [&](const FString& Name, float FieldYard, const FVector& Up) {
		if (Name.IsEmpty()) return;
		const FVector At(X(FieldYard), 0.f, 3.2f);
		if (bPaintedTurf)
			if (AActor* A = PaintName(World, Name, At, Up, NameSize, 44.f * kYard, White))
			{
				Out.Add(A);
				return;
			}
		if (ATextRenderActor* A = PaintText(World, Name.ToUpper(), At, Up, NameSize, White)) Out.Add(A);
	};
	EndName(Paint.OwnEndZone, -5.f, FVector(1.f, 0.f, 0.f));
	EndName(Paint.TheirEndZone, 105.f, FVector(-1.f, 0.f, 0.f));
	// Midfield: the home logo (step 6, M_FieldLogo: 10 yards across, reading from the press box side), or its name.
	UMaterialInterface* LogoMat = Paint.MidfieldLogo >= 0 ? LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_FieldLogo.M_FieldLogo")) : nullptr;
	UStaticMesh* Plane = LogoMat ? LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")) : nullptr;
	if (Plane)
	{
		const float Toward = Paint.bHomeOffense ? 1.f : -1.f; // the logo's top: toward the home bench (+Y in the stadium's frame)
		AStaticMeshActor* A = World->SpawnActor<AStaticMeshActor>(FVector(X(50.f), 0.f, 3.f), FRotationMatrix::MakeFromXZ(FVector(0.f, Toward, 0.f), FVector::UpVector).Rotator());
		if (A)
		{
			A->SetMobility(EComponentMobility::Movable);
			UStaticMeshComponent* C = A->GetStaticMeshComponent();
			C->SetStaticMesh(Plane);
			C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			C->SetCastShadow(false);
			UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(LogoMat, A);
			M->SetScalarParameterValue(TEXT("LogoIndex"), float(Paint.MidfieldLogo));
			M->SetVectorParameterValue(TEXT("Primary"), Paint.LogoPrimary);
			M->SetVectorParameterValue(TEXT("Secondary"), Paint.LogoSecondary);
			C->SetMaterial(0, M);
			A->SetActorScale3D(FVector(10.f * kYard / 100.f, 10.f * kYard / 100.f, 1.f));
			Out.Add(A);
		}
	}
	else if (!Paint.Midfield.IsEmpty())
	{
		AActor* A = bPaintedTurf ? PaintName(World, Paint.Midfield, FVector(X(50.f), 0.f, 3.1f), FVector(0.f, -1.f, 0.f), 3.f * kYard, 16.f * kYard, Paint.MidfieldColour) : nullptr;
		if (!A) A = PaintText(World, Paint.Midfield.ToUpper(), FVector(X(50.f), 0.f, 3.1f), FVector(0.f, -1.f, 0.f), 3.f * kYard, Paint.MidfieldColour);
		if (A) Out.Add(A);
	}
}

AActor* FootballField::SpawnStadium(UWorld* World, const FLinearColor& HomeColour, const FLinearColor& AwayColour, const FFootballStadium* Ground)
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (!World || !Cube) return nullptr;
	AActor* Root = World->SpawnActor<AActor>(FVector::ZeroVector, FRotator::ZeroRotator);
	if (!Root) return nullptr;
	USceneComponent* Scene = NewObject<USceneComponent>(Root, TEXT("StadiumRoot"));
	Scene->SetMobility(EComponentMobility::Movable);
	Root->SetRootComponent(Scene);
	Scene->RegisterComponent();
	Root->Tags.Add(TEXT("FootballStadium"));

	// The ground (step 6): the team's stadium file, or the plain ground (also with -FootballOldBowl, which builds as before).
	const bool bOldBowl = FParse::Param(FCommandLine::Get(), TEXT("FootballOldBowl"));
	using FS = FFootballStadium;
	const FS G = Ground && !bOldBowl ? *Ground : FootballStadiums::Plain();
	const bool bPlain = G.Slot.IsEmpty();
	FootballLighting::SetIndoor(World, G.Covered()); // a shut roof: the indoor light

	auto MakeIsm = [&](const FLinearColor& Colour, bool bShadow) {
		UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(Root);
		C->SetMobility(EComponentMobility::Movable);
		C->SetupAttachment(Scene);
		C->SetStaticMesh(Cube);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(bShadow);
		C->SetMaterial(0, MakeColour(Root, Colour));
		C->RegisterComponent();
		return C;
	};
	// A box of size Size (cm) at Loc turned Yaw, into an ISM (the cube is 100 cm).
	auto Box = [](UInstancedStaticMeshComponent* C, const FVector& Loc, float Yaw, const FVector& Size) {
		C->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), Loc, Size / 100.f), false);
	};

	UInstancedStaticMeshComponent* Concrete = MakeIsm(G.Concrete, true);
	UInstancedStaticMeshComponent* Facade = MakeIsm(G.Facade, true);
	UInstancedStaticMeshComponent* Apron = MakeIsm(FLinearColor(0.04f, 0.16f, 0.05f), false);
	// The crowd: mostly home colours, a corner of the away team's, the rest in everyday clothes.
	TArray<UInstancedStaticMeshComponent*> Crowd = {
		MakeIsm(HomeColour, false),
		MakeIsm(HomeColour * 0.55f, false),
		MakeIsm(FLinearColor(0.85f, 0.85f, 0.85f), false),
		MakeIsm(FLinearColor(0.08f, 0.08f, 0.09f), false),
		MakeIsm(FLinearColor(0.45f, 0.32f, 0.22f), false),
		MakeIsm(AwayColour, false),
	};
	const float Weights[6] = {0.36f, 0.16f, 0.16f, 0.14f, 0.12f, 0.06f};
	FRandomStream Rng(7);
	// Step 4: animated fans (FootballCrowd) in place of the boxes, unless -FootballOldCrowd.
	TUniquePtr<FootballCrowd::FBuilder> Fans;
	if (FootballCrowd::Enabled()) Fans = MakeUnique<FootballCrowd::FBuilder>(Root, HomeColour, AwayColour);
	const float SeatStep = Fans ? FootballCrowd::SeatSpacing() : 75.f;
	const float SeatFill = Fans ? FootballCrowd::Fill() : 0.88f;

	// The apron round the turf (the turf is 150 x 76 yards; the bowl starts just past it).
	Box(Apron, FVector(0.f, 0.f, -60.f), 0.f, FVector(17000.f, 10600.f, 100.f));

	// The team areas (step 6): on each sideline between the 32-yard lines, from 4 yards off the sideline (the coaches'
	// strip) back 10 yards, a mat in the team's colour with two benches on it; home on one side, the visitors across.
	{
		const float Sideline = 53.333f * 0.5f * 91.44f, Len = 36.f * 91.44f;
		// Painted turf: its coaches' line (yellow, 8 in, 6 ft behind the border: 4 yd off the sideline) is in the turf, so
		// the mats start just behind it and stand a touch above the turf; the old field: a white strip on the mat's edge.
		const bool bPaintedTurf = Style().bPainted && LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Turf.M_Turf"));
		UInstancedStaticMeshComponent* Mats[2] = {MakeIsm(HomeColour * 0.45f, false), MakeIsm(AwayColour * 0.45f, false)};
		UInstancedStaticMeshComponent* Strip = bPaintedTurf ? nullptr : MakeIsm(FLinearColor(0.85f, 0.85f, 0.85f), false);
		UInstancedStaticMeshComponent* Benches = MakeIsm(FLinearColor(0.07f, 0.07f, 0.08f), true);
		for (int32 Side = 0; Side < 2; ++Side)
		{
			const float S = Side == 0 ? 1.f : -1.f;
			const float Near = Sideline + 4.f * 91.44f + (bPaintedTurf ? 30.f : 0.f), Far = Sideline + 14.f * 91.44f;
			Box(Mats[Side], FVector(0.f, S * (Near + Far) * 0.5f, bPaintedTurf ? -7.f : -9.f), 0.f, FVector(Len, Far - Near, 20.f));
			if (Strip) Box(Strip, FVector(0.f, S * (Near - 8.f), -9.5f), 0.f, FVector(Len, 16.f, 20.f)); // the restraining line
			for (int32 B = -1; B <= 1; B += 2)
				Box(Benches, FVector(B * 0.24f * Len, S * (Far - 2.5f * 91.44f), 22.f), 0.f, FVector(0.4f * Len, 55.f, 45.f));
		}
		// (stadium v2 step 4) Sideline life, from the crowd's people (each side's react with its fans' mood; the crew stay
		// calm): on each team's area its players - most standing along the front of the mat watching, some sitting on the
		// benches - and its coaches on the front edge; the home team's cheerleaders on the apron near each end, both sides;
		// camera operators behind each end line. The chain crew and the sideline cameras move with each snap (SpawnChains).
		if (Fans)
		{
			FRandomStream Side(77);
			const FLinearColor Black(0.03f, 0.03f, 0.035f), White(0.8f, 0.8f, 0.8f);
			for (int32 Team = 0; Team < 2; ++Team)
			{
				const float S = Team == 0 ? 1.f : -1.f, Facing = Team == 0 ? -90.f : 90.f;
				const FLinearColor Jersey = Team == 0 ? HomeColour : AwayColour;
				const float Near = Sideline + 4.f * 91.44f + 30.f, Far = Sideline + 14.f * 91.44f;
				// The players: 30 standing in a loose crowd at the front, thickest round midfield; 16 on the benches.
				for (int32 i = 0; i < 30; ++i)
				{
					const float U = Side.FRandRange(-1.f, 1.f), X = U * FMath::Abs(U) * 0.42f * Len + Side.FRandRange(-60.f, 60.f);
					const float Y = S * (Near + Side.FRandRange(80.f, 330.f));
					Fans->Person(FVector(X, Y, 0.f), Facing + Side.FRandRange(-25.f, 25.f), Jersey, Team, true, Side.FRandRange(1.06f, 1.14f));
				}
				for (int32 B = -1; B <= 1; B += 2)
					for (int32 k = 0; k < 8; ++k)
					{
						const float X = B * 0.24f * Len + (k - 3.5f) * 0.4f * Len / 8.f + Side.FRandRange(-25.f, 25.f);
						Fans->Person(FVector(X, S * (Far - 2.5f * 91.44f - 30.f), 0.f), Facing, Jersey, Team, false, 1.1f);
					}
				// The coaches: the head coach at the front near midfield, assistants either side (team polos, dark).
				for (int32 k = 0; k < 6; ++k)
				{
					const float X = k == 0 ? Side.FRandRange(-150.f, 150.f) : (k % 2 ? 1.f : -1.f) * Side.FRandRange(300.f, 1300.f);
					Fans->Person(FVector(X, S * (Near + 40.f), 0.f), Facing + Side.FRandRange(-15.f, 15.f), k % 3 == 2 ? Black : Jersey * 0.5f, Team, true);
				}
				// The cheerleaders: two rows of six near each end, in the home colours and white.
				for (int32 End = -1; End <= 1; End += 2)
					for (int32 k = 0; k < 12; ++k)
					{
						const float X = End * (3000.f + (k % 6) * 150.f), Y = S * (Sideline + 7.5f * 91.44f + (k / 6) * 140.f);
						Fans->Person(FVector(X, Y, 0.f), Facing, k % 2 ? White : HomeColour, 0, true, 0.96f);
					}
			}
			// Camera operators behind each end line, a camera on the shoulder.
			UInstancedStaticMeshComponent* Cams = MakeIsm(FLinearColor(0.02f, 0.02f, 0.025f), false);
			for (int32 End = -1; End <= 1; End += 2)
				for (const float Y : {-900.f, 300.f, 1200.f})
				{
					const FVector At(End * (60.f * 91.44f + 250.f), Y, 0.f);
					const float Yaw = End > 0 ? 180.f : 0.f;
					Fans->Person(At, Yaw, Black, 2, true);
					Box(Cams, At + FRotator(0.f, Yaw, 0.f).RotateVector(FVector(10.f, 28.f, 158.f)), Yaw, FVector(55.f, 22.f, 28.f));
				}
		}
	}

	// The bowl's plan: a rounded rectangle, half extents Hx x Hy at the front row, corner radius R; each row steps out
	// and up. Rows sit on paths at an offset O outward from the front row's (the corners' radius R + O).
	//
	// Step 5 (stadium plan, docs/design/stadium-plan.md): three decks - the lower bowl, a club deck with a ring of suites
	// behind it, the upper deck - each row a little steeper than the one below (a curved rake: lower 20-28 degrees, club
	// 26-30, upper 30-34, against the old 26 and 36 straight), a seat every 55 cm with an aisle every 14 m, ribbon boards
	// on the deck fronts, a press box across from the home bench, a players' tunnel under the -X end. -FootballOldBowl:
	// the two straight decks as before.
	// Step 6: the ground's file - two or three decks, suites or none, rows from its capacity, its seats and facade, a roof,
	// its lights, boards and surroundings.
	const float Hx = 7300.f, Hy = 3900.f, R = 2200.f;
	const float Ax = Hx - R, Ay = Hy - R;
	struct FDeck
	{
		float Offset = 0.f, Base = 0.f; // the first row's offset outward and height
		int32 Rows = 0;
		float Depth = 85.f;             // each row
		float Angle0 = 0.f, Angle1 = 0.f; // the rake at the first and last rows (degrees)
		int32 Kind = 0;                 // 0 lower, 1 club, 2 upper
		TArray<float> Z;                // each row's floor
		float Edge = 0.f;               // the height a row past the last would have (the back wall's reference)
		float Back() const { return Offset + Rows * Depth; }
		float Top() const { return Z.Last(); }
		void Rake()
		{
			Z.SetNum(Rows);
			float H = Base;
			for (int32 r = 0; r < Rows; ++r)
			{
				Z[r] = H;
				const float T = Rows > 1 ? float(r) / float(Rows - 1) : 0.f;
				H += Depth * FMath::Tan(FMath::DegreesToRadians(FMath::Lerp(Angle0, Angle1, T)));
			}
			Edge = H;
		}
	};
	TArray<FDeck> Decks;
	auto AddDeck = [&](float Offset, float Base, int32 Rows, float A0, float A1, int32 Kind) {
		FDeck D;
		D.Offset = Offset;
		D.Base = Base;
		D.Rows = Rows;
		D.Angle0 = A0;
		D.Angle1 = A1;
		D.Kind = Kind;
		D.Rake();
		Decks.Add(D);
		return D;
	};
	// Points every Step along the path at offset O: Fn(at, outward yaw, along) - along: X on the long sides, Y on the ends,
	// the corner's angle (radians) times the radius on the corners; bCorner on the corners.
	auto Walk = [&](float O, float Step, TFunctionRef<void(const FVector&, float, float, bool)> Fn) {
		const float Rr = R + O;
		for (float S = -Ax; S <= Ax; S += Step)
		{
			Fn(FVector(S, Ay + Rr, 0.f), 90.f, S, false);
			Fn(FVector(S, -(Ay + Rr), 0.f), -90.f, S, false);
		}
		for (float S = -Ay; S <= Ay; S += Step)
		{
			Fn(FVector(Ax + Rr, S, 0.f), 0.f, S, false);
			Fn(FVector(-(Ax + Rr), S, 0.f), 180.f, S, false);
		}
		const float CornerStep = Step / Rr;
		for (int32 Cx = -1; Cx <= 1; Cx += 2)
			for (int32 Cy = -1; Cy <= 1; Cy += 2)
				for (float A = CornerStep * 0.5f; A < HALF_PI; A += CornerStep)
				{
					const FVector Dir(Cx * FMath::Cos(A), Cy * FMath::Sin(A), 0.f);
					Fn(FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * Rr, FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), A * Rr, true);
				}
	};
	// An aisle every 14 m (new bowl); on the corners they stay radial (each row's spacing grows with its radius, from the
	// corner's start).
	auto InAisle = [&](float O, float Along, bool bCorner) {
		const float Aisle = bCorner ? 1400.f * (R + O) / (R + 2000.f) : 1400.f;
		return Along - FMath::FloorToFloat(Along / Aisle) * Aisle < SeatStep * 1.6f;
	};
	// The vomitories (bowl extras): a portal into the stand in the middle of every other section on the straights (along
	// 700 cm from an aisle, both ways from midfield), kVomRows rows deep, from row VomRow: the lower deck's middle, the
	// upper deck's sixth row.
	const float kVomHalf = 160.f;
	auto VomAt = [&](const FDeck& D, int32& Row0, int32& NumRows) {
		if (bOldBowl || D.Rows < 16 || D.Kind == 1) return false;
		Row0 = D.Kind == 0 ? D.Rows / 2 - 3 : 6;
		NumRows = D.Kind == 0 ? 6 : 4;
		return true;
	};
	auto VomAlong = [&](float Along) { // how far from the nearest portal's centre
		const float M = FMath::Fmod(FMath::Abs(Along) + 700.f + 28000.f, 2800.f);
		return FMath::Abs(M - 1400.f);
	};
	auto InVom = [&](const FDeck& D, int32 Row, float Along, bool bCorner) {
		int32 Row0 = 0, NumRows = 0;
		return !bCorner && VomAt(D, Row0, NumRows) && Row >= Row0 && Row < Row0 + NumRows && VomAlong(Along) < kVomHalf + 45.f;
	};
	const bool bThree = bOldBowl || G.Decks == 3;
	const bool bSuites = !bOldBowl && G.bSuites;
	// The new bowl's decks for LowRows lower and UpRows upper rows (the club deck 8): over a club deck with suites the upper
	// deck starts over the suites; two decks with suites: the suites over the lower deck's back wall; no suites: a concourse.
	auto Build = [&](int32 LowRows, int32 UpRows) {
		Decks.Reset();
		const FDeck Lower = AddDeck(0.f, 150.f, LowRows, 20.f, 28.f, 0);
		if (bThree)
		{
			const FDeck Club = AddDeck(Lower.Back() + 150.f, Lower.Edge + 320.f, 8, 26.f, 30.f, 1);
			AddDeck(Club.Back() + 160.f, Club.Edge + (bSuites ? kSuiteHeight + 260.f : 500.f), UpRows, 30.f, 34.f, 2);
		}
		else
			AddDeck(Lower.Back() + 160.f, Lower.Edge + (bSuites ? 350.f + kSuiteHeight + 260.f : 500.f), UpRows, 30.f, 34.f, 2);
	};
	auto CountSeats = [&]() {
		int32 N = 0;
		for (const FDeck& D : Decks)
			for (int32 Row = 0; Row < D.Rows; ++Row)
			{
				const float O = D.Offset + Row * D.Depth;
				Walk(O + D.Depth * 0.6f, SeatStep, [&](const FVector&, float, float Along, bool bCorner) { N += InAisle(O, Along, bCorner) || InVom(D, Row, Along, bCorner) ? 0 : 1; });
			}
		return N;
	};
	if (bOldBowl)
	{
		const float Low = FMath::RadiansToDegrees(FMath::Atan(42.f / 85.f)), Up = FMath::RadiansToDegrees(FMath::Atan(62.f / 85.f));
		AddDeck(0.f, 150.f, 28, Low, Low, 0);
		AddDeck(28.f * 85.f + 700.f, 28.f * 42.f + 900.f, 24, Up, Up, 2);
	}
	else if (G.Capacity > 0)
	{
		// Rows from the capacity: from a small bowl, an upper row, an upper row, a lower row... until the seats come to it
		// (the lower deck up to 34 rows, the upper to 40).
		int32 LowRows = 16, UpRows = 10;
		for (int32 Step = 0;; ++Step)
		{
			Build(LowRows, UpRows);
			if (CountSeats() >= G.Capacity) break;
			if (Step % 3 == 2 && LowRows < 34) ++LowRows;
			else if (UpRows < 40) ++UpRows;
			else if (LowRows < 34) ++LowRows;
			else break;
		}
	}
	else
		Build(26, 22);
	const FDeck* ClubDeck = !bOldBowl && bThree ? &Decks[1] : nullptr;
	const FDeck* PressDeck = bOldBowl ? nullptr : (ClubDeck ? ClubDeck : &Decks[0]); // the press box over its last rows

	// A ring at offset O: a band Thick deep from ZLo to ZHi along the whole path (straights one box each, corners a box
	// every 7.5 degrees).
	auto Ring = [&](UInstancedStaticMeshComponent* C, float O, float Thick, float ZLo, float ZHi) {
		const float H = ZHi - ZLo, Zc = (ZHi + ZLo) * 0.5f, Rr = R + O;
		Box(C, FVector(0.f, Ay + Rr, Zc), 0.f, FVector(2.f * Ax, Thick, H));
		Box(C, FVector(0.f, -(Ay + Rr), Zc), 0.f, FVector(2.f * Ax, Thick, H));
		Box(C, FVector(Ax + Rr, 0.f, Zc), 0.f, FVector(Thick, 2.f * Ay, H));
		Box(C, FVector(-(Ax + Rr), 0.f, Zc), 0.f, FVector(Thick, 2.f * Ay, H));
		for (int32 Cx = -1; Cx <= 1; Cx += 2)
			for (int32 Cy = -1; Cy <= 1; Cy += 2)
				for (int32 k = 0; k < 12; ++k)
				{
					const float A = FMath::DegreesToRadians(7.5f * (k + 0.5f));
					const FVector Dir(Cx * FMath::Cos(A), Cy * FMath::Sin(A), 0.f);
					const FVector At = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * Rr;
					Box(C, FVector(At.X, At.Y, Zc), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), FVector(Thick, Rr * FMath::DegreesToRadians(7.5f) + 10.f, H));
				}
	};

	// The seats (new bowl): a pan and a back per seat, in a dark shade of the home colour, or the ground's colours (several:
	// scattered seat by seat).
	TArray<UInstancedStaticMeshComponent*> SeatPans, SeatBacks;
	if (!bOldBowl)
	{
		if (G.SeatColours.IsEmpty())
		{
			SeatPans.Add(MakeIsm(HomeColour * 0.32f + FLinearColor(0.02f, 0.02f, 0.02f), false));
			SeatBacks.Add(MakeIsm(HomeColour * 0.38f + FLinearColor(0.02f, 0.02f, 0.02f), false));
		}
		else
			for (const FLinearColor& C : G.SeatColours)
			{
				SeatPans.Add(MakeIsm(C, false));
				SeatBacks.Add(MakeIsm(C * 1.19f, false));
			}
	}
	FRandomStream SeatRng(11); // (its own stream: the fans' draws stay as they were)
	// The tunnel: under the -X end's middle, kTunnelHalf either side of the centre line, kTunnelHigh tall.
	const float kTunnelHalf = 380.f, kTunnelHigh = 330.f;
	auto InTunnel = [&](const FDeck& D, const FVector& At) {
		return !bOldBowl && D.Kind == 0 && At.X < -Ax && FMath::Abs(At.Y) < kTunnelHalf + 40.f;
	};
	// The press box: across from the home bench (the -Y side), over the club deck's back rows (two decks: the lower's).
	const float kPressHalf = 1700.f;
	auto UnderPressBox = [&](const FDeck& D, int32 Row, const FVector& At) {
		return PressDeck && D.Kind == PressDeck->Kind && Row >= D.Rows - 3 && At.Y < -Ay && FMath::Abs(At.X) < kPressHalf + 60.f;
	};
	// The visitors' block (step 6): an arc of the lower and club seats round the +X, -Y corner, its width from the ground's
	// away share (the plain ground: the lower deck's corner as before).
	const float AwayArc = FMath::Min(140.f, 720.f * G.AwayShare);
	auto IsAway = [&](const FDeck& D, const FVector& At) {
		if (bPlain) return D.Kind == 0 && At.X > Ax - 1200.f && At.Y < -(Ay - 1200.f);
		const float Deg = FMath::RadiansToDegrees(FMath::Atan2(At.Y, At.X));
		return D.Kind != 2 && FMath::Abs(Deg + 35.f) < AwayArc * 0.5f;
	};
	auto IsStanding = [&](const FDeck& D, const FVector& At) {
		if (D.Kind != 0 || FMath::Abs(At.Y) >= Ay || G.Standing == FS::EStanding::None) return false;
		return At.X < -Ax - 200.f || (G.Standing == FS::EStanding::BothEnds && At.X > Ax + 200.f);
	};

	for (const FDeck& D : Decks)
	{
		const bool bUpper = D.Kind == 2;
		for (int32 Row = 0; Row < D.Rows; ++Row)
		{
			const float O = D.Offset + Row * D.Depth;
			const float Z = D.Z[Row];
			const float Rr = R + O;
			// The straight sides: one long box each (the -X end split round the tunnel's mouth).
			const float StepH = Z + 60.f; // the step's height to its top
			Box(Concrete, FVector(0.f, Ay + Rr + D.Depth * 0.5f, StepH * 0.5f - 60.f), 0.f, FVector(2.f * Ax, D.Depth, StepH));
			Box(Concrete, FVector(0.f, -(Ay + Rr + D.Depth * 0.5f), StepH * 0.5f - 60.f), 0.f, FVector(2.f * Ax, D.Depth, StepH));
			Box(Concrete, FVector(Ax + Rr + D.Depth * 0.5f, 0.f, StepH * 0.5f - 60.f), 0.f, FVector(D.Depth, 2.f * Ay, StepH));
			if (!bOldBowl && D.Kind == 0 && Z < 900.f)
			{
				const float Xc = -(Ax + Rr + D.Depth * 0.5f), Side = Ay - kTunnelHalf;
				for (const float Sy : {-1.f, 1.f})
					Box(Concrete, FVector(Xc, Sy * (kTunnelHalf + Side * 0.5f), StepH * 0.5f - 60.f), 0.f, FVector(D.Depth, Side, StepH));
				if (Z > kTunnelHigh + 30.f) // over the tunnel: the step from its roof up
					Box(Concrete, FVector(Xc, 0.f, (Z + kTunnelHigh) * 0.5f), 0.f, FVector(D.Depth, 2.f * kTunnelHalf, Z - kTunnelHigh));
			}
			else
				Box(Concrete, FVector(-(Ax + Rr + D.Depth * 0.5f), 0.f, StepH * 0.5f - 60.f), 0.f, FVector(D.Depth, 2.f * Ay, StepH));
			// The corners: a box every 7.5 degrees.
			for (int32 Cx = -1; Cx <= 1; Cx += 2)
				for (int32 Cy = -1; Cy <= 1; Cy += 2)
					for (int32 k = 0; k < 12; ++k)
					{
						const float A = FMath::DegreesToRadians(7.5f * (k + 0.5f));
						const FVector Dir(Cx * FMath::Cos(A), Cy * FMath::Sin(A), 0.f);
						const FVector At = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * (Rr + D.Depth * 0.5f);
						const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X));
						const float Arc = (Rr + D.Depth) * FMath::DegreesToRadians(7.5f) + 10.f;
						Box(Concrete, FVector(At.X, At.Y, StepH * 0.5f - 60.f), Yaw, FVector(D.Depth, Arc, StepH));
					}
			// The seats and the crowd on this row: a seat every SeatStep (75 cm for the boxes, 55 for the fans), 88% full,
			// an aisle every 14 m (new bowl). The fans face the field; the visitors' fans fill their block, and the lower
			// deck behind the -X end zone stands (the ground's file: both ends, or neither).
			auto Seat = [&](const FVector& At, float Yaw, float Along, bool bCorner) {
				if (!bOldBowl)
				{
					if (InAisle(O, Along, bCorner) || InVom(D, Row, Along, bCorner)) return;
					if ((InTunnel(D, At) && Z < kTunnelHigh + 60.f) || UnderPressBox(D, Row, At)) return;
					const FVector Out = FRotator(0.f, Yaw, 0.f).Vector();
					// (v2 step 8) several colours by the ground's pattern: scattered, a colour a deck (lower, club, upper), the
					// sections between the aisles taking turns, or bands of rows up each deck.
					const int32 NumC = SeatPans.Num();
					int32 Which = 0;
					if (NumC > 1)
						switch (G.SeatPattern)
						{
						case FS::ESeatPattern::Decks: Which = D.Kind == 0 ? 0 : D.Kind == 2 ? NumC - 1 : 1; break;
						case FS::ESeatPattern::Sections: Which = ((FMath::FloorToInt(Along / 1400.f) % NumC) + NumC) % NumC; break;
						case FS::ESeatPattern::Fade: Which = FMath::Min(NumC - 1, Row * NumC / FMath::Max(1, D.Rows)); break;
						default: Which = SeatRng.RandHelper(NumC); break;
						}
					Box(SeatPans[Which], FVector(At.X, At.Y, Z + 37.f) - Out * 2.f, Yaw, FVector(44.f, SeatStep * 0.84f, 6.f));
					Box(SeatBacks[Which], FVector(At.X, At.Y, Z + 62.f) + Out * 24.f, Yaw, FVector(5.f, SeatStep * 0.84f, 42.f));
				}
				// A crowd short of full (bowl extras: attendance) leaves the upper deck emptiest: each deck's share of the
				// shortfall, lower and club 0.4, upper 1.6 (about the same fans in all). (v2 step 6) As a real thin house: the ends
				// emptier than the sidelines (x1.35 against x0.85), and whole sections (14 m of a few rows) emptier or fuller than
				// their neighbours (x0.55 to x1.45), so a losing team's empty seats come in patches, not a sprinkle.
				const float Short = FMath::Max(0.f, 0.88f - SeatFill);
				float Weight = bUpper ? 1.6f : 0.4f;
				if (Short > 0.f && !bOldBowl)
				{
					Weight *= FMath::Abs(At.X) > Ax ? 1.35f : 0.85f;
					const uint32 Cell = uint32(FMath::FloorToInt(Along / 1400.f) + 4096) * 73856093u ^ uint32(Row / 5 + int32(D.Kind) * 64) * 19349663u;
					Weight *= 0.55f + 0.9f * float(Cell % 1009u) / 1008.f;
				}
				if (Rng.FRand() > (Short > 0.f && !bOldBowl ? FMath::Max(0.03f, 0.88f - Short * Weight) : SeatFill)) return;
				if (Fans)
				{
					Fans->Seat(FVector(At.X, At.Y, Z), Yaw + 180.f, bUpper, IsAway(D, At), IsStanding(D, At));
					return;
				}
				float Pick = Rng.FRand();
				int32 Which = 0;
				while (Which < 5 && Pick > Weights[Which]) Pick -= Weights[Which++];
				const float Tall = Rng.FRandRange(62.f, 78.f);
				Box(Crowd[Which], FVector(At.X, At.Y, Z + Tall * 0.5f), Yaw, FVector(34.f, 46.f, Tall));
			};
			Walk(O + D.Depth * 0.6f, SeatStep, Seat);
		}
		// The deck's front wall (a facade under the first row) and its back wall. New bowl: the club deck has neither (the
		// lower deck's back wall is its front; the suites its back - without suites, a back wall), the upper deck's front is
		// a band over what's below.
		if (bOldBowl || D.Kind == 0)
		{
			if (bOldBowl)
				Ring(Facade, D.Offset - 40.f, 80.f, -60.f, D.Base + 40.f);
			else
			{
				// The lower deck's front, split at the tunnel's mouth (a lintel over it).
				const float Rr = R + D.Offset - 40.f, H = D.Base + 100.f, Zc = (D.Base + 40.f - 60.f) * 0.5f;
				Box(Facade, FVector(0.f, Ay + Rr, Zc), 0.f, FVector(2.f * Ax, 80.f, H));
				Box(Facade, FVector(0.f, -(Ay + Rr), Zc), 0.f, FVector(2.f * Ax, 80.f, H));
				Box(Facade, FVector(Ax + Rr, 0.f, Zc), 0.f, FVector(80.f, 2.f * Ay, H));
				const float Side = Ay - kTunnelHalf;
				for (const float Sy : {-1.f, 1.f})
					Box(Facade, FVector(-(Ax + Rr), Sy * (kTunnelHalf + Side * 0.5f), Zc), 0.f, FVector(80.f, Side, H));
				for (int32 Cx = -1; Cx <= 1; Cx += 2)
					for (int32 Cy = -1; Cy <= 1; Cy += 2)
						for (int32 k = 0; k < 12; ++k)
						{
							const float A = FMath::DegreesToRadians(7.5f * (k + 0.5f));
							const FVector Dir(Cx * FMath::Cos(A), Cy * FMath::Sin(A), 0.f);
							const FVector At = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * Rr;
							Box(Facade, FVector(At.X, At.Y, Zc), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), FVector(80.f, Rr * FMath::DegreesToRadians(7.5f) + 10.f, H));
						}
			}
		}
		else if (D.Kind == 2)
			Ring(Facade, D.Offset - 40.f, 80.f, D.Base - 260.f, D.Base + 40.f);
		if (D.Kind != 1 || !bSuites)
			Ring(Facade, D.Back() + 40.f, 80.f, D.Base - 200.f, D.Edge + 350.f);
	}

	// Bowl extras: the vomitories' portals and the aisles' handrails (new bowl).
	if (!bOldBowl)
	{
		UInstancedStaticMeshComponent* Rails = MakeIsm(FLinearColor(0.5f, 0.51f, 0.53f), false);
		UInstancedStaticMeshComponent* Mouth = MakeIsm(FLinearColor(0.008f, 0.008f, 0.01f), false);
		// A bar From -> To, Thick square.
		auto Bar = [&](const FVector& From, const FVector& To, float Thick) {
			const FVector D = To - From;
			Rails->AddInstance(FTransform(D.Rotation(), (From + To) * 0.5f, FVector(D.Size() / 100.f, Thick / 100.f, Thick / 100.f)), false);
		};
		// A point on the path at offset O, Along on a straight side (Side: 0 +Y, 1 -Y, 2 +X, 3 -X), and that side's outward.
		auto OnSide = [&](int32 Side, float O, float Along, FVector& Out) {
			const float Rr = R + O;
			switch (Side)
			{
			case 0: Out = FVector(0.f, 1.f, 0.f); return FVector(Along, Ay + Rr, 0.f);
			case 1: Out = FVector(0.f, -1.f, 0.f); return FVector(Along, -(Ay + Rr), 0.f);
			case 2: Out = FVector(1.f, 0.f, 0.f); return FVector(Ax + Rr, Along, 0.f);
			default: Out = FVector(-1.f, 0.f, 0.f); return FVector(-(Ax + Rr), Along, 0.f);
			}
		};
		for (const FDeck& D : Decks)
		{
			// The portals: a block of concrete over the rows it cuts through (its top the floor of the row behind), a dark
			// mouth on its face to the field, a rail round its top.
			int32 Row0 = 0, NumRows = 0;
			if (VomAt(D, Row0, NumRows))
				for (int32 Side = 0; Side < 4; ++Side)
				{
					const float Half = Side < 2 ? Ax : Ay;
					for (float C = 700.f; C + kVomHalf + 60.f <= Half; C += 2800.f)
						for (const float Sign : {-1.f, 1.f})
					{
						const float Centre = Sign * C;
						const float O0 = D.Offset + Row0 * D.Depth, O1 = O0 + NumRows * D.Depth;
						const float Z0 = D.Z[Row0], Z1 = D.Z[Row0 + NumRows];
						FVector Out;
						const FVector Mid = OnSide(Side, (O0 + O1) * 0.5f, Centre, Out);
						const float Yaw = Out.Rotation().Yaw;
						Box(Concrete, FVector(Mid.X, Mid.Y, (Z0 - 40.f + Z1) * 0.5f), Yaw, FVector(O1 - O0, 2.f * kVomHalf + 80.f, Z1 - Z0 + 40.f));
						const FVector Face = OnSide(Side, O0 - 3.f, Centre, Out);
						Box(Mouth, FVector(Face.X, Face.Y, Z0 + (Z1 - Z0 - 45.f) * 0.5f), Yaw, FVector(6.f, 2.f * kVomHalf, Z1 - Z0 - 45.f));
						const FVector Across = FVector::CrossProduct(FVector::UpVector, Out);
						const FVector F = OnSide(Side, O0 + 6.f, Centre, Out), B = OnSide(Side, O1 - 6.f, Centre, Out);
						const float W = kVomHalf + 34.f, Hr = Z1 + 100.f;
						Bar(F - Across * W + FVector(0.f, 0.f, Hr), F + Across * W + FVector(0.f, 0.f, Hr), 6.f);
						for (const float S : {-1.f, 1.f})
						{
							Bar(F + Across * S * W + FVector(0.f, 0.f, Hr), B + Across * S * W + FVector(0.f, 0.f, Hr), 6.f);
							Bar(F + Across * S * W + FVector(0.f, 0.f, Z1), F + Across * S * W + FVector(0.f, 0.f, Hr), 6.f);
						}
					}
				}
			// The handrails: one up the middle of every aisle, 90 cm over the steps, a post every fourth row.
			for (int32 Row = 0; Row + 1 < D.Rows; ++Row)
			{
				const float O = D.Offset + Row * D.Depth, O2 = O + D.Depth;
				const float Z = D.Z[Row] + 90.f, Z2 = D.Z[Row + 1] + 90.f;
				const bool bPost = Row % 4 == 0;
				auto Skip = [&](const FVector& At) {
					return (InTunnel(D, At) && D.Z[Row] < kTunnelHigh + 60.f) ||
						   (PressDeck && D.Kind == PressDeck->Kind && Row >= D.Rows - 4 && At.Y < -Ay && FMath::Abs(At.X) < kPressHalf + 60.f);
				};
				const float Gap = SeatStep * 0.8f; // the aisle's middle past its start
				for (int32 Side = 0; Side < 4; ++Side)
				{
					const float Half = Side < 2 ? Ax : Ay;
					for (float Along = FMath::CeilToFloat(-Half / 1400.f) * 1400.f + Gap; Along <= Half; Along += 1400.f)
					{
						FVector Out;
						const FVector A = OnSide(Side, O + D.Depth * 0.5f, Along, Out), B = OnSide(Side, O2 + D.Depth * 0.5f, Along, Out);
						if (Skip(A)) continue;
						Bar(A + FVector(0.f, 0.f, Z), B + FVector(0.f, 0.f, Z2), 6.f);
						if (bPost) Bar(A + FVector(0.f, 0.f, D.Z[Row]), A + FVector(0.f, 0.f, Z), 6.f);
					}
				}
				for (int32 Cx = -1; Cx <= 1; Cx += 2)
					for (int32 Cy = -1; Cy <= 1; Cy += 2)
					{
						const float Pc = 1400.f * (R + O) / (R + 2000.f), Rs = R + O + D.Depth * 0.6f;
						for (float Ang = Gap / Rs; Ang < HALF_PI - 0.02f; Ang += Pc / Rs)
						{
							const FVector Dir(Cx * FMath::Cos(Ang), Cy * FMath::Sin(Ang), 0.f);
							const FVector C(Cx * Ax, Cy * Ay, 0.f);
							const FVector A = C + Dir * (R + O + D.Depth * 0.5f), B = C + Dir * (R + O2 + D.Depth * 0.5f);
							if (Skip(A)) continue;
							Bar(A + FVector(0.f, 0.f, Z), B + FVector(0.f, 0.f, Z2), 6.f);
							if (bPost) Bar(A + FVector(0.f, 0.f, D.Z[Row]), A + FVector(0.f, 0.f, Z), 6.f);
						}
					}
			}
		}
		UE_LOG(LogTemp, Log, TEXT("Football bowl extras: %d rail pieces, %d portals"), Rails->GetInstanceCount(), Mouth->GetInstanceCount());
	}

	const FDeck& U = Decks.Last();
	FootballLighting::FStadiumRig Rig;
	Rig.BackY = Hy + U.Back() + 40.f;
	Rig.BackZ = U.Edge + 350.f;
	Rig.EndX = Hx + U.Back() + 40.f;
	Rig.BoardWidth = G.BoardWidth;
	Rig.BoardPlace = G.Board == FS::EBoard::OneEnd ? 1 : 0;
	Rig.BoardX = Rig.EndX + 200.f;
	Rig.BoardZ = Rig.BackZ + 200.f + G.BoardWidth * 0.375f * 0.5f; // its bottom 2 m over the deck's back wall (48 m: as step 5)
	// (stadium v2 step 2) The outside: what you see of the bowl from the city. Under the upper deck the stand was open to the sky
	// and the rest a blank wall; now a skin of concourse windows (glass by day, lit at dusk and night) from the ground to the rim,
	// piers every 9 m and a floor band at each level standing proud of it, and a spiral ramp at each corner up to the main
	// concourse. Open grounds get a rim along the top: a lip over the top rows and a fascia outside.
	if (!bOldBowl)
	{
		const FDeck& Lower = Decks[0];
		const float WallO = U.Back() + 40.f, Top = U.Base - 200.f;
		// The skin: the building material (M_Building) on a band round the whole outside from the ground to the rim, just outside
		// the back wall: one seed for all of it (0.2: its curtain wall, a glass band each storey with thin mullions), most of it lit
		// softly at dusk and night.
		UInstancedStaticMeshComponent* Skin = MakeIsm(G.Facade, false);
		Skin->SetNumCustomDataFloats(9);
		if (UMaterialInterface* BuildingMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Building.M_Building")))
		{
			const FootballLighting::EPreset Pre = FootballLighting::Preset();
			UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(BuildingMat, Root);
			M->SetScalarParameterValue(TEXT("Glow"), Pre == FootballLighting::EPreset::Night ? 1.1f : Pre == FootballLighting::EPreset::Dusk ? 0.5f : 0.f);
			FootballLighting::TrackGlow(M, TEXT("Glow"), 0.5f, 1.1f);
			Skin->SetMaterial(0, M);
		}
		auto SkinBox = [&](const FVector& At, float Yaw, const FVector& Size) {
			const int32 I = Skin->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), At, Size / 100.f), false);
			Skin->SetCustomData(I, {G.Facade.R, G.Facade.G, G.Facade.B, 0.2f, 1.f, float(Size.X), float(Size.Y), float(Size.Z), 0.85f}, false);
		};
		{
			const float O = WallO + 45.f, Thick = 30.f, H = Rig.BackZ + 60.f, Zc = Rig.BackZ * 0.5f - 30.f, Rr = R + O;
			SkinBox(FVector(0.f, Ay + Rr, Zc), 0.f, FVector(2.f * Ax, Thick, H));
			SkinBox(FVector(0.f, -(Ay + Rr), Zc), 0.f, FVector(2.f * Ax, Thick, H));
			SkinBox(FVector(Ax + Rr, 0.f, Zc), 0.f, FVector(Thick, 2.f * Ay, H));
			SkinBox(FVector(-(Ax + Rr), 0.f, Zc), 0.f, FVector(Thick, 2.f * Ay, H));
			for (int32 Cx = -1; Cx <= 1; Cx += 2)
				for (int32 Cy = -1; Cy <= 1; Cy += 2)
					for (int32 k = 0; k < 12; ++k)
					{
						const float A = FMath::DegreesToRadians(7.5f * (k + 0.5f));
						const FVector Dir(Cx * FMath::Cos(A), Cy * FMath::Sin(A), 0.f);
						const FVector At = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * Rr;
						SkinBox(FVector(At.X, At.Y, Zc), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), FVector(Thick, Rr * FMath::DegreesToRadians(7.5f) + 10.f, H));
					}
			Skin->MarkRenderStateDirty();
		}
		// The levels: the ground, the main concourse (the lower deck's back wall's top), one between it and the upper deck when
		// that is more than two storeys, the upper deck's underside: a floor band at each standing proud of the skin.
		TArray<float> Levels = {-60.f, Lower.Edge + 350.f};
		if (Top - Levels.Last() > 1300.f) Levels.Add((Levels.Last() + Top) * 0.5f);
		Levels.Add(Top);
		for (int32 i = 1; i < Levels.Num(); ++i)
			Ring(Facade, WallO + 40.f, 120.f, Levels[i] - 40.f, Levels[i] + 60.f);
		// Piers every 9 m from the ground to the rim, proud of the skin.
		Walk(WallO + 80.f, 900.f, [&](const FVector& At, float Yaw, float, bool) {
			Box(Facade, FVector(At.X, At.Y, (Rig.BackZ - 60.f) * 0.5f), Yaw, FVector(80.f, 110.f, Rig.BackZ + 60.f));
		});
		// The ramps: a drum at each corner, a helix of 18 slabs a turn rising 6 m a turn round a core, a parapet, and a bridge
		// from its top to the concourse.
		UStaticMesh* Cyl = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
		UInstancedStaticMeshComponent* Core = Cyl ? MakeIsm(G.Facade, false) : nullptr;
		if (Core) Core->SetStaticMesh(Cyl);
		const float Rise = Levels[1] + 60.f, Rad = 650.f, Seg = 18.f;
		const int32 Steps = FMath::Max(18, FMath::CeilToInt(Rise / 600.f * Seg));
		for (int32 Cx = -1; Cx <= 1; Cx += 2)
			for (int32 Cy = -1; Cy <= 1; Cy += 2)
			{
				const FVector Dir = FVector(Cx, Cy, 0.f).GetSafeNormal();
				const FVector C = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * (R + WallO + 300.f + Rad);
				if (Core) Core->AddInstance(FTransform(FRotator::ZeroRotator, FVector(C.X, C.Y, Rise * 0.5f - 60.f), FVector(4.f, 4.f, (Rise + 160.f) / 100.f)), false);
				const float Len = 2.f * PI * Rad / Seg + 30.f, Pitch = FMath::RadiansToDegrees(FMath::Atan2(Rise / Steps, Len - 30.f));
				for (int32 k = 0; k < Steps; ++k)
				{
					const float A = 2.f * PI * k / Seg, Z = Rise * (k + 0.5f) / Steps - 60.f;
					const FVector Out(FMath::Cos(A), FMath::Sin(A), 0.f);
					const float Yaw = FMath::RadiansToDegrees(A) + 90.f; // along the turn
					Concrete->AddInstance(FTransform(FRotator(Pitch, Yaw, 0.f), C + Out * Rad + FVector(0.f, 0.f, Z), FVector(Len / 100.f, 2.6f, 0.4f)), false);
					Facade->AddInstance(FTransform(FRotator(Pitch, Yaw, 0.f), C + Out * (Rad + 140.f) + FVector(0.f, 0.f, Z + 70.f), FVector(Len / 100.f, 0.2f, 1.1f)), false);
				}
				const FVector From = C - Dir * Rad, To = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * (R + WallO);
				Box(Concrete, FVector((From.X + To.X) * 0.5f, (From.Y + To.Y) * 0.5f, Levels[1] - 20.f), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)),
					FVector((From - To).Size2D() + 40.f, 300.f, 40.f));
			}
		if (!G.HasRoof())
		{
			Ring(Facade, U.Back() - 190.f, 460.f, Rig.BackZ, Rig.BackZ + 70.f);   // the lip over the top rows
			Ring(Facade, WallO + 90.f, 60.f, Rig.BackZ - 150.f, Rig.BackZ + 160.f); // the fascia outside
		}
	}
	if (!bOldBowl)
	{
		const FDeck& Lower = Decks[0];
		const FDeck& Next = Decks[1];
		UMaterialInterface* Warm = FootballLighting::WindowGlow(Root);
		UInstancedStaticMeshComponent* Glass = MakeIsm(FLinearColor(0.025f, 0.035f, 0.05f), false);
		UInstancedStaticMeshComponent* Lit = MakeIsm(FLinearColor(0.9f, 0.75f, 0.5f), false);
		if (Warm) Lit->SetMaterial(0, Warm);

		// The cross-aisle between the lower deck's back wall and the next deck's first row: solid.
		Ring(Concrete, Lower.Back() + 80.f + (Next.Offset - Lower.Back() - 80.f) * 0.5f, Next.Offset - Lower.Back() - 80.f, -60.f,
			 ClubDeck || !bSuites ? Next.Base : Lower.Edge + 350.f);
		// The suites: a ring of glass two storeys tall behind the club deck's last row (two decks: over the lower deck's back
		// wall), up to the upper deck's front band; a floor slab between the storeys, mullions every 4 m, a lit strip under
		// each storey's ceiling; solid behind.
		const FDeck& SuiteDeck = ClubDeck ? *ClubDeck : Lower;
		const float G0 = ClubDeck ? SuiteDeck.Edge : SuiteDeck.Edge + 350.f, G1 = G0 + kSuiteHeight;
		const float GlassO = SuiteDeck.Back() + 30.f;
		if (bSuites)
		{
			Ring(Glass, GlassO, 20.f, G0, G1);
			Ring(Concrete, GlassO - 12.f, 30.f, G0 + kSuiteHeight * 0.5f - 18.f, G0 + kSuiteHeight * 0.5f + 18.f);
			Ring(Concrete, (GlassO + 20.f + U.Offset) * 0.5f, U.Offset - GlassO - 20.f, -60.f, G1);
			for (const float Storey : {0.f, 0.5f})
				Ring(Lit, GlassO - 14.f, 6.f, G0 + kSuiteHeight * (Storey + 0.5f) - 70.f, G0 + kSuiteHeight * (Storey + 0.5f) - 45.f);
			Walk(GlassO - 15.f, 400.f, [&](const FVector& At, float Yaw, float, bool) {
				Box(Concrete, FVector(At.X, At.Y, (G0 + G1) * 0.5f), Yaw, FVector(30.f, 18.f, G1 - G0));
			});
		}

		// The press box: across from the home bench, a long glass box standing out over the press deck's back rows, up to
		// the upper deck's front; a concrete frame, a lit strip.
		{
			const FDeck& P = *PressDeck;
			const float Y0 = -(Ay + R + P.Offset + (P.Rows - 3) * P.Depth); // its front
			const float Y1 = -(Ay + R + (bSuites ? GlassO : P.Back() + 40.f));
			const float Z0 = P.Z[P.Rows - 3] + 40.f, Z1 = U.Base + 40.f;
			Box(Concrete, FVector(0.f, (Y0 + Y1) * 0.5f - 20.f, (Z0 + Z1) * 0.5f), 0.f, FVector(2.f * kPressHalf + 80.f, Y0 - Y1 + 40.f, Z1 - Z0));
			Box(Glass, FVector(0.f, Y0 + 12.f, Z0 + (Z1 - Z0) * 0.55f), 0.f, FVector(2.f * kPressHalf - 60.f, 20.f, (Z1 - Z0) * 0.6f));
			// (bowl extras) its lights read by day too: a strip under the eave as bright as dusk's, and the room's lit ceiling
			// seen through the glass.
			UInstancedStaticMeshComponent* PressLit = MakeIsm(FLinearColor(0.9f, 0.75f, 0.5f), false);
			if (UMaterialInterface* Bright = FootballLighting::WindowGlow(Root, 2.5f)) PressLit->SetMaterial(0, Bright);
			Box(PressLit, FVector(0.f, Y0 + 24.f, Z0 + (Z1 - Z0) * 0.87f), 0.f, FVector(2.f * kPressHalf - 80.f, 6.f, 40.f));
			Box(Lit, FVector(0.f, Y0 - 150.f, Z0 + (Z1 - Z0) * 0.84f), 0.f, FVector(2.f * kPressHalf - 120.f, 260.f, 8.f));
			for (int32 k = 0; k <= 12; ++k)
				Box(Concrete, FVector(-kPressHalf + 30.f + k * (2.f * kPressHalf - 60.f) / 12.f, Y0 + 20.f, Z0 + (Z1 - Z0) * 0.55f), 0.f,
					FVector(24.f, 20.f, (Z1 - Z0) * 0.6f));
		}

		// The tunnel: a dark passage back under the -X end, its walls and roof, a lit strip along the roof.
		{
			const float X0 = -(Ax + R + Lower.Offset - 80.f), Len = 900.f;
			UInstancedStaticMeshComponent* Dark = MakeIsm(FLinearColor(0.01f, 0.01f, 0.012f), false);
			Box(Dark, FVector(X0 - Len - 20.f, 0.f, kTunnelHigh * 0.5f - 30.f), 0.f, FVector(40.f, 2.f * kTunnelHalf, kTunnelHigh + 60.f));
			Box(Dark, FVector(X0 - Len * 0.5f, 0.f, -6.f), 0.f, FVector(Len, 2.f * kTunnelHalf, 8.f));
			for (const float Sy : {-1.f, 1.f})
				Box(Concrete, FVector(X0 - Len * 0.5f, Sy * (kTunnelHalf + 20.f), kTunnelHigh * 0.5f - 30.f), 0.f, FVector(Len, 40.f, kTunnelHigh + 60.f));
			Box(Concrete, FVector(X0 - Len * 0.5f, 0.f, kTunnelHigh + 20.f), 0.f, FVector(Len, 2.f * kTunnelHalf + 80.f, 40.f));
			Box(Lit, FVector(X0 - Len * 0.5f, 0.f, kTunnelHigh - 4.f), 0.f, FVector(Len - 60.f, 30.f, 6.f));
		}

		// The ribbon boards: 1.1 m panels round the lower deck's back wall (over its last row) and the upper deck's front.
		TArray<FTransform> Panels;
		auto Ribbon = [&](float O, float Zc) {
			const float Step = 600.f;
			Walk(O, Step, [&](const FVector& At, float Yaw, float, bool bCorner) {
				const FVector In = -FRotator(0.f, Yaw, 0.f).Vector();
				const FVector Across = FVector::CrossProduct(In, FVector::UpVector);
				const FRotator Rot = FRotationMatrix::MakeFromZX(In, Across).Rotator();
				Panels.Add(FTransform(Rot, FVector(At.X, At.Y, Zc), FVector(Step / 100.f * (bCorner ? 1.02f : 1.f), 1.1f, 1.f)));
			});
		};
		Ribbon(Lower.Back() - 2.f, Lower.Edge + 270.f);
		Ribbon(U.Offset - 82.f, U.Base - 110.f);
		FootballLighting::DressRibbons(Root, Panels);

		// (v2 step 8) The team's history: its title banners at the -X end (hung under a roof's front edge, else standing on the
		// rim on two posts), each the team's colour with the year and CHAMPIONS in its second colour and a stripe at the foot;
		// and the ring of honour, a band in the team's colour under the upper deck's ribbon on both sides, the names and
		// numbers along the +Y side (the one the main camera faces).
		if (!bPlain)
		{
			const FColor Ink = G.Secondary.ToFColor(true);
			auto Words = [&](const FString& Text, const FVector& At, float Yaw, float Size) {
				UTextRenderComponent* T = NewObject<UTextRenderComponent>(Root);
				T->SetupAttachment(Scene);
				T->SetText(FText::FromString(Text));
				T->SetTextRenderColor(Ink);
				T->SetHorizontalAlignment(EHTA_Center);
				T->SetVerticalAlignment(EVRTA_TextCenter);
				T->SetWorldSize(Size);
				T->SetCastShadow(false);
				T->SetRelativeLocationAndRotation(At, FRotator(0.f, Yaw, 0.f));
				T->RegisterComponent();
			};
			if (!G.Banners.IsEmpty())
			{
				UInstancedStaticMeshComponent* Cloth = MakeIsm(G.Primary, false);
				UInstancedStaticMeshComponent* Stripe = MakeIsm(G.Secondary, false);
				const float W = 420.f, H = 760.f;
				const bool bHung = G.HasRoof();
				const float O = bHung ? U.Offset - 280.f : U.Back() - 190.f;
				const float Top = bHung ? U.Edge + 850.f - 70.f : Rig.BackZ + 70.f + 100.f + H;
				const float X = -(Ax + R + O);
				const int32 N = G.Banners.Num();
				const float Gap = FMath::Min(560.f, 2.f * Ay / float(N));
				for (int32 i = 0; i < N; ++i)
				{
					const float Y = (0.5f * float(N - 1) - float(i)) * Gap; // (oldest on the left, seen from the field)
					Box(Cloth, FVector(X, Y, Top - H * 0.5f), 0.f, FVector(10.f, W, H));
					Box(Stripe, FVector(X + 2.f, Y, Top - H + 45.f), 0.f, FVector(10.f, W, 40.f));
					if (!bHung)
						for (const float Sy : {-1.f, 1.f})
							Box(Concrete, FVector(X - 10.f, Y + Sy * (W * 0.5f - 15.f), (Rig.BackZ + 70.f + Top - H * 0.5f) * 0.5f), 0.f, FVector(12.f, 12.f, Top - H * 0.5f - Rig.BackZ - 70.f));
					Words(G.Banners[i], FVector(X + 8.f, Y, Top - H * 0.45f), 0.f, 150.f);
					Words(TEXT("CHAMPIONS"), FVector(X + 8.f, Y, Top - H * 0.22f), 0.f, 52.f);
				}
			}
			if (!G.Ring.IsEmpty())
			{
				UInstancedStaticMeshComponent* Band = MakeIsm(G.Primary * 0.8f, false);
				const float Ob = U.Offset - 96.f, Zc = U.Base - 235.f;
				for (const float Sy : {-1.f, 1.f})
					Box(Band, FVector(0.f, Sy * (Ay + R + Ob), Zc), 0.f, FVector(2.f * Ax, 12.f, 130.f));
				const int32 N = G.Ring.Num();
				for (int32 i = 0; i < N; ++i)
				{
					const float X = -Ax + (float(i) + 0.5f) * 2.f * Ax / float(N);
					Words(FString::Printf(TEXT("%s  %d"), *G.Ring[i].Name.ToUpper(), G.Ring[i].Number), FVector(X, Ay + R + Ob - 8.f, Zc), -90.f, 100.f);
				}
			}
		}

		// The roof (step 6, teams.json's): a canopy - a ring of roof over the upper deck from its back wall to 2.5 m past its
		// front, ribs on top, a fascia at the front edge the lights hang under; a dome adds a ring of wall over the canopy's
		// front edge and a lid over the field; a retractable adds two rails over the field and its two panels, shut (a lid
		// in two halves) or parked open over the ends. The lid casts no shadow (under it the light is the indoor preset).
		if (G.HasRoof())
		{
			const float RoofZ = U.Edge + 850.f, FrontO = U.Offset - 250.f, BackO = U.Back() + 80.f;
			const float DomeZ = RoofZ + 1400.f;
			const float OpenX = Hx + FrontO, OpenY = Hy + FrontO; // the opening's half extents
			// (v2 step 8) what it's made of: grey steel, white fabric, glass panels (pale, a closer grid of trusses), or steel in
			// the team's colour.
			const FS::ERoofStyle Style = G.RoofStyle;
			const FLinearColor RoofColour = Style == FS::ERoofStyle::White ? FLinearColor(0.78f, 0.79f, 0.80f)
				: Style == FS::ERoofStyle::Glass ? FLinearColor(0.42f, 0.50f, 0.56f)
				: Style == FS::ERoofStyle::Team ? G.Primary * 0.55f + FLinearColor(0.03f, 0.03f, 0.03f) : FLinearColor(0.38f, 0.39f, 0.41f);
			const FLinearColor LidColour = Style == FS::ERoofStyle::White ? FLinearColor(0.86f, 0.87f, 0.88f)
				: Style == FS::ERoofStyle::Glass ? FLinearColor(0.58f, 0.68f, 0.76f) : FLinearColor(0.5f, 0.5f, 0.52f);
			UInstancedStaticMeshComponent* Roof = MakeIsm(RoofColour, true);
			Ring(Roof, (FrontO + BackO) * 0.5f, BackO - FrontO, RoofZ, RoofZ + 120.f);
			Ring(Facade, FrontO + 20.f, 40.f, RoofZ - 60.f, RoofZ + 200.f);
			Ring(Facade, U.Back() + 40.f, 80.f, Rig.BackZ, RoofZ); // the back wall up to the roof
			Walk((FrontO + BackO) * 0.5f, 1500.f, [&](const FVector& At, float Yaw, float, bool) {
				Box(Facade, FVector(At.X, At.Y, RoofZ + 210.f), Yaw, FVector(BackO - FrontO, 50.f, 180.f));
			});
			Rig.bUnderRoof = true;
			Rig.RoofFrontY = OpenY;
			Rig.RoofFrontZ = RoofZ - 60.f;
			Rig.bRimFixtures = false;
			Rig.bBoardLegs = false;
			// The end boards hang under the roof's front edge at the ends.
			Rig.BoardX = OpenX - 300.f;
			Rig.BoardZ = RoofZ - 100.f - G.BoardWidth * 0.375f * 0.5f;
			Rig.HangTo = RoofZ;
			// A lid over the opening: a box over the middle, one over each end's straight part and a fan of boxes on each
			// corner; X0..X1 cuts it (a retractable's two panels).
			auto Lid = [&](UInstancedStaticMeshComponent* C, float Z, float X0, float X1) {
				const float Rr = R + FrontO + 200.f;
				const float Lo = FMath::Max(X0, -(Ax + Rr)), Hi = FMath::Min(X1, Ax + Rr);
				if (Hi <= Lo) return;
				const float MLo = FMath::Max(Lo, -Ax), MHi = FMath::Min(Hi, Ax);
				if (MHi > MLo) Box(C, FVector((MLo + MHi) * 0.5f, 0.f, Z), 0.f, FVector(MHi - MLo, 2.f * (Ay + Rr), 200.f));
				for (int32 Cx = -1; Cx <= 1; Cx += 2)
				{
					const float ELo = Cx > 0 ? FMath::Max(Lo, Ax) : FMath::Max(Lo, -(Ax + Rr));
					const float EHi = Cx > 0 ? FMath::Min(Hi, Ax + Rr) : FMath::Min(Hi, -Ax);
					if (EHi <= ELo) continue;
					Box(C, FVector((ELo + EHi) * 0.5f, 0.f, Z), 0.f, FVector(EHi - ELo, 2.f * Ay, 200.f));
					for (int32 Cy = -1; Cy <= 1; Cy += 2)
						for (int32 k = 0; k < 12; ++k)
						{
							const float A = FMath::DegreesToRadians(7.5f * (k + 0.5f));
							const FVector Dir(Cx * FMath::Cos(A), Cy * FMath::Sin(A), 0.f);
							const FVector At = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * (Rr * 0.5f);
							Box(C, FVector(At.X, At.Y, Z + k * 0.3f), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)),
								FVector(Rr, Rr * FMath::DegreesToRadians(7.5f) + 10.f, 200.f));
						}
				}
			};
			UInstancedStaticMeshComponent* LidC = MakeIsm(LidColour, false);
			UInstancedStaticMeshComponent* Truss = MakeIsm(FLinearColor(0.2f, 0.2f, 0.22f), false);
			auto Trusses = [&](float Z) {
				const float TrussStep = Style == FS::ERoofStyle::Glass ? 500.f : 1500.f; // (glass: the panels' frame)
				for (float X = -OpenX + TrussStep * 0.5f; X < OpenX; X += TrussStep)
					Box(Truss, FVector(X, 0.f, Z - 160.f), 0.f, FVector(60.f, 2.f * OpenY, 120.f));
				for (const float Y : {-OpenY * 0.5f, 0.f, OpenY * 0.5f})
					Box(Truss, FVector(0.f, Y, Z - 160.f), 0.f, FVector(2.f * OpenX, 60.f, 120.f));
			};
			float Hang = RoofZ;
			if (G.Covered())
			{
				Ring(Roof, FrontO + 20.f, 40.f, RoofZ + 120.f, DomeZ); // the ring of wall up to the lid
				if (G.Roof == FS::ERoof::Retractable)
				{
					Lid(LidC, DomeZ + 100.f, -1e6f, -150.f); // the two panels, a seam between them
					Lid(LidC, DomeZ + 100.f, 150.f, 1e6f);
					Box(Truss, FVector(0.f, 0.f, DomeZ + 100.f), 0.f, FVector(300.f, 2.f * OpenY + 400.f, 180.f));
				}
				else
					Lid(LidC, DomeZ + 100.f, -1e6f, 1e6f);
				Trusses(DomeZ);
				Hang = DomeZ;
				Rig.TopZ = DomeZ - 300.f;
			}
			if (G.Roof == FS::ERoof::Retractable)
			{
				// The rails over the field, the length of the roof.
				for (const float S : {-1.f, 1.f})
					Box(Facade, FVector(0.f, S * OpenY * 0.42f, DomeZ + 360.f), 0.f, FVector(2.f * (Hx + BackO), 250.f, 300.f));
				if (!G.Covered())
				{
					// The panels parked open over the ends (each half the opening long, overhanging the ends' back).
					const float Len = OpenX;
					UInstancedStaticMeshComponent* Panel = MakeIsm(Style == FS::ERoofStyle::Steel ? FLinearColor(0.42f, 0.43f, 0.45f) : LidColour, true);
					for (const float S : {-1.f, 1.f})
						Box(Panel, FVector(S * (OpenX - 1200.f + Len * 0.5f), 0.f, DomeZ + 100.f), 0.f, FVector(Len, 2.f * OpenY * 0.42f + 900.f, 200.f));
				}
			}
			if (G.Board == FS::EBoard::Centre)
			{
				// A centre board hangs from the lid, or from two trusses across the opening.
				if (!G.Covered())
					for (const float S : {-1.f, 1.f})
						Box(Truss, FVector(S * G.BoardWidth * 0.24f, 0.f, RoofZ + 60.f), 0.f, FVector(120.f, 2.f * OpenY + 200.f, 160.f));
				Rig.BoardPlace = 2;
				const float Hc = G.BoardWidth * 0.6f * 0.375f;
				Rig.CentreZ = FMath::Max(3000.f + Hc * 0.5f, RoofZ - 800.f - Hc * 0.5f);
				Rig.HangTo = G.Covered() ? Hang : RoofZ + 60.f;
			}
		}
		int32 NumSeats = 0;
		for (UInstancedStaticMeshComponent* C : SeatPans) NumSeats += C->GetInstanceCount();
		const FString Club = ClubDeck ? FString::Printf(TEXT(" club %d to %.0f,"), ClubDeck->Rows, ClubDeck->Edge) : FString();
		const FString RoofNote = G.HasRoof() ? FString::Printf(TEXT("; %s roof%s"), FootballStadiums::RoofName(G.Roof), G.Covered() ? TEXT(", shut") : TEXT("")) : FString();
		UE_LOG(LogTemp, Log, TEXT("Football bowl: %s - lower %d rows to %.0f cm,%s upper %d to %.0f; %d seats (capacity %d)%s"),
			   bPlain ? TEXT("the plain ground") : *G.Name, Lower.Rows, Lower.Edge, *Club, U.Rows, U.Edge, NumSeats, G.Capacity, *RoofNote);
	}
	if (Fans) Fans->Finish();
	for (UInstancedStaticMeshComponent* C : SeatPans) C->MarkRenderStateDirty();
	for (UInstancedStaticMeshComponent* C : SeatBacks) C->MarkRenderStateDirty();
	// Four light towers over the corners of the upper deck (not with a roof, nor when the ground's lights are on the rims).
	if (!G.HasRoof() && G.Lights != FS::ELights::Rim)
	{
		const float TowerOff = U.Back() + 300.f;
		const float TowerTop = FMath::Max(5300.f, U.Edge + 350.f + 900.f);
		for (int32 Cx = -1; Cx <= 1; Cx += 2)
			for (int32 Cy = -1; Cy <= 1; Cy += 2)
			{
				const FVector Dir = FVector(Cx, Cy, 0.f).GetSafeNormal();
				const FVector At = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * (R + TowerOff);
				Box(Facade, FVector(At.X, At.Y, (TowerTop - 100.f) * 0.5f), 0.f, FVector(120.f, 120.f, TowerTop - 100.f));
				Box(Concrete, FVector(At.X, At.Y, TowerTop), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), FVector(60.f, 1100.f, 500.f));
				Rig.TowerHeads.Add(FTransform(FRotator(0.f, FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), 0.f), FVector(At.X, At.Y, TowerTop)));
			}
	}
	if (!G.HasRoof())
	{
		Rig.bRimFixtures = G.Lights != FS::ELights::Towers;
		Rig.bTowerBanks = G.Lights == FS::ELights::Towers;
	}
	// The lights (step 3, FootballLighting): the banks, fixtures, the video boards.
	FootballLighting::DressStadium(Root, Rig);
	if (!bOldBowl && G.Around != FS::EAround::None) BuildSurroundings(Root, Scene, G, Hy + U.Back(), Hx + U.Back());
	return Root;
}

void FootballField::PlaceStadium(AActor* Stadium, int32 Yardline, bool bHomeOffense)
{
	if (!Stadium) return;
	// Midfield is X = (50 - Yardline) yards in the snap's frame; Home's end is -X when Home has the ball.
	Stadium->SetActorLocationAndRotation(FVector((50.f - float(Yardline)) * kYard, 0.f, 0.f), FRotator(0.f, bHomeOffense ? 0.f : 180.f, 0.f));
}

AActor* FootballField::SpawnChains(UWorld* World, int32 Yardline, int32 ToGo, int32 Down, bool bHomeOffense)
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Cylinder = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (!World || !Cube || !Cylinder || Down < 1 || Down > 4 || ToGo < 1 || ToGo >= 100) return nullptr;
	AActor* Root = World->SpawnActor<AActor>(FVector::ZeroVector, FRotator::ZeroRotator);
	if (!Root) return nullptr;
	USceneComponent* Scene = NewObject<USceneComponent>(Root, TEXT("ChainsRoot"));
	Scene->SetMobility(EComponentMobility::Movable);
	Root->SetRootComponent(Scene);
	Scene->RegisterComponent();
	auto MakeIsm = [&](UStaticMesh* Mesh, const FLinearColor& Colour) {
		UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(Root);
		C->SetMobility(EComponentMobility::Movable);
		C->SetupAttachment(Scene);
		C->SetStaticMesh(Mesh);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(true);
		C->SetMaterial(0, MakeColour(Root, Colour));
		C->RegisterComponent();
		return C;
	};
	auto Add = [](UInstancedStaticMeshComponent* C, const FVector& Loc, const FVector& Size) {
		C->AddInstance(FTransform(FRotator::ZeroRotator, Loc, Size / 100.f), false);
	};
	const FLinearColor Orange(0.95f, 0.28f, 0.02f), Black(0.03f, 0.03f, 0.035f);
	UInstancedStaticMeshComponent* Poles = MakeIsm(Cylinder, Orange);
	UInstancedStaticMeshComponent* Gear = MakeIsm(Cube, Black);
	UInstancedStaticMeshComponent* Pads = MakeIsm(Cube, Orange);
	// The visitors' sideline: the home bench is +Y in the stadium's frame, which turns 180 degrees when the visitors have the ball.
	const float Sy = bHomeOffense ? -1.f : 1.f, Y = Sy * (kHalfWidth + 200.f), Face = Sy > 0.f ? -90.f : 90.f;
	const bool bGoal = Yardline + ToGo >= 100;
	const float Gain = float(ToGo) * kYard, Rear = Gain - 10.f * kYard;
	TUniquePtr<FootballCrowd::FBuilder> People;
	if (FootballCrowd::Enabled()) People = MakeUnique<FootballCrowd::FBuilder>(Root, FLinearColor::White, FLinearColor::White);
	auto Crew = [&](float X, float Dy) {
		if (People) People->Person(FVector(X, Y + Sy * Dy, 0.f), Face, Black, 2, true);
	};
	if (!bGoal)
		for (const float X : {Rear, Gain})
		{
			Add(Poles, FVector(X, Y, 120.f), FVector(6.f, 6.f, 240.f));   // the rod, 8 ft
			Add(Pads, FVector(X, Y, 250.f), FVector(8.f, 36.f, 26.f));   // its paddle
			Crew(X - 35.f, 45.f);
		}
	if (!bGoal) Add(Gear, FVector((Rear + Gain) * 0.5f, Y, 1.5f), FVector(Gain - Rear, 3.f, 3.f)); // the chain, on the ground
	// The down box: a rod with the down on a box on top, at the ball.
	Add(Poles, FVector(0.f, Y + Sy * 40.f, 120.f), FVector(6.f, 6.f, 240.f));
	Add(Pads, FVector(0.f, Y + Sy * 40.f, 262.f), FVector(10.f, 48.f, 48.f));
	for (const float Dir : {-1.f, 1.f})
	{
		UTextRenderComponent* T = NewObject<UTextRenderComponent>(Root);
		T->SetupAttachment(Scene);
		T->SetText(FText::AsNumber(Down));
		T->SetTextRenderColor(FColor::Black);
		T->SetHorizontalAlignment(EHTA_Center);
		T->SetVerticalAlignment(EVRTA_TextCenter);
		T->SetWorldSize(42.f);
		T->SetRelativeLocationAndRotation(FVector(Dir * 5.5f, Y + Sy * 40.f, 262.f), FRotator(0.f, Dir > 0.f ? 0.f : 180.f, 0.f));
		T->RegisterComponent();
	}
	Crew(-35.f, 85.f);
	// The sideline cameras: an operator either side of the ball, a few yards back, a camera on the shoulder.
	for (const float X : {-6.f * kYard, 9.f * kYard})
	{
		const FVector At(X, Y + Sy * 380.f, 0.f);
		if (People) People->Person(At, Face, Black, 2, true);
		Gear->AddInstance(FTransform(FRotator(0.f, Face, 0.f), At + FRotator(0.f, Face, 0.f).RotateVector(FVector(10.f, 28.f, 158.f)), FVector(0.55f, 0.22f, 0.28f)), false);
	}
	if (People) People->Finish();
	for (UInstancedStaticMeshComponent* C : {Poles, Gear, Pads}) C->MarkRenderStateDirty();
	return Root;
}
