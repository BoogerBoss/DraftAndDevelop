#pragma once

// Story sifting (booth plan 5, after Felt and Winnow): the booth writes what happens into a chronicle of small events
// (a pass, a score, a drive's end); patterns watch the chronicle for multi-play stories ("five straight completions",
// "a score answered on the next possession") and hand the booth facts. Patterns are data:
// data/commentary/patterns/*.json (the format: data/commentary/README.md, "Story sifting").
//
// A pattern is stages in order, each a clause on one event (its type, conditions on its numbers, and variables:
// "team": "?t" binds ?t the first time and must match after; "team": "!?t" must differ). A stage can repeat. Plays
// between stages are ignored unless an `unless` clause catches one, which kills the match. A match is one partial
// match in a pool: it advances in place; a new one starts only on an event that fits the first stage when no live
// match of that pattern holds the same bindings (Winnow's "stop forking once the variables are bound"), so a streak
// is counted once. A finished match stays in the pool, spent, until an unless clause with no `to` breaks it (so
// "five straight" fires once a streak); `each` re-fires a spent match on every further event that fits its last
// stage ("a second straight three-and-out", then a third). `brewing_at` (stages done) reports a story on its way;
// a brewing match that dies is "called wrong".

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "footballcall/rules.h"

namespace fcall {

// One thing that happened (booth plan 5a): a type and its numbers. Teams are 0 home, 1 away; a person is
// team * 100 + his index in the game (attributes named who...). `index` is the play record it came from.
struct ChronEvent {
    std::string type;
    Facts at;
    int index = 0;
};

struct PatternClause {
    std::string type;
    std::vector<Condition> when;
    std::vector<std::pair<std::string, std::string>> vars; // attribute -> "?v" (bind / equal) or "!?v" (differ)
};
struct PatternStage : PatternClause {
    std::string bind; // the stage's name (unless clauses refer to it)
    int repeat = 1;
};
struct PatternUnless : PatternClause {
    std::string from, to; // stage names: from the first event of `from` until `to` starts (empty: the start / the end)
};
struct Pattern {
    std::string id, file;
    std::vector<PatternStage> stages;
    std::vector<PatternUnless> unless;
    int brewing_at = 0; // stages done that make it brewing (0: never reported early)
    int max_plays = 0;  // a match older than this many plays dies (0: no limit)
    bool each = false;  // a spent match fires again on each further event that fits its last stage
    // Who takes it: "angle" - the booth's own code turns it into an angle (the ported detectors); empty - the booth
    // raises event Sifted with facts story.<id> (and tokens story_<variable>).
    std::string hand_off;
    int stage_of(const std::string& bind) const;
};

class PatternSet {
public:
    int load_json(const std::string& text, const std::string& file); // problems go to errors()
    int load_dir(const std::string& dir);                             // every *.json, in name order (none: 0)
    const std::vector<Pattern>& patterns() const { return patterns_; }
    const Pattern* find(const std::string& id) const;
    const std::vector<std::string>& errors() const { return errors_; }

private:
    std::vector<Pattern> patterns_;
    std::vector<std::string> errors_;
};

struct SiftResult {
    enum class Kind { Complete, Brewing, CalledWrong };
    Kind kind = Kind::Complete;
    const Pattern* pattern = nullptr;
    std::map<std::string, double> vars; // ?v -> value
    std::map<std::string, std::string> var_attr; // ?v -> the attribute that bound it (team..., who...)
};

class Sifter {
public:
    explicit Sifter(const PatternSet* patterns = nullptr, std::size_t cap = 256) : set_(patterns), cap_(cap) {}
    // What this event did: matches finished (again, for `each`), started brewing, or died while brewing.
    std::vector<SiftResult> feed(const ChronEvent& e);
    void clear() { pool_.clear(); } // the final whistle
    struct Partial {
        const Pattern* p = nullptr;
        int stage = 0, count = 0, start = 0, last = 0;
        std::map<std::string, double> vars;
        std::map<std::string, std::string> var_attr;
        bool done = false, brewing = false;
    };
    const std::vector<Partial>& live() const { return pool_; }
    int cap_hits() const { return cap_hits_; }
    // The furthest any match of a pattern got, in stages done (why-not per stage); -1 none started.
    int furthest(const std::string& id) const;

private:
    bool fits(const PatternClause& c, const ChronEvent& e, const Partial& m, Partial* bind) const;
    bool reached(const Partial& m, const std::string& bind) const; // the match has an event in that stage (or later)
    void advance(Partial& m, const ChronEvent& e, std::vector<SiftResult>& out);
    const PatternSet* set_;
    std::size_t cap_;
    std::vector<Partial> pool_;
    std::map<std::string, int> furthest_;
    int cap_hits_ = 0;
};

} // namespace fcall
