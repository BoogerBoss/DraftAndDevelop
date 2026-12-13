#include "FootballFrontWidget.h"

#include <cctype>
#include <map>

#include "FootballFrontDirector.h"
#include "FootballPages.h"

#include "Framework/Application/SlateApplication.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

using namespace FootballUI;

namespace
{
namespace Ic
{
constexpr uint32 Football = 0xf44e, Play = 0xf04b, Plus = 0xf067, Folder = 0xf07c, Power = 0xf011, Chevron = 0xf054, Globe = 0xf0ac,
				 Bolt = 0xf0e7, Disk = 0xf0c7, Check = 0xf00c, Hourglass = 0xf254, Warn = 0xf06a;
}

// A tile that is its own button: the fill and edge come from the button style (hover lights it), the chosen one has
// the accent edge. Styles are kept for the run (a button holds a pointer to its style).
const FButtonStyle* TileStyle(bool bOn, float Radius)
{
	static std::map<std::pair<bool, int>, FButtonStyle> Styles;
	const std::pair<bool, int> K{bOn, static_cast<int>(Radius)};
	auto It = Styles.find(K);
	if (It != Styles.end()) return &It->second;
	FButtonStyle B;
	const FSlateBrush* N = bOn ? Rounded(Raised, Radius, Accent, 2.f) : Rounded(Tile, Radius, Edge, 1.f);
	const FSlateBrush* H = bOn ? N : Rounded(Mix(Tile, Raised, 0.6f), Radius, Mix(Edge, Accent, 0.35f), 1.f);
	const FSlateBrush* P = bOn ? Rounded(Mix(Raised, Accent, 0.15f), Radius, Accent, 2.f) : Rounded(Raised, Radius, Accent, 1.f);
	B.SetNormal(*N).SetHovered(*H).SetPressed(*P).SetDisabled(*Rounded(Alpha(Tile, 0.6f), Radius, Edge, 1.f));
	B.SetNormalPadding(FMargin(0)).SetPressedPadding(FMargin(0));
	return &Styles.emplace(K, B).first->second;
}

TSharedRef<SWidget> TileButton(bool bOn, float Radius, std::function<void()> OnClick, TSharedRef<SWidget> Content, bool bEnabled = true)
{
	return SNew(SButton)
		.ButtonStyle(TileStyle(bOn, Radius))
		.IsFocusable(false) // the screen keeps the focus: the D-pad is ours, not Slate's navigation
		.IsEnabled(bEnabled)
		.Cursor(EMouseCursor::Hand)
		.ContentPadding(0)
		.OnClicked_Lambda([OnClick]() { if (OnClick) OnClick(); return FReply::Handled(); })
		[
			Content
		];
}

// A small button (Load, Start with ...): primary = accent fill.
TSharedRef<SWidget> SmallButton(const std::string& S, std::function<void()> OnClick, bool bPrimary = false, float Px = 14, float Height = 34, bool bEnabled = true)
{
	const FLinearColor Fill = bPrimary ? Accent : Raised;
	return SNew(SButton)
		.ButtonStyle(PlainButton())
		.IsFocusable(false)
		.IsEnabled(bEnabled)
		.Cursor(EMouseCursor::Hand)
		.ContentPadding(0)
		.OnClicked_Lambda([OnClick]() { if (OnClick) OnClick(); return FReply::Handled(); })
		[
			SNew(SBox).MinDesiredHeight(Height)
			[
				SNew(SBorder).BorderImage(Rounded(bEnabled ? Fill : Alpha(Raised, 0.5f), 8, bPrimary ? Accent : Edge, 1))
					.Padding(FMargin(16, FMath::Max(4.f, (Height - Px * 1.4f) / 2.f))).HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					Label(S, Px, EWeight::Semi, bPrimary ? OnAccent : Text)
				]
			]
		];
}

// A rounded square with an icon in it (the menu's and the cards' marks).
TSharedRef<SWidget> IconSquare(uint32 Icon, float Px, bool bOn)
{
	return SNew(SBox).WidthOverride(Px).HeightOverride(Px)
		[
			SNew(SBorder).BorderImage(Rounded(bOn ? Accent : AccentDeep, Px * 0.23f)).HAlign(HAlign_Center).VAlign(VAlign_Center).Padding(0)
			[
				FootballUI::Icon(Icon, Px * 0.4f, bOn ? FLinearColor::White : AccentSoft)
			]
		];
}

// The team badge: the primary colour with the secondary as a band along the bottom, the team's id in it.
TSharedRef<SWidget> Badge(const fmgmt::FrontTeam* T, const std::string& Id, float Px, float FontPx)
{
	if (T && FootballPages::LogoBrush(T->logo, FMath::RoundToInt(Px * 2))) return FootballPages::Logo(T->logo, Px); // M7: the logo
	const FLinearColor P = T && !T->primary.empty() ? Hex(T->primary) : Raised;
	const FLinearColor S = T && !T->secondary.empty() ? Hex(T->secondary) : Edge;
	const float R = Px * 0.24f;
	return SNew(SBox).WidthOverride(Px).HeightOverride(Px)
		[
			SNew(SBorder).BorderImage(Rounded(S, R)).Padding(FMargin(0, 0, 0, FMath::Max(2.f, Px / 13.f)))
			[
				SNew(SBorder).BorderImage(Rounded(P, R)).HAlign(HAlign_Center).VAlign(VAlign_Center).Padding(0)
				[
					Label(Id, FontPx, EWeight::Bold, FLinearColor::White)
				]
			]
		];
}

std::string Thousands(int N)
{
	std::string S = std::to_string(N);
	for (int i = static_cast<int>(S.size()) - 3; i > 0; i -= 3) S.insert(static_cast<std::size_t>(i), ",");
	return S;
}

std::string RoofWords(const std::string& Roof)
{
	if (Roof == "open") return "open air";
	if (Roof == "dome") return "a dome";
	if (Roof == "retractable") return "a retractable roof";
	if (Roof == "canopy") return "a canopy roof";
	return Roof;
}

std::string Capital(std::string S)
{
	if (!S.empty()) S[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(S[0])));
	return S;
}

// A thin line across (the panels' row rules).
TSharedRef<SWidget> Rule(float Alpha_ = 1.f)
{
	return SNew(SBox).HeightOverride(1)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Alpha(Edge, Alpha_)).Padding(0)];
}

bool IsUp(const FKey& K) { return K == EKeys::Gamepad_DPad_Up || K == EKeys::Gamepad_LeftStick_Up || K == EKeys::Up; }
bool IsDown(const FKey& K) { return K == EKeys::Gamepad_DPad_Down || K == EKeys::Gamepad_LeftStick_Down || K == EKeys::Down; }
bool IsLeft(const FKey& K) { return K == EKeys::Gamepad_DPad_Left || K == EKeys::Gamepad_LeftStick_Left || K == EKeys::Left; }
bool IsRight(const FKey& K) { return K == EKeys::Gamepad_DPad_Right || K == EKeys::Gamepad_LeftStick_Right || K == EKeys::Right; }
bool IsAccept(const FKey& K) { return K == EKeys::Gamepad_FaceButton_Bottom || K == EKeys::Enter || K == EKeys::SpaceBar; }
bool IsBack(const FKey& K) { return K == EKeys::Gamepad_FaceButton_Right || K == EKeys::Escape; }
} // namespace

// ---------------------------------------------------------------- set-up and input

void SFootballFront::Construct(const FArguments& InArgs)
{
	Front = InArgs._Front;
	Leagues = fmgmt::league_choices(AFootballFrontDirector::DataDir(), LeaguesError);
	// checks: -FootballFrontStep=league|team (with -FootballLeague=<id> -FootballTeam=<id>) opens that step for a shot
	const TCHAR* Cmd = FCommandLine::Get();
	FString StepArg, LeagueArg, TeamArg;
	if (FParse::Value(Cmd, TEXT("FootballLeague="), LeagueArg))
		for (int i = 0; i < static_cast<int>(Leagues.size()); ++i)
			if (Leagues[i].id == TCHAR_TO_UTF8(*LeagueArg)) LeagueSel = i;
	if (FParse::Value(Cmd, TEXT("FootballTeam="), TeamArg) && LeagueSel < static_cast<int>(Leagues.size()))
		for (int i = 0; i < static_cast<int>(Leagues[LeagueSel].teams.size()); ++i)
			if (Leagues[LeagueSel].teams[i].id == TCHAR_TO_UTF8(*TeamArg)) TeamSel = i;
	if (FParse::Value(Cmd, TEXT("FootballFrontStep="), StepArg))
	{
		if (StepArg == TEXT("league")) Step = EStep::League;
		if (StepArg == TEXT("team")) Step = EStep::Team;
		if (StepArg == TEXT("setup")) Step = EStep::Setup;
		FString SetupStep; // -FootballFrontSetup=<step>: the setup's step for the shot
		if (FParse::Value(Cmd, TEXT("FootballFrontSetup="), SetupStep)) SetupArgs["step"] = TCHAR_TO_UTF8(*SetupStep);
		if (StepArg == TEXT("saves")) Zone = 1;
	}
	bPressOnce = FParse::Param(Cmd, TEXT("FootballFrontStepGo")); // the check presses A once (the step's choice)
	CrashNote = AFootballFrontDirector::CrashNote();
	ChildSlot
	[
		SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Ground).Padding(0)
		[
			SAssignNew(Body, SBox)
		]
	];
	Rebuild();
}

void SFootballFront::SetPad(FootballUI::EPad P)
{
	if (P == Pad) return;
	Pad = P;
	bDirty = true;
}

void SFootballFront::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
	if (Front && Front->version() != Shown) bDirty = true;
	if (bDirty) Rebuild();
	if (bPressOnce && !V.busy && (InCurrentTime > 2.0))
	{
		bPressOnce = false;
		UE_LOG(LogTemp, Display, TEXT("FootballFrontStepGo: pressing A"));
		HandleKey(EKeys::Gamepad_FaceButton_Bottom);
	}
	// the screen holds the focus (its tiles don't take it), so the D-pad and A come here
	if (FSlateApplication::IsInitialized() && !HasAnyUserFocusOrFocusedDescendants())
		FSlateApplication::Get().SetUserFocus(0, SharedThis(this), EFocusCause::SetDirectly);
}

FReply SFootballFront::OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey K = InKeyEvent.GetKey();
	if (HandleKey(K)) return FReply::Handled();
	if (IsBack(K) && Back()) return FReply::Handled();
	return SCompoundWidget::OnKeyDown(MyGeometry, InKeyEvent);
}

bool SFootballFront::HandleKey(const FKey& Key)
{
	if (Working()) return false;
	if (IsUp(Key)) Move(0, -1);
	else if (IsDown(Key)) Move(0, 1);
	else if (IsLeft(Key)) Move(-1, 0);
	else if (IsRight(Key)) Move(1, 0);
	else if (IsAccept(Key)) Choose();
	else return false;
	bDirty = true;
	return true;
}

bool SFootballFront::Back()
{
	if (Working()) return false;
	Note.clear();
	bDirty = true;
	if (Step == EStep::Team && !(V.ready && !V.chosen && Leagues.size() < 2)) { Step = EStep::Setup; return true; }
	if (Step == EStep::Setup) { Step = EStep::League; return true; }
	if (Step == EStep::League) { Step = EStep::Start; return true; }
	if (Step == EStep::Start && Zone == 1) { Zone = 0; return true; }
	return false;
}

bool SFootballFront::Working() const
{
	return V.busy && (V.busyText.rfind("Loading", 0) == 0 || V.busyText.rfind("Building", 0) == 0 || V.busyText.rfind("Setting up", 0) == 0);
}

const fmgmt::FrontLeagueChoice* SFootballFront::League() const
{
	return LeagueSel >= 0 && LeagueSel < static_cast<int>(Leagues.size()) ? &Leagues[LeagueSel] : nullptr;
}

const fmgmt::FrontTeam* SFootballFront::TeamById(const std::string& Id) const
{
	for (const auto& L : Leagues)
		for (const auto& T : L.teams)
			if (T.id == Id) return &T;
	return nullptr;
}

std::vector<SFootballFront::MenuItem> SFootballFront::Menu() const
{
	std::vector<MenuItem> M;
	fmgmt::Front* F = Front;
	const fmgmt::ui::SaveRow* Newest = nullptr;
	int Readable = 0;
	for (const auto& S : V.saves)
		if (S.ok && Readable++ == 0) Newest = &S;
	if (Newest)
	{
		const std::string Path = Newest->path;
		M.push_back({Ic::Play, "Continue", Newest->team + ", " + Newest->date + "  \xc2\xb7  " + Newest->name, true, [F, Path] { F->load_game(Path); }});
	}
	SFootballFront* Self = const_cast<SFootballFront*>(this);
	M.push_back({Ic::Plus, "New franchise", "Pick a league, then your team", !Leagues.empty(), [Self] {
		Self->Step = EStep::League;
		Self->Note.clear();
	}});
	M.push_back({Ic::Folder, "Load a save", Readable ? std::to_string(Readable) + (Readable == 1 ? " save" : " saves") : "No saves yet", Readable > 0, [Self] {
		Self->Zone = 1;
		Self->SaveSel = 0;
	}});
	if (!GIsEditor) M.push_back({Ic::Power, "Quit", "Back to the desktop", true, [] { FPlatformMisc::RequestExit(false, TEXT("FootballQuit")); }});
	return M;
}

void SFootballFront::Move(int Dx, int Dy)
{
	Note.clear();
	if (Step == EStep::Start)
	{
		if (Zone == 0)
		{
			const int N = static_cast<int>(Menu().size());
			if (Dy) MenuSel = FMath::Clamp(MenuSel + Dy, 0, N - 1);
			if (Dx > 0 && !V.saves.empty()) Zone = 1;
		}
		else
		{
			if (Dy) SaveSel = FMath::Clamp(SaveSel + Dy, 0, static_cast<int>(V.saves.size()) - 1);
			if (Dx < 0) Zone = 0;
		}
		return;
	}
	if (Step == EStep::League)
	{
		if (Dx) LeagueSel = FMath::Clamp(LeagueSel + Dx, 0, static_cast<int>(Leagues.size()) - 1);
		return;
	}
	if (Step == EStep::Setup) return; // the setup page's buttons (the mouse; a controller path is to do)
	// the team grid: four division columns, the divisions in blocks of four down the screen
	const fmgmt::FrontLeagueChoice* L = League();
	if (!L || L->teams.empty()) return;
	const int Cols = FMath::Min(4, FMath::Max(1, L->divisions));
	std::vector<std::pair<int, int>> Pos; // (column, row) per team
	int Div = -1, InDiv = 0, PerDiv = 1;
	std::string Last;
	for (const auto& T : L->teams)
	{
		const std::string Key = T.conference + "/" + T.division;
		if (Key != Last) { ++Div; InDiv = 0; Last = Key; }
		PerDiv = FMath::Max(PerDiv, InDiv + 1);
		Pos.push_back({Div % Cols, Div / Cols * 100 + InDiv++});
	}
	// rows run on across the blocks: block b's row k is b * PerDiv + k
	for (auto& P : Pos) P.second = P.second / 100 * PerDiv + P.second % 100;
	TeamSel = FMath::Clamp(TeamSel, 0, static_cast<int>(Pos.size()) - 1);
	const auto [C, R] = Pos[TeamSel];
	for (int i = 0; i < static_cast<int>(Pos.size()); ++i)
		if (Pos[i].first == C + Dx && Pos[i].second == R + Dy)
		{
			TeamSel = i;
			return;
		}
}

void SFootballFront::Choose()
{
	Note.clear();
	if (Step == EStep::Start)
	{
		if (Zone == 0)
		{
			const auto M = Menu();
			if (MenuSel >= 0 && MenuSel < static_cast<int>(M.size()) && M[MenuSel].bEnabled && M[MenuSel].Do) M[MenuSel].Do();
		}
		else if (SaveSel >= 0 && SaveSel < static_cast<int>(V.saves.size()))
		{
			if (V.saves[SaveSel].ok) Front->load_game(V.saves[SaveSel].path);
			else Note = "That save can't be read.";
		}
		return;
	}
	if (Step == EStep::League)
	{
		if (League())
		{
			Step = EStep::Setup; // M7: the setup between the league and the team
			if (SetupArgs["config"] != League()->id) SetupArgs = {{"config", League()->id}, {"hints", V.app.hintsForNewSaves ? "on" : "off"}};
			TeamSel = FMath::Clamp(TeamSel, 0, static_cast<int>(League()->teams.size()) - 1);
		}
		return;
	}
	if (Step == EStep::Setup) return;
	StartWith(TeamSel);
}

void SFootballFront::StartWith(int TeamIndex)
{
	const fmgmt::FrontLeagueChoice* L = League();
	if (!L || TeamIndex < 0 || TeamIndex >= static_cast<int>(L->teams.size()) || !Front) return;
	// a league already built with these teams (a check built it): pick the team in it; else build this league first
	bool Built = V.ready && !V.chosen && V.teams.size() == L->teams.size();
	for (std::size_t i = 0; Built && i < V.teams.size(); ++i) Built = V.teams[i].id == L->teams[i].id;
	if (!Built)
	{
		fmgmt::FrontOptions O;
		O.config = L->id;
		O.dataDir = AFootballFrontDirector::DataDir();
		const fmgmt::ui::SetupChoice Ch = fmgmt::ui::setup_choice(SetupArgs, V.app.hintsForNewSaves); // M7
		O.seed = Ch.seed;
		O.rules = Ch.rules;
		O.leaguePreset = Ch.leaguePreset;
		O.difficulty = Ch.difficulty;
		O.hints = Ch.hints;
		if (!Ch.name.empty()) O.name = Ch.name;
		Front->new_league(O);
	}
	CrashNote.clear();
	Front->choose_team(L->teams[TeamIndex].id);
	bDirty = true;
}

// ---------------------------------------------------------------- drawing

void SFootballFront::Rebuild()
{
	bDirty = false;
	if (!Front || !Body.IsValid()) return;
	V = Front->snapshot();
	Shown = V.version;
	// a league built without a pick (a check, or a save without a team): the team step for its league
	if (V.ready && !V.chosen && !V.busy && Step != EStep::Team)
		for (int i = 0; i < static_cast<int>(Leagues.size()); ++i)
			if (Leagues[i].teams.size() == V.teams.size() && !V.teams.empty() && Leagues[i].teams.front().id == V.teams.front().id)
			{
				LeagueSel = i;
				Step = EStep::Team;
			}
	MenuSel = FMath::Clamp(MenuSel, 0, FMath::Max(0, static_cast<int>(Menu().size()) - 1));
	SaveSel = FMath::Clamp(SaveSel, 0, FMath::Max(0, static_cast<int>(V.saves.size()) - 1));
	if (V.saves.empty()) Zone = 0;
	SaveFocus.Reset();
	TSharedRef<SWidget> Page = Step == EStep::Start ? BuildStart() : Step == EStep::League ? BuildLeague() : Step == EStep::Setup ? BuildSetup() : BuildTeam();
	Body->SetContent(Page);
	if (Step == EStep::Start && Zone == 1 && SaveScroll.IsValid() && SaveFocus.IsValid())
		SaveScroll->ScrollDescendantIntoView(SaveFocus, false, EDescendantScrollDestination::IntoView);
}

TSharedRef<SWidget> SFootballFront::BuildTop()
{
	// the mark, then (in a new franchise) where you are: 1 League — 2 Your team
	TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[IconSquare(Ic::Football, 34, true)]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(12, 0, 0, 0)
		[
			SNew(STextBlock).Text(T("FOOTBALL")).Font(Font(14, EWeight::Bold, 180)).ColorAndOpacity(FSlateColor(Text))
		]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(12, 0, 0, 0)[Label("Franchise", 14, EWeight::Regular, Muted)]
		+ SHorizontalBox::Slot().FillWidth(1.f)[SNew(SSpacer)];
	if (Step != EStep::Start)
	{
		const int On = Step == EStep::League ? 0 : Step == EStep::Setup ? 1 : 2;
		const char* Names[] = {"League", "Setup", "Your team"};
		for (int i = 0; i < 3; ++i)
		{
			if (i) Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(10, 0)[SNew(SBox).WidthOverride(36).HeightOverride(1)[SNew(SBorder).BorderImage(Solid()).BorderBackgroundColor(Edge)]];
			const bool bDone = i < On, bNow = i == On;
			TSharedRef<SWidget> Mark = bDone ? FootballUI::Icon(Ic::Check, 11, AccentSoft) : Label(std::to_string(i + 1), 12, EWeight::Semi, bNow ? FLinearColor::White : Muted);
			Row->AddSlot().AutoWidth().VAlign(VAlign_Center)
			[
				SNew(SBox).WidthOverride(24).HeightOverride(24)
				[
					SNew(SBorder).BorderImage(Rounded(bNow ? Accent : bDone ? AccentDeep : FLinearColor::Transparent, 12, bNow ? Accent : bDone ? AccentDeep : Edge, 1))
						.HAlign(HAlign_Center).VAlign(VAlign_Center).Padding(0)[Mark]
				]
			];
			Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(8, 0, 0, 0)[Label(Names[i], 14, EWeight::Regular, bNow ? Text : Muted)];
		}
	}
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[SNew(SBox).HeightOverride(63).Padding(FMargin(36, 0)).VAlign(VAlign_Center)[Row]]
		+ SVerticalBox::Slot().AutoHeight()[Rule()];
}

TSharedRef<SWidget> SFootballFront::BuildBar(const std::string& Left, std::initializer_list<std::pair<const char*, const char*>> Prompts)
{
	// the bottom bar: a note on the left, the prompts for the device in use on the right
	const bool bPad = Pad != EPad::Keyboard;
	TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox) + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Label(Left, 14, EWeight::Regular, Muted)];
	for (const auto& [Btn, What] : Prompts)
	{
		std::string Key = Btn;
		if (!bPad) Key = Key == "A" ? "ENTER" : Key == "B" ? "ESC" : Key == "DPAD" ? "ARROWS" : Key;
		TSharedRef<SWidget> Pic = SNullWidget::NullWidget;
		if (const FSlateBrush* B = PromptBrush(Pad, Key, 24)) Pic = SNew(SImage).Image(B);
		else Pic = Chip(Key, Raised, Text, 0, 11);
		Row->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(26, 0, 8, 0)[Pic];
		Row->AddSlot().AutoWidth().VAlign(VAlign_Center)[Label(What, 14, EWeight::Regular, Muted)];
	}
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[Rule()]
		+ SVerticalBox::Slot().AutoHeight()[SNew(SBox).HeightOverride(51).Padding(FMargin(36, 0)).VAlign(VAlign_Center)[Row]];
}

// ---------------------------------------------------------------- the start screen

TSharedRef<SWidget> SFootballFront::BuildStart()
{
	fmgmt::Front* F = Front;
	SFootballFront* Self = this;

	// --- left: the welcome and the menu (or, while a save loads, how far the replay has got)
	TSharedRef<SVerticalBox> Left = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(STextBlock).Text(T("FRANCHISE")).Font(Font(13, EWeight::Semi, 300)).ColorAndOpacity(FSlateColor(AccentSoft))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 8, 0, 14)[Label("Run the club.", 64, EWeight::Bold)]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 36)
		[
			Label("The sim plays every game in the league; you can play your own on the field. Everything you don't handle, your staff do.", 17, EWeight::Regular, Muted, true)
		];
	if (Working())
	{
		// "Loading Cleveland Iron, Apr 23 2028: replaying, now at Sep 27 2027"
		std::string What = V.busyText, Where;
		if (const std::size_t C = What.find(": "); C != std::string::npos)
		{
			Where = What.substr(C + 2);
			What = What.substr(0, C);
		}
		if (!Where.empty()) Where[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(Where[0])));
		Left->AddSlot().AutoHeight()
		[
			SNew(SBorder).BorderImage(Rounded(Raised, 12, Accent, 2)).Padding(FMargin(18, 16))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[IconSquare(Ic::Hourglass, 44, true)]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center).Padding(16, 0, 0, 0)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()[Label(What + "...", 19, EWeight::Semi, Text, true)]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)[Label(Where.empty() ? "Getting started" : Where, 14, EWeight::Regular, AccentSoft)]
				]
			]
		];
		Left->AddSlot().AutoHeight().Padding(0, 12, 0, 0)
			[Label("Loading replays the league from its first day, so a long save takes a little while.", 14, EWeight::Regular, Muted, true)];
	}
	else
	{
		const auto M = Menu();
		for (int i = 0; i < static_cast<int>(M.size()); ++i)
		{
			const bool bOn = Zone == 0 && i == MenuSel;
			const auto Do = M[i].Do;
			const bool bEnabled = M[i].bEnabled;
			Left->AddSlot().AutoHeight().Padding(0, 0, 0, 12)
			[
				TileButton(bOn, 12, [Self, i, Do, bEnabled] {
					Self->Zone = 0;
					Self->MenuSel = i;
					Self->bDirty = true;
					if (bEnabled && Do) Do();
				},
					SNew(SBox).Padding(FMargin(18, 14))
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[IconSquare(M[i].Icon, 44, bOn)]
						+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center).Padding(16, 0, 0, 0)
						[
							SNew(SVerticalBox)
							+ SVerticalBox::Slot().AutoHeight()[Label(M[i].Title, 19, EWeight::Semi, bEnabled ? Text : Muted)]
							+ SVerticalBox::Slot().AutoHeight().Padding(0, 3, 0, 0)[Label(M[i].Sub, 14, EWeight::Regular, Muted)]
						]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[FootballUI::Icon(Ic::Chevron, 14, bOn ? AccentSoft : Edge)]
					])
			];
		}
	}
	if (!CrashNote.empty()) // M7: a crash last time; the report stayed on this computer
		Left->AddSlot().AutoHeight().Padding(0, 8, 0, 0)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Top).Padding(0, 2, 8, 0)[FootballUI::Icon(Ic::Warn, 14, Warn)]
			+ SHorizontalBox::Slot().FillWidth(1.f)[Label(CrashNote, 14, EWeight::Regular, Warn, true)]
		];
	if (!V.error.empty() || !Note.empty() || !LeaguesError.empty())
	{
		const std::string E = !Note.empty() ? Note : !V.error.empty() ? V.error : "Leagues: " + LeaguesError;
		Left->AddSlot().AutoHeight().Padding(0, 8, 0, 0)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Top).Padding(0, 2, 8, 0)[FootballUI::Icon(Ic::Warn, 14, Bad)]
			+ SHorizontalBox::Slot().FillWidth(1.f)[Label(E, 14, EWeight::Regular, Bad, true)]
		];
	}

	// --- right: your saves, newest first
	TSharedRef<SVerticalBox> Rows = SNew(SVerticalBox);
	std::map<std::string, int> Sizes; // config -> teams
	for (const auto& L : Leagues) Sizes[L.id] = static_cast<int>(L.teams.size());
	for (int i = 0; i < static_cast<int>(V.saves.size()); ++i)
	{
		const fmgmt::ui::SaveRow& S = V.saves[i];
		const bool bOn = Zone == 1 && i == SaveSel;
		const fmgmt::FrontTeam* Tm = TeamById(S.teamId);
		std::string Sub = S.ok ? S.team : "Can't be read (an older or damaged save)";
		if (S.ok && !S.summary.empty()) Sub += "  \xc2\xb7  " + S.summary;
		const std::string Path = S.path;
		const bool bOk = S.ok;
		const auto Load = [F, Path, bOk, Self, i] {
			Self->Zone = 1;
			Self->SaveSel = i;
			Self->bDirty = true;
			if (bOk) F->load_game(Path);
		};
		TSharedRef<SHorizontalBox> Line = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 14, 0)[Badge(Tm, S.teamId.empty() ? "?" : S.teamId, 38, 13)];
		TSharedRef<SHorizontalBox> NameRow = SNew(SHorizontalBox) + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Label(S.name, 16, EWeight::Semi, bOk ? Text : Muted)];
		if (i == 0) NameRow->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(10, 0, 0, 0)[Chip("Latest", AccentDeep, AccentSoft, 0, 12)];
		Line->AddSlot().FillWidth(1.f).VAlign(VAlign_Center)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()[NameRow]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 2, 0, 0)[Label(Sub, 14, EWeight::Regular, Muted)]
		];
		Line->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(12, 0, 0, 0)[SNew(SBox).WidthOverride(118)[Label(S.date, 14, EWeight::Regular, Muted)]];
		const auto Sz = Sizes.find(S.config);
		Line->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 14, 0)
			[SNew(SBox).WidthOverride(80).HAlign(HAlign_Center)[Chip(Sz != Sizes.end() ? std::to_string(Sz->second) + " teams" : S.config, Raised, Muted, 0, 12)]];
		Line->AddSlot().AutoWidth().VAlign(VAlign_Center)[SmallButton("Load", Load, bOn, 14, 34, bOk)];
		TSharedRef<SWidget> RowW = SNew(SButton).ButtonStyle(RowButton()).IsFocusable(false).Cursor(EMouseCursor::Hand).ContentPadding(0)
			.OnClicked_Lambda([Self, i]() { Self->Zone = 1; Self->SaveSel = i; Self->bDirty = true; return FReply::Handled(); })
			[
				SNew(SBorder).BorderImage(bOn ? Rounded(Alpha(Accent, 0.10f), 0, Accent, 2) : Rounded(FLinearColor::Transparent, 0)).Padding(FMargin(22, 12))[Line]
			];
		if (bOn) SaveFocus = RowW;
		Rows->AddSlot().AutoHeight()[Rule()];
		Rows->AddSlot().AutoHeight()[RowW];
	}
	if (V.saves.empty())
	{
		Rows->AddSlot().AutoHeight()[Rule()];
		Rows->AddSlot().AutoHeight().Padding(22, 18)
			[Label("No saves yet. Once you're running a club, the disk icon in the top bar saves it.", 15, EWeight::Regular, Muted, true)];
	}
	TSharedRef<SWidget> Saves = SNew(SBorder).BorderImage(Rounded(Tile, 14, Edge, 1)).Padding(0)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(22, 18, 22, 12)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[FootballUI::Icon(Ic::Disk, 14, Accent)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Caps("Your saves", AccentSoft, 12)]
				+ SHorizontalBox::Slot().FillWidth(1.f)[SNew(SSpacer)]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Label(V.saves.empty() ? "" : "newest first", 13, EWeight::Regular, Muted)]
			]
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(SBox).MaxDesiredHeight(470)
				[
					SAssignNew(SaveScroll, SScrollBox) + SScrollBox::Slot()[Rows]
				]
			]
			+ SVerticalBox::Slot().AutoHeight()[Rule()]
			+ SVerticalBox::Slot().AutoHeight().Padding(22, 14, 22, 18)
			[
				Label("Loading replays the league from its first day, so a long save takes a little while; the menu shows the date it has reached.", 13, EWeight::Regular, Muted, true)
			]
		];

	std::string Where = "Saves are in Saved/FootballSaves";
	if (!V.savesDir.empty()) Where = "Saves are in " + V.savesDir;
	const bool bSaves = Zone == 1;
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[BuildTop()]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(96, 86, 96, 24)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(0.42f).VAlign(VAlign_Top)[SNew(SBox).MaxDesiredWidth(520)[Left]]
			+ SHorizontalBox::Slot().FillWidth(0.08f)[SNew(SSpacer)]
			+ SHorizontalBox::Slot().FillWidth(0.58f).VAlign(VAlign_Top)[Saves]
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			Working() ? BuildBar(Where, {}) : bSaves ? BuildBar(Where, {{"A", "Load"}, {"DPAD", "Move"}, {"B", "Back"}}) : BuildBar(Where, {{"A", "Choose"}, {"DPAD", "Move"}})
		];
}

// ---------------------------------------------------------------- new franchise: the league

TSharedRef<SWidget> SFootballFront::BuildLeague()
{
	SFootballFront* Self = this;
	TSharedRef<SHorizontalBox> Cards = SNew(SHorizontalBox);
	for (int i = 0; i < static_cast<int>(Leagues.size()); ++i)
	{
		const fmgmt::FrontLeagueChoice& L = Leagues[i];
		const bool bOn = i == LeagueSel;
		const int N = static_cast<int>(L.teams.size());
		const bool bBig = N >= 20;
		const std::string Title = bBig ? "Full league" : N <= 12 ? "Small league" : L.name;
		std::string Sub = std::to_string(N) + " teams in " + std::to_string(L.divisions) + " divisions, ";
		Sub += L.games == 2 * (N - 1) ? "everyone twice" : L.conferences == 2 ? "two conferences" : std::to_string(L.conferences) + " conferences";
		const std::string Blurb = bBig ? "The whole league, across " + L.reach + ". Simming a season takes longest."
								: N <= 12 ? "The same game in miniature: quicker seasons, a good first look." : L.description;
		TSharedRef<SVerticalBox> Facts = SNew(SVerticalBox);
		const std::pair<std::string, std::string> Rows[] = {{"Season", std::to_string(L.games) + " games"},
			{"Playoffs", std::to_string(L.playoffTeams) + " teams"}, {"Trade deadline", "week " + std::to_string(L.deadlineWeek)}};
		for (const auto& [K, Val] : Rows)
		{
			Facts->AddSlot().AutoHeight()[Rule()];
			Facts->AddSlot().AutoHeight().Padding(0, 11)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().FillWidth(1.f)[Label(K, 15, EWeight::Regular, Muted)]
				+ SHorizontalBox::Slot().AutoWidth()[Label(Val, 15, EWeight::Semi)]
			];
		}
		Cards->AddSlot().AutoWidth().Padding(i ? 40 : 0, 0, 0, 0)
		[
			SNew(SBox).WidthOverride(520)
			[
				TileButton(bOn, 14, [Self, i] {
					// a click on the chosen card goes on; on another, chooses it
					if (Self->LeagueSel == i) Self->Choose();
					Self->LeagueSel = i;
					Self->bDirty = true;
				},
					SNew(SBox).Padding(FMargin(32, 30))
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left)[IconSquare(bBig ? Ic::Globe : Ic::Bolt, 56, bOn)]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 22, 0, 6)[Label(Title, 30, EWeight::Bold)]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 22)[Label(Sub, 16, EWeight::Regular, Muted, true)]
						+ SVerticalBox::Slot().AutoHeight()[Facts]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 18, 0, 0)[Label(Blurb, 14, EWeight::Regular, Muted, true)]
					])
			]
		];
	}
	TSharedRef<SVerticalBox> Mid = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
		[
			SNew(STextBlock).Text(T("NEW FRANCHISE")).Font(Font(13, EWeight::Semi, 300)).ColorAndOpacity(FSlateColor(AccentSoft))
		]
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 10, 0, 44)[Label("Pick a league", 40, EWeight::Bold)]
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)[Cards];
	if (!LeaguesError.empty())
		Mid->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(0, 20, 0, 0)[Label("Some leagues couldn't be read: " + LeaguesError, 14, EWeight::Regular, Bad, true)];
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[BuildTop()]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(40, 68, 40, 24)[Mid]
		+ SVerticalBox::Slot().AutoHeight()[BuildBar("", {{"A", "Choose"}, {"DPAD", "Move"}, {"B", "Back"}})];
}

// ---------------------------------------------------------------- new franchise: the setup (M7)

void SFootballFront::SetupAct(const std::string& Action)
{
	if (Action.rfind("arg:", 0) == 0)
	{
		std::string Cur;
		auto Flush = [&] {
			if (const auto Eq = Cur.find('='); Eq != std::string::npos) SetupArgs[Cur.substr(0, Eq)] = Cur.substr(Eq + 1);
			Cur.clear();
		};
		for (char Ch : Action.substr(4))
		{
			if (Ch == ';') Flush();
			else Cur += Ch;
		}
		Flush();
	}
	else if (Action == "setup\tstart")
	{
		const fmgmt::ui::SetupChoice Ch = fmgmt::ui::setup_choice(SetupArgs, V.app.hintsForNewSaves);
		if (Ch.start == "just_hired" && League())
		{
			// out of work: no team to pick; the AI plays the season to Black Monday (#99)
			fmgmt::FrontOptions O;
			O.config = League()->id;
			O.dataDir = AFootballFrontDirector::DataDir();
			O.seed = Ch.seed;
			O.rules = Ch.rules;
			O.leaguePreset = Ch.leaguePreset;
			O.difficulty = Ch.difficulty;
			O.hints = Ch.hints;
			O.start = "just_hired";
			if (!Ch.name.empty()) O.name = Ch.name;
			Front->new_league(O);
			CrashNote.clear();
		}
		else Step = EStep::Team;
	}
	bDirty = true;
}

TSharedRef<SWidget> SFootballFront::BuildSetup()
{
	const fmgmt::FrontLeagueChoice* L = League();
	if (L) SetupArgs["config"] = L->id;
	if (!SetupArgs.count("hints")) SetupArgs["hints"] = V.app.hintsForNewSaves ? "on" : "off";
	const fmgmt::ui::Page P = fmgmt::ui::setup_page(SetupArgs, AFootballFrontDirector::DataDir(), {L ? L->id : std::string("default-32")});
	FootballPages::Ctx C;
	SFootballFront* Self = this;
	C.Act = [Self](const std::string& A) { Self->SetupAct(A); };
	C.Scroll = &SetupScroll;
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[BuildTop()]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(56, 32, 56, 16)[SNew(SBox).MaxDesiredWidth(1200)[FootballPages::Build(P, C)]]
		+ SVerticalBox::Slot().AutoHeight()[BuildBar(Working() ? V.busyText + "..." : "", {{"B", "Back"}})];
}

// ---------------------------------------------------------------- new franchise: your team

TSharedRef<SWidget> SFootballFront::BuildTeam()
{
	SFootballFront* Self = this;
	const fmgmt::FrontLeagueChoice* L = League();
	if (!L || L->teams.empty())
		return SNew(SVerticalBox) + SVerticalBox::Slot().AutoHeight()[BuildTop()]
			+ SVerticalBox::Slot().FillHeight(1.f).Padding(56)[Label("No league to pick from. " + LeaguesError, 16, EWeight::Regular, Bad, true)];
	TeamSel = FMath::Clamp(TeamSel, 0, static_cast<int>(L->teams.size()) - 1);
	const bool bBusy = Working();

	// --- the grid: four division columns, the divisions in blocks of four down the screen
	const int Cols = FMath::Min(4, FMath::Max(1, L->divisions));
	TSharedRef<SVerticalBox> Grid = SNew(SVerticalBox);
	TSharedPtr<SHorizontalBox> Block;
	TSharedPtr<SVerticalBox> Column;
	int Div = -1;
	std::string Last;
	for (int i = 0; i < static_cast<int>(L->teams.size()); ++i)
	{
		const fmgmt::FrontTeam& Tm = L->teams[i];
		const std::string Key = Tm.conference + "/" + Tm.division;
		if (Key != Last)
		{
			Last = Key;
			++Div;
			if (Div % Cols == 0)
			{
				Block = SNew(SHorizontalBox);
				Grid->AddSlot().AutoHeight().Padding(0, Div ? 22 : 0, 0, 0)[Block.ToSharedRef()];
			}
			Column = SNew(SVerticalBox) + SVerticalBox::Slot().AutoHeight().Padding(2, 0, 0, 0)[Caps(Tm.conference + " \xc2\xb7 " + Tm.division, Muted, 12)];
			Block->AddSlot().FillWidth(1.f).Padding(Div % Cols ? 18 : 0, 0, 0, 0)[Column.ToSharedRef()];
		}
		const bool bOn = i == TeamSel;
		Column->AddSlot().AutoHeight().Padding(0, 8, 0, 0)
		[
			TileButton(bOn, 9, [Self, i] {
				if (Self->TeamSel == i) Self->StartWith(i); // a click on the chosen club starts with it
				Self->TeamSel = i;
				Self->bDirty = true;
			},
				SNew(SBox).HeightOverride(50).Padding(FMargin(10, 0)).VAlign(VAlign_Center)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Badge(&Tm, Tm.id, 32, 11)]
					+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center).Padding(10, 0, 0, 0)
					[
						SNew(STextBlock).Text(T(Tm.name)).Font(Font(14, bOn ? EWeight::Semi : EWeight::Regular)).ColorAndOpacity(FSlateColor(Text)).OverflowPolicy(ETextOverflowPolicy::Ellipsis)
					]
				],
				!bBusy)
		];
	}
	// columns a short block leaves empty keep the others their width
	if (Block.IsValid())
		for (int c = (Div % Cols) + 1; c < Cols; ++c) Block->AddSlot().FillWidth(1.f).Padding(18, 0, 0, 0)[SNew(SSpacer)];

	// --- the chosen club
	const fmgmt::FrontTeam& Tm = L->teams[TeamSel];
	std::string Identity = Tm.identity;
	if (!Identity.empty() && Identity.back() != '.') Identity += '.';
	std::string Market = Tm.market.empty() ? "" : Tm.market + (Tm.cold ? ", cold winters" : "");
	const std::pair<std::string, std::string> Facts[] = {
		{"Division", Tm.conference + " \xc2\xb7 " + Tm.division},
		{"Stadium", Tm.stadium},
		{"", Thousands(Tm.capacity) + " seats, " + Tm.surface + ", " + RoofWords(Tm.roof)},
		{"Founded", Tm.founded ? std::to_string(Tm.founded) : ""},
		{"Rival", Tm.rival},
		{"Market", Market},
	};
	TSharedRef<SVerticalBox> FactBox = SNew(SVerticalBox);
	for (const auto& [K, Val] : Facts)
	{
		if (Val.empty()) continue;
		if (!K.empty()) FactBox->AddSlot().AutoHeight()[Rule()];
		FactBox->AddSlot().AutoHeight().Padding(0, 9)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(100)[Label(K, 14, EWeight::Regular, Muted)]]
			+ SHorizontalBox::Slot().FillWidth(1.f)[Label(Val, 14, EWeight::Regular, Text, true)]
		];
	}
	TSharedRef<SWidget> Go = SNullWidget::NullWidget;
	if (bBusy)
	{
		std::string What = V.busyText;
		if (const std::size_t C = What.find(" ("); C != std::string::npos) What = What.substr(0, C);
		Go = SNew(SBorder).BorderImage(Rounded(Raised, 8, Accent, 1)).Padding(FMargin(14, 12))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 10, 0)[FootballUI::Icon(Ic::Hourglass, 15, AccentSoft)]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)[Label(What + "...", 15, EWeight::Semi, AccentSoft, true)]
			];
	}
	else
	{
		const int Pick = TeamSel;
		Go = SmallButton("Start with " + Tm.name, [Self, Pick] { Self->StartWith(Pick); }, true, 16, 48);
	}
	TSharedRef<SVerticalBox> Side = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Badge(&Tm, Tm.id, 76, 24)]
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center).Padding(18, 0, 0, 0)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()[Label(Tm.name, 26, EWeight::Bold, Text, true)]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)[Label(Capital(Tm.logoConcept), 14, EWeight::Regular, Muted, true)]
			]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 20, 0, 14)[Label(Identity, 16, EWeight::Regular, Text, true)]
		+ SVerticalBox::Slot().AutoHeight()[FactBox]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 22, 0, 0)[Go]
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 12, 0, 0)
		[
			Label(bBusy ? "Building takes a few seconds; a full league a little longer." : "What you don't handle, your staff do (and log).", 13, EWeight::Regular, Muted, true)
		];
	if (!V.error.empty())
		Side->AddSlot().AutoHeight().Padding(0, 12, 0, 0)[Label(V.error, 14, EWeight::Regular, Bad, true)];

	const int N = static_cast<int>(L->teams.size());
	const std::string Lname = N >= 20 ? "Full league" : N <= 12 ? "Small league" : L->name;
	TSharedRef<SVerticalBox> Main = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[Label("Pick your team", 30, EWeight::Bold)]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 6, 0, 20)[Label(Lname + "  \xc2\xb7  " + std::to_string(N) + " teams. Every other club is run by the AI.", 15, EWeight::Regular, Muted)]
		+ SVerticalBox::Slot().AutoHeight()[Grid];
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()[BuildTop()]
		+ SVerticalBox::Slot().FillHeight(1.f).Padding(56, 32, 56, 16)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Top)[SNew(SScrollBox) + SScrollBox::Slot()[Main]]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Top).Padding(32, 0, 0, 0)
			[
				SNew(SBox).WidthOverride(396)
				[
					SNew(SBorder).BorderImage(Rounded(Tile, 14, Edge, 1)).Padding(FMargin(26, 26, 26, 24))[Side]
				]
			]
		]
		+ SVerticalBox::Slot().AutoHeight()[bBusy ? BuildBar("", {}) : BuildBar("", {{"A", "Pick"}, {"DPAD", "Move"}, {"B", "Back"}})];
}
