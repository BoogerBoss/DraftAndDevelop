#pragma once
// The booth's decision log and why-not (booth plan 2a and 2c), for the tools only: never in a game.
//
// A DecisionLog hooks a game's BoothInfo (its query_log and decision_log) and writes JSON lines:
// - {"type":"d", ...} one per decision: the game, the record, quarter and clock, the event, slot and follow-up depth,
//   every candidate rule with its score, the top score's tie size and the tiebreak pool, the rule that won the score,
//   the rule said and its variant (or why it stayed silent), and the facts the said rule's conditions tested.
// - {"type":"rules", ...} one per game: for each rule whose event was raised, how often (evals), how often all its
//   conditions held (matched), how often all but one held (near), and how often each condition held (the padding
//   check: a condition that nearly always holds adds score, not meaning).
// Why-not (2c, after Felt's whyNot): for one rule, every query where exactly one of its conditions failed, with that
// condition and the fact's value.

#include <cstdint>
#include <fstream>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "footballcall/booth.h"

namespace fcall {

class DecisionLog {
public:
    // path: the JSON-lines file ("" none); why_not: a rule id to explain ("" none).
    DecisionLog(const RuleSet& rules, const std::string& path, const std::string& why_not);
    bool ok() const { return path_.empty() || out_.good(); }
    // Starts a game: hooks info's query_log and decision_log (keep the log alive while the game plays).
    void attach(BoothInfo& info, const std::string& game);
    void end_game(); // the game's rule-evaluation record
    // Why-not lines so far: "<game> Q<q> <clock>: <key> = <value>, needs <range>"; and the queries where every
    // condition held.
    const std::vector<std::string>& why_not() const { return why_not_; }
    int why_not_held() const { return why_not_held_; }
    int why_not_evals() const { return why_not_evals_; }
    bool why_not_known() const { return why_not_rule_ != nullptr; }

private:
    void query(const std::string& event, const Facts& facts);
    void decision(const Decision& d);
    struct Eval {
        int evals = 0, matched = 0, near = 0;
        std::vector<int> held;
    };
    const RuleSet& rules_;
    std::string path_;
    std::ofstream out_;
    std::string game_;
    std::map<std::string, Eval> evals_;
    const Rule* why_not_rule_ = nullptr;
    std::vector<std::string> why_not_;
    int why_not_held_ = 0, why_not_evals_ = 0;
};

} // namespace fcall
