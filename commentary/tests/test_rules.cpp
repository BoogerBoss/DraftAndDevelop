// The rule database (#110 C2): the most specific rule wins, variants come from a shuffle bag, topics rest,
// facts written back expire, tokens are checked when the rules load.
#include <doctest/doctest.h>

#include <set>

#include "footballcall/rules.h"

using namespace fcall;

namespace {
RuleSet make(const std::string& json)
{
    RuleSet rs;
    rs.declare({"Test", {"down", "gain", "td"}, {"name", "who"}, {{"who", "td", 1, 1}}});
    rs.declare({"Other", {"down"}, {}, {}});
    rs.declare_global_facts({"said_*"});
    rs.load_json(json, "test.json");
    rs.validate();
    return rs;
}
std::string pick(const RuleSet& rs, const Facts& f, Memory& m, std::uint64_t rng, int snap = 0)
{
    Facts q = f;
    m.add_to(q, snap);
    const Pick p = choose(rs, "Test", q, m, DrawKey{rng, snap, "Test"}, snap, [](const std::string& t) { return t == "name" ? std::string("Okafor") : std::string("him"); });
    return p ? p.text : std::string("(silence)");
}
} // namespace

TEST_CASE("the most specific rule that holds wins")
{
    const RuleSet rs = make(R"({"rules": [
        {"id": "any", "event": "Test", "lines": ["general"]},
        {"id": "third", "event": "Test", "when": {"down": 3}, "lines": ["third down"]},
        {"id": "third_long", "event": "Test", "when": {"down": 3, "gain": {"min": 10}}, "lines": ["third down, a big one"]}
    ]})");
    REQUIRE(rs.errors().empty());
    Memory m;
    const std::uint64_t rng = 1;
    CHECK(pick(rs, {{"down", 1}, {"gain", 3}}, m, rng) == "General");
    CHECK(pick(rs, {{"down", 3}, {"gain", 3}}, m, rng) == "Third down");
    CHECK(pick(rs, {{"down", 3}, {"gain", 12}}, m, rng) == "Third down, a big one");
}

TEST_CASE("variants: every one before any repeats; tokens filled")
{
    const RuleSet rs = make(R"({"rules": [{"id": "a", "event": "Test", "lines": ["{name} one", "{name} two", "{name} three"]}]})");
    REQUIRE(rs.errors().empty());
    Memory m;
    const std::uint64_t rng = 7;
    std::set<std::string> seen;
    for (int i = 0; i < 3; ++i) seen.insert(pick(rs, {}, m, rng, i));
    CHECK(seen == std::set<std::string>{"Okafor one", "Okafor two", "Okafor three"});
}

TEST_CASE("once per game, topics rest, written-back facts expire")
{
    const RuleSet rs = make(R"({"rules": [
        {"id": "once", "event": "Test", "when": {"down": 1}, "lines": ["once"], "once_per_game": true},
        {"id": "rest", "event": "Test", "when": {"down": 2}, "lines": ["rested"], "topic": "t", "cooldown": 3},
        {"id": "setter", "event": "Test", "when": {"down": 3, "said_x": 0}, "lines": ["first time"], "set": {"said_x": [1, 2]}},
        {"id": "fallback", "event": "Test", "lines": ["fallback"]}
    ]})");
    REQUIRE(rs.errors().empty());
    Memory m;
    const std::uint64_t rng = 3;
    CHECK(pick(rs, {{"down", 1}}, m, rng, 0) == "Once");
    CHECK(pick(rs, {{"down", 1}}, m, rng, 1) == "Fallback");
    CHECK(pick(rs, {{"down", 2}}, m, rng, 2) == "Rested");
    CHECK(pick(rs, {{"down", 2}}, m, rng, 4) == "Fallback"); // resting until snap 5
    CHECK(pick(rs, {{"down", 2}}, m, rng, 5) == "Rested");
    CHECK(pick(rs, {{"down", 3}}, m, rng, 10) == "First time");
    CHECK(pick(rs, {{"down", 3}}, m, rng, 11) == "Fallback"); // said_x = 1 until snap 12
    CHECK(pick(rs, {{"down", 3}}, m, rng, 12) == "First time");

    // A topic said in the open (snap -1, before the first snap) rests too: the open's streak, then the same story at
    // the first snaps (week 14 replay, 2026-12-04).
    Memory open;
    CHECK(pick(rs, {{"down", 2}}, open, rng, -1) == "Rested");
    CHECK(pick(rs, {{"down", 2}}, open, rng, 1) == "Fallback");
    CHECK(pick(rs, {{"down", 2}}, open, rng, 2) == "Rested");

    // `rests`: a line that also covers a topic rests it without being held back by it (the open says both teams'
    // streaks; the coach's quote on a streak rests the streak story).
    const RuleSet both = make(R"({"rules": [
        {"id": "quote", "event": "Test", "when": {"down": 1}, "lines": ["quote"], "rests": ["t"]},
        {"id": "story", "event": "Test", "when": {"down": 2}, "lines": ["story"], "topic": "t", "cooldown": 3},
        {"id": "fallback", "event": "Test", "lines": ["fallback"]}
    ]})");
    REQUIRE(both.errors().empty());
    Memory q;
    CHECK(pick(both, {{"down", 2}}, q, rng, 0) == "Story");
    CHECK(pick(both, {{"down", 1}}, q, rng, 1) == "Quote"); // not held back by the story's rest
    CHECK(pick(both, {{"down", 2}}, q, rng, 3) == "Fallback"); // the quote rested it until snap 4
    CHECK(pick(both, {{"down", 2}}, q, rng, 4) == "Story");
}

TEST_CASE("loading catches unknown facts, unknown tokens and tokens the rule can't guarantee")
{
    const RuleSet rs = make(R"({"rules": [
        {"id": "a", "event": "Test", "when": {"donw": 3}, "lines": ["typo"]},
        {"id": "b", "event": "Test", "lines": ["{nobody} here"]},
        {"id": "c", "event": "Test", "lines": ["{who} scored"]},
        {"id": "d", "event": "Test", "when": {"td": 1}, "lines": ["{who} scored"]},
        {"id": "e", "event": "Nope", "lines": ["x"]},
        {"id": "d", "event": "Test", "lines": ["dup"]}
    ]})");
    const auto& e = rs.errors();
    auto has = [&](const std::string& s) {
        for (const auto& x : e)
            if (x.find(s) != std::string::npos) return true;
        return false;
    };
    CHECK(has("unknown fact \"donw\""));
    CHECK(has("unknown token {nobody}"));
    CHECK(has("rule c: {who} needs"));
    CHECK_FALSE(has("rule d: {who} needs"));
    CHECK(has("unknown event \"Nope\""));
    CHECK(has("used twice"));
}

// Voice bible (Rob 2026-12-04): a line answers the line before it. A rule's `after` variants pick up a subject the
// line before left on the table; with no such line (cut, or a new snap) its plain lines play.
TEST_CASE("the line link: after-variants pick up the subject just said, plain lines otherwise")
{
    RuleSet rs;
    rs.declare({"Test", {"down"}, {"name"}, {}});
    rs.declare_global_facts({"after_*"});
    rs.load_json(R"({"rules": [
        {"id": "quote", "event": "Test", "when": {"down": 1}, "says": ["details"], "lines": ["the coach says it's the details"]},
        {"id": "qb", "event": "Test", "when": {"down": 2}, "lines": ["{name} has twelve interceptions"],
         "after": {"details": ["the biggest detail is {name}'s twelve interceptions"]}},
        {"id": "plain", "event": "Test", "when": {"down": 2}, "lines": ["something else"]}
    ]})", "test.json");
    rs.validate();
    REQUIRE(rs.errors().empty());
    const Rule* quote = nullptr;
    for (const Rule& r : rs.rules())
        if (r.id == "quote") quote = &r;
    REQUIRE(quote);
    CHECK(quote->response.says == std::vector<std::string>{"details"});
    auto fill = [](const std::string&) { return std::string("Halsley"); };
    for (std::uint64_t seed = 1; seed <= 8; ++seed) {
        Memory m;
        const std::uint64_t rng = seed;
        // after the quote: the linking rule outscores its equal and says its after-variant
        const Pick linked = choose(rs, "Test", Facts{{"down", 2}, {"after_details", 1}}, m, DrawKey{rng, 0, "Test"}, 0, fill);
        REQUIRE(linked);
        CHECK(linked.rule->id == "qb");
        CHECK(linked.link == "details");
        CHECK(linked.text == "The biggest detail is Halsley's twelve interceptions");
    }
    // the quote was cut: no link, the plain line (and the tie with "plain" is open again)
    Memory m;
    const std::uint64_t rng = 3;
    std::set<std::string> seen;
    for (int i = 0; i < 6; ++i) {
        const Pick p = choose(rs, "Test", Facts{{"down", 2}}, m, DrawKey{rng, i, "Test"}, i, fill);
        REQUIRE(p);
        CHECK(p.link.empty());
        seen.insert(p.text);
    }
    CHECK(seen == std::set<std::string>{"Halsley has twelve interceptions", "Something else"});
}

TEST_CASE("the line link: after-variants are checked like lines")
{
    RuleSet rs;
    rs.declare({"Test", {"down"}, {"name"}, {}});
    rs.load_json(R"({"rules": [{"id": "a", "event": "Test", "lines": ["x"], "after": {"s": ["{nobody}"], "t": []}}]})", "test.json");
    rs.validate();
    bool token = false, empty = false;
    for (const std::string& e : rs.errors()) {
        token = token || e.find("unknown token {nobody}") != std::string::npos;
        empty = empty || e.find("\"after\" t has no lines") != std::string::npos;
    }
    CHECK(token);
    CHECK(empty);
}

// Setups and payoffs (voice bible 2026-12-04: pay off what was set up): a rule's setup names its kind and the token
// it's about; a payoff rule names the kind it pays. Both load; a setup's token must be one the event has.
TEST_CASE("setups and payoffs load, and a setup's who must be a token")
{
    RuleSet rs;
    rs.declare({"Test", {"down"}, {"name"}, {}});
    rs.load_json(R"({"rules": [
        {"id": "set", "event": "Test", "lines": ["{name} starts today"], "setup": {"kind": "tested", "who": "name"}},
        {"id": "pay", "event": "Test", "lines": ["{name} answers it"], "pays": "tested"},
        {"id": "bad", "event": "Test", "lines": ["x"], "setup": {"kind": "tested", "who": "nobody"}},
        {"id": "half", "event": "Test", "lines": ["x"], "setup": {"kind": "tested"}}
    ]})", "test.json");
    rs.validate();
    const Rule* set = nullptr;
    const Rule* pay = nullptr;
    for (const Rule& r : rs.rules()) {
        if (r.id == "set") set = &r;
        if (r.id == "pay") pay = &r;
    }
    REQUIRE(set);
    REQUIRE(pay);
    CHECK(set->response.setup_kind == "tested");
    CHECK(set->response.setup_who == "name");
    CHECK(pay->response.pays == "tested");
    bool who = false, half = false;
    for (const std::string& e : rs.errors()) {
        who = who || e.find("setup who {nobody}") != std::string::npos;
        half = half || (e.find("rule half") != std::string::npos && e.find("needs a kind and a who") != std::string::npos);
    }
    CHECK(who);
    CHECK(half);
    CHECK(rs.errors().size() == 2);
}

// Review 2026-12-08 (4b): a phrase family ("If I'm the ...") rests across rules; a variant in a resting family is
// passed over while another line fits, and said when nothing else does.
TEST_CASE("phrase families rest across rules and variants")
{
    const RuleSet rs = make(R"({"rules": [
        {"id": "a", "event": "Test", "when": {"down": 1}, "lines": ["If I'm the coach, I run it.", "Run it here."]},
        {"id": "b", "event": "Test", "when": {"down": 2}, "lines": ["If I'm the defense, I blitz."]},
        {"id": "c", "event": "Test", "when": {"down": 2}, "priority": -1, "lines": ["Something else."]},
        {"id": "d", "event": "Test", "when": {"down": 3}, "lines": ["If I'm them, I punt."]}
    ], "families": [{"id": "if_im", "pattern": "If I'm ", "rest": 5}]})");
    REQUIRE(rs.errors().empty());
    REQUIRE(rs.families().size() == 1);
    Memory m;
    const std::uint64_t rng = 11;
    // whichever of rule a's lines comes first, an "If I'm" line on snap 0 rests the family until snap 5
    std::string first = pick(rs, {{"down", 1}}, m, rng, 0);
    if (first.rfind("If I'm", 0) != 0) first = pick(rs, {{"down", 1}}, m, rng, 0);
    REQUIRE(first.rfind("If I'm", 0) == 0);
    CHECK(pick(rs, {{"down", 2}}, m, rng, 1) == "Something else."); // b's only line rests: a lower rule speaks
    CHECK(pick(rs, {{"down", 1}}, m, rng, 2) == "Run it here.");    // a's other line, not its resting one
    CHECK(pick(rs, {{"down", 3}}, m, rng, 3) == "If I'm them, I punt."); // nothing else fits: said anyway
    CHECK(pick(rs, {{"down", 2}}, m, rng, 9) == "If I'm the defense, I blitz."); // rested out (last said at 3)
}

// Review 2026-12-08 (4d): a rule tagged `restates` is held back when the line before carried the same tag (the booth
// marks it as prev_restates_<tag>); `carries` marks a line without holding its own rule back.
TEST_CASE("restates: a rule doesn't repeat what the line before carried")
{
    RuleSet rs;
    rs.declare({"Test", {"down"}, {}, {}});
    rs.declare_global_facts({"prev_restates_*"});
    rs.load_json(R"({"rules": [
        {"id": "again", "event": "Test", "when": {"down": 1}, "restates": "cost", "lines": ["The penalty cost them."]},
        {"id": "plain", "event": "Test", "priority": -5, "lines": ["First and fifteen."]},
        {"id": "ref", "event": "Test", "when": {"down": 2}, "carries": "cost", "lines": ["Holding, ten yards."]}
    ]})", "t.json");
    rs.validate();
    REQUIRE(rs.errors().empty());
    Memory m;
    const std::uint64_t rng = 5;
    auto say = [&](const Facts& f) {
        const Pick p = choose(rs, "Test", f, m, DrawKey{rng, 0, "Test"}, 0, [](const std::string&) { return std::string(); });
        return p ? p.text : std::string("(silence)");
    };
    CHECK(say({{"down", 1}}) == "The penalty cost them.");
    CHECK(say({{"down", 1}, {"prev_restates_cost", 1}}) == "First and fifteen.");
    CHECK(say({{"down", 2}, {"prev_restates_cost", 1}}) == "Holding, ten yards."); // carries: not held back
}

// ---- The loader's data checks (booth plan 1b) and fact types (1a), on small rule sets.
namespace {
RuleSet typed(const std::string& json, const std::string& exceptions = "")
{
    RuleSet rs;
    rs.declare({"Test", {"down", "surface", "flag"}, {}, {}});
    rs.declare({"Angle", {"down", "flag"}, {}, {}}); // optional: needs no fallback
    rs.declare_fact_type("down", FactType::range(1, 4));
    rs.declare_fact_type("surface", FactType::enumeration({{"grass", 1}, {"turf", 2}, {"hybrid", 3}}));
    rs.declare_fact_type("flag", FactType::boolean());
    rs.set_data_checks(true);
    if (!exceptions.empty()) rs.load_exceptions_json(exceptions);
    rs.load_json(json, "test.json");
    rs.validate();
    return rs;
}
bool has(const std::vector<std::string>& v, const std::string& text)
{
    for (const std::string& s : v)
        if (s.find(text) != std::string::npos) return true;
    return false;
}
} // namespace

TEST_CASE("fact types: a label in a condition is its number; an unknown label is an error")
{
    const RuleSet rs = typed(R"({"rules": [
        {"id": "any", "event": "Test", "lines": ["x"]},
        {"id": "a", "event": "Test", "when": {"surface": "turf"}, "lines": ["on turf"]},
        {"id": "b", "event": "Test", "when": {"down": 2, "surface": "astro"}, "lines": ["y"]},
        {"id": "c", "event": "Angle", "lines": ["z"]}
    ]})");
    const Rule* a = nullptr;
    for (const Rule& r : rs.rules())
        if (r.id == "a") a = &r;
    REQUIRE(a);
    REQUIRE(a->when.size() == 1);
    CHECK(a->when[0].lo == 2);
    CHECK(a->when[0].hi == 2);
    CHECK(has(rs.errors(), "\"astro\" isn't one of its labels"));
    CHECK(rs.errors().size() == 1);
    // and the label picks the rule
    Memory m;
    const std::uint64_t rng = 1;
    const Pick p = choose(rs, "Test", Facts{{"surface", 2}}, m, DrawKey{rng, 0, "Test"}, 0, [](const std::string&) { return std::string(); });
    REQUIRE(p);
    CHECK(p.rule->id == "a");
}

TEST_CASE("check bad_value: a condition no value of its fact can meet")
{
    const RuleSet rs = typed(R"({"rules": [
        {"id": "any", "event": "Test", "lines": ["x"]},
        {"id": "fifth", "event": "Test", "when": {"down": 5}, "lines": ["y"]},
        {"id": "no_label", "event": "Test", "when": {"surface": 4}, "lines": ["y"]},
        {"id": "flag2", "event": "Test", "when": {"flag": 2}, "lines": ["y"]},
        {"id": "ok", "event": "Test", "when": {"down": [3, 9], "surface": [2, 5], "flag": 1}, "lines": ["y"]},
        {"id": "c", "event": "Angle", "lines": ["z"]}
    ]})");
    CHECK(has(rs.errors(), "bad_value: test.json rule fifth: down"));
    CHECK(has(rs.errors(), "bad_value: test.json rule no_label: surface"));
    CHECK(has(rs.errors(), "bad_value: test.json rule flag2: flag"));
    CHECK(!has(rs.errors(), "rule ok"));
    CHECK(rs.errors().size() == 3);
}

TEST_CASE("check no_fallback: a required event needs a rule of at most one condition")
{
    const RuleSet bare = typed(R"({"rules": [
        {"id": "two", "event": "Test", "when": {"down": 3, "flag": 1}, "lines": ["y"]},
        {"id": "a", "event": "Angle", "when": {"down": 3, "flag": 1}, "lines": ["z"]}
    ]})");
    CHECK(has(bare.errors(), "no_fallback: event Test"));
    CHECK(!has(bare.errors(), "event Angle")); // optional
    CHECK(bare.errors().size() == 1);
    const RuleSet one = typed(R"({"rules": [
        {"id": "two", "event": "Test", "when": {"down": 3, "flag": 1}, "lines": ["y"]},
        {"id": "one", "event": "Test", "when": {"down": 3}, "lines": ["y"]},
        {"id": "a", "event": "Angle", "lines": ["z"]}
    ]})");
    CHECK(one.errors().empty());
}

TEST_CASE("check twin_rules: the same event, speaker and conditions")
{
    const RuleSet rs = typed(R"({"rules": [
        {"id": "any", "event": "Test", "lines": ["x"]},
        {"id": "t1", "event": "Test", "when": {"down": 3, "flag": 1}, "lines": ["y"]},
        {"id": "t2", "event": "Test", "when": {"flag": 1, "down": 3}, "lines": ["z"]},
        {"id": "t3", "event": "Test", "speaker": "analyst", "when": {"flag": 1, "down": 3}, "lines": ["z"]},
        {"id": "t4", "event": "Test", "when": {"flag": 1, "down": [3, 4]}, "lines": ["z"]},
        {"id": "c", "event": "Angle", "lines": ["z"]}
    ]})");
    CHECK(has(rs.errors(), "twin_rules: test.json rule t2: the same event, speaker and conditions as t1"));
    CHECK(rs.errors().size() == 1); // t3 another speaker, t4 another range
}

TEST_CASE("check empty_event: a declared event with no rules is a warning")
{
    const RuleSet rs = typed(R"({"rules": [{"id": "any", "event": "Test", "lines": ["x"]}]})");
    CHECK(rs.errors().empty());
    CHECK(has(rs.warnings(), "empty_event: event Angle"));
}

TEST_CASE("self.games_since_heard: a rule reads its own last airing, by topic when it has one (booth plan 4b)")
{
    RuleSet rs;
    rs.declare({"Test", {"x"}, {}, {}});
    rs.declare_global_facts({kSelfHeard});
    rs.load_json(R"({"rules": [
        {"id": "plain", "event": "Test", "when": {"x": 1}, "topic": "t", "lines": ["plain"]},
        {"id": "again", "event": "Test", "when": {"x": 1, "self.games_since_heard": 1}, "topic": "t", "lines": ["again"]},
        {"id": "own", "event": "Test", "when": {"x": 1, "self.games_since_heard": {"max": 3}}, "priority": 5, "lines": ["own"]}
    ]})", "test.json");
    rs.validate();
    REQUIRE(rs.errors().empty());
    const Rule* again = nullptr;
    const Rule* own = nullptr;
    for (const Rule& r : rs.rules()) {
        if (r.id == "again") again = &r;
        if (r.id == "own") own = &r;
    }
    REQUIRE(again);
    REQUIRE(own);
    CHECK(heard_key(*again) == "topic:t");
    CHECK(heard_key(*own) == "own");
    Facts f{{"x", 1}};
    CHECK(fact_for(*again, kSelfHeard, f) == kNotHeard); // nobody said: not heard this season
    CHECK(!holds_for(*again, again->when[1], f));
    f["heard_ago:topic:t"] = 1;
    CHECK(holds_for(*again, again->when[1], f));
    CHECK(!holds_for(*own, own->when[1], f)); // its own key, not the topic's
    f["heard_ago:own"] = 2;
    CHECK(holds_for(*own, own->when[1], f));
    Memory m;
    const Pick p = choose(rs, "Test", f, m, DrawKey{1, 0, "Test"}, 0, [](const std::string&) { return std::string(); });
    REQUIRE(p);
    CHECK(p.rule->id == "own");
}

TEST_CASE("check no_repeatable_story: a Story family whose rules are all limited is a warning (booth plan 4c)")
{
    auto story = [](const std::string& json) {
        RuleSet rs;
        rs.declare({"Story", {"story", "said_place", "x"}, {}, {}});
        rs.set_data_checks(true);
        rs.load_json(json, "test.json");
        rs.validate();
        return rs;
    };
    const RuleSet limited = story(R"({"rules": [
        {"id": "a", "event": "Story", "when": {"story": 5}, "once_per_game": true, "lines": ["x"]},
        {"id": "b", "event": "Story", "when": {"story": 5, "said_place": 0}, "set": {"said_place": 1}, "lines": ["y"]},
        {"id": "c", "event": "Story", "when": {"story": 6, "x": 1}, "max_per_game": 1, "lines": ["z"]},
        {"id": "d", "event": "Story", "when": {"story": 6}, "lines": ["w"]}
    ]})");
    CHECK(limited.errors().empty());
    CHECK(has(limited.warnings(), "no_repeatable_story: Story family story=5: all 2 rules are limited"));
    CHECK(!has(limited.warnings(), "story=6")); // d can repeat
}

TEST_CASE("check exceptions: a listed violation is let through; one that no longer applies is a warning")
{
    const std::string rules = R"({"rules": [
        {"id": "fifth", "event": "Test", "when": {"down": 5}, "lines": ["y"]},
        {"id": "two", "event": "Test", "when": {"down": 3, "flag": 1}, "lines": ["y"]}
    ]})";
    const RuleSet plain = typed(rules);
    CHECK(plain.errors().size() == 1); // bad_value (fifth is a fallback: one condition)
    CHECK(has(plain.warnings(), "empty_event: event Angle"));
    const RuleSet excused = typed(rules, R"({"exceptions": [
        {"check": "bad_value", "id": "fifth", "reason": "a test"},
        {"check": "empty_event", "id": "Angle", "reason": "a test"},
        {"check": "twin_rules", "id": "gone", "reason": "fixed since"}
    ]})");
    CHECK(excused.errors().empty());
    CHECK(!has(excused.warnings(), "empty_event"));
    CHECK(has(excused.warnings(), "twin_rules gone no longer applies"));
    CHECK(excused.warnings().size() == 1);
    const RuleSet broken = typed(rules, R"({"exceptions": [{"check": "bad_value", "id": "fifth"}]})");
    CHECK(has(broken.errors(), "needs check, id and reason"));
}

// Booth plan 1e: select() records nothing (the use, the rest, the bag, the written-back facts); commit() does.
TEST_CASE("select changes nothing; commit records the line")
{
    const RuleSet rs = make(R"({"rules": [
        {"id": "a", "event": "Test", "when": {"down": 1}, "topic": "t", "cooldown": 3, "set": {"said_x": [1, 0]}, "lines": ["one", "two", "three"]}
    ]})");
    REQUIRE(rs.errors().empty());
    Memory m;
    m.set_seed(9);
    const Pick p1 = select(rs, "Test", Facts{{"down", 1}}, m, DrawKey{9, 0, "Test"}, 0);
    REQUIRE(p1);
    CHECK(m.uses("a") == 0);
    CHECK(m.last_used("a") == Memory::kNever);
    CHECK(m.topic_last("t") == Memory::kNever);
    Facts live;
    m.add_to(live, 0);
    CHECK(live.count("said_x") == 0);
    // dropped: the same pick again, the same variant (the bag wasn't touched)
    const Pick p2 = select(rs, "Test", Facts{{"down", 1}}, m, DrawKey{9, 0, "Test"}, 0);
    REQUIRE(p2);
    CHECK(p2.variant == p1.variant);
    // said: now it counts, and the bag moves on
    commit(rs, m, p2, 0);
    CHECK(m.uses("a") == 1);
    CHECK(m.topic_last("t") == 0);
    const Pick p3 = select(rs, "Test", Facts{{"down", 1}, {"said_x", 1}}, m, DrawKey{9, 5, "Test"}, 5);
    REQUIRE(p3);
    CHECK(p3.variant != p1.variant);
}

TEST_CASE("fit: tied Story rules go to the best fit; a poor fit stays quiet on an optional event (booth plan 6a, 6b)")
{
    RuleSet rs;
    rs.declare({"Story", {"week", "rank"}, {}, {}});
    rs.load_json(R"({"rules": [
        {"id": "race", "event": "Story", "when": {"week": {"min": 1}}, "fit": {"week": {"ideal": 17, "span": 10}}, "lines": ["race"]},
        {"id": "rank", "event": "Story", "when": {"week": {"min": 1}}, "fit": {"rank": {"ideal": 1, "span": 4}}, "lines": ["rank"]},
        {"id": "plain", "event": "Story", "when": {"week": {"min": 1}}, "lines": ["plain"]}
    ]})", "test.json");
    rs.validate();
    REQUIRE(rs.errors().empty());
    auto win = [&](double week, double rank) {
        Memory m;
        const Pick p = select(rs, "Story", Facts{{"week", week}, {"rank", rank}}, m, DrawKey{3, 0, "Story"}, 0);
        return p.rule ? p.rule->id : std::string("quiet");
    };
    CHECK(win(16, 4) == "race");  // race 0.9, rank 0.25, plain 0.5
    CHECK(win(10, 1) == "rank");  // race 0.3, rank 1
    CHECK(win(9, 4) == "plain");  // race 0.2, rank 0.25: a rule with no ideal (0.5) beats both
    RuleSet bad;
    bad.declare({"Story", {"week"}, {}, {}});
    bad.load_json(R"({"rules": [{"id": "a", "event": "Story", "when": {}, "fit": {"nope": 1}, "lines": ["a"]},
                                 {"id": "b", "event": "Story", "when": {}, "fit": {"week": {"ideal": 1, "span": 0}}, "lines": ["b"]}]})", "test.json");
    bad.validate();
    CHECK(bad.errors().size() == 2);
    RuleSet lone;
    lone.declare({"Story", {"week"}, {}, {}});
    lone.load_json(R"({"rules": [{"id": "early", "event": "Story", "when": {}, "fit": {"week": {"ideal": 17, "span": 10}}, "lines": ["x"]}]})", "test.json");
    lone.validate();
    Memory m;
    CHECK(!select(lone, "Story", Facts{{"week", 2}}, m, DrawKey{3, 0, "Story"}, 0).rule); // fit 0 < floor: quiet
    CHECK(select(lone, "Story", Facts{{"week", 12}}, m, DrawKey{3, 0, "Story"}, 0).rule);
}
