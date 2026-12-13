// The game session (ui-prototype milestone 3): stops, the next-stop line, to-dos and commands.
#include <doctest/doctest.h>

#include <cstdio>
#include <filesystem>
#include <map>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/seat.h"

using namespace fmgmt;

namespace {

SessionOptions opts(std::uint64_t seed, bool sim = true)
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = seed;
    o.simGames = sim;
    return o;
}

// Continue until a stop of this kind, taking the staff's 48 at each game-day check-in and handing a chart with holes
// to the head coach (other to-dos are left alone). Bounded: a hold that never clears fails the test
// instead of looping (an unbounded loop here once ate the machine's memory, 2026-12-08).
void reach(GameSession& s, StopKind kind, int maxStops = 400)
{
    for (int i = 0; i < maxStops && s.stop().kind != kind; ++i) {
        const Stop st = s.advance();
        if (st.kind == StopKind::DepthChart) s.delegate_depth(true);
        for (const auto& t : std::vector<TodoItem>(s.todos())) {
            if (t.open && (t.kind == "actives" || t.kind == "discipline")) s.todo_accept(t.id); // the 48; a card by the code
            if (t.open && t.kind == "staff_move" && t.wall) s.staff_answer(t.id, "fix"); // a wall: the staff's fix this once
        }
    }
    REQUIRE_MESSAGE(s.stop().kind == kind, "never reached " << std::string(to_string(kind)) << "; held at " << s.stop().label);
}

} // namespace

TEST_CASE("game session: a league year stops at every default and hard stop, and nowhere else [slow]")
{
    GameSession s(opts(7201));
    const World& w = s.w();
    const int season = w.year.season;
    std::set<StopKind> kinds;
    std::set<int> hardDays;
    for (int d = w.today + 1; d < w.year.nextStart; ++d)
        if (s.stop_on(d, false).hard) hardDays.insert(d);
    int stops = 0;
    std::set<int> visited;
    while (s.w().year.season == season && stops < 200) {
        const Stop predicted = s.next_stop();
        const Stop got = s.advance();
        ++stops;
        CHECK(got.day == s.w().today);
        CHECK(got.kind != StopKind::None);
        // Continue never runs past a hard stop
        visited.insert(got.day);
        if (s.w().year.season == season)
            for (int d : hardDays)
                if (d <= got.day) CHECK_MESSAGE(visited.count(d), "skipped the hard stop on " << date_label(d));
        // the next-stop box said where it would pause (no decision appeared on the way)
        // (a career stop - an approach, an interview, an offer - comes unannounced, like a decision)
        if (got.kind != StopKind::Saturday && got.kind != StopKind::Career && s.open_decisions() == 0)
            CHECK_MESSAGE(predicted.day == got.day, "predicted " << std::string(to_string(predicted.kind)) << ", stopped at " << got.label);
        kinds.insert(got.kind);
        // keep decisions from piling up: take the staff's word (a game day's holes, then its check-in: each a stop)
        for (const auto& t : std::vector<TodoItem>(s.todos()))
            if (t.open) {
                s.todo_accept(t.id);
                kinds.insert(s.stop().kind);
            }
        kinds.insert(s.stop().kind); // after the check-in's 48: game day
    }
    for (StopKind k : {StopKind::CheckIn})
        CHECK_MESSAGE(kinds.count(k), "never stopped at " << std::string(to_string(k)));
    for (StopKind k : {StopKind::FreeAgency, StopKind::Draft, StopKind::Cutdown, StopKind::GameDay, StopKind::MondayRecap, StopKind::TradeDeadline, StopKind::Playoffs})
        CHECK_MESSAGE(kinds.count(k), "never stopped at " << std::string(to_string(k)));
    // a regular season is 3 stops a week or so, not one a day
    CHECK(stops < 3 * static_cast<int>(w.year.weekGames.size()) + 17); // (+1: week 1's practice ask, six days before the opener; +1 M8: the negotiating window's free agency pop-up)
    CHECK(s.w().history.size() >= 1);
}

TEST_CASE("game session: the sim plays the games; the placeholder stays available [slow]")
{
    GameSession sim(opts(7202, true));
    GameSession ph(opts(7202, false));
    for (GameSession* s : {&sim, &ph})
        reach(*s, StopKind::MondayRecap);
    CHECK(sim.engine().gamesPlayed > 0);
    CHECK(ph.engine().gamesPlayed == 0);
    REQUIRE(sim.last_game());
    CHECK(sim.engine().box(sim.last_game()->gameId) != nullptr);
    CHECK(!ph.w().season.results.empty());
}

TEST_CASE("game session: commands - depth chart, sign and release")
{
    GameSession s(opts(7203, false));
    reach(s, StopKind::Cutdown); // the cut-down fills the market
    s.advance();
    World& w = s.w();
    const std::string me = s.team();
    build_depth_chart(w, me);
    // the depth chart: make the backup quarterback the starter
    const auto qbs = w.teams.at(me).depth.chart.at("base_off").at("QB");
    REQUIRE(qbs.size() >= 2);
    CHECK(s.move_depth("base_off", "QB", 1, 0) == "");
    CHECK(w.teams.at(me).depth.chart.at("base_off").at("QB").front() == qbs[1]);
    // release the worst player, then sign a free agent
    Player* worst = nullptr;
    for (Player* p : w.on_team(me, Status::Roster))
        if (!worst || p->overall < worst->overall) worst = p;
    REQUIRE(worst);
    const std::string cut = worst->id;
    CHECK(s.release(cut) == "");
    CHECK(w.player(cut)->teamId != me);
    std::string fa;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && (fa.empty() || p.overall < w.player(fa)->overall)) fa = p.id; // the cheapest: he fits under the cap
    REQUIRE(!fa.empty());
    const std::string err = s.sign_free_agent(fa);
    CHECK_MESSAGE(err == "", err);
    if (err.empty()) CHECK(w.player(fa)->teamId == me);
}

TEST_CASE("game session: a trade offer to you waits on the to-do list until you answer")
{
    GameSession s(opts(7204, false));
    World& w = s.w();
    const std::string me = s.team(), them = w.L.teams[1].id;
    auto best = [&](const std::string& team, const char* group) {
        Player* out = nullptr;
        for (Player* p : w.on_team(team, Status::Roster))
            if (p->group == group && (!out || p->overall > out->overall)) out = p;
        return out;
    };
    Player* mine = best(me, "WR");
    Player* theirs = best(them, "WR");
    REQUIRE(mine);
    REQUIRE(theirs);
    TradeProposal t;
    t.from = them;
    t.to = me;
    t.fromPlayers = {theirs->id};
    t.toPlayers = {mine->id};
    CHECK(execute_trade(w, t) == "held for the user"); // the AI's offer goes through the session's gate
    CHECK(mine->teamId == me);
    REQUIRE(s.offers().size() == 1);
    CHECK(s.open_decisions() == 1);
    const TodoItem& item = s.todos().back();
    CHECK(item.kind == "trade_offer");
    CHECK(item.decision);
    const std::string r = s.accept_offer(s.offers().back().id);
    CHECK_MESSAGE(r == "", r);
    if (r.empty()) {
        CHECK(w.player(mine->id)->teamId == them);
        CHECK(w.player(theirs->id)->teamId == me);
    }
    CHECK(s.open_decisions() == 0);
    // a second offer, delegated: the staff answer it at the end of the day
    TradeProposal t2;
    for (Player* a : w.on_team(them, Status::Roster)) {
        for (Player* b : w.on_team(me, Status::Roster))
            if (a->group == b->group && a->group != "QB" && check_trade(w, TradeProposal{them, me, {a->id}, {b->id}, {}, {}, {}, "player"}).empty()) {
                t2 = TradeProposal{them, me, {a->id}, {b->id}, {}, {}, {}, "player"};
                break;
            }
        if (!t2.from.empty()) break;
    }
    REQUIRE(!t2.from.empty());
    CHECK(execute_trade(w, t2) == "held for the user");
    CHECK(s.todo_delegate(s.todos().back().id) == "");
    CHECK(s.delegated().count("trade_offer"));
    s.advance(); // the day ends: the staff answer it
    CHECK(!s.offers().back().open);
}

TEST_CASE("game session: the next-stop line names the stop and the days to it")
{
    GameSession s(opts(7205, false));
    const Stop n = s.next_stop();
    REQUIRE(n.kind != StopKind::None);
    const std::string line = s.next_stop_line();
    CHECK(line.find("Next stop: ") == 0);
    CHECK(line.find(std::to_string(n.day - s.w().today) + " day") != std::string::npos);
    CHECK(!s.next_stop_detail().empty());
}

// ---------------------------------------------------------------- your seat and your deals (Rob 2026-12-09)

#include <cstdio>
#include <filesystem>

#include "footballmgmt/owner.h"
#include "footballmgmt/seat.h"

TEST_CASE("game session: fired, nothing holds for you; the job market's commands take you to a new club and the session follows [slow]")
{
    GameSession s(opts(7211, false));
    World& w = s.w();
    const std::string first = s.team();
    REQUIRE(s.in_seat());
    s.advance(); // your career in the seat starts with the league's first day
    REQUIRE(seat_holder(w, first) == "you");
    // you and another club's GM fired at the league year's start: an opening, the guarantee's direct offer due
    std::string other;
    for (const auto& t : w.L.teams)
        if (t.id != first && other.empty()) other = t.id;
    w.teams.at(other).owner.spellWarned = true;
    fire_gm(w, other, "test");
    w.teams.at(first).owner.spellWarned = true;
    fire_gm(w, first, "test");
    w.you.directDue = true;
    s.advance();
    CHECK_FALSE(s.in_seat());
    CHECK(s.team() == first); // your last club, for its views
    CHECK_FALSE(w.teams.at(first).depth.owned);  // its head coach's chart now
    CHECK_FALSE(w.teams.at(first).activesOwned);
    // the market: express interest, answer the owner, take the first offer at your price
    // (a club's search opens once its season is over)
    std::string took;
    std::set<std::string> asked;
    bool sawOpening = false;
    for (int i = 0; i < 400 && took.empty(); ++i) {
        for (const auto& t : s.job_openings()) {
            sawOpening = true;
            if (asked.insert(t).second) s.job_interest(t);
        }
        for (const auto& iv : s.job_interviews()) {
            std::map<std::string, std::string> a;
            for (const auto& q : iv.questions)
                for (const auto& qq : w.dir.cached("owner/interviews.json").at("questions"))
                    if (qq.at("id").get<std::string>() == q) a[q] = qq.at("replies")[0].at("id").get<std::string>();
            CHECK(s.job_interview(iv.id, a) == "");
        }
        for (const auto& o : s.job_offers()) {
            CHECK(s.job_accept(o.id, o.ask + 1000) != ""); // never over your price
            CHECK(s.job_accept(o.id) == "");
            took = o.team;
            break;
        }
        if (!took.empty()) break;
        const Stop st = s.advance();
        CHECK(st.kind != StopKind::CheckIn);    // out of work: no club's holds
        CHECK(st.kind != StopKind::DepthChart);
        for (const auto& t : s.todos())
            if (t.open) s.todo_accept(t.id);
    }
    CHECK(sawOpening);
    REQUIRE_FALSE(took.empty());
    CHECK(s.in_seat());
    CHECK(s.team() == took);
    CHECK(w.userTeam == took);
    CHECK(w.teams.at(took).depth.owned); // your chart at the new club (as its staff left it)
}

TEST_CASE("game session: a rework (a raise, a pay cut he refuses) and a restructure through the session; a save replays them [slow]")
{
    GameSession s(opts(7212, false));
    World& w = s.w();
    const std::string me = s.team();
    // a veteran on a deal with a base a restructure can convert, and a rework allowed
    const Player* vet = nullptr;
    for (const Player* p : w.on_team(me, Status::Roster)) {
        bool rework = false, restructure = false;
        for (const auto& d : s.deals(p->id)) {
            rework = rework || (d.kind == "rework" && d.allowed);
            restructure = restructure || (d.kind == "restructure" && d.allowed);
        }
        if (rework && restructure && (!vet || p->overall > vet->overall)) vet = p;
    }
    REQUIRE(vet);
    const std::string id = vet->id;
    const std::uint64_t before = s.fingerprint();
    // a pay cut of everything over the minimum: he says no, and says why
    const std::string cut = s.rework(id, 0, 0, 100'000'000);
    CHECK_FALSE(cut.empty());
    CHECK(s.rework("nobody", 1'000'000, 0, 0) == "he isn't on your team");
    CHECK(s.rework(id, 500'000, 0, 0) == "");      // a raise: his first renegotiation
    CHECK(s.restructure_deal(id, 1'000'000) == ""); // base into bonus
    CHECK(s.fingerprint() != before);
    const std::string path = (std::filesystem::temp_directory_path() / "fsim_deals.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->fingerprint() == s.fingerprint());
    std::remove(path.c_str());
}

TEST_CASE("game session: #99 a just-hired start [slow] - out of work on Black Monday, job-market stops, hired, the session's team follows; a save replays it")
{
    GameSession s(opts(7299, false));
    CHECK(s.stop().kind == StopKind::Start);
    CHECK(s.start_just_hired("Rob Test") == "");
    CHECK(s.out_of_work());
    CHECK(s.stop().kind == StopKind::JobMarket);
    CHECK(s.stop().hard);
    CHECK(s.w().today == just_hired_black_monday(s.w()) + 1);
    CHECK(s.choose_team(s.w().L.teams[1].id) != ""); // the owners decide
    CHECK(s.start_just_hired() != "");               // once
    // Continue stops at each interview and offer; answer with the first reply; take the first offer
    int offer = -1;
    for (int guard = 0; guard < 60 && offer < 0; ++guard) {
        for (const auto& iv : s.w().youInterviews)
            if (!iv.done && s.w().today <= iv.deadline) {
                std::map<std::string, std::string> a;
                for (const auto& q : iv.questions)
                    for (const auto& qq : s.w().dir.cached("owner/interviews.json").at("questions"))
                        if (qq.at("id").get<std::string>() == q) a[q] = qq.at("replies")[0].at("id").get<std::string>();
                CHECK(s.job_answer_interview(iv.id, a) == "");
            }
        for (const auto& o : s.w().seatOffers)
            if (o.state == "open") offer = o.id;
        if (offer < 0) s.advance();
    }
    REQUIRE(offer >= 0);
    CHECK(s.job_accept(offer) == "");
    CHECK_FALSE(s.out_of_work());
    CHECK(s.team() == s.w().you.team);
    CHECK(s.w().userTeam == s.team());
    CHECK(s.legacy().at("title") == "Career so far");
    CHECK(s.hall_of_fame().at("members").get<int>() > 0);
    // a save replays the start and the market
    const std::string path = (std::filesystem::temp_directory_path() / "fmgmt-just-hired.json").string();
    REQUIRE(s.save(path) == "");
    std::string error;
    const auto back = GameSession::load(path, error);
    REQUIRE_MESSAGE(back, error);
    CHECK(back->team() == s.team());
    CHECK(back->w().you.team == s.w().you.team);
    std::remove(path.c_str());
}
