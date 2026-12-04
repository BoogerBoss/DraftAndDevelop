#include "FootballUIStyle.h"

#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateNoResource.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Fonts/FontMeasure.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

namespace FootballUI
{
FLinearColor Hex(const char* H)
{
	return FLinearColor(FColor::FromHex(FString(UTF8_TO_TCHAR(H))));
}
FLinearColor Hex(const std::string& H) { return H.empty() ? FLinearColor(0.2f, 0.2f, 0.2f) : Hex(H.c_str()); }

const FLinearColor Ground = Hex("0D0F15");
const FLinearColor Tile = Hex("161922");
const FLinearColor Raised = Hex("1E222D");
const FLinearColor Edge = Hex("2D3241");
const FLinearColor Text = Hex("E8EBF2");
const FLinearColor Muted = Hex("8F94A8");
const FLinearColor Accent = Hex("4278F5");
const FLinearColor AccentSoft = Hex("99BAFF");
const FLinearColor AccentDeep = Hex("1F3675");
const FLinearColor Good = Hex("45B870");
const FLinearColor Warn = Hex("EDC438");
const FLinearColor Bad = Hex("E05454");
const FLinearColor OnAccent = Hex("FFFFFF");

FLinearColor Mix(const FLinearColor& A, const FLinearColor& B, float T) { return A * (1.f - T) + B * T; }
FLinearColor Alpha(const FLinearColor& C, float A) { return FLinearColor(C.R, C.G, C.B, A); }

FLinearColor ToneColour(fmgmt::ui::Tone T)
{
	using fmgmt::ui::Tone;
	switch (T)
	{
	case Tone::Plain: return Text;
	case Tone::Muted: return Muted;
	case Tone::Good: return Good;
	case Tone::Warn: return Warn;
	case Tone::Bad: return Bad;
	case Tone::Accent: return Accent;
	}
	return Text;
}

FLinearColor RatingColour(int R) { return R >= 85 ? Hex("9EDBFA") : R >= 70 ? Good : R >= 60 ? Warn : Bad; }

FLinearColor GroupColour(const std::string& G)
{
	static const char* Off[] = {"QB", "RB", "FB", "WR", "TE", "OL", "OT", "OG", "C"};
	static const char* Kick[] = {"K", "P", "LS"};
	for (const char* O : Off)
		if (G == O) return Hex("33425C");
	for (const char* K : Kick)
		if (G == K) return Hex("42454D");
	return Hex("54424A");
}

FSlateFontInfo Font(float Px, EWeight W, int32 LetterSpacing)
{
	// Roboto has no semibold: semibold draws bold
	FSlateFontInfo I = FCoreStyle::GetDefaultFontStyle(W == EWeight::Regular ? "Regular" : "Bold", FMath::Max(6, FMath::RoundToInt(Px * 0.75f)));
	I.LetterSpacing = LetterSpacing;
	return I;
}

FString F(const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); }
FText T(const std::string& S) { return FText::FromString(F(S)); }

const FSlateBrush* Rounded(const FLinearColor& Fill, float Radius, const FLinearColor& Outline, float Width)
{
	struct Key
	{
		FLinearColor Fill, Outline;
		float Radius, Width;
	};
	static TArray<TPair<Key, TUniquePtr<FSlateBrush>>> Cache;
	for (const auto& E : Cache)
		if (E.Key.Fill == Fill && E.Key.Outline == Outline && E.Key.Radius == Radius && E.Key.Width == Width) return E.Value.Get();
	TUniquePtr<FSlateBrush> B = MakeUnique<FSlateRoundedBoxBrush>(FSlateColor(Fill), Radius, FSlateColor(Outline), Width);
	const FSlateBrush* Out = B.Get();
	Cache.Add(TPair<Key, TUniquePtr<FSlateBrush>>(Key{Fill, Outline, Radius, Width}, MoveTemp(B)));
	return Out;
}

const FSlateBrush* Solid()
{
	static FSlateColorBrush B(FLinearColor::White);
	return &B;
}

const FButtonStyle* PlainButton()
{
	static FButtonStyle S = [] {
		FButtonStyle B;
		B.SetNormal(FSlateNoResource()).SetHovered(FSlateNoResource()).SetPressed(FSlateNoResource()).SetDisabled(FSlateNoResource());
		B.SetNormalPadding(FMargin(0)).SetPressedPadding(FMargin(0));
		return B;
	}();
	return &S;
}

const FButtonStyle* RowButton()
{
	static FButtonStyle S = [] {
		FButtonStyle B;
		B.SetNormal(FSlateNoResource()).SetDisabled(FSlateNoResource());
		B.SetHovered(*Rounded(Alpha(Accent, 0.14f), 4)).SetPressed(*Rounded(Alpha(Accent, 0.24f), 4));
		B.SetNormalPadding(FMargin(4, 0)).SetPressedPadding(FMargin(4, 0));
		return B;
	}();
	return &S;
}

TSharedRef<SWidget> Label(const std::string& S, float Px, EWeight W, const FLinearColor& C, bool Wrap)
{
	return SNew(STextBlock).Text(T(S)).Font(Font(Px, W)).ColorAndOpacity(FSlateColor(C)).AutoWrapText(Wrap);
}

TSharedRef<SWidget> Caps(const std::string& S, const FLinearColor& C, float Px)
{
	return SNew(STextBlock).Text(FText::FromString(F(S).ToUpper())).Font(Font(Px, EWeight::Semi, 80)).ColorAndOpacity(FSlateColor(C));
}

TSharedRef<SWidget> Chip(const std::string& S, const FLinearColor& Fill, const FLinearColor& Ink, float MinWidth, float Px)
{
	return SNew(SBox).MinDesiredWidth(MinWidth).HeightOverride(Px + 10)
		[
			SNew(SBorder).BorderImage(Rounded(Fill, 4)).Padding(FMargin(8, 0)).HAlign(HAlign_Center).VAlign(VAlign_Center)
			[
				SNew(STextBlock).Text(T(S)).Font(Font(Px, EWeight::Semi)).ColorAndOpacity(FSlateColor(Ink))
			]
		];
}

TSharedRef<SWidget> RatingPill(int R, float Width, float Px)
{
	const bool Gem = R >= 85;
	// the diamond: a pale fill (#F2FCFF to #9EDBFA in the spec; the middle here), a 1.5 px #73E0FF edge, dark text
	const FLinearColor Fill = Gem ? Hex("C8EDFC") : RatingColour(R);
	const FLinearColor Ink = Gem || (R >= 60 && R < 70) ? Hex("14181F") : FLinearColor::White;
	return SNew(SBox).WidthOverride(Gem ? Width + 6 : Width).HeightOverride(Px + 9)
		[
			SNew(SBorder).BorderImage(Gem ? Rounded(Fill, 6, Hex("73E0FF"), 1.5f) : Rounded(Fill, 6)).Padding(0).HAlign(HAlign_Center).VAlign(VAlign_Center)
			[
				SNew(STextBlock).Text(FText::AsNumber(R)).Font(Font(Px, EWeight::Bold)).ColorAndOpacity(FSlateColor(Ink))
			]
		];
}

TSharedRef<SWidget> GroupChip(const std::string& G, float Width) { return Chip(G, GroupColour(G), Text, Width, 11); }

TSharedRef<SWidget> Link(const std::string& S, std::function<void()> OnClick, float Px)
{
	return SNew(SButton).ButtonStyle(PlainButton()).Cursor(EMouseCursor::Hand)
		.OnClicked_Lambda([OnClick]() { if (OnClick) OnClick(); return FReply::Handled(); })
		[
			SNew(STextBlock).Text(T(S)).Font(Font(Px, EWeight::Semi)).ColorAndOpacity(FSlateColor(AccentSoft))
		];
}

TSharedRef<SWidget> TabPill(const std::string& S, bool bActive, std::function<void()> OnClick, bool bSmall)
{
	const float Px = bSmall ? 13 : 16;
	const FSlateBrush* Normal = bActive ? Rounded(AccentDeep, 8, Accent, 1) : bSmall ? Rounded(FLinearColor::Transparent, 6, Edge, 1) : Rounded(FLinearColor::Transparent, 8);
	const FSlateBrush* Hover = bActive ? Normal : Rounded(Raised, bSmall ? 6 : 8, bSmall ? Edge : FLinearColor::Transparent, bSmall ? 1.f : 0.f);
	TSharedPtr<SButton> Btn;
	TWeakPtr<SButton>* Weak = new TWeakPtr<SButton>(); // owned by the lambda below
	TSharedPtr<TWeakPtr<SButton>> Self(Weak);
	SAssignNew(Btn, SButton).ButtonStyle(PlainButton()).Cursor(EMouseCursor::Hand).IsFocusable(true)
		.OnClicked_Lambda([OnClick]() { if (OnClick) OnClick(); return FReply::Handled(); })
		[
			SNew(SBorder)
				.BorderImage_Lambda([Normal, Hover, Self]() {
					const TSharedPtr<SButton> B = Self->Pin();
					return B.IsValid() && (B->IsHovered() || B->HasKeyboardFocus()) ? Hover : Normal;
				})
				.Padding(bSmall ? FMargin(12, 4) : FMargin(16, 7))
				[
					SNew(STextBlock).Text(T(S)).Font(Font(Px, EWeight::Semi)).ColorAndOpacity(FSlateColor(bActive ? Text : Muted))
				]
		];
	*Self = Btn;
	return Btn.ToSharedRef();
}
} // namespace FootballUI

// ---------------------------------------------------------------- the panel

void SFootballTile::Construct(const FArguments& InArgs)
{
	using namespace FootballUI;
	OnOpen = InArgs._OnOpen;
	TSharedRef<SVerticalBox> Box = SNew(SVerticalBox);
	if (!InArgs._Title.empty()) Box->AddSlot().AutoHeight().Padding(0, 0, 0, 10)[Caps(InArgs._Title, AccentSoft, 13)];
	Box->AddSlot().FillHeight(1.f)[InArgs._Content.Widget];
	if (!InArgs._Foot.empty())
	{
		std::function<void()> Open = OnOpen;
		Box->AddSlot().AutoHeight().Padding(0, 8, 0, 0).HAlign(HAlign_Left)[Link(InArgs._Foot, Open, 15)];
	}
	ChildSlot
	[
		SNew(SBorder).BorderImage(Rounded(FootballUI::Tile, 6, Edge, 1)).Padding(InArgs._Padding)
		[
			Box
		]
	];
}

FReply SFootballTile::OnMouseButtonDown(const FGeometry&, const FPointerEvent& E)
{
	if (!OnOpen || E.GetEffectingButton() != EKeys::LeftMouseButton) return FReply::Unhandled();
	bPressed = true;
	return FReply::Handled();
}

FReply SFootballTile::OnMouseButtonUp(const FGeometry&, const FPointerEvent& E)
{
	if (!bPressed || E.GetEffectingButton() != EKeys::LeftMouseButton) return FReply::Unhandled();
	bPressed = false;
	if (OnOpen && IsHovered()) OnOpen();
	return FReply::Handled();
}

FCursorReply SFootballTile::OnCursorQuery(const FGeometry&, const FPointerEvent&) const
{
	return OnOpen ? FCursorReply::Cursor(EMouseCursor::Hand) : FCursorReply::Unhandled();
}

int32 SFootballTile::OnPaint(const FPaintArgs& Args, const FGeometry& G, const FSlateRect& Cull, FSlateWindowElementList& Out, int32 LayerId,
	const FWidgetStyle& Style, bool bParentEnabled) const
{
	using namespace FootballUI;
	int32 L = SCompoundWidget::OnPaint(Args, G, Cull, Out, LayerId, Style, bParentEnabled);
	const FVector2f Sz = G.GetLocalSize();
	// the bevel: a light line under the top edge, a dark one over the bottom
	TArray<FVector2f> Top = {FVector2f(6, 1), FVector2f(Sz.X - 6, 1)};
	TArray<FVector2f> Bottom = {FVector2f(6, Sz.Y - 1), FVector2f(Sz.X - 6, Sz.Y - 1)};
	FSlateDrawElement::MakeLines(Out, L + 1, G.ToPaintGeometry(), Top, ESlateDrawEffect::None, FLinearColor(1, 1, 1, 0.10f), true, 1.f);
	FSlateDrawElement::MakeLines(Out, L + 1, G.ToPaintGeometry(), Bottom, ESlateDrawEffect::None, FLinearColor(0, 0, 0, 0.60f), true, 1.f);
	if (OnOpen && IsHovered())
	{
		// the fill is the tint it's drawn with (MakeBox's default: white): transparent, only the edge shows
		const FSlateBrush* Edge_ = Rounded(FLinearColor::Transparent, 6, Alpha(Accent, 0.7f), 1.5f);
		FSlateDrawElement::MakeBox(Out, L + 2, G.ToPaintGeometry(), Edge_, ESlateDrawEffect::None, Edge_->TintColor.GetSpecifiedColor());
	}
	return L + 2;
}

// ---------------------------------------------------------------- the staff ticker

void SFootballTicker::Construct(const FArguments&)
{
	SetClipping(EWidgetClipping::ClipToBounds);
	RegisterActiveTimer(0.f, FWidgetActiveTimerDelegate::CreateSP(this, &SFootballTicker::Animate));
}

void SFootballTicker::SetLines(const std::vector<std::string>& Lines)
{
	FString L;
	for (const std::string& S : Lines) L += (L.IsEmpty() ? TEXT("") : TEXT("        ")) + FootballUI::F(S);
	if (L != Line)
	{
		Line = L;
		Start = FSlateApplication::Get().GetCurrentTime();
	}
}

EActiveTimerReturnType SFootballTicker::Animate(double, float)
{
	Invalidate(EInvalidateWidgetReason::Paint);
	return EActiveTimerReturnType::Continue;
}

int32 SFootballTicker::OnPaint(const FPaintArgs&, const FGeometry& G, const FSlateRect&, FSlateWindowElementList& Out, int32 LayerId, const FWidgetStyle&, bool) const
{
	using namespace FootballUI;
	const FVector2f Sz = G.GetLocalSize();
	FSlateDrawElement::MakeBox(Out, LayerId, G.ToPaintGeometry(), Solid(), ESlateDrawEffect::None, FootballUI::Tile);
	TArray<FVector2f> Top = {FVector2f(0, 0.5f), FVector2f(Sz.X, 0.5f)};
	FSlateDrawElement::MakeLines(Out, LayerId + 1, G.ToPaintGeometry(), Top, ESlateDrawEffect::None, Edge, true, 1.f);
	const TSharedRef<FSlateFontMeasure> M = FSlateApplication::Get().GetRenderer()->GetFontMeasureService();
	const FSlateFontInfo Body = Font(13);
	const FSlateFontInfo Small = Font(11, EWeight::Semi, 80);
	// the chip
	const FString TagText = TEXT("STAFF");
	const FVector2f TagSz = FVector2f(M->Measure(TagText, Small));
	const float ChipW = TagSz.X + 16, ChipX = 12, ChipY = (Sz.Y - 20) * 0.5f;
	// a rounded brush fills with the tint it's drawn with (MakeBox's default is white): pass the brush's own
	const FSlateBrush* ChipBrush = Rounded(AccentDeep, 4);
	FSlateDrawElement::MakeBox(Out, LayerId + 2, G.ToPaintGeometry(FVector2f(ChipW, 20), FSlateLayoutTransform(FVector2f(ChipX, ChipY))), ChipBrush,
		ESlateDrawEffect::None, ChipBrush->TintColor.GetSpecifiedColor());
	FSlateDrawElement::MakeText(Out, LayerId + 3, G.ToPaintGeometry(TagSz, FSlateLayoutTransform(FVector2f(ChipX + 8, (Sz.Y - TagSz.Y) * 0.5f))), TagText, Small,
		ESlateDrawEffect::None, AccentSoft);
	if (Line.IsEmpty()) return LayerId + 3;
	// the moves, scrolling at 60 px a second, clipped right of the chip
	const float X0 = ChipX + ChipW + 14;
	const FVector2f LineSz = FVector2f(M->Measure(Line, Body));
	const float Span = Sz.X - X0 + LineSz.X + 80;
	const float T = static_cast<float>(FSlateApplication::Get().GetCurrentTime() - Start);
	const float X = Sz.X - FMath::Fmod(T * 60.f, Span);
	Out.PushClip(FSlateClippingZone(G.ToPaintGeometry(FVector2f(Sz.X - X0, Sz.Y), FSlateLayoutTransform(FVector2f(X0, 0)))));
	FSlateDrawElement::MakeText(Out, LayerId + 2, G.ToPaintGeometry(LineSz, FSlateLayoutTransform(FVector2f(X, (Sz.Y - LineSz.Y) * 0.5f))), Line, Body,
		ESlateDrawEffect::None, Muted);
	Out.PopClip();
	return LayerId + 3;
}
