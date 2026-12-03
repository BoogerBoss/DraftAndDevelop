#pragma once

// The management shell (docs/design/ui-spec.md section 2): on every screen once you've picked your team - the top bar
// (back / forward, the club, the seven sections, the date and next stop, the to-do bell, Continue), the section's
// tabs, the screen under them, the action bar (the controller's prompts) and the staff ticker. Before the pick it
// shows the league / team pick (SFootballFront). Everything comes from fmgmt::Front snapshots (front.h): the shell
// view, Home's week and the section overviews.
// Continue walks a day at a time (Front::step_day) with Home on screen, then opens the stop's screen.
// Screens are named as the prototype names them ("Team", "Depth chart"; "Hub" = the section's overview); the screens
// themselves come in steps 5 and 6 of docs/design/unreal-ui-plan.md (until then the body says what goes there).

#include <functional>
#include <string>
#include <vector>

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

#include "footballmgmt/front.h"

class SBox;
class SFootballFront;
class SFootballTicker;

class SFootballShell : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SFootballShell) {}
		SLATE_ARGUMENT(fmgmt::Front*, Front)
		SLATE_ARGUMENT(std::function<bool()>, IsGamepad) // the device in use (the action bar's prompts)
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
	bool IsStepping() const { return bStepping; }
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

	fmgmt::Front* Front = nullptr;
	std::function<bool()> IsGamepad;
	fmgmt::FrontView V;
	int Shown = -1;
	bool bDirty = true;
	bool bWasGamepad = false;
	TSharedPtr<SBox> Root;
	TSharedPtr<SFootballFront> Pick; // the league and team pick, before the shell
	TSharedPtr<SFootballTicker> Ticker;

	Place Here{"Home", "Hub"};
	std::vector<Place> Trail{{"Home", "Hub"}};
	int TrailPos = 0;

	// Continue a day at a time
	bool bStepping = false;
	bool bAwait = false;  // a step is with the worker
	int AwaitVersion = 0;
	double StepNext = 0, StepGap = 0.3;
};
