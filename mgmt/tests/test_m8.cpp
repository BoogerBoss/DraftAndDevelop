// M8 (roadmap open items needing no new bible): development labels on the staff's read, the free agency hand-over,
// the room's loose ends (a trade request's to-do, the promised starter's warning, one-on-ones past their window),
// the business controls, and the booth's done check (a whole game called by the booth agrees with its box score).

#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <cctype>
#include <memory>
#include <string>
#include <vector>

#include "footballcall/broadcast.h"
#include "footballcall/words.h"
#include "footballmgmt/booth_feed.h"
#include "footballmgmt/business.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/plan_mode.h"
#include "footballmgmt/progression.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/screen_views.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/talks.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

SessionOptions m8_opts(unsigned seed)
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = seed;
    o.team = "CLE";
    o.simGames = false;
    return o;
}

std::string page_text(const ui::Page& p)
{
    std::string t = p.banner;
    for (const auto& b : p.blocks) {
        t += "\n#" + b.title;
        for (const auto& s : b.text) t += "\n" + s.text;
        for (const auto& r : b.rows)
            for (const auto& c : r) {
                for (const auto& l : c.lines) t += "\n" + l.text;
                for (const auto& x : c.buttons) t += "\n[" + x.label + "]";
            }
        for (const auto& x : b.buttons) t += "\n[" + x.label + "]";
    }
    return t;
}

// A button's action on a page, by its label ("" if none)
std::string button(const ui::Page& p, const std::string& label)
{
    for (const auto& b : p.blocks) {
        for (const auto& x : b.buttons)
            if (x.label == label) return x.action;
        for (const auto& r : b.rows)
            for (const auto& c : r)
                for (const auto& x : c.buttons)
                    if (x.label == label) return x.action;
    }
    return "";
}

} // namespace

TEST_CASE("M8 development labels: the staff's read of the room, never the true potential gap")
{
    GameSession s(m8_opts(8801));
    s.advance();
    const World& w = s.w();
    const std::string me = s.team();
    int own = 0, others = 0, differ = 0;
    for (const auto& p : w.st.players) {
        if (p.status != Status::Roster) continue;
        const std::string label = read_development_label(w, me, p);
        // the label follows only what the screens show: the read potential less the read overall
        CHECK(label == development_label(w.pd, w.gen.prog, p, shown_potential(w, p) - shown_overall(w, p)));
        differ += label != development_label(w.pd, w.gen.prog, p); // the truth's label
        ++(p.teamId == me ? own : others);
    }
    CHECK(own > 40);
    CHECK(others > 100);
    CHECK(differ > 0); // somewhere the read and the truth disagree: the label shows the read
    // the Development page (Team) shows the read
    const std::string dev = page_text(ui::page(s, "Team", "Development", {}));
    for (const Player* p : w.on_team(me, Status::Roster))
        if (read_development_label(w, me, *p) != development_label(w.pd, w.gen.prog, *p)) {
            CHECK(dev.find(read_development_label(w, me, *p)) != std::string::npos);
            break;
        }
}

TEST_CASE("M8 free agency: the hand-over is on the Free agency page; delegated, your staff bid for you; not, they don't")
{
    GameSession s(m8_opts(8802));
    s.advance();
    const std::string me = s.team();
    CHECK_FALSE(s.fa_delegated());
    const ui::Page p = ui::page(s, "Transactions", "Free agency", {});
    CHECK(page_text(p).find("You make every offer") != std::string::npos);
    const std::string hand = button(p, "Hand free agency to your staff");
    REQUIRE_FALSE(hand.empty());
    CHECK(ui::page_act(s, "Transactions", "Free agency", hand).find("Handed") != std::string::npos);
    CHECK(s.fa_delegated());
    CHECK_FALSE(button(ui::page(s, "Transactions", "Free agency", {}), "Take free agency back").empty());

    // the market's hook (free_agency.cpp ai_offers): delegated, your staff may bid for anyone you haven't taken over;
    // taken back, they bid for no one
    std::string anyone;
    for (const auto& pl : s.w().st.players)
        if (pl.teamId != me && pl.status == Status::Roster) { anyone = pl.id; break; }
    REQUIRE(s.w().faOfferHold);
    CHECK_FALSE(s.w().faOfferHold(s.w(), me, anyone));
    CHECK(s.w().faOfferHold(s.w(), "", anyone) == false); // (another club: never held)
    s.delegate_free_agency(false);
    CHECK(s.w().faOfferHold(s.w(), me, anyone));
    CHECK(button(ui::page(s, "Transactions", "Free agency", {}), "Hand free agency to your staff") == hand);
}

TEST_CASE("M8 free agency: the market's opening asks first; the one-time fix bids that day; delegated, the staff bid [slow]")
{
    GameSession s(m8_opts(8803));
    const std::string me = s.team();
    // Continue to the next free-agency pop-up (the negotiating window or the new league year), answering the rest
    auto next_popup = [&](int guard) -> const TodoItem* {
        for (int i = 0; i < guard; ++i) {
            for (const TodoItem* t : s.staff_popups())
                if (t->area == "free_agency" && t->key.rfind("ask:", 0) != 0) return t; // (the late market's asks are another pop-up)
            for (const auto& t : std::vector<TodoItem>(s.todos()))
                if (t.open && t.kind == "staff_move") s.staff_answer(t.id, t.wall ? "fix" : "mine");
                else if (t.open && t.kind == "trade_offer") s.reject_offer(t.offerId);
                else if (t.open && (t.kind == "actives" || t.kind == "discipline")) s.todo_accept(t.id);
            while (s.draft_clock().live) {
                if (s.draft_clock().yours) {
                    const auto board = s.draft_board();
                    REQUIRE(!board.empty());
                    REQUIRE(s.draft_pick(board.front().playerId).empty());
                } else REQUIRE(s.draft_to_mine().empty());
            }
            const Stop st = s.advance();
            if (st.kind == StopKind::DepthChart) s.depth_cover_once();
        }
        return nullptr;
    };
    auto bids_on = [&](int day) {
        int n = 0;
        for (const auto& o : s.w().faOffers) n += o.team == me && o.day >= day;
        for (const auto& t : s.w().faLog) n += t.team == me && t.day >= day;
        for (const auto& t : s.w().log) n += t.teamId == me && t.day >= day && t.kind == "verbal_agreement";
        return n;
    };
    const TodoItem* pop = next_popup(1500);
    REQUIRE(pop != nullptr);
    CHECK_FALSE(pop->wall); // left alone, only your offers go out
    REQUIRE_FALSE(pop->options.empty());
    MESSAGE("the pop-up: ", pop->text, " / your staff would: ", pop->options.front(), " (", pop->options.size(), " lines)");
    int day = s.w().today;
    CHECK(s.staff_answer(pop->id, "fix").empty());
    s.advance();
    CHECK(bids_on(day) > 0);       // the one-time fix: they bid that day
    CHECK_FALSE(s.fa_delegated()); // and only that day
    // the next one: hand free agency over; the staff bid from then on
    pop = next_popup(60);
    REQUIRE(pop != nullptr);
    day = s.w().today;
    CHECK(s.staff_answer(pop->id, "delegate").empty());
    CHECK(s.fa_delegated());
    for (int i = 0; i < 6; ++i) s.advance();
    CHECK(bids_on(day) > 0);
}

TEST_CASE("M8 the room: a trade request is a to-do; benching a promised starter warns you; a talk past its window asks first")
{
    GameSession s(m8_opts(8804));
    s.advance();
    World& w = s.w();
    const std::string me = s.team();
    const Player* unhappy = w.on_team(me, Status::Roster).front();
    w.log_tx(me, "trade_request", unhappy->id, "asks to be traded");
    s.advance();
    const TodoItem* req = nullptr;
    for (const auto& t : s.todos())
        if (t.kind == "trade_request" && t.playerId == unhappy->id) req = &t;
    REQUIRE(req != nullptr);
    CHECK((req->open || req->outcome == "expired")); // (an FYI: Continue may have run past its week)
    CHECK(req->text.find("asks to be traded") != std::string::npos);
    // taken back before you saw it: the to-do closes with why
    const Player* second = w.on_team(me, Status::Roster).back();
    w.log_tx(me, "trade_request", second->id, "asks to be traded");
    w.log_tx(me, "trade_request_withdrawn", second->id);
    s.advance();
    bool closed = false;
    for (const auto& t : s.todos())
        if (t.kind == "trade_request" && t.playerId == second->id) closed = !t.open && t.outcome == "he took it back";
    CHECK(closed);

    // the promised starter: the pick warns first, the move says so after
    const std::string base = w.depthData.packages.front().id;
    std::string slot, starter, other;
    for (const auto& [sl, ids] : w.teams.at(me).depth.chart.at(base))
        if (ids.size() >= 2 && !ids[0].empty() && !ids[1].empty() && !w.injured(*w.player(ids[0]))) {
            slot = sl;
            starter = ids[0];
            other = ids[1];
            break;
        }
    REQUIRE_FALSE(slot.empty());
    PromiseSpec ps;
    ps.commitment = "start";
    REQUIRE(make_promise(w, me, starter, ps).empty());
    REQUIRE(promised_start(w, me, starter));
    const std::string pick = page_text(ui::page(s, "Team", "Depth chart", {{"pick", slot + "/0/" + starter}}));
    CHECK(pick.find("counts against your promise") != std::string::npos);
    const std::string msg = ui::page_act(s, "Team", "Depth chart", "depth\tset\t" + base + "\t" + slot + "\t0\t" + other);
    CHECK(msg.find("Note: Benching") != std::string::npos);
    CHECK(w.teams.at(me).depth.chart.at(base).at(slot).front() == other);

    // a one-on-one left open past its days: the pop-up first (the head coach holds it only if you say so)
    w.oneOnOnes.push_back({w.today - 30, me, unhappy->id, "unhappy", "", "", "", true});
    const std::size_t talksBefore = std::count_if(w.log.begin(), w.log.end(), [&](const Transaction& t) { return t.kind == "talk" && t.teamId == me; });
    talks_week(w, me);
    bool asked = false;
    for (const TodoItem* t : s.staff_popups()) asked = asked || t->area == "talks";
    CHECK(asked);
    CHECK(std::count_if(w.log.begin(), w.log.end(), [&](const Transaction& t) { return t.kind == "talk" && t.teamId == me; }) == static_cast<long long>(talksBefore));
}

TEST_CASE("M8 business: the direction, the priority and the levers have commands and buttons; your levers stay yours")
{
    GameSession s(m8_opts(8805));
    s.advance();
    World& w = s.w();
    const std::string me = s.team();
    REQUIRE(business_layer(w) != "off");
    // the direction (Business: Owner)
    const ui::Page owner = ui::page(s, "Business", "Owner", {});
    const std::string rebuild = button(owner, direction_label(w, "rebuild"));
    REQUIRE_FALSE(rebuild.empty());
    CHECK(ui::page_act(s, "Business", "Owner", rebuild).find("Direction") != std::string::npos);
    CHECK(w.teams.at(me).direction == "rebuild");
    // the priority and the levers (Business: Finances), inside business.json's ranges
    const ui::Page fin = ui::page(s, "Business", "Finances", {});
    const std::string profit = button(fin, "Profit");
    REQUIRE_FALSE(profit.empty());
    CHECK(ui::page_act(s, "Business", "Finances", profit) == "Set");
    CHECK(w.teams.at(me).business.priority == "profit");
    CHECK(s.set_business_lever("concessions", 9.0).empty());
    CHECK(w.teams.at(me).business.concessionPrice == doctest::Approx(w.businessData.at("concessions").at("priceMax").get<double>()));
    CHECK(s.set_business_lever("merch", 0.0).empty());
    CHECK(w.teams.at(me).business.merchPrice == doctest::Approx(w.businessData.at("merch").at("priceMin").get<double>()));
    const double band = w.businessData.at("tickets").value("inSeasonBand", 0.1);
    CHECK(s.set_business_lever("game_ticket", 1.0).empty());
    CHECK(w.teams.at(me).business.gamePriceShift == doctest::Approx(band));
    CHECK_FALSE(s.set_business_lever("hot_dogs", 1.0).empty());
    // a home game's single-game price is yours, inside the band
    std::string opp;
    for (const auto& t : w.L.teams)
        if (t.id != me) { opp = t.id; break; }
    const GateQuote q = home_game_quote(w, me, opp, false);
    const double season = w.teams.at(me).business.seasonPrice;
    CHECK(q.price == doctest::Approx(std::clamp(season * (1 + band), w.businessData.at("tickets").at("priceMin").get<double>(), w.businessData.at("tickets").at("priceMax").get<double>())));
    // the new league year keeps what you set
    business_new_league_year(w, w.year.season + 1);
    CHECK(w.teams.at(me).business.priority == "profit");
    CHECK(w.teams.at(me).business.concessionPrice == doctest::Approx(w.businessData.at("concessions").at("priceMax").get<double>()));
    // handed back, the staff's again
    CHECK(s.set_business_lever("concessions", 0, false).empty());
    CHECK(s.set_business_priority("", false).empty());
    CHECK_FALSE(w.teams.at(me).business.concessionsByUser);
    CHECK_FALSE(w.teams.at(me).business.priorityByUser);
}

// The roadmap's done check (M2): a whole game called by the booth, its box score agreeing with what the booth said.
TEST_CASE("M8 the booth's done check: a whole managed game called by the booth agrees with its box score [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 8806}};
    World& w = f.w();
    build_all_depth_charts(w);
    const std::string home = w.L.teams[0].id, away = w.L.teams[1].id;
    const GameRequest r{"M8-" + home + "-" + away, w.year.season, 1, home, away, false, false, true, 8806};
    const SimMatch m = prepare_sim_match(w, r, false);
    const fcall::RuleSet rules = fcall::load_rules();
    REQUIRE(rules.errors().empty());
    fcall::BoothInfo info = booth_info(w, m);
    fcall::Facts end;
    info.query_log = [&](const std::string& event, const fcall::Facts& facts) {
        if (event == "GameEnd") end = facts;
    };
    std::unique_ptr<SimGameTracker> tracker;
    const fcall::Broadcast b = fcall::broadcast_game(m.setup, rules, info, false, [&](const fsim::Game& g) {
        if (!tracker) tracker = std::make_unique<SimGameTracker>(g);
        else tracker->observe(g);
    });
    REQUIRE(tracker);
    const SimBoxScore box = finish_sim_match(m, *b.game, *tracker);
    const fsim::GameState& fin = b.game->state();
    MESSAGE("final ", box.score[0], "-", box.score[1], ", ", b.booth->lines().size(), " lines");

    // the score: the game, the box, its quarters and the booth's final word
    CHECK(box.score[0] == fin.score[0]);
    CHECK(box.score[1] == fin.score[1]);
    for (int t = 0; t < 2; ++t) {
        int q = 0;
        for (int v : box.quarters[static_cast<std::size_t>(t)]) q += v;
        CHECK(q == box.score[static_cast<std::size_t>(t)]);
    }
    REQUIRE_FALSE(end.empty());
    CHECK(end["points_total"] == box.score[0] + box.score[1]);
    CHECK(end["margin_abs"] == std::abs(box.score[0] - box.score[1]));
    const std::string lead = fcall::score_words(std::max(box.score[0], box.score[1]), std::min(box.score[0], box.score[1]));
    int scoreLines = 0;
    for (const fcall::Line& l : b.booth->lines()) {
        std::string low = l.text; // (a line may open with the score: "Fifty-one to seventeen.")
        std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (l.event == "GameEnd" && low.find(" to ") != std::string::npos && low.find("tied") == std::string::npos) {
            ++scoreLines;
            CHECK_MESSAGE(low.find(lead) != std::string::npos, l.text);
        }
    }
    MESSAGE("final lines giving the score: ", scoreLines);

    // the game's leaders as the booth gives them at the end: the box score's leaders
    int pass = 0, rush = 0, rec = 0, catches = 0;
    for (const auto& side : box.players)
        for (const SimPlayerLine& pl : side) {
            pass = std::max(pass, pl.line.pass_yards);
            rush = std::max(rush, pl.line.rush_yards);
            if (pl.line.rec_yards > rec) {
                rec = pl.line.rec_yards;
                catches = pl.line.receptions;
            }
        }
    CHECK(end["pass_leader_yds"] == pass);
    CHECK(end["rush_leader_yds"] == rush);
    CHECK(end["rec_leader_yds"] == rec);
    CHECK(end["rec_leader_catches"] == catches);

    // every scoring play was called, and every yardage the booth spotted holds the play's true yards
    for (std::size_t i = 0; i < box.plays.size(); ++i)
        if (box.plays[i].touchdown) {
            bool called = false;
            for (const fcall::Line& l : b.booth->lines()) called = called || l.snap == static_cast<int>(i);
            CHECK_MESSAGE(called, "touchdown on play ", i);
        }
    for (const auto& said : b.booth->spotted()) CHECK_MESSAGE(said.spoken.contains(said.truth), said.spoken.text, " for ", said.truth);
}

TEST_CASE("M8 Home's starters: each man once, as the game picks them (a man first at two spots starts at one)")
{
    GameSession s(m8_opts(8809));
    World& w = s.w();
    const std::string me = s.team();
    auto& chart = w.teams.at(me).depth.chart;
    REQUIRE(chart.count("base_off"));
    auto& off = chart.at("base_off");
    REQUIRE(off.count("C"));
    REQUIRE(off.count("LG"));
    REQUIRE(!off.at("C").empty());
    const std::string twice = off.at("C").front();
    off.at("LG").insert(off.at("LG").begin(), twice); // first at center and at left guard
    const ui::HomeWeek v = ui::home_week(s);
    std::map<std::string, int> seen;
    int shown = 0;
    for (const auto& st : v.starters)
        if (!st.open && !st.plays.id.empty()) ++seen[st.plays.id], shown += st.plays.id == twice;
    CHECK(shown == 1);
    for (const auto& [id, n] : seen) CHECK_MESSAGE(n == 1, id << " shown " << n << " times");
    for (const auto& st : v.starters) // the man behind him at guard starts there, and isn't marked as in for a hurt man
        if (st.package == "base_off" && st.slot == "LG") CHECK(st.forHurt.empty());
}

TEST_CASE("M8 facilities: the parts' ageing clocks start on the first day, staggered, not decades back (a fix)")
{
    GameSession s(m8_opts(8810));
    const World& w = s.w();
    int parts = 0, sameDay = 0;
    for (const auto& [id, ts] : w.teams)
        for (const auto& [part, f] : ts.facilities) {
            ++parts;
            CHECK(f.clockDay <= w.today);
            CHECK(w.today - f.clockDay < 365 * 5 + 2); // inside one ageing span (data/facilities/facilities.json ageYears 5)
            sameDay += f.clockDay == w.today;
        }
    CHECK(parts > 0);
    CHECK(sameDay < parts); // staggered
}
