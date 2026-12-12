#pragma once

// The management shell (docs/design/ui-spec.md section 2): on every screen once you've picked your team - the top bar
// (back / forward, the club, the seven sections, the date and next stop, the to-do bell, Continue), the section's
// tabs, the screen under them, the action bar (the controller's prompts) and the staff ticker. Before the pick it
// shows the league / team pick (SFootballFront). Everything comes from fmgmt::Front snapshots (front.h): the shell
// view, Home's week and the section overviews.
// Continue walks a day at a time (Front::step_day) with Home on screen, then opens the stop's screen.
// Screens are named as the prototype names them ("Team", "Depth chart"; "Hub" = the section's overview); the screens
// overviews are FootballHubs (plan step 5); the built screens are management's pages (FootballPages, plan step 6):
// the shell asks the front for the page on show (open_page, with the page's own settings) and runs its buttons.

#include <functional>
#include <map>
#include <string>
#include <vector>

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

#include "FootballUIStyle.h"

#include "footballmgmt/front.h"

class SBox;
class SFootballFront;
class SFootballTicker;

class SFootballShell : public SCompoundWidget
{
public:
	TSharedPtr<class SFootballWatch> GetWatch() const { return Watch; } // M2: the watched game on show (null none)
	SLATE_BEGIN_ARGS(SFootballShell) {}
		SLATE_ARGUMENT(fmgmt::Front*, Front)
		SLATE_ARGUMENT(std::function<FootballUI::EPad()>, Device) // the device in use (the action bar's prompts)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	void SetFront(fmgmt::Front* F); // the franchise to show (the screen may be built before it's handed one)
	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;

	// Navigation: a screen of a section (records the trail for back / forward).
	void Go(const std::string& Section, const std::string& Screen);
	bool Back();            // B / Escape: the trail's previous screen (false: nowhere to go)
	bool Forward();
	// The controller: LB / RB the tabs, LT / RT the sections, Menu Continue (Stop while stepping). True when used.
	bool HandleKey(const FKey& Key);
	void Continue();        // Continue a day at a time (Stop while stepping)
	void PageAct(const std::string& Action); // a built screen's button: "go:", "arg:" or a page command
	bool IsStepping() const { return bStepping; }
	int SeenLoads() const { return LoadsSeen; } // the leagues loaded that it has started over for
	const fmgmt::FrontView& View() const { return V; }

private:
	struct Place
	{
		std::string Section, Screen;
	};
	struct Pill
	{
		std::string Label;
		std::vector<std::string> Screens; // empty: not built yet
	};
	static const std::vector<std::string>& Sections();
	static const std::vector<Pill>& Pills(const std::string& Section);
	int PillIndex() const;
	void Rebuild();
	void SetPlace(const Place& P);
	TSharedRef<SWidget> BuildTopBar();
	TSharedRef<SWidget> BuildTabs();
	TSharedRef<SWidget> BuildBody();
	TSharedRef<SWidget> BuildActionBar();
	TSharedRef<SWidget> BuildPlaceholder(const std::string& What, const std::string& Why);
	std::string PageKey() const { return Here.Section + "/" + Here.Screen; }
	void OpenPage();                       // tells the front which page is on show (and its settings)

	fmgmt::Front* Front = nullptr;
	std::function<FootballUI::EPad()> Device;
	fmgmt::FrontView V;
	int Shown = -1;
	bool bDirty = true;
	bool bWasGamepad = false;
	FootballUI::EPad Pad = FootballUI::EPad::Keyboard;
	TSharedPtr<SBox> Root;
	TSharedPtr<SFootballFront> Pick; // the league and team pick, before the shell
	TSharedPtr<SFootballTicker> Ticker;
	// M2: a watched game on show (over the shell until Done); the replay last shown
	TSharedPtr<class SFootballWatch> Watch;
	int ReplaySeen = 0;

	// the built screens' pages: each one's own settings and scroll, the controller's focus, the last command's note
	std::map<std::string, fmgmt::ui::PageArgs> Args;
	std::map<std::string, float> Scrolls;
	std::string Opened;                    // the page the front is building ("" none)
	std::vector<std::pair<std::string, TSharedRef<SWidget>>> Focusables;
	std::string FocusKey;
	int NoteSeen = 0;
	int LoadsSeen = 0;
	std::string Toast;
	double ToastUntil = 0;

	Place Here{"Home", "Hub"};
	std::vector<Place> Trail{{"Home", "Hub"}};
	int TrailPos = 0;

	// Continue a day at a time
	bool bStepping = false;
	bool bAwait = false;  // a step is with the worker
	int AwaitVersion = 0;
	double StepNext = 0, StepGap = 0.3;
};
