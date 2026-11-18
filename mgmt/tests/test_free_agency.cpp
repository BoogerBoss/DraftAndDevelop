#include <doctest/doctest.h>

#include <algorithm>
#include <map>

#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {

// Two league years: the 2028 free agency is the first one with real expiries.
struct TwoYears {
    Franchise f{DataDir(), {"default-32", 2027}};
    TwoYears()
    {
        f.run_league_year();
        f.run_league_year();
    }
};
TwoYears& run2()
{
    static TwoYears r;
    return r;
}

int count_kind(const World& w, const std::string& k)
{
    int n = 0;
    for (const auto& t : w.log) n += t.kind == k;
    return n;
}

} // namespace

TEST_CASE("free agency: the market runs in days — verbal deals, signings, tenders; stars go first")
{
    const World& w = run2().f.w();
    std::vector<const FaSigning*> y2028;
    for (const auto& s : w.faLog)
        if (s.day >= day_number(2028, 3, 1) && s.day < day_number(2029, 1, 1)) y2028.push_back(&s);
    int verbal = 0;
    for (const auto* s : y2028) verbal += s->how == "verbal agreement";
    MESSAGE("2028: " << y2028.size() << " free-agency signings (" << verbal << " verbal), tenders " << count_kind(w, "tender") << ", offer sheets "
                     << count_kind(w, "offer_sheet") << ", fell through " << count_kind(w, "verbal_fell_through"));
    CHECK(y2028.size() > 60);
    CHECK(verbal > 0);
    CHECK(count_kind(w, "tender") > 10);
    // the best free agents sign earlier than the rest
    double hiDay = 0, loDay = 0;
    int hi = 0, lo = 0;
    for (const auto* s : y2028) {
        const Player* p = w.player(s->playerId);
        if (!p) continue;
        const double d = s->day - day_number(2028, 3, 11);
        if (s->apy >= 10000000) { hiDay += d; ++hi; }
        else { loDay += d; ++lo; }
    }
    if (hi > 0 && lo > 0) CHECK(hiDay / hi <= loDay / lo + 3);
    // every signing passed the cap: the two-year legality test covers it; here, no one signed twice in the
    // main period (the late market can sign a veteran who was cut since: #184 - then a release sits between)
    std::set<std::string> ids;
    std::map<std::string, int> lastSign;
    for (const auto* s : y2028) {
        if (s->how != "late market") CHECK(ids.insert(s->playerId).second);
        if (auto it = lastSign.find(s->playerId); it != lastSign.end()) {
            bool released = false;
            for (const auto& t : w.log)
                released = released || (t.playerId == s->playerId && (t.kind == "release" || t.kind == "waive") && t.day >= it->second && t.day <= s->day);
            CHECK(released);
        }
        lastSign[s->playerId] = s->day;
    }
}

TEST_CASE("free agency: the bar falls as the market cools; preferences can beat a bigger offer")
{
    Franchise f(DataDir(), {"stage4-8", 31});
    World& w = f.w();
    CHECK(fa_bar(w, 0) > fa_bar(w, 10));
    CHECK(fa_bar(w, 10) > fa_bar(w, 40));
    Player* p = w.on_team(w.L.teams[0].id, Status::Roster).front();
    for (auto& pr : p->preferences) { pr.importance = 1; pr.raw = 1; }
    const std::string A = w.L.teams[1].id, B = w.L.teams[2].id;
    const Money base = player_ask(w, p->id, A).apy;
    // money only: the bigger offer pulls harder
    CHECK(offer_pull(w, {A, p->id, 3, base * 11 / 10}) > offer_pull(w, {B, p->id, 3, base}));
    // he loves warm weather; a warm city can win with less
    std::string warm, cold;
    for (const auto& t : w.L.teams) {
        if (w.L.city_of(t.id).decemberHighC >= 15 && warm.empty()) warm = t.id;
        if (w.L.city_of(t.id).decemberHighC <= 3 && cold.empty()) cold = t.id;
    }
    if (!warm.empty() && !cold.empty()) {
        // MG32: compare against the same teams without the preference, so the teams' other pulls (amenities,
        // reputation, ...) cancel out
        const double warm0 = offer_pull(w, {warm, p->id, 3, base}), cold0 = offer_pull(w, {cold, p->id, 3, base * 102 / 100});
        for (auto& pr : p->preferences)
            if (pr.key == "climate") { pr.importance = 20; pr.raw = 20; pr.direction = 1; }
        const double warm1 = offer_pull(w, {warm, p->id, 3, base}), cold1 = offer_pull(w, {cold, p->id, 3, base * 102 / 100});
        CHECK(warm1 - warm0 > cold1 - cold0 + 0.02);
    }
}

TEST_CASE("free agency: an RFA offer sheet — matched keeps him, not matched sends him with the tender's pick")
{
    Franchise f(DataDir(), {"stage4-8", 41});
    World& w = f.w();
    const std::string old = w.L.teams[0].id, newer = w.L.teams[1].id;
    auto tender = [&](Player* p, const std::string& kind) {
        Contract& c = w.contracts.at(p->id);
        c.kind = "rfa_tender";
        c.tenderKind = kind;
    };
    auto ros = w.on_team(old, Status::Roster);
    Player* a = ros[3];
    Player* b = ros[4];
    tender(a, "second_round");
    tender(b, "second_round");
    w.today = w.year.start + 5;
    CHECK(offer_sheet(w, newer, a->id, 4, 2000000).empty());
    CHECK_FALSE(offer_sheet(w, old, b->id, 4, 2000000).empty()); // not his own team
    CHECK(match_offer_sheet(w, old, a->id, true).empty());
    CHECK(w.player(a->id)->teamId == old);
    CHECK(w.contracts.at(a->id).apy() >= 1900000);
    const int picksBefore = static_cast<int>(picks_of(w, old, 2027).size());
    CHECK(offer_sheet(w, newer, b->id, 3, 2500000).empty());
    CHECK(match_offer_sheet(w, old, b->id, false).empty());
    CHECK(w.player(b->id)->teamId == newer);
    CHECK(static_cast<int>(picks_of(w, old, 2027).size()) == picksBefore + 1); // the 2nd-rounder came over
    w.today = w.year.day_of("rfa_offer_deadline") + 1;
    tender(ros[5], "original_round");
    CHECK_FALSE(offer_sheet(w, newer, ros[5]->id, 3, 2000000).empty()); // too late
}

TEST_CASE("free agency: a late market signs veterans after the main period, one-year deals; the star report adds up (#184-185)")
{
    Franchise f{DataDir(), {"default-32", 5151}};
    f.run_league_year();
    f.run_league_year();
    World& w = f.w();
    int late = 0;
    for (const auto& g : w.faLog)
        if (g.how == "late market") {
            ++late;
            CHECK(g.years == 1);
        }
    MESSAGE("late-market signings " << late);
    CHECK(late > 0);
    for (const auto& [s, a] : w.starFa) {
        const auto it = w.starFaIds.find(s);
        CHECK(static_cast<int>(it == w.starFaIds.end() ? 0 : it->second.size()) == a[0]);
    }
}

TEST_CASE("free agency: in season a veteran must beat the team's own practice-squad player once system knowledge and money count (#184)")
{
    Franchise f{DataDir(), {"stage4-8", 6161}};
    f.run_league_year();
    World& w = f.w();
    // a team with a practice-squad player, and a free-agent veteran at the same group from another scheme
    for (const auto& t : w.L.teams) {
        const Player* own = nullptr;
        for (const Player* q : w.on_team(t.id, Status::PracticeSquad))
            if (q->group != "ST") { own = q; break; } // specialists don't learn a scheme
        if (!own) continue;
        CHECK(system_knowledge(w, *own, t.id) >= 0.8);
        Player vet = *own;
        vet.id = "TEST-VET";
        vet.teamId.clear();
        vet.status = Status::FreeAgent;
        vet.yearsWithTeam = 0;
        w.files[vet.id] = PlayerFile{};
        CHECK(system_knowledge(w, vet, t.id) <= 0.31); // no history with a team running this scheme
        const Money minimum = minimum_salary(w, 0, cap_season(w));
        vet.overall = own->overall + 2; // a little better on paper: knowledge keeps the team's own
        CHECK_FALSE(beats_own_practice_squad(w, vet, t.id, minimum));
        vet.overall = own->overall + 12; // clearly better
        CHECK(beats_own_practice_squad(w, vet, t.id, minimum));
        CHECK_FALSE(beats_own_practice_squad(w, vet, t.id, minimum + 40'000'000)); // but not at any price
        w.files.erase(vet.id);
        break;
    }
}
