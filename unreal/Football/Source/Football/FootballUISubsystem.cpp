#include "FootballUISubsystem.h"

#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Input/CommonUIActionRouterBase.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

#include "FootballUI.h"

bool UFootballUISubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	const UWorld* W = Cast<UWorld>(Outer);
	return W && W->IsGameWorld();
}

void UFootballUISubsystem::Deinitialize()
{
	if (Root) Root->RemoveFromParent();
	Root = nullptr;
	Super::Deinitialize();
}

UFootballUIRoot* UFootballUISubsystem::GetRoot()
{
	if (Root) return Root;
	UWorld* W = GetWorld();
	if (!W || !W->GetGameViewport()) return nullptr;
	APlayerController* PC = W->GetFirstPlayerController();
	Root = PC ? CreateWidget<UFootballUIRoot>(PC, UFootballUIRoot::StaticClass()) : CreateWidget<UFootballUIRoot>(W, UFootballUIRoot::StaticClass());
	if (!Root) return nullptr;
	Root->AddToViewport(5);
	if (Root->Stack()) Root->Stack()->OnDisplayedWidgetChanged().AddUObject(this, &UFootballUISubsystem::OnMenuChanged);
	return Root;
}

// The last menu gone: back to the game's input (the director reads the pad itself).
void UFootballUISubsystem::OnMenuChanged(UCommonActivatableWidget* Top)
{
	if (Top || !Root) return;
	if (UCommonUIActionRouterBase* Router = UCommonUIActionRouterBase::Get(*Root))
		Router->SetActiveUIInputConfig(FUIInputConfig(ECommonInputMode::Game, EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown));
	if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->SetShowMouseCursor(false);
	}
}

void UFootballUISubsystem::PlayCue(const TCHAR* Cue)
{
	if (CueHandler) CueHandler(Cue);
}
