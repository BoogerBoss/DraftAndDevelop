#pragma once

// #71 one person page (group 8 M4; docs/design/proposals/71-one-person-page.md, approved 2026-11-26).
//
// A page model the UI draws for any person: a player, a coach, a scout, a GM, you, an agent, an owner, or someone
// retired. One shape for everyone (P1-P6):
//   header   - identity, role line, personality word, your tie (#5's words), grade line, contract line, flags, actions
//   tabs     - the four shared tabs (Profile, Personality and relationships, Career and history, Reports), then the
//              job tabs of his current jobs (P4); past jobs fold into Career and history; retired: the shared four
//   quick card - the header line, up to six job lines, flags, "open" (P6)
// The page reads only (principle 4): every value comes from a system that already holds it. The fog applies: the
// viewer's own staff and players show numbers, everyone else words (09 6b); other teams' players are read through
// the viewer's knowledge. Slots whose system isn't built yet are left out and listed in `notBuilt`.
//
// Ids: a player or staff id, an agent id, "owner:TEAM", "you". A retired person keeps his id (World::retiredPeople).

#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// What the id is: player | staff | agent | owner | you | retired ("" = nobody).
std::string person_kind(const World& w, const std::string& id);
// His current jobs, in tab order: player | coach | staff | gm | you | agent | owner (empty when retired). A head
// coach who also runs the GM seat as interim, or a coach who calls plays, holds two.
std::vector<std::string> person_jobs(const World& w, const std::string& id);
// The tab ids: the shared four, then each current job's tabs.
std::vector<std::string> person_tabs(const World& w, const std::string& id);
// The page as `viewer` (a team id; "" = the public view) sees it. Empty object for an unknown id.
OJson person_page(const World& w, const std::string& id, const std::string& viewer);
// The quick card (the (i) after any name).
OJson quick_card(const World& w, const std::string& id, const std::string& viewer);
// Everyone who has a page right now (players, staff, agents, owners, you if active, the retired).
std::vector<std::string> people_ids(const World& w);

// The archive (called where people retire; nothing else reads it).
void archive_retired_player(World& w, const Player& p);
void archive_retired_staff(World& w, const Staff& s);
const RetiredPerson* retired_person(const World& w, const std::string& id);

} // namespace fmgmt
