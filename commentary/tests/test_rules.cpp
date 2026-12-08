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
std::string pick(const RuleSet& rs, const Facts& f, Memory& m, fsim::Pcg32& rng, int snap = 0)
{
    Facts q = f;
    m.add_to(q, snap);
    const Pick p = choose(rs, "Test", q, m, rng, snap, [](const std::string& t) { return t == "name" ? std::string("Okafor") : std::string("him"); });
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
    fsim::Pcg32 rng(1);
    CHECK(pick(rs, {{"down", 1}, {"gain", 3}}, m, rng) == "General");
    CHECK(pick(rs, {{"down", 3}, {"gain", 3}}, m, rng) == "Third down");
    CHECK(pick(rs, {{"down", 3}, {"gain", 12}}, m, rng) == "Third down, a big one");
}

TEST_CASE("variants: every one before any repeats; tokens filled")
{
    const RuleSet rs = make(R"({"rules": [{"id": "a", "event": "Test", "lines": ["{name} one", "{name} two", "{name} three"]}]})");
    REQUIRE(rs.errors().empty());
    Memory m;
    fsim::Pcg32 rng(7);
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
    fsim::Pcg32 rng(3);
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
        fsim::Pcg32 rng(seed);
        // after the quote: the linking rule outscores its equal and says its after-variant
        const Pick linked = choose(rs, "Test", Facts{{"down", 2}, {"after_details", 1}}, m, rng, 0, fill);
        REQUIRE(linked);
        CHECK(linked.rule->id == "qb");
        CHECK(linked.link == "details");
        CHECK(linked.text == "The biggest detail is Halsley's twelve interceptions");
    }
    // the quote was cut: no link, the plain line (and the tie with "plain" is open again)
    Memory m;
    fsim::Pcg32 rng(3);
    std::set<std::string> seen;
    for (int i = 0; i < 6; ++i) {
        const Pick p = choose(rs, "Test", Facts{{"down", 2}}, m, rng, i, fill);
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
