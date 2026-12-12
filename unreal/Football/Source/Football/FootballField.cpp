#include "FootballField.h"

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

const FootballField::FFieldStyle& FootballField::Style()
{
	static const FFieldStyle S = [] {
		FFieldStyle St;
		const TCHAR* Cmd = FCommandLine::Get();
		St.bPainted = !FParse::Param(Cmd, TEXT("FootballOldField"));
		St.bCollegeHashes = FParse::Param(Cmd, TEXT("FootballCollegeHashes"));
		FString Turf;
		if (FParse::Value(Cmd, TEXT("FootballTurf="), Turf)) St.bArtificial = Turf.Equals(TEXT("artificial"), ESearchCase::IgnoreCase);
		FParse::Value(Cmd, TEXT("FootballWear="), St.Wear);
		FParse::Value(Cmd, TEXT("FootballWet="), St.Wet);
		FParse::Value(Cmd, TEXT("FootballStripes="), St.Stripes);
		St.Wear = FMath::Clamp(St.Wear, 0.f, 1.5f);
		St.Wet = FMath::Clamp(St.Wet, 0.f, 1.f);
		St.Stripes = FMath::Clamp(St.Stripes, 0.f, 0.3f);
		return St;
	}();
	return S;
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
		Mid->SetScalarParameterValue(TEXT("Wear"), St.Wear);
		Mid->SetScalarParameterValue(TEXT("Wet"), St.Wet);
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
	// The end zones: each name across its end zone, reading from the field of play.
	const float NameSize = 4.f * kYard;
	if (!Paint.OwnEndZone.IsEmpty())
		if (ATextRenderActor* A = PaintText(World, Paint.OwnEndZone.ToUpper(), FVector(X(-5.f), 0.f, 3.2f), FVector(1.f, 0.f, 0.f), NameSize, White))
			Out.Add(A);
	if (!Paint.TheirEndZone.IsEmpty())
		if (ATextRenderActor* A = PaintText(World, Paint.TheirEndZone.ToUpper(), FVector(X(105.f), 0.f, 3.2f), FVector(-1.f, 0.f, 0.f), NameSize, White))
			Out.Add(A);
	if (!Paint.Midfield.IsEmpty())
		if (ATextRenderActor* A = PaintText(World, Paint.Midfield.ToUpper(), FVector(X(50.f), 0.f, 3.1f), FVector(0.f, -1.f, 0.f), 3.f * kYard, Paint.MidfieldColour))
			Out.Add(A);
}

AActor* FootballField::SpawnStadium(UWorld* World, const FLinearColor& HomeColour, const FLinearColor& AwayColour)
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

	UInstancedStaticMeshComponent* Concrete = MakeIsm(FLinearColor(0.30f, 0.30f, 0.32f), true);
	UInstancedStaticMeshComponent* Facade = MakeIsm(FLinearColor(0.12f, 0.13f, 0.16f), true);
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
	}

	// The bowl's plan: a rounded rectangle, half extents Hx x Hy at the front row, corner radius R; each row steps out
	// and up. Rows sit on paths at an offset O outward from the front row's (the corners' radius R + O).
	//
	// Step 5 (stadium plan, docs/design/stadium-plan.md): three decks - the lower bowl, a club deck with a ring of suites
	// behind it, the upper deck - each row a little steeper than the one below (a curved rake: lower 20-28 degrees, club
	// 26-30, upper 30-34, against the old 26 and 36 straight), a seat every 55 cm with an aisle every 14 m, ribbon boards
	// on the deck fronts, a press box across from the home bench, a players' tunnel under the -X end. -FootballOldBowl:
	// the two straight decks as before.
	const bool bOldBowl = FParse::Param(FCommandLine::Get(), TEXT("FootballOldBowl"));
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
		return Decks.Add_GetRef(D);
	};
	if (bOldBowl)
	{
		const float Low = FMath::RadiansToDegrees(FMath::Atan(42.f / 85.f)), Up = FMath::RadiansToDegrees(FMath::Atan(62.f / 85.f));
		AddDeck(0.f, 150.f, 28, Low, Low, 0);
		AddDeck(28.f * 85.f + 700.f, 28.f * 42.f + 900.f, 24, Up, Up, 2);
	}
	else
	{
		const FDeck Lower = AddDeck(0.f, 150.f, 26, 20.f, 28.f, 0);
		const FDeck Club = AddDeck(Lower.Back() + 150.f, Lower.Edge + 320.f, 8, 26.f, 30.f, 1);
		AddDeck(Club.Back() + 160.f, Club.Edge + kSuiteHeight + 260.f, 22, 30.f, 34.f, 2);
	}
	const FDeck* ClubDeck = bOldBowl ? nullptr : &Decks[1];

	// A ring at offset O: a band Thick deep from ZLo to ZHi along the whole path (straights one box each, corners a box
	// every 7.5 degrees). Skip(at, outward) leaves pieces out (the tunnel).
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

	// The seats (new bowl): a pan and a back per seat, in a dark shade of the home colour.
	UInstancedStaticMeshComponent* SeatPans = bOldBowl ? nullptr : MakeIsm(HomeColour * 0.32f + FLinearColor(0.02f, 0.02f, 0.02f), false);
	UInstancedStaticMeshComponent* SeatBacks = bOldBowl ? nullptr : MakeIsm(HomeColour * 0.38f + FLinearColor(0.02f, 0.02f, 0.02f), false);
	// The tunnel: under the -X end's middle, kTunnelHalf either side of the centre line, kTunnelHigh tall.
	const float kTunnelHalf = 380.f, kTunnelHigh = 330.f;
	auto InTunnel = [&](const FDeck& D, const FVector& At) {
		return !bOldBowl && D.Kind == 0 && At.X < -Ax && FMath::Abs(At.Y) < kTunnelHalf + 40.f;
	};
	// The press box: across from the home bench (the -Y side), over the club deck's back rows.
	const float kPressHalf = 1700.f;
	auto UnderPressBox = [&](const FDeck& D, int32 Row, const FVector& At) {
		return ClubDeck && D.Kind == 1 && Row >= D.Rows - 3 && At.Y < -Ay && FMath::Abs(At.X) < kPressHalf + 60.f;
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
			// an aisle every 14 m (new bowl). The fans face the field; the visitors' fans fill the lower deck's +X, -Y corner,
			// and the lower deck behind the -X end zone stands.
			auto Seat = [&](const FVector& At, float Yaw, float Along, bool bCorner) {
				if (!bOldBowl)
				{
					const float Aisle = bCorner ? 1400.f * (R + O) / (R + 2000.f) : 1400.f; // corners: aisles stay radial
					if (FMath::Fmod(Along + 100000.f, Aisle) < SeatStep * 1.6f) return;
					if ((InTunnel(D, At) && Z < kTunnelHigh + 60.f) || UnderPressBox(D, Row, At)) return;
					const FVector Out = FRotator(0.f, Yaw, 0.f).Vector();
					Box(SeatPans, FVector(At.X, At.Y, Z + 37.f) - Out * 2.f, Yaw, FVector(44.f, SeatStep * 0.84f, 6.f));
					Box(SeatBacks, FVector(At.X, At.Y, Z + 62.f) + Out * 24.f, Yaw, FVector(5.f, SeatStep * 0.84f, 42.f));
				}
				if (Rng.FRand() > SeatFill) return;
				if (Fans)
				{
					const bool bAway = !bUpper && At.X > Ax - 1200.f && At.Y < -(Ay - 1200.f);
					const bool bStand = D.Kind == 0 && At.X < -Ax - 200.f && FMath::Abs(At.Y) < Ay;
					Fans->Seat(FVector(At.X, At.Y, Z), Yaw + 180.f, bUpper, bAway, bStand);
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
		// lower deck's back wall is its front; the suites its back), the upper deck's front is a band over the suites.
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
		if (D.Kind != 1)
			Ring(Facade, D.Back() + 40.f, 80.f, D.Base - 200.f, D.Edge + 350.f);
	}

	if (!bOldBowl)
	{
		const FDeck& Lower = Decks[0];
		const FDeck& Club = Decks[1];
		const FDeck& Upper = Decks[2];
		UMaterialInterface* Warm = FootballLighting::WindowGlow(Root);
		UInstancedStaticMeshComponent* Glass = MakeIsm(FLinearColor(0.025f, 0.035f, 0.05f), false);
		UInstancedStaticMeshComponent* Lit = MakeIsm(FLinearColor(0.9f, 0.75f, 0.5f), false);
		if (Warm) Lit->SetMaterial(0, Warm);

		// The cross-aisle between the lower deck's back wall and the club deck's first row: solid.
		Ring(Concrete, Lower.Back() + 80.f + (Club.Offset - Lower.Back() - 80.f) * 0.5f, Club.Offset - Lower.Back() - 80.f, -60.f, Club.Base);
		// The suites: a ring of glass two storeys tall behind the club deck's last row, up to the upper deck's front band;
		// a floor slab between the storeys, mullions every 4 m, a lit strip under each storey's ceiling; solid behind.
		const float G0 = Club.Edge, G1 = Club.Edge + kSuiteHeight;
		const float GlassO = Club.Back() + 30.f;
		Ring(Glass, GlassO, 20.f, G0, G1);
		Ring(Concrete, GlassO - 12.f, 30.f, G0 + kSuiteHeight * 0.5f - 18.f, G0 + kSuiteHeight * 0.5f + 18.f);
		Ring(Concrete, (GlassO + 20.f + Upper.Offset) * 0.5f, Upper.Offset - GlassO - 20.f, -60.f, G1);
		for (const float Storey : {0.f, 0.5f})
			Ring(Lit, GlassO - 14.f, 6.f, G0 + kSuiteHeight * (Storey + 0.5f) - 70.f, G0 + kSuiteHeight * (Storey + 0.5f) - 45.f);
		Walk(GlassO - 15.f, 400.f, [&](const FVector& At, float Yaw, float, bool) {
			Box(Concrete, FVector(At.X, At.Y, (G0 + G1) * 0.5f), Yaw, FVector(30.f, 18.f, G1 - G0));
		});

		// The press box: across from the home bench, a long glass box standing out from the suites over the club deck's
		// back rows, taller than the suites; a concrete frame, a lit strip.
		{
			const float Y0 = -(Ay + R + Club.Offset + (Club.Rows - 3) * Club.Depth); // its front
			const float Y1 = -(Ay + R + GlassO);
			const float Z0 = Club.Z[Club.Rows - 3] + 40.f, Z1 = Upper.Base + 40.f;
			Box(Concrete, FVector(0.f, (Y0 + Y1) * 0.5f - 20.f, (Z0 + Z1) * 0.5f), 0.f, FVector(2.f * kPressHalf + 80.f, Y0 - Y1 + 40.f, Z1 - Z0));
			Box(Glass, FVector(0.f, Y0 + 12.f, Z0 + (Z1 - Z0) * 0.55f), 0.f, FVector(2.f * kPressHalf - 60.f, 20.f, (Z1 - Z0) * 0.6f));
			Box(Lit, FVector(0.f, Y0 + 24.f, Z0 + (Z1 - Z0) * 0.83f), 0.f, FVector(2.f * kPressHalf - 80.f, 6.f, 22.f));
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
		Ribbon(Upper.Offset - 82.f, Upper.Base - 110.f);
		FootballLighting::DressRibbons(Root, Panels);
		UE_LOG(LogTemp, Log, TEXT("Football bowl: lower %d rows to %.0f cm, club %d to %.0f, upper %d to %.0f; %d seats"), Lower.Rows,
			Lower.Edge, Club.Rows, Club.Edge, Upper.Rows, Upper.Edge, SeatPans->GetInstanceCount());
	}
	if (Fans) Fans->Finish();
	for (UInstancedStaticMeshComponent* C : {SeatPans, SeatBacks})
		if (C) C->MarkRenderStateDirty();
	// Four light towers over the corners of the upper deck.
	const FDeck& U = Decks.Last();
	const float TowerOff = U.Back() + 300.f;
	const float TowerTop = FMath::Max(5300.f, U.Edge + 350.f + 900.f);
	TArray<FTransform> TowerHeads;
	for (int32 Cx = -1; Cx <= 1; Cx += 2)
		for (int32 Cy = -1; Cy <= 1; Cy += 2)
		{
			const FVector Dir = FVector(Cx, Cy, 0.f).GetSafeNormal();
			const FVector At = FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * (R + TowerOff);
			Box(Facade, FVector(At.X, At.Y, (TowerTop - 100.f) * 0.5f), 0.f, FVector(120.f, 120.f, TowerTop - 100.f));
			Box(Concrete, FVector(At.X, At.Y, TowerTop), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), FVector(60.f, 1100.f, 500.f));
			TowerHeads.Add(FTransform(FRotator(0.f, FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), 0.f), FVector(At.X, At.Y, TowerTop)));
		}
	// The lights (step 3, FootballLighting): banks on the upper deck's rims, fixtures, the video boards over the ends.
	{
		const float Back = U.Back() + 40.f;
		FootballLighting::DressStadium(Root, Hy + Back, U.Edge + 350.f, Hx + Back, TowerHeads);
	}
	return Root;
}

void FootballField::PlaceStadium(AActor* Stadium, int32 Yardline, bool bHomeOffense)
{
	if (!Stadium) return;
	// Midfield is X = (50 - Yardline) yards in the snap's frame; Home's end is -X when Home has the ball.
	Stadium->SetActorLocationAndRotation(FVector((50.f - float(Yardline)) * kYard, 0.f, 0.f), FRotator(0.f, bHomeOffense ? 0.f : 180.f, 0.f));
}
