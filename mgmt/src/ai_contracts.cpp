// AI GM contract work (MG18): staying cap-legal, tags, options, honours, and stand-ins for re-signing
// and free agency until negotiation (MG20) and free agency (MG21) replace them. Every move goes through
// the same calls a user makes (contracts.h, roster.h).
#include <algorithm>
#include <cmath>
#include <cstdio>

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
bool dump_for_cap(World& w, const std::string& team)
{
    const int s = cap_season(w);
    std::vector<std::pair<double, std::string>> cands, bySave;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        auto c = w.contracts.find(p->id);
        if (c == w.contracts.end() || w.files.at(p->id).poachedLockUntil > w.today) continue;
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
    for (int pass = 0; pass < 4; ++pass)
        for (std::size_t i = 0; i < cands.size() && i < 5; ++i)
            for (const auto& [room, o] : partners) {
                TradeProposal tp;
                tp.from = team;
                tp.to = o;
                tp.fromPlayers = {(pass == 3 ? bySave : cands)[i].second};
                tp.kind = "cap_dump";
                const DraftPick* pk = pass == 1 ? late : pass >= 2 ? early : nullptr;
                if (pass > 0 && !pk) continue;
                if (pk) tp.fromPicks = {pk->id};
                if (pass == 3) {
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
                return execute_trade(w, tp).empty();
            }
    return false;
}

} // namespace

bool ai_make_cap_room(World& w, const std::string& team, Money need, bool allowRelease)
{
    const int s = cap_season(w);
    for (int guard = 0; guard < 60 && cap_room(w, team, s) < need; ++guard) {
        // 1) restructure the biggest base salary (full model): turn base above the minimum into a bonus
        bool done = false;
        if (w.rules.leagueAndCap.capModel == CapModel::Full) {
            std::string best;
            Money bestBase = 0;
            for (const auto& [id, c] : w.contracts) {
                if (c.teamId != team || c.kind == "practice_squad" || c.kind == "rookie") continue;
                const ContractYear* y = c.year(s);
                int realLeft = 0;
                for (const auto& yy : c.years) realLeft += yy.season >= s && !yy.isVoid;
                if (y && realLeft >= 2 && y->base > bestBase && y->base > 3 * minimum_salary(w, 4, s)) { bestBase = y->base; best = id; }
            }
            if (!best.empty()) {
                const Money amt = bestBase - minimum_salary(w, w.files.at(best).credited, s);
                done = restructure(w, team, best, amt, w.contracts.at(best).years.size() < 3 ? 1 : 0).empty();
            }
        }
        if (done) continue;
        if (!allowRelease) return false;
        // 2) release the player whose value is lowest for the money he saves
        Player* worst = nullptr;
        double worstScore = 1e18;
        std::map<std::string, int> inGroup;
        for (const Player* p : w.on_team(team, Status::Roster)) inGroup[p->group]++;
        for (Player* p : w.on_team(team, Status::Roster)) {
            const Money save = release_saving(w, p->id);
            if (save <= 0 || w.files.at(p->id).poachedLockUntil > w.today) continue;
            // never below a group's minimum (a team that cut three defensive tackles in March for room never got them back)
            if (const auto mn = w.policy.minimumByGroup.find(p->group); mn != w.policy.minimumByGroup.end() && inGroup[p->group] <= mn->second) continue;
            const double score = w.value(*p, team) - static_cast<double>(save) / 1.5e6 * base_dollars(w);
            if (score < worstScore) { worstScore = score; worst = p; }
        }
        if (worst && release_player(w, team, worst->id, "cap room").empty()) continue;
        // 3) nothing left that a release frees (a roster of guaranteed rookie deals): trade away the contract
        //    that frees the most cap for the least value, to a team with room (MG31 fix; inference #166)
        if (!dump_for_cap(w, team)) return false;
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

// MG24P: a team well under the cap before camp front-loads its multi-year veteran deals.
int ai_front_load(World& w)
{
    const int s = cap_season(w);
    const Money cap = league_cap(w, s);
    int moved = 0;
    for (const auto& t : w.L.teams) {
        const Money room = cap_room(w, t.id, s);
        double budget = (static_cast<double>(room) - w.market.frontLoadRoomShare * static_cast<double>(cap)) * w.market.frontLoadUseShare;
        if (budget <= 0) continue;
        std::vector<std::pair<Money, std::string>> deals;
        for (const auto& [id, c] : w.contracts)
            if (c.teamId == t.id && (c.kind == "veteran" || c.kind == "extension")) deals.push_back({c.apy(), id});
        std::sort(deals.rbegin(), deals.rend());
        for (const auto& [apy, id] : deals) {
            if (budget < 100000) break;
            const Money take = front_load_contract(w, id, static_cast<Money>(budget));
            if (take <= 0) continue;
            budget -= static_cast<double>(take);
            ++moved;
        }
    }
    return moved;
}

void ai_cap_compliance(World& w)
{
    for (const auto& t : w.L.teams) ai_make_cap_room(w, t.id, 0);
}

void ai_tags(World& w)
{
    const int s = cap_season(w);
    for (const auto& t : w.L.teams) {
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
            if (!prem && (p->overall < 82 || p->age > 30)) continue;
            if (!best || (prem && !bestPremium) || (prem == bestPremium && p->overall > best->overall)) { best = p; bestPremium = prem; }
        }
        if (!best) continue;
        // tag him when the tag is fair value for him (the AI would rather extend him later)
        const Money tag = tag_amount_for(w, best->id, "franchise");
        if (static_cast<double>(tag) > (bestPremium ? P.value("tagMultiplier", 1.6) : 1.25) * static_cast<double>(market_apy(w, *best, s + 1))) continue;
        apply_tag(w, t.id, best->id, "franchise");
    }
}

void ai_resign_standin(World& w)
{
    const int s = cap_season(w);
    for (const auto& t : w.L.teams) {
        // next season's committed cap
        Money committed = w.teams.at(t.id).cap.dead_in(s + 1);
        for (const auto& [id, c] : w.contracts)
            if (c.teamId == t.id) committed += cap_hit(w, c, s + 1);
        const Money cap = next_cap_budget(w, t.id);
        // who is expiring, best first
        std::vector<Player*> exp;
        for (auto& [id, c] : w.contracts)
            if (c.teamId == t.id && c.last_real_season() == s && c.kind != "practice_squad" && c.kind != "franchise" && c.kind != "transition")
                if (Player* p = w.player(id)) exp.push_back(p);
        std::stable_sort(exp.begin(), exp.end(), [&](const Player* a, const Player* b) { return w.value(*a, t.id) > w.value(*b, t.id); });
        const auto shares = snap_shares(w, t.id);
        for (Player* p : exp) {
            const bool contributor = (shares.count(p->id) && shares.at(p->id) >= 0.3) || (p->age <= 25 && p->potential(w.pd) - p->overall >= 8);
            if (!contributor || p->age > 32) continue;
            const Money apy = market_apy(w, *p, s + 1);
            if (committed + apy > cap * 97 / 100) continue;
            const ContractTerms terms = market_terms(w, *p, apy);
            const Money bonus = static_cast<Money>(static_cast<double>(apy * terms.years) * terms.bonusShare);
            if (extend_contract(w, t.id, p->id, terms.years, apy, bonus).empty()) committed += apy;
        }
    }
}

void ai_fifth_year_options(World& w)
{
    const int s = cap_season(w);
    for (auto& [id, c] : w.contracts) {
        if (!c.fifthYearOption || c.optionDecided || s - c.first_season() != 3) continue;
        const Player* p = w.player(id);
        if (!p) continue;
        const Money amt = fifth_year_option_amount(w, id);
        const bool yes = p->overall >= 70 && static_cast<double>(amt) <= 1.2 * static_cast<double>(market_apy(w, *p, s + 1));
        exercise_fifth_year_option(w, c.teamId, id, yes);
    }
}

void standin_free_agency(World& w)
{
    const int s = cap_season(w);
    const auto order = w.lastDraftOrder;
    for (int round = 0; round < 10; ++round)
        for (const auto& team : order) {
            if (w.count(team, Status::Roster) >= 80) continue;
            // need: the position group furthest below the 53-man shape
            std::string need;
            double gap = -1e9;
            for (const auto& [g, n] : w.gen.rosterShape) {
                int have = 0;
                for (const Player* p : w.on_team(team, Status::Roster)) have += p->group == g;
                const double d = n - have;
                if (d > gap) { gap = d; need = g; }
            }
            Player* best = nullptr;
            for (auto& p : w.st.players)
                if (p.status == Status::FreeAgent && p.group == need && p.age <= 34 && (!best || w.value(p, team) > w.value(*best, team))) best = &p;
            if (!best) continue;
            const Money apy = market_apy(w, *best, s);
            ContractTerms terms = market_terms(w, *best, apy);
            Contract c = build_contract(w, *best, team, "veteran", s, terms);
            if (!fits_under_cap(w, team, c)) {
                c = minimum_contract(w, *best, team, s);
                if (!fits_under_cap(w, team, c)) continue;
            }
            w.pendingContract = c;
            sign_player(w, team, best->id, Status::Roster, "sign");
        }
}

void award_honours(World& w)
{
    const Json j = w.dir.load("league/honours.json");
    const int season = w.year.season, minGames = j.value("minGames", 8);
    auto score = [&](const std::string& id) {
        const SeasonLine* l = w.files.at(id).line_of(season);
        return l && l->gamesActive >= minGames ? l->production : -1e9;
    };
    std::map<std::string, std::vector<std::string>> byKey, byKeyConf;
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || !w.files.count(p.id) || !w.files.at(p.id).line_of(season)) continue;
        byKey[pos_key(p)].push_back(p.id);
        byKeyConf[w.L.team(p.teamId).conferenceId + "/" + pos_key(p)].push_back(p.id);
    }
    auto top = [&](std::vector<std::string> v, int n) {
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
