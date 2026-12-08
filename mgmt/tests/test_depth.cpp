#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/promises.h"

using namespace fmgmt;

namespace {

// An 8-team franchise run to the morning of week 1 (charts built, tags assigned at camp).
struct WeekOne {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    WeekOne()
    {
        f.run_until(f.w().year.weekGames[0]);
        build_all_depth_charts(f.w());
    }
};
WeekOne& wk1()
{
    static WeekOne x;
    return x;
}

double rank_corr(std::vector<double> a, std::vector<double> b)
{
    auto ranks = [](const std::vector<double>& v) {
        std::vector<std::size_t> idx(v.size());
        for (std::size_t i = 0; i < v.size(); ++i) idx[i] = i;
        std::sort(idx.begin(), idx.end(), [&](std::size_t x, std::size_t y) { return v[x] < v[y]; });
        std::vector<double> r(v.size());
        for (std::size_t i = 0; i < idx.size(); ++i) r[idx[i]] = static_cast<double>(i);
        return r;
    };
    const auto ra = ranks(a), rb = ranks(b);
    double ma = 0, mb = 0;
    for (std::size_t i = 0; i < ra.size(); ++i) { ma += ra[i]; mb += rb[i]; }
    ma /= ra.size();
    mb /= rb.size();
    double num = 0, da = 0, db = 0;
    for (std::size_t i = 0; i < ra.size(); ++i) {
        num += (ra[i] - ma) * (rb[i] - mb);
        da += (ra[i] - ma) * (ra[i] - ma);
        db += (rb[i] - mb) * (rb[i] - mb);
    }
    return num / std::sqrt(da * db);
}

} // namespace

TEST_CASE("depth: packages load and each side's shares sum to 1")
{
    const DepthData d = load_depth_data(DataDir());
    CHECK(d.packages.size() >= 10);
    double off = 0, def = 0;
    for (const auto& p : d.packages) (p.side == "offence" ? off : p.side == "defence" ? def : off) += p.side == "special" ? 0 : p.share;
    CHECK(off == doctest::Approx(1.0));
    CHECK(def == doctest::Approx(1.0));
    CHECK(d.tag("for_sale") != nullptr);
    CHECK(d.tags.size() == 11); // #40 milestone 7 added Untouchable
}

TEST_CASE("depth: every slot of every package is filled with healthy players who can play the role")
{
    World& w = wk1().f.w();
    // a game day's charts (Rob 2026-12-07: off a game day an injured player keeps his place on the chart)
    GameDayCharts gameDay(w);
    build_all_depth_charts(w);
    for (const auto& t : w.L.teams) {
        const auto& chart = w.teams.at(t.id).depth.chart;
        for (const auto& pk : team_packages(w, t.id)) {
            std::set<std::string> starters;
            for (const auto& sl : pk.slots) {
                const auto& list = chart.at(pk.id).at(sl.id);
                INFO(t.id << " " << pk.id << " " << sl.id << " (" << sl.role << ")");
                REQUIRE_FALSE(list.empty());
                for (const auto& id : list) {
                    const Player* p = w.player(id);
                    REQUIRE(p);
                    CHECK(p->teamId == t.id);
                    CHECK_FALSE(w.injured(*p));
                    const auto roles = w.pd.graded_roles(p->group);
                    const auto fb = w.depthData.fallbackGroups.find(sl.role);
                    CHECK((std::find(roles.begin(), roles.end(), sl.role) != roles.end() ||
                           (fb != w.depthData.fallbackGroups.end() && std::count(fb->second.begin(), fb->second.end(), p->group))));
                }
                if (pk.side != "special") CHECK(starters.insert(list.front()).second); // nobody starts twice in a package
            }
        }
        // snap shares: 11 a side on the field
        double total = 0;
        for (const auto& [id, s] : snap_shares(w, t.id)) total += s;
        CHECK(total == doctest::Approx(22.0).epsilon(0.02));
    }
}

TEST_CASE("depth: overrides stick, bad ones are refused, benching a promised starter asks first and counts against the promise")
{
    Franchise f(DataDir(), {"stage4-8", 31});
    World& w = f.w();
    f.run_until(w.year.weekGames[0]);
    build_all_depth_charts(w);
    const std::string team = w.L.teams[1].id;
    const auto& chart = w.teams.at(team).depth.chart;
    const std::string qb1 = chart.at("base_off").at("QB")[0], qb2 = chart.at("base_off").at("QB")[1];
    CHECK(set_depth_override(w, team, "base_off", "QB", qb2).empty());
    CHECK(w.teams.at(team).depth.chart.at("base_off").at("QB")[0] == qb2);
    // a lineman can't play QB; an unknown slot is refused
    const std::string lt = w.teams.at(team).depth.chart.at("base_off").at("LT")[0];
    CHECK_FALSE(set_depth_override(w, team, "base_off", "QB", lt).empty());
    CHECK_FALSE(set_depth_override(w, team, "base_off", "XX", qb1).empty());
    CHECK(clear_depth_override(w, team, "base_off", "QB").empty());
    // promise a weak backup a start (#7: a promise, not a tag); the staff honour it
    const std::string backup = w.teams.at(team).depth.chart.at("base_off").at("WR1")[2];
    PromiseSpec ps;
    ps.commitment = "start";
    CHECK(make_promise(w, team, backup, ps).empty());
    build_depth_chart(w, team);
    bool starts = false;
    for (const auto& [slot, ids] : w.teams.at(team).depth.chart.at("base_off")) starts = starts || ids.front() == backup;
    CHECK(starts);
    std::string hisSlot;
    for (const auto& [slot, ids] : w.teams.at(team).depth.chart.at("base_off"))
        if (ids.front() == backup) hisSlot = slot;
    const std::string other = w.teams.at(team).depth.chart.at("base_off").at(hisSlot)[1];
    CHECK_FALSE(promise_warning(w, team, backup).empty()); // the line the screen asks with first
    const int before = w.teams.at(team).brokenPromises;
    CHECK(set_depth_override(w, team, "base_off", hisSlot, other).empty());
    CHECK(w.teams.at(team).brokenPromises == before); // #7 R4: one benching isn't a break; the window judges it
    CHECK(std::any_of(w.log.begin(), w.log.end(), [&](const Transaction& t) { return t.kind == "promise_benched" && t.playerId == backup; }));
}

TEST_CASE("depth: better coordinators rank their players closer to the truth")
{
    Franchise f(DataDir(), {"stage4-8", 77});
    World& w = f.w();
    const std::string team = w.L.teams[2].id;
    auto set_skill = [&](int v) {
        for (auto& s : w.st.staff)
            if (s.teamId == team && s.role == "Offensive coordinator") s.ratings[static_cast<std::size_t>(w.sd.rating("offence"))] = v;
    };
    double corr[2];
    for (int k = 0; k < 2; ++k) {
        set_skill(k == 0 ? 20 : 1);
        std::vector<double> truth, seen;
        for (int season = 0; season < 6; ++season) {
            w.year.season = 2027 + season; // fresh noise each "season"
            for (const Player* p : w.on_team(team, Status::Roster))
                if (p->group == "WR" || p->group == "OL" || p->group == "TE") {
                    const std::string role = p->group == "WR" ? "Boundary" : p->group == "OL" ? "LT" : "Inline";
                    truth.push_back(role_overall(w.pd, *p, role));
                    seen.push_back(staff_grade(w, team, *p, role, "offence"));
                }
        }
        corr[k] = rank_corr(truth, seen);
    }
    MESSAGE("rank correlation with the truth: elite OC " << corr[0] << ", poor OC " << corr[1]);
    CHECK(corr[0] > corr[1]);
    CHECK(corr[0] > 0.95);
}

TEST_CASE("tags: always public, limited, and other teams react to them")
{
    World& w = wk1().f.w();
    int franchise = 0, total = 0;
    std::map<std::string, int> tagged;
    for (const auto& p : w.st.players) {
        const std::string& t = tag_of(w, p.id);
        if (t.empty() || p.teamId.empty()) continue;
        ++total;
        franchise += t == "franchise_player";
        tagged[p.teamId]++;
    }
    CHECK(total > 0);
    for (const auto& [team, n] : tagged) CHECK(n <= w.depthData.maxTaggedPerTeam);
    CHECK(franchise <= static_cast<int>(w.L.teams.size()));
    // reactions
    Player* p = w.on_team(w.L.teams[0].id, Status::Roster).front();
    const std::string team = p->teamId;
    set_tag(w, team, p->id, "");
    const TagReaction base = tag_reaction(w, p->id);
    CHECK(set_tag(w, team, p->id, "for_sale").empty());
    const TagReaction sale = tag_reaction(w, p->id);
    CHECK(sale.ask < base.ask);
    CHECK(sale.offerRate > base.offerRate);
    set_tag(w, team, p->id, "");
    // one franchise player per team
    auto roster = w.on_team(team, Status::Roster);
    for (Player* q : roster) set_tag(w, team, q->id, "");
    CHECK(set_tag(w, team, roster[0]->id, "franchise_player").empty());
    CHECK_FALSE(set_tag(w, team, roster[1]->id, "franchise_player").empty());
    CHECK(tag_reaction(w, roster[0]->id).ask > 1.5);
    // only a team's own players
    std::string other;
    for (const auto& t : w.L.teams)
        if (t.id != team) { other = t.id; break; }
    CHECK_FALSE(set_tag(w, other, roster[2]->id, "cornerstone").empty());
}

TEST_CASE("depth: with the defensive line hurt, edge rushers fill the line's slots rather than leaving them empty (#81 soak)")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[0]);
    const std::string team = w.L.teams[0].id;
    int healthy = 0;
    for (Player* p : w.on_team(team, Status::Roster)) {
        if (p->group != "DL") continue;
        if (healthy < 2 && !w.injured(*p)) { ++healthy; continue; }
        PlayerFile& fl = w.file(p->id);
        fl.injuryGames = 2; // hurt, not long enough for IR
        fl.injuryLo = 1;
        fl.injuryHi = 3;
    }
    for (Player* p : w.on_team(team, Status::PracticeSquad)) w.file(p->id).elevated = false;
    GameDayCharts gameDay(w); // the game day's chart (off a game day the hurt linemen keep their places, Rob 2026-12-07)
    build_depth_chart(w, team);
    int fromEdge = 0;
    for (const auto& pk : team_packages(w, team)) {
        if (pk.side != "defence") continue;
        for (const auto& sl : pk.slots) {
            const auto& list = w.teams.at(team).depth.chart.at(pk.id).at(sl.id);
            INFO(pk.id << " " << sl.id << " (" << sl.role << ")");
            REQUIRE_FALSE(list.empty());
            fromEdge += (sl.role == "NT" || sl.role == "DT" || sl.role == "LDE" || sl.role == "RDE") && w.player(list.front())->group == "Edge";
        }
    }
    CHECK(fromEdge > 0);
}
