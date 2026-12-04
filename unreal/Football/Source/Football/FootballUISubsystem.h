#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"

#include "FootballUISubsystem.generated.h"

class UCommonActivatableWidget;
class UFootballUIRoot;

// One per game world: the UI root on the viewport (the HUD and the menu stack, FootballUI.h), made on first use, and
// the hook the sound table (step 5) plays its cues through.
UCLASS()
class FOOTBALL_API UFootballUISubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void Deinitialize() override;
	UFootballUIRoot* GetRoot();
	void PlayCue(const TCHAR* Cue);
	TFunction<void(const TCHAR*)> CueHandler; // set by the sound player (step 5)
	TFunction<void(bool)> MusicHandler;
	void SetMusic(bool bOn)
	{
		bMusic = bOn;
		if (MusicHandler) MusicHandler(bOn);
	}
	bool bMusic = false;

private:
	void OnMenuChanged(UCommonActivatableWidget* Top);
	UPROPERTY() TObjectPtr<UFootballUIRoot> Root;
};
