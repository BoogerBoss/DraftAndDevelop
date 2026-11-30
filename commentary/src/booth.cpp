#include "footballcall/booth.h"

#include <algorithm>
#include <cmath>
#include <limits>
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
    "late_close", "blowout", "early", "playoff", "going_for_it", "hurry", "overtime", "home_offense",
    // the play
    "kind_pass", "kind_run", "kind_scramble", "kind_sack", "thrown", "has_target", "completed", "incomplete", "intercepted",
    "sacked", "dropped", "has_breakup", "throwaway", "contested", "tipped", "pressured", "blitz", "rushers", "man", "coverage",
    "shell", "play_action", "under_center", "screen", "air_yards", "yac", "gain", "first_down", "short_of_line", "near_line",
    "td", "turnover", "fumble", "fumble_lost", "safety", "route", "has_route", "route_depth", "quick", "throw_type",
    "throw_reason", "zone", "side", "big_play", "missed", "broken", "moves", "move_won", "bounced", "stuffed", "before_contact",
    "after_contact", "read_step", "blind", "disguised", "unblocked", "picks", "busted", "stuff_cause", "pressure_source",
    "sep_catch", "caught_by_other", "foul", "foul_on_offense", "foul_accepted", "has_carrier", "has_tackler", "has_coverer",
    "out_of_bounds", "slid", "run", "sneak", "qb_keep", "excite",
    // after it
    "wp_after", "wp_swing", "wp_swing_abs", "lead_change", "lead_taken", "tied_now", "margin_after", "next_down",
    "next_distance", "possession_change", "points", "angle_top", "rep_kind", "form_kind", "timeouts_off", "timeouts_def", "roster_kind", "roster_via", "roster_status"};
const std::vector<std::string> kSnapTokens = {
    "off", "def", "off_city", "def_city", "qb", "carrier", "catcher", "target", "tackler", "sacker", "interceptor", "breaker",
    "coverer", "misser", "gain", "hedge", "air", "route", "zone", "side", "spot", "spot_end", "down_distance",
    "next_down_distance", "play", "coverage", "move", "lead_score", "leader", "trailer", "clock", "quarter", "pbp", "analyst",
    "foul_words", "flagged",
    // angles
    "star", "star_line", "hot_streak", "cold_streak", "drive_plays", "drive_yards", "drive_time", "sacks_count", "season_line",
    "timeouts_off_words", "timeouts_def_words", "roster_old_team", "roster_injury", "roster_pick"};
const std::vector<TokenNeed> kSnapNeeds = {
    {"carrier", "has_carrier", 1, 1},     {"catcher", "completed", 1, 1},      {"target", "has_target", 1, 1},
    {"tackler", "has_tackler", 1, 1},     {"sacker", "sacked", 1, 1},          {"interceptor", "intercepted", 1, 1},
    {"breaker", "has_breakup", 1, 1},     {"coverer", "has_coverer", 1, 1},    {"misser", "missed", 1, kAny},
    {"air", "has_target", 1, 1},          {"route", "has_route", 1, 1},        {"zone", "has_target", 1, 1},
    {"hedge", "near_line", 1, 1},         {"move", "moves", 1, kAny},             {"leader", "tied_now", 0, 0},
    {"trailer", "tied_now", 0, 0},        {"foul_words", "foul", 1, kAny},       {"flagged", "foul", 1, kAny},
    {"star", "angle_big_day", 1, kAny},     {"star_line", "angle_big_day", 1, kAny}, {"hot_streak", "angle_qb_hot", 1, kAny},
    {"cold_streak", "angle_qb_cold", 1, kAny}, {"drive_plays", "angle_drive", 1, kAny}, {"drive_yards", "angle_drive", 1, kAny},
    {"drive_time", "angle_drive", 1, kAny}, {"sacks_count", "angle_sacks_allowed", 1, kAny}, {"season_line", "angle_season_form", 1, kAny},
    {"roster_old_team", "angle_roster", 1, kAny}, {"roster_injury", "angle_roster", 1, kAny}, {"roster_pick", "angle_roster", 1, kAny}};

const std::vector<std::string> kKickFacts = {
    "quarter", "clock", "margin", "wp", "two_minute", "late_close", "blowout", "early", "playoff", "overtime", "kick_result",
    "touchback", "fair_catch", "returned", "return_td", "kick_out", "downed", "muffed", "blocked", "made", "short",
    "kick_distance", "net", "inside20", "return_yards", "big_return", "first_down", "td", "turnover", "points", "tied_now",
    "lead_change", "lead_taken", "foul", "foul_on_offense", "angle_top", "kind_kickoff", "kind_punt", "kind_fg", "kind_xp",
    "kind_two", "kind_onside", "kicker_game_fg_att", "kicker_game_fg_made", "kicker_known", "kicker_season_fg_att",
    "kicker_season_fg_made", "kicker_season_fg_long", "kicker_season_fg50_att", "kicker_season_fg50_made", "kicker_beyond_long"};
const std::vector<std::string> kKickTokens = {
    "kicking", "receiving", "kicker", "returner", "distance", "ret", "spot_next", "next_down_distance", "lead_score", "leader",
    "trailer", "foul_words", "flagged", "pbp", "analyst", "drive_plays", "drive_yards", "drive_time", "kicker_game",
    "kicker_season_fg", "kicker_season_long", "kicker_fifty"};
const std::vector<TokenNeed> kKickNeeds = {{"returner", "returned", 1, 1},     {"ret", "returned", 1, 1},
                                           {"leader", "tied_now", 0, 0},       {"trailer", "tied_now", 0, 0},
                                           {"foul_words", "foul", 1, kAny},      {"flagged", "foul", 1, kAny},
                                           {"drive_plays", "angle_drive", 1, kAny}, {"drive_yards", "angle_drive", 1, kAny},
                                           {"drive_time", "angle_drive", 1, kAny},
                                           {"kicker_game", "kicker_game_fg_att", 1, kAny},
                                           {"kicker_season_fg", "kicker_season_fg_att", 1, kAny},
                                           {"kicker_season_long", "kicker_season_fg_long", 1, kAny},
                                           {"kicker_fifty", "kicker_season_fg50_att", 1, kAny}};

const std::vector<std::string> kSegmentFacts = {"quarter", "tied_now", "margin_abs", "playoff", "overtime", "has_pass_leader",
                                                "has_rush_leader", "has_rec_leader", "late_close", "blowout", "points_total",
                                                // the teams' numbers (SegmentStats): home_ and away_ each
                                                "home_yards", "away_yards", "yards_diff", "home_third_att", "home_third_conv",
                                                "away_third_att", "away_third_conv", "home_giveaways", "away_giveaways",
                                                "home_top", "away_top", "top_diff", "home_rush_yds", "away_rush_yds", "home_flags",
                                                "away_flags", "home_leads"};
const std::vector<std::string> kSegmentTokens = {"home", "away", "home_city", "away_city", "pbp", "analyst", "leader", "trailer",
                                                 "lead_score", "quarter", "pass_leader", "pass_line", "rush_leader", "rush_line",
                                                 "rec_leader", "rec_line", "key_play", "home_yards_words", "away_yards_words",
                                                 "home_third", "away_third", "top_team", "top_words", "more_yards", "fewer_yards",
                                                 "more_yards_words", "fewer_yards_words"};
const std::vector<TokenNeed> kSegmentNeeds = {{"leader", "tied_now", 0, 0},          {"trailer", "tied_now", 0, 0},
                                              {"pass_leader", "has_pass_leader", 1, 1}, {"pass_line", "has_pass_leader", 1, 1},
                                              {"rush_leader", "has_rush_leader", 1, 1}, {"rush_line", "has_rush_leader", 1, 1},
                                              {"rec_leader", "has_rec_leader", 1, 1},   {"rec_line", "has_rec_leader", 1, 1},
                                              {"home_yards_words", "home_yards", 20, kAny}, {"away_yards_words", "away_yards", 20, kAny},
                                              {"home_third", "home_third_att", 1, kAny},  {"away_third", "away_third_att", 1, kAny},
                                              {"top_team", "top_diff", 120, kAny},        {"top_words", "top_diff", 120, kAny},
                                              {"more_yards", "yards_diff", 1, kAny},      {"fewer_yards", "yards_diff", 1, kAny},
                                              {"more_yards_words", "yards_diff", 1, kAny}, {"fewer_yards_words", "yards_diff", 1, kAny}};

// The game's numbers (#110 group 1): event Note at a quiet drive start, for one team (note_).
const std::vector<std::string> kNoteFacts = {"note", "note_offense", "note_home", "quarter", "clock", "margin", "late_close", "blowout",
                                             "playoff", "third_att", "third_conv", "red_trips", "red_td", "red_fg", "giveaways",
                                             "pts_off_to", "flags", "top", "top_other", "rush_yds", "pass_yds", "run_pts",
                                             "other_giveaways", "third_rate"};
const std::vector<std::string> kNoteTokens = {"team", "other", "pbp", "analyst", "third_conv", "third_att", "red_trips", "red_td",
                                              "red_fg", "pts_off_to", "flags", "flags_nth", "top_words", "top_other_words",
                                              "rush_words", "run_pts", "lead_score", "giveaways"};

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
std::string over_words(int yards)
{
    if (yards >= 300) return "over " + number_words(yards / 100 * 100) + " yards";
    if (yards >= 200) return "over two hundred yards";
    if (yards >= 150) return "over a hundred and fifty yards";
    if (yards >= 100) return "over a hundred yards";
    return spot_distance(yards).text + " yards";
}
} // namespace

// Each storyline's team and the other team: {lead_change_team}, {lead_change_other} ... (each needs its own angle).
const std::vector<std::string> kAngleNames = {"lead_change", "tied", "comeback", "big_swing", "big_day", "qb_hot", "qb_cold", "drops",
                                              "stuffed", "sacks_allowed", "drive", "turnover_points", "three_out", "rookie_first",
                                              "revenge", "contract_year", "reputation", "background", "season_form", "roster"};
// A person's background (BoothInfo::background), per role on the snap: carrier_rookie, catcher_college ...
const std::vector<std::string> kRoles = {"qb", "carrier", "catcher", "target", "tackler", "sacker", "interceptor"};
const std::vector<std::string> kBgFacts = {"rookie", "years_pro", "draft_round", "pro_bowls", "contract_year", "revenge", "career_td",
                                           "career_pass_td", "rep_deep_thrower", "rep_scrambler", "rep_ball_hawk", "known",
                                           // his season so far and last season (#110 C3 stories; the sim's box scores)
                                           "season_games", "season_att", "season_comp", "season_pass_yds", "season_pass_td", "season_int",
                                           "season_rush", "season_rush_yds", "season_rush_td", "season_rec", "season_rec_yds",
                                           "season_rec_td", "season_sacks", "season_picks", "season_tackles", "last_games",
                                           "last_pass_yds", "last_pass_td", "last_int", "last_rush_yds", "last_rec", "last_rec_yds",
                                           "last_sacks", "season_fg_att", "season_fg_made", "season_fg_long", "season_fg50_att",
                                           "season_fg50_made",
                                           // roster firsts and the injury report (#110 group 2)
                                           "inj_status", "new_team", "debut", "first_start", "draft_pick", "draft_ago", "new_deal"};
const std::vector<std::string> kBgTokens = {"college", "hometown", "draft_words", "inj_injury", "old_team", "pick_words"};
// A missing player (BoothInfo::missing), told as a story (kMissing).
const std::vector<std::string> kMissingFacts = {"out_rank", "out_group", "out_leader", "out_pro_bowl", "out_timeline", "out_weeks", "out_nth"};
const std::vector<std::string> kMissingTokens = {"out_name", "out_last", "out_pos", "out_role", "out_injury", "out_timeline_words"};
// Stories (#110 C3 stories): a team's season, the matchup, a quarterback's season.
const std::vector<std::string> kTeamStoryFacts = {"wins", "losses", "ties", "games", "streak", "last_result", "last_margin", "last_home",
                                                  "div_rank", "games_back", "seed", "week", "last_season_wins",
                                                  "last_season_playoff", "champion"};
const std::vector<std::string> kMatchFacts = {"division", "rival", "rivalry", "meetings", "wins", "losses", "last", "last_won",
                                              "last_lost", "last_tied", "last_margin", "last_ago", "last_playoff", "streak"};
EventDef story_event(const std::string& name)
{
    EventDef e{name,
               {"story", "story_home", "quarter", "clock", "margin", "wp", "late_close", "blowout", "playoff", "overtime", "two_minute", "early"},
               {"team", "other", "team_city", "other_city", "record", "other_record", "record_if_win", "record_if_loss", "win_streak",
                "loss_streak", "last_opponent", "last_score", "seed_words", "div_place", "games_back", "meeting_score", "meeting_when",
                "series_streak", "qb", "qb_season_line", "qb_last_line", "lead_score", "pbp", "analyst", "missing_qb"},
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
                {"qb_last_line", "qb_last_games", 1, kAny},
                {"missing_qb", "team_missing_qb", 1, kAny}}};
    for (const std::string& k : kMissingFacts) e.facts.push_back(k);
    for (const std::string& k : kMissingTokens) {
        e.tokens.push_back(k);
        e.needs.push_back({k, "story", 8, 8}); // (a missing-player story)
    }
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
    for (const char* e : {"PreSnap", "PlayCall", "Result", "Analyst", "Angle", "Flag", "Follow"}) rules.declare(with_angle_teams({e, kSnapFacts, kSnapTokens, kSnapNeeds}));
    for (const char* e : {"Kickoff", "Onside", "Punt", "FieldGoal", "ExtraPoint", "TwoPoint", "Fake", "Kneel", "Penalty", "KickFollow"})
        rules.declare(with_angle_teams({e, kKickFacts, kKickTokens, kKickNeeds}));
    for (const char* e : {"GameOpen", "QuarterEnd", "Halftime", "TwoMinute", "GameEnd", "SegmentFollow"})
        rules.declare({e, kSegmentFacts, kSegmentTokens, kSegmentNeeds});
    for (const char* e : {"Note", "NoteFollow"}) rules.declare({e, kNoteFacts, kNoteTokens, {}});
    rules.declare(with_angle_teams({"ClockNote", kSnapFacts, kSnapTokens, kSnapNeeds}));
    rules.declare(with_angle_teams({"KickSetup", kKickFacts, kKickTokens, kKickNeeds}));
    rules.declare({"SegmentStats", kSegmentFacts, kSegmentTokens, kSegmentNeeds});
    for (const char* e : {"Story", "StoryFollow"}) {
        EventDef d = story_event(e);
        for (const std::string& f : kBgFacts) d.facts.push_back("qb_" + f);
        for (const std::string& t : kBgTokens) {
            d.tokens.push_back("qb_" + t);
            d.needs.push_back({"qb_" + t, "qb_known", 1, 1});
        }
        rules.declare(d);
    }
    rules.declare_global_facts({"said_*", "mem_*", "angle_*"});
}

Booth::Booth(const RuleSet& rules, BoothInfo info)
    : rules_(rules), info_(std::move(info)), rng_(info_.seed * 0x9E3779B97F4A7C15ULL + 0xB0074, 0xb007ULL)
{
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

std::string Booth::person(int team, int p, bool full)
{
    const std::string name = full ? (info_.full_name ? info_.full_name(team, p) : std::string())
                                  : (info_.last_name ? info_.last_name(team, p) : std::string());
    return name.empty() ? position_name(p) : name;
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

std::string Booth::token(const std::string& name)
{
    const auto pit = tok_person_.find(name);
    if (pit != tok_person_.end()) {
        const auto key = pit->second;
        const bool first = mentioned_.insert(key).second; // full name on first mention, surname after
        return person(key.first, key.second, first);
    }
    const auto it = tok_.find(name);
    if (it == tok_.end()) return "";
    // Spotted numbers are checked against the truth (tests).
    if (name == "gain" || name == "hedge" || name == "air" || name == "ret") {
        const std::string truth_key = "truth_" + name;
        const auto t = tok_.find(truth_key);
        if (t != tok_.end()) {
            const double v = std::stod(t->second);
            spotted_.push_back({v, name == "hedge" ? hedge_gain(v) : name == "gain" ? spot_gain(v) : spot_distance(v)});
        }
    }
    return it->second;
}

void Booth::say(const std::string& event, const std::string& slot, Facts facts, double at, int quarter, double clock, bool follow)
{
    mem_.add_to(facts, index_);
    const Pick p = choose(rules_, event, facts, mem_, rng_, index_, [&](const std::string& t) { return token(t); });
    if (!p) return;
    Line l;
    l.snap = index_;
    l.quarter = quarter;
    l.clock = clock;
    l.speaker = p.rule->speaker;
    l.slot = p.rule->slot.empty() ? slot : p.rule->slot;
    l.text = p.text;
    l.at = at;
    l.seconds = words_in(p.text) / kWordsPerSecond;
    l.rule = p.rule->id;
    l.score = p.score;
    std::ostringstream why;
    for (const Condition& c : p.rule->when) {
        const auto it = facts.find(c.key);
        why << c.key << "=" << (it == facts.end() ? 0.0 : it->second) << " ";
    }
    l.why = why.str();
    lines_.push_back(l);
    cursor_ = at + l.seconds + 0.5;
    // Angles said rest (an angle rule's topic is "angle:<name>").
    if (p.rule->response.topic.rfind("angle:", 0) == 0) {
        const std::string a = p.rule->response.topic.substr(6);
        for (Angle& g : angles_)
            if (g.name == a) g.priority = 0;
    }
    if (follow && !p.rule->response.then.empty() && cursor_ + kLongLine <= gap_ - kSpace)
        say(p.rule->response.then, "follow", facts, cursor_, quarter, clock, false);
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
    f["overtime"] = rec.quarter > info_.quarters;
    f["playoff"] = info_.playoff;
    f["home_offense"] = rec.offense == 0;
    f["timeouts_off"] = rec.timeouts_off;
    f["timeouts_def"] = rec.timeouts_def;
    f["hurry"] = (rec.quarter == 2 && clock <= 120) || (rec.quarter >= 4 && clock <= 300 && margin <= 0);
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
    cursor_ = -60;
    gap_ = 60;
    tok_.clear();
    tok_person_.clear();
    tok_["home"] = info_.team[0];
    tok_["away"] = info_.team[1];
    tok_["home_city"] = info_.city[0];
    tok_["away_city"] = info_.city[1];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    Facts f;
    f["playoff"] = info_.playoff;
    f["quarter"] = 1;
    f["tied_now"] = 1;
    say("GameOpen", "segment", f, -60, 1, info_.quarter_seconds);
    // The matchup before kickoff (a rivalry, a division game, the last meeting).
    // With nothing between them, the two teams' records.
    if (!info_.matchup.facts.empty() && !story(kMatchup, 0, nullptr, cursor_, 1, info_.quarter_seconds) && has_season(0))
        story(kPreview, 0, nullptr, cursor_, 1, info_.quarter_seconds);
    // Who's missing today (the injury report): each team's most notable absence.
    for (int t : {0, 1})
        if (!info_.missing[std::size_t(t)].empty()) {
            missing_pick_ = missing_told_[std::size_t(t)]++;
            story(kMissing, t, nullptr, cursor_, 1, info_.quarter_seconds);
        }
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
            if (bt >= 0) {
                tok_person_[who] = {bt, bp};
                tok_[line] = describe(tally_[std::size_t(bt)][bp]);
            }
        };
        best([](const Tally& t) { return t.pass_yds; }, "pass_leader", "pass_line", "has_pass_leader",
             [](const Tally& t) { return number_words(t.comp) + " of " + number_words(t.att) + " for " + over_words(t.pass_yds); });
        best([](const Tally& t) { return t.rush_yds; }, "rush_leader", "rush_line", "has_rush_leader",
             [](const Tally& t) { return over_words(t.rush_yds) + " on " + number_words(t.rush) + " carries"; });
        best([](const Tally& t) { return t.rec_yds; }, "rec_leader", "rec_line", "has_rec_leader",
             [](const Tally& t) { return number_words(t.catches) + " catches and " + over_words(t.rec_yds); });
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
        f["overtime"] = last_quarter_ >= info_.quarters;
        leaders(f);
        tok_["quarter"] = ordinal_words(last_quarter_);
        say(last_quarter_ == 2 ? "Halftime" : "QuarterEnd", "segment", f, -40, last_quarter_, 0);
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
        }
        last_quarter_ = rec.quarter;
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
            f["late_close"] = rec.quarter >= 4 && std::abs(score_[0] - score_[1]) <= 8;
            leaders(f);
            tok_["quarter"] = ordinal_words(rec.quarter);
            say("TwoMinute", "segment", f, -30, rec.quarter, 120);
        }
    }
    last_clock_ = rec.clock / 10.0;
}

void Booth::presnap(const fsim::GameState& s)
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
    segments_before(rec); // a quarter's end or the two-minute warning comes first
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
    gap_ = f["hurry"] > 0 ? 22 : 38;
    say("PreSnap", "set-up", f, -6, rec.quarter, rec.clock / 10.0);
    if (f["two_minute"] > 0 || f["hurry"] > 0) say("ClockNote", "clock", f, cursor_, rec.quarter, rec.clock / 10.0, false);
    presnap_said_ = true;
}

void Booth::record(const PlayRecord& rec, const After& after, const SnapDetail* detail)
{
    segments_before(rec);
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
    score_ = after.score;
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
    f["possession_change"] = after.offense != o;
    f["points"] = points;
    int excite = 1;
    if (gain >= 10 || rec.first_down || sack) excite = 2;
    if (rec.touchdown || rec.turnover || f["big_play"] > 0 || f["wp_swing_abs"] >= 0.15) excite = 3;
    if ((rec.touchdown || rec.turnover) && (f["late_close"] > 0 || f["wp_swing_abs"] >= 0.25)) excite = 4;
    f["excite"] = excite;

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
    if (rec.sacker >= 0) tok_person_["sacker"] = {df, rec.sacker};
    if (rec.interceptor >= 0) tok_person_["interceptor"] = {df, rec.interceptor};
    if (rec.breakup >= 0) tok_person_["breaker"] = {df, rec.breakup};
    if (rec.covered_by >= 0) tok_person_["coverer"] = {df, rec.covered_by};
    if (rec.missed_by[0] >= 0) tok_person_["misser"] = {df, rec.missed_by[0]};
    tok_["gain"] = spot_gain(gain).text;
    tok_["truth_gain"] = std::to_string(gain);
    tok_["hedge"] = hedge_gain(gain).text;
    tok_["truth_hedge"] = std::to_string(gain);
    tok_["air"] = spot_distance(rec.air_yards / 10.0).text;
    tok_["truth_air"] = std::to_string(rec.air_yards / 10.0);
    tok_["route"] = has_route ? route_words(rec.route) : "";
    tok_["zone"] = zone_words(catch_y);
    tok_["side"] = side_words(catch_y);
    tok_["spot"] = spot_words(rec.yardline, off, def);
    const int end_yl = std::clamp(int(rec.yardline) + static_cast<int>(std::lround(gain)), 1, 99);
    tok_["spot_end"] = spot_words(end_yl, off, def);
    tok_["down_distance"] = down_distance_words(rec.down, rec.distance, rec.yardline);
    tok_["next_down_distance"] = down_distance_words(after.down, after.distance, after.yardline);
    tok_["play"] = d ? d->play_name : "";
    tok_["coverage"] = coverage_words(rec.coverage);
    tok_["move"] = moves > 0 ? move_words(rec.moves[0]) : "";
    tok_["clock"] = clock_words(clock);
    tok_["quarter"] = ordinal_words(rec.quarter);
    if (rec.foul) {
        tok_["foul_words"] = foul_words(rec.foul);
        tok_["flagged"] = info_.team[std::size_t(rec.foul_team == 1 ? 1 : 0)];
    }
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

    // The game's memory and this play's angles.
    update_angles(rec, after, f);
    add_angles(f);

    // The snap, in a broadcast's order.
    gap_ = f["hurry"] > 0 ? 22 : 38;
    wp_samples_.push_back({f["wp"], o});
    double play_end = 5;
    if (d && d->events && !d->events->empty()) play_end = (d->events->back().tick - d->events->front().tick) / 60.0 + 0.3;
    tok_["timeouts_off_words"] = timeout_words(rec.timeouts_off);
    tok_["timeouts_def_words"] = timeout_words(rec.timeouts_def);
    if (!presnap_said_) {
        say("PreSnap", "set-up", f, -6, rec.quarter, clock);
        if (f["two_minute"] > 0 || f["hurry"] > 0) say("ClockNote", "clock", f, cursor_, rec.quarter, clock, false);
    }
    presnap_said_ = false;
    say("PlayCall", "live", f, 0.3, rec.quarter, clock);
    const bool big = rec.touchdown || rec.turnover || rec.safety;
    if (rec.foul) say("Flag", "flag", f, play_end + 0.7, rec.quarter, clock); // the flag before the result it changes
    say("Result", "result", f, std::max(cursor_, play_end + (big ? 4.0 : 0.7)), rec.quarter, clock); // a score or a turnover: the crowd first
    if (cursor_ + kLongLine <= gap_ - kSpace) say("Analyst", "analyst", f, cursor_, rec.quarter, clock);
    if (f["angle_top"] > 0 && cursor_ + kLongLine <= gap_ - kSpace) {
        Facts g = f;
        add_angles(g); // (an angle the analyst just used is spent)
        say("Angle", "angle", g, cursor_, rec.quarter, clock);
    }
    last_wp_ = wp_after;
}

void Booth::update_angles(const PlayRecord& rec, const After& after, const Facts& f)
{
    angles_.clear();
    const int o = rec.offense, df = 1 - o;
    const double gain = f.at("gain");
    // Drives.
    if (drive_.team != o) {
        drive_ = {o, 0, rec.yardline, rec.quarter, rec.clock / 10.0, turnover_pending_};
        turnover_pending_ = false;
    }
    ++drive_.plays;
    // The team's numbers (#110 group 1).
    {
        TeamGame& tg = game_[std::size_t(o)];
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
            if (rec.turnover) ++tg.giveaways;
            const int g = static_cast<int>(std::lround(gain));
            if ((rec.kind == PlayKind::Pass && rec.completed) || rec.kind == PlayKind::Sack) tg.pass_yds += g;
            if (rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble) tg.rush_yds += g;
        }
        if (rec.foul && rec.foul_accepted) ++game_[std::size_t(rec.foul_team == 1 ? 1 : 0)].flags;
    }
    // Tallies (a play wiped out by an accepted flag doesn't count).
    if (rec.counted) {
        if (rec.kind == PlayKind::Pass) {
            Tally& q = tally(o, fsim::kPersonQB);
            const int before = q.pass_yds;
            ++q.att;
            if (rec.completed) {
                ++q.comp;
                q.pass_yds += static_cast<int>(std::lround(gain));
                q.pass_td += rec.touchdown;
                Tally& c = tally(o, rec.target);
                const int rb = c.rec_yds;
                ++c.catches;
                c.rec_yds += static_cast<int>(std::lround(gain));
                c.rec_td += rec.touchdown;
                if (rb < 100 && c.rec_yds >= 100)
                    angles_.push_back({"big_day", 6, o, rec.target, {{"star_line", number_words(c.catches) + " catches and " + over_words(c.rec_yds)}}, {{"angle_big_day", 6}}});
            }
            if (rec.interceptor >= 0) {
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
                                   {{"star_line", number_words(q.comp) + " of " + number_words(q.att) + " for " + over_words(q.pass_yds)}}, {{"angle_big_day", 6}}});
            // The quarterback's streaks.
            if (qb_team_ != o) qb_streak_ = qb_cold_ = 0;
            qb_team_ = o;
            if (rec.completed) {
                ++qb_streak_;
                qb_cold_ = 0;
                if (qb_streak_ == 5 || qb_streak_ == 8 || qb_streak_ == 12)
                    angles_.push_back({"qb_hot", 5, o, fsim::kPersonQB, {{"hot_streak", number_words(qb_streak_)}}, {{"angle_qb_hot", 5}}});
            } else if (!rec.throwaway) {
                ++qb_cold_;
                qb_streak_ = 0;
                if (qb_cold_ == 3 || qb_cold_ == 5)
                    angles_.push_back({"qb_cold", 5, o, fsim::kPersonQB, {{"cold_streak", number_words(qb_cold_)}}, {{"angle_qb_cold", 5}}});
            }
        } else if (rec.kind == PlayKind::Run || rec.kind == PlayKind::Scramble) {
            Tally& c = tally(o, rec.carrier >= 0 ? rec.carrier : fsim::kPersonQB);
            const int before = c.rush_yds;
            ++c.rush;
            c.rush_yds += static_cast<int>(std::lround(gain));
            c.rush_td += rec.touchdown;
            if (before < 100 && c.rush_yds >= 100)
                angles_.push_back({"big_day", 6, o, rec.carrier, {{"star_line", over_words(c.rush_yds) + " on " + number_words(c.rush) + " carries"}}, {{"angle_big_day", 6}}});
            if (rec.kind == PlayKind::Run && gain <= 0 && rec.carrier == fsim::kPersonReceiver + 4 && ++c.stuffed == 3)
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
        if (f.at("lead_taken") > 0) angles_.push_back({"lead_change", 7, o, -1, {}, {{"angle_lead_change", 7}}});
        if (f.at("tied_now") > 0) angles_.push_back({"tied", 7, o, -1, {}, {{"angle_tied", 7}}});
        if (min_wp_[std::size_t(o)] < 0.15 && f.at("margin_after") > 0 && !comeback_[std::size_t(o)])
            angles_.push_back({"comeback", 9, o, -1, {}, {{"angle_comeback", 9}}});
        if (rec.touchdown && (drive_.plays >= 10 || 100 - drive_.start_yl >= 75)) {
            const double secs = (drive_.start_q == rec.quarter ? drive_.start_clock - after.clock : drive_.start_clock + (info_.quarter_seconds - after.clock));
            angles_.push_back({"drive", 5, o, -1,
                               {{"drive_plays", number_words(drive_.plays)}, {"drive_yards", spot_distance(100 - drive_.start_yl).text}, {"drive_time", clock_span(std::max(0.0, secs))}},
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
                if (rep > 0 && !rep_said_.count(who)) {
                    angles_.push_back({"reputation", 4, pt, pp, {}, {{"angle_reputation", 4}, {"rep_kind", double(rep)}}});
                    rep_said_.insert(who);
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
                    if (!line.empty()) {
                        angles_.push_back({"background", 2, pt, pp, {{"background_line", line}}, {{"angle_background", 2}}});
                        introduced_.insert(who);
                        mark(pt, pp, "background");
                    }
                }
            }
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
                if (kind > 0)
                    angles_.push_back({"season_form", 3, ft, fp, {{"season_line", line}}, {{"angle_season_form", 3}, {"form_kind", double(kind)}}});
            }
        }
        // Roster firsts and the injury report (#110 group 2), once a game, at the same moment: his first game, first
        // start, first game for a new team, playing through an injury, a new contract, a high draft pick. Season memory
        // keeps the ones that would repeat every week (a new deal, the draft) to once a season.
        if (fp >= 0 && fp != fsim::kPersonQB && roster_said_.insert({ft, fp}).second) {
            const Background& b = background(ft, fp);
            auto bf = [&](const char* k) {
                const auto it = b.facts.find(k);
                return it == b.facts.end() ? 0.0 : it->second;
            };
            auto tk = [&](const char* k) {
                const auto it = b.tokens.find(k);
                return it == b.tokens.end() ? std::string() : it->second;
            };
            auto said = [&](const char* topic) { return info_.said_this_season && info_.said_this_season(ft, fp, topic); };
            int kind = 0;
            const char* topic = nullptr;
            if (bf("known") > 0) {
                if (bf("debut") > 0) kind = 1, topic = "debut";
                else if (bf("first_start") > 0) kind = 2, topic = "first_start";
                else if (bf("new_team") > 0 && !said("new_team")) kind = 3, topic = "new_team";
                else if (bf("inj_status") > 0) kind = 4;
                else if (bf("new_deal") > 0 && !said("new_deal")) kind = 5, topic = "new_deal";
                else if (bf("draft_pick") > 0 && !said("draft_pick")) kind = 6, topic = "draft_pick";
            }
            if (kind > 0) {
                angles_.push_back({"roster", 4, ft, fp, {{"roster_old_team", tk("old_team")}, {"roster_injury", tk("inj_injury")}, {"roster_pick", tk("pick_words")}},
                                   {{"angle_roster", 4}, {"roster_kind", double(kind)}, {"roster_via", bf("new_team")}, {"roster_status", bf("inj_status")}}});
                if (topic && info_.mark_said) info_.mark_said(ft, fp, topic);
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
    if (rec.turnover) turnover_pending_ = true;
    if (f.at("wp_swing_abs") >= 0.1) {
        std::ostringstream os;
        os << "Q" << int(rec.quarter) << " " << info_.team[std::size_t(o)] << " " << (rec.touchdown ? "touchdown" : rec.turnover ? "turnover" : "big play");
        swings_.push_back({f.at("wp_swing_abs"), os.str()});
    }
}

void Booth::kick_play(const PlayRecord& rec, const After& after)
{
    const int k = rec.offense, rv = 1 - k;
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
    f["net"] = rec.kick_net;
    f["inside20"] = rec.inside20;
    f["return_yards"] = rec.return_yards;
    f["big_return"] = rec.return_yards >= 30;
    f["first_down"] = rec.first_down;
    f["td"] = rec.touchdown;
    f["turnover"] = rec.turnover;
    const int points = after.score[std::size_t(k)] - int(rec.score_off);
    f["points"] = points;
    const int margin_after = after.score[std::size_t(k)] - after.score[std::size_t(rv)];
    const int margin = int(rec.score_off) - int(rec.score_def);
    f["tied_now"] = margin_after == 0;
    f["lead_change"] = margin != 0 && margin_after != 0 && (margin > 0) != (margin_after > 0);
    f["lead_taken"] = margin == 0 && margin_after != 0;
    f["foul"] = rec.foul;
    f["foul_on_offense"] = rec.foul && rec.foul_team == rec.offense;
    tok_["kicking"] = info_.team[std::size_t(k)];
    tok_["receiving"] = info_.team[std::size_t(rv)];
    tok_["pbp"] = info_.pbp_name;
    tok_["analyst"] = info_.analyst_name;
    if (rec.kicker >= 0) tok_person_["kicker"] = {k, rec.kicker};
    else tok_person_["kicker"] = {k, rec.kind == PlayKind::Punt ? fsim::kPunterPerson : fsim::kKickerPerson};
    if (rec.returner >= 0) tok_person_["returner"] = {rv, rec.returner};
    tok_["distance"] = number_words(rec.kick_distance);
    tok_["ret"] = spot_distance(rec.return_yards).text;
    tok_["truth_ret"] = std::to_string(rec.return_yards);
    tok_["spot_next"] = spot_words(after.yardline, info_.team[std::size_t(after.offense)], info_.team[std::size_t(1 - after.offense)]);
    tok_["next_down_distance"] = down_distance_words(after.down, after.distance, after.yardline);
    if (rec.foul) {
        tok_["foul_words"] = foul_words(rec.foul);
        tok_["flagged"] = info_.team[std::size_t(rec.foul_team == 1 ? 1 : 0)];
    }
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
    if (rec.kind == PlayKind::FieldGoal && rec.made && drive_.team == k && (drive_.plays >= 10 || rec.yardline - drive_.start_yl >= 50)) {
        const double secs = drive_.start_q == rec.quarter ? drive_.start_clock - clock : drive_.start_clock + (info_.quarter_seconds - clock);
        angles_.push_back({"drive", 5, k, -1,
                           {{"drive_plays", number_words(drive_.plays)}, {"drive_yards", spot_distance(std::max(1, rec.yardline - drive_.start_yl)).text}, {"drive_time", clock_span(std::max(0.0, secs))}},
                           {{"angle_drive", 5}}});
    }
    if (rec.kind == PlayKind::Punt) {
        const bool three_out = drive_.team == k && drive_.plays <= 3;
        three_outs_[std::size_t(k)] = three_out ? three_outs_[std::size_t(k)] + 1 : 0;
        if (three_outs_[std::size_t(k)] >= 2) angles_.push_back({"three_out", 4, k, -1, {}, {{"angle_three_out", 4}}});
    }
    for (const Angle& a : angles_) {
        tok_[a.name + "_team"] = info_.team[std::size_t(a.team)];
        tok_[a.name + "_other"] = info_.team[std::size_t(1 - a.team)];
        for (const auto& [key, v] : a.tokens) tok_[key] = v;
    }
    add_angles(f);
    if (rec.kind == PlayKind::Kickoff || rec.kind == PlayKind::Onside) drive_.team = -1; // the next snap starts a drive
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
    if (rec.kind == PlayKind::FieldGoal) {
        // The kicker's numbers before the try (this game, and his season from management).
        TeamGame& tg = game_[std::size_t(k)];
        Facts g = f;
        g["kicker_game_fg_att"] = tg.fg_att;
        g["kicker_game_fg_made"] = tg.fg_made;
        role_background(g, "kicker", k, fsim::kKickerPerson);
        g["kicker_beyond_long"] = g["kicker_season_fg_long"] > 0 && rec.kick_distance > g["kicker_season_fg_long"];
        tok_["kicker_game"] = number_words(tg.fg_made) + " for " + number_words(tg.fg_att);
        tok_["kicker_season_fg"] = number_words(int(g["kicker_season_fg_made"])) + " of " + number_words(int(g["kicker_season_fg_att"]));
        tok_["kicker_season_long"] = number_words(int(g["kicker_season_fg_long"]));
        tok_["kicker_fifty"] = number_words(int(g["kicker_season_fg50_made"])) + " of " + number_words(int(g["kicker_season_fg50_att"]));
        say("KickSetup", "kick", g, -3, rec.quarter, clock, false);
        ++tg.fg_att;
        tg.fg_made += rec.made;
        if (drive_.team == k && drive_.red) ++tg.red_fg;
    }
    say(ev, "kick", f, std::max(0.5, cursor_), rec.quarter, clock);
}

namespace {
// "twelve touchdowns", "one interception", "no interceptions".
std::string count_words(int n, const std::string& one, const std::string& many)
{
    if (n == 0) return "no " + many;
    return number_words(n) + " " + (n == 1 ? one : many);
}
// A quarterback's line: "over eighteen hundred yards, twelve touchdowns and four interceptions".
std::string qb_line(double yards, double td, double ints)
{
    return season_yards_words(int(yards)) + ", " + count_words(int(td), "touchdown", "touchdowns") + " and " +
           count_words(int(ints), "interception", "interceptions");
}
std::string ago_words(int ago, bool playoff)
{
    if (playoff) return ago == 0 ? "earlier in these playoffs" : ago == 1 ? "in last season's playoffs" : "in the playoffs " + number_words(ago) + " seasons ago";
    return ago == 0 ? "earlier this season" : ago == 1 ? "last season" : number_words(ago) + " seasons ago";
}
} // namespace

void Booth::before_snap(const PlayRecord& rec)
{
    const int o = rec.offense;
    if (drive_.team == o || story_drive_team_ == o) return; // not a new drive (or already looked at)
    story_drive_team_ = o;
    ++drives_[std::size_t(o)];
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
            if (story(kSeason, o, &rec, at, rec.quarter, clock)) return true;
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
    for (int t : {int(rec.offense), 1 - int(rec.offense)}) {
        const TeamGame& g = game_[std::size_t(t)];
        const TeamGame& h = game_[std::size_t(1 - t)];
        const std::string ts = std::to_string(t);
        if (run_team_ == t && run_pts_ >= 14) c.push_back({kRun, t, "run|" + std::to_string(run_id_)});
        if (g.pts_off_to >= 10) c.push_back({kTurnovers, t, "pto|" + ts + "|" + std::to_string(g.pts_off_to / 7)});
        else if (h.giveaways >= 3) c.push_back({kTurnovers, t, "give|" + ts + "|" + std::to_string(h.giveaways)});
        if (g.red_trips >= 2 && (g.red_td == g.red_trips || g.red_td == 0)) c.push_back({kRedZone, t, "red|" + ts + "|" + std::to_string(g.red_trips)});
        if (g.third_att >= 5 && (g.third_conv * 4 <= g.third_att || g.third_conv * 5 >= g.third_att * 3))
            c.push_back({kThird, t, "third|" + ts + "|" + std::to_string(half)});
        if (rec.quarter >= 2 && g.top - h.top >= 480) c.push_back({kPossession, t, "top|" + ts + "|" + std::to_string(half)});
        if (g.rush_yds >= 150) c.push_back({kRushing, t, "rush|" + ts});
        else if (rec.quarter >= 3 && g.rush_yds <= 40) c.push_back({kRushing, t, "rushlow|" + ts});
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
        if (lines_.size() > before) return true;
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
    // Who's missing: the quarterback (for the backup's introduction), or the one this story tells.
    for (int s : {0, 1})
        for (const BoothInfo::Story& x : info_.missing[std::size_t(s)])
            if (get(x.facts, "out_group") == 1) {
                f[s == t ? "team_missing_qb" : "other_missing_qb"] = 1;
                if (s == t) tok_["missing_qb"] = x.tokens.count("out_name") ? x.tokens.at("out_name") : std::string();
            }
    f["team_missing"] = double(info_.missing[std::size_t(t)].size());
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
    const int w = int(f["team_wins"]), l = int(f["team_losses"]), ti = int(f["team_ties"]);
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
    tok_["lead_score"] = score_words(std::max(score_[0], score_[1]), std::min(score_[0], score_[1]));
    // His quarterback (a season line from the sim's box scores, through management's background).
    tok_person_["qb"] = {t, fsim::kPersonQB};
    role_background(f, "qb", t, fsim::kPersonQB);
    tok_["qb_season_line"] = qb_line(f["qb_season_pass_yds"], f["qb_season_pass_td"], f["qb_season_int"]);
    tok_["qb_last_line"] = qb_line(f["qb_last_pass_yds"], f["qb_last_pass_td"], f["qb_last_int"]);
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
    };
    best([](const Tally& t) { return t.pass_yds; }, "pass_leader", "pass_line", "has_pass_leader",
         [](const Tally& t) { return number_words(t.comp) + " of " + number_words(t.att) + " for " + over_words(t.pass_yds); });
    best([](const Tally& t) { return t.rush_yds; }, "rush_leader", "rush_line", "has_rush_leader",
         [](const Tally& t) { return over_words(t.rush_yds) + " on " + number_words(t.rush) + " carries"; });
    best([](const Tally& t) { return t.rec_yds; }, "rec_leader", "rec_line", "has_rec_leader",
         [](const Tally& t) { return number_words(t.catches) + " catches and " + over_words(t.rec_yds); });
    say("GameEnd", "segment", f, 0, fin.quarter, 0);
}

} // namespace fcall
