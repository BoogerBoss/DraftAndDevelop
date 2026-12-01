#pragma once

// The owner (Topic 6 A, O1-O2, U3-U4; MG31; #15 group 9 M1): personality on five scales (a little fogged at first,
// shown as words), standing by five areas (Winning, Development, Culture, Goals, Money) with overall their weighted
// mean, the yearly expectation (first read at the review, fixed at camp), scaled goals and culture goals, the camp
// swap, emergency meetings by area, warnings and firing, and at most two one-off talks a season.

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

void owner_init(World& w);                                      // at the franchise start
void owner_new_league_year(World& w);                           // the fog, tenure, talks reset; a vision when due
void owner_season_start(World& w);                              // camp: the expectation fixed, culture goals, the swap opens
void owner_week(World& w, const std::string& team);             // after a game: the areas, meetings, firing
void owner_review(World& w);                                    // season end: any club's review still due
// #16 section 2: one club's review, the day after its last game: report card (scaled goals into their areas),
// verdict (a warning first), the resume's season line, next season's goals, the seat's contract
void owner_review_team(World& w, const std::string& team);
std::string owner_talk(World& w, const std::string& team, const std::string& topic); // yes | no | yes_if:<goal> | "" (none left)
std::string standing_label(const World& w, double standing);
std::string standing_trend(const World& w, const std::string& team);
int owner_scale_seen(const World& w, const std::string& team, const std::string& scale); // the GM's read (fogged)
// #24's two-ended ladder for a scale (Very [low] - [low] - Balanced - [high] - Very [high]); `seen`: the fogged read
std::string owner_scale_word(const World& w, const std::string& team, const std::string& scale, bool seen = true);
void fire_gm(World& w, const std::string& team, const std::string& reason);
// A vision kind's metric for a team now; `known` = false when owner.json names a kind with no rule.
double owner_vision_metric(const World& w, const std::string& team, const OwnerGoal& v, bool& known);

// --- #15 the areas
std::map<std::string, double> owner_area_weights(const World& w, const std::string& team); // sum 1 (Money 0 when Off)
std::string owner_area_label(const World& w, const std::string& team, const std::string& area);
std::string owner_area_trend(const World& w, const std::string& team, const std::string& area); // up | down | steady
std::string owner_importance_word(const World& w, double weight);                               // #24 amount ladder
// An event straight into one area (a "Why?" line); overall follows
void owner_add_area(World& w, const std::string& team, const std::string& area, double size, const std::string& text);
// #7's progress words for a goal this season: On track | Behind (judged: Met | Missed)
std::string owner_goal_progress(const World& w, const std::string& team, const OwnerGoal& g);
// The owner screen's data (#15 "What you see"): overall, the five areas (label, arrow, importance, greyed, Why?),
// the expectation line and its Why?, this season's goals with progress, last season's results, personality words,
// tenure and grace, the swap, an active meeting or final warning
Json owner_view(const World& w, const std::string& team);

// --- #15 Q5 the swap at camp: one goal a season, one for one (he offers 2-3) or one for two
struct SwapOffer {
    std::vector<OwnerGoal> goals;
    std::string kind; // one_for_one | one_for_two
};
std::vector<SwapOffer> owner_swap_offers(const World& w, const std::string& team, int goalIndex);
std::string owner_swap(World& w, const std::string& team, int goalIndex, int offerIndex); // "" accepted | "refused" | why not

} // namespace fmgmt
