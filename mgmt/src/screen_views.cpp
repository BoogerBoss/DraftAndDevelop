// Screen views (screen_views.h): each management screen's content worked out from the session, for any UI to draw.
// Moved here from the UI prototype's landing pages (tools/proto, 2026-12-03) so the prototype and Unreal show the
// same numbers; the wording is the prototype's.

#include "footballmgmt/knowledge.h"
#include "footballmgmt/logo.h"
#include "footballmgmt/screen_views.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <map>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/standings.h"
#include "footballmgmt/world.h"

namespace fmgmt::ui {

namespace {

std::string fmt(const char* f, ...)
{
    char b[512];
    va_list a;
    va_start(a, f);
    std::vsnprintf(b, sizeof b, f, a);
    va_end(a);
    return b;
}

std::string money(Money m) { return fmt("$%.2fM", static_cast<double>(m) / 1e6); }

std::string ordinal(int n)
{
    const char* suf = (n % 100 >= 11 && n % 100 <= 13) ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return fmt("%d%s", n, suf);
}

// "Nov 7 2027" -> "Nov 7"
std::string short_date(int day)
{
    const std::string s = date_label(day);
    const auto k = s.rfind(' ');
    return k == std::string::npos ? s : s.substr(0, k);
}

const char* const kWeekday[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

std::string nice_role(std::string r)
{
    for (auto& c : r)
        if (c == '_') c = ' ';
    if (!r.empty()) r[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(r[0])));
    return r;
}

const std::string& team_name(const World& w, const std::string& id) { return w.L.team(id).fullName; }

bool injured(const World& w, const Player& p) { return w.files.at(p.id).injuryGames > 0; }

SectionTop top(const GameSession& s, const std::string& section, std::string blurb, std::vector<Kpi> kpis)
{
    return {section, std::move(blurb), std::move(kpis), section_todos(s, section)};
}

// The sections Home's Needs you lists, in the top bar's order.
const char* const kSections[] = {"Team", "Staff", "Scouting", "Transactions", "League", "Business"};

} // namespace

PlayerLine player_line(const World& w, const Player& p, std::string right, Tone tone)
{
    PlayerLine l;
    l.id = p.id;
    l.name = p.name();
    l.last = p.last;
    l.group = p.group;
    l.position = p.position;
    l.overall = shown_overall(w, p);
    l.potential = shown_potential(w, p);
    l.age = p.age;
    l.right = std::move(right);
    l.tone = tone;
    return l;
}

std::vector<Todo> section_todos(const GameSession& s, const std::string& sec)
{
    const World& w = s.w();
    const std::string& me = s.team();
    std::vector<Todo> out;
    for (std::size_t i = s.todos().size(); i > 0; --i) {
        const TodoItem& t = s.todos()[i - 1];
        if (!t.open) continue;
        const std::string area = t.kind == "trade_offer" || t.kind == "cap_floor" ? "Transactions" : t.kind == "injury" || t.kind == "roster" || t.kind == "trade_request" ? "Team" : "League";
        if (area == sec) out.push_back({t.text, t.decision, false});
    }
    const auto ng = s.next_game();
    if (sec == "Team") {
        for (const auto& d : w.depthTodos)
            if (d.team == me) out.push_back({d.text, true, false});
    } else if (sec == "Home") { // the week's own: the game plan and practice
        if (!ng.opponent.empty()) out.push_back({"Approve the game plan for " + std::string(ng.home ? "vs " : "@ ") + team_name(w, ng.opponent) + " (your coordinators' draft is in)", true, true});
        out.push_back({"Two rookies asked for more reps in practice", false, true});
    } else if (sec == "Staff") {
        for (const auto& r : w.staffRequests)
            if (r.team == me && r.answer.empty()) {
                std::string who = "A coach";
                for (const auto& x : w.st.staff)
                    if (x.id == r.staffId) who = x.first + " " + x.last;
                out.push_back({who + (r.kind == "raise" ? " asks for a raise" : " asks to be released"), true, false});
            }
        out.push_back({"Your defensive line coach's contract ends this season", false, true});
    } else if (sec == "Scouting") {
        out.push_back({"Send scouts to the fall's college games: 3 regions uncovered", true, true});
        out.push_back({"Your director's first big board is in", false, true});
    } else if (sec == "Transactions") {
        int ending = 0;
        for (const Player* p : w.on_team(me, Status::Roster)) {
            const auto c = w.contracts.find(p->id);
            ending += c != w.contracts.end() && c->second.last_real_season() <= w.year.season && p->overall >= 70;
        }
        if (ending) out.push_back({fmt("Extend or let walk: %d starters' deals end this season", ending), true, false});
        if (w.today <= w.year.tradeDeadline) out.push_back({"Trade deadline: " + short_date(w.year.tradeDeadline), false, false});
        out.push_back({"A waiver claim came through: the staff want a decision on the 53", false, true});
    } else if (sec == "League") {
        out.push_back({"All-star ballot closes Friday: your staff picked 6", false, true});
    } else if (sec == "Business") {
        out.push_back({"Set ticket prices for the next home game", true, true});
        out.push_back({"The owner's mid-season meeting is next week", false, true});
    }
    return out;
}

// ---------------------------------------------------------------- The shell

Shell shell(const GameSession& s)
{
    const World& w = s.w();
    const std::string& me = s.team();
    Shell v;
    const Team& t = w.L.team(me);
    v.teamId = me;
    v.teamName = t.fullName;
    v.primary = t.primary;
    v.logo = logo_key(w, me);
    const Standings table = s.standings_now(); // kept: of() points into it
    const TeamRecord& r = table.of(me);
    v.standing = r.record() + "  ·  " + ordinal(r.divRank) + " in the " + w.L.division(t.divisionId).name;
    std::string part = w.part();
    if (!part.empty()) part[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(part[0])));
    v.dateLine = std::string(kWeekday[weekday(w.today)]) + " " + date_label(w.today) + "  ·  " + part;
    const Stop nx = s.next_stop();
    v.nextLine = s.next_stop_line();
    if (v.nextLine.rfind("Next stop: ", 0) == 0) v.nextLine = v.nextLine.substr(11);
    v.nextHard = nx.hard;
    v.nextDetail = s.next_stop_detail();
    v.daysToNext = std::max(0, nx.day - w.today);
    v.openTodos = s.open_todos();
    v.openDecisions = s.open_decisions();
    const StopKind k = s.stop().kind;
    v.stopKind = to_string(k);
    switch (k) {
    case StopKind::FreeAgency: v.stopScreen = {"Transactions", "Free agency"}; break;
    case StopKind::Cutdown: v.stopScreen = {"Team", "Roster"}; break;
    case StopKind::TradeDeadline: v.stopScreen = {"Transactions", "Trades"}; break;
    case StopKind::Playoffs:
    case StopKind::SeasonOver: v.stopScreen = {"League", "Standings"}; break;
    case StopKind::Draft: v.stopScreen = {"Scouting", "Draft room"}; break;
    case StopKind::Expiring: v.stopScreen = {"Transactions", "Expiring contracts"}; break;
    case StopKind::PreseasonPlan: v.stopScreen = {"Home", "Preseason plan"}; break;
    case StopKind::DepthChart: v.stopScreen = {"Team", "Depth chart"}; break;
    case StopKind::CheckIn: v.stopScreen = {"Team", "Game-day 48"}; break;
    case StopKind::Career: v.stopScreen = {"Home", "Career"}; break;
    default: v.stopScreen = {"Home", "Hub"}; break; // the week's stops (recap, Saturday, game day) and the start
    }
    return v;
}

// ---------------------------------------------------------------- Home: This week

HomeWeek home_week(const GameSession& s)
{
    const World& w = s.w();
    const std::string& me = s.team();
    const auto ng = s.next_game();
    const auto ros = w.on_team(me, Status::Roster);
    HomeWeek v;

    // the starters (Rob 2026-12-12): read from your depth chart, so Home shows the lineup the game plays. Each spot of
    // the base packages (the biggest share a side) and the kicker and punter: the first healthy player in the spot's
    // order; a hurt starter's backup is marked; a spot nobody in the order can fill is open (the head coach picks)
    int startersOut = 0, hurt = 0;
    {
        std::map<std::string, std::pair<double, const DepthPackage*>> base;
        for (const auto& pk : team_packages(w, me))
            if (pk.side != "special" && (!base[pk.side].second || pk.share > base[pk.side].first)) base[pk.side] = {pk.share, &pk};
        const TeamDepth* td = w.teams.count(me) ? &w.teams.at(me).depth : nullptr;
        std::set<std::string> used; // M8 fix: each man once, as the game's own pick does (sim_team.h Picker)
        auto plays_now = [&](const Player* p) {
            if (!p || p->teamId != me || injured(w, *p) || used.count(p->id)) return false;
            return p->status == Status::Roster || (p->status == Status::PracticeSquad && w.files.count(p->id) && w.files.at(p->id).elevated);
        };
        auto spots = [&](const DepthPackage& pk, const std::set<std::string>& only) {
            const std::map<std::string, std::vector<std::string>>* chart = nullptr;
            if (td && td->chart.count(pk.id)) chart = &td->chart.at(pk.id);
            for (const auto& sl : pk.slots) {
                if (!only.empty() && !only.count(sl.id)) continue;
                std::vector<std::string> order;
                if (chart && chart->count(sl.id)) order = chart->at(sl.id);
                Starter st;
                st.package = pk.id;
                st.slot = sl.id;
                st.side = pk.side;
                const Player* first = order.empty() || order.front().empty() ? nullptr : w.player(order.front());
                const Player* who = nullptr;
                const bool firstTaken = first && used.count(first->id); // starting elsewhere, not out
                for (const auto& id : order)
                    if (!id.empty() && plays_now(w.player(id))) { who = w.player(id); break; }
                if (who) {
                    used.insert(who->id);
                    st.plays = player_line(w, *who);
                    st.group = who->group;
                    if (first && first != who && first->teamId == me && !firstTaken) {
                        st.forHurt = first->last;
                        ++startersOut;
                    }
                } else {
                    st.open = true;
                    st.plays.name = "open: the head coach picks";
                }
                v.starters.push_back(st);
            }
        };
        for (const char* side : {"offence", "defence"})
            if (base.count(side) && base[side].second) spots(*base[side].second, {});
        for (const auto& pk : team_packages(w, me))
            if (pk.side == "special") spots(pk, {"K", "P"});
    }
    for (const Player* p : ros) hurt += injured(w, *p);

    // the game
    Matchup& m = v.game;
    if (!ng.opponent.empty()) {
        const Standings st = s.standings_now();
        auto side = [&](const std::string& t) {
            const TeamRecord& r = st.of(t);
            return MatchSide{t, team_name(w, t), r.record(), ordinal(r.divRank), w.L.team(t).primary, logo_key(w, t)};
        };
        m.hasGame = true;
        m.week = ng.week;
        m.day = ng.day;
        m.daysToGo = ng.day - w.today;
        m.home = ng.home;
        m.gameDay = ng.day <= w.today;
        m.heading = fmt("WEEK %d  ·  %s %s  ·  %s", ng.week, kWeekday[weekday(ng.day)], short_date(ng.day).c_str(), ng.home ? "HOME" : "AWAY");
        m.us = side(me);
        m.them = side(ng.opponent);
        if (const GameResult* g = s.last_game())
            if (const SimBoxScore* b = s.engine().box(g->gameId)) {
                const bool home = b->home == me;
                const int a = b->score[home ? 0 : 1], c = b->score[home ? 1 : 0];
                m.lastWeek = fmt("last week: %s %d-%d %s %s", a > c ? "W" : a < c ? "L" : "T", a, c, home ? "vs" : "at", (home ? b->away : b->home).c_str());
            }
    }

    // this week's checklist (the depth chart: your empty starting spots first, rulebook 60; then the starters out)
    const int holes = static_cast<int>(s.depth_holes().size());
    const std::string depthState = holes ? fmt("%d open starting spot%s", holes, holes == 1 ? "" : "s")
                                   : startersOut ? fmt("%d starter%s out, backups in", startersOut, startersOut == 1 ? "" : "s")
                                                 : "set";
    // your 48 (Rob 2026-12-08): set at the check-in on game-day morning, or the head coach's
    const TeamFile* tfp = w.teams.count(me) ? &w.teams.at(me) : nullptr;
    const bool ownActives = tfp && tfp->activesOwned;
    const bool setToday = tfp && tfp->activesDay == w.today;
    const std::string actives = !ownActives ? "the head coach's" : s.actives_due() ? "to set: the doctor's report is in" : setToday ? fmt("set: %zu active", tfp->actives.size()) : "at the game-day check-in";
    const bool activesOk = !s.actives_due();
    v.checklist = {
        {"Game plan", "draft in: approve", false, true, {"Team", "Game plan"}},
        {"Depth chart", depthState, holes == 0 && startersOut == 0, false, {"Team", "Depth chart"}},
        {"Game-day 48", actives, activesOk, false, {"Team", "Game-day 48"}},
        {"Practice", "Wed-Fri planned", true, true, {"Home", "Calendar"}},
        {"Injury report", hurt ? fmt("%d out  ·  due Friday", hurt) : "all clear", hurt == 0, false, {"Team", "Injuries"}},
        {"Opponent report", "in from your director", true, false, {"Team", "Reports"}},
    };

    // needs you: a line a section
    for (const char* sec : kSections) {
        const auto items = section_todos(s, sec);
        NeedsRow r;
        r.section = sec;
        r.items = static_cast<int>(items.size());
        for (const auto& t : items) r.decisions += t.decision;
        r.chip = r.decisions ? fmt("%d DECISION%s", r.decisions, r.decisions == 1 ? "" : "S") : items.empty() ? "CLEAR" : fmt("%d FYI", r.items);
        r.tone = r.decisions ? Tone::Warn : items.empty() ? Tone::Good : Tone::Muted;
        v.needs.push_back(r);
    }

    // practice: seven days from today, the type by days to the game (sample focus)
    static const char* kind[] = {"", "Walk-through", "Walk-through", "Full", "Full pads", "Off", "Recovery"};
    static const char* focus[] = {"kickoff 1:00", "final review", "two-minute, situations", "third down, red zone", "install: the run game", "players' day off", "film of last week"};
    for (int i = 0; i < 7; ++i) {
        PracticeDay d;
        d.day = w.today + i;
        d.dayOfMonth = civil(d.day).day;
        d.today = i == 0;
        d.weekday = d.today ? "today" : kWeekday[weekday(d.day)];
        int toGame = ng.opponent.empty() ? -1 : ng.day - d.day;
        if (toGame < 0 && !ng.opponent.empty()) toGame = ng.day + 7 - d.day; // after this game: next week's rhythm
        d.game = toGame == 0;
        d.kind = d.game ? (ng.home ? "vs " : "@ ") + ng.opponent : toGame > 0 && toGame <= 6 ? kind[toGame] : "Recovery";
        d.focus = toGame >= 0 && toGame <= 6 ? focus[toGame] : "film of last week";
        // before camp (and after the season) there's no game week: say so, with the day's event if it has one
        if (const std::string part = w.year.part(d.day); !d.game && (part == "offseason" || part == "postseason")) {
            const auto evs = w.year.on(d.day);
            d.kind = "Offseason";
            d.focus = evs.empty() ? "no team practice" : evs.front()->name;
        }
        d.tradeDeadline = d.day == w.year.tradeDeadline;
        v.practice.push_back(d);
    }

    // who's hurt
    for (const Player* p : ros) {
        const PlayerFile& f = w.files.at(p->id);
        if (f.injuryGames <= 0 && !f.playingThrough) continue;
        const bool mild = f.playingThrough || f.injuryHi <= 1;
        v.injuries.push_back(player_line(w, *p, f.playingThrough ? "playing through it" : f.injuryHi <= 1 ? "questionable" : "out", mild ? Tone::Warn : Tone::Bad));
    }

    // add players or staff
    int offers = 0, fas = 0, waivers = 0;
    const Player* bestFa = nullptr;
    for (const auto& o : w.incomingOffers) offers += o.to == me;
    for (const auto& p : w.st.players) {
        if (p.status == Status::FreeAgent) {
            ++fas;
            if (!bestFa || shown_overall(w, p) > shown_overall(w, *bestFa)) bestFa = &p; // what your scouts see, not the truth
        }
        waivers += p.status == Status::Waivers;
    }
    const std::string deadline = short_date(w.year.tradeDeadline);
    const bool deadlinePassed = w.today > w.year.tradeDeadline;
    v.add = {
        {"trades", "Trades", deadlinePassed ? std::string("deadline passed") : offers ? fmt("%d offer%s  ·  deadline %s", offers, offers == 1 ? "" : "s", deadline.c_str()) : "deadline " + deadline, false, {"Transactions", "Trades"}},
        {"free_agents", "Free agents", bestFa ? fmt("%d  ·  best %s %d", fas, bestFa->group.c_str(), shown_overall(w, *bestFa)) : fmt("%d", fas), false, {"Transactions", "Free agency"}},
        {"waivers", "Waiver wire", fmt("%d on waivers", waivers), false, {"Transactions", "Hub"}},
        {"hiring", "Hire coaches and staff", "no openings", true, {"Staff", "Hub"}},
        {"draft", "Scout the draft", "your board", true, {"Scouting", "Hub"}},
    };
    return v;
}

// ---------------------------------------------------------------- Team

TeamOverview team_overview(const GameSession& s)
{
    const World& w = s.w();
    const std::string& me = s.team();
    const auto ros = w.on_team(me, Status::Roster);
    TeamOverview v;
    int hurt = 0, youngCore = 0;
    double ovr = 0;
    std::vector<std::pair<double, const Player*>> moods;
    for (const Player* p : ros) {
        hurt += injured(w, *p);
        const double m = mood_score(w, p->id);
        v.unsettled += m < -3;
        v.happy += m > 3;
        ovr += p->overall;
        youngCore += p->age <= 25 && p->overall >= 70;
        moods.push_back({m, p});
    }
    v.settled = static_cast<int>(ros.size()) - v.happy - v.unsettled;
    const int avg = ros.empty() ? 0 : static_cast<int>(ovr / static_cast<double>(ros.size()) + 0.5);
    const Tone avgTone = avg >= 70 ? Tone::Good : avg >= 60 ? Tone::Warn : Tone::Bad;
    v.top = top(s, "Team", "who plays, the room and who's growing; the week itself is on Home",
                {{"Roster", fmt("%zu", ros.size()), fmt("of %d  ·  PS %d", roster_limit(w), w.count(me, Status::PracticeSquad)), Tone::Plain},
                 {"Average overall", fmt("%d", avg), "the active roster", avgTone},
                 {"Injured", fmt("%d", hurt), "out this week", hurt ? Tone::Warn : Tone::Good},
                 {"Unsettled", fmt("%d", v.unsettled), fmt("%d happy", v.happy), v.unsettled ? Tone::Warn : Tone::Good},
                 {"Young core", fmt("%d", youngCore), "25 or under, rated 70+", Tone::Plain}});

    for (const auto& g : w.pd.groupOrder) {
        const Player* b = nullptr;
        int n = 0;
        double sum = 0;
        for (const Player* p : ros)
            if (p->group == g) {
                if (!b || p->overall > b->overall) b = p;
                ++n;
                sum += p->overall;
            }
        if (b) v.starters.push_back(player_line(w, *b));
        if (n) v.groups.push_back({g, static_cast<int>(sum / n + 0.5), n});
    }
    for (const Player* p : ros) {
        const PlayerFile& f = w.files.at(p->id);
        if (f.injuryGames <= 0 && !f.playingThrough) continue;
        v.injuries.push_back(player_line(w, *p, f.playingThrough ? "playing through it" : fmt("%s  ·  %.0f-%.0f wks", f.injuryPart.c_str(), f.injuryLo, f.injuryHi), f.injuryHi >= 4 ? Tone::Bad : Tone::Warn));
    }
    std::stable_sort(moods.begin(), moods.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    for (std::size_t i = 0; i < moods.size() && i < 3; ++i)
        v.mostUnsettled.push_back(player_line(w, *moods[i].second, moods[i].first < -3 ? "unsettled" : "settled", moods[i].first < -3 ? Tone::Warn : Tone::Muted));
    std::vector<const Player*> young;
    for (const Player* p : ros)
        if (p->age <= 25 && shown_potential(w, *p) > shown_overall(w, *p)) young.push_back(p); // the shown room, not the true one
    std::stable_sort(young.begin(), young.end(), [&w](const Player* a, const Player* b) { return shown_potential(w, *a) - shown_overall(w, *a) > shown_potential(w, *b) - shown_overall(w, *b); });
    for (std::size_t i = 0; i < young.size() && i < 6; ++i) v.development.push_back(player_line(w, *young[i]));
    v.scheme = {{"Offence", "West Coast, 11 personnel", 74}, {"Defence", "4-3 Over, Cover 3", 66}, {"Kicking", "Directional punts", 71}};
    v.selfScout = "Self-scout: you run on 1st down 62% of the time; the league average is 48%.";
    return v;
}

// ---------------------------------------------------------------- Staff

StaffOverview staff_overview(const GameSession& s)
{
    const World& w = s.w();
    const std::string& me = s.team();
    StaffOverview v;
    std::vector<const Staff*> mine;
    for (const auto& st : w.st.staff)
        if (st.teamId == me) mine.push_back(&st);
    int coaches = 0, scouts = 0;
    for (const auto* st : mine) {
        coaches += st->role.find("coach") != std::string::npos || st->role.find("coordinator") != std::string::npos;
        scouts += st->role.find("scout") != std::string::npos;
    }
    int requests = 0;
    for (const auto& r : w.staffRequests) requests += r.team == me && r.answer.empty();
    v.top = top(s, "Staff", "your people, their duties, what they decided, hiring",
                {{"Staff", fmt("%zu", mine.size()), "on the books", Tone::Plain},
                 {"Coaches", fmt("%d", coaches), "on the field", Tone::Plain},
                 {"Scouts", fmt("%d", scouts), "college and pro", Tone::Plain},
                 {"Requests", fmt("%d", requests), "raises, releases", requests ? Tone::Warn : Tone::Good},
                 {"Black Monday", short_date(w.year.weekGames.empty() ? w.today : w.year.weekGames.back() + 1), "the hiring window opens", Tone::Plain}});

    auto rank = [](const std::string& r) {
        if (r.find("head") != std::string::npos) return 0;
        if (r.find("coordinator") != std::string::npos) return 1;
        if (r.find("director") != std::string::npos) return 2;
        return 3;
    };
    auto fitOf = [](const Staff* st) {
        const auto f = st->roleFit.find(st->role);
        return f == st->roleFit.end() ? 0.0 : f->second;
    };
    std::vector<const Staff*> list = mine;
    std::stable_sort(list.begin(), list.end(), [&](const Staff* a, const Staff* b) {
        const int ra = rank(a->role), rb = rank(b->role);
        if (ra != rb) return ra < rb;
        return fitOf(a) > fitOf(b);
    });
    for (const Staff* st : list) v.keyPeople.push_back({st->id, st->first + " " + st->last, nice_role(st->role), std::clamp(static_cast<int>(fitOf(st) * 5 - 1), 1, 99)});
    for (const auto& [duty, holders] : w.teams.at(me).duties) {
        std::string h;
        for (const auto& id : holders)
            for (const auto& st : w.st.staff)
                if (st.id == id) h += (h.empty() ? "" : ", ") + st.first + " " + st.last;
        v.duties.push_back({nice_role(duty), h.empty() ? "you" : h, h.empty()});
    }
    v.hiring = {"No openings on your staff", "Contracts ending this season: 3 assistants", "Coach shortlist: 4 names for next year"};
    const auto& log = s.staff_log();
    for (std::size_t i = log.size(); i > 0 && v.log.size() < 30; --i) v.log.push_back({short_date(log[i - 1].day), log[i - 1].text});
    return v;
}

// ---------------------------------------------------------------- Scouting

ScoutingOverview scouting_overview(const GameSession& s)
{
    const World& w = s.w();
    const std::string& me = s.team();
    ScoutingOverview v;
    const int year = w.upcoming_draft_year();
    std::vector<const DraftPick*> picks;
    for (const auto& p : w.picks)
        if (p.owner == me && p.year == year && p.usedOn.empty()) picks.push_back(&p);
    std::stable_sort(picks.begin(), picks.end(), [](const DraftPick* a, const DraftPick* b) { return a->round != b->round ? a->round < b->round : a->number < b->number; });
    std::size_t listed = 0, lists = 0;
    for (const auto& l : w.shortlists)
        if (l.team == me) {
            ++lists;
            listed += l.entries.size();
        }
    int scouts = 0;
    for (const auto& st : w.st.staff) scouts += st.teamId == me && st.role.find("scout") != std::string::npos;
    std::vector<const Player*> prospects;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && (p.classYear == 0 || p.classYear == year)) prospects.push_back(&p);
    // M1: in the order your scouts read them (their potential read), not the truth's
    std::stable_sort(prospects.begin(), prospects.end(), [&](const Player* a, const Player* b) { return shown_potential(w, *a) > shown_potential(w, *b); });
    v.top = top(s, "Scouting", "the draft, the pros and your lists",
                {{"Draft", fmt("%d", year), fmt("%zu prospects", prospects.size()), Tone::Plain},
                 {"Your picks", fmt("%zu", picks.size()), picks.empty() ? "none" : fmt("first: round %d", picks.front()->round), Tone::Plain},
                 {"Scouts", fmt("%d", scouts), "8 of 12 regions covered", Tone::Plain},
                 {"Shortlisted", fmt("%zu", listed), fmt("on %zu list%s", lists, lists == 1 ? "" : "s"), Tone::Plain},
                 {"Class strength", "Deep", "at WR and edge", Tone::Plain}});
    for (std::size_t i = 0; i < prospects.size() && i < 30; ++i) v.board.push_back(player_line(w, *prospects[i], prospects[i]->college));
    for (const DraftPick* p : picks) {
        PickLine l;
        l.round = fmt("Round %d", p->round);
        l.pick = p->number > 0 ? fmt("pick %d", p->number) : "order not set";
        l.fromTrade = p->original != me;
        l.note = l.fromTrade ? "from " + p->original : p->comp ? "compensatory" : "";
        v.picks.push_back(l);
    }
    v.assignments = {{"Southeast", "80%", 0.8, Tone::Good}, {"Midwest", "55%", 0.55, Tone::Warn}, {"West", "20%", 0.2, Tone::Bad}};
    std::vector<const Player*> ufa;
    for (const auto& p : w.st.players) {
        if (p.status != Status::Roster || p.teamId == me) continue;
        const auto c = w.contracts.find(p.id);
        if (c != w.contracts.end() && c->second.last_real_season() <= w.year.season) ufa.push_back(&p);
    }
    std::stable_sort(ufa.begin(), ufa.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
    for (std::size_t i = 0; i < ufa.size() && i < 30; ++i) v.upcomingFreeAgents.push_back(player_line(w, *ufa[i], ufa[i]->teamId + fmt("  ·  %d", ufa[i]->age)));
    return v;
}

// ---------------------------------------------------------------- Transactions

TransactionsOverview transactions_overview(const GameSession& s)
{
    const World& w = s.w();
    const std::string& me = s.team();
    TransactionsOverview v;
    const int cs = cap_season(w);
    const Money room = cap_room(w, me, cs), cap = league_cap(w, cs);
    const auto ros = w.on_team(me, Status::Roster);
    int ending = 0;
    for (const Player* p : ros) {
        const auto c = w.contracts.find(p->id);
        ending += c != w.contracts.end() && c->second.last_real_season() <= w.year.season;
    }
    int offers = 0, waivers = 0;
    for (const auto& o : w.incomingOffers) offers += o.to == me;
    std::vector<const Player*> fas;
    for (const auto& p : w.st.players) {
        if (p.status == Status::FreeAgent) fas.push_back(&p);
        waivers += p.status == Status::Waivers;
    }
    std::stable_sort(fas.begin(), fas.end(), [&w](const Player* a, const Player* b) { return shown_overall(w, *a) > shown_overall(w, *b); }); // as your scouts see them
    const bool deadlinePassed = w.today > w.year.tradeDeadline;
    v.top = top(s, "Transactions", "trades and free agents first; the cap under them",
                {{"Trade offers", fmt("%d", offers), "waiting on you", offers ? Tone::Warn : Tone::Plain},
                 {"Trade deadline", short_date(w.year.tradeDeadline), deadlinePassed ? "passed: offseason trades only" : fmt("in %d days", w.year.tradeDeadline - w.today), deadlinePassed ? Tone::Muted : Tone::Plain},
                 {"Free agents", fmt("%zu", fas.size()), fmt("%d on waivers", waivers), Tone::Plain},
                 {"Cap room", money(room), "of " + money(cap), room < 0 ? Tone::Bad : Tone::Plain},
                 {"Deals ending", fmt("%d", ending), fmt("after %d", w.year.season), ending ? Tone::Warn : Tone::Plain}});

    for (const auto& o : w.incomingOffers)
        if (o.to == me)
            v.offers.push_back({team_name(w, o.from), fmt("%zu for %zu  ·  answer by %s", o.fromPlayers.size() + o.fromPicks.size(), o.toPlayers.size() + o.toPicks.size(), short_date(o.deadline).c_str())});
    std::vector<std::pair<Money, const Player*>> block;
    for (const Player* p : ros) {
        const auto c = w.contracts.find(p->id);
        if (p->age >= 30 && c != w.contracts.end()) block.push_back({cap_hit(w, c->second, cs), p});
    }
    std::stable_sort(block.begin(), block.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    for (std::size_t i = 0; i < block.size() && i < 2; ++i) v.block.push_back(player_line(w, *block[i].second, money(block[i].first) + fmt("  ·  age %d", block[i].second->age)));
    std::vector<std::pair<int, std::string>> weak;
    for (const auto& g : w.pd.groupOrder) {
        std::vector<const Player*> at;
        for (const Player* p : ros)
            if (p->group == g) at.push_back(p);
        std::stable_sort(at.begin(), at.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
        if (!at.empty()) weak.push_back({at[0]->overall, g});
        if (at.size() >= 2 && at[1]->overall >= 72 && v.ideas.size() < 4) v.ideas.push_back(player_line(w, *at[1], fmt("depth at %s: %s starts", g.c_str(), at[0]->last.c_str())));
    }
    std::stable_sort(weak.begin(), weak.end());
    if (weak.size() > 3) weak.resize(3);
    for (const auto& [rating, g] : weak) {
        const Player* f = nullptr;
        for (const Player* p : fas)
            if (p->group == g) {
                f = p;
                break;
            }
        if (!f) continue;
        const Ask k = s.ask(f->id);
        const bool up = f->overall > rating;
        v.weakSpots.push_back(player_line(w, *f, (up ? fmt("an upgrade on your %d", rating) : fmt("no upgrade on your %d", rating)) + "  ·  asks " + money(k.apy), up ? Tone::Good : Tone::Muted));
    }
    for (std::size_t i = 0; i < fas.size() && i < 20; ++i) v.bestUnsigned.push_back(player_line(w, *fas[i], fmt("age %d", fas[i]->age)));
    const double used = cap > 0 ? 1.0 - static_cast<double>(room) / static_cast<double>(cap) : 0;
    v.cap.used = used;
    v.cap.usedText = fmt("%.0f%% used", used * 100);
    v.cap.room = money(room) + " room";
    v.cap.ending = fmt("%d deals end after %d", ending, w.year.season);
    v.cap.nextRoom = "next year's room: " + money(cap_room(w, me, cs + 1));
    v.cap.endingTone = ending ? Tone::Warn : Tone::Muted;
    v.cap.barTone = used > 0.97 ? Tone::Warn : Tone::Accent;
    return v;
}

// ---------------------------------------------------------------- League

LeagueOverview league_overview(const GameSession& s)
{
    const World& w = s.w();
    const std::string& me = s.team();
    LeagueOverview v;
    const Standings st = s.standings_now();
    const TeamRecord& mine = st.of(me);
    const std::string conf = w.L.team(me).conferenceId;
    std::vector<const TeamRecord*> confRows, all;
    for (const auto& r : st.teams) {
        all.push_back(&r);
        if (w.L.team(r.teamId).conferenceId == conf) confRows.push_back(&r);
    }
    auto better = [](const TeamRecord* a, const TeamRecord* b) {
        if (a->pct() != b->pct()) return a->pct() > b->pct();
        return a->pf - a->pa > b->pf - b->pa;
    };
    std::stable_sort(all.begin(), all.end(), better);
    std::stable_sort(confRows.begin(), confRows.end(), [](const TeamRecord* a, const TeamRecord* b) {
        const int sa = a->seed ? a->seed : 99, sb = b->seed ? b->seed : 99;
        if (sa != sb) return sa < sb;
        return a->pct() > b->pct();
    });
    int week = 0;
    for (std::size_t i = 0; i < w.year.weekGames.size(); ++i)
        if (w.year.weekGames[i] < w.today) week = static_cast<int>(i) + 1;
    std::string power = "-";
    for (std::size_t i = 0; i < all.size(); ++i)
        if (all[i]->teamId == me) power = fmt("%zu", i + 1);
    v.top = top(s, "League", "the race, the numbers, the news and the past",
                {{"Week", fmt("%d", week), fmt("of %zu", w.year.weekGames.size()), Tone::Plain},
                 {"Your seed", mine.seed ? fmt("%d", mine.seed) : "out", mine.seed ? "if it ended today" : "chasing a spot", mine.seed ? Tone::Good : Tone::Warn},
                 {"Division", ordinal(mine.divRank), w.L.division(w.L.team(me).divisionId).name, Tone::Plain},
                 {"Best record", all.empty() ? "-" : all.front()->teamId, all.empty() ? "" : all.front()->record(), Tone::Plain},
                 {"Power rank", power, "by record and margin", Tone::Plain}});
    v.conference = w.L.conference(conf).name;
    int n = 0;
    for (const TeamRecord* r : confRows) {
        if (++n > 11) break;
        v.playoff.push_back({r->teamId, team_name(w, r->teamId), r->record(), r->seed ? fmt("%d", r->seed) : "", n, r->teamId == me, n >= 8, logo_key(w, r->teamId)});
    }
    for (std::size_t i = 0; i < all.size(); ++i)
        v.power.push_back({all[i]->teamId, team_name(w, all[i]->teamId), all[i]->record(), fmt("%+d", all[i]->pf - all[i]->pa), static_cast<int>(i) + 1, all[i]->teamId == me, false, logo_key(w, all[i]->teamId)});
    std::vector<const TeamRecord*> o = all;
    auto ppg = [](const TeamRecord* r) { const int g = r->w + r->l + r->t; return g ? r->pf / static_cast<double>(g) : 0.0; };
    std::stable_sort(o.begin(), o.end(), [&](const TeamRecord* a, const TeamRecord* b) { return ppg(a) > ppg(b); });
    const double topPpg = o.empty() ? 1 : std::max(1.0, ppg(o.front()));
    for (std::size_t i = 0; i < o.size() && i < 4; ++i) v.offences.push_back({o[i]->teamId, fmt("%.1f", ppg(o[i])), ppg(o[i]) / topPpg, o[i]->teamId == me});
    for (std::size_t i = w.news.size(); i > 0 && v.news.size() < 12; --i)
        if (w.news[i - 1].tier == "headline") v.news.push_back({short_date(w.news[i - 1].day), w.news[i - 1].headline});
    for (std::size_t i = w.rumours.size(); i > 0 && v.rumours.size() < 12; --i) v.rumours.push_back({w.rumours[i - 1].word.empty() ? "rumour" : w.rumours[i - 1].word, w.rumours[i - 1].text});
    return v;
}

// ---------------------------------------------------------------- Business (sample)

BusinessOverview business_overview(const GameSession& s)
{
    BusinessOverview v;
    v.top = top(s, "Business", "the owner, the money, the fans and the buildings",
                {{"Owner", "Secure", "steady since camp", Tone::Good},
                 {"Operating result", "+$41.2M", "projected this season", Tone::Good},
                 {"Fan confidence", "64", "out of 100", Tone::Warn},
                 {"Season tickets", "91%", "renewed", Tone::Good},
                 {"Facilities", "B", "training: building", Tone::Plain}});
    v.ownerLine = "Where you stand: secure. What he weighs most: winning.";
    v.goals = {{"Make the playoffs", "in reach", 0.6, Tone::Warn},
               {"Develop the young receivers", "on track", 0.8, Tone::Good},
               {"Stay under the cap next year", "on track", 0.9, Tone::Good},
               {"Sell out every home game", "behind", 0.35, Tone::Bad}};
    v.vision = "A title contender within three seasons.";
    v.finances = {{"Revenue", "$412M", 1.0, Tone::Good}, {"Player pay", "$255M", 0.62, Tone::Accent}, {"Staff", "$38M", 0.09, Tone::Accent},
                  {"Facilities", "$29M", 0.07, Tone::Accent}, {"Operations", "$49M", 0.12, Tone::Accent}};
    v.budget = "Budget: football 70%  ·  business 18%  ·  facilities 12%";
    v.sponsor = {"Harbor Freight Lines", "$18M a year  ·  through 2029", "Bonus if you make the playoffs: $2M"};
    v.fanConfidence = 64;
    v.fans = {"Attendance  96%", "Season tickets  91% renewed", "Brand  regional, growing"};
    v.fansQuote = "\"Finally a team that runs the ball.\" - the fans this week";
    v.facilities = {{"Stadium", "B+", 0.7, Tone::Good}, {"Training", "C", 0.5, Tone::Warn}, {"Amenities", "B-", 0.6, Tone::Warn}};
    v.building = "Building: a new training centre, done June 2028";
    return v;
}

} // namespace fmgmt::ui
