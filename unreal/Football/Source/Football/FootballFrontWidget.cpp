#include "FootballFrontWidget.h"

#include "FootballFrontDirector.h"

#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SWrapBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
const FLinearColor kBack(0.012f, 0.016f, 0.022f);
const FLinearColor kPanel(0.035f, 0.045f, 0.06f);
const FLinearColor kBar(0.05f, 0.065f, 0.09f);
const FLinearColor kText(0.86f, 0.88f, 0.9f);
const FLinearColor kDim(0.45f, 0.5f, 0.56f);
const FLinearColor kGold(0.95f, 0.72f, 0.25f);
const FLinearColor kRed(0.95f, 0.32f, 0.28f);
const FLinearColor kGreen(0.45f, 0.85f, 0.5f);

FText T(const std::string& S) { return FText::FromString(FString(UTF8_TO_TCHAR(S.c_str()))); }

TSharedRef<SWidget> Label(const std::string& S, int Size = 12, bool Bold = false, FLinearColor C = kText, bool Wrap = true)
{
	return SNew(STextBlock)
		.Text(T(S))
		.Font(FCoreStyle::GetDefaultFontStyle(Bold ? "Bold" : "Regular", Size))
		.ColorAndOpacity(FSlateColor(C))
		.AutoWrapText(Wrap);
}

TSharedRef<SWidget> Panel(const FLinearColor& C, TSharedRef<SWidget> Content, float Pad = 12.f)
{
	return SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		.BorderBackgroundColor(C)
		.Padding(Pad)
		[
			Content
		];
}

TSharedRef<SWidget> Button(const std::string& S, TFunction<void()> OnClick, bool Enabled = true, int Size = 12)
{
	return SNew(SButton)
		.IsEnabled(Enabled)
		.ContentPadding(FMargin(14.f, 6.f))
		.OnClicked_Lambda([OnClick]() { OnClick(); return FReply::Handled(); })
		[
			SNew(STextBlock)
				.Text(T(S))
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", Size))
		];
}

// A titled column for the season screen.
TSharedRef<SWidget> Column(const std::string& Title, TSharedRef<SVerticalBox> Rows)
{
	return Panel(kPanel,
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)[Label(Title, 14, true, kGold)]
		+ SVerticalBox::Slot().FillHeight(1.f)
		[
			SNew(SScrollBox) + SScrollBox::Slot()[Rows]
		]);
}
} // namespace

void SFootballFront::Construct(const FArguments& InArgs)
{
	Front = InArgs._Front;
	ChildSlot
	[
		SNew(SBorder)
			.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
			.BorderBackgroundColor(kBack)
			.Padding(0)
			[
				SAssignNew(Body, SBox)
			]
	];
	Rebuild();
}

void SFootballFront::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
	if (Front && Front->version() != Shown) Rebuild();
}

void SFootballFront::Rebuild()
{
	if (!Front || !Body.IsValid()) return;
	V = Front->snapshot();
	Shown = V.version;
	if (!V.ready) Body->SetContent(BuildStart());
	else if (!V.chosen) Body->SetContent(BuildPick());
	else Body->SetContent(BuildSeason());
}

TSharedRef<SWidget> SFootballFront::BuildStart()
{
	fmgmt::Front* F = Front;
	auto Start = [F](const char* Config) {
		fmgmt::FrontOptions O;
		O.config = Config;
		O.dataDir = AFootballFrontDirector::DataDir();
		F->new_league(O);
	};
	TSharedRef<SVerticalBox> Box = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 6)[Label("Football: franchise", 26, true, kText, false)]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 24)[Label("Pick a league. Every game is played by the sim; every other team is AI.", 13, false, kDim)];
	if (V.busy)
		Box->AddSlot().AutoHeight()[Label(V.busyText + "...", 14, false, kGold)];
	else
	{
		Box->AddSlot().AutoHeight().Padding(0, 0, 0, 10)[Button("Full league (32 teams)", [Start] { Start("default-32"); }, true, 14)];
		Box->AddSlot().AutoHeight()[Button("Small league (8 teams, quicker)", [Start] { Start("stage4-8"); }, true, 14)];
		// or carry on with a saved league (newest first)
		int Listed = 0;
		for (const fmgmt::ui::SaveRow& S : V.saves)
		{
			if (!S.ok || Listed == 8) continue;
			if (Listed++ == 0) Box->AddSlot().AutoHeight().Padding(0, 24, 0, 8)[Label("Or load a save", 14, true, kGold)];
			const std::string Path = S.path;
			Box->AddSlot().AutoHeight().Padding(0, 0, 0, 6)[Button(S.name + "   ·   " + S.team + ", " + S.date, [F, Path] { F->load_game(Path); }, true, 13)];
		}
	}
	if (!V.error.empty()) Box->AddSlot().AutoHeight().Padding(0, 16, 0, 0)[Label(V.error, 12, false, kRed)];
	return SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Center)[Panel(kPanel, Box, 32.f)];
}

TSharedRef<SWidget> SFootballFront::BuildPick()
{
	fmgmt::Front* F = Front;
	TSharedRef<SWrapBox> Teams = SNew(SWrapBox).UseAllottedSize(true).InnerSlotPadding(FVector2D(8, 8));
	for (const fmgmt::FrontTeam& Team : V.teams)
	{
		const std::string Id = Team.id;
		Teams->AddSlot()
		[
			SNew(SBox).WidthOverride(270)
			[
				SNew(SButton)
					.IsEnabled(!V.busy)
					.ContentPadding(FMargin(10, 6))
					.OnClicked_Lambda([F, Id]() { F->choose_team(Id); return FReply::Handled(); })
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(T(Team.name)).Font(FCoreStyle::GetDefaultFontStyle("Bold", 12))]
						+ SVerticalBox::Slot().AutoHeight()[SNew(STextBlock).Text(T(Team.division)).Font(FCoreStyle::GetDefaultFontStyle("Regular", 10))]
					]
			]
		];
	}
	TSharedRef<SVerticalBox> Box = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 4)[Label("Pick your team", 22, true)]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 16)[Label("Every other team stays AI. Anything this screen doesn't hand you, your staff handle (and log).", 12, false, kDim)]
		+ SVerticalBox::Slot().FillHeight(1.f)[SNew(SScrollBox) + SScrollBox::Slot()[Teams]];
	if (V.busy) Box->AddSlot().AutoHeight().Padding(0, 10, 0, 0)[Label(V.busyText + "...", 13, false, kGold)];
	if (!V.error.empty()) Box->AddSlot().AutoHeight().Padding(0, 10, 0, 0)[Label(V.error, 12, false, kRed)];
	return SNew(SBox).Padding(40)[Box];
}

TSharedRef<SWidget> SFootballFront::BuildSeason()
{
	fmgmt::Front* F = Front;

	// --- top bar: who / when / where, the next stop, Continue
	std::string Next = V.nextStop;
	TSharedRef<SVerticalBox> NextBox = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[Label(V.busy ? V.busyText + "..." : Next, 13, true, V.busy ? kGold : kText)];
	if (!V.busy)
	{
		std::string Way;
		int Shown3 = 0;
		for (const std::string& D : V.nextStopDetail)
		{
			if (D.rfind("Next stop", 0) == 0 || Shown3 == 3) continue; // the top line says it already
			Way += (Shown3++ ? "  ·  " : "") + D;
		}
		if (!Way.empty()) NextBox->AddSlot().AutoHeight()[Label(Way, 10, false, kDim)];
		if (V.canPlay) NextBox->AddSlot().AutoHeight().Padding(0, 3, 0, 0)[Label(V.matchup + "  -  Play it, or Continue and the sim plays it", 11, true, kGold)];
	}
	// Game day: play your game in 3D, or Continue (the sim plays it)
	TSharedRef<SHorizontalBox> Go = SNew(SHorizontalBox);
	if (V.busy) Go->AddSlot().AutoWidth()[Button("Stop", [F] { F->stop(); }, !V.playing, 15)];
	else
	{
		if (V.canPlay) Go->AddSlot().AutoWidth().Padding(0, 0, 8, 0)[Button("Play the game", [F] { F->play_game(); }, true, 15)];
		Go->AddSlot().AutoWidth()[Button("Continue", [F] { F->advance(); }, true, 15)];
	}
	TSharedRef<SWidget> Bar = Panel(kBar,
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().FillWidth(0.45f).VAlign(VAlign_Center)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()[Label(V.date + "   ·   " + V.teamName + "   ·   " + (V.record.empty() ? "0-0" : V.record), 15, true)]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 3, 0, 0)[Label(V.stopLabel, 12, V.stopHard, V.stopHard ? kRed : kDim)]
		]
		+ SHorizontalBox::Slot().FillWidth(0.55f).VAlign(VAlign_Center).Padding(16, 0)[NextBox]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
		[
			Go
		]);

	// --- left: your last game, what the last Continue did, the week's scores
	TSharedRef<SVerticalBox> Games = SNew(SVerticalBox);
	Games->AddSlot().AutoHeight().Padding(0, 0, 0, 10)[Label(V.lastGame.empty() ? "No games yet." : V.lastGame, 13, true)];
	if (!V.lastSim.empty())
	{
		Games->AddSlot().AutoHeight().Padding(0, 4, 0, 2)[Label("The last Continue", 11, true, kDim)];
		for (const std::string& L : V.lastSim) Games->AddSlot().AutoHeight()[Label(L, 11, false, kText)];
	}
	if (!V.scores.empty())
	{
		Games->AddSlot().AutoHeight().Padding(0, 12, 0, 2)[Label("Week " + std::to_string(V.scores.front().week) + " scores", 11, true, kDim)];
		for (const fmgmt::FrontGame& G : V.scores)
			Games->AddSlot().AutoHeight()[Label(G.away + " " + std::to_string(G.awayScore) + "  at  " + G.home + " " + std::to_string(G.homeScore), 11, G.ours, G.ours ? kGold : kText)];
	}

	// --- middle: the to-do list
	TSharedRef<SVerticalBox> Todo = SNew(SVerticalBox);
	if (V.todos.empty()) Todo->AddSlot().AutoHeight()[Label("Nothing waiting on you.", 12, false, kDim)];
	for (const fmgmt::FrontTodo& Item : V.todos)
	{
		const int Id = Item.id;
		TSharedRef<SHorizontalBox> Buttons = SNew(SHorizontalBox);
		if (Item.decision)
		{
			Buttons->AddSlot().AutoWidth().Padding(0, 0, 6, 0)[Button("Accept", [F, Id] { F->todo_accept(Id); }, !V.busy, 10)];
			Buttons->AddSlot().AutoWidth()[Button("Delegate", [F, Id] { F->todo_delegate(Id); }, !V.busy, 10)];
		}
		else
			Buttons->AddSlot().AutoWidth()[Button("Dismiss", [F, Id] { F->todo_accept(Id); }, !V.busy, 10)];
		Todo->AddSlot().AutoHeight().Padding(0, 0, 0, 10)
		[
			Panel(kBar,
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()[Label((Item.decision ? "DECISION  " : "FYI  ") + Item.text, 12, Item.decision, Item.decision ? kGold : kText)]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 2, 0, 6)[Label("Staff: " + Item.recommendation, 11, false, kDim)]
				+ SVerticalBox::Slot().AutoHeight()[Buttons],
				8.f)
		];
	}

	// --- right: your division and the staff log
	TSharedRef<SVerticalBox> Side = SNew(SVerticalBox);
	for (const fmgmt::FrontStanding& S : V.division)
		Side->AddSlot().AutoHeight()
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1.f)[Label(S.team, 12, S.ours, S.ours ? kGold : kText, false)]
			+ SHorizontalBox::Slot().AutoWidth().Padding(10, 0, 0, 0)[Label(S.record, 12, S.ours, S.ours ? kGold : kText, false)]
		];
	Side->AddSlot().AutoHeight().Padding(0, 16, 0, 4)[Label("Staff log", 14, true, kGold)];
	if (V.staffLog.empty()) Side->AddSlot().AutoHeight()[Label("Nothing yet.", 11, false, kDim)];
	for (const std::string& L : V.staffLog) Side->AddSlot().AutoHeight().Padding(0, 0, 0, 3)[Label(L, 10, false, kText)];

	TSharedRef<SVerticalBox> Root = SNew(SVerticalBox) + SVerticalBox::Slot().AutoHeight()[Bar];
	if (!V.error.empty()) Root->AddSlot().AutoHeight().Padding(16, 6)[Label(V.error, 12, false, kRed)];
	Root->AddSlot().FillHeight(1.f).Padding(10)
	[
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().FillWidth(0.36f).Padding(0, 0, 10, 0)[Column("Results", Games)]
		+ SHorizontalBox::Slot().FillWidth(0.34f).Padding(0, 0, 10, 0)[Column("To-do", Todo)]
		+ SHorizontalBox::Slot().FillWidth(0.30f)[Column("Your division", Side)]
	];
	return Root;
}
