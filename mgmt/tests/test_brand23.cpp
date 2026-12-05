// Group 10 M6: #23 league identity - slots and identities, Build your own team, the rebrand (unveiled on draft day,
// paid by the owner, fans and merchandise), the throwback, AI rebrands from the pool, the name check, saves.
#include <doctest/doctest.h>

#include <cstdio>
#include <filesystem>
#include <set>

#include "footballmgmt/brand.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/leaguegen.h"

using namespace fmgmt;

namespace {

Json a_build(const std::string& slot, bool fresh = false, const std::string& history = "continue")
{
    return Json{{"slot", slot},        {"city", "Gotham Bay"},   {"name", "Lighthouses"}, {"primary", "#7A1F5C"},
                {"secondary", "#9EE493"}, {"logo", "lantern"}, {"stadiumName", "Beacon Park"}, {"concept", "a lighthouse beam"},
                {"history", history},  {"fresh", fresh}};
}

std::string mate_of(const World& w, const std::string& team)
{
    for (const auto& t : w.L.teams)
        if (t.id != team && t.divisionId == w.L.team(team).divisionId) return t.id;
    return "";
}

} // namespace

TEST_CASE("brand23: the shipped slots wear one identity each; every shipped and pool name passes the name check")
{
    Franchise f(DataDir(), {"default-32", 2301});
    const World& w = f.w();
    REQUIRE(w.brand.ready);
    std::set<std::string> logos;
    for (const auto& l : w.dir.cached("league/logos.json").at("logos")) logos.insert(l.value("id", ""));
    for (const auto& t : w.L.teams) {
        CHECK(logos.count(t.logo));
        CHECK(!t.stadium.name.empty());
        const auto& eras = w.brand.teams.at(t.id).eras;
        REQUIRE(eras.size() == 1);
        CHECK(eras[0].from == t.founded);
        CHECK(eras[0].fullName == t.fullName);
        CHECK(identity_in(w, t.id, w.year.season) == &eras[0]);
    }
    const auto problems = name_check(DataDir());
    for (const auto& p : problems) MESSAGE(p);
    CHECK(problems.empty());
}

TEST_CASE("brand23: Build your own team - any slot, a typed city, colours checked against the division, history choice, fresh players")
{
    const DataDir dir;
    Franchise base(dir, {"default-32", 2302});
    const std::string slot = base.w().L.teams[3].id, mate = mate_of(base.w(), slot);
    // the checks: colours too close to a division mate's, bad hex, an unknown slot or logo
    Json clash = a_build(slot);
    clash["primary"] = base.w().L.team(mate).primary;
    clash["secondary"] = base.w().L.team(mate).secondary;
    CHECK(check_build(dir, base.w().L, clash).find("too close") != std::string::npos);
    Json bad = a_build(slot);
    bad["primary"] = "blue";
    CHECK(!check_build(dir, base.w().L, bad).empty());
    CHECK(!check_build(dir, base.w().L, a_build("NOPE")).empty());
    Json nologo = a_build(slot);
    nologo["logo"] = "nope";
    CHECK(!check_build(dir, base.w().L, nologo).empty());
    CHECK(check_build(dir, base.w().L, a_build(slot)).empty());
    // the built team: its slot's division, rival, founding year, place and capacity; its own name, colours, logo, stadium name
    Franchise f(dir, {"default-32", 2302, a_build(slot, false, "relaunch")});
    const World& w = f.w();
    const Team& t = w.L.team(slot);
    const Team& was = base.w().L.team(slot);
    CHECK(t.fullName == "Gotham Bay Lighthouses");
    CHECK(t.city == "Gotham Bay");
    CHECK(t.cityId == was.cityId);
    CHECK(t.divisionId == was.divisionId);
    CHECK(t.rivalId == was.rivalId);
    CHECK(t.founded == was.founded);
    CHECK(t.stadium.capacity == was.stadium.capacity);
    CHECK(t.stadium.name == "Beacon Park");
    CHECK(t.logo == "lantern");
    const TeamBrand& b = w.brand.teams.at(slot);
    REQUIRE(b.eras.size() == 2);
    CHECK(b.eras[0].fullName == was.fullName);
    CHECK(b.eras[0].to == w.year.season - 1);
    CHECK(b.eras[1].how == "built");
    CHECK(b.history == "relaunch");
    CHECK(b.relaunched == w.year.season);
    // the same players unless "generate fresh" (your team only)
    auto roster = [](const World& x, const std::string& id) {
        std::set<std::string> names;
        for (const auto& p : x.st.players)
            if (p.teamId == id) names.insert(p.name());
        return names;
    };
    CHECK(roster(w, slot) == roster(base.w(), slot));
    Franchise fresh(dir, {"default-32", 2302, a_build(slot, true)});
    CHECK(roster(fresh.w(), slot) != roster(base.w(), slot));
    CHECK(roster(fresh.w(), mate) == roster(base.w(), mate));
    CHECK(fresh.w().brand.teams.at(slot).history == "continue");
}

TEST_CASE("brand23: a rebrand before the first draft - unveiled on draft day, the owner pays, fans react, new jerseys sell")
{
    Franchise f(DataDir(), {"default-32", 2303});
    World& w = f.w();
    const std::string team = w.L.teams.front().id;
    const std::string oldName = w.L.team(team).fullName, city = w.L.team(team).city, stadium = w.L.team(team).stadium.name;
    REQUIRE(rebrand_window(w));
    IdentityEra next;
    next.name = "Beacons";
    next.primary = "#0B2545";
    next.secondary = "#F4D35E";
    next.logo = "star";
    IdentityEra clash = next;
    clash.primary = w.L.team(mate_of(w, team)).primary;
    clash.secondary = w.L.team(mate_of(w, team)).secondary;
    CHECK(!start_rebrand(w, team, clash).empty());
    REQUIRE(start_rebrand(w, team, next).empty());
    CHECK(!start_rebrand(w, team, next).empty()); // one at a time
    CHECK(w.L.team(team).fullName == oldName);    // not until draft day
    const double hardcore = w.teams.at(team).business.sat.at("hardcore"), casual = w.teams.at(team).business.sat.at("casual");
    const int draft = w.year.day_of("draft");
    f.run_until(draft + 1);
    CHECK(w.L.team(team).fullName == city + " Beacons");
    CHECK(w.L.team(team).stadium.name == stadium); // never the stadium's name in a rebrand
    CHECK(!rebrand_window(w));
    IdentityEra again = next;
    again.name = "Lamplighters";
    CHECK(!start_rebrand(w, team, again).empty()); // the window closed at the draft
    const TeamBrand& b = w.brand.teams.at(team);
    REQUIRE(b.eras.size() == 2);
    CHECK(b.eras[0].fullName == oldName);
    CHECK(b.eras[0].to == w.year.season - 1);
    CHECK(b.eras[1].from == w.year.season);
    CHECK(identity_in(w, team, w.year.season)->name == "Beacons");
    CHECK(identity_in(w, team, w.year.season - 1)->fullName == oldName);
    CHECK(b.paidM.at(w.year.season) == doctest::Approx(8.0 * price_index(w, w.year.season)));
    // an old identity (founded long ago): hardcore fans dip hard, casual fans rise
    CHECK(w.teams.at(team).business.sat.at("hardcore") < hardcore - 10);
    CHECK(w.teams.at(team).business.sat.at("casual") > casual);
    CHECK(brand_fan_term(w, team, "hardcore") < -10);
    CHECK(brand_merch_mult(w, team) == doctest::Approx(1.12));
    bool news = false;
    for (const auto& n : w.news) news = news || (n.kind == "brand" && n.team == team);
    CHECK(news);
    // the forecast in words
    const auto fc = rebrand_forecast(w, team, false);
    CHECK(fc.front().first == "hardcore");
    CHECK(fc.front().second.find("dislike") != std::string::npos);
    const Json v = brand_view(w, team);
    CHECK(v.at("identities").size() == 2);
    CHECK(v.at("throwbackCostM").get<double>() == doctest::Approx(v.at("costM").get<double>() * 0.5));
}

TEST_CASE("brand23: a season on - fans come back, a throwback restores the old name at half the cost, saves replay it [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2304;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const std::string team = w.L.teams.front().id;
    const std::string oldName = w.L.team(team).fullName;
    REQUIRE(s.rebrand({{"name", "Beacons"}, {"primary", "#0B2545"}, {"secondary", "#F4D35E"}, {"logo", "star"}, {"concept", "harbour beacon"}}).empty());
    s.fast_forward(w.year.day_of("season_end") + 1);
    CHECK(w.L.team(team).name == "Beacons");
    bool todo = false;
    for (const auto& t : s.todos()) todo = todo || t.text.find("New identity unveiled") != std::string::npos;
    CHECK(todo);
    // a season later the fans' pull has faded part of the way (it is gone after recoverDays)
    const double left = brand_fan_term(w, team, "hardcore") / w.brand.teams.at(team).effects.front().sat.at("hardcore");
    MESSAGE("hardcore pull left at season end: " << left);
    CHECK(left > 0.3);
    CHECK(left < 0.9);
    REQUIRE(rebrand_window(w));
    REQUIRE(s.throwback(0).empty());
    const int season = w.year.season;
    s.fast_forward(w.year.nextStart + 1);
    s.fast_forward(w.year.day_of("draft") + 1);
    REQUIRE(w.year.season == season + 1);
    REQUIRE(w.year.season == w.brand.teams.at(team).eras.back().from);
    CHECK(w.L.team(team).fullName == oldName);
    const TeamBrand& b = w.brand.teams.at(team);
    CHECK(b.eras.back().how == "throwback");
    CHECK(b.eras.size() == 3);
    CHECK(b.paidM.at(w.year.season) == doctest::Approx(4.0 * price_index(w, w.year.season)));
    CHECK(b.effects.back().sat.at("hardcore") > 0); // hardcore fans like a throwback
    // the save replays the rebrand and the throwback
    const std::string path = (std::filesystem::temp_directory_path() / "fsim_save_brand23.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->fingerprint() == s.fingerprint());
    CHECK(l->w().L.team(team).fullName == oldName);
    CHECK(l->w().brand.teams.at(team).eras.size() == 3);
    std::remove(path.c_str());
}

TEST_CASE("brand23: an AI rebrand takes a pool name for its city; a built team's save keeps the build")
{
    Franchise f(DataDir(), {"default-32", 2305});
    World& w = f.w();
    const std::string team = w.L.teams[5].id;
    // the soak's forced rebrand uses the AI's pool pick: started at a season's end, unveiled the next draft day. Here the
    // window is open now, so it is started by hand from the same pool and unveiled on the first draft day.
    const Json& pool = w.dir.cached("league/identity-pool.json").at("pool").at(team);
    IdentityEra next;
    next.name = pool[0].value("name", "");
    next.primary = pool[0].value("primary", "");
    next.secondary = pool[0].value("secondary", "");
    next.logo = pool[0].value("logo", "");
    next.how = "ai";
    REQUIRE(start_rebrand(w, team, next).empty());
    f.run_until(w.year.day_of("draft") + 1);
    CHECK(w.L.team(team).name == pool[0].value("name", ""));
    CHECK(w.brand.teams.at(team).eras.back().how == "ai");

    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2306;
    o.simGames = false;
    GameSession probe(o);
    o.build = a_build(probe.w().L.teams[2].id);
    GameSession s(o);
    CHECK(s.team() == o.build.value("slot", ""));
    CHECK(s.w().L.team(s.team()).fullName == "Gotham Bay Lighthouses");
    const std::string path = (std::filesystem::temp_directory_path() / "fsim_save_brand23b.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->w().L.team(s.team()).fullName == "Gotham Bay Lighthouses");
    CHECK(l->team() == s.team());
    std::remove(path.c_str());
}
