#pragma once

// #49 B7 sponsors: one choice a season (group 9 M3). Right after the owner's letter, before free agency, the marketing
// director brings three one-year offers (two with a real cost, one safe) drawn from the pool of 21 in
// data/business/sponsors.json. His quality scales the offers and the truth of his risk words. You take one or none;
// unanswered after `answerDays`, he takes his own pick (the AI's rule). Every cost runs through a system that already
// exists: fan revenue (back over about 3 seasons), player morale, coach load, the Facilities lock, next year's budget,
// fan satisfaction, atmosphere, the offseason programme, camp, the owner's Culture, media approval.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// The offers (after the letter: franchise.cpp, after facilities_new_league_year): every club gets three; AI clubs pick
// at once, yours waits
void sponsor_new_league_year(World& w);
// Take offer `index` (0-2), or -1 to turn all three down. `area` for an offer that pays an area of your choice
// ("players" | "staff" | "facilities"; "" = the director's pick). "" or why not.
std::string sponsor_take(World& w, const std::string& team, int index, const std::string& area = "");
// Daily: your offers past `answerDays` are taken by the director
void sponsor_daily(World& w);
// The day your unanswered choice is made (-1: none open). The staff pop-up's deadline (left alone, none taken).
int sponsor_due_day(const World& w, const std::string& team);
// After each game (C15 media duties)
void sponsor_week(World& w, const std::string& team);
// The season's end: C13 and C14 settle into next year's letter; fan revenue comes back a step
void sponsor_season_end(World& w);

// The hooks other systems read (all 0 / 1 / false when no sponsor asks for it)
double sponsor_stream_mult(const World& w, const std::string& team, const std::string& stream); // tickets | suites | concessions | merch
double sponsor_sat_down(const World& w, const std::string& team, const std::string& fanType);
double sponsor_atmosphere_down(const World& w, const std::string& team);
double sponsor_programme_mult(const World& w, const std::string& team);
bool sponsor_camp_away(const World& w, const std::string& team);
double sponsor_coach_load(const World& w, const Staff& s);
bool sponsor_facilities_locked(const World& w, const std::string& team);
// C1: a project's cost after the discount (uses it up when `use`)
double sponsor_discount(World& w, const std::string& team, double costM, bool use);
// The letter reads (and clears) next year's sponsor money: C6's repayment, C13's bet, C14's wins
double sponsor_take_next_year(World& w, const std::string& team);

// The screen: the three offers (name, what it pays, the director's word), what you took and its terms
Json sponsor_view(const World& w, const std::string& team);

} // namespace fmgmt
