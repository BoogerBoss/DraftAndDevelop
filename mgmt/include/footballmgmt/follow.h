#pragma once

// #101 follow anyone and #102 compare staff (docs/design/proposals/101-small-extras.md, approved 2026-12-01; data
// story/follow.json, staff/compare.json).
//
// #101: the bell on every person page (players, coaches, scouts, executives, business staff) and every team page.
// A followed person raises alerts when he is released, becomes available (fired, his deal ends, let go), signs, is
// traded, re-signs, is hurt, changes jobs or is promoted, is interviewed for a head-of-football job (those lists are
// public), retires, or is named in a public rumour (the trade block); "remind me in X days" adds a reminder. A followed
// team raises alerts for its trades, signings and big re-signings, cuts of starters, staff firings and hires, a new
// head coach or GM, and its direction changing in the media's read (#80). The shortlist setting extends follow to
// everyone on your shortlists (players', and coaches' when coach shortlists are built). Every alert reads a PUBLIC
// record only (follow.json lists them): an alert never tells you more than the league news would. Alerts arrive as FYI
// items on your to-do list (GameSession), linked to his page. Yours only: nothing in the league reads any of it.
//
// #102: Compare for two people of the same kind (coach with coach, scout with scout, executive with executive, medical,
// business): the rows their pages already show (person_page), fogged the same way, the better side of each row picked.

#include <set>
#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// ---- #101 follow
// What an id is for following: player | staff | team ("" = nothing you can follow).
std::string follow_kind(const World& w, const std::string& id);
std::string follow(World& w, const std::string& id);          // "" or why not (already followed is fine)
std::string unfollow(World& w, const std::string& id);        // "" or why not
bool is_following(const World& w, const std::string& id);
// "Remind me about him in X days" (follows him if he isn't followed yet); days > 0.
std::string follow_remind(World& w, const std::string& id, int days);
// "Tell me about everyone on my shortlists" (your team's shortlists; coaches' when coach shortlists exist).
void follow_shortlists(World& w, bool on);
// The people (players, staff) you hear about: your follows, plus everyone on your shortlists with the setting on.
std::set<std::string> followed_people(const World& w);
std::set<std::string> followed_teams(const World& w);
// Reads the public records since the last call (the transaction log, the news feed, rumours, the media's direction
// reads, the head-of-football interview lists, reminders due) and appends alerts to World::follow.alerts. Returns how
// many it added. Called once a day by the game session.
int follow_scan(World& w);
// A transaction kind the league reports (follow.json person / team or the Transaction log's public types).
bool public_kind(const World& w, const std::string& kind);

// ---- #102 compare staff
// The kind a role compares as: coach | scout | executive | medical | business, else the role itself.
std::string compare_kind(const World& w, const std::string& role);
// The side-by-side as `viewer` (a team id) sees it: {"a","b" (headers), "rows": [{"section","label","a","b","better"}]}
// where better is "a" | "b" | "" (no better side, or a tie); {"error": why} for two different kinds or unknown ids.
OJson compare_staff(const World& w, const std::string& a, const std::string& b, const std::string& viewer);

} // namespace fmgmt
