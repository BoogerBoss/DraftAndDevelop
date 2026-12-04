#include "FootballUI.h"

#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "CommonInputSettings.h"
#include "CommonUITypes.h"
#include "Components/Border.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/SizeBox.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Engine/DataTable.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "Input/CommonUIActionRouterBase.h"
#include "Misc/CommandLine.h"
#include "Misc/ConfigCacheIni.h"
#include "Styling/CoreStyle.h"
#include "Subsystems/WorldSubsystem.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

#include "FootballUISubsystem.h"

#define LOCTEXT_NAMESPACE "FootballUI"

// ---------------------------------------------------------------------------------------------
// Style

namespace FootballStyle
{
const FLinearColor Backdrop(0.f, 0.f, 0.f, 0.72f);
const FLinearColor Tile(0.035f, 0.042f, 0.058f, 0.94f);
const FLinearColor TileHi(0.06f, 0.072f, 0.098f, 0.96f);
const FLinearColor Line(0.16f, 0.19f, 0.25f, 1.f);
const FLinearColor Accent(0.11f, 0.30f, 0.85f, 1.f); // cobalt
const FLinearColor Text(0.93f, 0.94f, 0.96f, 1.f);
const FLinearColor TextDim(0.55f, 0.59f, 0.66f, 1.f);
const FLinearColor Good(0.18f, 0.72f, 0.35f, 1.f);
const FLinearColor Warn(0.95f, 0.75f, 0.15f, 1.f);
const FLinearColor Bad(0.86f, 0.22f, 0.20f, 1.f);

FSlateFontInfo Font(int32 Size, bool bBold) { return FCoreStyle::GetDefaultFontStyle(bBold ? "Bold" : "Regular", Size); }
} // namespace FootballStyle

namespace
{
using namespace FootballStyle;

FSlateBrush Rounded(const FLinearColor& Fill, float Radius = 6.f, const FLinearColor& Outline = FLinearColor::Transparent, float Width = 0.f)
{
	return FSlateRoundedBoxBrush(Fill, Radius, Outline, Width);
}

UTextBlock* MakeText(UWidgetTree* Tree, const FString& S, int32 Size, bool bBold = false, const FLinearColor& Colour = FootballStyle::Text)
{
	UTextBlock* T = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	T->SetText(FText::FromString(S));
	T->SetFont(Font(Size, bBold));
	T->SetColorAndOpacity(FSlateColor(Colour));
	return T;
}

UBorder* MakeBox(UWidgetTree* Tree, const FSlateBrush& Brush, const FMargin& Padding, UWidget* Content = nullptr)
{
	UBorder* B = Tree->ConstructWidget<UBorder>(UBorder::StaticClass());
	B->SetBrush(Brush);
	B->SetPadding(Padding);
	if (Content) B->SetContent(Content);
	return B;
}

UOverlaySlot* AddTo(UOverlay* O, UWidget* W, EHorizontalAlignment H, EVerticalAlignment V, const FMargin& Pad = FMargin())
{
	UOverlaySlot* S = O->AddChildToOverlay(W);
	S->SetHorizontalAlignment(H);
	S->SetVerticalAlignment(V);
	S->SetPadding(Pad);
	return S;
}

UVerticalBoxSlot* AddTo(UVerticalBox* B, UWidget* W, const FMargin& Pad = FMargin(), EHorizontalAlignment H = HAlign_Fill)
{
	UVerticalBoxSlot* S = B->AddChildToVerticalBox(W);
	S->SetPadding(Pad);
	S->SetHorizontalAlignment(H);
	return S;
}

UHorizontalBoxSlot* AddTo(UHorizontalBox* B, UWidget* W, const FMargin& Pad = FMargin(), bool bFill = false, EVerticalAlignment V = VAlign_Center)
{
	UHorizontalBoxSlot* S = B->AddChildToHorizontalBox(W);
	S->SetPadding(Pad);
	S->SetVerticalAlignment(V);
	if (bFill) S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	return S;
}

bool MakeTree(UUserWidget* W, TObjectPtr<UWidgetTree>& Tree)
{
	if (Tree || W->HasAnyFlags(RF_ClassDefaultObject)) return false;
	Tree = NewObject<UWidgetTree>(W, TEXT("WidgetTree"), RF_Transient);
	return true;
}

FKey StepKey(const FKeyEvent& E, int32& Dir)
{
	const FKey K = E.GetKey();
	if (K == EKeys::Left || K == EKeys::Gamepad_DPad_Left || K == EKeys::Gamepad_LeftStick_Left || K == EKeys::A) Dir = -1;
	else if (K == EKeys::Right || K == EKeys::Gamepad_DPad_Right || K == EKeys::Gamepad_LeftStick_Right || K == EKeys::D) Dir = 1;
	else Dir = 0;
	return K;
}
} // namespace

// ---------------------------------------------------------------------------------------------
// Settings

FFootballSettings& FFootballSettings::Get()
{
	static FFootballSettings S;
	static bool bLoaded = false;
	if (!bLoaded && GConfig)
	{
		bLoaded = true;
		const TCHAR* Sec = TEXT("Football.Settings");
		GConfig->GetInt(Sec, TEXT("QuarterMinutes"), S.QuarterMinutes, GGameUserSettingsIni);
		GConfig->GetFloat(Sec, TEXT("MasterVolume"), S.MasterVolume, GGameUserSettingsIni);
		GConfig->GetFloat(Sec, TEXT("EffectsVolume"), S.EffectsVolume, GGameUserSettingsIni);
		GConfig->GetFloat(Sec, TEXT("CrowdVolume"), S.CrowdVolume, GGameUserSettingsIni);
		GConfig->GetFloat(Sec, TEXT("MusicVolume"), S.MusicVolume, GGameUserSettingsIni);
		GConfig->GetBool(Sec, TEXT("PlayClock"), S.bPlayClock, GGameUserSettingsIni);
		GConfig->GetInt(Sec, TEXT("Camera"), S.Camera, GGameUserSettingsIni);
		if (!QuarterChoices().Contains(S.QuarterMinutes)) S.QuarterMinutes = 2;
		S.Camera = FMath::Clamp(S.Camera, 0, 2);
	}
	return S;
}

void FFootballSettings::Save() const
{
	if (!GConfig) return;
	const TCHAR* Sec = TEXT("Football.Settings");
	GConfig->SetInt(Sec, TEXT("QuarterMinutes"), QuarterMinutes, GGameUserSettingsIni);
	GConfig->SetFloat(Sec, TEXT("MasterVolume"), MasterVolume, GGameUserSettingsIni);
	GConfig->SetFloat(Sec, TEXT("EffectsVolume"), EffectsVolume, GGameUserSettingsIni);
	GConfig->SetFloat(Sec, TEXT("CrowdVolume"), CrowdVolume, GGameUserSettingsIni);
	GConfig->SetFloat(Sec, TEXT("MusicVolume"), MusicVolume, GGameUserSettingsIni);
	GConfig->SetBool(Sec, TEXT("PlayClock"), bPlayClock, GGameUserSettingsIni);
	GConfig->SetInt(Sec, TEXT("Camera"), Camera, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
}

const TArray<int32>& FFootballSettings::QuarterChoices()
{
	static const TArray<int32> C = {1, 2, 3, 5, 8, 15};
	return C;
}

FText FFootballSettings::CameraName(int32 C)
{
	switch (C)
	{
	case 1: return LOCTEXT("CamHigh", "High");
	case 2: return LOCTEXT("CamBroadcast", "Broadcast");
	default: return LOCTEXT("CamBehind", "Behind the QB");
	}
}

// ---------------------------------------------------------------------------------------------
// Button

UFootballButtonStyle::UFootballButtonStyle()
{
	NormalBase = Rounded(Tile, 4.f, Line, 1.f);
	NormalHovered = Rounded(TileHi, 4.f, Accent, 2.f);
	NormalPressed = Rounded(Accent * 0.6f, 4.f, Accent, 2.f);
	SelectedBase = NormalHovered;
	SelectedHovered = NormalHovered;
	SelectedPressed = NormalPressed;
	Disabled = Rounded(Tile * 0.6f, 4.f, Line, 1.f);
	ButtonPadding = FMargin(0.f);
	CustomPadding = FMargin(0.f);
	MinWidth = 0;
	MinHeight = 0;
}

bool UFootballButton::Initialize()
{
	if (MakeTree(this, WidgetTree))
	{
		UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		LabelText = MakeText(WidgetTree, TEXT(""), 20, true);
		LeftArrow = MakeText(WidgetTree, TEXT("<"), 18, true, Accent);
		ValueText = MakeText(WidgetTree, TEXT(""), 20, false);
		RightArrow = MakeText(WidgetTree, TEXT(">"), 18, true, Accent);
		AddTo(Row, LabelText, FMargin(0.f), true);
		AddTo(Row, LeftArrow, FMargin(16.f, 0.f, 10.f, 0.f));
		AddTo(Row, ValueText);
		AddTo(Row, RightArrow, FMargin(10.f, 0.f, 0.f, 0.f));
		// A cobalt edge down the left side when focused (the button style draws the rest).
		Edge = MakeBox(WidgetTree, Rounded(FLinearColor::Transparent, 4.f), FMargin(22.f, 12.f, 22.f, 12.f), Row);
		WidgetTree->RootWidget = Edge;
		SetStyle(UFootballButtonStyle::StaticClass());
	}
	const bool b = Super::Initialize();
	ShowFocus(false);
	return b;
}

void UFootballButton::SetLabel(const FText& Label, const FText& Value, const FLinearColor& ValueColour)
{
	LabelText->SetText(Label);
	ValueText->SetText(Value);
	ValueText->SetColorAndOpacity(FSlateColor(ValueColour));
	const ESlateVisibility Arrows = bOption ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed;
	LeftArrow->SetVisibility(Arrows);
	RightArrow->SetVisibility(Arrows);
	ValueText->SetVisibility(Value.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

void UFootballButton::NativeOnClicked()
{
	Super::NativeOnClicked();
	if (OnPress) OnPress();
}

void UFootballButton::NativeOnHovered()
{
	Super::NativeOnHovered();
	ShowFocus(true);
}

void UFootballButton::NativeOnUnhovered()
{
	Super::NativeOnUnhovered();
	ShowFocus(HasFocusedDescendants());
}

void UFootballButton::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);
	ShowFocus(true);
	FootballUI::Sound(GetWorld(), TEXT("UI_Move"));
}

void UFootballButton::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnRemovedFromFocusPath(InFocusEvent);
	ShowFocus(IsHovered());
}

void UFootballButton::ShowFocus(bool bOn)
{
	if (!Edge) return;
	Edge->SetBrush(Rounded(bOn ? Accent * FLinearColor(1.f, 1.f, 1.f, 0.35f) : FLinearColor::Transparent, 4.f, bOn ? Accent : FLinearColor::Transparent, bOn ? 2.f : 0.f));
	if (LabelText) LabelText->SetColorAndOpacity(FSlateColor(bOn ? FLinearColor::White : FootballStyle::Text));
}

// ---------------------------------------------------------------------------------------------
// Menu

UFootballMenu::UFootballMenu(const FObjectInitializer& Init) : Super(Init)
{
	bIsBackHandler = true;
	bAutoRestoreFocus = true;
}

bool UFootballMenu::Initialize()
{
	if (MakeTree(this, WidgetTree))
	{
		RootOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
		Dim = MakeBox(WidgetTree, FSlateColorBrush(FLinearColor::White), FMargin(0.f));
		Dim->SetBrushColor(Backdrop);
		AddTo(RootOverlay, Dim, HAlign_Fill, VAlign_Fill);

		UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		TitleText = MakeText(WidgetTree, TEXT(""), 44, true);
		SubtitleText = MakeText(WidgetTree, TEXT(""), 16, false, TextDim);
		AddTo(Col, TitleText, FMargin(0.f, 0.f, 0.f, 2.f));
		// The cobalt rule under the title.
		USizeBox* Rule = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		Rule->SetHeightOverride(3.f);
		Rule->SetWidthOverride(120.f);
		Rule->SetContent(MakeBox(WidgetTree, FSlateColorBrush(Accent), FMargin(0.f)));
		AddTo(Col, Rule, FMargin(0.f, 6.f, 0.f, 8.f), HAlign_Left);
		AddTo(Col, SubtitleText, FMargin(0.f, 0.f, 0.f, 22.f));
		List = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		AddTo(Col, List);
		FooterText = MakeText(WidgetTree, TEXT(""), 14, false, TextDim);
		FooterText->SetAutoWrapText(true);
		AddTo(Col, FooterText, FMargin(0.f, 18.f, 0.f, 0.f));

		USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		Width->SetWidthOverride(560.f);
		Panel = MakeBox(WidgetTree, Rounded(Tile, 8.f, Line, 1.f), FMargin(40.f, 34.f, 40.f, 34.f), Col);
		Width->SetContent(Panel);
		AddTo(RootOverlay, Width, HAlign_Left, VAlign_Center, FMargin(110.f, 0.f, 0.f, 0.f));
		WidgetTree->RootWidget = RootOverlay;
	}
	return Super::Initialize();
}

void UFootballMenu::Setup(const FText& Title, const FText& Subtitle, TArray<FFootballMenuEntry> InEntries, TFunction<void()> InOnBack, bool bOverGame)
{
	Entries = MoveTemp(InEntries);
	OnBack = MoveTemp(InOnBack);
	bCentre = bOverGame;
	TitleText->SetText(Title);
	SubtitleText->SetText(Subtitle);
	SubtitleText->SetVisibility(Subtitle.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	Dim->SetBrushColor(bOverGame ? FLinearColor(0.f, 0.f, 0.f, 0.55f) : FLinearColor(0.f, 0.f, 0.f, 0.25f));
	if (UOverlaySlot* S = Cast<UOverlaySlot>(Panel->GetParent()->Slot))
	{
		S->SetHorizontalAlignment(bOverGame ? HAlign_Center : HAlign_Left);
		S->SetPadding(bOverGame ? FMargin(0.f) : FMargin(110.f, 0.f, 0.f, 0.f));
	}
	List->ClearChildren();
	Buttons.Reset();
	for (int32 i = 0; i < Entries.Num(); ++i)
	{
		UFootballButton* B = CreateWidget<UFootballButton>(this, UFootballButton::StaticClass());
		B->bOption = bool(Entries[i].OnStep);
		const int32 Index = i;
		B->OnPress = [this, Index]() {
			FFootballMenuEntry& E = Entries[Index];
			LastFocus = Index;
			FootballUI::Sound(GetWorld(), TEXT("UI_Confirm"));
			if (E.OnPress) E.OnPress();
			else if (E.OnStep) E.OnStep(1);
			if (Buttons.IsValidIndex(Index)) Refresh();
		};
		AddTo(List, B, FMargin(0.f, 0.f, 0.f, 8.f));
		Buttons.Add(B);
	}
	SetFooter(FText::GetEmpty());
	Refresh();
}

void UFootballMenu::Refresh()
{
	for (int32 i = 0; i < Buttons.Num() && i < Entries.Num(); ++i)
	{
		const FFootballMenuEntry& E = Entries[i];
		Buttons[i]->SetLabel(E.Label, E.Value ? E.Value() : FText::GetEmpty(), E.ValueColour ? E.ValueColour() : FootballStyle::Text);
	}
}

void UFootballMenu::SetFooter(const FText& Footer)
{
	FooterText->SetText(Footer);
	FooterText->SetVisibility(Footer.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

UWidget* UFootballMenu::NativeGetDesiredFocusTarget() const
{
	if (Buttons.IsValidIndex(LastFocus)) return Buttons[LastFocus];
	return Buttons.Num() > 0 ? Buttons[0].Get() : nullptr;
}

bool UFootballMenu::NativeOnHandleBackAction()
{
	if (!OnBack) return true; // (the main menu: B does nothing)
	FootballUI::Sound(GetWorld(), TEXT("UI_Back"));
	TFunction<void()> Back = OnBack; // (it may pop this menu)
	Back();
	return true;
}

TOptional<FUIInputConfig> UFootballMenu::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

void UFootballMenu::NativeOnActivated()
{
	Super::NativeOnActivated();
	Refresh();
}

FReply UFootballMenu::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	int32 Dir = 0;
	StepKey(InKeyEvent, Dir);
	if (Dir != 0)
	{
		for (int32 i = 0; i < Buttons.Num(); ++i)
		{
			if (!Entries.IsValidIndex(i) || !Entries[i].OnStep) continue;
			if (Buttons[i]->HasAnyUserFocus() || Buttons[i]->HasFocusedDescendants())
			{
				LastFocus = i;
				Entries[i].OnStep(Dir);
				FootballUI::Sound(GetWorld(), TEXT("UI_Move"));
				Refresh();
				return FReply::Handled();
			}
		}
	}
	return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

// ---------------------------------------------------------------------------------------------
// Halftime and final

UFootballSummary::UFootballSummary(const FObjectInitializer& Init) : Super(Init)
{
	bIsBackHandler = true;
}

bool UFootballSummary::Initialize()
{
	if (MakeTree(this, WidgetTree))
	{
		UOverlay* O = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
		UBorder* Dim = MakeBox(WidgetTree, FSlateColorBrush(FLinearColor::White), FMargin(0.f));
		Dim->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.6f));
		AddTo(O, Dim, HAlign_Fill, VAlign_Fill);
		Body = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		Width->SetWidthOverride(900.f);
		Width->SetContent(MakeBox(WidgetTree, Rounded(Tile, 8.f, Line, 1.f), FMargin(40.f, 30.f), Body));
		AddTo(O, Width, HAlign_Center, VAlign_Center);
		WidgetTree->RootWidget = O;
	}
	return Super::Initialize();
}

void UFootballSummary::Setup(const FFootballSummaryData& In)
{
	Data = In;
	Body->ClearChildren();
	AddTo(Body, MakeText(WidgetTree, Data.Title.ToString(), 40, true), FMargin(0.f, 0.f, 0.f, 4.f));
	USizeBox* Rule = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
	Rule->SetHeightOverride(3.f);
	Rule->SetWidthOverride(120.f);
	Rule->SetContent(MakeBox(WidgetTree, FSlateColorBrush(Accent), FMargin(0.f)));
	AddTo(Body, Rule, FMargin(0.f, 4.f, 0.f, 18.f), HAlign_Left);

	// The score by quarter: a row a team (its colour chip, the abbreviation, Q1-Q4, OT if played, the total).
	auto Cell = [&](UHorizontalBox* Row, const FString& S, float W, bool bBold, const FLinearColor& C, ETextJustify::Type J = ETextJustify::Center) {
		USizeBox* Box = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		Box->SetWidthOverride(W);
		UTextBlock* T = MakeText(WidgetTree, S, 22, bBold, C);
		T->SetJustification(J);
		Box->SetContent(T);
		AddTo(Row, Box);
	};
	{
		UHorizontalBox* Head = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		Cell(Head, TEXT(""), 260.f, false, TextDim, ETextJustify::Left);
		for (int32 q = 0; q < 4; ++q) Cell(Head, FString::Printf(TEXT("%d"), q + 1), 70.f, false, TextDim);
		if (Data.bOvertime) Cell(Head, TEXT("OT"), 70.f, false, TextDim);
		Cell(Head, TEXT("T"), 90.f, true, TextDim);
		AddTo(Body, Head, FMargin(0.f, 0.f, 0.f, 6.f));
	}
	for (int32 Side = 1; Side >= 0; --Side) // away first, as a box score lists them
	{
		UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		USizeBox* Chip = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		Chip->SetWidthOverride(8.f);
		Chip->SetHeightOverride(30.f);
		Chip->SetContent(MakeBox(WidgetTree, Rounded(Data.Colour[Side], 2.f), FMargin(0.f)));
		AddTo(Row, Chip, FMargin(0.f, 0.f, 12.f, 0.f));
		Cell(Row, Data.Name[Side], 240.f, true, FootballStyle::Text, ETextJustify::Left);
		for (int32 q = 0; q < 4; ++q) Cell(Row, FString::FromInt(Data.Quarters[Side][q]), 70.f, false, FootballStyle::Text);
		if (Data.bOvertime) Cell(Row, FString::FromInt(Data.Quarters[Side][4]), 70.f, false, FootballStyle::Text);
		Cell(Row, FString::FromInt(Data.Score[Side]), 90.f, true, FLinearColor::White);
		AddTo(Body, MakeBox(WidgetTree, Rounded(TileHi, 4.f), FMargin(10.f, 6.f), Row), FMargin(0.f, 0.f, 0.f, 6.f));
	}

	// The team box.
	if (Data.TeamRows.Num() > 0)
	{
		UHorizontalBox* Head = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		Cell(Head, TEXT("TEAM"), 300.f, true, TextDim, ETextJustify::Left);
		Cell(Head, Data.Abbrev[1], 150.f, true, TextDim);
		Cell(Head, Data.Abbrev[0], 150.f, true, TextDim);
		AddTo(Body, Head, FMargin(0.f, 18.f, 0.f, 4.f));
		for (const auto& R : Data.TeamRows)
		{
			UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
			USizeBox* L = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
			L->SetWidthOverride(300.f);
			L->SetContent(MakeText(WidgetTree, R.Key, 17, false, TextDim));
			AddTo(Row, L);
			for (const FString* V : {&R.Value.Value, &R.Value.Key}) // away, home
			{
				USizeBox* B = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
				B->SetWidthOverride(150.f);
				UTextBlock* T = MakeText(WidgetTree, *V, 17);
				T->SetJustification(ETextJustify::Center);
				B->SetContent(T);
				AddTo(Row, B);
			}
			AddTo(Body, Row, FMargin(0.f, 1.f));
		}
	}
	if (Data.Leaders.Num() > 0)
	{
		AddTo(Body, MakeText(WidgetTree, TEXT("LEADERS"), 17, true, TextDim), FMargin(0.f, 16.f, 0.f, 4.f));
		for (const FString& L : Data.Leaders) AddTo(Body, MakeText(WidgetTree, L, 17), FMargin(0.f, 1.f));
	}

	UHorizontalBox* Buttons = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
	Continue = CreateWidget<UFootballButton>(this, UFootballButton::StaticClass());
	Continue->SetLabel(Data.ButtonText);
	Continue->OnPress = [this]() {
		FootballUI::Sound(GetWorld(), TEXT("UI_Confirm"));
		if (Data.OnContinue)
		{
			TFunction<void()> F = Data.OnContinue;
			F();
		}
	};
	AddTo(Buttons, Continue, FMargin(0.f, 0.f, 12.f, 0.f));
	Second = nullptr;
	if (!Data.SecondButtonText.IsEmpty())
	{
		Second = CreateWidget<UFootballButton>(this, UFootballButton::StaticClass());
		Second->SetLabel(Data.SecondButtonText);
		Second->OnPress = [this]() {
			FootballUI::Sound(GetWorld(), TEXT("UI_Confirm"));
			if (Data.OnSecond)
			{
				TFunction<void()> F = Data.OnSecond;
				F();
			}
		};
		AddTo(Buttons, Second);
	}
	AddTo(Body, Buttons, FMargin(0.f, 24.f, 0.f, 0.f), HAlign_Left);
}

UWidget* UFootballSummary::NativeGetDesiredFocusTarget() const { return Continue; }

bool UFootballSummary::NativeOnHandleBackAction() { return true; } // (pick a button)

TOptional<FUIInputConfig> UFootballSummary::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

// ---------------------------------------------------------------------------------------------
// HUD

bool UFootballHud::Initialize()
{
	if (MakeTree(this, WidgetTree))
	{
		RootOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());

		// The score bug, bottom centre (a broadcast's): [AWAY chip | score] [HOME chip | score] [period clock] [down & dist]
		UHorizontalBox* BugRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		for (int32 Side = 1; Side >= 0; --Side)
		{
			UHorizontalBox* Team = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
			UVerticalBox* NameCol = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
			AbbrevText[Side] = MakeText(WidgetTree, TEXT(""), 22, true, FLinearColor::White);
			AddTo(NameCol, AbbrevText[Side]);
			UHorizontalBox* Under = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
			TimeoutText[Side] = MakeText(WidgetTree, TEXT(""), 11, true, FLinearColor(1.f, 0.85f, 0.3f));
			BallText[Side] = MakeText(WidgetTree, TEXT(""), 11, true, FLinearColor::White);
			AddTo(Under, TimeoutText[Side]);
			AddTo(Under, BallText[Side], FMargin(8.f, 0.f, 0.f, 0.f));
			AddTo(NameCol, Under);
			AddTo(Team, NameCol, FMargin(0.f, 0.f, 18.f, 0.f));
			ScoreText[Side] = MakeText(WidgetTree, TEXT("0"), 30, true, FLinearColor::White);
			AddTo(Team, ScoreText[Side]);
			TeamChip[Side] = MakeBox(WidgetTree, FSlateColorBrush(FLinearColor::White), FMargin(16.f, 6.f, 16.f, 6.f), Team);
			AddTo(BugRow, TeamChip[Side], FMargin(0.f, 0.f, 2.f, 0.f));
		}
		UHorizontalBox* ClockRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		PeriodText = MakeText(WidgetTree, TEXT(""), 20, true, TextDim);
		ClockText = MakeText(WidgetTree, TEXT(""), 26, true, FLinearColor::White);
		AddTo(ClockRow, PeriodText, FMargin(0.f, 0.f, 12.f, 0.f));
		AddTo(ClockRow, ClockText);
		AddTo(BugRow, MakeBox(WidgetTree, FSlateColorBrush(FLinearColor(0.02f, 0.025f, 0.035f, 0.95f)), FMargin(18.f, 10.f), ClockRow), FMargin(0.f, 0.f, 2.f, 0.f), false, VAlign_Fill);
		UHorizontalBox* DownRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		DownText = MakeText(WidgetTree, TEXT(""), 22, true, FLinearColor::White);
		SpotText = MakeText(WidgetTree, TEXT(""), 16, false, TextDim);
		AddTo(DownRow, DownText, FMargin(0.f, 0.f, 12.f, 0.f));
		AddTo(DownRow, SpotText);
		DownBox = MakeBox(WidgetTree, FSlateColorBrush(FLinearColor(0.04f, 0.05f, 0.07f, 0.95f)), FMargin(18.f, 10.f), DownRow);
		AddTo(BugRow, DownBox, FMargin(0.f, 0.f, 2.f, 0.f), false, VAlign_Fill);
		PlayClockText = MakeText(WidgetTree, TEXT(""), 24, true, FLinearColor::White);
		PlayClockBox = MakeBox(WidgetTree, FSlateColorBrush(FLinearColor(0.02f, 0.025f, 0.035f, 0.95f)), FMargin(14.f, 10.f), PlayClockText);
		AddTo(BugRow, PlayClockBox, FMargin(0.f), false, VAlign_Fill);
		Bug = MakeBox(WidgetTree, Rounded(FLinearColor(0.f, 0.f, 0.f, 0.f), 4.f), FMargin(0.f), BugRow);
		AddTo(RootOverlay, Bug, HAlign_Center, VAlign_Bottom, FMargin(0.f, 0.f, 0.f, 26.f));

		// The commentary lower third (above the bug) and the button prompts (under it).
		TickerText = MakeText(WidgetTree, TEXT(""), 16, false, FootballStyle::Text);
		TickerText->SetAutoWrapText(true);
		USizeBox* TickerW = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		TickerW->SetWidthOverride(980.f);
		TickerBox = MakeBox(WidgetTree, Rounded(FLinearColor(0.02f, 0.03f, 0.05f, 0.82f), 4.f, Line, 1.f), FMargin(18.f, 8.f), TickerText);
		TickerW->SetContent(TickerBox);
		AddTo(RootOverlay, TickerW, HAlign_Center, VAlign_Bottom, FMargin(0.f, 0.f, 0.f, 100.f));
		PromptText = MakeText(WidgetTree, TEXT(""), 13, false, TextDim);
		AddTo(RootOverlay, PromptText, HAlign_Center, VAlign_Bottom, FMargin(0.f, 0.f, 0.f, 6.f));

		// The situation (the call, your job), top centre.
		SituationText = MakeText(WidgetTree, TEXT(""), 18, true, FLinearColor::White);
		SituationBox = MakeBox(WidgetTree, Rounded(FLinearColor(0.02f, 0.03f, 0.05f, 0.8f), 4.f, Line, 1.f), FMargin(18.f, 8.f), SituationText);
		AddTo(RootOverlay, SituationBox, HAlign_Center, VAlign_Top, FMargin(0.f, 24.f, 0.f, 0.f));

		// The result banner, upper middle.
		UVerticalBox* BannerCol = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		BannerText = MakeText(WidgetTree, TEXT(""), 54, true, FLinearColor::White);
		BannerText->SetJustification(ETextJustify::Center);
		BannerSubText = MakeText(WidgetTree, TEXT(""), 18, false, FLinearColor::White);
		BannerSubText->SetJustification(ETextJustify::Center);
		AddTo(BannerCol, BannerText, FMargin(0.f), HAlign_Center);
		AddTo(BannerCol, BannerSubText, FMargin(0.f, 2.f, 0.f, 0.f), HAlign_Center);
		BannerBox = MakeBox(WidgetTree, Rounded(FLinearColor(0.f, 0.f, 0.f, 0.55f), 6.f), FMargin(40.f, 12.f), BannerCol);
		AddTo(RootOverlay, BannerBox, HAlign_Center, VAlign_Top, FMargin(0.f, 150.f, 0.f, 0.f));

		// The injury pop-up, top right.
		InjuryText = MakeText(WidgetTree, TEXT(""), 16, true, FLinearColor::White);
		InjuryText->SetAutoWrapText(true);
		USizeBox* InjW = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
		InjW->SetWidthOverride(420.f);
		InjuryBox = MakeBox(WidgetTree, Rounded(FLinearColor(0.35f, 0.04f, 0.04f, 0.9f), 4.f, Bad, 1.f), FMargin(16.f, 10.f), InjuryText);
		InjW->SetContent(InjuryBox);
		AddTo(RootOverlay, InjW, HAlign_Right, VAlign_Top, FMargin(0.f, 24.f, 28.f, 0.f));

		// Momentum (#90), top left.
		MomentumText = MakeText(WidgetTree, TEXT(""), 13, true, TextDim);
		AddTo(RootOverlay, MomentumText, HAlign_Left, VAlign_Top, FMargin(28.f, 28.f, 0.f, 0.f));

		WidgetTree->RootWidget = RootOverlay;
	}
	const bool b = Super::Initialize();
	SetVisibility(ESlateVisibility::HitTestInvisible);
	return b;
}

void UFootballHud::Show(const FFootballHudState& S)
{
	if (!RootOverlay) return;
	RootOverlay->SetVisibility(S.bVisible ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	if (!S.bVisible) return;
	for (int32 Side = 0; Side < 2; ++Side)
	{
		AbbrevText[Side]->SetText(FText::FromString(S.Abbrev[Side]));
		ScoreText[Side]->SetText(FText::AsNumber(S.Score[Side]));
		FString Dots;
		for (int32 k = 0; k < 3; ++k) Dots += k < S.Timeouts[Side] ? TEXT("▬") : TEXT(" ");
		TimeoutText[Side]->SetText(FText::FromString(Dots));
		BallText[Side]->SetText(FText::FromString(S.Possession == Side ? TEXT("◀ BALL") : TEXT("")));
		// The team's colour, darkened a touch so white text reads on it.
		const FLinearColor C = S.Colour[Side];
		const float L = C.GetLuminance();
		TeamChip[Side]->SetBrushColor(L > 0.45f ? C * 0.55f : C);
	}
	PeriodText->SetText(FText::FromString(S.Period));
	ClockText->SetText(FText::FromString(S.Clock));
	ClockText->SetColorAndOpacity(FSlateColor(S.bClockRunning ? FLinearColor::White : FLinearColor(1.f, 0.85f, 0.3f)));
	DownBox->SetVisibility(S.Down.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	DownText->SetText(FText::FromString(S.Down));
	SpotText->SetText(FText::FromString(S.Spot));
	PlayClockBox->SetVisibility(S.PlayClock >= 0 ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	PlayClockText->SetText(FText::FromString(FString::Printf(TEXT(":%02d"), FMath::Max(0, S.PlayClock))));
	PlayClockText->SetColorAndOpacity(FSlateColor(S.PlayClock >= 0 && S.PlayClock <= 5 ? FootballStyle::Bad : FLinearColor::White));

	BannerBox->SetVisibility(S.Banner.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	BannerText->SetText(FText::FromString(S.Banner));
	BannerText->SetColorAndOpacity(FSlateColor(S.BannerColour));
	BannerSubText->SetText(FText::FromString(S.BannerSub));
	BannerSubText->SetVisibility(S.BannerSub.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	// A new banner grows in over a quarter second.
	if (S.Banner != LastBanner)
	{
		LastBanner = S.Banner;
		BannerSince = FSlateApplication::IsInitialized() ? FSlateApplication::Get().GetCurrentTime() : 0.0;
	}
	const double Age = FSlateApplication::IsInitialized() ? FSlateApplication::Get().GetCurrentTime() - BannerSince : 1.0;
	const float Grow = FMath::Clamp(float(Age) / 0.25f, 0.f, 1.f);
	BannerBox->SetRenderScale(FVector2D(0.7f + 0.3f * Grow));
	BannerBox->SetRenderOpacity(Grow);

	SituationBox->SetVisibility(S.Situation.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	SituationText->SetText(FText::FromString(S.Situation));
	PromptText->SetText(FText::FromString(S.Prompts));
	FString Tick;
	const int32 First = FMath::Max(0, S.Ticker.Num() - 2); // the lower third: the last two lines
	for (int32 i = First; i < S.Ticker.Num(); ++i) Tick += (i > First ? TEXT("\n") : TEXT("")) + S.Ticker[i];
	TickerBox->SetVisibility(Tick.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	TickerText->SetText(FText::FromString(Tick));
	InjuryBox->SetVisibility(S.Injury.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	InjuryText->SetText(FText::FromString(S.Injury));
	MomentumText->SetText(FText::FromString(S.MomentumWord));
	MomentumText->SetColorAndOpacity(FSlateColor(S.Momentum == 0 ? TextDim : S.Colour[S.Momentum > 0 ? 0 : 1] * 0.5f + FLinearColor(0.5f, 0.5f, 0.5f)));
}

// ---------------------------------------------------------------------------------------------
// Root

bool UFootballUIRoot::Initialize()
{
	if (MakeTree(this, WidgetTree))
	{
		UOverlay* O = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
		HudWidget = CreateWidget<UFootballHud>(this, UFootballHud::StaticClass());
		AddTo(O, HudWidget, HAlign_Fill, VAlign_Fill);
		MenuStack = WidgetTree->ConstructWidget<UCommonActivatableWidgetStack>(UCommonActivatableWidgetStack::StaticClass());
		AddTo(O, MenuStack, HAlign_Fill, VAlign_Fill);
		WidgetTree->RootWidget = O;
	}
	const bool b = Super::Initialize();
	if (HudWidget) HudWidget->SetVisibility(ESlateVisibility::Collapsed);
	return b;
}

bool UFootballUIRoot::MenuOpen() const
{
	return MenuStack && MenuStack->GetActiveWidget() != nullptr;
}

// ---------------------------------------------------------------------------------------------
// Input data: A / Enter / Space confirm, B / Esc back.

namespace
{
// The row's keys are protected (the editor sets them); a C++ table sets them through this.
struct FFootballInputRow : FCommonInputActionDataBase
{
	FFootballInputRow(const FText& Name, const FKey& Keyboard, const FKey& Gamepad)
	{
		DisplayName = Name;
		KeyboardInputTypeInfo.SetKey(Keyboard);
		DefaultGamepadInputTypeInfo.SetKey(Gamepad);
	}
};
}

UFootballUIInputData::UFootballUIInputData()
{
	UDataTable* Table = CreateDefaultSubobject<UDataTable>(TEXT("FootballInputActions"));
	Table->RowStruct = FCommonInputActionDataBase::StaticStruct();
	const FFootballInputRow Confirm(LOCTEXT("Confirm", "Select"), EKeys::Enter, EKeys::Gamepad_FaceButton_Bottom);
	Table->AddRow(TEXT("Confirm"), static_cast<const FCommonInputActionDataBase&>(Confirm));
	const FFootballInputRow Back(LOCTEXT("Back", "Back"), EKeys::Escape, EKeys::Gamepad_FaceButton_Right);
	Table->AddRow(TEXT("Back"), static_cast<const FCommonInputActionDataBase&>(Back));
	DefaultClickAction.DataTable = Table;
	DefaultClickAction.RowName = TEXT("Confirm");
	DefaultBackAction.DataTable = Table;
	DefaultBackAction.RowName = TEXT("Back");
}

// ---------------------------------------------------------------------------------------------

UFootballUIRoot* FootballUI::Root(UWorld* World)
{
	if (!World) return nullptr;
	UFootballUISubsystem* Sub = World->GetSubsystem<UFootballUISubsystem>();
	return Sub ? Sub->GetRoot() : nullptr;
}

UFootballMenu* FootballUI::PushMenu(UWorld* World, TFunctionRef<void(UFootballMenu&)> Init)
{
	UFootballUIRoot* R = Root(World);
	if (!R || !R->Stack()) return nullptr;
	return R->Stack()->AddWidget<UFootballMenu>(UFootballMenu::StaticClass(), Init);
}

UFootballSummary* FootballUI::PushSummary(UWorld* World, TFunctionRef<void(UFootballSummary&)> Init)
{
	UFootballUIRoot* R = Root(World);
	if (!R || !R->Stack()) return nullptr;
	return R->Stack()->AddWidget<UFootballSummary>(UFootballSummary::StaticClass(), Init);
}

void FootballUI::Pop(UCommonActivatableWidget* W)
{
	if (W) W->DeactivateWidget();
}

void FootballUI::PopAll(UWorld* World)
{
	if (UFootballUIRoot* R = Root(World))
		if (R->Stack()) R->Stack()->ClearWidgets();
}

bool FootballUI::MenuOpen(UWorld* World)
{
	UFootballUIRoot* R = Root(World);
	return R && R->MenuOpen();
}

bool FootballUI::DebugHud()
{
	static const bool b = FParse::Param(FCommandLine::Get(), TEXT("FootballDebugHud"));
	return b;
}

void FootballUI::Sound(UWorld* World, const TCHAR* Cue)
{
	if (World)
		if (UFootballUISubsystem* Sub = World->GetSubsystem<UFootballUISubsystem>()) Sub->PlayCue(Cue);
}

void FootballUI::PlayMusic(UWorld* World, bool bOn)
{
	if (World)
		if (UFootballUISubsystem* Sub = World->GetSubsystem<UFootballUISubsystem>()) Sub->SetMusic(bOn);
}

UFootballMenu* FootballUI::PushSettings(UWorld* World, TFunction<void()> OnClose)
{
	return PushMenu(World, [OnClose](UFootballMenu& M) {
		auto Volume = [](const FText& Label, float FFootballSettings::*Field) {
			FFootballMenuEntry E;
			E.Label = Label;
			E.OnStep = [Field](int32 D) {
				FFootballSettings& S = FFootballSettings::Get();
				S.*Field = FMath::Clamp(FMath::RoundToFloat((S.*Field + 0.1f * D) * 10.f) / 10.f, 0.f, 1.f);
				S.Save();
			};
			E.Value = [Field]() { return FText::Format(LOCTEXT("Pct", "{0}%"), FMath::RoundToInt(FFootballSettings::Get().*Field * 100.f)); };
			return E;
		};
		TArray<FFootballMenuEntry> E;
		FFootballMenuEntry Q;
		Q.Label = LOCTEXT("Quarter", "Quarter length");
		Q.OnStep = [](int32 D) {
			FFootballSettings& S = FFootballSettings::Get();
			const TArray<int32>& C = FFootballSettings::QuarterChoices();
			S.QuarterMinutes = C[(C.IndexOfByKey(S.QuarterMinutes) + D + C.Num()) % C.Num()];
			S.Save();
		};
		Q.Value = []() { return FText::Format(LOCTEXT("Min", "{0} min"), FFootballSettings::Get().QuarterMinutes); };
		E.Add(Q);
		FFootballMenuEntry Clock;
		Clock.Label = LOCTEXT("PlayClock", "Play clock");
		Clock.OnStep = [](int32) {
			FFootballSettings& S = FFootballSettings::Get();
			S.bPlayClock = !S.bPlayClock;
			S.Save();
		};
		Clock.Value = []() { return FFootballSettings::Get().bPlayClock ? LOCTEXT("On", "On") : LOCTEXT("Off", "Off"); };
		E.Add(Clock);
		FFootballMenuEntry Cam;
		Cam.Label = LOCTEXT("Camera", "Camera");
		Cam.OnStep = [](int32 D) {
			FFootballSettings& S = FFootballSettings::Get();
			S.Camera = (S.Camera + D + 3) % 3;
			S.Save();
		};
		Cam.Value = []() { return FFootballSettings::CameraName(FFootballSettings::Get().Camera); };
		E.Add(Cam);
		E.Add(Volume(LOCTEXT("Master", "Master volume"), &FFootballSettings::MasterVolume));
		E.Add(Volume(LOCTEXT("Effects", "Effects volume"), &FFootballSettings::EffectsVolume));
		E.Add(Volume(LOCTEXT("Crowd", "Crowd volume"), &FFootballSettings::CrowdVolume));
		E.Add(Volume(LOCTEXT("Music", "Music volume"), &FFootballSettings::MusicVolume));
		UFootballMenu* Self = &M;
		E.Add({LOCTEXT("Done", "Done"), [Self, OnClose]() {
				   Self->DeactivateWidget();
				   if (OnClose) OnClose();
			   }});
		M.Setup(LOCTEXT("SettingsTitle", "SETTINGS"), LOCTEXT("SettingsSub", "Quarter length counts for games you play in 3D; the sim's own games keep 15 minutes."),
				MoveTemp(E),
				[Self, OnClose]() {
					Self->DeactivateWidget();
					if (OnClose) OnClose();
				},
				false);
		M.SetFooter(LOCTEXT("SettingsFooter", "Left / right: change    B: back"));
	});
}

#undef LOCTEXT_NAMESPACE
