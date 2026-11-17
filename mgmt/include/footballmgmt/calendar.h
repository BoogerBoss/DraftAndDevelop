#pragma once

#include <functional>
#include <string>
#include <vector>

#include "footballmgmt/league.h"

namespace fmgmt {

// The league year as a state machine (design Topic 1 #9, #10). Phases, their order, how many stops
// each has, which ones need a decision and in-phase events all come from data/league/calendar.json.
// Time moves week by week in season and phase by phase in the offseason; "sim to next decision" skips
// to the next stop that needs the user.

struct Phase {
    std::string id, name, kind; // kind: offseason | preseason | regular | playoffs
    int steps = 1;
    bool decision = false;
    bool newLeagueYear = false;
    std::vector<std::string> stepNames; // optional per-step names
    std::string stepLabel;              // e.g. "Week": step names become "Week 1", "Week 2", ...
};

struct CalendarEvent {
    std::string id, name, phase;
    int afterStep = 0; // fires when leaving this step (1-based) of the phase
};

struct CalendarState {
    int season = 0;
    int phase = 0; // index into Calendar::phases
    int step = 0;  // 0-based within the phase
    bool operator==(const CalendarState&) const = default;
};

class Calendar {
public:
    std::vector<Phase> phases;
    std::vector<CalendarEvent> events;
    int startPhase = 0;

    const Phase& phase(const CalendarState& s) const { return phases[static_cast<std::size_t>(s.phase)]; }
    int phase_index(const std::string& id) const; // -1 if unknown
    CalendarState start(int season) const { return {season, startPhase, 0}; }

    // One stop forward. Fills `fired` with the events that happened on the way.
    CalendarState next(const CalendarState& s, std::vector<CalendarEvent>* fired = nullptr) const;

    // Advances at least one stop, then on until a stop needs a decision (by default the phase's flag).
    // `onStep` is called for every stop passed, including the one it stops at.
    using DecisionFn = std::function<bool(const CalendarState&)>;
    using StepFn = std::function<void(const CalendarState&, const std::vector<CalendarEvent>& fired)>;
    CalendarState sim_to_next_decision(const CalendarState& s, const StepFn& onStep = {}, const DecisionFn& isDecision = {}) const;

    // "2027 · Regular season · Week 3"
    std::string label(const CalendarState& s) const;
    std::string step_name(const CalendarState& s) const;
    int steps_per_year() const;
};

// Loads the calendar; step counts given as "rules.X", "schedule.weeks" or "playoffs.rounds" are taken
// from the league configuration.
Calendar load_calendar(const DataDir& dir, const League& league);

// Number of playoff rounds (conference rounds + the championship) for a league.
int playoff_round_count(const League& league);

} // namespace fmgmt
