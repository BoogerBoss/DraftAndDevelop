// AI GM contract work (MG18): staying cap-legal, tags, options, honours, and stand-ins for re-signing
// and free agency until negotiation (MG20) and free agency (MG21) replace them. Every move goes through
// the same calls a user makes (contracts.h, roster.h).
#include <algorithm>
#include <cmath>
#include <cstdio>

#include <set>

#include "footballmgmt/audit.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/cap_planner.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/trades.h"

namespace fmgmt {

namespace {
// $1 this season in base-season dollars (#183): saving scores keep pace with a cap that grows with revenue
double base_dollars(const World& w)
{
    const int s = cap_season(w);
    return static_cast<double>(league_cap(w, w.figures.baseSeason)) / static_cast<double>(std::max<Money>(1, league_cap(w, s)));
}
} // namespace


namespace {

std::string pos_key(const Player& p)
{
    if (p.group == "ST") return p.position;
    if (p.group == "OL") return p.position == "LT" || p.position == "RT" ? "OT" : "IOL"; // MG24P
    return p.group;
}


// What a trade takes off the books this season: the cap hit less the proration that accelerates.
Money trade_saving(const World& w, const Contract& c, int s)
{
    Money m = cap_hit(w, c, s);
    for (const auto& y : c.years)
        if (y.season >= s && (y.season == s || w.today < day_number(s, 6, 1))) m -= y.proration;
    return m;
}

// Last resort when releases free nothing: send one contract to the team with the most room. A partner that
// values the player takes him for nothing; failing that the team with the most room takes him with the
// dumping team's latest pick attached.
bool dump_for_cap(World& w, const std::string& team, const std::string& only = "")
{
    const int s = cap_season(w);
    std::vector<std::pair<double, std::string>> cands, bySave;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        auto c = w.contracts.find(p->id);
        if (c == w.contracts.end() || w.files.at(p->id).poachedLockUntil > w.today || (!only.empty() && p->id != only)) continue;
        const Money save = trade_saving(w, c->second, s);
        if (save <= 3 * minimum_salary(w, 0, s)) continue; // big enough to sit in the top 51 and outweigh a player coming back
        cands.push_back({w.value(*p, team) - static_cast<double>(save) / 1.5e6 * base_dollars(w), p->id});
        bySave.push_back({-static_cast<double>(save), p->id});
    }
    std::sort(cands.begin(), cands.end());
    std::sort(bySave.begin(), bySave.end()); // the forced pass moves the biggest saving
    std::vector<std::pair<Money, std::string>> partners;
    for (const auto& o : w.L.teams)
        if (o.id != team) partners.push_back({cap_room(w, o.id, s), o.id});
    std::sort(partners.rbegin(), partners.rend());
    // picks to attach: the latest late-rounder, then the earliest pick (a real sweetener)
    const DraftPick *late = nullptr, *early = nullptr;
    for (const auto& pk : w.picks)
        if (pk.owner == team && pk.usedOn.empty() && pk.year >= w.upcoming_draft_year() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts) {
            if (!late || pk.round > late->round || (pk.round == late->round && pk.year > late->year)) late = &pk;
            if (!early || pk.round < early->round || (pk.round == early->round && pk.year < early->year)) early = &pk;
        }
    // passes: no pick, a late pick, the best pick (each needing the partner's yes); last, any team with room takes
    // the cheapest player with the best pick (the league requires compliance: inference #166)
    // #40 A1: a trade the cap planner chose (one named contract) needs the partner's yes; only the any-contract last resort is forced
    // pass 4 (last resort of last resort): the forced dump without the star floor, so a team always gets compliant
    for (int pass = 0; pass < (only.empty() ? 5 : 3); ++pass)
        for (std::size_t i = 0; i < cands.size() && i < 5; ++i)
            for (const auto& [room, o] : partners) {
                TradeProposal tp;
                tp.from = team;
                tp.to = o;
                tp.fromPlayers = {(pass >= 3 ? bySave : cands)[i].second};
                tp.kind = "cap_dump";
                const DraftPick* pk = pass == 1 ? late : pass >= 2 ? early : nullptr;
                if (pass > 0 && pass < 4 && !pk) continue; // the very last pass goes without a sweetener if the team has none
                if (pk) tp.fromPicks = {pk->id};
                if (pass >= 3) {
                    // a full roster (just after the draft): the partner sends back its cheapest, least valuable player
                    const Player* back = nullptr;
                    for (const Player* p : w.on_team(o, Status::Roster)) {
                        auto c = w.contracts.find(p->id);
                        if (c == w.contracts.end() || cap_hit(w, c->second, s) > 2 * minimum_salary(w, 0, s)) continue;
                        if (!back || w.value(*p, o) < w.value(*back, o)) back = p;
                    }
                    if (back && !check_trade(w, tp).empty()) tp.toPlayers = {back->id};
                }
                if (!check_trade(w, tp).empty()) continue;
                if (pass < 3 && !evaluate_trade(w, o, tp).accept) continue;
                // #40 (#9 star floor): no compliance dump, forced or agreed, sends a star away for a package under half of him
                if (pass < 4 && (evaluate_trade(w, team, tp).reason == "star_floor" || (pass == 3 && evaluate_trade(w, o, tp).reason == "star_floor"))) continue;
                return execute_trade(w, tp).empty();
            }
    return false;
}

} // namespace

bool ai_make_cap_room(World& w, const std::string& team, Money need, bool allowRelease)
{
    // #40 A1: no fixed restructure -> cut -> trade order. The cap planner prices every move that frees room this season
    // over four seasons (a restructure's later cost weighed by how tight those seasons already are); the best price per
    // dollar freed goes first, then the next, until the team fits. A restructure converts only what is still needed.
    const int s = cap_season(w);
    std::set<std::string> failed;
    for (int guard = 0; guard < 60 && cap_room(w, team, s) < need; ++guard) {
        const Money shortBy = need - cap_room(w, team, s);
        std::vector<CapMove> moves = price_cap_moves(w, team);
        auto perDollar = [](const CapMove& m) { return m.price / std::max(0.05, -static_cast<double>(m.capChange[0]) / 1e6); };
        std::stable_sort(moves.begin(), moves.end(), [&](const CapMove& a, const CapMove& b) { return perDollar(a) > perDollar(b); });
        bool done = false;
        for (const CapMove& m : moves) {
            const std::string key = m.kind + "|" + m.playerId + "|" + std::to_string(m.voidYears);
            if (m.capChange[0] >= 0 || failed.count(key)) continue;
            if (m.kind != "restructure" && m.kind != "pay_cut" && !allowRelease) continue;
            std::string err;
            if (m.kind == "restructure") {
                // only what's still needed: amount x (1 - 1/spread) frees shortBy this season (at least $0.5M)
                const Money n = std::max(2, m.spread);
                const Money want = std::max<Money>(500000, (shortBy * n + n - 2) / (n - 1));
                const Money amt = std::min(m.amount, (want + 9999) / 10000 * 10000);
                err = restructure(w, team, m.playerId, amt, m.voidYears);
            } else if (m.kind == "pay_cut") { // #40: he may say no (the team's read isn't his answer)
                Rework r;
                r.payCut = m.amount;
                err = rework_contract(w, team, m.playerId, r);
            } else if (m.kind == "release") {
                err = release_player(w, team, m.playerId, "cap room");
            } else if (m.kind == "release_june1") {
                err = designate_post_june1(w, team, m.playerId);
                if (err.empty()) err = release_player(w, team, m.playerId, "cap room (June 1 designation)");
            } else if (m.kind == "trade") {
                err = dump_for_cap(w, team, m.playerId) ? "" : "no taker";
            }
            if (err.empty()) {
                done = true;
                break;
            }
            failed.insert(key);
        }
        // nothing priced worked (a roster of guaranteed rookie deals): trade away whichever contract a partner takes
        if (!done && !(allowRelease && dump_for_cap(w, team))) return false;
    }
    return cap_room(w, team, s) >= need;
}

// Moves up to `budget` of a deal's later base salaries into this season (never below a year's minimum or its
// guarantee; not void or option years). Returns what moved.
Money front_load_contract(World& w, const std::string& id, Money budget)
{
    const int s = cap_season(w);
    auto cit = w.contracts.find(id);
    if (cit == w.contracts.end() || budget <= 0) return 0;
    Contract& c = cit->second;
    if (c.vetBenefit) return 0; // AV5 fix: a benefit deal counts only the minimum this season; moving base into it would hide it from the cap
    ContractYear* now = c.year(s);
    if (!now || now->isVoid) return 0;
    Money take = 0;
    for (auto it = c.years.rbegin(); it != c.years.rend() && take < budget; ++it) {
        if (it->season <= s || it->isVoid || it->option) continue;
        const Money floor = std::max(minimum_salary(w, w.files.count(id) ? w.files.at(id).credited : 0, it->season), it->guaranteed); // never below the guarantee
        const Money can = std::max<Money>(0, it->base - floor);
        const Money mv = std::min<Money>(can, budget - take);
        it->base -= mv;
        take += mv;
    }
    if (take <= 0) return 0;
    now->base += take;
    char buf[96];
    std::snprintf(buf, sizeof buf, "front-loaded $%.1fM into this season", static_cast<double>(take) / 1e6);
    w.log_tx(c.teamId, "front_load", id, buf);
    return take;
}

// MG24P: a team well under the cap before camp front-loads its multi-year veteran deals; #40 A1: only when the cap
// planner prices it well (this season's spare room is cheap, later seasons' room dearer; cash still owed to reach the
// floor is nearly free).
int ai_front_load(World& w)
{
    const int s = cap_season(w);
    const Money cap = league_cap(w, s);
    const double minPrice = w.valuationData.at("capPlanner").value("frontLoadMinPrice", 0.0);
    int moved = 0;
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "contracts")) continue; // M3: yours
        const Money room = cap_room(w, t.id, s);
        // #17: a flat year ahead (the staff's read): bank more room now (rollover carries it into the tight year)
        const bool flatAhead = cap_outlook(w, t.id, s + 1) == "flat";
        seat_count(w, flatAhead ? "cap:flatTeams" : "cap:otherTeams"); // the soak: front-loading before flat years
        const double use = flatAhead ? std::max(w.market.frontLoadUseShare, w.businessData.at("capEconomy").at("planning").value("flatUseShare", 1.0))
                                                                : w.market.frontLoadUseShare;
        double budget = (static_cast<double>(room) - w.market.frontLoadRoomShare * static_cast<double>(cap)) * use;
        // #17: the block's last season and the floor will be missed: front-load the gap (cash paid inside the block)
        if (const FloorTracker f = floor_tracker(w, t.id); f.last == s && f.floor > f.cashSoFar + f.dueThisSeason)
            budget = std::max(budget, std::min(static_cast<double>(room), static_cast<double>(f.floor - f.cashSoFar - f.dueThisSeason) * 1.02));
        if (budget <= 0) continue;
        std::vector<std::pair<Money, std::string>> deals;
        for (const auto& [id, c] : w.contracts)
            if (c.teamId == t.id && (c.kind == "veteran" || c.kind == "extension")) deals.push_back({c.apy(), id});
        std::sort(deals.rbegin(), deals.rend());
        for (const auto& [apy, id] : deals) {
            if (budget < 100000) break;
            const CapMove m = price_front_load(w, t.id, id, static_cast<Money>(budget));
            if (m.amount <= 0 || m.price < minPrice) continue;
            const Money take = front_load_contract(w, id, m.amount);
            if (take <= 0) continue;
            budget -= static_cast<double>(take);
            ++moved;
            seat_count(w, flatAhead ? "cap:flatMoves" : "cap:otherMoves");
        }
    }
    return moved;
}

// #10's dead-weight channel, built by #40 A1: at the new league year an AI team releases players its audit marks as
// dead weight (paid well over their market, projected below a starter) when the cap planner prices the release above
// deadWeightMinPrice; a June-1 designation when splitting the dead money prices better (2 a season, the rule).
int ai_dead_weight_cuts(World& w)
{
    const double minPrice = w.valuationData.at("capPlanner").value("deadWeightMinPrice", 0.0);
    int cuts = 0;
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "contracts")) continue; // M3: yours
        const std::vector<std::string> dead = roster_audit(w, t.id).deadWeight;
        for (const auto& id : dead) {
            const CapMove* best = nullptr;
            const CapMove* cut = nullptr;
            const std::vector<CapMove> moves = price_cap_moves(w, t.id);
            for (const auto& m : moves) {
                if (m.playerId == id && (m.kind == "release" || m.kind == "release_june1") && (!best || m.price > best->price)) best = &m;
                if (m.playerId == id && m.kind == "pay_cut") cut = &m;
            }
            if (!best || best->price < minPrice) continue;
            // #40: dead weight is asked to take less first; if he says yes he stays (at the new pay), if no he's released
            if (cut) {
                Rework r;
                r.payCut = cut->amount;
                if (rework_contract(w, t.id, id, r).empty()) continue;
            }
            std::string err;
            if (best->kind == "release_june1") err = designate_post_june1(w, t.id, id);
            if (err.empty()) err = release_player(w, t.id, id, best->kind == "release_june1" ? "dead weight (June 1 designation)" : "dead weight");
            cuts += err.empty();
        }
    }
    return cuts;
}

void ai_cap_compliance(World& w)
{
    for (const auto& t : w.L.teams)
        if (!staff_hold(w, t.id, "cap")) ai_make_cap_room(w, t.id, 0); // yours: the staff pop-up holds Continue while you're over
}

void ai_tags(World& w)
{
    const int s = cap_season(w);
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "contracts")) continue; // M3: yours
        // tuning (Rob, 2026-11-21): a premium star first (his tag may run to premium.tagMultiplier x his market
        // value), then the best other young star (fair value only)
        const Json& P = w.negotiationData.at("starRetention").at("premium");
        Player* best = nullptr;
        bool bestPremium = false;
        for (const auto& [id, c] : w.contracts) {
            if (c.teamId != t.id || c.last_real_season() != s || c.kind == "practice_squad") continue;
            Player* p = w.player(id);
            if (!p) continue;
            const bool prem = premium_star(w, t.id, *p);
            const double seen = seen_overall(w, t.id, *p); // #40: the team's view, never the truth
            if (!prem && (seen < 82 || p->age > 30)) continue;
            if (!best || (prem && !bestPremium) || (prem == bestPremium && seen > seen_overall(w, t.id, *best))) { best = p; bestPremium = prem; }
        }
        if (!best) continue;
        // #40 A3: tags by price. A year at the tag amount priced by the cap planner; a premium star may cost more
        // (premiumTagMargin). Exclusive for a quarterback it can't risk losing; transition when the franchise tag prices
        // badly but matching rights are enough.
        const Json& X = w.valuationData.at("expiring");
        const double margin = bestPremium ? X.value("premiumTagMargin", 15.0) : X.value("tagMargin", 3.0);
        auto price = [&](const char* kind) { return price_deal(w, t.id, *best, tag_amount_for(w, best->id, kind), 1, s + 1); };
        // a tag is a one-year tender that can't be restructured: the club tags only what next year's cap can carry,
        // short by at most tagRoomShort of the cap (cleared by ordinary moves). Without this a repeat tag ($200M+)
        // ended in a forced dump of the star days later (group 9 soak, NSH 2037, LA 2042, LV 2045, DC 2046).
        const Money room = cap_room(w, t.id, s + 1);
        const Money shortOk = static_cast<Money>(X.value("tagRoomShort", 0.05) * static_cast<double>(cap_limit(w, t.id, s + 1)));
        // and only up to a multiple of his market value in the team's eyes (Rob, 2026-11-21: a premium star's tag at
        // most premium.tagMultiplier x it; another star's at most starRetention.limitMultiplier x). A repeat tag grows
        // 44 % a year while the cap grows about 5 %, so this is where the club stops tagging and deals or lets him go.
        const Json& SR = w.negotiationData.at("starRetention");
        const double valueLimit = bestPremium ? P.value("tagMultiplier", 1.6) : SR.value("limitMultiplier", 1.25);
        const Money worth = market_apy_at(w, *best, s + 1, seen_overall(w, t.id, *best));
        auto fits = [&](const char* kind) {
            const Money amt = tag_amount_for(w, best->id, kind);
            return amt <= room + shortOk && static_cast<double>(amt) <= valueLimit * static_cast<double>(worth);
        };
        auto ok = [&](const char* kind) { return fits(kind) && price(kind) >= -margin; };
        std::string kind;
        if (best->group == "QB" && seen_overall(w, t.id, *best) >= X.value("exclusiveFrom", 85) && ok("exclusive")) kind = "exclusive";
        else if (ok("franchise")) kind = "franchise";
        else if (ok("transition")) kind = "transition";
        if (kind.empty()) continue;
        // the decision is recorded first: the tag replaces the expiring contract
        if (decide_expiring(w, t.id, best->id, "tag").empty() && !apply_tag(w, t.id, best->id, kind).empty()) w.teams.at(t.id).expiringDecisions.erase(best->id);
    }
}

void ai_fifth_year_options(World& w, const std::string& only)
{
    const int s = cap_season(w);
    for (auto& [id, c] : w.contracts) {
        if (!c.fifthYearOption || c.optionDecided || s - c.first_season() != 3) continue;
        if (!only.empty() && c.teamId != only) continue;
        if (staff_hold(w, c.teamId, "contracts")) { // the staff pop-up (Rob 2026-12-12): left to you, an option not exercised lapses
            exercise_fifth_year_option(w, c.teamId, id, false);
            w.log_tx(c.teamId, "option_lapsed", id, "fifth-year option not exercised by the deadline: it lapsed");
            continue;
        }
        const Player* p = w.player(id);
        if (!p) continue;
        const Money amt = fifth_year_option_amount(w, id);
        // #40 A4: the option by the team's view and the planner: a year at the option amount in the option season
        const bool yes = price_deal(w, c.teamId, *p, amt, 1, c.last_real_season() + 1) >= -w.valuationData.at("expiring").value("optionMargin", 3.0);
        exercise_fifth_year_option(w, c.teamId, id, yes);
    }
}

void award_honours(World& w)
{
    const Json j = w.dir.load("league/honours.json");
    const int season = w.year.season, minGames = j.value("minGames", 8);
    // M6 fix: a season the sim played is honoured by its measured WAR (analytics.h, B6), as honours.json says once the
    // sim keeps real stats; the production line is a placeholder, read only for a season without the sim's numbers or
    // a position WAR doesn't measure. Under minGames: out of the running.
    const auto warSeason = w.analytics.war.find(season);
    const std::map<std::string, float>* war = warSeason != w.analytics.war.end() && !warSeason->second.empty() ? &warSeason->second : nullptr;
    bool byWar = false; // set per group by top()
    auto score = [&](const std::string& id) {
        const SeasonLine* l = w.files.at(id).line_of(season);
        if (!l || l->gamesActive < minGames) return -1e9;
        if (!byWar) return l->production;
        const auto it = war->find(id);
        return it == war->end() ? -1e8 : static_cast<double>(it->second); // too few snaps to be measured: behind those who were
    };
    std::map<std::string, std::vector<std::string>> byKey, byKeyConf;
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || !w.files.count(p.id) || !w.files.at(p.id).line_of(season)) continue;
        byKey[pos_key(p)].push_back(p.id);
        byKeyConf[w.L.team(p.teamId).conferenceId + "/" + pos_key(p)].push_back(p.id);
    }
    auto top = [&](std::vector<std::string> v, int n) {
        byWar = war && std::any_of(v.begin(), v.end(), [&](const std::string& id) { return war->count(id) > 0; });
        std::stable_sort(v.begin(), v.end(), [&](const std::string& a, const std::string& b) { return score(a) > score(b); });
        if (static_cast<int>(v.size()) > n) v.resize(static_cast<std::size_t>(n));
        return v;
    };
    for (auto it = j.at("proBowlPerConference").begin(); it != j.at("proBowlPerConference").end(); ++it)
        for (const auto& c : w.L.conferences)
            for (const auto& id : top(byKeyConf[c.id + "/" + it.key()], it.value().get<int>())) {
                PlayerFile& f = w.file(id);
                f.proBowls++;
                f.line(season, "").proBowl = 1;
                w.log_tx(w.player(id)->teamId, "pro_bowl", id, it.key());
            }
    for (auto it = j.at("allLeague").begin(); it != j.at("allLeague").end(); ++it)
        for (const auto& id : top(byKey[it.key()], it.value().get<int>())) {
            PlayerFile& f = w.file(id);
            f.allPros++;
            f.line(season, "").allPro = 1;
            w.log_tx(w.player(id)->teamId, "all_league", id, it.key());
        }
}

} // namespace fmgmt
