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
