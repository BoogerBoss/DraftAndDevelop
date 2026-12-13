// Roster cover (Rob 2026-12-08; docs/design/roster-injury-methodology.md, rulebook 61): a team dresses a full 48 through
// its injuries. Elevations by the doctor's odds, short groups first, then the total; a lasting hole gets a promotion or a
// signing; room comes from the least valuable healthy player, never the hurt; practice squads restock; thin camp
// groups sign camp bodies.
#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

namespace {
// One league in season, the day after week 2's games (shared: each test uses its own team).
Franchise& league()
{
    static Franchise f(DataDir(), {"default-32", 2041});
    static bool ran = false;
    if (!ran) {
        f.run_until(f.w().year.weekGames[1] + 1);
        ran = true;
    }
    return f;
}
std::vector<Player*> healthy_at(World& w, const std::string& team, const std::string& g)
{
    std::vector<Player*> out;
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == g && !w.injured(*p)) out.push_back(p);
    return out;
}
// hurt n healthy players at a group for `games` games (short of IR)
std::set<std::string> hurt(World& w, const std::string& team, const std::string& g, int n, int games)
{
    std::set<std::string> ids;
    for (Player* p : healthy_at(w, team, g)) {
        if (static_cast<int>(ids.size()) >= n) break;
        w.file(p->id).injuryGames = games;
        ids.insert(p->id);
    }
    return ids;
}
} // namespace

TEST_CASE("roster cover: three corners hurt short of IR, the game day still dresses a full 48")
{
    World& w = league().w();
    const std::string team = w.L.teams[2].id;
    revert_elevations(w);
    // leave 2 healthy corners whatever weeks 1-2 did to the room (the league's earlier injuries are random)
    hurt(w, team, "CB", static_cast<int>(healthy_at(w, team, "CB").size()) - 2, 2);
    const int before = static_cast<int>(game_day_actives(w, team).actives.size());
    int psCB = 0;
    for (const Player* p : w.on_team(team, Status::PracticeSquad)) psCB += p->group == "CB" && !w.injured(*p);
    // (the squad's healthy corners bound the cover: 2 healthy on the 53 + up to 2 elevations)
    const int canDress = 2 + std::min(psCB, w.rules.roster.elevationsPerGame);
    const int streakBefore = w.teams.at(team).coverStreak.count("CB") ? w.teams.at(team).coverStreak.at("CB") : 0;
    cover_game_day(w, team, w.current_week());
    const GameDay gd = game_day_actives(w, team);
    INFO("actives before " << before << ", after " << gd.actives.size() << ", elevated " << w.teams.at(team).elevatedThisGame);
    CHECK(w.teams.at(team).elevatedThisGame >= 1);
    CHECK(gd.actives.size() >= 47);
    int cbs = 0;
    for (const auto& id : gd.actives) cbs += w.player(id)->group == "CB";
    CHECK(cbs >= std::min(w.policy.minimumByGroup.at("CB") - 1, canDress)); // the short group covered first (2 elevations a game)
    CHECK(w.teams.at(team).coverStreak.at("CB") == streakBefore + 1); // one more game covered (it may already be short)
    revert_elevations(w);
}

TEST_CASE("roster cover: a group short a third game running gets a promotion or a signing; the hurt stay")
{
    World& w = league().w();
    const std::string team = w.L.teams[5].id;
    const auto out = hurt(w, team, "LB", 2, 3);
    w.teams.at(team).coverStreak["LB"] = 2;
    const int healthyBefore = static_cast<int>(healthy_at(w, team, "LB").size());
    REQUIRE(healthyBefore < w.policy.minimumByGroup.at("LB"));
    const int moves = w.coverPromoted + w.coverSigned;
    cover_week(w, team);
    CHECK(w.coverPromoted + w.coverSigned >= moves + 1); // (another group already short on this roster moves too)
    CHECK(static_cast<int>(healthy_at(w, team, "LB").size()) == healthyBefore + 1);
    CHECK(w.teams.at(team).coverStreak.at("LB") == 0);
    for (const auto& id : out) CHECK(w.player(id)->teamId == team); // nobody hurt was released
    CHECK(w.count(team, Status::Roster) <= w.rules.roster.rosterSize);
}

TEST_CASE("roster cover: two out at one group move at once; a squad with no elevations left promotes")
{
    World& w = league().w();
    const std::string team = w.L.teams[8].id;
    hurt(w, team, "S", 2, 2); // two safeties out two games: no waiting for the streak
    const auto safeties = healthy_at(w, team, "S").size();
    REQUIRE(static_cast<int>(safeties) < w.policy.minimumByGroup.at("S"));
    cover_week(w, team);
    CHECK(healthy_at(w, team, "S").size() == safeties + 1);
    // every practice-squad corner at his 3 elevations: nobody left to lift, so the next short game promotes
    const std::string t2 = w.L.teams[11].id;
    for (Player* p : w.on_team(t2, Status::PracticeSquad)) w.file(p->id).elevations = w.rules.roster.elevationsPerPlayerPerSeason;
    hurt(w, t2, "CB", 1, 2);
    const auto corners = healthy_at(w, t2, "CB").size();
    if (static_cast<int>(corners) < w.policy.minimumByGroup.at("CB")) {
        cover_week(w, t2);
        CHECK(healthy_at(w, t2, "CB").size() == corners + 1);
    }
}

TEST_CASE("roster cover: room never comes from an injured player")
{
    World& w = league().w();
    const std::string team = w.L.teams[14].id;
    // hurt the five least valuable players on the 53
    auto roster = w.on_team(team, Status::Roster);
    std::stable_sort(roster.begin(), roster.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) < w.value(*b, team); });
    for (std::size_t i = 0; i < 5 && i < roster.size(); ++i) w.file(roster[i]->id).injuryGames = 2;
    const Player* c = cut_candidate(w, team, "", true);
    REQUIRE(c);
    CHECK_FALSE(w.injured(*c));
}

TEST_CASE("roster cover: a practice squad below its size restocks with young players")
{
    World& w = league().w();
    const std::string team = w.L.teams[17].id;
    auto ps = w.on_team(team, Status::PracticeSquad);
    REQUIRE(ps.size() >= 3);
    for (int i = 0; i < 2; ++i) REQUIRE(release_player(w, team, ps[static_cast<std::size_t>(i)]->id, "test").empty());
    REQUIRE(w.count(team, Status::PracticeSquad) < w.rules.roster.practiceSquadSize);
    practice_squad_restock(w, team);
    CHECK(w.count(team, Status::PracticeSquad) >= w.rules.roster.practiceSquadSize);
}

TEST_CASE("roster cover: a camp group too thin to practise signs camp bodies")
{
    Franchise f(DataDir(), {"default-32", 2042});
    World& w = f.w();
    f.run_until(w.year.day_of("camp") + 1);
    const std::string team = w.L.teams[3].id;
    const int want = w.policy.cover.at("campThin").at("CB").get<int>();
    hurt(w, team, "CB", static_cast<int>(healthy_at(w, team, "CB").size()) - (want - 3), 3);
    REQUIRE(static_cast<int>(healthy_at(w, team, "CB").size()) < want);
    const int bodies = w.campBodies;
    camp_bodies(w, team);
    CHECK(w.campBodies > bodies);
    CHECK(static_cast<int>(healthy_at(w, team, "CB").size()) >= want);
    CHECK(w.count(team, Status::Roster) <= w.rules.roster.offseasonRosterSize);
}

// ---------------------------------------------------------------- your calls (Rob 2026-12-09, methodology section 9)

#include <cstdio>
#include <filesystem>

#include "footballmgmt/game_session.h"

namespace {
const TodoItem* open_cover(const GameSession& s, const std::string& kind, const std::set<int>& seen)
{
    for (const auto& t : s.todos())
        if (t.open && t.kind == kind && !seen.count(t.id)) return &t;
    return nullptr;
}
} // namespace

TEST_CASE("roster cover, your team: IR calls wait for you - keep, accept, no answer by game day; a save replays them; handed over, none [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2042;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const std::string me = s.team();
    CHECK(s.delegate_depth(true) == "");
    CHECK(s.delegate_actives(true) == ""); // (the check-in is its own test)
    std::set<int> seen;
    std::string kept;          // the player you kept on the 53
    int keptTodo = -1, acceptedTodo = -1, ignoredTodo = -1;
    std::string acceptedId, ignoredId;
    // Continue through the season (bounded), answering the first IR call "keep", accepting the second, ignoring the third
    for (int i = 0; i < 300 && ignoredTodo < 0; ++i) {
        s.advance();
        for (const auto& t : s.todos())
            if (t.open && t.kind != "cover_ir" && t.kind != "cover_sign") s.todo_accept(t.id);
        while (const TodoItem* t = open_cover(s, "cover_ir", seen)) {
            seen.insert(t->id);
            CHECK(t->decision);
            const Player* p = w.player(t->playerId);
            REQUIRE(p);
            CHECK(p->status == Status::Roster); // held: still on the 53 while you decide
            CHECK(t->expires > w.today);
            if (keptTodo < 0) {
                keptTodo = t->id;
                kept = t->playerId;
                CHECK(s.cover_answer(t->id, "maybe") != ""); // ir or keep only
                CHECK(s.cover_answer(t->id, "keep") == "");
            } else if (acceptedTodo < 0) {
                acceptedTodo = t->id;
                acceptedId = t->playerId;
                CHECK(s.todo_accept(t->id) == "");
                CHECK(w.player(acceptedId)->status == Status::Reserve);
            } else {
                ignoredTodo = t->id;
                ignoredId = t->playerId;
                break;
            }
        }
        if (!w.year.playoffRounds.empty() && w.today >= w.year.playoffRounds.front()) break;
    }
    REQUIRE(keptTodo > 0);
    REQUIRE(acceptedTodo > 0);
    REQUIRE(ignoredTodo > 0);
    // kept: not asked again for the same injury, and still on the 53 while hurt
    int askedAgain = 0;
    // no answer: the call lapses by his game day, nothing done (the staff act only when handed it; Rob 2026-12-12)
    for (int i = 0; i < 20; ++i) {
        const TodoItem* t = nullptr;
        for (const auto& x : s.todos())
            if (x.id == ignoredTodo) t = &x;
        REQUIRE(t);
        if (!t->open) {
            CHECK(t->outcome.rfind("lapsed: no answer by game day", 0) == 0);
            break;
        }
        s.advance();
        for (const auto& x : s.todos())
            if (x.open && x.kind == "cover_ir" && x.playerId == kept && w.files.at(kept).injuryGames > 0 && x.id != keptTodo) ++askedAgain;
            else if (x.open && x.kind != "cover_ir" && x.kind != "cover_sign") s.todo_accept(x.id);
    }
    CHECK(askedAgain == 0);
    // a save replays every answer
    const std::string path = (std::filesystem::temp_directory_path() / "fsim_cover_calls.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->fingerprint() == s.fingerprint());
    std::remove(path.c_str());
    // handed to the staff: open calls are made at once, and no new ones come
    CHECK(s.delegate_cover(true) == "");
    CHECK(s.cover_delegated());
    for (int i = 0; i < 15; ++i) {
        s.advance();
        for (const auto& t : s.todos()) {
            CHECK_FALSE((t.open && (t.kind == "cover_ir" || t.kind == "cover_sign")));
            if (t.open) s.todo_accept(t.id);
        }
    }
}

TEST_CASE("roster cover, your team: a lasting hole offers its choices - your practice squad first; your pick comes up, room from the least valuable healthy player [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2043;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const std::string me = s.team();
    CHECK(s.delegate_depth(true) == "");
    CHECK(s.delegate_actives(true) == "");
    // into week 2
    for (int i = 0; i < 300 && w.current_week() < 2; ++i) {
        s.advance();
        for (const auto& t : s.todos())
            if (t.open) s.todo_accept(t.id);
    }
    REQUIRE(w.current_week() >= 2);
    // the group with the most free agents worth a spot (a small league's pool can be empty at some groups)
    std::string g;
    int best = -1;
    for (const auto& [grp, n] : w.policy.minimumByGroup) {
        if (grp == "ST" || grp == "QB") continue;
        int c = 0;
        for (const auto& p : w.st.players) c += p.status == Status::FreeAgent && p.group == grp && w.value(p, me) >= w.policy.inSeasonSignMinimumValue;
        if (c > best) { best = c; g = grp; }
    }
    REQUIRE(best > 0);
    // players there out for 3 games (short of IR) until one fewer than the minimum is healthy: short with 2+ out, so the
    // Tuesday after the game asks
    std::set<std::string> out;
    int healthy = 0;
    for (const Player* p : w.on_team(me, Status::Roster)) healthy += p->group == g && !w.injured(*p);
    const std::size_t toHurt = static_cast<std::size_t>(std::max(2, healthy - w.policy.minimumByGroup.at(g) + 1));
    for (Player* p : w.on_team(me, Status::Roster))
        if (p->group == g && !w.injured(*p) && out.size() < toHurt) {
            PlayerFile& f = w.file(p->id);
            f.injuryGames = 3;
            f.injuryLo = 3;
            f.injuryHi = 3;
            out.insert(p->id);
        }
    REQUIRE(out.size() == toHurt);
    const TodoItem* call = nullptr;
    for (int i = 0; i < 30 && !call; ++i) {
        s.advance();
        for (const auto& t : s.todos())
            if (t.open && t.kind == "cover_sign" && t.key == "sign:" + g) call = &t; // (another group may be short too)
        for (const auto& t : s.todos())
            if (t.open && t.kind != "cover_sign" && t.kind != "cover_ir") s.todo_accept(t.id);
    }
    REQUIRE(call);
    CHECK(call->key == "sign:" + g);
    REQUIRE(!call->options.empty());
    CHECK(call->options.size() <= 4);
    CHECK(call->options.front() == call->playerId); // the staff's pick first
    for (const auto& id : call->options) {
        const Player* p = w.player(id);
        REQUIRE(p);
        CHECK(p->group == g);
        CHECK((p->status == Status::FreeAgent || (p->status == Status::PracticeSquad && p->teamId == me)));
    }
    CHECK(s.cover_answer(call->id, "nobody-there") == "not one of the choices");
    const std::string pick = call->options.back(); // not necessarily the staff's
    const int id = call->id;
    const int rosterBefore = static_cast<int>(w.on_team(me, Status::Roster).size());
    CHECK(s.cover_answer(id, pick) == "");
    const Player* in = w.player(pick);
    CHECK(in->teamId == me);
    CHECK(in->status == Status::Roster);
    for (const auto& hid : out) CHECK(w.player(hid)->teamId == me); // the hurt stay
    CHECK(static_cast<int>(w.on_team(me, Status::Roster).size()) <= std::max(rosterBefore + 1, w.rules.roster.rosterSize));
}
