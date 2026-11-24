// The game session (ui-prototype milestone 3): see game_session.h.

#include "footballmgmt/game_session.h"

#include <algorithm>
#include <cstdio>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/roster.h"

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

} // namespace

GameSession::GameSession(const SessionOptions& opt, const DataDir& dir) : opt_(opt), dir_(dir)
{
    fr_ = std::make_unique<Franchise>(dir_, LeagueGenOptions{opt.config, opt.seed});
    team_ = opt.team.empty() ? w().L.teams.front().id : opt.team;
    bool known = false;
    for (const auto& t : w().L.teams) known = known || t.id == team_;
    if (!known) throw DataError("unknown team " + team_);
    engine_.fast = opt.fast;
    engine_.threads = opt.threads;
    if (opt.simGames) engine_.install(w());
    w().tradeGate = [this](World& world, const TradeProposal& t) { return gate(world, t); };
    logCursor_ = w().log.size();
    for (const Player* p : w().on_team(team_, Status::Roster))
        if (w().injured(*p)) hurt_.insert(p->id);
    stop_ = {StopKind::Start, w().today, false, day_name(w().today) + ": your league begins (" + w().L.team(team_).fullName + ")"};
}

GameSession::~GameSession()
{
    if (fr_) {
        SimEngine::uninstall(w());
        w().tradeGate = nullptr;
    }
}

// ---------------------------------------------------------------- stops

Stop GameSession::stop_on(int day, bool lookahead) const
{
    const World& W = w();
    // Hard stops first (major events)
    // (the next league year's dates aren't resolved until it begins: its first day is free agency's opening)
    if (day == W.year.nextStart || has_event(W, day, "league_year")) return {StopKind::FreeAgency, day, true, day_name(day) + ": free agency opens (major event)"};
    if (has_event(W, day, "draft")) return {StopKind::Draft, day, true, day_name(day) + ": the draft (major event)"};
    if (has_event(W, day, "cutdown")) return {StopKind::Cutdown, day, true, day_name(day) + ": cut-down to 53 (major event)"};
    if (day == W.year.tradeDeadline) return {StopKind::TradeDeadline, day, true, day_name(day) + ": trade deadline (major event)"};
    if (!W.year.playoffRounds.empty() && day == W.year.playoffRounds.front()) return {StopKind::Playoffs, day, true, day_name(day) + ": the playoffs (major event)"};
    if (!W.year.playoffRounds.empty() && day == W.year.playoffRounds.front() + 1) return {StopKind::SeasonOver, day, false, day_name(day) + ": season review"};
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
    out.push_back("Your staff handle practice, injuries, waivers, contracts and roster moves on the way");
    out.push_back("Next stop: " + s.label);
    return out;
}

std::string GameSession::choose_team(const std::string& teamId)
{
    if (stop_.kind != StopKind::Start) return "your team is chosen when the league begins";
    bool known = false;
    for (const auto& t : w().L.teams) known = known || t.id == teamId;
    if (!known) return "unknown team " + teamId;
    team_ = teamId;
    hurt_.clear();
    for (const Player* p : w().on_team(team_, Status::Roster))
        if (w().injured(*p)) hurt_.insert(p->id);
    stop_.label = day_name(w().today) + ": your league begins (" + w().L.team(team_).fullName + ")";
    return "";
}

Stop GameSession::advance()
{
    stop_request = false;
    last_sim.clear();
    const int from = w().today;
    const std::size_t staffBefore = staffLog_.size();
    const int gamesBefore = engine_.gamesPlayed;
    const std::size_t resultsBefore = w().season.results.size();
    Stop s;
    for (int guard = 0; guard < 800; ++guard) {
        fr_->advance_day();
        after_day();
        new_year_if_due();
        s = stop_on(w().today, false);
        if (s.kind != StopKind::None) break;
        if (stop_request.exchange(false)) {
            s = {StopKind::None, w().today, false, day_name(w().today) + ": stopped"};
            break;
        }
    }
    stop_ = s;
    last_sim.push_back(std::to_string(w().today - from) + " days: " + date_label(from) + " to " + date_label(w().today));
    if (opt_.simGames && engine_.gamesPlayed > gamesBefore) last_sim.push_back(std::to_string(engine_.gamesPlayed - gamesBefore) + " games played by the sim");
    else if (w().season.results.size() > resultsBefore) last_sim.push_back(std::to_string(w().season.results.size() - resultsBefore) + " games (placeholder results)");
    if (staffLog_.size() > staffBefore) last_sim.push_back(std::to_string(staffLog_.size() - staffBefore) + " moves by your staff (see the staff log)");
    return s;
}

Stop GameSession::fast_forward(int day)
{
    // Every decision goes to the staff on the way
    for (auto& o : offers_)
        if (o.open) resolve_offer(o, o.staffAccept, "staff (fast-forward)");
    for (auto& t : todos_)
        if (t.open) { t.open = false; t.outcome = "handled by staff (fast-forward)"; }
    const int from = w().today;
    stop_request = false;
    while (w().today < day && !stop_request.exchange(false)) {
        fr_->advance_day();
        after_day();
        new_year_if_due();
        for (auto& o : offers_)
            if (o.open) resolve_offer(o, o.staffAccept, "staff (fast-forward)");
        for (auto& t : todos_)
            if (t.open && t.kind != "trade_offer") { t.open = false; t.outcome = "handled by staff (fast-forward)"; }
    }
    Stop s = stop_on(w().today, false);
    if (s.kind == StopKind::None) s = {StopKind::None, w().today, false, day_name(w().today)};
    stop_ = s;
    last_sim = {std::to_string(w().today - from) + " days fast-forwarded: staff made every decision"};
    return s;
}

// ---------------------------------------------------------------- the day's bookkeeping

void GameSession::new_year_if_due()
{
    // The day loop begins a league year as its first day starts; the session begins it as soon as that day is
    // today, so the stop there (free agency's opening) already shows the new year's dates and schedule.
    if (w().today >= w().year.nextStart) begin_league_year(w(), w().year.season + 1);
}

void GameSession::note(const std::string& text) { staffLog_.push_back({w().today, text}); }

void GameSession::add_todo(TodoItem item)
{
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
    World& W = w();
    const int today = W.today; // the day just played has moved on: `today` is the next day
    // Your staff's moves (transactions logged for your team)
    for (; logCursor_ < W.log.size(); ++logCursor_) {
        const Transaction& t = W.log[logCursor_];
        // the staff's decisions only (roster, contract and depth moves; not what happened to the players)
        static const std::set<std::string> decisions = {"waive", "claim", "trade", "trade_acquire", "tender", "tag", "untag", "tag_extension", "restructure",
                                                        "room_extension", "core_extension", "extension", "front_load", "promote", "poach", "protect", "futures",
                                                        "elevate", "activate", "position_change", "fifth_year_option", "offer_sheet", "offer_sheet_matched",
                                                        "offer_sheet_not_matched", "verbal_agreement", "udfa", "cut", "draft"};
        auto starts = [&](const char* p) { return t.kind.rfind(p, 0) == 0; };
        if (t.teamId != team_ || !(decisions.count(t.kind) || starts("reserve_") || starts("sign") || starts("release") || starts("draft"))) continue;
        std::string line = t.line;
        if (line.empty()) {
            const Player* p = t.playerId.empty() ? nullptr : W.player(t.playerId);
            line = t.kind + (p ? " " + p->position + " " + p->name() : "") + (t.detail.empty() ? "" : " (" + t.detail + ")");
        }
        staffLog_.push_back({t.day, line});
    }
    // New injuries on your roster (FYI)
    std::set<std::string> now;
    for (const Player* p : W.on_team(team_, Status::Roster))
        if (W.injured(*p)) now.insert(p->id);
    for (const Player* p : W.on_team(team_, Status::Reserve))
        if (W.files.at(p->id).injuryGames > 0) now.insert(p->id);
    for (const auto& id : now)
        if (!hurt_.count(id)) {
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
    for (auto& t : todos_) // an injury FYI closes when he's back
        if (t.open && t.kind == "injury" && !now.count(t.playerId)) { t.open = false; t.outcome = "back from injury"; }
    // Offers that waited too long: the staff decide
    for (auto& o : offers_)
        if (o.open && delegated_.count("trade_offer")) resolve_offer(o, o.staffAccept, "staff (delegated)");
        else if (o.open && today - o.day >= opt_.offerDays) resolve_offer(o, o.staffAccept, "staff (no answer in " + std::to_string(opt_.offerDays) + " days)");
    // Old FYIs close themselves after a week
    for (auto& t : todos_)
        if (t.open && !t.decision && today - t.created > 7) { t.open = false; t.outcome = "expired"; }
}

bool GameSession::gate(World& W, const TradeProposal& t)
{
    if (userTrade_) return true;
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
        return {g.week, day, g.home == team_ ? g.away : g.home, g.home == team_};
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
    const std::string err = set_depth_override(w(), team_, package, slot, playerId);
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::clear_depth(const std::string& package, const std::string& slot)
{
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
    if (to != 0) return "only the starter can be set (move a player to the top)";
    const std::string id = s->second[static_cast<std::size_t>(from)]; // a copy: set_depth rebuilds the chart
    return set_depth(package, slot, id);
}

std::string GameSession::sign_free_agent(const std::string& playerId)
{
    const std::string err = sign_player(w(), team_, playerId, Status::Roster, "sign");
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::release(const std::string& playerId)
{
    const std::string err = release_player(w(), team_, playerId, "released by the GM");
    if (err.empty()) build_depth_chart(w(), team_);
    return err;
}

std::string GameSession::accept_offer(int offerId)
{
    for (auto& o : offers_)
        if (o.id == offerId) return resolve_offer(o, true, "you");
    return "no such offer";
}

std::string GameSession::reject_offer(int offerId)
{
    for (auto& o : offers_)
        if (o.id == offerId) return resolve_offer(o, false, "you");
    return "no such offer";
}

TradeValuation GameSession::propose_trade(TradeProposal proposal, std::string& result)
{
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
    for (auto& t : todos_) {
        if (t.id != itemId) continue;
        if (!t.open) return "already closed";
        if (t.kind == "trade_offer")
            for (auto& o : offers_)
                if (o.id == t.offerId) return resolve_offer(o, o.staffAccept, "you (staff recommendation)");
        t.open = false;
        t.outcome = t.decision ? "accepted: " + t.recommendation : "seen";
        return "";
    }
    return "no such item";
}

std::string GameSession::todo_delegate(int itemId)
{
    for (auto& t : todos_) {
        if (t.id != itemId) continue;
        delegated_.insert(t.kind);
        if (!t.open) return "";
        if (t.kind == "trade_offer")
            for (auto& o : offers_)
                if (o.id == t.offerId) return resolve_offer(o, o.staffAccept, "staff (delegated)");
        t.open = false;
        t.outcome = "delegated: " + t.recommendation;
        return "";
    }
    return "no such item";
}

} // namespace fmgmt
