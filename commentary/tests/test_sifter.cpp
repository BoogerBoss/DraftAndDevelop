// Story sifting (booth plan 5): patterns over a hand-written chronicle give exactly the expected matches.
#include <doctest/doctest.h>

#include <string>
#include <vector>

#include "footballcall/broadcast.h"
#include "footballcall/sifter.h"

using namespace fcall;

namespace {
ChronEvent ev(const std::string& type, Facts at, int index) { return {type, std::move(at), index}; }

struct Heard {
    std::string what; // "complete id", "brewing id", "called wrong id"
    int index;
};

std::vector<Heard> run(const PatternSet& ps, const std::vector<ChronEvent>& log)
{
    Sifter s(&ps);
    std::vector<Heard> out;
    static const char* const kinds[] = {"complete", "brewing", "called wrong"};
    for (const ChronEvent& e : log)
        for (const SiftResult& r : s.feed(e)) out.push_back({std::string(kinds[int(r.kind)]) + " " + r.pattern->id, e.index});
    return out;
}

PatternSet load(const std::string& json)
{
    PatternSet ps;
    ps.load_json(json, "test.json");
    REQUIRE(ps.errors().empty());
    return ps;
}
} // namespace

TEST_CASE("sifter: a streak fires once at its count, a throwaway neither counts nor breaks it, the other side breaks it")
{
    const PatternSet ps = load(R"({"patterns": [
        {"id": "hot3", "stages": [{"type": "pass", "when": {"completed": 1}, "vars": {"team": "?t"}, "repeat": 3}],
         "unless_between": [{"type": "pass", "when": {"completed": 0, "throwaway": 0}, "vars": {"team": "?t"}},
                            {"type": "pass", "vars": {"team": "!?t"}}]}
    ]})");
    auto pass = [](int team, int done, int away, int i) { return ev("pass", {{"team", team}, {"completed", done}, {"throwaway", away}}, i); };
    const std::vector<Heard> h = run(ps, {
        pass(0, 1, 0, 1), pass(0, 0, 1, 2), pass(0, 1, 0, 3), pass(0, 1, 0, 4), // the third completion (a throwaway between)
        pass(0, 1, 0, 5), pass(0, 1, 0, 6),                                      // still the same streak: nothing
        pass(1, 1, 0, 7),                                                        // the other side: team 0's streak ends
        pass(0, 1, 0, 8), pass(0, 1, 0, 9), pass(0, 0, 0, 10), pass(0, 1, 0, 11), // broken at two
        pass(0, 1, 0, 12), pass(0, 1, 0, 13),                                    // three again
    });
    REQUIRE(h.size() == 2);
    CHECK(h[0].what == "complete hot3");
    CHECK(h[0].index == 4);
    CHECK(h[1].index == 13);
}

TEST_CASE("sifter: stages in order with variables, an unless window, max_plays, each, brewing and called wrong")
{
    const PatternSet ps = load(R"({"patterns": [
        {"id": "answer", "stages": [{"bind": "a", "type": "score", "when": {"td": 1}, "vars": {"team": "?x"}},
                                    {"bind": "b", "type": "score", "when": {"td": 1}, "vars": {"team": "?y", "other": "?x"}}],
         "unless_between": [{"from": "a", "to": "b", "type": "possession", "vars": {"team": "?x"}}], "max_plays": 10},
        {"id": "again", "each": true, "stages": [{"type": "punt", "vars": {"team": "?t"}, "repeat": 2}],
         "unless_between": [{"type": "drive", "vars": {"team": "?t"}}]},
        {"id": "slip", "brewing_at": 1,
         "stages": [{"bind": "up", "type": "margin", "when": {"margin": {"min": 14}}, "vars": {"team": "?t"}},
                    {"bind": "gone", "type": "margin", "when": {"margin": {"max": -1}}, "vars": {"team": "?t"}}],
         "unless_between": [{"from": "up", "to": "gone", "type": "margin", "when": {"margin": {"min": 21}}, "vars": {"team": "?t"}}]}
    ]})");
    auto score = [](int team, int i) { return ev("score", {{"team", team}, {"other", 1 - team}, {"td", 1}}, i); };
    auto has = [](int team, int i) { return ev("possession", {{"team", team}}, i); };
    std::vector<Heard> h = run(ps, {score(0, 1), has(1, 2), score(1, 5)});
    REQUIRE(h.size() == 1);
    CHECK(h[0].what == "complete answer");
    h = run(ps, {score(0, 1), has(1, 2), has(0, 4), score(1, 6)}); // team 0 had it back first: no answer
    CHECK(h.empty());
    h = run(ps, {score(0, 1), score(1, 20)}); // too late (max_plays 10)
    CHECK(h.empty());
    auto punt = [](int team, int i) { return ev("punt", {{"team", team}}, i); };
    h = run(ps, {punt(0, 1), punt(0, 2), punt(0, 3), ev("drive", {{"team", 0}}, 4), punt(0, 5), punt(0, 6)});
    REQUIRE(h.size() == 3); // the second, the third (each), then the second of a new run
    CHECK(h[0].index == 2);
    CHECK(h[1].index == 3);
    CHECK(h[2].index == 6);
    auto margin = [](int team, int m, int i) { return ev("margin", {{"team", team}, {"margin", m}}, i); };
    h = run(ps, {margin(0, 14, 1), margin(0, 7, 2), margin(0, -3, 3)});
    REQUIRE(h.size() == 2);
    CHECK(h[0].what == "brewing slip"); // brewing once the first stage is done
    CHECK(h[1].what == "complete slip");
    h = run(ps, {margin(0, 14, 1), margin(0, 21, 2)});
    REQUIRE(h.size() == 3); // the watch dies (called wrong), and 21 up starts a new one (brewing again)
    CHECK(h[1].what == "called wrong slip");
    CHECK(h[2].what == "brewing slip");
}

TEST_CASE("sifter: the loader's checks")
{
    PatternSet ps;
    ps.load_json(R"({"patterns": [
        {"id": "a", "stages": [{"type": "pass", "vars": {"team": "!?t"}}]},
        {"id": "b", "stages": [{"type": "pass", "repeat": 0}], "brewing_at": 1},
        {"id": "c", "stages": [{"bind": "x", "type": "pass"}], "unless_between": [{"from": "y", "type": "run"}], "colour": 1},
        {"id": "a", "stages": [{"type": "pass"}]}
    ]})", "test.json");
    auto has = [&](const std::string& text) {
        for (const std::string& e : ps.errors())
            if (e.find(text) != std::string::npos) return true;
        return false;
    };
    CHECK(has("pattern a stage 1: !?t differs from a variable not bound yet"));
    CHECK(has("pattern b stage 1: repeat below 1"));
    CHECK(has("pattern b: brewing_at must be below the number of stages"));
    CHECK(has("pattern c unless 1: from y isn't a stage"));
    CHECK(has("pattern c: unknown field \"colour\""));
    CHECK(has("pattern a: the id is used twice"));
}

TEST_CASE("sifter: the line files' patterns load and every Sifted story has a line")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    REQUIRE(rs.patterns());
    CHECK(rs.patterns()->patterns().size() >= 12);
    for (const Pattern& p : rs.patterns()->patterns()) {
        if (!p.hand_off.empty()) continue;
        bool line = false;
        for (const Rule& r : rs.rules())
            for (const Condition& c : r.when) line = line || (r.event == "Sifted" && c.key == "now." + p.id);
        CHECK_MESSAGE(line, "pattern " << p.id << " has no Sifted rule");
    }
}
