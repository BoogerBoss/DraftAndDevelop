#include "FootballPages.h"

#include "Engine/Texture2D.h"
#include "Rendering/DrawElements.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/Layout/SWrapBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SLeafWidget.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#include "FootballFrontDirector.h"
#include "FootballUIStyle.h"
#include "footballmgmt/logo.h"

using namespace FootballUI;
namespace ui = fmgmt::ui;

namespace
{
FLinearColor SpanColour(const ui::Span& S) { return S.tone == ui::Tone::Plain ? Text : ToneColour(S.tone); }

// ---------------------------------------------------------------- buttons

const FButtonStyle* PageButtonStyle()
{
	static FButtonStyle S = [] {
		FButtonStyle B = *PlainButton();
		return B;
	}();
	return &S;
}

TSharedRef<SWidget> PageButton(const ui::Button& B, const FootballPages::Ctx& C, float Px = 14)
{
	// a value shown between steppers (no action): a plain chip
	if (B.action.empty())
		return SNew(SBox).HeightOverride(30).VAlign(VAlign_Center)
			[
				SNew(SBorder).BorderImage(Rounded(B.on ? Mix(Tile, AccentDeep, 0.55f) : Raised, 6)).Padding(FMargin(10, 4)).VAlign(VAlign_Center)
				[
					Label(B.label, Px, EWeight::Semi, B.on ? AccentSoft : Text)
				]
			];
	const FLinearColor Fill = B.primary ? Accent : B.on ? AccentDeep : Raised;
	const FLinearColor EdgeC = B.on ? Alpha(Accent, 0.9f) : Alpha(Edge, 1.f);
	const FLinearColor Ink = !B.enabled ? Alpha(Muted, 0.5f) : B.primary ? OnAccent : B.on ? FLinearColor::White : Text;
	const std::string Action = B.action;
	auto Act = C.Act;
	TSharedRef<SButton> W = SNew(SButton).ButtonStyle(PageButtonStyle()).IsEnabled(B.enabled).Cursor(EMouseCursor::Hand).ContentPadding(0)
		.OnClicked_Lambda([Act, Action]() { if (Act) Act(Action); return FReply::Handled(); })
		[
			SNew(SBox).HeightOverride(30).VAlign(VAlign_Center)
			[
				SNew(SBorder).BorderImage(Rounded(B.enabled ? Fill : Alpha(Raised, 0.5f), 6, EdgeC, 1)).Padding(FMargin(10, 4)).VAlign(VAlign_Center)
				[
					Label(B.label, Px, B.on || B.primary ? EWeight::Semi : EWeight::Regular, Ink)
				]
			]
		];
	if (C.Focusables && B.enabled) C.Focusables->push_back({Action, W});
	return W;
}

TSharedRef<SWidget> ButtonRow(const std::vector<ui::Button>& Bs, const FootballPages::Ctx& C)
{
	TSharedRef<SWrapBox> Row = SNew(SWrapBox).UseAllottedSize(true).InnerSlotPadding(FVector2D(6, 6));
	for (const auto& B : Bs) Row->AddSlot()[PageButton(B, C)];
	return Row;
}

// ---------------------------------------------------------------- text

TSharedRef<SWidget> Lines(const std::vector<ui::Span>& L, float Px = 15)
{
	TSharedRef<SVerticalBox> Box = SNew(SVerticalBox);
	for (const auto& S : L)
		Box->AddSlot().AutoHeight().Padding(0, 2)[Label(S.text, Px, S.bold ? EWeight::Semi : EWeight::Regular, SpanColour(S), true)];
	return Box;
}

// ---------------------------------------------------------------- tables

TSharedRef<SWidget> CellWidget(const ui::Cell& Cl, const FootballPages::Ctx& C, bool bGrid, float LogoPx = 22)
{
	TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox);
	if (!Cl.logo.empty()) Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[FootballPages::Logo(Cl.logo, LogoPx)]; // M7
	if (!Cl.group.empty()) Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 6, 0)[GroupChip(Cl.group)];
	if (Cl.rating > 0) Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[RatingPill(Cl.rating)];
	if (!Cl.lines.empty() || Cl.bar >= 0)
	{
		TSharedRef<SVerticalBox> Txt = SNew(SVerticalBox);
		for (std::size_t i = 0; i < Cl.lines.size(); ++i)
		{
			const auto& S = Cl.lines[i];
			FLinearColor Col = SpanColour(S);
			if (Cl.dim) Col = Alpha(Col, 0.55f);
			Txt->AddSlot().AutoHeight().Padding(0, i ? 2 : 0, 0, 0)[Label(S.text, bGrid && i ? 12 : 14, S.bold ? EWeight::Semi : EWeight::Regular, Col, true)];
		}
		if (Cl.bar >= 0)
			Txt->AddSlot().AutoHeight().Padding(0, 3, 0, 0)
			[
				SNew(SBox).HeightOverride(6)
				[
					SNew(SOverlay)
					+ SOverlay::Slot()[SNew(SBorder).BorderImage(Rounded(Raised, 3))]
					+ SOverlay::Slot().HAlign(HAlign_Left)
					[
						SNew(SBox).WidthOverride(150.f * static_cast<float>(FMath::Clamp(Cl.bar, 0.0, 1.0)))[SNew(SBorder).BorderImage(Rounded(ToneColour(Cl.barTone), 3))]
					]
				]
			];
		Row->AddSlot().FillWidth(1.f).VAlign(bGrid ? VAlign_Top : VAlign_Center)[Txt];
	}
	if (!Cl.buttons.empty())
	{
		if (Cl.lines.empty())
		{
			// buttons alone: they wrap within the column
			TSharedRef<SWrapBox> Bs = SNew(SWrapBox).UseAllottedSize(true).InnerSlotPadding(FVector2D(4, 4));
			for (const auto& B : Cl.buttons) Bs->AddSlot()[PageButton(B, C, 13)];
			Row->AddSlot().FillWidth(1.f).VAlign(VAlign_Center)[Bs];
		}
		else
		{
			// beside text: one row at their own width (a wrap box given no width would stack them)
			TSharedRef<SHorizontalBox> Bs = SNew(SHorizontalBox);
			for (std::size_t i = 0; i < Cl.buttons.size(); ++i) Bs->AddSlot().AutoWidth().Padding(i ? 4 : 0, 0, 0, 0)[PageButton(Cl.buttons[i], C, 13)];
			Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)[Bs];
		}
	}
	if (Cl.action.empty()) return Row;
	const std::string Action = Cl.action;
	auto Act = C.Act;
	TSharedRef<SButton> W = SNew(SButton).ButtonStyle(RowButton()).Cursor(EMouseCursor::Hand).ContentPadding(FMargin(4, 2))
		.OnClicked_Lambda([Act, Action]() { if (Act) Act(Action); return FReply::Handled(); })[Row];
	if (C.Focusables) C.Focusables->push_back({Action, W});
	return W;
}

TSharedRef<SWidget> Sized(const ui::Column& Col, TSharedRef<SWidget> W)
{
	return SNew(SBox).WidthOverride(Col.width).HAlign(Col.right ? HAlign_Right : HAlign_Fill)[W];
}

void AddCol(TSharedRef<SHorizontalBox> Row, const ui::Column& Col, TSharedRef<SWidget> W, float Gap)
{
	if (Col.width > 0) Row->AddSlot().AutoWidth().Padding(0, 0, Gap, 0)[Sized(Col, W)];
	else Row->AddSlot().FillWidth(1.f).Padding(0, 0, Gap, 0)[W];
}

TSharedRef<SWidget> Table(const ui::Block& B, const FootballPages::Ctx& C)
{
	const bool Grid = B.rowHeight >= 60; // the calendar: a grid of day boxes
	TSharedRef<SVerticalBox> Box = SNew(SVerticalBox);
	const float Gap = Grid ? 4 : 12;
	if (B.header)
	{
		TSharedRef<SHorizontalBox> H = SNew(SHorizontalBox);
		for (const auto& Col : B.cols)
			AddCol(H, Col, SNew(SBox).HAlign(Col.right ? HAlign_Right : HAlign_Left)[Caps(Col.title, Muted, 11)], Gap);
		Box->AddSlot().AutoHeight().Padding(0, 0, 0, 6)[H];
	}
	if (B.rows.empty() && !B.empty.empty()) Box->AddSlot().AutoHeight().Padding(0, 4)[Label(B.empty, 14, EWeight::Regular, Muted)];
	for (std::size_t r = 0; r < B.rows.size(); ++r)
	{
		const auto& Rw = B.rows[r];
		bool Mark = false;
		TSharedRef<SHorizontalBox> H = SNew(SHorizontalBox);
		for (std::size_t k = 0; k < B.cols.size() && k < Rw.size(); ++k)
		{
			const ui::Cell& Cl = Rw[k];
			TSharedRef<SWidget> W = CellWidget(Cl, C, Grid, B.rowHeight >= 36 && !Grid ? 36.f : 22.f);
			if (Grid)
				W = SNew(SBox).MinDesiredHeight(B.rowHeight)
					[
						SNew(SBorder).BorderImage(Rounded(Cl.mark ? Mix(Tile, AccentDeep, 0.6f) : Cl.dim ? Mix(Ground, Tile, 0.5f) : Raised, 5, Cl.mark ? Alpha(Accent, 0.8f) : FLinearColor::Transparent, Cl.mark ? 1.5f : 0))
						.Padding(6)[W]
					];
			else if (Cl.mark)
				Mark = true;
			AddCol(H, B.cols[k], W, Gap);
		}
		if (Grid)
		{
			Box->AddSlot().AutoHeight().Padding(0, 0, 0, 4)[H];
			continue;
		}
		Box->AddSlot().AutoHeight()
		[
			SNew(SBorder).BorderImage(Mark ? Rounded(Alpha(Accent, 0.12f), 4) : Rounded(FLinearColor::Transparent, 0)).Padding(FMargin(4, 5))
			[
				SNew(SBox).MinDesiredHeight(FMath::Max(24.f, B.rowHeight))[H]
			]
		];
		if (r + 1 < B.rows.size())
			Box->AddSlot().AutoHeight()[SNew(SBox).HeightOverride(1)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Alpha(Edge, 0.6f))]];
	}
	return Box;
}

// ---------------------------------------------------------------- the chart (win probability)

class SPageChart : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SPageChart) {}
		SLATE_ARGUMENT(ui::Chart, Chart)
	SLATE_END_ARGS()

	void Construct(const FArguments& A) { C = A._Chart; }
	virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(400, C.height); }
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& G, const FSlateRect& Cull, FSlateWindowElementList& Out, int32 Layer, const FWidgetStyle& Style, bool bEnabled) const override
	{
		const FVector2D Sz = G.GetLocalSize();
		const FSlateBrush* Bg = Rounded(Mix(Ground, Tile, 0.5f), 4);
		FSlateDrawElement::MakeBox(Out, Layer, G.ToPaintGeometry(), Bg, ESlateDrawEffect::None, Bg->TintColor.GetSpecifiedColor());
		const float X0 = 40, X1 = Sz.X - 10, Top = 10, Bot = Sz.Y - 10;
		const std::size_t N = C.ys.size();
		auto X = [&](std::size_t i) { return X0 + (X1 - X0) * (N > 1 ? static_cast<float>(i) / static_cast<float>(N - 1) : 0.f); };
		auto Y = [&](double P) { return Top + (Bot - Top) * static_cast<float>(1.0 - P); };
		auto Line = [&](FVector2D A, FVector2D B, const FLinearColor& Col, float W, int32 L) {
			TArray<FVector2D> Pts{A, B};
			FSlateDrawElement::MakeLines(Out, L, G.ToPaintGeometry(), Pts, ESlateDrawEffect::None, Col, true, W);
		};
		const FSlateFontInfo Small = Font(12);
		auto TextAt = [&](FVector2D At, const std::string& S, const FLinearColor& Col, int32 L) {
			FSlateDrawElement::MakeText(Out, L, G.ToPaintGeometry(FVector2f(200, 20), FSlateLayoutTransform(FVector2f(At))), F(S), Small, ESlateDrawEffect::None, Col);
		};
		for (double T : {0.25, 0.5, 0.75}) Line({X0, Y(T)}, {X1, Y(T)}, T == 0.5 ? Alpha(Muted, 0.7f) : Alpha(Edge, 1.f), 1, Layer + 1);
		if (C.axis.size() == 3)
		{
			TextAt({6, Y(1) - 2}, C.axis[0], Muted, Layer + 1);
			TextAt({12, Y(0.5) - 8}, C.axis[1], Muted, Layer + 1);
			TextAt({18, Y(0) - 14}, C.axis[2], Muted, Layer + 1);
		}
		for (const auto& M : C.marks)
		{
			const float Mx = X(static_cast<std::size_t>(M.first));
			Line({Mx, Top - 6}, {Mx, Bot + 6}, Alpha(Edge, 1.f), 1, Layer + 1);
			TextAt({Mx + 4, Top - 6}, M.second, Muted, Layer + 1);
		}
		for (std::size_t i = 1; i < N; ++i)
			Line({X(i - 1), Y(C.ys[i - 1])}, {X(i), Y(C.ys[i])}, C.ys[i] >= 0.5 ? Accent : Bad, 2, Layer + 2);
		const FSlateBrush* Dot = Rounded(Warn, 8);
		for (const auto& P : C.points)
		{
			if (P.first < 0 || static_cast<std::size_t>(P.first) >= N) continue;
			const FVector2D At(X(static_cast<std::size_t>(P.first)), Y(C.ys[static_cast<std::size_t>(P.first)]));
			FSlateDrawElement::MakeBox(Out, Layer + 3, G.ToPaintGeometry(FVector2f(16, 16), FSlateLayoutTransform(FVector2f(At - FVector2D(8, 8)))), Dot, ESlateDrawEffect::None,
				Dot->TintColor.GetSpecifiedColor());
			TextAt(At - FVector2D(P.second.size() > 1 ? 7 : 4, 8), P.second, Ground, Layer + 4);
		}
		return Layer + 4;
	}

private:
	ui::Chart C;
};

// ---------------------------------------------------------------- blocks and panels

TSharedRef<SWidget> BlockWidget(const ui::Block& B, const FootballPages::Ctx& C)
{
	switch (B.kind)
	{
	case ui::Block::Kind::Text: return Lines(B.text);
	case ui::Block::Kind::Buttons: return ButtonRow(B.buttons, C);
	case ui::Block::Kind::Table: return Table(B, C);
	case ui::Block::Kind::Chart:
		return SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 6)[Lines(B.text, 13)]
			+ SVerticalBox::Slot().AutoHeight()[SNew(SPageChart).Chart(B.chart)];
	case ui::Block::Kind::Input:
	{
		// M7: a text box; a button whose action ends in '=' or a tab gets the typed text appended
		TSharedRef<SEditableTextBox> Box = SNew(SEditableTextBox).Text(FText::FromString(UTF8_TO_TCHAR(B.input.c_str()))).Font(Font(14, EWeight::Regular));
		TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox) + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SBox).WidthOverride(380).HeightOverride(32)[Box]];
		for (const auto& Bt : B.buttons)
		{
			FootballPages::Ctx C2 = C;
			if (!Bt.action.empty() && (Bt.action.back() == '=' || Bt.action.back() == '\t'))
			{
				const std::string A = Bt.action;
				const TWeakPtr<SEditableTextBox> Weak = Box;
				auto Act = C.Act;
				C2.Act = [Act, Weak, A](const std::string&) {
					std::string Typed;
					if (const TSharedPtr<SEditableTextBox> P = Weak.Pin()) Typed = TCHAR_TO_UTF8(*P->GetText().ToString());
					if (Act) Act(A + Typed);
				};
			}
			Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)[PageButton(Bt, C2)];
		}
		return SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, B.text.empty() ? 0 : 6)[Lines(B.text, 13)]
			+ SVerticalBox::Slot().AutoHeight()[Row];
	}
	case ui::Block::Kind::Kpis:
	{
		TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox);
		for (const auto& K : B.kpis)
			Row->AddSlot().FillWidth(1.f)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()[Caps(K.label, Muted, 11)]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)[Label(K.value, 22, EWeight::Bold, K.tone == ui::Tone::Plain ? Text : ToneColour(K.tone))]
				+ SVerticalBox::Slot().AutoHeight()[Label(K.note, 12, EWeight::Regular, Muted)]
			];
		return Row;
	}
	}
	return SNew(SSpacer);
}

// A lane: its blocks in panels. A titled block starts a panel; untitled ones join the open panel (tables and charts
// open an untitled one when none is open; text and buttons stand bare).
TSharedRef<SWidget> Lane(const ui::Page& P, int LaneId, const FootballPages::Ctx& C)
{
	TSharedRef<SVerticalBox> Out = SNew(SVerticalBox);
	TSharedPtr<SVerticalBox> Open;
	std::string OpenTitle;
	auto Close = [&]() {
		if (!Open.IsValid()) return;
		Out->AddSlot().AutoHeight().Padding(0, 0, 0, 12)[SNew(SFootballTile).Title(OpenTitle)[Open.ToSharedRef()]];
		Open.Reset();
	};
	for (const auto& B : P.blocks)
	{
		if (B.lane != LaneId) continue;
		const bool Boxed = B.kind == ui::Block::Kind::Table || B.kind == ui::Block::Kind::Chart || B.kind == ui::Block::Kind::Kpis;
		if (!B.title.empty() || (Boxed && !Open.IsValid()))
		{
			Close();
			Open = SNew(SVerticalBox);
			OpenTitle = B.title;
		}
		if (Open.IsValid()) Open->AddSlot().AutoHeight().Padding(0, Open->NumSlots() ? 10 : 0, 0, 0)[BlockWidget(B, C)];
		else Out->AddSlot().AutoHeight().Padding(0, 0, 0, 10)[BlockWidget(B, C)];
	}
	Close();
	return Out;
}
} // namespace

TSharedRef<SWidget> FootballPages::Popup(const fmgmt::ui::Popup& U, const Ctx& C)
{
	const FLinearColor EdgeTone = U.wall ? Bad : Accent;
	const std::string Head = U.kind == "hint" ? "First-season guidance" // M7: a hint, never a wall
		: U.wall ? "Your staff would act  \xc2\xb7  Continue holds until it's settled" : "Your staff would act";
	TSharedRef<SVerticalBox> Card = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 4)[Label(Head, 12, EWeight::Semi, EdgeTone)]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)[Label(U.title, 18, EWeight::Semi, Text, true)]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 14)[Lines(U.lines, 14)]
		+ SVerticalBox::Slot().AutoHeight()[ButtonRow(U.buttons, C)];
	if (U.more > 0) Card->AddSlot().AutoHeight().Padding(0, 10, 0, 0)[Label(std::to_string(U.more) + " more waiting after this one", 12, EWeight::Regular, Muted)];
	return SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(FLinearColor(0.f, 0.f, 0.f, 0.6f)).HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(760)
			[
				SNew(SBorder).BorderImage(Rounded(Tile, 8, EdgeTone, 2)).Padding(FMargin(24, 20))[Card]
			]
		];
}

const FSlateBrush* FootballPages::LogoBrush(const std::string& Key, int Px)
{
	// one texture per logo and size, kept for the run (rooted: a few dozen small squares)
	static TMap<FString, TSharedPtr<FSlateBrush>> Cache;
	if (Key.empty() || Px <= 0) return nullptr;
	const FString K = UTF8_TO_TCHAR((Key + "@" + std::to_string(Px)).c_str());
	if (const TSharedPtr<FSlateBrush>* Found = Cache.Find(K)) return Found->Get();
	TSharedPtr<FSlateBrush> Brush;
	const fmgmt::LogoImage Img = fmgmt::logo_image(AFootballFrontDirector::DataDir(), Key, Px);
	if (!Img.rgba.empty())
		if (UTexture2D* Tex = UTexture2D::CreateTransient(Img.size, Img.size, PF_R8G8B8A8))
		{
			Tex->SRGB = true;
			Tex->Filter = TF_Bilinear;
			void* Mip = Tex->GetPlatformData()->Mips[0].BulkData.Lock(LOCK_READ_WRITE);
			FMemory::Memcpy(Mip, Img.rgba.data(), Img.rgba.size());
			Tex->GetPlatformData()->Mips[0].BulkData.Unlock();
			Tex->UpdateResource();
			Tex->AddToRoot();
			Brush = MakeShared<FSlateBrush>();
			Brush->SetResourceObject(Tex);
			Brush->ImageSize = FVector2D(Px, Px);
			Brush->DrawAs = ESlateBrushDrawType::Image;
		}
	Cache.Add(K, Brush);
	return Brush.Get();
}

TSharedRef<SWidget> FootballPages::Logo(const std::string& Key, float Px)
{
	const FSlateBrush* B = LogoBrush(Key, FMath::RoundToInt(Px * 2)); // twice the size: a sharp edge when scaled down
	return SNew(SBox).WidthOverride(Px).HeightOverride(Px)[B ? StaticCastSharedRef<SWidget>(SNew(SImage).Image(B)) : StaticCastSharedRef<SWidget>(SNew(SSpacer))];
}

TSharedRef<SWidget> FootballPages::Build(const fmgmt::ui::Page& P, const Ctx& C)
{
	TSharedRef<SVerticalBox> Body = SNew(SVerticalBox);
	// the stop on top: an accent (or red, a major event) edge, its line and what it means
	if (!P.banner.empty())
		Body->AddSlot().AutoHeight().Padding(0, 0, 0, 12)
		[
			SNew(SBorder).BorderImage(Rounded(P.bannerTone == ui::Tone::Bad ? Mix(Tile, Bad, 0.18f) : Tile, 6, Edge, 1)).Padding(0)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(4)[SNew(SBorder).BorderImage(Rounded(ToneColour(P.bannerTone), 2))]]
				+ SHorizontalBox::Slot().FillWidth(1.f).Padding(FMargin(16, 8))
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()[Label(P.banner, 15, EWeight::Semi, AccentSoft)]
					+ SVerticalBox::Slot().AutoHeight()[Lines(P.bannerText, 13)]
				]
			]
		];
	if (P.side > 0)
		Body->AddSlot().AutoHeight()
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1.f - P.side).Padding(0, 0, 12, 0)[Lane(P, 0, C)]
			+ SHorizontalBox::Slot().FillWidth(P.side)[Lane(P, 1, C)]
		];
	else
		Body->AddSlot().AutoHeight()[Lane(P, 0, C)];

	float* Keep = C.Scroll;
	TSharedRef<SScrollBox> Scroll = SNew(SScrollBox).ScrollBarThickness(FVector2D(6, 6))
		.OnUserScrolled_Lambda([Keep](float Off) { if (Keep) *Keep = Off; })
		+ SScrollBox::Slot().Padding(0, 0, 10, 0)[Body];
	if (Keep && *Keep > 0) Scroll->SetScrollOffset(*Keep);
	return Scroll;
}
