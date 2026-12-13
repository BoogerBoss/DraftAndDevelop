#include "FootballHubs.h"
#include "FootballFrontDirector.h"

#include <set>

#include "Fonts/FontMeasure.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/DrawElements.h"
#include "Rendering/SlateRenderer.h"
#include "Styling/SlateTypes.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SLeafWidget.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#include "FootballPages.h"
#include "FootballUIStyle.h"

using namespace FootballUI;
namespace ui = fmgmt::ui;

namespace
{
constexpr float Gap = 12;

// ---------------------------------------------------------------- small pieces

// a list that shows only the rows that fit whole (the prototype stops a panel's rows at its foot)
class SFitBox : public SVerticalBox
{
public:
	virtual void OnArrangeChildren(const FGeometry& G, FArrangedChildren& Out) const override
	{
		const int32 First = Out.Num();
		SVerticalBox::OnArrangeChildren(G, Out);
		const float Bottom = G.GetAbsolutePosition().Y + G.GetAbsoluteSize().Y + 1.f;
		auto& A = Out.GetInternalArray();
		for (int32 I = First; I < A.Num(); ++I)
			if (A[I].Geometry.GetAbsolutePosition().Y + A[I].Geometry.GetAbsoluteSize().Y > Bottom)
			{
				A.RemoveAt(I, A.Num() - I);
				break;
			}
	}
};

// text that ends in "..." when it runs out of room
TSharedRef<STextBlock> Txt(const std::string& S, float Px = 17, EWeight W = EWeight::Regular, const FLinearColor& C = Text)
{
	return SNew(STextBlock).Text(T(S)).Font(Font(Px, W)).ColorAndOpacity(FSlateColor(C)).OverflowPolicy(ETextOverflowPolicy::Ellipsis);
}

TSharedRef<SWidget> Wrapped(const std::string& S, float Px = 17, EWeight W = EWeight::Regular, const FLinearColor& C = Text)
{
	return SNew(STextBlock).Text(T(S)).Font(Font(Px, W)).ColorAndOpacity(FSlateColor(C)).AutoWrapText(true);
}

TSharedRef<SWidget> Dot(const FLinearColor& C, float D = 10)
{
	return SNew(SBox).WidthOverride(D).HeightOverride(D)[SNew(SBorder).BorderImage(Rounded(C, D * 0.5f)).Padding(0)];
}

TSharedRef<SWidget> VLine()
{
	return SNew(SBox).WidthOverride(1).Padding(FMargin(0, 2))[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Edge).Padding(0)];
}

TSharedRef<SWidget> Line(float W = 0, float H = 1)
{
	TSharedRef<SBox> B = SNew(SBox).HeightOverride(H)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Edge).Padding(0)];
	if (W > 0) B->SetWidthOverride(W);
	return B;
}

// a row: what's on the left (filling), text on the right
TSharedRef<SWidget> RightRow(TSharedRef<SWidget> Left, const std::string& Right, const FLinearColor& C = Muted, float H = 28)
{
	TSharedRef<SHorizontalBox> R = SNew(SHorizontalBox) + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Left];
	if (!Right.empty()) R->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(10, 0, 0, 0)[Txt(Right, 17, EWeight::Regular, C)];
	return SNew(SBox).HeightOverride(H)[R];
}

// a player line: his rating, name, position, then the note on the right in its tone
TSharedRef<SWidget> PlayerName(const ui::PlayerLine& P)
{
	return SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[RatingPill(P.overall)]
		+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Txt(P.name)]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)[Txt(P.position, 17, EWeight::Regular, Muted)]
		];
}
TSharedRef<SWidget> PlayerRow(const ui::PlayerLine& P) { return RightRow(PlayerName(P), P.right, ToneColour(P.tone)); }

// a thin bar: t of it filled
TSharedRef<SWidget> Bar(double Share, const FLinearColor& C, float H = 7)
{
	const float S = FMath::Clamp(static_cast<float>(Share), 0.f, 1.f);
	TSharedRef<SHorizontalBox> Fill = SNew(SHorizontalBox);
	if (S > 0) Fill->AddSlot().FillWidth(S)[SNew(SBorder).BorderImage(Rounded(C, H * 0.5f)).Padding(0)];
	if (S < 1) Fill->AddSlot().FillWidth(1.f - S)[SNew(SSpacer)];
	return SNew(SBox).HeightOverride(H)[SNew(SOverlay) + SOverlay::Slot()[SNew(SBorder).BorderImage(Rounded(Raised, H * 0.5f)).Padding(0)] + SOverlay::Slot()[Fill]];
}

// a bar a row: label, the bar, the value
TSharedRef<SWidget> BarRow(const std::string& Label, double Share, const FLinearColor& C, const std::string& Value, float LabelW = 120)
{
	return SNew(SBox).HeightOverride(28)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(LabelW)[Txt(Label)]]
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Bar(Share, C)]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(74).HAlign(HAlign_Right)[Txt(Value)]]
		];
}

const FLinearColor& DecisionFill()
{
	static const FLinearColor C(FLinearColor::FromSRGBColor(FColor(115, 77, 26)));
	return C;
}

// a row that opens something: lights on hover
TSharedRef<SWidget> RowLink(TSharedRef<SWidget> Content, std::function<void()> OnClick, float H = 30)
{
	return SNew(SButton).ButtonStyle(RowButton()).Cursor(EMouseCursor::Hand).OnClicked_Lambda([OnClick]() {
		if (OnClick) OnClick();
		return FReply::Handled();
	})[SNew(SBox).HeightOverride(H).VAlign(VAlign_Center)[Content]];
}

// a panel's foot link and its click: the same place
struct Open
{
	std::string Foot;
	std::function<void()> Fn;
};
TSharedRef<SWidget> Panel(const std::string& Title, const Open& O, TSharedRef<SWidget> Content)
{
	return SNew(SFootballTile).Title(Title).Foot(O.Foot).OnOpen(O.Fn)[SNew(SBox).Clipping(EWidgetClipping::ClipToBounds)[Content]];
}

// columns with the gap between (weights as FillWidth)
TSharedRef<SWidget> Cols(std::initializer_list<std::pair<float, TSharedRef<SWidget>>> C)
{
	TSharedRef<SHorizontalBox> B = SNew(SHorizontalBox);
	int I = 0;
	for (const auto& [W, Wd] : C) B->AddSlot().FillWidth(W).Padding(I++ ? Gap : 0, 0, 0, 0)[Wd];
	return B;
}
TSharedRef<SWidget> Rows(std::initializer_list<std::pair<float, TSharedRef<SWidget>>> C)
{
	TSharedRef<SVerticalBox> B = SNew(SVerticalBox);
	int I = 0;
	for (const auto& [W, Wd] : C) B->AddSlot().FillHeight(W).Padding(0, I++ ? Gap : 0, 0, 0)[Wd];
	return B;
}

// ---------------------------------------------------------------- the painted bits

// the matchup's glow: your colour from the left, theirs from the right
class SHeroGlow : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SHeroGlow) {}
		SLATE_ARGUMENT(FLinearColor, Us)
		SLATE_ARGUMENT(FLinearColor, Them)
	SLATE_END_ARGS()
	void Construct(const FArguments& A)
	{
		Us = A._Us;
		Them = A._Them;
	}
	virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(10, 10); }
	virtual int32 OnPaint(const FPaintArgs&, const FGeometry& G, const FSlateRect&, FSlateWindowElementList& Out, int32 LayerId, const FWidgetStyle&, bool) const override
	{
		const FVector2f Sz = G.GetLocalSize();
		const float Half = Sz.X * 0.5f - 2, H = Sz.Y - 4;
		auto Half_ = [&](float X0, const FLinearColor& C, bool bFromLeft) {
			TArray<FSlateGradientStop> S;
			S.Add(FSlateGradientStop(FVector2D(0, 0), bFromLeft ? Alpha(C, 0.55f) : Alpha(C, 0.f)));
			S.Add(FSlateGradientStop(FVector2D(Half, 0), bFromLeft ? Alpha(C, 0.f) : Alpha(C, 0.55f)));
			FSlateDrawElement::MakeGradient(Out, LayerId, G.ToPaintGeometry(FVector2f(Half, H), FSlateLayoutTransform(FVector2f(X0, 2))), S, Orient_Vertical);
		};
		Half_(2, Us, true);
		Half_(Sz.X * 0.5f, Them, false);
		return LayerId;
	}

private:
	FLinearColor Us, Them;
};

// the fans' confidence: a ring three quarters round, the number in it
class SRing : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SRing) {}
		SLATE_ARGUMENT(int, Value)
		SLATE_ARGUMENT(FLinearColor, Colour)
		SLATE_ARGUMENT(std::string, Label)
	SLATE_END_ARGS()
	void Construct(const FArguments& A)
	{
		Value = A._Value;
		Colour = A._Colour;
		Label = F(A._Label).ToUpper();
	}
	virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(128, 128); }
	virtual int32 OnPaint(const FPaintArgs&, const FGeometry& G, const FSlateRect&, FSlateWindowElementList& Out, int32 LayerId, const FWidgetStyle&, bool) const override
	{
		const FVector2f C(64, 64);
		const float R = 52, A0 = 0.75f * PI, A1 = 2.25f * PI;
		auto Arc = [&](float To, const FLinearColor& Col, int32 L) {
			TArray<FVector2f> P;
			const int N = 48;
			for (int I = 0; I <= N; ++I)
			{
				const float A = A0 + (To - A0) * I / N;
				P.Add(C + FVector2f(FMath::Cos(A), FMath::Sin(A)) * R);
			}
			FSlateDrawElement::MakeLines(Out, L, G.ToPaintGeometry(), P, ESlateDrawEffect::None, Col, true, 6.f);
		};
		Arc(A1, Raised, LayerId);
		Arc(A0 + (A1 - A0) * FMath::Clamp(Value / 100.f, 0.f, 1.f), Colour, LayerId + 1);
		const TSharedRef<FSlateFontMeasure> M = FSlateApplication::Get().GetRenderer()->GetFontMeasureService();
		const FString Big = FString::FromInt(Value);
		const FSlateFontInfo FB = Font(28, EWeight::Bold), FL = Font(11, EWeight::Semi, 80);
		const FVector2f BS(M->Measure(Big, FB)), LS(M->Measure(Label, FL));
		FSlateDrawElement::MakeText(Out, LayerId + 2, G.ToPaintGeometry(BS, FSlateLayoutTransform(C - BS * 0.5f - FVector2f(0, 3))), Big, FB, ESlateDrawEffect::None, Text);
		FSlateDrawElement::MakeText(Out, LayerId + 2, G.ToPaintGeometry(LS, FSlateLayoutTransform(FVector2f(C.X - LS.X * 0.5f, C.Y + R - 8))), Label, FL, ESlateDrawEffect::None, Muted);
		return LayerId + 2;
	}

private:
	int Value = 0;
	FLinearColor Colour;
	FString Label;
};

// Home's game buttons: filled accent, or outlined
const FButtonStyle* GameButton(bool bFilled)
{
	auto Make = [](bool F) {
		FButtonStyle B;
		const FLinearColor N = F ? Accent : FLinearColor(0, 0, 0, 0.25f);
		const FLinearColor H = F ? Mix(Accent, AccentSoft, 0.3f) : Raised;
		const FLinearColor P = F ? AccentDeep : Mix(Raised, Accent, 0.2f);
		const FLinearColor O = F ? FLinearColor::Transparent : Edge;
		B.SetNormal(*Rounded(N, 8, O, F ? 0.f : 1.f)).SetHovered(*Rounded(H, 8, O, F ? 0.f : 1.f)).SetPressed(*Rounded(P, 8, O, F ? 0.f : 1.f));
		B.SetDisabled(*Rounded(Alpha(N, 0.4f), 8, O, F ? 0.f : 1.f));
		B.SetNormalPadding(FMargin(0)).SetPressedPadding(FMargin(0));
		return B;
	};
	static FButtonStyle Filled = Make(true), Outline = Make(false);
	return bFilled ? &Filled : &Outline;
}

TSharedRef<SWidget> GameBtn(const std::string& S, bool bFilled, bool bEnabled, std::function<void()> Fn, float Width = 220.f)
{
	return SNew(SBox).WidthOverride(Width).HeightOverride(44)
		[
			SNew(SButton).ButtonStyle(GameButton(bFilled)).IsEnabled(bEnabled).Cursor(EMouseCursor::Hand).HAlign(HAlign_Center).VAlign(VAlign_Center)
				.OnClicked_Lambda([Fn]() { Fn(); return FReply::Handled(); })
				[Label(S, 17, EWeight::Semi, bFilled ? OnAccent : Text)]
		];
}

// ---------------------------------------------------------------- the section's top: its numbers and its to-dos

TSharedRef<SWidget> Top(const ui::SectionTop& T, const FootballHubs::Nav& N)
{
	TSharedRef<SHorizontalBox> K = SNew(SHorizontalBox);
	for (std::size_t I = 0; I < T.kpis.size(); ++I)
	{
		const ui::Kpi& Kp = T.kpis[I];
		if (I) K->AddSlot().AutoWidth().Padding(0, 4, 10, 0)[SNew(SBox).WidthOverride(1)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Edge).Padding(0)]];
		K->AddSlot().FillWidth(1.f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()[Caps(Kp.label, Muted, 11)]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 2, 0, 0)[Txt(Kp.value, 26, EWeight::Bold, ToneColour(Kp.tone))]
			+ SVerticalBox::Slot().AutoHeight()[Txt(Kp.note, 13, EWeight::Regular, Muted)]
		];
	}
	TSharedRef<SWidget> Numbers = SNew(SFootballTile).Padding(14)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Bottom)[Label(T.section, 24, EWeight::Bold)]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Bottom).Padding(12, 0, 0, 3)[Txt(T.blurb, 13, EWeight::Regular, Muted)]
			]
			+ SVerticalBox::Slot().FillHeight(1.f).Padding(0, 10, 0, 0)[K]
		];

	TSharedRef<SFitBox> Todos = SNew(SFitBox);
	for (const ui::Todo& Td : T.todos)
	{
		if (Todos->NumSlots() >= 3) break;
		Todos->AddSlot().AutoHeight().Padding(0, 4, 0, 0)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)
				[Td.decision ? Chip("DECISION", DecisionFill(), Warn, 70, 11) : Chip("FYI", Raised, Muted, 70, 11)]
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(Td.text)]
		];
	}
	if (T.todos.empty()) Todos->AddSlot().AutoHeight().Padding(0, 4, 0, 0)[Label("Nothing waiting here.", 17, EWeight::Regular, Muted)];

	TSharedRef<SHorizontalBox> Head = SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Caps("To do here", AccentSoft, 13)]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)
			[Chip(std::to_string(T.todos.size()), T.todos.empty() ? Raised : AccentDeep, Text, 22, 12)]
		+ SHorizontalBox::Slot().FillWidth(1.f)[SNew(SSpacer)];
	if (T.todos.size() > 3)
	{
		auto Go = N.Go;
		Head->AddSlot().AutoWidth().VAlign(VAlign_Center)[Link("All " + std::to_string(T.todos.size()) + "  >", [Go] { Go("Home", "Hub"); })];
	}
	TSharedRef<SWidget> ToDo = SNew(SFootballTile).Padding(14)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 4)[Head]
			+ SVerticalBox::Slot().FillHeight(1.f)[Todos]
		];
	return SNew(SBox).HeightOverride(128)[Cols({{0.58f, Numbers}, {0.42f, ToDo}})];
}

TSharedRef<SWidget> Page(const ui::SectionTop& T, const FootballHubs::Nav& N, TSharedRef<SWidget> Panels)
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[Top(T, N)]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(0, Gap, 0, 0)[Panels];
}

std::function<void()> To(const FootballHubs::Nav& N, const std::string& Sec, const std::string& Scr)
{
	auto Go = N.Go;
	return [Go, Sec, Scr] { Go(Sec, Scr); };
}

// ---------------------------------------------------------------- Home: this week

TSharedRef<SWidget> Home(const fmgmt::FrontView& V, const FootballHubs::Nav& N)
{
	const ui::HomeWeek& W = V.home;
	const ui::Matchup& G = W.game;
	fmgmt::Front* Fr = N.Front;

	// --- the game, and the way to it
	TSharedRef<SWidget> Hero = SNullWidget::NullWidget;
	if (!G.hasGame)
		Hero = SNew(SFootballTile)[Label("No game on the schedule.", 17, EWeight::Regular, Muted)];
	else
	{
		auto Side = [](const ui::MatchSide& S, bool bLeft) -> TSharedRef<SWidget> {
			const EHorizontalAlignment A = bLeft ? HAlign_Left : HAlign_Right;
			return SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight().HAlign(A)
				[
					// M7: the team's logo beside its abbreviation (inside, toward the middle)
					bLeft ? StaticCastSharedRef<SWidget>(SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Label(S.id, 54, EWeight::Bold)]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(14, 0, 0, 0)[FootballPages::Logo(S.logo, 60)])
					: StaticCastSharedRef<SWidget>(SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 14, 0)[FootballPages::Logo(S.logo, 60)]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Label(S.id, 54, EWeight::Bold)])
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(A).Padding(0, 2, 0, 0)[Label(S.name, 15, EWeight::Semi)]
				+ SVerticalBox::Slot().AutoHeight().HAlign(A).Padding(0, 4, 0, 0)[Label(S.record + "  ·  " + S.divPlace + " in division", 13, EWeight::Regular, Muted)];
		};
		const bool bDay = G.gameDay;
		TSharedRef<SVerticalBox> Mid = SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 8, 0, 0)[Label(bDay || G.daysToGo <= 0 ? "TODAY" : std::to_string(G.daysToGo), 34, EWeight::Bold)]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[Caps(bDay || G.daysToGo <= 0 ? "Game day" : G.daysToGo == 1 ? "Day to kickoff" : "Days to kickoff", Muted, 11)];
		if (!G.lastWeek.empty()) Mid->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(0, 10, 0, 0)[Label(G.lastWeek, 13, EWeight::Regular, Muted)];

		TSharedRef<SHorizontalBox> Btns = SNew(SHorizontalBox);
		TSharedRef<SHorizontalBox> HoldBtns = SNew(SHorizontalBox); // M8 fix: the hold's two choices on their own row (four didn't fit)
		bool bHoldRow = false;
		const bool bFree = Fr && !V.busy;
		if (bDay)
		{
			const bool b3D = AFootballFrontDirector::Match3D();
			if (b3D && V.canPlay && !V.playHold.empty())
			{
				// Rob 2026-12-12: Play asks first when your depth chart has empty starting spots - fill them, or the head
				// coach takes the chart (he fills them) and the game starts
				auto Go = N.Go;
				HoldBtns->AddSlot().AutoWidth().Padding(0, 0, 12, 0)[GameBtn("Fill the depth chart  >", true, bFree, [Go] { if (Go) Go("Team", "Depth chart"); })];
				HoldBtns->AddSlot().AutoWidth()[GameBtn("Head coach covers it this game, play  >", false, bFree, [Fr] { Fr->play_game(true); }, 360.f)];
				bHoldRow = true;
			}
			else if (b3D)
				Btns->AddSlot().AutoWidth().Padding(0, 0, 12, 0)[GameBtn("Play the game  >", true, bFree && V.canPlay, [Fr] { Fr->play_game(); })];
			// M2: watch it (the sim plays it; the replay at your speed) or the result now; M1: with the 3D match off
			// (a packaged game) your game is simmed like the rest
			Btns->AddSlot().AutoWidth().Padding(0, 0, 12, 0)[GameBtn("Watch the game  >", !b3D, bFree, [Fr] { Fr->watch_game(); })];
			Btns->AddSlot().AutoWidth()[GameBtn("Sim the game  >>", false, bFree, [Fr] { Fr->sim_game(); })];
		}
		else
		{
			Btns->AddSlot().AutoWidth().Padding(0, 0, 12, 0)[GameBtn("Go to game day  >", true, bFree, [Fr] { Fr->go_to_game_day(); })];
			Btns->AddSlot().AutoWidth().Padding(0, 0, 12, 0)[GameBtn("Watch the game  >", false, bFree, [Fr] { Fr->watch_game(); })];
			Btns->AddSlot().AutoWidth()[GameBtn("Sim the game  >>", false, bFree, [Fr] { Fr->sim_game(); })];
		}
		const std::string Note = bDay && AFootballFrontDirector::Match3D() && V.canPlay && !V.playHold.empty() ? V.playHold
							   : bDay ? (AFootballFrontDirector::Match3D() ? "You play it in 3D; back here when it's over" : "Your staff coach it; the result and the box score come back here")
									  : "Practice runs as planned; your staff handle anything that comes up on the way";
		Hero = SNew(SBorder).BorderImage(Rounded(FootballUI::Tile, 6, Edge, 1)).Padding(0)
			[
				SNew(SOverlay)
				+ SOverlay::Slot()[SNew(SHeroGlow).Us(Hex(G.us.primary)).Them(Hex(G.them.primary))]
				+ SOverlay::Slot().Padding(28, 12, 28, 14)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[Caps(G.heading, Muted, 12)]
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1.f)[Side(G.us, true)]
						+ SHorizontalBox::Slot().AutoWidth()[Mid]
						+ SHorizontalBox::Slot().FillWidth(1.f)[Side(G.them, false)]
					]
					+ SVerticalBox::Slot().FillHeight(1.f).VAlign(VAlign_Bottom).HAlign(HAlign_Center).Padding(0, 8, 0, 0)
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, bHoldRow ? 8 : 0)[bHoldRow ? StaticCastSharedRef<SWidget>(HoldBtns) : SNullWidget::NullWidget]
						+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[Btns]
					]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 10, 0, 0)[Label(Note, 13, EWeight::Regular, Muted)]
				]
			];
	}

	// --- this week: what the week needs, each a click away
	TSharedRef<SFitBox> Check = SNew(SFitBox);
	for (const ui::CheckRow& C : W.checklist)
		Check->AddSlot().AutoHeight().Padding(0, 0, 0, 2)
		[
			RowLink(RightRow(SNew(SHorizontalBox)
								 + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[Dot(C.ok ? Good : Warn)]
								 + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(C.item, 17, EWeight::Semi)],
						C.state),
				To(N, C.link.section, C.link.screen))
		];

	// --- the rest of the club: a line an area
	TSharedRef<SFitBox> Needs = SNew(SFitBox);
	for (const ui::NeedsRow& R : W.needs)
	{
		const bool bClear = R.items == 0;
		Needs->AddSlot().AutoHeight()
		[
			RowLink(SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 14, 0)[Dot(bClear ? Muted : Accent, 8)]
						+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(R.section, 17, EWeight::Regular, bClear ? Muted : Text)]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
							[R.decisions ? Chip(R.chip, DecisionFill(), Warn, 92, 11) : Chip(R.chip, Raised, ToneColour(R.tone), 92, 11)],
				To(N, R.section, "Hub"), 26)
		];
	}

	// --- the week: what each day holds
	TSharedRef<SHorizontalBox> Days = SNew(SHorizontalBox);
	Days->AddSlot().AutoWidth()
	[
		SNew(SBox).WidthOverride(136)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()[Caps("Practice", AccentSoft, 13)]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 8, 0, 0)[Label("Set by", 13, EWeight::Regular, Muted)]
			+ SVerticalBox::Slot().AutoHeight()[Label("your coordinators", 13, EWeight::Regular, Muted)]
			+ SVerticalBox::Slot().FillHeight(1.f).VAlign(VAlign_Bottom)[Link("Practice plan  >", To(N, "Home", "Calendar"))]
		]
	];
	for (const ui::PracticeDay& D : W.practice)
	{
		const bool bOff = D.kind == "Off";
		TSharedRef<SVerticalBox> Col = SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Bottom)[Label(std::to_string(D.dayOfMonth), 22, EWeight::Bold)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Bottom).Padding(7, 0, 0, 3)[Caps(D.weekday, D.today ? AccentSoft : Muted)]
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(0, 6, 0, 0)
				[D.game ? Chip(D.kind, Accent, OnAccent, 0, 13) : Chip(D.kind, bOff ? Raised : AccentDeep, bOff ? Muted : Text, 0, 13)]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)[Txt(D.focus, 13, EWeight::Regular, Muted)];
		if (D.tradeDeadline) Col->AddSlot().AutoHeight()[Txt("Trade deadline", 13, EWeight::Regular, Warn)];
		Days->AddSlot().FillWidth(1.f)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth()[D.today ? SNullWidget::NullWidget : VLine()]
			+ SHorizontalBox::Slot().FillWidth(1.f).Padding(2, 0, 4, 0)
			[
				SNew(SBorder).BorderImage(D.today ? Rounded(Alpha(AccentDeep, 0.6f), 6) : Rounded(FLinearColor::Transparent, 6)).Padding(FMargin(10, 4, 4, 4))
					.Clipping(EWidgetClipping::ClipToBounds)[Col]
			]
		];
	}
	TSharedRef<SWidget> Week = SNew(SFootballTile).Padding(13)[Days];

	// --- the depth chart: who starts Sunday, and who's in for the hurt
	// Rob 2026-12-12: the starters are your depth chart's spots (base packages, K and P): the lineup the game plays
	TSharedRef<SFitBox> Side[2] = {SNew(SFitBox), SNew(SFitBox)};
	for (const ui::Starter& S : W.starters)
	{
		TSharedRef<SHorizontalBox> R = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[Chip(S.slot, GroupColour(S.group), Text, 46, 11)];
		if (S.open)
			R->AddSlot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(S.plays.name, 15, EWeight::Regular, Warn)];
		else
		{
			R->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[RatingPill(S.plays.overall)];
			R->AddSlot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(S.plays.name)];
		}
		if (!S.forHurt.empty()) R->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)[Chip("for " + S.forHurt, Mix(FootballUI::Tile, Bad, 0.35f), Text, 0, 11)];
		Side[S.side == "offence" ? 0 : 1]->AddSlot().AutoHeight()[SNew(SBox).HeightOverride(27)[R]];
	}
	TSharedRef<SWidget> Depth = Panel("Depth chart: Sunday's starters", {"Depth chart  >", To(N, "Team", "Depth chart")},
		SNew(SHorizontalBox) + SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 0, 12, 0)[Side[0]] + SHorizontalBox::Slot().FillWidth(1.f)[Side[1]]);

	TSharedRef<SFitBox> Hurt = SNew(SFitBox);
	for (const ui::PlayerLine& P : W.injuries) Hurt->AddSlot().AutoHeight()[PlayerRow(P)];
	if (W.injuries.empty()) Hurt->AddSlot().AutoHeight()[Label("Nobody hurt.", 17, EWeight::Regular, Good)];

	TSharedRef<SFitBox> Add = SNew(SFitBox);
	for (const ui::LinkRow& A : W.add)
		Add->AddSlot().AutoHeight().Padding(0, 0, 0, 2)
		[
			RowLink(RightRow(SNew(SHorizontalBox)
								 + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 14, 0)[Dot(Accent, 8)]
								 + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(A.label, 17, EWeight::Semi)],
						A.state),
				To(N, A.link.section, A.link.screen))
		];

	return Rows({
		{0.36f, Cols({{0.5f, Hero}, {0.25f, Panel("This week", {}, Check)}, {0.25f, Panel("Needs you", {}, Needs)}})},
		{0.21f, Week},
		{0.43f, Cols({{0.42f, Depth},
					  {0.29f, Panel("Injury report", {"Injury report  >", To(N, "Team", "Injuries")}, Hurt)},
					  {0.29f, Panel("Add players or staff", {"Transactions  >", To(N, "Transactions", "Hub")}, Add)}})},
	});
}

// ---------------------------------------------------------------- Team: who plays, the room, who's growing

TSharedRef<SWidget> Team(const fmgmt::FrontView& V, const FootballHubs::Nav& N)
{
	const ui::TeamOverview& O = V.team;

	TSharedRef<SFitBox> St[2] = {SNew(SFitBox), SNew(SFitBox)};
	for (std::size_t I = 0; I < O.starters.size(); ++I)
		St[I % 2]->AddSlot().AutoHeight()
		[
			SNew(SBox).HeightOverride(30)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[GroupChip(O.starters[I].group)]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[PlayerName(O.starters[I])]
			]
		];
	TSharedRef<SFitBox> Gr[2] = {SNew(SFitBox), SNew(SFitBox)};
	for (std::size_t I = 0; I < O.groups.size(); ++I)
	{
		const ui::GroupRow& G = O.groups[I];
		Gr[I % 2]->AddSlot().AutoHeight()
		[
			SNew(SBox).HeightOverride(28)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[GroupChip(G.group, 42)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[RatingPill(G.average)]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(std::to_string(G.count) + (G.count == 1 ? " player" : " players"), 17, EWeight::Regular, Muted)]
			]
		];
	}
	auto Two = [](TSharedRef<SFitBox> A, TSharedRef<SFitBox> B) -> TSharedRef<SWidget> {
		return SNew(SHorizontalBox) + SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 0, 10, 0)[A] + SHorizontalBox::Slot().FillWidth(1.f)[B];
	};

	TSharedRef<SFitBox> Hurt = SNew(SFitBox);
	for (const ui::PlayerLine& P : O.injuries) Hurt->AddSlot().AutoHeight()[PlayerRow(P)];
	if (O.injuries.empty()) Hurt->AddSlot().AutoHeight()[Label("Nobody hurt.", 17, EWeight::Regular, Good)];

	// the locker room: happy / settled / unsettled
	const float Tot = static_cast<float>(FMath::Max(1, O.happy + O.settled + O.unsettled));
	TSharedRef<SHorizontalBox> Mood = SNew(SHorizontalBox);
	if (O.happy) Mood->AddSlot().FillWidth(O.happy / Tot)[SNew(SBorder).BorderImage(Rounded(Good, 3)).Padding(0)];
	if (O.settled) Mood->AddSlot().FillWidth(O.settled / Tot)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Raised).Padding(0)];
	if (O.unsettled) Mood->AddSlot().FillWidth(O.unsettled / Tot)[SNew(SBorder).BorderImage(Rounded(Warn, 3)).Padding(0)];
	TSharedRef<SFitBox> Room = SNew(SFitBox);
	Room->AddSlot().AutoHeight()[SNew(SBox).HeightOverride(12)[Mood]];
	Room->AddSlot().AutoHeight().Padding(0, 6, 0, 0)
		[Txt(std::to_string(O.happy) + " happy  ·  " + std::to_string(O.settled) + " settled  ·  " + std::to_string(O.unsettled) + " unsettled", 17, EWeight::Regular, Muted)];
	Room->AddSlot().AutoHeight().Padding(0, 8, 0, 2)[Caps("Most unsettled", Muted, 11)];
	for (const ui::PlayerLine& P : O.mostUnsettled) Room->AddSlot().AutoHeight()[PlayerRow(P)];

	// development: the young players with the most room
	TSharedRef<SFitBox> Dev = SNew(SFitBox);
	Dev->AddSlot().AutoHeight().Padding(0, 0, 0, 4)[Txt("Young players with the most room to grow", 17, EWeight::Regular, Muted)];
	for (std::size_t I = 0; I < O.development.size() && I < 4; ++I)
	{
		const ui::PlayerLine& P = O.development[I];
		Dev->AddSlot().AutoHeight()
		[
			SNew(SBox).HeightOverride(28)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[PlayerName(P)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0)[Label(">", 15, EWeight::Bold, Muted)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[RatingPill(P.potential)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)[SNew(SBox).WidthOverride(22)[Txt(std::to_string(P.age), 17, EWeight::Regular, Muted)]]
			]
		];
	}

	// the scheme (sample)
	TSharedRef<SFitBox> Scheme = SNew(SFitBox);
	for (const ui::SchemeLine& L : O.scheme)
		Scheme->AddSlot().AutoHeight()
		[
			SNew(SBox).HeightOverride(28)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(96)[Txt(L.side, 17, EWeight::Regular, Muted)]]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(L.scheme, 17, EWeight::Semi)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[RatingPill(L.fit, 38)]
			]
		];
	Scheme->AddSlot().AutoHeight().Padding(0, 6, 0, 0)[Wrapped(O.selfScout, 17, EWeight::Regular, Muted)];

	return Page(O.top, N, Rows({
		{0.54f, Cols({{0.38f, Panel("Depth chart: your starters", {"Depth chart  >", To(N, "Team", "Depth chart")}, Two(St[0], St[1]))},
					  {0.31f, Panel("Roster by position", {"Roster  >", To(N, "Team", "Roster")}, Two(Gr[0], Gr[1]))},
					  {0.31f, Panel("Injury report", {"Roster: injured  >", To(N, "Team", "Injuries")}, Hurt)}})},
		{0.46f, Cols({{1.f, Panel("Locker room", {"Locker room  >", nullptr}, Room)},
					  {1.f, Panel("Development", {"Scheme and development  >", nullptr}, Dev)},
					  {1.f, Panel("Scheme", {"Playbook and self-scout  >", nullptr}, Scheme)}})},
	}));
}

// ---------------------------------------------------------------- Staff: who's who, who handles what

TSharedRef<SWidget> Staff(const fmgmt::FrontView& V, const FootballHubs::Nav& N)
{
	const ui::StaffOverview& O = V.staff;

	TSharedRef<SFitBox> Key = SNew(SFitBox);
	Key->AddSlot().AutoHeight().Padding(0, 0, 0, 4)[Txt("Fit for the job, out of 99", 17, EWeight::Regular, Muted)];
	for (const ui::StaffLine& S : O.keyPeople)
		Key->AddSlot().AutoHeight()
		[
			RightRow(SNew(SHorizontalBox)
						 + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[RatingPill(S.fit)]
						 + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(S.name, 17, EWeight::Semi)],
				S.role, Text)
		];

	TSharedRef<SFitBox> Duty = SNew(SFitBox);
	for (const ui::DutyLine& D : O.duties) Duty->AddSlot().AutoHeight()[RightRow(Txt(D.duty), D.holders, D.you ? AccentSoft : Muted)];

	TSharedRef<SFitBox> Hire = SNew(SFitBox);
	for (std::size_t I = 0; I < O.hiring.size(); ++I)
		Hire->AddSlot().AutoHeight()
		[
			SNew(SBox).HeightOverride(26)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, I == 0 ? 10 : 0, 0)[I == 0 ? Dot(Good) : SNullWidget::NullWidget]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(O.hiring[I], 17, EWeight::Regular, I == 0 ? Text : Muted)]
			]
		];

	TSharedRef<SFitBox> Log = SNew(SFitBox);
	for (const ui::DatedLine& L : O.log)
		Log->AddSlot().AutoHeight().Padding(0, 0, 0, 6)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().Padding(0, 2, 0, 0)[SNew(SBox).WidthOverride(64)[Txt(L.date, 12, EWeight::Semi, Muted)]]
			+ SHorizontalBox::Slot().FillWidth(1.f)[Wrapped(L.text)]
		];
	if (O.log.empty()) Log->AddSlot().AutoHeight()[Label("Nothing yet.", 17, EWeight::Regular, Muted)];

	const float WA = 0.36f, WB = (1.f - WA) * 0.5f;
	return Page(O.top, N, Cols({
		{WA, Panel("Staff chart: key people", {"Staff chart  >", To(N, "Staff", "Staff chart")}, Key)},
		{WB, Rows({{0.58f, Panel("Who handles what", {"Delegation  >", To(N, "Staff", "Staff chart")}, Duty)},
				   {0.42f, Panel("Hiring", {"Hiring  >", nullptr}, Hire)}})},
		{WB, Panel("What your staff decided", {"People: the staff log  >", To(N, "Staff", "Staff log")}, Log)},
	}));
}

// ---------------------------------------------------------------- Scouting: the draft, the pros

TSharedRef<SWidget> Scouting(const fmgmt::FrontView& V, const FootballHubs::Nav& N)
{
	const ui::ScoutingOverview& O = V.scouting;

	TSharedRef<SFitBox> Board = SNew(SFitBox);
	Board->AddSlot().AutoHeight().Padding(0, 0, 0, 4)[Txt("Your scouts' order, by what they think he becomes", 17, EWeight::Regular, Muted)];
	int K = 0;
	for (const ui::PlayerLine& P : O.board)
	{
		++K;
		Board->AddSlot().AutoHeight()
		[
			SNew(SBox).HeightOverride(28)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(26)[Txt(std::to_string(K), 17, EWeight::Regular, Muted)]]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[GroupChip(P.group)]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot().AutoWidth()[Txt(P.name)]
					+ SHorizontalBox::Slot().FillWidth(1.f).Padding(8, 0, 0, 0)[Txt(P.right, 17, EWeight::Regular, Muted)]
				]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[RatingPill(P.potential)]
			]
		];
	}
	if (!K) Board->AddSlot().AutoHeight()[Label("The class isn't out yet.", 17, EWeight::Regular, Muted)];

	TSharedRef<SFitBox> Picks = SNew(SFitBox);
	for (const ui::PickLine& P : O.picks)
		Picks->AddSlot().AutoHeight()
		[
			RightRow(SNew(SHorizontalBox)
						 + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(82)[Txt(P.round, 17, EWeight::Semi)]]
						 + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(P.pick, 17, EWeight::Regular, Muted)],
				P.note, P.fromTrade ? AccentSoft : Muted)
		];
	if (O.picks.empty()) Picks->AddSlot().AutoHeight()[Label("No picks this year.", 17, EWeight::Regular, Muted)];

	TSharedRef<SFitBox> Assign = SNew(SFitBox);
	for (const ui::ShareRow& A : O.assignments) Assign->AddSlot().AutoHeight()[BarRow(A.label, A.share, ToneColour(A.tone), A.value, 110)];

	TSharedRef<SFitBox> Pro = SNew(SFitBox);
	Pro->AddSlot().AutoHeight().Padding(0, 0, 0, 4)[Txt("Deals ending this season, best first", 17, EWeight::Regular, Muted)];
	for (const ui::PlayerLine& P : O.upcomingFreeAgents) Pro->AddSlot().AutoHeight()[PlayerRow(P)];

	const float WA = 0.40f, WB = (1.f - WA) * 0.5f;
	return Page(O.top, N, Cols({
		{WA, Panel("Draft: your board", {"Draft  >", To(N, "Scouting", "Draft room")}, Board)},
		{WB, Rows({{0.55f, Panel("Your picks", {"Draft: picks and trades  >", To(N, "Scouting", "Draft room")}, Picks)},
				   {0.45f, Panel("Assignments", {"Draft: assignments  >", nullptr}, Assign)}})},
		{WB, Panel("Pro: upcoming free agents", {"Pro  >", nullptr}, Pro)},
	}));
}

// ---------------------------------------------------------------- Transactions: trades and free agents, the cap

TSharedRef<SWidget> Transactions(const fmgmt::FrontView& V, const FootballHubs::Nav& N)
{
	const ui::TransactionsOverview& O = V.transactions;

	TSharedRef<SFitBox> Tr = SNew(SFitBox);
	Tr->AddSlot().AutoHeight().Padding(0, 0, 0, 2)[Caps("Offers waiting", Muted, 11)];
	for (const ui::OfferLine& L : O.offers) Tr->AddSlot().AutoHeight()[RightRow(Txt(L.team), L.text)];
	if (O.offers.empty()) Tr->AddSlot().AutoHeight()[Label("None right now.", 17, EWeight::Regular, Muted)];
	Tr->AddSlot().AutoHeight().Padding(0, 10, 0, 2)[Caps("On your block", Muted, 11)];
	for (const ui::PlayerLine& P : O.block) Tr->AddSlot().AutoHeight()[PlayerRow(P)];
	if (O.block.empty()) Tr->AddSlot().AutoHeight()[Label("Nobody on it.", 17, EWeight::Regular, Muted)];
	Tr->AddSlot().AutoHeight().Padding(0, 10, 0, 2)[Caps("The finder's ideas: where you have depth to deal from", Muted, 11)];
	for (const ui::PlayerLine& P : O.ideas) Tr->AddSlot().AutoHeight()[PlayerRow(P)];

	TSharedRef<SFitBox> Fa = SNew(SFitBox);
	Fa->AddSlot().AutoHeight().Padding(0, 0, 0, 2)[Caps("For your weakest spots", Muted, 11)];
	for (const ui::PlayerLine& P : O.weakSpots) Fa->AddSlot().AutoHeight()[PlayerRow(P)];
	Fa->AddSlot().AutoHeight().Padding(0, 10, 0, 2)[Caps("Best still unsigned", Muted, 11)];
	for (const ui::PlayerLine& P : O.bestUnsigned) Fa->AddSlot().AutoHeight()[PlayerRow(P)];

	const ui::CapStrip& C = O.cap;
	TSharedRef<SWidget> Cap = SNew(SFootballTile).Title("Cap and contracts").Foot("Cap and contracts  >").OnOpen(To(N, "Transactions", "Expiring contracts"))
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 16, 0)[Label(C.usedText, 17)]
			+ SHorizontalBox::Slot().FillWidth(0.30f).VAlign(VAlign_Center)[Bar(C.used, ToneColour(C.barTone), 8)]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(20, 0, 0, 0)[Label(C.room, 17, EWeight::Regular, Muted)]
			+ SHorizontalBox::Slot().FillWidth(0.06f)[SNew(SSpacer)]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Label(C.ending, 17, EWeight::Regular, ToneColour(C.endingTone))]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(18, 0, 0, 0)[Label("·   " + C.nextRoom, 17, EWeight::Regular, Muted)]
			+ SHorizontalBox::Slot().FillWidth(0.3f)[SNew(SSpacer)]
		];

	return Page(O.top, N, SNew(SVerticalBox)
		+ SVerticalBox::Slot().FillHeight(1.f)
			[Cols({{1.f, Panel("Trades", {"Trades  >", To(N, "Transactions", "Trades")}, Tr)},
				   {1.f, Panel("Free agents and waivers", {"Free agents and waivers  >", To(N, "Transactions", "Free agency")}, Fa)}})]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, Gap, 0, 0)[SNew(SBox).HeightOverride(116)[Cap]]);
}

// ---------------------------------------------------------------- League: the race, the stats, the news

TSharedRef<SWidget> League(const fmgmt::FrontView& V, const FootballHubs::Nav& N)
{
	const ui::LeagueOverview& O = V.league;

	TSharedRef<SFitBox> Po = SNew(SFitBox);
	Po->AddSlot().AutoHeight().Padding(0, 0, 0, 4)[Txt(O.conference + ", if the season ended today", 17, EWeight::Regular, Muted)];
	bool bHunt = false;
	for (const ui::TeamRow& R : O.playoff)
	{
		if (R.inHunt && !bHunt)
		{
			bHunt = true;
			Po->AddSlot().AutoHeight().Padding(0, 6, 0, 4)[Line()];
			Po->AddSlot().AutoHeight().Padding(0, 0, 0, 2)[Caps("In the hunt", Muted, 11)];
		}
		Po->AddSlot().AutoHeight()
		[
			RightRow(SNew(SHorizontalBox)
						 + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(30)[Txt(R.note, 17, EWeight::Regular, AccentSoft)]]
						 + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(R.name, 17, R.mine ? EWeight::Semi : EWeight::Regular)],
				R.record, R.mine ? Text : Muted, 26)
		];
	}

	TSharedRef<SFitBox> Pw = SNew(SFitBox);
	for (const ui::TeamRow& R : O.power)
		Pw->AddSlot().AutoHeight()
		[
			RightRow(SNew(SHorizontalBox)
						 + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(32)[Txt(std::to_string(R.rank), 17, EWeight::Regular, Muted)]]
						 + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Txt(R.name, 17, R.mine ? EWeight::Semi : EWeight::Regular)],
				R.record + "  " + R.note, Muted, 26)
		];

	TSharedRef<SFitBox> Off = SNew(SFitBox);
	for (const ui::BarRow& B : O.offences) Off->AddSlot().AutoHeight()[BarRow(B.label, B.share, B.mine ? Accent : Muted, B.value, 50)];

	TSharedRef<SFitBox> News = SNew(SFitBox);
	for (const ui::DatedLine& L : O.news)
		News->AddSlot().AutoHeight().Padding(0, 0, 0, 6)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().Padding(0, 2, 0, 0)[SNew(SBox).WidthOverride(64)[Txt(L.date, 12, EWeight::Semi, Muted)]]
			+ SHorizontalBox::Slot().FillWidth(1.f)[Wrapped(L.text)]
		];
	if (O.news.empty()) News->AddSlot().AutoHeight()[Label("Quiet week.", 17, EWeight::Regular, Muted)];

	TSharedRef<SFitBox> Rum = SNew(SFitBox);
	for (const ui::DatedLine& L : O.rumours)
		Rum->AddSlot().AutoHeight().Padding(0, 0, 0, 6)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Top).Padding(0, 0, 8, 0)[Chip(L.date, Raised, Muted, 76, 11)]
			+ SHorizontalBox::Slot().FillWidth(1.f)[Wrapped(L.text)]
		];
	if (O.rumours.empty()) Rum->AddSlot().AutoHeight()[Label("Nothing heard.", 17, EWeight::Regular, Muted)];

	return Page(O.top, N, Cols({
		{0.30f, Panel("Playoff picture", {"Standings  >", To(N, "League", "Standings")}, Po)},
		{0.26f, Rows({{0.55f, Panel("Power rankings", {"Standings: power  >", To(N, "League", "Standings")}, Pw)},
					  {0.45f, Panel("Stats: best offences", {"Stats  >", To(N, "League", "Stats")}, Off)}})},
		{0.44f, Rows({{0.55f, Panel("News", {"News  >", To(N, "League", "News")}, News)},
					  {0.45f, Panel("Rumours", {"News: rumours  >", To(N, "League", "News")}, Rum)}})},
	}));
}

// ---------------------------------------------------------------- Business (sample throughout)

TSharedRef<SWidget> Business(const fmgmt::FrontView& V, const FootballHubs::Nav& N)
{
	const ui::BusinessOverview& O = V.business;

	TSharedRef<SFitBox> Own = SNew(SFitBox);
	Own->AddSlot().AutoHeight().Padding(0, 0, 0, 8)[Wrapped(O.ownerLine, 17, EWeight::Regular, Muted)];
	for (const ui::GoalLine& G : O.goals)
		Own->AddSlot().AutoHeight().Padding(0, 0, 0, 8)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()[RightRow(Txt(G.goal, 17, EWeight::Semi), G.state, ToneColour(G.tone), 26)]
			+ SVerticalBox::Slot().AutoHeight()[Bar(G.progress, ToneColour(G.tone), 6)]
		];
	Own->AddSlot().AutoHeight().Padding(0, 6, 0, 2)[Caps("The vision", Muted, 11)];
	Own->AddSlot().AutoHeight()[Wrapped(O.vision)];

	TSharedRef<SFitBox> Fin = SNew(SFitBox);
	for (const ui::ShareRow& R : O.finances) Fin->AddSlot().AutoHeight()[BarRow(R.label, R.share, ToneColour(R.tone), R.value, 110)];
	Fin->AddSlot().AutoHeight().Padding(0, 6, 0, 0)[Wrapped(O.budget, 17, EWeight::Regular, Muted)];

	TSharedRef<SFitBox> Spon = SNew(SFitBox);
	for (std::size_t I = 0; I < O.sponsor.size(); ++I)
		Spon->AddSlot().AutoHeight().Padding(0, 0, 0, 4)[I == 0 ? Wrapped(O.sponsor[I], 17, EWeight::Semi) : Wrapped(O.sponsor[I], 17, EWeight::Regular, Muted)];

	TSharedRef<SVerticalBox> FanText = SNew(SVerticalBox);
	for (const std::string& L : O.fans) FanText->AddSlot().AutoHeight().Padding(0, 0, 0, 2)[Txt(L)];
	FanText->AddSlot().AutoHeight().Padding(0, 4, 0, 0)[Wrapped(O.fansQuote, 17, EWeight::Regular, Muted)];
	TSharedRef<SWidget> Fans = SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 14, 0)[SNew(SRing).Value(O.fanConfidence).Colour(Warn).Label("Confidence")]
		+ SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 8, 0, 0)[FanText];

	TSharedRef<SFitBox> Fac = SNew(SFitBox);
	for (const ui::ShareRow& R : O.facilities) Fac->AddSlot().AutoHeight()[BarRow(R.label, R.share, ToneColour(R.tone), R.value, 110)];
	Fac->AddSlot().AutoHeight().Padding(0, 4, 0, 0)[Wrapped(O.building, 17, EWeight::Regular, Muted)];

	return Page(O.top, N, Cols({
		{1.f, Panel("Owner: this season's goals", {"Owner  >", nullptr}, Own)},
		{1.f, Rows({{0.55f, Panel("Finances", {"Finances  >", nullptr}, Fin)}, {0.45f, Panel("Sponsor", {"Finances: sponsor  >", nullptr}, Spon)}})},
		{1.f, Rows({{0.55f, Panel("Fans", {"Fans and facilities  >", nullptr}, Fans)},
					{0.45f, Panel("Facilities", {"Fans and facilities: facilities  >", nullptr}, Fac)}})},
	}));
}
} // namespace

TSharedRef<SWidget> FootballHubs::Build(const std::string& Section, const fmgmt::FrontView& V, const Nav& N)
{
	if (Section == "Team") return Team(V, N);
	if (Section == "Staff") return Staff(V, N);
	if (Section == "Scouting") return Scouting(V, N);
	if (Section == "Transactions") return Transactions(V, N);
	if (Section == "League") return League(V, N);
	if (Section == "Business") return Business(V, N);
	return Home(V, N);
}
