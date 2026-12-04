#pragma once

// The landing pages (docs/design/unreal-ui-plan.md step 5): Home's This week and the six section overviews, drawn
// as the prototype draws them (tools/proto/main.cpp: home_week, hub_team ... hub_business) from the same views
// (fmgmt::ui in screen_views.h, carried by the front's snapshot). Each section page is its numbers and to-do panel
// on top, then its panels; a panel opens its screen when clicked.

#include <functional>
#include <string>

#include "CoreMinimal.h"
#include "Widgets/SWidget.h"

#include "footballmgmt/front.h"

namespace FootballHubs
{
struct Nav
{
	std::function<void(const std::string&, const std::string&)> Go; // a section's screen ("Team", "Depth chart")
	fmgmt::Front* Front = nullptr;                                   // Home's game buttons
};

// The section's overview ("Home" = This week); V is the front's latest snapshot.
TSharedRef<SWidget> Build(const std::string& Section, const fmgmt::FrontView& V, const Nav& N);
} // namespace FootballHubs
