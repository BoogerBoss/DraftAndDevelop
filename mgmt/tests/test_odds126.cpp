// #126 Betting odds (proposals/126-betting-odds.md): one fictional book's lines from public information only - the
// opener on Monday, moves through the week with a why line (a starting QB moves it most), the closing line kept on
// the result, futures, records against the spread, live moneylines, a league setting, and no effect on anything.
#include <doctest/doctest.h>

#include <cmath>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/odds.h"

using namespace fmgmt;

namespace {

struct Book {
    Franchise f{DataDir(), {"stage4-8", 12626}};
    World& w = f.w();
    Book() { build_all_depth_charts(w); }
    int gameDay(int week) const { return w.year.weekGames[static_cast<std::size_t>(week - 1)]; }
    // Monday of week 1: the openers and the futures
    void open_week1()
    {
        w.today = gameDay(1) - 6;
        odds_daily(w);
    }
    const Game& first_game() const
    {
        for (const auto& g : w.season.schedule.games)
            if (g.week == 1) return g;
        throw std::runtime_error("no week-1 game");
    }
    // every quarterback of a team out (whichever one the book counts as the starter), on Wednesday's to Friday's report
    void qbs_out(const std::string& team, int week)
    {
        InjuryReportWeek rep;
        rep.season = w.year.season;
        rep.week = week;
        for (Status s : {Status::Roster})
            for (Player* p : w.on_team(team, s)) {
                if (p->group != "QB") continue;
                PlayerFile& pf = w.file(p->id);
                pf.injuryGames = 3;
                pf.injuryLo = pf.injuryHi = 3;
                pf.injuryTier = "Serious";
                InjuryReportLine l;
                l.playerId = p->id;
                l.designation = "Out";
                l.days = {"Out", "Out", "Out"};
                rep.lines.push_back(l);
            }
        w.teams.at(team).injuryReports.push_back(rep);
    }
};

} // namespace

TEST_CASE("#126 prices: moneylines from a win chance carry the book's margin; spreads round to the half point")
{
    const auto even = moneyline_from_chance(0.5, 0.045);
    CHECK(even.first == -110);
    CHECK(even.second == -110);
    const auto fav = moneyline_from_chance(0.7, 0.045);
    CHECK(fav.first < -200);
    CHECK(fav.second > 150);
    CHECK(fav.second < 220);
    CHECK(chance_from_moneyline(-110) == doctest::Approx(110.0 / 210.0));
    CHECK(chance_from_moneyline(200) == doctest::Approx(1.0 / 3.0));
    // the two sides' implied chances add up to more than 1 (the book's margin)
    CHECK(chance_from_moneyline(fav.first) + chance_from_moneyline(fav.second) > 1.0);
    CHECK(formatted_half(3.26) == doctest::Approx(3.5));
    CHECK(formatted_half(-2.74) == doctest::Approx(-2.5));
    CHECK_FALSE(std::signbit(formatted_half(-0.2))); // no "-0"
    CHECK(futures_odds(0.25, 0.25) < futures_odds(0.05, 0.25));
    const LiveOdds live = live_moneyline(0.8, 0.045);
    CHECK(live.on);
    CHECK(live.home < 0);
    CHECK(live.away > 0);
    CHECK(live.text.find("ML") == 0);
}

TEST_CASE("#126 the opener: every game of the week on its Monday, futures beside it, the line from public information")
{
    Book B;
    REQUIRE(!B.w.season.schedule.games.empty());
    REQUIRE(odds_on(B.w)); // on by default (Q8)
    B.open_week1();
    int week1 = 0;
    for (const auto& g : B.w.season.schedule.games) {
        if (g.week != 1) continue;
        ++week1;
        const GameLine* l = game_line(B.w, g.id);
        REQUIRE(l);
        CHECK(l->openDay == B.w.today);
        CHECK(l->openSpread == l->spread);
        CHECK(std::fabs(l->spread * 2 - std::round(l->spread * 2)) < 1e-9); // half points
        CHECK(l->total > 20);
        CHECK(l->total < 80);
        CHECK(l->mlHome != 0);
        CHECK(l->mlAway != 0);
        REQUIRE(!l->moves.empty());
        CHECK(l->moves.front().kind == "open");
        CHECK(!line_text(B.w, *l).empty());
        CHECK_FALSE(l->closed);
    }
    CHECK(slate(B.w, 1).size() == static_cast<std::size_t>(week1));
    CHECK(slate(B.w, 2).empty()); // next week's open next Monday
    const FuturesBoard* F = futures(B.w);
    REQUIRE(F);
    CHECK(F->rows.size() == B.w.L.teams.size());
    double title = 0, div = 0, wins = 0;
    for (const auto& r : F->rows) {
        title += r.titleChance;
        div += r.divChance;
        wins += r.projWins;
        CHECK(r.winTotal == doctest::Approx(formatted_half(r.projWinsOpen)));
    }
    CHECK(title == doctest::Approx(1.0).epsilon(0.01));
    CHECK(div == doctest::Approx(static_cast<double>(B.w.L.divisions.size())).epsilon(0.01));
    CHECK(wins == doctest::Approx(static_cast<double>(B.w.season.schedule.games.size())).epsilon(0.01)); // one win a game
    CHECK(F->experts.empty()); // #55's experts aren't built
    const OJson j = futures_json(B.w);
    CHECK(j.contains("rows"));
}

TEST_CASE("#126 the week: a starting QB ruled out moves the line most, with its why; the closing line at kick-off")
{
    Book B;
    B.open_week1();
    const Game& g = B.first_game();
    const double open = game_line(B.w, g.id)->spread;
    B.qbs_out(g.home, 1);
    B.w.today = B.gameDay(1);
    odds_kickoff(B.w, 1);
    const GameLine* l = game_line(B.w, g.id);
    REQUIRE(l);
    CHECK(l->closed);
    CHECK(l->closeDay == B.w.today);
    CHECK(l->spread - open >= 4.0); // the home side's number grows: they're weaker without their QB
    bool qbMove = false;
    for (const auto& m : l->moves)
        if (m.qb) {
            qbMove = true;
            CHECK(m.kind == "injury");
            CHECK(m.why.find("QB") != std::string::npos);
            CHECK(m.why.find("Moved from") == 0);
            CHECK(m.day == B.w.today - 4); // Wednesday's report
        }
    CHECK(qbMove);
    CHECK(!line_open_text(B.w, *l).empty());
    // every other game of the week closed too
    for (const GameLine* x : slate(B.w, 1)) CHECK(x->closed);
}

TEST_CASE("#126 graded the Monday after: against the spread, over / under, the closing line kept on the result")
{
    Book B;
    B.open_week1();
    B.w.today = B.gameDay(1);
    odds_kickoff(B.w, 1);
    const Game& g = B.first_game();
    const GameLine before = *game_line(B.w, g.id);
    const auto rating0 = book_rating(B.w, g.home);
    // the home side wins by 30: covers any line this league sets, and the total goes over
    GameResult r{g.id, 1, g.home, g.away, 51, 21};
    B.w.season.results.push_back(r);
    B.w.today = B.gameDay(1) + 1;
    odds_daily(B.w);
    const GameLine* l = game_line(B.w, g.id);
    REQUIRE(l);
    CHECK(l->graded);
    CHECK(l->ats == "home");
    CHECK(l->ou == "over");
    CHECK(l->spread == before.spread); // the closing line stays
    CHECK(line_result_text(B.w, *l).find("Closed") == 0);
    const AtsRecord h = ats_record(B.w, g.home), a = ats_record(B.w, g.away);
    CHECK(h.covers == 1);
    CHECK(a.fails == 1);
    CHECK(h.overs == 1);
    CHECK(closing_win_chance(B.w, g.id, g.home) + closing_win_chance(B.w, g.id, g.away) == doctest::Approx(1.0));
    // the rating learned from it
    CHECK(book_rating(B.w, g.home).first > rating0.first); // 51 points: more than the book expected
    CHECK(B.w.odds.soak.at("games") == doctest::Approx(1.0));
    // the next week opened the same Monday
    CHECK(!slate(B.w, 2).empty());
}

TEST_CASE("#126 the league setting: off, there are no lines, futures, live odds or mentions")
{
    Book B;
    B.w.st.league.rules.sliders.bettingLines = false;
    const std::size_t news = B.w.news.size();
    B.open_week1();
    B.w.today = B.gameDay(1);
    odds_kickoff(B.w, 1);
    CHECK_FALSE(odds_on(B.w));
    CHECK(B.w.odds.lines.empty());
    CHECK(futures(B.w) == nullptr);
    CHECK(slate(B.w, 1).empty());
    CHECK(game_line(B.w, B.first_game().id) == nullptr);
    CHECK_FALSE(live_moneyline(B.w, 0.6).on);
    CHECK(B.w.news.size() == news);
}

TEST_CASE("#126 no effect on anything: the same league with lines on and off plays the same games [slow]")
{
    Book on, off;
    off.w.st.league.rules.sliders.bettingLines = false;
    const int until = on.gameDay(3) + 2;
    on.f.run_until(until);
    off.f.run_until(until);
    REQUIRE(on.w.season.results.size() == off.w.season.results.size());
    for (std::size_t i = 0; i < on.w.season.results.size(); ++i) {
        CHECK(on.w.season.results[i].homeScore == off.w.season.results[i].homeScore);
        CHECK(on.w.season.results[i].awayScore == off.w.season.results[i].awayScore);
    }
    CHECK(on.w.log.size() == off.w.log.size());
    CHECK(!on.w.odds.lines.empty());
    CHECK(off.w.odds.lines.empty());
    // and the lines were graded as the weeks went by
    int graded = 0;
    for (const auto& [k, l] : on.w.odds.lines) graded += l.graded;
    CHECK(graded > 0);
}
