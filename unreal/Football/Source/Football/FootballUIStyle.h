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

// --- type: Inter (SIL OFL; regular, semibold, bold) from <project>/UIAssets/Fonts, Roboto behind it for any glyph
// Inter lacks; the engine's Roboto alone if the files are missing. Game builds stage UIAssets beside the project.
enum class EWeight { Regular, Semi, Bold };
FSlateFontInfo Font(float Px, EWeight W = EWeight::Regular, int32 LetterSpacing = 0);
FText T(const std::string& S);
FString F(const std::string& S);
FString UIAssetsDir();

// --- icons: Font Awesome 6 Free Solid (SIL OFL), the prototype's glyphs (codepoints as IconsFontAwesome6.h)
namespace Fa
{
constexpr uint32 House = 0xf015, Users = 0xf0c0, UserTie = 0xf508, Binoculars = 0xf1e5, RightLeft = 0xf362, Trophy = 0xf091,
				 Briefcase = 0xf0b1, Forward = 0xf04e, Stop = 0xf04d, Bell = 0xf0f3, ArrowLeft = 0xf060, ArrowRight = 0xf061,
				 Play = 0xf04b, CircleCheck = 0xf058, CircleExclamation = 0xf06a, Gem = 0xf3a5, Calendar = 0xf133, Database = 0xf1c0,
				 ListCheck = 0xf0ae, FloppyDisk = 0xf0c7, FolderOpen = 0xf07c, Gear = 0xf013, BookOpen = 0xf518;
}
TSharedRef<SWidget> Icon(uint32 Codepoint, float Px, const FLinearColor& C = Accent);
uint32 PanelIcon(const std::string& Title); // the prototype's icon for a panel title; 0 = none
uint32 SectionIcon(const std::string& Section);

// --- the controller prompts (Kenney Input Prompts, CC0): A B X Y LB RB LT RT MENU VIEW DPAD for a pad,
// ESC ENTER CLICK ARROWS for keyboard and mouse. nullptr if the picture is missing (the caller draws a text chip).
enum class EPad { Keyboard, Xbox, PlayStation };
const FSlateBrush* PromptBrush(EPad Pad, const std::string& Button, float Px = 26);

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

// A panel: tile fill, 1 px edge, 6 px rounding, a bevel, the title (its icon in accent + small caps in accentSoft).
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
