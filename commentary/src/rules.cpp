#include "footballcall/rules.h"

#include <filesystem>
#include <fstream>
#include <limits>
#include <cctype>
#include <sstream>

#include "footballcall/json.h"
#include "footballcall/sifter.h"

namespace fcall {

using Json = JsonValue;

bool FactType::admits(double clo, double chi) const
{
    if (kind == Kind::Enum) {
        for (const auto& [n, v] : labels)
            if (v >= clo && v <= chi) return true;
        return false;
    }
    return chi >= lo && clo <= hi;
}

const double* FactType::label(const std::string& name) const
{
    for (const auto& [n, v] : labels)
        if (n == name) return &v;
    return nullptr;
}

bool Condition::holds(const Facts& f) const
{
    const auto it = f.find(key);
    const double v = it == f.end() ? 0.0 : it->second; // a fact nobody set is 0 (not said, not happened)
    return v >= lo && v <= hi;
}

double fact_for(const Rule& r, const std::string& key, const Facts& f)
{
    if (key == kSelfHeard) {
        const auto it = f.find("heard_ago:" + heard_key(r));
        return it == f.end() ? kNotHeard : it->second;
    }
    const auto it = f.find(key);
    return it == f.end() ? 0.0 : it->second;
}

double fit_of(const Rule& r, const Facts& f)
{
    if (r.fit.empty()) return kNeutralFit;
    double sum = 0;
    for (const FitFeature& x : r.fit) sum += std::max(0.0, 1.0 - std::abs(fact_for(r, x.key, f) - x.ideal) / std::max(1e-9, x.span));
    return sum / static_cast<double>(r.fit.size());
}

bool holds_for(const Rule& r, const Condition& c, const Facts& f)
{
    const double v = fact_for(r, c.key, f);
    return v >= c.lo && v <= c.hi;
}

namespace {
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

std::vector<std::string> tokens_in(const std::string& line)
{
    std::vector<std::string> out;
    for (std::size_t i = line.find('{'); i != std::string::npos; i = line.find('{', i + 1)) {
        const std::size_t e = line.find('}', i);
        if (e == std::string::npos) break;
        out.push_back(line.substr(i + 1, e - i - 1));
    }
    return out;
}
} // namespace

int RuleSet::load_json(const std::string& text, const std::string& file)
{
    Json j;
    try {
        j = Json::parse(text);
    } catch (const std::exception& e) {
        errors_.push_back(file + ": not valid JSON: " + e.what());
        return 0;
    }
    if (!j["rules"].is_array()) {
        errors_.push_back(file + ": needs a \"rules\" list");
        return 0;
    }
    const Json& fams = j["families"];
    for (std::size_t k = 0; k < fams.size(); ++k) {
        const Json& fj = fams.at(k);
        Family f;
        f.id = fj.value("id", "");
        f.rest = static_cast<int>(fj.value("rest", 0));
        const std::string pat = fj.value("pattern", "");
        if (f.id.empty() || pat.empty() || f.rest <= 0) {
            errors_.push_back(file + ": a family needs an id, a pattern and a rest (snaps)");
            continue;
        }
        try {
            f.re = std::regex(pat);
        } catch (const std::exception&) {
            errors_.push_back(file + ": family " + f.id + ": the pattern isn't a valid regex");
            continue;
        }
        families_.push_back(std::move(f));
    }
    int n = 0;
    const Json& list = j["rules"];
    for (std::size_t ri = 0; ri < list.size(); ++ri) {
        const Json& r = list.at(ri);
        Rule rule;
        rule.file = file;
        rule.id = r.value("id", "");
        const std::string where = file + " rule " + (rule.id.empty() ? "?" : rule.id);
        if (rule.id.empty()) {
            errors_.push_back(where + ": no id");
            continue;
        }
        rule.event = r.value("event", "");
        const std::string sp = r.value("speaker", "pbp");
        if (sp == "pbp") rule.speaker = Speaker::PlayByPlay;
        else if (sp == "analyst") rule.speaker = Speaker::Analyst;
        else if (sp == "referee") rule.speaker = Speaker::Referee;
        else errors_.push_back(where + ": speaker must be pbp, analyst or referee");
        rule.slot = r.value("slot", "");
        for (const auto& [key, val] : r["when"].items()) {
            Condition c;
            c.key = key;
            if (val.is_string()) { // an enum's label ("place_surface": "turf"): its number, once, here
                const FactType* t = fact_type(key);
                const double* v = t ? t->label(val.as_string()) : nullptr;
                if (!v) {
                    errors_.push_back(where + ": condition " + c.key + ": \"" + val.as_string() + "\" isn't one of its labels");
                    continue;
                }
                c.lo = c.hi = *v;
            } else if (!read_range(val, c.lo, c.hi)) {
                errors_.push_back(where + ": condition " + c.key + " must be a number, a label, true/false, [lo, hi] or {min, max}");
            }
            rule.when.push_back(c);
        }
        // booth plan 6a: "fit": {"team_games": 15} (span 8) or {"team_games": {"ideal": 15, "span": 10}}
        for (const auto& [key, val] : r["fit"].items()) {
            FitFeature x;
            x.key = key;
            if (val.is_number()) x.ideal = val.as_number();
            else if (val.is_object() && val["ideal"].is_number()) {
                x.ideal = val["ideal"].as_number();
                x.span = val.value("span", 8.0);
            } else {
                errors_.push_back(where + ": fit " + key + " must be a number or {ideal, span}");
                continue;
            }
            if (x.span <= 0) errors_.push_back(where + ": fit " + key + ": span must be above 0");
            rule.fit.push_back(x);
        }
        Response& resp = rule.response;
        const Json& lines = r["lines"];
        for (std::size_t k = 0; k < lines.size(); ++k) {
            if (lines.at(k).is_string()) resp.lines.push_back(lines.at(k).as_string());
            else errors_.push_back(where + ": every line must be a string");
        }
        resp.chance = r.value("chance", 100);
        resp.once_per_game = r.value("once_per_game", false);
        resp.survives_snap = r.value("survives_snap", false); // booth plan 7
        resp.max_per_game = r.value("max_per_game", 0);
        resp.topic = r.value("topic", "");
        resp.cooldown = r.value("cooldown", 0);
        const Json& rests = r["rests"];
        for (std::size_t k = 0; k < rests.size(); ++k) {
            if (rests.at(k).is_string() && !rests.at(k).as_string().empty()) resp.rests.push_back(rests.at(k).as_string());
            else errors_.push_back(where + ": every \"rests\" topic must be a word");
        }
        resp.priority = r.value("priority", 0);
        resp.restates = r.value("restates", "");
        resp.carries = r.value("carries", "");
        resp.then = r.value("then", "");
        const Json& says = r["says"];
        for (std::size_t k = 0; k < says.size(); ++k) {
            if (says.at(k).is_string() && !says.at(k).as_string().empty()) resp.says.push_back(says.at(k).as_string());
            else errors_.push_back(where + ": every \"says\" subject must be a word");
        }
        if (r["setup"].is_object()) {
            resp.setup_kind = r["setup"].value("kind", "");
            resp.setup_who = r["setup"].value("who", "");
            if (resp.setup_kind.empty() || resp.setup_who.empty()) errors_.push_back(where + ": a setup needs a kind and a who (a token)");
        }
        resp.pays = r.value("pays", "");
        for (const auto& [subject, variants] : r["after"].items()) {
            std::vector<std::string>& v = resp.after[subject];
            for (std::size_t k = 0; k < variants.size(); ++k) {
                if (variants.at(k).is_string()) v.push_back(variants.at(k).as_string());
                else errors_.push_back(where + ": every \"after\" line must be a string");
            }
            if (v.empty()) errors_.push_back(where + ": \"after\" " + subject + " has no lines");
        }
        for (const auto& [key, val] : r["set"].items()) {
            Response::Set st;
            st.key = key;
            if (val.is_array() && val.size() == 2 && val.at(0).is_number() && val.at(1).is_number()) {
                st.value = val.at(0).as_number();
                st.expire = static_cast<int>(val.at(1).as_number());
            } else if (val.is_number()) {
                st.value = val.as_number();
            } else if (val.is_boolean()) {
                st.value = val.as_bool() ? 1 : 0;
            } else {
                errors_.push_back(where + ": set " + st.key + " must be a value or [value, snaps]");
            }
            resp.set.push_back(st);
        }
        rules_.push_back(std::move(rule));
        ++n;
    }
    return n;
}

int RuleSet::load_dir(const std::string& dir)
{
    namespace fs = std::filesystem;
    std::vector<fs::path> files;
    std::error_code ec;
    for (const auto& e : fs::directory_iterator(dir, ec))
        if (e.is_regular_file() && e.path().extension() == ".json") files.push_back(e.path());
    // The loader checks' exceptions live beside the line files but hold no rules.
    const auto ex = std::find_if(files.begin(), files.end(), [](const fs::path& p) { return p.filename() == "check_exceptions.json"; });
    if (ex != files.end()) {
        std::ifstream in(*ex, std::ios::binary);
        std::stringstream ss;
        ss << in.rdbuf();
        load_exceptions_json(ss.str());
        files.erase(ex);
    }
    if (ec) {
        errors_.push_back(dir + ": can't read the folder");
        return 0;
    }
    std::sort(files.begin(), files.end()); // name order: stable load order on every machine
    int n = 0;
    for (const auto& p : files) {
        std::ifstream in(p, std::ios::binary);
        std::stringstream ss;
        ss << in.rdbuf();
        n += load_json(ss.str(), p.filename().string());
    }
    auto pats = std::make_shared<PatternSet>();
    pats->load_dir((std::filesystem::path(dir) / "patterns").string());
    for (const std::string& e : pats->errors()) errors_.push_back(e);
    patterns_ = std::move(pats);
    return n;
}

void RuleSet::load_exceptions_json(const std::string& text, const std::string& file)
{
    Json j;
    try {
        j = Json::parse(text);
    } catch (const std::exception& e) {
        errors_.push_back(file + ": not valid JSON: " + e.what());
        return;
    }
    const Json& list = j["exceptions"];
    if (!list.is_array()) {
        errors_.push_back(file + ": needs an \"exceptions\" list");
        return;
    }
    for (std::size_t i = 0; i < list.size(); ++i) {
        const Json& e = list.at(i);
        CheckException x{e.value("check", ""), e.value("id", ""), e.value("reason", "")};
        if (x.check.empty() || x.id.empty() || x.reason.empty()) errors_.push_back(file + ": exception " + std::to_string(i + 1) + " needs check, id and reason");
        else exceptions_.push_back(x);
    }
}

const EventDef* RuleSet::event(const std::string& name) const
{
    const auto it = events_.find(name);
    return it == events_.end() ? nullptr : &it->second;
}

bool RuleSet::fact_known(const EventDef& e, const std::string& key) const
{
    for (const std::string& f : e.facts)
        if (f == key) return true;
    for (const std::string& g : global_) {
        if (!g.empty() && g.back() == '*') {
            if (key.compare(0, g.size() - 1, g, 0, g.size() - 1) == 0) return true;
        } else if (g == key) {
            return true;
        }
    }
    return false;
}

void RuleSet::validate()
{
    std::map<std::string, int> ids;
    for (const Rule& r : rules_) {
        const std::string where = r.file + " rule " + r.id;
        if (++ids[r.id] == 2) errors_.push_back(where + ": the id is used twice");
        const EventDef* e = event(r.event);
        if (!e) {
            errors_.push_back(where + ": unknown event \"" + r.event + "\"");
            continue;
        }
        if (r.response.lines.empty()) errors_.push_back(where + ": no lines");
        for (const Condition& c : r.when)
            if (!fact_known(*e, c.key)) errors_.push_back(where + ": unknown fact \"" + c.key + "\" for " + r.event);
        for (const FitFeature& x : r.fit)
            if (!fact_known(*e, x.key)) errors_.push_back(where + ": fit on an unknown fact \"" + x.key + "\" for " + r.event);
        for (const Response::Set& s : r.response.set)
            if (!fact_known(*e, s.key)) errors_.push_back(where + ": sets \"" + s.key + "\", which isn't a memory fact (said_* / mem_*)");
        if (!r.response.setup_who.empty()) {
            bool known = false;
            for (const std::string& k : e->tokens) known = known || k == r.response.setup_who;
            if (!known) errors_.push_back(where + ": setup who {" + r.response.setup_who + "} isn't a token of " + r.event);
        }
        if (!r.response.then.empty() && !event(r.response.then)) errors_.push_back(where + ": follow-up to unknown event \"" + r.response.then + "\"");
        std::vector<const std::string*> all;
        for (const std::string& line : r.response.lines) all.push_back(&line);
        for (const auto& [subject, list] : r.response.after)
            for (const std::string& line : list) all.push_back(&line);
        for (const std::string* lp : all) {
            const std::string& line = *lp;
            for (const std::string& raw : tokens_in(line)) {
                // a team name by its place in the sentence ({off.s}, {Def.o}: booth.h, team_form): its base is the token
                std::string t = raw;
                if (const std::size_t dot = raw.find('.'); dot != std::string::npos) {
                    const std::string form = raw.substr(dot + 1);
                    if (form.size() != 1 || std::string("svotapd").find(form[0]) == std::string::npos)
                        errors_.push_back(where + ": {" + raw + "}: a team form is .s .v .o .t .a .p or .d");
                    t = raw.substr(0, dot);
                    if (!t.empty()) t[0] = char(std::tolower(static_cast<unsigned char>(t[0])));
                }
                bool known = t == "league"; // the league's name: every event (BoothInfo::league)
                for (const std::string& k : e->tokens) known = known || k == t;
                if (!known) {
                    errors_.push_back(where + ": unknown token {" + t + "} for " + r.event);
                    continue;
                }
                for (const TokenNeed& need : e->needs) {
                    if (need.token != t) continue;
                    bool ok = false;
                    for (const Condition& c : r.when) ok = ok || (c.key == need.key && c.lo >= need.lo && c.hi <= need.hi);
                    if (!ok) {
                        std::ostringstream os;
                        os << where << ": {" << t << "} needs the rule to require " << need.key << " in [" << need.lo << ", " << need.hi << "]";
                        errors_.push_back(os.str());
                    }
                }
            }
        }
    }
    if (data_checks_on_) data_checks();
}

// The data checks (Phase 1b). Each violation is (check, id): a rule's id, or the event's name for no_fallback and
// empty_event. Listed in the exceptions: let through; not listed: an error (empty_event: a warning). An exception that
// matched nothing is a warning, so the list only shrinks.
void RuleSet::data_checks()
{
    struct Violation {
        std::string check, id, what;
    };
    std::vector<Violation> found;
    // bad_value: a condition that no value of its fact can meet
    for (const Rule& r : rules_)
        for (const Condition& c : r.when)
            if (const FactType* t = fact_type(c.key); t && t->typed() && !t->admits(c.lo, c.hi)) {
                std::ostringstream os;
                os << r.file << " rule " << r.id << ": " << c.key << " in [" << c.lo << ", " << c.hi << "] can never hold";
                found.push_back({"bad_value", r.id, os.str()});
            }
    // per event: its rules, whether any is a fallback (at most one condition), whether all are the analyst's
    std::map<std::string, std::vector<const Rule*>> by_event;
    for (const Rule& r : rules_) by_event[r.event].push_back(&r);
    for (const auto& [name, def] : events_) {
        const auto it = by_event.find(name);
        if (it == by_event.end()) {
            found.push_back({"empty_event", name, "event " + name + " is declared but has no rules"});
            continue;
        }
        // optional (choose): Angle, Story, Note, Tally, Momentum, and the analyst's events; a "...Follow" is not
        bool analyst_only = true, fallback = false;
        for (const Rule* r : it->second) {
            analyst_only = analyst_only && r->speaker == Speaker::Analyst;
            fallback = fallback || r->when.size() <= 1;
        }
        const bool follow = name.size() > 6 && name.compare(name.size() - 6, 6, "Follow") == 0;
        const bool optional = !follow && (analyst_only || name == "Angle" || name == "Story" || name == "Note" || name == "Tally" || name == "Momentum" || name == "Sifted" || name == "Resume");
        if (!optional && !fallback) found.push_back({"no_fallback", name, "event " + name + " is required but has no rule of at most one condition"});
    }
    // twin_rules: the same event, speaker and conditions (they always tie)
    std::map<std::string, std::string> seen;
    for (const Rule& r : rules_) {
        std::vector<std::string> conds;
        for (const Condition& c : r.when) {
            std::ostringstream os;
            os << c.key << '=' << c.lo << ',' << c.hi;
            conds.push_back(os.str());
        }
        std::sort(conds.begin(), conds.end());
        std::string key = r.event + '|' + std::to_string(int(r.speaker));
        for (const std::string& c : conds) key += '|' + c;
        const auto [it, fresh] = seen.emplace(key, r.id);
        if (!fresh) found.push_back({"twin_rules", r.id, r.file + " rule " + r.id + ": the same event, speaker and conditions as " + it->second});
    }
    // no_repeatable_story (booth plan 4c, Hades' pattern): each Story family (its rules with one `story` value) keeps
    // a rule that can come back - not once a game, no game cap, and not held back by a `said_...` mark it sets itself -
    // so a family whose limited lines are used up still has something to say. A warning.
    std::map<int, std::pair<int, int>> families; // story value -> (rules, repeatable rules)
    for (const Rule& r : rules_) {
        if (r.event != "Story") continue;
        int story = -1;
        for (const Condition& c : r.when)
            if (c.key == "story" && c.lo == c.hi) story = static_cast<int>(c.lo);
        if (story < 0) continue;
        bool limited = r.response.once_per_game || r.response.max_per_game > 0;
        for (const Response::Set& st : r.response.set)
            for (const Condition& c : r.when)
                limited = limited || (c.key == st.key && st.key.rfind("said_", 0) == 0 && !(st.value >= c.lo && st.value <= c.hi));
        auto& fam = families[story];
        ++fam.first;
        fam.second += !limited;
    }
    for (const auto& [story, fam] : families)
        if (fam.second == 0)
            found.push_back({"no_repeatable_story", "story " + std::to_string(story),
                             "Story family story=" + std::to_string(story) + ": all " + std::to_string(fam.first) +
                                 " rules are limited (once, a game cap, or a said_ mark they set); add one that can repeat"});
    std::vector<char> used(exceptions_.size(), 0);
    for (const Violation& v : found) {
        bool excused = false;
        for (std::size_t i = 0; i < exceptions_.size(); ++i)
            if (exceptions_[i].check == v.check && exceptions_[i].id == v.id) excused = true, used[i] = 1;
        if (excused) continue;
        (v.check == "empty_event" || v.check == "no_repeatable_story" ? warnings_ : errors_).push_back(v.check + ": " + v.what);
    }
    for (std::size_t i = 0; i < exceptions_.size(); ++i)
        if (!used[i]) warnings_.push_back("check_exceptions.json: " + exceptions_[i].check + " " + exceptions_[i].id + " no longer applies (remove it)");
}

std::vector<const Rule*> RuleSet::for_event(const std::string& event) const
{
    std::vector<const Rule*> out;
    for (const Rule& r : rules_)
        if (r.event == event) out.push_back(&r);
    return out;
}

void Memory::add_to(Facts& f, int snap) const
{
    for (const auto& [k, v] : facts_)
        if (v.expire == 0 || v.expire > snap) f[k] = v.value;
}

int Memory::uses(const std::string& rule) const
{
    const auto it = uses_.find(rule);
    return it == uses_.end() ? 0 : it->second;
}

int Memory::last_used(const std::string& rule) const
{
    const auto it = last_.find(rule);
    return it == last_.end() ? kNever : it->second;
}

int Memory::topic_last(const std::string& topic) const
{
    const auto it = topic_.find(topic);
    return it == topic_.end() ? kNever : it->second;
}

void Memory::used(const Rule& r, int snap)
{
    ++uses_[r.id];
    last_[r.id] = snap;
    if (!r.response.topic.empty()) topic_[r.response.topic] = snap;
    for (const std::string& t : r.response.rests) topic_[t] = snap;
}

namespace {
bool long_line(const std::string& raw)
{
    const std::string s = plain_teams(raw); // "{off.s}" counts as the two words it says
    int words = 1;
    for (char c : s) words += c == ' ';
    return words >= Memory::kWornWords;
}
std::string worn_key(const Rule& r, int v) { return r.id + "|" + std::to_string(v); }
} // namespace

bool Memory::spent(const Rule& r) const
{
    for (std::size_t i = 0; i < r.response.lines.size(); ++i)
        if (!long_line(r.response.lines[i]) || !worn_.count(worn_key(r, int(i)))) return false;
    return true;
}

Memory::Deal Memory::deal_variant(const Rule& r, const std::function<bool(int)>& avoid) const
{
    return deal_from(r.id, r.response.lines, avoid);
}

Memory::Deal Memory::deal_after_variant(const Rule& r, const std::string& subject, const std::function<bool(int)>& avoid) const
{
    return deal_from(r.id + "|after:" + subject, r.response.after.at(subject), avoid);
}

void Memory::take(const Deal& d)
{
    bags_[d.key] = d.bag;
    cycles_[d.key] = d.cycle;
    if (!d.worn.empty()) worn_.insert(d.worn);
}

// The next variant from a copy of the bag (booth plan 1e): take() makes it so.
Memory::Deal Memory::deal_from(const std::string& key, const std::vector<std::string>& lines, const std::function<bool(int)>& avoid) const
{
    Deal d;
    d.key = key;
    if (const auto it = bags_.find(key); it != bags_.end()) d.bag = it->second;
    if (const auto it = cycles_.find(key); it != cycles_.end()) d.cycle = it->second;
    std::vector<int>& bag = d.bag;
    const int n = static_cast<int>(lines.size());
    auto wkey = [&](int i) { return key + "|" + std::to_string(i); };
    auto fresh = [&](int i) { return !long_line(lines[std::size_t(i)]) || !worn_.count(wkey(i)); };
    for (int round = 0; round < 2; ++round) {
        while (!bag.empty() && !fresh(bag.back())) bag.pop_back();
        if (!bag.empty()) break;
        for (int i = 0; i < n; ++i)
            if (fresh(i)) bag.push_back(i);
        // this bag's own draw (booth plan 1d): the game's seed, the bag, which refill
        fsim::Pcg32 rng(draw_hash(seed_, "bag|" + key + "|" + std::to_string(d.cycle++)));
        for (int i = int(bag.size()) - 1; i > 0; --i)
            std::swap(bag[std::size_t(i)], bag[std::size_t(rng.next_below(static_cast<std::uint32_t>(i + 1)))]);
    }
    if (bag.empty()) return d; // (spent rules aren't candidates)
    if (avoid && avoid(bag.back())) // a resting family: the next fresh one in the bag goes first
        for (std::size_t i = bag.size(); i-- > 0;)
            if (!avoid(bag[i])) {
                std::swap(bag[i], bag.back());
                break;
            }
    if (avoid && avoid(bag.back())) // nothing fresh left in this round of the bag: a fresh line from outside it
        for (int i = 0; i < n; ++i)
            if (fresh(i) && !avoid(i)) {
                d.v = i;
                if (long_line(lines[std::size_t(i)])) d.worn = wkey(i);
                return d;
            }
    d.v = bag.back();
    bag.pop_back();
    if (long_line(lines[std::size_t(d.v)])) d.worn = wkey(d.v);
    return d;
}

std::string link_of(const Rule& r, const Facts& query)
{
    for (const auto& [subject, list] : r.response.after) {
        const auto it = query.find("after_" + subject);
        if (it != query.end() && it->second == 1) return subject;
    }
    return "";
}

std::vector<const Rule*> candidates(const RuleSet& rules, const std::string& event, const Facts& query, const Memory& mem, int snap)
{
    std::vector<const Rule*> out;
    for (const Rule* r : rules.for_event(event)) {
        const Response& p = r->response;
        if (p.lines.empty()) continue;
        if (!p.restates.empty()) { // the line just before said this already (review 2026-12-08, 4d)
            const auto it = query.find("prev_restates_" + p.restates);
            if (it != query.end() && it->second == 1) continue;
        }
        if (p.once_per_game && mem.uses(r->id) > 0) continue;
        if (p.max_per_game > 0 && mem.uses(r->id) >= p.max_per_game) continue;
        if (mem.spent(*r)) continue;
        if (!p.topic.empty() && p.cooldown > 0) {
            const int t = mem.topic_last(p.topic);
            if (t != Memory::kNever && snap - t < p.cooldown) continue;
        }
        bool ok = true;
        for (const Condition& c : r->when) ok = ok && holds_for(*r, c, query);
        if (ok) out.push_back(r);
    }
    std::stable_sort(out.begin(), out.end(), [&](const Rule* a, const Rule* b) { return score_of(*a, query) > score_of(*b, query); });
    return out;
}

} // namespace fcall
