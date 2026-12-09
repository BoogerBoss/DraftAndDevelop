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
#include <regex>
#include <set>
#include <string>
#include <vector>

#include "footballcall/words.h"
#include "footballsim/rng.h"

namespace fcall {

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

struct Rule {
    std::string id, event, file;
    Speaker speaker = Speaker::PlayByPlay;
    std::string slot;            // where it goes in the snap (set-up, live, result, analyst, segment)
    std::vector<Condition> when;
    Response response;
    int score() const { return static_cast<int>(when.size()) + response.priority; }
};

// What an event's queries carry: the facts a rule may test and the tokens a line may use. A token can need a
// condition (e.g. {catcher} only on a rule that requires completed = 1), so a line never names someone who isn't
// there.
struct TokenNeed {
    std::string token, key;
    double lo = 1, hi = 1;
};
struct EventDef {
    std::string name;
    std::vector<std::string> facts, tokens;
    std::vector<TokenNeed> needs;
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
    // Loads one file's rules (JSON text); problems go to errors(). Returns the rules loaded.
    int load_json(const std::string& text, const std::string& file);
    // Loads every *.json in a directory, in name order.
    int load_dir(const std::string& dir);
    // Checks every rule against the declared events: known event, known facts, tokens it may use, at least one line.
    void validate();
    const std::vector<std::string>& errors() const { return errors_; }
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
    bool fact_known(const EventDef& e, const std::string& key) const;
    std::vector<Family> families_;
    std::vector<Rule> rules_;
    std::map<std::string, EventDef> events_;
    std::vector<std::string> global_;
    std::vector<std::string> errors_;
};

// What the booth has said: per-rule use (shuffle bags, counts, last snap), topics, written-back facts.
class Memory {
public:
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
    int next_variant(const Rule& r, fsim::Pcg32& rng, const std::function<bool(int)>& avoid = {});
    // The same for a rule's `after` variants on one subject (their own shuffle bag).
    int next_after_variant(const Rule& r, const std::string& subject, fsim::Pcg32& rng, const std::function<bool(int)>& avoid = {});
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
    int next_from(const std::string& key, const std::vector<std::string>& lines, fsim::Pcg32& rng, const std::function<bool(int)>& avoid);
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
    explicit operator bool() const { return rule != nullptr; }
};

// The best rule for an event that holds and isn't resting; its next variant, its tokens filled. Records the use and
// writes back its facts. An empty pick is silence (nothing fits, or the winner's chance roll said no).
// `fill` turns a token name into its words (booth: names on first mention in full, numbers spotted ...).
template <class Fill>
Pick choose(const RuleSet& rules, const std::string& event, const Facts& query, Memory& mem, fsim::Pcg32& rng, int snap, Fill&& fill);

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

template <class Fill>
Pick choose(const RuleSet& rules, const std::string& event, const Facts& query, Memory& mem, fsim::Pcg32& rng, int snap, Fill&& fill)
{
    const std::vector<const Rule*> c = candidates(rules, event, query, mem, snap);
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
    // (an answer to a hand-off, a "...Follow" event, still speaks: the question was asked)
    const bool follow = event.size() > 6 && event.compare(event.size() - 6, 6, "Follow") == 0;
    const bool optional = !follow && (c.front()->speaker == Speaker::Analyst || event == "Angle" || event == "Story" ||
                                      event == "Note" || event == "Tally" || event == "Momentum");
    if (live.empty() && optional) return {};
    const std::vector<const Rule*>& from = live.empty() ? c : live;
    const int top = score_of(*from.front(), query);
    std::vector<const Rule*> best;
    for (const Rule* r : from)
        if (score_of(*r, query) == top) best.push_back(r);
    int oldest = 1 << 30;
    for (const Rule* r : best) oldest = std::min(oldest, mem.last_used(r->id));
    std::vector<const Rule*> pool;
    for (const Rule* r : best)
        if (mem.last_used(r->id) == oldest) pool.push_back(r);
    const Rule* win = pool[pool.size() == 1 ? 0 : rng.next_below(static_cast<std::uint32_t>(pool.size()))];
    if (win->response.chance < 100 && static_cast<int>(rng.next_below(100)) >= win->response.chance) return {};
    const std::string link = link_of(*win, query);
    const std::vector<std::string>& lines = link.empty() ? win->response.lines : win->response.after.at(link);
    auto avoid = [&](int i) { return resting(lines[static_cast<std::size_t>(i)]); };
    const int v = link.empty() ? mem.next_variant(*win, rng, avoid) : mem.next_after_variant(*win, link, rng, avoid);
    if (optional && avoid(v)) return {}; // only resting lines left that aren't worn out: the analyst waits
    mem.used(*win, snap);
    for (const RuleSet::Family& f : rules.families())
        if (std::regex_search(plain_teams(lines[static_cast<std::size_t>(v)]), f.re)) mem.family_used(f.id, snap);
    for (const Response::Set& s : win->response.set) mem.set(s.key, s.value, s.expire > 0 ? snap + s.expire : 0);
    Pick p{win, capitalise(fill_line(lines[static_cast<std::size_t>(v)], fill)), top};
    p.link = link;
    p.variant = v;
    return p;
}

} // namespace fcall
