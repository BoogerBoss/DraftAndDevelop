// #107 Team discipline: the code of conduct's fines and benchings (discipline.h; data locker/discipline.json).
#include <doctest/doctest.h>

#include <algorithm>
#include <string>

#include "footballmgmt/discipline.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/tendencies.h"

using namespace fmgmt;

namespace {

int count_tx(const World& w, const std::string& kind, const std::string& id = "")
{
    int n = 0;
    for (const auto& t : w.log) n += t.kind == kind && (id.empty() || t.playerId == id);
    return n;
}

bool has_mood(const World& w, const std::string& id, const std::string& kind)
{
    for (const auto& m : w.files.at(id).mood)
        if (m.kind == kind) return true;
    return false;
}

void set_style(World& w, const std::string& team, int style)
{
    const Staff* hc = team_coach(w, team, "Head coach");
    REQUIRE(hc);
    Staff* m = find_staff(w, hc->id);
    const int i = w.pd.tendency("coaching_style");
    REQUIRE(i >= 0);
    if (m->tendencies.size() <= static_cast<std::size_t>(i)) m->tendencies.resize(static_cast<std::size_t>(i) + 1, 10);
    m->tendencies[static_cast<std::size_t>(i)] = style;
    m->traits.clear(); // (the Taskmaster trait would make any coach strict)
}

std::string code_gate(World&, const DisciplineCase&) { return "code"; }
std::string hold_gate(World&, const DisciplineCase&) { return "hold"; }

} // namespace

TEST_CASE("#107 the usual code is the proposal's table, read as Standard; quarters of 4 are a game")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    const TeamCode u = usual_code(w);
    CHECK(u.rows.size() == infraction_ids(w).size());
    CHECK(code_line(w, u, "late", 1).fine == 5000);
    CHECK(code_line(w, u, "missed_practice", 1) == CodeCell{25000, 2, 0});
    CHECK(code_line(w, u, "missed_practice", 2) == CodeCell{50000, 3, 0}); // the ladder (Rob 2026-12-11)
    CHECK(code_line(w, u, "missed_practice", 7) == CodeCell{75000, 0, 1}); // 3rd and later
    CHECK(code_line(w, u, "conduct", 3) == CodeCell{75000, 0, 3});
    CHECK(code_level(w, u) == doctest::Approx(1.0));
    CHECK(code_strictness_word(w, u) == "Standard");
    CHECK(code_cell_text(CodeCell{50000, 0, 1}) == "$50,000 and 1 game");
    CHECK(code_cell_text(CodeCell{}) == "no fine");
    // no weight clause: the camp test is conditioning only
    for (const auto& id : infraction_ids(w)) CHECK(infraction_label(w, id).find("weight") == std::string::npos);
}

TEST_CASE("#107 the head coach writes the code by his coaching style: a Taskmaster's stricter, a Player's coach's softer")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    set_style(w, team, 20);
    const TeamCode hard = staff_code(w, team);
    set_style(w, team, 1);
    const TeamCode soft = staff_code(w, team);
    CHECK(code_level(w, hard) > 1.15);
    CHECK(code_level(w, soft) < 0.85);
    CHECK(code_line(w, hard, "missed_practice", 1).fine > 25000);
    CHECK(code_line(w, soft, "missed_practice", 1).fine < 25000);
    CHECK(code_line(w, hard, "missed_practice", 1).games + code_line(w, hard, "missed_practice", 1).quarters > 2 - 1); // a step longer
    CHECK(code_line(w, soft, "late", 1).quarters == 0);
    const std::string read = code_room_read(w, team, hard);
    CHECK(read.find("captains") != std::string::npos);
}

TEST_CASE("#107 editing the code: any cell, the ladder fills the repeat columns, the social line; fixed once announced")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    const std::string team = w.L.teams[1].id;
    CHECK(code_set_cell(w, team, "late", 1, CodeCell{8000, 0, 0}) == "");
    CHECK(team_code(w, team).author == "you");
    CHECK(code_set_cell(w, team, "late", 1, CodeCell{500000, 0, 0}) != "");  // over the team maximum
    CHECK(code_set_cell(w, team, "late", 4, CodeCell{1000, 0, 0}) != "");    // 1st, 2nd or 3rd+
    CHECK(code_set_cell(w, team, "weight", 1, CodeCell{1000, 0, 0}) != "");  // no such infraction (weight clauses dropped)
    CHECK(code_set_cell(w, team, "missed_meeting", 1, CodeCell{10000, 1, 0}) == "");
    CHECK(code_fill_ladder(w, team, "missed_meeting") == "");
    CHECK(code_line(w, team_code(w, team), "missed_meeting", 2) == CodeCell{20000, 2, 0}); // x2, a step longer
    CHECK(code_line(w, team_code(w, team), "missed_meeting", 3) == CodeCell{30000, 3, 0}); // x3, another step
    CHECK(code_set_cell(w, team, "curfew", 1, CodeCell{0, 4, 0}) == "");
    CHECK(code_line(w, team_code(w, team), "curfew", 1) == CodeCell{0, 0, 1}); // 4 quarters are a game
    // the social media line is #56's one line (posts.h); it weighs on the code's strictness
    const double careful = code_level(w, team_code(w, team), team);
    CHECK(set_social_line(w, team, "locked") == "");
    CHECK(set_social_line(w, team, "loud") != "");
    CHECK(code_level(w, team_code(w, team), team) > careful);
    CHECK(code_to_head_coach(w, team) == "");
    CHECK(team_code(w, team).author == "head_coach");
    w.discipline.codes[team].announced = true; // camp
    CHECK(code_set_cell(w, team, "late", 1, CodeCell{8000, 0, 0}) != "");
    CHECK(code_fill_ladder(w, team, "late") != "");
    CHECK(set_social_line(w, team, "open") != "");
}

TEST_CASE("#107 a case: the code's line by offence number, repeats climb, a whole-game benching sits him on game day")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    w.disciplineGate = code_gate;
    const std::string team = w.L.teams[2].id;
    // the usual code (the proposal's table): left alone, the team's head coach writes it by his coaching style
    {
        TeamCode u = usual_code(w);
        u.author = "you";
        u.season = w.year.season;
        w.discipline.codes[team] = u;
    }
    const Player* p = w.on_team(team, Status::Roster).front();
    const int fines = count_tx(w, "conduct_fine", p->id);
    const int a = discipline_infraction(w, team, p->id, "missed_practice");
    const int b = discipline_infraction(w, team, p->id, "missed_practice");
    const int c3 = discipline_infraction(w, team, p->id, "missed_practice");
    REQUIRE(a > 0);
    REQUIRE(b > 0);
    REQUIRE(c3 > 0);
    const DisciplineCase* ca = find_case(w, a);
    const DisciplineCase* cb = find_case(w, b);
    const DisciplineCase* cc = find_case(w, c3);
    CHECK(ca->offence == 1);
    CHECK(cb->offence == 2);
    CHECK(cc->offence == 3);
    CHECK(cb->decided == CodeCell{50000, 3, 0}); // the ladder (Rob 2026-12-11): a step longer each time
    CHECK(cc->decided == CodeCell{75000, 0, 1});
    CHECK(cb->by == "code");
    CHECK(count_tx(w, "conduct_fine", p->id) == fines + 3);
    CHECK(count_tx(w, "discipline_bench", p->id) == 3); // 2 quarters, 3 quarters, then a game (benchings are public)
    CHECK(w.discipline.benchGames[p->id] == 1);
    CHECK(w.discipline.benchQuarters[p->id] == 5); // recorded; not served (the sim hook)
    CHECK(case_card_text(w, *cb).find("2nd this season") != std::string::npos);
    w.today = w.year.weekGames.front();
    CHECK(discipline_benched(w, p->id));
    discipline_after_game(w, team);
    CHECK_FALSE(discipline_benched(w, p->id));
    // his history follows him; another team sees only the benchings (fog)
    CHECK(discipline_history_line(w, p->id, team).find("Fined 3 times") != std::string::npos);
    const std::string other = discipline_history_line(w, p->id, w.L.teams[3].id);
    CHECK(other.find("Fined") == std::string::npos);
    CHECK(other.find("enched 1 game and 5 quarters") != std::string::npos);
    // the conditioning test: per day until passed
    const int c = discipline_infraction(w, team, p->id, "conditioning", "failed the conditioning test", 3);
    CHECK(find_case(w, c)->decided.fine == 15000);
    // counts reset at the new league year; benchings dropped
    discipline_new_league_year(w);
    CHECK(w.discipline.counts.empty());
    CHECK(w.discipline.benchGames.empty());
}

TEST_CASE("#107 adjusting: the cell and reason are checked, going easy stings the professionals, a fitting reason shrinks it")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    w.disciplineGate = hold_gate;
    const std::string team = w.L.teams[4].id;
    auto roster = w.on_team(team, Status::Roster);
    REQUIRE(roster.size() > 10);
    const Player* p = roster[0];
    const int id = discipline_infraction(w, team, p->id, "missed_meeting");
    REQUIRE(find_case(w, id)->open);
    CHECK(count_tx(w, "conduct_fine", p->id) == 0); // nothing happens until you decide
    CHECK(decide_case(w, id, CodeCell{999999, 0, 0}, "", "you") != "");
    CHECK(decide_case(w, id, CodeCell{0, 0, 0}, "because", "you") != "");
    for (Player* q : roster) w.file(q->id).mood.clear();
    CHECK(decide_case(w, id, CodeCell{0, 0, 0}, "none", "you") == "");
    CHECK(decide_case(w, id, CodeCell{0, 0, 0}, "none", "you") != ""); // already decided
    CHECK(count_tx(w, "discipline_waived", p->id) == 1);
    CHECK(w.discipline.soak.adjustedDown == 1);
    int stung = 0;
    for (const Player* q : roster) stung += q->id != p->id && has_mood(w, q->id, "standards");
    MESSAGE("professional teammates stung by going easy: " << stung);
    // "first time in years" fits a first offence with no history; "he's done this before" doesn't fit him
    const Player* r = roster[1];
    const int id2 = discipline_infraction(w, team, r->id, "late");
    CHECK(reason_fits(w, *find_case(w, id2), "first_in_years"));
    CHECK_FALSE(reason_fits(w, *find_case(w, id2), "done_before"));
    CHECK_FALSE(reason_fits(w, *find_case(w, id2), "none"));
    CHECK(reason_fits(w, *find_case(w, id2), "family") == find_case(w, id2)->familyMatter);
}

TEST_CASE("#107 the double standard: softer on a Team leader than a Low sway player for the same thing; a fitting reason excuses it")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    w.disciplineGate = hold_gate;
    const std::string team = w.L.teams[5].id;
    auto roster = w.on_team(team, Status::Roster);
    REQUIRE(roster.size() > 4);
    const Player* low = roster[0];
    const Player* lead = roster[1];
    const Player* lead2 = roster[2];
    w.teams.at(team).locker.tier[low->id] = "low";
    w.teams.at(team).locker.tier[lead->id] = "leader";
    w.teams.at(team).locker.tier[lead2->id] = "leader";
    const int a = discipline_infraction(w, team, low->id, "missed_practice");
    CHECK(decide_case(w, a, find_case(w, a)->code, "", "you") == ""); // the low-sway player held to the code
    const int b = discipline_infraction(w, team, lead->id, "missed_practice");
    w.file(low->id).mood.clear();
    CHECK(decide_case(w, b, CodeCell{0, 0, 0}, "none", "you") == "");
    CHECK(find_case(w, b)->doubleStandard == "favouritism");
    CHECK(has_mood(w, low->id, "double_standard")); // the player who got the harsher deal
    CHECK(w.discipline.soak.doubleStandards == 1);
    // the same, with a reason that fits: not a double standard
    const int c = discipline_infraction(w, team, lead2->id, "missed_practice");
    DisciplineCase* cc = find_case(w, c);
    cc->familyMatter = true;
    CHECK(decide_case(w, c, CodeCell{0, 0, 0}, "family", "you") == "");
    CHECK(find_case(w, c)->doubleStandard.empty());
    CHECK(w.discipline.soak.doubleStandards == 1);
}

TEST_CASE("#107 the head coach's call: a Taskmaster never goes easier than the code, a Player's coach never harder")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    const std::string team = w.L.teams[6].id;
    const TeamCode code = team_code(w, team);
    auto sev = [](const CodeCell& c) { return static_cast<double>(c.fine) / 10000.0 + c.quarters + 4.0 * c.games; };
    for (int style : {20, 1}) {
        set_style(w, team, style);
        int adjusted = 0;
        for (const Player* p : w.on_team(team, Status::Roster)) {
            DisciplineCase c;
            c.team = team;
            c.playerId = p->id;
            c.kind = "missed_practice";
            c.offence = 1;
            c.code = code_line(w, code, c.kind, 1);
            const CodeCell call = head_coach_call(w, c);
            if (style == 20) CHECK(sev(call) >= sev(c.code));
            else CHECK(sev(call) <= sev(c.code));
            adjusted += call != c.code;
        }
        MESSAGE("coaching style " << style << ": adjusted " << adjusted << " of the roster's cases");
        CHECK(adjusted > 0);
    }
}

TEST_CASE("#107 your team: a case is a decision card; accept sticks to the code; the head coach or the code without asking")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2107;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const std::string me = s.team();
    CHECK(s.discipline_mode() == "ask");
    CHECK(s.code_set("late", 1, 7000, 0, 0) == "");
    CHECK(s.discipline_code().author == "you");
    CHECK_FALSE(s.discipline_code_word().empty());
    auto roster = w.on_team(me, Status::Roster);
    REQUIRE(roster.size() > 3);
    const int id = discipline_infraction(w, me, roster[0]->id, "late");
    const TodoItem* card = nullptr;
    for (const auto& t : s.todos())
        if (t.open && t.kind == "discipline" && t.caseId == id) card = &t;
    REQUIRE(card);
    CHECK(card->decision);
    CHECK(card->text.find("The code says $7,000") != std::string::npos);
    CHECK(s.discipline_answer(card->id, "maybe") != "");
    CHECK(s.todo_accept(card->id) == "");
    CHECK(find_case(w, id)->decided == CodeCell{7000, 0, 0});
    CHECK(find_case(w, id)->by == "you");
    // an adjusted card
    const int id2 = discipline_infraction(w, me, roster[1]->id, "late");
    int card2 = -1;
    for (const auto& t : s.todos())
        if (t.open && t.caseId == id2) card2 = t.id;
    CHECK(s.discipline_answer(card2, "adjust", 2000, 0, 0, "first_in_years") == "");
    CHECK(find_case(w, id2)->decided.fine == 2000);
    CHECK(find_case(w, id2)->reasonFits);
    // the code without asking
    CHECK(s.delegate_discipline("apply_code") == "");
    const int id3 = discipline_infraction(w, me, roster[2]->id, "late");
    CHECK(find_case(w, id3)->by == "code");
    // the head coach decides
    CHECK(s.delegate_discipline("head_coach") == "");
    const int id4 = discipline_infraction(w, me, roster[3]->id, "late");
    CHECK(find_case(w, id4)->by == "head_coach");
    CHECK(s.delegate_discipline("sometimes") != "");
    CHECK(s.journal_size() >= 6);
}
