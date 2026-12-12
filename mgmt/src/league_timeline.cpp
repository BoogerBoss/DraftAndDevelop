#include "footballmgmt/league_timeline.h"

#include <algorithm>
#include <cstdio>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/rules.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/stadium.h"

namespace fmgmt {

namespace {

std::string cap_text(Money m)
{
    char b[32];
    std::snprintf(b, sizeof b, "$%.1fM", static_cast<double>(m) / 1e6);
    return b;
}

// Every leaf of `patch` names a setting the rules already have (no typos, no new settings).
void unknown_keys(const Json& patch, const Json& base, const std::string& at, std::vector<std::string>& out)
{
    for (auto it = patch.begin(); it != patch.end(); ++it) {
        const std::string path = at.empty() ? it.key() : at + "." + it.key();
        if (!base.is_object() || !base.contains(it.key())) { out.push_back(path); continue; }
        if (it.value().is_object()) unknown_keys(it.value(), base.at(it.key()), path, out);
    }
}

Json base_raw(const World& w) { return w.rulesBase.is_null() ? w.L.rules.raw : w.rulesBase; }

Rules parse_for(const World& w, const Json& raw, int season)
{
    return parse_rules(raw, "rules for season " + std::to_string(season), w.dir.load("rules/schema/settings.json"));
}

// One line for the timeline: what changed, briefly.
std::string summary(const std::vector<std::string>& lines)
{
    std::string s;
    for (std::size_t i = 0; i < lines.size() && i < 3; ++i) s += (i ? "; " : "") + lines[i];
    if (lines.size() > 3) s += "; and " + std::to_string(lines.size() - 3) + " more";
    return s;
}

} // namespace

void league_event(World& w, const std::string& kind, const std::string& text, const Json& data, int season)
{
    LeagueEvent e;
    e.season = season < 0 ? w.year.season : season;
    e.day = w.today;
    e.kind = kind;
    e.text = text;
    e.data = data;
    w.timeline.push_back(std::move(e));
    seat_count(w, "tl:" + kind); // the soak: league events a season by kind
}

std::vector<const LeagueEvent*> league_events(const World& w, int season, const std::string& kind)
{
    std::vector<const LeagueEvent*> out;
    for (const auto& e : w.timeline)
        if ((season < 0 || e.season == season) && (kind.empty() || e.kind == kind)) out.push_back(&e);
    std::stable_sort(out.begin(), out.end(), [](const LeagueEvent* a, const LeagueEvent* b) { return a->day < b->day; });
    return out;
}

Rules rules_for_season(const World& w, int season)
{
    Json raw = base_raw(w);
    for (const auto& [s, patch] : w.rulesPatches)
        if (s <= season) deep_merge(raw, patch);
    return parse_for(w, raw, season);
}

const std::map<int, Json>& pending_rule_changes(const World& w)
{
    static thread_local std::map<int, Json> out;
    out.clear();
    for (const auto& [s, patch] : w.rulesPatches)
        if (s > w.year.season) out[s] = patch;
    return out;
}

std::string schedule_rule_change(World& w, int effectiveSeason, const Json& patch, const std::string& why)
{
    if (effectiveSeason <= w.year.season) return "a rule change takes effect in a later season (this is " + std::to_string(w.year.season) + ")";
    if (!patch.is_object() || patch.empty()) return "no change given";
    std::vector<std::string> bad;
    unknown_keys(patch, base_raw(w), "", bad);
    if (!bad.empty()) {
        std::string s = "unknown setting";
        for (const auto& b : bad) s += " " + b;
        return s;
    }
    Json merged = w.rulesPatches.count(effectiveSeason) ? w.rulesPatches.at(effectiveSeason) : Json::object();
    deep_merge(merged, patch);
    Json raw = base_raw(w);
    for (const auto& [s, p] : w.rulesPatches)
        if (s < effectiveSeason) deep_merge(raw, p);
    deep_merge(raw, merged);
    Rules next;
    try {
        next = parse_for(w, raw, effectiveSeason);
    } catch (const std::exception& e) {
        return std::string("the rules wouldn't hold: ") + e.what();
    }
    const auto& lc = next.leagueAndCap;
    if (lc.seasonGames < 1 || lc.seasonGames > 20) return "a season has 1-20 games";
    if (w.L.schedule.byeWindowLast > lc.seasonGames + w.L.schedule.byesPerTeam) return "the bye window doesn't fit a season of " + std::to_string(lc.seasonGames) + " games";
    const Rules before = rules_for_season(w, effectiveSeason);
    w.rulesPatches[effectiveSeason] = merged;
    const auto lines = rules_diff(before, next);
    league_event(w, "rule_change", "From " + std::to_string(effectiveSeason) + ": " + summary(lines) + (why.empty() ? "" : " (" + why + ")"),
                 {{"effective", effectiveSeason}, {"changes", lines}, {"why", why}});
    return "";
}

void rules_new_league_year(World& w, int season)
{
    if (w.rulesBase.is_null()) w.rulesBase = w.L.rules.raw;
    const auto it = w.rulesPatches.find(season);
    if (it == w.rulesPatches.end()) return;
    Json raw = w.L.rules.raw;
    deep_merge(raw, it->second);
    Rules next = parse_for(w, raw, season);
    const auto lines = rules_diff(w.L.rules, next);
    w.st.league.rules = std::move(next); // World::rules refers to it
    w.rulesChanged[season] = lines;
    league_event(w, "rules_in_force", "New rules for " + std::to_string(season) + ": " + summary(lines), {{"changes", lines}}, season);
    w.log_tx("", "rules", "", "New rules for " + std::to_string(season) + ": " + summary(lines));
}

void timeline_calendar_event(World& w, const std::string& eventId)
{
    const int s = w.year.season;
    if (w.capEco.ready && eventId == "december_projection") cap_economy_december(w); // group 10 M2 (#17)
    else if (w.capEco.ready && eventId == "cap_day") cap_economy_cap_day(w);
    else if (eventId == "december_projection") {
        const Money cap = league_cap(w, s + 1);
        league_event(w, "cap_projection", "The league's cap projection for " + std::to_string(s + 1) + ": " + cap_text(cap), {{"forSeason", s + 1}, {"cap", cap}});
    } else if (eventId == "cap_day") {
        const Money cap = league_cap(w, s + 1);
        league_event(w, "cap_day", "The " + std::to_string(s + 1) + " salary cap is set: " + cap_text(cap), {{"forSeason", s + 1}, {"cap", cap}});
    } else if (eventId == "annual_meeting") {
        Json pending = Json::object();
        for (const auto& [ps, patch] : pending_rule_changes(w)) pending[std::to_string(ps)] = patch;
        league_event(w, "annual_meeting", "The league's annual meeting", {{"pending", pending}});
        office_annual_meeting(w); // #83: the owners' vote on the commissioner when their approval is very low
        committee_annual_meeting(w); // #18: the owners vote on the committee's ballot
        stadium_annual_meeting(w);   // #104: and on any club's move (3/4 of them)
    }
}

const std::vector<EngineRule>& engine_rules()
{
    // Management's rule keys and whether the game engine reads them (the hand-off in sim_bridge.cpp, sim_rules).
    // Only read keys are votable (#18 section 5). docs/rulebook.md "Rules from the league" keeps the same list.
    static const std::vector<EngineRule> rules = {
        {"timing.quarterMinutes", true, "the length of a quarter"},
        {"timing.twoMinuteWarning", true, "the two-minute warning in the 2nd and 4th quarters"},
        {"timing.timeoutsPerHalf", true, "timeouts each half"},
        {"overtime.lengthMinutes", true, "a regular-season overtime period"},
        {"overtime.playoffLengthMinutes", true, "a playoff overtime period"},
        {"downsAndField.yardsToGain", true, "yards for a first down"},
        {"downsAndField.puntTouchbackYardLine", true, "where a punt touchback is spotted"},
        {"scoring.touchdown", true, "points for a touchdown"},
        {"scoring.fieldGoal", true, "points for a field goal"},
        {"scoring.safety", true, "points for a safety"},
        {"scoring.pointAfter", true, "points for a kick after a touchdown"},
        {"scoring.twoPoint", true, "points for a two-point try"},
        {"scoring.twoPointYardLine", true, "where a two-point try is snapped"},
        {"penalties.false_start.yards", true, "false start yards"},
        {"penalties.offside.yards", true, "offside yards"},
        {"penalties.offensive_holding.yards", true, "offensive holding yards"},
        {"penalties.defensive_holding.yards", true, "defensive holding yards"},
        {"penalties.offensive_pass_interference.yards", true, "offensive pass interference yards"},
        {"leagueAndCap.seasonGames", true, "games a season (the schedule, not the engine)"},
        {"leagueAndCap.preseasonGames", true, "preseason games (the calendar, not the engine)"},
        {"leagueAndCap.playoffTeams", true, "the playoff field (the bracket, not the engine)"},
        {"leagueAndCap.playoffByes", true, "first-round byes a conference (the bracket, not the engine)"},
        {"leagueAndCap.internationalGames", true, "games a year at neutral sites abroad (the schedule; the engine plays them with no home side, GameSetup::neutral)"},
        {"timing.playClockSeconds", false, "the engine doesn't model the play clock (no delay of game)"},
        {"kicking.kickoffTouchbackYardLine", false, "the engine plays the modern kickoff (touchback at the 35) under any preset"},
        {"overtime.regularSeasonFormat", false, "the engine's overtime is always both-possess"},
        {"kicking.patSnapYardLine", false, "the engine reads a make rate, not the kick's distance"},
        {"kicking.onsideKick", false, "not read by the engine"},
        {"downsAndField.downs", false, "not read by the engine (four downs)"},
    };
    return rules;
}

bool rule_votable(const std::string& key)
{
    for (const auto& r : engine_rules())
        if (r.key == key) return r.read;
    return false;
}

Json timeline_view(const World& w)
{
    Json events = Json::array();
    for (const LeagueEvent* e : league_events(w)) events.push_back({{"season", e->season}, {"day", e->day}, {"kind", e->kind}, {"text", e->text}, {"data", e->data}});
    Json changed = Json::object();
    for (const auto& [s, lines] : w.rulesChanged) changed[std::to_string(s)] = lines;
    Json pending = Json::object();
    for (const auto& [s, patch] : pending_rule_changes(w)) pending[std::to_string(s)] = patch;
    Json engine = Json::array();
    for (const auto& r : engine_rules()) engine.push_back({{"key", r.key}, {"read", r.read}, {"note", r.note}});
    return {{"events", events}, {"rulesChanged", changed}, {"pending", pending}, {"engineRules", engine}};
}

} // namespace fmgmt
