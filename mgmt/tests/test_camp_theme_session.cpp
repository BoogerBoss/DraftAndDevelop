// #127 Camp theme through the bridge and the session: the bridge's Reader adds the theme's game-day delta (weeks 1-4
// only) and Business as usual's fewer fouls; the session's camp theme view, your pick and position battles journalled,
// a save replaying them, the theme named at camp opening as you picked it.
#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>

#include "footballmgmt/camp_theme.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/sim_team.h"

using namespace fmgmt;

TEST_CASE("camp theme (#127): the bridge reads the theme's game-day delta in weeks 1-4 only, and Business as usual's fewer fouls")
{
    Franchise f(DataDir(), {"stage4-8", 1293});
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    w.today = w.year.day_of("camp");
    name_camp_theme(w, A, "red_zone", "you");
    const Player* rb = nullptr;
    const Player* lb = nullptr;
    for (const Player* p : w.on_team(A, Status::Roster)) {
        if (!rb && p->group == "RB") rb = p;
        if (!lb && p->group == "LB") lb = p;
    }
    REQUIRE(rb);
    REQUIRE(lb);
    const int legDrive = rb->rating_i(w.pd.rating("leg_drive")), tackling = lb->rating_i(w.pd.rating("tackling"));
    w.today = w.year.weekGames[0];
    CHECK(sim_team_detail::Reader{w, *rb}.r("leg_drive") == std::min(99, legDrive + 5));
    CHECK(sim_team_detail::Reader{w, *lb}.r("tackling") == std::min(99, tackling + 5));
    CHECK(sim_team_detail::Reader{w, *rb}.r("tackling") == rb->rating_i(w.pd.rating("tackling"))); // the defence's, not his
    const fsim::SkillRatings s = sim_team_detail::skill(w, *lb);
    CHECK(s.tackling == std::min(99, tackling + 5));
    w.today = w.year.weekGames[4];
    CHECK(sim_team_detail::Reader{w, *rb}.r("leg_drive") == legDrive);
    // Business as usual: the discipline the bridge sends rises (about 10 % fewer fouls) in weeks 1-4
    Franchise g(DataDir(), {"stage4-8", 1294});
    World& v = g.w();
    const std::string B = v.L.teams[0].id;
    v.today = v.year.day_of("camp");
    name_camp_theme(v, B, "business_as_usual", "you");
    const Player* ol = nullptr;
    for (const Player* p : v.on_team(B, Status::Roster))
        if (!ol && p->group == "OL" && p->trait_h(v.pd, "penalty_proneness") > 2) ol = p;
    REQUIRE(ol);
    v.today = v.year.weekGames[0];
    const int on = sim_team_detail::Reader{v, *ol}.penalties();
    v.today = v.year.weekGames[4];
    const int off = sim_team_detail::Reader{v, *ol}.penalties();
    CHECK(on > off);
}

TEST_CASE("camp theme (#127): the session's view, your pick and battles are journalled, a save replays them, camp names your pick [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 1295;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const std::string T = s.team();
    REQUIRE_FALSE(T.empty());
    const int sug = camp_theme_suggest_day(w), camp = w.year.day_of("camp");
    for (int i = 0; i < 200 && w.today <= sug; ++i) s.fast_forward(sug + 1);
    REQUIRE(w.today > sug);
    REQUIRE(w.today <= camp);
    // the head coach's suggestion is a decision to-do
    int todo = 0;
    for (const auto& t : s.todos()) todo += t.kind == "camp_theme" && t.decision;
    CHECK(todo == 1);
    const Json v = s.camp_theme();
    CHECK(v.at("pickOpen").get<bool>());
    CHECK_FALSE(v.at("suggestion").at("theme").get<std::string>().empty());
    CHECK_FALSE(v.at("suggestion").at("reason").get<std::string>().empty());
    CHECK(v.at("themes").size() == 10);
    const std::size_t before = s.journal_size();
    CHECK(s.set_camp_theme("turnover_battle").empty());
    // a battle on your chart
    std::string pkg, slot;
    std::vector<std::string> ids;
    for (const auto& [pk, slots] : w.teams.at(T).depth.chart) {
        if (pk != "base_off" || !ids.empty()) continue;
        for (const auto& [sl, list] : slots) {
            std::vector<std::string> x;
            for (const auto& id : list)
                if (const Player* p = w.player(id); p && p->teamId == T && p->status == Status::Roster && std::find(x.begin(), x.end(), id) == x.end()) x.push_back(id);
            if (x.size() >= 2) { pkg = pk; slot = sl; ids = {x[0], x[1]}; break; }
        }
    }
    REQUIRE(ids.size() == 2);
    CHECK(s.name_battle(pkg, slot, ids).empty());
    CHECK(s.journal_size() == before + 2);
    CHECK(s.camp_theme().at("battles").size() == 1);
    // a save replays them
    const std::string path = (std::filesystem::temp_directory_path() / "fmgmt_camp_theme_save.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE(l);
    CHECK(l->w().teams.at(T).campThemePick == "turnover_battle");
    CHECK(battle_of(l->w(), T, ids[0]) != nullptr);
    std::filesystem::remove(path);
    // camp opens: your pick is named; the suggestion's to-do closes
    for (int i = 0; i < 200 && w.today <= camp; ++i) s.fast_forward(camp + 1);
    CHECK(camp_theme_of(w, T) == "turnover_battle");
    CHECK(w.teams.at(T).campThemeBy == "you");
    for (const auto& t : s.todos())
        if (t.kind == "camp_theme") CHECK_FALSE(t.open);
    CHECK(s.camp_theme().at("named").get<bool>());
}
