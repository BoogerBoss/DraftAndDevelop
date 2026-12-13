#include "FootballMgmtShell.h"
#include "FootballWatch.h"

#include "HAL/PlatformTime.h"
#include "InputCoreTypes.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#include "FootballFrontWidget.h"
#include "FootballHubs.h"
#include "FootballPages.h"
#include "Framework/Application/SlateApplication.h"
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
		{"Home", {{"This week", {"Hub"}}, {"Game plan", {"Game plan", "Reports"}}, {"Practice", {"Practice", "Training", "Camp", "Offseason plans"}}, {"Preseason plan", {"Preseason plan"}}, {"Calendar", {"Calendar"}}, {"Recap", {"Recap"}}, {"Career", {"Career"}}}},
		{"Team", {{"Overview", {"Hub"}}, {"Roster", {"Roster", "Injuries"}}, {"Depth chart", {"Depth chart"}}, {"Game-day 48", {"Game-day 48"}}, {"Scheme and development", {"Development"}}, {"Locker room", {"Locker room"}}}},
		{"Staff", {{"Overview", {"Hub"}}, {"Staff chart", {"Staff chart"}}, {"People", {"Staff log"}}, {"Hiring", {"Hiring", "Duties"}}}},
		{"Scouting", {{"Overview", {"Hub"}}, {"Draft", {"Draft room", "Board", "Combine", "Draft results"}}, {"College", {"College"}}, {"Pro", {"Pro"}}, {"Shortlists", {"Shortlists"}}}},
		{"Transactions", {{"Overview", {"Hub"}}, {"Trades", {"Trades"}}, {"Free agents and waivers", {"Free agency", "Waivers", "Undrafted"}}, {"Practice squad", {"Practice squad"}}, {"Cap and contracts", {"Cap", "Expiring contracts", "Negotiation", "Contract"}}, {"Log", {"Transaction log"}}}},
		{"League", {{"Overview", {"Hub"}}, {"Standings", {"Standings"}}, {"Schedule and scores", {"Schedule and results"}}, {"Stats", {"Stats", "Advanced"}}, {"News", {"News"}}, {"History", {"History"}}}},
		{"Business", {{"Overview", {"Hub"}}, {"Owner", {"Owner"}}, {"Finances", {"Finances"}}, {"Fans and facilities", {"Fans"}}}},
		{"People", {}}, // a person's page (opened from a name): no tabs of its own
		{"Settings", {}}, {"Handbook", {}}, {"Why", {}}, // M7: their pages carry their own tabs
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
	return Here.Screen == "Hub" ? 0 : -1; // -1: outside the tabs (the to-do list, save and load)
}

void SFootballShell::Construct(const FArguments& InArgs)
{
	Front = InArgs._Front;
	Device = InArgs._Device;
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
	const FootballUI::EPad InUse = Device ? Device() : FootballUI::EPad::Keyboard;
	if (Pick.IsValid()) Pick->SetPad(InUse); // the start screens' prompts
	if (InUse != Pad)
	{
		Pad = InUse;
		bWasGamepad = InUse != FootballUI::EPad::Keyboard;
		bDirty = true;
	}
	if (Front->version() != Shown)
	{
		V = Front->snapshot();
		Shown = V.version;
		bDirty = true;
		if (V.loads != LoadsSeen)
		{
			// a league loaded: start over at Home (the old league's places, settings and trail mean nothing now)
			LoadsSeen = V.loads;
			bStepping = bAwait = false;
			Args.clear();
			Scrolls.clear();
			Opened.clear();
			Trail = {{"Home", "Hub"}};
			TrailPos = 0;
			Here = {"Home", "Hub"};
			FocusKey.clear();
		}
		if (V.replay && V.replayId != ReplaySeen)
		{
			// M2: your watched game, over the shell until you're done with it
			ReplaySeen = V.replayId;
			Watch = SNew(SFootballWatch).Replay(V.replay).OnDone([this] { Watch.Reset(); bDirty = true; });
		}
		if (V.pageNoteId != NoteSeen)
		{
			NoteSeen = V.pageNoteId;
			Toast = V.pageNote;
			ToastUntil = FPlatformTime::Seconds() + 4.0;
		}
	}
	// the page on show is the one the front builds (a place set before the franchise was ready opens here)
	if (V.screens && !V.busy && Opened != (fmgmt::ui::page_built(Here.Section, Here.Screen) ? PageKey() : "")) OpenPage();
	// the controller's focus: which of the page's buttons has it (it comes back to the same one after a rebuild)
	for (const auto& [Key, W] : Focusables)
		if (W->HasUserFocus(0).IsSet() || W->HasKeyboardFocus())
		{
			FocusKey = Key;
			break;
		}
	if (!Toast.empty() && FPlatformTime::Seconds() > ToastUntil)
	{
		Toast.clear();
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
	if (Watch.IsValid())
	{
		Focusables.clear();
		Root->SetContent(SNew(SBox).Padding(FMargin(24, 16))[Watch.ToSharedRef()]);
		return;
	}
	Ticker->SetLines(V.staffLog);
	Focusables.clear();
	TSharedRef<SWidget> Content =
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[BuildTopBar()]
		+ SVerticalBox::Slot().AutoHeight()[SNew(SBox).HeightOverride(2)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Edge)]]
		+ SVerticalBox::Slot().AutoHeight().Padding(24, 12, 24, 0)[BuildTabs()]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(24, 12, 24, 12)[BuildBody()]
		+ SVerticalBox::Slot().AutoHeight()[BuildActionBar()]
		+ SVerticalBox::Slot().AutoHeight()[SNew(SBox).HeightOverride(30)[Ticker.ToSharedRef()]];
	if (V.chosen && !V.popups.empty())
	{
		// the staff pop-up (Rob 2026-12-12): over everything until answered; the controller's focus is on its buttons
		Focusables.clear();
		FootballPages::Ctx PC;
		PC.Act = [this](const std::string& A) { PageAct(A); };
		PC.Focusables = &Focusables;
		Root->SetContent(SNew(SOverlay) + SOverlay::Slot()[Content] + SOverlay::Slot()[FootballPages::Popup(V.popups.front(), PC)]);
	}
	else
		Root->SetContent(Content);
	// the controller: focus back on the button it was on (or the page's first) once the page is drawn
	if (bWasGamepad && !Focusables.empty())
	{
		TSharedRef<SWidget> To = Focusables.front().second;
		for (const auto& [Key, W] : Focusables)
			if (Key == FocusKey)
			{
				To = W;
				break;
			}
		FSlateApplication::Get().SetUserFocus(0, To, EFocusCause::SetDirectly);
	}
}

void SFootballShell::OpenPage()
{
	if (!Front || !V.screens) return;
	const bool Built = fmgmt::ui::page_built(Here.Section, Here.Screen);
	const std::string Key = Built ? PageKey() : "";
	if (Key.empty() && Opened.empty()) return;
	Opened = Key;
	if (Built) Front->open_page(Here.Section, Here.Screen, Args[Key]);
	else Front->open_page("", "");
}

void SFootballShell::PageAct(const std::string& Action)
{
	if (Action.rfind("go:", 0) == 0)
	{
		// "go:Section/Screen[?key=value;key=value]": that screen, its settings set first
		std::string To = Action.substr(3), Query;
		if (const auto Q = To.find('?'); Q != std::string::npos)
		{
			Query = To.substr(Q + 1);
			To = To.substr(0, Q);
		}
		const auto Slash = To.find('/');
		const std::string Section = To.substr(0, Slash), Screen = Slash == std::string::npos ? "Hub" : To.substr(Slash + 1);
		if (!Query.empty())
		{
			auto& A = Args[Section + "/" + Screen];
			while (!Query.empty())
			{
				const auto Semi = Query.find(';');
				const std::string KV = Query.substr(0, Semi);
				const auto Eq = KV.find('=');
				if (Eq != std::string::npos) A[KV.substr(0, Eq)] = KV.substr(Eq + 1);
				Query = Semi == std::string::npos ? "" : Query.substr(Semi + 1);
			}
			Scrolls[Section + "/" + Screen] = 0;
			Opened.clear(); // the same screen asks again with its new settings
		}
		Go(Section, Screen);
		return;
	}
	if (Action.rfind("arg:", 0) == 0)
	{
		// "arg:key=value;key=value": the page's own settings, then the page again
		auto& A = Args[PageKey()];
		std::string Rest = Action.substr(4);
		while (!Rest.empty())
		{
			const auto Semi = Rest.find(';');
			const std::string KV = Rest.substr(0, Semi);
			const auto Eq = KV.find('=');
			if (Eq != std::string::npos) A[KV.substr(0, Eq)] = KV.substr(Eq + 1);
			Rest = Semi == std::string::npos ? "" : Rest.substr(Semi + 1);
		}
		Scrolls[PageKey()] = 0;
		Opened.clear();
		OpenPage();
		return;
	}
	if (Front && !V.busy) Front->page_act(Action);
	else UE_LOG(LogTemp, Display, TEXT("Shell: %hs not run (busy: %hs)"), Action.c_str(), V.busyText.c_str());
}

// ---------------------------------------------------------------- navigation

void SFootballShell::SetPlace(const Place& P)
{
	Here = P;
	FocusKey.clear();
	OpenPage();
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
	if (!V.screens) return Pick.IsValid() && Pick->Back(); // the start screens: a step back
	if (TrailPos <= 0) return false;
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
	if (Watch.IsValid()) return Watch->HandleKey(Key);
	const auto& Secs = Sections();
	const auto& P = Pills(Here.Section);
	auto OpenPill = [this](const std::string& Sec, const Pill& Pl) { Go(Sec, Pl.Screens.empty() ? Pl.Label : Pl.Screens.front()); };
	if (Key == EKeys::Gamepad_LeftShoulder || Key == EKeys::Gamepad_RightShoulder)
	{
		const int N = static_cast<int>(P.size());
		if (N == 0) return false;
		const int I = (FMath::Max(PillIndex(), 0) + (Key == EKeys::Gamepad_RightShoulder ? 1 : N - 1)) % N;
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
	if (Key == EKeys::Gamepad_Special_Left)
	{
		Go("Home", "To-do"); // the bell
		return true;
	}
	// X and Y: the page's own actions (the action bar names them)
	if ((Key == EKeys::Gamepad_FaceButton_Left || Key == EKeys::Gamepad_FaceButton_Top) && fmgmt::ui::page_built(Here.Section, Here.Screen))
	{
		const std::size_t I = Key == EKeys::Gamepad_FaceButton_Left ? 0 : 1;
		if (I < V.page.face.size() && V.page.face[I].enabled && !V.page.face[I].action.empty()) PageAct(V.page.face[I].action);
		return true;
	}
	return false;
}

// ---------------------------------------------------------------- the top bar

TSharedRef<SWidget> SFootballShell::BuildTopBar()
{
	const fmgmt::ui::Shell& S = V.shell;
	auto Arrow = [this](uint32 Glyph, bool bOn, std::function<void()> Fn) -> TSharedRef<SWidget> {
		return SNew(SBox).WidthOverride(34).HeightOverride(36)
			[
				SNew(SButton).ButtonStyle(RowButton()).IsEnabled(bOn).HAlign(HAlign_Center).VAlign(VAlign_Center).Cursor(EMouseCursor::Hand)
					.OnClicked_Lambda([Fn]() { Fn(); return FReply::Handled(); })
					[
						Icon(Glyph, 16, bOn ? Text : Alpha(Muted, 0.4f))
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
						+ SOverlay::Slot().VAlign(VAlign_Center).Padding(8, 0)
						[
							SNew(SHorizontalBox)
							+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 7, 0)[Icon(SectionIcon(Sec), 14, Cur ? Accent : Muted)]
							+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Label(Sec, 15, EWeight::Semi, Cur ? Text : Muted)]
						]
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

	TSharedRef<SWidget> SaveLoad = SNew(SBox).WidthOverride(44).HeightOverride(36)
		[
			SNew(SButton).ButtonStyle(RowButton()).HAlign(HAlign_Center).VAlign(VAlign_Center).Cursor(EMouseCursor::Hand)
				.ToolTipText(FText::FromString(TEXT("Save and load")))
				.OnClicked_Lambda([this]() { Go("Home", "Saves"); return FReply::Handled(); })
				[
					Icon(Fa::FloppyDisk, 17, Here.Screen == "Saves" ? Accent : Muted)
				]
		];

	// M7: Settings and the Front Office Handbook
	auto TopIcon = [this](uint32 Glyph, const char* Tip, const std::string& Sec, const std::string& Scr) {
		return SNew(SBox).WidthOverride(44).HeightOverride(36)
			[
				SNew(SButton).ButtonStyle(RowButton()).HAlign(HAlign_Center).VAlign(VAlign_Center).Cursor(EMouseCursor::Hand)
					.ToolTipText(FText::FromString(UTF8_TO_TCHAR(Tip)))
					.OnClicked_Lambda([this, Sec, Scr]() { Go(Sec, Scr); return FReply::Handled(); })
					[
						Icon(Glyph, 17, Here.Section == Sec ? Accent : Muted)
					]
			];
	};
	TSharedRef<SWidget> SettingsIcon = TopIcon(Fa::Gear, "Settings", "Settings", "League");
	TSharedRef<SWidget> HandbookIcon = TopIcon(Fa::BookOpen, "Front Office Handbook", "Handbook", "Key dates");

	TSharedRef<SOverlay> Bell = SNew(SOverlay)
		+ SOverlay::Slot()
		[
			SNew(SBox).WidthOverride(44).HeightOverride(36)
			[
				SNew(SButton).ButtonStyle(RowButton()).HAlign(HAlign_Center).VAlign(VAlign_Center).Cursor(EMouseCursor::Hand)
					.ToolTipText(FText::FromString(TEXT("To do")))
					.OnClicked_Lambda([this]() { Go("Home", "To-do"); return FReply::Handled(); })
					[
						Icon(Fa::Bell, 17, S.openTodos > 0 ? Text : Muted)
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
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Label(Stop ? "Stop" : "Continue", 17, EWeight::Semi, AccentSoft)]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(10, 0, 0, 0)[Icon(Stop ? Fa::Stop : Fa::Forward, 14, AccentSoft)]
					]
				]
		];

	return SNew(SBox).HeightOverride(64)
		[
			SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(FootballUI::Tile).Padding(FMargin(12, 0, 16, 0))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Arrow(Fa::ArrowLeft, TrailPos > 0, [this] { Back(); })]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(2, 0, 10, 0)[Arrow(Fa::ArrowRight, TrailPos + 1 < static_cast<int>(Trail.size()), [this] { Forward(); })]
				// the club: badge, name, record and place
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
				[
					SNew(SBox).WidthOverride(40).HeightOverride(40)
					[
						FootballPages::LogoBrush(S.logo, 80) ? FootballPages::Logo(S.logo, 40) // M7: the club's logo
						: StaticCastSharedRef<SWidget>(SNew(SBorder).BorderImage(Rounded(Hex(S.primary), 8)).HAlign(HAlign_Center).VAlign(VAlign_Center)
						[
							Label(S.teamId, 15, EWeight::Bold, FLinearColor::White)
						])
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
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SettingsIcon]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[HandbookIcon]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SaveLoad]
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
	// a screen outside the tabs (the to-do list, save and load): its name after a divider
	if (Cur < 0)
	{
		Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 14, 0)[Divider(22)];
		Row->AddSlot().AutoWidth().VAlign(VAlign_Center)[TabPill(Here.Screen == "Saves" ? "Save and load" : Here.Screen == "To-do" ? "To do" : Here.Screen, true, [] {}, true)];
		return Row;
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
	if (fmgmt::ui::page_built(Here.Section, Here.Screen))
	{
		if (V.page.section != Here.Section || V.page.screen != Here.Screen) return BuildPlaceholder(Here.Section + "  ·  " + Here.Screen, "Opening...");
		FootballPages::Ctx C;
		C.Act = [this](const std::string& A) { PageAct(A); };
		C.Scroll = &Scrolls[PageKey()];
		C.Focusables = &Focusables;
		return FootballPages::Build(V.page, C);
	}
	if (Here.Screen != "Hub")
	{
		const auto& P = Pills(Here.Section);
		const bool Built = PillIndex() >= 0 && !P[PillIndex()].Screens.empty();
		return BuildPlaceholder(Here.Section + "  ·  " + Here.Screen,
			Built ? "Built in the prototype; it comes to Unreal one screen at a time (plan step 6)."
				  : "Not built yet: the prototype doesn't have this screen either.");
	}
	// the overviews (Home: This week), drawn as the prototype draws them
	FootballHubs::Nav N;
	N.Go = [this](const std::string& Sec, const std::string& Scr) { Go(Sec, Scr); };
	N.Front = Front;
	return FootballHubs::Build(Here.Section, V, N);
}

// ---------------------------------------------------------------- the action bar: the prompts for the device in use

TSharedRef<SWidget> SFootballShell::BuildActionBar()
{
	// the device's button pictures (Kenney's Input Prompts), the key's name in a chip if a picture is missing
	const FootballUI::EPad Dev = Pad;
	auto Prompt = [Dev](std::initializer_list<const char*> Keys, const std::string& What) -> TSharedRef<SWidget> {
		TSharedRef<SHorizontalBox> P = SNew(SHorizontalBox);
		for (const char* K : Keys)
		{
			if (const FSlateBrush* B = PromptBrush(Dev, K, 26)) P->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 2, 0)[SNew(SImage).Image(B)];
			else P->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 4, 0)[Chip(Dev == FootballUI::EPad::PlayStation && std::string(K) == "VIEW" ? "CREATE" : K, Raised, Text, 0, 11)];
		}
		P->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(4, 0, 18, 0)[Label(What, 13, EWeight::Regular, Muted)];
		return P;
	};
	TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox);
	// the last page command's note, for a few seconds
	Row->AddSlot().FillWidth(1.f).VAlign(VAlign_Center)[Label(Toast, 13, EWeight::Semi, AccentSoft)];
	const bool OnPage = fmgmt::ui::page_built(Here.Section, Here.Screen) && V.page.screen == Here.Screen;
	if (bWasGamepad)
	{
		Row->AddSlot().AutoWidth()[Prompt({"A"}, "Select")];
		if (OnPage)
			for (std::size_t i = 0; i < V.page.face.size() && i < 2; ++i)
				if (V.page.face[i].enabled) Row->AddSlot().AutoWidth()[Prompt({i ? "Y" : "X"}, V.page.face[i].label)];
		Row->AddSlot().AutoWidth()[Prompt({"B"}, "Back")];
		Row->AddSlot().AutoWidth()[Prompt({"LB", "RB"}, "Tabs")];
		Row->AddSlot().AutoWidth()[Prompt({"LT", "RT"}, "Sections")];
		Row->AddSlot().AutoWidth()[Prompt({"VIEW"}, "To do")];
		Row->AddSlot().AutoWidth()[Prompt({"MENU"}, bStepping ? "Stop" : "Continue")];
	}
	else
	{
		Row->AddSlot().AutoWidth()[Prompt({"ESC"}, "Back")];
		Row->AddSlot().AutoWidth()[Prompt({"CLICK"}, OnPage ? "Choose" : "Open a panel")];
	}
	return SNew(SBox).HeightOverride(34).Padding(FMargin(24, 0)).VAlign(VAlign_Center)[Row];
}
