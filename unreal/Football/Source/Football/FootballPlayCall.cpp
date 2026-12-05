#include "FootballPlayCall.h"

#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/Border.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "CommonInputSettings.h"
#include "Engine/World.h"
#include "ICommonInputModule.h"
#include "Input/CommonUIInputTypes.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

#include "FootballUI.h"

namespace
{
using namespace FootballStyle;

constexpr int32 kCards = 3;

UTextBlock* Txt(UWidgetTree* Tree, const FString& S, int32 Size, bool bBold = false, const FLinearColor& Colour = FootballStyle::Text)
{
	UTextBlock* T = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	T->SetText(FText::FromString(S));
	T->SetFont(Font(Size, bBold));
	T->SetColorAndOpacity(FSlateColor(Colour));
	return T;
}

UBorder* Box(UWidgetTree* Tree, const FLinearColor& Fill, const FMargin& Pad, UWidget* Content, const FLinearColor& Outline = FootballStyle::Line, float Width = 1.f)
{
	UBorder* B = Tree->ConstructWidget<UBorder>(UBorder::StaticClass());
	B->SetBrush(FSlateRoundedBoxBrush(Fill, 6.f, Outline, Width));
	B->SetPadding(Pad);
	if (Content) B->SetContent(Content);
	return B;
}

// Yards to the card's pixels: the line of scrimmage Back yards up from the bottom, the field's width across.
struct FMap
{
	FVector2f Size;
	float Deep, Back, Scale;
	FMap(const FVector2f& InSize, float InDeep, float InBack) : Size(InSize), Deep(InDeep), Back(InBack)
	{
		Scale = FMath::Min(Size.Y / (Deep + Back), Size.X / 50.f);
	}
	FVector2f operator()(const FVector2D& Yd) const
	{
		return FVector2f(Size.X * 0.5f - float(Yd.Y) * Scale, Size.Y - (float(Yd.X) + Back) * Scale);
	}
};
} // namespace

// ---------------------------------------------------------------------------------------------

int32 UFootballDiagramWidget::NativePaint(const FPaintArgs& Args, const FGeometry& G, const FSlateRect& Cull, FSlateWindowElementList& Out, int32 LayerId,
										  const FWidgetStyle& Style, bool bParentEnabled) const
{
	const FVector2f Size = FVector2f(G.GetLocalSize());
	const FSlateBrush* White = FCoreStyle::Get().GetBrush("WhiteBrush");
	// The turf, its 5-yard lines and the line of scrimmage.
	FSlateDrawElement::MakeBox(Out, LayerId, G.ToPaintGeometry(), White, ESlateDrawEffect::None, Field);
	const FMap M(Size, Diagram.Deep, Diagram.Back);
	for (int32 Yd = -5; Yd <= int32(Diagram.Deep); Yd += 5)
	{
		const float Y = M(FVector2D(Yd, 0)).Y;
		const bool bLos = Yd == 0;
		FSlateDrawElement::MakeLines(Out, LayerId + 1, G.ToPaintGeometry(), TArray<FVector2f>{FVector2f(0, Y), FVector2f(Size.X, Y)}, ESlateDrawEffect::None,
									 bLos ? FLinearColor(0.35f, 0.55f, 1.f, 0.9f) : FLinearColor(1, 1, 1, 0.12f), true, bLos ? 2.f : 1.f);
	}
	const int32 L = LayerId + 2;
	for (const FFootballDiagramLine& Ln : Diagram.Lines)
	{
		if (Ln.Points.Num() < 2) continue;
		TArray<FVector2f> P;
		for (const FVector2D& Y : Ln.Points) P.Add(M(Y));
		if (Ln.bClosed)
		{
			const FVector2f First = P[0]; // (a copy: adding an element of the array to itself asserts)
			P.Add(First);
		}
		if (Ln.bDashed)
		{
			// Dashes of 7 px with 5 px gaps along the path.
			float Carry = 0.f;
			bool bOn = true;
			for (int32 i = 0; i + 1 < P.Num(); ++i)
			{
				FVector2f A = P[i];
				const FVector2f B = P[i + 1];
				float Left = (B - A).Size();
				const FVector2f Dir = Left > 0.f ? (B - A) / Left : FVector2f(0, 0);
				while (Left > 0.f)
				{
					const float Want = (bOn ? 7.f : 5.f) - Carry;
					const float Step = FMath::Min(Want, Left);
					const FVector2f C = A + Dir * Step;
					if (bOn) FSlateDrawElement::MakeLines(Out, L, G.ToPaintGeometry(), TArray<FVector2f>{A, C}, ESlateDrawEffect::None, Ln.Colour, true, Ln.Thickness);
					A = C;
					Left -= Step;
					Carry += Step;
					if (Carry >= (bOn ? 7.f : 5.f) - 0.01f)
					{
						Carry = 0.f;
						bOn = !bOn;
					}
				}
			}
		}
		else
		{
			FSlateDrawElement::MakeLines(Out, L, G.ToPaintGeometry(), P, ESlateDrawEffect::None, Ln.Colour, true, Ln.Thickness);
		}
		const FVector2f End = P.Last();
		const FVector2f Prev = P[P.Num() - 2];
		const FVector2f Dir = (End - Prev).GetSafeNormal();
		const FVector2f Side(-Dir.Y, Dir.X);
		if (Ln.bArrow)
		{
			const float A = 8.f;
			FSlateDrawElement::MakeLines(Out, L, G.ToPaintGeometry(), TArray<FVector2f>{End - Dir * A + Side * (A * 0.6f), End, End - Dir * A - Side * (A * 0.6f)},
										 ESlateDrawEffect::None, Ln.Colour, true, Ln.Thickness);
		}
		if (Ln.bBlock)
		{
			const float A = 6.f;
			FSlateDrawElement::MakeLines(Out, L, G.ToPaintGeometry(), TArray<FVector2f>{End + Side * A, End - Side * A}, ESlateDrawEffect::None, Ln.Colour, true,
										 Ln.Thickness + 0.5f);
		}
	}
	const FSlateFontInfo LabelFont = Font(8, true);
	for (const FFootballDiagramDot& D : Diagram.Dots)
	{
		const FVector2f C = M(D.At);
		const float R = 5.5f;
		if (D.bCross)
		{
			FSlateDrawElement::MakeLines(Out, L + 1, G.ToPaintGeometry(), TArray<FVector2f>{C + FVector2f(-R, -R), C + FVector2f(R, R)}, ESlateDrawEffect::None, D.Colour, true, 2.f);
			FSlateDrawElement::MakeLines(Out, L + 1, G.ToPaintGeometry(), TArray<FVector2f>{C + FVector2f(-R, R), C + FVector2f(R, -R)}, ESlateDrawEffect::None, D.Colour, true, 2.f);
		}
		else if (D.bSquare)
		{
			FSlateDrawElement::MakeBox(Out, L + 1, G.ToPaintGeometry(FVector2f(2 * R, 2 * R), FSlateLayoutTransform(C - FVector2f(R, R))), White, ESlateDrawEffect::None, D.Colour);
		}
		else
		{
			TArray<FVector2f> Ring;
			for (int32 k = 0; k <= 16; ++k)
			{
				const float A = 2.f * PI * float(k) / 16.f;
				Ring.Add(C + FVector2f(FMath::Cos(A), FMath::Sin(A)) * R);
			}
			FSlateDrawElement::MakeLines(Out, L + 1, G.ToPaintGeometry(), Ring, ESlateDrawEffect::None, D.Colour, true, 2.f);
		}
		if (!D.Label.IsEmpty())
			FSlateDrawElement::MakeText(Out, L + 2, G.ToPaintGeometry(FVector2f(30.f, 14.f), FSlateLayoutTransform(C + FVector2f(-4.f, 6.f))), D.Label, LabelFont,
										ESlateDrawEffect::None, D.Colour);
	}
	return L + 3;
}

FReply UFootballDiagramWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (OnClicked) OnClicked();
	return FReply::Handled();
}

// ---------------------------------------------------------------------------------------------

UFootballPlayCall::UFootballPlayCall(const FObjectInitializer& Init) : Super(Init)
{
	SetIsFocusable(true);
	bIsBackHandler = true;
}

bool UFootballPlayCall::Initialize()
{
	if (!WidgetTree && !HasAnyFlags(RF_ClassDefaultObject))
	{
		WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"), RF_Transient);
		RootOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
		WidgetTree->RootWidget = RootOverlay;

		UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
		// The situation bar.
		UHorizontalBox* Bar = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		TitleText = Txt(WidgetTree, TEXT("YOUR CALL"), 18, true);
		SituationText = Txt(WidgetTree, TEXT(""), 15, true, FootballStyle::Text);
		CountText = Txt(WidgetTree, TEXT(""), 12, false, FootballStyle::TextDim);
		Bar->AddChildToHorizontalBox(TitleText)->SetVerticalAlignment(VAlign_Center);
		UHorizontalBoxSlot* Mid = Bar->AddChildToHorizontalBox(SituationText);
		Mid->SetPadding(FMargin(24, 0, 0, 0));
		Mid->SetVerticalAlignment(VAlign_Center);
		Mid->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		Bar->AddChildToHorizontalBox(CountText)->SetVerticalAlignment(VAlign_Center);
		Col->AddChildToVerticalBox(Box(WidgetTree, FootballStyle::Tile, FMargin(18, 10), Bar, FootballStyle::Accent, 1.5f))->SetPadding(FMargin(0, 0, 0, 6));
		// The filters and the formation.
		UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		FilterRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		Row->AddChildToHorizontalBox(Txt(WidgetTree, TEXT("LB"), 11, true, FootballStyle::TextDim))->SetVerticalAlignment(VAlign_Center);
		UHorizontalBoxSlot* FS = Row->AddChildToHorizontalBox(FilterRow);
		FS->SetPadding(FMargin(8, 0));
		FS->SetVerticalAlignment(VAlign_Center);
		Row->AddChildToHorizontalBox(Txt(WidgetTree, TEXT("RB"), 11, true, FootballStyle::TextDim))->SetVerticalAlignment(VAlign_Center);
		GroupText = Txt(WidgetTree, TEXT(""), 14, true, FootballStyle::Text);
		UHorizontalBoxSlot* GS = Row->AddChildToHorizontalBox(GroupText);
		GS->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		GS->SetHorizontalAlignment(HAlign_Right);
		GS->SetVerticalAlignment(VAlign_Center);
		Col->AddChildToVerticalBox(Box(WidgetTree, FootballStyle::Tile, FMargin(14, 6), Row))->SetPadding(FMargin(0, 0, 0, 6));
		// Three cards.
		UHorizontalBox* CardRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
		for (int32 i = 0; i < kCards; ++i)
		{
			UVerticalBox* C = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
			UTextBlock* N = Txt(WidgetTree, TEXT(""), 15, true);
			UTextBlock* D = Txt(WidgetTree, TEXT(""), 10, false, FootballStyle::TextDim);
			D->SetAutoWrapText(true);
			UFootballDiagramWidget* Dg = WidgetTree->ConstructWidget<UFootballDiagramWidget>(UFootballDiagramWidget::StaticClass());
			USizeBox* SB = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
			SB->SetWidthOverride(330.f);
			SB->SetHeightOverride(250.f);
			SB->SetContent(Dg);
			C->AddChildToVerticalBox(N)->SetPadding(FMargin(0, 0, 0, 2));
			C->AddChildToVerticalBox(D)->SetPadding(FMargin(0, 0, 0, 6));
			C->AddChildToVerticalBox(SB);
			UBorder* B = Box(WidgetTree, FootballStyle::Tile, FMargin(10), C);
			UHorizontalBoxSlot* S = CardRow->AddChildToHorizontalBox(B);
			S->SetPadding(FMargin(i == 0 ? 0 : 8, 0, 0, 0));
			S->SetVerticalAlignment(VAlign_Top);
			CardBoxes.Add(B);
			CardNames.Add(N);
			CardDetails.Add(D);
			CardDiagrams.Add(Dg);
		}
		Col->AddChildToVerticalBox(CardRow);
		FooterText = Txt(WidgetTree, TEXT("Left / right: play    Up / down: formation    LB / RB: filter    A: call it    B: back"), 11, false, FootballStyle::TextDim);
		Col->AddChildToVerticalBox(FooterText)->SetPadding(FMargin(4, 6, 0, 0));

		UOverlaySlot* S = RootOverlay->AddChildToOverlay(Col);
		S->SetHorizontalAlignment(HAlign_Center);
		S->SetVerticalAlignment(VAlign_Top);
		S->SetPadding(FMargin(0, 24, 0, 0));
	}
	return Super::Initialize();
}

void UFootballPlayCall::Setup(const FString& Title, TArray<FFootballCallCard> InCards, const TArray<FString>& InFilters, int32 CurrentChoice,
							  TFunction<FString()> InSituation, TFunction<void(int32)> InOnCall, TFunction<void()> InOnBack)
{
	Cards = MoveTemp(InCards);
	Filters = InFilters;
	Situation = MoveTemp(InSituation);
	OnCall = MoveTemp(InOnCall);
	OnBack = MoveTemp(InOnBack);
	TitleText->SetText(FText::FromString(Title));
	FilterRow->ClearChildren();
	FilterTexts.Reset();
	for (int32 i = 0; i < Filters.Num(); ++i)
	{
		UTextBlock* T = Txt(WidgetTree, Filters[i].ToUpper(), 12, true, FootballStyle::TextDim);
		FilterRow->AddChildToHorizontalBox(T)->SetPadding(FMargin(i == 0 ? 0 : 14, 0, 0, 0));
		FilterTexts.Add(T);
	}
	FilterIndex = 0;
	Rebuild();
	for (int32 v = 0; v < Visible.Num(); ++v)
		if (Cards[Visible[v]].Choice == CurrentChoice) Selected = v;
	for (int32 i = 0; i < kCards; ++i)
	{
		TWeakObjectPtr<UFootballPlayCall> Self(this);
		CardDiagrams[i]->OnClicked = [Self, i]() {
			if (!Self.IsValid() || Self->Visible.IsEmpty()) return;
			const int32 Page = Self->Selected / kCards * kCards;
			const int32 V = Page + i;
			if (!Self->Visible.IsValidIndex(V)) return;
			if (V == Self->Selected) Self->Call();
			else
			{
				Self->Selected = V;
				FootballUI::Sound(Self->GetWorld(), TEXT("UI_Move"));
				Self->Rebuild();
			}
		};
	}
	Rebuild();
}

void UFootballPlayCall::Rebuild()
{
	const int32 Keep = Visible.IsValidIndex(Selected) ? Visible[Selected] : -1;
	Visible.Reset();
	const FString F = Filters.IsValidIndex(FilterIndex) ? Filters[FilterIndex] : FString();
	for (int32 i = 0; i < Cards.Num(); ++i)
		if (FilterIndex == 0 || Cards[i].Kind == F) Visible.Add(i);
	Selected = FMath::Max(0, Visible.IndexOfByKey(Keep));
	for (int32 i = 0; i < FilterTexts.Num(); ++i)
		FilterTexts[i]->SetColorAndOpacity(FSlateColor(i == FilterIndex ? FootballStyle::Accent : FootballStyle::TextDim));
	const int32 Page = Selected / kCards * kCards;
	for (int32 i = 0; i < kCards; ++i)
	{
		const int32 V = Page + i;
		const bool bShow = Visible.IsValidIndex(V);
		CardBoxes[i]->SetVisibility(bShow ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
		if (!bShow) continue;
		const FFootballCallCard& C = Cards[Visible[V]];
		CardNames[i]->SetText(FText::FromString(C.Name));
		CardDetails[i]->SetText(FText::FromString(C.Detail));
		CardDiagrams[i]->SetDiagram(C.Diagram);
		const bool bSel = V == Selected;
		CardBoxes[i]->SetBrush(FSlateRoundedBoxBrush(bSel ? FootballStyle::TileHi : FootballStyle::Tile, 6.f, bSel ? FootballStyle::Accent : FootballStyle::Line, bSel ? 3.f : 1.f));
	}
	if (Visible.IsValidIndex(Selected))
	{
		GroupText->SetText(FText::FromString(Cards[Visible[Selected]].Group));
		CountText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), Selected + 1, Visible.Num())));
	}
}

void UFootballPlayCall::Move(int32 Dir)
{
	if (Visible.IsEmpty()) return;
	Selected = (Selected + Dir + Visible.Num()) % Visible.Num();
	FootballUI::Sound(GetWorld(), TEXT("UI_Move"));
	Rebuild();
}

void UFootballPlayCall::Jump(int32 Dir)
{
	if (Visible.IsEmpty()) return;
	const FString Here = Cards[Visible[Selected]].Group;
	int32 V = Selected;
	for (int32 n = 0; n < Visible.Num(); ++n)
	{
		V = (V + Dir + Visible.Num()) % Visible.Num();
		if (Cards[Visible[V]].Group != Here) break;
	}
	if (Dir < 0) // to the first card of that formation
	{
		const FString To = Cards[Visible[V]].Group;
		while (V > 0 && Cards[Visible[V - 1]].Group == To) --V;
	}
	Selected = V;
	FootballUI::Sound(GetWorld(), TEXT("UI_Move"));
	Rebuild();
}

void UFootballPlayCall::Filter(int32 Dir)
{
	if (Filters.IsEmpty()) return;
	const int32 Was = FilterIndex;
	for (int32 n = 0; n < Filters.Num(); ++n)
	{
		FilterIndex = (FilterIndex + Dir + Filters.Num()) % Filters.Num();
		bool bAny = FilterIndex == 0;
		for (const FFootballCallCard& C : Cards) bAny = bAny || C.Kind == Filters[FilterIndex];
		if (bAny) break;
	}
	if (FilterIndex != Was) FootballUI::Sound(GetWorld(), TEXT("UI_Move"));
	Rebuild();
}

void UFootballPlayCall::Call()
{
	if (!Visible.IsValidIndex(Selected)) return;
	const int32 Choice = Cards[Visible[Selected]].Choice;
	TFunction<void(int32)> Done = OnCall;
	FootballUI::Sound(GetWorld(), TEXT("UI_Confirm"));
	DeactivateWidget();
	if (Done) Done(Choice);
}

FReply UFootballPlayCall::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey K = InKeyEvent.GetKey();
	if (K == EKeys::Left || K == EKeys::Gamepad_DPad_Left || K == EKeys::Gamepad_LeftStick_Left) Move(-1);
	else if (K == EKeys::Right || K == EKeys::Gamepad_DPad_Right || K == EKeys::Gamepad_LeftStick_Right) Move(1);
	else if (K == EKeys::Up || K == EKeys::Gamepad_DPad_Up || K == EKeys::Gamepad_LeftStick_Up) Jump(-1);
	else if (K == EKeys::Down || K == EKeys::Gamepad_DPad_Down || K == EKeys::Gamepad_LeftStick_Down) Jump(1);
	else if (K == EKeys::Q || K == EKeys::Gamepad_LeftShoulder) Filter(-1);
	else if (K == EKeys::E || K == EKeys::Gamepad_RightShoulder) Filter(1);
	else if (K == EKeys::Enter || K == EKeys::SpaceBar || K == EKeys::Gamepad_FaceButton_Bottom) Call();
	else return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
	return FReply::Handled();
}

void UFootballPlayCall::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (Situation) SituationText->SetText(FText::FromString(Situation()));
}

void UFootballPlayCall::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	// Common UI turns the pad's A into a simulated mouse click before any key event reaches this screen, so the
	// preview-key handler never sees it. A UI action on the default click row (A / Enter) is routed first instead.
	RegisterUIActionBinding(FBindUIActionArgs(ICommonInputModule::GetSettings().GetDefaultClickAction(), false,
											  FSimpleDelegate::CreateUObject(this, &UFootballPlayCall::Call)));
}

UWidget* UFootballPlayCall::NativeGetDesiredFocusTarget() const
{
	return const_cast<UFootballPlayCall*>(this);
}

bool UFootballPlayCall::NativeOnHandleBackAction()
{
	TFunction<void()> Back = OnBack;
	FootballUI::Sound(GetWorld(), TEXT("UI_Back"));
	DeactivateWidget();
	if (Back) Back();
	return true;
}

TOptional<FUIInputConfig> UFootballPlayCall::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

UFootballPlayCall* FootballUI::PushPlayCall(UWorld* World, TFunctionRef<void(UFootballPlayCall&)> Init)
{
	UFootballUIRoot* R = Root(World);
	if (!R || !R->Stack()) return nullptr;
	return R->Stack()->AddWidget<UFootballPlayCall>(UFootballPlayCall::StaticClass(), Init);
}

bool FootballUI::PlayCallOpen(UWorld* World)
{
	UFootballUIRoot* R = Root(World);
	return R && R->Stack() && Cast<UFootballPlayCall>(R->Stack()->GetActiveWidget()) != nullptr;
}
