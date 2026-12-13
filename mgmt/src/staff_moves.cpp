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
#include <set>

#include "footballmgmt/contract_bets.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/agency.h"
#include "footballmgmt/business.h"
#include "footballmgmt/camp_theme.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/discipline.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/offseason_plan.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/preseason.h"
#include "footballmgmt/reports.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/season_tickets.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/talks.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/fa_pool.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/health.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/roster_games.h"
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
        {"hurt", "play-hurt calls"},                {"injured_list", "the injured lists (IR returns)"},
        {"offer_sheets", "matching offer sheets"},  {"futures", "futures deals"},
        {"tryouts", "weekly tryouts"},              {"positions", "position moves"},
        {"expiring", "expiring contracts"},         {"tenders", "restricted free-agent tenders"},
        {"captains", "naming the captains"},        {"mentoring", "mentor pairings"},
        {"meetings", "team meetings"},              {"code", "the code of conduct"},
        {"training", "individual training"},        {"duties", "staff duties"},
        {"practice", "the week's practice and game plan"},{"camp_theme", "the camp theme"},
        {"camp_programme", "the camp programme"},   {"offseason_plans", "offseason plans"},
        {"scouting", "scouting assignments"},       {"preseason", "joint practices"},
        {"talks", "one-on-one talks"},              {"committee", "the committee vote"},
        {"owner_talk", "talks with the owner"},     {"sponsor", "the sponsor choice"},
        {"business", "season ticket prices"},       {"community", "the community programme"},
        {"agent_bundles", "agents' packages"},      {"staff_requests", "staff requests"},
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
    // Play-hurt calls the day before your game: the head coach's rests (left alone, a hurt man plays if he's able)
    for (std::size_t i = 0; i < W.year.weekGames.size(); ++i) {
        if (W.year.weekGames[i] != day + 1 || !held("hurt")) continue;
        const int wk = static_cast<int>(i) + 1;
        bool plays = false;
        for (const auto& g : W.season.schedule.games) plays = plays || (g.week == wk && (g.home == me || g.away == me));
        if (!plays) break;
        if (const auto rests = head_coach_rests(W, me, wk); !rests.empty()) {
            std::snprintf(buf, sizeof buf, "Play-hurt calls for tomorrow: the head coach would rest %zu (left alone, a hurt man plays if he's able)", rests.size());
            out.push_back({"hurt", buf, false, [me, wk](World& c) { rest_hurt_players(c, me, wk); }, nullptr});
        }
        break;
    }
    // Offer sheets past their match window (left alone, not matched: he leaves, a pick back if his tender brings one)
    if (held("offer_sheets")) {
        int n = 0;
        for (const auto& sh : W.offerSheets) n += !sh.decided && sh.oldTeam == me && day - sh.day >= W.figures.offerSheetMatchDays;
        if (n) {
            std::snprintf(buf, sizeof buf, "Offer sheet%s to match today: %d (left alone, not matched: he leaves, with a pick back if his tender brings one)", n == 1 ? "" : "s", n);
            out.push_back({"offer_sheets", buf, false, [me](World& c) { decide_offer_sheets(c, me); }, nullptr});
        }
    }
    // Futures deals on their day (left alone, it lapses: nobody signed)
    if (W.futuresTodo && W.futuresTodo->team == me && day >= W.futuresTodo->decideDay && held("futures")) {
        std::snprintf(buf, sizeof buf, "Futures deals due today: your staff picked %zu (left alone, nobody is signed)", W.futuresTodo->staffPicks.size());
        StaffDeadline d{"futures", buf, false, [](World& c) { futures_daily(c); }, nullptr};
        d.viaEngine = true;
        out.push_back(d);
    }
    // Expiring contracts at their stop (left alone, the undecided walk into free agency)
    if (event_on(W, day, "expiring_contracts") && held("expiring")) {
        int n = 0;
        for (const auto& e : expiring_contracts(W, me)) n += e.decided.empty();
        if (n) {
            std::snprintf(buf, sizeof buf, "Expiring contracts: %d undecided (left alone, they walk into free agency)", n);
            StaffDeadline d{"expiring", buf, false, [me](World& c) { expiring_stop_team(c, me); }, nullptr};
            d.viaEngine = true;
            out.push_back(d);
        }
    }
    // Restricted and exclusive-rights tenders when the negotiating window opens (left alone, not tendered)
    if (event_on(W, day, "negotiating_window") && held("tenders")) {
        const int s = cap_season(W);
        int n = 0;
        for (const auto& [id, c] : W.contracts)
            n += c.teamId == me && c.last_real_season() == s && c.kind != "practice_squad" && c.kind != "franchise" && c.kind != "transition" &&
                 free_agent_class(W, id) != "ufa" && expiring_decision(W, me, id).empty();
        if (n) {
            std::snprintf(buf, sizeof buf, "Restricted free agents to tender today: %d undecided (left alone, not tendered)", n);
            StaffDeadline d{"tenders", buf, false, [me](World& c) { fa_tenders(c, me); }, nullptr};
            d.viaEngine = true;
            out.push_back(d);
        }
    }
    // Free-agent bidding (M8; Rob 2026-12-12: your staff bid for you only when free agency is delegated) on the days
    // the market's bids open: the negotiating window and the new league year's first day (left alone, only your offers
    // go out). The one-time fix lets them bid that day.
    // (the new league year's only after a negotiating window: a league that starts that day has no market yet)
    if ((event_on(W, day, "negotiating_window") || (day == W.year.start && !W.windowTeam.empty())) && held("free_agency")) {
        const bool window = event_on(W, day, "negotiating_window");
        StaffDeadline d{"free_agency",
                        window ? "The negotiating window opens: your staff would bid for free agents (left alone, only your offers go out)"
                               : "Free agency opens: your staff would bid for free agents (left alone, only your offers go out)",
                        false,
                        [me, window](World& c) {
                            std::set<std::pair<std::string, long long>> before;
                            for (const auto& o : c.faOffers)
                                if (o.team == me) before.insert({o.playerId, o.apy});
                            if (window) fa_negotiating_window(c);
                            else fa_daily(c);
                            for (const auto& o : c.faOffers)
                                if (o.team == me && !before.count({o.playerId, o.apy})) {
                                    const std::string line = "offer to " + player_word(c, o.playerId) + ": " + std::to_string(o.years) + " year" + (o.years == 1 ? "" : "s") + " at " + money_text(o.apy) + " a year";
                                    c.log_tx(me, "fa_offer", o.playerId, line);
                                    c.log.back().line = line;
                                }
                        },
                        nullptr};
        d.viaEngine = true;
        out.push_back(d);
    }
    // ---- coaching, the room, the front office (Group B)
    const bool campDay = day == W.year.day_of("camp");
    // Captains when the room re-forms at the cut-down (left alone, none named: yours stand)
    if (event_on(W, day, "cutdown") && held("captains")) {
        StaffDeadline d{"captains", "Captains are named today (left alone, none named: the ones you named stand)", false, [me](World& c) { locker_form(c, me); }, nullptr};
        d.viaEngine = true;
        out.push_back(d);
    }
    if (campDay) {
        // The code of conduct as the head coach drafted it (left alone, announced as it stands, as yours)
        const auto code = W.discipline.codes.find(me); // (read as code_for would write it: yours carries over, else the head coach drafts)
        const bool coachDraft = code == W.discipline.codes.end() ||
                                (code->second.season != W.year.season || code->second.rows.empty() ? !(code->second.author == "you" && !code->second.rows.empty())
                                                                                                      : code->second.author == "head_coach");
        if (held("code") && coachDraft) {
            out.push_back({"code", "Camp opens: the code of conduct is announced (left alone, the head coach's draft is announced as yours)", false,
                           [me](World& c) { c.log_tx(me, "code", "", "the code announced as the head coach drafted it"); }, nullptr});
            out.back().viaEngine = true;
        }
        // The duty layout for the season (left alone, the duties stand as they are)
        if (held("duties")) {
            StaffDeadline d{"duties", "Camp opens: the staff lay out the season's duties (left alone, they stand as they are)", false, [me](World& c) { reports_ai_layout(c, me); }, nullptr};
            d.viaEngine = true;
            out.push_back(d);
        }
        // The camp theme (left alone, no theme)
        const TeamFile& tf = W.teams.at(me);
        if (held("camp_theme") && tf.campThemePickSeason != W.year.season) {
            StaffDeadline d{"camp_theme", "Camp opens: the head coach names his camp theme (left alone, no theme)", false, [](World& c) { camp_theme_camp_open(c); }, nullptr};
            d.viaEngine = true;
            out.push_back(d);
        }
        // The camp programme (a wall: camp needs one)
        if (held("camp_programme") && !tf.campProgrammeSet)
            out.push_back({"camp_programme", "Camp opens: pick the camp programme (the staff's default: " + tf.campProgramme + ")", true,
                           [me](World& c) {
                               c.teams.at(me).campProgrammeSet = true;
                               c.log_tx(me, "camp_programme", "", "camp programme: " + c.teams.at(me).campProgramme + " (the staff's default)");
                           },
                           [me](const World& c) { return !c.teams.at(me).campProgrammeSet; }});
    }
    // The offseason plans the coaches suggested, when phase 1 applies them (left alone, only yours run)
    if (day == W.year.day_of("offseason_phase1") && held("offseason_plans")) {
        int n = 0;
        for (const Player* p : W.on_team(me, Status::Roster)) n += W.files.count(p->id) && !W.files.at(p->id).planByUser;
        if (n) {
            std::snprintf(buf, sizeof buf, "Offseason plans apply today: %d players on the coaches' suggestions (left alone, only the plans you set run)", n);
            StaffDeadline d{"offseason_plans", buf, false, [](World& c) { offseason_plans_daily(c); }, nullptr};
            d.viaEngine = true;
            out.push_back(d);
        }
    }
    // Joint practices when the Preseason plan closes (left alone, none booked for you)
    if ((day == W.year.day_of("offseason_phase1") || campDay) && held("preseason") && W.teams.at(me).jointDelegated && W.preseasonBookedSeason != W.year.season) {
        StaffDeadline d{"preseason", "The Preseason plan closes: the head coach books joint practices (left alone, none for you)", false, [](World& c) { preseason_plan_book(c); }, nullptr};
        d.viaEngine = true;
        out.push_back(d);
    }
    // The week (Rob 2026-12-13): its practice and the game plan, one pop-up as the week opens - the day after the last
    // game (week 1: six days before it), before any practice day. A wall: the week needs a practice plan and the game
    // a plan. Settled by yours (Home: Practice, the Week's game plan) or the staff's for this week. The practice week
    // is locked once this day passes (after_day); the engine still runs it at the game day's check-in, on that plan.
    for (std::size_t i = 0; i < W.year.weekGames.size(); ++i) {
        if (week_opens(W, static_cast<int>(i) + 1) != day || !held("practice")) continue;
        const int wk = static_cast<int>(i) + 1;
        std::string opp;
        for (const auto& g : W.season.schedule.games)
            if (g.week == wk && (g.home == me || g.away == me)) opp = g.home == me ? g.away : g.home;
        if (opp.empty() && wk > W.season.schedule.weeks) break; // (out of the playoffs: no wall)
        auto practiceNone = [me, wk](const World& c) {
            PracticeWeek own;
            const auto& pw = c.teams.at(me).practiceWeeks;
            return !own_practice_week(c, me, wk, own) && !(pw.count(wk) && pw.at(wk) == "staff");
        };
        auto planNone = [this, me, wk, opp](const World& c) {
            if (opp.empty() || !plan_.empty()) return false; // a bye has no game; your standing plan is yours
            const auto& gp = c.teams.at(me).gamePlanWeeks;
            return !(gp.count(wk) && gp.at(wk) == "staff");
        };
        if (!practiceNone(W) && !planNone(W)) break;
        std::string what = practiceNone(W) ? "the practice" : "";
        if (planNone(W)) what += std::string(what.empty() ? "" : " and ") + "the game plan vs " + W.L.team(opp).fullName;
        std::snprintf(buf, sizeof buf, "Week %d opens: %s (the staff's, or yours on Home: Practice and the Week's game plan)", wk, what.c_str());
        out.push_back({"practice", buf, true,
                       [me, wk, opp, practiceNone, planNone](World& c) {
                           if (practiceNone(c)) {
                               c.teams.at(me).practiceWeeks[wk] = "staff";
                               c.log_tx(me, "practice_plan", "", "the staff plan week " + std::to_string(wk) + "'s practice");
                           }
                           if (planNone(c)) {
                               c.teams.at(me).gamePlanWeeks[wk] = "staff";
                               const GamePlan g = suggest_game_plan(c, me, opp, wk);
                               char line[200];
                               std::snprintf(line, sizeof line, "the staff's game plan vs %s: pass %.0f%%, play action %.0f%%, blitz %.0f%%, man %.0f%%",
                                             c.L.team(opp).fullName.c_str(), g.passRate * 100, g.playAction * 100, g.blitzRate * 100, g.manRate * 100);
                               c.log_tx(me, "game_plan", "", line);
                           }
                       },
                       [practiceNone, planNone](const World& c) { return practiceNone(c) || planNone(c); }});
        break;
    }
    // The committee vote when you haven't voted (left alone, you abstain)
    if (event_on(W, day, "annual_meeting") && held("committee")) {
        int n = 0;
        for (const auto& p : W.committee.proposals) n += p.voteSeason == W.year.season && !p.voted && !W.committee.userVotes.count(p.id);
        if (n) {
            std::snprintf(buf, sizeof buf, "The owners vote today: %d proposal%s you haven't voted on (left alone, you abstain)", n, n == 1 ? "" : "s");
            StaffDeadline d{"committee", buf, false, [](World& c) { committee_annual_meeting(c); }, nullptr};
            d.viaEngine = true;
            out.push_back(d);
        }
    }
    // A talk with the owner about a deadline addition (left alone, no talk)
    if (day == W.year.tradeDeadline && held("owner_talk")) {
        int g = 0, won = 0;
        for (const auto& r : W.season.results)
            if (r.home == me || r.away == me) { ++g; won += (r.home == me ? r.homeScore > r.awayScore : r.awayScore > r.homeScore); }
        if (g >= 6 && won * 10 >= g * 6) {
            StaffDeadline d{"owner_talk", "Trade deadline: a talk with the owner about a deadline addition (left alone, no talk)", false,
                            [me](World& c) { c.log_tx(me, "owner_talk", "", "the owner on a deadline addition: " + fmgmt::owner_talk(c, me, "a deadline addition")); }, nullptr};
            d.viaEngine = true;
            out.push_back(d);
        }
    }
    // The sponsor choice past its answer days (left alone, none taken)
    if (held("sponsor") && sponsor_due_day(W, me) == day) {
        StaffDeadline d{"sponsor", "The sponsor offers close today (left alone, none taken)", false, [](World& c) { sponsor_daily(c); }, nullptr};
        d.viaEngine = true;
        out.push_back(d);
    }
    // Season ticket prices at the new league year, the business yours (left alone, last season's price stands)
    if (day == W.year.nextStart && business_layer(W) == "full" && held("business") && !season_tickets_user_price(W, me, nullptr)) {
        StaffDeadline d{"business", "The new league year: the president sets the season ticket price (left alone, last season's stands)", false,
                        [me](World& c) { season_price_preview(c, me); }, nullptr};
        d.viaEngine = true;
        out.push_back(d);
    }
    // The community programme at the offseason programme's start (left alone, none)
    if (day == W.year.start + W.practiceData.at("offseason").value("startDays", 35) && held("community") && community_programme_choice(W, me) == "staff" &&
        staff_would_run_programme(W, me)) {
        StaffDeadline d{"community", "The offseason programme starts: your business staff would run the community programme (left alone, none)", false,
                        [me](World& c) { c.log_tx(me, "community_programme", "", "the community programme runs this offseason"); }, nullptr};
        d.viaEngine = true;
        out.push_back(d);
    }
    // Agents' packages on their last day (left alone, declined when the day passes)
    if (held("agent_bundles")) {
        int n = 0;
        for (const auto& b : W.bundles) n += b.team == me && b.status == "open" && b.until == day;
        if (n) {
            std::snprintf(buf, sizeof buf, "Agents' packages: %d to answer today (left alone, declined)", n);
            out.push_back({"agent_bundles", buf, false, [me](World& c) { bundles_staff_answer(c, me); }, nullptr});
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
    plan_copy_done(c);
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

void GameSession::staff_ask(const std::string& area, const std::string& line, const std::string& fix)
{
    if (previewing_) return;
    const std::string key = "ask:" + area;
    for (const auto& t : todos_) // left to you: the same move isn't asked again for a week
        if (!t.open && t.kind == "staff_move" && t.key == key && t.outcome.rfind("left to you", 0) == 0 && w().today - t.created <= 7 &&
            std::find(t.options.begin(), t.options.end(), line) != t.options.end())
            return;
    for (auto& t : todos_)
        if (t.open && t.kind == "staff_move" && t.key == key) {
            if (std::find(t.options.begin(), t.options.end(), line) == t.options.end() && t.options.size() < 40) t.options.push_back(line);
            if (!fix.empty() && std::find(t.fixes.begin(), t.fixes.end(), fix) == t.fixes.end()) t.fixes.push_back(fix);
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
    if (!fix.empty()) t.fixes = {fix};
    t.recommendation = "your staff would: " + line;
    add_todo(t);
}

std::string GameSession::staff_fix(TodoItem& t, const std::string& who)
{
    const int today = w().today;
    oneTime_[t.area] = today;
    t.open = false;
    t.outcome = who;
    if (t.key.rfind("ask:", 0) == 0) { // the engine's next run makes the daily moves; a one-off move runs now (its data)
        if (t.fixes.empty()) return "";
        staff_runs();
        std::string why;
        for (const auto& op : t.fixes)
            if (const std::string e = run_staff_op(w(), team_, op); !e.empty() && why.empty()) why = e;
        after_day();
        if (!why.empty()) t.outcome = who + " (" + why + ")";
        return "";
    }
    for (auto& d : deadlines_on(today))
        if (d.area + "@" + std::to_string(today) == t.key && d.run) {
            if (d.viaEngine) break; // today's run makes them, the hold lifted (oneTime_)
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

std::string run_staff_op(World& w, const std::string& team, const std::string& op)
{
    std::vector<std::string> a;
    for (std::size_t from = 0;;) {
        const std::size_t bar = op.find('|', from);
        a.push_back(op.substr(from, bar == std::string::npos ? std::string::npos : bar - from));
        if (bar == std::string::npos) break;
        from = bar + 1;
    }
    auto arg = [&](std::size_t i) { return i < a.size() ? a[i] : std::string(); };
    const std::string& kind = a.front();
    if (kind == "late_sign") return fa_late_sign(w, team, arg(1), std::stoll(arg(2)));
    if (kind == "stash") return stash_return(w, team, arg(1));
    if (kind == "position") return position_move_now(w, arg(1), arg(2), arg(3));
    if (kind == "extend") {
        const Player* p = w.player(arg(1));
        if (!p || p->teamId != team) return "he's gone";
        return ai_extend(w, team, arg(1), std::stoi(arg(2)), std::stoll(arg(3))) ? "" : "he wouldn't sign";
    }
    if (kind == "june1") {
        const Player* p = w.player(arg(1));
        if (!p || p->status != Status::FreeAgent) return "he signed elsewhere";
        w.june1Rights[p->id] = team;
        w.log_tx(team, "june1_tender", p->id, "110 % tender: exclusive rights after July 22 if unsigned");
        return "";
    }
    if (kind == "tryouts") {
        std::string why;
        std::string ids = arg(1);
        for (std::size_t from = 0; from <= ids.size();) {
            const std::size_t comma = ids.find(',', from);
            const std::string id = ids.substr(from, comma == std::string::npos ? std::string::npos : comma - from);
            if (!id.empty())
                if (const std::string e = run_tryout(w, team, id); !e.empty() && why.empty()) why = e;
            if (comma == std::string::npos) break;
            from = comma + 1;
        }
        if (why.empty()) w.log_tx(team, "tryouts", "", "worked out the staff's picks");
        return why;
    }
    if (kind == "mentor") return set_mentor(w, team, arg(1), arg(2));
    if (kind == "camp_meeting") { hold_camp_meeting(w, team, arg(1)); return ""; }
    if (kind == "post_game") return hold_post_game_meeting(w, team, arg(1));
    if (kind == "train") {
        const Player* p = w.player(arg(1));
        if (!p || p->teamId != team) return "he's gone";
        if (arg(4) == "1") w.file(arg(1)).retrainProgress = 0; // (camp's reset)
        return set_training(w, team, arg(1), arg(2), arg(3), false);
    }
    if (kind == "combine") { scouting_combine_team(w, team); return ""; }
    if (kind == "visits") { scouting_visits_team(w, team); return ""; }
    if (kind == "talk") {
        const Player* p = w.player(arg(1));
        if (!p || p->teamId != team) return "he's gone";
        w.oneOnOnes.push_back({w.today, team, arg(1), arg(3), "", "", "", true}); // the lapsed talk, reopened for the head coach
        talk(w, team, arg(1), arg(2), "coach");
        return "";
    }
    if (kind == "meeting") {
        w.log_tx(team, "meeting_offered", "", arg(2) + ": the head coach held it (" + arg(1) + ")");
        team_meeting(w, team, arg(1), arg(2));
        return "";
    }
    return "unknown staff move " + kind;
}

std::vector<const TodoItem*> GameSession::staff_popups() const
{
    std::vector<const TodoItem*> out;
    for (const auto& t : todos_)
        if (t.open && t.kind == "staff_move") out.push_back(&t);
    return out;
}

} // namespace fmgmt
