#pragma once

// The built screens (docs/design/unreal-ui-plan.md, step 6): every screen past the overviews comes from management as
// a page (fmgmt::ui::Page, screen_pages.h: blocks of text, tables, buttons and a chart, each value worded with its
// tone), and this one renderer draws them all in the shell's look. A button or a clickable cell hands its action to
// the shell (Act): "go:" opens a screen, "arg:" changes the page's own settings, anything else is a page command.

#include <functional>
#include <string>
#include <vector>

#include "CoreMinimal.h"
#include "Widgets/SWidget.h"

#include "footballmgmt/screen_pages.h"

namespace FootballPages
{
struct Ctx
{
	std::function<void(const std::string&)> Act;
	float* Scroll = nullptr; // the page's scroll offset, kept across rebuilds
	// every button the page drew, by its action (the controller's focus comes back to the same one after a rebuild)
	std::vector<std::pair<std::string, TSharedRef<SWidget>>>* Focusables = nullptr;
};

TSharedRef<SWidget> Build(const fmgmt::ui::Page& P, const Ctx& C);
// M7: a team's logo (logo.h's key), drawn by management into a texture once per size; null / an empty box when the
// key draws nothing
const struct FSlateBrush* LogoBrush(const std::string& Key, int Px);
TSharedRef<SWidget> Logo(const std::string& Key, float Px);
// The staff pop-up (Rob 2026-12-12), drawn over the whole screen: what the staff would do and the three answers.
TSharedRef<SWidget> Popup(const fmgmt::ui::Popup& U, const Ctx& C);
} // namespace FootballPages
