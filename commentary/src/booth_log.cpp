#include "footballcall/booth_log.h"

#include <cmath>
#include <cstdio>
#include <limits>
#include <sstream>

namespace fcall {

namespace {

std::string num(double v)
{
    if (std::isinf(v)) return v > 0 ? "inf" : "-inf";
    char b[32];
    if (v == std::floor(v) && std::abs(v) < 1e15) std::snprintf(b, sizeof b, "%.0f", v);
    else std::snprintf(b, sizeof b, "%.3g", v);
    return b;
}

std::string quoted(const std::string& s)
{
    std::string o = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') o += '\\';
        o += c;
    }
    return o + "\"";
}

double fact(const Facts& f, const std::string& k)
{
    const auto it = f.find(k);
    return it == f.end() ? 0.0 : it->second;
}

std::string range(const Condition& c)
{
    const double inf = std::numeric_limits<double>::infinity();
    if (c.lo == c.hi) return num(c.lo);
    if (c.hi == inf) return "at least " + num(c.lo);
    if (c.lo == -inf) return "at most " + num(c.hi);
    return num(c.lo) + " to " + num(c.hi);
}

} // namespace

DecisionLog::DecisionLog(const RuleSet& rules, const std::string& path, const std::string& why_not) : rules_(rules), path_(path)
{
    if (!path_.empty()) out_.open(path_, std::ios::binary);
    for (const Rule& r : rules_.rules())
        if (r.id == why_not) why_not_rule_ = &r;
}

void DecisionLog::attach(BoothInfo& info, const std::string& game)
{
    game_ = game;
    evals_.clear();
    info.query_log = [this](const std::string& e, const Facts& f) { query(e, f); };
    info.decision_log = [this](const Decision& d) { decision(d); };
}

void DecisionLog::query(const std::string& event, const Facts& facts)
{
    for (const Rule* r : rules_.for_event(event)) {
        Eval& e = evals_[r->id];
        if (e.held.empty()) e.held.assign(r->when.size(), 0);
        ++e.evals;
        int failed = 0;
        const Condition* miss = nullptr;
        for (std::size_t i = 0; i < r->when.size(); ++i) {
            if (holds_for(*r, r->when[i], facts)) ++e.held[i];
            else ++failed, miss = &r->when[i];
        }
        e.matched += failed == 0;
        e.near += failed == 1;
        if (r != why_not_rule_) continue;
        ++why_not_evals_;
        if (failed == 0) ++why_not_held_;
        if (failed != 1) continue;
        const int clock = static_cast<int>(fact(facts, "clock"));
        char head[64];
        std::snprintf(head, sizeof head, "Q%d %2d:%02d", static_cast<int>(fact(facts, "quarter")), clock / 60, clock % 60);
        // an enum's value and the condition by their labels ("place_surface = grass, needs turf")
        const double actual = fact_for(*r, miss->key, facts);
        std::string value = num(actual), needs = range(*miss);
        if (const FactType* t = rules_.fact_type(miss->key); t && t->kind == FactType::Kind::Enum) {
            std::string in;
            for (const auto& [n, v] : t->labels) {
                if (v == actual) value = n;
                if (v >= miss->lo && v <= miss->hi) in += (in.empty() ? "" : " or ") + n;
            }
            if (!in.empty()) needs = in;
        }
        why_not_.push_back(game_ + " " + head + ": " + miss->key + " = " + value + ", needs " + needs);
    }
}

void DecisionLog::decision(const Decision& d)
{
    if (!out_.is_open()) return;
    const SelectTrace& t = *d.trace;
    std::ostringstream o;
    o << "{\"type\":\"d\",\"g\":" << quoted(game_) << ",\"i\":" << d.snap << ",\"q\":" << d.quarter << ",\"t\":" << num(d.clock)
      << ",\"ev\":" << quoted(*d.event) << ",\"slot\":" << quoted(*d.slot) << ",\"dp\":" << d.depth << ",\"c\":[";
    for (std::size_t i = 0; i < t.candidates.size(); ++i)
        o << (i ? "," : "") << "[" << quoted(t.candidates[i]->id) << "," << score_of(*t.candidates[i], *d.facts)
          << (i < t.fits.size() ? "," + num(t.fits[i]) : std::string()) << "]"; // [id, score(, fit: booth plan 6a)]
    o << "],\"tie\":" << t.tie << ",\"pool\":" << t.pool << ",\"w\":" << (t.winner ? quoted(t.winner->id) : "null")
      << ",\"said\":" << (d.said ? quoted(d.said->id) : "null") << ",\"v\":" << d.variant << ",\"silent\":" << quoted(d.silent) << ",\"f\":{";
    if (d.said)
        for (std::size_t i = 0; i < d.said->when.size(); ++i)
            o << (i ? "," : "") << quoted(d.said->when[i].key) << ":" << num(fact(*d.facts, d.said->when[i].key));
    o << "}}\n";
    out_ << o.str();
}

void DecisionLog::end_game()
{
    if (!out_.is_open()) return;
    std::ostringstream o;
    o << "{\"type\":\"rules\",\"g\":" << quoted(game_) << ",\"r\":{";
    bool first = true;
    for (const auto& [id, e] : evals_) {
        o << (first ? "" : ",") << quoted(id) << ":[" << e.evals << "," << e.matched << "," << e.near << ",[";
        for (std::size_t i = 0; i < e.held.size(); ++i) o << (i ? "," : "") << e.held[i];
        o << "]]";
        first = false;
    }
    o << "}}\n";
    out_ << o.str();
    out_.flush();
}

} // namespace fcall
