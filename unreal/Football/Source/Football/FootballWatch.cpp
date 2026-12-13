#include "FootballWatch.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cmath>
#include <string>

#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

#include "FootballUIStyle.h"

using namespace FootballUI;

namespace
{
std::string ClockText(int Quarter, double Clock)
{
	const int S = std::max(0, int(std::ceil(Clock)));
	char Buf[32];
	std::snprintf(Buf, sizeof Buf, "%s %d:%02d", Quarter >= 5 ? "OT" : ("Q" + std::to_string(Quarter)).c_str(), S / 60, S % 60);
	return Buf;
}

TSharedRef<SWidget> Panel(const std::string& Title, TSharedRef<SWidget> Content)
{
	return SNew(SBorder).BorderImage(Rounded(Tile, 6, Edge, 1)).Padding(FMargin(16, 12))
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)[Caps(Title, Accent, 12)]
			+ SVerticalBox::Slot().FillHeight(1.f)[Content]
		];
}

TSharedRef<SWidget> Btn(const std::string& S, bool bFilled, std::function<void()> Fn, float W = 200)
{
	return SNew(SBox).WidthOverride(W).HeightOverride(40)
		[
			SNew(SButton).ButtonStyle(PlainButton()).Cursor(EMouseCursor::Hand).HAlign(HAlign_Center).VAlign(VAlign_Center)
				.OnClicked_Lambda([Fn]() { Fn(); return FReply::Handled(); })
				[
					SNew(SBorder).BorderImage(Rounded(bFilled ? Accent : Raised, 8, bFilled ? Accent : Edge, 1)).Padding(FMargin(16, 8)).HAlign(HAlign_Center)
						[Label(S, 16, EWeight::Semi, bFilled ? OnAccent : Text)]
				]
		];
}
} // namespace

void SFootballWatch::Construct(const FArguments& InArgs)
{
	R = InArgs._Replay;
	OnDone = InArgs._OnDone;
	ChildSlot[SAssignNew(Root, SBox)];
	Shown = (R && !R->plays.empty()) ? 0 : -1;
	LinesShown = 0;
	Rebuild();
}

double SFootballWatch::PlaySeconds(int Play) const
{
	if (!R || Play < 0 || Play >= int(R->plays.size())) return 2.5;
	const auto& P = R->plays[size_t(Play)];
	return FMath::Clamp(1.5 * double(P.boothEnd - P.boothFirst), 2.5, 10.0);
}

bool SFootballWatch::IsOver() const
{
	return !R || R->plays.empty() || (Shown >= int(R->plays.size()) - 1 && LinesShown >= int(R->lines.size()));
}

void SFootballWatch::SkipToEnd()
{
	if (!R) return;
	Shown = int(R->plays.size()) - 1;
	LinesShown = int(R->lines.size());
	PlayT = 0;
	bDirty = true;
}

void SFootballWatch::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
	// M8, for the automated checks: -FootballWatchEnd skips a watched game to its final (the scoring summary)
	static const bool bCheckEnd = FParse::Param(FCommandLine::Get(), TEXT("FootballWatchEnd"));
	if (bCheckEnd && R && !R->plays.empty() && !IsOver()) SkipToEnd();
	if (!R || R->plays.empty() || IsOver())
	{
		if (bDirty) Rebuild();
		return;
	}
	PlayT += double(InDeltaTime) * Speed;
	const int Last = int(R->plays.size()) - 1;
	while (Shown < Last && PlayT >= PlaySeconds(Shown))
	{
		PlayT -= PlaySeconds(Shown);
		LinesShown = std::max(LinesShown, R->plays[size_t(Shown)].boothEnd); // the rest of the last play's lines
		++Shown;
		bDirty = true;
	}
	if (Revealed != Shown && PlayT >= PlaySeconds(Shown) * 0.5)
	{
		Revealed = Shown; // its result and the score land
		bDirty = true;
	}
	// this play's booth lines, spread over its time
	const auto& P = R->plays[size_t(Shown)];
	const int N = P.boothEnd - P.boothFirst;
	int Due = P.boothFirst;
	if (N > 0) Due = P.boothFirst + std::min(N, int(PlayT / (PlaySeconds(Shown) / N)) + 1);
	if (Shown == Last && PlayT >= PlaySeconds(Shown)) Due = int(R->lines.size()); // the sign-off
	if (Due > LinesShown)
	{
		LinesShown = Due;
		bDirty = true;
	}
	if (bDirty) Rebuild();
}

bool SFootballWatch::HandleKey(const FKey& Key)
{
	if (Key == EKeys::One) Speed = 1;
	else if (Key == EKeys::Two) Speed = 2;
	else if (Key == EKeys::Three) Speed = 4;
	else if (Key == EKeys::Four) Speed = 16;
	else if (Key == EKeys::S || Key == EKeys::Gamepad_FaceButton_Top) SkipToEnd();
	else if ((Key == EKeys::Escape || Key == EKeys::Enter || Key == EKeys::Gamepad_FaceButton_Right) && OnDone) OnDone();
	else return false;
	bDirty = true;
	return true;
}

TSharedRef<SWidget> SFootballWatch::BuildScoreboard()
{
	const bool bOver = IsOver();
	std::array<int, 2> Score{};
	std::string When, Situation;
	if (Shown >= 0)
	{
		const auto& P = R->plays[size_t(Shown)];
		Score = Shown > 0 ? R->plays[size_t(Shown - 1)].score : std::array<int, 2>{};
		if (bOver || PlayT >= PlaySeconds(Shown) * 0.5) Score = P.score; // the result lands half way through its time
		When = bOver ? "FINAL" : ClockText(P.quarter, P.clock);
		Situation = bOver ? "" : R->abbr[size_t(P.offense)] + " ball  ·  " + P.situation;
	}
	auto Side = [&](int I, bool bRight) -> TSharedRef<SWidget>
	{
		const FLinearColor C = I == R->you ? Accent : Text;
		TSharedRef<SVerticalBox> B = SNew(SVerticalBox);
		B->AddSlot().AutoHeight().HAlign(bRight ? HAlign_Right : HAlign_Left)[Label(R->abbr[size_t(I)], 40, EWeight::Bold, C)];
		B->AddSlot().AutoHeight().HAlign(bRight ? HAlign_Right : HAlign_Left)[Label(R->team[size_t(I)], 14, EWeight::Regular, Muted)];
		return B;
	};
	auto Num = [&](int I) { return Label(std::to_string(Score[size_t(I)]), 48, EWeight::Bold, Text); };
	return SNew(SBorder).BorderImage(Rounded(Tile, 6, Edge, 1)).Padding(FMargin(28, 14))
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Side(1, false)]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(20, 0)[Num(1)]
			+ SHorizontalBox::Slot().FillWidth(1.2f).VAlign(VAlign_Center).HAlign(HAlign_Center)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[Caps(R->title, Muted, 11)]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 6)[Label(When, 26, EWeight::Bold, bOver ? Accent : Text)]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[Label(Situation, 14, EWeight::Regular, Muted)]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 4, 0, 0)[Label(R->line, 12, EWeight::Regular, Muted)]
				]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(20, 0)[Num(0)]
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Side(0, true)]
		];
}

TSharedRef<SWidget> SFootballWatch::BuildPlays()
{
	TSharedRef<SVerticalBox> B = SNew(SVerticalBox);
	for (int I = Shown, N = 0; I >= 0 && N < 9; --I, ++N)
	{
		const auto& P = R->plays[size_t(I)];
		const bool Pending = I == Shown && !IsOver() && PlayT < PlaySeconds(Shown) * 0.5; // the result lands half way, as the score does
		const FLinearColor C = P.scoring ? Accent : P.turnover ? Warn : Text;
		B->AddSlot().AutoHeight().Padding(0, 0, 0, 8)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()[Label(ClockText(P.quarter, P.clock) + "   " + R->abbr[size_t(P.offense)] + "   " + P.situation, 12, EWeight::Regular, Muted)]
				+ SVerticalBox::Slot().AutoHeight()[Label(Pending ? std::string("...") : P.text, 15, I == Shown ? EWeight::Semi : EWeight::Regular, Pending ? Muted : C, true)]
			];
	}
	return B;
}

TSharedRef<SWidget> SFootballWatch::BuildScoring()
{
	TSharedRef<SVerticalBox> B = SNew(SVerticalBox);
	const auto Scores = fmgmt::scoring_summary(*R);
	if (Scores.empty()) B->AddSlot().AutoHeight()[Label("No scoring", 15, EWeight::Regular, Muted)];
	int Quarter = 0;
	for (const auto& S : Scores)
	{
		if (S.quarter != Quarter)
		{
			Quarter = S.quarter;
			B->AddSlot().AutoHeight().Padding(0, Quarter == Scores.front().quarter ? 0 : 6, 0, 4)[Caps(Quarter >= 5 ? std::string("Overtime") : "Quarter " + std::to_string(Quarter), Muted, 11)];
		}
		const std::string Tally = R->abbr[1] + " " + std::to_string(S.score[1]) + "  -  " + R->abbr[0] + " " + std::to_string(S.score[0]);
		B->AddSlot().AutoHeight().Padding(0, 0, 0, 8)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 10, 0)[SNew(SBox).WidthOverride(44)[Label(R->abbr[size_t(S.team)], 14, EWeight::Bold, S.team == R->you ? Accent : Text)]]
				+ SHorizontalBox::Slot().FillWidth(1.f)
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight()[Label(ClockText(S.quarter, S.clock) + "   " + Tally, 12, EWeight::Regular, Muted)]
						+ SVerticalBox::Slot().AutoHeight()[Label(S.text, 14, EWeight::Regular, Text, true)]
					]
			];
	}
	return B;
}

TSharedRef<SWidget> SFootballWatch::BuildBooth()
{
	TSharedRef<SVerticalBox> B = SNew(SVerticalBox);
	const int First = std::max(0, LinesShown - 6);
	for (int K = First; K < LinesShown && K < int(R->lines.size()); ++K)
	{
		const auto& L = R->lines[size_t(K)];
		B->AddSlot().AutoHeight().Padding(0, 0, 0, 8)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 10, 0)[SNew(SBox).WidthOverride(64)[Label(L.who, 13, EWeight::Semi, L.who == "Harmon" ? Good : Accent)]]
				+ SHorizontalBox::Slot().FillWidth(1.f)[Label(L.text, 15, EWeight::Regular, K == LinesShown - 1 ? Text : Muted, true)]
			];
	}
	return B;
}

TSharedRef<SWidget> SFootballWatch::BuildDrives()
{
	TSharedRef<SVerticalBox> B = SNew(SVerticalBox);
	int N = 0;
	for (int I = int(R->drives.size()) - 1; I >= 0 && N < 8; --I)
	{
		const auto& D = R->drives[size_t(I)];
		if (D.firstPlay > Shown) continue;
		const bool bDone = D.lastPlay < Shown || IsOver();
		char Time[16];
		std::snprintf(Time, sizeof Time, "%d:%02d", D.seconds / 60, D.seconds % 60);
		const std::string Sum = bDone ? std::to_string(D.plays) + " plays, " + std::to_string(D.yards) + " yds, " + Time : "on the field";
		const FLinearColor C = !bDone ? Text : (D.result == "Touchdown" || D.result == "Field goal") ? Accent : Muted;
		B->AddSlot().AutoHeight().Padding(0, 0, 0, 6)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 10, 0)[SNew(SBox).WidthOverride(44)[Label(R->abbr[size_t(D.team)], 14, EWeight::Bold, D.team == R->you ? Accent : Text)]]
				+ SHorizontalBox::Slot().FillWidth(1.f)[Label("Q" + std::to_string(D.quarter) + " from " + D.start + "   " + Sum, 13, EWeight::Regular, Muted)]
				+ SHorizontalBox::Slot().AutoWidth()[Label(bDone ? D.result : "", 14, EWeight::Semi, C)]
			];
		++N;
	}
	return B;
}

TSharedRef<SWidget> SFootballWatch::BuildButtons()
{
	TSharedRef<SHorizontalBox> B = SNew(SHorizontalBox);
	B->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[Caps("Speed", Muted, 12)];
	for (int S : {1, 2, 4, 16})
		B->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 6, 0)[TabPill(std::to_string(S) + "x", Speed == S, [this, S] { Speed = S; bDirty = true; }, true)];
	B->AddSlot().FillWidth(1.f)[SNew(SBox)];
	if (!IsOver()) B->AddSlot().AutoWidth().Padding(0, 0, 12, 0)[Btn("Skip to the final  >>", false, [this] { SkipToEnd(); })];
	B->AddSlot().AutoWidth()[Btn(IsOver() ? "Back to the week  >" : "Leave the game", IsOver(), [this] { if (OnDone) OnDone(); })];
	return B;
}

void SFootballWatch::Rebuild()
{
	bDirty = false;
	if (!Root.IsValid()) return;
	if (!R || R->plays.empty())
	{
		Root->SetContent(Label("No game to show", 18, EWeight::Semi, Muted));
		return;
	}
	Root->SetContent(
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[BuildScoreboard()]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(0, 12)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 0, 12, 0)[IsOver() ? Panel("Scoring summary", BuildScoring()) : Panel("Play-by-play", BuildPlays())]
				+ SHorizontalBox::Slot().FillWidth(1.f)
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().FillHeight(1.1f).Padding(0, 0, 0, 12)[Panel("The booth", BuildBooth())]
						+ SVerticalBox::Slot().FillHeight(1.f)[Panel("Drives", BuildDrives())]
					]
			]
		+ SVerticalBox::Slot().AutoHeight()[BuildButtons()]);
}
