#pragma once

// #119 the Hall of Fame (group 13b; docs/design/proposals/119-hall-of-fame.md, approved 2026-12-01; Rob's Q5: at most
// 4 a year at 95 %, the truly era-defining). Data: data/league/hall_of_fame.json.
//
// One hall, three routes: players, coaches, contributors (GMs and presidents, you included). The voters are the
// league's reporters (#55): a committee of about 40, one per market plus national writers, each voting by his lean.
// Eligible 5 seasons after a player's or coach's last game, a contributor's last front-office job (or at 70 still
// working); after 25 seasons of eligibility a candidate moves to the seniors ballot (one a year at most). The case is
// built from public records only and read as a case word (Lock · Strong · On the bubble · Long shot). The vote, the
// week before the championship game: about 25 semifinalists, 15 finalists, at most 4 in, each on 95 % of the ballots.
// The class is announced in the news and inducted in the summer with a ceremony. The set history's classes are
// inducted from day one (generated until the shipped history exists). The commissioner can induct or remove anyone.

#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// One candidate's case, as the public reads it.
struct HofCase {
    std::string person, name, route, position, team; // team: the club he's most tied to (the beat writers' market)
    double score = 0;                                 // case points (data `case`)
    std::string word;                                 // Lock | Strong | On the bubble | Long shot
    double value = 0, stars = 0;                      // measured value; stars and titles (the vote reads each against the ballot)
    int lastSeason = -1;                              // his last game (players, coaches) or last front-office season
    int eligibleFrom = -1;                            // the first league year he's on a ballot (-1 not yet known)
    std::vector<std::string> lines;                   // the case in words ("4 All-League", "2 titles", ...)
};

// League start (after seat_init): the committee and the set history's classes.
void hall_of_fame_init(World& w);
// Daily: the vote (the week before the championship game) and the ceremony (the summer after).
void hall_of_fame_daily(World& w);
// The vote now (hall_of_fame_daily calls it on its day; tests call it directly). Returns the year's vote.
const HofVote& hall_of_fame_vote(World& w);
// The ceremony now: every announced member not yet inducted goes in.
void hall_of_fame_ceremony(World& w);

// A person's case (any route he has; his best route when he has two). Empty person = no case.
HofCase hof_case(const World& w, const std::string& id);
// Everyone eligible for this league year's vote, best case first (the seniors included).
std::vector<HofCase> hof_candidates(const World& w);
bool hof_eligible(const World& w, const HofCase& c);
const HofEntry* hof_member(const World& w, const std::string& id);
// "Hall of Fame, class of 2034" | "" (not a member).
std::string hof_line(const World& w, const std::string& id);

// ---- views
// A person's Hall of Fame block for his page: member line, or case word and eligibility, his ballots so far.
OJson hof_person_json(const World& w, const std::string& id);
// The almanac: every class (seeded ones too), every vote with its public ballots.
OJson hall_of_fame_json(const World& w);
// A club's members (the team page): anyone whose case team is this club.
OJson hof_team_json(const World& w, const std::string& team);

// ---- Commissioner mode (section 9): "" or why not
std::string hof_commissioner_induct(World& w, const std::string& id);
std::string hof_commissioner_remove(World& w, const std::string& id);

// ---- soak (the proposal's soak checks): inducted a season, the share of long careers, GMs, positions
Json hall_soak_report(const World& w);

} // namespace fmgmt
