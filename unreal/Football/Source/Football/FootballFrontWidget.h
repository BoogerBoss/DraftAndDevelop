#pragma once

// The way into the management game, before the shell (docs/design/unreal-ui-plan.md): the start screen (Continue the
// newest save, New franchise, Load a save, Quit; your saves beside it with team, where the season stood and date),
// then a new franchise's two steps: pick a league (cards read from the league configs) and pick your team (every club
// by division, the chosen one's detail beside it). Slate in C++, the shell's look (FootballUIStyle). The controller:
// the D-pad (or the left stick, or the arrow keys) moves, A / Enter chooses, B / Escape goes back; the mouse clicks.
// Everything it shows comes from fmgmt::Front snapshots and fmgmt::league_choices.

#include <string>
#include <vector>

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

#include "FootballUIStyle.h"
#include "footballmgmt/front.h"

class SBox;
class SScrollBox;

class SFootballFront : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SFootballFront) {}
		SLATE_ARGUMENT(fmgmt::Front*, Front)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
	virtual bool SupportsKeyboardFocus() const override { return true; }
	virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override;

	const fmgmt::FrontView& View() const { return V; }
	void SetPad(FootballUI::EPad P); // the device in use (the bottom bar's prompts)
	bool HandleKey(const FKey& Key);  // D-pad / stick / arrows move, A / Enter chooses (true when used)
	bool Back();                      // B / Escape: a step back (false: on the start screen's menu already)

private:
	enum class EStep { Start, League, Setup, Team }; // M7: Setup, the new-league setup (09-ui-flow 7b)
	struct MenuItem
	{
		uint32 Icon = 0;
		std::string Title, Sub;
		bool bEnabled = true;
		std::function<void()> Do;
	};

	void Rebuild();
	void Move(int Dx, int Dy);
	void Choose();
	std::vector<MenuItem> Menu() const;
	const fmgmt::FrontLeagueChoice* League() const;
	const fmgmt::FrontTeam* TeamById(const std::string& Id) const;
	void StartWith(int TeamIndex);
	bool Working() const; // a load or a new league is under way: the screen waits

	TSharedRef<SWidget> BuildTop();
	TSharedRef<SWidget> BuildBar(const std::string& Left, std::initializer_list<std::pair<const char*, const char*>> Prompts);
	TSharedRef<SWidget> BuildStart();
	TSharedRef<SWidget> BuildLeague();
	TSharedRef<SWidget> BuildTeam();
	TSharedRef<SWidget> BuildSetup();
	void SetupAct(const std::string& Action);

	fmgmt::Front* Front = nullptr;
	fmgmt::FrontView V;
	int Shown = -1;
	bool bDirty = true;
	FootballUI::EPad Pad = FootballUI::EPad::Keyboard;
	TSharedPtr<SBox> Body;

	std::vector<fmgmt::FrontLeagueChoice> Leagues; // read once (files only)
	std::string LeaguesError;

	EStep Step = EStep::Start;
	int Zone = 0;       // the start screen: 0 the menu, 1 your saves
	int MenuSel = 0, SaveSel = 0, LeagueSel = 0, TeamSel = 0;
	bool bPressOnce = false; // -FootballFrontStepGo
	std::string Note;   // the last thing that couldn't be done ("No saves yet")
	std::string CrashNote; // M7: a crash last time, and where its report is (until a new franchise or a load)
	fmgmt::ui::PageArgs SetupArgs; // M7: the setup's choices (they lock when the save starts)
	float SetupScroll = 0;
	TSharedPtr<SScrollBox> SaveScroll;
	TSharedPtr<SWidget> SaveFocus; // the chosen save's row (scrolled into view)
};
