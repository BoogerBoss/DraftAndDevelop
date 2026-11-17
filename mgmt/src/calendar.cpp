#include "footballmgmt/calendar.h"

#include <set>

namespace fmgmt {

int playoff_round_count(const League& L)
{
    const int seeds = L.seeds_per_conference();
    const int byes = L.rules.leagueAndCap.playoffByes;
    int survivors = byes + (seeds - byes) / 2, rounds = 1;
    while (survivors > 1) { survivors /= 2; ++rounds; }
    return rounds + (L.conferences.size() > 1 ? 1 : 0);
}

namespace {

int resolve_steps(const Json& v, const League& L, Problems& p, const std::string& where)
{
    if (v.is_number_integer()) return v.get<int>();
    if (!v.is_string()) { p.add(where + ": must be a number or a reference"); return 1; }
    const std::string ref = v.get<std::string>();
    const auto& lc = L.rules.leagueAndCap;
    if (ref == "rules.preseasonGames") return lc.preseasonGames;
    if (ref == "rules.seasonGames") return lc.seasonGames;
    if (ref == "rules.tradeDeadlineWeek") return lc.tradeDeadlineWeek;
    if (ref == "schedule.weeks") return lc.seasonGames + L.schedule.byesPerTeam;
    if (ref == "playoffs.rounds") return playoff_round_count(L);
    p.add(where + ": unknown reference '" + ref + "' (use rules.preseasonGames, rules.seasonGames, rules.tradeDeadlineWeek, schedule.weeks or playoffs.rounds)");
    return 1;
}

} // namespace

Calendar load_calendar(const DataDir& dir, const League& L)
{
    const Json j = dir.load("league/calendar.json");
    Problems p("league/calendar.json");
    Calendar c;
    std::set<std::string> ids;
    const Json phases = j.value("phases", Json::array());
    for (const auto& ph : phases) {
        Phase x;
        x.id = get_str(ph, "id", p);
        x.name = get_str(ph, "name", p);
        x.kind = get_str(ph, "kind", p);
        x.steps = ph.contains("steps") ? resolve_steps(ph["steps"], L, p, "phase " + x.id + ".steps") : 1;
        x.decision = ph.value("decision", false);
        x.newLeagueYear = ph.value("newLeagueYear", false);
        x.stepLabel = ph.value("stepLabel", "");
        for (const auto& n : ph.value("stepNames", Json::array())) x.stepNames.push_back(n.get<std::string>());
        if (!x.stepNames.empty() && static_cast<int>(x.stepNames.size()) != x.steps) p.add("phase " + x.id + ": stepNames must list one name per step");
        if (!ids.insert(x.id).second) p.add("phase " + x.id + " listed twice");
        if (x.kind != "offseason" && x.kind != "preseason" && x.kind != "regular" && x.kind != "playoffs") p.add("phase " + x.id + ": kind must be offseason, preseason, regular or playoffs");
        // A phase with zero steps (e.g. no preseason games) is kept but passed straight through.
        if (x.steps < 0) p.add("phase " + x.id + ": negative steps");
        c.phases.push_back(x);
    }
    if (c.phases.empty()) p.add("no phases");
    int years = 0;
    for (const auto& ph : c.phases) years += ph.newLeagueYear;
    if (years != 1) p.add("exactly one phase must start the new league year (newLeagueYear: true)");
    for (const auto& e : j.value("events", Json::array())) {
        CalendarEvent ev;
        ev.id = get_str(e, "id", p);
        ev.name = get_str(e, "name", p);
        ev.phase = get_str(e, "phase", p);
        ev.afterStep = e.contains("afterStep") ? resolve_steps(e["afterStep"], L, p, "event " + ev.id + ".afterStep") : 0;
        if (!ids.count(ev.phase)) p.add("event " + ev.id + ": unknown phase '" + ev.phase + "'");
        c.events.push_back(ev);
    }
    c.startPhase = c.phase_index(j.value("startPhase", c.phases.empty() ? std::string() : c.phases.front().id));
    if (c.startPhase < 0) { p.add("startPhase is not a phase"); c.startPhase = 0; }
    p.throw_if_any();
    return c;
}

int Calendar::phase_index(const std::string& id) const
{
    for (std::size_t i = 0; i < phases.size(); ++i)
        if (phases[i].id == id) return static_cast<int>(i);
    return -1;
}

CalendarState Calendar::next(const CalendarState& s, std::vector<CalendarEvent>* fired) const
{
    CalendarState n = s;
    const Phase& ph = phases[static_cast<std::size_t>(s.phase)];
    if (fired)
        for (const auto& e : events)
            if (e.phase == ph.id && e.afterStep == s.step + 1) fired->push_back(e);
    n.step++;
    // move to the next phase that has at least one stop
    for (int guard = 0; n.step >= phases[static_cast<std::size_t>(n.phase)].steps && guard <= static_cast<int>(phases.size()); ++guard) {
        n.phase = (n.phase + 1) % static_cast<int>(phases.size());
        n.step = 0;
        if (phases[static_cast<std::size_t>(n.phase)].newLeagueYear) n.season++;
    }
    return n;
}

CalendarState Calendar::sim_to_next_decision(const CalendarState& s, const StepFn& onStep, const DecisionFn& isDecision) const
{
    CalendarState cur = s;
    const int limit = steps_per_year() * 2 + 2;
    for (int i = 0; i < limit; ++i) {
        std::vector<CalendarEvent> fired;
        cur = next(cur, &fired);
        if (onStep) onStep(cur, fired);
        const bool stop = isDecision ? isDecision(cur) : phase(cur).decision;
        if (stop) return cur;
    }
    return cur; // no decision anywhere in two years: return where we are
}

std::string Calendar::step_name(const CalendarState& s) const
{
    const Phase& ph = phase(s);
    if (!ph.stepNames.empty()) return ph.stepNames[static_cast<std::size_t>(s.step)];
    if (!ph.stepLabel.empty()) return ph.stepLabel + " " + std::to_string(s.step + 1);
    return "";
}

std::string Calendar::label(const CalendarState& s) const
{
    const std::string step = step_name(s);
    return std::to_string(s.season) + " · " + phase(s).name + (step.empty() ? "" : " · " + step);
}

int Calendar::steps_per_year() const
{
    int n = 0;
    for (const auto& p : phases) n += p.steps;
    return n;
}

} // namespace fmgmt
