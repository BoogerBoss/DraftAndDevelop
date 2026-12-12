#include "footballcall/sifter.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <limits>
#include <set>
#include <sstream>

#include "footballcall/json.h"

namespace fcall {

namespace {
using Json = JsonValue;
constexpr double kInf = std::numeric_limits<double>::infinity();

bool read_range(const Json& v, double& lo, double& hi)
{
    if (v.is_boolean()) {
        lo = hi = v.as_bool() ? 1 : 0;
        return true;
    }
    if (v.is_number()) {
        lo = hi = v.as_number();
        return true;
    }
    if (v.is_array() && v.size() == 2 && v.at(0).is_number() && v.at(1).is_number()) {
        lo = v.at(0).as_number();
        hi = v.at(1).as_number();
        return lo <= hi;
    }
    if (v.is_object()) {
        lo = v["min"].is_number() ? v["min"].as_number() : -kInf;
        hi = v["max"].is_number() ? v["max"].as_number() : kInf;
        return (v.contains("min") || v.contains("max")) && lo <= hi;
    }
    return false;
}

std::string var_name(const std::string& spec) { return spec.rfind("!", 0) == 0 ? spec.substr(1) : spec; }

// A finished match stays (spent) only while something can still break it - an unless clause with no end, the
// streak's break - or when it fires again (each); otherwise it would block the next match with the same bindings.
bool lingers(const Pattern& p)
{
    if (p.each) return true;
    for (const PatternUnless& u : p.unless)
        if (u.to.empty()) return true;
    return false;
}

// a clause's type, when and vars; problems to `err` with `where`
bool read_clause(const Json& j, PatternClause& c, const std::string& where, std::vector<std::string>& err, const std::set<std::string>& extra)
{
    static const std::set<std::string> base = {"type", "when", "vars"};
    for (const auto& [k, v] : j.items())
        if (!base.count(k) && !extra.count(k)) err.push_back(where + ": unknown field \"" + k + "\"");
    c.type = j.value("type", "");
    if (c.type.empty()) {
        err.push_back(where + ": no type");
        return false;
    }
    if (j.contains("when")) {
        if (!j["when"].is_object()) err.push_back(where + ": when isn't an object");
        else
            for (const auto& [k, v] : j["when"].items()) {
                Condition cond;
                cond.key = k;
                if (!read_range(v, cond.lo, cond.hi)) err.push_back(where + ": when " + k + " isn't a value or a range");
                else c.when.push_back(cond);
            }
    }
    if (j.contains("vars")) {
        if (!j["vars"].is_object()) err.push_back(where + ": vars isn't an object");
        else
            for (const auto& [k, v] : j["vars"].items()) {
                const std::string spec = v.is_string() ? v.as_string() : "";
                if (spec.rfind("?", 0) != 0 && spec.rfind("!?", 0) != 0) err.push_back(where + ": vars " + k + " needs \"?name\" or \"!?name\"");
                else c.vars.emplace_back(k, spec);
            }
    }
    return true;
}
} // namespace

int Pattern::stage_of(const std::string& bind) const
{
    for (std::size_t i = 0; i < stages.size(); ++i)
        if (stages[i].bind == bind) return static_cast<int>(i);
    return -1;
}

int PatternSet::load_json(const std::string& text, const std::string& file)
{
    Json doc;
    try {
        doc = Json::parse(text);
    } catch (const std::exception& e) {
        errors_.push_back(file + ": " + e.what());
        return 0;
    }
    if (!doc["patterns"].is_array()) {
        errors_.push_back(file + ": no \"patterns\" list");
        return 0;
    }
    static const std::set<std::string> top = {"id", "stages", "unless_between", "brewing_at", "max_plays", "each", "hand_off", "note"};
    int n = 0;
    for (std::size_t i = 0; i < doc["patterns"].size(); ++i) {
        const Json& j = doc["patterns"].at(i);
        Pattern p;
        p.file = file;
        p.id = j.value("id", "");
        const std::string where = file + " pattern " + (p.id.empty() ? "#" + std::to_string(i + 1) : p.id);
        if (p.id.empty()) errors_.push_back(where + ": no id");
        if (find(p.id)) errors_.push_back(where + ": the id is used twice");
        for (const auto& [k, v] : j.items())
            if (!top.count(k)) errors_.push_back(where + ": unknown field \"" + k + "\"");
        std::set<std::string> bound; // variables bound so far, stage by stage
        if (!j["stages"].is_array() || j["stages"].size() == 0) errors_.push_back(where + ": no stages");
        else
            for (std::size_t s = 0; s < j["stages"].size(); ++s) {
                const Json& sj = j["stages"].at(s);
                PatternStage st;
                const std::string sw = where + " stage " + std::to_string(s + 1);
                read_clause(sj, st, sw, errors_, {"bind", "repeat"});
                st.bind = sj.value("bind", "s" + std::to_string(s + 1));
                st.repeat = sj.value("repeat", 1);
                if (st.repeat < 1) errors_.push_back(sw + ": repeat below 1");
                if (p.stage_of(st.bind) >= 0) errors_.push_back(sw + ": bind " + st.bind + " is used twice");
                for (const auto& [attr, spec] : st.vars) {
                    if (spec[0] == '!' && !bound.count(var_name(spec))) errors_.push_back(sw + ": " + spec + " differs from a variable not bound yet");
                    if (spec[0] == '?') bound.insert(spec);
                }
                p.stages.push_back(st);
            }
        if (j.contains("unless_between")) {
            if (!j["unless_between"].is_array()) errors_.push_back(where + ": unless_between isn't a list");
            else
                for (std::size_t u = 0; u < j["unless_between"].size(); ++u) {
                    const Json& uj = j["unless_between"].at(u);
                    PatternUnless un;
                    const std::string uw = where + " unless " + std::to_string(u + 1);
                    read_clause(uj, un, uw, errors_, {"from", "to"});
                    un.from = uj.value("from", "");
                    un.to = uj.value("to", "");
                    const int a = un.from.empty() ? 0 : p.stage_of(un.from), b = un.to.empty() ? static_cast<int>(p.stages.size()) : p.stage_of(un.to);
                    if (a < 0) errors_.push_back(uw + ": from " + un.from + " isn't a stage");
                    if (b < 0) errors_.push_back(uw + ": to " + un.to + " isn't a stage");
                    if (a >= 0 && b >= 0 && a >= b) errors_.push_back(uw + ": from must come before to");
                    for (const auto& [attr, spec] : un.vars)
                        if (!bound.count(var_name(spec))) errors_.push_back(uw + ": " + spec + " isn't bound by any stage");
                    p.unless.push_back(un);
                }
        }
        p.brewing_at = j.value("brewing_at", 0);
        p.max_plays = j.value("max_plays", 0);
        p.each = j.value("each", false);
        p.hand_off = j.value("hand_off", "");
        if (p.brewing_at < 0 || (p.brewing_at > 0 && p.brewing_at >= static_cast<int>(p.stages.size())))
            errors_.push_back(where + ": brewing_at must be below the number of stages");
        if (!p.hand_off.empty() && p.hand_off != "angle") errors_.push_back(where + ": hand_off is \"angle\" or nothing");
        if (p.max_plays < 0) errors_.push_back(where + ": max_plays below 0");
        patterns_.push_back(std::move(p));
        ++n;
    }
    return n;
}

int PatternSet::load_dir(const std::string& dir)
{
    namespace fs = std::filesystem;
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) return 0;
    std::vector<fs::path> files;
    for (const auto& e : fs::directory_iterator(dir, ec))
        if (e.is_regular_file() && e.path().extension() == ".json") files.push_back(e.path());
    std::sort(files.begin(), files.end());
    int n = 0;
    for (const auto& f : files) {
        std::ifstream in(f, std::ios::binary);
        std::stringstream ss;
        ss << in.rdbuf();
        n += load_json(ss.str(), "patterns/" + f.filename().string());
    }
    return n;
}

const Pattern* PatternSet::find(const std::string& id) const
{
    for (const Pattern& p : patterns_)
        if (p.id == id) return &p;
    return nullptr;
}

bool Sifter::fits(const PatternClause& c, const ChronEvent& e, const Partial& m, Partial* bind) const
{
    if (c.type != e.type) return false;
    for (const Condition& cond : c.when)
        if (!cond.holds(e.at)) return false;
    std::map<std::string, double> fresh; // bound by this clause (two attributes may bind the same new variable)
    for (const auto& [attr, spec] : c.vars) {
        const auto a = e.at.find(attr);
        if (a == e.at.end()) return false;
        const bool differ = spec[0] == '!';
        const std::string v = var_name(spec);
        auto b = m.vars.find(v);
        const double* have = b != m.vars.end() ? &b->second : nullptr;
        if (!have)
            if (const auto f = fresh.find(v); f != fresh.end()) have = &f->second;
        if (differ) {
            if (!have || *have == a->second) return false;
        } else if (have) {
            if (*have != a->second) return false;
        } else {
            fresh[v] = a->second;
            if (bind) bind->var_attr[v] = attr;
        }
    }
    if (bind)
        for (const auto& [v, x] : fresh) bind->vars[v] = x;
    return true;
}

bool Sifter::reached(const Partial& m, const std::string& bind) const
{
    if (bind.empty() || m.done) return true;
    const int s = m.p->stage_of(bind);
    return s < m.stage || (s == m.stage && m.count > 0);
}

void Sifter::advance(Partial& m, const ChronEvent& e, std::vector<SiftResult>& out)
{
    m.last = e.index;
    if (++m.count < m.p->stages[std::size_t(m.stage)].repeat) return;
    m.count = 0;
    ++m.stage;
    int& far = furthest_[m.p->id];
    far = std::max(far, m.stage);
    if (m.stage >= static_cast<int>(m.p->stages.size())) {
        m.done = true;
        out.push_back({SiftResult::Kind::Complete, m.p, m.vars, m.var_attr});
    } else if (m.p->brewing_at > 0 && m.stage >= m.p->brewing_at && !m.brewing) {
        m.brewing = true;
        out.push_back({SiftResult::Kind::Brewing, m.p, m.vars, m.var_attr});
    }
}

std::vector<SiftResult> Sifter::feed(const ChronEvent& e)
{
    std::vector<SiftResult> out;
    if (!set_) return out;
    // the live matches: too old, broken by an unless, advanced, or (spent, each) fired again
    std::vector<Partial> keep;
    keep.reserve(pool_.size());
    for (Partial& m : pool_) {
        if (m.p->max_plays > 0 && e.index - m.start > m.p->max_plays) {
            if (m.brewing && !m.done) out.push_back({SiftResult::Kind::CalledWrong, m.p, m.vars, m.var_attr});
            continue;
        }
        bool dead = false;
        for (const PatternUnless& u : m.p->unless) {
            if (!reached(m, u.from)) continue;
            if (!u.to.empty() && (m.done || reached(m, u.to))) continue; // past its window
            if (fits(u, e, m, nullptr)) {
                dead = true;
                break;
            }
        }
        if (dead) {
            if (m.brewing && !m.done) out.push_back({SiftResult::Kind::CalledWrong, m.p, m.vars, m.var_attr});
            continue;
        }
        if (!m.done) {
            if (fits(m.p->stages[std::size_t(m.stage)], e, m, &m)) advance(m, e, out);
        } else if (m.p->each && fits(m.p->stages.back(), e, m, nullptr)) {
            m.last = e.index;
            out.push_back({SiftResult::Kind::Complete, m.p, m.vars, m.var_attr});
        }
        if (!(m.done && !lingers(*m.p))) keep.push_back(std::move(m));
    }
    pool_ = std::move(keep);
    // new matches: an event that fits a first stage, when no live match of the pattern holds the same bindings
    for (const Pattern& p : set_->patterns()) {
        Partial m;
        m.p = &p;
        m.start = e.index;
        if (!fits(p.stages.front(), e, m, &m)) continue;
        bool twin = false; // a live match whose bindings include these
        for (const Partial& o : pool_) {
            if (o.p != &p) continue;
            bool same = true;
            for (const auto& [v, x] : m.vars) {
                const auto it = o.vars.find(v);
                same = same && it != o.vars.end() && it->second == x;
            }
            twin = twin || same;
        }
        if (twin) continue;
        int& far = furthest_[p.id];
        far = std::max(far, 0);
        advance(m, e, out);
        if (m.done && !lingers(p)) continue; // finished on its first event, nothing to keep
        if (pool_.size() >= cap_) {
            pool_.erase(pool_.begin()); // the oldest goes
            ++cap_hits_;
        }
        pool_.push_back(std::move(m));
    }
    return out;
}

int Sifter::furthest(const std::string& id) const
{
    const auto it = furthest_.find(id);
    return it == furthest_.end() ? -1 : it->second;
}

} // namespace fcall
