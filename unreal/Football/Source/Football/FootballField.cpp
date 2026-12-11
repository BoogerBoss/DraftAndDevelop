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
	// and up. A point on the path at offset O (cm outward), by its arc length.
	const float Hx = 7300.f, Hy = 3900.f, R = 2200.f;
	struct FDeck
	{
		float Offset, Base;  // the first row's offset outward and height
		int32 Rows;
		float Depth, Rise;   // each row
	};
	const FDeck Decks[2] = {{0.f, 150.f, 28, 85.f, 42.f}, {28.f * 85.f + 700.f, 28.f * 42.f + 900.f, 24, 85.f, 62.f}};
	for (const FDeck& D : Decks)
	{
		const bool bUpper = &D == &Decks[1];
		for (int32 Row = 0; Row < D.Rows; ++Row)
		{
			const float O = D.Offset + Row * D.Depth;
			const float Z = D.Base + Row * D.Rise;
			const float Ax = Hx - R, Ay = Hy - R, Rr = R + O;
			// The straight sides: one long box each.
			const float StepH = Z + 60.f; // the step's height to its top
			Box(Concrete, FVector(0.f, Ay + Rr + D.Depth * 0.5f, StepH * 0.5f - 60.f), 0.f, FVector(2.f * Ax, D.Depth, StepH));
			Box(Concrete, FVector(0.f, -(Ay + Rr + D.Depth * 0.5f), StepH * 0.5f - 60.f), 0.f, FVector(2.f * Ax, D.Depth, StepH));
			Box(Concrete, FVector(Ax + Rr + D.Depth * 0.5f, 0.f, StepH * 0.5f - 60.f), 0.f, FVector(D.Depth, 2.f * Ay, StepH));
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
			// The crowd on this row: a seat every 75 cm along the path (the fans: 55), 88% full. The fans face the field; the
			// visitors' fans fill the lower deck's +X, -Y corner, and the lower deck behind the -X end zone stands.
			auto Fan = [&](const FVector& At, float Yaw) {
				if (Rng.FRand() > SeatFill) return;
				if (Fans)
				{
					const bool bAway = !bUpper && At.X > Hx - R - 1200.f && At.Y < -(Hy - R - 1200.f);
					const bool bStand = !bUpper && At.X < -(Hx - R) - 200.f && FMath::Abs(At.Y) < Hy - R;
					Fans->Seat(FVector(At.X, At.Y, Z), Yaw + 180.f, bUpper, bAway, bStand);
					return;
				}
				float Pick = Rng.FRand();
				int32 Which = 0;
				while (Which < 5 && Pick > Weights[Which]) Pick -= Weights[Which++];
				const float Tall = Rng.FRandRange(62.f, 78.f);
				Box(Crowd[Which], FVector(At.X, At.Y, Z + Tall * 0.5f), Yaw, FVector(34.f, 46.f, Tall));
			};
			const float Mid = Rr + D.Depth * 0.6f;
			for (float S = -Ax; S <= Ax; S += SeatStep)
			{
				Fan(FVector(S, Ay + Mid, 0.f), 90.f);
				Fan(FVector(S, -(Ay + Mid), 0.f), -90.f);
			}
			for (float S = -Ay; S <= Ay; S += SeatStep)
			{
				Fan(FVector(Ax + Mid, S, 0.f), 0.f);
				Fan(FVector(-(Ax + Mid), S, 0.f), 180.f);
			}
			const float CornerStep = SeatStep / Mid;
			for (int32 Cx = -1; Cx <= 1; Cx += 2)
				for (int32 Cy = -1; Cy <= 1; Cy += 2)
					for (float A = CornerStep * 0.5f; A < HALF_PI; A += CornerStep)
					{
						const FVector Dir(Cx * FMath::Cos(A), Cy * FMath::Sin(A), 0.f);
						Fan(FVector(Cx * Ax, Cy * Ay, 0.f) + Dir * Mid, FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)));
					}
		}
		// The deck's front wall (a facade under the first row) and its back wall.
		const float Ax = Hx - R, Ay = Hy - R;
		for (const bool bBack : {false, true})
		{
			const float O = bBack ? D.Offset + D.Rows * D.Depth + 40.f : D.Offset - 40.f;
			const float Top = bBack ? D.Base + D.Rows * D.Rise + 350.f : D.Base + 40.f;
			const float Bottom = bBack ? D.Base - 200.f : -60.f;
			const float H = Top - Bottom, Zc = (Top + Bottom) * 0.5f, Rr = R + O;
			Box(Facade, FVector(0.f, Ay + Rr, Zc), 0.f, FVector(2.f * Ax, 80.f, H));
			Box(Facade, FVector(0.f, -(Ay + Rr), Zc), 0.f, FVector(2.f * Ax, 80.f, H));
			Box(Facade, FVector(Ax + Rr, 0.f, Zc), 0.f, FVector(80.f, 2.f * Ay, H));
			Box(Facade, FVector(-(Ax + Rr), 0.f, Zc), 0.f, FVector(80.f, 2.f * Ay, H));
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
	if (Fans) Fans->Finish();
	// Four light towers over the corners of the upper deck.
	const float TowerOff = Decks[1].Offset + Decks[1].Rows * Decks[1].Depth + 300.f;
	TArray<FTransform> TowerHeads;
	for (int32 Cx = -1; Cx <= 1; Cx += 2)
		for (int32 Cy = -1; Cy <= 1; Cy += 2)
		{
			const FVector Dir = FVector(Cx, Cy, 0.f).GetSafeNormal();
			const FVector At = FVector(Cx * (Hx - R), Cy * (Hy - R), 0.f) + Dir * (R + TowerOff);
			Box(Facade, FVector(At.X, At.Y, 2600.f), 0.f, FVector(120.f, 120.f, 5200.f));
			Box(Concrete, FVector(At.X, At.Y, 5300.f), FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), FVector(60.f, 1100.f, 500.f));
			TowerHeads.Add(FTransform(FRotator(0.f, FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), 0.f), FVector(At.X, At.Y, 5300.f)));
		}
	// The lights (step 3, FootballLighting): banks on the upper deck's rims, fixtures, the video boards over the ends.
	{
		const FDeck& U = Decks[1];
		const float Back = U.Offset + U.Rows * U.Depth + 40.f;
		FootballLighting::DressStadium(Root, Hy + Back, U.Base + U.Rows * U.Rise + 350.f, Hx + Back, TowerHeads);
	}
	return Root;
}

void FootballField::PlaceStadium(AActor* Stadium, int32 Yardline, bool bHomeOffense)
{
	if (!Stadium) return;
	// Midfield is X = (50 - Yardline) yards in the snap's frame; Home's end is -X when Home has the ball.
	Stadium->SetActorLocationAndRotation(FVector((50.f - float(Yardline)) * kYard, 0.f, 0.f), FRotator(0.f, bHomeOffense ? 0.f : 180.f, 0.f));
}
