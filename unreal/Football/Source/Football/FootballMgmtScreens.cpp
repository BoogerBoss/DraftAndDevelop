#include "FootballMgmtScreens.h"

#include "Blueprint/WidgetTree.h"
#include "CommonInputSubsystem.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/InputDeviceSubsystem.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Input/UIActionBindingHandle.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "Widgets/Layout/SSpacer.h"

#include "Football.h"
#include "FootballMgmtShell.h"

UFootballShellScreen::UFootballShellScreen(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	bIsBackHandler = true;    // B / Escape (the input data's back action) comes here
	SetIsFocusable(true);     // keys bubble up from the shell's buttons to NativeOnKeyDown
}

void UFootballShellScreen::SetFront(fmgmt::Front* F)
{
	Front = F;
	if (Shell.IsValid()) Shell->SetFront(F);
}

TSharedRef<SWidget> UFootballShellScreen::RebuildWidget()
{
	// what UCommonActivatableWidget::RebuildWidget does before building (its content is ours, not a widget tree): tell
	// Common UI's action router, which puts the screen in its tree so its Back binding registers
	if (!IsDesignTime()) OnRebuilding.Broadcast(*this);
	TWeakObjectPtr<UFootballShellScreen> Self(this);
	SAssignNew(Shell, SFootballShell)
		.Front(Front)
		.Device([Self]() {
			using FootballUI::EPad;
			// -FootballPad=xbox|ps: that pad's prompts whatever is plugged in (screenshot checks)
			static const EPad Forced = [] {
				FString P;
				if (!FParse::Value(FCommandLine::Get(), TEXT("FootballPad="), P)) return EPad::Keyboard;
				return P.StartsWith(TEXT("p"), ESearchCase::IgnoreCase) ? EPad::PlayStation : EPad::Xbox;
			}();
			if (Forced != EPad::Keyboard) return Forced;
			const UFootballShellScreen* S = Self.Get();
			const ULocalPlayer* LP = S ? S->GetOwningLocalPlayer() : nullptr;
			const UCommonInputSubsystem* In = LP ? UCommonInputSubsystem::Get(LP) : nullptr;
			if (!In || In->GetCurrentInputType() != ECommonInputType::Gamepad) return EPad::Keyboard;
			// which pad: the last hardware used (a DualShock / DualSense names itself); Xbox otherwise
			if (const UInputDeviceSubsystem* Dev = UInputDeviceSubsystem::Get())
			{
				const FHardwareDeviceIdentifier H = Dev->GetMostRecentlyUsedHardwareDevice(LP->GetPlatformUserId());
				const FString Name = H.HardwareDeviceIdentifier.ToString() + TEXT(" ") + H.InputClassName.ToString();
				for (const TCHAR* Tag : {TEXT("DualSense"), TEXT("DualShock"), TEXT("PlayStation"), TEXT("PS4"), TEXT("PS5")})
					if (Name.Contains(Tag)) return EPad::PlayStation;
			}
			return EPad::Xbox;
		});
	return Shell.ToSharedRef();
}

void UFootballShellScreen::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	Shell.Reset();
}

TOptional<FUIInputConfig> UFootballShellScreen::GetDesiredInputConfig() const
{
	// a menu: the mouse is free, the game gets no input
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

bool UFootballShellScreen::NativeOnHandleBackAction()
{
	// Back walks the trail; with nowhere to go it does nothing (the shell is the bottom screen: it never closes)
	if (Shell.IsValid()) Shell->Back();
	return true;
}

FReply UFootballShellScreen::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (Shell.IsValid() && Shell->HandleKey(InKeyEvent.GetKey())) return FReply::Handled();
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

TSharedRef<SWidget> UFootballMatchScreen::RebuildWidget()
{
	if (!IsDesignTime()) OnRebuilding.Broadcast(*this); // into Common UI's tree (see the shell screen)
	return SNew(SSpacer).Visibility(EVisibility::HitTestInvisible);
}

TOptional<FUIInputConfig> UFootballMatchScreen::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Game, EMouseCaptureMode::CapturePermanently);
}

TSharedRef<SWidget> UFootballMgmtRoot::RebuildWidget()
{
	// no widget blueprint: the tree is one stack of screens, built here
	if (!WidgetTree) WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"), RF_Transient);
	if (!WidgetTree->RootWidget)
	{
		Stack = WidgetTree->ConstructWidget<UCommonActivatableWidgetStack>(UCommonActivatableWidgetStack::StaticClass(), TEXT("Screens"));
		WidgetTree->RootWidget = Stack;
	}
	return Super::RebuildWidget();
}
