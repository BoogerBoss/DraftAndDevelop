// MG26: injuries with fogged recovery ranges, playing hurt, the Wednesday report, travel, seasonal bands,
// coach traits and facilities (Topic 4 C-D, #11, T1, P3, P5, P6).
#include <doctest/doctest.h>

#include <algorithm>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2626}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

} // namespace

TEST_CASE("health: an injury has a type, a tier, a severity and a recovery range the team sees (#33)")
{
    Lab L;
    Rng r(3);
    int covered = 0, n = 0;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (n >= 20) break;
        inflict_injury(L.w, L.A, p->id, "injury", r, "high_ankle_sprain"); // 2-6 games
        const PlayerFile& f = L.w.files.at(p->id);
        CHECK(f.injuryType == "high_ankle_sprain");
        CHECK(f.injuryPart == "ankle");
        CHECK(f.injuryGames >= 1);
        CHECK(f.injuryTier == injury_tier(L.w, f.injuryGames));
        CHECK(f.injurySeverity >= 1);
        CHECK(f.injuryLo <= f.injuryHi);
        covered += f.injuryLo <= f.injuryGames && f.injuryGames <= f.injuryHi;
        ++n;
    }
    MESSAGE("true games inside the team's range: " << covered << " of " << n);
    CHECK(covered >= n * 6 / 10);
    // an ACL tear: Major, injury rust, and (until the progression rebuild) a lasting loss on its ratings
    Player* p = L.w.on_team(L.A, Status::Roster).back();
    const double speed = p->ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))];
    const double arm = p->ratings[static_cast<std::size_t>(L.w.pd.rating("arm_strength"))];
    L.w.file(p->id).rust = 0;
    inflict_injury(L.w, L.A, p->id, "injury", r, "acl_tear");
    const PlayerFile& f = L.w.files.at(p->id);
    CHECK(f.injuryTier == "Major");
    CHECK(f.rust == doctest::Approx(0.3));
    CHECK(p->ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))] < speed);
    CHECK(p->ratings[static_cast<std::size_t>(L.w.pd.rating("arm_strength"))] == arm); // not a knee rating
    // a knock costs no game
    Player* q = L.w.on_team(L.A, Status::Roster).front();
    L.w.file(q->id).injuryGames = 0;
    bool knock = false;
    for (int k = 0; k < 40 && !knock; ++k) {
        inflict_injury(L.w, L.A, q->id, "injury", r, "thigh_bruise");
        knock = L.w.log.back().kind == "knock";
        if (!knock) L.w.file(q->id).injuryGames = 0;
    }
    CHECK(knock);
    CHECK(L.w.files.at(q->id).injuryGames == 0);
}

TEST_CASE("health: tiers by games out; the draw leans by position; ACL rare, hamstrings common (#33 sections 1-2)")
{
    Lab L;
    CHECK(injury_tier(L.w, 0) == "Minor");
    CHECK(injury_tier(L.w, 1) == "Minor");
    CHECK(injury_tier(L.w, 2) == "Moderate");
    CHECK(injury_tier(L.w, 3) == "Moderate");
    CHECK(injury_tier(L.w, 4) == "Serious");
    CHECK(injury_tier(L.w, 8) == "Serious");
    CHECK(injury_tier(L.w, 9) == "Severe");
    CHECK(injury_tier(L.w, 16) == "Severe");
    CHECK(injury_tier(L.w, 17) == "Major");
    CHECK(L.w.healthData.at("injuryTypes").size() == 37); // the contusion split into three bruises (Rob 2026-12-11)
    // 2000 draws for a WR and a QB: counts by type from the log's labels
    auto draws = [&](const std::string& group) {
        std::map<std::string, int> n;
        Player* p = nullptr;
        for (Player* x : L.w.on_team(L.A, Status::Roster))
            if (x->group == group) { p = x; break; }
        REQUIRE(p);
        Rng r(11);
        for (int k = 0; k < 2000; ++k) {
            PlayerFile& f = L.w.file(p->id);
            f.injuryGames = 0;
            f.reinjuryUntil = -1;
            const std::size_t before = L.w.log.size();
            inflict_injury(L.w, L.A, p->id, "injury", r);
            if (L.w.log.size() > before) {
                std::string label = L.w.log.back().detail.substr(0, L.w.log.back().detail.find_first_of(",("));
                while (!label.empty() && label.back() == ' ') label.pop_back();
                n[label]++;
            }
        }
        return n;
    };
    auto wr = draws("WR");
    auto qb = draws("QB");
    MESSAGE("WR hamstrings " << wr["Hamstring strain"] << ", AC joints " << wr["AC joint sprain"] << ", ACL " << wr["ACL tear"] << "; QB AC joints " << qb["AC joint sprain"]);
    CHECK(wr["Hamstring strain"] > wr["High ankle sprain"]);
    CHECK(qb["AC joint sprain"] > wr["AC joint sprain"]);
    CHECK(wr["ACL tear"] < 100);
    CHECK(wr["ACL tear"] > 10);
    // high-rate positions are picked more often
    PlayerFile blank;
    Player wrP, olP;
    wrP.group = "WR";
    olP.group = "OL";
    CHECK(injury_pick_weight(L.w, wrP, blank) > 2 * injury_pick_weight(L.w, olP, blank));
}

TEST_CASE("health: the cliff moves only on Severe / Major injuries, by chance, at most twice; proneness rises (#33 7, 7b)")
{
    Lab L;
    Rng r(17);
    int moved = 0, n = 0;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (p->cliffAge <= 0) continue;
        PlayerFile& f = L.w.file(p->id);
        const int before = p->cliffAge;
        const int prone = p->hidden[static_cast<std::size_t>(L.w.pd.hidden_index("injury_proneness"))];
        f.injuryGames = 0;
        inflict_injury(L.w, L.A, p->id, "injury", r, "hamstring_strain"); // never Severe
        CHECK(p->cliffAge == before);
        for (int k = 0; k < 5; ++k) { f.injuryGames = 0; inflict_injury(L.w, L.A, p->id, "injury", r, "achilles_rupture"); }
        CHECK(f.cliffForwards <= 2);
        CHECK(before - p->cliffAge <= 2);
        moved += p->cliffAge < before;
        ++n;
        const int after = p->hidden[static_cast<std::size_t>(L.w.pd.hidden_index("injury_proneness"))];
        CHECK(after - prone <= 15);
        CHECK(after > prone - 1);
    }
    MESSAGE("cliff moved for " << moved << " of " << n << " players after five Major injuries");
    CHECK(moved > n / 4);
    CHECK(moved < n);
}

TEST_CASE("health: playing hurt - Minor freely, Moderate once cleared, Serious never; the call and the dip (#33 7c)")
{
    Lab L;
    build_all_depth_charts(L.w);
    std::vector<Player*> starters;
    for (const auto& [slot, ids] : L.w.teams.at(L.A).depth.chart.at("base_off"))
        if (!ids.empty() && std::find(starters.begin(), starters.end(), L.w.player(ids.front())) == starters.end())
            starters.push_back(L.w.player(ids.front())); // one player can start in two slots: each injury below needs its own
    REQUIRE(starters.size() >= 4);
    auto hurt = [&](Player* p, const char* type, const char* tier, int games) {
        PlayerFile& f = L.w.file(p->id);
        f.injuryType = type;
        f.injuryTier = tier;
        f.injuryPart = L.w.healthData.at("injuryTypes").at(type).at("part").get<std::string>();
        f.injuryGames = games;
        f.injuryLo = f.injuryHi = games;
    };
    // make them all willing
    for (Player* p : starters) for (const char* k : {"resilience", "competitiveness"}) p->personality[static_cast<std::size_t>(L.w.pd.trait(k))] = 20;
    hurt(starters[0], "hamstring_strain", "Minor", 1);
    hurt(starters[1], "high_ankle_sprain", "Moderate", 3); // not cleared yet
    hurt(starters[2], "mcl_sprain", "Serious", 5);
    hurt(starters[3], "high_ankle_sprain", "Moderate", 2);
    L.w.teams.at(L.A).hurtCalls[starters[3]->id] = "sit"; // the user's Friday call
    health_week(L.w, L.A, 1);
    const PlayerFile& f0 = L.w.files.at(starters[0]->id);
    CHECK(f0.playingThrough);
    CHECK_FALSE(f0.hurtLimited);
    CHECK_FALSE(L.w.injured(*starters[0]));
    CHECK_FALSE(L.w.files.at(starters[1]->id).playingThrough);
    CHECK_FALSE(L.w.files.at(starters[2]->id).playingThrough);
    CHECK(L.w.injured(*starters[2]));
    CHECK(L.w.teams.at(L.A).hurtCalls.empty()); // the calls are for one week
    // a cleared Moderate injury: the head coach plays a willing starter on limited snaps
    hurt(starters[1], "high_ankle_sprain", "Moderate", 1);
    health_week(L.w, L.A, 2);
    CHECK(L.w.files.at(starters[1]->id).playingThrough);
    CHECK(L.w.files.at(starters[1]->id).hurtLimited);
    // the dip: the injury's ratings, softer for a tough player
    Player soft = *starters[0], tough = *starters[0];
    soft.ratings[static_cast<std::size_t>(L.w.pd.rating("toughness"))] = 30;
    tough.ratings[static_cast<std::size_t>(L.w.pd.rating("toughness"))] = 95;
    // a set speed: the starter can be a 35-year-old guard whose speed has aged to 0, with nothing left to dip
    const double sp = 70;
    soft.ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))] = sp;
    tough.ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))] = sp;
    apply_hurt_dip(L.w, soft);
    apply_hurt_dip(L.w, tough);
    const double ds = sp - soft.ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))];
    const double dt = sp - tough.ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))];
    MESSAGE("hamstring dip on speed: " << ds << " (toughness 30), " << dt << " (95)");
    CHECK(ds > dt);
    CHECK(dt > 0);
    // the policy: always sit
    L.w.teams.at(L.A).hurtPolicy = "always_sit";
    hurt(starters[0], "hamstring_strain", "Minor", 1);
    health_week(L.w, L.A, 3);
    CHECK_FALSE(L.w.files.at(starters[0]->id).playingThrough);
    // fix 2026-12-12: a concussion is never played through, even a Minor one with a willing starter and a "play" call
    PlayerFile probe;
    probe.injuryType = "concussion";
    probe.injuryTier = "Minor";
    probe.injuryPart = "head";
    probe.injuryGames = 1;
    CHECK(playing_hurt_eligibility(L.w, probe).empty());
    probe.injuryType = "hamstring_strain";
    probe.injuryPart = "hamstring";
    CHECK(playing_hurt_eligibility(L.w, probe) == "free");
}

TEST_CASE("health: injured prospects - a share of each class, joining hurt at camp (#33 section 9)")
{
    Lab L;
    int n = 0, flagged = 0, current = 0;
    roll_prospect_injuries(L.w);
    for (const auto& p : L.w.st.players)
        if (p.status == Status::DraftProspect) {
            ++n;
            const PlayerFile& f = L.w.files.at(p.id);
            flagged += f.medicalFlag;
            current += !f.collegeInjury.empty();
        }
    MESSAGE(flagged << " of " << n << " prospects with a medical flag, " << current << " currently hurt");
    REQUIRE(n > 100);
    CHECK(flagged > n * 3 / 100);
    CHECK(flagged < n * 16 / 100);
    // a rookie still hurt at camp
    Player* rookie = L.w.on_team(L.A, Status::Roster).front();
    PlayerFile& f = L.w.file(rookie->id);
    f.collegeInjury = "acl_tear";
    f.collegeInjuryGames = 6;
    college_injuries_at_camp(L.w);
    CHECK(L.w.files.at(rookie->id).injuryGames == 6);
    CHECK(L.w.files.at(rookie->id).collegeInjury.empty());
}

TEST_CASE("health: travel tiers, east-bound trips and rotation")
{
    Lab L;
    double maxPen = 0;
    for (const auto& t : L.w.L.teams)
        for (const auto& u : L.w.L.teams)
            if (t.id != u.id) {
                const double pen = travel_penalty(L.w, t.id, u.id);
                CHECK(pen >= 0);
                maxPen = std::max(maxPen, pen);
            }
    MESSAGE("largest travel penalty " << maxPen);
    CHECK(maxPen > 0);
    CHECK(rotation_backup_share(L.w, L.A, "DL") == doctest::Approx(0.0)); // no plan yet: normal
}

TEST_CASE("health: seasonal fog bands are wide for rookies and lean toward last year's version")
{
    Lab L;
    const Player* rookie = nullptr;
    const Player* vet = nullptr;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (!rookie && p->yearsPro == 0) rookie = p;
        if (!vet && p->yearsPro >= 6) vet = p;
    }
    REQUIRE(vet);
    if (rookie) CHECK(season_band(L.w, L.A, *rookie).second > season_band(L.w, L.A, *vet).second);
    Player declined = *vet;
    declined.prevOverall = vet->overall + 6;
    const auto b = season_band(L.w, L.A, declined);
    MESSAGE("a veteran 6 down on last year: seen at " << b.first << " +/- " << b.second << " (true " << declined.overall << ")");
    CHECK(b.first > declined.overall); // the regression is hidden early in the season
}

TEST_CASE("health: a coach has 0-2 special traits (most have one); facilities are bought, built and felt")
{
    Lab L;
    std::set<std::string> roles;
    int coaches = 0, withTrait = 0;
    for (const auto& r : L.w.traitData.at("coachRoles")) roles.insert(r.get<std::string>());
    for (const auto& s : L.w.st.staff) {
        if (!roles.count(s.role)) { CHECK(s.traits.empty()); continue; }
        CHECK(s.traits.size() <= 2); // #95: four traits became tendencies, so a coach may have none
        ++coaches;
        withTrait += !s.traits.empty();
    }
    CHECK(withTrait > coaches / 2);
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        const double c = coaching_input(L.w, L.A, *p);
        CHECK(c >= 0);
        CHECK(c <= 1);
    }
    auto& fac = L.w.teams.at(L.A).facilities;
    REQUIRE(fac.size() == L.w.facilityData.at("subs").size()); // #78: every sub-facility
    // the old "training" type is now the practice field; #78 builds one step at a time
    fac["practice_field"].level = 2;
    const double before = facility_effect(L.w, L.A, "training");
    CHECK_FALSE(buy_facility_level(L.w, L.A, "practice_field", 5).empty()); // two steps at once: refused
    REQUIRE(buy_facility_level(L.w, L.A, "practice_field", 3).empty());
    CHECK_FALSE(buy_facility_level(L.w, L.A, "practice_field", 3).empty()); // already building
    L.w.today = fac["practice_field"].readyDay;
    facilities_daily(L.w);
    CHECK(fac["practice_field"].level == 3);
    CHECK(facility_effect(L.w, L.A, "training") > before);
}

TEST_CASE("health: every injury type lowers a real rating (#184 55; contusion split into named bruises, Rob 2026-12-11)")
{
    Lab L;
    for (const auto& [type, T] : L.w.healthData.at("injuryTypes").items()) {
        int n = 0;
        for (const char* k : {"primary", "secondary"})
            for (const auto& x : T.at(k)) {
                CHECK_MESSAGE(L.w.pd.rating(x.get<std::string>()) >= 0, type << ": " << x.get<std::string>());
                ++n;
            }
        CHECK_MESSAGE(n > 0, type << " lowers nothing");
    }
}
