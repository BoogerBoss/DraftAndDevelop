#include "FootballAudio.h"

#include "Components/AudioComponent.h"
#include "Dom/JsonObject.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundBase.h"

#include "Football.h"
#include "FootballUI.h"
#include "FootballUISubsystem.h"
#include "footballsim/playbook.h"

bool UFootballAudio::ShouldCreateSubsystem(UObject* Outer) const
{
	const UWorld* W = Cast<UWorld>(Outer);
	return W && W->IsGameWorld();
}

void UFootballAudio::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Load();
	// The menus' sounds and music go through here (FootballUI::Sound / PlayMusic).
	if (UFootballUISubsystem* UI = Collection.InitializeDependency<UFootballUISubsystem>())
	{
		TWeakObjectPtr<UFootballAudio> Self(this);
		UI->CueHandler = [Self](const TCHAR* Cue) {
			if (Self.IsValid()) Self->Play(Cue);
		};
		UI->MusicHandler = [Self](bool bOn) {
			if (Self.IsValid()) Self->Music(bOn);
		};
	}
}

void UFootballAudio::Deinitialize()
{
	if (CrowdComp) CrowdComp->Stop();
	if (MusicComp) MusicComp->Stop();
	Super::Deinitialize();
}

UFootballAudio* UFootballAudio::Get(const UObject* WorldContext)
{
	const UWorld* W = WorldContext ? WorldContext->GetWorld() : nullptr;
	return W ? W->GetSubsystem<UFootballAudio>() : nullptr;
}

void UFootballAudio::Load()
{
	const FString Path = FPaths::Combine(UTF8_TO_TCHAR(fsim::play_data_dir().c_str()), TEXT("sounds"), TEXT("cues.json"));
	FString Text;
	if (!FFileHelper::LoadFileToString(Text, *Path))
	{
		UE_LOG(LogFootball, Warning, TEXT("Sound table not found: %s (the game is silent)"), *Path);
		return;
	}
	TSharedPtr<FJsonObject> Root;
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Text), Root) || !Root.IsValid())
	{
		UE_LOG(LogFootball, Warning, TEXT("Sound table %s doesn't read as JSON"), *Path);
		return;
	}
	const TArray<TSharedPtr<FJsonValue>>* Rows = nullptr;
	if (!Root->TryGetArrayField(TEXT("cues"), Rows)) return;
	for (const TSharedPtr<FJsonValue>& V : *Rows)
	{
		const TSharedPtr<FJsonObject> O = V.IsValid() ? V->AsObject() : nullptr;
		if (!O.IsValid()) continue;
		FCue C;
		const FString Name = O->GetStringField(TEXT("cue"));
		C.Asset = O->GetStringField(TEXT("asset"));
		C.Volume = float(O->GetNumberField(TEXT("volume")));
		C.Pitch = float(O->GetNumberField(TEXT("pitch")));
		C.Range = float(O->GetNumberField(TEXT("range")));
		C.Bus = O->GetStringField(TEXT("bus"));
		O->TryGetBoolField(TEXT("loop"), C.bLoop);
		C.Sound = LoadObject<USoundBase>(nullptr, *C.Asset);
		if (!C.Sound)
		{
			UE_LOG(LogFootball, Warning, TEXT("Sound cue %s: no asset at %s"), *Name, *C.Asset);
		}
		else
		{
			Loaded.Add(C.Sound);
		}
		Cues.Add(Name, C);
	}
	UE_LOG(LogFootball, Log, TEXT("Sound table: %d cues from %s"), Cues.Num(), *Path);
}

UFootballAudio::FCue* UFootballAudio::Find(const FString& Cue)
{
	FCue* C = Cues.Find(Cue);
	return C && C->Sound ? C : nullptr;
}

float UFootballAudio::BusVolume(const FString& Bus) const
{
	const FFootballSettings& S = FFootballSettings::Get();
	float V = S.MasterVolume;
	if (Bus == TEXT("crowd")) V *= S.CrowdVolume;
	else if (Bus == TEXT("music")) V *= S.MusicVolume;
	else V *= S.EffectsVolume; // effects and the menus' clicks
	return V;
}

void UFootballAudio::Play(const FString& Cue, const FVector* At, float Scale)
{
	Log.Add(Cue);
	UE_LOG(LogFootball, Log, TEXT("Sound cue: %s%s"), *Cue, At ? *FString::Printf(TEXT(" at %.0f,%.0f"), At->X, At->Y) : TEXT(""));
	FCue* C = Find(Cue);
	if (!C) return;
	const float Volume = C->Volume * Scale * BusVolume(C->Bus);
	if (Volume <= 0.001f) return;
	const float Pitch = 1.f + FMath::FRandRange(-C->Pitch, C->Pitch); // (presentation only: not the sim's random)
	if (At && C->Range > 0.f)
	{
		// Carries Range yards: full within a tenth of it, gone at Range.
		USoundAttenuation* Att = NewObject<USoundAttenuation>(this);
		Att->Attenuation.bAttenuate = true;
		Att->Attenuation.bSpatialize = true;
		Att->Attenuation.AttenuationShape = EAttenuationShape::Sphere;
		Att->Attenuation.AttenuationShapeExtents = FVector(C->Range * 9.144f, 0.f, 0.f);
		Att->Attenuation.FalloffDistance = C->Range * 91.44f;
		UGameplayStatics::PlaySoundAtLocation(this, C->Sound, *At, FRotator::ZeroRotator, Volume, Pitch, 0.f, Att);
	}
	else
	{
		UGameplayStatics::PlaySound2D(this, C->Sound, Volume, Pitch);
	}
}

UAudioComponent* UFootballAudio::Loop(const FString& Cue, TObjectPtr<UAudioComponent>& Comp, bool bOn)
{
	if (!bOn)
	{
		if (Comp) Comp->FadeOut(0.8f, 0.f);
		return Comp;
	}
	FCue* C = Find(Cue);
	if (!C) return nullptr;
	if (!Comp)
	{
		Comp = UGameplayStatics::CreateSound2D(this, C->Sound, 1.f, 1.f, 0.f, nullptr, true, false);
		if (!Comp) return nullptr;
	}
	Comp->SetVolumeMultiplier(C->Volume * BusVolume(C->Bus));
	if (!Comp->IsPlaying()) Comp->FadeIn(1.f, C->Volume * BusVolume(C->Bus));
	Log.Add(Cue);
	UE_LOG(LogFootball, Log, TEXT("Sound cue: %s (loop on)"), *Cue);
	return Comp;
}

void UFootballAudio::Crowd(bool bOn)
{
	Loop(TEXT("Crowd"), CrowdComp, bOn);
}

void UFootballAudio::Music(bool bOn)
{
	Loop(TEXT("Music_Menu"), MusicComp, bOn);
}

void UFootballAudio::SetCrowd(float Level)
{
	CrowdLevel = FMath::Clamp(Level, 0.f, 2.f);
}

void UFootballAudio::Tick(float DeltaSeconds)
{
	CrowdShown = FMath::FInterpTo(CrowdShown, CrowdLevel, DeltaSeconds, 1.5f);
	if (CrowdComp && CrowdComp->IsPlaying())
		if (FCue* C = Find(TEXT("Crowd"))) CrowdComp->SetVolumeMultiplier(C->Volume * BusVolume(C->Bus) * CrowdShown);
	if (MusicComp && MusicComp->IsPlaying())
		if (FCue* C = Find(TEXT("Music_Menu"))) MusicComp->SetVolumeMultiplier(C->Volume * BusVolume(C->Bus));
}
