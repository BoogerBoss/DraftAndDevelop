#pragma once

// #100 your legacy page (group 13b; docs/design/proposals/99-just-hired-and-legacy.md, approved 2026-12-01).
// Data: data/owner/legacy.json.
//
// A Legacy tab on your page (and every executive's: one person page, #71), built from the resume (#16): open any time
// as "Career so far", the final legacy page when he retires. The header (name, years, clubs, reputation word, the
// difficulty badge (#51, not built), the media's one-line verdict), the headline numbers, the timeline (jobs, titles,
// firings, big trades and signings, each draft), the resume's rows by job, the deals (best and worst by #72's
// hindsight, the share B or better), the drafts (best picks, steals, busts, hit rate by round against the league,
// draftees still playing), the trees, career earnings and the clubs that paid them, where he ranks all-time among
// every executive in the save, and his Hall of Fame case (#119). On retiring: a news story and a send-off from your
// last owner and players close to you (#5 ties).

#include <string>

#include "footballmgmt/data.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// Does this person have a legacy page (you, or anyone who ever held a head-of-football seat)?
bool has_legacy(const World& w, const std::string& id);
// The page (empty object when he has none).
OJson legacy_json(const World& w, const std::string& id);
// The all-time table of every executive in the save (seasons, wins, titles, Executive of the Year), most wins first.
OJson executive_table(const World& w);
// The media's one-line verdict on a career ("a builder who never won the big one").
std::string legacy_verdict(const World& w, const std::string& id);
// You retire (seat.cpp retire_you calls it): the send-off from `lastTeam`'s owner and players close to you, and the news.
void legacy_send_off(World& w, const std::string& lastTeam);

} // namespace fmgmt
