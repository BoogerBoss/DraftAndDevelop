#include "FootballLighting.h"

#include "FootballField.h"
#include "FootballUI.h"
#include "FootballWeather.h"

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
	if (S.Equals(TEXT("dusk"), ESearchCase::IgnoreCase) || S.Equals(TEXT("sunset"), ESearchCase::IgnoreCase)) return E::Dusk; // (sunset: built as dusk)
	if (S.Equals(TEXT("night"), ESearchCase::IgnoreCase)) return E::Night;
	if (S.Equals(TEXT("indoor"), ESearchCase::IgnoreCase)) return E::Indoor;
	return E::Day;
}
} // namespace

bool FootballLighting::Sunset()
{
	static FString S;
	static const bool b = FParse::Value(FCommandLine::Get(), TEXT("FootballLight="), S) && S.Equals(TEXT("sunset"), ESearchCase::IgnoreCase);
	return b && !GIndoor;
}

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

namespace
{
float GProgress = 0.f; // the game's progress, 0 kickoff .. 1 the final gun (SetGameProgress; the sunset preset)

// The sunset preset's look at a point in the game: a late-afternoon sun at kickoff, dusk a quarter in, night by the middle of
// the third quarter (a 4:25 kickoff in late autumn). The sun sets in the west, where dusk's is; under the horizon by night.
FLook SunsetLook(float T)
{
	const FLook Late = {-16.f, 150.f, 6.f, 4300.f, 1.3f, 0.8f, 0.005f, 0.6f, 1.f, 10.f, 1.4f};
	const FLook Dusk = LookFor(FootballLighting::EPreset::Dusk);
	FLook Night = LookFor(FootballLighting::EPreset::Night);
	Night.SunYaw = Dusk.SunYaw;
	auto Mix = [](const FLook& A, const FLook& B, float W) {
		auto L = [W](float X, float Y) { return FMath::Lerp(X, Y, W); };
		return FLook{L(A.SunPitch, B.SunPitch), L(A.SunYaw, B.SunYaw), L(A.SunLux, B.SunLux), L(A.SunKelvin, B.SunKelvin), L(A.SunAngle, B.SunAngle),
					 L(A.Sky, B.Sky), L(A.Fog, B.Fog), L(A.Bloom, B.Bloom), L(A.Banks, B.Banks), L(A.Glow, B.Glow), L(A.Board, B.Board)};
	};
	if (T < 0.25f) return Mix(Late, Dusk, FMath::SmoothStep(0.f, 1.f, T / 0.25f));
	return Mix(Dusk, Night, FMath::SmoothStep(0.f, 1.f, FMath::Clamp((T - 0.25f) / 0.3f, 0.f, 1.f)));
}

// How lit the night glows are at a point in the sunset game: 0 late afternoon, 1 dusk, 2 night.
float SunsetGlow(float T)
{
	return T < 0.25f ? T / 0.25f : 1.f + FMath::Clamp((T - 0.25f) / 0.3f, 0.f, 1.f);
}

struct FTrackedGlow
{
	TWeakObjectPtr<UMaterialInstanceDynamic> Mid;
	FName Param;
	float Dusk, Night;
};
TArray<FTrackedGlow> GGlows;

void SetGlows()
{
	const float K = SunsetGlow(GProgress);
	for (const FTrackedGlow& G : GGlows)
		if (UMaterialInstanceDynamic* M = G.Mid.Get())
			M->SetScalarParameterValue(G.Param, K < 1.f ? G.Dusk * (0.25f + 0.75f * K) : FMath::Lerp(G.Dusk, G.Night, K - 1.f));
}

// The look in the world: the sun, sky light, fog and bloom, with the weather's air over it (stadium v2 step 5) - cloud over
// the sun, the fog thicker and greyer, and a haze the light banks shine through (volumetric fog) whenever they carry the
// field outdoors (dusk, night) or the weather's in.
void ApplyLook(UWorld* World, FLook L, FootballLighting::EPreset P)
{
	using W = FootballWeather::EWeather;
	const W Weather = FootballWeather::Current();
	float FogGrey = -1.f, Extinction = 1.f;
	switch (Weather)
	{
	case W::Rain: L.SunLux *= 0.2f; L.Sky *= 0.7f; L.Fog = FMath::Max(L.Fog * 5.f, 0.03f); L.Bloom += 0.2f; FogGrey = 0.32f; Extinction = 2.f; break;
	case W::Snow: L.SunLux *= 0.15f; L.Sky *= 0.85f; L.Fog = FMath::Max(L.Fog * 4.f, 0.03f); FogGrey = 0.55f; Extinction = 1.5f; break;
	case W::Fog: L.SunLux *= 0.45f; L.Fog = 0.055f; FogGrey = 0.45f; Extinction = 3.f; break;
	default: break;
	}
	const bool bHaze = P != FootballLighting::EPreset::Indoor && (L.Banks > 0.9f || Weather != W::Clear);
	for (TActorIterator<ADirectionalLight> It(World); It; ++It)
	{
		It->SetActorRotation(FRotator(L.SunPitch, L.SunYaw, 0.f));
		if (UDirectionalLightComponent* C = Cast<UDirectionalLightComponent>(It->GetLightComponent()))
		{
			C->SetIntensity(L.SunLux);
			C->SetUseTemperature(true);
			C->SetTemperature(L.SunKelvin);
			C->SetLightColor(FLinearColor::White);
			C->SetLightSourceAngle(Weather == W::Clear ? L.SunAngle : 10.f); // (under cloud: soft shadows)
		}
	}
	for (TActorIterator<ASkyLight> It(World); It; ++It)
		if (USkyLightComponent* C = It->GetLightComponent()) C->SetIntensity(L.Sky);
	for (TActorIterator<AExponentialHeightFog> It(World); It; ++It)
		if (UExponentialHeightFogComponent* C = It->GetComponent())
		{
			static TMap<TWeakObjectPtr<UExponentialHeightFogComponent>, FLinearColor> Original;
			if (!Original.Contains(C)) Original.Add(C, C->FogInscatteringLuminance);
			C->SetFogDensity(L.Fog);
			const float Dark = FMath::Clamp(L.Sky, 0.2f, 1.f) * FMath::Clamp(L.SunLux / 9.f + 0.15f, 0.f, 1.f);
			C->SetFogInscatteringColor(FogGrey < 0.f ? Original[C] : FLinearColor(FogGrey, FogGrey * 1.03f, FogGrey * 1.08f) * Dark);
			C->SetVolumetricFog(bHaze);
			if (bHaze)
			{
				C->SetVolumetricFogScatteringDistribution(0.55f); // forward: the beams show looking toward the banks
				C->SetVolumetricFogExtinctionScale(Extinction);
				C->SetVolumetricFogAlbedo(FColor(230, 232, 238));
				C->SetVolumetricFogDistance(16000.f);
			}
		}
	for (TActorIterator<APostProcessVolume> It(World); It; ++It)
	{
		FPostProcessSettings& S = It->Settings;
		S.bOverride_BloomIntensity = true;
		S.BloomIntensity = L.Bloom;
	}
}
} // namespace

void FootballLighting::ApplyToWorld(UWorld* World)
{
	if (!World) return;
	const EPreset P = Preset();
	UE_LOG(LogTemp, Display, TEXT("Football lighting: preset %s%s%s, weather %s"), PresetName(P), Sunset() ? TEXT(" (sunset)") : TEXT(""),
		   MegaLights() ? TEXT(", MegaLights") : TEXT(""), FootballWeather::Name(FootballWeather::Current()));
	if (P != EPreset::Old) ApplyLook(World, Sunset() ? SunsetLook(GProgress) : LookFor(P), P);
	for (TActorIterator<APostProcessVolume> It(World); It; ++It)
	{
		It->Settings.bOverride_bMegaLights = true;
		It->Settings.bMegaLights = MegaLights();
	}
}

void FootballLighting::SetGameProgress(UWorld* World, float T)
{
	if (!World || !Sunset()) return;
	static float Forced = -1.f;
	static const bool bForced = FParse::Value(FCommandLine::Get(), TEXT("FootballSunsetAt="), Forced); // (review shots: hold the game at a point)
	if (bForced) T = Forced;
	T = FMath::Clamp(T, 0.f, 1.f);
	if (FMath::Abs(T - GProgress) < 0.002f) return;
	GProgress = T;
	ApplyLook(World, SunsetLook(T), Preset());
	SetGlows();
}

void FootballLighting::TrackGlow(UMaterialInstanceDynamic* Mid, FName Param, float Dusk, float Night)
{
	if (!Mid || !Sunset()) return;
	GGlows.RemoveAll([](const FTrackedGlow& G) { return !G.Mid.IsValid(); });
	GGlows.Add({Mid, Param, Dusk, Night});
	SetGlows();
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
		TrackGlow(Glow, TEXT("Intensity"), LookFor(EPreset::Dusk).Glow, LookFor(EPreset::Night).Glow);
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
	TrackGlow(M, TEXT("Intensity"), FMath::Max(Floor, 0.6f + 0.06f * LookFor(EPreset::Dusk).Glow), FMath::Max(Floor, 0.6f + 0.06f * LookFor(EPreset::Night).Glow));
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

// What a screen shows (stadium v2 step 3): the scoreboard, a home moment (the boards celebrate: the team's colour, sweeping
// bars, a strobe, the word sliding in), an away team's score (a plain card: a home crowd's boards don't cheer for them), the
// replay card. T: seconds since the moment began.
enum class EScreen : uint8 { Score, Cheer, AwayCard, Replay };

struct FScreenPainter
{
	UCanvas* Canvas = nullptr;
	FVector2D Size;
	UFont* Font = nullptr;
	void Tile(float X, float Y, float W, float Hh, const FLinearColor& C) const
	{
		FCanvasTileItem T(FVector2D(X, Y), GWhiteTexture, FVector2D(W, Hh), C);
		T.BlendMode = C.A < 1.f ? SE_BLEND_Translucent : SE_BLEND_Opaque;
		Canvas->DrawItem(T);
	}
	void Text(const FString& S, float X, float Y, float Scale, const FLinearColor& C, bool bShadow = false) const
	{
		FCanvasTextItem T(FVector2D(X, Y), FText::FromString(S), Font, C);
		T.Scale = FVector2D(Scale, Scale);
		T.bCentreX = true;
		T.bCentreY = true;
		if (bShadow) T.EnableShadow(FLinearColor(0.f, 0.f, 0.f, 0.6f), FVector2D(Scale * 1.2f, Scale * 1.2f));
		Canvas->DrawItem(T);
	}
};

FLinearColor InkOn(const FLinearColor& C)
{
	return C.R * 0.3f + C.G * 0.59f + C.B * 0.11f > 0.45f ? FLinearColor(0.02f, 0.02f, 0.02f) : FLinearColor::White;
}

const FLinearColor kBoardYellow(1.f, 0.85f, 0.1f);
const FLinearColor kBoardBlack(0.01f, 0.01f, 0.015f);

// A home moment's background: the team's colour, bars sweeping across in a darker shade, a white strobe for the first
// second and a half; the edges' chase lights.
void PaintCheer(const FScreenPainter& P, const FLinearColor& C, float T)
{
	P.Tile(0.f, 0.f, P.Size.X, P.Size.Y, C);
	const FLinearColor Dark = C * 0.62f;
	const float Pitch = 128.f, Off = FMath::Fmod(T * 420.f, Pitch);
	for (float X = -Pitch + Off; X < P.Size.X; X += Pitch) P.Tile(X, 0.f, Pitch * 0.5f, P.Size.Y, FLinearColor(Dark.R, Dark.G, Dark.B, 1.f));
	const float Lamp = P.Size.Y * 0.06f;
	const int32 Step = FMath::FloorToInt(T * 10.f);
	for (int32 i = 0; i * Lamp * 2.f < P.Size.X; ++i)
	{
		const FLinearColor L = (i + Step) % 3 == 0 ? FLinearColor::White : kBoardYellow * 0.6f;
		P.Tile(i * Lamp * 2.f, 0.f, Lamp, Lamp, L);
		P.Tile(i * Lamp * 2.f, P.Size.Y - Lamp, Lamp, Lamp, L);
	}
	if (T < 1.5f && FMath::Fmod(T, 0.3f) < 0.08f) P.Tile(0.f, 0.f, P.Size.X, P.Size.Y, FLinearColor(1.f, 1.f, 1.f, 0.7f));
}

// The word sliding in from the right and settling, with a beat.
void PaintWord(const FScreenPainter& P, const FString& Word, float Y, float Scale, const FLinearColor& Ink, float T)
{
	const float In = FMath::Clamp(T / 0.35f, 0.f, 1.f), Ease = 1.f - FMath::Square(1.f - In);
	const float X = FMath::Lerp(P.Size.X * 1.6f, P.Size.X * 0.5f, Ease);
	const float Beat = 1.f + 0.05f * FMath::Max(0.f, FMath::Sin(T * 7.f));
	P.Text(Word, X, Y, Scale * Beat, Ink, true);
}

// The ribbon's panel: home's colour and score, away's, the clock - one panel, repeated round the bowl; in a home moment,
// the word in the team's colour with the chase lights.
void DrawRibbon(AActor* Stadium, UTextureRenderTarget2D* RT, const FFootballHudState& H, EScreen Mode, float T)
{
	FScreenPainter P;
	FDrawToRenderTargetContext Ctx;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(Stadium, RT, P.Canvas, P.Size, Ctx);
	if (!P.Canvas || !GEngine) return;
	P.Font = GEngine->GetLargeFont();
	if (Mode == EScreen::Cheer)
	{
		const FLinearColor C = H.Colour[0];
		PaintCheer(P, C, T);
		P.Text(H.Abbrev[0], 110.f, P.Size.Y * 0.5f, 3.4f, InkOn(C), true);
		P.Text(H.Abbrev[0], P.Size.X - 110.f, P.Size.Y * 0.5f, 3.4f, InkOn(C), true);
		PaintWord(P, H.BoardMoment, P.Size.Y * 0.5f, 4.6f, InkOn(C), T);
		UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(Stadium, Ctx);
		return;
	}
	P.Tile(0.f, 0.f, P.Size.X, P.Size.Y, kBoardBlack);
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const float X0 = 8.f + Side * 344.f;
		P.Tile(X0, 10.f, 336.f, P.Size.Y - 20.f, H.Colour[Side]);
		const FLinearColor Ink = InkOn(H.Colour[Side]);
		P.Text(H.Abbrev[Side], X0 + 110.f, P.Size.Y * 0.5f, 4.f, Ink);
		P.Text(FString::FromInt(H.Score[Side]), X0 + 260.f, P.Size.Y * 0.5f, 5.f, Ink);
		if (H.Possession == Side) P.Tile(X0 + 30.f, P.Size.Y - 34.f, 160.f, 10.f, kBoardYellow);
	}
	// The clock and, between plays, the down under it.
	if (H.Down.IsEmpty())
		P.Text(FString::Printf(TEXT("%s  %s"), *H.Period, *H.Clock), 860.f, P.Size.Y * 0.5f, 3.2f, kBoardYellow);
	else
	{
		P.Text(FString::Printf(TEXT("%s  %s"), *H.Period, *H.Clock), 860.f, P.Size.Y * 0.31f, 2.6f, kBoardYellow);
		P.Text(H.Down, 860.f, P.Size.Y * 0.71f, 2.6f, FLinearColor::White);
	}
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(Stadium, Ctx);
}
}

static void DrawBoards(AActor* Stadium, UTextureRenderTarget2D* RT, const FFootballHudState& H);

void FootballLighting::UpdateBoards(AActor* Stadium, const FFootballHudState& H)
{
	if (!IsValid(Stadium) || !Stadium->GetWorld()) return;
	UStaticMeshComponent* Sc = nullptr;
	for (UActorComponent* C : Stadium->GetComponents())
		if (C->ComponentHasTag(kBoardTag)) Sc = Cast<UStaticMeshComponent>(C);
	UMaterialInstanceDynamic* Mid = Sc ? Cast<UMaterialInstanceDynamic>(Sc->GetMaterial(0)) : nullptr;
	UTexture* Tex = nullptr;
	if (!Mid || !Mid->GetTextureParameterValue(FName(TEXT("Screen")), Tex)) return;
	UTextureRenderTarget2D* RT = Cast<UTextureRenderTarget2D>(Tex);
	if (!RT || !GEngine) return;
	// -FootballBoardCard=<word>[,away|replay]: force a card, for review shots.
	static FString Forced;
	static const bool bForced = FParse::Value(FCommandLine::Get(), TEXT("FootballBoardCard="), Forced, false);
	FFootballHudState Hf;
	if (bForced)
	{
		Hf = H;
		FString Word = Forced, How;
		Forced.Split(TEXT(","), &Word, &How);
		Word = Word.Replace(TEXT("_"), TEXT(" "));
		if (How == TEXT("replay")) { Hf.bBoardReplay = true; Hf.BoardLine = Word; Hf.BoardTeam = 0; }
		else { Hf.BoardMoment = Word; Hf.BoardTeam = How == TEXT("away") ? 1 : 0; }
	}
	return DrawBoards(Stadium, RT, bForced ? Hf : H);
}

static void DrawBoards(AActor* Stadium, UTextureRenderTarget2D* RT, const FFootballHudState& H)
{
	// What to show, and how long it has been up (the animations run from the moment's start).
	const bool bScoreMoment = H.BoardMoment == TEXT("TOUCHDOWN") || H.BoardMoment == TEXT("FIELD GOAL") || H.BoardMoment == TEXT("EXTRA POINT");
	const EScreen Mode = H.bBoardReplay ? EScreen::Replay
		: H.BoardMoment.IsEmpty() ? EScreen::Score
		: H.BoardTeam == 0 ? EScreen::Cheer
		: (H.BoardTeam == 1 && bScoreMoment) ? EScreen::AwayCard : EScreen::Score;
	const FString Moment = Mode == EScreen::Score ? FString() : FString::Printf(TEXT("%d|%s|%s|%d"), int32(Mode), *H.BoardMoment, *H.BoardLine, H.BoardTeam);
	static TMap<TWeakObjectPtr<UTextureRenderTarget2D>, TPair<FString, double>> Began;
	const double Now = Stadium->GetWorld()->GetRealTimeSeconds();
	TPair<FString, double>& B = Began.FindOrAdd(RT);
	if (B.Key != Moment) B = TPair<FString, double>(Moment, Now);
	const float T = float(Now - B.Value);
	const bool bAnimated = Mode == EScreen::Cheer || Mode == EScreen::Replay;
	const int32 Frame = bAnimated ? FMath::FloorToInt(T * 15.f) : 0; // the animations at 15 frames a second

	// Redraw only when it changes.
	const FString Key = FString::Printf(TEXT("%s|%s|%d|%d|%s|%s|%s|%s|%d|%s|%d"), *H.Abbrev[0], *H.Abbrev[1], H.Score[0], H.Score[1], *H.Period, *H.Clock,
										*H.Down, *H.Spot, H.Possession, *Moment, Frame);
	static TMap<TWeakObjectPtr<UTextureRenderTarget2D>, FString> Shown;
	if (FString* Was = Shown.Find(RT); Was && *Was == Key) return;
	Shown.Add(RT, Key);
	for (UActorComponent* C : Stadium->GetComponents())
		if (C->ComponentHasTag(kRibbonTag))
			if (UTextureRenderTarget2D* Ribbon = ScreenOf(Cast<UPrimitiveComponent>(C))) DrawRibbon(Stadium, Ribbon, H, Mode, T);

	FScreenPainter P;
	FDrawToRenderTargetContext Ctx;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(Stadium, RT, P.Canvas, P.Size, Ctx);
	if (!P.Canvas) return;
	P.Font = GEngine->GetLargeFont();
	const float W = P.Size.X, Hh = P.Size.Y;
	auto ScoreLine = [&](float Y, float Scale, const FLinearColor& Ink) {
		P.Text(FString::Printf(TEXT("%s %d     %s %d"), *H.Abbrev[1], H.Score[1], *H.Abbrev[0], H.Score[0]), W * 0.5f, Y, Scale, Ink);
	};
	switch (Mode)
	{
	case EScreen::Cheer:
	{
		const FLinearColor C = H.Colour[0], Ink = InkOn(C);
		PaintCheer(P, C, T);
		P.Text(H.Abbrev[0], W * 0.5f, Hh * 0.17f, 3.6f, Ink, true);
		PaintWord(P, H.BoardMoment, Hh * 0.48f, H.BoardMoment.Len() > 10 ? 6.5f : 8.5f, Ink, T);
		if (T > 0.6f) ScoreLine(Hh * 0.8f, 3.6f, Ink);
		break;
	}
	case EScreen::AwayCard:
	{
		const FLinearColor C = H.Colour[1];
		P.Tile(0.f, 0.f, W, Hh, kBoardBlack);
		P.Tile(0.f, 0.f, W, 14.f, C);
		P.Tile(0.f, Hh - 14.f, W, 14.f, C);
		P.Text(FString::Printf(TEXT("%s  %s"), *H.Abbrev[1], *H.BoardMoment), W * 0.5f, Hh * 0.4f, 5.6f, FLinearColor(0.85f, 0.85f, 0.85f));
		ScoreLine(Hh * 0.74f, 3.8f, kBoardYellow);
		break;
	}
	case EScreen::Replay:
	{
		const int32 Team = FMath::Clamp(H.BoardTeam, 0, 1);
		P.Tile(0.f, 0.f, W, Hh, kBoardBlack);
		P.Tile(0.f, 0.f, 28.f, Hh, H.Colour[Team]);
		P.Tile(W - 28.f, 0.f, 28.f, Hh, H.Colour[Team]);
		if (FMath::Fmod(T, 1.f) < 0.6f) P.Tile(80.f, 46.f, 34.f, 34.f, FLinearColor(0.9f, 0.08f, 0.05f)); // the red dot, blinking
		P.Text(TEXT("INSTANT REPLAY"), W * 0.5f, Hh * 0.17f, 4.f, FLinearColor::White);
		P.Text(H.BoardLine, W * 0.5f, Hh * 0.52f, H.BoardLine.Len() > 14 ? 5.6f : 7.f, kBoardYellow, true);
		P.Tile(60.f, Hh - 52.f, W - 120.f, 12.f, FLinearColor(0.12f, 0.12f, 0.14f));
		P.Tile(60.f, Hh - 52.f, (W - 120.f) * FMath::Fmod(T / 4.f, 1.f), 12.f, FLinearColor::White); // the tape running
		break;
	}
	case EScreen::Score:
	default:
	{
		P.Tile(0.f, 0.f, W, Hh, kBoardBlack);
		// Away on the left, home on the right (as the score bug reads).
		const int32 Order[2] = {1, 0};
		for (int32 i = 0; i < 2; ++i)
		{
			const int32 Side = Order[i];
			const float X0 = 16.f + i * 504.f;
			P.Tile(X0, 16.f, 488.f, 236.f, H.Colour[Side]);
			const FLinearColor Ink = InkOn(H.Colour[Side]);
			P.Text(H.Abbrev[Side], X0 + 140.f, 134.f, 5.f, Ink);
			P.Text(FString::FromInt(H.Score[Side]), X0 + 370.f, 134.f, 8.f, Ink);
			for (int32 k = 0; k < 3; ++k) // the timeouts left
				P.Tile(X0 + 60.f + k * 60.f, 222.f, 44.f, 10.f, k < H.Timeouts[Side] ? Ink : FLinearColor(Ink.R, Ink.G, Ink.B, 0.25f));
			if (H.Possession == Side) P.Tile(X0 + 300.f, 218.f, 140.f, 18.f, kBoardYellow);
		}
		// The bottom band: the period and clock; between plays the down and distance (on a bar in the offense's colour)
		// and where the ball is.
		P.Text(FString::Printf(TEXT("%s   %s"), *H.Period, *H.Clock), 200.f, 318.f, 3.4f, kBoardYellow);
		if (!H.Down.IsEmpty())
		{
			if (H.Possession >= 0) P.Tile(400.f, 276.f, 8.f, 84.f, H.Colour[H.Possession]);
			P.Text(H.Down, 600.f, 318.f, 3.4f, FLinearColor::White);
			if (!H.Spot.IsEmpty())
			{
				P.Text(TEXT("BALL ON"), 890.f, 296.f, 1.6f, FLinearColor(0.7f, 0.7f, 0.7f));
				P.Text(H.Spot, 890.f, 336.f, 2.6f, FLinearColor::White);
			}
		}
		break;
	}
	}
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
