// The booth's fact types (booth plan, Phase 1a): what each fact's number means, so the loader can catch a condition
// no value can meet (bad_value) and rules can write an enum's label ("place_surface": "turf") instead of its number.
//
// Where the types come from:
// - Enums and their labels: data/commentary/README.md's fact tables and prose, and the comments where the booth and
//   booth_feed.cpp set them (booth.h's StoryKind for `story`).
// - Bools: facts the code only ever sets to 0 or 1 (a comparison or a flag), confirmed by the values seen over
//   60 tune games and 4 league weeks.
// - Ranges: only where the README states one (quarter 1-5, the snap rolls 0-99, win probability 0-1).
// Everything else is an untyped Int (no range): a count, a yardage, a score, an index. Types never change what the
// booth says: the runtime reads numbers either way.

#include "footballcall/booth.h"

namespace fcall {

namespace {

using L = std::vector<std::pair<std::string, double>>;

FactType E(L labels) { return FactType::enumeration(std::move(labels)); }
const FactType kBool = FactType::boolean();

// The 74 background facts every named man carries, as a template for the nine person families on the snap and kick
// events (qb_, carrier_, catcher_, target_, tackler_, sacker_, interceptor_, breaker_, coverer_) and the other
// families that use it (iv_ the interviewed man, hurt_ the injured man, the story's qb_).
std::vector<std::pair<std::string, FactType>> background_template()
{
    std::vector<std::pair<std::string, FactType>> t = {
        // README "coverer_pos_group ... 1 cornerback, 2 safety, 3 linebacker, 4 defensive lineman" (booth_feed.cpp:718)
        {"pos_group", E({{"none", 0}, {"cb", 1}, {"s", 2}, {"lb", 3}, {"dl", 4}})},
        // booth_feed.cpp:799: 1 former teammates (the last three seasons), 2 college teammates
        {"tie_kind", E({{"none", 0}, {"teammates", 1}, {"college", 2}})},
        // booth_feed.cpp:874: the week's report, 1 questionable, 2 doubtful
        {"inj_status", E({{"none", 0}, {"questionable", 1}, {"doubtful", 2}})},
        // booth_feed.cpp:753-761: the shown personality's voice
        {"voice", E({{"none", 0}, {"leader", 1}, {"worker", 2}, {"competitor", 3}, {"mentor", 4}, {"showman", 5}, {"fiery", 6}})},
        // booth.cpp:476 / README: 1 big, 2 small for his position (0 neither)
        {"size_kind", E({{"none", 0}, {"big", 1}, {"small", 2}})},
        // README "new_team (1 traded here, 2 signed or claimed)" (booth_feed.cpp:837)
        {"new_team", E({{"none", 0}, {"traded", 1}, {"signed", 2}})},
    };
    for (const char* b : {"rookie", "contract_year", "revenge", "rep_deep_thrower", "rep_scrambler", "rep_ball_hawk", "known",
                          "debut", "first_start", "new_deal", "hometown_game", "one_team", "rep_checkdown", "rep_bouncer"})
        t.push_back({b, kBool});
    return t;
}

} // namespace

void declare_fact_types(RuleSet& rules)
{
    // --- enums (README: the snap fact table, "The analyst's breakdown", stories, injuries, notes, momentum ...)
    const L side = {{"right", -1}, {"middle", 0}, {"left", 1}};
    const std::vector<std::pair<std::string, FactType>> enums = {
        {"place_surface", E({{"none", 0}, {"grass", 1}, {"turf", 2}, {"hybrid", 3}})},
        {"place_roof", E({{"none", 0}, {"open", 1}, {"dome", 2}, {"retractable", 3}, {"canopy", 4}})},
        {"story", E({{"season", 1}, {"matchup", 2}, {"qb", 3}, {"stakes", 4}, {"last_week", 5}, {"meeting", 6}, {"preview", 7},
                     {"missing", 8}, {"ranks", 9}, {"final", 10}, {"coach", 11}, {"place", 12}, {"travel", 13}, {"key", 14}})},
        {"key_kind", E({{"none", 0}, {"run", 1}, {"stop_run", 2}, {"pass_rush", 3}, {"takeaways", 4}})},
        {"mom_kind", E({{"none", 0}, {"rolling", 1}, {"over", 2}})},
        {"td_result", E({{"none", 0}, {"lead", 1}, {"tie", 2}, {"not_enough", 3}})},
        {"open_take", E({{"none", 0}, {"qbs", 1}, {"playoff", 2}, {"streaks", 3}, {"gap", 4}, {"shootout", 5}, {"defences", 6}, {"opener", 7}})},
        {"mom_cause", E({{"none", 0}, {"score", 1}, {"takeaway", 2}, {"stop", 3}, {"big_play", 4}})},
        {"kick_set", E({{"none", 0}, {"opening", 1}, {"second_half", 2}, {"overtime", 3}})},
        {"open_stakes", E({{"none", 0}, {"both_in", 1}, {"one_in", 2}, {"both_out", 3}})},
        {"career_kind", E({{"none", 0}, {"old_hand", 1}, {"one_team", 2}, {"long_career", 3}, {"young", 4}})},
        {"size_side", E({{"offense", 0}, {"defense", 1}})},
        {"team_coach_side", E({{"unknown", 0}, {"offense", 1}, {"defense", 2}})},
        {"other_coach_side", E({{"unknown", 0}, {"offense", 1}, {"defense", 2}})},
        {"coach_side", E({{"unknown", 0}, {"offense", 1}, {"defense", 2}})},
        {"inj_group", E({{"qb", 1}, {"rb", 2}, {"wr", 3}, {"te", 4}, {"ol", 5}, {"dl", 6}, {"lb", 7}, {"db", 8}, {"other", 9}})},
        {"inj_severity", E({{"minor", 0}, {"moderate", 1}, {"serious", 2}, {"concussion", 3}})},
        {"inj_status", E({{"looked_at", 0}, {"back", 1}, {"out", 2}, {"out_again", 3}})},
        {"out_group", E({{"qb", 1}, {"rb", 2}, {"wr", 3}, {"te", 4}, {"ol", 5}, {"dl", 6}, {"lb", 7}, {"cb", 8}, {"s", 9}, {"kp", 10}})},
        {"out_rank", E({{"none", 0}, {"starter", 1}, {"leader", 2}})},
        {"out_timeline", E({{"none_given", 0}, {"week_to_week", 1}, {"some_weeks", 2}, {"season", 3}})},
        {"tl_end", E({{"half", 0}, {"game", 1}})},
        {"rival_side", E({{"neither", -1}, {"home", 0}, {"away", 1}})},
        {"qb_milestone_near", E({{"none", 0}, {"yards", 1}, {"td_passes", 2}})},
        {"milestone_kind", E({{"none", 0}, {"rush_yards", 1}, {"rec_yards", 2}, {"pass_yards", 3}, {"sacks", 4}, {"td_passes", 5},
                              {"career_td_passes", 6}, {"career_td", 7}, {"high_rush_yards", 8}, {"high_rec_yards", 9},
                              {"high_pass_yards", 10}, {"high_sacks", 11}})},
        {"note", E({{"none", 0}, {"third_downs", 1}, {"red_zone", 2}, {"turnovers", 3}, {"flags", 4}, {"possession", 5}, {"scoring_run", 6},
                    {"rushing", 7}})},
        {"ties_kind", E({{"none", 0}, {"hometown", 1}, {"teammates", 2}, {"college", 3}})},
        {"excite", E({{"none", 0}, {"calm", 1}, {"lively", 2}, {"big", 3}, {"huge", 4}})},
        {"coverage", E({{"cover1", 0}, {"cover2", 1}, {"cover3", 2}, {"cover3_match", 3}, {"tampa2", 4}, {"quarters", 5}, {"two_read", 6},
                        {"two_man", 7}, {"cover0", 8}, {"fire_zone", 9}, {"cover6", 10}})},
        {"shell", E({{"none_deep", 0}, {"single_high", 1}, {"two_high", 2}})},
        {"route", E({{"go", 0}, {"slant", 1}, {"out", 2}, {"dig", 3}, {"post", 4}, {"corner", 5}, {"curl", 6}, {"hitch", 7}, {"flat", 8},
                     {"seam", 9}, {"drag", 10}, {"shallow", 11}, {"deep_dig", 12}, {"option", 13}, {"stick_nod", 14}, {"bubble", 15},
                     {"stalk", 16}, {"screen", 17}, {"swing", 18}})},
        {"route_depth", E({{"short", 0}, {"medium", 1}, {"deep", 2}})},
        {"throw_type", E({{"bullet", 0}, {"touch", 1}, {"lob", 2}})},
        {"throw_reason", E({{"none", 0}, {"read", 1}, {"hot", 2}, {"pressure", 3}, {"clock", 4}, {"checkdown", 5}})},
        {"zone", E({{"between_hashes", 0}, {"hash_to_numbers", 1}, {"outside_numbers", 2}})},
        {"side", E(side)},
        {"run_side", E(side)},
        {"run_gap", E({{"none", -1}, {"middle", 0}, {"guard", 1}, {"tackle", 2}, {"end", 3}, {"wide", 4}})},
        {"run_scheme", E({{"none", 0}, {"inside_zone", 1}, {"outside_zone", 2}, {"dive", 3}, {"power", 4}, {"counter", 5}, {"trap", 6}})},
        {"stuff_cause", E({{"none", 0}, {"penetration", 1}, {"backside", 2}, {"unblocked", 3}, {"edge_spill", 4}, {"lb_fill", 5},
                           {"back_error", 6}})},
        {"pressure_source", E({{"none", 0}, {"line", 1}, {"unblocked_blitz", 2}, {"blitz_beat_pickup", 3}})},
        {"foul", E({{"none", 0}, {"false_start", 1}, {"offside", 2}, {"off_holding", 3}, {"def_holding", 4}, {"illegal_contact", 5},
                    {"def_pi", 6}, {"off_pi", 7}})},
        {"tackle_how", E({{"none", 0}, {"wrapped", 1}, {"crowd", 2}, {"big_hit", 3}, {"arm_tackle", 4}, {"driven_back", 5},
                          {"falling_forward", 6}})},
        {"sack_lane", E({{"none", 0}, {"edge", 1}, {"middle", 2}})},
        {"mugged", E({{"none", 0}, {"single", 1}, {"double", 2}})},
        {"team_last_result", E({{"lost", -1}, {"none", 0}, {"tied", 0.5}, {"won", 1}})},
        {"other_last_result", E({{"lost", -1}, {"none", 0}, {"tied", 0.5}, {"won", 1}})},
        {"result", E({{"lost", -1}, {"tied", 0}, {"won", 1}})},
    };
    for (const auto& [n, t] : enums) rules.declare_fact_type(n, t);

    // --- ranges the README states
    rules.declare_fact_type("quarter", FactType::range(1, 5));
    rules.declare_fact_type("roll", FactType::range(0, 99));
    rules.declare_fact_type("roll2", FactType::range(0, 99));
    rules.declare_fact_type("wp", FactType::range(0, 1));
    rules.declare_fact_type("wp_after", FactType::range(0, 1));

    // --- the person families: one template
    rules.declare_family({"qb", "carrier", "catcher", "target", "tackler", "sacker", "interceptor", "breaker", "coverer", "iv", "hurt", "kicker"},
                         background_template());

    // --- bools (set only to 0 / 1 in the code; seen only as 0 / 1)
    // facts named and described as flags (README), seen only as 0 / 1 over 60 tune games and 4 league weeks
    for (const char* b : {
             "berth_clinched", "big_play", "big_return", "blind", "blitz", "blocked", "blowout", "bounced", "busted",
             "caller_against", "caller_off", "caught_by_other", "cb_careful", "cb_careless", "cb_giveaways",
             "cb_turnover", "cb_upset", "chipped", "clinch_berth_if_win", "clinch_div_if_win", "coach_known",
             "completed", "contested", "cutback", "dd_said", "disguised", "div_clinched", "div_out", "down_again",
             "downed", "dropped", "early", "elim_div_if_loss", "ends_game", "fair_catch", "fg_range_if",
             "fg_range_now", "final", "first_down", "flag_again", "flagged_home", "fooled", "form_near",
             "foul_accepted", "foul_first_down", "foul_on_offense", "fumble", "fumble_lost", "goal_to_go",
             "going_for_it", "has_assist", "has_breakup", "has_carrier", "has_coverer", "has_fouler",
             "has_fouler_number", "has_fouler_pos", "has_inj_sub", "has_out_sub", "has_pass_leader",
             "has_rec_leader", "has_route", "has_rush_leader", "has_tackler", "has_target", "home", "home_leads",
             "home_offense", "hurry", "incomplete", "inj_backup_qb", "inj_contact", "inj_head", "inj_home",
             "inj_off", "inj_on_ball", "inj_qb", "inj_sub_seen", "inj_team_qb_other", "inside20", "intercepted",
             "key_good", "key_home", "kick_home", "kick_out", "kicker_beyond_long", "kind_fg", "kind_kickoff",
             "kind_onside", "kind_pass", "kind_punt", "kind_run", "kind_sack", "kind_scramble", "kind_two",
             "kind_xp", "kneel_first", "late", "late_close", "lead_change", "lead_taken", "made", "man",
             "match_division", "match_last", "match_last_lost", "match_last_playoff", "match_last_tied",
             "match_last_won", "match_rival", "mom_home", "mom_swung", "muffed", "near_line", "next_first",
             "note_home", "note_offense", "off_bye", "offsetting", "open_careless", "open_defences", "open_gap",
             "open_opener", "open_shootout", "open_streaks", "out_leader", "out_of_bounds", "out_pro_bowl",
             "out_sub_first", "overtime", "personnel_new", "place_high_altitude", "place_named", "place_neutral",
             "place_sellout", "place_transatlantic", "play_action", "playoff", "possession_change", "press_bail",
             "pressured", "qb_keep", "qb_receiver_new", "quarter_open", "quick", "red_zone", "return_td", "returned",
             "rival_away", "rival_home", "rival_lost", "run", "run_crossed", "run_team_gave_it_away", "sacked", "safety", "same_conf",
             "scoreless", "screen", "slid", "sneak", "spot_said", "stuffed", "td", "throwaway", "thrown", "tie",
             "tied_before", "tied_now", "tipped", "tl_fg_range", "tl_had_ball", "touchback", "turnover",
             "two_minute", "unblocked", "under_center", "wiped_gain", "wiped_pick", "wiped_stop", "wiped_td"})
        rules.declare_fact_type(b, kBool);
    // the two teams' season flags (team_ the side the story is about, other_ the opponent)
    for (const char* b : {
             "berth_clinched", "champion", "clinch_berth_if_win", "clinch_div_if_win", "coach_known", "coach_new",
             "div_clinched", "div_out", "elim_div_if_loss", "last_season_playoff", "missing_qb", "off_bye"}) {
        rules.declare_fact_type(std::string("team_") + b, kBool);
        rules.declare_fact_type(std::string("other_") + b, kBool);
    }
}

} // namespace fcall
