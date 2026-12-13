// The staff pop-up (Rob 2026-12-12; Calendar and Weekly Flow Bible, Rules: the staff pop-up). Before your staff do
// anything for your club in an area you haven't delegated, a pop-up says what they would do: a one-time staff fix,
// full delegation of the area, or leave it to me. "Leave it to me" is a hard wall where the game can't go on without
// the fix (too many on the roster, over the cap, a staff seat empty at camp, your pick on the clock): Continue holds
// until it's fixed, the one-time fix is taken, or the area is delegated.
//
// Two kinds of move reach it:
//   - deadlines (deadlines_on): moves due on a known day. The day is a stop; the pop-up shows the staff's moves, run
//     first on a copy of the World (staff_preview). The fix runs the same move for real.
//   - asks (World::staffAsk): a move the engine would make for your club on an ordinary day, skipped because the area
//     is yours. The pop-up lists them; the fix lets the engine's next run make them (oneTime_).
#include "footballmgmt/game_session.h"

#include <algorithm>
#include <cstdio>

#include "footballmgmt/contract_bets.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/plan_mode.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

bool event_on(const World& w, int day, const char* id)
{
    for (const YearEvent* e : w.year.on(day))
        if (e->id == id) return true;
    return false;
}

std::string weekday_date(int day)
{
    static const char* kWeekday[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    const std::string d = date_label(day);
    return std::string(kWeekday[weekday(day)]) + " " + d.substr(0, d.size() > 5 ? d.size() - 5 : d.size());
}

std::string player_word(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    return p ? p->position + " " + p->name() : id;
}

// a staff move from the log, worded for the pop-up
std::string move_line(const World& w, const Transaction& t)
{
    if (!t.line.empty()) return t.line;
    std::string kind = t.kind;
    std::replace(kind.begin(), kind.end(), '_', ' ');
    std::string s = kind;
    if (!t.playerId.empty()) s += ": " + player_word(w, t.playerId);
    if (!t.detail.empty()) s += " (" + t.detail + ")";
    return s;
}

// the draft rounds on `day` (the session's draft days)
bool draft_rounds_on(const World& w, int day, int& first, int& last)
{
    if (event_on(w, day, "draft")) { first = 1; last = 1; }
    else if (event_on(w, day, "draft_day2")) { first = 2; last = 3; }
    else if (event_on(w, day, "draft_day3")) { first = 4; last = w.draftData.rounds; }
    else return false;
    return true;
}

int picks_left(World& w, const std::string& team, int first, int last)
{
    int n = 0;
    for (const DraftPick* p : draft_order(w, w.upcoming_draft_year()))
        if (p->owner == team && p->round >= first && p->round <= last && p->usedOn.empty()) ++n;
    return n;
}

// release the staff's cut candidates until `team` has `need` spots under its limit
void make_room_for(World& w, const std::string& team, int need, const std::string& why)
{
    for (int guard = 0; guard < 120 && roster_limit_count(w, team) + need > roster_limit(w); ++guard) {
        Player* c = cut_candidate(w, team);
        if (!c || !release_player(w, team, c->id, why).empty()) break;
    }
}

} // namespace

std::string GameSession::staff_area_label(const std::string& area)
{
    static const std::map<std::string, std::string> k = {
        {"cutdown", "the cut-down to 53"},          {"room", "making room under the roster limit"},
        {"cap", "getting under the cap"},           {"contracts", "contracts and options"},
        {"hiring", "hiring your staff"},            {"draft", "draft picks on the clock"},
        {"waivers", "waiver claims"},               {"practice_squad", "the practice squad"},
        {"udfa", "undrafted signings"},             {"tags", "player tags"},
        {"cover", "roster cover"},                  {"free_agency", "free agency"},
    };
    const auto it = k.find(area);
    if (it != k.end()) return it->second;
    std::string s = area;
    std::replace(s.begin(), s.end(), '_', ' ');
    return s;
}

// ---------------------------------------------------------------- the deadlines

std::vector<GameSession::StaffDeadline> GameSession::deadlines_on(int day) const
{
    std::vector<StaffDeadline> out;
    const World& W = w();
    if (team_.empty() || !in_seat() || !W.teams.count(team_)) return out;
    const std::string me = team_;
    auto held = [&](const std::string& area) { return !delegated_.count("roster_" + area) && !delegated_.count(area); };
    char buf[256];

    // The cut-down to 53 (a wall): over the limit on cut-down day
    if (event_on(W, day, "cutdown") && held("cutdown")) {
        const int have = W.count(me, Status::Roster), limit = W.rules.roster.rosterSize;
        if (have > limit) {
            std::snprintf(buf, sizeof buf, "Cut-down to %d today: you have %d on the roster", limit, have);
            out.push_back({"cutdown", buf, true, [me](World& c) { ai_cutdown_team(c, me); },
                           [me, limit](const World& c) { return c.count(me, Status::Roster) > limit; }});
        }
    }
    // Over the roster limit (a wall): 90 in the offseason, 53 after the cut-down. On a draft day, room for the day's
    // picks too (unsigned draft choices count to the 90).
    if (!event_on(W, day, "cutdown") && held("room")) {
        World& Wm = const_cast<World&>(W); // draft_order numbers the picks (the same numbers every call)
        int first = 0, last = 0;
        const int picks = draft_rounds_on(W, day, first, last) ? picks_left(Wm, me, first, last) : 0;
        const int have = roster_limit_count(W, me), limit = roster_limit(W);
        if (have + picks > limit) {
            if (picks) std::snprintf(buf, sizeof buf, "Room for your picks: %d on the roster and %d picks today, limit %d", have, picks, limit);
            else std::snprintf(buf, sizeof buf, "Over the roster limit: %d of %d", have, limit);
            out.push_back({"room", buf, true, [me, picks](World& c) { make_room_for(c, me, picks, picks ? "room for a draft pick" : "over the roster limit"); },
                           [me, picks](const World& c) { return roster_limit_count(c, me) + picks > roster_limit(c); }});
        }
    }
    // Over the cap (a wall): the league year's compliance
    if (held("cap") && W.capEco.ready && cap_room(W, me, cap_season(W)) < 0) {
        std::snprintf(buf, sizeof buf, "Over the cap by $%.1fM", static_cast<double>(-cap_room(W, me, cap_season(W))) / 1e6);
        out.push_back({"cap", buf, true, [me](World& c) { ai_make_cap_room(c, me, 0); },
                       [me](const World& c) { return cap_room(c, me, cap_season(c)) < 0; }});
    }
    // Fifth-year options at their deadline (not exercised by then: they lapse)
    if (day == W.year.start + W.figures.optionDeadlineDays && held("contracts")) {
        const int s = cap_season(W);
        int n = 0;
        for (const auto& [id, c] : W.contracts) n += c.teamId == me && c.fifthYearOption && !c.optionDecided && s - c.first_season() == 3;
        if (n) {
            std::snprintf(buf, sizeof buf, "Fifth-year option deadline today: %d undecided (left alone, an option lapses)", n);
            out.push_back({"contracts", buf, false, [me](World& c) { ai_fifth_year_options(c, me); }, nullptr});
        }
    }
    // Team options when the negotiating window opens (not exercised by then: declined)
    if (event_on(W, day, "negotiating_window") && held("contracts")) {
        const int s = cap_season(W);
        int n = 0;
        for (const auto& [id, c] : W.contracts) n += c.teamId == me && c.teamOptionSeason == s + 1 && !c.fifthYearOption;
        if (n) {
            std::snprintf(buf, sizeof buf, "Team options due today: %d undecided (left alone, an option is declined)", n);
            out.push_back({"contracts", buf, false, [me](World& c) { team_options(c, me); }, nullptr});
        }
    }
    // A staff seat still open when camp opens (a wall)
    if (day == W.year.day_of("camp") && held("hiring")) {
        std::vector<std::string> seats = open_seats();
        if (!seats.empty()) {
            std::snprintf(buf, sizeof buf, "Camp opens with %zu open seat%s on your staff (%s)", seats.size(), seats.size() == 1 ? "" : "s", seats.front().c_str());
            out.push_back({"hiring", buf, true,
                           [me](World& c) {
                               std::vector<std::string> roles;
                               for (const auto& s : c.st.staff)
                                   if (s.teamId == me && s.leaving) roles.push_back(s.role);
                               for (const auto& r : roles) fill_seat_now(c, me, r, "camp");
                           },
                           [me](const World& c) {
                               for (const auto& s : c.st.staff)
                                   if (s.teamId == me && s.leaving) return true;
                               return false;
                           }});
        }
    }
    // Your picks on a draft day (a wall): the staff pick for you only when you let them
    {
        int first = 0, last = 0;
        if (draft_rounds_on(W, day, first, last) && held("draft")) {
            World& Wm = const_cast<World&>(W);
            if (const int n = picks_left(Wm, me, first, last)) {
                std::snprintf(buf, sizeof buf, "The draft today: %d pick%s of yours (round%s %d%s)", n, n == 1 ? "" : "s", first == last ? "" : "s", first,
                              first == last ? "" : ("-" + std::to_string(last)).c_str());
                out.push_back({"draft", buf, true, [first, last](World& c) { run_draft_rounds(c, first, last); },
                               [me, first, last](const World& c) { return picks_left(const_cast<World&>(c), me, first, last) > 0; }});
            }
        }
    }
    return out;
}

// ---------------------------------------------------------------- preview, stop, check

std::vector<std::string> GameSession::staff_preview(const std::string& area, const std::function<void(World&)>& run)
{
    std::vector<std::string> lines;
    if (!run) return lines;
    World c = plan_copy(w());
    const bool had = oneTime_.count(area) > 0;
    const int was = had ? oneTime_.at(area) : 0;
    const bool prev = previewing_;
    previewing_ = true;
    oneTime_[area] = w().today;
    const std::size_t from = c.log.size();
    try {
        run(c);
    } catch (const std::exception& e) {
        lines.push_back(std::string("(the preview stopped: ") + e.what() + ")");
    }
    previewing_ = prev;
    if (had) oneTime_[area] = was;
    else oneTime_.erase(area);
    for (std::size_t i = from; i < c.log.size(); ++i) {
        const Transaction& t = c.log[i];
        if (t.teamId != team_ || t.kind == "event") continue;
        lines.push_back(move_line(c, t));
    }
    if (lines.empty()) lines.push_back("nothing they can do from here");
    return lines;
}

Stop GameSession::staff_stop(int day) const
{
    for (const auto& d : deadlines_on(day)) {
        const std::string key = d.area + "@" + std::to_string(day);
        const TodoItem* item = nullptr;
        for (const auto& t : todos_)
            if (t.kind == "staff_move" && t.key == key) item = &t;
        const bool wallHeld = d.wall && d.still && d.still(w()) && !oneTime_.count(d.area);
        if (!item || item->open || wallHeld)
            return {StopKind::StaffMove, day, true, weekday_date(day) + ": " + d.title + (d.wall ? " (Continue holds until it's settled)" : "")};
    }
    return {};
}

Stop GameSession::staff_check(bool continuing)
{
    // Raises today's pop-ups and re-raises a wall still unsettled; holds while one is new, a wall is open, or (at a
    // stop) any is open. Only when nothing holds does Continue leave the open ones to you: so a held check changes
    // nothing a replay's end-of-run check wouldn't (both raise the same pop-ups).
    Stop held;
    if (team_.empty() || !in_seat()) return held;
    const int today = w().today;
    auto hold = [&](const std::string& why) {
        if (held.kind == StopKind::None) held = {StopKind::StaffMove, today, true, weekday_date(today) + ": " + why};
    };
    auto preview_into = [&](TodoItem& t, const StaffDeadline& d) {
        t.options = staff_preview(d.area, d.run);
        t.recommendation = "your staff would: " + t.options.front() + (t.options.size() > 1 ? " (+" + std::to_string(t.options.size() - 1) + " more)" : "");
    };
    std::vector<TodoItem*> leave; // open, not a wall: left to you if Continue goes on
    for (auto& d : deadlines_on(today)) {
        const std::string key = d.area + "@" + std::to_string(today);
        const std::string why = d.title + (d.wall ? " (Continue holds until it's settled)" : "");
        TodoItem* item = nullptr;
        for (auto& t : todos_)
            if (t.kind == "staff_move" && t.key == key) item = &t;
        if (!item) {
            TodoItem t;
            t.kind = "staff_move";
            t.decision = true;
            t.area = d.area;
            t.wall = d.wall;
            t.key = key;
            t.expires = today;
            t.text = d.title;
            preview_into(t, d);
            add_todo(t);
            hold(why);
            continue;
        }
        const bool still = d.wall && d.still && d.still(w()) && !oneTime_.count(d.area);
        if (still) {
            if (!item->open) { // left to you and not settled yet: the wall's pop-up again
                item->open = true;
                item->outcome.clear();
                preview_into(*item, d);
            }
            hold(why);
        } else if (item->open) {
            if (d.wall) { // settled since (you fixed it): closed
                item->open = false;
                item->outcome = "settled";
            } else {
                leave.push_back(item);
                if (!continuing) hold(why);
            }
        }
    }
    // #107 discipline cards are a wall at game day: decided before the game
    for (const auto& t : todos_)
        if (t.open && t.kind == "discipline" && today >= t.expires) hold("a discipline card waits for your call (Continue holds until it's decided)");
    if (held.kind == StopKind::None && continuing)
        for (TodoItem* t : leave) {
            t->open = false;
            t->outcome = "left to you";
        }
    return held;
}

void GameSession::staff_ask(const std::string& area, const std::string& line)
{

    if (previewing_) return;
    const std::string key = "ask:" + area;
    for (auto& t : todos_)
        if (t.open && t.kind == "staff_move" && t.key == key) {
            if (std::find(t.options.begin(), t.options.end(), line) == t.options.end() && t.options.size() < 40) t.options.push_back(line);
            t.recommendation = "your staff would: " + t.options.front() + (t.options.size() > 1 ? " (+" + std::to_string(t.options.size() - 1) + " more)" : "");
            return;
        }
    TodoItem t;
    t.kind = "staff_move";
    t.decision = true;
    t.area = area;
    t.key = key;
    t.expires = w().today + 7;
    t.text = "Your staff would act: " + staff_area_label(area);
    t.options = {line};
    t.recommendation = "your staff would: " + line;
    add_todo(t);
}

std::string GameSession::staff_fix(TodoItem& t, const std::string& who)
{
    const int today = w().today;
    oneTime_[t.area] = today;
    t.open = false;
    t.outcome = who;
    if (t.key.rfind("ask:", 0) == 0) return ""; // the engine's next run makes the moves
    for (auto& d : deadlines_on(today))
        if (d.area + "@" + std::to_string(today) == t.key && d.run) {
            staff_runs();
            d.run(w());
            after_day();
            if (d.wall && d.still && d.still(w())) {
                t.outcome = who + "; still not settled";
                return "your staff did what they could; it still needs settling";
            }
            break;
        }
    return "";
}

std::string GameSession::staff_answer(int todoId, const std::string& choice)
{
    journal({{"op", "staff_answer"}, {"id", todoId}, {"choice", choice}});
    for (auto& t : todos_) {
        if (t.id != todoId || t.kind != "staff_move") continue;
        if (!t.open) return "already answered";
        if (choice == "fix") return staff_fix(t, "your staff did it this once");
        if (choice == "delegate") {
            delegated_.insert("roster_" + t.area);
            if (t.area == "free_agency") delegated_.insert("free_agency");
            if (t.area == "cover") delegated_.insert("roster_cover");
            note("Handed to your staff: " + staff_area_label(t.area));
            return staff_fix(t, "delegated: your staff handle " + staff_area_label(t.area) + " from now on");
        }
        if (choice == "mine") {
            t.open = false;
            t.outcome = t.wall ? "left to you: Continue holds until it's settled" : "left to you";
            return "";
        }
        return "unknown answer " + choice;
    }
    return "no such pop-up";
}

std::vector<const TodoItem*> GameSession::staff_popups() const
{
    std::vector<const TodoItem*> out;
    for (const auto& t : todos_)
        if (t.open && t.kind == "staff_move") out.push_back(&t);
    return out;
}

} // namespace fmgmt
