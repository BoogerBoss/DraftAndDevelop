#pragma once

// The game's sound (3D roadmap step 5): every cue by name from the sound table, data/sounds/cues.json - the asset it
// plays, its volume, pitch spread, how far it carries (yards; 0 = heard the same everywhere), the volume slider it follows
// and whether it loops. Point a row's asset at a real sound and the game plays it from the next launch; the placeholders
// are /Game/Audio/Placeholder/PH_*. Volumes: the Settings sliders (FFootballSettings: master x the cue's slider).
// Every cue played is logged ("Sound cue: <name>") so a capture run shows what fired.
// The crowd bed loops under the game; SetCrowd moves it (a swell on a big play, quieter on the road team's third downs).

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"

#include "FootballAudio.generated.h"

class UAudioComponent;
class USoundBase;

UCLASS()
class FOOTBALL_API UFootballAudio : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	static UFootballAudio* Get(const UObject* WorldContext);
	// Play a cue: at a place in the world (cm) if the cue carries, else everywhere. Scale: x its volume (a hit's force).
	void Play(const FString& Cue, const FVector* At = nullptr, float Scale = 1.f);
	// The crowd bed: on / off, and its level (0 quiet .. 1 normal .. 2 roaring), eased toward over a second or so.
	void Crowd(bool bOn);
	void SetCrowd(float Level);
	void Music(bool bOn);
	void Tick(float DeltaSeconds); // eases the crowd; the director calls it
	// The cues played so far, in order (captures and the report).
	const TArray<FString>& Played() const { return Log; }

private:
	struct FCue
	{
		FString Asset;
		float Volume = 1.f, Pitch = 0.f, Range = 0.f;
		FString Bus;
		bool bLoop = false;
		TObjectPtr<USoundBase> Sound = nullptr;
	};
	void Load();
	FCue* Find(const FString& Cue);
	float BusVolume(const FString& Bus) const;
	UAudioComponent* Loop(const FString& Cue, TObjectPtr<UAudioComponent>& Comp, bool bOn);

	TMap<FString, FCue> Cues;
	UPROPERTY() TArray<TObjectPtr<USoundBase>> Loaded; // keeps the sounds alive
	UPROPERTY() TObjectPtr<UAudioComponent> CrowdComp;
	UPROPERTY() TObjectPtr<UAudioComponent> MusicComp;
	float CrowdLevel = 1.f, CrowdShown = 1.f;
	TArray<FString> Log;
};
