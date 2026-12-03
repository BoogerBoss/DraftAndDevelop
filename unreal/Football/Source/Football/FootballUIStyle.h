#pragma once

// The management UI's look (docs/design/ui-spec.md section 1): the colours, the type, the rounded panels, and the
// small shared widgets every screen builds from (panel, chip, rating pill, tab pill, link). Slate, written in C++;
// the screens are Common UI activatable widgets that host these (FootballMgmtScreens.h).
// Sizes are the prototype's pixels as Slate units (Slate scales them with the screen; 1080p shows them 1:1); font
// sizes are given in the prototype's pixels too and turned into points here.

#include <functional>
#include <string>

#include "CoreMinimal.h"
#include "Styling/SlateBrush.h"
#include "Styling/SlateTypes.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SLeafWidget.h"

#include "footballmgmt/screen_views.h"

namespace FootballUI
{
// --- colours (sRGB hex in the spec; one meaning each)
FLinearColor Hex(const char* Hex);
FLinearColor Hex(const std::string& Hex);
extern const FLinearColor Ground, Tile, Raised, Edge, Text, Muted, Accent, AccentSoft, AccentDeep, Good, Warn, Bad, OnAccent;
FLinearColor Mix(const FLinearColor& A, const FLinearColor& B, float T);
FLinearColor Alpha(const FLinearColor& C, float A);
FLinearColor ToneColour(fmgmt::ui::Tone T);
FLinearColor RatingColour(int Rating); // the stoplight (the diamond: 85+)
FLinearColor GroupColour(const std::string& Group); // position chips: neutral slates by side

// --- type: Roboto (the engine's) until a final face is approved
enum class EWeight { Regular, Semi, Bold };
FSlateFontInfo Font(float Px, EWeight W = EWeight::Regular, int32 LetterSpacing = 0);
FText T(const std::string& S);
FString F(const std::string& S);

// --- brushes (kept alive for the run)
const FSlateBrush* Rounded(const FLinearColor& Fill, float Radius, const FLinearColor& Outline = FLinearColor::Transparent, float Width = 0.f);
const FSlateBrush* Solid();
const FButtonStyle* PlainButton();   // no frame: text links, rows
const FButtonStyle* RowButton();     // a row that lights on hover (accent at 14%)

// --- shared widgets
TSharedRef<SWidget> Label(const std::string& S, float Px = 17, EWeight W = EWeight::Regular, const FLinearColor& C = Text, bool Wrap = false);
TSharedRef<SWidget> Caps(const std::string& S, const FLinearColor& C = Muted, float Px = 12); // small caps: upper case, tracked
TSharedRef<SWidget> Chip(const std::string& S, const FLinearColor& Fill, const FLinearColor& Ink, float MinWidth = 0, float Px = 12);
TSharedRef<SWidget> RatingPill(int Rating, float Width = 34, float Px = 13);
TSharedRef<SWidget> GroupChip(const std::string& Group, float Width = 38);
TSharedRef<SWidget> Link(const std::string& S, std::function<void()> OnClick, float Px = 15);
// A tab pill (semibold 16; the active one accentDeep with an accent edge); Small: the sub-tabs beside a tab.
TSharedRef<SWidget> TabPill(const std::string& S, bool bActive, std::function<void()> OnClick, bool bSmall = false);
} // namespace FootballUI

// A panel: tile fill, 1 px edge, 6 px rounding, a bevel, the title (accent icon slot + small caps in accentSoft).
// With OnOpen it lights its edge in accent on hover and a click anywhere on it opens its screen; Foot is its link
// ("Depth chart  >") at the bottom left.
class SFootballTile : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SFootballTile) : _Padding(14.f) {}
		SLATE_ARGUMENT(std::string, Title)
		SLATE_ARGUMENT(std::string, Foot)
		SLATE_ARGUMENT(std::function<void()>, OnOpen)
		SLATE_ARGUMENT(float, Padding)
		SLATE_DEFAULT_SLOT(FArguments, Content)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual FReply OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual FCursorReply OnCursorQuery(const FGeometry& MyGeometry, const FPointerEvent& CursorEvent) const override;
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
		int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

private:
	std::function<void()> OnOpen;
	bool bPressed = false;
};

// The staff ticker (30 px, the bottom): a STAFF chip, then the staff's latest moves scrolling right to left.
class SFootballTicker : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SFootballTicker) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	void SetLines(const std::vector<std::string>& Lines);
	virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(100, 30); }
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
		int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

private:
	EActiveTimerReturnType Animate(double InCurrentTime, float InDeltaTime);
	FString Line;
	double Start = 0;
};
