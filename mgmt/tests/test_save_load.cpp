// Save and load (the UI prototype's saves): a save is the league's options plus every command since; loading replays
// them and checks the league came out the same.
#include <doctest/doctest.h>

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/game_session.h"

using namespace fmgmt;

namespace {

SessionOptions opts(std::uint64_t seed)
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = seed;
    return o;
}

std::string temp_file(const char* name)
{
    return (std::filesystem::temp_directory_path() / name).string();
}

std::string read_all(const std::string& path)
{
    std::ifstream f(path, std::ios::binary);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void write_all(const std::string& path, const std::string& text)
{
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    f << text;
}

// Your first regular-season game day.
int first_game_day(const GameSession& s)
{
    return s.w().year.weekGames.empty() ? s.w().today + 1 : s.w().year.weekGames.front();
}

} // namespace

namespace {
// Game day's holds, as a user who takes the staff's word: the chart's holes to the head coach, then the staff's 48
// The staff pop-ups up now: a wall (a week's practice with none set) the staff's this once, the others left to you
void settle_walls(GameSession& s)
{
    auto settle = [&] {
        int n = 0;
        for (const auto& t : std::vector<TodoItem>(s.todos()))
            if (t.open && t.kind == "staff_move") n += s.staff_answer(t.id, t.wall ? "fix" : "mine") == "";
        return n;
    };
    // (a stop on a pop-up's day before they're up: Continue raises them and holds there)
    if (settle() == 0 && s.stop().kind == StopKind::StaffMove) {
        const int day = s.w().today;
        s.advance();
        REQUIRE(s.w().today == day);
        settle();
    }
}

void through_holds(GameSession& s)
{
    settle_walls(s);
    if (s.stop().kind == StopKind::DepthChart) REQUIRE(s.delegate_depth(true) == "");
    if (s.stop().kind == StopKind::CheckIn) REQUIRE(s.confirm_actives() == "");
    REQUIRE(s.stop().kind != StopKind::DepthChart);
    REQUIRE(s.stop().kind != StopKind::CheckIn);
}
} // namespace

TEST_CASE("save and load: a league comes back exactly as it was saved [slow]")
{
    GameSession s(opts(8101));
    const std::string me = s.w().L.teams[1].id;
    REQUIRE(s.choose_team(me).empty());
    for (int i = 0; i < 3; ++i) {
        s.advance();
        for (const auto& t : s.todos())
            if (t.open) s.todo_accept(t.id);
    }
    // a Continue stopped part-way (the window's Stop): it ends on the day it was stopped, and so does its replay
    for (int i = 0; i < 20 && s.next_stop().day - s.w().today < 3; ++i) { // a stretch of days to stop inside
        s.advance();
        for (const auto& t : std::vector<TodoItem>(s.todos()))
            if (t.open) s.todo_accept(t.id);
    }
    const int stopAt = s.next_stop().day - 1;
    REQUIRE(stopAt > s.w().today);
    s.w().dailyHooks.push_back({"test-stop", [&s, stopAt](World& w) {
        if (w.today + 1 == stopAt) s.stop_request = true; // the hook runs inside the day before stopAt
    }});
    const Stop stopped = s.advance();
    s.w().dailyHooks.pop_back();
    CHECK(stopped.kind == StopKind::None);
    CHECK(s.w().today == stopAt);
    s.fast_forward(first_game_day(s) + 1); // into the season: the first week's games
    // a depth-chart change: the backup quarterback starts
    const auto& charts = s.w().teams.at(me).depth.chart;
    REQUIRE(charts.count("base_off"));
    REQUIRE(charts.at("base_off").at("QB").size() >= 2);
    CHECK(s.move_depth("base_off", "QB", 1, 0).empty());
    s.advance();
    REQUIRE(!s.w().season.results.empty());

    const std::string path = temp_file("fsim_save_roundtrip.json");
    REQUIRE(s.save(path).empty());
    const SaveInfo info = GameSession::peek(path);
    CHECK(info.ok);
    CHECK(info.day == s.w().today);
    CHECK(info.team == s.w().L.team(me).fullName);

    std::string err;
    std::atomic<int> day{0};
    auto l = GameSession::load(path, err, DataDir(), &day);
    REQUIRE_MESSAGE(l, err);
    CHECK(day.load() == s.w().today);
    CHECK(l->team() == me);
    CHECK(l->w().today == s.w().today);
    CHECK(l->fingerprint() == s.fingerprint());
    CHECK(l->stop().label == s.stop().label);
    CHECK(l->todos().size() == s.todos().size());
    CHECK(l->staff_log().size() == s.staff_log().size());
    CHECK(l->w().season.results.size() == s.w().season.results.size());
    CHECK(l->journal_size() == s.journal_size());
    // the loaded league plays on the same as the original
    s.advance();
    l->advance();
    CHECK(l->w().today == s.w().today);
    CHECK(l->fingerprint() == s.fingerprint());
    // and it saves again (its journal carried over)
    CHECK(l->save(path).empty());
    std::remove(path.c_str());
}

TEST_CASE("save and load: a game you played comes back with its score, not the sim's [slow]")
{
    GameSession s(opts(8102));
    const std::string me = s.team();
    s.fast_forward(first_game_day(s) - 1);
    settle_walls(s);
    // your game, played "outside": the sim's game with the score changed, as a 3D match would hand it back
    s.engine().mine = [&](const GameRequest& g) { return g.home == me || g.away == me; };
    s.engine().human = [&](const SimMatch& m) {
        fsim::Game game(m.setup);
        SimGameTracker t(game);
        sim_rest_of_game(game, t);
        SimBoxScore b = finish_sim_match(m, game, t);
        b.score = {m.request.home == me ? 61 : 3, m.request.home == me ? 3 : 61};
        s.record_played(b);
        return b;
    };
    s.advance(); // game day
    through_holds(s);
    s.advance(); // the recap: the game is played
    s.engine().mine = nullptr;
    s.engine().human = nullptr;
    auto ours = [&](const GameSession& x) {
        for (const auto& r : x.w().season.results)
            if (r.home == me || r.away == me) return r.home == me ? r.homeScore : r.awayScore;
        return -1;
    };
    REQUIRE(ours(s) == 61);

    const std::string path = temp_file("fsim_save_played.json");
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(ours(*l) == 61);
    CHECK(l->fingerprint() == s.fingerprint());
    // the played game's box score keeps every player's stat line
    const SimBoxScore* b0 = s.last_game() ? s.engine().box(s.last_game()->gameId) : nullptr;
    REQUIRE(b0);
    const SimBoxScore* b1 = l->engine().box(b0->gameId);
    REQUIRE(b1);
    for (std::size_t k = 0; k < 2; ++k) {
        REQUIRE(b1->players[k].size() == b0->players[k].size());
        for (std::size_t i = 0; i < b0->players[k].size(); ++i) {
            CHECK(b1->players[k][i].line.rush_yards == b0->players[k][i].line.rush_yards);
            CHECK(b1->players[k][i].line.tackles == b0->players[k][i].line.tackles);
            CHECK(b1->players[k][i].line.rec_yards == b0->players[k][i].line.rec_yards);
        }
    }
    std::remove(path.c_str());
}

TEST_CASE("save and load: the booth's season memory from a game you played comes back (booth plan 4a) [slow]")
{
    GameSession s(opts(8104));
    const std::string me = s.team();
    s.fast_forward(first_game_day(s) - 1);
    settle_walls(s);
    // your game, played "outside" with the booth: it told two of your players' stories, as game day writes them back
    std::vector<std::string> told;
    s.engine().mine = [&](const GameRequest& g) { return g.home == me || g.away == me; };
    s.engine().human = [&](const SimMatch& m) {
        fsim::Game game(m.setup);
        SimGameTracker t(game);
        sim_rest_of_game(game, t);
        SimBoxScore b = finish_sim_match(m, game, t);
        for (const auto& p : s.w().st.players) {
            if (told.size() == 2) break;
            if (p.teamId == me) told.push_back(p.id + "|debut");
        }
        for (const std::string& k : told) s.w().boothSaid[k] = s.w().year.season; // apply_booth_said, as front.cpp does
        s.record_played(b, told);
        return b;
    };
    s.advance(); // game day
    through_holds(s); // the chart's holes and the 48, as the game-day gates need (Rob 2026-12-08)
    s.advance(); // the recap
    s.engine().mine = nullptr;
    s.engine().human = nullptr;
    REQUIRE(told.size() == 2);
    REQUIRE(s.w().boothSaid.size() >= 2);

    const std::string path = temp_file("fsim_save_booth.json");
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->w().boothSaid == s.w().boothSaid);
    for (const std::string& k : told) CHECK(l->w().boothSaid.count(k) == 1);
    // and one more game on both: the memory still matches
    auto same = [&](const char* when) {
        std::string d;
        for (const auto& f : snapshot_diff(s.w(), l->w())) d += f + " ";
        CHECK_MESSAGE(d.empty(), when, ": ", d);
    };
    same("after the load");
    s.advance();
    l->advance();
    same("one Continue on");
    s.advance();
    l->advance();
    same("two Continues on");
    CHECK(l->w().boothSaid == s.w().boothSaid);
    CHECK(l->fingerprint() == s.fingerprint());
    std::remove(path.c_str());
}

TEST_CASE("save and load: a save that doesn't match this game is refused, and says why")
{
    GameSession s(opts(8103));
    s.advance();
    const std::string path = temp_file("fsim_save_bad.json");
    REQUIRE(s.save(path).empty());
    std::string text = read_all(path);
    const auto at = text.find("\"fingerprint\":\""); // the save's header (M1: before the World's snapshot)
    REQUIRE(at != std::string::npos);
    text[at + 15] = text[at + 15] == '1' ? '2' : '1';
    write_all(path, text);
    std::string err;
    CHECK(!GameSession::load(path, err));
    CHECK(err.find("came out differently") != std::string::npos);

    write_all(path, "not json");
    CHECK(!GameSession::load(path, err));
    CHECK(err.find("not a save") != std::string::npos);
    CHECK(!GameSession::peek(path).ok);

    CHECK(!GameSession::load(temp_file("fsim_no_such_save.json"), err));
    CHECK(err.find("can't open") != std::string::npos);
    std::remove(path.c_str());
}

TEST_CASE("game plan: yours goes over the staff's, the sim's defence reads it, and a save keeps it [slow]")
{
    GameSession s(opts(8104));
    const std::string me = s.team();
    PlanChoice c;
    c.blitzRate = 0.10;
    c.manRate = 0.15;
    c.passRate = 0.62;
    c.qb = 3;
    c.rotation["RB"] = "keep_fresh";
    CHECK(s.set_plan(PlanChoice{}).empty()); // an empty plan: the staff decide everything
    PlanChoice bad;
    bad.qb = 5;
    CHECK(!s.set_plan(bad).empty());
    REQUIRE(s.set_plan(c).empty());
    s.fast_forward(first_game_day(s) - 1);
    settle_walls(s);
    // the game as the sim builds it: your defence's dials come from your blitz and man rates
    int aggression = -1, manLean = -1;
    s.engine().mine = [&](const GameRequest& g) { return g.home == me || g.away == me; };
    s.engine().human = [&](const SimMatch& m) {
        const int side = m.request.home == me ? 0 : 1;
        aggression = m.setup.teams[static_cast<std::size_t>(side)].dc.aggression;
        manLean = m.setup.teams[static_cast<std::size_t>(side)].dc.man_lean;
        fsim::Game game(m.setup);
        SimGameTracker t(game);
        sim_rest_of_game(game, t);
        SimBoxScore b = finish_sim_match(m, game, t);
        s.record_played(b);
        return b;
    };
    s.advance();
    through_holds(s);
    s.advance();
    s.engine().mine = nullptr;
    s.engine().human = nullptr;
    REQUIRE(!s.plan_records().empty());
    const PlanRecord& r = s.plan_records().back();
    CHECK(r.used.blitzRate == doctest::Approx(0.10));
    CHECK(r.used.manRate == doctest::Approx(0.15));
    CHECK(r.used.passRate == doctest::Approx(0.62));
    CHECK(r.used.rotation.at("RB") == "keep_fresh");
    CHECK(r.usedDials.qb == 3);
    CHECK(r.used.playAction == doctest::Approx(r.staff.playAction)); // not set: the staff's
    CHECK(r.usedDials.defence == r.staffDials.defence);
    CHECK(aggression == 20); // 50 x 0.10 / 0.25
    CHECK(manLean == 25);    // 50 x 0.15 / 0.30

    const std::string path = temp_file("fsim_save_plan.json");
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->plan_choice().blitzRate.value_or(-1) == doctest::Approx(0.10));
    REQUIRE(l->plan_records().size() == s.plan_records().size());
    CHECK(l->plan_records().back().usedDials.qb == 3);
    CHECK(l->fingerprint() == s.fingerprint());
    std::remove(path.c_str());
}

TEST_CASE("draft room: one pick at a time, yours when you're on the clock, and a save in the middle of it")
{
    GameSession s(opts(8105));
    const int draftDay = s.w().year.day_of("draft");
    REQUIRE(draftDay > s.w().today);
    CHECK(!s.draft_clock().live);
    CHECK(!s.draft_next().empty()); // no draft today
    s.fast_forward(draftDay);
    REQUIRE(s.w().today == draftDay);
    CHECK(s.stop().kind == StopKind::Draft);
    DraftClock c = s.draft_clock();
    REQUIRE(c.live);
    CHECK(c.firstRound == 1);
    CHECK(c.lastRound == 1);
    const int year = s.w().upcoming_draft_year();
    auto picks = [&](const GameSession& x) {
        int n = 0;
        for (const auto& d : x.w().draftHistory) n += d.year == year;
        return n;
    };
    // one pick
    const int before = picks(s);
    CHECK(s.draft_next().empty());
    CHECK(picks(s) == before + 1);
    CHECK(s.draft_clock().number > c.number);
    // to yours
    c = s.draft_clock();
    if (c.yoursLeft > 0) {
        CHECK(s.draft_to_mine().empty());
        c = s.draft_clock();
        REQUIRE(c.yours);
        const auto board = s.draft_board();
        REQUIRE(!board.empty());
        const std::string pick = board.front().playerId;
        CHECK(!s.draft_pick("nobody").empty());
        CHECK(s.draft_pick(pick).empty());
        const Player* p = s.w().player(pick);
        REQUIRE(p);
        CHECK(p->teamId == s.team());
        bool found = false;
        for (const auto& d : s.w().draftHistory) found = found || (d.year == year && d.playerId == pick && d.team == s.team());
        CHECK(found);
        // nobody on the board is drafted
        for (const auto& b : s.draft_board()) CHECK(b.playerId != pick);
    } else {
        MESSAGE("your team has no first-round pick this year: the to-your-pick path runs the round out");
    }
    // not your pick: refused
    c = s.draft_clock();
    if (c.live && !c.yours) CHECK(!s.draft_pick(s.draft_board().front().playerId).empty());
    // a save in the middle of the draft
    const std::string path = temp_file("fsim_save_draft.json");
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(picks(*l) == picks(s));
    CHECK(l->draft_clock().number == s.draft_clock().number);
    CHECK(l->fingerprint() == s.fingerprint());
    std::remove(path.c_str());
    // Continue finishes the day's round; day 2 is the next stop
    s.advance();
    CHECK(s.stop().kind == StopKind::Draft);
    c = s.draft_clock();
    CHECK(c.live);
    CHECK(c.firstRound == 2);
    int round1 = 0;
    for (const auto& d : s.w().draftHistory) round1 += d.year == year && d.round == 1;
    CHECK(round1 == static_cast<int>(s.w().L.teams.size())); // every first-round pick made (comp picks start in round 3)
}

TEST_CASE("expiring contracts: a hard stop, your decisions, the staff's word for the rest, and a save keeps them [slow]")
{
    GameSession s(opts(8106));
    const int stopDay = expiring_stop_day(s.w());
    REQUIRE(stopDay > s.w().today);
    CHECK(s.stop_on(stopDay, false).kind == StopKind::Expiring);
    CHECK(s.stop_on(stopDay, false).hard);
    s.fast_forward(stopDay);
    REQUIRE(s.w().today == stopDay);
    CHECK(s.stop().kind == StopKind::Expiring);
    auto list = s.expiring();
    REQUIRE(!list.empty());
    std::string walked;
    for (const auto& e : list)
        if (e.decided.empty()) {
            walked = e.playerId;
            break;
        }
    REQUIRE(!walked.empty());
    CHECK(s.decide_expiring_contract(walked, "let walk").empty());
    CHECK(!s.decide_expiring_contract(walked, "nonsense").empty());
    const int n = s.expiring_use_staff();
    CHECK(n >= 0);
    for (const auto& e : s.expiring()) {
        CHECK_MESSAGE(!e.decided.empty(), e.playerId << " still open");
        if (e.playerId == walked) CHECK(e.decided == "let walk");
    }
    const std::string path = temp_file("fsim_save_expiring.json");
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(expiring_decision(l->w(), l->team(), walked) == "let walk");
    CHECK(l->fingerprint() == s.fingerprint());
    std::remove(path.c_str());
}

TEST_CASE("negotiation: his ask, a check that changes nothing, an offer he signs, and a save keeps the deal [slow]")
{
    GameSession s(opts(8107));
    const std::string me = s.team();
    s.fast_forward(first_game_day(s) - 1);
    settle_walls(s);
    // a player of yours who will talk and would sign at a little over his ask
    std::string id;
    Offer o;
    for (const Player* p : s.w().on_team(me, Status::Roster)) {
        const Ask a = s.ask(p->id);
        if (!a.willing || a.apy <= 0) continue;
        Offer t;
        t.years = std::max(1, a.years);
        t.apy = static_cast<Money>(static_cast<double>(a.apy) * 1.15);
        if (s.check_offer(p->id, t).accepted && (id.empty() || t.apy < o.apy)) { // the cheapest deal (it must fit the cap)
            id = p->id;
            o = t;
        }
    }
    REQUIRE_MESSAGE(!id.empty(), "nobody on the roster would sign at 115% of his ask");
    const Money before = s.w().contracts.at(id).apy();
    const std::size_t logBefore = s.w().log.size();
    CHECK(s.check_offer(id, o).accepted);
    CHECK(s.w().log.size() == logBefore); // a check changes nothing
    Offer low = o;
    low.apy = o.apy / 4;
    CHECK(!s.check_offer(id, low).accepted);
    const NegotiationResult r = s.offer_extension(id, o);
    REQUIRE_MESSAGE(r.accepted, r.message);
    CHECK(s.w().contracts.at(id).apy() != before);
    CHECK(!s.offer_extension("nobody", o).accepted);

    const std::string path = temp_file("fsim_save_negotiation.json");
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->w().contracts.at(id).apy() == s.w().contracts.at(id).apy());
    CHECK(l->fingerprint() == s.fingerprint());
    std::remove(path.c_str());
}

TEST_CASE("free-agent bidding: a stop the day after opening day, your offer against the AI's, and a save keeps it [slow]")
{
    // the team with the most cap room booked for next season (most teams open free agency with little room)
    SessionOptions so = opts(8108);
    {
        GameSession probe(so);
        const int next = cap_season(probe.w()) + 1;
        Money best = 0;
        for (const auto& [tid, t] : probe.w().teams)
            if (const Money r = cap_room(probe.w(), tid, next); so.team.empty() || r > best) { best = r; so.team = tid; }
    }
    GameSession s(so);
    const std::string me = s.team();
    REQUIRE(me == so.team);
    const int open = s.w().year.nextStart;
    s.fast_forward(open);
    REQUIRE(s.w().today == open);
    CHECK(s.fa_bidding_day() == 0); // the opening stop: the market is open, your offers go into opening day's hours
    int open0 = 0;
    for (const auto& p : s.w().st.players) open0 += p.status == Status::FreeAgent && p.overall >= 70;
    CHECK(open0 > 0);
    s.advance();
    // M8: the market's opening asks first (the staff pop-up, free agency not handed over): left to you, then the bidding day
    for (const TodoItem* t : s.staff_popups())
        if (t->area == "free_agency") {
            s.staff_answer(t->id, "mine");
            s.advance();
            break;
        }
    REQUIRE(s.fa_bidding_day() == 1);
    CHECK(s.stop().kind == StopKind::FreeAgency);
    // the best free agent you can afford at 130% of his ask, and a second one you bid on and withdraw
    const Money room = cap_room(s.w(), me, cap_season(s.w()));
    std::vector<std::pair<int, std::string>> fas;
    for (const auto& p : s.w().st.players)
        if (p.status == Status::FreeAgent && p.age <= 32) fas.push_back({p.overall, p.id});
    std::sort(fas.rbegin(), fas.rend());
    std::string id, other;
    Offer o;
    for (const auto& [ovr, pid] : fas) {
        const Ask a = s.ask(pid);
        if (a.apy <= 0) continue;
        Offer t;
        t.years = std::max(1, a.years);
        t.apy = static_cast<Money>(static_cast<double>(a.apy) * 1.3);
        if (t.apy * 3 > room) continue; // (two open offers count against the room; a first year can hit more than the average)
        if (id.empty()) { id = pid; o = t; }
        else { other = pid; break; }
    }
    MESSAGE("cap room " << room << ", free agents " << fas.size());
    REQUIRE_MESSAGE(!other.empty(), "no free agent you can afford");
    CHECK(!s.fa_offer("nobody", o).empty());
    Offer huge = o;
    huge.apy = room + 1;
    CHECK(!s.fa_offer(id, huge).empty()); // past your cap room
    REQUIRE(s.fa_offer(id, o).empty());
    REQUIRE(s.fa_my_offer(id));
    CHECK(s.fa_my_offer(id)->apy == o.apy);
    CHECK(s.fa_held(id));
    const std::string second = s.fa_offer(other, o);
    REQUIRE_MESSAGE(second.empty(), second);
    CHECK(s.fa_withdraw(other).empty());
    CHECK(!s.fa_my_offer(other));
    CHECK(s.fa_held(other)); // your staff stay off him
    CHECK(s.stop_on(s.w().today + 1, false).kind == StopKind::FreeAgency); // a stop each day your offers are out
    // days pass until he decides; your staff never raise your offer
    for (int i = 0; i < 10 && s.w().player(id)->status == Status::FreeAgent; ++i) {
        if (const FaOffer* mine = s.fa_my_offer(id)) CHECK(mine->apy == o.apy);
        s.advance();
    }
    CHECK(s.w().player(id)->status != Status::FreeAgent);
    REQUIRE(!s.fa_outcomes().empty());
    for (const auto& f : s.w().faOffers) CHECK(!(f.team == me && f.playerId == other));

    const std::string path = temp_file("fsim_save_fa.json");
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->fingerprint() == s.fingerprint());
    CHECK(l->fa_outcomes() == s.fa_outcomes());
    CHECK(l->w().player(id)->teamId == s.w().player(id)->teamId);
    MESSAGE("outcome: " << s.fa_outcomes().back());
    std::remove(path.c_str());
}

TEST_CASE("free agency's opening: real cap room, and the best free agents draw bids from several teams [slow]")
{
    // After the rookie-scale fix (rookie deals at the pick's 32-team price) the 8-team league opens free agency with room.
    // Measured over four leagues: one league swings from 1 to 6 contested of its top 10 (the names change, 6f03779, moved
    // the 2027 league from 5 to 1). Over 2027-2032 (2026-12-04): 22 of 60 contested, 1.87 teams a player.
    int teams = 0, contested = 0, players = 0;
    // Twelve leagues (2026-12-09): four were too few - the sim's tackling changes reshuffled them to 10 of 40 while
    // twelve stayed at 50 of 120, 1.96 teams a player (the branch alone: 61 of 120, 2.15).
    for (std::uint64_t seed = 2027; seed <= 2038; ++seed) {
        GameSession s(opts(seed));
        const int open = s.w().year.nextStart;
        s.fast_forward(open);
        REQUIRE(s.w().today == open);
        double room = 0;
        for (const auto& [tid, t] : s.w().teams) room += static_cast<double>(cap_room(s.w(), tid, cap_season(s.w())));
        room /= static_cast<double>(s.w().teams.size());
        CHECK(room > 20e6);
        s.fast_forward(open + 5);
        // the 10 best signings of the first five days, and how many teams had an offer in for each
        std::vector<const FaSigning*> top;
        for (const auto& f : s.w().faLog)
            if (f.day >= open && f.day <= open + 5 && f.how == "free agency") top.push_back(&f);
        std::sort(top.begin(), top.end(), [](const FaSigning* a, const FaSigning* b) { return a->overall > b->overall; });
        if (top.size() > 10) top.resize(10);
        REQUIRE(top.size() >= 5);
        std::string line;
        for (const FaSigning* f : top) {
            const int n = 1 + static_cast<int>(f->considering.size());
            teams += n;
            contested += n >= 2;
            line += " " + std::to_string(f->overall) + ":" + std::to_string(n);
        }
        players += static_cast<int>(top.size());
        MESSAGE("league " << seed << ": mean cap room at the opening $" << room / 1e6 << "M; top signings (overall:teams bidding):" << line);
    }
    MESSAGE("over twelve leagues: " << contested << " of " << players << " contested, " << static_cast<double>(teams) / players << " teams a player");
    CHECK(contested * 3 >= players);             // at least a third drew more than one bid
    CHECK(teams * 4 >= 7 * players);             // 1.75 teams a player on average
}


TEST_CASE("M1 whole-World save: two seasons on, a save loads in seconds and both games go on the same, field for field [slow]")
{
    GameSession s(opts(8120));
    const int season0 = s.w().year.season;
    // the first season to its end, the draft and into the second (the staff decide everything)
    while (s.w().year.season < season0 + 1) s.fast_forward(s.w().today + 30);
    s.fast_forward(first_game_day(s) + 30); // October of the second season
    REQUIRE(s.w().year.season == season0 + 1);
    REQUIRE(!s.w().history.empty()); // the first season is kept: standings, results, the champion

    const std::string path = temp_file("fsim_save_m1.sav");
    const auto t0 = std::chrono::steady_clock::now();
    REQUIRE(s.save(path).empty());
    const auto t1 = std::chrono::steady_clock::now();
    std::string err;
    auto l = GameSession::load(path, err);
    const auto t2 = std::chrono::steady_clock::now();
    REQUIRE_MESSAGE(l, err);
    const double saveS = std::chrono::duration<double>(t1 - t0).count(), loadS = std::chrono::duration<double>(t2 - t1).count();
    MESSAGE("save " << saveS << " s, load " << loadS << " s, " << std::filesystem::file_size(path) / 1024 << " KB");
    CHECK(loadS < 10.0);
    CHECK(l->w().history.size() == s.w().history.size());
    CHECK(l->engine().seasonStats.size() == s.engine().seasonStats.size());
    auto same = [&](const char* when) {
        std::string d;
        for (const auto& f : snapshot_diff(s.w(), l->w())) d += f + " ";
        CHECK_MESSAGE(d.empty(), when, ": ", d);
        CHECK(l->fingerprint() == s.fingerprint());
    };
    same("after the load");
    // to the end of the second season and its draft: the same league on both
    const int end = s.w().year.day_of("season_end") + 60;
    s.fast_forward(end);
    l->fast_forward(end);
    same("the second season played out");
    std::remove(path.c_str());
}

TEST_CASE("DIAG save sizes [diag]")
{
    const char* path = std::getenv("FMGMT_DIAG_SAVE");
    if (!path) return;
    std::string err;
    const auto t0 = std::chrono::steady_clock::now();
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    MESSAGE("load " << std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() << " s, season " << l->w().year.season);
    int n = 0;
    for (const auto& [name, bytes] : snapshot_sizes(l->w()))
        if (n++ < 25) MESSAGE("SIZE " << name << " " << bytes / 1024 << " KB");
}
