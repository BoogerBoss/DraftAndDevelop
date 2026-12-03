#pragma once

// The management UI's Common UI layer (docs/design/unreal-ui-plan.md): a root widget holding a stack of activatable
// screens (UCommonActivatableWidgetStack: input goes to the top one, focus comes back on Back), and the shell as the
// first screen. Both are C++ only - no widget blueprints: the root builds its widget tree in code, the shell screen's
// content is the Slate shell (SFootballShell). Common UI gives the shell B / Escape as Back (the input data's back
// action), the menu input mode while it's up, and the device in use for the action bar's prompts.

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CommonActivatableWidget.h"

#include "FootballMgmtScreens.generated.h"

class SFootballShell;
class UCommonActivatableWidgetStack;
namespace fmgmt { class Front; }

UCLASS()
class FOOTBALL_API UFootballShellScreen : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UFootballShellScreen(const FObjectInitializer& ObjectInitializer);

	void SetFront(fmgmt::Front* F); // the franchise (the stack may build the screen before this)
	TSharedPtr<SFootballShell> GetShell() const { return Shell; }

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	virtual bool NativeOnHandleBackAction() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
	fmgmt::Front* Front = nullptr;
	TSharedPtr<SFootballShell> Shell;
};

// The 3D match over the shell: an empty screen pushed on the stack while your game is played. It takes the game's
// input (Common UI's game mode); closed (DeactivateWidget) after the match, the stack drops it and the shell is back,
// activated again with its trail and place as they were.
UCLASS()
class FOOTBALL_API UFootballMatchScreen : public UCommonActivatableWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
};

UCLASS()
class FOOTBALL_API UFootballMgmtRoot : public UUserWidget
{
	GENERATED_BODY()

public:
	UCommonActivatableWidgetStack* GetStack() const { return Stack; }

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	UPROPERTY() TObjectPtr<UCommonActivatableWidgetStack> Stack;
};
