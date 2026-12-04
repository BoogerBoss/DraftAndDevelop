// Groups 9-10's decisions as game-session commands (before the group 9-10 merge, Rob 2026-12-04): the budget move and
// the ask-the-owner, the owner talk and the camp swap, the sponsor choice, facility projects, the ballot vote and
// the override, refusing a game abroad. Each acts for your team, is journalled, and a save replays it exactly.
#include <doctest/doctest.h>

#include <cstdio>
#include <filesystem>

#include "footballmgmt/budget.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/facilities.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/sponsors.h"

using namespace fmgmt;

namespace {

// Every view the commands change, for comparing a session with its reloaded save.
Json views(const World& w, const std::string& team)
{
    return Json{{"budget", budget_view(w, team)}, {"sponsor", sponsor_view(w, team)}, {"facilities", facilities_view(w, team)},
                {"owner", owner_view(w, team)}, {"committee", committee_view(w)}};
}

void run_to(GameSession& s, int day)
{
    for (int i = 0; i < 2000 && s.w().today < day; ++i) s.fast_forward(day);
}

} // namespace

TEST_CASE("session decisions: groups 9-10's choices are journalled commands and a save replays every one [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 910;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const std::string T = s.team();
    REQUIRE_FALSE(T.empty());
    const std::size_t before = s.journal_size();
    int done = 0; // commands that acted ("" or an owner's answer)

    // the sponsor choice (#49 B7): the director's three offers wait for you after the letter
    if (w.teams.at(T).business.sponsor.taken == -2 && !w.teams.at(T).business.sponsor.offers.empty()) {
        const std::string r = s.sponsor_take(0);
        CHECK(r.empty());
        CHECK(w.teams.at(T).business.sponsor.taken == 0);
        done += r.empty();
    }
    // a budget move (#49 B3): the first area pair and amount the rules allow
    {
        std::string r = "none tried";
        for (const char* from : {"facilities", "staff", "players"}) {
            for (const char* to : {"staff", "players", "facilities"})
                for (double m : {1.0, 0.25}) {
                    if (std::string(from) == to || r.empty()) continue;
                    const double was = w.teams.at(T).business.budget.at(to);
                    r = s.budget_move(from, to, m);
                    if (r.empty()) CHECK(w.teams.at(T).business.budget.at(to) == doctest::Approx(was + m));
                }
        }
        MESSAGE("budget move: " << (r.empty() ? "done" : r));
        done += r.empty();
    }
    // the ask-the-owner (#49 B3) and, on a counter, taking his terms
    {
        const std::string a = s.budget_ask_owner("staff", 3.0, 0.5);
        MESSAGE("ask the owner: " << a);
        CHECK((a == "yes" || a == "no" || a == "counter"));
        if (a == "counter") CHECK(s.budget_accept_counter().empty());
        ++done;
    }
    // a facility project (#78): the first part with a next step
    {
        std::string r = "none tried";
        for (auto it = w.facilityData.at("subs").begin(); it != w.facilityData.at("subs").end() && !r.empty(); ++it) r = s.facility_upgrade(it.key());
        MESSAGE("facility upgrade: " << (r.empty() ? "started" : r));
        done += r.empty();
    }
    // a talk with the owner (#15)
    {
        const int talks = w.teams.at(T).owner.talksThisSeason;
        const std::string a = s.owner_talk("a bigger facilities budget");
        MESSAGE("owner talk: " << a);
        CHECK(w.teams.at(T).owner.talksThisSeason == talks + 1);
        ++done;
    }
    // the camp check-in swap (#15)
    run_to(s, w.year.day_of("camp") + 1);
    if (w.teams.at(T).owner.swapOpen && !w.teams.at(T).owner.goals.empty()) {
        std::string r = "no offer";
        for (int g = 0; g < static_cast<int>(w.teams.at(T).owner.goals.size()) && r != "" && r != "refused"; ++g)
            if (!owner_swap_offers(w, T, g).empty()) r = s.owner_swap(g, 0);
        MESSAGE("camp swap: " << (r.empty() ? "accepted" : r));
        done += r.empty() || r == "refused";
    }
    // a game abroad refused (#18): this league has none, so the answer says why, and replays the same
    CHECK_FALSE(s.refuse_international("our stadium's renovation").empty());
    // the ballot (#18): published at the combine, your vote before the annual meeting, an override after it
    run_to(s, w.year.day_of("combine") + 1);
    std::string voted;
    for (const CommitteeProposal* p : committee_ballot(w))
        if (voted.empty() && s.ballot_vote(p->id, true).empty()) voted = p->id;
    REQUIRE_FALSE(voted.empty());
    CHECK(w.committee.userVotes.at(voted));
    ++done;
    // the annual meeting opens the next league year: step day by day until the vote is held
    auto held = [&] { for (const auto& p : w.committee.proposals) if (p.id == voted) return p.voted; return false; };
    for (int i = 0; i < 120 && !held(); ++i) s.fast_forward(w.today + 1);
    const std::string ov = s.ballot_override(voted);
    MESSAGE("override: " << (ov.empty() ? "done" : ov));
    if (ov.empty()) CHECK(w.committee.commissionerMode);
    done += ov.empty();
    MESSAGE("commands that acted: " << done);
    CHECK(done >= 6);
    CHECK(s.journal_size() > before);

    // the save replays every command on its day: the same players and the same views
    const std::string path = (std::filesystem::temp_directory_path() / "fsim_save_decisions910.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->fingerprint() == s.fingerprint());
    {
        const Json a = views(l->w(), T), b = views(w, T);
        for (auto it = b.begin(); it != b.end(); ++it)
            if (!a.contains(it.key()) || a.at(it.key()) != it.value()) MESSAGE("differs: " << it.key() << " ||| " << a.value(it.key(), Json()).dump().substr(0, 900) << " ||| " << it.value().dump().substr(0, 900));
        CHECK(a == b);
    }
    CHECK(l->w().committee.userVotes == w.committee.userVotes);
    CHECK(l->w().committee.commissionerMode == w.committee.commissionerMode);
    std::remove(path.c_str());
}
