#include "FootballShell.h"

#include "HAL/PlatformTime.h"
#include "InputCoreTypes.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#include "FootballFrontWidget.h"
#include "FootballUIStyle.h"

using namespace FootballUI;

namespace
{
// the pace of Continue: a day each 0.3 s, a long way (the offseason) in about four seconds
double StepGapFor(int Days) { return FMath::Min(0.3, 4.0 / FMath::Max(1, Days)); }

// a section's mark in the top bar (Font Awesome comes with the approved download; plain letters meanwhile)
TSharedRef<SWidget> Divider(float H, float W = 1)
{
	return SNew(SBox).WidthOverride(W).HeightOverride(H)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Edge)];
}
} // namespace

const std::vector<std::string>& SFootballShell::Sections()
{
	static const std::vector<std::string> S = {"Home", "Team", "Staff", "Scouting", "Transactions", "League", "Business"};
	return S;
}

// The section's tabs as the prototype has them (tools/proto kRegroup; ui-spec.md section 2): the first is the overview.
const std::vector<SFootballShell::Pill>& SFootballShell::Pills(const std::string& Section)
{
	static const std::vector<std::pair<std::string, std::vector<Pill>>> All = {
		{"Home", {{"This week", {"Hub"}}, {"Game plan", {"Game plan", "Reports"}}, {"Practice", {}}, {"Calendar", {"Calendar"}}, {"Recap", {"Recap"}}}},
		{"Team", {{"Overview", {"Hub"}}, {"Roster", {"Roster", "Injuries"}}, {"Depth chart", {"Depth chart"}}, {"Scheme and development", {}}, {"Locker room", {}}}},
		{"Staff", {{"Overview", {"Hub"}}, {"Staff chart", {"Staff chart"}}, {"People", {"Staff log"}}, {"Hiring", {}}}},
		{"Scouting", {{"Overview", {"Hub"}}, {"Draft", {"Draft room", "Draft results"}}, {"Pro", {}}, {"Shortlists", {}}}},
		{"Transactions", {{"Overview", {"Hub"}}, {"Trades", {"Trades"}}, {"Free agents and waivers", {"Free agency"}}, {"Cap and contracts", {"Expiring contracts", "Negotiation"}}, {"Log", {"Transaction log"}}}},
		{"League", {{"Overview", {"Hub"}}, {"Standings", {"Standings"}}, {"Schedule and scores", {"Schedule and results"}}, {"Stats", {"Stats", "Advanced"}}, {"News", {"News"}}, {"History", {}}}},
		{"Business", {{"Overview", {"Hub"}}, {"Owner", {}}, {"Finances", {}}, {"Fans and facilities", {}}}},
	};
	for (const auto& [Sec, P] : All)
		if (Sec == Section) return P;
	return All.front().second;
}

int SFootballShell::PillIndex() const
{
	const auto& P = Pills(Here.Section);
	for (int i = 0; i < static_cast<int>(P.size()); ++i)
	{
		if (P[i].Screens.empty() && Here.Screen == P[i].Label) return i; // an unbuilt tab: its label stands in
		for (const std::string& S : P[i].Screens)
			if (S == Here.Screen) return i;
	}
	return 0;
}

void SFootballShell::Construct(const FArguments& InArgs)
{
	Front = InArgs._Front;
	IsGamepad = InArgs._IsGamepad;
	SAssignNew(Pick, SFootballFront).Front(Front);
	SAssignNew(Ticker, SFootballTicker);
	ChildSlot
	[
		SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Ground).Padding(0)
		[
			SAssignNew(Root, SBox)
		]
	];
	Rebuild();
}

void SFootballShell::SetFront(fmgmt::Front* F)
{
	Front = F;
	SAssignNew(Pick, SFootballFront).Front(F);
	Shown = -1;
	bDirty = true;
}

void SFootballShell::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
	if (!Front) return;
	const bool Pad = IsGamepad && IsGamepad();
	if (Pad != bWasGamepad)
	{
		bWasGamepad = Pad;
		bDirty = true;
	}
	if (Front->version() != Shown)
	{
		V = Front->snapshot();
		Shown = V.version;
		bDirty = true;
	}
	// Continue, a day at a time: the step's result in, then the next one after the gap, or the stop's screen
	if (bStepping)
	{
		const double Now = FPlatformTime::Seconds();
		if (bAwait && !V.busy && V.version > AwaitVersion)
		{
			bAwait = false;
			if (!V.error.empty() || V.stepAtStop)
			{
				bStepping = false;
				Go(V.shell.stopScreen.section, V.shell.stopScreen.screen);
				bDirty = true;
			}
			else
				StepNext = Now + StepGap;
		}
		if (bStepping && !bAwait && !V.busy && Now >= StepNext)
		{
			Front->step_day();
			AwaitVersion = Front->version();
			bAwait = true;
		}
	}
	if (bDirty) Rebuild();
}

void SFootballShell::Rebuild()
{
	bDirty = false;
	if (!Root.IsValid()) return;
	if (!V.screens)
	{
		Root->SetContent(Pick.ToSharedRef()); // the league and team pick (it reads the front itself)
		return;
	}
	Ticker->SetLines(V.staffLog);
	Root->SetContent(
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[BuildTopBar()]
		+ SVerticalBox::Slot().AutoHeight()[SNew(SBox).HeightOverride(2)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Edge)]]
		+ SVerticalBox::Slot().AutoHeight().Padding(24, 12, 24, 0)[BuildTabs()]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(24, 12, 24, 12)[BuildBody()]
		+ SVerticalBox::Slot().AutoHeight()[BuildActionBar()]
		+ SVerticalBox::Slot().AutoHeight()[SNew(SBox).HeightOverride(30)[Ticker.ToSharedRef()]]);
}

// ---------------------------------------------------------------- navigation

void SFootballShell::SetPlace(const Place& P)
{
	Here = P;
	bDirty = true;
}

void SFootballShell::Go(const std::string& Section, const std::string& Screen)
{
	const Place P{Section.empty() ? "Home" : Section, Screen.empty() ? "Hub" : Screen};
	if (P.Section == Here.Section && P.Screen == Here.Screen) return;
	Trail.resize(TrailPos + 1); // a new place drops the forward trail
	Trail.push_back(P);
	if (Trail.size() > 200) Trail.erase(Trail.begin());
	TrailPos = static_cast<int>(Trail.size()) - 1;
	SetPlace(P);
}

bool SFootballShell::Back()
{
	if (!V.screens || TrailPos <= 0) return false;
	SetPlace(Trail[--TrailPos]);
	return true;
}

bool SFootballShell::Forward()
{
	if (!V.screens || TrailPos + 1 >= static_cast<int>(Trail.size())) return false;
	SetPlace(Trail[++TrailPos]);
	return true;
}

void SFootballShell::Continue()
{
	if (!V.screens) return;
	if (bStepping)
	{
		bStepping = false; // the day in hand finishes; Continue stops there
		bDirty = true;
		return;
	}
	if (V.busy) return;
	bStepping = true;
	bAwait = false;
	StepGap = StepGapFor(V.shell.daysToNext);
	StepNext = FPlatformTime::Seconds();
	Go("Home", "Hub"); // the week on screen while the days go by
	bDirty = true;
}

bool SFootballShell::HandleKey(const FKey& Key)
{
	if (!V.screens) return false;
	const auto& Secs = Sections();
	const auto& P = Pills(Here.Section);
	auto OpenPill = [this](const std::string& Sec, const Pill& Pl) { Go(Sec, Pl.Screens.empty() ? Pl.Label : Pl.Screens.front()); };
	if (Key == EKeys::Gamepad_LeftShoulder || Key == EKeys::Gamepad_RightShoulder)
	{
		const int N = static_cast<int>(P.size());
		const int I = (PillIndex() + (Key == EKeys::Gamepad_RightShoulder ? 1 : N - 1)) % N;
		OpenPill(Here.Section, P[I]);
		return true;
	}
	if (Key == EKeys::Gamepad_LeftTrigger || Key == EKeys::Gamepad_RightTrigger)
	{
		int I = 0;
		for (int k = 0; k < static_cast<int>(Secs.size()); ++k)
			if (Secs[k] == Here.Section) I = k;
		const int N = static_cast<int>(Secs.size());
		Go(Secs[(I + (Key == EKeys::Gamepad_RightTrigger ? 1 : N - 1)) % N], "Hub");
		return true;
	}
	if (Key == EKeys::Gamepad_Special_Right)
	{
		Continue();
		return true;
	}
	return false;
}

// ---------------------------------------------------------------- the top bar

TSharedRef<SWidget> SFootballShell::BuildTopBar()
{
	const fmgmt::ui::Shell& S = V.shell;
	auto Arrow = [this](const char* Glyph, bool bOn, std::function<void()> Fn) -> TSharedRef<SWidget> {
		return SNew(SBox).WidthOverride(34).HeightOverride(36)
			[
				SNew(SButton).ButtonStyle(RowButton()).IsEnabled(bOn).HAlign(HAlign_Center).VAlign(VAlign_Center).Cursor(EMouseCursor::Hand)
					.OnClicked_Lambda([Fn]() { Fn(); return FReply::Handled(); })
					[
						SNew(STextBlock).Text(FText::FromString(UTF8_TO_TCHAR(Glyph))).Font(Font(18, EWeight::Bold)).ColorAndOpacity(FSlateColor(bOn ? Text : Alpha(Muted, 0.4f)))
					]
			];
	};

	// the sections: name, the current one in text colour with a 3 px accent underline
	TSharedRef<SHorizontalBox> Secs = SNew(SHorizontalBox);
	for (const std::string& Sec : Sections())
	{
		const bool Cur = Sec == Here.Section;
		const std::string Name = Sec;
		Secs->AddSlot().AutoWidth().Padding(0, 0, 6, 0)
		[
			SNew(SButton).ButtonStyle(RowButton()).Cursor(EMouseCursor::Hand).VAlign(VAlign_Fill)
				.OnClicked_Lambda([this, Name]() { Go(Name, "Hub"); return FReply::Handled(); })
				[
					SNew(SBox).HeightOverride(62)
					[
						SNew(SOverlay)
						+ SOverlay::Slot().VAlign(VAlign_Center).Padding(8, 0)[Label(Sec, 15, EWeight::Semi, Cur ? Text : Muted)]
						+ SOverlay::Slot().VAlign(VAlign_Bottom).Padding(6, 0)
						[
							SNew(SBox).HeightOverride(3).Visibility(Cur ? EVisibility::HitTestInvisible : EVisibility::Hidden)
							[
								SNew(SBorder).BorderImage(Rounded(Accent, 1.5f))
							]
						]
					]
				]
		];
	}

	// right: the date and next stop, the bell, Continue
	TSharedRef<SVerticalBox> When = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)[Label(S.dateLine, 15, EWeight::Semi, Text)]
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right).Padding(0, 3, 0, 0)
		[
			Label(V.busy && !bStepping ? V.busyText + "..." : "Next: " + S.nextLine, 13, EWeight::Regular, V.busy && !bStepping ? Warn : S.nextHard ? Warn : Muted)
		];

	TSharedRef<SOverlay> Bell = SNew(SOverlay)
		+ SOverlay::Slot()
		[
			SNew(SBox).WidthOverride(64).HeightOverride(36)
			[
				SNew(SButton).ButtonStyle(RowButton()).HAlign(HAlign_Center).VAlign(VAlign_Center).Cursor(EMouseCursor::Hand)
					.OnClicked_Lambda([this]() { Go("Home", "To-do"); return FReply::Handled(); })
					[
						Label("To do", 13, EWeight::Semi, Muted)
					]
			]
		];
	if (S.openTodos > 0)
		Bell->AddSlot().HAlign(HAlign_Right).VAlign(VAlign_Top)
		[
			SNew(SBox).WidthOverride(18).HeightOverride(18)
			[
				SNew(SBorder).BorderImage(Rounded(Bad, 9)).Padding(0).HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					Label(std::to_string(S.openTodos), 11, EWeight::Semi, FLinearColor::White)
				]
			]
		];

	const bool Stop = bStepping;
	TSharedRef<SWidget> Go_ = SNew(SBox).WidthOverride(156).HeightOverride(40)
		[
			SNew(SButton).ButtonStyle(PlainButton()).IsEnabled(Stop || !V.busy).Cursor(EMouseCursor::Hand)
				.OnClicked_Lambda([this]() { Continue(); return FReply::Handled(); })
				[
					SNew(SBorder).BorderImage(Rounded(Mix(FootballUI::Tile, AccentDeep, 0.75f), 8, Alpha(Accent, 0.55f), 1)).HAlign(HAlign_Center).VAlign(VAlign_Center)
					[
						Label(Stop ? "Stop" : "Continue", 17, EWeight::Semi, AccentSoft)
					]
				]
		];

	return SNew(SBox).HeightOverride(64)
		[
			SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(FootballUI::Tile).Padding(FMargin(12, 0, 16, 0))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Arrow("\xE2\x86\x90", TrailPos > 0, [this] { Back(); })]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(2, 0, 10, 0)[Arrow("\xE2\x86\x92", TrailPos + 1 < static_cast<int>(Trail.size()), [this] { Forward(); })]
				// the club: badge, name, record and place
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
				[
					SNew(SBox).WidthOverride(40).HeightOverride(40)
					[
						SNew(SBorder).BorderImage(Rounded(Hex(S.primary), 8)).HAlign(HAlign_Center).VAlign(VAlign_Center)
						[
							Label(S.teamId, 15, EWeight::Bold, FLinearColor::White)
						]
					]
				]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(12, 0, 28, 0)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()[Label(S.teamName, 17, EWeight::Semi)]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2, 0, 0)[Label(S.standing, 13, EWeight::Regular, Muted)]
				]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Fill)[Secs]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center).Padding(12, 0)[When]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 8, 0)[Bell]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Go_]
			]
		];
}

// ---------------------------------------------------------------- the tabs

TSharedRef<SWidget> SFootballShell::BuildTabs()
{
	const auto& P = Pills(Here.Section);
	const int Cur = PillIndex();
	TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox);
	for (int i = 0; i < static_cast<int>(P.size()); ++i)
	{
		const Pill Pl = P[i];
		const std::string Sec = Here.Section;
		Row->AddSlot().AutoWidth().Padding(0, 0, 6, 0)
		[
			TabPill(Pl.Label, i == Cur, [this, Sec, Pl] { Go(Sec, Pl.Screens.empty() ? Pl.Label : Pl.Screens.front()); })
		];
	}
	// a tab over two built screens: them as small outlined tabs after a divider
	if (P[Cur].Screens.size() > 1)
	{
		Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 14, 0)[Divider(22)];
		for (const std::string& Scr : P[Cur].Screens)
		{
			const std::string Sec = Here.Section;
			Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 6, 0)[TabPill(Scr, Scr == Here.Screen, [this, Sec, Scr] { Go(Sec, Scr); }, true)];
		}
	}
	return Row;
}

// ---------------------------------------------------------------- the body (steps 5 and 6 fill it)

TSharedRef<SWidget> SFootballShell::BuildPlaceholder(const std::string& What, const std::string& Why)
{
	return SNew(SFootballTile).Title(What)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()[Label(Why, 15, EWeight::Regular, Muted, true)]
		];
}

TSharedRef<SWidget> SFootballShell::BuildBody()
{
	if (!V.error.empty() && !bStepping)
	{
		// a failed command: said here until the next one
		return SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 12)[Label(V.error, 15, EWeight::Semi, Bad, true)]
			+ SVerticalBox::Slot().FillHeight(1.f)[BuildPlaceholder(Here.Section, "")];
	}
	if (Here.Screen != "Hub")
	{
		const auto& P = Pills(Here.Section);
		const bool Built = !P[PillIndex()].Screens.empty();
		return BuildPlaceholder(Here.Section + "  ·  " + Here.Screen,
			Built ? "Built in the prototype; it comes to Unreal one screen at a time (plan step 6)."
				  : "Not built yet: the prototype doesn't have this screen either.");
	}
	// the overviews: what the front sends for them, until step 5 draws them as the prototype does
	auto TopLine = [](const fmgmt::ui::SectionTop& T) {
		TSharedRef<SVerticalBox> B = SNew(SVerticalBox) + SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 12)[Label(T.blurb, 15, EWeight::Regular, Muted, true)];
		TSharedRef<SHorizontalBox> K = SNew(SHorizontalBox);
		for (const auto& Kpi : T.kpis)
			K->AddSlot().FillWidth(1.f)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()[Caps(Kpi.label, Muted, 11)]
				+ SVerticalBox::Slot().AutoHeight()[Label(Kpi.value, 26, EWeight::Bold, ToneColour(Kpi.tone))]
				+ SVerticalBox::Slot().AutoHeight()[Label(Kpi.note, 13, EWeight::Regular, Muted)]
			];
		B->AddSlot().AutoHeight()[K];
		B->AddSlot().AutoHeight().Padding(0, 16, 0, 0)[Label("The panels come in plan step 5.", 13, EWeight::Regular, Muted)];
		return B;
	};
	const std::string& Sec = Here.Section;
	if (Sec == "Home")
	{
		const auto& G = V.home.game;
		TSharedRef<SVerticalBox> B = SNew(SVerticalBox);
		B->AddSlot().AutoHeight()[Label(G.hasGame ? G.heading : "No game on the schedule.", 15, EWeight::Semi, Muted)];
		if (G.hasGame)
		{
			B->AddSlot().AutoHeight().Padding(0, 8, 0, 0)[Label(G.us.id + "  vs  " + G.them.id + "   ·   " + (G.daysToGo <= 0 ? std::string("GAME DAY") : std::to_string(G.daysToGo) + (G.daysToGo == 1 ? " day to kickoff" : " days to kickoff")), 28, EWeight::Bold)];
			if (!G.lastWeek.empty()) B->AddSlot().AutoHeight().Padding(0, 4, 0, 0)[Label(G.lastWeek, 13, EWeight::Regular, Muted)];
		}
		TSharedRef<SHorizontalBox> Days = SNew(SHorizontalBox);
		for (const auto& D : V.home.practice)
			Days->AddSlot().FillWidth(1.f).Padding(0, 0, 8, 0)
			[
				SNew(SBorder).BorderImage(D.today ? Rounded(Alpha(AccentDeep, 0.6f), 6) : Rounded(FLinearColor::Transparent, 6, Edge, 1)).Padding(10)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()[Label(std::to_string(D.dayOfMonth) + "  " + D.weekday, 17, EWeight::Bold, D.today ? AccentSoft : Text)]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)[Label(D.kind, 13, EWeight::Semi, D.game ? Accent : Muted)]
				]
			];
		B->AddSlot().AutoHeight().Padding(0, 18, 0, 0)[Days];
		B->AddSlot().AutoHeight().Padding(0, 16, 0, 0)[Label("Home's panels come in plan step 5.", 13, EWeight::Regular, Muted)];
		return SNew(SFootballTile).Title("This week")[B];
	}
	const fmgmt::ui::SectionTop* T = Sec == "Team" ? &V.team.top : Sec == "Staff" ? &V.staff.top : Sec == "Scouting" ? &V.scouting.top
		: Sec == "Transactions" ? &V.transactions.top : Sec == "League" ? &V.league.top : &V.business.top;
	return SNew(SFootballTile).Title(Sec + " overview")[TopLine(*T)];
}

// ---------------------------------------------------------------- the action bar: the prompts for the device in use

TSharedRef<SWidget> SFootballShell::BuildActionBar()
{
	auto Prompt = [](const std::string& Key, const std::string& What) -> TSharedRef<SWidget> {
		return SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 6, 0)[Chip(Key, Raised, Text, 0, 11)]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 18, 0)[Label(What, 13, EWeight::Regular, Muted)];
	};
	TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox) + SHorizontalBox::Slot().FillWidth(1.f)[SNew(SSpacer)];
	if (bWasGamepad)
	{
		Row->AddSlot().AutoWidth()[Prompt("A", "Select")];
		Row->AddSlot().AutoWidth()[Prompt("B", "Back")];
		Row->AddSlot().AutoWidth()[Prompt("LB  RB", "Tabs")];
		Row->AddSlot().AutoWidth()[Prompt("LT  RT", "Sections")];
		Row->AddSlot().AutoWidth()[Prompt("MENU", bStepping ? "Stop" : "Continue")];
	}
	else
	{
		Row->AddSlot().AutoWidth()[Prompt("ESC", "Back")];
		Row->AddSlot().AutoWidth()[Prompt("CLICK", "Open a panel")];
	}
	return SNew(SBox).HeightOverride(30).Padding(FMargin(24, 0)).VAlign(VAlign_Center)[Row];
}
