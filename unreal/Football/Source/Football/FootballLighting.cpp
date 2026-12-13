#include "FootballLighting.h"

#include "FootballField.h"
#include "FootballUI.h"

#include "CanvasItem.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/RectLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Containers/Ticker.h"
#include "DynamicRHI.h"
#include "Engine/Canvas.h"
#include "Engine/DirectionalLight.h"
#include "Engine/Engine.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "RenderTimer.h"

namespace
{
// One preset's numbers. Lights in candelas (the banks) and lux (the sun), at the map's fixed exposure (bias 0).
struct FLook
{
	float SunPitch, SunYaw, SunLux, SunKelvin, SunAngle;
	float Sky;           // the sky light's intensity
	float Fog;           // the height fog's density
	float Bloom;
	float Banks;         // the light banks' share of their full (night) strength
	float Glow;          // the fixtures' emission
	float Board;         // the video boards' emission
};

FLook LookFor(FootballLighting::EPreset P)
{
	using E = FootballLighting::EPreset;
	switch (P)
	{
	// Day: a high sun softened a little, the banks on but mostly lost in the daylight.
	case E::Day: return {-52.f, -35.f, 9.f, 5800.f, 1.2f, 1.f, 0.004f, 0.4f, 0.25f, 4.f, 1.6f};
	// Dusk: a low orange sun across the stands, the banks carrying most of the field.
	case E::Dusk: return {-7.f, 150.f, 3.5f, 3300.f, 1.5f, 0.55f, 0.006f, 0.8f, 1.f, 25.f, 1.2f};
	// Night: the sun under the horizon (the sky goes dark), the banks light everything.
	case E::Night: return {20.f, -35.f, 0.f, 5800.f, 1.f, 0.35f, 0.008f, 1.2f, 1.f, 60.f, 1.f};
	// Indoor (step 6): night's banks under a shut roof - no sun, the sky light a little up for the bounce off the roof, the
	// air clearer, less glare.
	case E::Indoor: return {20.f, -35.f, 0.f, 5800.f, 1.f, 0.5f, 0.002f, 0.8f, 1.f, 40.f, 1.f};
	default: return {-38.f, -35.f, 9.f, 6500.f, 0.5357f, 1.f, 0.004f, 0.4f, 0.f, 0.f, 0.f};
	}
}

// The banks at full strength: each rim bank and the one over the field (candelas), and their colour (slightly cool).
constexpr float kRimCd = 15000.f;
constexpr float kTopCd = 5000.f;
constexpr float kBankKelvin = 7000.f;
const FLinearColor kFixture(0.92f, 0.96f, 1.f);
const FName kBoardTag(TEXT("FootballBoard"));
const FName kRibbonTag(TEXT("FootballRibbon"));

// -FootballBankScale=<x>: the banks' strength times x (for trying a look without a rebuild).
float BankScale()
{
	static const float X = [] { float V = 1.f; FParse::Value(FCommandLine::Get(), TEXT("FootballBankScale="), V); return FMath::Clamp(V, 0.f, 10.f); }();
	return X;
}
} // namespace

namespace
{
bool GIndoor = false; // a shut roof over the current ground (SetIndoor)

// -FootballLight=: the preset asked for, and whether one was.
FootballLighting::EPreset AskedPreset(bool* bAsked = nullptr)
{
	using E = FootballLighting::EPreset;
	static FString S;
	static const bool bGiven = FParse::Value(FCommandLine::Get(), TEXT("FootballLight="), S);
	if (bAsked) *bAsked = bGiven;
	if (!bGiven) return E::Day;
	if (S.Equals(TEXT("old"), ESearchCase::IgnoreCase)) return E::Old;
	if (S.Equals(TEXT("dusk"), ESearchCase::IgnoreCase)) return E::Dusk;
	if (S.Equals(TEXT("night"), ESearchCase::IgnoreCase)) return E::Night;
	if (S.Equals(TEXT("indoor"), ESearchCase::IgnoreCase)) return E::Indoor;
	return E::Day;
}
} // namespace

FootballLighting::EPreset FootballLighting::Preset()
{
	bool bAsked = false;
	const EPreset P = AskedPreset(&bAsked);
	return GIndoor && !bAsked ? EPreset::Indoor : P;
}

void FootballLighting::SetIndoor(UWorld* World, bool bIndoor)
{
	if (GIndoor == bIndoor) return;
	GIndoor = bIndoor;
	ApplyToWorld(World);
}

bool FootballLighting::MegaLights()
{
	static const bool b = FParse::Param(FCommandLine::Get(), TEXT("FootballMegaLights"));
	return b;
}

const TCHAR* FootballLighting::PresetName(EPreset P)
{
	switch (P)
	{
	case EPreset::Old: return TEXT("old");
	case EPreset::Dusk: return TEXT("dusk");
	case EPreset::Night: return TEXT("night");
	case EPreset::Indoor: return TEXT("indoor");
	default: return TEXT("day");
	}
}

void FootballLighting::ApplyToWorld(UWorld* World)
{
	if (!World) return;
	const EPreset P = Preset();
	UE_LOG(LogTemp, Display, TEXT("Football lighting: preset %s%s"), PresetName(P), MegaLights() ? TEXT(", MegaLights") : TEXT(""));
	if (P == EPreset::Old && !MegaLights()) return;
	const FLook L = LookFor(P);
	if (P != EPreset::Old)
	{
		for (TActorIterator<ADirectionalLight> It(World); It; ++It)
		{
			It->SetActorRotation(FRotator(L.SunPitch, L.SunYaw, 0.f));
			if (UDirectionalLightComponent* C = Cast<UDirectionalLightComponent>(It->GetLightComponent()))
			{
				C->SetIntensity(L.SunLux);
				C->SetUseTemperature(true);
				C->SetTemperature(L.SunKelvin);
				C->SetLightColor(FLinearColor::White);
				C->SetLightSourceAngle(L.SunAngle);
			}
		}
		for (TActorIterator<ASkyLight> It(World); It; ++It)
			if (USkyLightComponent* C = It->GetLightComponent()) C->SetIntensity(L.Sky);
		for (TActorIterator<AExponentialHeightFog> It(World); It; ++It)
			if (UExponentialHeightFogComponent* C = It->GetComponent()) C->SetFogDensity(L.Fog);
	}
	for (TActorIterator<APostProcessVolume> It(World); It; ++It)
	{
		FPostProcessSettings& S = It->Settings;
		if (P != EPreset::Old)
		{
			S.bOverride_BloomIntensity = true;
			S.BloomIntensity = L.Bloom;
		}
		S.bOverride_bMegaLights = true;
		S.bMegaLights = MegaLights();
	}
}

void FootballLighting::DressStadium(AActor* Stadium, const FStadiumRig& Rig)
{
	const EPreset P = Preset();
	if (!Stadium || P == EPreset::Old) return;
	UWorld* World = Stadium->GetWorld();
	USceneComponent* Root = Stadium->GetRootComponent();
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
	UMaterialInterface* GlowMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Glow.M_Glow"));
	UMaterialInterface* BoardMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Board.M_Board"));
	if (!World || !Root || !Cube) return;
	FLook L = LookFor(P);
	L.Banks *= BankScale();

	auto Aim = [](const FVector& From, const FVector& To) { return (To - From).Rotation(); };
	auto Attach = [&](USceneComponent* C, const FVector& At, const FRotator& Rot) {
		C->SetMobility(EComponentMobility::Movable);
		C->SetupAttachment(Root);
		C->SetRelativeLocationAndRotation(At, Rot);
		C->RegisterComponent();
	};

	// The light banks: each one big soft rect light (Width long) aimed at Target; with MegaLights, rows of spot lights along it
	// instead (on a long side two rows of 12 aimed at points spread down the field, as step 3; a tower 2 x 3), the same light
	// in all.
	struct FBank
	{
		FVector At, Target;
		float Width, Height, Cd;
		bool bLongSide;
		float S; // the long side's sign
	};
	TArray<FBank> Banks;
	if (Rig.bTowerBanks)
	{
		for (const FTransform& T : Rig.TowerHeads)
		{
			const FVector Head = T.GetLocation();
			Banks.Add({Head - T.GetRotation().GetForwardVector() * 80.f, FVector(Head.X * 0.25f, Head.Y * 0.2f, 0.f), 1100.f, 500.f, kRimCd * 0.5f, false, 0.f});
		}
	}
	else
		for (const float S : {-1.f, 1.f})
		{
			const FVector At = Rig.bUnderRoof ? FVector(0.f, S * (Rig.RoofFrontY + 150.f), Rig.RoofFrontZ - 150.f)
											  : FVector(0.f, S * (Rig.BackY + 300.f), Rig.BackZ + 1200.f);
			Banks.Add({At, FVector(0.f, -S * 800.f, 0.f), 6000.f, Rig.bUnderRoof ? 400.f : 500.f, kRimCd, true, S});
		}
	for (const FBank& B : Banks)
	{
		if (!MegaLights())
		{
			URectLightComponent* R = NewObject<URectLightComponent>(Stadium);
			R->SetIntensityUnits(ELightUnits::Candelas);
			R->SetIntensity(B.Cd * L.Banks);
			R->SetSourceWidth(B.Width);
			R->SetSourceHeight(B.Height);
			R->SetAttenuationRadius(30000.f);
			R->SetUseTemperature(true);
			R->SetTemperature(kBankKelvin);
			R->SetCastShadows(true);
			Attach(R, B.At, Aim(B.At, B.Target));
			continue;
		}
		const int32 Cols = B.bLongSide ? 12 : 3;
		for (int32 k = 0; k < 2 * Cols; ++k)
		{
			const int32 Col = k % Cols, Row = k / Cols;
			FVector At, Target;
			if (B.bLongSide)
			{
				At = FVector(-5500.f + Col * 1000.f, B.At.Y, B.At.Z - 100.f + Row * 250.f);
				Target = FVector(-5000.f + Col * 910.f, -B.S * (Row == 0 ? 300.f : 1800.f), 0.f);
			}
			else
			{
				At = B.At + FVector(0.f, 0.f, -110.f + Row * 220.f);
				Target = B.Target + FVector((Col - 1) * 1500.f, 0.f, 0.f);
			}
			USpotLightComponent* Sp = NewObject<USpotLightComponent>(Stadium);
			Sp->SetIntensityUnits(ELightUnits::Candelas);
			Sp->SetIntensity(B.Cd * L.Banks / float(2 * Cols) * 1.6f); // (a cone: no light spills past the field, so a little more each)
			Sp->SetInnerConeAngle(18.f);
			Sp->SetOuterConeAngle(34.f);
			Sp->SetSourceRadius(60.f);
			Sp->SetAttenuationRadius(30000.f);
			Sp->SetUseTemperature(true);
			Sp->SetTemperature(kBankKelvin);
			Sp->SetCastShadows(true);
			Attach(Sp, At, Aim(At, Target));
		}
	}
	{
		// The one over the field: soft light from above, filling the shadows the banks cast.
		URectLightComponent* R = NewObject<URectLightComponent>(Stadium);
		R->SetIntensityUnits(ELightUnits::Candelas);
		R->SetIntensity(kTopCd * L.Banks);
		R->SetSourceWidth(4000.f);
		R->SetSourceHeight(2000.f);
		R->SetAttenuationRadius(30000.f);
		R->SetUseTemperature(true);
		R->SetTemperature(kBankKelvin);
		R->SetCastShadows(true);
		Attach(R, FVector(0.f, 0.f, Rig.TopZ), FRotator(-90.f, 0.f, 0.f));
	}

	// What you see of them: a dark canopy on each rim with two rows of glowing fixtures facing the field (or the rows under
	// the roof's edge), and glowing faces on the towers' heads.
	auto MakeIsm = [&](UMaterialInterface* M) {
		UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(Stadium);
		C->SetStaticMesh(Cube);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetMaterial(0, M);
		Attach(C, FVector::ZeroVector, FRotator::ZeroRotator);
		return C;
	};
	UInstancedStaticMeshComponent* Canopy = MakeIsm(FootballField::MakeColour(Stadium, FLinearColor(0.05f, 0.05f, 0.06f)));
	Canopy->SetCastShadow(false);
	UMaterialInstanceDynamic* Glow = GlowMat ? UMaterialInstanceDynamic::Create(GlowMat, Stadium) : nullptr;
	if (Glow)
	{
		Glow->SetVectorParameterValue(TEXT("Colour"), kFixture);
		Glow->SetScalarParameterValue(TEXT("Intensity"), L.Glow);
	}
	UInstancedStaticMeshComponent* Fixtures = MakeIsm(Glow);
	Fixtures->SetCastShadow(false);
	auto Box = [](UInstancedStaticMeshComponent* C, const FVector& At, float Yaw, const FVector& Size) {
		C->AddInstance(FTransform(FRotator(0.f, Yaw, 0.f), At, Size / 100.f), false);
	};
	UInstancedStaticMeshComponent* Steel = MakeIsm(FootballField::MakeColour(Stadium, FLinearColor(0.16f, 0.165f, 0.175f)));
	Steel->SetCastShadow(false);
	// A steel bar From -> To, Thick square.
	auto Bar = [](UInstancedStaticMeshComponent* C, const FVector& From, const FVector& To, float Thick) {
		const FVector D = To - From;
		C->AddInstance(FTransform(D.Rotation(), (From + To) * 0.5f, FVector(D.Size() / 100.f, Thick / 100.f, Thick / 100.f)), false);
	};
	for (const float S : {-1.f, 1.f})
	{
		if (Rig.bUnderRoof)
		{
			for (int32 Row = 0; Row < 2; ++Row)
				for (int32 k = 0; k < 30; ++k)
					Box(Fixtures, FVector(-5800.f + k * 400.f, S * (Rig.RoofFrontY + 60.f + Row * 120.f), Rig.RoofFrontZ - 60.f - Row * 40.f), 0.f,
						FVector(220.f, 120.f, 30.f));
			continue;
		}
		if (!Rig.bRimFixtures) continue;
		Box(Canopy, FVector(0.f, S * (Rig.BackY + 480.f), Rig.BackZ + 1200.f), 0.f, FVector(12500.f, 300.f, 800.f));
		// (stadium v2 step 2) What holds it up: it stands just outside the back wall, so six steel columns from the ground to its
		// underside, a lattice of braces between them over the wall's top storey, and struts back to the wall's top.
		{
			const float Yc = S * (Rig.BackY + 480.f), Zt = Rig.BackZ + 800.f, Zl = FMath::Max(0.f, Rig.BackZ - 1400.f);
			for (int32 k = 0; k < 6; ++k)
			{
				const float X = -6250.f + k * 2500.f;
				Bar(Steel, FVector(X, Yc, -60.f), FVector(X, Yc, Zt), 70.f);
				Bar(Steel, FVector(X, Yc, Rig.BackZ), FVector(X, S * (Rig.BackY + 20.f), Rig.BackZ), 40.f);
				Bar(Steel, FVector(X, Yc, Rig.BackZ + 600.f), FVector(X, S * (Rig.BackY + 20.f), Rig.BackZ), 30.f);
				if (k == 5) continue;
				const float X1 = X + 2500.f;
				Bar(Steel, FVector(X, Yc, Zl), FVector(X1, Yc, Zt), 28.f);
				Bar(Steel, FVector(X1, Yc, Zl), FVector(X, Yc, Zt), 28.f);
				Bar(Steel, FVector(X, Yc, Zl), FVector(X1, Yc, Zl), 30.f);
				Bar(Steel, FVector(X, Yc, Rig.BackZ), FVector(X1, Yc, Rig.BackZ), 30.f);
			}
		}
		for (int32 Row = 0; Row < 2; ++Row)
			for (int32 k = 0; k < 30; ++k)
				Box(Fixtures, FVector(-5800.f + k * 400.f, S * (Rig.BackY + 320.f), Rig.BackZ + 1050.f + Row * 300.f), 0.f, FVector(220.f, 30.f, 200.f));
	}
	for (const FTransform& T : Rig.TowerHeads)
	{
		const FVector In = -T.GetRotation().GetForwardVector(); // toward the field
		for (int32 Row = 0; Row < 2; ++Row)
			for (int32 k = 0; k < 4; ++k)
			{
				const FVector Side = T.GetRotation().GetRightVector() * (-375.f + k * 250.f);
				Box(Fixtures, T.GetLocation() + In * 40.f + Side + FVector(0.f, 0.f, -110.f + Row * 220.f), T.Rotator().Yaw, FVector(20.f, 200.f, 180.f));
			}
	}

	// The video boards: over the ends of the upper deck (both, or the +X end), or four faces hung over midfield; each a dark
	// frame and a screen the score is drawn into.
	if (!Plane || !BoardMat) return;
	UTextureRenderTarget2D* Screen = UKismetRenderingLibrary::CreateRenderTarget2D(World, 1024, 384, RTF_RGBA8_SRGB, FLinearColor(0.01f, 0.01f, 0.015f));
	UMaterialInstanceDynamic* BoardMid = UMaterialInstanceDynamic::Create(BoardMat, Stadium);
	BoardMid->SetTextureParameterValue(TEXT("Screen"), Screen);
	BoardMid->SetScalarParameterValue(TEXT("Intensity"), L.Board);
	BoardMid->SetVectorParameterValue(TEXT("Flip"), FLinearColor(0.f, 0.f, 0.f, 0.f));
	// A screen W x H at At facing Facing (the field), its X across from the viewer's left to right.
	auto ScreenAt = [&](const FVector& At, const FVector& Facing, float W, float H) {
		UStaticMeshComponent* Sc = NewObject<UStaticMeshComponent>(Stadium);
		Sc->SetStaticMesh(Plane);
		Sc->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Sc->SetCastShadow(false);
		Sc->SetMaterial(0, BoardMid);
		Sc->ComponentTags.Add(kBoardTag);
		const FRotator Rot = FRotationMatrix::MakeFromZX(Facing, FVector::CrossProduct(Facing, FVector::UpVector)).Rotator();
		Attach(Sc, At, Rot);
		Sc->SetRelativeScale3D(FVector(W / 100.f, H / 100.f, 1.f));
	};
	const float W = Rig.BoardWidth, H = W * 0.375f;
	if (Rig.BoardPlace == 2)
	{
		const float Long = W * 0.6f, End = W * 0.35f, Hc = Long * 0.375f, Depth = End;
		const FVector C(0.f, 0.f, Rig.CentreZ);
		Box(Canopy, C, 0.f, FVector(Long + 60.f, Depth + 60.f, Hc + 80.f));
		for (const float S : {-1.f, 1.f})
		{
			ScreenAt(C + FVector(0.f, S * (Depth * 0.5f + 32.f), 0.f), FVector(0.f, S, 0.f), Long, Hc);
			ScreenAt(C + FVector(S * (Long * 0.5f + 32.f), 0.f, 0.f), FVector(S, 0.f, 0.f), Depth, Hc);
			for (const float T : {-1.f, 1.f}) // the cables up to the roof
				Box(Canopy, FVector(S * Long * 0.4f, T * Depth * 0.4f, (Rig.CentreZ + Hc * 0.5f + Rig.HangTo) * 0.5f), 0.f,
					FVector(12.f, 12.f, FMath::Max(10.f, Rig.HangTo - Rig.CentreZ - Hc * 0.5f)));
		}
		return;
	}
	for (const float S : {-1.f, 1.f})
	{
		if (Rig.BoardPlace == 1 && S < 0.f) continue;
		const FVector At(S * Rig.BoardX, 0.f, Rig.BoardZ);
		Box(Canopy, At + FVector(S * 90.f, 0.f, 0.f), 0.f, FVector(150.f, W + 200.f, H + 150.f));
		if (Rig.bBoardLegs)
		{
			// Its structure (step 5): two legs down to the deck's back wall, a catwalk under the screen.
			for (const float Y : {-W * 0.375f, W * 0.375f})
				Box(Canopy, FVector(At.X + S * 120.f, Y, (Rig.BackZ - 150.f + At.Z - H * 0.5f) * 0.5f), 0.f,
					FVector(140.f, 140.f, At.Z - H * 0.5f - Rig.BackZ + 150.f));
			Box(Canopy, FVector(At.X + S * 40.f, 0.f, At.Z - H * 0.5f - 40.f), 0.f, FVector(220.f, W + 100.f, 25.f));
		}
		ScreenAt(At, FVector(-S, 0.f, 0.f), W, H);
	}
}

void FootballLighting::DressRibbons(AActor* Stadium, const TArray<FTransform>& Panels)
{
	const EPreset P = Preset();
	if (!Stadium || P == EPreset::Old || Panels.IsEmpty()) return;
	UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
	UMaterialInterface* BoardMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Board.M_Board"));
	if (!Plane || !BoardMat) return;
	UTextureRenderTarget2D* Screen = UKismetRenderingLibrary::CreateRenderTarget2D(Stadium->GetWorld(), 1024, 188, RTF_RGBA8_SRGB, FLinearColor(0.01f, 0.01f, 0.015f));
	UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(BoardMat, Stadium);
	Mid->SetTextureParameterValue(TEXT("Screen"), Screen);
	Mid->SetScalarParameterValue(TEXT("Intensity"), LookFor(P).Board);
	Mid->SetVectorParameterValue(TEXT("Flip"), FLinearColor(0.f, 0.f, 0.f, 0.f));
	UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(Stadium);
	C->SetStaticMesh(Plane);
	C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	C->SetCastShadow(false);
	C->SetMaterial(0, Mid);
	C->ComponentTags.Add(kRibbonTag);
	C->SetMobility(EComponentMobility::Movable);
	C->SetupAttachment(Stadium->GetRootComponent());
	C->RegisterComponent();
	for (const FTransform& T : Panels) C->AddInstance(T, false);
	C->MarkRenderStateDirty();
}

UMaterialInterface* FootballLighting::WindowGlow(UObject* Outer, float Floor)
{
	const EPreset P = Preset();
	UMaterialInterface* GlowMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/Stadium/M_Glow.M_Glow"));
	if (P == EPreset::Old || !GlowMat) return nullptr;
	UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(GlowMat, Outer);
	M->SetVectorParameterValue(TEXT("Colour"), FLinearColor(1.f, 0.82f, 0.58f));
	M->SetScalarParameterValue(TEXT("Intensity"), FMath::Max(Floor, 0.6f + 0.06f * LookFor(P).Glow));
	return M;
}

namespace
{
UTextureRenderTarget2D* ScreenOf(UPrimitiveComponent* Sc)
{
	UMaterialInstanceDynamic* Mid = Sc ? Cast<UMaterialInstanceDynamic>(Sc->GetMaterial(0)) : nullptr;
	UTexture* Tex = nullptr;
	if (!Mid || !Mid->GetTextureParameterValue(FName(TEXT("Screen")), Tex)) return nullptr;
	return Cast<UTextureRenderTarget2D>(Tex);
}

// The ribbon's panel: home's colour and score, away's, the clock - one panel, repeated round the bowl.
void DrawRibbon(AActor* Stadium, UTextureRenderTarget2D* RT, const FFootballHudState& H)
{
	UCanvas* Canvas = nullptr;
	FVector2D Size;
	FDrawToRenderTargetContext Ctx;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(Stadium, RT, Canvas, Size, Ctx);
	if (!Canvas || !GEngine) return;
	UFont* Font = GEngine->GetLargeFont();
	auto Tile = [&](float X, float Y, float W, float Hh, const FLinearColor& C) {
		FCanvasTileItem T(FVector2D(X, Y), GWhiteTexture, FVector2D(W, Hh), C);
		T.BlendMode = SE_BLEND_Opaque;
		Canvas->DrawItem(T);
	};
	auto Text = [&](const FString& S, float X, float Y, float Scale, const FLinearColor& C) {
		FCanvasTextItem T(FVector2D(X, Y), FText::FromString(S), Font, C);
		T.Scale = FVector2D(Scale, Scale);
		T.bCentreX = true;
		T.bCentreY = true;
		Canvas->DrawItem(T);
	};
	Tile(0.f, 0.f, Size.X, Size.Y, FLinearColor(0.01f, 0.01f, 0.015f));
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const float X0 = 8.f + Side * 344.f;
		Tile(X0, 10.f, 336.f, Size.Y - 20.f, H.Colour[Side]);
		const FLinearColor C = H.Colour[Side];
		const FLinearColor Ink = C.R * 0.3f + C.G * 0.59f + C.B * 0.11f > 0.45f ? FLinearColor(0.02f, 0.02f, 0.02f) : FLinearColor::White;
		Text(H.Abbrev[Side], X0 + 110.f, Size.Y * 0.5f, 4.f, Ink);
		Text(FString::FromInt(H.Score[Side]), X0 + 260.f, Size.Y * 0.5f, 5.f, Ink);
	}
	Text(FString::Printf(TEXT("%s  %s"), *H.Period, *H.Clock), 860.f, Size.Y * 0.5f, 3.2f, FLinearColor(1.f, 0.85f, 0.1f));
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(Stadium, Ctx);
}
}

void FootballLighting::UpdateBoards(AActor* Stadium, const FFootballHudState& H)
{
	if (!IsValid(Stadium)) return;
	UStaticMeshComponent* Sc = nullptr;
	for (UActorComponent* C : Stadium->GetComponents())
		if (C->ComponentHasTag(kBoardTag)) Sc = Cast<UStaticMeshComponent>(C);
	UMaterialInstanceDynamic* Mid = Sc ? Cast<UMaterialInstanceDynamic>(Sc->GetMaterial(0)) : nullptr;
	UTexture* Tex = nullptr;
	if (!Mid || !Mid->GetTextureParameterValue(FName(TEXT("Screen")), Tex)) return;
	UTextureRenderTarget2D* RT = Cast<UTextureRenderTarget2D>(Tex);
	if (!RT || !GEngine) return;
	// Redraw only when it changes.
	const FString Key = FString::Printf(TEXT("%s|%s|%d|%d|%s|%s|%s|%d"), *H.Abbrev[0], *H.Abbrev[1], H.Score[0], H.Score[1], *H.Period, *H.Clock, *H.Down, H.Possession);
	static TMap<TWeakObjectPtr<UTextureRenderTarget2D>, FString> Shown;
	if (FString* Was = Shown.Find(RT); Was && *Was == Key) return;
	Shown.Add(RT, Key);
	for (UActorComponent* C : Stadium->GetComponents())
		if (C->ComponentHasTag(kRibbonTag))
			if (UTextureRenderTarget2D* Ribbon = ScreenOf(Cast<UPrimitiveComponent>(C))) DrawRibbon(Stadium, Ribbon, H);

	UCanvas* Canvas = nullptr;
	FVector2D Size;
	FDrawToRenderTargetContext Ctx;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(Stadium, RT, Canvas, Size, Ctx);
	if (!Canvas) return;
	auto Tile = [&](float X, float Y, float W, float Hh, const FLinearColor& C) {
		FCanvasTileItem T(FVector2D(X, Y), GWhiteTexture, FVector2D(W, Hh), C);
		T.BlendMode = SE_BLEND_Opaque;
		Canvas->DrawItem(T);
	};
	UFont* Font = GEngine->GetLargeFont();
	auto Text = [&](const FString& S, float X, float Y, float Scale, const FLinearColor& C) {
		FCanvasTextItem T(FVector2D(X, Y), FText::FromString(S), Font, C);
		T.Scale = FVector2D(Scale, Scale);
		T.bCentreX = true;
		T.bCentreY = true;
		Canvas->DrawItem(T);
	};
	Tile(0.f, 0.f, Size.X, Size.Y, FLinearColor(0.01f, 0.01f, 0.015f));
	// Away on the left, home on the right (as the score bug reads).
	const int32 Order[2] = {1, 0};
	for (int32 i = 0; i < 2; ++i)
	{
		const int32 Side = Order[i];
		const float X0 = 16.f + i * 504.f;
		Tile(X0, 16.f, 488.f, 236.f, H.Colour[Side]);
		const float Lum = H.Colour[Side].R * 0.3f + H.Colour[Side].G * 0.59f + H.Colour[Side].B * 0.11f;
		const FLinearColor Ink = Lum > 0.45f ? FLinearColor(0.02f, 0.02f, 0.02f) : FLinearColor::White;
		Text(H.Abbrev[Side], X0 + 140.f, 134.f, 5.f, Ink);
		Text(FString::FromInt(H.Score[Side]), X0 + 370.f, 134.f, 8.f, Ink);
		if (H.Possession == Side) Tile(X0 + 40.f, 222.f, 180.f, 14.f, FLinearColor(1.f, 0.85f, 0.1f));
	}
	Text(FString::Printf(TEXT("%s   %s"), *H.Period, *H.Clock), 270.f, 318.f, 4.f, FLinearColor(1.f, 0.85f, 0.1f));
	Text(H.Down, 760.f, 318.f, 4.f, FLinearColor::White);
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(Stadium, Ctx);
}

void FootballLighting::StartFrameStats()
{
	float Seconds = 0.f;
	if (!FParse::Value(FCommandLine::Get(), TEXT("FootballFrameStats="), Seconds) || Seconds <= 0.f) return;
	struct FStats
	{
		double Clock = 0.0, Settle = 5.0, Span = 0.0;
		TArray<float> Frame, Game, Render, Gpu;
	};
	TSharedRef<FStats> St = MakeShared<FStats>();
	St->Span = Seconds;
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([St](float Dt) {
		St->Clock += Dt;
		if (St->Clock < St->Settle) return true;
		St->Frame.Add(Dt * 1000.f);
		St->Game.Add(FPlatformTime::ToMilliseconds(GGameThreadTime));
		St->Render.Add(FPlatformTime::ToMilliseconds(GRenderThreadTime));
		St->Gpu.Add(FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()));
		if (St->Clock < St->Settle + St->Span) return true;
		auto Avg = [](const TArray<float>& A) { double S = 0; for (float V : A) S += V; return A.Num() ? S / A.Num() : 0.0; };
		TArray<float> Sorted = St->Frame;
		Sorted.Sort();
		const float P95 = Sorted.Num() ? Sorted[FMath::Min(Sorted.Num() - 1, int32(Sorted.Num() * 0.95f))] : 0.f;
		UE_LOG(LogTemp, Display, TEXT("Football frame stats: preset %s%s, %d frames: frame %.2f ms (p95 %.2f, %.0f fps), game %.2f, render %.2f, GPU %.2f ms"),
			   FootballLighting::PresetName(FootballLighting::Preset()), FootballLighting::MegaLights() ? TEXT(" MegaLights") : TEXT(""),
			   St->Frame.Num(), Avg(St->Frame), P95, 1000.0 / FMath::Max(0.001, Avg(St->Frame)), Avg(St->Game), Avg(St->Render), Avg(St->Gpu));
		return false;
	}));
}
