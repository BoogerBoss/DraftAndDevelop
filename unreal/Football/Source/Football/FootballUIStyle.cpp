#include "FootballUIStyle.h"

#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateDynamicImageBrush.h"
#include "Brushes/SlateImageBrush.h"
#include "Fonts/CompositeFont.h"
#include "Misc/Paths.h"
#include "Widgets/SNullWidget.h"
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

FString UIAssetsDir()
{
	return FPaths::ConvertRelativePathToFull(FPaths::Combine(FPaths::ProjectDir(), TEXT("UIAssets")));
}

namespace
{
// Inter's three weights as one composite font; Roboto (the engine's) as the fallback for glyphs Inter lacks
TSharedPtr<const FCompositeFont> InterFont()
{
	static TSharedPtr<const FCompositeFont> Made = []() -> TSharedPtr<const FCompositeFont> {
		const FString Dir = FPaths::Combine(UIAssetsDir(), TEXT("Fonts"));
		const FString Reg = FPaths::Combine(Dir, TEXT("Inter-Regular.ttf")), Semi = FPaths::Combine(Dir, TEXT("Inter-SemiBold.ttf")),
					  Bold = FPaths::Combine(Dir, TEXT("Inter-Bold.ttf"));
		if (!FPaths::FileExists(Reg) || !FPaths::FileExists(Semi) || !FPaths::FileExists(Bold))
		{
			UE_LOG(LogTemp, Warning, TEXT("FootballUI: Inter not found in %s, drawing Roboto"), *Dir);
			return nullptr;
		}
		TSharedRef<FCompositeFont> C = MakeShared<FCompositeFont>();
		C->DefaultTypeface.AppendFont("Regular", Reg, EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		C->DefaultTypeface.AppendFont("SemiBold", Semi, EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		C->DefaultTypeface.AppendFont("Bold", Bold, EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		const FString Roboto = FPaths::Combine(FPaths::EngineContentDir(), TEXT("Slate/Fonts"));
		C->FallbackTypeface.Typeface.AppendFont("Regular", FPaths::Combine(Roboto, TEXT("Roboto-Regular.ttf")), EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		C->FallbackTypeface.Typeface.AppendFont("SemiBold", FPaths::Combine(Roboto, TEXT("Roboto-Bold.ttf")), EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		C->FallbackTypeface.Typeface.AppendFont("Bold", FPaths::Combine(Roboto, TEXT("Roboto-Bold.ttf")), EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		return C;
	}();
	return Made;
}

TSharedPtr<const FCompositeFont> IconFont()
{
	static TSharedPtr<const FCompositeFont> Made = []() -> TSharedPtr<const FCompositeFont> {
		const FString File = FPaths::Combine(UIAssetsDir(), TEXT("Fonts"), TEXT("fa-solid-900.ttf"));
		if (!FPaths::FileExists(File)) return nullptr;
		return MakeShared<FCompositeFont>("Solid", File, EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
	}();
	return Made;
}

int32 Points(float Px) { return FMath::Max(6, FMath::RoundToInt(Px * 0.75f)); }
} // namespace

FSlateFontInfo Font(float Px, EWeight W, int32 LetterSpacing)
{
	FSlateFontInfo I;
	if (const TSharedPtr<const FCompositeFont> Inter = InterFont())
		I = FSlateFontInfo(Inter, Points(Px), W == EWeight::Regular ? FName("Regular") : W == EWeight::Semi ? FName("SemiBold") : FName("Bold"));
	else // Roboto has no semibold: semibold draws bold
		I = FCoreStyle::GetDefaultFontStyle(W == EWeight::Regular ? "Regular" : "Bold", Points(Px));
	I.LetterSpacing = LetterSpacing;
	return I;
}

TSharedRef<SWidget> Icon(uint32 Codepoint, float Px, const FLinearColor& C)
{
	const TSharedPtr<const FCompositeFont> Fa = IconFont();
	if (!Fa || !Codepoint) return SNullWidget::NullWidget;
	const TCHAR Ch = static_cast<TCHAR>(Codepoint); // Font Awesome's codepoints sit in the BMP's private use area
	return SNew(STextBlock).Text(FText::FromString(FString::ConstructFromPtrSize(&Ch, 1))).Font(FSlateFontInfo(Fa, Points(Px), FName("Solid"))).ColorAndOpacity(FSlateColor(C));
}

uint32 PanelIcon(const std::string& Title)
{
	// the prototype's tile_begin icons, title by title (tools/proto/main.cpp)
	static const std::pair<const char*, uint32> Map[] = {
		{"Next game", 0xf44e}, {"Last game", 0xf201}, {"Your division", 0xf091}, {"This week", 0xf46c}, {"To-do", 0xf0ae}, {"Save", 0xf0c7}, {"Load", 0xf07c},
		{"Headlines", 0xf1ea}, {"Your club", 0xf81d}, {"Your director", 0xf5dc}, {"Health", 0xf21e}, {"Morale", 0xf118},
		{"This season", 0xf201}, {"Practice", 0xf328}, {"Needs you", 0xf0f3}, {"Around the league", 0xf1ea},
		{"Depth chart: your starters", 0xf0cb}, {"Roster by position", 0xf0c0}, {"Injury report", 0xf469}, {"Locker room", 0xe533},
		{"Development", 0xe098}, {"Scheme", 0xf439}, {"Staff chart: key people", 0xf0e8}, {"Who handles what", 0xf2b5},
		{"Hiring", 0xf234}, {"What your staff decided", 0xf46d}, {"Draft: your board", 0xe561}, {"Your picks", 0xf145},
		{"Assignments", 0xf5a0}, {"Pro: upcoming free agents", 0xf1e5}, {"Depth chart: Sunday's starters", 0xf0cb},
		{"Add players or staff", 0xf234}, {"Trades", 0xf362}, {"Free agents and waivers", 0xf234}, {"Playoff picture", 0xf091},
		{"Power rankings", 0xe561}, {"Stats: best offences", 0xe0e3}, {"News", 0xf1ea}, {"Rumours", 0xf086},
		{"Owner: this season's goals", 0xf508}, {"Finances", 0xf81d}, {"Sponsor", 0xf2b5}, {"Fans", 0xe533}, {"Facilities", 0xf1ad},
	};
	for (const auto& [T, C] : Map)
		if (Title == T) return C;
	return 0;
}

uint32 SectionIcon(const std::string& S)
{
	if (S == "Home") return Fa::House;
	if (S == "Team") return Fa::Users;
	if (S == "Staff") return Fa::UserTie;
	if (S == "Scouting") return Fa::Binoculars;
	if (S == "Transactions") return Fa::RightLeft;
	if (S == "League") return Fa::Trophy;
	if (S == "Business") return Fa::Briefcase;
	return Fa::Database;
}

const FSlateBrush* PromptBrush(EPad Pad, const std::string& Button, float Px)
{
	static const std::pair<const char*, const char*> Xbox[] = {{"A", "xbox_button_a"}, {"B", "xbox_button_b"}, {"X", "xbox_button_x"}, {"Y", "xbox_button_y"},
		{"LB", "xbox_lb"}, {"RB", "xbox_rb"}, {"LT", "xbox_lt"}, {"RT", "xbox_rt"}, {"MENU", "xbox_button_menu"}, {"VIEW", "xbox_button_view"}, {"DPAD", "xbox_dpad"}};
	static const std::pair<const char*, const char*> Ps[] = {{"A", "playstation_button_cross"}, {"B", "playstation_button_circle"},
		{"X", "playstation_button_square"}, {"Y", "playstation_button_triangle"}, {"LB", "playstation_trigger_l1"}, {"RB", "playstation_trigger_r1"},
		{"LT", "playstation_trigger_l2"}, {"RT", "playstation_trigger_r2"}, {"MENU", "playstation5_button_options"}, {"DPAD", "playstation_dpad"}};
	static const std::pair<const char*, const char*> Keys[] = {{"ESC", "keyboard_escape"}, {"ENTER", "keyboard_enter"}, {"CLICK", "mouse_left"}, {"ARROWS", "keyboard_arrows_all"}};
	const char* Dir = Pad == EPad::Xbox ? "Xbox" : Pad == EPad::PlayStation ? "PlayStation" : "Keyboard";
	const char* File = nullptr;
	auto Find = [&](const auto& Table) {
		for (const auto& [K, V] : Table)
			if (Button == K) File = V;
	};
	if (Pad == EPad::Xbox) Find(Xbox);
	else if (Pad == EPad::PlayStation) Find(Ps);
	else Find(Keys);
	if (!File) return nullptr;
	const FString Path = FPaths::Combine(UIAssetsDir(), TEXT("Prompts"), ANSI_TO_TCHAR(Dir), FString(ANSI_TO_TCHAR(File)) + TEXT(".png"));
	// A dynamic brush: Slate loads its file on first draw. (A plain image brush made after start-up has no texture
	// behind it and draws white.) Kept for the run, never freed: releasing one after Slate has shut down is unsafe.
	static TMap<FString, FSlateDynamicImageBrush*> Cache;
	const FString Key = Path + FString::Printf(TEXT("@%d"), FMath::RoundToInt(Px));
	if (FSlateDynamicImageBrush** Got = Cache.Find(Key)) return *Got;
	if (!FPaths::FileExists(Path)) return nullptr;
	return Cache.Add(Key, new FSlateDynamicImageBrush(FName(*Path), FVector2D(Px, Px)));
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
	if (!InArgs._Title.empty())
	{
		TSharedRef<SHorizontalBox> Head = SNew(SHorizontalBox);
		if (const uint32 Ic = PanelIcon(InArgs._Title)) Head->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[Icon(Ic, 14, Accent)];
		Head->AddSlot().AutoWidth().VAlign(VAlign_Center)[Caps(InArgs._Title, AccentSoft, 13)];
		Box->AddSlot().AutoHeight().Padding(0, 0, 0, 10)[Head];
	}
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
