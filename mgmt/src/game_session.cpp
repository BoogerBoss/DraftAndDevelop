// The game session (ui-prototype milestone 3): see game_session.h.

#include "footballmgmt/brand.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/business.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/facilities.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/season_tickets.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/stadium.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/prof.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/offseason_plan.h"
#include "footballmgmt/camp_theme.h"

#include <algorithm>
#include <cstdio>
#include <cctype>
#include <cstring>
#include <fstream>
#include <set>
#include <sstream>
#include <type_traits>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/fa_pool.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/hall_of_fame.h"
#include "footballmgmt/season_review.h"
#include "footballmgmt/legacy.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/contract_bets.h"
#include "footballmgmt/trade3.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/plan_mode.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/injured_list.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/preseason.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/talks.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/seat.h"

namespace fmgmt {

const char* to_string(StopKind k)
{
    switch (k) {
    case StopKind::None: return "None";
    case StopKind::Start: return "New league";
    case StopKind::MondayRecap: return "Monday recap";
    case StopKind::Saturday: return "Saturday";
    case StopKind::GameDay: return "Game day";
    case StopKind::FreeAgency: return "Free agency opens";
    case StopKind::Draft: return "Draft";
    case StopKind::Cutdown: return "Cut-down";
    case StopKind::TradeDeadline: return "Trade deadline";
    case StopKind::Playoffs: return "Playoffs";
    case StopKind::SeasonOver: return "Season over";
    case StopKind::SeasonReview: return "Season in review";
    case StopKind::Expiring: return "Expiring contracts";
    case StopKind::PreseasonPlan: return "Preseason plan";
    case StopKind::DepthChart: return "Depth chart";
    case StopKind::CheckIn: return "Game-day check-in";
    case StopKind::Career: return "Your career";
    case StopKind::JobMarket: return "Job market";
    case StopKind::StaffMove: return "Your staff would act";
    }
    return "?";
}

namespace {

const char* kWeekday[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

std::string day_name(int day)
{
    const std::string d = date_label(day); // "Mar 11 2027"
    return std::string(kWeekday[weekday(day)]) + " " + d.substr(0, d.size() > 5 ? d.size() - 5 : d.size());
}

// The regular-season week whose game day is `day` (1-based), 0 if none.
int week_on(const World& w, int day)
{
    for (std::size_t i = 0; i < w.year.weekGames.size(); ++i)
        if (w.year.weekGames[i] == day) return static_cast<int>(i) + 1;
    return 0;
}

bool has_event(const World& w, int day, const char* id)
{
    for (const YearEvent* e : w.year.on(day))
        if (e->id == id) return true;
    return false;
}


// ---- the save's pieces (save and load)

// Versions (09 7c: saves never break; an old save migrates forward, one step at a time):
//   1  options + journal + check
//   2  group 10 M1: the league timeline and rules by season. Both are rebuilt by the replay (a rule change is a
//      journalled command), so a version-1 save steps up unchanged.
constexpr int kSaveVersion = 2;

} // namespace
// M1 whole-World saves (save.cpp)
bool is_snapshot_save(const std::string& bytes);
Json snapshot_header(const std::string& bytes);
std::string snapshot_write(GameSession& s, const Json& header);
std::unique_ptr<GameSession> snapshot_read(const std::string& bytes, std::string& error, const DataDir& dir);
namespace {

// Steps a save up to kSaveVersion; "" or why not (a save from a newer game).
std::string migrate_save(Json& j)
{
    int v = j.value("version", 0);
    if (v < 1) return "a save without a version";
    if (v > kSaveVersion) return "a save from a newer version (" + std::to_string(v) + ")";
    while (v < kSaveVersion) {
        switch (v) {
        case 1: break; // -> 2: nothing to change (see above)
        default: return "no migration from version " + std::to_string(v);
        }
        j["version"] = ++v;
    }
    return "";
}

Json condition_json(const PickCondition& c)
{
    return {{"kind", c.kind}, {"player", c.playerId}, {"threshold", c.threshold}, {"roundShift", c.roundShift}, {"season", c.season},
            {"resolved", c.resolved}, {"met", c.met}, {"text", c.text}};
}

PickCondition condition_from(const Json& j)
{
    PickCondition c;
    c.kind = j.value("kind", "");
    c.playerId = j.value("player", "");
    c.threshold = j.value("threshold", 0.0);
    c.roundShift = j.value("roundShift", -1);
    c.season = j.value("season", 0);
    c.resolved = j.value("resolved", false);
    c.met = j.value("met", false);
    c.text = j.value("text", "");
    return c;
}

Json proposal_json(const TradeProposal& t)
{
    Json conds = Json::array();
    for (const auto& [pick, c] : t.conditions) conds.push_back({{"pick", pick}, {"condition", condition_json(c)}});
    return {{"op", "propose_trade"}, {"to", t.to}, {"fromPlayers", t.fromPlayers}, {"toPlayers", t.toPlayers}, {"fromPicks", t.fromPicks},
            {"toPicks", t.toPicks}, {"conditions", conds}, {"kind", t.kind}};
}

TradeProposal proposal_from(const Json& j)
{
    TradeProposal t;
    t.to = j.value("to", "");
    t.fromPlayers = j.value("fromPlayers", std::vector<std::string>{});
    t.toPlayers = j.value("toPlayers", std::vector<std::string>{});
    t.fromPicks = j.value("fromPicks", std::vector<std::string>{});
    t.toPicks = j.value("toPicks", std::vector<std::string>{});
    for (const auto& c : j.value("conditions", Json::array())) t.conditions.push_back({c.value("pick", ""), condition_from(c.at("condition"))});
    t.kind = j.value("kind", "player");
    return t;
}

// The sim's stats structs are plain numbers: saved as their bytes, led by their size so a changed struct is caught.
template <class T>
std::string bytes_hex(const T& v)
{
    static_assert(std::is_trivially_copyable_v<T>);
    unsigned char b[sizeof(T)];
    std::memcpy(b, &v, sizeof(T));
    static const char* d = "0123456789abcdef";
    std::string out = std::to_string(sizeof(T)) + ":";
    for (unsigned char c : b) {
        out += d[c >> 4];
        out += d[c & 15];
    }
    return out;
}

template <class T>
bool hex_bytes(const std::string& s, T& v)
{
    static_assert(std::is_trivially_copyable_v<T>);
    const std::string head = std::to_string(sizeof(T)) + ":";
    if (s.size() != head.size() + 2 * sizeof(T) || s.compare(0, head.size(), head) != 0) return false;
    unsigned char b[sizeof(T)];
    auto nib = [](char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; };
    for (std::size_t i = 0; i < sizeof(T); ++i)
        b[i] = static_cast<unsigned char>(nib(s[head.size() + 2 * i]) * 16 + nib(s[head.size() + 2 * i + 1]));
    std::memcpy(&v, b, sizeof(T));
    return true;
}

Json box_json(const SimBoxScore& b)
{
    Json players = Json::array();
    for (const auto& side : b.players) {
        Json lines = Json::array();
        for (const auto& l : side)
            lines.push_back({{"player", l.playerId}, {"slot", l.slot}, {"snaps", l.snaps}, {"carries", l.carries}, {"catches", l.catches},
                             {"style", bytes_hex(l.style)}, {"passAtt", l.passAtt}, {"completions", l.completions}, {"passYards", l.passYards},
                             {"interceptions", l.interceptions}, {"sacks", l.sacks}, {"line", bytes_hex(l.line)}});
        players.push_back(lines);
    }
    Json injuries = Json::array(); // #93: the game's injuries (the week records them after a load too)
    for (const GameInjuryReport& g : b.injuries)
        injuries.push_back({{"team", g.team}, {"player", g.playerId}, {"part", g.part}, {"cls", g.cls}, {"force", g.force}, {"contact", g.contact},
                            {"returned", g.returned}, {"aggravated", g.aggravated}, {"hurtSnaps", g.hurtSnaps}, {"quarter", g.quarter}});
    return {{"op", "played"}, {"gameId", b.gameId}, {"home", b.home}, {"away", b.away}, {"season", b.season}, {"week", b.week},
            {"playoff", b.playoff}, {"fast", b.fast}, {"tieBroken", b.tieBroken}, {"score", b.score}, {"quarters", b.quarters},
            {"stats", Json::array({bytes_hex(b.stats[0]), bytes_hex(b.stats[1])})}, {"players", players}, {"keyPlays", b.keyPlays},
            {"seed", std::to_string(b.seed)}, {"hash", std::to_string(b.hash)}, {"injuries", injuries}};
}

bool box_from(const Json& j, SimBoxScore& b)
{
    b.gameId = j.value("gameId", "");
    b.home = j.value("home", "");
    b.away = j.value("away", "");
    b.season = j.value("season", 0);
    b.week = j.value("week", 0);
    b.playoff = j.value("playoff", false);
    b.fast = j.value("fast", true);
    b.tieBroken = j.value("tieBroken", false);
    b.score = j.at("score").get<std::array<int, 2>>();
    b.quarters = j.at("quarters").get<std::array<std::array<int, 5>, 2>>();
    for (std::size_t k = 0; k < 2; ++k)
        if (!hex_bytes(j.at("stats").at(k).get<std::string>(), b.stats[k])) return false;
    for (std::size_t k = 0; k < 2; ++k) {
        auto& side = b.players[k];
        side.clear();
        for (const auto& l : j.at("players").at(k)) {
            SimPlayerLine p;
            p.playerId = l.value("player", "");
            p.slot = l.value("slot", "");
            p.snaps = l.value("snaps", 0);
            p.carries = l.value("carries", 0);
            p.catches = l.value("catches", 0);
            if (!hex_bytes(l.value("style", std::string()), p.style)) return false;
            p.passAtt = l.value("passAtt", 0);
            p.completions = l.value("completions", 0);
            p.passYards = l.value("passYards", 0);
            p.interceptions = l.value("interceptions", 0);
            p.sacks = l.value("sacks", 0);
            if (l.contains("line") && !hex_bytes(l.at("line").get<std::string>(), p.line)) return false;
            side.push_back(p);
        }
    }
    b.keyPlays = j.value("keyPlays", std::vector<std::string>{});
    b.seed = std::stoull(j.value("seed", std::string("0")));
    b.hash = std::stoull(j.value("hash", std::string("0")));
    b.injuries.clear();
    if (j.contains("injuries"))
        for (const auto& x : j.at("injuries")) {
            GameInjuryReport g;
            g.team = x.value("team", "");
            g.playerId = x.value("player", "");
            g.part = x.value("part", "");
            g.cls = x.value("cls", "");
            g.force = x.value("force", 0.0);
            g.contact = x.value("contact", true);
            g.returned = x.value("returned", false);
            g.aggravated = x.value("aggravated", false);
            g.hurtSnaps = x.value("hurtSnaps", 0);
            g.quarter = x.value("quarter", 1);
            b.injuries.push_back(g);
        }
    return true;
}

} // namespace

GameSession::GameSession(const SessionOptions& opt, const DataDir& dir) : opt_(opt), dir_(dir)
{
    fr_ = std::make_unique<Franchise>(dir_, LeagueGenOptions{opt.config, opt.seed, opt.build, opt.rules, opt.leaguePreset});
    const std::string built = opt.build.is_object() ? opt.build.value("slot", "") : ""; // #23: a built team is yours
    team_ = !opt.team.empty() ? opt.team : !built.empty() ? built : w().L.teams.front().id;
    bool known = false;
    for (const auto& t : w().L.teams) known = known || t.id == team_;
    if (!known) throw DataError("unknown team " + team_);
    w().userTeam = team_; // your club: the league leaves your decisions to you (the owner swap, the sponsor, the ballot, your seat)
    seatTeam_ = team_;
    w().teams.at(team_).depth.owned = true; // your depth chart: kept as you set it (Rob 2026-12-07)
    w().teams.at(team_).activesOwned = true; // your game-day 48 (Rob 2026-12-08)
    wire();
    logCursor_ = w().log.size();
    timelineCursor_ = w().timeline.size();
    floorSeason_ = w().year.season;
    for (const Player* p : w().on_team(team_, Status::Roster))
        if (w().injured(*p)) hurt_.insert(p->id);
    stop_ = {StopKind::Start, w().today, false, day_name(w().today) + ": your league begins (" + w().L.team(team_).fullName + ")"};
}

void GameSession::wire()
{
    engine_.fast = opt_.fast;
    engine_.threads = opt_.threads;
    if (opt_.simGames) engine_.install(w());
    w().tradeGate = [this](World& world, const TradeProposal& t) { return gate(world, t); };
    w().threeTeamGate = [this](World& world, const ThreeTeamDeal& d) { return gate3(world, d); };
    w().planHook = [this](World&, int week) { apply_plan(week); };
    w().faOfferHold = [this](const World&, const std::string& team, const std::string& id) { return team == team_ && in_seat() && (fa_held(id) || (!delegated_.count("free_agency") && !(oneTime_.count("free_agency") && oneTime_.at("free_agency") == w().today))); }; // Rob 2026-12-12: your staff bid for you only when free agency is delegated (or that day's one-time fix, M8)
    w().coverGate = [this](World&, const CoverMove& m) { return cover_gate(m); };
    // M3 (Rob 2026-12-12): every roster move yours unless you hand the area to your staff
    w().rosterHold = [this](const World&, const std::string& team, const std::string& area) {
        return team == team_ && in_seat() && !delegated_.count("roster_" + area) && !delegated_.count(area) && !oneTime_.count(area); // "cover": roster_cover (delegate_cover); a one-time fix lets it through
    };
    w().staffAsk = [this](const World&, const std::string& team, const std::string& area, const std::string& line, const std::string& fix) {
        if (team == team_ && in_seat()) staff_ask(area, line, fix);
    };
    w().staffFixed = [this](const World&, const std::string& team, const std::string& area) {
        return team == team_ && in_seat() && oneTime_.count(area) && oneTime_.at(area) == w().today;
    };
    w().disciplineGate = [this](World&, const DisciplineCase& c) { return discipline_gate(c); };
}

GameSession::GameSession(const SessionOptions& opt, const DataDir& dir, LoadTag) : opt_(opt), dir_(dir)
{
    fr_ = std::make_unique<Franchise>(dir_, Franchise::Empty{});
}

GameSession::~GameSession()
{
    if (fr_) {
        SimEngine::uninstall(w());
        w().tradeGate = nullptr;
        w().threeTeamGate = nullptr;
        w().planHook = nullptr;
        w().faOfferHold = nullptr;
        w().rosterHold = nullptr;
        w().staffAsk = nullptr;
        w().staffFixed = nullptr;
        w().coverGate = nullptr;
        w().disciplineGate = nullptr;
    }
}

// ---------------------------------------------------------------- stops

Stop GameSession::stop_on(int day, bool lookahead) const
{
    const World& W = w();
    // Hard stops first (major events)
    // (the next league year's dates aren't resolved until it begins: its first day is free agency's opening)
    if (day == W.year.nextStart || has_event(W, day, "league_year")) return {StopKind::FreeAgency, day, true, day_name(day) + ": free agency opens (major event)"};
    if (const Stop g = depth_gate(day); g.kind != StopKind::None) return g;
    if (const Stop a = actives_gate(day); a.kind != StopKind::None) return a;
    // your career (Rob 2026-12-09): the morning after an owner's interview, an offer or an approach came to you (each
    // has a deadline; they come in during a day, which Continue stops after)
    {
        std::string what;
        for (const auto& i : W.youInterviews)
            if (!i.done && i.day == day - 1) what = "an interview with " + W.L.team(i.team).fullName + " (answer by " + date_label(i.deadline) + ")";
        for (const auto& o : W.seatOffers)
            if (o.state == "open" && o.day == day - 1) what = "a job offer from " + W.L.team(o.team).fullName + " (answer by " + date_label(o.deadline) + ")";
        for (const auto& a : W.youApproaches)
            if (a.answer.empty() && a.day == day - 1) what = W.L.team(a.team).fullName + " ask to talk to you (answer by " + date_label(a.deadline) + ")";
        if (!what.empty()) return {StopKind::Career, day, false, day_name(day) + ": " + what};
    }
    if (has_event(W, day, "offseason_phase1") && preseason_plan_open(W))
        return {StopKind::PreseasonPlan, day, true, day_name(day) + ": the Preseason plan (joint practices and preseason games)"};
    if (has_event(W, day, "expiring_contracts")) return {StopKind::Expiring, day, true, day_name(day) + ": expiring contracts (major event)"};
    if (has_event(W, day, "draft")) return {StopKind::Draft, day, true, day_name(day) + ": the draft, round 1 (major event)"};
    if (has_event(W, day, "draft_day2")) return {StopKind::Draft, day, true, day_name(day) + ": the draft, rounds 2-3 (major event)"};
    if (has_event(W, day, "draft_day3")) return {StopKind::Draft, day, true, day_name(day) + ": the draft, the last rounds (major event)"};
    if (has_event(W, day, "cutdown")) return {StopKind::Cutdown, day, true, day_name(day) + ": cut-down to 53 (major event)"};
    if (day == W.year.tradeDeadline) return {StopKind::TradeDeadline, day, true, day_name(day) + ": trade deadline (major event)"};
    if (!W.year.playoffRounds.empty() && day == W.year.playoffRounds.front()) return {StopKind::Playoffs, day, true, day_name(day) + ": the playoffs (major event)"};
    // the staff pop-up (Rob 2026-12-12): after the major events (their stop shows the day's pop-ups too)
    if (const Stop m = staff_stop(day); m.kind != StopKind::None) return m;
    if (!W.year.playoffRounds.empty() && day == W.year.playoffRounds.front() + 1) return {StopKind::SeasonOver, day, false, day_name(day) + ": season review"};
    // #124: the morning after the review is built (the day after the awards)
    if (has_event(W, day - 1, "season_review")) return {StopKind::SeasonReview, day, false, day_name(day) + ": the season in review"};
    // #99 / #16: out of work, an interview to answer or an offer waiting stops the clock
    if (out_of_work()) {
        for (const auto& iv : W.youInterviews)
            if (!iv.done && iv.day <= day && day <= iv.deadline)
                return {StopKind::JobMarket, day, false, day_name(day) + ": an interview with the " + W.L.team(iv.team).fullName + " (answer by " + date_label(iv.deadline) + ")"};
        for (const auto& o : W.seatOffers)
            if (o.state == "open" && o.day <= day && day <= o.deadline)
                return {StopKind::JobMarket, day, false, day_name(day) + ": the " + W.L.team(o.team).fullName + " offer you the job (reply by " + date_label(o.deadline) + ")"};
    }
    // Free agency: each day your offers are out (players decide at the end of every day)
    // (day 1 is always a stop: the market after opening day's hours)
    if (const int fd = day - W.year.start; fd == 1)
        return {StopKind::FreeAgency, day, false, day_name(day) + ": free agency day 1 (the market after opening day)"};
    if (const int fd = day - W.year.start; fd >= 1 && fd <= W.faData.value("activeDays", 40))
        for (const auto& [id, b] : faBids_)
            if (!b.done && b.season == cap_season(W) && fa_my_offer(id))
                return {StopKind::FreeAgency, day, false, day_name(day) + ": free agency day " + std::to_string(fd) + " (your offers are out)"};
    // Game day: your games
    if (const int wk = week_on(W, day)) {
        for (const auto& g : W.season.schedule.games)
            if (g.week == wk && (g.home == team_ || g.away == team_)) {
                const bool home = g.home == team_;
                return {StopKind::GameDay, day, false, day_name(day) + ": game day " + (home ? "vs " : "at ") + W.L.team(home ? g.away : g.home).fullName};
            }
    }
    // Monday recap: the day after any game week (a bye opens on the league's scores)
    if (week_on(W, day - 1)) return {StopKind::MondayRecap, day, false, day_name(day) + ": week " + std::to_string(week_on(W, day - 1)) + " recap"};
    // Saturday before your game, when a decision waits
    if (const int wk = week_on(W, day + 1)) {
        bool plays = false;
        for (const auto& g : W.season.schedule.games) plays = plays || (g.week == wk && (g.home == team_ || g.away == team_));
        (void)lookahead; // both read the decisions open now (a lookahead can't know tomorrow's)
        if (plays && open_decisions() > 0) return {StopKind::Saturday, day, false, day_name(day) + ": the day before the game (decisions waiting)"};
    }
    return {};
}

Stop GameSession::next_stop() const
{
    for (int d = w().today + 1; d <= w().year.nextStart; ++d) {
        const Stop s = stop_on(d, true);
        if (s.kind != StopKind::None) return s;
    }
    return {};
}

std::string GameSession::next_stop_line() const
{
    const Stop s = next_stop();
    if (s.kind == StopKind::None) return "Next stop: none";
    const int days = s.day - w().today;
    return "Next stop: " + s.label + " · " + std::to_string(days) + (days == 1 ? " day" : " days");
}

std::vector<std::string> GameSession::next_stop_detail() const
{
    std::vector<std::string> out;
    const World& W = w();
    const Stop s = next_stop();
    if (s.kind == StopKind::None) return out;
    int games = 0, ours = 0;
    for (int d = W.today; d < s.day; ++d)
        if (const int wk = week_on(W, d))
            for (const auto& g : W.season.schedule.games)
                if (g.week == wk) { ++games; ours += g.home == team_ || g.away == team_; }
    char buf[200];
    std::snprintf(buf, sizeof buf, "%d days to sim (%s to %s)", s.day - W.today, date_label(W.today).c_str(), date_label(s.day).c_str());
    out.push_back(buf);
    if (games) out.push_back(std::to_string(games) + " league games" + (ours ? " (" + std::to_string(ours) + " of yours)" : "") + (opt_.simGames ? ", played by the sim" : ""));
    std::vector<std::string> events;
    for (int d = W.today; d < s.day; ++d)
        for (const YearEvent* e : W.year.on(d)) events.push_back(e->name);
    if (!events.empty()) {
        std::string line = "League events: ";
        for (std::size_t i = 0; i < events.size() && i < 6; ++i) line += (i ? ", " : "") + events[i];
        if (events.size() > 6) line += " +" + std::to_string(events.size() - 6);
        out.push_back(line);
    }
    out.push_back("Your staff act on the way only in the areas you've handed them; anything else they'd do stops here first and asks you");
    out.push_back("Next stop: " + s.label);
    return out;
}

std::string GameSession::choose_team(const std::string& teamId)
{
    journal({{"op", "choose_team"}, {"team", teamId}});
    if (stop_.kind != StopKind::Start) return "your team is chosen when the league begins";
    bool known = false;
    for (const auto& t : w().L.teams) known = known || t.id == teamId;
    if (!known) return "unknown team " + teamId;
    if (w().teams.count(team_)) w().teams.at(team_).depth.owned = false; // the club you didn't take: its head coach's chart
    if (w().teams.count(team_)) w().teams.at(team_).activesOwned = false;
    team_ = teamId;
    w().userTeam = teamId;
    seatTeam_ = teamId;
    w().teams.at(team_).depth.owned = true; // your chart from today: kept as it stands, holes and all (Rob 2026-12-07)
    w().teams.at(team_).activesOwned = true;
    holesSeen_ = 0;
    hurt_.clear();
    for (const Player* p : w().on_team(team_, Status::Roster))
        if (w().injured(*p)) hurt_.insert(p->id);
    stop_.label = day_name(w().today) + ": your league begins (" + w().L.team(team_).fullName + ")";
    return "";
}

// ---------------------------------------------------------------- #99 the "just hired" start and the job market

std::string GameSession::start_just_hired(const std::string& name)
{
    journal({{"op", "start_just_hired"}, {"name", name}});
    if (stop_.kind != StopKind::Start) return "a just-hired start begins when the league does";
    World& W = w();
    fmgmt::start_just_hired(W, name);
    // the AI plays the league year to Black Monday; the save opens on its day's news (the firings, the openings)
    const int bm = just_hired_black_monday(W);
    if (bm < 0) return "no season to start from";
    const int from = W.today;
    while (W.today <= bm) {
        staff_runs();
        fr_->advance_day();
        after_day();
        new_year_if_due();
        for (auto& o : offers_)
            if (o.open) resolve_offer(o, o.staffAccept, "staff (before you were hired)");
        for (auto& t : todos_)
            if (t.open) { t.open = false; t.outcome = "handled by the club's staff (before you were hired)"; }
    }
    int openings = 0;
    for (const auto& t : fmgmt::job_openings(W)) openings += !t.empty();
    stop_ = {StopKind::JobMarket, W.today, true, day_name(W.today) + ": the day after Black Monday: you're out of work and " + std::to_string(openings) + " clubs are looking"};
    last_sim = {std::to_string(W.today - from) + " days: the league's season, played without you"};
    return "";
}

OJson GameSession::hall_of_fame() const { return hall_of_fame_json(w()); }

OJson GameSession::legacy(const std::string& id) const { return legacy_json(w(), id); }

OJson GameSession::season_review(int season, const std::string& team) const { return season_review_view(w(), season, team.empty() ? team_ : team); }

std::vector<int> GameSession::season_reviews() const { return season_review_seasons(w()); }

Stop GameSession::advance()
{
    const Stop s = run_days(-1);
    journal({{"op", "advance"}, {"end", w().today}});
    return s;
}

Stop GameSession::run_days(int endDay)
{
    stop_request = false;
    last_sim.clear();
    const int from = w().today;
    const std::size_t staffBefore = staffLog_.size();
    const int gamesBefore = engine_.gamesPlayed;
    const std::size_t resultsBefore = w().season.results.size();
    Stop s;
    if (endDay < 0 && after_check_in()) { // held this morning, cleared since: today's game-day stop, the game not yet played
        last_sim.push_back(stop_.label);
        return stop_;
    }
    for (int guard = 0; guard < 800; ++guard) {
        prepare_game_day(); // your game day's morning (the doctor's report) before anything holds or plays (replays too)
        if (endDay >= 0 && w().today >= endDay) break; // a replay of a Continue that was stopped there
        if (cancelled()) break;                         // a load called off
        if (endDay < 0) {
            if (const Stop g = depth_gate(w().today); g.kind != StopKind::None) { s = g; break; } // held until the holes are filled or delegated
            if (const Stop a = actives_gate(w().today); a.kind != StopKind::None) { s = a; break; } // held until your 48 are set
        }
        { // the staff pop-up: today's moves asked first; a wall left to you holds (a replay runs the same check, never holds)
            const Stop m = staff_check(true);
            if (endDay < 0 && m.kind != StopKind::None) { s = m; break; }
        }
        staff_runs();
        fr_->advance_day();
        after_day();
        new_year_if_due();
        s = stop_on(w().today, false);
        if (endDay >= 0) {
            if (w().today >= endDay) break;
            continue;
        }
        if (s.kind != StopKind::None) break;
        if (stop_request.exchange(false)) {
            s = {StopKind::None, w().today, false, day_name(w().today) + ": stopped"};
            break;
        }
    }
    if (s.kind == StopKind::None) s = {StopKind::None, w().today, false, day_name(w().today) + ": stopped"};
    prepare_game_day(); // stopped on your game day: the check-in's report is in
    staff_check(false); // the day's pop-ups are up at the stop
    stop_ = s;
    last_sim.push_back(std::to_string(w().today - from) + " days: " + date_label(from) + " to " + date_label(w().today));
    if (opt_.simGames && engine_.gamesPlayed > gamesBefore) last_sim.push_back(std::to_string(engine_.gamesPlayed - gamesBefore) + " games played by the sim");
    else if (w().season.results.size() > resultsBefore) last_sim.push_back(std::to_string(w().season.results.size() - resultsBefore) + " games (placeholder results)");
    if (staffLog_.size() > staffBefore) last_sim.push_back(std::to_string(staffLog_.size() - staffBefore) + " moves by your staff (see the staff log)");
    return s;
}

Stop GameSession::fast_forward(int day, bool staffDecide)
{
    if (staffDecide) return fast_forward_staff(day);
    // To a day (Go to game day, Sim the game, Watch): past the ordinary stops, but never past a decision. The game-day
    // holds (your chart's holes, your 48) and the staff pop-up (Rob 2026-12-12) stop it as they stop Continue; open
    // to-dos stay yours (an offer or a cover call nobody answers lapses on its own day, as on Continue).
    const int from = w().today;
    stop_request = false;
    last_sim.clear();
    const int target = day;
    const bool replay = replaying_ && replayEnd_ >= 0;
    if (replay) day = std::min(day, replayEnd_); // a replay of one that stopped early
    Stop s;
    while (w().today < day && !cancelled()) {
        prepare_game_day();
        if (!replay) {
            if (const Stop g = depth_gate(w().today); g.kind != StopKind::None) { s = g; break; }
            if (const Stop a = actives_gate(w().today); a.kind != StopKind::None) { s = a; break; }
        }
        {
            const Stop m = staff_check(true);
            if (!replay && m.kind != StopKind::None) { s = m; break; }
        }
        if (!replay && stop_request.exchange(false)) break;
        staff_runs();
        fr_->advance_day();
        after_day();
        new_year_if_due();
        if (!replay && w().today < day) {
            if (const Stop m = staff_stop(w().today); m.kind != StopKind::None) { s = stop_on(w().today, false); break; } // a pop-up: stop (the day's own stop shows it)
        }
    }
    if (s.kind == StopKind::None) s = stop_on(w().today, false);
    if (s.kind == StopKind::None) s = {StopKind::None, w().today, false, day_name(w().today)};
    prepare_game_day();
    staff_check(false);
    stop_ = s;
    last_sim.push_back(std::to_string(w().today - from) + " days: " + date_label(from) + " to " + date_label(w().today) +
                       (w().today < target ? " (stopped: " + s.label + ")" : ""));
    journal({{"op", "fast_forward"}, {"day", target}, {"end", w().today}, {"staff", false}});
    return s;
}

Stop GameSession::fast_forward_staff(int day)
{
    // Every decision goes to the staff on the way (tests, soaks, tools): offers and to-dos as the staff would answer,
    // each staff pop-up their fix, no hold
    auto staff_all = [this] {
        if (actives_due()) { // the staff's 48 for your game, their elevations made (the accept isn't journalled: this run is)
            prepare_game_day();
            const bool replaying = replaying_;
            replaying_ = true;
            confirm_actives();
            replaying_ = replaying;
        }
        for (auto& o : offers_)
            if (o.open) resolve_offer(o, o.staffAccept, "staff (fast-forward)");
        for (auto& t : todos_)
            if (t.open && t.kind == "staff_move") staff_fix(t, "staff (fast-forward)");
        for (auto& t : todos_)
            if (t.open && t.kind != "trade_offer") { t.open = false; t.outcome = "handled by staff (fast-forward)"; }
    };
    staff_all();
    const int from = w().today;
    stop_request = false;
    const int target = day;
    if (replaying_ && replayEnd_ >= 0) day = std::min(day, replayEnd_);
    while (w().today < day && !cancelled() && (replaying_ || !stop_request.exchange(false))) {
        prof::mark("session:staff_check"); staff_check(true);
        prof::mark("session:staff_all"); staff_all();
        if (w().today >= day) break;
        prof::mark("session:staff_runs"); staff_runs();
        fr_->advance_day();
        prof::mark("session:after_day"); after_day();
        prof::mark("session:new_year_if_due"); new_year_if_due();
        prof::mark("session:staff_all"); staff_all();
        prof::mark("session:loop");
    }
    Stop s = stop_on(w().today, false);
    if (s.kind == StopKind::None) s = {StopKind::None, w().today, false, day_name(w().today)};
    prepare_game_day();
    stop_ = s;
    last_sim = {std::to_string(w().today - from) + " days fast-forwarded: staff made every decision"};
    journal({{"op", "fast_forward"}, {"day", target}, {"end", w().today}});
    return s;
}

// ---------------------------------------------------------------- the day's bookkeeping

void GameSession::new_year_if_due()
{
    // The day loop begins a league year as its first day starts; the session begins it as soon as that day is
    // today, so the stop there (free agency's opening) already shows the new year's dates and schedule.
    if (w().today >= w().year.nextStart) begin_league_year(w(), w().year.season + 1);
}

void GameSession::note(const std::string& text)
{
    if (!previewing_) staffLog_.push_back({w().today, text});
}

void GameSession::add_todo(TodoItem item)
{
    if (previewing_) return; // a staff pop-up's preview (on a copy) says nothing to you
    item.id = nextTodo_++;
    item.created = w().today;
    if (delegated_.count(item.kind) && item.kind != "trade_offer") { // a delegated offer closes when the staff answer it (after_day)
        item.open = false;
        item.outcome = "delegated: " + item.recommendation;
    }
    todos_.push_back(item);
}

void GameSession::after_day()
{
    follow_seat(); // fired, or hired elsewhere: the session follows your seat
    World& W = w();
    const int today = W.today; // the day just played has moved on: `today` is the next day
    fa_check_bids();
    // the week under way keeps the practice it opened with (Rob 2026-12-13): a later standing plan is for later weeks
    if (in_seat())
        for (int wk = 1; wk <= static_cast<int>(W.year.weekGames.size()); ++wk)
            if (practice_week_locked(W, wk) && W.year.weekGames[static_cast<std::size_t>(wk - 1)] >= today) {
                TeamFile& tf = W.teams.at(team_);
                if (!tf.practiceWeeks.count(wk)) {
                    bool game = false;
                    for (const auto& g : W.season.schedule.games) game = game || (g.week == wk && (g.home == team_ || g.away == team_));
                    tf.practiceWeeks[wk] = !game ? "bye" : tf.practicePlan.empty() ? "staff" : tf.practicePlan;
                }
                break;
            }
    // Your staff's moves (transactions logged for your team)
    for (; logCursor_ < W.log.size(); ++logCursor_) {
        const Transaction& t = W.log[logCursor_];
        // the staff's decisions only (roster, contract and depth moves; not what happened to the players)
        static const std::set<std::string> decisions = {"waive", "claim", "trade", "trade_acquire", "tender", "tag", "untag", "tag_extension", "restructure",
                                                        "room_extension", "core_extension", "extension", "front_load", "promote", "poach", "protect", "futures",
                                                        "elevate", "activate", "position_change", "fifth_year_option", "offer_sheet", "offer_sheet_matched",
                                                        "offer_sheet_not_matched", "verbal_agreement", "udfa", "cut", "draft"};
        auto starts = [&](const char* p) { return t.kind.rfind(p, 0) == 0; };
        // #83: the commissioner's rulings on your players are to-dos
        if (t.teamId == team_ && t.kind == "league_ruling") {
            const Player* p = W.player(t.playerId);
            TodoItem td;
            td.kind = "league_ruling";
            td.playerId = t.playerId;
            td.text = "League ruling: " + (p ? p->position + " " + p->name() : t.playerId) + ", " + t.detail;
            td.recommendation = "rulings are final (no appeals): plan the depth chart around any suspension";
            add_todo(td);
        }
        // M8: one of your players asks for a trade (or demands one): an FYI, closed if he takes it back
        if (t.teamId == team_ && (t.kind == "trade_request" || t.kind == "trade_demand")) {
            const Player* p = W.player(t.playerId);
            TodoItem td;
            td.kind = "trade_request";
            td.playerId = t.playerId;
            td.text = (p ? p->position + " " + p->name() : t.playerId) + (t.kind == "trade_demand" ? " demands a trade" : " asks to be traded") + (t.detail.empty() ? "" : " (" + t.detail + ")");
            td.recommendation = "talk to him (Team: Locker room), or shop him (Transactions: Trades)";
            add_todo(td);
        }
        if (t.teamId == team_ && t.kind == "trade_request_withdrawn")
            for (auto& o : todos_)
                if (o.open && o.kind == "trade_request" && o.playerId == t.playerId) { o.open = false; o.outcome = "he took it back"; }
        // #128: the offseason plan step (a decision until phase 1), the phase-1 check-in and the results at camp
        if (t.teamId == team_ && (t.kind == "offseason_plans" || t.kind == "plan_checkin" || t.kind == "plan_results")) {
            TodoItem td;
            td.kind = t.kind == "offseason_plans" ? "offseason_plans" : "offseason_plan_report";
            td.text = t.line.empty() ? t.detail : t.line;
            if (t.kind == "offseason_plans") {
                td.decision = true;
                td.recommendation = "your coaches' suggestions stand (each with its reason): apply one plan to a group or change any player, or hand them all to the staff";
                if (delegated_.count("offseason_plans")) fmgmt::apply_offseason_plan(W, team_, "", "staff", 0, false);
            } else if (t.kind == "plan_checkin") {
                td.recommendation = "a man behind can get a word (offseason_plan_talk) or a smaller goal";
                for (auto& o : todos_)
                    if (o.open && o.kind == "offseason_plans") { o.open = false; o.outcome = "phase 1: the plans run with your coaches"; }
            } else td.recommendation = "each plan's result is on his page; a badly missed cut can report out of shape";
            add_todo(td);
        }
        // #127: the head coach's camp theme suggestion (a decision until camp opens); the end-of-camp line
        if (t.teamId == team_ && (t.kind == "camp_theme_suggest" || t.kind == "camp_theme_report")) {
            TodoItem td;
            td.kind = t.kind == "camp_theme_suggest" ? "camp_theme" : "camp_theme_report";
            td.text = t.line.empty() ? t.detail : t.line;
            if (t.kind == "camp_theme_suggest") {
                td.decision = true;
                td.recommendation = "his suggestion stands unless you pick another theme (set_camp_theme) before camp opens; name up to 6 position battles";
            } else {
                td.recommendation = "the theme's buffs run in weeks 1-4; each battle's winner is on the camp screen";
                for (auto& o : todos_)
                    if (o.open && o.kind == "camp_theme") { o.open = false; o.outcome = "camp opened: the theme was named"; }
            }
            add_todo(td);
        }
        if (t.teamId == team_ && t.kind == "camp_theme")
            for (auto& o : todos_)
                if (o.open && o.kind == "camp_theme") { o.open = false; o.outcome = t.line.empty() ? t.detail : t.line; }
        if (t.teamId != team_ || !(decisions.count(t.kind) || starts("reserve_") || starts("sign") || starts("release") || starts("draft"))) continue;
        if (yours(logCursor_) || t.decider == "you") continue; // M3: your own move, not the staff's
        std::string line = t.line;
        if (line.empty()) {
            const Player* p = t.playerId.empty() ? nullptr : W.player(t.playerId);
            line = t.kind + (p ? " " + p->position + " " + p->name() : "") + (t.detail.empty() ? "" : " (" + t.detail + ")");
        }
        staffLog_.push_back({t.day, line});
    }
    // M3: your own roster moves - reminders where the staff no longer act for you
    if (!team_.empty() && in_seat()) {
        if (today == W.year.day_of("udfa") && !delegated_.count("roster_udfa")) { // the scramble runs today
            TodoItem t;
            t.kind = "udfa_bids";
            t.decision = true;
            t.text = "Undrafted scramble today: " + std::to_string(W.userUdfaBids.size()) + " bid" + (W.userUdfaBids.size() == 1 ? "" : "s") + " in (Transactions: Undrafted)";
            t.recommendation = "bid on the prospects you want, or hand undrafted signings to your staff";
            add_todo(t);
        }
        if (today == W.year.day_of("waivers_ps") + 1 && !delegated_.count("roster_practice_squad")) { // the squads have formed
            const int size = W.rules.roster.practiceSquadSize + W.rules.roster.practiceSquadInternationalSlot;
            const int have = static_cast<int>(W.on_team(team_, Status::PracticeSquad).size());
            if (have < size) {
                TodoItem t;
                t.kind = "practice_squad";
                t.text = "Practice squad: " + std::to_string(size - have) + " of " + std::to_string(size) + " spots open (Transactions: Practice squad)";
                t.recommendation = "sign players cut from the 53, or hand the practice squad to your staff";
                add_todo(t);
            }
        }
    }
    // M4: your practice and your staff seats
    if (!team_.empty() && in_seat()) {
        if (today == W.year.day_of("camp") && W.teams.at(team_).practicePlan.empty()) {
            TodoItem t;
            t.kind = "practice_plan";
            t.text = "Each week's practice waits on you: set your standing week (Home: Practice), or take the staff's plan each week";
            t.recommendation = "hand practice to your staff";
            add_todo(t);
        }
        const auto seats = open_seats();
        bool listed = false;
        for (const auto& t : todos_) listed = listed || (t.open && t.kind == "staff_seat");
        if (!seats.empty() && !listed && !delegated_.count("roster_hiring")) {
            TodoItem t;
            t.kind = "staff_seat";
            t.decision = true;
            t.text = std::to_string(seats.size()) + " open seat" + (seats.size() == 1 ? "" : "s") + " on your staff (" + seats.front() + (seats.size() > 1 ? ", ..." : "") + "): hire (Staff: Hiring)";
            t.recommendation = "hand hiring to your staff";
            add_todo(t);
        }
        if (seats.empty())
            for (auto& t : todos_)
                if (t.open && t.kind == "staff_seat") {
                    t.open = false;
                    t.outcome = "filled";
                }
    }
    // Rob 2026-12-07: holes in your chart (a player who left): a to-do when they grow; closed once filled; delegated,
    // the head coach takes the chart
    if (!team_.empty() && W.teams.count(team_) && W.teams.at(team_).depth.owned) {
        if (delegated_.count("depth_holes")) depth_delegate(W, team_, true);
        else {
            const auto holes = fmgmt::depth_holes(W, team_);
            const int n = static_cast<int>(holes.size());
            if (n > holesSeen_) {
                TodoItem t;
                t.kind = "depth_holes";
                t.decision = true;
                t.text = "Depth chart: " + std::to_string(n) + " empty starting spot" + (n == 1 ? "" : "s") + " (first: " + holes.front().first + "/" + holes.front().second + ")";
                t.recommendation = "the head coach covers them on game day (the chart stays yours); or hand him the chart, or fill them yourself";
                add_todo(t);
            }
            if (n == 0)
                for (auto& t : todos_)
                    if (t.kind == "depth_holes" && t.open) { t.open = false; t.outcome = "filled"; }
            holesSeen_ = n;
        }
    }
    // #17: the league's cap and TV news (FYI); in December, your staff's read of next season's cap
    for (; timelineCursor_ < W.timeline.size(); ++timelineCursor_) {
        const LeagueEvent& e = W.timeline[timelineCursor_];
        static const std::set<std::string> fyi = {"cap_projection", "cap_day", "tv_talks", "tv_deal", "commissioner", "commissioner_retires", "commissioner_vote",
                                                  "committee_proposals", "committee_vote", "committee_override", "state_of_league", "international_game",
                                                  "international_refused", "identity_unveiled", "stadium_announced", "stadium_opened",
                                                  "relocation_vote", "relocated", "season_review"};
        if (!fyi.count(e.kind)) continue;
        // #104: your owner's stadium letter and its opening are yours only (others are news); the owners' votes on a move
        // and every move reach everyone
        if ((e.kind == "stadium_announced" || e.kind == "stadium_opened") && e.data.value("team", "") != team_) continue;
        // #18: international games only when your club plays one
        if ((e.kind == "international_game") && e.data.value("home", "") != team_ && e.data.value("away", "") != team_) continue;
        if (e.kind == "international_refused" && e.data.value("team", "") != team_) continue;
        if (e.kind == "identity_unveiled" && e.data.value("team", "") != team_) continue; // #23: yours only (others are news)
        TodoItem t;
        t.kind = "league";
        t.text = e.text;
        if (e.kind == "committee_proposals") {
            t.kind = "committee_ballot";
            t.text = "Committee proposals published (" + std::to_string(e.data.value("proposals", Json::array()).size()) + "): vote at the annual meeting. " + e.text;
            t.recommendation = "a Yes / No on each (committee_cast); if you don't vote, your staff vote for the club; 3/4 of the clubs pass a change, in force the season after";
        } else if (e.kind == "committee_vote") {
            t.kind = "committee_result";
            t.recommendation = "overriding a result (committee_override) switches the save to Commissioner mode for good";
        } else if (e.kind == "season_review") {
            t.kind = "season_review"; // #124
            t.recommendation = "League > Season review: the tabs, your team first; the team picker reads any club's season";
        } else if (e.kind == "international_game")
            t.recommendation = "a home game abroad: no home edge, the league's fee covers the gate, international fans grow; refusing needs a reason (once in 4 seasons)";
        if (e.kind == "cap_projection" && W.capEco.ready) {
            const CapRange r = staff_cap_range(W, team_, e.data.value("forSeason", W.year.season + 1));
            char buf[96];
            std::snprintf(buf, sizeof buf, " (your staff: $%.1fM-$%.1fM)", static_cast<double>(r.lo) / 1e6, static_cast<double>(r.hi) / 1e6);
            if (r.lo != r.hi) t.text += buf;
        }
        add_todo(t);
    }
    // #17: the cash floor - a to-do at each new league year in a block's last two seasons when behind its pace
    if (W.capEco.ready && floorSeason_ != W.year.season && W.teams.count(team_)) {
        floorSeason_ = W.year.season;
        const FloorTracker f = floor_tracker(W, team_);
        if (f.last - W.year.season <= 1 && f.word != "On track") {
            char buf[256];
            std::snprintf(buf, sizeof buf, "Cash floor %d-%d: %s. $%.1fM paid and $%.1fM due this season of the $%.1fM floor; $%.1fM a season still needed after this one",
                          f.first, f.last, f.word.c_str(), static_cast<double>(f.cashSoFar) / 1e6, static_cast<double>(f.dueThisSeason) / 1e6,
                          static_cast<double>(f.floor) / 1e6, static_cast<double>(f.yearlyNeed) / 1e6);
            TodoItem t;
            t.kind = "cap_floor";
            t.text = buf;
            t.recommendation = "spend inside the block: front-load deals or pay bonuses (a missed floor is paid by the owner and costs your standing with him)";
            add_todo(t);
        }
    }
    // New injuries on your roster (FYI)
    std::set<std::string> now;
    for (const Player* p : W.on_team(team_, Status::Roster))
        if (W.injured(*p)) now.insert(p->id);
    for (const Player* p : W.on_team(team_, Status::Reserve))
        if (W.files.at(p->id).injuryGames > 0) now.insert(p->id);
    for (const auto& id : now)
        if (!hurt_.count(id) && !out_of_work()) { // #99: no FYIs about a club that isn't yours
            const Player* p = W.player(id);
            const PlayerFile& f = W.files.at(id);
            char buf[256];
            std::snprintf(buf, sizeof buf, "%s %s hurt (%s): expected out %.0f-%.0f games", p->position.c_str(), p->name().c_str(),
                          f.injuryPart.empty() ? "injury" : f.injuryPart.c_str(), f.injuryLo, f.injuryHi);
            TodoItem t;
            t.kind = "injury";
            t.text = buf;
            t.recommendation = "the staff adjust the depth chart";
            t.playerId = id;
            add_todo(t);
        }
    hurt_ = now;
    // #111: the season-end scouting review waits for you (a decision with your director's advice)
    if (const ScoutReview* rev = open_scout_review(W, team_)) {
        bool listed = false;
        for (const auto& t : todos_) listed = listed || (t.kind == "scout_review" && t.created >= rev->day);
        if (!listed) {
            int changes = 0;
            for (const auto& a : rev->advice) changes += a.advice != "keep";
            TodoItem t;
            t.kind = "scout_review";
            t.decision = true;
            t.text = "The season's scouting review: your scouts' records side by side";
            t.recommendation = rev->advice.empty() ? "no director: the table alone (nothing changes)"
                                                   : "your director's advice (" + std::to_string(changes) + " change" + (changes == 1 ? "" : "s") + ")";
            add_todo(t);
            if (delegated_.count("scout_review")) accept_scout_review(W, team_);
        }
    }
    for (auto& t : todos_) // an injury FYI closes when he's back
        if (t.open && t.kind == "injury" && !now.count(t.playerId)) { t.open = false; t.outcome = "back from injury"; }
    // The staff pop-up (Rob 2026-12-12): nothing your staff decide unless you hand it to them. An offer nobody answered
    // lapses (declined); a cover call nobody answered lapses (nothing done); a discipline card holds game day
    // (staff_check) until it's decided.
    for (auto& o : offers_)
        if (o.open && delegated_.count("trade_offer")) resolve_offer(o, o.staffAccept, "staff (delegated)");
        else if (o.open && today - o.day >= opt_.offerDays) resolve_offer(o, false, "nobody (no answer in " + std::to_string(opt_.offerDays) + " days: the offer lapsed)");
    for (auto& t : todos_)
        if (t.open && (t.kind == "cover_ir" || t.kind == "cover_sign")) {
            if (delegated_.count("roster_cover")) cover_apply(t, "", "staff (delegated)");
            else if (today > t.expires) {
                t.open = false;
                t.outcome = "lapsed: no answer by game day, nothing done";
            }
        }
    for (auto it = oneTime_.begin(); it != oneTime_.end();) // a one-time fix covers its day only
        if (it->second < today) it = oneTime_.erase(it);
        else ++it;
    for (auto& t : todos_) // a staff pop-up for a move the engine would make: left to you after its week
        if (t.open && t.kind == "staff_move" && t.key.rfind("ask:", 0) == 0 && today > t.expires) {
            t.open = false;
            t.outcome = "left to you (no answer in a week)";
        }
    // #101: alerts about the people and teams you follow (public news only), as FYIs linked to his page
    follow_scan(W);
    for (; followCursor_ < W.follow.alerts.size(); ++followCursor_) {
        const FollowAlert& a = W.follow.alerts[followCursor_];
        TodoItem t;
        t.kind = "follow";
        t.text = a.text;
        t.recommendation = a.shortlist ? "on your shortlists (the follow setting)" : "you follow " + (a.playerId.empty() ? std::string("this club") : std::string("him"));
        t.playerId = a.playerId.empty() ? a.subject : a.playerId;
        add_todo(t);
    }
    // Old FYIs close themselves after a week
    for (auto& t : todos_)
        if (t.open && !t.decision && today - t.created > 7) { t.open = false; t.outcome = "expired"; }
}

// A three-team deal with your team in it is yours to make; the prototype has no three-team screen yet, so one the AI
// puts together is noted as a staff idea and not made.
bool GameSession::gate3(World& W, const ThreeTeamDeal& d)
{
    if (previewing_) return false; // no trades in a pop-up's preview
    if (userTrade_ || !in_seat()) return true; // out of work: the club's interim makes its deals
    if (std::find(d.teams.begin(), d.teams.end(), team_) == d.teams.end()) return true;
    std::string with;
    for (const auto& x : d.teams)
        if (x != team_) with += (with.empty() ? "" : " and ") + W.L.team(x).fullName;
    note("Staff idea (not made, trades are yours): a three-team trade with " + with);
    return false;
}

bool GameSession::gate(World& W, const TradeProposal& t)
{
    if (previewing_) return false; // no trades in a pop-up's preview
    if (userTrade_ || !in_seat()) return true; // out of work: the club's interim makes its deals
    if (t.to != team_ && t.from != team_) return true;
    if (t.from == team_) {
        // The AI working for your team: trades are yours, so the staff only suggest it
        std::string what;
        for (const auto& id : t.toPlayers)
            if (const Player* p = W.player(id)) what += (what.empty() ? "" : ", ") + p->position + " " + p->name();
        note("Staff idea (not made, trades are yours): ask " + W.L.team(t.to).fullName + " about " + (what.empty() ? "a deal" : what));
        return false;
    }
    // An offer to you: hold it on your to-do list
    for (const auto& o : offers_)
        if (o.open && o.proposal.from == t.from && o.proposal.fromPlayers == t.fromPlayers && o.proposal.toPlayers == t.toPlayers) return false;
    TradeOffer o;
    o.id = nextOffer_++;
    o.proposal = t;
    o.day = W.today;
    const TradeValuation v = evaluate_trade(W, team_, t);
    o.staffAccept = v.accept;
    o.staffWhy = v.why;
    o.status = "open";
    auto names = [&](const std::vector<std::string>& ids, const std::vector<std::string>& picks) {
        std::string s;
        for (const auto& id : ids)
            if (const Player* p = W.player(id)) s += (s.empty() ? "" : ", ") + p->position + " " + p->name() + " (" + std::to_string(p->overall) + ")";
        for (const auto& pk : picks) s += (s.empty() ? "" : ", ") + std::string("pick ") + pk;
        return s.empty() ? std::string("nothing") : s;
    };
    TodoItem item;
    item.kind = "trade_offer";
    item.decision = true;
    item.offerId = o.id;
    item.text = W.L.team(t.from).fullName + " offer " + names(t.fromPlayers, t.fromPicks) + " for your " + names(t.toPlayers, t.toPicks);
    item.recommendation = std::string(v.accept ? "accept" : "reject") + (v.why.empty() ? "" : " (" + v.why + ")");
    item.expires = W.today + opt_.offerDays;
    offers_.push_back(o);
    add_todo(item);
    return false; // never executed inside another trade's call: the staff answer delegated offers at the end of the day

}

std::string GameSession::resolve_offer(TradeOffer& o, bool accept, const std::string& who)
{
    if (!o.open) return "that offer is closed";
    if (who.rfind("staff", 0) == 0 && accept) {
        // The staff decide on today's values (the offer may be days old): both sides must still stand by it
        const TradeValuation ours = evaluate_trade(w(), team_, o.proposal), theirs = evaluate_trade(w(), o.proposal.from, o.proposal);
        accept = ours.accept && theirs.reason != "star_floor" && theirs.reason != "body_count";
    }
    o.open = false;
    std::string result;
    if (accept) {
        userTrade_ = true;
        result = execute_trade(w(), o.proposal);
        userTrade_ = false;
        o.status = result.empty() ? "accepted by " + who : "fell through: " + result;
    } else o.status = "rejected by " + who;
    for (auto& t : todos_)
        if (t.offerId == o.id && t.open) { t.open = false; t.outcome = o.status; }
    note("Trade offer from " + w().L.team(o.proposal.from).fullName + ": " + o.status);
    return result;
}

// ---------------------------------------------------------------- reads

int GameSession::open_decisions() const
{
    int n = 0;
    for (const auto& t : todos_) n += t.open && t.decision;
    return n;
}

int GameSession::open_todos() const
{
    int n = 0;
    for (const auto& t : todos_) n += t.open;
    return n;
}

const GameResult* GameSession::last_game() const
{
    const GameResult* last = nullptr;
    for (const auto& r : w().season.results)
        if (r.home == team_ || r.away == team_) last = &r;
    return last;
}

GameSession::NextGame GameSession::next_game() const
{
    const World& W = w();
    for (const auto& g : W.season.schedule.games) {
        if (g.home != team_ && g.away != team_) continue;
        if (g.week < 1 || g.week > static_cast<int>(W.year.weekGames.size())) continue;
        const int day = W.year.weekGames[static_cast<std::size_t>(g.week - 1)];
        if (day < W.today) continue;
        bool played = false;
        for (const auto& r : W.season.results) played = played || r.gameId == g.id;
        if (played) continue;
        NextGame ng{g.week, day, g.home == team_ ? g.away : g.home, g.home == team_, schedule_released(W), g.slot};
        ng.gameId = g.id;
        if (const GameLine* l = game_line(W, g.id)) { // #126
            ng.line = line_text(W, *l);
            ng.lineOpen = line_open_text(W, *l);
        }
        return ng;
    }
    return {};
}

Standings GameSession::standings_now() const
{
    return compute_standings(w().L, w().season.results, w().tiebreakers, w().seed ^ Rng::hash("coin/" + std::to_string(w().year.season)));
}

// ---------------------------------------------------------------- commands

std::string GameSession::set_depth(const std::string& package, const std::string& slot, const std::string& playerId)
{
    journal({{"op", "set_depth"}, {"package", package}, {"slot", slot}, {"player", playerId}});
    if (w().teams.at(team_).depth.owned) return depth_place(w(), team_, package, slot, 0, playerId);
    const std::string err = set_depth_override(w(), team_, package, slot, playerId);
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::clear_depth(const std::string& package, const std::string& slot)
{
    journal({{"op", "clear_depth"}, {"package", package}, {"slot", slot}});
    if (w().teams.at(team_).depth.owned) return depth_blank(w(), team_, package, slot, 0);
    const std::string err = clear_depth_override(w(), team_, package, slot);
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::move_depth(const std::string& package, const std::string& slot, int from, int to)
{
    // Management keeps one override per slot (the starter); moving someone to the top makes him the starter.
    const auto& chart = w().teams.at(team_).depth.chart;
    auto p = chart.find(package);
    if (p == chart.end()) return "no package " + package;
    auto s = p->second.find(slot);
    if (s == p->second.end()) return "no slot " + slot;
    if (from < 0 || from >= static_cast<int>(s->second.size())) return "no player at that place";
    if (w().teams.at(team_).depth.owned) {
        const std::string id = s->second[static_cast<std::size_t>(from)];
        if (id.empty()) return "no player at that place";
        return set_depth_at(package, slot, to, id);
    }
    if (to != 0) return "only the starter can be set (move a player to the top)";
    const std::string id = s->second[static_cast<std::size_t>(from)]; // a copy: set_depth rebuilds the chart
    return set_depth(package, slot, id);
}

std::string GameSession::set_depth_at(const std::string& package, const std::string& slot, int rank, const std::string& playerId)
{
    journal({{"op", "set_depth_at"}, {"package", package}, {"slot", slot}, {"rank", rank}, {"player", playerId}});
    if (!w().teams.at(team_).depth.owned) return "the head coach keeps your chart: take it back first";
    return depth_place(w(), team_, package, slot, rank, playerId);
}

std::string GameSession::blank_depth(const std::string& package, const std::string& slot, int rank)
{
    journal({{"op", "blank_depth"}, {"package", package}, {"slot", slot}, {"rank", rank}});
    if (!w().teams.at(team_).depth.owned) return "the head coach keeps your chart: take it back first";
    return depth_blank(w(), team_, package, slot, rank);
}

std::string GameSession::delegate_depth(bool toHeadCoach)
{
    journal({{"op", "delegate_depth"}, {"toHeadCoach", toHeadCoach}});
    if (!toHeadCoach) delegated_.erase("depth_holes");
    depth_delegate(w(), team_, toHeadCoach);
    holesSeen_ = 0;
    after_check_in();
    return "";
}

std::vector<std::pair<std::string, std::string>> GameSession::depth_holes() const
{
    if (team_.empty() || !w().teams.count(team_) || !w().teams.at(team_).depth.owned) return {};
    return fmgmt::depth_holes(w(), team_);
}

Stop GameSession::depth_gate(int day) const
{
    if (!in_seat()) return {}; // out of work: no club, no holds
    const World& W = w();
    // every game day of yours (Rob 2026-12-08; was the first preseason game only): preseason, regular season, playoffs
    std::string what;
    if (W.preseasonSeason == W.year.season)
        for (const auto& g : W.preseason)
            if (g.day == day && (g.home == team_ || g.away == team_)) what = "preseason game " + std::to_string(g.week);
    if (const int wk = week_on(W, day))
        for (const auto& g : W.season.schedule.games)
            if (g.week == wk && (g.home == team_ || g.away == team_)) what = "week " + std::to_string(wk);
    if (!W.year.playoffRounds.empty() && day == W.year.playoffRounds.front() && !W.season.complete)
        for (const auto& t : W.season.standings.teams)
            if (t.teamId == team_ && t.seed > 0) what = "the playoffs";
    if (what.empty()) return {};
    if (oneTime_.count("depth")) return {}; // the head coach covers them for today's game (depth_cover_once)
    const auto holes = depth_holes();
    if (holes.empty()) return {};
    std::string where;
    for (std::size_t i = 0; i < holes.size() && i < 4; ++i) where += (i ? ", " : "") + holes[i].first + "/" + holes[i].second;
    if (holes.size() > 4) where += " and " + std::to_string(holes.size() - 4) + " more";
    return {StopKind::DepthChart, day, true,
            day_name(day) + ": " + what + " - your depth chart has " + std::to_string(holes.size()) +
                " empty starting spot" + (holes.size() == 1 ? "" : "s") + " (" + where + "): fill them, have the head coach cover them this game, or hand him the chart"};
}

std::string GameSession::depth_cover_once()
{
    journal({{"op", "depth_cover_once"}});
    oneTime_["depth"] = w().today;
    for (auto& t : todos_)
        if (t.open && t.kind == "depth_holes") {
            t.open = false;
            t.outcome = "the head coach covers them this game (the chart stays yours)";
        }
    after_check_in();
    return "";
}

// ---------------------------------------------------------------- your game-day 48 (Rob 2026-12-08)

bool GameSession::your_game_today() const
{
    const World& W = w();
    const int wk = game_week_today(W);
    if (wk == 0 || team_.empty()) return false;
    for (const auto& g : W.season.schedule.games)
        if (g.week == wk && (g.home == team_ || g.away == team_)) return true;
    return false;
}

bool GameSession::actives_due() const
{
    if (team_.empty() || !w().teams.count(team_)) return false;
    const TeamFile& tf = w().teams.at(team_);
    return tf.activesOwned && your_game_today() && tf.activesDay != w().today;
}

Stop GameSession::actives_gate(int day) const
{
    if (!in_seat()) return {};
    const World& W = w();
    if (team_.empty() || !W.teams.count(team_) || !W.teams.at(team_).activesOwned || W.teams.at(team_).activesDay == day) return {};
    const int wk = week_on(W, day);
    if (!wk) return {};
    for (const auto& g : W.season.schedule.games)
        if (g.week == wk && (g.home == team_ || g.away == team_)) {
            const bool home = g.home == team_;
            return {StopKind::CheckIn, day, true,
                    day_name(day) + ": game-day check-in " + (home ? "vs " : "at ") + W.L.team(home ? g.away : g.home).fullName +
                        " - the doctor's report is in: set your 48 (or take the staff's)"};
        }
    return {};
}

void GameSession::prepare_game_day()
{
    if (!in_seat() || !w().teams.count(team_)) return;
    World& W = w();
    TeamFile& tf = W.teams.at(team_);
    // the chart's holes hold game day: their to-do is up (the staff pop-up's three answers: the head coach covers them
    // this game, hand him the chart, or fill them yourself)
    if (depth_gate(W.today).kind != StopKind::None) {
        bool listed = false;
        for (const auto& t : todos_) listed = listed || (t.kind == "depth_holes" && t.open);
        if (!listed) {
            const auto holes = depth_holes();
            TodoItem t;
            t.kind = "depth_holes";
            t.decision = true;
            t.text = "Depth chart: " + std::to_string(holes.size()) + " empty starting spot" + (holes.size() == 1 ? "" : "s") + " on game day (first: " + holes.front().first + "/" + holes.front().second + ")";
            t.recommendation = "the head coach covers them for this game (the chart stays yours)";
            t.wall = true;
            t.expires = W.today;
            add_todo(t);
        }
    }
    if (delegated_.count("actives")) tf.activesOwned = false;
    if (!tf.activesOwned || !your_game_today()) return;
    game_day_morning(W); // once a day: every team's practice week, the doctor's report and the staff's elevations
    if (tf.activesDay == W.today) return;
    for (const auto& t : todos_)
        if (t.kind == "actives" && t.open && t.created == W.today) return;
    TodoItem t;
    t.kind = "actives";
    t.decision = true;
    t.text = "Game-day check-in: the doctor's report is in. Set your 48 for today's game";
    t.recommendation = "the staff's 48 (" + std::to_string(actives_proposal().size()) + " players, their elevations included)";
    t.expires = W.today + 1;
    add_todo(t);
}

std::vector<std::string> GameSession::actives_proposal() const
{
    if (team_.empty() || !w().teams.count(team_)) return {};
    const World& W = w();
    const int wk = game_week_today(W);
    // your 48 owned: the staff's elevations aren't made for you (the staff pop-up, Rob 2026-12-12); their 48 lists
    // them, and setting it makes them
    if (W.teams.at(team_).activesOwned && wk && W.morningDay == W.today && W.policy.elevateWhenShort) {
        if (proposalDay_ != W.today || proposalLog_ != W.log.size()) {
            World c = plan_copy(W);
            cover_game_day(c, team_, wk, true);
            proposal_ = staff_game_day_actives(c, team_).actives;
            plan_copy_done(c);
            proposalDay_ = W.today;
            proposalLog_ = W.log.size();
        }
        return proposal_;
    }
    return staff_game_day_actives(W, team_).actives;
}

std::string GameSession::set_actives(const std::vector<std::string>& idsIn)
{
    journal({{"op", "set_actives"}, {"ids", idsIn}});
    World& W = w();
    if (!your_game_today() || W.morningDay != W.today) return "your 48 are set at the game-day check-in, on the morning of your game";
    TeamFile& tf = W.teams.at(team_);
    std::vector<std::string> ids;
    std::set<std::string> seen;
    for (const auto& id : idsIn)
        if (seen.insert(id).second) ids.push_back(id);
    // the doctor's report this week: Out is out
    const InjuryReportWeek* rep = nullptr;
    if (!tf.injuryReports.empty() && tf.injuryReports.back().season == W.year.season && tf.injuryReports.back().week == game_week_today(W)) rep = &tf.injuryReports.back();
    int ol = 0;
    std::vector<std::string> lift, drop;
    for (const auto& id : ids) {
        const Player* p = W.player(id);
        if (!p || p->teamId != team_ || (p->status != Status::Roster && p->status != Status::PracticeSquad)) return id + " isn't on your 53 or practice squad";
        if (W.injured(*p)) {
            std::string desig = "Out";
            if (rep)
                for (const auto& l : rep->lines)
                    if (l.playerId == id) desig = l.designation;
            if (desig == "Out") return p->name() + " is out";
        }
        ol += p->group == "OL";
        if (p->status == Status::PracticeSquad && !W.files.at(id).elevated) lift.push_back(id);
    }
    for (const Player* p : W.on_team(team_, Status::PracticeSquad))
        if (W.files.at(p->id).elevated && !seen.count(p->id)) drop.push_back(p->id);
    const int limit = ol >= 8 ? W.rules.roster.gameDayActives : W.rules.roster.gameDayActivesWithoutEightOffensiveLinemen;
    if (static_cast<int>(ids.size()) > limit)
        return std::to_string(ids.size()) + " is too many: " + std::to_string(limit) + (ol >= 8 ? "" : " without 8 offensive linemen");
    if (tf.elevatedThisGame - static_cast<int>(drop.size()) + static_cast<int>(lift.size()) > W.rules.roster.elevationsPerGame)
        return "up to " + std::to_string(W.rules.roster.elevationsPerGame) + " practice-squad players a game";
    for (const auto& id : lift)
        if (W.files.at(id).elevations >= W.rules.roster.elevationsPerPlayerPerSeason) return W.player(id)->name() + " has used his elevations this season";
    for (const auto& id : drop) unelevate_player(W, team_, id);
    for (const auto& id : lift)
        if (const std::string e = elevate_player(W, team_, id); !e.empty()) return e;
    tf.actives = ids;
    tf.activesDay = W.today;
    for (auto& t : todos_)
        if (t.kind == "actives" && t.open) { t.open = false; t.outcome = "set: " + std::to_string(ids.size()) + " active"; }
    after_check_in();
    return "";
}

// A game-day hold cleared (the chart's holes filled or handed over, your 48 set or handed over): today's stop is the
// next hold, else game day again (play the game). Returns true when today's hold is gone.
bool GameSession::after_check_in()
{
    if ((stop_.kind != StopKind::CheckIn && stop_.kind != StopKind::DepthChart) || stop_.day != w().today) return false;
    if (const Stop s = stop_on(w().today, false); s.kind != StopKind::None) stop_ = s;
    return stop_.kind != StopKind::CheckIn && stop_.kind != StopKind::DepthChart;
}

std::string GameSession::confirm_actives()
{
    return set_actives(actives_proposal());
}

std::string GameSession::delegate_actives(bool toHeadCoach)
{
    journal({{"op", "delegate_actives"}, {"toHeadCoach", toHeadCoach}});
    TeamFile& tf = w().teams.at(team_);
    tf.activesOwned = !toHeadCoach;
    if (toHeadCoach) {
        tf.activesDay = -1;
        tf.actives.clear();
        for (auto& t : todos_)
            if (t.kind == "actives" && t.open) { t.open = false; t.outcome = "the head coach sets the 48"; }
        w().log_tx(team_, "actives_delegated", "", "the head coach sets the game-day 48");
        after_check_in();
    } else {
        delegated_.erase("actives");
        w().log_tx(team_, "actives_taken_back", "", "you set the game-day 48");
        prepare_game_day();
    }
    return "";
}

// ---------------------------------------------------------------- roster cover: your calls (Rob 2026-12-09)

bool GameSession::cover_gate(const CoverMove& m)
{
    if (previewing_) return false;
    if (m.team != team_ || !in_seat() || delegated_.count("roster_cover")) return false; // an AI club's, or yours handed to the staff
    World& W = w();
    const Player* p = W.player(m.playerId);
    if (!p) return false;
    const std::string key = m.kind == "ir" ? "ir:" + m.playerId + ":" + std::to_string(W.files.at(m.playerId).injuryDay) : "sign:" + m.group;
    if (m.kind == "ir" && coverKept_.count(key)) return true; // you kept him on the 53 for this injury
    for (const auto& t : todos_)
        if (t.open && t.key == key) return true; // already waiting for you
    TodoItem t;
    t.kind = m.kind == "ir" ? "cover_ir" : "cover_sign";
    t.decision = true;
    t.key = key;
    // the staff act on game day if you haven't (an open decision stops Continue the day before: you always see it)
    t.expires = W.today + opt_.offerDays;
    for (int d : W.year.weekGames)
        if (d > W.today) { t.expires = std::max(t.expires, d); break; }
    char buf[400];
    if (m.kind == "ir") {
        const IrAdvice a = ir_advice(W, team_, m.playerId);
        std::snprintf(buf, sizeof buf, "IR or keep: %s %s is out %.0f-%.0f games. %s", p->position.c_str(), p->name().c_str(), a.lo, a.hi, a.cost.c_str());
        t.text = buf;
        t.recommendation = "IR (his spot goes to a healthy player)";
        t.playerId = m.playerId;
        t.options = {"ir", "keep"};
    } else {
        t.options = m.options;
        if (std::find(t.options.begin(), t.options.end(), m.playerId) == t.options.end()) t.options.insert(t.options.begin(), m.playerId);
        std::string list;
        for (const auto& id : t.options) {
            const Player* o = W.player(id);
            if (!o) continue;
            std::snprintf(buf, sizeof buf, "%s%s %s (%s, %d overall)", list.empty() ? "" : "; ", o->position.c_str(), o->name().c_str(),
                          o->status == Status::PracticeSquad ? "your practice squad" : "free agent", static_cast<int>(seen_overall(W, team_, *o) + 0.5)); // your staff's read, not the truth
            list += buf;
        }
        const Player* room = cover_room_candidate(W, team_, m.group);
        t.text = "Short at " + m.group + " (" + std::to_string(W.teams.at(team_).coverStreak[m.group]) + " games covered by elevations): bring one in for the season. " +
                 list + (room ? ". To make room: " + room->position + " " + room->name() : "");
        t.recommendation = p->name() + (p->status == Status::PracticeSquad ? " (promote)" : " (sign)");
        t.playerId = m.playerId;
    }
    add_todo(t);
    return true;
}

std::string GameSession::cover_apply(TodoItem& t, const std::string& choiceIn, const std::string& who)
{
    if (!t.open) return "already closed";
    World& W = w();
    std::string choice = choiceIn.empty() ? (t.kind == "cover_ir" ? "ir" : t.playerId) : choiceIn;
    std::string e, outcome;
    if (t.kind == "cover_ir") {
        if (choice == "keep") {
            coverKept_.insert(t.key);
            outcome = "kept on the 53";
        } else if (choice == "ir") {
            e = place_on_ir_now(W, team_, t.playerId);
            outcome = e.empty() ? "placed on IR" : "not placed: " + e;
        } else return "answer ir or keep";
    } else {
        if (choice == "none") outcome = "no move";
        else {
            if (std::find(t.options.begin(), t.options.end(), choice) == t.options.end()) return "not one of the choices";
            const std::string group = t.key.substr(5);
            const Player* p = W.player(choice);
            const bool promote = p && p->status == Status::PracticeSquad;
            e = cover_sign(W, team_, group, choice);
            outcome = e.empty() ? std::string(promote ? "promoted " : "signed ") + (p ? p->name() : choice) : "not done: " + e;
        }
    }
    t.open = false;
    t.outcome = who + ": " + outcome;
    if (e.empty() && outcome != "no move") note(who + ": " + outcome);
    return e;
}

std::string GameSession::cover_answer(int todoId, const std::string& choice)
{
    journal({{"op", "cover_answer"}, {"id", todoId}, {"choice", choice}});
    for (auto& t : todos_)
        if (t.id == todoId) {
            if (t.kind != "cover_ir" && t.kind != "cover_sign") return "not a roster cover call";
            return cover_apply(t, choice, "you");
        }
    return "no such item";
}

std::string GameSession::delegate_free_agency(bool toStaff)
{
    journal({{"op", "delegate_free_agency"}, {"toStaff", toStaff}});
    if (toStaff) delegated_.insert("free_agency");
    else delegated_.erase("free_agency"); // their open offers stay out until you withdraw them
    return "";
}

// ---------------------------------------------------------------- M3: your roster moves

std::string GameSession::delegate_roster(const std::string& area, bool toStaff)
{
    static const std::set<std::string> areas = {"contracts", "tags", "waivers", "practice_squad", "udfa", "cutdown", "hiring",
                                                // the staff pop-up's areas (Rob 2026-12-12)
                                                "hurt", "injured_list", "offer_sheets", "futures", "tryouts", "positions", "expiring", "tenders",
                                                "captains", "mentoring", "meetings", "code", "training", "duties", "practice", "camp_theme",
                                                "camp_programme", "offseason_plans", "scouting", "preseason", "talks", "committee", "owner_talk",
                                                "sponsor", "business", "community", "agent_bundles", "staff_requests"};
    if (!areas.count(area)) return "no such area: " + area;
    journal({{"op", "delegate_roster"}, {"area", area}, {"toStaff", toStaff}});
    if (toStaff) delegated_.insert("roster_" + area);
    else delegated_.erase("roster_" + area);
    return "";
}

std::string GameSession::claim_waiver(const std::string& playerId, bool claim)
{
    journal({{"op", "claim_waiver"}, {"player", playerId}, {"claim", claim}});
    const Player* p = w().player(playerId);
    if (!p || p->status != Status::Waivers) return "he isn't on waivers";
    if (w().files.at(playerId).waivedBy == team_) return "you waived him";
    if (claim) w().waiverInterest[playerId].insert(team_);
    else if (auto it = w().waiverInterest.find(playerId); it != w().waiverInterest.end()) it->second.erase(team_);
    return "";
}

// ---- M4: practice, the camp programme, hiring and duties

std::string GameSession::set_practice(const std::string& preset)
{
    journal({{"op", "set_practice"}, {"preset", preset}});
    const Json& PR = w().practiceData.at("presets");
    if (!preset.empty() && (!PR.contains(preset) || preset.rfind("camp_", 0) == 0)) return "unknown week " + preset;
    w().teams.at(team_).practicePlan = preset;
    return "";
}

std::string GameSession::set_practice_week(int week, const std::string& preset)
{
    journal({{"op", "set_practice_week"}, {"week", week}, {"preset", preset}});
    if (practice_week_locked(w(), week)) return "week " + std::to_string(week) + "'s practice is under way: it's locked";
    TeamFile& tf = w().teams.at(team_);
    if (preset.empty()) {
        tf.practiceWeeks.erase(week);
        return "";
    }
    const Json& PR = w().practiceData.at("presets");
    if (!PR.contains(preset) || preset.rfind("camp_", 0) == 0) return "unknown week " + preset;
    PracticeWeek p = practice_preset(w(), preset);
    if (!tf.practiceRepPlan.empty() && preset != "bye") p.repPlan = tf.practiceRepPlan;
    const std::string err = check_practice_plan(w(), team_, p, week);
    if (!err.empty()) return err;
    tf.practiceWeeks[week] = preset;
    return "";
}

std::string GameSession::set_rep_plan(const std::string& repPlan)
{
    journal({{"op", "set_rep_plan"}, {"plan", repPlan}});
    if (!repPlan.empty() && !w().practiceData.at("repPlans").contains(repPlan)) return "unknown rep plan " + repPlan;
    w().teams.at(team_).practiceRepPlan = repPlan;
    return "";
}

std::string GameSession::set_camp_programme(const std::string& programme)
{
    journal({{"op", "set_camp_programme"}, {"programme", programme}});
    if (!w().practiceData.at("camp").at("programmes").contains(programme)) return "unknown programme " + programme;
    TeamFile& tf = w().teams.at(team_);
    tf.campProgramme = programme;
    tf.campProgrammeSet = true;
    return "";
}

std::vector<std::string> GameSession::open_seats() const
{
    std::vector<std::string> out; // a seat a man is leaving (the carousel's open seats): one entry a seat
    for (const auto& s : w().st.staff)
        if (s.teamId == team_ && s.leaving) out.push_back(s.role);
    return out;
}

std::vector<const Staff*> GameSession::hire_candidates(const std::string& role) const
{
    const World& W = w();
    std::vector<const Staff*> out;
    const bool offseason = regular_season_over(W);
    for (const auto& s : W.st.staff) {
        if (s.retiring || !s.pendingTeam.empty() || s.teamId == team_) continue;
        if (!s.roleFit.count(role) && s.role != role) continue;
        if (s.teamId.empty() || (offseason && is_promotion(W, s.role, role))) out.push_back(&s);
    }
    std::stable_sort(out.begin(), out.end(), [&](const Staff* a, const Staff* b) { return market_rating(W, *a, role) > market_rating(W, *b, role); });
    if (out.size() > 30) out.resize(30);
    return out;
}

std::string GameSession::hire(const std::string& staffId, const std::string& role)
{
    journal({{"op", "hire"}, {"staff", staffId}, {"role", role}});
    const Staff* c = find_staff(w(), staffId);
    if (!c) return "unknown staff " + staffId;
    if (c->teamId == team_) return "he's already on your staff";
    const auto [lo, hi] = contract_years(w(), role);
    (void)hi;
    const long long ask = market_value(w(), *c, role);
    if (const std::string b = budget_check_staff(w(), team_, static_cast<double>(ask) / 1e6); !b.empty()) return b; // M5: the Staff budget
    const std::string err = hire_staff(w(), team_, staffId, role, ask, lo);
    if (err.empty()) duties_ai_layout(w(), team_); // the duties you haven't set follow the new staff
    return err;
}

std::string GameSession::fire(const std::string& staffId)
{
    journal({{"op", "fire"}, {"staff", staffId}});
    const Staff* s = find_staff(w(), staffId);
    if (!s || s->teamId != team_) return "not on your staff";
    if (s->role == "General manager") return "the owner decides the general manager's seat";
    return fire_staff(w(), team_, staffId, "fired by you");
}

std::string GameSession::set_duty(const std::string& duty, const std::vector<std::string>& staffIds)
{
    journal({{"op", "set_duty"}, {"duty", duty}, {"staff", staffIds}});
    if (staffIds.empty()) {
        clear_user_duty(w(), team_, duty);
        duties_ai_layout(w(), team_);
        return "";
    }
    return user_set_duty(w(), team_, duty, staffIds);
}

// ---- M5: the room and the owner

std::string GameSession::talk_to(const std::string& playerId, const std::string& approach, std::string* reply)
{
    journal({{"op", "talk_to"}, {"player", playerId}, {"approach", approach}});
    const Player* p = w().player(playerId);
    if (!p || p->teamId != team_) return "not your player";
    const std::string out = talk(w(), team_, playerId, approach, "you", reply);
    return out.empty() ? "no such approach" : out;
}

std::string GameSession::meeting(const std::string& tone, const std::string& why)
{
    journal({{"op", "meeting"}, {"tone", tone}, {"why", why}});
    const auto [well, badly] = team_meeting(w(), team_, tone, why.empty() ? "you called it" : why);
    if (well == 0 && badly == 0) return "no such tone";
    return std::to_string(well) + " took it well, " + std::to_string(badly) + " badly";
}

std::string GameSession::promise(const std::string& playerId, const PromiseSpec& spec)
{
    journal({{"op", "promise"}, {"player", playerId}, {"commitment", spec.commitment}, {"param", spec.param}, {"share", spec.share}, {"measure", spec.measure},
             {"target", spec.target}, {"window", spec.windowGames}, {"due", spec.dueSeason}});
    return make_promise(w(), team_, playerId, spec);
}

std::string GameSession::mentor(const std::string& menteeId, const std::string& mentorId)
{
    journal({{"op", "mentor"}, {"mentee", menteeId}, {"mentor", mentorId}});
    return set_mentor(w(), team_, menteeId, mentorId);
}

std::string GameSession::name_captains(const std::vector<std::string>& ids)
{
    journal({{"op", "name_captains"}, {"ids", ids}});
    return fmgmt::name_captains(w(), team_, ids);
}

std::string GameSession::owner_ok(const std::string& playerId, double guaranteedM, int years)
{
    journal({{"op", "owner_ok"}, {"player", playerId}, {"guaranteed", guaranteedM}, {"years", years}});
    return owner_deal_ok(w(), team_, playerId, guaranteedM, years);
}

std::string GameSession::reserve(const std::string& playerId, const std::string& list, bool designate)
{
    journal({{"op", "reserve"}, {"player", playerId}, {"list", list}, {"designate", designate}});
    const Player* p = w().player(playerId);
    if (!p || p->teamId != team_) return "not your player";
    const Reserve r = list == "pup" ? Reserve::PUP : list == "nfi" ? Reserve::NFI : Reserve::IR;
    const std::string err = place_on_reserve(w(), team_, playerId, r, designate);
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::ps_sign(const std::string& playerId)
{
    journal({{"op", "ps_sign"}, {"player", playerId}});
    return sign_to_practice_squad(w(), team_, playerId);
}

std::string GameSession::ps_promote(const std::string& playerId)
{
    journal({{"op", "ps_promote"}, {"player", playerId}});
    const std::string err = promote_from_practice_squad(w(), team_, playerId);
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::ps_protect(const std::string& playerId, int weeks)
{
    journal({{"op", "ps_protect"}, {"player", playerId}, {"weeks", weeks}});
    return weeks <= 0 ? unprotect_player(w(), team_, playerId) : protect_player(w(), team_, playerId, weeks);
}

std::string GameSession::udfa_bid(const std::string& playerId, Money bonus)
{
    journal({{"op", "udfa_bid"}, {"player", playerId}, {"bonus", bonus}});
    const Player* p = w().player(playerId);
    if (!p || p->status != Status::DraftProspect || p->classYear > w().year.season) return "he isn't an undrafted prospect of this class";
    if (bonus <= 0) { w().userUdfaBids.erase(playerId); return ""; }
    w().userUdfaBids[playerId] = bonus;
    return "";
}

std::string GameSession::udfa_sign(const std::string& playerId)
{
    journal({{"op", "udfa_sign"}, {"player", playerId}});
    const Player* p = w().player(playerId);
    if (!p || p->status != Status::FreeAgent || p->yearsPro > 0 || p->classYear != w().year.season) return "he isn't an undrafted free agent of this class";
    w().pendingContract = udfa_contract(w(), *p, team_, cap_season(w()));
    return sign_player(w(), team_, playerId, Status::Roster, "udfa");
}

std::string GameSession::fifth_year_option(const std::string& playerId, bool exercise)
{
    journal({{"op", "fifth_year_option"}, {"player", playerId}, {"exercise", exercise}});
    auto it = w().contracts.find(playerId);
    if (it == w().contracts.end() || it->second.teamId != team_) return "not your player";
    if (!it->second.fifthYearOption || it->second.optionDecided) return "no fifth-year option to decide";
    return exercise_fifth_year_option(w(), team_, playerId, exercise);
}

std::string GameSession::team_option(const std::string& playerId, bool exercise)
{
    journal({{"op", "team_option"}, {"player", playerId}, {"exercise", exercise}});
    auto it = w().contracts.find(playerId);
    if (it == w().contracts.end() || it->second.teamId != team_) return "not your player";
    return decide_team_option(w(), playerId, exercise);
}

std::string GameSession::set_player_tag(const std::string& playerId, const std::string& tag)
{
    journal({{"op", "set_player_tag"}, {"player", playerId}, {"tag", tag}});
    return set_tag(w(), team_, playerId, tag);
}

bool GameSession::counter_proposal(TradeProposal& proposal) const
{
    proposal.from = team_;
    return counter_offer(w(), proposal);
}

std::string GameSession::propose_three(ThreeTeamDeal d)
{
    Json legs = Json::array();
    for (const auto& l : d.legs) legs.push_back({{"asset", l.asset}, {"pick", l.pick}, {"from", l.from}, {"to", l.to}});
    journal({{"op", "propose_three"}, {"teams", d.teams}, {"legs", legs}});
    d.why = "yours";
    userTrade_ = true;
    const std::string r = propose_three_team(w(), d, team_);
    userTrade_ = false;
    if (r.empty()) note("You made a three-team trade");
    return r;
}

std::vector<ThreeTeamDeal> GameSession::third_team_ideas(TradeProposal proposal) const
{
    proposal.from = team_;
    return find_third_team(w(), proposal, 3);
}

std::string GameSession::three_team_answer(int offerId, bool accept)
{
    journal({{"op", "three_team_answer"}, {"id", offerId}, {"accept", accept}});
    userTrade_ = true;
    const std::string r = respond_to_three_team(w(), offerId, accept ? "accept" : "decline");
    userTrade_ = false;
    return r;
}

std::string GameSession::scout_job(ScoutJob job)
{
    journal({{"op", "scout_job"}, {"type", job.type}, {"focus", job.focus}, {"scout", job.scoutId}, {"label", job.label}, {"players", job.players}, {"team", job.team},
             {"region", job.region}, {"rankFrom", job.rankFrom}, {"rankTo", job.rankTo}, {"filters", job.filters}, {"prospects", job.prospects}});
    job.automatic = false;
    std::string err;
    return create_scout_job(w(), team_, job, &err) > 0 ? "" : (err.empty() ? "the job couldn't be made" : err);
}

std::string GameSession::scout_auto(bool on)
{
    journal({{"op", "scout_auto"}, {"on", on}});
    ScoutPlan plan = scout_plan(w(), team_);
    plan.on = on;
    // Auto-assign is the scouting area handed to the director (the staff pop-up, Rob 2026-12-12)
    if (on) delegated_.insert("roster_scouting");
    else delegated_.erase("roster_scouting");
    return set_scout_plan(w(), team_, plan);
}

std::string GameSession::shortlist_new(const std::string& name)
{
    journal({{"op", "shortlist_new"}, {"name", name}});
    if (name.empty()) return "a list needs a name";
    new_shortlist(w(), team_, name);
    return "";
}

std::string GameSession::shortlist_edit(const std::string& action, int listId, const std::string& playerId)
{
    journal({{"op", "shortlist_edit"}, {"action", action}, {"list", listId}, {"player", playerId}});
    const Shortlist* l = shortlist_by_id(w(), listId);
    if (!l || l->team != team_) return "not your list";
    if (action == "add") return shortlist_add(w(), listId, playerId);
    if (action == "remove") return shortlist_remove(w(), listId, playerId);
    if (action == "pin" || action == "unpin") return shortlist_pin(w(), listId, playerId, action == "pin");
    return "unknown list action " + action;
}

std::string GameSession::shortlist_managed(int listId, const std::string& who)
{
    journal({{"op", "shortlist_managed"}, {"list", listId}, {"who", who}});
    const Shortlist* l = shortlist_by_id(w(), listId);
    if (!l || l->team != team_) return "not your list";
    return set_managed_by(w(), listId, who);
}

std::string GameSession::delegate_cover(bool toStaff)
{
    journal({{"op", "delegate_cover"}, {"toStaff", toStaff}});
    if (!toStaff) {
        delegated_.erase("roster_cover");
        return "";
    }
    delegated_.insert("roster_cover");
    for (auto& t : todos_)
        if (t.open && (t.kind == "cover_ir" || t.kind == "cover_sign")) cover_apply(t, "", "staff (delegated)");
    return "";
}

// ---------------------------------------------------------------- team discipline (#107)

std::string GameSession::discipline_mode() const
{
    return delegated_.count("discipline_code") ? "apply_code" : delegated_.count("discipline") ? "head_coach" : "ask";
}

std::string GameSession::discipline_gate(const DisciplineCase& c)
{
    if (previewing_) return "";
    if (c.team != team_ || !in_seat()) return ""; // an AI club's (or yours while out of work): the head coach decides
    const std::string mode = discipline_mode();
    if (mode == "apply_code") return "code";
    if (mode == "head_coach") return "";
    World& W = w();
    TodoItem t;
    t.kind = "discipline";
    t.decision = true;
    t.caseId = c.id;
    t.playerId = c.playerId;
    t.key = "case:" + std::to_string(c.id);
    t.text = case_card_text(W, c);
    t.recommendation = "stick to the code (" + code_cell_text(c.code) + ")" +
                       (c.advice == c.code ? "; the head coach agrees" : "; the head coach would make it " + code_cell_text(c.advice));
    t.options = {"code", "head_coach", "adjust"};
    // no answer by your next game day: the code (an open decision stops Continue the day before: you always see it)
    t.expires = W.today + opt_.offerDays;
    for (int d : W.year.weekGames)
        if (d > W.today) { t.expires = std::max(t.expires, d); break; }
    add_todo(t);
    return "hold";
}

std::string GameSession::discipline_apply(TodoItem& t, const std::string& choice, Money fine, int quarters, int games, const std::string& reason,
                                          const std::string& who)
{
    if (!t.open) return "already closed";
    World& W = w();
    const DisciplineCase* c = find_case(W, t.caseId);
    if (!c) return "no such case";
    std::string e, outcome;
    if (choice == "code") {
        const CodeCell code = c->code;
        e = decide_case(W, t.caseId, code, "", who == "you" ? "you" : "code");
        outcome = "the code: " + code_cell_text(code);
    } else if (choice == "head_coach") {
        std::string why;
        const CodeCell call = head_coach_call(W, *c, &why);
        e = decide_case(W, t.caseId, call, why == "none" ? "" : why, "head_coach");
        outcome = "the head coach's call: " + code_cell_text(call);
    } else if (choice == "adjust") {
        const CodeCell cell{fine, quarters, games};
        e = decide_case(W, t.caseId, cell, reason, "you");
        outcome = "adjusted: " + code_cell_text(cell);
    } else return "answer code, head_coach or adjust";
    if (!e.empty()) return e;
    t.open = false;
    t.outcome = who + ": " + outcome;
    note(who + ": " + t.text + " Done: " + outcome);
    return "";
}

std::string GameSession::discipline_answer(int todoId, const std::string& choice, Money fine, int quarters, int games, const std::string& reason)
{
    journal({{"op", "discipline_answer"}, {"id", todoId}, {"choice", choice}, {"fine", fine}, {"quarters", quarters}, {"games", games}, {"reason", reason}});
    for (auto& t : todos_)
        if (t.id == todoId) {
            if (t.kind != "discipline") return "not a discipline card";
            return discipline_apply(t, choice, fine, quarters, games, reason, "you");
        }
    return "no such item";
}

std::string GameSession::delegate_discipline(const std::string& mode)
{
    if (mode != "ask" && mode != "head_coach" && mode != "apply_code") return "ask, head_coach or apply_code";
    journal({{"op", "delegate_discipline"}, {"mode", mode}});
    delegated_.erase("discipline");
    delegated_.erase("discipline_code");
    if (mode == "ask") return "";
    delegated_.insert(mode == "head_coach" ? "discipline" : "discipline_code");
    for (auto& t : todos_)
        if (t.open && t.kind == "discipline") {
            if (mode == "head_coach") discipline_apply(t, "head_coach", 0, 0, 0, "", "head coach (delegated)");
            else discipline_apply(t, "code", 0, 0, 0, "", "the code (applied without asking)");
        }
    return "";
}

std::string GameSession::code_set(const std::string& kind, int offence, Money fine, int quarters, int games)
{
    journal({{"op", "code_set"}, {"kind", kind}, {"offence", offence}, {"fine", fine}, {"quarters", quarters}, {"games", games}});
    if (!in_seat()) return "you're out of work";
    return code_set_cell(w(), team_, kind, offence, CodeCell{fine, quarters, games});
}

std::string GameSession::code_fill(const std::string& kind)
{
    journal({{"op", "code_fill"}, {"kind", kind}});
    if (!in_seat()) return "you're out of work";
    return code_fill_ladder(w(), team_, kind);
}

std::string GameSession::code_head_coach()
{
    journal({{"op", "code_head_coach"}});
    if (!in_seat()) return "you're out of work";
    return code_to_head_coach(w(), team_);
}

// ---------------------------------------------------------------- your seat (Rob 2026-12-09)

void GameSession::follow_seat()
{
    World& W = w();
    if (W.userTeam == seatTeam_) return;
    // the club you leave (fired or left): its chart and 48 go back to its head coach, your calls there close
    if (!seatTeam_.empty() && W.teams.count(seatTeam_)) {
        TeamFile& old = W.teams.at(seatTeam_);
        keepDepth_ = old.depth.owned;
        keepActives_ = old.activesOwned;
        if (old.depth.owned) depth_delegate(W, seatTeam_, true);
        old.activesOwned = false;
        old.activesDay = -1;
        old.actives.clear();
        for (auto& t : todos_)
            if (t.open && (t.decision || t.kind == "injury")) {
                if (t.kind == "trade_offer")
                    for (auto& o : offers_)
                        if (o.id == t.offerId && o.open) resolve_offer(o, o.staffAccept, "the club (you left)");
                t.open = false;
                t.outcome = "you left the club";
            }
        faBids_.clear();
        note(W.userTeam.empty() ? "You're out of work: " + W.L.team(seatTeam_).fullName + "'s seat is open"
                                : "You left " + W.L.team(seatTeam_).fullName);
    }
    seatTeam_ = W.userTeam;
    if (seatTeam_.empty()) return; // out of work: team_ stays your last club (its views), nothing holds for you
    // your new club: its chart as its staff left it (yours unless you'd handed charts over), your 48 likewise
    team_ = seatTeam_;
    TeamFile& tf = W.teams.at(team_);
    if (keepDepth_) depth_delegate(W, team_, false);
    tf.activesOwned = keepActives_ && !delegated_.count("actives");
    hurt_.clear();
    for (const Player* p : W.on_team(team_, Status::Roster))
        if (W.injured(*p)) hurt_.insert(p->id);
    holesSeen_ = 0;
    note("You took the seat at " + W.L.team(team_).fullName);
}

std::vector<YouInterview> GameSession::job_interviews() const
{
    std::vector<YouInterview> out;
    for (const auto& i : w().youInterviews)
        if (!i.done && i.deadline >= w().today) out.push_back(i);
    return out;
}

std::vector<SeatOffer> GameSession::job_offers() const
{
    std::vector<SeatOffer> out;
    for (const auto& o : w().seatOffers)
        if (o.state == "open" && o.deadline >= w().today) out.push_back(o);
    return out;
}

std::vector<YouApproach> GameSession::job_approaches() const
{
    std::vector<YouApproach> out;
    for (const auto& a : w().youApproaches)
        if (a.answer.empty() && a.deadline >= w().today) out.push_back(a);
    return out;
}

std::string GameSession::job_interest(const std::string& team)
{
    journal({{"op", "job_interest"}, {"team", team}});
    return express_interest(w(), team);
}

std::string GameSession::job_interview(int id, const std::map<std::string, std::string>& answers)
{
    journal({{"op", "job_interview"}, {"id", id}, {"answers", answers}});
    return answer_interview(w(), id, answers);
}

std::string GameSession::job_accept(int id, long long salary)
{
    journal({{"op", "job_accept"}, {"id", id}, {"salary", std::to_string(salary)}});
    const std::string e = fmgmt::accept_offer(w(), id, salary);
    if (e.empty()) follow_seat();
    return e;
}

std::string GameSession::job_decline(int id)
{
    journal({{"op", "job_decline"}, {"id", id}});
    return decline_offer(w(), id);
}

std::string GameSession::job_approach(int id, const std::string& answer)
{
    journal({{"op", "job_approach"}, {"id", id}, {"answer", answer}});
    return answer_approach(w(), id, answer);
}

std::string GameSession::job_sit_out(bool out)
{
    journal({{"op", "job_sit_out"}, {"out", out}});
    return sit_out(w(), out);
}

std::string GameSession::retire()
{
    journal({{"op", "retire"}});
    const std::string e = retire_you(w());
    if (e.empty()) follow_seat();
    return e;
}

// ---------------------------------------------------------------- reworks and restructures (#40 A2; Rob 2026-12-09)

std::vector<DealKind> GameSession::deals(const std::string& playerId) const
{
    return deal_kinds(w(), team_, playerId);
}

std::string GameSession::rework(const std::string& playerId, Money raise, Money addGuarantee, Money payCut)
{
    journal({{"op", "rework"}, {"player", playerId}, {"raise", std::to_string(raise)}, {"guarantee", std::to_string(addGuarantee)}, {"cut", std::to_string(payCut)}});
    if (!in_seat()) return "you're out of work";
    const Player* p = w().player(playerId);
    if (!p || p->teamId != team_) return "he isn't on your team";
    Rework r;
    r.raise = raise;
    r.addGuarantee = addGuarantee;
    r.payCut = payCut;
    const std::string e = rework_contract(w(), team_, playerId, r);
    if (e.empty())
        note(payCut > 0 ? p->name() + " took a pay cut of " + money_text(payCut) + " a year"
                        : "You reworked " + p->name() + "'s deal");
    return e;
}

std::string GameSession::restructure_deal(const std::string& playerId, Money amount, int voidYears)
{
    journal({{"op", "restructure"}, {"player", playerId}, {"amount", std::to_string(amount)}, {"voidYears", voidYears}});
    if (!in_seat()) return "you're out of work";
    const Player* p = w().player(playerId);
    if (!p || p->teamId != team_) return "he isn't on your team";
    const std::string e = fmgmt::restructure(w(), team_, playerId, amount, voidYears);
    if (e.empty()) note("You restructured " + p->name() + "'s deal: " + money_text(amount) + " of base into bonus");
    return e;
}

std::string GameSession::rebrand(const Json& identity)
{
    journal({{"op", "rebrand"}, {"identity", identity}});
    IdentityEra e;
    e.name = identity.value("name", "");
    e.primary = identity.value("primary", "");
    e.secondary = identity.value("secondary", "");
    e.logo = identity.value("logo", "");
    e.logoConcept = identity.value("concept", "");
    return start_rebrand(w(), team_, e);
}

std::string GameSession::throwback(int eraIndex)
{
    journal({{"op", "throwback"}, {"era", eraIndex}});
    return start_throwback(w(), team_, eraIndex);
}

std::string GameSession::cancel_rebrand()
{
    journal({{"op", "rebrand_cancel"}});
    return fmgmt::cancel_rebrand(w(), team_);
}

// ---- groups 9-10's decisions (each journalled first, as every command is, so a load replays it on the same day)
std::string GameSession::budget_move(const std::string& from, const std::string& to, double amountM)
{
    journal({{"op", "budget_move"}, {"from", from}, {"to", to}, {"amountM", amountM}});
    return fmgmt::budget_move(w(), team_, from, to, amountM);
}

std::string GameSession::budget_ask_owner(const std::string& area, double amountM, double nextShare)
{
    journal({{"op", "budget_ask"}, {"area", area}, {"amountM", amountM}, {"nextShare", nextShare}});
    const OwnerAnswer a = fmgmt::budget_ask_owner(w(), team_, area, amountM, nextShare);
    return a.answer;
}

std::string GameSession::budget_accept_counter()
{
    journal({{"op", "budget_counter"}});
    return fmgmt::budget_accept_counter(w(), team_);
}

std::string GameSession::owner_talk(const std::string& topic)
{
    journal({{"op", "owner_talk"}, {"topic", topic}});
    return fmgmt::owner_talk(w(), team_, topic);
}

std::string GameSession::owner_swap(int goalIndex, int offerIndex)
{
    journal({{"op", "owner_swap"}, {"goal", goalIndex}, {"offer", offerIndex}});
    return fmgmt::owner_swap(w(), team_, goalIndex, offerIndex);
}

std::string GameSession::sponsor_take(int index, const std::string& area)
{
    journal({{"op", "sponsor_take"}, {"index", index}, {"area", area}});
    return fmgmt::sponsor_take(w(), team_, index, area);
}

std::string GameSession::facility_upgrade(const std::string& part)
{
    journal({{"op", "facility_upgrade"}, {"part", part}});
    return fmgmt::facility_upgrade(w(), team_, part);
}

std::string GameSession::facility_renovate(const std::string& part)
{
    journal({{"op", "facility_renovate"}, {"part", part}});
    return fmgmt::facility_renovate(w(), team_, part);
}

std::string GameSession::ballot_vote(const std::string& proposalId, bool yes)
{
    journal({{"op", "ballot_vote"}, {"proposal", proposalId}, {"yes", yes}});
    return committee_cast(w(), proposalId, yes);
}

std::string GameSession::ballot_override(const std::string& proposalId)
{
    journal({{"op", "ballot_override"}, {"proposal", proposalId}});
    return committee_override(w(), proposalId);
}

std::string GameSession::refuse_international(const std::string& reason)
{
    journal({{"op", "international_refuse"}, {"reason", reason}});
    return international_refuse(w(), team_, reason);
}

std::string GameSession::season_tickets_take_over(bool you)
{
    journal({{"op", "season_tickets_take_over"}, {"you", you}});
    return fmgmt::season_tickets_take_over(w(), team_, you);
}

std::string GameSession::season_ticket_price(const std::string& tier, double index)
{
    journal({{"op", "season_ticket_price"}, {"tier", tier}, {"index", index}});
    return fmgmt::season_ticket_price(w(), team_, tier, index);
}

std::string GameSession::set_direction(const std::string& id)
{
    journal({{"op", "set_direction"}, {"id", id}});
    return fmgmt::set_direction(w(), team_, id, "you");
}

std::string GameSession::set_business_priority(const std::string& priority, bool you)
{
    journal({{"op", "set_business_priority"}, {"priority", priority}, {"you", you}});
    return fmgmt::business_set_priority(w(), team_, priority, you);
}

std::string GameSession::set_business_lever(const std::string& lever, double value, bool you)
{
    journal({{"op", "set_business_lever"}, {"lever", lever}, {"value", value}, {"you", you}});
    return fmgmt::business_set_lever(w(), team_, lever, value, you);
}

std::string GameSession::commissioner_relocate(const std::string& team, const std::string& cityId)
{
    journal({{"op", "commissioner_relocate"}, {"team", team}, {"city", cityId}});
    return fmgmt::commissioner_relocate(w(), team, cityId);
}

// ---------------------------------------------------------------- the Preseason plan (Rob 2026-12-07)

std::string GameSession::preseason_book_game(int week, const std::string& opponent, bool home)
{
    journal({{"op", "preseason_book_game"}, {"week", week}, {"opponent", opponent}, {"home", home}});
    return fmgmt::preseason_book_game(w(), team_, week, opponent, home);
}

std::string GameSession::preseason_cancel_game(int week)
{
    journal({{"op", "preseason_cancel_game"}, {"week", week}});
    return fmgmt::preseason_cancel_game(w(), team_, week);
}

std::string GameSession::preseason_book_joint(const std::string& partner, bool host)
{
    journal({{"op", "preseason_book_joint"}, {"partner", partner}, {"host", host}});
    return fmgmt::preseason_book_joint(w(), team_, partner, host);
}

std::string GameSession::preseason_cancel_joint(const std::string& partner)
{
    journal({{"op", "preseason_cancel_joint"}, {"partner", partner}});
    return fmgmt::preseason_cancel_joint(w(), team_, partner);
}

std::string GameSession::preseason_no_joint()
{
    journal({{"op", "preseason_no_joint"}});
    return fmgmt::preseason_no_joint(w(), team_);
}

std::string GameSession::preseason_delegate()
{
    journal({{"op", "preseason_delegate"}});
    return fmgmt::preseason_delegate(w(), team_);
}

std::string GameSession::sign_free_agent(const std::string& playerId)
{
    journal({{"op", "sign"}, {"player", playerId}});
    const std::string err = sign_player(w(), team_, playerId, Status::Roster, "sign");
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::release(const std::string& playerId)
{
    journal({{"op", "release"}, {"player", playerId}});
    const std::string err = release_player(w(), team_, playerId, "released by the GM");
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

Json GameSession::training(const std::string& playerId) const
{
    const Player* p = w().player(playerId);
    if (!p || p->teamId != team_) return Json::object();
    return training_tab(w(), team_, *p);
}

std::string GameSession::set_training(const std::string& playerId, const std::string& option, const std::string& role)
{
    journal({{"op", "set_training"}, {"player", playerId}, {"option", option}, {"role", role}});
    return fmgmt::set_training(w(), team_, playerId, option, role, option != "staff");
}

std::string GameSession::apply_training(const std::string& group, const std::string& option)
{
    journal({{"op", "apply_training"}, {"group", group}, {"option", option}});
    const int n = fmgmt::apply_training(w(), team_, group, option, option != "staff");
    return n > 0 ? "" : "no player there is offered it";
}

Json GameSession::offseason_plans() const { return plans_view(w(), team_); }

Json GameSession::camp_theme() const { return camp_theme_view(w(), team_); }

std::string GameSession::set_camp_theme(const std::string& themeId)
{
    journal({{"op", "set_camp_theme"}, {"theme", themeId}});
    return fmgmt::set_camp_theme(w(), team_, themeId);
}

std::string GameSession::name_battle(const std::string& package, const std::string& slot, const std::vector<std::string>& players)
{
    journal({{"op", "name_battle"}, {"package", package}, {"slot", slot}, {"players", players}});
    return fmgmt::name_battle(w(), team_, package, slot, players, "you");
}

std::string GameSession::drop_battle(const std::string& package, const std::string& slot)
{
    journal({{"op", "drop_battle"}, {"package", package}, {"slot", slot}});
    return fmgmt::drop_battle(w(), team_, package, slot);
}

std::string GameSession::set_offseason_plan(const std::string& playerId, const std::string& option, int goalLb)
{
    journal({{"op", "set_offseason_plan"}, {"player", playerId}, {"option", option}, {"goal", goalLb}});
    return fmgmt::set_offseason_plan(w(), team_, playerId, option, goalLb, option != "staff");
}

std::string GameSession::apply_offseason_plan(const std::string& group, const std::string& option, int goalLb)
{
    journal({{"op", "apply_offseason_plan"}, {"group", group}, {"option", option}, {"goal", goalLb}});
    const int n = fmgmt::apply_offseason_plan(w(), team_, group, option, goalLb, option != "staff");
    return n > 0 ? "" : "no player there can take that plan (or the plans aren't open)";
}

std::string GameSession::offseason_plan_talk(const std::string& playerId, const std::string& approach)
{
    journal({{"op", "offseason_plan_talk"}, {"player", playerId}, {"approach", approach}});
    return plan_talk(w(), team_, playerId, approach, "you");
}

std::string GameSession::accept_offer(int offerId)
{
    journal({{"op", "accept_offer"}, {"id", offerId}});
    for (auto& o : offers_)
        if (o.id == offerId) return resolve_offer(o, true, "you");
    return "no such offer";
}

std::string GameSession::reject_offer(int offerId)
{
    journal({{"op", "reject_offer"}, {"id", offerId}});
    for (auto& o : offers_)
        if (o.id == offerId) return resolve_offer(o, false, "you");
    return "no such offer";
}

TradeValuation GameSession::propose_trade(TradeProposal proposal, std::string& result)
{
    journal(proposal_json(proposal));
    proposal.from = team_;
    result = check_trade(w(), proposal);
    if (!result.empty()) return {};
    const TradeValuation v = answer_trade(w(), proposal.to, proposal);
    if (!v.accept) {
        result = "declined" + (v.why.empty() ? "" : ": " + v.why);
        return v;
    }
    userTrade_ = true;
    result = execute_trade(w(), proposal);
    userTrade_ = false;
    if (result.empty()) note("You traded with " + w().L.team(proposal.to).fullName);
    return v;
}

std::string GameSession::todo_accept(int itemId)
{
    journal({{"op", "todo_accept"}, {"id", itemId}});
    for (auto& t : todos_) {
        if (t.id != itemId) continue;
        if (!t.open) return "already closed";
        if (t.kind == "staff_move") return staff_fix(t, "your staff did it this once"); // a pop-up: the staff's fix
        if (t.kind == "trade_offer")
            for (auto& o : offers_)
                if (o.id == t.offerId) return resolve_offer(o, o.staffAccept, "you (staff recommendation)");
        if (t.kind == "depth_holes") { // the staff's fix this once: the head coach covers the holes for today's game
            oneTime_["depth"] = w().today;
            after_check_in();
        }
        if (t.kind == "cover_ir" || t.kind == "cover_sign") return cover_apply(t, "", "you (staff recommendation)");
        if (t.kind == "discipline") return discipline_apply(t, "code", 0, 0, 0, "", "you"); // #107: stick to the code
        if (t.kind == "actives") { // the staff's 48 for today (Rob 2026-12-08)
            const bool replaying = replaying_;
            replaying_ = true; // (the accept is journalled; the set it makes isn't)
            const std::string e = confirm_actives();
            replaying_ = replaying;
            if (!e.empty()) return e;
        }
        if (t.kind == "scout_review") accept_scout_review(w(), team_); // #111: your director's advice for every scout
        t.open = false;
        t.outcome = t.decision ? "accepted: " + t.recommendation : "seen";
        return "";
    }
    return "no such item";
}

std::string GameSession::todo_delegate(int itemId)
{
    journal({{"op", "todo_delegate"}, {"id", itemId}});
    for (auto& t : todos_) {
        if (t.id != itemId) continue;
        delegated_.insert(t.kind);
        if (!t.open) return "";
        if (t.kind == "trade_offer")
            for (auto& o : offers_)
                if (o.id == t.offerId) return resolve_offer(o, o.staffAccept, "staff (delegated)");
        if (t.kind == "scout_review") accept_scout_review(w(), team_); // #111: delegation hands it to him
        t.open = false;
        t.outcome = "delegated: " + t.recommendation;
        if (t.kind == "cover_ir" || t.kind == "cover_sign") { // the staff make every cover move from now on, this one first
            t.open = true;
            delegated_.insert("roster_cover");
            return cover_apply(t, "", "staff (delegated)");
        }
        if (t.kind == "discipline") { // #107: the head coach decides this card and every later one
            t.open = true;
            delegated_.erase("discipline_code");
            const std::string e = discipline_apply(t, "head_coach", 0, 0, 0, "", "head coach (delegated)");
            for (auto& o : todos_)
                if (o.open && o.kind == "discipline") discipline_apply(o, "head_coach", 0, 0, 0, "", "head coach (delegated)");
            return e;
        }
        if (t.kind == "actives") { // the head coach sets the 48 from now on: today's game is ready to play
            w().teams.at(team_).activesOwned = false;
            after_check_in();
        }
        if (t.kind == "offseason_plans") fmgmt::apply_offseason_plan(w(), team_, "", "staff", 0, false); // #128: every plan to the staff
        return "";
    }
    return "no such item";
}

// ---------------------------------------------------------------- the game plan

namespace {

Json plan_json(const PlanChoice& c)
{
    Json j = {{"op", "set_plan"}};
    auto num = [&](const char* k, const std::optional<double>& v) {
        if (v) j[k] = *v;
    };
    auto dial = [&](const char* k, const std::optional<int>& v) {
        if (v) j[k] = *v;
    };
    num("passRate", c.passRate);
    num("playAction", c.playAction);
    num("blitzRate", c.blitzRate);
    num("manRate", c.manRate);
    dial("qb", c.qb);
    dial("defence", c.defence);
    dial("carriers", c.carriers);
    dial("returners", c.returners);
    if (!c.rotation.empty()) j["rotation"] = c.rotation;
    if (c.featured) j["featured"] = *c.featured;
    return j;
}

PlanChoice plan_from(const Json& j)
{
    PlanChoice c;
    auto num = [&](const char* k, std::optional<double>& v) {
        if (j.contains(k)) v = j.at(k).get<double>();
    };
    auto dial = [&](const char* k, std::optional<int>& v) {
        if (j.contains(k)) v = j.at(k).get<int>();
    };
    num("passRate", c.passRate);
    num("playAction", c.playAction);
    num("blitzRate", c.blitzRate);
    num("manRate", c.manRate);
    dial("qb", c.qb);
    dial("defence", c.defence);
    dial("carriers", c.carriers);
    dial("returners", c.returners);
    if (j.contains("rotation")) c.rotation = j.at("rotation").get<std::map<std::string, std::string>>();
    if (j.contains("featured")) c.featured = j.at("featured").get<std::vector<std::string>>();
    return c;
}

} // namespace

std::string GameSession::set_plan(const PlanChoice& c)
{
    auto rate = [](const std::optional<double>& v) { return !v || (*v >= 0.0 && *v <= 1.0); };
    auto dial = [](const std::optional<int>& v) { return !v || (*v >= -3 && *v <= 3); };
    if (!rate(c.passRate) || !rate(c.playAction) || !rate(c.blitzRate) || !rate(c.manRate)) return "a rate is out of 0-100%";
    if (!dial(c.qb) || !dial(c.defence) || !dial(c.carriers) || !dial(c.returners)) return "a dial is out of -3..+3";
    for (const auto& [g, r] : c.rotation)
        if (r != "keep_fresh" && r != "normal" && r != "grind") return "unknown rotation " + r;
    if (c.featured) {
        if (c.featured->size() > 2) return "two featured players at most";
        for (const auto& id : *c.featured) {
            const Player* p = w().player(id);
            if (!p || p->teamId != team_) return "a featured player isn't on your team";
        }
    }
    journal(plan_json(c));
    plan_ = c;
    return "";
}

void GameSession::apply_plan(int week)
{
    if (!in_seat()) return; // out of work: the club's own staff plan its games
    auto& t = w().teams.at(team_);
    if (t.plans.empty() || t.plans.back().week != week || t.plans.back().season != w().year.season) return; // no game this week
    GamePlan& g = t.plans.back();
    PlanRecord r;
    r.season = g.season;
    r.week = g.week;
    r.opponent = g.opponent;
    r.staff = g;
    r.staffDials = t.planDials;
    if (plan_.passRate) g.passRate = *plan_.passRate;
    if (plan_.playAction) g.playAction = *plan_.playAction;
    if (plan_.blitzRate) g.blitzRate = *plan_.blitzRate;
    if (plan_.manRate) g.manRate = *plan_.manRate;
    for (const auto& [grp, rot] : plan_.rotation) g.rotation[grp] = rot;
    if (plan_.featured) {
        std::vector<std::string> still; // a featured player who has left isn't featured
        for (const auto& id : *plan_.featured)
            if (const Player* p = w().player(id); p && p->teamId == team_) still.push_back(id);
        g.featured = still;
    }
    // the dials: yours replace the coordinators', and the season's sums (the habit push) follow what was used
    auto dial = [&](const std::optional<int>& mine, int& d, const char* key) {
        if (!mine) return;
        t.dialSum[key] += *mine - d;
        d = *mine;
    };
    dial(plan_.qb, t.planDials.qb, "qb");
    dial(plan_.defence, t.planDials.defence, "defence");
    dial(plan_.carriers, t.planDials.carriers, "carriers");
    dial(plan_.returners, t.planDials.returners, "returners");
    r.used = g;
    r.usedDials = t.planDials;
    planRecords_.push_back(r);
}

// ---------------------------------------------------------------- negotiation

namespace {

Json offer_json(const std::string& playerId, const Offer& o)
{
    return {{"op", "offer_extension"}, {"player", playerId}, {"years", o.years}, {"apy", std::to_string(o.apy)}, {"promises", o.promises},
            {"shape", o.shape}, {"voidYears", o.voidYears}, {"escalator", std::to_string(o.escalator)}, {"role", o.role}};
}

Offer offer_from(const Json& j)
{
    Offer o;
    o.years = j.value("years", 1);
    o.apy = static_cast<Money>(std::stoll(j.value("apy", std::string("0"))));
    o.promises = j.value("promises", std::vector<std::string>{});
    o.shape = j.value("shape", std::string("even"));
    o.voidYears = j.value("voidYears", 0);
    o.escalator = static_cast<Money>(std::stoll(j.value("escalator", std::string("0"))));
    o.role = j.value("role", std::string());
    return o;
}

} // namespace

Ask GameSession::ask(const std::string& playerId, const std::vector<std::string>& promises) const
{
    return player_ask(w(), playerId, team_, promises);
}

NegotiationResult GameSession::check_offer(const std::string& playerId, const Offer& o) const
{
    return evaluate_offer(w(), team_, playerId, o);
}

std::vector<BundleOffer> GameSession::bundle_offers() const
{
    std::vector<BundleOffer> v;
    for (const BundleOffer* b : bundles_for(w(), team_, true)) v.push_back(*b);
    return v;
}

std::string GameSession::bundle_answer(int bundleId, bool accept)
{
    journal({{"op", "bundle_answer"}, {"id", bundleId}, {"accept", accept}});
    if (!in_seat()) return "you have no club";
    return answer_bundle(w(), bundleId, team_, accept);
}

NegotiationResult GameSession::offer_extension(const std::string& playerId, const Offer& o)
{
    journal(offer_json(playerId, o));
    const Player* p = w().player(playerId);
    if (!p || p->teamId != team_) {
        NegotiationResult r;
        r.message = "he isn't on your team";
        return r;
    }
    NegotiationResult r = negotiate_extension(w(), team_, playerId, o);
    if (r.accepted) {
        note("You signed " + p->name() + ": " + std::to_string(o.years) + " years at " + money_text(o.apy) + " a year");
        build_depth_chart(w(), team_);
    }
    return r;
}

// ---------------------------------------------------------------- free-agent bidding

int GameSession::fa_bidding_day() const
{
    const int d = w().today - w().year.start;
    return d >= 0 && d <= w().faData.value("activeDays", 40) ? d : -1;
}

bool GameSession::fa_bidding_open() const { return fa_bidding_day() >= 0; }

const FaOffer* GameSession::fa_my_offer(const std::string& playerId) const
{
    for (const auto& o : w().faOffers)
        if (o.team == team_ && o.playerId == playerId) return &o;
    return nullptr;
}

bool GameSession::fa_held(const std::string& playerId) const
{
    auto b = faBids_.find(playerId);
    return b != faBids_.end() && b->second.season == cap_season(w());
}

std::string GameSession::fa_offer(const std::string& playerId, const Offer& o)
{
    Json j = offer_json(playerId, o);
    j["op"] = "fa_offer";
    journal(j);
    World& W = w();
    const Player* p = W.player(playerId);
    if (!p || p->status != Status::FreeAgent) return "he isn't a free agent";
    if (!fa_bidding_open()) return "the bidding is over: free agency's main market has closed (Sign him at the market price)";
    if (o.years < 1 || o.apy <= 0) return "an offer needs years and money";
    Money out = 0; // your other open offers count against your room, as the AI's do
    for (const auto& f : W.faOffers)
        if (f.team == team_ && f.playerId != playerId) out += f.apy;
    if (o.apy > cap_room(W, team_, cap_season(W)) - out) return "not enough cap room (your other open offers count against it)";
    W.faOffers.erase(std::remove_if(W.faOffers.begin(), W.faOffers.end(), [&](const FaOffer& f) { return f.team == team_ && f.playerId == playerId; }), W.faOffers.end());
    W.faOffers.push_back({team_, playerId, o.years, o.apy, W.today, false, false, o.shape, o.voidYears, o.escalator, o.role});
    scouting_fa_talk(W, team_, playerId); // talks tell you what matters to him
    faBids_[playerId] = {cap_season(W), false};
    note("Offer to " + p->position + " " + p->name() + ": " + std::to_string(o.years) + " years at " + money_text(o.apy) + " a year");
    return "";
}

std::string GameSession::fa_withdraw(const std::string& playerId)
{
    journal({{"op", "fa_withdraw"}, {"player", playerId}});
    World& W = w();
    if (!fa_my_offer(playerId)) return "you have no offer out to him";
    W.faOffers.erase(std::remove_if(W.faOffers.begin(), W.faOffers.end(), [&](const FaOffer& f) { return f.team == team_ && f.playerId == playerId; }), W.faOffers.end());
    faBids_[playerId] = {cap_season(W), true}; // your staff stay off him this league year; other teams still bid
    if (const Player* p = W.player(playerId)) note("Withdrew the offer to " + p->position + " " + p->name());
    return "";
}

std::string GameSession::fa_visit(const std::string& playerId)
{
    journal({{"op", "fa_visit"}, {"player", playerId}});
    return invite_visit(w(), team_, playerId);
}

// After each day: how your live bids ended (he signed with you, or elsewhere)
void GameSession::fa_check_bids()
{
    World& W = w();
    for (auto& [id, b] : faBids_) {
        if (b.done) continue;
        const Player* p = W.player(id);
        if (!p) { b.done = true; continue; }
        if (p->status == Status::FreeAgent) continue;
        b.done = true;
        std::string line = p->position + " " + p->name();
        auto c = W.contracts.find(id);
        const std::string deal = c != W.contracts.end() ? ": " + std::to_string(c->second.years.size()) + " years, " + money_text(c->second.apy()) + " a year" : "";
        if (p->teamId == team_) line = "Signed " + line + " (your offer)" + deal;
        else line += " signed with " + W.L.team(p->teamId).fullName + deal;
        faOutcomes_.push_back(day_name(W.today - 1) + ": " + line);
        note(line);
    }
}

// ---------------------------------------------------------------- expiring contracts

std::string GameSession::decide_expiring_contract(const std::string& playerId, const std::string& choice)
{
    journal({{"op", "decide_expiring"}, {"player", playerId}, {"choice", choice}});
    const std::string err = decide_expiring(w(), team_, playerId, choice);
    if (err.empty()) {
        const Player* p = w().player(playerId);
        note("Expiring: " + (p ? p->position + " " + p->name() : playerId) + " - " + choice);
    }
    return err;
}

int GameSession::expiring_use_staff()
{
    int n = 0;
    for (const auto& e : expiring())
        if (e.decided.empty() && decide_expiring_contract(e.playerId, e.choice).empty()) ++n;
    return n;
}

// ---------------------------------------------------------------- the live draft

bool GameSession::draft_rounds_today(int& first, int& last) const
{
    const World& W = w();
    if (has_event(W, W.today, "draft")) { first = 1; last = 1; }
    else if (has_event(W, W.today, "draft_day2")) { first = 2; last = 3; }
    else if (has_event(W, W.today, "draft_day3")) { first = 4; last = W.draftData.rounds; }
    else return false;
    return true;
}

DraftClock GameSession::draft_clock() const
{
    DraftClock c;
    int first = 0, last = 0;
    if (!draft_rounds_today(first, last)) return c;
    c.firstRound = first;
    c.lastRound = last;
    World& W = const_cast<World&>(w()); // draft_order numbers the picks (the same numbers every call)
    for (const DraftPick* p : draft_order(W, W.upcoming_draft_year())) {
        if (p->round < first || p->round > last || !p->usedOn.empty()) continue;
        if (!c.live) {
            c.live = true;
            c.round = p->round;
            c.number = p->number;
            c.owner = p->owner;
            c.pickId = p->id;
            c.yours = p->owner == team_;
        }
        ++c.left;
        c.yoursLeft += p->owner == team_;
    }
    return c;
}

std::string GameSession::run_draft(const std::function<bool(const DraftPick&)>& stop)
{
    int first = 0, last = 0;
    if (!draft_rounds_today(first, last)) return "no draft today";
    if (!draft_clock().live) return "today's picks are all made";
    staff_runs(); // the picks it makes are the clubs' (yours by your staff when you let it run through yours)
    w().draftStop = [&stop](World&, const DraftPick& p) { return stop(p); };
    try {
        run_draft_rounds(w(), first, last);
    } catch (...) {
        w().draftStop = nullptr;
        throw;
    }
    w().draftStop = nullptr;
    after_day(); // the staff log and to-dos see the picks (a trade offer to you, a signing)
    return "";
}

std::string GameSession::draft_next()
{
    journal({{"op", "draft_next"}});
    bool first = true; // the first pick asked about is made; the run stops at the next
    return run_draft([&first](const DraftPick&) {
        if (first) {
            first = false;
            return false;
        }
        return true;
    });
}

std::string GameSession::draft_to_mine()
{
    journal({{"op", "draft_to_mine"}});
    const std::string me = team_;
    return run_draft([&me](const DraftPick& p) { return p.owner == me; });
}

std::string GameSession::draft_pick(const std::string& playerId)
{
    journal({{"op", "draft_pick"}, {"player", playerId}});
    const DraftClock c = draft_clock();
    if (!c.live) return "no pick of yours on the clock";
    if (!c.yours) return "you're not on the clock (" + w().L.team(c.owner).fullName + " is)";
    const std::string err = make_pick(w(), team_, playerId);
    if (err.empty()) {
        note("You drafted " + (w().player(playerId) ? w().player(playerId)->name() : playerId) + " (round " + std::to_string(c.round) + ", pick " +
             std::to_string(c.number) + ")");
        after_day();
    }
    return err;
}

std::string GameSession::set_social_line(const std::string& line)
{
    journal({{"op", "set_social_line"}, {"line", line}});
    const std::string err = fmgmt::set_social_line(w(), team_, line);
    if (err.empty()) note("Code of conduct: social media line " + social_line_label(w(), line));
    return err;
}

std::string GameSession::set_community_programme(const std::string& choice)
{
    journal({{"op", "set_community_programme"}, {"choice", choice}});
    const std::string err = fmgmt::set_community_programme(w(), team_, choice);
    if (err.empty()) note("Community programme: " + choice);
    return err;
}

// ---- #101 follow, #118 news filters (journalled: follow alerts are to-dos, and filters are remembered in a save)
namespace {
Json prefs_json(const NewsPrefs& p)
{
    return {{"groups", std::vector<std::string>(p.groups.begin(), p.groups.end())}, {"kinds", std::vector<std::string>(p.kinds.begin(), p.kinds.end())},
            {"team", p.team}, {"myDivision", p.myDivision}, {"shortlists", p.shortlists}, {"following", p.following},
            {"muted", std::vector<std::string>(p.muted.begin(), p.muted.end())}};
}
NewsPrefs prefs_from(const Json& e)
{
    NewsPrefs p;
    for (const auto& g : e.value("groups", std::vector<std::string>{})) p.groups.insert(g);
    for (const auto& k : e.value("kinds", std::vector<std::string>{})) p.kinds.insert(k);
    p.team = e.value("team", "");
    p.myDivision = e.value("myDivision", false);
    p.shortlists = e.value("shortlists", false);
    p.following = e.value("following", false);
    for (const auto& g : e.value("muted", std::vector<std::string>{})) p.muted.insert(g);
    return p;
}
} // namespace

std::string GameSession::follow(const std::string& id)
{
    journal({{"op", "follow"}, {"id", id}});
    return fmgmt::follow(w(), id);
}

std::string GameSession::unfollow(const std::string& id)
{
    journal({{"op", "unfollow"}, {"id", id}});
    return fmgmt::unfollow(w(), id);
}

std::string GameSession::follow_remind(const std::string& id, int days)
{
    journal({{"op", "follow_remind"}, {"id", id}, {"days", days}});
    return fmgmt::follow_remind(w(), id, days);
}

std::string GameSession::follow_shortlists(bool on)
{
    journal({{"op", "follow_shortlists"}, {"on", on}});
    fmgmt::follow_shortlists(w(), on);
    return "";
}

std::string GameSession::set_news_filters(const NewsPrefs& p)
{
    NewsPrefs q = p;
    q.muted = w().newsPrefs.muted;
    journal({{"op", "news_filters"}, {"prefs", prefs_json(q)}});
    return set_news_prefs(w(), q);
}

std::string GameSession::reset_news()
{
    journal({{"op", "news_reset"}});
    reset_news_filters(w());
    return "";
}

std::string GameSession::mute_headlines(const std::vector<std::string>& groups)
{
    journal({{"op", "news_mute"}, {"groups", groups}});
    return set_headline_mute(w(), groups);
}

std::string GameSession::board_tier(const std::string& playerId, int tier)
{
    journal({{"op", "board_tier"}, {"player", playerId}, {"tier", tier}});
    return set_board_tier(w(), team_, playerId, tier);
}

std::string GameSession::board_pin(const std::string& playerId, bool pin)
{
    journal({{"op", "board_pin"}, {"player", playerId}, {"on", pin}});
    return pin_prospect(w(), team_, playerId, pin);
}

std::string GameSession::board_dont_draft(const std::string& playerId, bool flag)
{
    journal({{"op", "board_dont_draft"}, {"player", playerId}, {"on", flag}});
    return set_dont_draft(w(), team_, playerId, flag);
}

std::vector<MockDraft> GameSession::latest_mocks() const
{
    std::map<std::string, MockDraft> last;
    if (auto it = w().mocks.find(w().upcoming_draft_year()); it != w().mocks.end())
        for (const auto& m : it->second) last[m.outlet] = m;
    std::vector<MockDraft> out;
    for (const auto& [o, m] : last) out.push_back(m);
    return out;
}

std::string GameSession::scout_review_answer(const std::string& scoutId, const std::string& action)
{
    journal({{"op", "scout_review_answer"}, {"scout", scoutId}, {"action", action}});
    return answer_scout_review(w(), team_, scoutId, action);
}

std::string GameSession::scout_review_accept()
{
    journal({{"op", "scout_review_accept"}});
    const std::string err = accept_scout_review(w(), team_);
    for (auto& t : todos_)
        if (t.open && t.kind == "scout_review") { t.open = false; t.outcome = "the director's advice taken"; }
    return err;
}

std::vector<BoardEntry> GameSession::draft_board() const
{
    std::vector<BoardEntry> out;
    for (const auto& b : team_board(w(), team_)) {
        const Player* p = w().player(b.playerId);
        if (p && p->status == Status::DraftProspect && p->classYear == w().upcoming_draft_year()) out.push_back(b);
    }
    return out;
}

// ---------------------------------------------------------------- save and load

void GameSession::journal(Json entry)
{
    // M3: the log lines a command of yours writes are yours, until the staff next act (staff_runs)
    if (!userOpen_) {
        userLog_.push_back({w().log.size(), static_cast<std::size_t>(-1)});
        userOpen_ = true;
    }
    if (replaying_) return;
    entry["day"] = w().today;
    journal_.push_back(std::move(entry));
}

void GameSession::staff_runs()
{
    if (!userOpen_) return;
    userLog_.back().second = w().log.size();
    userOpen_ = false;
}

bool GameSession::yours(std::size_t logIndex)
{
    while (!userLog_.empty() && userLog_.front().second <= logIndex && !(userOpen_ && userLog_.size() == 1)) userLog_.erase(userLog_.begin()); // passed
    for (const auto& [a, b] : userLog_)
        if (logIndex >= a && logIndex < b) return true;
    return false;
}

void GameSession::record_played(const SimBoxScore& box, const std::vector<std::string>& boothSaid)
{
    if (replaying_) return;
    Json j = box_json(box);
    if (!boothSaid.empty()) {
        Json said = Json::array();
        for (const std::string& k : boothSaid) said.push_back(k);
        j["boothSaid"] = said;
    }
    j["day"] = w().today;
    journal_.push_back(std::move(j));
}

std::uint64_t GameSession::fingerprint() const
{
    std::uint64_t h = Rng::hash(std::to_string(w().today) + "/" + std::to_string(w().log.size()) + "/" + std::to_string(w().season.results.size()));
    char b[64];
    for (const auto& [id, f] : w().files) {
        const Player* p = w().player(id);
        if (!p) continue;
        h = Rng::hash(p->id + "|" + p->teamId + "|" + to_string(p->status) + "|" + std::to_string(p->overall), h);
        for (double r : p->ratings) {
            std::snprintf(b, sizeof b, "%.6f,", r);
            h = Rng::hash(b, h);
        }
    }
    return h;
}

Json GameSession::options_json(const SessionOptions& o)
{
    Json seen = Json::array();
    for (const auto& h : o.hintsSeen) seen.push_back(h);
    return {{"config", o.config}, {"seed", std::to_string(o.seed)}, {"team", o.team}, {"simGames", o.simGames}, {"fast", o.fast},
            {"offerDays", o.offerDays}, {"build", o.build}, {"rules", o.rules}, {"leaguePreset", o.leaguePreset},
            {"difficulty", o.difficulty}, {"name", o.name}, {"hints", o.hints}, {"hintsSeen", seen}};
}

SessionOptions GameSession::options_from(const Json& o)
{
    SessionOptions so;
    so.config = o.value("config", so.config);
    so.seed = std::stoull(o.value("seed", std::string("2027")));
    so.team = o.value("team", "");
    so.simGames = o.value("simGames", true);
    so.fast = o.value("fast", true);
    so.offerDays = o.value("offerDays", so.offerDays);
    so.build = o.value("build", Json());
    so.rules = o.value("rules", "");
    so.leaguePreset = o.value("leaguePreset", "");
    so.difficulty = o.value("difficulty", so.difficulty);
    so.name = o.value("name", "");
    so.hints = o.value("hints", true);
    for (const auto& h : o.value("hintsSeen", Json::array())) so.hintsSeen.insert(h.get<std::string>());
    return so;
}

std::string GameSession::open_hint() const
{
    if (!opt_.hints || team_.empty() || out_of_work()) return "";
    std::string id;
    switch (stop_.kind) {
    case StopKind::GameDay:
    case StopKind::CheckIn: id = "game_day"; break;
    case StopKind::TradeDeadline: id = "trade_deadline"; break;
    case StopKind::Expiring: id = "expiring"; break;
    case StopKind::FreeAgency: id = "free_agency"; break;
    case StopKind::Draft: id = "draft"; break;
    case StopKind::PreseasonPlan: id = "preseason_plan"; break;
    case StopKind::Cutdown: id = "cutdown"; break;
    default: return "";
    }
    return opt_.hintsSeen.count(id) ? "" : id;
}

std::string GameSession::save(const std::string& path) const
{
    try {
        const Json opts = options_json(opt_);
        Json check = {{"day", w().today}, {"date", date_label(w().today)}, {"team", team_}, {"teamName", w().L.team(team_).fullName},
                      {"log", w().log.size()}, {"fingerprint", std::to_string(fingerprint())}};
        if (!team_.empty()) {
            // where the season stands, for the save lists: "Regular · 4-4, 1st in the Capital" (read back by peek only)
            const Standings table = standings_now(); // kept: of() points into it
            const TeamRecord& r = table.of(team_);
            const int n = r.divRank, m100 = n % 100, m10 = n % 10;
            const char* suf = (m100 >= 11 && m100 <= 13) ? "th" : m10 == 1 ? "st" : m10 == 2 ? "nd" : m10 == 3 ? "rd" : "th";
            std::string part = w().part();
            if (!part.empty()) part[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(part[0])));
            check["summary"] = part + " · " + r.record() + ", " + std::to_string(n) + suf + " in the " +
                               w().L.division(w().L.team(team_).divisionId).name;
        }
        // M1: the whole World (a snapshot; the header is what a load list reads). The save starts the World's caches
        // cold, which changes nothing a game reads (the saved game and the loaded one go on the same).
        Json j = {{"format", "football-save"}, {"version", 3}, {"options", opts}, {"check", check}, {"commands", journal_.size()}};
        const std::string bytes = snapshot_write(const_cast<GameSession&>(*this), j);
        const std::string tmp = path + ".tmp";
        {
            std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
            if (!f) return "can't write " + path;
            f.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
            if (!f) return "can't write " + path;
        }
        std::remove(path.c_str());
        if (std::rename(tmp.c_str(), path.c_str()) != 0) return "can't write " + path;
        return "";
    } catch (const std::exception& e) {
        return std::string("save failed: ") + e.what();
    }
}

// What a save says about itself, without loading it.
SaveInfo GameSession::peek(const std::string& path)
{
    SaveInfo out;
    try {
        std::ifstream f(path, std::ios::binary);
        if (!f) return out;
        std::stringstream ss;
        ss << f.rdbuf();
        const std::string bytes = ss.str();
        if (is_snapshot_save(bytes)) {
            const Json h = snapshot_header(bytes);
            const Json& c = h.at("check");
            out.ok = true;
            out.date = c.value("date", "");
            out.team = c.value("teamName", "");
            out.teamId = c.value("team", "");
            out.summary = c.value("summary", "");
            out.config = h.at("options").value("config", "");
            out.day = c.value("day", 0);
            out.commands = h.value("commands", 0);
            return out;
        }
        const Json j = Json::parse(bytes);
        if (j.value("format", "") != "football-proto-save") return out;
        const Json& c = j.at("check");
        out.ok = true;
        out.date = c.value("date", "");
        out.team = c.value("teamName", "");
        out.teamId = c.value("team", "");
        out.summary = c.value("summary", "");
        out.config = j.at("options").value("config", "");
        out.day = c.value("day", 0);
        out.commands = static_cast<int>(j.at("journal").size());
    } catch (...) {
        out.ok = false;
    }
    return out;
}

// M3-M5 commands' replay (split out of the load loop: MSVC's nesting limit)
static bool replay_m3_m5(GameSession& g, const std::string& op, const Json& e)
{
    if (op == "delegate_roster") g.delegate_roster(e.value("area", ""), e.value("toStaff", true));
    else if (op == "claim_waiver") g.claim_waiver(e.value("player", ""), e.value("claim", true));
    else if (op == "ps_sign") g.ps_sign(e.value("player", ""));
    else if (op == "reserve") g.reserve(e.value("player", ""), e.value("list", "ir"), e.value("designate", false));
    else if (op == "set_practice") g.set_practice(e.value("preset", ""));
    else if (op == "talk_to") g.talk_to(e.value("player", ""), e.value("approach", ""));
    else if (op == "meeting") g.meeting(e.value("tone", ""), e.value("why", ""));
    else if (op == "promise") {
        PromiseSpec sp;
        sp.commitment = e.value("commitment", "");
        sp.param = e.value("param", "");
        sp.share = e.value("share", 0.0);
        sp.measure = e.value("measure", "");
        sp.target = e.value("target", 0.0);
        sp.windowGames = e.value("window", 0);
        sp.dueSeason = e.value("due", 0);
        g.promise(e.value("player", ""), sp);
    }
    else if (op == "mentor") g.mentor(e.value("mentee", ""), e.value("mentor", ""));
    else if (op == "name_captains") g.name_captains(e.value("ids", std::vector<std::string>{}));
    else if (op == "owner_ok") g.owner_ok(e.value("player", ""), e.value("guaranteed", 0.0), e.value("years", 0));
    else if (op == "set_practice_week") g.set_practice_week(e.value("week", 0), e.value("preset", ""));
    else if (op == "set_rep_plan") g.set_rep_plan(e.value("plan", ""));
    else if (op == "set_camp_programme") g.set_camp_programme(e.value("programme", ""));
    else if (op == "hire") g.hire(e.value("staff", ""), e.value("role", ""));
    else if (op == "fire") g.fire(e.value("staff", ""));
    else if (op == "set_duty") g.set_duty(e.value("duty", ""), e.value("staff", std::vector<std::string>{}));
    else if (op == "ps_promote") g.ps_promote(e.value("player", ""));
    else if (op == "ps_protect") g.ps_protect(e.value("player", ""), e.value("weeks", 0));
    else if (op == "udfa_bid") g.udfa_bid(e.value("player", ""), e.value("bonus", Money{0}));
    else if (op == "udfa_sign") g.udfa_sign(e.value("player", ""));
    else if (op == "fifth_year_option") g.fifth_year_option(e.value("player", ""), e.value("exercise", false));
    else if (op == "team_option") g.team_option(e.value("player", ""), e.value("exercise", false));
    else if (op == "set_player_tag") g.set_player_tag(e.value("player", ""), e.value("tag", ""));
    else if (op == "three_team_answer") g.three_team_answer(e.value("id", -1), e.value("accept", false));
    else if (op == "propose_three") {
        ThreeTeamDeal d;
        d.teams = e.value("teams", std::vector<std::string>{});
        for (const auto& l : e.value("legs", Json::array())) d.legs.push_back({l.value("asset", ""), l.value("pick", false), l.value("from", ""), l.value("to", "")});
        g.propose_three(d);
    }
    else if (op == "scout_job") {
        ScoutJob j;
        j.type = e.value("type", "");
        j.focus = e.value("focus", "full");
        j.scoutId = e.value("scout", "");
        j.label = e.value("label", "");
        j.players = e.value("players", std::vector<std::string>{});
        j.team = e.value("team", "");
        j.region = e.value("region", "");
        j.rankFrom = e.value("rankFrom", 0);
        j.rankTo = e.value("rankTo", 0);
        j.filters = e.value("filters", Json::object());
        j.prospects = e.value("prospects", true);
        g.scout_job(j);
    }
    else if (op == "scout_auto") g.scout_auto(e.value("on", true));
    else if (op == "shortlist_new") g.shortlist_new(e.value("name", ""));
    else if (op == "shortlist_edit") g.shortlist_edit(e.value("action", ""), e.value("list", 0), e.value("player", ""));
    else if (op == "shortlist_managed") g.shortlist_managed(e.value("list", 0), e.value("who", "me"));
    else return false;
    return true;
}

std::unique_ptr<GameSession> GameSession::load(const std::string& path, std::string& error, const DataDir& dir, std::atomic<int>* day,
                                               const std::atomic<bool>* cancel)
{
    error.clear();
    Json j;
    try {
        std::ifstream f(path, std::ios::binary);
        if (!f) {
            error = "can't open " + path;
            return nullptr;
        }
        std::stringstream ss;
        ss << f.rdbuf();
        const std::string bytes = ss.str();
        if (is_snapshot_save(bytes)) {
            auto s = snapshot_read(bytes, error, dir);
            if (!s) return nullptr;
            // the save checks itself: every player's team, status and ratings, the day and the log length
            const Json h = snapshot_header(bytes);
            if (std::to_string(s->fingerprint()) != h.at("check").value("fingerprint", std::string())) {
                error = "the league came out differently from the save (the save is damaged)";
                return nullptr;
            }
            if (day) day->store(s->w().today);
            return s;
        }
        j = Json::parse(bytes);
    } catch (const std::exception& e) {
        error = std::string("not a save: ") + e.what();
        return nullptr;
    }
    if (j.value("format", "") != "football-proto-save") {
        error = "not a football save";
        return nullptr;
    }
    if (const std::string why = migrate_save(j); !why.empty()) {
        error = why;
        return nullptr;
    }
    std::unique_ptr<GameSession> s;
    try {
        const SessionOptions so = options_from(j.at("options")); // #23 a built team, M7 the setup (older saves: none)
        s = std::make_unique<GameSession>(so, dir);
        const Json& journal = j.at("journal");
        // games played outside the engine come back exactly as played
        for (const auto& e : journal)
            if (e.value("op", "") == "played") {
                SimBoxScore b;
                if (!box_from(e, b)) {
                    error = "a game you played doesn't fit this build's box score (the game has changed since the save)";
                    return nullptr;
                }
                s->played_[b.gameId] = b;
                if (e.contains("boothSaid"))
                    for (const auto& k : e.at("boothSaid")) s->playedSaid_[b.gameId].push_back(k.get<std::string>());
            }
        GameSession* self = s.get();
        if (!s->played_.empty()) {
            s->engine_.mine = [self](const GameRequest& g) { return self->played_.count(g.id) > 0; };
            s->engine_.human = [self](const SimMatch& m) {
                // the booth's season memory from that game, as game day wrote it (booth plan 4a)
                if (const auto it = self->playedSaid_.find(m.request.id); it != self->playedSaid_.end())
                    for (const std::string& k : it->second) self->w().boothSaid[k] = self->w().year.season; // apply_booth_said
                return self->played_.at(m.request.id);
            };
        }
        s->replaying_ = true;
        s->cancel_ = cancel;
        for (const auto& e : journal) {
            if (s->cancelled()) {
                error = "load cancelled";
                return nullptr;
            }
            const std::string op = e.value("op", "");
            if (op != "played" && op != "advance" && op != "fast_forward" && s->w().today != e.value("day", s->w().today)) {
                error = "the save went differently by " + date_label(e.value("day", 0)) + " (the game has changed since it was saved)";
                return nullptr;
            }
            if (day) day->store(s->w().today);
            if (op == "advance") s->run_days(e.at("end").get<int>());
            else if (op == "fast_forward") {
                s->replayEnd_ = e.at("end").get<int>();
                s->fast_forward(e.at("day").get<int>(), e.value("staff", true));
                s->replayEnd_ = -1;
            } else if (op == "choose_team") s->choose_team(e.value("team", ""));
            else if (op == "start_just_hired") s->start_just_hired(e.value("name", std::string("You")));
            else if (op == "set_depth") s->set_depth(e.value("package", ""), e.value("slot", ""), e.value("player", ""));
            else if (op == "clear_depth") s->clear_depth(e.value("package", ""), e.value("slot", ""));
            else if (op == "sign") s->sign_free_agent(e.value("player", ""));
            else if (op == "rebrand") s->rebrand(e.value("identity", Json::object()));
            else if (op == "throwback") s->throwback(e.value("era", -1));
            else if (op == "rebrand_cancel") s->cancel_rebrand();
            else if (op == "budget_move") s->budget_move(e.value("from", ""), e.value("to", ""), e.value("amountM", 0.0));
            else if (op == "budget_ask") s->budget_ask_owner(e.value("area", ""), e.value("amountM", 0.0), e.value("nextShare", 0.0));
            else if (op == "budget_counter") s->budget_accept_counter();
            else if (op == "owner_talk") s->owner_talk(e.value("topic", ""));
            else if (op == "owner_swap") s->owner_swap(e.value("goal", -1), e.value("offer", -1));
            else if (op == "sponsor_take") s->sponsor_take(e.value("index", -1), e.value("area", ""));
            else if (op == "facility_upgrade") s->facility_upgrade(e.value("part", ""));
            else if (op == "facility_renovate") s->facility_renovate(e.value("part", ""));
            else if (op == "ballot_vote") s->ballot_vote(e.value("proposal", ""), e.value("yes", false));
            else if (op == "ballot_override") s->ballot_override(e.value("proposal", ""));
            else if (op == "bundle_answer") s->bundle_answer(e.value("id", -1), e.value("accept", false));
            else if (op == "international_refuse") s->refuse_international(e.value("reason", ""));
            else if (op == "season_tickets_take_over") s->season_tickets_take_over(e.value("you", true));
            else if (op == "set_direction") s->set_direction(e.value("id", ""));
            else if (op == "set_business_priority") s->set_business_priority(e.value("priority", ""), e.value("you", true));
            else if (op == "set_business_lever") s->set_business_lever(e.value("lever", ""), e.value("value", 0.0), e.value("you", true));
            else if (op == "season_ticket_price") s->season_ticket_price(e.value("tier", ""), e.value("index", 1.0));
            else if (op == "commissioner_relocate") s->commissioner_relocate(e.value("team", ""), e.value("city", ""));
            else if (op == "release") s->release(e.value("player", ""));
            else if (op == "set_training") s->set_training(e.value("player", ""), e.value("option", ""), e.value("role", ""));
            else if (op == "apply_training") s->apply_training(e.value("group", ""), e.value("option", ""));
            else if (op == "set_offseason_plan") s->set_offseason_plan(e.value("player", ""), e.value("option", ""), e.value("goal", 0));
            else if (op == "apply_offseason_plan") s->apply_offseason_plan(e.value("group", ""), e.value("option", ""), e.value("goal", 0));
            else if (op == "offseason_plan_talk") s->offseason_plan_talk(e.value("player", ""), e.value("approach", ""));
            else if (op == "set_camp_theme") s->set_camp_theme(e.value("theme", ""));
            else if (op == "name_battle") s->name_battle(e.value("package", ""), e.value("slot", ""), e.value("players", std::vector<std::string>{}));
            else if (op == "drop_battle") s->drop_battle(e.value("package", ""), e.value("slot", ""));
            else if (op == "accept_offer") s->accept_offer(e.value("id", -1));
            else if (op == "reject_offer") s->reject_offer(e.value("id", -1));
            else if (op == "todo_accept") s->todo_accept(e.value("id", -1));
            else if (op == "todo_delegate") s->todo_delegate(e.value("id", -1));
            else if (op == "preseason_book_game") s->preseason_book_game(e.value("week", 0), e.value("opponent", ""), e.value("home", true));
            else if (op == "preseason_cancel_game") s->preseason_cancel_game(e.value("week", 0));
            else if (op == "preseason_book_joint") s->preseason_book_joint(e.value("partner", ""), e.value("host", true));
            else if (op == "preseason_cancel_joint") s->preseason_cancel_joint(e.value("partner", ""));
            else if (op == "preseason_no_joint") s->preseason_no_joint();
            else if (op == "preseason_delegate") s->preseason_delegate();
            else if (op == "set_depth_at") s->set_depth_at(e.value("package", ""), e.value("slot", ""), e.value("rank", 0), e.value("player", ""));
            else if (op == "blank_depth") s->blank_depth(e.value("package", ""), e.value("slot", ""), e.value("rank", 0));
            else if (op == "delegate_depth") s->delegate_depth(e.value("toHeadCoach", true));
            else if (op == "set_actives") s->set_actives(e.value("ids", std::vector<std::string>{}));
            else if (op == "delegate_actives") s->delegate_actives(e.value("toHeadCoach", true));
            else if (op == "cover_answer") s->cover_answer(e.value("id", -1), e.value("choice", ""));
            else if (op == "staff_answer") s->staff_answer(e.value("id", -1), e.value("choice", ""));
            else if (op == "depth_cover_once") s->depth_cover_once();
            else if (op == "delegate_cover") s->delegate_cover(e.value("toStaff", true));
            else if (replay_m3_m5(*s, op, e)) {}
            else if (op == "delegate_free_agency") s->delegate_free_agency(e.value("toStaff", true));
            else if (op == "discipline_answer") s->discipline_answer(e.value("id", -1), e.value("choice", ""), e.value("fine", Money(0)), e.value("quarters", 0), e.value("games", 0), e.value("reason", ""));
            else if (op == "delegate_discipline") s->delegate_discipline(e.value("mode", "ask"));
            else if (op == "code_set") s->code_set(e.value("kind", ""), e.value("offence", 1), e.value("fine", Money(0)), e.value("quarters", 0), e.value("games", 0));
            else if (op == "code_fill") s->code_fill(e.value("kind", ""));
            else if (op == "code_head_coach") s->code_head_coach();
            else if (op == "job_interest") s->job_interest(e.value("team", ""));
            else if (op == "job_interview") s->job_interview(e.value("id", -1), e.value("answers", std::map<std::string, std::string>{}));
            else if (op == "job_accept") s->job_accept(e.value("id", -1), std::stoll(e.value("salary", std::string("0"))));
            else if (op == "job_decline") s->job_decline(e.value("id", -1));
            else if (op == "job_approach") s->job_approach(e.value("id", -1), e.value("answer", ""));
            else if (op == "job_sit_out") s->job_sit_out(e.value("out", true));
            else if (op == "retire") s->retire();
            else if (op == "rework") s->rework(e.value("player", ""), std::stoll(e.value("raise", std::string("0"))), std::stoll(e.value("guarantee", std::string("0"))), std::stoll(e.value("cut", std::string("0"))));
            else if (op == "restructure") s->restructure_deal(e.value("player", ""), std::stoll(e.value("amount", std::string("0"))), e.value("voidYears", 0));
            else if (op == "set_plan") s->set_plan(plan_from(e));
            else if (op == "decide_expiring") s->decide_expiring_contract(e.value("player", ""), e.value("choice", ""));
            else if (op == "offer_extension") s->offer_extension(e.value("player", ""), offer_from(e));
            else if (op == "fa_offer") s->fa_offer(e.value("player", ""), offer_from(e));
            else if (op == "fa_withdraw") s->fa_withdraw(e.value("player", ""));
            else if (op == "fa_visit") s->fa_visit(e.value("player", ""));
            else if (op == "draft_next") s->draft_next();
            else if (op == "draft_to_mine") s->draft_to_mine();
            else if (op == "draft_pick") s->draft_pick(e.value("player", ""));
            else if (op == "set_social_line") s->set_social_line(e.value("line", ""));
            else if (op == "set_community_programme") s->set_community_programme(e.value("choice", ""));
            else if (op == "follow") s->follow(e.value("id", ""));
            else if (op == "unfollow") s->unfollow(e.value("id", ""));
            else if (op == "follow_remind") s->follow_remind(e.value("id", ""), e.value("days", 0));
            else if (op == "follow_shortlists") s->follow_shortlists(e.value("on", false));
            else if (op == "news_filters") s->set_news_filters(prefs_from(e.value("prefs", Json::object())));
            else if (op == "news_reset") s->reset_news();
            else if (op == "news_mute") s->mute_headlines(e.value("groups", std::vector<std::string>{}));
            else if (op == "board_tier") s->board_tier(e.value("player", ""), e.value("tier", 0));
            else if (op == "board_pin") s->board_pin(e.value("player", ""), e.value("on", false));
            else if (op == "board_dont_draft") s->board_dont_draft(e.value("player", ""), e.value("on", false));
            else if (op == "scout_review_answer") s->scout_review_answer(e.value("scout", ""), e.value("action", ""));
            else if (op == "scout_review_accept") s->scout_review_accept();
            else if (op == "propose_trade") {
                std::string r;
                s->propose_trade(proposal_from(e), r);
            } else if (op != "played") {
                error = "unknown command in the save: " + op;
                return nullptr;
            }
            if (s->stop_request.load() || s->cancelled()) {
                error = s->cancelled() ? "load cancelled" : "load stopped";
                return nullptr;
            }
        }
        s->replaying_ = false;
        s->cancel_ = nullptr;
        s->engine_.mine = nullptr;
        s->engine_.human = nullptr;
        s->played_.clear();
        s->journal_ = journal;
        const Json& c = j.at("check");
        if (s->w().today != c.value("day", -1) || s->w().log.size() != c.value("log", std::size_t{0}) ||
            std::to_string(s->fingerprint()) != c.value("fingerprint", std::string())) {
            error = "the league came out differently from the save (the game has changed since " + c.value("date", std::string("then")) +
                    " was saved)";
            return nullptr;
        }
        if (day) day->store(s->w().today);
        return s;
    } catch (const std::exception& e) {
        error = std::string("load failed: ") + e.what();
        return nullptr;
    }
}

} // namespace fmgmt
