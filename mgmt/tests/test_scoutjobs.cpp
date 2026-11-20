// FS5-FS7: scouting jobs (#36 section 3b), sources and gains (section 3), unlocks and the 100 % payoff (section 2).
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/scoutjobs.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

const Player* prospect(const World& w, bool international)
{
    for (const Player* p : w.st.draft_class())
        if (p->international == international && !p->bg.newToGame && !p->smallSchool && !p->bg.junior && !p->bg.convert && !p->bg.collegeInjury) return p;
    return nullptr;
}

} // namespace

TEST_CASE("scouting jobs: validation - prospects or pros per scout, no own players, a real roster; Auto-assign picks a scout")
{
    Lab L;
    const Player* pr = prospect(L.w, false);
    REQUIRE(pr);
    const Player* pro = nullptr;
    for (const auto& p : L.w.st.players)
        if (on_team(p, L.B)) { pro = &p; break; }
    REQUIRE(pro);
    const auto pros = team_scouts(L.w, L.A, false), cols = team_scouts(L.w, L.A, true);
    REQUIRE_FALSE(pros.empty());
    REQUIRE(cols.size() >= 3); // the director and the college scouts (FS7: six college scouts)
    std::string err;
    ScoutJob j;
    j.type = "players";
    j.players = {pr->id};
    j.scoutId = pros.front()->id;
    CHECK(create_scout_job(L.w, L.A, j, &err) == 0); // a pro scout doesn't do prospects
    j.players = {pr->id, pro->id};
    j.scoutId = "";
    CHECK(create_scout_job(L.w, L.A, j, &err) == 0); // not both in one job
    ScoutJob r;
    r.type = "roster";
    r.team = L.A;
    CHECK(create_scout_job(L.w, L.A, r, &err) == 0); // your own roster is your coaches' job
    r.team = L.B;
    const int id = create_scout_job(L.w, L.A, r, &err);
    CHECK(id > 0);
    j.players = {pr->id};
    const int auto_ = create_scout_job(L.w, L.A, j, &err);
    REQUIRE(auto_ > 0);
    const ScoutJob& made = L.w.teams.at(L.A).scoutJobs.back();
    CHECK_FALSE(made.scoutId.empty());
    CHECK(std::count_if(cols.begin(), cols.end(), [&](const Staff* s) { return s->id == made.scoutId; }) == 1);
    CHECK_FALSE(scout_options(L.w, L.A, made).empty());
}

TEST_CASE("scouting jobs: a week works the queue up to capacity; the focus splits the gain; access slows scout weeks only")
{
    Lab L;
    const Player* home = prospect(L.w, false);
    const Player* abroad = prospect(L.w, true);
    REQUIRE(home);
    const Staff* s = team_scouts(L.w, L.A, true).back();
    CHECK(scout_capacity(L.w, *s) >= 2);
    const Json& W = L.w.fog.tracks.at("scoutWeek");
    CHECK(scout_gain(L.w, *s) == doctest::Approx(W.value("gainBase", 0.0) + W.value("gainPerOrganisation", 0.0) * s->ratings[static_cast<std::size_t>(L.w.sd.rating("organisation"))]));
    CHECK(access_factor(L.w, *home) == doctest::Approx(1.0));
    if (abroad) CHECK(access_factor(L.w, *abroad) <= 0.5 + 1e-9);
    // a Background job: character only
    const double fb0 = known_pct(L.w, L.A, *home, TrFootball), ch0 = known_pct(L.w, L.A, *home, TrCharacter);
    ScoutJob j;
    j.type = "players";
    j.focus = "background";
    j.players = {home->id};
    j.scoutId = s->id;
    REQUIRE(create_scout_job(L.w, L.A, j) > 0);
    L.w.teams.at(L.A).scoutQueue[s->id].resize(1); // only this player
    L.w.teams.at(L.A).scoutQueue[s->id].front() = {L.w.teams.at(L.A).scoutJobs.back().id, home->id};
    scouting_week(L.w);
    CHECK(known_pct(L.w, L.A, *home, TrFootball) >= fb0); // other jobs the AI added may touch him too, never less
    CHECK(known_pct(L.w, L.A, *home, TrCharacter) >= ch0 + scout_gain(L.w, *s) - 1e-6);
    CHECK_FALSE(L.w.teams.at(L.A).scoutReport.empty());
}

TEST_CASE("unlocks: notes only past their %; at 100 % every true note is found; wrong notes are rare")
{
    Lab L;
    int found = 0, hits = 0, wrong = 0, players = 0;
    ScoutSkills avg;
    for (const Player* p : L.w.st.draft_class()) {
        if (++players > 150) break;
        // below every note's %: nothing
        roll_notes(L.w, L.A, *p, avg);
        const Known* k0 = known_of(L.w, L.A, p->id);
        if (k0) CHECK((k0->found & ~k0->wrong) == 0);
        knowledge_gain(L.w, L.A, *p, {100, 100, 100});
        known(L.w, L.A, p->id).physical = true;
        roll_notes(L.w, L.A, *p, avg);
        const Known* k = known_of(L.w, L.A, p->id);
        for (int i = 0; i < L.w.fog.note_count(); ++i) {
            const NoteSpec ns = note_spec(L.w.fog, L.w.pd, *p, i);
            if (ns.hit) { ++hits; found += (k->found >> i) & 1ULL; }
            wrong += (k->wrong >> i) & 1ULL;
        }
    }
    CHECK(found == hits); // the 100 % payoff: everything findable found
    MESSAGE("true notes " << hits << ", wrong notes " << wrong << " over " << players << " prospects");
    CHECK(wrong <= hits * 0.08); // about 3 % of the notes shown are wrong (#36 soak checks)
}

TEST_CASE("sources: the combine's 45 interviews read character; visits and pro days have their caps")
{
    Lab L;
    scouting_combine(L.w);
    for (const auto& t : L.w.L.teams) CHECK(L.w.teams.at(t.id).interviewsUsed <= L.w.fog.tracks.at("sources").value("interviewsPerTeam", 45));
    CHECK(L.w.teams.at(L.A).interviewsUsed > 0);
    scouting_visits(L.w);
    CHECK(L.w.teams.at(L.A).visitsUsed == L.w.fog.tracks.at("sources").value("visitsPerTeam", 30));
    int examined = 0;
    for (const auto& [id, k] : L.w.know.at(L.A)) examined += k.physical && L.w.player(id) && L.w.player(id)->status == Status::DraftProspect;
    CHECK(examined == L.w.teams.at(L.A).visitsUsed);
    scouting_visits(L.w); // the cap holds
    CHECK(L.w.teams.at(L.A).visitsUsed == L.w.fog.tracks.at("sources").value("visitsPerTeam", 30));
    const Json js = scouting_json(L.w, L.A);
    CHECK(js.at("visitsUsed").get<int>() == L.w.teams.at(L.A).visitsUsed);
}
