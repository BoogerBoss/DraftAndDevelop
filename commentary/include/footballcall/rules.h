#pragma once

// The booth's rule database (#110 C2), after Valve's dialogue rules (Ruskin, GDC 2012) and OOTP's text engine:
// a query is every fact at once; a rule is a list of conditions (a range on one fact) that must all hold; the rule
// that holds with the most conditions wins (ties: the least recently used, then a seeded roll). A rule's response
// holds its variants (a shuffle bag: each once before any repeats), how often it may speak, a topic that rests
// after it speaks, facts it writes back, and a follow-up for the other speaker. Rules and lines are data
// (data/commentary/*.json); see data/commentary/README.md for the format and every fact and token.

#include <algorithm>
#include <cstdint>
#include <cctype>
#include <functional>
#include <map>
#include <memory>
#include <regex>
#include <set>
#include <string>
#include <vector>

#include "footballcall/words.h"
#include "footballsim/rng.h"

namespace fcall {

class PatternSet; // footballcall/sifter.h (booth plan 5)

using Facts = std::map<std::string, double>;
using Tokens = std::map<std::string, std::string>;

enum class Speaker : std::uint8_t { PlayByPlay, Analyst, Referee }; // the referee: his announcement on a flag (P11)

struct Condition {
    std::string key;
    double lo = 0, hi = 0; // inclusive
    bool holds(const Facts& f) const;
};

struct Response {
    std::vector<std::string> lines;
    int chance = 100;            // % it speaks when it wins (below 100: sometimes silence)
    bool once_per_game = false;
    // Booth plan 7: an optional line about this play that the 3D ticker still shows after the next snap starts
    // (most optional lines are dropped then: a line about play N never starts after play N+1 snaps).
    bool survives_snap = false;
    int max_per_game = 0;        // 0 = no cap
    std::string topic;           // a topic rests `cooldown` snaps once any rule on it speaks
    int cooldown = 0;
    std::vector<std::string> rests; // more topics this line covers: they rest too, without holding this rule back
    // What this line restates (review 2026-12-08, 4d): a rule with a tag doesn't speak right after a line (the same
    // snap) that carried the same tag ("Third down, and..." after a set-up that said third down).
    std::string restates;
    std::string carries; // a tag the line carries without being held back by it (the referee's call: the yards)
    int priority = 0;            // added to the rule's score (a hierarchy step, used sparingly)
    struct Set {
        std::string key;
        double value = 1;
        int expire = 0;          // snaps it lasts (0: the rest of the game)
    };
    std::vector<Set> set;
    std::string then;            // a follow-up event, looked up when this line ends
    // The line link (voice bible: a line answers the line before it). `says`: the subjects this line leaves on the
    // table ("turnovers", "streak", ...). `after`: variants that pick a subject up, by naming it, said instead of
    // `lines` when the line just before (same snap, nothing cut between) said that subject. Without it the plain
    // lines play, so a rule still stands when its setup was cut.
    std::vector<std::string> says;
    std::map<std::string, std::vector<std::string>> after;
    // Setups and payoffs (voice bible: pay off what was set up). `setup_kind` + `setup_who` (a token naming the man
    // or the team the setup is about): saying this line opens a setup the booth watches the rest of the game
    // ("tested": a replacement the other side will go after; "hurt": a man playing through an injury; "crowd": the
    // home crowd's noise). `pays`: this line pays off that kind (the booth counts it; two payoffs a setup at most).
    std::string setup_kind, setup_who, pays;
};

// Booth plan 6a, after SCoReS: a story's ideal state, one fact at a time. Closeness = 1 - |value - ideal| / span,
// at least 0; a rule's fit is the mean over its features. It ranks only rules tied on score.
struct FitFeature {
    std::string key;
    double ideal = 0, span = 8; // (SCoReS's inning feature: (8 - |g - s|) / 8)
};

struct Rule {
    std::string id, event, file;
    std::vector<FitFeature> fit; // empty: no ideal (neutral, kNeutralFit)
    Speaker speaker = Speaker::PlayByPlay;
    std::string slot;            // where it goes in the snap (set-up, live, result, analyst, segment)
    std::vector<Condition> when;
    Response response;
    int score() const { return static_cast<int>(when.size()) + response.priority; }
};

// A rule's own facts (booth plan 4b, callbacks to itself): `self.games_since_heard` is the weeks since this rule last
// aired, this season ("turf again here"). A rule with a topic shares that memory with the topic's other rules (so
// "a safety again" can follow last week's plain safety call). The booth puts it in the query as
// "heard_ago:<heard_key>"; not there: 99 (not heard this season). Every other key reads the query as it is.
inline const std::string kSelfHeard = "self.games_since_heard";
constexpr double kNotHeard = 99;
inline std::string heard_key(const Rule& r) { return r.response.topic.empty() ? r.id : "topic:" + r.response.topic; }
double fact_for(const Rule& r, const std::string& key, const Facts& f);
bool holds_for(const Rule& r, const Condition& c, const Facts& f);
// Booth plan 6a/6b: how well a rule's ideal state fits the moment (0..1); a rule without one is neutral. Among tied
// rules the best fit wins (only when one of them has a fit). A winner with a fit below the floor stays quiet on an
// optional event ("silence is its normal answer when nothing fits").
constexpr double kNeutralFit = 0.5;
constexpr double kFitFloor = 0.25;
double fit_of(const Rule& r, const Facts& f);

// What an event's queries carry: the facts a rule may test and the tokens a line may use. A token can need a
// condition (e.g. {catcher} only on a rule that requires completed = 1), so a line never names someone who isn't
// there.
struct TokenNeed {
    std::string token, key;
    double lo = 1, hi = 1;
};
struct EventDef {
    std::string name;
    std::vector<std::string> facts, tokens; // each fact's type: RuleSet::fact_type (a name means the same on every event)
    std::vector<TokenNeed> needs;
};

// What a fact's number means (booth plan, Phase 1a). Int: a count or measure, in [lo, hi] when a range is known (an
// untyped fact is Int with no range); Bool: 0 or 1; Enum: one of its labels, each a number ("turf" = 2). A rule may
// write a label instead of its number ("place_surface": "turf"); the loader turns it into the number once, so the
// booth's runtime never sees a label.
struct FactType {
    enum class Kind : std::uint8_t { Int, Bool, Enum };
    Kind kind = Kind::Int;
    double lo = -1e300, hi = 1e300;
    std::vector<std::pair<std::string, double>> labels;
    static FactType boolean() { FactType t; t.kind = Kind::Bool; t.lo = 0; t.hi = 1; return t; }
    static FactType range(double lo, double hi) { FactType t; t.lo = lo; t.hi = hi; return t; }
    static FactType enumeration(std::vector<std::pair<std::string, double>> labels)
    {
        FactType t;
        t.kind = Kind::Enum;
        t.labels = std::move(labels);
        t.lo = 1e300;
        t.hi = -1e300;
        for (const auto& [n, v] : t.labels) t.lo = std::min(t.lo, v), t.hi = std::max(t.hi, v);
        return t;
    }
    bool typed() const { return kind != Kind::Int || lo > -1e300 || hi < 1e300; }
    // Can a condition [lo, hi] ever hold for this fact? (an enum: it takes in at least one label)
    bool admits(double clo, double chi) const;
    const double* label(const std::string& name) const;
};

// A loader check's exception (data/commentary/check_exceptions.json): a known violation, kept with its reason so the
// check can be on for everything else. The list may only shrink: an exception that no longer applies is a warning.
struct CheckException {
    std::string check, id, reason;
};

// The subject of the line just before that this rule picks up: the first of its `after` subjects the query marks
// (after_<subject> = 1), or "". A rule that links scores one more (it answers the line before).
std::string link_of(const Rule& r, const Facts& query);
inline int score_of(const Rule& r, const Facts& query) { return r.score() + (link_of(r, query).empty() ? 0 : 1); }

class RuleSet {
public:
    // Every event the booth raises, with its facts and tokens (booth.cpp declares them).
    void declare(const EventDef& e) { events_[e.name] = e; }
    // Facts any event's rules may test (memory, angles, situation): exact keys, or prefixes ending in '*'.
    void declare_global_facts(const std::vector<std::string>& keys) { global_.insert(global_.end(), keys.begin(), keys.end()); }
    // A fact's type (Phase 1a); a fact never typed is Int with no range. A family: one template, applied to every
    // prefix ("qb" + "rookie" -> qb_rookie), as the person families (qb_, carrier_, ...) are declared.
    void declare_fact_type(const std::string& name, const FactType& t) { types_[name] = t; }
    void declare_family(const std::vector<std::string>& prefixes, const std::vector<std::pair<std::string, FactType>>& tmpl)
    {
        for (const std::string& p : prefixes)
            for (const auto& [n, t] : tmpl) types_[p + "_" + n] = t;
    }
    const FactType* fact_type(const std::string& name) const
    {
        const auto it = types_.find(name);
        return it == types_.end() ? nullptr : &it->second;
    }
    const std::map<std::string, FactType>& fact_types() const { return types_; }
    // The loader checks' exceptions (check_exceptions.json; load_dir reads it): JSON {"exceptions": [{check, id, reason}]}.
    void load_exceptions_json(const std::string& text, const std::string& file = "check_exceptions.json");
    // Loads one file's rules (JSON text); problems go to errors(). Returns the rules loaded.
    int load_json(const std::string& text, const std::string& file);
    // Loads every *.json in a directory, in name order; and the story patterns in its patterns/ folder (booth plan 5).
    int load_dir(const std::string& dir);
    const PatternSet* patterns() const { return patterns_.get(); }
    void set_patterns(std::shared_ptr<const PatternSet> p) { patterns_ = std::move(p); }
    // Checks every rule against the declared events: known event, known facts, tokens it may use, at least one line.
    // Then the data checks (Phase 1b): bad_value (a condition no value of its fact can meet), no_fallback (a required
    // event without a rule of at most one condition), twin_rules (two rules on one event and speaker with the same
    // conditions), empty_event (a declared event with no rules; a warning). A violation listed in the exceptions is
    // let through; one that isn't is an error.
    void validate();
    const std::vector<std::string>& errors() const { return errors_; }
    const std::vector<std::string>& warnings() const { return warnings_; }
    // The data checks run when on: load_rules (the line files) turns them on; small test sets leave them off unless
    // they test them.
    void set_data_checks(bool on) { data_checks_on_ = on; }
    const std::vector<Rule>& rules() const { return rules_; }
    std::vector<const Rule*> for_event(const std::string& event) const;
    const EventDef* event(const std::string& name) const;

    // Phrase families (review 2026-12-08, 4b/4c): a pattern a line's text can match ("If I'm the", "Watch ...", one
    // analysis idea), and how many snaps the family rests once a line in it is said. A variant in a resting family
    // isn't picked while anything else fits. From a file's "families" list.
    struct Family {
        std::string id;
        std::regex re;
        int rest = 0;
    };
    const std::vector<Family>& families() const { return families_; }

private:
    std::shared_ptr<const PatternSet> patterns_;
    bool fact_known(const EventDef& e, const std::string& key) const;
    std::vector<Family> families_;
    std::vector<Rule> rules_;
    std::map<std::string, EventDef> events_;
    std::vector<std::string> global_;
    std::vector<std::string> errors_, warnings_;
    std::map<std::string, FactType> types_;
    std::vector<CheckException> exceptions_;
    bool data_checks_on_ = false;
    void data_checks();
};

// Per-draw seeds (booth plan 1d): every random draw the booth makes is seeded from a stable key, never from a
// shared stream, so a change moves only its own lines. A fixed, platform-independent hash: FNV-1a over the seed's
// eight bytes and the key's bytes, then splitmix64's finalizer.
inline std::uint64_t draw_hash(std::uint64_t seed, const std::string& key)
{
    std::uint64_t h = 0xcbf29ce484222325ULL;
    for (int i = 0; i < 8; ++i) {
        h ^= (seed >> (8 * i)) & 0xffu;
        h *= 0x100000001b3ULL;
    }
    for (const char c : key) {
        h ^= static_cast<unsigned char>(c);
        h *= 0x100000001b3ULL;
    }
    h ^= h >> 30;
    h *= 0xbf58476d1ce4e5b9ULL;
    h ^= h >> 27;
    h *= 0x94d049bb133111ebULL;
    h ^= h >> 31;
    return h;
}
// A uniform draw in [0, bound) for a key (bound > 0).
inline std::uint32_t draw_below(std::uint64_t seed, const std::string& key, std::uint32_t bound)
{
    fsim::Pcg32 r(draw_hash(seed, key));
    return r.next_below(bound);
}

// Where a choice is made, independent of what the booth said before it: the game's seed, the record it is about (the
// sim's events, counted), the event, and how deep in follow-ups ("then") it is.
struct DrawKey {
    std::uint64_t seed = 0;
    int index = 0;
    std::string event;
    int depth = 0;
    std::string key(const char* purpose) const
    {
        return std::string(purpose) + "|" + std::to_string(index) + "|" + event + "|" + std::to_string(depth);
    }
};

// What the booth has said: per-rule use (shuffle bags, counts, last snap), topics, written-back facts.
class Memory {
public:
    // The game's seed, for the shuffle bags' draws (each bag's shuffle: hash(seed, bag, refill)).
    void set_seed(std::uint64_t seed) { seed_ = seed; }
    void set(const std::string& key, double value, int expire_snap) { facts_[key] = {value, expire_snap}; }
    void add_to(Facts& f, int snap) const; // live facts into a query
    int uses(const std::string& rule) const;
    // The open's lines are said at snap -1, so "never" is its own value, below every snap.
    static constexpr int kNever = -1000000;
    int last_used(const std::string& rule) const;  // snap, kNever never
    int topic_last(const std::string& topic) const;  // snap, kNever never
    void used(const Rule& r, int snap);
    // The next variant of a rule (a shuffle bag). A long variant (kWornWords words or more) is said once a game
    // (reviews 2026-12-01: one analyst paragraph six times in a game); spent() when a rule has nothing left to say.
    // `avoid` (optional): a variant to pass over while the bag holds another (a resting phrase family).
    // Booth plan 1e (commit only what plays): dealing changes nothing; take() deals it for real, once the line is said.
    struct Deal {
        std::string key;      // the bag
        std::vector<int> bag; // the bag after the deal
        int cycle = 0;        // its refills after the deal
        int v = 0;            // the variant dealt
        std::string worn;     // a long line said ("" none)
    };
    Deal deal_variant(const Rule& r, const std::function<bool(int)>& avoid = {}) const;
    // The same for a rule's `after` variants on one subject (their own shuffle bag).
    Deal deal_after_variant(const Rule& r, const std::string& subject, const std::function<bool(int)>& avoid = {}) const;
    void take(const Deal& d);
    // Phrase families: the snap a family was last said (kNever never).
    int family_last(const std::string& id) const
    {
        const auto it = family_last_.find(id);
        return it == family_last_.end() ? kNever : it->second;
    }
    void family_used(const std::string& id, int snap) { family_last_[id] = snap; }
    bool spent(const Rule& r) const;
    static constexpr int kWornWords = 14;

private:
    Deal deal_from(const std::string& key, const std::vector<std::string>& lines, const std::function<bool(int)>& avoid) const;
    std::uint64_t seed_ = 0;
    std::map<std::string, int> cycles_; // each bag's refills so far
    std::map<std::string, int> family_last_;
    struct Fact {
        double value = 0;
        int expire = 0; // the snap it ends (0: never)
    };
    std::map<std::string, Fact> facts_;
    std::map<std::string, int> uses_, last_, topic_;
    std::map<std::string, std::vector<int>> bags_;
    std::set<std::string> worn_; // "rule|variant" of long lines already said
};

// A chosen line.
struct Pick {
    const Rule* rule = nullptr;
    std::string text;
    int score = 0;
    std::string link;            // the subject it picked up from the line before ("" none)
    int variant = -1;            // which of the rule's lines (of its `after` lines when linked) was dealt (tools: the golden set)
    std::string raw;             // the dealt line before its tokens are filled
    Memory::Deal deal;           // what commit() takes from the shuffle bag
    explicit operator bool() const { return rule != nullptr; }
};

// The best rule for an event that holds and isn't resting; its next variant, its tokens filled. Records the use and
// writes back its facts. An empty pick is silence (nothing fits, or the winner's chance roll said no).
// `fill` turns a token name into its words (booth: names on first mention in full, numbers spotted ...).
template <class Fill>
Pick choose(const RuleSet& rules, const std::string& event, const Facts& query, Memory& mem, const DrawKey& draw, int snap, Fill&& fill);

// A line's template with its team form tokens read back as written before them ({Off.s} -> "The {off}", {off.d} ->
// "{off}"), for the patterns that look at templates (the phrase families).
inline std::string plain_teams(const std::string& raw)
{
    static const std::regex form(R"(\{([A-Za-z_]+)\.([svotapd])\})");
    if (raw.find('.') == std::string::npos) return raw;
    std::string out;
    auto it = std::sregex_iterator(raw.begin(), raw.end(), form);
    std::size_t last = 0;
    for (; it != std::sregex_iterator(); ++it) {
        const std::smatch& m = *it;
        out.append(raw, last, static_cast<std::size_t>(m.position(0)) - last);
        std::string base = m[1].str();
        const bool cap = std::isupper(static_cast<unsigned char>(base[0])) != 0;
        base[0] = char(std::tolower(static_cast<unsigned char>(base[0])));
        if (m[2].str() != "d") out += cap ? "The " : "the ";
        out += "{" + base + "}";
        last = static_cast<std::size_t>(m.position(0) + m.length(0));
    }
    out.append(raw, last, std::string::npos);
    return out;
}

// Replaces each {token} in a line using fill(token).
template <class Fill>
std::string fill_line(const std::string& line, Fill&& fill)
{
    std::string out;
    out.reserve(line.size() + 16);
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == '{') {
            const std::size_t e = line.find('}', i);
            if (e != std::string::npos) {
                out += fill(line.substr(i + 1, e - i - 1));
                i = e;
                continue;
            }
        }
        out += line[i];
    }
    return out;
}

// The rules for an event that hold now and aren't resting or used up, best first (used by choose, and by tools
// that explain a pick).
std::vector<const Rule*> candidates(const RuleSet& rules, const std::string& event, const Facts& query, const Memory& mem, int snap);

// Booth plan 2a (the decision log): what select() saw - the candidates in score order, how many shared the top score
// and how many of those were least recently used (the tiebreak's draw), the rule that won the score (also when its
// chance roll then said no), and why nothing was said: "none" (nothing fits), "resting" (an optional event with every
// line resting), "chance" (the winner's roll), "worn" (only resting lines left). Empty: a line was picked.
struct SelectTrace {
    std::vector<double> fits; // each candidate's fit (booth plan 6a), when any candidate has one
    std::vector<const Rule*> candidates;
    int tie = 0, pool = 0;
    const Rule* winner = nullptr;
    std::string silent;
};

// Booth plan 1e (commit only what plays): select() changes nothing (the rule, its variant dealt from a copy of the bag,
// the raw line); commit() records it (the use, its topic and rests, its phrase families, its written-back facts, the
// bag) and is called only for a line that is said. A line chosen and then dropped leaves no trace.
// Optional lines (the analyst, angles, stories, notes, tallies, momentum, sifted stories, a resumed story): silence
// is fine, and the 3D ticker drops one still waiting when the next snap starts (booth plan 7). An answer to a hand-off
// (a "...Follow" event) still speaks: the question was asked.
inline bool optional_line(const std::string& event, Speaker speaker)
{
    const bool follow = event.size() > 6 && event.compare(event.size() - 6, 6, "Follow") == 0;
    return !follow && (speaker == Speaker::Analyst || event == "Angle" || event == "Story" || event == "Note" || event == "Tally" ||
                       event == "Momentum" || event == "Sifted" || event == "Resume");
}

inline Pick select(const RuleSet& rules, const std::string& event, const Facts& query, const Memory& mem, const DrawKey& draw, int snap,
                   SelectTrace* trace = nullptr)
{
    const std::vector<const Rule*> c = candidates(rules, event, query, mem, snap);
    SelectTrace none;
    SelectTrace& tr = trace ? *trace : none;
    if (trace) {
        tr.candidates = c;
        bool fitted = false;
        for (const Rule* r : c) fitted = fitted || !r->fit.empty();
        if (fitted)
            for (const Rule* r : c) tr.fits.push_back(fit_of(*r, query));
    }
    tr.silent = "none";
    if (c.empty()) return {};
    // A line in a resting phrase family (review 2026-12-08, 4b): passed over while anything else fits.
    auto resting = [&](const std::string& raw) {
        for (const RuleSet::Family& f : rules.families())
            if (snap - mem.family_last(f.id) < f.rest && std::regex_search(plain_teams(raw), f.re)) return true;
        return false;
    };
    auto lines_of = [&](const Rule& r) -> const std::vector<std::string>& {
        const std::string l = link_of(r, query);
        return l.empty() ? r.response.lines : r.response.after.at(l);
    };
    auto fresh = [&](const Rule& r) {
        for (const std::string& raw : lines_of(r))
            if (!resting(raw)) return true;
        return false;
    };
    // The top score's rules: least recently used first, then a roll. A rule with every line resting drops out while
    // another rule (at any score) has a fresh one.
    std::vector<const Rule*> live;
    for (const Rule* r : c)
        if (fresh(*r)) live.push_back(r);
    // Nothing fresh: a call the snap needs (the live call, the result, the flag) still gets said, from a resting line
    // if it must; anything else (the analyst, an angle, a story) waits its rest out in silence.
    const bool optional = optional_line(event, c.front()->speaker);
    tr.silent = "resting";
    if (live.empty() && optional) return {};
    const std::vector<const Rule*>& from = live.empty() ? c : live;
    const int top = score_of(*from.front(), query);
    std::vector<const Rule*> best;
    for (const Rule* r : from)
        if (score_of(*r, query) == top) best.push_back(r);
    // Booth plan 6a: the tied rules' best fit, when any of them declares an ideal state
    bool fitted = false;
    for (const Rule* r : best) fitted = fitted || !r->fit.empty();
    if (fitted && best.size() > 1) {
        double hi = 0;
        for (const Rule* r : best) hi = std::max(hi, fit_of(*r, query));
        std::vector<const Rule*> fit_best;
        for (const Rule* r : best)
            if (fit_of(*r, query) >= hi - 1e-9) fit_best.push_back(r);
        best.swap(fit_best);
    }
    int oldest = 1 << 30;
    for (const Rule* r : best) oldest = std::min(oldest, mem.last_used(r->id));
    std::vector<const Rule*> pool;
    for (const Rule* r : best)
        if (mem.last_used(r->id) == oldest) pool.push_back(r);
    const Rule* win = pool[pool.size() == 1 ? 0 : draw_below(draw.seed, draw.key("tiebreak"), static_cast<std::uint32_t>(pool.size()))];
    tr.tie = static_cast<int>(best.size());
    tr.pool = static_cast<int>(pool.size());
    tr.winner = win;
    tr.silent = "fit"; // booth plan 6b
    if (optional && !win->fit.empty() && fit_of(*win, query) < kFitFloor) return {};
    tr.silent = "chance";
    if (win->response.chance < 100 && static_cast<int>(draw_below(draw.seed, draw.key("chance"), 100)) >= win->response.chance) return {};
    const std::string link = link_of(*win, query);
    const std::vector<std::string>& lines = link.empty() ? win->response.lines : win->response.after.at(link);
    auto avoid = [&](int i) { return resting(lines[static_cast<std::size_t>(i)]); };
    Memory::Deal d = link.empty() ? mem.deal_variant(*win, avoid) : mem.deal_after_variant(*win, link, avoid);
    tr.silent = "worn";
    if (optional && avoid(d.v)) return {}; // only resting lines left that aren't worn out: the analyst waits
    tr.silent.clear();
    Pick p;
    p.rule = win;
    p.score = top;
    p.link = link;
    p.variant = d.v;
    p.raw = lines[static_cast<std::size_t>(d.v)];
    p.deal = std::move(d);
    return p;
}

inline void commit(const RuleSet& rules, Memory& mem, const Pick& p, int snap)
{
    mem.take(p.deal);
    mem.used(*p.rule, snap);
    for (const RuleSet::Family& f : rules.families())
        if (std::regex_search(plain_teams(p.raw), f.re)) mem.family_used(f.id, snap);
    for (const Response::Set& s : p.rule->response.set) mem.set(s.key, s.value, s.expire > 0 ? snap + s.expire : 0);
}

// select, commit and fill in one (tools and tests: a line that is always said).
template <class Fill>
Pick choose(const RuleSet& rules, const std::string& event, const Facts& query, Memory& mem, const DrawKey& draw, int snap, Fill&& fill)
{
    Pick p = select(rules, event, query, mem, draw, snap);
    if (!p) return p;
    commit(rules, mem, p, snap);
    p.text = capitalise(fill_line(p.raw, fill));
    return p;
}

} // namespace fcall
