// #123 Scheme eras: detection (a family past 35 % for 4+ seasons, a style shift), names, the fade, the set history's
// eras, the season-end news, the almanac's Eras page and the era index (100 = the era's league average).
#include <doctest/doctest.h>

#include "footballmgmt/analytics_types.h"
#include "footballmgmt/eras.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/league_timeline.h"

using namespace fmgmt;

namespace {

const Json& settings()
{
    static const Json j = DataDir().load("league/eras.json");
    return j;
}
const Json& schemes()
{
    static const Json j = DataDir().load("schemes/schemes.json");
    return j;
}

// seasons from `first`, the offensive family's share each season (the rest spread over four), defence spread out
std::vector<EraSeason> rows_of(int first, const std::string& fam, const std::vector<double>& shares)
{
    std::vector<EraSeason> rows;
    for (std::size_t i = 0; i < shares.size(); ++i) {
        EraSeason r;
        r.season = first + static_cast<int>(i);
        r.offence[fam] = shares[i];
        for (const char* o : {"west_coast", "spread", "power_run", "zone_run", "air_raid"}) // the rest spread over four
            if (o != fam) r.offence[o] += (1.0 - shares[i]) / 4.0;
        r.defence = {{"cover3", 0.3}, {"tampa2", 0.3}, {"two_high", 0.4 - 0.1}, {"pressure", 0.1}};
        r.style = {{"passRate", 0.56}, {"points", 22.0}, {"playAction", 0.2}, {"manRate", 0.3}};
        rows.push_back(r);
    }
    return rows;
}

const SchemeEra* find(const std::vector<SchemeEra>& v, const std::string& key)
{
    for (const auto& e : v)
        if (e.key == key) return &e;
    return nullptr;
}

} // namespace

TEST_CASE("eras123: a family above 35 % for 4+ seasons is an era from its first season; it ends when the shift fades")
{
    // 3 seasons above: no era
    auto v = detect_eras(settings(), schemes(), rows_of(2030, "air_raid", {0.4, 0.4, 0.4, 0.2, 0.2}));
    CHECK(find(v, "offence:air_raid") == nullptr);
    // 4+ seasons above, one off season inside (fade 2 keeps it), then two off seasons end it at its last season above
    v = detect_eras(settings(), schemes(), rows_of(2030, "air_raid", {0.2, 0.4, 0.4, 0.4, 0.4, 0.3, 0.4, 0.4, 0.2, 0.2, 0.2}));
    const SchemeEra* e = find(v, "offence:air_raid");
    REQUIRE(e);
    CHECK(e->from == 2031);
    CHECK(e->to == 2037);
    CHECK(e->name == "the Air Raid years");
    CHECK(e->plural);
    CHECK(era_title(*e) == "The Air Raid years (2031-2037)");
    CHECK(era_of_season(v, 2034) == e);
    CHECK(era_of_season(v, 2039) == nullptr); // transition
    // still running at the last season
    v = detect_eras(settings(), schemes(), rows_of(2030, "air_raid", {0.4, 0.4, 0.4, 0.4, 0.45}));
    REQUIRE(find(v, "offence:air_raid"));
    CHECK(find(v, "offence:air_raid")->to == 0);
    CHECK(era_title(*find(v, "offence:air_raid")) == "The Air Raid years (2030- )");
    // a defensive family's era reads "decade" and "is over"
    auto rows = rows_of(2030, "air_raid", {0.2, 0.2, 0.2, 0.2, 0.2});
    for (auto& r : rows) r.defence = {{"two_high", 0.5}, {"cover3", 0.5 - 0.1}, {"pressure", 0.1}};
    v = detect_eras(settings(), schemes(), rows);
    REQUIRE(find(v, "defence:two_high"));
    CHECK(find(v, "defence:two_high")->name == "the two-high decade");
    CHECK_FALSE(find(v, "defence:two_high")->plural);
    CHECK(find(v, "defence:cover3")); // 40 % holds too: two eras can run at once
}

TEST_CASE("eras123: a clear style shift for 4+ seasons against the seasons before is an era; inside a family era it is that era's")
{
    auto rows = rows_of(2030, "air_raid", std::vector<double>(14, 0.2));
    for (std::size_t i = 8; i < 13; ++i) rows[i].style["passRate"] = 0.61; // +5 points against 0.56 (shift 3)
    auto v = detect_eras(settings(), schemes(), rows);
    const SchemeEra* e = find(v, "style:passRate+");
    REQUIRE(e);
    CHECK(e->from == 2038);
    CHECK(e->to == 0); // one season back (fade 2: still running)
    CHECK(e->name == "the passing boom");
    CHECK(e->baseline == doctest::Approx(0.56));
    // too small a move: none
    for (std::size_t i = 8; i < 13; ++i) rows[i].style["passRate"] = 0.58;
    CHECK(find(detect_eras(settings(), schemes(), rows), "style:passRate+") == nullptr);
    // points down 3 a game: the defensive grind
    for (std::size_t i = 8; i < 14; ++i) rows[i].style["points"] = 19.0;
    REQUIRE(find(detect_eras(settings(), schemes(), rows), "style:points-"));
    // the same shift during an Air Raid era: the family explains it
    for (std::size_t i = 6; i < 14; ++i) rows[i].offence = {{"air_raid", 0.5}, {"west_coast", 0.5}};
    v = detect_eras(settings(), schemes(), rows);
    CHECK(find(v, "offence:air_raid"));
    CHECK(find(v, "style:points-") == nullptr);
}

TEST_CASE("eras123: the set history's running era carries on into the save and ends when its shift fades")
{
    auto v = detect_eras(settings(), schemes(), rows_of(2027, "spread", {0.4, 0.38, 0.2, 0.2}), "offence:spread", 2017);
    const SchemeEra* e = find(v, "offence:spread");
    REQUIRE(e);
    CHECK(e->carried);
    CHECK(e->from == 2017);
    CHECK(e->to == 2028);
}

TEST_CASE("eras123: the league - the set history's eras, the news when an era starts and ends, the Eras page, the era index")
{
    Franchise f(DataDir(), {"stage4-8", 12301});
    World& w = f.w();
    // the set history ships its eras (all ended before the save: it starts in transition)
    const auto seeded = all_eras(w);
    REQUIRE(seeded.size() >= 5);
    for (const auto& e : seeded) {
        CHECK(e.seeded);
        CHECK(e.to != 0);
        CHECK(e.to < 2027);
    }
    CHECK(era_view(w).at("setHistory").at("mixByDecade").contains("1980"));

    // six seasons of every club in the Air Raid: an era from the first, named when the 4th is done
    const int s0 = 3001;
    std::string you = w.userTeam.empty() ? w.L.teams.front().id : w.userTeam;
    w.userTeam = you;
    const auto play_season = [&](int s, const std::string& off) {
        Json teams = Json::object();
        SeasonResult sr;
        sr.season = s;
        int k = 0;
        for (const auto& t : w.L.teams) {
            teams[t.id] = {off, "cover3"};
            TeamRecord r;
            r.teamId = t.id;
            r.w = 10 - k;
            r.l = 7 + k;
            sr.standings.teams.push_back(r);
            ++k;
        }
        GameResult g;
        g.home = w.L.teams[0].id;
        g.away = w.L.teams[1].id;
        g.homeScore = 24;
        g.awayScore = 20;
        sr.results.push_back(g);
        sr.bracket.champion = w.L.teams[0].id;
        sr.complete = true;
        w.committee.schemeSeasons[s]["teams"] = teams;
        w.history.push_back(sr);
        eras_season_end(w);
    };
    for (int s = s0; s < s0 + 3; ++s) play_season(s, "air_raid");
    CHECK(league_events(w, -1, "era").empty());
    play_season(s0 + 3, "air_raid");
    auto ev = league_events(w, -1, "era");
    bool started = false;
    for (const auto* e : ev) started = started || e->text.find("the Air Raid years (since 3001)") != std::string::npos;
    CHECK(started);
    play_season(s0 + 4, "air_raid");
    play_season(s0 + 5, "air_raid");
    play_season(s0 + 6, "west_coast");
    const std::size_t before = league_events(w, -1, "era").size();
    play_season(s0 + 7, "west_coast");
    ev = league_events(w, -1, "era");
    REQUIRE(ev.size() > before);
    bool ended = false;
    for (const auto* e : ev) ended = ended || e->text.find("the Air Raid years are over. It ran 3001-3006.") != std::string::npos;
    CHECK(ended);
    // the cover3 era (every club, 8 seasons) still runs: no end line for it
    for (const auto* e : ev) CHECK(e->text.find("single-high decade is over") == std::string::npos);

    // the Eras page
    const Json v = era_view(w);
    const Json* air = nullptr;
    for (const auto& e : v.at("eras"))
        if (e.at("key") == "offence:air_raid") air = &e;
    REQUIRE(air);
    CHECK(air->at("title") == "The Air Raid years (3001-3006)");
    CHECK(air->at("champions").size() == 6);
    REQUIRE(air->at("definingTeams").size() >= 1);
    CHECK(air->at("definingTeams")[0].at("team") == w.L.teams[0].id);
    CHECK(air->at("yourLine") == "You ran Air Raid with the Air Raid years");
    CHECK(v.at("timeline").size() >= 8);
    CHECK(v.at("timeline").back().at("you").at("offence") == "west_coast");

    // the era index: two qualifying passers in the era, 4000 and 3000 yards in 16 games -> 114 and 86
    auto& P = w.analytics.players[s0 + 1];
    auto put = [&](const std::string& id, float yards) {
        PCounts c{};
        at(c, PC::games) = 16;
        at(c, PC::pass_att) = 500;
        at(c, PC::pass_yards) = yards;
        P[id].c = c;
    };
    put("eraQB1", 4000);
    put("eraQB2", 3000);
    CHECK(era_index(w, "eraQB1", s0 + 1, "pass_yards") == doctest::Approx(100.0 * 4000 / 3500));
    CHECK(era_index(w, "eraQB2", s0 + 1, "pass_yards") == doctest::Approx(100.0 * 3000 / 3500));
    CHECK(era_index(w, "eraQB1", s0 + 1, "rush_yards") < 0); // doesn't qualify
    const Json card = era_index_card(w, "eraQB1");
    CHECK(card.at("career").at("pass_yards").get<double>() == doctest::Approx(114));
    const auto centres = era_index_centres(w, "pass_yards");
    REQUIRE(centres.size() == 1); // the era running in 3002 (two began in 3001; the first listed is its era)
    CHECK(centres.begin()->first.find("@3001") != std::string::npos);
    CHECK(centres.begin()->second == doctest::Approx(100.0));
}
