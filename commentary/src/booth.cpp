#include "footballcall/booth.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <limits>
#include <regex>
#include <set>
#include <sstream>

#include "footballcall/winprob.h"
#include "footballcall/words.h"
#include "footballsim/passplay.h"

namespace fcall {

using fsim::PlayKind;
using fsim::PlayRecord;

namespace {
constexpr double kWordsPerSecond = 2.7; // speech, a little brisker than conversation (research §4)
constexpr double kSpace = 10;           // seconds of each gap left to the crowd
constexpr double kLongLine = 15;        // the longest a line may run (about 40 words): an analyst slot needs this much
constexpr double kAny = std::numeric_limits<double>::infinity(); // a token that needs "at least one"

int words_in(const std::string& s)
{
    int n = 0;
    bool in = false;
    for (char c : s) {
        const bool w = c != ' ';
        if (w && !in) ++n;
        in = w;
    }
    return n;
}

// The facts every snap-level event (pre-snap, the call, the result, the analyst, angles, flags) carries.
const std::vector<std::string> kSnapFacts = {
    "quarter", "clock", "down", "distance", "yardline", "to_goal", "red_zone", "goal_to_go", "margin", "wp", "two_minute",
    "late_close", "td_result", "blowout", "early", "playoff", "going_for_it", "hurry", "overtime", "home_offense",
    // the play
    "kind_pass", "kind_run", "kind_scramble", "kind_sack", "thrown", "has_target", "completed", "incomplete", "intercepted",
    "sacked", "dropped", "has_breakup", "throwaway", "contested", "tipped", "pressured", "blitz", "rushers", "man", "coverage",
    "shell", "play_action", "under_center", "screen", "air_yards", "yac", "gain", "first_down", "short_of_line", "near_line",
    "td", "turnover", "fumble", "fumble_lost", "safety", "route", "has_route", "route_depth", "quick", "throw_type",
    "throw_reason", "zone", "side", "big_play", "missed", "broken", "moves", "move_won", "bounced", "stuffed", "before_contact",
    "after_contact", "spot_play", "spot_said", "dd_said", "down_again", "read_step", "blind", "disguised", "unblocked", "picks", "busted", "stuff_cause", "pressure_source",
    "sep_catch", "caught_by_other", "foul", "foul_on_offense", "foul_accepted", "has_carrier", "has_tackler", "has_coverer",
    "out_of_bounds", "slid", "run", "sneak", "qb_keep", "excite",
    // after it
    "wp_after", "wp_swing", "wp_swing_abs", "lead_change", "lead_taken", "tied_now", "margin_after", "next_down",
    "next_distance", "next_decision", "possession_change", "points", "angle_top", "rep_kind", "career_kind", "size_kind", "size_side", "form_kind", "timeouts_off", "timeouts_def", "roster_kind", "roster_via", "roster_status",
    "form_league_rank", "form_near", "ties_kind", "ties_ago",
    // the line writer's (#110): where a run went, the flag's yards, the score before the snap, the drive so far
    "run_crossed", "run_side", "run_gap", "run_scheme", "run_design_side", "cutback", "foul_yards", "foul_first_down",
    "tied_before", "def_blitzes", "drive_count", "drive_gained", "drive_secs", "roll", "roll2", "roster_back_games",
    // what's at stake, concretely (Rob: "both teams know what's at stake" says nothing): the offense's third downs
    // today before this snap, field-goal range (the opponent's 37 or closer) now or if they convert
    "off_third_att", "off_third_conv", "off_third_rate", "fg_range_now", "fg_range_if",
    // how he went down (a run or a catch): 1 wrapped up, 2 a crowd (an assist), 3 a big hit, 4 dragged down by an arm
    // tackle, 5 driven back, 6 falling forward for more; has_assist
    "tackle_how", "has_assist",
    // The analyst's breakdown (research: broadcast-transcripts.md): where the sack or the pressure came from (sack_lane
    // 1 off the edge, 2 up the middle: the rusher's spot in the four-man line), the defence's look before the snap
    // (fooled: a disguise fooled the QB; press_bail: showed press and bailed; mugged: showed A-gap pressure; box:
    // defenders in the box; align_errors: defenders lined up wrong), the QB's pump fake (pump_bit: defenders who bit),
    // time to throw (ttt, s), the protection (blockers, chipped: the back's chip landed)
    "sack_lane", "fooled", "press_bail", "mugged", "box", "align_errors", "pump_bit", "ttt", "blockers", "chipped",
    // Today's numbers for the man with the ball (the result line: "his fifth catch today"): the catcher's catches and
    // yards, the carrier's carries and yards, the quarterback's completions, attempts, yards and receivers hit, a
    // tackler's tackles, a sacker's sacks; *_cross the mark this play passed (yards: 50, 100, 150; passing 200, 300, 400)
    "today_catches", "today_rec_yds", "today_rec_cross", "today_rush", "today_rush_yds", "today_rush_cross", "today_rush_moved", "today_rec_moved",
    "qb_today_comp", "qb_today_att", "qb_today_yds", "qb_today_cross", "qb_receivers", "qb_receiver_new",
    "tackler_today_tackles", "sacker_today_sacks",
    // Tier 3: the flag (offsetting; this foul by this team today, its accepted flags today, the home team flagged; a
    // touchdown, an interception, a big gain or a stop the flag took away; the flag gave a first down), the offense's
    // rushing today, the look before the snap (personnel, heavy: two or more backs and tight ends, shown_shell: the
    // shell they showed, -1 disguised), callbacks to the pre-game threads (cb_careless: the careless quarterback
    // throws one; cb_turnover: a turnover after "a turnover could decide it"; cb_upset: the underdog or the cold team
    // takes the lead; cb_key: the key to the game happening (its kind); cb_giveaways: a team the booth noted for its
    // giveaways gives it away again)
    "offsetting", "foul_repeat", "flag_again", "flag_count_team", "flagged_home", "wiped_td", "wiped_pick", "wiped_gain", "wiped_stop",
    "next_first", "off_rush_today", "has_fouler", "has_fouler_pos", "fouler_nth", "has_fouler_number", "personnel", "heavy", "personnel_new", "shown_shell", "cb_careless", "cb_turnover", "cb_upset", "cb_key",
    "cb_giveaways", "cb_careful"};
const std::vector<std::string> kSnapTokens = {
    "payoff_who", "payoff_team", "off", "def", "off_city", "def_city", "qb", "carrier", "catcher", "target", "tackler", "sacker", "interceptor", "breaker",
    "coverer", "misser", "gain", "gain_said", "gain_size", "throw_where", "spot_down", "hedge", "air", "route", "zone", "side", "spot", "spot_end", "down_distance",
    "next_down_distance", "play", "coverage", "move", "lead_score", "leader", "trailer", "clock", "quarter", "pbp", "analyst",
    "foul_words", "flagged", "personnel_words",
    // angles
    "star", "star_line", "hot_streak", "cold_streak", "drive_plays", "drive_yards", "drive_time", "sacks_count", "season_line",
    "timeouts_off_words", "timeouts_def_words", "roster_old_team", "roster_injury", "roster_pick", "form_to_go", "ties_name",
    "ties_place",
    // the line writer's
    "run_side", "run_gap", "run_scheme", "foul_yards", "margin_words", "score_before", "leader_before", "trailer_before",
    "drive_count", "drive_gained", "drive_clock", "roster_back", "off_third", "assister",
    // the analyst's breakdown; today's numbers
    "lane_words", "today_catch_ord", "today_rec_yds_words", "today_carries", "today_rush_words", "qb_today_line",
    "qb_today_yds_words", "qb_receivers_words", "tackles_words", "sacks_today_words",
    // Tier 3: the referee's call (ref_foul "Holding", ref_side "offense", ref_call "Ten-yard penalty. Repeat second
    // down."), the count (foul_nth "third", flag_nth), the spot after the play, the offense's rushing today, the box
    "ref_foul", "ref_foul_lower", "ref_side", "ref_side_cap", "ref_call", "ref_head", "foul_nth", "flag_nth", "spot_next",
    "off_rush_words", "box_words", "fouler", "fouler_pos", "fouler_nth", "fouler_number"};
const std::vector<TokenNeed> kSnapNeeds = {
    {"run_side", "run_crossed", 1, 1}, {"run_gap", "run_crossed", 1, 1}, {"run_scheme", "run_scheme", 1, 6},
    {"foul_yards", "foul_yards", 1, kAny}, {"leader_before", "tied_before", 0, 0}, {"trailer_before", "tied_before", 0, 0},
    {"drive_count", "drive_count", 1, kAny}, {"drive_gained", "drive_gained", 1, kAny}, {"drive_clock", "drive_secs", 1, kAny},
    {"carrier", "has_carrier", 1, 1},     {"catcher", "completed", 1, 1},      {"target", "has_target", 1, 1},
    {"tackler", "has_tackler", 1, 1},     {"sacker", "sacked", 1, 1},          {"interceptor", "intercepted", 1, 1},
    {"breaker", "has_breakup", 1, 1},     {"coverer", "has_coverer", 1, 1},    {"misser", "missed", 1, kAny},
    {"air", "has_target", 1, 1},          {"route", "has_route", 1, 1},        {"zone", "has_target", 1, 1},
    {"personnel_words", "personnel_new", 1, 1}, {"hedge", "near_line", 1, 1},         {"throw_where", "completed", 1, 1},   {"spot_down", "spot_play", 1, 1},         {"move", "moves", 1, kAny},             {"leader", "tied_now", 0, 0},
    {"trailer", "tied_now", 0, 0},        {"foul_words", "foul", 1, kAny},       {"flagged", "foul", 1, kAny},
    {"star", "angle_big_day", 1, kAny},     {"star_line", "angle_big_day", 1, kAny}, {"hot_streak", "angle_qb_hot", 1, kAny},
    {"cold_streak", "angle_qb_cold", 1, kAny}, {"drive_plays", "angle_drive", 1, kAny}, {"drive_yards", "angle_drive", 1, kAny},
    {"drive_time", "angle_drive", 1, kAny}, {"sacks_count", "angle_sacks_allowed", 1, kAny}, {"season_line", "angle_season_form", 1, kAny},
    {"roster_old_team", "angle_roster", 1, kAny}, {"roster_injury", "angle_roster", 1, kAny}, {"roster_pick", "angle_roster", 1, kAny}, {"roster_back", "roster_back_games", 1, kAny}, {"off_third", "off_third_att", 1, kAny}, {"assister", "has_assist", 1, 1},
    {"lane_words", "sack_lane", 1, 2}, {"today_catch_ord", "today_catches", 1, kAny}, {"today_rec_yds_words", "today_rec_yds", 1, kAny},
    {"today_carries", "today_rush", 1, kAny}, {"today_rush_words", "today_rush_yds", 1, kAny}, {"qb_today_line", "qb_today_att", 1, kAny},
    {"qb_today_yds_words", "qb_today_yds", 1, kAny}, {"qb_receivers_words", "qb_receivers", 1, kAny},
    {"tackles_words", "tackler_today_tackles", 1, kAny}, {"sacks_today_words", "sacker_today_sacks", 1, kAny},
    {"form_to_go", "form_near", 1, kAny}, {"ties_name", "ties_kind", 2, 3},
    {"ties_place", "ties_kind", 1, 3}, {"ref_foul", "foul", 1, kAny}, {"ref_foul_lower", "foul", 1, kAny},
    {"ref_side", "foul", 1, kAny}, {"ref_side_cap", "foul", 1, kAny}, {"ref_call", "foul", 1, kAny}, {"ref_head", "foul", 1, kAny},
    {"foul_nth", "foul_repeat", 1, kAny}, {"flag_nth", "flag_count_team", 1, kAny}, {"off_rush_words", "off_rush_today", 1, kAny},
    {"box_words", "box", 1, kAny}, {"fouler", "has_fouler", 1, 1}, {"fouler_pos", "has_fouler_pos", 1, 1}, {"fouler_nth", "fouler_nth", 1, kAny}, {"fouler_number", "has_fouler_number", 1, 1}};

const std::vector<std::string> kKickFacts = {
    "quarter", "clock", "margin", "wp", "two_minute", "late_close", "td_result", "blowout", "early", "playoff", "overtime", "kick_result",
    "touchback", "fair_catch", "returned", "return_td", "kick_out", "downed", "muffed", "blocked", "made", "short",
    "kick_distance", "net", "inside20", "return_yards", "big_return", "first_down", "td", "turnover", "points", "tied_now",
    "lead_change", "lead_taken", "foul", "foul_on_offense", "angle_top", "kind_kickoff", "kind_punt", "kind_fg", "kind_xp",
    "kind_two", "kind_onside", "kicker_game_fg_att", "kicker_game_fg_made", "kicker_known", "kicker_season_fg_att",
    "kicker_season_fg_made", "kicker_season_fg_long", "kicker_season_fg50_att", "kicker_season_fg50_made", "kicker_beyond_long",
    "foul_yards", "foul_first_down", "tied_before", "roll", "roll2",
    // Tier 3: the down before a kick (a punt or a kick in going-for-it country), the flag's count, the kneel
    "down", "distance", "yardline", "to_goal", "fg_range_now", "timeouts_off", "timeouts_def", "ends_game", "kneel_first",
    "offsetting", "foul_repeat", "flag_again", "flag_count_team", "flagged_home", "next_first", "quarter_open", "off_rush_today", "has_fouler", "has_fouler_pos", "fouler_nth", "has_fouler_number"};
const std::vector<std::string> kKickTokens = {
    "payoff_who", "kicking", "receiving", "kicker", "returner", "distance", "ret", "spot_next", "next_down_distance", "lead_score", "leader",
    "trailer", "foul_words", "flagged", "pbp", "analyst", "drive_plays", "drive_yards", "drive_time", "kicker_game",
    "kicker_season_fg", "kicker_season_long", "kicker_fifty", "foul_yards", "margin_words", "score_before", "leader_before",
    "trailer_before", "qb", "timeouts_def_words", "timeouts_off_words", "clock", "spot", "down_distance", "ref_foul", "ref_foul_lower",
    "ref_side", "ref_side_cap", "ref_call", "ref_head", "foul_nth", "flag_nth", "off_rush_words", "fouler", "fouler_pos", "fouler_nth", "fouler_number",
    "quarter"};
const std::vector<TokenNeed> kKickNeeds = {{"returner", "returned", 1, 1},     {"ret", "returned", 1, 1},
                                           {"leader", "tied_now", 0, 0},       {"trailer", "tied_now", 0, 0},
                                           {"foul_words", "foul", 1, kAny},      {"flagged", "foul", 1, kAny},
                                           {"drive_plays", "angle_drive", 1, kAny}, {"drive_yards", "angle_drive", 1, kAny},
                                           {"drive_time", "angle_drive", 1, kAny},
                                           {"kicker_game", "kicker_game_fg_att", 1, kAny},
                                           {"kicker_season_fg", "kicker_season_fg_att", 1, kAny},
                                           {"kicker_season_long", "kicker_season_fg_long", 1, kAny},
                                           {"kicker_fifty", "kicker_season_fg50_att", 1, kAny},
                                           {"foul_yards", "foul_yards", 1, kAny},
                                           {"leader_before", "tied_before", 0, 0}, {"trailer_before", "tied_before", 0, 0},
                                           {"ref_foul", "foul", 1, kAny}, {"ref_foul_lower", "foul", 1, kAny},
                                           {"ref_side", "foul", 1, kAny}, {"ref_side_cap", "foul", 1, kAny},
                                           {"ref_call", "foul", 1, kAny}, {"ref_head", "foul", 1, kAny}, {"foul_nth", "foul_repeat", 1, kAny},
                                           {"flag_nth", "flag_count_team", 1, kAny}, {"off_rush_words", "off_rush_today", 1, kAny},
                                           {"fouler", "has_fouler", 1, 1}, {"fouler_pos", "has_fouler_pos", 1, 1}, {"fouler_nth", "fouler_nth", 1, kAny}, {"fouler_number", "has_fouler_number", 1, 1}};

const std::vector<std::string> kSegmentFacts = {"quarter", "clock", "tied_now", "margin_abs", "playoff", "overtime", "has_pass_leader",
                                                "has_rush_leader", "has_rec_leader", "pass_leader_out", "rush_leader_out", "rec_leader_out", "late_close", "blowout", "points_total",
                                                // the teams' numbers (SegmentStats): home_ and away_ each
                                                "home_yards", "away_yards", "yards_diff", "home_third_att", "home_third_conv",
                                                "away_third_att", "away_third_conv", "home_giveaways", "away_giveaways",
                                                "home_top", "away_top", "top_diff", "home_rush_yds", "away_rush_yds", "home_flags",
                                                "away_flags", "home_leads",
                                                // the open (Rob 2026-12-01, more why): records, last games, and the analyst's reason
                                                "home_games", "away_games", "home_streak", "away_streak", "home_last_result",
                                                "away_last_result", "home_ls_games", "away_ls_games", "open_careless", "open_streaks",
                                                "open_gap", "open_shootout", "open_defences", "open_opener", "pass_leader_blitzed",
                                                // B4, the postgame: the leaders' numbers, the winner's turnover margin, the open's take
                                                "pass_leader_yds", "rush_leader_yds", "rec_leader_yds", "rec_leader_catches", "to_margin",
                                                "open_take"};
const std::vector<std::string> kSegmentTokens = {"home", "away", "home_city", "away_city", "pbp", "analyst", "leader", "trailer",
                                                 "lead_score", "quarter", "pass_leader", "pass_line", "rush_leader", "rush_line",
                                                 "rec_leader", "rec_line", "key_play", "home_yards_words", "away_yards_words",
                                                 "home_third", "away_third", "top_team", "top_words", "more_yards", "fewer_yards",
                                                 "more_yards_words", "fewer_yards_words",
                                                 "home_record", "away_record", "home_last_opponent", "away_last_opponent",
                                                 "home_last_score", "away_last_score", "home_ls_record", "away_ls_record", "careless_qb",
                                                 "careless_int", "careful_qb", "careful_int", "hot_team", "hot_n", "cold_team", "cold_n",
                                                 "fav", "fav_record", "dog", "dog_record", "home_scoring_nth", "away_scoring_nth",
                                                 "home_scoring_def_nth", "away_scoring_def_nth", "pbp_bio", "analyst_bio"};
const std::vector<TokenNeed> kSegmentNeeds = {{"leader", "tied_now", 0, 0},          {"trailer", "tied_now", 0, 0},
                                              {"pass_leader", "has_pass_leader", 1, 1}, {"pass_line", "has_pass_leader", 1, 1},
                                              {"rush_leader", "has_rush_leader", 1, 1}, {"rush_line", "has_rush_leader", 1, 1},
                                              {"rec_leader", "has_rec_leader", 1, 1},   {"rec_line", "has_rec_leader", 1, 1},
                                              {"home_yards_words", "home_yards", 20, kAny}, {"away_yards_words", "away_yards", 20, kAny},
                                              {"home_third", "home_third_att", 1, kAny},  {"away_third", "away_third_att", 1, kAny},
                                              {"top_team", "top_diff", 120, kAny},        {"top_words", "top_diff", 120, kAny},
                                              {"more_yards", "yards_diff", 1, kAny},      {"fewer_yards", "yards_diff", 1, kAny},
                                              {"more_yards_words", "yards_diff", 1, kAny}, {"fewer_yards_words", "yards_diff", 1, kAny},
                                              {"home_record", "home_games", 1, kAny},     {"away_record", "away_games", 1, kAny},
                                              {"home_last_opponent", "home_games", 1, kAny}, {"away_last_opponent", "away_games", 1, kAny},
                                              {"home_last_score", "home_games", 1, kAny}, {"away_last_score", "away_games", 1, kAny},
                                              {"home_ls_record", "home_ls_games", 1, kAny}, {"away_ls_record", "away_ls_games", 1, kAny},
                                              {"careless_qb", "open_careless", 1, kAny},  {"careless_int", "open_careless", 1, kAny},
                                              {"careful_qb", "open_careless", 1, kAny},   {"careful_int", "open_careless", 1, kAny},
                                              {"hot_team", "open_streaks", 1, kAny},      {"hot_n", "open_streaks", 1, kAny},
                                              {"cold_team", "open_streaks", 1, kAny},     {"cold_n", "open_streaks", 1, kAny},
                                              {"fav", "open_gap", 1, kAny},               {"fav_record", "open_gap", 1, kAny},
                                              {"dog", "open_gap", 1, kAny},               {"dog_record", "open_gap", 1, kAny},
                                              {"home_scoring_nth", "open_shootout", 1, kAny}, {"away_scoring_nth", "open_shootout", 1, kAny},
                                              {"home_scoring_def_nth", "open_defences", 1, kAny}, {"away_scoring_def_nth", "open_defences", 1, kAny}};

// The game's numbers (#110 group 1): event Note at a quiet drive start, for one team (note_).
const std::vector<std::string> kNoteFacts = {"note", "note_offense", "note_home", "quarter", "clock", "margin", "late_close", "blowout",
                                             "playoff", "third_att", "third_conv", "red_trips", "red_td", "red_fg", "giveaways",
                                             "pts_off_to", "flags", "top", "top_other", "rush_yds", "pass_yds", "run_pts",
                                             "other_giveaways", "third_rate", "run_team_gave_it_away"};
const std::vector<std::string> kNoteTokens = {"team", "other", "pbp", "analyst", "third_conv", "third_att", "red_trips", "red_td",
                                              "red_fg", "pts_off_to", "flags", "flags_nth", "top_words", "top_other_words",
                                              "rush_words", "run_pts", "lead_score", "giveaways"};

// The offense's personnel as a crew says it (review 2026-12-02: personnel never named before the snap): 11 "three
// receivers", 12 "two tight ends", 21 "two backs", 10 "four receivers", 00 "five receivers and nobody in the backfield".
std::string personnel_words(int p)
{
    const int rb = p / 10, te = p % 10, wr = std::max(0, 5 - rb - te);
    if (rb == 0) return number_words(wr) + (wr == 1 ? " receiver" : " receivers") + " and nobody in the backfield";
    if (rb == 1 && te <= 1) return number_words(wr) + " receivers";
    std::string s;
    if (rb >= 2) s = number_words(rb) + " backs";
    if (te >= 2) s += (s.empty() ? "" : " and ") + number_words(te) + " tight ends";
    else if (rb >= 2 && te == 0) s += " and " + number_words(wr) + " receivers";
    return s;
}

// "twelve touchdowns", "one interception", "no interceptions" (also the leaders' lines: "nine yards on one carries"
// was heard in the golden set)
std::string count_words(int n, const std::string& one, const std::string& many)
{
    if (n == 0) return "no " + many;
    return number_words(n) + " " + (n == 1 ? one : many);
}

std::string timeout_words(int n)
{
    return n == 0 ? std::string("no timeouts") : n == 1 ? std::string("one timeout") : number_words(n) + " timeouts";
}

// Time of possession, approximate: "nearly twenty minutes", "over eighteen minutes", "about a minute".
std::string minutes_words(double seconds)
{
    const double m = seconds / 60.0;
    const int whole = static_cast<int>(m);
    if (m < 1.5) return "about a minute";
    if (m - whole >= 0.75) return "nearly " + number_words(whole + 1) + " minutes";
    return "over " + number_words(whole) + " minutes";
}

std::string clock_span(double seconds)
{
    const int s = static_cast<int>(std::lround(seconds));
    const int m = s / 60, r = s % 60;
    if (m == 0) return number_words(r) + " seconds";
    if (r < 10) return (m == 1 ? std::string("a minute") : number_words(m) + " minutes");
    if (r >= 25 && r <= 35) return (m == 1 ? std::string("a minute") : number_words(m)) + std::string(m == 1 ? " and a half" : " and a half minutes");
    return (m == 1 ? std::string("a minute") : number_words(m) + " minutes") + " and " + number_words(r) + " seconds";
}

// Stat lines in words, never an exact yardage for a gain (Rob: spotted, not measured): "eight catches and over a
// hundred yards".
// A count as said: "a hundred and twenty", not "one hundred and twenty".
std::string amount_words(int n)
{
    std::string s = number_words(n);
    return s.rfind("one hundred", 0) == 0 ? "a" + s.substr(3) : s;
}
// A season or career mark in words: "a thousand", "fifteen hundred", "two thousand", "ten".
std::string mark_words(int mark)
{
    if (mark == 1000) return "a thousand";
    if (mark % 1000 == 0) return number_words(mark / 1000) + " thousand";
    if (mark >= 1100 && mark < 2000) return number_words(mark / 100) + " hundred";
    return number_words(mark);
}
// "twenty-fifth", "fortieth", "seventy-fifth", "hundredth", "hundred and twenty-fifth".
std::string big_ordinal(int n)
{
    return ordinal_words(n);
}

// A man's counted yards, as the graphic shows them: exact (review 2026-12-08: "just over ninety-five" was ninety-seven).
static std::string yards_exact(int yards)
{
    return number_words(yards) + (yards == 1 || yards == -1 ? " yard" : " yards");
}

std::string over_words(int yards)
{
    // (rounded the way a crew does: 190 is "nearly two hundred", not "over a hundred and fifty"; review 2026-12-02)
    if (yards >= 180 && yards % 100 >= 80) return "nearly " + number_words((yards / 100 + 1) * 100) + " yards";
    if (yards >= 300) return "over " + number_words(yards / 100 * 100) + " yards";
    if (yards >= 200) return "over two hundred yards";
    if (yards >= 150) return "over a hundred and fifty yards";
    if (yards >= 100) return "over a hundred yards";
    return number_words(yards) + (yards == 1 ? " yard" : " yards"); // a counted stat: exact under a hundred (review 2026-12-08)
}

// Where a run went (#110, the line writer's facts): the gap it crossed the line in, from the offense's view (y + its
// left): 0 up the middle, 1 off a guard, 2 off tackle, 3 around end, 4 out wide.
int run_gap_of(double y)
{
    const double a = std::abs(y);
    return a <= 1.2 ? 0 : a <= 2.2 ? 1 : a <= 3.6 ? 2 : a <= 7 ? 3 : 4;
}
int run_side_of(double y) { return std::abs(y) <= 1.2 ? 0 : y > 0 ? 1 : -1; }
std::string run_gap_words(double y)
{
    const std::string s = y > 0 ? "left" : "right";
    switch (run_gap_of(y)) {
    case 0: return "up the middle";
    case 1: return "inside, off the " + s + " guard";
    case 2: return "off " + s + " tackle";
    case 3: return "around " + s + " end";
    default: return "out wide to the " + s;
    }
}
std::string run_scheme_words(int scheme)
{
    static const char* const names[] = {"inside zone", "outside zone", "the dive", "power", "the counter", "the trap"};
    return scheme >= 0 && scheme < 6 ? names[scheme] : "";
}
// The score from one side: "up four", "down ten", "level".
std::string margin_words(int margin)
{
    if (margin == 0) return "level";
    return std::string(margin > 0 ? "up " : "down ") + number_words(std::abs(margin));
}
} // namespace

// Each storyline's team and the other team: {lead_change_team}, {lead_change_other} ... (each needs its own angle).
const std::vector<std::string> kAngleNames = {"lead_change", "tied", "comeback", "big_swing", "big_day", "qb_hot", "qb_cold", "drops",
                                              "stuffed", "sacks_allowed", "drive", "turnover_points", "three_out", "rookie_first",
                                              "revenge", "contract_year", "reputation", "background", "career", "size", "season_form", "roster", "ties"};
// A person's background (BoothInfo::background), per role on the snap: carrier_rookie, catcher_college ...
const std::vector<std::string> kRoles = {"qb", "carrier", "catcher", "target", "tackler", "sacker", "interceptor", "coverer", "breaker"};
const std::vector<std::string> kBgFacts = {"pos_group", "rookie", "years_pro", "draft_round", "pro_bowls", "contract_year", "revenge", "career_td",
                                           "career_pass_td", "rep_deep_thrower", "rep_scrambler", "rep_ball_hawk", "known",
                                           // his season so far and last season (#110 C3 stories; the sim's box scores)
                                           "season_games", "season_att", "season_comp", "season_pass_yds", "season_pass_td", "season_int",
                                           "season_rush", "season_rush_yds", "season_rush_td", "season_rec", "season_rec_yds",
                                           "season_rec_td", "season_sacks", "season_picks", "season_tackles", "last_games",
                                           "last_pass_yds", "last_pass_td", "last_int", "last_rush_yds", "last_rec", "last_rec_yds",
                                           "last_sacks", "season_fg_att", "season_fg_made", "season_fg_long", "season_fg50_att",
                                           "season_fg50_made",
                                           // roster firsts and the injury report (#110 group 2)
                                           "inj_status", "new_team", "debut", "first_start", "draft_pick", "draft_ago", "new_deal",
                                           // league leaders, ties to the other side (#110 groups 3 and 5)
                                           "lg_rank_pass_yds", "lg_rank_pass_td", "lg_rank_rush_yds", "lg_rank_rec_yds", "lg_rank_sacks",
                                           "lg_rank_picks", "hometown_game", "tie_kind", "tie_ago",
                                           // his game log this season (the earlier games' box scores): season highs, back
                                           // from an injury (the public reports: listed out last week)
                                           "games_logged", "best_rush_yds", "best_rec_yds", "best_pass_yds", "best_sacks", "best_catches",
                                           "back_games",
                                           // age and career (public), the film's style labels, his voice in interviews (#110 fog:
                                           // what he says, never the personality label; README "What the booth may know")
                                           "age", "season_nth", "years_team", "one_team", "rep_checkdown", "rep_bouncer", "voice",
                                           // his listed size, and big (1) or small (2) for his position group
                                           "height_in", "weight_lb", "size_kind"};
const std::vector<std::string> kBgTokens = {"pos_words", "college", "hometown", "draft_words", "inj_injury", "old_team", "pick_words", "tie_name",
                                            "tie_team", "tie_college", "back_words", "age_words", "season_words", "team_years_words",
                                            "height_words", "weight_words", "size_words"};
// A missing player (BoothInfo::missing), told as a story (kMissing).
const std::vector<std::string> kMissingFacts = {"out_rank", "out_group", "out_leader", "out_pro_bowl", "out_timeline", "out_weeks", "out_nth",
                                                "has_out_sub", "out_sub_first"};
const std::vector<std::string> kMissingTokens = {"out_name", "out_last", "out_pos", "out_role", "out_injury", "out_timeline_words"};
// Stories (#110 C3 stories): a team's season, the matchup, a quarterback's season.
const std::vector<std::string> kTeamStoryFacts = {"wins", "losses", "ties", "games", "streak", "last_result", "last_margin", "last_home",
                                                  "div_rank", "games_back", "seed", "week", "last_season_wins",
                                                  "last_season_playoff", "champion",
                                                  // #110 groups 3-5: the league's ranks, the power rankings, the coach, rest, the race
                                                  "team_count", "rank_scoring", "rank_scoring_def", "rank_rush", "rank_rush_def",
                                                  "rank_pass", "rank_pass_def", "rank_sacks", "rank_takeaways", "ppg", "papg", "rush_pg",
                                                  "rush_def_pg", "pass_pg", "pass_def_pg", "sacks", "takeaways", "power_rank",
                                                  "power_prev", "coach_known", "coach_side", "coach_new", "off_bye", "div_clinched",
                                                  "berth_clinched", "div_out", "clinch_div_if_win", "clinch_berth_if_win",
                                                  "elim_div_if_loss", "low_scoring", "low_scoring_def", "low_rush", "low_rush_def",
                                                  "low_pass", "low_pass_def", "low_sacks", "low_takeaways", "power_move",
                                                  // what the record is made of (#110, Rob: "so what?")
                                                  "point_diff", "diff_abs", "games_over", "home_wins", "home_losses", "home_games",
                                                  "road_wins", "road_losses", "road_games", "close_wins", "close_losses",
                                                  "close_games", "prev_result", "last_season_losses", "last_season_games"};
// A team's tokens (management's), said for the story's team and, prefixed other_, the other team. Each needs its fact.
const std::vector<std::pair<std::string, std::string>> kTeamStoryTokens = {
    {"rank_scoring_nth", "rank_scoring"}, {"rank_scoring_def_nth", "rank_scoring_def"}, {"rank_rush_nth", "rank_rush"},
    {"rank_rush_def_nth", "rank_rush_def"}, {"rank_pass_nth", "rank_pass"}, {"rank_pass_def_nth", "rank_pass_def"},
    {"rank_sacks_nth", "rank_sacks"}, {"rank_takeaways_nth", "rank_takeaways"}, {"ppg_words", "rank_scoring"},
    {"papg_words", "rank_scoring_def"}, {"rush_pg_words", "rank_rush"}, {"rush_def_pg_words", "rank_rush_def"},
    {"pass_pg_words", "rank_pass"}, {"pass_def_pg_words", "rank_pass_def"}, {"sacks_words", "rank_sacks"},
    {"takeaways_words", "rank_takeaways"}, {"power_nth", "power_rank"}, {"coach", "coach_known"}, {"coach_last", "coach_known"},
    {"diff_words", "diff_abs"}, {"home_record", "home_games"}, {"road_record", "road_games"}, {"close_record", "close_games"},
    {"last_season_record", "last_season_games"}};
// The place (BoothInfo::place), place_ facts in every story.
const std::vector<std::string> kPlaceFacts = {"roof", "surface", "capacity", "sellout", "altitude", "high_altitude", "neutral",
                                              "travel_km", "tz_diff", "transatlantic", "named"};
const std::vector<std::string> kMatchFacts = {"division", "rival", "rivalry", "meetings", "wins", "losses", "last", "last_won",
                                              "last_lost", "last_tied", "last_margin", "last_ago", "last_playoff", "streak",
                                              // Rob 2026-12-01 (more why): this season's meetings, last season's from this side
                                              "season_meetings", "ls_meetings", "ls_wins", "ls_losses"};
EventDef story_event(const std::string& name)
{
    EventDef e{name,
               {"story", "story_home", "story_offense", "quarter", "clock", "margin", "wp", "late_close", "blowout", "playoff", "overtime", "two_minute", "early"},
               {"team", "other", "team_city", "other_city", "record", "other_record", "record_if_win", "record_if_loss", "win_streak",
                "loss_streak", "last_opponent", "last_score", "seed_words", "div_place", "games_back", "meeting_score", "meeting_when",
                "series_streak", "qb", "qb_season_line", "qb_yards_words", "qb_td_words", "qb_int_words", "qb_last_line", "lead_score", "pbp", "analyst", "missing_qb",
                "stadium", "surface_words", "record_after", "final_score", "tz_words", "qb_to_go"},
               {{"record", "team_games", 1, kAny},
                {"record_if_win", "team_games", 1, kAny},
                {"record_if_loss", "team_games", 1, kAny},
                {"other_record", "other_games", 1, kAny},
                {"win_streak", "team_streak", 2, kAny},
                {"loss_streak", "team_streak", -kAny, -2},
                {"last_opponent", "team_games", 1, kAny},
                {"last_score", "team_games", 1, kAny},
                {"seed_words", "team_seed", 1, kAny},
                {"div_place", "team_div_rank", 1, kAny},
                {"games_back", "team_games_back", 0.5, kAny},
                {"meeting_score", "match_last", 1, 1},
                {"meeting_when", "match_last", 1, 1},
                {"series_streak", "match_streak", 2, kAny},
                {"qb_season_line", "qb_season_games", 1, kAny},
                {"qb_yards_words", "qb_season_games", 1, kAny},
                {"qb_td_words", "qb_season_games", 1, kAny},
                {"qb_int_words", "qb_season_games", 1, kAny},
                {"qb_last_line", "qb_last_games", 1, kAny},
                {"missing_qb", "team_missing_qb", 1, kAny},
                {"stadium", "place_named", 1, 1},
                {"record_after", "story", 10, 10},
                {"final_score", "story", 10, 10},
                {"tz_words", "place_tz_diff", 1, kAny},
                {"qb_to_go", "qb_milestone_near", 1, kAny},
                {"ls_series_words", "match_ls_meetings", 1, kAny}}};
    e.tokens.push_back("ls_series_words");
    for (const auto& [tk, fact] : kTeamStoryTokens) {
        e.tokens.push_back(tk);
        e.needs.push_back({tk, "team_" + fact, 1, kAny});
        e.tokens.push_back("other_" + tk);
        e.needs.push_back({"other_" + tk, "other_" + fact, 1, kAny});
    }
    for (const std::string& k : kPlaceFacts) e.facts.push_back("place_" + k);
    for (const char* k : {"result", "key_kind", "qb_milestone_near", "rec_gap"}) e.facts.push_back(k);
    for (const std::string& k : kMissingFacts) e.facts.push_back(k);
    for (const std::string& k : kMissingTokens) {
        e.tokens.push_back(k);
        e.needs.push_back({k, "story", 8, 8}); // (a missing-player story)
    }
    e.tokens.push_back("out_sub"); // who starts in his place (review 2026-12-02: "who replaces him?")
    e.needs.push_back({"out_sub", "has_out_sub", 1, 1});
    e.facts.push_back("team_missing_qb");
    e.facts.push_back("other_missing_qb");
    e.facts.push_back("team_missing");
    for (const std::string& k : kTeamStoryFacts) {
        e.facts.push_back("team_" + k);
        e.facts.push_back("other_" + k);
    }
    for (const std::string& k : kMatchFacts) e.facts.push_back("match_" + k);
    return e;
}

EventDef with_angle_teams(EventDef e)
{
    for (const std::string& a : kAngleNames) {
        e.tokens.push_back(a + "_team");
        e.tokens.push_back(a + "_other");
        e.tokens.push_back(a + "_player");
        e.needs.push_back({a + "_team", "angle_" + a, 1, kAny});
        e.needs.push_back({a + "_other", "angle_" + a, 1, kAny});
        e.needs.push_back({a + "_player", "angle_" + a, 1, kAny});
    }
    e.tokens.push_back("background_line");
    e.needs.push_back({"background_line", "angle_background", 1, kAny});
    // His age and career on a big play (Rob's note 2026-12-03): career_kind 1 the old hand (32+), 2 one team all career, 3 a
    // long career (ninth season+), 4 young (22 or under, not a rookie).
    // His size on a big play: size_kind 1 big / 2 small for his position, size_side 0 offense / 1 defense.
    for (const char* k : {"size_body", "size_height"}) {
        e.tokens.push_back(k);
        e.needs.push_back({k, "angle_size", 1, kAny});
    }
    for (const char* k : {"career_age", "career_season", "career_team_years"}) {
        e.tokens.push_back(k);
        e.needs.push_back({k, "angle_career", 1, kAny});
    }
    // Background per role: facts carrier_rookie ...; tokens {carrier_college} ... (the role's person must be known
    // and his background loaded: <role>_known = 1).
    for (const std::string& r : kRoles) {
        for (const std::string& f : kBgFacts) e.facts.push_back(r + "_" + f);
        for (const std::string& t : kBgTokens) {
            e.tokens.push_back(r + "_" + t);
            e.needs.push_back({r + "_" + t, r + "_known", 1, 1});
        }
    }
    return e;
}

void Booth::declare(RuleSet& rules)
{
    // Referee: his announcement; Verdict: the analyst on the flag; FlagResult: the down after a flag took the play
    // away; Decision: the analyst before a fourth-down try; Read: the analyst before the snap on the defense's look.
    for (const char* e : {"PreSnap", "PlayCall", "Result", "Analyst", "Angle", "Flag", "Follow", "Referee", "Verdict", "FlagResult",
                          "Decision", "Read", "Tally", "AnalystMore", "Personnel"})
        rules.declare(with_angle_teams({e, kSnapFacts, kSnapTokens, kSnapNeeds}));
    // PenaltyRef / PenaltyVerdict: the same for a flag before the snap; KickDecision: the analyst on a punt or a kick
    // in going-for-it country.
    for (const char* e : {"Kickoff", "Onside", "Punt", "FieldGoal", "ExtraPoint", "TwoPoint", "Fake", "Kneel", "Penalty", "KickFollow",
                          "PenaltyRef", "PenaltyVerdict", "KickDecision"})
        rules.declare(with_angle_teams({e, kKickFacts, kKickTokens, kKickNeeds}));
    for (const char* e : {"QuarterEnd", "Halftime", "TwoMinute", "GameEnd", "SegmentFollow"})
        rules.declare({e, kSegmentFacts, kSegmentTokens, kSegmentNeeds});
    // The welcome can name the stadium (voice bible: the welcome, the crew's names and the matchup in one line).
    {
        EventDef open{"GameOpen", kSegmentFacts, kSegmentTokens, kSegmentNeeds};
        open.facts.push_back("place_named");
        open.tokens.push_back("stadium");
        open.needs.push_back({"stadium", "place_named", 1, 1});
        open.facts.insert(open.facts.end(), {"week", "place_sellout"});
        open.tokens.push_back("week_words");
        open.needs.push_back({"week_words", "week", 1, kAny});
        rules.declare(open);
        // The stakes, right after the welcome (review 2026-12-08: the week, home and away, and the stakes in the first
        // two lines): open_stakes 1 both in playoff position, 2 one in and one out, 3 both out and both still in it.
        EventDef stakes = open;
        stakes.name = "OpenStakes";
        stakes.facts.push_back("open_stakes");
        stakes.tokens.insert(stakes.tokens.end(), {"stakes_in", "stakes_out"});
        stakes.needs.push_back({"stakes_in", "open_stakes", 2, 2});
        stakes.needs.push_back({"stakes_out", "open_stakes", 2, 2});
        rules.declare(stakes);
    }
    // The play-by-play hands the open to the analyst before his key to the game (Rob 2026-12-02: the open "inhuman").
    // The kickoff that starts each half (and overtime) set up before the kick (Rob 2026-12-03: the open never said who
    // kicks off): kick_set 1 the game's first, 2 the second half's, 3 overtime's.
    // #90 momentum: mom_kind 1 a team got rolling (mom_swung: it was the other side's), 2 the run is over (mom_team
    // stopped it); mom_level the team's level (3-5 rolling), mom_home, mom_margin (the team's), late, blowout; mom_cause
    // (A5) what that team did last since the last note: 1 scored, 2 took the ball away, 3 got a stop, 4 a big play, 0
    // none; mom_cause_ago the records since (a touchdown's kickoff is 2).
    for (const char* e : {"Momentum", "MomentumFollow"})
        rules.declare({e, {"mom_kind", "mom_level", "mom_swung", "mom_home", "mom_margin", "mom_cause", "mom_cause_ago", "mom_decided", "quarter", "clock", "blowout", "late", "playoff"},
                       {"mom_team", "mom_other", "home_city", "pbp", "analyst"}, {}});
    rules.declare({"KickoffSet", {"kick_set", "kick_home", "playoff", "quarter", "margin", "tied_now"},
                   {"kicking", "receiving", "kicker", "pbp", "analyst", "home", "away"}, {}});
    rules.declare({"OpenHandoff", {"quarter", "playoff", "key_kind"}, {"analyst_first", "pbp", "home", "away"}, {}});
    for (const char* e : {"Note", "NoteFollow"}) rules.declare({e, kNoteFacts, kNoteTokens, {}});
    rules.declare(with_angle_teams({"ClockNote", kSnapFacts, kSnapTokens, kSnapNeeds}));
    rules.declare(with_angle_teams({"KickSetup", kKickFacts, kKickTokens, kKickNeeds}));
    rules.declare({"SegmentStats", kSegmentFacts, kSegmentTokens, kSegmentNeeds});
    // In-game injuries (P21): Injury (down on the play), InjuryUpdate (back, out, hurt again); their follow-ups.
    {
        std::vector<std::string> facts = {"inj_group", "inj_qb", "inj_severity", "inj_head", "inj_contact", "inj_on_ball", "inj_status", "inj_home",
                                          "inj_off", "inj_margin", "quarter", "inj_backup_qb", "inj_team_qb_other", "hurt_known", "has_inj_sub",
                                          "inj_sub_seen", "blowout"};
        for (const std::string& b : kBgFacts) facts.push_back("hurt_" + b);
        for (const char* e : {"Injury", "InjuryFollow", "InjuryUpdate", "InjuryUpdateFollow"})
            rules.declare({e, facts, {"inj_player", "inj_team", "inj_other", "inj_pos", "inj_area", "inj_area_that", "inj_area_injury", "backup_qb", "inj_team_qb", "inj_sub", "pbp", "analyst"},
                           {{"backup_qb", "inj_backup_qb", 1, 1}, {"inj_team_qb", "inj_team_qb_other", 1, 1}, {"inj_sub", "has_inj_sub", 1, 1}}});
    }
    // The week's interviews (P20): a player on his first touch (his background, iv_*), the head coach at his team's
    // first drive (the team's season facts and ranks).
    {
        std::vector<std::string> facts = {"quarter", "margin", "iv_known"};
        std::vector<std::string> tokens = {"iv_player", "iv_team", "iv_other", "pbp", "analyst"};
        std::vector<TokenNeed> needs;
        for (const std::string& b : kBgFacts) facts.push_back("iv_" + b);
        for (const std::string& t : kBgTokens) {
            tokens.push_back("iv_" + t);
            needs.push_back({"iv_" + t, "iv_known", 1, 1});
        }
        for (const char* e : {"Interview", "InterviewFollow"}) rules.declare({e, facts, tokens, needs});
        std::vector<std::string> cf = {"quarter", "home", "coach_known", "coach_new", "coach_side", "team_count", "streak", "wins",
                                       "losses", "games"};
        std::vector<std::string> ct = {"coach", "coach_last", "team", "other", "pbp", "analyst", "team_qb"};
        std::vector<TokenNeed> cn = {{"coach", "coach_known", 1, 1}, {"coach_last", "coach_known", 1, 1}};
        for (const char* r : {"scoring", "scoring_def", "rush", "rush_def", "pass", "pass_def", "sacks", "takeaways"}) {
            cf.push_back(std::string("rank_") + r);
            ct.push_back(std::string("rank_") + r + "_nth");
            cn.push_back({std::string("rank_") + r + "_nth", std::string("rank_") + r, 1, kAny});
        }
        rules.declare({"CoachInterview", cf, ct, cn});
    }
    // A timeout called (Tier 3): who (caller_off: the offense about to snap), the caller's margin and timeouts left,
    // the try coming (kick_next: a field goal, icing the kicker).
    for (const char* e : {"Timeout", "TimeoutFollow"})
        rules.declare({e, {"caller_off", "caller_margin", "caller_left", "kick_next", "quarter", "clock", "two_minute", "down", "distance",
                           "late_close", "to_goal", "roll", "caller_against"},
                       {"caller", "other", "caller_left_words", "caller_nth", "clock", "down_distance", "pbp", "analyst", "quarter"}, {}});
    rules.declare({"TimeoutsLeft", {"tl_end", "tl_left", "tl_had_ball", "tl_points", "tl_margin", "tl_fg_range"}, {"tl_team", "tl_other", "tl_left_words", "pbp", "analyst"}, {}});
    rules.declare({"Milestone", {"milestone_kind", "quarter", "margin"}, {"milestone_player", "milestone_words", "pbp", "analyst"}, {}});
    rules.declare({"KeyCheck", {"key_kind", "key_good", "key_stat", "key_home", "quarter", "margin"},
                   {"key_team", "key_other", "key_stat_words", "pbp", "analyst"}, {}});
    rules.declare({"Elsewhere", {"rival_side", "rival_lost", "margin", "tie", "same_conf", "quarter", "clock", "final", "scoreless"},
                   {"winner", "loser", "final_score", "rival_team", "leader", "trailer", "score_now", "at_point", "home_team", "away_team", "pbp", "analyst"},
                   {{"rival_team", "rival_side", 0, 1}, {"winner", "final", 1, 1}, {"loser", "final", 1, 1}, {"final_score", "final", 1, 1},
                    {"leader", "final", 0, 0}, {"trailer", "final", 0, 0}, {"score_now", "final", 0, 0}, {"at_point", "final", 0, 0}}});
    for (const char* e : {"Story", "StoryFollow"}) {
        EventDef d = story_event(e);
        for (const std::string& f : kBgFacts) d.facts.push_back("qb_" + f);
        for (const std::string& t : kBgTokens) {
            d.tokens.push_back("qb_" + t);
            d.needs.push_back({"qb_" + t, "qb_known", 1, 1});
        }
        rules.declare(d);
    }
    rules.declare_global_facts({"said_*", "mem_*", "angle_*", "after_*", "call_*", "payoff_*", "snap_*", kSelfHeard});
    // booth plan 5: the sifter's stories, in every query
    rules.declare_global_facts({"story.*", "brewing.*", "called_wrong.*", "now.*"});
    // booth plan 7c: back to a story the 3D ticker cut at the snap
    rules.declare({"Resume", {"quarter", "clock", "margin", "late_close", "blowout", "cut_pbp"}, {"cut_line", "pbp", "analyst"}, {}});
    rules.declare({"Sifted", {"quarter", "clock", "margin", "late_close", "playoff", "sift_kind"},
                   {"story_team", "story_other", "story_player", "story_victim", "pbp", "analyst"}, {}});
    declare_fact_types(rules); // what each fact's number means (fact_types.cpp, booth plan 1a)
}

Booth::Booth(const RuleSet& rules, BoothInfo info)
    : rules_(rules), info_(std::move(info))
{
    mem_.set_seed(info_.seed); // the shuffle bags' draws (booth plan 1d)
    sifter_ = Sifter(rules_.patterns());
    // booth plan 4b: the rules that call back to their own last airing, asked once a game
    for (const Rule& r : rules_.rules())
        for (const Condition& c : r.when)
            if (c.key == kSelfHeard) {
                const std::string key = heard_key(r);
                const int ago = info_.rule_heard_ago ? info_.rule_heard_ago(key) : -1;
                heard_ago_[key] = ago < 0 ? kNotHeard : ago;
            }
}

std::string Booth::position_name(int p) const
{
    if (p == fsim::kPersonQB) return "the quarterback";
    if (p == fsim::kPersonReceiver + 4) return "the back";
    if (p >= fsim::kPersonReceiver && p < fsim::kPersonLine) return "the receiver";
    if (p >= fsim::kPersonRush && p < fsim::kPersonDefender) return "the pass rusher";
    if (p == fsim::kKickerPerson) return "the kicker";
    if (p == fsim::kPunterPerson) return "the punter";
    if (p == fsim::kPersonRET) return "the returner";
    if (p == fsim::kPersonTE) return "the tight end";
    return "the defender";
}

// Rob 2026-12-01: yardage is said with its unit ("for about five yards", "picks up nearly thirty yards").
static std::string with_yards(const std::string& t)
{
    const bool done = t.find("yard") != std::string::npos || t == "no gain";
    return done ? t : t + " yards";
}

std::string Booth::person(int team, int p, bool full)
{
    const std::string name = full ? (info_.full_name ? info_.full_name(team, p) : std::string())
                                  : (info_.last_name ? info_.last_name(team, p) : std::string());
    return name.empty() ? position_name(p) : name;
}

// Half and half, the same for a seed, a snap and a man (not drawn from the line roll, so it moves no other line).
// Full name or surname off the field (and a coach's): a draw keyed like the city turn (record, event, follow-up depth,
// the man, his place among the names drawn for on this line), so a line added or dropped earlier flips no later coin
// (it hashed the game's running line count).
bool Booth::coin(int who)
{
    const int nth = person_names_in_line_++;
    const std::string key = "name|" + std::to_string(index_) + "|" + draw_event_ + "|" + std::to_string(depth_) + "|" +
                            std::to_string(who) + "|" + std::to_string(nth);
    return draw_below(info_.seed, key, 2) != 0;
}

const Booth::Background& Booth::background(int team, int p)
{
    const auto key = std::make_pair(team, p);
    auto it = backgrounds_.find(key);
    if (it != backgrounds_.end()) return it->second;
    Background b;
    if (info_.background) {
        info_.background(team, p, b.facts, b.tokens);
        b.facts["known"] = 1;
    }
    return backgrounds_.emplace(key, std::move(b)).first->second;
}

void Booth::role_background(Facts& f, const char* role, int team, int p)
{
    if (p == -1) return;
    const Background& b = background(team, p);
    for (const auto& [k, v] : b.facts) f[std::string(role) + "_" + k] = v;
    for (const auto& [k, v] : b.tokens) tok_[std::string(role) + "_" + k] = v;
}

std::string Booth::team_form(std::string base, char form)
{
    const bool cap = !base.empty() && std::isupper(static_cast<unsigned char>(base[0]));
    if (cap) base[0] = char(std::tolower(static_cast<unsigned char>(base[0])));
    const auto it = tok_.find(base);
    const std::string nick = it == tok_.end() ? std::string() : it->second;
    int t = -1;
    for (int i = 0; i < 2; ++i)
        if (!nick.empty() && nick == info_.team[std::size_t(i)]) t = i;
    const std::size_t cur = lines_.size();
    char kind = 'n';
    if (t >= 0 && team_rotation_) {
        TeamVoice& v = voice_[std::size_t(t)];
        const std::size_t never = std::size_t(-1);
        const bool recent = v.line != never && v.line + 1 >= cur; // named on the line before, or earlier on this one
        const bool subject = form == 's' || form == 'v';
        // "they" / "them" / "their": the line before (or this one) had this team as its subject, and no other team
        // has been named since
        bool pronoun_ok = (subject || form == 'o' || form == 'p') && last_team_ == t && subject_team_ == t &&
                          subject_line_ != never && subject_line_ + 1 >= cur;
        // Week 10 review (Rob 2026-12-12): not across a play ("They lead seven to three" on the kick after a line about
        // the other team's catch), and not back to a line that named both teams ("Miami made them pay." then "a lineman
        // for them").
        if (pronoun_ok && subject_line_ < cur && subject_line_ < lines_.size() && lines_[subject_line_].snap != index_)
            pronoun_ok = false;
        if (pronoun_ok && subject_line_ < cur)
            for (const TeamName& n : team_names_)
                if (n.line == subject_line_ && n.team != t) pronoun_ok = false;
        // the city: never as the subject of a verb that agrees with a plural ("Pittsburgh have")
        const bool city_ok = form != 's' && !info_.city[std::size_t(t)].empty();
        if (form == 'd')
            kind = v.last_tag != 'd' ? 'd' : (city_ok && recent && v.kind == 'n' ? 'c' : 'n');
        else if (pronoun_ok && !(recent && v.kind == 'p'))
            kind = 'p';
        else if (city_ok && ((recent && v.kind == 'n') || city_turn(t)))
            kind = 'c';
        if (form == 'd') v.last_tag = kind;
    }
    std::string out;
    if (kind == 'd') {
        omitted_ = true;
    } else if (kind == 'p') {
        out = form == 'p' ? "their" : form == 'o' ? "them" : "they";
    } else if (kind == 'c') {
        const std::string& c = info_.city[std::size_t(t)];
        out = form == 'a' ? "the " + c : c;
        if (form == 'p') out += "'s";
    } else {
        out = form == 'd' ? nick : "the " + nick;
        if (form == 'p') out += nick.empty() || nick.back() != 's' ? "'s" : "'";
    }
    if (t < 0 && !nick.empty()) last_team_ = -2; // another team (elsewhere, last week's opponent): no "they" after it
    if (t >= 0) {
        team_names_.push_back({cur, t, form, kind});
        if (kind != 'd') team_named(t, kind);
        if (form == 's' || form == 'v') {
            subject_team_ = t;
            subject_line_ = cur;
        }
    }
    if (cap && !out.empty()) out[0] = char(std::toupper(static_cast<unsigned char>(out[0])));
    return out;
}

// The city now and then on a fresh mention (booth plan 1d): a draw keyed by the record, the event, the follow-up depth,
// the team and the name's place in the line, so a changed line elsewhere moves no city turn (it was a running count of
// names since the city, which a changed line shifted for the rest of the drive).
bool Booth::city_turn(int team)
{
    const int nth = team_names_in_line_++;
    const std::string key = "city|" + std::to_string(index_) + "|" + draw_event_ + "|" + std::to_string(depth_) + "|" +
                            std::to_string(team) + "|" + std::to_string(nth);
    return static_cast<int>(draw_below(info_.seed, key, 100)) < kCityShare;
}

void Booth::team_named(int team, char kind)
{
    TeamVoice& v = voice_[std::size_t(team)];
    v.line = lines_.size();
    v.kind = kind;
    last_team_ = team;
}

// The men a line's tokens name (booth plan 1e: read from the raw line, so a check can let the line go before anything
// is recorded).
Booth::Committed Booth::committed() const
{
    Committed c;
    c.mem = mem_;
    c.voice = voice_;
    c.last_team = last_team_;
    c.subject_team = subject_team_;
    c.subject_line = subject_line_;
    c.team_names = team_names_.size();
    c.spotted = spotted_.size();
    c.mentioned = mentioned_;
    c.angle_named = angle_named_;
    c.named_full = named_full_;
    c.setups = setups_;
    c.hedges = hedges_;
    c.angle_snap = angle_snap_;
    c.dd_said = dd_said_;
    c.dd_said_at = dd_said_at_;
    c.angles = angles_;
    c.tally = tally_;
    return c;
}

void Booth::restore(const Committed& c)
{
    mem_ = c.mem;
    voice_ = c.voice;
    last_team_ = c.last_team;
    subject_team_ = c.subject_team;
    subject_line_ = c.subject_line;
    team_names_.resize(c.team_names);
    spotted_.resize(c.spotted);
    mentioned_ = c.mentioned;
    angle_named_ = c.angle_named;
    named_full_ = c.named_full;
    setups_ = c.setups;
    hedges_ = c.hedges;
    angle_snap_ = c.angle_snap;
    dd_said_ = c.dd_said;
    dd_said_at_ = c.dd_said_at;
    angles_ = c.angles;
    tally_ = c.tally;
}

std::set<std::pair<int, int>> Booth::men_in(const std::string& raw) const
{
    std::set<std::pair<int, int>> out;
    static const std::regex tok(R"(\{([A-Za-z_0-9.]+)\})");
    for (auto it = std::sregex_iterator(raw.begin(), raw.end(), tok); it != std::sregex_iterator(); ++it) {
        const std::string name = (*it)[1].str();
        if (const auto pit = tok_person_.find(name); pit != tok_person_.end()) out.insert(pit->second);
    }
    return out;
}

std::string Booth::token(const std::string& name)
{
    if (const std::size_t dot = name.find('.'); dot != std::string::npos && dot + 2 == name.size())
        return team_form(name.substr(0, dot), name[dot + 1]);
    const auto pit = tok_person_.find(name);
    if (pit != tok_person_.end()) {
        const auto key = pit->second;
        // Rob 2026-12-03: a man in the game action is his surname. Off the field (an introduction, a story, an injury, an
        // interview) about half the time his full name: always the first time the game hears of him, and never twice
        // in one line ("Vernon Curtis ... Curtis").
        if (!full_names_) return person(key.first, key.second, false);
        const bool intro = mentioned_.insert(key).second;
        const bool in_line = !line_named_.insert(key).second;
        return person(key.first, key.second, !in_line && (intro || coin(key.first * 64 + key.second)));
    }
    // A coach or a missing man by name: the same half and half (the lines that hold them are all off the field).
    if (name == "coach" || name == "out_name") {
        const auto it = tok_.find(name), last = tok_.find(name == "coach" ? "coach_last" : "out_last");
        if (it == tok_.end()) return "";
        // The first time the game hears of him, always the full name (voice bible: a report names the man in full).
        if (named_full_.insert(it->second).second) return it->second;
        if (last != tok_.end() && !last->second.empty() && !coin(1000 + static_cast<int>(it->second.size())))
            return last->second;
        return it->second;
    }
    const auto it = tok_.find(name);
    if (it == tok_.end()) return name == "league" ? info_.league : "";
    // a game team named some other way (a bare {off}, a city token): the next form token knows
    if (!it->second.empty()) {
        bool ours = false;
        for (int i = 0; i < 2; ++i) {
            if (it->second == info_.team[std::size_t(i)]) team_named(i, 'n'), ours = true;
            else if (it->second == info_.city[std::size_t(i)]) team_named(i, 'c'), ours = true;
        }
        // a team from outside this game ("a loss to the Freedom"): "they" can't follow it
        static const std::set<std::string> others = {"last_opponent", "home_last_opponent", "away_last_opponent", "old_team",
                                                     "new_team", "roster_old_team", "winner", "loser", "rival_team", "home_team",
                                                     "away_team", "top_team", "tie_team", "one_team", "champion", "leader", "trailer"};
        if (!ours && others.count(name)) last_team_ = -2;
    }
    // Spotted numbers are checked against the truth (tests).
    if (name == "gain" || name == "gain_said" || name == "gain_size" || name == "hedge" || name == "air" || name == "ret") {
        const std::string truth_key = "truth_" + name;
        const auto t = tok_.find(truth_key);
        if (t != tok_.end()) {
            const double v = std::stod(t->second);
            spotted_.push_back({v, name == "hedge"       ? hedge_gain(v)
                                   : name == "gain_size" ? size_gain(v, index_)
                                   : name == "gain" || name == "gain_said" ? exact_gain(v)
                                                                            : spot_distance(v)});
        }
    }
    return it->second;
}

// Payoffs (voice bible: pay off what was set up): this play against the setups said earlier. Facts payoff_tested (the
// tested man's plays so far, on a play he made), payoff_beaten (the other side won at him), payoff_hurt (the man on
// the injury report made a big run), payoff_crowd (the visitors jumped again); token {payoff_who} (his surname).
void Booth::payoffs(Facts& f, const fsim::PlayRecord& rec, int o, int df)
{
    tok_["payoff_who"].clear();
    tok_["payoff_name"].clear();
    tok_["payoff_team"].clear();
    const auto full = [&](int team, int p) { return p >= 0 ? person(team, p, true) : std::string(); };
    const double gain = f["gain"];
    for (Setup& s : setups_) {
        if (s.paid >= 2 || s.name.empty()) continue;
        auto hit = [&](int team, int p, const char* fact, double value) {
            f[fact] = value;
            tok_["payoff_who"] = person(team, p, false);
            tok_["payoff_name"] = s.name;
            tok_["payoff_team"] = info_.team[std::size_t(team)];
        };
        auto hit_team = [&](const char* fact, double value) {
            f[fact] = value;
            tok_["payoff_name"] = s.name;
        };
        const bool offense_named = info_.team[std::size_t(o)] == s.name;
        const int since = index_ - s.snap;
        // Predictions with a condition the next snaps settle (review 2026-12-08, 6): each checked once, then closed.
        if (s.kind == "pa_call") { // "they'll load up against the run on third and short; that's when play-action works"
            if (s.done || !offense_named || since < 1) continue;
            s.done = true;
            if (since <= 2 && rec.play_action) hit_team("payoff_pa", gain >= 4 ? 1 : 2);
            continue;
        }
        if (s.kind == "punt_call") { // "miss, and it's probably a punt": they went for it instead
            if (s.done || !offense_named || since < 1) continue;
            s.done = true;
            if (since <= 2 && rec.down == 4) hit_team("payoff_went", 1);
            continue;
        }
        if (s.kind == "stop_call") { // "one stop, and they start in good field position": the fourth down it was said on
            if (s.done || !offense_named) continue;
            s.done = true;
            if (since == 0 && rec.down == 4 && !rec.first_down && !rec.touchdown) hit_team("payoff_stop", 1);
            continue;
        }
        if (s.kind == "want_sneak") { // "on fourth and one, I'd want a quarterback sneak": what they ran on that snap
            if (s.done || !offense_named) continue;
            s.done = true;
            if (since == 0 && rec.down == 4) hit_team("payoff_sneak", 1);
            continue;
        }
        if (s.kind == "plan_run" || s.kind == "plan_pass") { // the coach's plan against his team's first three snaps
            if (s.done || !offense_named) continue;
            if (rec.kind == PlayKind::Run) ++s.runs;
            else ++s.passes;
            if (s.runs + s.passes < 3) continue;
            s.done = true;
            if (s.kind == "plan_run" && s.passes == 3) hit_team("payoff_plan_off", 1);
            if (s.kind == "plan_pass" && s.runs == 3) hit_team("payoff_plan_off", 2);
            continue;
        }
        if (s.kind == "tested" && !s.done && s.plays == 0 && s.paid == 0 && since >= 30 && rec.quarter <= 3) {
            // the man they'd test, never tested: the thread closes quietly ("so far, so good")
            for (int t : {0, 1})
                for (int pp = 0; pp < fsim::kPeople; ++pp)
                    if (tok_["payoff_team"].empty() && full(t, pp) == s.name) {
                        // "hasn't had much to do": only true of a man the box score hasn't seen (a replacement on
                        // offense who has caught the ball isn't quiet; Chapman, week 14 regenerated)
                        const Tally& ty = tally(t, pp);
                        if (ty.att + ty.rush + ty.catches + ty.tackles + ty.sacks + ty.picks + ty.other_plays > 0) continue;
                        s.done = true;
                        hit(t, pp, "payoff_quiet", 1);
                    }
            if (s.done) continue;
        }
        if (s.kind == "tested") {
            const bool stop = (rec.tackler >= 0 && full(df, rec.tackler) == s.name && gain <= 2) ||
                              (rec.sacker >= 0 && full(df, rec.sacker) == s.name) ||
                              (rec.interceptor >= 0 && full(df, rec.interceptor) == s.name) ||
                              (rec.breakup >= 0 && full(df, rec.breakup) == s.name);
            const int who = rec.sacker >= 0 ? rec.sacker : rec.interceptor >= 0 ? rec.interceptor : rec.breakup >= 0 ? rec.breakup : rec.tackler;
            if (stop) hit(df, who, "payoff_tested", ++s.plays);
            else if (rec.completed && rec.covered_by >= 0 && full(df, rec.covered_by) == s.name && gain >= 10) hit(df, rec.covered_by, "payoff_beaten", 1);
        } else if (s.kind == "hurt") {
            if (rec.carrier >= 0 && full(o, rec.carrier) == s.name && gain >= 10) hit(o, rec.carrier, "payoff_hurt", 1);
        } else if (s.kind == "crowd") {
            // the visitors' false start (a foul before the snap on the team that isn't home: the setup names the home team)
            if (rec.kind == PlayKind::NoPlay && rec.foul && f["flagged_home"] == 0 && info_.team[0] == s.name) {
                f["payoff_crowd"] = 1;
                tok_["payoff_name"] = s.name;
            }
        }
    }
}

void Booth::dd_check(const std::string& text)
{
    if (dd_next_text_.empty()) return;
    std::string said = text;
    for (char& ch : said) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    if (said.find(dd_next_text_) != std::string::npos) {
        dd_said_ = dd_next_;
        dd_said_at_ = lines_.size();
    }
}

void Booth::say(const std::string& event, const std::string& slot, Facts facts, double at, int quarter, double clock, bool follow)
{
    mem_.add_to(facts, index_);
    full_names_ = slot == "story" || slot == "segment" || slot == "note" || slot == "angle" || slot == "injury" || slot == "interview" ||
                  event == "SegmentFollow" || event == "StoryFollow" || event == "InjuryUpdateFollow"; // off the field
    line_named_.clear();
    draw_event_ = event; // the city turn's draw key (booth plan 1d)
    team_names_in_line_ = 0;
    person_names_in_line_ = 0;
    // The line link: the subjects the line just before left on the table, while nothing has happened since (the same
    // snap). A new game event (the snap, a whistle) starts a new snap and ends the link.
    if (!lines_.empty() && lines_.back().snap == index_)
        for (const std::string& s : lines_.back().says) facts["after_" + s] = 1;
    // What anyone said earlier on this snap (snap_<subject>): Harmon's read before the snap, called back after the play
    // instead of said again as new (week 14 replay, 2026-12-04)
    for (auto it = lines_.rbegin(); it != lines_.rend() && it->snap == index_; ++it)
        for (const std::string& s : it->says) facts["snap_" + s] = 1;
    // the next down and distance is already said on this snap ("Third and eight for the Forge."): Harmon's next beat
    // doesn't open with it again (week 14 v8, 2026-12-07)
    if (!dd_next_text_.empty() && dd_said_ == dd_next_) facts["snap_next_dd"] = 1;
    // what the line just before, or any line on this snap, restated (review 2026-12-08, 4d): a rule with the same tag
    // doesn't follow it ("Welch is hit... keeps churning!", the result, then "Welch was hit early and still finished")
    if (!lines_.empty() && !lines_.back().restates.empty()) facts["prev_restates_" + lines_.back().restates] = 1;
    for (auto it = lines_.rbegin(); it != lines_.rend() && it->snap == index_; ++it)
        if (!it->restates.empty()) facts["prev_restates_" + it->restates] = 1;
    for (const auto& [id, ago] : heard_ago_) facts["heard_ago:" + id] = ago; // booth plan 4b (read by fact_for)
    for (const SiftNote& n : sift_notes_)
        if (n.until >= index_) facts[n.fact] = 1; // booth plan 5: the sifter's stories
    if (info_.query_log) info_.query_log(event, facts); // tools and tests: reads only
    // Booth plan 1e: the pick changes nothing until it is said; a line let go below leaves no trace.
    SelectTrace trace;
    Pick p = select(rules_, event, facts, mem_, DrawKey{info_.seed, index_, event, depth_}, index_, info_.decision_log ? &trace : nullptr);
    auto decided = [&](const Rule* said, int variant, const std::string& silent) { // booth plan 2a: tools only
        if (!info_.decision_log) return;
        Decision d;
        d.event = &event;
        d.slot = &slot;
        d.snap = index_;
        d.quarter = quarter;
        d.depth = depth_;
        d.clock = clock;
        d.facts = &facts;
        d.trace = &trace;
        d.said = said;
        d.variant = variant;
        d.silent = silent;
        info_.decision_log(d);
    };
    if (!p) {
        decided(nullptr, -1, trace.silent);
        return;
    }
    Line l;
    l.snap = index_;
    l.quarter = quarter;
    l.clock = clock;
    l.speaker = p.rule->speaker;
    l.slot = p.rule->slot.empty() ? slot : p.rule->slot;
    l.optional = optional_line(event, p.rule->speaker); // booth plan 7
    l.survives_snap = p.rule->response.survives_snap;
    // an angle on the man the last angle (a snap or two ago) was about: let it go (review 2026-12-08, 4c)
    if (l.slot == "angle" && full_names_) { // (the men a line names are counted where full names may be said)
        const std::set<std::pair<int, int>> named = men_in(p.raw);
        if (!named.empty()) {
            bool same = false;
            if (index_ - angle_snap_ <= 2)
                for (const auto& k : named) same = same || angle_named_.count(k) > 0;
            if (same) {
                decided(nullptr, -1, "angle_repeat");
                return;
            }
            angle_named_ = named;
            angle_snap_ = index_;
        }
    }
    // said: record it, then fill its tokens (the names it says change the name memory only now)
    commit(rules_, mem_, p, index_);
    if (const auto h = heard_ago_.find(heard_key(*p.rule)); h != heard_ago_.end()) { // booth plan 4b: heard now
        h->second = 0;
        if (info_.mark_rule_heard) info_.mark_rule_heard(h->first);
    }
    p.text = capitalise(fill_line(p.raw, [&](const std::string& t) { return token(t); }));
    l.text = own_side(p.text, info_.team[0], info_.team[1]); // "Statesmen at their own twenty-four"
    if (omitted_) { // a team name left out: "Touchdown !" -> "Touchdown!"
        static const std::regex gap(R"( +([!.,?]))");
        l.text = std::regex_replace(l.text, gap, "$1");
        omitted_ = false;
    }
    // Harmon's "I think" / "I'd expect" a handful of times a game (voice bible, Rob 2026-12-04); after that his
    // prediction is said straight: "I think the Forge go at him" -> "The Forge go at him", "I'd expect them to blitz"
    // -> "They should blitz".
    if (l.speaker == Speaker::Analyst) {
        static const std::regex hedge(R"(I think (?:that )?|I'd expect (him|them|the [A-Z][\w'-]*(?: [A-Z][\w'-]*)*|[A-Z][\w'-]*(?: [A-Z][\w'-]*)*) to )");
        std::smatch m;
        std::string t = l.text;
        if (std::regex_search(t, m, hedge) && ++hedges_ > kHedges) {
            std::string sub = m[1].matched ? m[1].str() : std::string();
            if (sub == "him") sub = "he";
            if (sub == "them") sub = "they";
            if (m[1].matched) sub += " should ";
            const std::size_t pos = static_cast<std::size_t>(m.position(0));
            t.replace(pos, static_cast<std::size_t>(m.length(0)), sub);
            const bool start = pos == 0 || (pos >= 2 && (t[pos - 2] == '.' || t[pos - 2] == '!' || t[pos - 2] == '?' || t[pos - 2] == ':'));
            if (start && pos < t.size()) t[pos] = char(std::toupper(static_cast<unsigned char>(t[pos])));
            l.text = t;
        }
    }
    // a small word doubled where a template meets a filled slot ("hangs on on the left": review 2026-12-08, 5)
    {
        static const std::regex on_on(R"((on) on)");
        static const std::regex twice(R"((the|to|a|at|of|for|in|and|is|it) )", std::regex::icase);
        l.text = std::regex_replace(std::regex_replace(l.text, on_on, "$1, on"), twice, "$1"); // "hangs on, on the left"
    }
    // one "dropped" a line (reviews 2026-12-01: "...and he's dropped. Dropped for a loss of about a yard.")
    if (const std::size_t first = l.text.find("dropped"); first != std::string::npos) {
        const std::size_t again = l.text.find("Dropped for a loss", first + 7);
        if (again != std::string::npos) l.text.replace(again, 18, "A loss");
    }
    l.at = at;
    l.seconds = words_in(p.text) / kWordsPerSecond;
    l.rule = p.rule->id;
    l.event = p.rule->event;
    l.variant = p.variant;
    l.score = p.score;
    l.says = p.rule->response.says;
    l.link = p.link;
    l.restates = p.rule->response.restates.empty() ? p.rule->response.carries : p.rule->response.restates;
    // A setup opens (the man or the team it's about, by full name); a payoff is counted.
    if (const Response& rp = p.rule->response; !rp.setup_kind.empty()) {
        std::string name;
        if (const auto pit = tok_person_.find(rp.setup_who); pit != tok_person_.end()) name = person(pit->second.first, pit->second.second, true);
        else if (const auto it = tok_.find(rp.setup_who); it != tok_.end()) name = it->second;
        bool known = name.empty();
        for (const Setup& s : setups_) known = known || (s.kind == rp.setup_kind && s.name == name);
        if (!known) {
            Setup st;
            st.kind = rp.setup_kind;
            st.name = name;
            st.snap = index_;
            setups_.push_back(st);
        }
    }
    if (const std::string& pays = p.rule->response.pays; !pays.empty())
        for (Setup& s : setups_)
            if (s.kind == pays && s.name == tok_["payoff_name"]) ++s.paid;
    std::ostringstream why;
    for (const Condition& c : p.rule->when) {
        const auto it = facts.find(c.key);
        why << c.key << "=" << (it == facts.end() ? 0.0 : it->second) << " ";
    }
    l.why = why.str();
    lines_.push_back(l);
    decided(p.rule, p.variant, "");
    dd_check(l.text);
    // a man's running total said: the next one waits until it has moved (review 2026-12-08, 4c)
    auto said_total = [&](const char* who, bool rush) {
        const auto it = tok_person_.find(who);
        if (it == tok_person_.end()) return;
        Tally& t = tally(it->second.first, it->second.second);
        (rush ? t.said_rush_yds : t.said_rec_yds) = rush ? t.rush_yds : t.rec_yds;
    };
    if (l.rule.rfind("tally.rush", 0) == 0 || l.rule.rfind("res.today.rush", 0) == 0) said_total("carrier", true);
    if (l.rule == "tally.catch" || l.rule.rfind("res.today.catches", 0) == 0 || l.rule.rfind("res.today.rec", 0) == 0) said_total("catcher", false);
    cursor_ = at + l.seconds + 0.5;
    // Angles said rest (an angle rule's topic is "angle:<name>").
    if (p.rule->response.topic.rfind("angle:", 0) == 0) {
        const std::string a = p.rule->response.topic.substr(6);
        for (Angle& g : angles_)
            if (g.name == a) g.priority = 0;
    }
    if (follow && !p.rule->response.then.empty() && cursor_ + kLongLine <= gap_ - kSpace) {
        ++depth_;
        say(p.rule->response.then, "follow", facts, cursor_, quarter, clock, false);
        --depth_;
    }
}

void Booth::base_situation(Facts& f, const PlayRecord& rec) const
{
    const int margin = int(rec.score_off) - int(rec.score_def);
    const double clock = rec.clock / 10.0;
    f["quarter"] = rec.quarter;
    f["clock"] = clock;
    f["down"] = rec.down;
    f["distance"] = rec.distance;
    f["yardline"] = rec.yardline;
    f["to_goal"] = 100 - rec.yardline;
    f["red_zone"] = rec.yardline >= 80;
    f["goal_to_go"] = rec.yardline + rec.distance >= 100;
    f["margin"] = margin;
    f["wp"] = win_prob(margin, game_seconds_left(rec.quarter, clock, info_.quarters, info_.quarter_seconds), rec.yardline);
    f["two_minute"] = (rec.quarter == 2 || rec.quarter >= 4) && clock <= 120;
    f["late_close"] = rec.quarter >= 4 && std::abs(margin) <= 8;
    f["blowout"] = std::abs(margin) >= 21;
    f["early"] = rec.quarter == 1;
    // B2: what a touchdown and the extra point would do now, for the offense (the kickers on a kick): 1 put them ahead,
    // 2 tie it, 3 not enough; 0 when they aren't behind
    f["td_result"] = margin >= 0 ? 0 : margin >= -6 ? 1 : margin == -7 ? 2 : 3;
    f["overtime"] = rec.quarter > info_.quarters;
    f["playoff"] = info_.playoff;
    f["home_offense"] = rec.offense == 0;
    f["timeouts_off"] = rec.timeouts_off;
    f["timeouts_def"] = rec.timeouts_def;
    f["hurry"] = (rec.quarter == 2 && clock <= 120) || (rec.quarter >= 4 && clock <= 300 && margin <= 0);
    const TeamGame& tg = game_[std::size_t(rec.offense)];
    f["off_third_att"] = tg.third_att;
    f["off_third_rate"] = tg.third_att > 0 ? 100.0 * tg.third_conv / tg.third_att : 0.0;
    f["off_third_conv"] = tg.third_conv;
    f["fg_range_now"] = rec.yardline >= 63;
    f["fg_range_if"] = rec.yardline < 63 && rec.yardline + rec.distance >= 63;
    // Two seeded rolls for this snap (0-99; the same for its set-up and its play): a detail line takes a share of
    // the snaps ("roll": [0, 39]) and the plainer lines speak on the rest (a rule's chance would leave silence).
    std::uint64_t h = info_.seed * 0x9E3779B97F4A7C15ULL + std::uint64_t(index_) * 0xBF58476D1CE4E5B9ULL + 0x5EED;
    h = (h ^ (h >> 31)) * 0x94D049BB133111EBULL;
    h ^= h >> 29;
    f["roll"] = double(h % 100);
    f["roll2"] = double((h / 100) % 100);
}

void Booth::before_facts(Facts& f, const PlayRecord& rec, const After* after)
{
    const int o = rec.offense;
    const int margin = int(rec.score_off) - int(rec.score_def);
    f["tied_before"] = margin == 0;
    tok_["margin_words"] = margin_words(margin);
    const TeamGame& tg = game_[std::size_t(o)];
    if (tg.third_att > 0) tok_["off_third"] = tg.third_conv == 0 ? "oh for " + number_words(tg.third_att) : number_words(tg.third_conv) + " of " + number_words(tg.third_att);
    tok_["score_before"] = score_words(std::max(rec.score_off, rec.score_def), std::min(rec.score_off, rec.score_def));
    f["off_rush_today"] = tg.rush_yds;
    if (tg.rush_yds > 0) tok_["off_rush_words"] = over_words(tg.rush_yds);
    if (margin != 0) {
        tok_["leader_before"] = info_.team[std::size_t(margin > 0 ? o : 1 - o)];
        tok_["trailer_before"] = info_.team[std::size_t(margin > 0 ? 1 - o : o)];
    }
    int yards = 0;
    bool first = false;
    if (after && rec.foul && rec.foul_accepted && rec.foul_team >= 0 && after->offense == o) {
        yards = std::abs(after->yardline - int(rec.yardline));
        first = rec.foul_team != o && after->down == 1;
    }
    f["foul_yards"] = yards;
    f["foul_first_down"] = first;
    if (yards > 0) tok_["foul_yards"] = number_words(yards) + (yards == 1 ? " yard" : " yards");
}

// A flag (Tier 3, P9-P12): counted (each foul by team, accepted flags), and the referee's announcement as tokens:
// "Holding, offense. Ten-yard penalty. Repeat second down." / "Pass interference, defense. Spot of the foul. Automatic
// first down." / "Holding, defense. The penalty is declined. Third down." / "Offsetting fouls. Replay second down."
void Booth::flag_facts(Facts& f, const PlayRecord& rec, const After& after)
{
    if (!rec.foul) return;
    const int o = rec.offense;
    const int ft = rec.foul_team; // -1: offsetting
    const bool acc = rec.foul_accepted;
    f["offsetting"] = ft < 0;
    if (ft >= 0) {
        TeamGame& g = game_[std::size_t(ft)];
        if (rec.foul < g.fouls.size()) ++g.fouls[rec.foul];
        if (acc) ++g.flags;
        const int n = rec.foul < g.fouls.size() ? g.fouls[rec.foul] : 1;
        f["foul_repeat"] = n;
        // a flag before the snap right after another on the same team (week 14 replay: two false starts in a row,
        // each called as if it were the first)
        const bool presnap = rec.foul == 1 || rec.foul == 2;
        f["flag_again"] = presnap && last_presnap_flag_.first == ft && last_presnap_flag_.second == index_ - 1;
        if (presnap) last_presnap_flag_ = {ft, index_};
        f["flag_count_team"] = g.flags;
        f["flagged_home"] = ft == 0;
        tok_["foul_nth"] = ordinal_words(n);
        if (g.flags > 0) tok_["flag_nth"] = ordinal_words(g.flags);
        tok_["flagged"] = info_.team[std::size_t(ft)];
    } else {
        tok_["flagged"] = info_.team[std::size_t(o)];
    }
    f["next_first"] = acc && after.offense == o && after.down == 1 && rec.down != 1;
    static const char* const names[] = {"A foul", "False start", "Offside", "Holding", "Defensive holding", "Illegal contact",
                                        "Pass interference", "Offensive pass interference"};
    static const int nominal[] = {0, 5, 5, 10, 5, 5, 0, 10};
    const int k = rec.foul < 8 ? rec.foul : 0;
    const std::string name = names[k];
    tok_["ref_foul"] = name;
    std::string lower = name;
    lower[0] = char(std::tolower(static_cast<unsigned char>(lower[0])));
    tok_["ref_foul_lower"] = lower;
    const bool on_off = ft == o;
    tok_["ref_side"] = on_off ? "offense" : "defense";
    tok_["ref_side_cap"] = on_off ? "Offense" : "Defense";
    // the foul and the side as he says it ("Holding, offense"; "Defensive holding" already says it)
    tok_["ref_head"] = k == 4 || k == 7 || ft < 0 ? name : name + ", " + (on_off ? "offense" : "defense");
    // Who (the sim records the man flagged; Rob 2026-12-02): named by the crew; the referee gives his number when
    // the league dealt him one ("Holding, number seventy-four, offense"), else his position.
    if (ft >= 0 && rec.foul_by >= 0) {
        const int by = rec.foul_by;
        f["has_fouler"] = 1;
        tok_person_["fouler"] = {ft, by};
        const int nth = ++fouls_by_[{ft, by}]; // (review 2026-12-02: one man's four false starts unremarked)
        f["fouler_nth"] = nth;
        tok_["fouler_nth"] = ordinal_words(nth);
        static const char* const line_pos[] = {"left tackle", "left guard", "center", "right guard", "right tackle"};
        std::string pos;
        if (by >= fsim::kPersonLine && by < fsim::kPersonRush) pos = line_pos[by - fsim::kPersonLine];
        else {
            const Background& bg = background(ft, by);
            const auto it = bg.tokens.find("pos_words");
            if (it != bg.tokens.end()) pos = it->second;
        }
        if (!pos.empty()) {
            f["has_fouler_pos"] = 1;
            tok_["fouler_pos"] = pos;
        }
        const Background& bg = background(ft, by);
        const auto jn = bg.facts.find("jersey");
        if (jn != bg.facts.end() && bg.facts.count("has_jersey")) {
            const std::string num = "number " + number_words(int(jn->second));
            f["has_fouler_number"] = 1;
            tok_["fouler_number"] = num;
            tok_["ref_head"] = k == 4 || k == 7 ? name + ", " + num : name + ", " + num + ", " + (on_off ? "offense" : "defense");
        } else if (!pos.empty())
            tok_["ref_head"] += ", " + pos;
    }
    auto cap = [](std::string w) {
        if (!w.empty()) w[0] = char(std::toupper(static_cast<unsigned char>(w[0])));
        return w;
    };
    std::string call;
    if (ft < 0) {
        call = "Replay " + ordinal_words(rec.down) + " down.";
    } else if (!acc) {
        call = "The penalty is declined.";
        // a declined flag on a scoring play: the score stands (review 2026-12-03: "declined. Second down." after a touchdown)
        if (rec.touchdown) call += " The touchdown stands.";
        else if (after.offense == o && !after.over) call += after.down == 1 ? " First down." : " " + cap(ordinal_words(after.down)) + " down.";
    } else {
        const int yards = after.offense == o ? std::abs(after.yardline - int(rec.yardline)) : 0;
        if (k == 6) call = "Spot of the foul.";
        else if (yards > 0 && yards < nominal[k]) call = "Half the distance to the goal.";
        else if (yards > 0) call = cap(number_words(yards)) + "-yard penalty.";
        if (after.offense == o) {
            const bool automatic = !on_off && after.down == 1 && (k == 4 || k == 5 || k == 6);
            const std::string next = automatic                                   ? std::string("Automatic first down.")
                                     : !on_off && after.down == 1 && rec.down != 1 ? std::string("First down.")
                                                                                  : "Repeat " + ordinal_words(rec.down) + " down.";
            call += (call.empty() ? "" : " ") + next;
        }
    }
    tok_["ref_call"] = call;
}

// A snap a drive counts: a scrimmage play that stands (not a flag before the snap, a play a flag wiped out, or a kick).
static bool drive_snap(const PlayRecord& rec)
{
    return rec.counted && (rec.kind == PlayKind::Pass || rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble || rec.kind == PlayKind::Sack);
}

void Booth::drive_facts(Facts& f, const PlayRecord& rec, const After* after)
{
    // The drive so far: counted snaps (not a flag before the snap) and net yards from where it started, penalties
    // included (the broadcast's convention). After a play (`after`), the play just run is in both (review 2026-12-08:
    // "about forty-five yards in six plays" stopped at the spot before the last snap).
    int plays = 0, gained = 0;
    double secs = 0;
    const bool same = drive_.team == rec.offense;
    const int start = same ? drive_.start_yl : int(rec.yardline);
    const int before = same ? drive_.snaps - (drive_.counted_at == index_ ? 1 : 0) : 0; // (this snap not yet in)
    if (!after) {
        plays = before;
        gained = int(rec.yardline) - start;
    } else if (after->offense == rec.offense) {
        plays = before + (drive_snap(rec) ? 1 : 0);
        gained = int(after->yardline) - start;
    }
    if (same) {
        const double clock = rec.clock / 10.0;
        secs = std::max(0.0, drive_.start_q == rec.quarter ? drive_.start_clock - clock : drive_.start_clock + (info_.quarter_seconds - clock));
    }
    f["drive_count"] = plays;
    f["drive_gained"] = gained;
    f["drive_secs"] = secs;
    tok_.erase("drive_count");
    tok_.erase("drive_gained");
    tok_.erase("drive_clock");
    if (plays > 0) tok_["drive_count"] = number_words(plays) + (plays == 1 ? " play" : " plays");
    if (gained > 0) tok_["drive_gained"] = number_words(gained) + (gained == 1 ? " yard" : " yards"); // exact: no "about"
    if (secs >= 1) tok_["drive_clock"] = minutes_words(secs); // "nearly five minutes"
}

void Booth::add_angles(Facts& f) const
{
    int top = 0;
    for (const Angle& a : angles_) {
        f["angle_" + a.name] = std::max(f["angle_" + a.name], double(a.priority));
        top = std::max(top, a.priority);
        for (const auto& [k, v] : a.facts) f[k] = v;
    }
    f["angle_top"] = top;
}

void Booth::open()
{
    index_ = -1;
    cursor_ = -90;
    gap_ = 60;
    tok_.clear();
    tok_person_.clear();
    tok_["home"] = info_.team[0];
    tok_["away"] = info_.team[1];
    tok_["home_city"] = info_.city[0];
    tok_["away_city"] = info_.city[1];
    // Rob 2026-12-01: the booth introduces itself by full name.
    tok_["pbp"] = info_.pbp_full.empty() ? info_.pbp_name : info_.pbp_full;
    tok_["analyst"] = info_.analyst_full.empty() ? info_.analyst_name : info_.analyst_full;
    tok_["pbp_bio"] = info_.pbp_bio;
    tok_["analyst_bio"] = info_.analyst_bio;
    Facts f;
    f["playoff"] = info_.playoff;
    f["quarter"] = 1;
    f["clock"] = info_.quarter_seconds;
    f["tied_now"] = 1;
    if (const auto it = info_.place.facts.find("named"); it != info_.place.facts.end()) f["place_named"] = it->second;
    if (const auto it = info_.place.tokens.find("stadium"); it != info_.place.tokens.end()) tok_["stadium"] = it->second;
    open_context(f);
    {
        auto sf = [&](int t, const char* k) {
            const auto it = info_.season[std::size_t(t)].facts.find(k);
            return it == info_.season[std::size_t(t)].facts.end() ? 0.0 : it->second;
        };
        const int week = int(sf(0, "week"));
        f["week"] = week;
        if (week > 0) tok_["week_words"] = number_words(week);
        if (const auto it = info_.place.facts.find("sellout"); it != info_.place.facts.end()) f["place_sellout"] = it->second;
        const bool in0 = sf(0, "seed") > 0, in1 = sf(1, "seed") > 0;
        auto alive = [&](int t) { const double g = sf(t, "games"); return g >= 3 && sf(t, "wins") >= 0.4 * g; };
        int stakes = 0;
        if (!info_.playoff && sf(0, "games") >= 3 && sf(1, "games") >= 3) {
            if (in0 && in1) stakes = 1;
            else if (in0 != in1 && alive(in0 ? 1 : 0)) stakes = 2;
            else if (!in0 && !in1 && alive(0) && alive(1)) stakes = 3;
        }
        f["open_stakes"] = stakes;
        if (stakes == 2) {
            tok_["stakes_in"] = info_.team[in0 ? 0 : 1];
            tok_["stakes_out"] = info_.team[in0 ? 1 : 0];
        }
    }
    say("GameOpen", "segment", f, -90, 1, info_.quarter_seconds);
    say("OpenStakes", "segment", f, cursor_, 1, info_.quarter_seconds, false);
    // A broadcast's order (Rob 2026-12-02: the open read as a list): the welcome, the place, the headline (the two
    // records and what they mean), the history between them, who's missing, then the hand-off to the analyst for his
    // key to the game.
    if (!info_.place.facts.empty()) {
        story(kPlace, 0, nullptr, cursor_, 1, info_.quarter_seconds);
        story(kTravel, 1, nullptr, cursor_, 1, info_.quarter_seconds);
    }
    if (has_season(0)) story(kPreview, 0, nullptr, cursor_, 1, info_.quarter_seconds);
    if (!info_.matchup.facts.empty()) story(kMatchup, 0, nullptr, cursor_, 1, info_.quarter_seconds);
    // Who's missing today (the injury report): each team's most notable absence.
    for (int t : {0, 1})
        if (!info_.missing[std::size_t(t)].empty()) {
            missing_pick_ = missing_told_[std::size_t(t)]++;
            story(kMissing, t, nullptr, cursor_, 1, info_.quarter_seconds);
        }
    // The hand-off, then the analyst's first word: the open's take (open_context: the quarterbacks, the streaks, the
    // gap ...), else his key to the game from the league's ranks. Rob 2026-12-03: the take came straight after the
    // welcome, "introduces Harmon, then Harmon just talks about the game with no context at all".
    choose_key();
    {
        const double c0 = cursor_;
        const std::size_t n0 = lines_.size();
        const Committed before = committed(); // (a hand-off nobody answers is taken back, with all it recorded)
        tok_.clear();
        tok_person_.clear();
        const std::string& full = info_.analyst_full.empty() ? info_.analyst_name : info_.analyst_full;
        tok_["analyst_first"] = full.substr(0, full.find(' '));
        tok_["pbp"] = info_.pbp_name;
        tok_["home"] = info_.team[0];
        tok_["away"] = info_.team[1];
        Facts h;
        h["quarter"] = 1;
        h["playoff"] = info_.playoff;
        h["key_kind"] = key_kind_;
        say("OpenHandoff", "segment", h, cursor_, 1, info_.quarter_seconds);
        const std::size_t n1 = lines_.size();
        // the open's context again (the stories replaced its tokens)
        tok_.clear();
        tok_person_.clear();
        tok_["home"] = info_.team[0];
        tok_["away"] = info_.team[1];
        tok_["home_city"] = info_.city[0];
        tok_["away_city"] = info_.city[1];
        tok_["pbp"] = info_.pbp_name;
        tok_["analyst"] = info_.analyst_name;
        Facts g;
        g["playoff"] = info_.playoff;
        g["quarter"] = 1;
        g["clock"] = info_.quarter_seconds;
        g["tied_now"] = 1;
        open_context(g);
        say("SegmentFollow", "segment", g, cursor_, 1, info_.quarter_seconds, false);
        const bool took = lines_.size() > n1;
        if (took) key_kind_ = 0; // one take before kickoff
        else if (key_kind_ > 0 && !story(kKey, key_team_, nullptr, cursor_, 1, info_.quarter_seconds)) key_kind_ = 0;
        // a question nobody answers: take it back
        if (lines_.size() == n1 && n1 > n0) {
            lines_.resize(n0);
            cursor_ = c0;
            restore(before);
        }
    }
    // what the analyst's first word was about, for the callbacks (P22)
    for (const Line& l : lines_)
        if (l.rule.rfind("seg.open.analyst.", 0) == 0) open_take_ = l.rule.substr(17);
}

// The open's context (Rob 2026-12-01: "more why"): each team's record and last game, and the one thing the analyst's
// first word is about, each with its reason - a careless quarterback against a careful one, a hot streak against a
// cold one, a mismatch on paper, two top offenses or defenses, last season's records in week one. Nothing that fits:
// no reason, and the analyst's first word stays unsaid.
void Booth::open_context(Facts& f)
{
    static const char* const side[2] = {"home", "away"};
    auto sf = [&](int t, const char* k) {
        const auto it = info_.season[std::size_t(t)].facts.find(k);
        return it == info_.season[std::size_t(t)].facts.end() ? 0.0 : it->second;
    };
    auto stok = [&](int t, const char* k) {
        const auto it = info_.season[std::size_t(t)].tokens.find(k);
        return it == info_.season[std::size_t(t)].tokens.end() ? std::string() : it->second;
    };
    auto qbf = [&](int t, const char* k) {
        const Background& b = background(t, fsim::kPersonQB);
        const auto it = b.facts.find(k);
        return it == b.facts.end() ? 0.0 : it->second;
    };
    for (int t : {0, 1}) {
        const std::string s = side[t];
        const int w = int(sf(t, "wins")), l = int(sf(t, "losses")), ti = int(sf(t, "ties"));
        f[s + "_games"] = w + l + ti;
        f[s + "_streak"] = sf(t, "streak");
        f[s + "_last_result"] = sf(t, "last_result");
        f[s + "_ls_games"] = sf(t, "last_season_games");
        tok_[s + "_record"] = record_words(w, l, ti);
        tok_[s + "_last_opponent"] = stok(t, "last_opponent");
        const int pf = int(sf(t, "last_pf")), pa = int(sf(t, "last_pa"));
        tok_[s + "_last_score"] = score_words(std::max(pf, pa), std::min(pf, pa));
        tok_[s + "_ls_record"] = stok(t, "last_season_record");
        tok_[s + "_scoring_nth"] = stok(t, "rank_scoring_nth");
        tok_[s + "_scoring_def_nth"] = stok(t, "rank_scoring_def_nth");
    }
    const bool played = f["home_games"] >= 3 && f["away_games"] >= 3;
    for (int t : {0, 1}) {
        const int o = 1 - t;
        const int ti = int(qbf(t, "season_int")), oi = int(qbf(o, "season_int"));
        if (played && qbf(t, "season_games") >= 3 && qbf(o, "season_games") >= 3 && ti >= 6 && ti - oi >= 4 && f["open_careless"] == 0) {
            f["open_careless"] = 1;
            tok_person_["careless_qb"] = {t, fsim::kPersonQB};
            careless_team_ = t;
            tok_person_["careful_qb"] = {o, fsim::kPersonQB};
            tok_["careless_int"] = number_words(ti);
            tok_["careful_int"] = oi == 0 ? "none" : oi == 1 ? "just one" : "only " + number_words(oi);
        }
        if (sf(t, "streak") >= 3 && sf(o, "streak") <= -2 && f["open_streaks"] == 0) {
            f["open_streaks"] = 1;
            tok_["hot_team"] = info_.team[std::size_t(t)];
            tok_["hot_n"] = number_words(int(sf(t, "streak")));
            tok_["cold_team"] = info_.team[std::size_t(o)];
            cold_team_ = o;
            tok_["cold_n"] = number_words(int(-sf(o, "streak")));
        }
        if (f["home_games"] >= 4 && f["away_games"] >= 4 && sf(t, "games_over") - sf(o, "games_over") >= 6 && f["open_gap"] == 0) {
            f["open_gap"] = 1;
            tok_["fav"] = info_.team[std::size_t(t)];
            tok_["fav_record"] = tok_[std::string(side[t]) + "_record"];
            tok_["dog"] = info_.team[std::size_t(o)];
            dog_team_ = o;
            tok_["dog_record"] = tok_[std::string(side[o]) + "_record"];
        }
    }
    auto ranked = [&](const char* k) {
        return sf(0, "team_count") >= 8 && sf(0, k) >= 1 && sf(0, k) <= 6 && sf(1, k) >= 1 && sf(1, k) <= 6;
    };
    f["open_shootout"] = ranked("rank_scoring");
    f["open_defences"] = ranked("rank_scoring_def");
    f["open_opener"] = f["home_games"] == 0 && f["away_games"] == 0 && f["home_ls_games"] > 0 && f["away_ls_games"] > 0;
}

void Booth::choose_key()
{
    // From the league's ranks (#110 group 5): the matchup that stands out most. 1 run the ball (a top-8 run game
    // against a bottom-10 run defence), 2 stop the run (a top-6 run defence against a top-8 run game), 3 get after the
    // quarterback (a top-5 pass rush), 4 take the ball away (top-5 in takeaways).
    auto sf = [&](int t, const char* k) {
        const auto it = info_.season[std::size_t(t)].facts.find(k);
        return it == info_.season[std::size_t(t)].facts.end() ? 0.0 : it->second;
    };
    double best = 0;
    for (int t : {0, 1}) {
        const double n = sf(t, "team_count");
        if (n < 8 || sf(t, "rank_rush") <= 0 || sf(1 - t, "rank_rush") <= 0) continue;
        auto consider = [&](int kind, double score) {
            if (score > best) best = score, key_kind_ = kind, key_team_ = t;
        };
        const double run = sf(t, "rank_rush"), runDef = sf(1 - t, "rank_rush_def");
        if (run <= 8 && runDef >= n - 9) consider(1, (9 - run) + (runDef - (n - 10)));
        if (sf(t, "rank_rush_def") <= 6 && sf(1 - t, "rank_rush") <= 8) consider(2, (7 - sf(t, "rank_rush_def")) + (9 - sf(1 - t, "rank_rush")) - 2);
        if (sf(t, "rank_sacks") <= 5) consider(3, 6 - sf(t, "rank_sacks"));
        if (sf(t, "rank_takeaways") <= 5) consider(4, 6 - sf(t, "rank_takeaways"));
    }
}

void Booth::key_check(int quarter)
{
    if (key_kind_ <= 0 || (quarter != 2 && quarter != 3)) return;
    const int t = key_team_;
    const TeamGame& me = game_[std::size_t(t)];
    const TeamGame& them = game_[std::size_t(1 - t)];
    int stat = 0;
    bool good = false;
    std::string words;
    const bool half = quarter == 2;
    switch (key_kind_) {
    case 1:
        stat = me.rush_yds;
        good = stat >= (half ? 70 : 110);
        words = over_words(stat);
        break;
    case 2:
        stat = them.rush_yds;
        good = stat <= (half ? 45 : 70);
        words = over_words(stat);
        break;
    case 3:
        stat = me.sacks;
        good = stat >= (half ? 2 : 3);
        words = stat == 0 ? "no sacks" : stat == 1 ? "one sack" : number_words(stat) + " sacks";
        break;
    default:
        stat = them.giveaways;
        good = stat >= (half ? 1 : 2);
        words = stat == 0 ? "no takeaways" : stat == 1 ? "one takeaway" : number_words(stat) + " takeaways";
        break;
    }
    tok_.clear();
    tok_person_.clear();
    Facts f;
    f["key_kind"] = key_kind_;
    f["key_good"] = good;
    f["key_stat"] = stat;
    f["key_home"] = t == 0;
    f["quarter"] = quarter;
    f["margin"] = score_[std::size_t(t)] - score_[std::size_t(1 - t)];
    tok_["key_team"] = info_.team[std::size_t(t)];
    tok_["key_other"] = info_.team[std::size_t(1 - t)];
    tok_["key_stat_words"] = words;
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    say("KeyCheck", "segment", f, cursor_, quarter, 0);
}

void Booth::elsewhere(int quarter)
{
    // The day's other games (#110 group 4), one a break, a division rival's first: in progress at our quarter breaks
    // (their points by quarter; the day's games kick off together), finals after our game. A game is told at most
    // twice: once in progress, once final.
    if (!info_.elsewhere) return;
    const std::vector<BoothInfo::Story> games = info_.elsewhere();
    const bool end = quarter >= info_.quarters;
    auto get = [](const BoothInfo::Story& g, const char* k) {
        const auto it = g.facts.find(k);
        return it == g.facts.end() ? 0.0 : it->second;
    };
    const BoothInfo::Story* pick = nullptr;
    int best = -1;
    bool pick_final = false;
    for (const BoothInfo::Story& g : games) {
        const auto id = g.tokens.find("game_id");
        if (id == g.tokens.end()) continue;
        const int told = elsewhere_told_.count(id->second) ? elsewhere_told_.at(id->second) : 0;
        const bool final = end || !g.facts.count("hq1");
        if (final ? told >= 2 : told >= 1) continue;
        const auto rs = g.facts.find("rival_side"), sc = g.facts.find("same_conf");
        const int score = (rs != g.facts.end() && rs->second >= 0 ? 2 : 0) + (sc != g.facts.end() && sc->second > 0 ? 1 : 0);
        if (score > best) best = score, pick = &g, pick_final = final;
    }
    if (!pick) return;
    elsewhere_told_[pick->tokens.at("game_id")] = pick_final ? 2 : 1;
    tok_.clear();
    tok_person_.clear();
    Facts f = pick->facts;
    for (const auto& [k, v] : pick->tokens) tok_[k] = v;
    f["quarter"] = quarter;
    f["final"] = pick_final;
    if (pick->facts.count("hq1")) {
        // the score at this point of the day (through our quarter; all of it at the end)
        int h = 0, a = 0;
        for (int q = 1; q <= (pick_final ? 5 : quarter); ++q) {
            h += int(get(*pick, ("hq" + std::to_string(q)).c_str()));
            a += int(get(*pick, ("aq" + std::to_string(q)).c_str()));
        }
        const std::string ht = tok_["home_team"], at = tok_["away_team"];
        f["tie"] = h == a;
        f["margin"] = std::abs(h - a);
        f["scoreless"] = h == 0 && a == 0;
        const bool rh = get(*pick, "rival_home") > 0, ra = get(*pick, "rival_away") > 0;
        f["rival_lost"] = h != a && rh != ra && (rh ? h < a : a < h);
        tok_["leader"] = h >= a ? ht : at;
        tok_["trailer"] = h >= a ? at : ht;
        tok_["score_now"] = score_words(std::max(h, a), std::min(h, a));
        if (pick_final) {
            tok_["winner"] = tok_["leader"];
            tok_["loser"] = tok_["trailer"];
            tok_["final_score"] = tok_["score_now"];
        }
    }
    tok_["at_point"] = quarter == 1 ? "at the end of the first" : quarter == 2 ? "at the half" : "after three quarters";
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    f["clock"] = 0; // at a quarter's end
    say("Elsewhere", "segment", f, cursor_, quarter, 0);
}

void Booth::final_stories(int quarter)
{
    // The final word on the standings (#110 group 4): the winner's new record, a clinch, a season ended.
    const int w = score_[0] >= score_[1] ? 0 : 1;
    for (int t : {w, 1 - w})
        if (has_season(t) || info_.playoff) story(kFinal, t, nullptr, cursor_, quarter, 0);
}

void Booth::segments_before(const PlayRecord& rec)
{
    auto leaders = [&](Facts& f) {
        const int lead = score_[0] == score_[1] ? -1 : (score_[0] > score_[1] ? 0 : 1);
        f["tied_now"] = lead < 0;
        f["margin_abs"] = std::abs(score_[0] - score_[1]);
        f["playoff"] = info_.playoff;
        f["points_total"] = score_[0] + score_[1];
        tok_["home"] = info_.team[0];
        tok_["away"] = info_.team[1];
        tok_["pbp"] = info_.pbp_name;
        tok_["analyst"] = info_.analyst_name;
        if (lead >= 0) {
            tok_["leader"] = info_.team[std::size_t(lead)];
            tok_["trailer"] = info_.team[std::size_t(1 - lead)];
            tok_["lead_score"] = score_words(score_[std::size_t(lead)], score_[std::size_t(1 - lead)]);
        } else {
            tok_["lead_score"] = score_words(score_[0], score_[1]);
        }
        // The game's leaders so far (halftime, the close).
        auto best = [&](auto stat, const char* who, const char* line, const char* has, auto describe) {
            int bt = -1, bp = -1, bv = 0;
            for (int t = 0; t < 2; ++t)
                for (const auto& [p, tl] : tally_[std::size_t(t)])
                    if (stat(tl) > bv) {
                        bv = stat(tl);
                        bt = t;
                        bp = p;
                    }
            f[has] = bt >= 0;
            if (bt >= 0 && std::string(who) == "pass_leader") f["pass_leader_blitzed"] = game_[std::size_t(1 - bt)].blitzes; // (the defense across)
            if (bt >= 0) {
                tok_person_[who] = {bt, bp};
                tok_[line] = describe(tally_[std::size_t(bt)][bp]);
            }
            // ruled out (week 10 review: "watch where Coleell lines up in the fourth" after he was carted off)
            bool out = false;
            for (std::size_t i = 0; i < injuries_.size() && i < injury_told_.size(); ++i)
                out = out || (bt >= 0 && injuries_[i].team == bt && injuries_[i].person == bp && injury_told_[i] >= 2);
            f[std::string(who) + "_out"] = out;
        };
        best([](const Tally& t) { return t.pass_yds; }, "pass_leader", "pass_line", "has_pass_leader",
             [](const Tally& t) { return number_words(t.comp) + " of " + number_words(t.att) + " for " + yards_exact(t.pass_yds); });
        best([](const Tally& t) { return t.rush_yds; }, "rush_leader", "rush_line", "has_rush_leader",
             [](const Tally& t) { return yards_exact(t.rush_yds) + " on " + count_words(t.rush, "carry", "carries"); });
        best([](const Tally& t) { return t.rec_yds; }, "rec_leader", "rec_line", "has_rec_leader",
             [](const Tally& t) { return count_words(t.catches, "catch", "catches") + " and " + yards_exact(t.rec_yds); });
    };
    const bool new_quarter = rec.quarter != last_quarter_;
    if (new_quarter) {
        index_ = snaps_;
        cursor_ = -40;
        gap_ = 40;
        tok_.clear();
        tok_person_.clear();
        Facts f;
        f["quarter"] = last_quarter_;
        f["clock"] = 0;
        f["overtime"] = last_quarter_ >= info_.quarters;
        leaders(f);
        tok_["quarter"] = ordinal_words(last_quarter_);
        say(last_quarter_ == 2 ? "Halftime" : "QuarterEnd", "segment", f, -40, last_quarter_, 0);
        if (last_quarter_ == 2) timeouts_left(false);
        late_seen_ = false;
        if (last_quarter_ == 1 || last_quarter_ == 2 || last_quarter_ == 3) {
            // The teams' numbers (#110 group 1), after the score.
            Facts g = f;
            for (int t = 0; t < 2; ++t) {
                const char* side = t == 0 ? "home_" : "away_";
                const TeamGame& tg = game_[std::size_t(t)];
                g[std::string(side) + "yards"] = tg.rush_yds + tg.pass_yds;
                g[std::string(side) + "third_att"] = tg.third_att;
                g[std::string(side) + "third_conv"] = tg.third_conv;
                g[std::string(side) + "giveaways"] = tg.giveaways;
                g[std::string(side) + "top"] = tg.top;
                g[std::string(side) + "rush_yds"] = tg.rush_yds;
                g[std::string(side) + "flags"] = tg.flags;
                tok_[std::string(side) + "yards_words"] = over_words(tg.rush_yds + tg.pass_yds);
                tok_[std::string(side) + "third"] = number_words(tg.third_conv) + " of " + number_words(tg.third_att);
            }
            const int hy = int(g["home_yards"]), ay = int(g["away_yards"]);
            const int more = hy >= ay ? 0 : 1;
            g["yards_diff"] = std::abs(hy - ay);
            g["top_diff"] = std::abs(g["home_top"] - g["away_top"]);
            g["home_leads"] = score_[0] > score_[1];
            tok_["more_yards"] = info_.team[std::size_t(more)];
            tok_["fewer_yards"] = info_.team[std::size_t(1 - more)];
            tok_["more_yards_words"] = over_words(std::max(hy, ay));
            tok_["fewer_yards_words"] = over_words(std::min(hy, ay));
            const int top = g["home_top"] >= g["away_top"] ? 0 : 1;
            tok_["top_team"] = info_.team[std::size_t(top)];
            tok_["top_words"] = minutes_words(std::max(g["home_top"], g["away_top"]));
            say("SegmentStats", "segment", g, cursor_, last_quarter_, 0);
            key_check(last_quarter_); // the analyst's key, at the half and after the third
            elsewhere(last_quarter_); // a score from elsewhere
        }
        last_quarter_ = rec.quarter;
        quarter_open_ = true; // the new quarter's first play (a kick says so: week 14 v7, 2026-12-07)
    }
    const int half = rec.quarter <= 2 ? 0 : 1;
    if ((rec.quarter == 2 || rec.quarter == 4) && rec.clock <= 1200 && !warned_[half] && !new_quarter) {
        warned_[half] = true;
        if (last_clock_ > 120 || last_quarter_ == rec.quarter) {
            index_ = snaps_;
            cursor_ = -30;
            gap_ = 30;
            tok_.clear();
            tok_person_.clear();
            Facts f;
            f["quarter"] = rec.quarter;
            f["clock"] = 120;
            f["late_close"] = rec.quarter >= 4 && std::abs(score_[0] - score_[1]) <= 8;
            leaders(f);
            tok_["quarter"] = ordinal_words(rec.quarter);
            say("TwoMinute", "segment", f, -30, rec.quarter, 120);
        }
    }
    last_clock_ = rec.clock / 10.0;
}

std::vector<InjuryNote> injuries_of(const fsim::Game& g)
{
    std::vector<InjuryNote> out;
    for (const fsim::GameInjury& gi : g.injuries()) {
        InjuryNote n;
        n.team = gi.team;
        n.person = gi.person;
        n.quarter = gi.quarter;
        n.clock = double(gi.clock);
        n.area = int(gi.area);
        n.severity = int(gi.severity);
        n.contact = gi.contact;
        const int hurt = g.load(gi.team, gi.person).hurt;
        n.status = gi.aggravated ? 3 : hurt == 3 ? 1 : hurt == 2 ? 2 : gi.returned ? 1 : 0;
        out.push_back(n);
    }
    return out;
}

// An injury's facts and tokens: his position group (1 QB, 2 RB, 3 WR, 4 TE, 5 OL, 6 DL, 7 LB, 8 DB, 9 other), the
// severity, his background (hurt_*), the backup quarterback when it's the quarterback.
void Booth::injury_facts(Facts& f, const InjuryNote& n, const PlayRecord& rec)
{
    const int p = n.person;
    int group = 9;
    if (p == fsim::kPersonQB || p == fsim::kPersonQB2) group = 1;
    else if (p == fsim::kPersonReceiver + 4 || p == fsim::kPersonBenchRB) group = 2;
    else if (p == fsim::kPersonTE) group = 4;
    else if ((p >= fsim::kPersonReceiver && p < fsim::kPersonLine) || p == fsim::kPersonBenchWR) group = 3;
    else if ((p >= fsim::kPersonLine && p < fsim::kPersonRush) || p == fsim::kPersonBenchOL) group = 5;
    else if ((p >= fsim::kPersonRush && p < fsim::kPersonDefender) || p == fsim::kPersonBenchEdge || p == fsim::kPersonBenchDT) group = 6;
    else if (p == fsim::kPersonBacker || p == fsim::kPersonBacker + 1 || p == fsim::kPersonBenchLB) group = 7;
    else if ((p >= fsim::kPersonDefender && p < fsim::kPersonBacker) || p == fsim::kPersonBenchDB) group = 8;
    static const char* const pos[] = {"", "their quarterback", "their running back", "a receiver", "their tight end", "an offensive lineman",
                                      "a defensive lineman", "a linebacker", "a defensive back", "a special teamer"};
    static const char* const areas[] = {"head", "neck", "shoulder", "arm", "hand", "ribs", "back", "hip", "thigh", "knee",
                                        "lower leg", "ankle", "foot", "leg"};
    f["inj_group"] = group;
    f["inj_qb"] = group == 1;
    f["inj_severity"] = n.severity;
    f["inj_head"] = n.severity == 3;
    f["inj_contact"] = n.contact;
    f["inj_status"] = n.status;
    f["inj_home"] = n.team == 0;
    f["inj_off"] = n.team == int(rec.offense);
    // he had the ball, was thrown to, or made the stop (else he was hurt away from it: a block, the traffic)
    f["inj_on_ball"] = n.team == int(rec.offense) ? (n.person == rec.carrier || n.person == rec.target || (n.person == fsim::kPersonQB && rec.kind != PlayKind::Run))
                                                  : (n.person == rec.tackler || n.person == rec.sacker || n.person == rec.interceptor || n.person == rec.covered_by);
    f["inj_margin"] = score_[std::size_t(n.team)] - score_[std::size_t(1 - n.team)];
    f["blowout"] = std::abs(f["inj_margin"]) >= 21;
    f["quarter"] = rec.quarter;
    f["inj_backup_qb"] = group == 1 && p == fsim::kPersonQB;
    tok_person_["inj_player"] = {n.team, p};
    if (group == 1 && p == fsim::kPersonQB) tok_person_["backup_qb"] = {n.team, fsim::kPersonQB2};
    // Who goes in for him (review 2026-12-02: "who replaces him?"), once he's out: the sim's next man for his spot
    // (Game::prepare_snap: his group's bench man, then the next group's or the special-teams core), skipping the hurt.
    if (n.status >= 2 && group != 1) {
        const int core0 = fsim::kPersonST0;
        std::vector<int> next;
        if (p == fsim::kPersonReceiver + 4 || p == fsim::kPersonBenchRB) next = {fsim::kPersonBenchRB, fsim::kPersonBenchWR};
        else if (group == 3 || group == 4) next = {fsim::kPersonBenchWR, fsim::kPersonBenchRB};
        else if (group == 5) next = {fsim::kPersonBenchOL};
        else if (p == fsim::kPersonRush || p == fsim::kPersonRush + 3 || p == fsim::kPersonBenchEdge) next = {fsim::kPersonBenchEdge, fsim::kPersonBenchDT};
        else if (group == 6) next = {fsim::kPersonBenchDT, fsim::kPersonBenchEdge};
        else if (p == fsim::kPersonDefender + 4 || group == 7) next = {fsim::kPersonBenchLB};
        else if (group == 8) next = {fsim::kPersonBenchDB};
        if (group >= 2 && group <= 4) for (int c = core0; c < core0 + 8; ++c) next.push_back(c);
        if (p == fsim::kPersonDefender + 4 || group == 7 || group == 8) {
            for (int c = core0; c < core0 + 8; ++c) next.push_back(c);
            next.push_back(group == 8 && p != fsim::kPersonDefender + 4 ? fsim::kPersonBenchLB : fsim::kPersonBenchDB);
        }
        for (int c : next) {
            if (c == p) continue;
            bool hurt = false;
            for (const InjuryNote& o : injuries_)
                if (o.team == n.team && o.person == c && o.status != 1) hurt = true;
            if (hurt || !info_.full_name || info_.full_name(n.team, c).empty()) continue;
            tok_person_["inj_sub"] = {n.team, c};
            f["has_inj_sub"] = 1;
            // he has made a play today already (a tackle, a catch, a carry, a pass broken up): not "cold off the bench" (review 2026-12-03)
            const auto seen = tally_[std::size_t(n.team)].find(c);
            f["inj_sub_seen"] = seen != tally_[std::size_t(n.team)].end() &&
                                (seen->second.tackles + seen->second.catches + seen->second.rush + seen->second.att + seen->second.sacks + seen->second.picks +
                                 seen->second.other_plays) > 0;
            break;
        }
    }
    tok_person_["inj_team_qb"] = {n.team, fsim::kPersonQB};
    f["inj_team_qb_other"] = p != fsim::kPersonQB;
    tok_["inj_team"] = info_.team[std::size_t(n.team)];
    tok_["inj_other"] = info_.team[std::size_t(1 - n.team)];
    tok_["inj_pos"] = pos[group];
    tok_["inj_area"] = n.area >= 0 && n.area < 14 ? areas[n.area] : "leg";
    {
        // "that knee" / "those ribs"; "a knee injury" / "an ankle injury" / "a rib injury" (review 2026-12-02)
        const std::string& a = tok_["inj_area"];
        tok_["inj_area_that"] = (a == "ribs" ? "those " : "that ") + a;
        const std::string kind = a == "ribs" ? "rib" : a;
        tok_["inj_area_injury"] = (std::string("aeiou").find(kind[0]) != std::string::npos ? "an " : "a ") + kind + " injury";
    }
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    role_background(f, "hurt", n.team, p);
}

// What he told the crew this week, on his first touch today (once a season, at most three a game).
void Booth::interview(int team, int person, const PlayRecord& rec, double at)
{
    if (person < 0 || !touched_.insert({team, person}).second || interviews_ >= 3 || !info_.background) return;
    if (info_.said_this_season && info_.said_this_season(team, person, "interview")) return;
    Facts g;
    g["quarter"] = rec.quarter;
    g["margin"] = score_[std::size_t(team)] - score_[std::size_t(1 - team)];
    // (tokens: kept from the play, plus his)
    tok_person_["iv_player"] = {team, person};
    tok_["iv_team"] = info_.team[std::size_t(team)];
    tok_["iv_other"] = info_.team[std::size_t(1 - team)];
    role_background(g, "iv", team, person);
    const std::size_t before = lines_.size();
    say("Interview", "interview", g, at, rec.quarter, rec.clock / 10.0);
    if (lines_.size() > before) {
        ++interviews_;
        if (info_.mark_said) info_.mark_said(team, person, "interview");
    }
}

// The head coach on his plan, at his team's first drive (what he told the crew this week, from the public ranks).
void Booth::coach_interview(int team, const PlayRecord& rec, double at)
{
    if (coach_told_iv_[std::size_t(team)] || !has_season(team)) return;
    coach_told_iv_[std::size_t(team)] = true;
    const BoothInfo::Story& me = info_.season[std::size_t(team)];
    if (!me.facts.count("coach_known")) return;
    tok_.clear();
    tok_person_.clear();
    Facts f;
    for (const auto& [k, v] : me.facts) f[k] = v;
    for (const auto& [k, v] : me.tokens) tok_[k] = v;
    f["quarter"] = rec.quarter;
    f["home"] = team == 0;
    tok_["team"] = info_.team[std::size_t(team)];
    tok_["other"] = info_.team[std::size_t(1 - team)];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    tok_person_["team_qb"] = {team, fsim::kPersonQB};
    say("CoachInterview", "interview", f, at, rec.quarter, rec.clock / 10.0);
}

// A man hurt on this play: he's down, the trainers come out (said after the play's own lines).
void Booth::injury_on_play(const PlayRecord& rec, double at)
{
    // (the sim hurts men only on scrimmage snaps: a kick at the same clock isn't it; review 2026-12-02: "that collision"
    // on a touchback)
    if (rec.kind != PlayKind::Pass && rec.kind != PlayKind::Run && rec.kind != PlayKind::Scramble && rec.kind != PlayKind::Sack) return;
    injury_told_.resize(injuries_.size(), -1);
    for (std::size_t i = 0; i < injuries_.size(); ++i) {
        const InjuryNote& n = injuries_[i];
        if (injury_told_[i] != -1 || n.quarter != rec.quarter || std::abs(n.clock - rec.clock / 10.0) > 0.06) continue;
        injury_told_[i] = 0;
        tok_.clear();
        tok_person_.clear();
        Facts f;
        injury_facts(f, n, rec);
        f["inj_status"] = 0;
        gap_ = std::max(gap_, cursor_ + kLongLine + kSpace); // a man down stops the game: there's time
        say("Injury", "injury", f, std::max(at, cursor_), rec.quarter, rec.clock / 10.0);
    }
}

// Before a snap: news on the men hurt earlier (back in, ruled out, hurt again).
void Booth::injury_updates(const PlayRecord& rec, double at)
{
    injury_told_.resize(injuries_.size(), -1);
    for (std::size_t i = 0; i < injuries_.size(); ++i) {
        const InjuryNote& n = injuries_[i];
        const int told = injury_told_[i];
        if (told < 0 || n.status == told || (told == 1 && n.status == 2)) continue; // (back, then simply rested: no news)
        injury_told_[i] = n.status;
        if (n.status == 0) continue;
        tok_.clear();
        tok_person_.clear();
        Facts f;
        injury_facts(f, n, rec);
        say("InjuryUpdate", "injury", f, at, rec.quarter, rec.clock / 10.0);
    }
}

// The set-up and the analyst's word before the snap end before it: a read or a decision that would run past the snap
// moves this snap's pre-snap lines earlier.
void Booth::before_the_snap()
{
    double over = 0;
    // (called before the live call: every line of this snap so far is a pre-snap line)
    for (const Line& l : lines_)
        if (l.snap == index_) over = std::max(over, l.at + l.seconds - 0.2);
    if (over <= 0) return;
    for (Line& l : lines_)
        if (l.snap == index_) l.at -= over;
    cursor_ -= over;
}

PreSnapLook look_of(const fsim::PassSetup& s, const fsim::PassReport& r)
{
    PreSnapLook l;
    using fsim::Coverage;
    const Coverage c = s.coverage;
    l.box = r.box_count;
    l.personnel = s.personnel;
    l.shell = r.disguised ? -1
              : c == Coverage::Cover0 ? 0
              : (c == Coverage::Cover1 || c == Coverage::Cover3 || c == Coverage::Cover3Match || c == Coverage::FireZone) ? 1
                                                                                                                         : 2;
    l.mugged = int(r.mugged);
    return l;
}

// A timeout called since the last snap (Tier 3: "timeouts never called on air"): a team's count dropped within the half.
void Booth::timeouts_before(const PlayRecord& rec)
{
    if ((rec.quarter == 2 || rec.quarter == info_.quarters) && rec.clock <= 1200) {
        if (!late_seen_) {
            late_seen_ = true;
            late_score_ = score_;
            late_ball_ = {};
            late_last_ = -1;
        }
        late_ball_[std::size_t(rec.offense)] = true;
        late_last_ = rec.offense;
        late_yl_ = int(rec.yardline) + std::max(0, int(rec.yards)); // where the half's last snap left the ball
    }
    const int half = rec.quarter <= 2 ? 1 : rec.quarter <= info_.quarters ? 2 : rec.quarter;
    std::array<int, 2> now{};
    now[std::size_t(rec.offense)] = rec.timeouts_off;
    now[std::size_t(1 - rec.offense)] = rec.timeouts_def;
    if (half != to_half_) {
        to_half_ = half;
        to_seen_ = now;
        to_used_ = {};
        return;
    }
    int caller = -1;
    for (int t : {0, 1})
        if (to_seen_[std::size_t(t)] >= 0 && now[std::size_t(t)] < to_seen_[std::size_t(t)]) caller = t;
    to_seen_ = now;
    if (caller < 0) return;
    ++to_used_[std::size_t(caller)];
    index_ = snaps_;
    tok_.clear();
    tok_person_.clear();
    const double clock = rec.clock / 10.0;
    Facts f;
    base_situation(f, rec);
    const int margin = score_[std::size_t(caller)] - score_[std::size_t(1 - caller)];
    f["caller_off"] = caller == int(rec.offense);
    f["caller_margin"] = margin;
    f["caller_left"] = now[std::size_t(caller)];
    f["kick_next"] = rec.kind == PlayKind::FieldGoal;
    // #90: the other side is rolling (a timeout to stop it), and the viewer has seen it: three good snaps or more in a
    // row (review 2026-12-08: "a Skyline surge" with nothing on screen behind it).
    f["caller_against"] = mom_rolling_ == 1 - caller && visible_run_[std::size_t(1 - caller)] >= 3;
    tok_["caller"] = info_.team[std::size_t(caller)];
    tok_["other"] = info_.team[std::size_t(1 - caller)];
    const int left = now[std::size_t(caller)];
    tok_["caller_left_words"] = left == 0 ? "That's their last one" : left == 1 ? "They have one left" : "They have " + number_words(left) + " left";
    tok_["caller_nth"] = ordinal_words(to_used_[std::size_t(caller)]);
    tok_["clock"] = clock_words(clock);
    tok_["down_distance"] = down_distance_words(rec.down, rec.distance, rec.yardline);
    tok_["quarter"] = ordinal_words(rec.quarter);
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    gap_ = 40;
    say("Timeout", "timeout", f, -30, rec.quarter, clock);
}

// #90 momentum, as a crew feels it: a team getting rolling (level 3+ its way), a swing (rolling the other way now), the
// run over (back to even). The sim's meter is never said; only what it shows.
void Booth::momentum_note(int level, const PlayRecord& rec, const std::array<int, 2>& score, bool now)
{
    const int team = level > 0 ? 0 : 1, tl = std::abs(level);
    int kind = 0, who = -1, swung = 0;
    if (tl >= 3 && mom_rolling_ != team) {
        kind = 1;
        who = team;
        // a swing: the other side had it rolling, now or until lately (the meter goes back through even on the way,
        // which ends their run first: 2b's coverage report found mom_swung never set)
        swung = mom_rolling_ == 1 - team || (mom_rolling_ < 0 && mom_ended_ == 1 - team && index_ - mom_ended_at_ <= kSwingSnaps);
        mom_rolling_ = team;
    } else if (mom_rolling_ >= 0 && (mom_rolling_ == 0 ? level : -level) <= 0) {
        kind = 2;
        who = 1 - mom_rolling_; // the side that stopped it
        mom_ended_ = mom_rolling_;
        mom_ended_at_ = index_;
        mom_rolling_ = -1;
    }
    if (kind == 0) return;
    tok_.clear();
    tok_person_.clear();
    Facts f;
    const int margin = score[std::size_t(who)] - score[std::size_t(1 - who)];
    f["mom_kind"] = kind;
    f["mom_level"] = who == 0 ? level : -level;
    f["mom_swung"] = swung;
    f["mom_home"] = who == 0;
    f["mom_margin"] = margin;
    f["mom_cause"] = mom_cause_[std::size_t(who)];
    f["mom_cause_ago"] = mom_cause_[std::size_t(who)] != 0 ? index_ - mom_cause_at_[std::size_t(who)] : 99;
    mom_cause_ = {};
    f["quarter"] = rec.quarter;
    f["clock"] = rec.clock / 10.0;
    f["blowout"] = std::abs(margin) >= 21;
    f["late"] = rec.quarter >= info_.quarters;
    // two scores down with two minutes or less to play: no "everything is going their way" (week 10 review: said
    // after the other side recovered the onside kick, down eleven with 18 seconds left)
    f["mom_decided"] = rec.quarter >= info_.quarters && rec.clock / 10.0 <= 120 && margin <= -9;
    f["playoff"] = info_.playoff;
    tok_["mom_team"] = info_.team[std::size_t(who)];
    tok_["mom_other"] = info_.team[std::size_t(1 - who)];
    tok_["home_city"] = info_.city[0];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    if (now) {
        say("Momentum", "note", f, -14, rec.quarter, rec.clock / 10.0);
        return;
    }
    mom_pending_ = true;
    mom_facts_ = f;
    mom_tokens_ = tok_;
}

// A5: the cause behind a momentum note, from the plays since the last one (the latest kept per side): a score, a
// takeaway, a stop (a punt, a turnover on downs or a missed field goal forced), a big play of 20 yards or more.
void Booth::momentum_cause(const PlayRecord& rec, const After& after)
{
    auto rank = [](int c) { return c == 0 ? 0 : 5 - c; };
    std::array<int, 2> now{};
    auto mark = [&](int t, int c) {
        if (rank(c) > rank(now[std::size_t(t)])) now[std::size_t(t)] = c;
    };
    const int o = rec.offense, d = 1 - o;
    const bool scrim = rec.kind == PlayKind::Pass || rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble || rec.kind == PlayKind::Sack;
    for (int t = 0; t < 2; ++t)
        if (after.score[std::size_t(t)] > score_[std::size_t(t)]) mark(t, 1);
    if (rec.turnover) mark(scrim ? d : o, 2); // on a kick, the receivers gave it away
    if (rec.kind == PlayKind::Punt) mark(d, 3);
    if (rec.kind == PlayKind::FieldGoal && after.score[std::size_t(o)] == score_[std::size_t(o)]) mark(d, 3);
    if (scrim && rec.down == 4 && !rec.first_down && !rec.touchdown && !rec.turnover && !rec.safety) mark(d, 3);
    if (scrim && !rec.turnover && rec.yards >= 20) mark(o, 4);
    for (std::size_t t = 0; t < 2; ++t)
        if (now[t] != 0) mom_cause_[t] = now[t], mom_cause_at_[t] = index_;
}

void Booth::momentum_flush(const PlayRecord& rec)
{
    if (!mom_pending_) return;
    mom_pending_ = false;
    tok_ = mom_tokens_;
    tok_person_.clear();
    Facts f = mom_facts_;
    f["quarter"] = rec.quarter;
    f["clock"] = rec.clock / 10.0;
    say("Momentum", "note", f, -14, rec.quarter, rec.clock / 10.0);
}

void Booth::personnel_facts(Facts& f, int team, int personnel)
{
    int& last = last_personnel_[std::size_t(team)];
    f["personnel"] = personnel;
    f["heavy"] = personnel / 10 + personnel % 10 >= 3;
    f["personnel_new"] = last >= 0 && last != personnel;
    last = personnel;
    tok_["personnel_words"] = personnel_words(personnel);
}

void Booth::presnap(const fsim::GameState& s, const PreSnapLook* look)
{
    if (s.over) return;
    PlayRecord rec;
    rec.quarter = std::uint8_t(s.quarter);
    rec.offense = std::uint8_t(s.offense);
    rec.down = std::uint8_t(s.down);
    rec.distance = std::uint8_t(std::clamp(s.distance, 0, 255));
    rec.yardline = std::uint8_t(std::clamp(s.yardline, 0, 100));
    rec.score_off = std::uint8_t(std::clamp(s.score[std::size_t(s.offense)], 0, 255));
    rec.score_def = std::uint8_t(std::clamp(s.score[std::size_t(1 - s.offense)], 0, 255));
    rec.clock = std::int16_t(std::clamp(static_cast<int>(std::lround(double(s.clock) * 10)), 0, 32767));
    rec.timeouts_off = std::uint8_t(std::clamp(s.timeouts[std::size_t(s.offense)], 0, 9));
    rec.timeouts_def = std::uint8_t(std::clamp(s.timeouts[std::size_t(1 - s.offense)], 0, 9));
    segments_before(rec); // a quarter's end or the two-minute warning comes first
    timeouts_before(rec);
    momentum_flush(rec);
    index_ = snaps_;
    before_snap(rec);
    tok_.clear();
    tok_person_.clear();
    const int o = rec.offense;
    Facts f;
    base_situation(f, rec);
    f["going_for_it"] = rec.down == 4;
    tok_["off"] = info_.team[std::size_t(o)];
    tok_["def"] = info_.team[std::size_t(1 - o)];
    tok_["off_city"] = info_.city[std::size_t(o)];
    tok_["def_city"] = info_.city[std::size_t(1 - o)];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    tok_person_["qb"] = {o, fsim::kPersonQB};
    tok_["spot"] = spot_words(rec.yardline, tok_["off"], tok_["def"]);
    tok_["down_distance"] = down_distance_words(rec.down, rec.distance, rec.yardline);
    tok_["clock"] = clock_words(rec.clock / 10.0);
    tok_["quarter"] = ordinal_words(rec.quarter);
    role_background(f, "qb", o, fsim::kPersonQB);
    tok_["timeouts_off_words"] = timeout_words(rec.timeouts_off);
    tok_["timeouts_def_words"] = timeout_words(rec.timeouts_def);
    before_facts(f, rec, nullptr);
    drive_facts(f, rec);
    f["spot_said"] = spot_said_.first == o && spot_said_.second == int(rec.yardline);
    // the last result said this down and distance ("Third and one for the Skyline."): the set-up says something new
    // said in the line just before (review 2026-12-08: "A yard or two keeps..." three lines after the result)
    f["dd_said"] = dd_said_[0] == o && dd_said_[1] == int(rec.down) && dd_said_[2] == int(rec.distance) && dd_said_at_ == lines_.size();
    dd_next_text_.clear();
    // the same down again (a flag before or on the last snap): "the first third down of the day" is already behind them
    f["down_again"] = rec.down >= 2 && last_down_.first == o && last_down_.second == int(rec.down);
    gap_ = f["hurry"] > 0 ? 22 : 38;
    if (look && look->personnel > 0) personnel_facts(f, o, look->personnel);
    say("PreSnap", "set-up", f, -6, rec.quarter, rec.clock / 10.0);
    if (f["personnel_new"] > 0) say("Personnel", "personnel", f, cursor_, rec.quarter, rec.clock / 10.0, false);
    if (f["two_minute"] > 0 || f["hurry"] > 0) say("ClockNote", "clock", f, cursor_, rec.quarter, rec.clock / 10.0, false);
    if (rec.down == 4) say("Decision", "analyst", f, cursor_, rec.quarter, rec.clock / 10.0, false);
    else if (look && f["hurry"] == 0 && f["two_minute"] == 0) {
        // the analyst's read of the look on the field (only what's shown)
        if (look->box > 0) {
            f["box"] = look->box;
            tok_["box_words"] = number_words(look->box);
        }
        if (look->personnel > 0) {
            f["personnel"] = look->personnel;
            f["heavy"] = look->personnel / 10 + look->personnel % 10 >= 3;
        }
        f["shown_shell"] = look->shell;
        f["mugged"] = look->mugged;
        say("Read", "analyst", f, cursor_, rec.quarter, rec.clock / 10.0, false);
    }
    // booth plan 7c: a story the ticker cut at the last snap, picked back up while there's time to talk
    if (!cut_line_.empty() && index_ <= cut_until_ && f["hurry"] == 0 && f["two_minute"] == 0 && rec.down != 4) {
        tok_["cut_line"] = cut_line_;
        f["cut_pbp"] = cut_pbp_; // who was telling it: he picks it back up
        const std::size_t before = lines_.size();
        say("Resume", "analyst", f, cursor_, rec.quarter, rec.clock / 10.0, false);
        if (lines_.size() > before) cut_line_.clear();
    }
    if (index_ > cut_until_) cut_line_.clear();
    before_the_snap();
    presnap_said_ = true;
}

void Booth::cut(std::size_t index)
{
    if (index >= lines_.size()) return;
    const Line& l = lines_[index];
    if (l.event != "Story" && l.event != "StoryFollow") return; // only a story is worth coming back to
    // ... and one that names its team: "they" or "them" leaned on the line before it, which is gone now
    bool named = false;
    for (int t = 0; t < 2; ++t)
        named = named || l.text.find(info_.team[std::size_t(t)]) != std::string::npos || l.text.find(info_.city[std::size_t(t)]) != std::string::npos;
    if (!named) return;
    cut_line_ = l.text;
    cut_pbp_ = l.speaker == Speaker::PlayByPlay;
    cut_until_ = snaps_ + kResumeSnaps;
}

void Booth::record(const PlayRecord& rec, const After& after, const SnapDetail* detail)
{
    if (!after.injuries.empty()) injuries_ = after.injuries;
    segments_before(rec);
    timeouts_before(rec);
    // momentum from the record's own level (before its snap) when the caller gives none after the play
    momentum_flush(rec);
    if (!after.has_momentum) momentum_note(rec.momentum, rec, score_, true);
    index_ = snaps_++;
    const bool scrimmage_kind = rec.kind == PlayKind::Pass || rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble || rec.kind == PlayKind::Sack;
    if (scrimmage_kind && !presnap_said_) before_snap(rec);
    tok_.clear();
    tok_person_.clear();
    switch (rec.kind) {
    case PlayKind::Pass:
    case PlayKind::Run:
    case PlayKind::Scramble:
    case PlayKind::Sack: scrimmage(rec, after, detail); break;
    default:
        kick_play(rec, after);
        presnap_said_ = false; // (a flag before the snap: the next snap gets its own set-up)
        break;
    }
    injury_on_play(rec, cursor_);
    momentum_cause(rec, after);
    if (after.has_momentum && !after.over) momentum_note(after.momentum, rec, after.score, false); // said before the next snap
    // Time of possession: the clock the offense's snaps used (to the next snap, or the quarter's end).
    if (scrimmage_kind) {
        const double used = after.quarter == rec.quarter ? rec.clock / 10.0 - after.clock : rec.clock / 10.0;
        game_[rec.offense].top += std::max(0.0, used);
    }
    // Scoring runs and points off turnovers.
    for (int t = 0; t < 2; ++t) {
        const int d = after.score[std::size_t(t)] - score_[std::size_t(t)];
        if (d <= 0) continue;
        if (run_team_ == t) run_pts_ += d;
        else {
            run_team_ = t;
            run_pts_ = d;
            ++run_id_;
        }
        if ((drive_.team == t && drive_.after_turnover) || (rec.turnover && rec.offense != t)) game_[std::size_t(t)].pts_off_to += d;
    }
    const bool scored = after.score != score_;
    for (int t = 0; t < 2; ++t)
        if (const int d = after.score[std::size_t(t)] - score_[std::size_t(t)]; d > 0) chron("score", {{"team", t}, {"other", 1 - t}, {"points", d}, {"td", d >= 6 ? 1.0 : 0.0}});
    score_ = after.score;
    if (scored)
        for (int t = 0; t < 2; ++t) chron("margin", {{"team", t}, {"other", 1 - t}, {"margin", score_[std::size_t(t)] - score_[std::size_t(1 - t)]}});
    if (!sifted_.empty()) raise_sifted(rec, after.clock); // booth plan 5: the stories the play finished
    quarter_open_ = false;
    last_kind_ = int(rec.kind);
    last_down_ = {int(rec.offense), int(rec.down)};
}

void Booth::scrimmage(const PlayRecord& rec, const After& after, const SnapDetail* d)
{
    const fsim::PassReport* r = d ? d->report : nullptr;
    const int o = rec.offense, df = 1 - o;
    const double clock = rec.clock / 10.0;
    Facts f;
    base_situation(f, rec);
    const bool pass = rec.kind == PlayKind::Pass, run = rec.kind == PlayKind::Run, scr = rec.kind == PlayKind::Scramble,
               sack = rec.kind == PlayKind::Sack;
    const bool intercepted = rec.interceptor >= 0;
    const double gain = r ? double(r->yards) : double(rec.yards);
    // a gain that stops short of the goal line is never said as reaching it (review 2026-12-02: "picks up eighteen" from
    // the 18 and no score): the spoken gain, down at the one; the stats keep the sim's figure
    const double said_gain = !rec.touchdown && !rec.safety && std::lround(gain) >= 100 - int(rec.yardline) ? 99.0 - rec.yardline : gain;
    f["going_for_it"] = rec.down == 4;
    f["kind_pass"] = pass;
    f["kind_run"] = run;
    f["kind_scramble"] = scr;
    f["kind_sack"] = sack;
    f["thrown"] = pass;
    f["has_target"] = pass && rec.target >= 0;
    f["completed"] = rec.completed;
    f["incomplete"] = pass && !rec.completed && !intercepted;
    f["intercepted"] = intercepted;
    f["sacked"] = sack;
    f["dropped"] = rec.dropped;
    f["has_breakup"] = rec.breakup >= 0;
    f["throwaway"] = rec.throwaway;
    f["contested"] = rec.contested;
    f["tipped"] = r && r->tipped;
    f["pressured"] = rec.pressured;
    f["blitz"] = rec.blitz;
    f["rushers"] = rec.rushers;
    f["man"] = rec.man;
    f["coverage"] = rec.coverage;
    f["shell"] = rec.shell;
    f["play_action"] = rec.play_action;
    f["under_center"] = rec.under_center;
    f["screen"] = r && r->screen > 0;
    f["air_yards"] = rec.air_yards / 10.0;
    f["yac"] = rec.yac / 10.0;
    f["gain"] = gain;
    f["first_down"] = rec.first_down;
    f["short_of_line"] = std::max(0.0, rec.distance - gain);
    f["near_line"] = !rec.touchdown && gain > 0 && std::abs(gain - rec.distance) <= 1.0 && (rec.completed || run || scr);
    f["td"] = rec.touchdown;
    f["turnover"] = rec.turnover;
    f["fumble"] = r && r->fumbled;
    f["fumble_lost"] = r && r->fumbled && r->defense_recovered;
    f["safety"] = rec.safety;
    const bool has_route = pass && rec.target >= 0 && rec.route >= 0;
    f["route"] = rec.route;
    f["has_route"] = has_route;
    const int depth = has_route ? fsim::route_depth(static_cast<fsim::Route>(rec.route)) : -1;
    f["route_depth"] = depth;
    f["quick"] = pass && ((depth == 0 && rec.time_to_throw >= 0 && rec.time_to_throw <= 23) || rec.throw_reason == std::uint8_t(fsim::ThrowReason::Hot));
    f["throw_type"] = rec.throw_type;
    f["throw_reason"] = rec.throw_reason;
    const double catch_y = rec.catch_y / 10.0;
    f["zone"] = pass ? zone_of(catch_y) : -1;
    f["side"] = pass ? (std::abs(catch_y) <= 3.08 ? 0 : (catch_y > 0 ? 1 : -1)) : 0;
    // Where a run went: the gap it crossed the line in, the scheme it was called as, a cutback against the design.
    const bool crossed = (run || scr) && rec.crossed;
    const double cross_y = rec.cross_y / 10.0;
    const fsim::RunConcept* rc = run && rec.run_id >= 0 && std::size_t(rec.run_id) < fsim::run_book().size() ? &fsim::run_book()[std::size_t(rec.run_id)] : nullptr;
    const int design_side = rc ? run_side_of(double(rc->hole_y)) : 0;
    f["run_crossed"] = crossed;
    f["run_side"] = crossed ? run_side_of(cross_y) : 0;
    f["run_gap"] = crossed ? run_gap_of(cross_y) : -1;
    f["run_scheme"] = rc ? int(rc->scheme) + 1 : 0;
    f["run_design_side"] = design_side;
    f["cutback"] = crossed && design_side != 0 && run_side_of(cross_y) == -design_side;
    f["big_play"] = ((pass || scr) && gain >= 20) || (run && gain >= 10);
    f["missed"] = rec.missed;
    f["broken"] = r ? r->tackling.broken : 0;
    int moves = 0, won = 0;
    for (int m = 0; m < 3; ++m)
        if (rec.moves[std::size_t(m)] >= 0) {
            ++moves;
            won += (rec.moves_won >> m) & 1;
        }
    f["moves"] = moves;
    f["move_won"] = won;
    f["bounced"] = rec.bounced;
    f["stuffed"] = run && gain <= 0;
    f["before_contact"] = rec.before_contact / 10.0;
    f["after_contact"] = rec.after_contact / 10.0;
    f["read_step"] = rec.read_step;
    f["blind"] = rec.blind;
    f["disguised"] = r && r->disguised;
    f["unblocked"] = r && r->unblocked;
    f["picks"] = r ? r->picks : 0;
    f["busted"] = r && r->target_busted;
    f["stuff_cause"] = r ? int(r->stuff_cause) : 0;
    f["pressure_source"] = r ? int(r->pressure_source) : 0;
    f["sep_catch"] = rec.sep_catch >= 0 ? rec.sep_catch / 10.0 : -1;
    f["caught_by_other"] = rec.completed && rec.intended >= 0 && rec.intended != rec.target;
    f["foul"] = rec.foul;
    f["foul_on_offense"] = rec.foul && rec.foul_team == rec.offense;
    f["foul_accepted"] = rec.foul_accepted;
    f["has_carrier"] = rec.carrier >= 0;
    f["has_tackler"] = rec.tackler >= 0;
    f["has_coverer"] = pass && rec.covered_by >= 0;
    f["out_of_bounds"] = r && r->out_of_bounds;
    f["slid"] = r && r->slid;
    f["run"] = run;
    f["sneak"] = r && r->sneak;
    f["qb_keep"] = r && r->qb_keep;
    // How he went down (a tackle on a run or after a catch): the report's contact when the snap was played live.
    {
        int how = 0;
        if (rec.tackler >= 0 && !rec.touchdown && !(r && r->out_of_bounds)) {
            const fsim::ContactStats* c = r ? &r->tackling : nullptr;
            if (c && c->big_hits > 0 && (rec.completed ? rec.yac <= 10 : rec.after_contact <= 5)) how = 3; // a big hit that stopped him dead
            else if (c && c->driven_back > 0.9) how = 5;
            else if (rec.assist >= 0) how = 2;
            else if (c && c->arm_tackles > 0 && rec.after_contact >= 20) how = 4;
            else if (rec.after_contact >= 25) how = 6;
            else how = 1;
        }
        f["tackle_how"] = how;
        f["has_assist"] = rec.assist >= 0 && rec.tackler >= 0;
    }
    // The analyst's breakdown: where the rush came from, the look before the snap, the pump, the protection.
    {
        const int rusher = sack ? rec.sacker : rec.pressured ? rec.pressurer : -1;
        int lane = 0;
        if (rusher >= fsim::kPersonRush && rusher < fsim::kPersonDefender) lane = (rusher == fsim::kPersonRush || rusher == fsim::kPersonDefender - 1) ? 1 : 2;
        f["sack_lane"] = lane;
        if (lane) tok_["lane_words"] = lane == 1 ? "off the edge" : "up the middle";
        f["fooled"] = r && r->fooled;
        f["press_bail"] = r && r->press_bail;
        f["mugged"] = r ? int(r->mugged) : 0;
        f["box"] = rec.box;
        if (rec.box > 0) tok_["box_words"] = number_words(rec.box);
        f["personnel"] = rec.personnel;
        f["heavy"] = rec.personnel / 10 + rec.personnel % 10 >= 3; // 12, 13, 21, 22: three or more backs and tight ends
        f["shown_shell"] = r && r->disguised ? -1 : rec.shell;
        f["align_errors"] = r ? r->align_errors : 0;
        f["pump_bit"] = r && r->pumped ? r->pump_bit : 0;
        // seconds to the throw; on a sack, to the sack (the play's end: 2b's report found the edge-sack breakdowns,
        // which split quick and long sacks on it, never heard - a sack has no throw time)
        f["ttt"] = rec.time_to_throw >= 0 ? rec.time_to_throw / 10.0 : (sack && r ? double(r->end_time) : -1);
        f["blockers"] = r ? r->blockers : 5;
        f["chipped"] = r && r->chipped;
    }
    // After the play.
    const int margin_after = after.score[std::size_t(o)] - after.score[std::size_t(df)];
    const int points = after.score[std::size_t(o)] - int(rec.score_off);
    const double secs_after = game_seconds_left(after.quarter, after.clock, info_.quarters, info_.quarter_seconds);
    double wp_after = 0.5;
    if (after.over) wp_after = margin_after > 0 ? 1 : margin_after < 0 ? 0 : 0.5;
    else if (after.offense == o) wp_after = win_prob(margin_after, secs_after, after.yardline);
    else wp_after = 1 - win_prob(-margin_after, secs_after, after.yardline);
    const int margin = int(rec.score_off) - int(rec.score_def);
    f["wp_after"] = wp_after;
    f["wp_swing"] = wp_after - f["wp"];
    f["wp_swing_abs"] = std::abs(wp_after - f["wp"]);
    const int lead_before = margin > 0 ? 1 : margin < 0 ? -1 : 0, lead_now = margin_after > 0 ? 1 : margin_after < 0 ? -1 : 0;
    f["lead_change"] = lead_before != 0 && lead_now != 0 && lead_before != lead_now;
    f["lead_taken"] = lead_before == 0 && lead_now != 0 && points != 0;
    f["tied_now"] = margin_after == 0;
    f["margin_after"] = margin_after;
    f["next_down"] = after.down;
    f["next_distance"] = after.distance;
    // fourth down with a real choice: short, in field-goal range, or late and behind by one score
    f["next_decision"] = after.offense == o && after.down == 4 &&
                         (after.distance <= 3 || after.yardline >= 60 ||
                          (rec.quarter >= 4 && margin_after < 0 && margin_after >= -8));
    f["possession_change"] = after.offense != o;
    f["points"] = points;
    if (points != 0) mem_.set("said_score", 0, index_); // a new score: the next recap has something new to say
    int excite = 1;
    if (gain >= 10 || rec.first_down || sack) excite = 2;
    if (rec.touchdown || rec.turnover || f["big_play"] > 0 || f["wp_swing_abs"] >= 0.15) excite = 3;
    if ((rec.touchdown || rec.turnover) && (f["late_close"] > 0 || f["wp_swing_abs"] >= 0.25)) excite = 4;
    f["excite"] = excite;
    // What a flag took away (Tier 3: "wiped-out plays called as such").
    const bool accepted = rec.foul && rec.foul_accepted;
    f["wiped_td"] = accepted && rec.touchdown && rec.foul_team != df;
    f["wiped_pick"] = accepted && rec.turnover && rec.foul_team != o;
    f["wiped_gain"] = accepted && rec.foul_team == o && !rec.touchdown && gain >= 15;
    f["wiped_stop"] = accepted && rec.foul_team == df && !rec.turnover && rec.down >= 3 && (sack || gain < rec.distance);
    // Callbacks to the pre-game threads (P22): the analyst's first word, the key to the game, a giveaways note.
    {
        const bool lost_it = rec.turnover && !accepted;
        f["cb_careless"] = open_take_ == "qbs" && intercepted && !accepted && o == careless_team_;
        f["cb_turnover"] = open_take_ == "defences" && lost_it;
        f["cb_careful"] = open_take_ == "qbs" && intercepted && !accepted && careless_team_ >= 0 && o == 1 - careless_team_;
        f["cb_upset"] = rec.quarter >= 3 && points > 0 && (f["lead_change"] > 0 || f["lead_taken"] > 0) &&
                        ((open_take_ == "gap" && o == dog_team_) || (open_take_ == "streaks" && o == cold_team_));
        int key = 0;
        if (key_kind_ > 0 && !accepted) {
            if (key_kind_ == 1 && run && o == key_team_ && gain >= 10) key = 1;
            if (key_kind_ == 2 && run && df == key_team_ && gain <= 0 && rec.tackler >= 0) key = 2;
            if (key_kind_ == 3 && sack && df == key_team_ && rec.sacker >= 0) key = 3;
            if (key_kind_ == 4 && lost_it && df == key_team_) key = 4;
        }
        f["cb_key"] = key;
        f["cb_giveaways"] = lost_it && giveaway_told_[std::size_t(o)];
    }

    // Tokens.
    const std::string& off = info_.team[std::size_t(o)];
    const std::string& def = info_.team[std::size_t(df)];
    tok_["off"] = off;
    tok_["def"] = def;
    tok_["off_city"] = info_.city[std::size_t(o)];
    tok_["def_city"] = info_.city[std::size_t(df)];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    tok_person_["qb"] = {o, fsim::kPersonQB};
    if (rec.carrier >= 0) tok_person_["carrier"] = {o, rec.carrier};
    if (rec.completed && rec.target >= 0) tok_person_["catcher"] = {o, rec.target};
    if (rec.target >= 0) tok_person_["target"] = {o, rec.intended >= 0 ? rec.intended : rec.target};
    if (rec.tackler >= 0) tok_person_["tackler"] = {df, rec.tackler};
    if (rec.assist >= 0) tok_person_["assister"] = {df, rec.assist};
    if (rec.sacker >= 0) tok_person_["sacker"] = {df, rec.sacker};
    if (rec.interceptor >= 0) tok_person_["interceptor"] = {df, rec.interceptor};
    if (rec.breakup >= 0) tok_person_["breaker"] = {df, rec.breakup};
    if (rec.covered_by >= 0) tok_person_["coverer"] = {df, rec.covered_by};
    if (rec.missed_by[0] >= 0) tok_person_["misser"] = {df, rec.missed_by[0]};
    // The gain as the spot gives it (Rob 2026-12-01: "spot as fact"; the hedge is only for near the line to gain).
    tok_["gain"] = exact_gain(said_gain).text;
    tok_["truth_gain"] = std::to_string(gain);
    {
        // The gain as its own sentence, the way the crews say it: "a gain of seven", "picks up seven", "a catch for
        // seven yards", "a loss of three"; varied by snap.
        const int n = static_cast<int>(std::lround(said_gain));
        const std::string num = number_words(std::abs(n));
        static const char* const kCatch[] = {"a gain of ", "a catch for ", "picks up "};
        static const char* const kRun[] = {"a gain of ", "picks up ", "good for "};
        std::string said;
        if (n == 0) said = "no gain";
        else if (n < 0) said = (sack ? "down for a loss of " : "a loss of ") + num;
        else {
            const std::string lead = rec.completed ? kCatch[index_ % 3] : kRun[index_ % 3];
            said = lead + num + (lead == "a catch for " || lead == "good for " ? (n == 1 ? " yard" : " yards") : "");
        }
        tok_["gain_said"] = said;
        tok_["truth_gain_said"] = std::to_string(gain);
    }
    tok_["gain_size"] = size_gain(said_gain, index_).text;
    tok_["truth_gain_size"] = std::to_string(gain);
    tok_["throw_where"] = throw_where_words(rec.air_yards / 10.0, catch_y);
    tok_["hedge"] = with_yards(hedge_gain(gain).text);
    tok_["truth_hedge"] = std::to_string(gain);
    tok_["air"] = spot_distance(rec.air_yards / 10.0).text;
    tok_["truth_air"] = std::to_string(rec.air_yards / 10.0);
    tok_["route"] = has_route ? route_words(rec.route) : "";
    tok_["zone"] = zone_words(catch_y);
    tok_["side"] = side_words(catch_y);
    if (crossed) {
        tok_["run_side"] = std::abs(cross_y) <= 1.2 ? "the middle" : cross_y > 0 ? "the left" : "the right";
        tok_["run_gap"] = run_gap_words(cross_y);
    }
    if (rc) tok_["run_scheme"] = run_scheme_words(int(rc->scheme));
    before_facts(f, rec, &after);
    f["def_blitzes"] = game_[std::size_t(1 - o)].blitzes; // the defense's blitzes before this snap
    drive_facts(f, rec, &after);
    result_facts_ = f;
    result_tok_ = {{"drive_count", tok_["drive_count"]}, {"drive_gained", tok_["drive_gained"]}};
    tok_["spot"] = spot_words(rec.yardline, off, def);
    // the last result gave this spot: the set-up needn't say it again (re-review: "Down at the twenty-six." then
    // "second and six, the Freedom twenty-six")
    f["spot_said"] = spot_said_.first == o && spot_said_.second == int(rec.yardline);
    // the last result said this down and distance ("Third and one for the Skyline."): the set-up says something new
    f["dd_said"] = dd_said_[0] == o && dd_said_[1] == int(rec.down) && dd_said_[2] == int(rec.distance);
    // the same down again (a flag before or on the last snap): "the first third down of the day" is already behind them
    f["down_again"] = rec.down >= 2 && last_down_.first == o && last_down_.second == int(rec.down);
    spot_said_ = {-1, -1};
    dd_said_ = {-1, -1, -1};
    dd_next_text_.clear();
    const int end_yl = std::clamp(int(rec.yardline) + static_cast<int>(std::lround(gain)), 1, 99);
    tok_["spot_end"] = spot_words(end_yl, off, def);
    tok_["spot_next"] = spot_words(after.yardline, info_.team[std::size_t(after.offense)], info_.team[std::size_t(1 - after.offense)]);
    // Where he went down, as the crews say it (P6): the yard number when the play stayed on the same side of midfield
    // away from it,
    // the team's name when it crossed (or ended in the other half from where it started), "midfield" at the fifty.
    {
        const int start = int(rec.yardline);
        // Near midfield (35-65) the side is always said: "the forty-four" alone could be either (review 2026-12-08).
        const bool same_half = ((start < 50 && end_yl < 50) || (start > 50 && end_yl > 50)) && (end_yl < 35 || end_yl > 65);
        tok_["spot_down"] = end_yl == 50 ? std::string("midfield")
                            : same_half  ? "the " + number_words(end_yl < 50 ? end_yl : 100 - end_yl)
                                         : spot_words(end_yl, off, def);
        f["spot_play"] = (rec.completed || rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble || sack) &&
                         !rec.touchdown && !rec.turnover && !rec.safety && !(rec.foul && rec.foul_accepted);
        if (f["spot_play"] > 0) spot_said_ = {int(after.offense), end_yl}; // the next set-up needn't say it again
    }
    tok_["down_distance"] = down_distance_words(rec.down, rec.distance, rec.yardline);
    tok_["next_down_distance"] = down_distance_words(after.down, after.distance, after.yardline);
    tok_["play"] = d ? d->play_name : "";
    tok_["coverage"] = coverage_words(rec.coverage);
    tok_["move"] = moves > 0 ? move_words(rec.moves[0]) : "";
    tok_["clock"] = clock_words(clock);
    tok_["quarter"] = ordinal_words(rec.quarter);
    if (rec.foul) tok_["foul_words"] = foul_words(rec.foul);
    flag_facts(f, rec, after);
    if (margin_after != 0) {
        const int lead = after.score[0] > after.score[1] ? 0 : 1;
        tok_["leader"] = info_.team[std::size_t(lead)];
        tok_["trailer"] = info_.team[std::size_t(1 - lead)];
        tok_["lead_score"] = score_words(after.score[std::size_t(lead)], after.score[std::size_t(1 - lead)]);
    } else {
        tok_["lead_score"] = score_words(after.score[0], after.score[1]);
    }

    // Who's involved: their background (management), per role.
    role_background(f, "qb", o, fsim::kPersonQB);
    if (rec.carrier >= 0) role_background(f, "carrier", o, rec.carrier);
    if (rec.completed && rec.target >= 0) role_background(f, "catcher", o, rec.target);
    if (rec.target >= 0) role_background(f, "target", o, rec.intended >= 0 ? rec.intended : rec.target);
    if (rec.tackler >= 0) role_background(f, "tackler", df, rec.tackler);
    if (rec.sacker >= 0) role_background(f, "sacker", df, rec.sacker);
    if (rec.interceptor >= 0) role_background(f, "interceptor", df, rec.interceptor);
    if (pass && rec.covered_by >= 0) role_background(f, "coverer", df, rec.covered_by);
    if (rec.breakup >= 0) role_background(f, "breaker", df, rec.breakup);

    // The game's memory and this play's angles.
    update_angles(rec, after, f);
    add_angles(f);
    today_facts(f, rec);

    // The snap, in a broadcast's order.
    gap_ = f["hurry"] > 0 ? 22 : 38;
    wp_samples_.push_back({f["wp"], o});
    double play_end = 5;
    if (d && d->events && !d->events->empty()) play_end = (d->events->back().tick - d->events->front().tick) / 60.0 + 0.3;
    tok_["timeouts_off_words"] = timeout_words(rec.timeouts_off);
    tok_["timeouts_def_words"] = timeout_words(rec.timeouts_def);
    if (!presnap_said_) {
        drive_facts(f, rec); // the drive before this snap (the result's facts below have it after)
        if (dd_said_at_ != lines_.size()) f["dd_said"] = 0; // a line came between: the set-up says the down itself
        if (rec.personnel > 0) personnel_facts(f, o, rec.personnel);
        say("PreSnap", "set-up", f, -6, rec.quarter, clock);
        if (f["personnel_new"] > 0) say("Personnel", "personnel", f, cursor_, rec.quarter, clock, false);
        if (f["two_minute"] > 0 || f["hurry"] > 0) say("ClockNote", "clock", f, cursor_, rec.quarter, clock, false);
        // The analyst before the snap (P16): a fourth-down decision, else what the defense shows (only its look).
        if (rec.down == 4) say("Decision", "analyst", f, cursor_, rec.quarter, clock, false);
        else if (f["hurry"] == 0 && f["two_minute"] == 0) say("Read", "analyst", f, cursor_, rec.quarter, clock, false);
        before_the_snap();
        drive_facts(f, rec, &after);
    }
    presnap_said_ = false;
    payoffs(f, rec, o, df); // (after the analyst's word before the snap: "one stop, and..." is settled by this snap)
    {
        // The live call says what happened on the field: a flag it hasn't seen yet can't make a run that reached the
        // marker "short" (review 2026-12-02).
        Facts live = f;
        if (rec.foul && rec.foul_accepted && !rec.first_down && f["gain"] >= rec.distance && f["possession_change"] == 0) live["first_down"] = 1;
        say("PlayCall", "live", live, 0.3, rec.quarter, clock);
    }
    const bool big = rec.touchdown || rec.turnover || rec.safety;
    // A score or a turnover stops the game longer (the celebration, the kick, the change of sides): room for the
    // analyst after a long play's crowd (review 2026-12-03: an 80-yard touchdown run with no word on it).
    if (big) gap_ = std::max(gap_, play_end + 40.0);
    if (f["angle_top"] >= 7) gap_ += 10; // a day the league sees once a season (200 yards rushing): room to say so
    // A flag (P9-P12): the play-by-play sees it, the referee announces it, the analyst judges it; a play it took away
    // gets the down it left instead of a result.
    const bool wiped = rec.foul && rec.foul_accepted;
    if (rec.foul) {
        say("Flag", "flag", f, play_end + 0.7, rec.quarter, clock); // the flag before the result it changes
        say("Referee", "referee", f, cursor_ + 1.5, rec.quarter, clock);
        // the verdict is the analyst's word on a play the flag took away (he says nothing else on it); on a declined
        // flag it needs the room the analyst's slot would
        if (cursor_ + (rec.foul_accepted ? 8.0 : kLongLine) <= gap_ - (rec.foul_accepted ? 0.0 : kSpace))
            say("Verdict", "analyst", f, cursor_, rec.quarter, clock);
    }
    // What the live call already said (voice bible: each line adds something): a call that gave the first down or
    // the change of possession leaves the result only the spot, or nothing.
    for (auto it = lines_.rbegin(); it != lines_.rend() && it->snap == index_; ++it) {
        if (it->slot != "live") continue;
        std::string low = it->text;
        for (char& c : low) c = char(std::tolower(static_cast<unsigned char>(c)));
        f["call_first"] = low.find("first down") != std::string::npos || low.find("chains") != std::string::npos ||
                          low.find("converted") != std::string::npos || low.find("sticks") != std::string::npos;
        f["call_change"] = low.find(" ball") != std::string::npos || low.find("take over") != std::string::npos ||
                           low.find("recover") != std::string::npos || low.find("have it") != std::string::npos;
        break;
    }
    if (wiped) say("FlagResult", "result", f, cursor_, rec.quarter, clock);
    else say("Result", "result", f, std::max(cursor_, play_end + (big ? 4.0 : 0.7)), rec.quarter, clock); // a score or a turnover: the crowd first
    // From here to the next set-up, any line that says the next down and distance counts (say()): the result's
    // "Third and seven coming up", or Harmon's "Third and seven is the down the Forge wanted" (week 14 v7, 2026-12-07)
    if (!after.over) {
        dd_next_text_ = tok_["next_down_distance"];
        for (char& ch : dd_next_text_) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        dd_next_ = {int(after.offense), int(after.down), int(after.distance)};
        if (!lines_.empty() && lines_.back().snap == index_) dd_check(lines_.back().text);
    }
    // A roster first (his first touch: a debut, a new team, playing hurt) can't wait for a later snap the way the
    // analyst's read can: it goes first.
    // (on a score or a turnover the analyst's take on the play comes first: review 2026-12-03, an interception with no
    // word on it - the angle had the room)
    const bool roster_first = !big && f["angle_top"] > 0 && f["angle_roster"] >= f["angle_top"];
    if (!wiped && roster_first && cursor_ + kLongLine <= gap_ - kSpace) say("Angle", "angle", f, cursor_, rec.quarter, clock);
    // A flag that took the play away (accepted): no take on a play that didn't count (reviews 2026-12-01: "had all day"
    // on a hold, a run judged that holding wiped out); the verdict judges the call.
    if (!wiped && cursor_ + kLongLine <= gap_ - kSpace) {
        const std::size_t before = lines_.size();
        say("Analyst", "analyst", f, cursor_, rec.quarter, clock);
        // His second beat (quiet 61%; reviews: one-sentence analyst turns, P13/P16): what the play means next - the
        // down it leaves, the man's day, the drive, the game - straight on from his take, when there's room.
        if (lines_.size() > before && cursor_ + 8 <= gap_ - kSpace) say("AnalystMore", "analyst", f, cursor_ + 0.2, rec.quarter, clock);
    }
    if (!wiped && !roster_first && f["angle_top"] > 0 && cursor_ + kLongLine <= gap_ - kSpace) {
        Facts g = f;
        add_angles(g); // (an angle the analyst just used is spent)
        say("Angle", "angle", g, cursor_, rec.quarter, clock);
    }
    // The week's interview with the man who had the ball (or made the play), on his first touch today.
    // Not when the next snap is tense (voice bible: mood fits the moment): third or fourth and long, backed up to the
    // goal line, or a close game late. Then his interview isn't told (it's a first-touch story).
    const bool tense = (f["next_down"] >= 3 && f["next_distance"] >= 8) || f["late_close"] > 0 ||
                       (f["possession_change"] == 0 && f["yardline"] + f["gain"] <= 5);
    if (!wiped && !tense && cursor_ + kLongLine <= gap_ - kSpace) {
        const int who = rec.completed && rec.target >= 0 ? rec.target : run || scr ? (rec.carrier >= 0 ? rec.carrier : fsim::kPersonQB) : -1;
        if (who >= 0) interview(o, who, rec, cursor_);
        else if (rec.sacker >= 0) interview(df, rec.sacker, rec, cursor_);
        else if (rec.interceptor >= 0) interview(df, rec.interceptor, rec, cursor_);
    }
    // The tally (quiet 63% over 20 games, target 40-60): a snap the analyst let go by, the play-by-play gives a man's
    // running line (his carries, his catches, the quarterback's day, a tackler's count), as crews fill the dead time;
    // not when the result line just did.
    if (!wiped && cursor_ + 8 <= gap_ - kSpace) {
        bool spoke = false;
        for (auto it = lines_.rbegin(); it != lines_.rend() && it->snap == index_; ++it)
            spoke = spoke || it->slot == "analyst" || it->slot == "angle" || it->slot == "interview" || it->rule.rfind("res.today", 0) == 0;
        if (!spoke) say("Tally", "tally", f, cursor_ + 0.5, rec.quarter, clock);
    }
    // A roster first the play left no time for waits for his next touch.
    for (const Angle& a : angles_)
        if (a.name == "roster") {
            bool spoke = false;
            for (auto it = lines_.rbegin(); it != lines_.rend() && it->snap == index_; ++it) spoke = spoke || it->rule.rfind("ang.roster", 0) == 0;
            if (!spoke) roster_said_.erase({a.team, a.person});
            // Season memory keeps the ones that would repeat every week (a new team, a new deal, the draft) to once a
            // season, once told.
            static const char* const topics[] = {nullptr, "debut", "first_start", "new_team", nullptr, "new_deal", "draft_pick"};
            const auto k = a.facts.find("roster_kind");
            const int kind = k == a.facts.end() ? 0 : int(k->second);
            if (spoke && kind > 0 && kind < 7 && topics[kind] && info_.mark_said) info_.mark_said(a.team, a.person, topics[kind]);
        }
    last_wp_ = wp_after;
}

// Today's numbers for the men in the play (the tallies already hold this play): the result line's "his fifth catch
// today", "over a hundred yards now", "he's hit eight different receivers". A flagged-off play says none.
void Booth::today_facts(Facts& f, const PlayRecord& rec)
{
    if (!rec.counted) return;
    const int o = rec.offense, df = 1 - o;
    const int g = static_cast<int>(std::lround(f["gain"]));
    auto crossed = [](int before, int now, std::initializer_list<int> marks) {
        int m = 0;
        for (int k : marks)
            if (before < k && now >= k) m = k;
        return m;
    };
    if (rec.kind == PlayKind::Pass) {
        const Tally& q = tally(o, fsim::kPersonQB);
        f["qb_today_comp"] = q.comp;
        f["qb_today_att"] = q.att;
        f["qb_today_yds"] = q.pass_yds;
        tok_["qb_today_line"] = number_words(q.comp) + " of " + number_words(q.att) + " for " + number_words(std::max(0, q.pass_yds)) + " yards";
        if (q.pass_yds > 0) tok_["qb_today_yds_words"] = number_words(q.pass_yds) + " yards";
        if (rec.completed) {
            f["qb_today_cross"] = crossed(q.pass_yds - g, q.pass_yds, {200, 300, 400});
            int n = 0;
            for (std::uint64_t h = q.hit; h; h &= h - 1) ++n;
            f["qb_receivers"] = n;
            tok_["qb_receivers_words"] = number_words(n);
            if (rec.target >= 0) {
                const Tally& c = tally(o, rec.target);
                f["qb_receiver_new"] = c.catches == 1;
                f["today_catches"] = c.catches;
                f["today_rec_yds"] = c.rec_yds;
                f["today_rec_moved"] = std::abs(c.rec_yds - c.said_rec_yds); // since a line last gave his yards
                f["today_rec_cross"] = crossed(c.rec_yds - g, c.rec_yds, {50, 100, 150});
                tok_["today_catch_ord"] = ordinal_words(c.catches);
                if (c.rec_yds > 0) tok_["today_rec_yds_words"] = number_words(c.rec_yds) + (c.rec_yds == 1 ? " yard" : " yards");
            }
        }
    } else if ((rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble)) {
        const Tally& c = tally(o, rec.carrier >= 0 ? rec.carrier : fsim::kPersonQB);
        f["today_rush"] = c.rush;
        f["today_rush_yds"] = c.rush_yds;
        f["today_rush_moved"] = std::abs(c.rush_yds - c.said_rush_yds); // since a line last gave his yards
        f["today_rush_cross"] = crossed(c.rush_yds - g, c.rush_yds, {50, 100, 150});
        tok_["today_carries"] = number_words(c.rush);
        if (c.rush_yds > 0) tok_["today_rush_words"] = number_words(c.rush_yds) + (c.rush_yds == 1 ? " yard" : " yards");
    } else if (rec.kind == PlayKind::Sack && rec.sacker >= 0) {
        const Tally& s = tally(df, rec.sacker);
        f["sacker_today_sacks"] = s.sacks;
        tok_["sacks_today_words"] = s.sacks == 1 ? "one sack" : number_words(s.sacks) + " sacks";
    }
    if (rec.tackler >= 0) {
        const Tally& t = tally(df, rec.tackler);
        f["tackler_today_tackles"] = t.tackles;
        tok_["tackles_words"] = number_words(t.tackles) + (t.tackles == 1 ? " tackle" : " tackles");
    }
}

void Booth::end_drive()
{
    if (drive_.team < 0) return;
    // the chronicle (booth plan 5): a drive that didn't end in a punt breaks a run of three-and-outs (a punt reports
    // its own drive end); a trip to the red zone and how it ended
    if (!drive_.punted) chron("drive_end", {{"team", drive_.team}, {"three_out", 0}});
    if (drive_.red) chron("red_trip", {{"team", drive_.team}, {"other", 1 - drive_.team}, {"td", drive_.td ? 1.0 : 0.0}});
}

std::vector<SiftResult> Booth::chron(const std::string& type, const Facts& at)
{
    std::vector<SiftResult> res = sifter_.feed({type, at, index_});
    for (const SiftResult& r : res) {
        const std::string& id = r.pattern->id;
        if (info_.sift_log) {
            static const char* const kinds[] = {"complete", "brewing", "called wrong"};
            std::string vars;
            for (const auto& [v, x] : r.vars) vars += " " + v + "=" + std::to_string(static_cast<int>(x));
            info_.sift_log(index_, std::string(kinds[int(r.kind)]) + " " + id + vars);
        }
        if (r.pattern->hand_off == "angle") continue; // the caller's
        auto end = [&](const std::string& fact) {
            for (SiftNote& n : sift_notes_)
                if (n.fact == fact) n.until = std::min(n.until, index_ - 1);
        };
        switch (r.kind) {
        case SiftResult::Kind::Complete:
            end("brewing." + id);
            sift_notes_.push_back({"story." + id, index_ + 1});
            break;
        case SiftResult::Kind::Brewing: sift_notes_.push_back({"brewing." + id, 1 << 30}); break;
        case SiftResult::Kind::CalledWrong:
            end("brewing." + id);
            sift_notes_.push_back({"called_wrong." + id, 1 << 30});
            break;
        }
        sifted_.push_back(r); // Sifted is raised for each (sift_kind; now.<id>)
    }
    return res;
}

void Booth::raise_sifted(const PlayRecord& rec, double clock)
{
    std::vector<SiftResult> done;
    done.swap(sifted_);
    for (const SiftResult& r : done) {
        if (cursor_ + kLongLine > gap_ - kSpace) break;
        tok_.clear();
        tok_person_.clear();
        for (const auto& [v, x] : r.vars) {
            const std::string name = "story_" + v.substr(1);
            const auto a = r.var_attr.find(v);
            const std::string attr = a == r.var_attr.end() ? std::string() : a->second;
            const int n = static_cast<int>(x);
            if ((attr.rfind("team", 0) == 0 || attr == "other") && (n == 0 || n == 1)) tok_[name] = info_.team[std::size_t(n)];
            else if (attr.rfind("who", 0) == 0 && n >= 0) tok_person_[name] = {n / 100, n % 100};
        }
        tok_["pbp"] = info_.pbp_name;
        tok_["analyst"] = info_.analyst_name;
        Facts f;
        f["quarter"] = rec.quarter;
        f["clock"] = clock;
        f["margin"] = score_[0] - score_[1];
        f["late_close"] = rec.quarter >= 4 && clock <= 300 && std::abs(score_[0] - score_[1]) <= 8;
        f["playoff"] = info_.playoff;
        f["sift_kind"] = int(r.kind) + 1; // 1 complete, 2 brewing, 3 called wrong
        f["now." + r.pattern->id] = 1;    // this raise's own story (others may be brewing too)
        for (const SiftNote& n : sift_notes_) // (say adds them too; here so a story finished this play holds)
            if (n.until >= index_) f[n.fact] = 1;
        say("Sifted", "angle", f, cursor_, rec.quarter, clock);
    }
}

void Booth::update_angles(const PlayRecord& rec, const After& after, const Facts& f)
{
    angles_.clear();
    const int o = rec.offense, df = 1 - o;
    const double gain = f.at("gain");
    // Drives.
    if (drive_.team != o) {
        end_drive();
        drive_ = {o, 0, rec.yardline, rec.quarter, rec.clock / 10.0, turnover_pending_};
        turnover_pending_ = false;
        gave_away_ = -1;
        ++drive_no_;
        chron("possession", {{"team", o}, {"other", df}, {"turnover", drive_.after_turnover ? 1.0 : 0.0}});
    }
    ++drive_.plays;
    if (drive_snap(rec)) {
        ++drive_.snaps;
        drive_.counted_at = index_;
    }
    // The team's numbers (#110 group 1).
    {
        TeamGame& tg = game_[std::size_t(o)];
        if (rec.counted && rec.blitz) ++game_[std::size_t(df)].blitzes;
        // The run the viewer sees: a good snap for one side ends the other's.
        {
            const bool off_good = rec.counted && (rec.first_down || rec.touchdown || gain >= 15) && !rec.turnover;
            const bool def_good = rec.turnover || (rec.counted && (rec.kind == PlayKind::Sack || (rec.kind == PlayKind::Run && gain <= 0)));
            if (off_good) {
                ++visible_run_[std::size_t(o)];
                visible_run_[std::size_t(df)] = 0;
            } else if (def_good) {
                ++visible_run_[std::size_t(df)];
                visible_run_[std::size_t(o)] = 0;
            }
        }
        if (rec.counted) {
            if (rec.down == 3) {
                ++tg.third_att;
                tg.third_conv += (rec.first_down || rec.touchdown) && !rec.turnover;
            }
            if (rec.yardline >= 80 && !drive_.red) {
                drive_.red = true;
                ++tg.red_trips;
            }
            if (rec.touchdown && !rec.turnover && drive_.red) ++tg.red_td;
            if (rec.touchdown && !rec.turnover) drive_.td = true;
            if (rec.turnover) {
                ++tg.giveaways;
                chron("turnover", {{"team", o}, {"other", df}});
            }
            if (rec.kind == PlayKind::Sack) ++game_[std::size_t(df)].sacks;
            const int g = static_cast<int>(std::lround(gain));
            if ((rec.kind == PlayKind::Pass && rec.completed) || rec.kind == PlayKind::Sack) tg.pass_yds += g;
            if (rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble) tg.rush_yds += g;
        }
    }
    // Tallies (a play wiped out by an accepted flag doesn't count).
    if (rec.counted) {
        if (rec.tackler >= 0) ++tally(df, rec.tackler).tackles;
        if (rec.assist >= 0) ++tally(df, rec.assist).tackles;
        // (Pryce broke up a pass, then "coming in cold off the bench" when he took over: week 14 v7, 2026-12-07)
        if (rec.breakup >= 0) ++tally(df, rec.breakup).other_plays;
        if (rec.covered_by >= 0 && rec.covered_by != rec.breakup) ++tally(df, rec.covered_by).other_plays; // the man in coverage
        if (rec.kind == PlayKind::Pass && !rec.completed && rec.target >= 0) ++tally(o, rec.target).other_plays;
        if (rec.kind == PlayKind::Pass) {
            Tally& q = tally(o, fsim::kPersonQB);
            const int before = q.pass_yds;
            ++q.att;
            if (rec.completed) {
                ++q.comp;
                if (rec.target >= 0 && rec.target < 64) q.hit |= std::uint64_t(1) << rec.target;
                q.pass_yds += static_cast<int>(std::lround(gain));
                q.pass_td += rec.touchdown;
                Tally& c = tally(o, rec.target);
                const int rb = c.rec_yds;
                ++c.catches;
                c.rec_yds += static_cast<int>(std::lround(gain));
                c.rec_td += rec.touchdown;
                if (rec.touchdown && !rec.turnover && rec.target >= 0 && rec.covered_by >= 0)
                    chron("td_catch", {{"team", o}, {"who", o * 100.0 + rec.target}, {"who_cover", df * 100.0 + rec.covered_by}});
                if (rb < 100 && c.rec_yds >= 100)
                    angles_.push_back({"big_day", 6, o, rec.target, {{"star_line", number_words(c.catches) + " catches and " + yards_exact(c.rec_yds)}}, {{"angle_big_day", 6}}});
            }
            if (rec.interceptor >= 0) {
                const int meant = rec.intended >= 0 ? rec.intended : rec.target;
                chron("interception", {{"team", df}, {"who", df * 100.0 + rec.interceptor}, {"who_target", meant >= 0 ? o * 100.0 + meant : -1.0}});
                ++q.ints;
                Tally& dd = tally(df, rec.interceptor);
                if (++dd.picks == 2) angles_.push_back({"big_day", 6, df, rec.interceptor, {{"star_line", "two interceptions"}}, {{"angle_big_day", 6}}});
            }
            if (rec.dropped && rec.intended >= 0) {
                Tally& c = tally(o, rec.intended);
                if (++c.drops == 2) angles_.push_back({"drops", 4, o, rec.intended, {}, {{"angle_drops", 4}}});
            }
            if (before < 300 && q.pass_yds >= 300)
                angles_.push_back({"big_day", 6, o, fsim::kPersonQB,
                                   {{"star_line", number_words(q.comp) + " of " + number_words(q.att) + " for " + yards_exact(q.pass_yds)}}, {{"angle_big_day", 6}}});
            // The quarterback's streaks (patterns qb_hot_* and qb_cold_*: booth plan 5e, ported from the counters here).
            for (const SiftResult& s : chron("pass", {{"team", o}, {"completed", rec.completed ? 1.0 : 0.0}, {"throwaway", rec.throwaway ? 1.0 : 0.0}})) {
                if (s.kind != SiftResult::Kind::Complete || s.pattern->hand_off != "angle") continue;
                const int n = s.pattern->stages.front().repeat;
                if (s.pattern->id.rfind("qb_hot_", 0) == 0)
                    angles_.push_back({"qb_hot", 5, o, fsim::kPersonQB, {{"hot_streak", number_words(n)}}, {{"angle_qb_hot", 5}}});
                else if (s.pattern->id.rfind("qb_cold_", 0) == 0)
                    angles_.push_back({"qb_cold", 5, o, fsim::kPersonQB, {{"cold_streak", number_words(n)}}, {{"angle_qb_cold", 5}}});
            }
        } else if (rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble) {
            if (rec.kind == PlayKind::Run && rec.carrier >= 0)
                chron("carry", {{"team", o}, {"who", o * 100.0 + rec.carrier}, {"drive", drive_no_}, {"gain", gain}});
            Tally& c = tally(o, rec.carrier >= 0 ? rec.carrier : fsim::kPersonQB);
            const int before = c.rush_yds;
            ++c.rush;
            c.rush_yds += static_cast<int>(std::lround(gain));
            c.rush_td += rec.touchdown;
            if (before < 100 && c.rush_yds >= 100)
                angles_.push_back({"big_day", 6, o, rec.carrier, {{"star_line", yards_exact(c.rush_yds) + " on " + count_words(c.rush, "carry", "carries")}}, {{"angle_big_day", 6}}});
            // two hundred on the ground: a day the league sees once or twice a season (review 2026-12-03: nearly three
            // hundred yards, and only "his most this season")
            if (before < 200 && c.rush_yds >= 200)
                angles_.push_back({"big_day", 7, o, rec.carrier, {{"star_line", yards_exact(c.rush_yds) + " on " + count_words(c.rush, "carry", "carries")}}, {{"angle_big_day", 7}}});
            // (not for a back having a big day: three stops on a 100-yard day isn't the defence winning; review 2026-12-03)
            if (rec.kind == PlayKind::Run && gain <= 0 && rec.carrier == fsim::kPersonReceiver + 4 && ++c.stuffed == 3 && c.rush_yds < 4 * c.rush)
                angles_.push_back({"stuffed", 4, o, rec.carrier, {}, {{"angle_stuffed", 4}}});
        } else if (rec.kind == PlayKind::Sack) {
            if (rec.sacker >= 0) {
                Tally& s = tally(df, rec.sacker);
                if (++s.sacks == 2 || s.sacks == 3)
                    angles_.push_back({"big_day", 6, df, rec.sacker, {{"star_line", number_words(s.sacks) + " sacks"}}, {{"angle_big_day", 6}}});
            }
            const int n = ++sacks_allowed_[std::size_t(o)];
            if (n >= 3) angles_.push_back({"sacks_allowed", 5, o, -1, {{"sacks_count", number_words(n)}}, {{"angle_sacks_allowed", 5}}});
        }
    }
    // The score and the win probability.
    const int points = static_cast<int>(f.at("points"));
    min_wp_[std::size_t(o)] = std::min(min_wp_[std::size_t(o)], f.at("wp"));
    min_wp_[std::size_t(df)] = std::min(min_wp_[std::size_t(df)], 1 - f.at("wp"));
    if (points > 0) {
        if (f.at("lead_change") > 0) angles_.push_back({"lead_change", 8, o, -1, {}, {{"angle_lead_change", 8}}});
        // a tie broken, not the first points of the game: nobody calls nothing-nothing a tie (week 14 replay, 2026-12-04)
        if (f.at("lead_taken") > 0 && rec.score_off + rec.score_def > 0) angles_.push_back({"lead_change", 7, o, -1, {}, {{"angle_lead_change", 7}}});
        if (f.at("tied_now") > 0) angles_.push_back({"tied", 7, o, -1, {}, {{"angle_tied", 7}}});
        if (min_wp_[std::size_t(o)] < 0.15 && f.at("margin_after") > 0 && !comeback_[std::size_t(o)])
            angles_.push_back({"comeback", 9, o, -1, {}, {{"angle_comeback", 9}}});
        if (rec.touchdown && (drive_.snaps >= 10 || 100 - drive_.start_yl >= 75)) {
            const double secs = (drive_.start_q == rec.quarter ? drive_.start_clock - after.clock : drive_.start_clock + (info_.quarter_seconds - after.clock));
            angles_.push_back({"drive", 5, o, -1,
                               {{"drive_plays", number_words(drive_.snaps)}, {"drive_yards", number_words(100 - drive_.start_yl)}, {"drive_time", clock_span(std::max(0.0, secs))}},
                               {{"angle_drive", 5}}});
        }
        if (rec.touchdown && drive_.after_turnover) angles_.push_back({"turnover_points", 6, o, -1, {}, {{"angle_turnover_points", 6}}});
    } else if (f.at("wp_swing_abs") >= 0.15) {
        angles_.push_back({"big_swing", 6, f.at("wp_swing") > 0 ? o : df, -1, {}, {{"angle_big_swing", 6}}});
    }
    // Who he is (management's background): a rookie's first touchdown, a revenge game, a contract year, his
    // reputation showing, or an introduction the first time he makes a play. Season memory keeps them from
    // repeating every week.
    {
        auto said = [&](int t, int p, const char* topic) { return info_.said_this_season && info_.said_this_season(t, p, topic); };
        auto mark = [&](int t, int p, const char* topic) {
            if (info_.mark_said) info_.mark_said(t, p, topic);
        };
        const bool notable = rec.touchdown || f.at("big_play") > 0 || rec.kind == PlayKind::Sack || rec.interceptor >= 0;
        // The playmaker: the scorer or the man with the ball; on defence the sacker or the interceptor.
        int pt = -1, pp = -1;
        if (rec.interceptor >= 0) pt = df, pp = rec.interceptor;
        else if (rec.kind == PlayKind::Sack && rec.sacker >= 0) pt = df, pp = rec.sacker;
        else if (rec.completed && rec.target >= 0) pt = o, pp = rec.target;
        else if (rec.carrier >= 0) pt = o, pp = rec.carrier;
        if (pp >= 0 && rec.touchdown && rec.counted) ++game_td_[{pt, pp}];
        if (pp >= 0 && notable) {
            const Background& b = background(pt, pp);
            auto bf = [&](const char* k) {
                const auto it = b.facts.find(k);
                return it == b.facts.end() ? 0.0 : it->second;
            };
            const auto who = std::make_pair(pt, pp);
            if (bf("known") > 0) {
                if (rec.touchdown && bf("rookie") > 0 && bf("career_td") == 0 && game_td_[who] == 1 && !said(pt, pp, "first_td")) {
                    angles_.push_back({"rookie_first", 6, pt, pp, {}, {{"angle_rookie_first", 6}}});
                    mark(pt, pp, "first_td");
                }
                if (bf("revenge") > 0 && !revenge_said_.count(who)) {
                    angles_.push_back({"revenge", 5, pt, pp, {}, {{"angle_revenge", 5}}});
                    revenge_said_.insert(who);
                }
                if (bf("contract_year") > 0 && (rec.touchdown || f.at("big_play") > 0) && !said(pt, pp, "contract_year")) {
                    angles_.push_back({"contract_year", 3, pt, pp, {}, {{"angle_contract_year", 3}}});
                    mark(pt, pp, "contract_year");
                }
                int rep = 0;
                if (pp == fsim::kPersonQB && bf("rep_deep_thrower") > 0 && rec.completed && rec.air_yards >= 200) rep = 1;
                if (pp == fsim::kPersonQB && bf("rep_scrambler") > 0 && rec.kind == PlayKind::Scramble && f.at("gain") >= 8) rep = 2;
                if (rec.interceptor >= 0 && bf("rep_ball_hawk") > 0) rep = 3;
                // a run bounced outside for a big gain, from a back the film says looks for the edge
                if (rec.kind == PlayKind::Run && rec.carrier == pp && rec.bounced && bf("rep_bouncer") > 0 && f.at("gain") >= 10) rep = 5;
                if (rep > 0 && !rep_said_.count(who)) {
                    angles_.push_back({"reputation", 4, pt, pp, {}, {{"angle_reputation", 4}, {"rep_kind", double(rep)}}});
                    rep_said_.insert(who);
                }
                // His age and career (Rob's note 2026-12-03), once a season, in place of the background line that play.
                if (!introduced_.count(who) && !said(pt, pp, "career")) {
                    const int age = int(bf("age")), nth = int(bf("season_nth"));
                    int kind = 0;
                    if (age >= 32) kind = 1;
                    else if (bf("one_team") > 0 && nth >= 6) kind = 2;
                    else if (nth >= 9) kind = 3;
                    else if (age > 0 && age <= 22 && bf("rookie") == 0) kind = 4;
                    if (kind > 0) {
                        const auto tk = [&](const char* k) {
                            const auto it = b.tokens.find(k);
                            return it == b.tokens.end() ? std::string() : it->second;
                        };
                        angles_.push_back({"career", 2, pt, pp,
                                           {{"career_age", tk("age_words")}, {"career_season", tk("season_words")}, {"career_team_years", tk("team_years_words")}},
                                           {{"angle_career", 2}, {"career_kind", double(kind)}}});
                        introduced_.insert(who);
                        mark(pt, pp, "career");
                    }
                }
                // His size, big or small for his position (once a season), in place of the background line that play.
                if (!introduced_.count(who) && !said(pt, pp, "size") && bf("size_kind") > 0) {
                    const auto tk = [&](const char* k) {
                        const auto it = b.tokens.find(k);
                        return it == b.tokens.end() ? std::string() : it->second;
                    };
                    angles_.push_back({"size", 2, pt, pp, {{"size_body", tk("size_words")}, {"size_height", tk("height_words")}},
                                       {{"angle_size", 2}, {"size_kind", bf("size_kind")}, {"size_side", double(pt != o)}}});
                    introduced_.insert(who);
                    mark(pt, pp, "size");
                }
                if (!introduced_.count(who) && !said(pt, pp, "background")) {
                    const auto tk = [&](const char* k) {
                        const auto it = b.tokens.find(k);
                        return it == b.tokens.end() ? std::string() : it->second;
                    };
                    std::string line;
                    const std::string college = tk("college"), draft = tk("draft_words");
                    if (bf("rookie") > 0) line = "a rookie" + (college.empty() ? std::string() : " out of " + college);
                    else if (!draft.empty()) line = draft + (college.empty() ? std::string() : " out of " + college);
                    else if (!college.empty()) line = "out of " + college;
                    // about half the introductions add his listed size ("..., six-five, two-fifty")
                    const std::string size = tk("size_words");
                    if (!line.empty() && !size.empty() && ((pt * 31 + pp + int(info_.seed)) & 1)) line += ", " + size;
                    if (!line.empty()) {
                        angles_.push_back({"background", 2, pt, pp, {{"background_line", line}}, {{"angle_background", 2}}});
                        introduced_.insert(who);
                        mark(pt, pp, "background");
                    }
                }
            }
        }
    }
    // The film's check-down passer (rep_kind 4): a short throw (under 5 yd in the air) that moves the chains on third down.
    if (rec.completed && rec.down == 3 && rec.air_yards < 50 && f.at("first_down") > 0 && !rep_said_.count({o, fsim::kPersonQB})) {
        const Background& b = background(o, fsim::kPersonQB);
        if (b.facts.count("rep_checkdown") && b.facts.at("rep_checkdown") > 0) {
            angles_.push_back({"reputation", 4, o, fsim::kPersonQB, {}, {{"angle_reputation", 4}, {"rep_kind", 4.0}}});
            rep_said_.insert({o, fsim::kPersonQB});
        }
    }
    // His season so far (#110 C3 stories): a back's, a receiver's or a pass rusher's year, the first time he touches the ball
    // or makes a play this game (once a game).
    {
        const bool notable = rec.touchdown || f.at("big_play") > 0 || rec.kind == PlayKind::Sack || rec.interceptor >= 0;
        int ft = -1, fp = -1;
        if (rec.interceptor >= 0) ft = df, fp = rec.interceptor;
        else if (rec.kind == PlayKind::Sack && rec.sacker >= 0) ft = df, fp = rec.sacker;
        else if (rec.completed && rec.target >= 0 && (notable || tally(o, rec.target).catches == 1)) ft = o, fp = rec.target;
        else if (rec.kind == PlayKind::Run && rec.carrier >= 0 && (notable || tally(o, rec.carrier).rush == 1)) ft = o, fp = rec.carrier;
        if (fp >= 0 && fp != fsim::kPersonQB && form_said_.insert({ft, fp}).second) {
            const Background& b = background(ft, fp);
            auto bf = [&](const char* k) {
                const auto it = b.facts.find(k);
                return it == b.facts.end() ? 0.0 : it->second;
            };
            const double g = bf("season_games");
            if (bf("known") > 0 && g >= 3) {
                std::string line;
                int kind = 0;
                const int rush_td = int(bf("season_rush_td")), rec_td = int(bf("season_rec_td"));
                if (bf("season_rush_yds") >= 65 * g) {
                    kind = 1;
                    line = season_yards_words(int(bf("season_rush_yds"))) + " on the ground" +
                           (rush_td >= 3 ? " and " + number_words(rush_td) + " touchdowns" : std::string());
                } else if (bf("season_rec_yds") >= 55 * g) {
                    kind = 2;
                    line = number_words(int(bf("season_rec"))) + " catches for " + season_yards_words(int(bf("season_rec_yds"))) +
                           (rec_td >= 3 ? " and " + number_words(rec_td) + " touchdowns" : std::string());
                } else if (bf("season_sacks") >= std::max(4.0, 0.6 * g)) {
                    kind = 3;
                    line = number_words(int(bf("season_sacks"))) + " sacks";
                } else if (bf("season_picks") >= 3) {
                    kind = 4;
                    line = number_words(int(bf("season_picks"))) + " interceptions";
                }
                // A league leader, and a milestone within reach (#110 group 3), counting his game so far.
                const Tally& tl = tally(ft, fp);
                std::string to_go;
                auto near = [&](double total, std::initializer_list<int> marks, int within, const char* one, const char* many) {
                    for (int mk : marks)
                        if (total < mk && mk - total <= within) {
                            const int n = mk - int(total);
                            to_go = amount_words(n) + " " + (n == 1 ? one : many) + " short of " + mark_words(mk) + " on the season";
                            return true;
                        }
                    return false;
                };
                const int form = kind;
                if ((form == 0 || form == 1) && near(bf("season_rush_yds") + tl.rush_yds, {1000, 1500, 2000}, 100, "yard", "yards") && form == 0) {
                    kind = 1;
                    line = season_yards_words(int(bf("season_rush_yds"))) + " on the ground";
                }
                if (to_go.empty() && (form == 0 || form == 2) && near(bf("season_rec_yds") + tl.rec_yds, {1000, 1500}, 100, "yard", "yards") && form == 0) {
                    kind = 2;
                    line = number_words(int(bf("season_rec"))) + " catches for " + season_yards_words(int(bf("season_rec_yds")));
                }
                if (to_go.empty() && (form == 0 || form == 3) && near(bf("season_sacks") + tl.sacks, {10, 15, 20}, 2, "sack", "sacks") && form == 0) {
                    kind = 3;
                    line = number_words(int(bf("season_sacks"))) + " sacks";
                }
                static const char* const lg[] = {"", "lg_rank_rush_yds", "lg_rank_rec_yds", "lg_rank_sacks", "lg_rank_picks"};
                if (kind > 0)
                    angles_.push_back({"season_form", 3, ft, fp, {{"season_line", line}, {"form_to_go", to_go}},
                                       {{"angle_season_form", 3}, {"form_kind", double(kind)}, {"form_league_rank", bf(lg[kind])}, {"form_near", to_go.empty() ? 0.0 : 1.0}}});
            }
        }
        // Roster firsts and the injury report (#110 group 2), once a game, at the same moment: his first game, first
        // start, first game for a new team, playing through an injury, a new contract, a high draft pick. Season memory
        // keeps the ones that would repeat every week (a new deal, the draft) to once a season.
        // (any touch: one the last play left no time for comes back on his next)
        int rt = ft, rp = fp; // (rt, rp: the roster block's player)
        if (rp < 0 && rec.completed && rec.target >= 0) rt = o, rp = rec.target;
        else if (rp < 0 && rec.kind == PlayKind::Run && rec.carrier >= 0) rt = o, rp = rec.carrier;
        if (rp >= 0 && rp != fsim::kPersonQB && roster_said_.insert({rt, rp}).second) {
            const Background& b = background(rt, rp);
            auto bf = [&](const char* k) {
                const auto it = b.facts.find(k);
                return it == b.facts.end() ? 0.0 : it->second;
            };
            auto tk = [&](const char* k) {
                const auto it = b.tokens.find(k);
                return it == b.tokens.end() ? std::string() : it->second;
            };
            auto said = [&](const char* topic) { return info_.said_this_season && info_.said_this_season(rt, rp, topic); };
            int kind = 0;
            if (bf("known") > 0) {
                if (bf("debut") > 0) kind = 1;
                else if (bf("first_start") > 0) kind = 2;
                else if (bf("new_team") > 0 && !said("new_team")) kind = 3;
                else if (bf("inj_status") > 0) kind = 4;
                else if (bf("back_games") > 0) kind = 7; // back from an injury that kept him out
                else if (bf("new_deal") > 0 && !said("new_deal")) kind = 5;
                else if (bf("draft_pick") > 0 && !said("draft_pick")) kind = 6;
            }
            if (kind > 0) {
                angles_.push_back({"roster", 4, rt, rp, {{"roster_old_team", tk("old_team")}, {"roster_injury", tk("inj_injury")}, {"roster_pick", tk("pick_words")}, {"roster_back", tk("back_words")}},
                                   {{"angle_roster", 4}, {"roster_kind", double(kind)}, {"roster_via", bf("new_team")}, {"roster_status", bf("inj_status")},
                                    {"roster_back_games", bf("back_games")}}});
            }
        }
    }
    // Milestones reached on this play (#110 group 3): a season mark, or a career touchdown mark for a career the league
    // has seen whole (career_td >= 0).
    {
        std::vector<std::pair<int, int>> who;
        if (rec.carrier >= 0 && (rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble)) who.push_back({o, rec.carrier});
        if (rec.completed && rec.target >= 0) who.push_back({o, rec.target});
        if (rec.kind == PlayKind::Pass && rec.completed) who.push_back({o, fsim::kPersonQB});
        if (rec.kind == PlayKind::Sack && rec.sacker >= 0) who.push_back({df, rec.sacker});
        for (const auto& [mt, mp] : who) {
            const Background& b = background(mt, mp);
            auto bf = [&](const char* k) {
                const auto it = b.facts.find(k);
                return it == b.facts.end() ? 0.0 : it->second;
            };
            if (bf("known") <= 0) continue;
            const Tally& tl = tally(mt, mp);
            auto reached = [&](int stat, double base, double now, std::initializer_list<int> marks, auto words) {
                const auto key = std::make_tuple(mt, mp, stat);
                const auto it = ms_prev_.find(key);
                const double prev = it == ms_prev_.end() ? base : it->second;
                ms_prev_[key] = int(now);
                for (int mk : marks)
                    if (prev < mk && now >= mk) {
                        milestones_.push_back({mt, mp, stat, words(mk)});
                        return;
                    }
            };
            const double sr = bf("season_rush_yds"), sc = bf("season_rec_yds"), sp = bf("season_pass_yds"), ss = bf("season_sacks"), st = bf("season_pass_td");
            reached(1, sr, sr + tl.rush_yds, {1000, 1500, 2000}, [](int mk) { return mark_words(mk) + " yards rushing on the season"; });
            reached(2, sc, sc + tl.rec_yds, {1000, 1500}, [](int mk) { return mark_words(mk) + " receiving yards on the season"; });
            if (mp == fsim::kPersonQB) {
                reached(3, sp, sp + tl.pass_yds, {3000, 4000, 5000}, [](int mk) { return mark_words(mk) + " passing yards on the season"; });
                reached(5, st, st + tl.pass_td, {20, 30, 40}, [](int mk) { return "his " + big_ordinal(mk) + " touchdown pass of the season"; });
                const double cp = bf("career_pass_td");
                if (cp >= 0 && b.facts.count("career_pass_td"))
                    reached(6, cp, cp + tl.pass_td, {25, 50, 75, 100, 125, 150, 175, 200, 225, 250},
                          [](int mk) { return "his " + big_ordinal(mk) + " career touchdown pass"; });
            }
            reached(4, ss, ss + tl.sacks, {10, 15, 20}, [](int mk) { return mark_words(mk) + " sacks on the season"; });
            const double ct = bf("career_td");
            if (mp != fsim::kPersonQB && ct >= 0 && b.facts.count("career_td"))
                reached(7, ct, ct + tl.rush_td + tl.rec_td, {25, 50, 75, 100, 125, 150}, [](int mk) { return "his " + big_ordinal(mk) + " career touchdown"; });
            // A season high (his game log: best_* over the season's earlier games, 3 or more): past his best game, once
            // a stat, and only a real day (a floor under the best).
            if (bf("games_logged") >= 3) {
                auto high = [&](int kind, const char* best, double now, double floor, const char* words) {
                    const double bst = bf(best);
                    if (bst >= floor && now > bst && season_high_.insert(std::make_tuple(mt, mp, kind)).second)
                        milestones_.push_back({mt, mp, kind, words});
                };
                high(8, "best_rush_yds", tl.rush_yds, 60, "his most rushing yards in a game this season");
                high(9, "best_rec_yds", tl.rec_yds, 60, "his most receiving yards in a game this season");
                if (mp == fsim::kPersonQB) high(10, "best_pass_yds", tl.pass_yds, 200, "his most passing yards in a game this season");
                high(11, "best_sacks", tl.sacks, 2, "more sacks than in any game this season");
            }
        }
    }
    // Ties to the other side (#110 group 5), on a player's first touch or first play: a hometown game, a former
    // teammate across the field, a college teammate. Once a game; the hometown once a season.
    {
        int tt = -1, tp = -1;
        if (rec.interceptor >= 0) tt = df, tp = rec.interceptor;
        else if (rec.kind == PlayKind::Sack && rec.sacker >= 0) tt = df, tp = rec.sacker;
        else if (rec.completed && rec.target >= 0) tt = o, tp = rec.target;
        else if (rec.carrier >= 0) tt = o, tp = rec.carrier;
        if (tp >= 0 && ties_said_.insert({tt, tp}).second) {
            const Background& b = background(tt, tp);
            auto bf = [&](const char* k) {
                const auto it = b.facts.find(k);
                return it == b.facts.end() ? 0.0 : it->second;
            };
            auto tk = [&](const char* k) {
                const auto it = b.tokens.find(k);
                return it == b.tokens.end() ? std::string() : it->second;
            };
            const bool home_said = info_.said_this_season && info_.said_this_season(tt, tp, "hometown");
            int kind = 0;
            Tokens tokens;
            if (bf("tie_kind") == 1) kind = 2, tokens = {{"ties_name", tk("tie_name")}, {"ties_place", tk("tie_team")}};
            else if (bf("tie_kind") == 2) kind = 3, tokens = {{"ties_name", tk("tie_name")}, {"ties_place", tk("tie_college")}};
            else if (bf("hometown_game") > 0 && !home_said) kind = 1, tokens = {{"ties_name", ""}, {"ties_place", info_.city[0]}};
            const std::string me = info_.full_name ? info_.full_name(tt, tp) : std::string();
            if (kind >= 2 && (ties_names_.count(tokens["ties_name"]) || (!me.empty() && ties_names_.count(me)))) kind = 0; // told from the other side
            if (kind > 0) {
                if (kind >= 2) {
                    ties_names_.insert(tokens["ties_name"]);
                    if (!me.empty()) ties_names_.insert(me);
                }
                angles_.push_back({"ties", 3, tt, tp, tokens, {{"angle_ties", 3}, {"ties_kind", double(kind)}, {"ties_ago", bf("tie_ago")}}});
                if (kind == 1 && info_.mark_said) info_.mark_said(tt, tp, "hometown");
            }
        }
    }
    // The top angle's people and teams are the angle tokens.
    const Angle* top = nullptr;
    for (const Angle& a : angles_)
        if (!top || a.priority > top->priority) top = &a;
    if (top && top->person >= 0) tok_person_["star"] = {top->team, top->person};
    for (const Angle& a : angles_) {
        tok_[a.name + "_team"] = info_.team[std::size_t(a.team)];
        tok_[a.name + "_other"] = info_.team[std::size_t(1 - a.team)];
        if (a.person >= 0) tok_person_[a.name + "_player"] = {a.team, a.person};
        if (a.name == "big_day" && a.person >= 0) tok_person_["star"] = {a.team, a.person};
        for (const auto& [k, v] : a.tokens) tok_[k] = v;
    }
    for (const Angle& a : angles_)
        if (a.name == "comeback") comeback_[std::size_t(a.team)] = true;
    if (rec.turnover) {
        turnover_pending_ = true;
        gave_away_ = o;
    }
    if (f.at("wp_swing_abs") >= 0.1) {
        std::ostringstream os;
        os << "Q" << int(rec.quarter) << " " << info_.team[std::size_t(o)] << " " << (rec.touchdown ? "touchdown" : rec.turnover ? "turnover" : "big play");
        swings_.push_back({f.at("wp_swing_abs"), os.str()});
    }
}

void Booth::kick_play(const PlayRecord& rec, const After& after)
{
    // pre-snap and kick fouls count in the day's flags too (reviews 2026-12-01: "six accepted penalties" said with
    // eleven, the five false starts missing)
    const int k = rec.offense, rv = 1 - k;
    if (rec.kind == PlayKind::Punt) { // a forced punt: the receiving side won the series (the run the viewer sees)
        ++visible_run_[std::size_t(rv)];
        visible_run_[std::size_t(k)] = 0;
    }
    const double clock = rec.clock / 10.0;
    Facts f;
    base_situation(f, rec);
    const auto res = static_cast<fsim::KickResult>(rec.kick_result);
    const bool kickish = rec.kind == PlayKind::Kickoff || rec.kind == PlayKind::Punt || rec.kind == PlayKind::Onside;
    f["kick_result"] = rec.kick_result;
    f["kind_kickoff"] = rec.kind == PlayKind::Kickoff;
    f["kind_punt"] = rec.kind == PlayKind::Punt;
    f["kind_fg"] = rec.kind == PlayKind::FieldGoal;
    f["kind_xp"] = rec.kind == PlayKind::ExtraPoint;
    f["kind_two"] = rec.kind == PlayKind::TwoPoint;
    f["kind_onside"] = rec.kind == PlayKind::Onside;
    f["touchback"] = kickish && (rec.touchback || res == fsim::KickResult::Touchback);
    f["fair_catch"] = kickish && res == fsim::KickResult::FairCatch;
    f["returned"] = kickish && (res == fsim::KickResult::Returned || res == fsim::KickResult::ReturnTD) && rec.returner >= 0;
    f["return_td"] = kickish && res == fsim::KickResult::ReturnTD;
    f["kick_out"] = kickish && res == fsim::KickResult::OutOfBounds;
    f["downed"] = kickish && res == fsim::KickResult::Downed;
    f["muffed"] = kickish && res == fsim::KickResult::MuffLost;
    f["blocked"] = rec.blocked;
    f["made"] = rec.made;
    f["short"] = kickish && res == fsim::KickResult::Short;
    f["kick_distance"] = rec.kick_distance;
    // the quarter's first play, after the booth's quarter break: "The Forge open the second quarter with a try from
    // fifty-seven" (week 14 v7: the try came right after the break with nothing to say the quarter had changed)
    f["quarter_open"] = quarter_open_;
    tok_["quarter"] = ordinal_words(rec.quarter);
    f["net"] = rec.kick_net;
    f["inside20"] = rec.inside20;
    f["return_yards"] = rec.return_yards;
    // a big return ends past where a touchback would have put them (reviews 2026-12-01: "big return!" to the 31)
    f["big_return"] = rec.return_yards >= 30 && after.yardline >= 40;
    f["first_down"] = rec.first_down;
    f["td"] = rec.touchdown;
    f["turnover"] = rec.turnover;
    const int points = after.score[std::size_t(k)] - int(rec.score_off);
    f["points"] = points;
    if (points != 0) mem_.set("said_score", 0, index_); // a new score: the next recap has something new to say
    const int margin_after = after.score[std::size_t(k)] - after.score[std::size_t(rv)];
    const int margin = int(rec.score_off) - int(rec.score_def);
    f["tied_now"] = margin_after == 0;
    f["lead_change"] = margin != 0 && margin_after != 0 && (margin > 0) != (margin_after > 0);
    f["lead_taken"] = margin == 0 && margin_after != 0;
    f["foul"] = rec.foul;
    f["foul_on_offense"] = rec.foul && rec.foul_team == rec.offense;
    before_facts(f, rec, &after);
    tok_["kicking"] = info_.team[std::size_t(k)];
    tok_["receiving"] = info_.team[std::size_t(rv)];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    if (rec.kicker >= 0) tok_person_["kicker"] = {k, rec.kicker};
    else tok_person_["kicker"] = {k, rec.kind == PlayKind::Punt ? fsim::kPunterPerson : fsim::kKickerPerson};
    if (rec.returner >= 0) tok_person_["returner"] = {rv, rec.returner};
    tok_person_["qb"] = {k, fsim::kPersonQB};
    tok_["timeouts_off_words"] = timeout_words(rec.timeouts_off);
    tok_["timeouts_def_words"] = timeout_words(rec.timeouts_def);
    tok_["clock"] = clock_words(clock);
    tok_["spot"] = spot_words(rec.yardline, info_.team[std::size_t(k)], info_.team[std::size_t(rv)]);
    tok_["down_distance"] = down_distance_words(rec.down, rec.distance, rec.yardline);
    f["ends_game"] = after.over;
    f["kneel_first"] = last_kind_ != int(PlayKind::Kneel);
    tok_["distance"] = number_words(rec.kick_distance);
    tok_["ret"] = with_yards(spot_distance(rec.return_yards).text);
    tok_["truth_ret"] = std::to_string(rec.return_yards);
    tok_["spot_next"] = spot_words(after.yardline, info_.team[std::size_t(after.offense)], info_.team[std::size_t(1 - after.offense)]);
    tok_["next_down_distance"] = down_distance_words(after.down, after.distance, after.yardline);
    if (rec.foul) tok_["foul_words"] = foul_words(rec.foul);
    flag_facts(f, rec, after);
    if (margin_after != 0) {
        const int lead = after.score[0] > after.score[1] ? 0 : 1;
        tok_["leader"] = info_.team[std::size_t(lead)];
        tok_["trailer"] = info_.team[std::size_t(1 - lead)];
        tok_["lead_score"] = score_words(after.score[std::size_t(lead)], after.score[std::size_t(1 - lead)]);
    } else {
        tok_["lead_score"] = score_words(after.score[0], after.score[1]);
    }
    // A field goal drive and a team's second straight three-and-out are angles here.
    angles_.clear();
    if (rec.kind == PlayKind::FieldGoal && rec.made && drive_.team == k && (drive_.snaps >= 10 || rec.yardline - drive_.start_yl >= 50)) {
        const double secs = drive_.start_q == rec.quarter ? drive_.start_clock - clock : drive_.start_clock + (info_.quarter_seconds - clock);
        angles_.push_back({"drive", 5, k, -1,
                           {{"drive_plays", number_words(drive_.snaps)}, {"drive_yards", number_words(std::max(1, rec.yardline - drive_.start_yl))}, {"drive_time", clock_span(std::max(0.0, secs))}},
                           {{"angle_drive", 5}}});
    }
    if (rec.kind == PlayKind::Punt && res == fsim::KickResult::MuffLost) {
        // the kickers keep it: not a three-and-out, and the next snap starts a new drive
        chron("drive_end", {{"team", k}, {"three_out", 0}});
        drive_.team = -1;
    } else if (rec.kind == PlayKind::Punt) {
        // a second straight three-and-out, and each after (pattern three_out: booth plan 5e, ported from a counter)
        const bool three_out = drive_.team == k && drive_.snaps <= 3;
        if (drive_.team == k) drive_.punted = true;
        for (const SiftResult& s : chron("drive_end", {{"team", k}, {"three_out", three_out ? 1.0 : 0.0}}))
            if (s.kind == SiftResult::Kind::Complete && s.pattern->id == "three_out")
                angles_.push_back({"three_out", 4, k, -1, {}, {{"angle_three_out", 4}}});
    }
    for (const Angle& a : angles_) {
        tok_[a.name + "_team"] = info_.team[std::size_t(a.team)];
        tok_[a.name + "_other"] = info_.team[std::size_t(1 - a.team)];
        for (const auto& [key, v] : a.tokens) tok_[key] = v;
    }
    add_angles(f);
    if (rec.turnover) gave_away_ = rv; // a muff or a return fumble: the receivers gave it away
    if (rec.kind == PlayKind::Kickoff || rec.kind == PlayKind::Onside) { // the next snap starts a drive
        end_drive();
        drive_.team = -1;
    }
    gap_ = 40;
    const char* ev = "Penalty";
    switch (rec.kind) {
    case PlayKind::Kickoff: ev = "Kickoff"; break;
    case PlayKind::Onside: ev = "Onside"; break;
    case PlayKind::Punt: ev = "Punt"; break;
    case PlayKind::FieldGoal: ev = "FieldGoal"; break;
    case PlayKind::ExtraPoint: ev = "ExtraPoint"; break;
    case PlayKind::TwoPoint: ev = "TwoPoint"; break;
    case PlayKind::Fake: ev = "Fake"; break;
    case PlayKind::Kneel: ev = "Kneel"; break;
    default: ev = "Penalty"; break;
    }
    // A punt or a field goal on fourth down where going for it was an option: the analyst's second guess (P7), as
    // the kicking team comes on.
    if ((rec.kind == PlayKind::Punt || rec.kind == PlayKind::FieldGoal) && rec.down == 4)
        say("KickDecision", "analyst", f, -8, rec.quarter, clock, false);
    if (rec.kind == PlayKind::FieldGoal) {
        // The kicker's numbers before the try (this game, and his season from management).
        TeamGame& tg = game_[std::size_t(k)];
        Facts g = f;
        g["kicker_game_fg_att"] = tg.fg_att;
        g["kicker_game_fg_made"] = tg.fg_made;
        role_background(g, "kicker", k, fsim::kKickerPerson);
        // his season includes today's kicks (reviews 2026-12-01: "four of eight" still after a make)
        if (g["kicker_season_fg_att"] > 0) {
            g["kicker_season_fg_att"] += tg.fg_att;
            g["kicker_season_fg_made"] += tg.fg_made;
            g["kicker_season_fg50_att"] += tg.fg50_att;
            g["kicker_season_fg50_made"] += tg.fg50_made;
            g["kicker_season_fg_long"] = std::max(g["kicker_season_fg_long"], double(tg.fg_long));
        }
        g["kicker_beyond_long"] = g["kicker_season_fg_long"] > 0 && rec.kick_distance > g["kicker_season_fg_long"];
        tok_["kicker_game"] = number_words(tg.fg_made) + " for " + number_words(tg.fg_att);
        tok_["kicker_season_fg"] = number_words(int(g["kicker_season_fg_made"])) + " of " + number_words(int(g["kicker_season_fg_att"]));
        tok_["kicker_season_long"] = number_words(int(g["kicker_season_fg_long"]));
        tok_["kicker_fifty"] = number_words(int(g["kicker_season_fg50_made"])) + " of " + number_words(int(g["kicker_season_fg50_att"]));
        say("KickSetup", "kick", g, -3, rec.quarter, clock, false);
        ++tg.fg_att;
        tg.fg_made += rec.made;
        if (rec.kick_distance >= 50) ++tg.fg50_att, tg.fg50_made += rec.made;
        if (rec.made) tg.fg_long = std::max(tg.fg_long, int(rec.kick_distance));
        if (drive_.team == k && drive_.red) ++tg.red_fg;
    }
    // The half's first kickoff, set up before the kick.
    if (rec.kind == PlayKind::Kickoff || rec.kind == PlayKind::Onside) {
        // (a half's kickoff may carry the quarter that just ended, its clock at zero)
        const int q = rec.clock == 0 && (rec.quarter == 2 || rec.quarter == info_.quarters) ? rec.quarter + 1 : rec.quarter;
        const int half = q > info_.quarters ? 3 : q >= 3 ? 2 : 1;
        if (half > kick_set_half_) {
            kick_set_half_ = half;
            Facts g;
            g["kick_set"] = half;
            g["kick_home"] = k == 0;
            g["playoff"] = info_.playoff;
            g["quarter"] = rec.quarter;
            g["margin"] = int(rec.score_off) - int(rec.score_def);
            g["tied_now"] = rec.score_off == rec.score_def;
            tok_["home"] = info_.team[0];
            tok_["away"] = info_.team[1];
            say("KickoffSet", "segment", g, std::max(-6.0, cursor_), rec.quarter, clock, false);
        }
    }
    // B2: the post-score window. After a touchdown the try, the celebration and the break before the kickoff leave
    // room for the analyst on the try (the touchdown's own lines carry into it and used to fill the 40 s).
    if (rec.kind == PlayKind::ExtraPoint || rec.kind == PlayKind::TwoPoint) gap_ = std::max(gap_, std::max(0.5, cursor_) + 40.0);
    say(ev, "kick", f, std::max(0.5, cursor_), rec.quarter, clock);
    if (rec.kind == PlayKind::NoPlay && rec.foul) {
        // a flag before a drive's first snap: the drive starts where the ball was, so its net yards count the flag
        if (drive_.team != rec.offense && rec.down >= 1) {
            end_drive();
            drive_ = {rec.offense, 0, rec.yardline, rec.quarter, rec.clock / 10.0, turnover_pending_};
            turnover_pending_ = false;
            gave_away_ = -1;
        }
        payoffs(f, rec, rec.offense, 1 - rec.offense);
        // the referee, then the analyst on it (a repeat, the noise, the down it costs)
        say("PenaltyRef", "referee", f, cursor_ + 1, rec.quarter, clock);
        if (cursor_ + kLongLine <= gap_ - kSpace) say("PenaltyVerdict", "analyst", f, cursor_, rec.quarter, clock);
    }
}

namespace {
// A quarterback's line: "over eighteen hundred yards, twelve touchdowns and four interceptions".
std::string qb_line(double yards, double td, double ints)
{
    return season_yards_words(int(yards)) + ", " + count_words(int(td), "touchdown", "touchdowns") + " and " +
           count_words(int(ints), "interception", "interceptions");
}
// Last season's series from one side (Rob 2026-12-01): "they beat the Statesmen twice last season", "they split two
// meetings last season", "the Statesmen won the only meeting last season".
std::string series_words(int m, int w, int l, const std::string& other)
{
    if (m <= 0) return "";
    if (m == 1) return w ? "they won the only meeting last season" : l ? "the " + other + " won the only meeting last season"
                                                                   : "the only meeting last season ended in a tie";
    const std::string times = m == 2 ? "twice" : "all " + number_words(m) + " times";
    if (w == m) return "they beat the " + other + " " + times + " last season";
    if (l == m) return "the " + other + " beat them " + times + " last season";
    if (w == l) return "they split " + number_words(m) + " meetings last season";
    return "they won " + number_words(w) + " of " + number_words(m) + " meetings last season";
}

std::string ago_words(int ago, bool playoff)
{
    if (playoff) return ago == 0 ? "earlier in these playoffs" : ago == 1 ? "in last season's playoffs" : "in the playoffs " + number_words(ago) + " seasons ago";
    return ago == 0 ? "earlier this season" : ago == 1 ? "last season" : number_words(ago) + " seasons ago";
}
} // namespace

void Booth::before_snap(const PlayRecord& rec)
{
    injury_updates(rec, -24); // news on the men hurt earlier, first
    // A milestone reached on the last play (#110 group 3), in the dead time before this snap.
    for (const Milestone& ms : milestones_) {
        tok_.clear();
        tok_person_.clear();
        tok_person_["milestone_player"] = {ms.team, ms.person};
        tok_["milestone_words"] = ms.words;
        tok_["pbp"] = info_.pbp_name;
        tok_["analyst"] = info_.analyst_name;
        Facts f;
        f["milestone_kind"] = ms.kind;
        f["quarter"] = rec.quarter;
        f["margin"] = score_[std::size_t(ms.team)] - score_[std::size_t(1 - ms.team)];
        say("Milestone", "story", f, -20, rec.quarter, rec.clock / 10.0);
    }
    milestones_.clear();
    const int o = rec.offense;
    if (drive_.team == o || story_drive_team_ == o) return; // not a new drive (or already looked at)
    story_drive_team_ = o;
    ++drives_[std::size_t(o)];
    // the coach's plan, as they first take the ball; not on the game's first drive, right after the open and the
    // kickoff (review 2026-12-08: three blocks at 15:00), but on that team's next one
    const bool opening = drives_[0] + drives_[1] == 1;
    if (rec.quarter <= 2 && !opening && drives_[std::size_t(o)] <= 2) coach_interview(o, rec, -28);
    const double clock = rec.clock / 10.0;
    const double at = -16; // before the set-up (-6): the dead time while the offense comes out
    if (!qb_intro_[std::size_t(o)]) {
        qb_intro_[std::size_t(o)] = true;
        if (story(kQbIntro, o, &rec, at, rec.quarter, clock)) return;
    }
    Facts f;
    base_situation(f, rec);
    if (f["hurry"] > 0 || f["two_minute"] > 0 || f["overtime"] > 0) return; // no time for stories
    if (!drive_story(rec, at)) note(rec, at); // a story, else the game's numbers
}

bool Booth::drive_story(const PlayRecord& rec, double at)
{
    const int o = rec.offense;
    const double clock = rec.clock / 10.0;
    const int d = drives_[std::size_t(o)];
    if (rec.quarter < info_.quarters) {
        // Another key player missing (a leader or a Pro Bowler; the first was told before kickoff).
        const auto& out = info_.missing[std::size_t(o)];
        const int next = missing_told_[std::size_t(o)];
        if (d >= 4 && next < 2 && next < int(out.size())) {
            const auto r = out[std::size_t(next)].facts.find("out_rank");
            ++missing_told_[std::size_t(o)];
            missing_pick_ = next;
            if (r != out[std::size_t(next)].facts.end() && r->second >= 2 && story(kMissing, o, &rec, at, rec.quarter, clock)) return true;
        }
        if (!has_season(o)) return false;
        if (!season_told_[std::size_t(o)] && d >= 2) {
            season_told_[std::size_t(o)] = true;
            if (story(kSeason, o, &rec, at, rec.quarter, clock)) {
                last_week_told_[std::size_t(o)] = true; // the record's line carries the last game (Rob 2026-12-01)
                return true;
            }
        }
        const auto last = info_.matchup.facts.find("last");
        if (!meeting_told_ && last != info_.matchup.facts.end() && last->second > 0 && d >= 3) {
            meeting_told_ = true;
            if (story(kMeeting, o, &rec, at, rec.quarter, clock)) return true;
        }
        if (!last_week_told_[std::size_t(o)] && d >= 3) {
            last_week_told_[std::size_t(o)] = true;
            if (story(kLastWeek, o, &rec, at, rec.quarter, clock)) return true;
        }
        // The league's ranks and the power rankings (#110 group 3), then the head coach (group 5).
        if (!ranks_told_[std::size_t(o)] && d >= 4) {
            ranks_told_[std::size_t(o)] = true;
            if (story(kRanks, o, &rec, at, rec.quarter, clock)) return true;
            if (story(kRanks, 1 - o, &rec, at, rec.quarter, clock)) return true; // the defense's numbers, for the defense
        }
        if (!coach_told_[std::size_t(o)] && d >= 5) {
            coach_told_[std::size_t(o)] = true;
            if (story(kCoach, o, &rec, at, rec.quarter, clock)) return true;
        }
    } else if (rec.quarter == info_.quarters && !stakes_told_ && clock <= 600) {
        const int lead = score_[0] > score_[1] ? 0 : score_[1] > score_[0] ? 1 : -1;
        if (lead >= 0 && (has_season(lead) || info_.playoff)) {
            stakes_told_ = true;
            if (story(kStakes, lead, &rec, at, rec.quarter, clock)) return true;
        }
    }
    return false;
}

void Booth::game_stats(Facts& f, const char* prefix, int t)
{
    const TeamGame& g = game_[std::size_t(t)];
    const std::string p = prefix;
    f[p + "third_att"] = g.third_att;
    f[p + "third_conv"] = g.third_conv;
    f[p + "red_trips"] = g.red_trips;
    f[p + "red_td"] = g.red_td;
    f[p + "red_fg"] = g.red_fg;
    f[p + "giveaways"] = g.giveaways;
    f[p + "pts_off_to"] = g.pts_off_to;
    f[p + "flags"] = g.flags;
    f[p + "top"] = g.top;
    f[p + "rush_yds"] = g.rush_yds;
    f[p + "pass_yds"] = g.pass_yds;
}

bool Booth::note(const PlayRecord& rec, double at)
{
    // Each team's notable numbers, best first; each told once (a level: a bigger number can be told again).
    struct Cand {
        int kind, team;
        std::string key;
    };
    std::vector<Cand> c;
    const int half = rec.quarter <= 2 ? 1 : 2;
    // the team on a scoring run just gave the ball away (review 2026-12-09, A4: "Fourteen unanswered points" one snap
    // after its fumble): the run isn't the story of this drive start
    const bool run_gave = run_team_ >= 0 && gave_away_ == run_team_ && int(rec.offense) == 1 - run_team_;
    for (int t : {int(rec.offense), 1 - int(rec.offense)}) {
        const TeamGame& g = game_[std::size_t(t)];
        const TeamGame& h = game_[std::size_t(1 - t)];
        const std::string ts = std::to_string(t);
        // (not while the other side has scored nothing: "the last seventeen points" at seventeen to nothing; review 2026-12-03)
        if (run_team_ == t && run_pts_ >= 14 && score_[std::size_t(1 - t)] > 0 && !run_gave) c.push_back({kRun, t, "run|" + std::to_string(run_id_)});
        if (g.pts_off_to >= 10) c.push_back({kTurnovers, t, "pto|" + ts + "|" + std::to_string(g.pts_off_to / 7)});
        else if (h.giveaways >= 3) c.push_back({kTurnovers, t, "give|" + ts + "|" + std::to_string(h.giveaways)});
        // the offense's numbers only for the team about to have the ball (reviews 2026-12-01: one team's red zone
        // said while the other has it)
        const bool on_ball = t == int(rec.offense);
        if (on_ball && g.red_trips >= 2 && (g.red_td == g.red_trips || g.red_td == 0)) c.push_back({kRedZone, t, "red|" + ts + "|" + std::to_string(g.red_trips)});
        if (on_ball && g.third_att >= 5 && (g.third_conv * 4 <= g.third_att || g.third_conv * 5 >= g.third_att * 3))
            c.push_back({kThird, t, "third|" + ts + "|" + std::to_string(half)});
        if (rec.quarter >= 2 && g.top - h.top >= 480) c.push_back({kPossession, t, "top|" + ts + "|" + std::to_string(half)});
        if (on_ball && g.rush_yds >= 150) c.push_back({kRushing, t, "rush|" + ts});
        else if (on_ball && rec.quarter >= 3 && g.rush_yds <= 40) c.push_back({kRushing, t, "rushlow|" + ts});
        if (g.flags >= 6) c.push_back({kFlags, t, "flags|" + ts + "|" + std::to_string(g.flags >= 9 ? 9 : 6)});
    }
    std::stable_sort(c.begin(), c.end(), [](const Cand& a, const Cand& b) {
        static const int rank[] = {0, 4, 3, 2, 7, 5, 1, 6}; // run, turnovers, red zone, third downs, possession, rushing, flags
        return rank[a.kind] < rank[b.kind];
    });
    for (const Cand& x : c) {
        if (notes_said_.count(x.key)) continue;
        notes_said_.insert(x.key);
        const int t = x.team;
        const TeamGame& g = game_[std::size_t(t)];
        tok_.clear();
        tok_person_.clear();
        Facts f;
        game_stats(f, "", t);
        f["top_other"] = game_[std::size_t(1 - t)].top;
        f["other_giveaways"] = game_[std::size_t(1 - t)].giveaways;
        f["note"] = x.kind;
        f["third_rate"] = g.third_att > 0 ? 100.0 * g.third_conv / g.third_att : 0.0;
        f["note_offense"] = rec.offense == t;
        f["note_home"] = t == 0;
        f["run_pts"] = run_team_ == t ? run_pts_ : 0;
        f["run_team_gave_it_away"] = run_gave;
        const int margin = score_[std::size_t(t)] - score_[std::size_t(1 - t)];
        f["quarter"] = rec.quarter;
        f["clock"] = rec.clock / 10.0;
        f["margin"] = margin;
        f["late_close"] = rec.quarter >= info_.quarters && std::abs(margin) <= 8;
        f["blowout"] = std::abs(margin) >= 21;
        f["playoff"] = info_.playoff;
        tok_["team"] = info_.team[std::size_t(t)];
        tok_["other"] = info_.team[std::size_t(1 - t)];
        tok_["pbp"] = info_.pbp_name;
        tok_["analyst"] = info_.analyst_name;
        tok_["third_conv"] = number_words(g.third_conv);
        tok_["third_att"] = number_words(g.third_att);
        tok_["red_trips"] = number_words(g.red_trips);
        tok_["red_td"] = number_words(g.red_td);
        tok_["red_fg"] = number_words(g.red_fg);
        tok_["pts_off_to"] = number_words(g.pts_off_to);
        tok_["giveaways"] = number_words(game_[std::size_t(1 - t)].giveaways);
        tok_["flags"] = number_words(g.flags);
        tok_["flags_nth"] = ordinal_words(g.flags);
        tok_["top_words"] = minutes_words(g.top);
        tok_["top_other_words"] = minutes_words(game_[std::size_t(1 - t)].top);
        tok_["rush_words"] = over_words(g.rush_yds);
        tok_["run_pts"] = number_words(run_team_ == t ? run_pts_ : 0);
        tok_["lead_score"] = score_words(std::max(score_[0], score_[1]), std::min(score_[0], score_[1]));
        const std::size_t before = lines_.size();
        say("Note", "note", f, at, rec.quarter, rec.clock / 10.0);
        if (lines_.size() > before) {
            if (x.kind == kTurnovers) giveaway_told_[std::size_t(1 - t)] = true; // its giveaways are a thread now
            return true;
        }
    }
    return false;
}

bool Booth::story(int kind, int t, const PlayRecord* rec, double at, int quarter, double clock)
{
    const BoothInfo::Story& me = info_.season[std::size_t(t)];
    const BoothInfo::Story& them = info_.season[std::size_t(1 - t)];
    const Facts& mf = info_.matchup.facts;
    auto get = [](const Facts& fs, const std::string& k) {
        const auto it = fs.find(k);
        return it == fs.end() ? 0.0 : it->second;
    };
    tok_.clear();
    tok_person_.clear();
    Facts f;
    for (const std::string& k : kTeamStoryFacts) {
        f["team_" + k] = get(me.facts, k);
        f["other_" + k] = get(them.facts, k);
    }
    f["team_last_margin"] = std::abs(get(me.facts, "last_pf") - get(me.facts, "last_pa"));
    f["other_last_margin"] = std::abs(get(them.facts, "last_pf") - get(them.facts, "last_pa"));
    // The matchup from this team's side.
    const bool home = t == 0;
    const bool met = get(mf, "last") > 0;
    const double hw = get(mf, "last_home_won");
    f["match_division"] = get(mf, "division");
    f["match_rival"] = get(mf, "rival");
    f["match_rivalry"] = get(mf, "rivalry");
    f["match_meetings"] = get(mf, "meetings");
    f["match_wins"] = get(mf, home ? "home_wins" : "away_wins");
    f["match_losses"] = get(mf, home ? "away_wins" : "home_wins");
    f["match_last"] = met;
    f["match_last_tied"] = met && hw == 0.5;
    f["match_last_won"] = met && hw == (home ? 1.0 : 0.0);
    f["match_last_lost"] = met && hw == (home ? 0.0 : 1.0);
    const int lh = int(get(mf, "last_home_score")), la = int(get(mf, "last_away_score"));
    f["match_last_margin"] = std::abs(lh - la);
    f["match_last_ago"] = get(mf, "last_ago");
    f["match_last_playoff"] = get(mf, "last_playoff");
    f["match_streak"] = home ? get(mf, "streak") : -get(mf, "streak");
    f["match_season_meetings"] = get(mf, "season_meetings");
    const int lsm = int(get(mf, "ls_meetings")), lsw = int(get(mf, home ? "ls_home_wins" : "ls_away_wins")),
              lsl = int(get(mf, home ? "ls_away_wins" : "ls_home_wins"));
    f["match_ls_meetings"] = lsm;
    f["match_ls_wins"] = lsw;
    f["match_ls_losses"] = lsl;
    // Who's missing: the quarterback (for the backup's introduction), or the one this story tells.
    for (int s : {0, 1})
        for (const BoothInfo::Story& x : info_.missing[std::size_t(s)])
            if (get(x.facts, "out_group") == 1) {
                f[s == t ? "team_missing_qb" : "other_missing_qb"] = 1;
                if (s == t) tok_["missing_qb"] = x.tokens.count("out_name") ? x.tokens.at("out_name") : std::string();
            }
    f["team_missing"] = double(info_.missing[std::size_t(t)].size());
    f["key_kind"] = kind == kKey ? key_kind_ : 0;
    if (kind == kMissing && missing_pick_ < int(info_.missing[std::size_t(t)].size())) {
        const BoothInfo::Story& x = info_.missing[std::size_t(t)][std::size_t(missing_pick_)];
        for (const std::string& k : kMissingFacts) f[k] = get(x.facts, k);
        f["out_nth"] = missing_pick_;
        for (const auto& [k, v] : x.tokens) tok_[k] = v;
    }
    // The situation.
    const int margin = score_[std::size_t(t)] - score_[std::size_t(1 - t)];
    f["story"] = kind;
    f["story_home"] = home;
    // 1: this team has the ball now, 0: it's on defense, 2: before kickoff (reviews 2026-12-01: a defense's numbers
    // said as its offense takes the field)
    f["story_offense"] = rec ? double(rec->offense == t) : 2.0;
    f["quarter"] = quarter;
    f["clock"] = clock;
    f["margin"] = margin;
    f["playoff"] = info_.playoff;
    f["overtime"] = quarter > info_.quarters;
    f["early"] = quarter == 1;
    f["late_close"] = quarter >= info_.quarters && std::abs(margin) <= 8;
    f["blowout"] = std::abs(margin) >= 21;
    f["two_minute"] = (quarter == 2 || quarter >= info_.quarters) && clock <= 120;
    const int yl = rec ? (rec->offense == t ? rec->yardline : 100 - rec->yardline) : 25;
    f["wp"] = win_prob(margin, game_seconds_left(quarter, clock, info_.quarters, info_.quarter_seconds), yl);
    // The words.
    tok_["team"] = info_.team[std::size_t(t)];
    tok_["other"] = info_.team[std::size_t(1 - t)];
    tok_["team_city"] = info_.city[std::size_t(t)];
    tok_["other_city"] = info_.city[std::size_t(1 - t)];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    for (const auto& [k, v] : me.tokens) tok_[k] = v;
    for (const auto& [k, v] : them.tokens) tok_["other_" + k] = v;
    // The place (the home team's stadium, the visitors' trip).
    for (const std::string& k : kPlaceFacts) f["place_" + k] = get(info_.place.facts, k);
    for (const auto& [k, v] : info_.place.tokens) tok_[k] = v;
    const int tz = int(f["place_tz_diff"]);
    tok_["tz_words"] = tz == 1 ? "one time zone" : number_words(tz) + " time zones";
    const int w = int(f["team_wins"]), l = int(f["team_losses"]), ti = int(f["team_ties"]);
    // How far apart the records are, in games (+ this team ahead): two and two against three and one is -1.
    f["rec_gap"] = (f["team_games_over"] - f["other_games_over"]) / 2.0;
    // The final word (kFinal): the result and the record it makes.
    if (kind == kFinal) {
        const int r = score_[std::size_t(t)] > score_[std::size_t(1 - t)] ? 1 : score_[std::size_t(t)] < score_[std::size_t(1 - t)] ? -1 : 0;
        f["result"] = r;
        tok_["record_after"] = record_words(w + (r > 0), l + (r < 0), ti + (r == 0));
        tok_["final_score"] = score_words(std::max(score_[0], score_[1]), std::min(score_[0], score_[1]));
    }
    tok_["record"] = record_words(w, l, ti);
    tok_["record_if_win"] = record_words(w + 1, l, ti);
    tok_["record_if_loss"] = record_words(w, l + 1, ti);
    tok_["other_record"] = record_words(int(f["other_wins"]), int(f["other_losses"]), int(f["other_ties"]));
    const int streak = int(f["team_streak"]);
    tok_["win_streak"] = number_words(std::abs(streak));
    tok_["loss_streak"] = number_words(std::abs(streak));
    const int pf = int(get(me.facts, "last_pf")), pa = int(get(me.facts, "last_pa"));
    tok_["last_score"] = score_words(std::max(pf, pa), std::min(pf, pa));
    tok_["seed_words"] = ordinal_words(int(f["team_seed"]));
    tok_["div_place"] = ordinal_words(int(f["team_div_rank"]));
    const double gb = f["team_games_back"];
    tok_["games_back"] = gb == 0.5 ? "half a game" : gb == 1 ? "a game" : number_words(int(gb)) + (gb - int(gb) > 0 ? " and a half games" : " games");
    tok_["meeting_score"] = score_words(std::max(lh, la), std::min(lh, la));
    tok_["meeting_when"] = ago_words(int(f["match_last_ago"]), f["match_last_playoff"] > 0);
    tok_["series_streak"] = number_words(int(std::abs(f["match_streak"])));
    tok_["ls_series_words"] = series_words(lsm, lsw, lsl, info_.team[std::size_t(1 - t)]);
    tok_["lead_score"] = score_words(std::max(score_[0], score_[1]), std::min(score_[0], score_[1]));
    // His quarterback (a season line from the sim's box scores, through management's background).
    tok_person_["qb"] = {t, fsim::kPersonQB};
    role_background(f, "qb", t, fsim::kPersonQB);
    tok_["qb_season_line"] = qb_line(f["qb_season_pass_yds"], f["qb_season_pass_td"], f["qb_season_int"]);
    // the line's parts, so two quarterbacks' stories needn't share one sentence (Rob 2026-12-04)
    tok_["qb_yards_words"] = season_yards_words(int(f["qb_season_pass_yds"]));
    tok_["qb_td_words"] = count_words(int(f["qb_season_pass_td"]), "touchdown", "touchdowns");
    tok_["qb_int_words"] = count_words(int(f["qb_season_int"]), "interception", "interceptions");
    tok_["qb_last_line"] = qb_line(f["qb_last_pass_yds"], f["qb_last_pass_td"], f["qb_last_int"]);
    // A quarterback near a season milestone (3,000 / 4,000 / 5,000 yards, 30 / 40 touchdown passes).
    if (f["qb_season_games"] >= 3) {
        const int yds = int(f["qb_season_pass_yds"]), td = int(f["qb_season_pass_td"]);
        for (int mark : {3000, 4000, 5000})
            if (yds < mark && mark - yds <= 250) {
                f["qb_milestone_near"] = 1;
                tok_["qb_to_go"] = amount_words(mark - yds) + " yards from " + number_words(mark / 1000) + " thousand on the season";
            }
        for (int mark : {30, 40})
            if (td < mark && mark - td <= 2) {
                f["qb_milestone_near"] = 2;
                tok_["qb_to_go"] = (mark - td == 1 ? std::string("one touchdown pass") : number_words(mark - td) + " touchdown passes") + " from " +
                                   number_words(mark) + " on the season";
            }
    }
    const std::size_t before = lines_.size();
    say("Story", "story", f, at, quarter, clock);
    return lines_.size() > before;
}

void Booth::close(const After& fin)
{

    score_ = fin.score;
    index_ = snaps_;
    cursor_ = 0;
    gap_ = 60;
    tok_.clear();
    tok_person_.clear();
    Facts f;
    f["quarter"] = fin.quarter;
    f["overtime"] = fin.quarter > info_.quarters;
    f["tied_now"] = fin.score[0] == fin.score[1];
    f["margin_abs"] = std::abs(fin.score[0] - fin.score[1]);
    f["playoff"] = info_.playoff;
    f["points_total"] = fin.score[0] + fin.score[1];
    tok_["home"] = info_.team[0];
    tok_["away"] = info_.team[1];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    if (fin.score[0] != fin.score[1]) {
        const int w = fin.score[0] > fin.score[1] ? 0 : 1;
        tok_["leader"] = info_.team[std::size_t(w)];
        tok_["trailer"] = info_.team[std::size_t(1 - w)];
        tok_["lead_score"] = score_words(fin.score[std::size_t(w)], fin.score[std::size_t(1 - w)]);
    } else {
        tok_["lead_score"] = score_words(fin.score[0], fin.score[1]);
    }
    const auto key = std::max_element(swings_.begin(), swings_.end());
    tok_["key_play"] = key == swings_.end() ? "" : key->second;
    // The game's leaders.
    auto best = [&](auto stat, const char* who, const char* line, const char* has, auto describe) {
        int bt = -1, bp = -1, bv = 0;
        for (int t = 0; t < 2; ++t)
            for (const auto& [p, tl] : tally_[std::size_t(t)])
                if (stat(tl) > bv) {
                    bv = stat(tl);
                    bt = t;
                    bp = p;
                }
        f[has] = bt >= 0;
        if (bt >= 0) {
            tok_person_[who] = {bt, bp};
            tok_[line] = describe(tally_[std::size_t(bt)][bp]);
        }
        return bt >= 0 ? &tally_[std::size_t(bt)][bp] : nullptr;
    };
    const Tally* pl = best([](const Tally& t) { return t.pass_yds; }, "pass_leader", "pass_line", "has_pass_leader",
         [](const Tally& t) { return number_words(t.comp) + " of " + number_words(t.att) + " for " + over_words(t.pass_yds); });
    const Tally* rl = best([](const Tally& t) { return t.rush_yds; }, "rush_leader", "rush_line", "has_rush_leader",
         [](const Tally& t) { return over_words(t.rush_yds) + " on " + count_words(t.rush, "carry", "carries"); });
    const Tally* cl = best([](const Tally& t) { return t.rec_yds; }, "rec_leader", "rec_line", "has_rec_leader",
         [](const Tally& t) { return count_words(t.catches, "catch", "catches") + " and " + over_words(t.rec_yds); });
    // B4: the leaders' numbers (a big day beats a routine one), the winner's turnover margin (its takeaways less its
    // giveaways; 0 in a tie), the analyst's pregame take (0 none, 1 qbs and 2 playoff: turnovers; 3 streaks, 4 gap,
    // 5 shootout, 6 defences, 7 opener)
    f["pass_leader_yds"] = pl ? pl->pass_yds : 0;
    f["rush_leader_yds"] = rl ? rl->rush_yds : 0;
    f["rec_leader_yds"] = cl ? cl->rec_yds : 0;
    f["rec_leader_catches"] = cl ? cl->catches : 0;
    if (fin.score[0] != fin.score[1]) {
        const int w = fin.score[0] > fin.score[1] ? 0 : 1;
        f["to_margin"] = game_[std::size_t(1 - w)].giveaways - game_[std::size_t(w)].giveaways;
    } else
        f["to_margin"] = 0;
    {
        static const std::pair<const char*, int> takes[] = {{"qbs", 1}, {"playoff", 2}, {"streaks", 3}, {"gap", 4},
                                                            {"shootout", 5}, {"defences", 6}, {"opener", 7}};
        f["open_take"] = 0;
        for (const auto& [name, v] : takes)
            if (open_take_ == name) f["open_take"] = v;
    }
    f["clock"] = 0;
    say("GameEnd", "segment", f, 0, fin.quarter, 0);
    if (fin.quarter == info_.quarters && fin.score[0] != fin.score[1]) timeouts_left(true);
    final_stories(fin.quarter);
    // the day's finals from elsewhere (two at most, a division rival's first)
    elsewhere(std::max(fin.quarter, info_.quarters));
    elsewhere(std::max(fin.quarter, info_.quarters));
}

// The timeouts a team took into the locker room (review 2026-12-02): at the half, the team with the ball when it ran
// out, if it scored less than a touchdown in the last two minutes and kept two or more; at the end, the loser (by one
// score) with any left.
void Booth::timeouts_left(bool game_end)
{
    if (!late_seen_) return;
    int team = -1;
    for (int t : {0, 1}) {
        const int left = to_seen_[std::size_t(t)];
        if (left < 0) continue;
        const int pts = score_[std::size_t(t)] - late_score_[std::size_t(t)];
        const int margin = score_[std::size_t(t)] - score_[std::size_t(1 - t)];
        const bool fits = game_end ? (margin < 0 && margin >= -8 && left >= 1) : (late_last_ == t && pts < 6 && left >= 2);
        if (fits && (team < 0 || left > to_seen_[std::size_t(team)])) team = t;
    }
    if (team < 0) return;
    const int left = to_seen_[std::size_t(team)];
    Facts f;
    f["tl_end"] = game_end;
    f["tl_left"] = left;
    f["tl_had_ball"] = late_ball_[std::size_t(team)];
    f["tl_points"] = score_[std::size_t(team)] - late_score_[std::size_t(team)];
    f["tl_margin"] = score_[std::size_t(team)] - score_[std::size_t(1 - team)];
    // the half ran out with the ball in field-goal range (inside the 38) and no kick (review 2026-12-03)
    f["tl_fg_range"] = !game_end && late_last_ == team && late_yl_ >= 62 && f["tl_points"] == 0;
    tok_["tl_team"] = info_.team[std::size_t(team)];
    tok_["tl_other"] = info_.team[std::size_t(1 - team)];
    tok_["tl_left_words"] = timeout_words(left);
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    say("TimeoutsLeft", "analyst", f, cursor_, game_end ? info_.quarters : 2, 0, false);
}

} // namespace fcall
