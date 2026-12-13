#include "footballmgmt/roster.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/injured_list.h"
#include "footballmgmt/roster_games.h"

#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/negotiation.h"

#include <algorithm>
#include <set>

namespace fmgmt {

namespace {

bool known_team(const World& w, const std::string& team) { return w.teams.count(team) > 0; }

int ps_count(const World& w, const std::string& team, bool& hasIpp, int& veterans)
{
    int n = 0;
    hasIpp = false;
    veterans = 0;
    for (const Player* p : w.on_team(team, Status::PracticeSquad)) {
        const auto& f = w.files.at(p->id);
        if (f.ipp && f.ippSlot && !hasIpp) { hasIpp = true; continue; } // the international slot (its holder) sits outside the 16
        ++n;
        veterans += practice_squad_veteran(w, p->id);
    }
    return n;
}

// Players counting against the roster limit today: the 53 in season; the 90 in the offseason
// (international pathway players up to the exemption don't count).
int limit_count(const World& w, const std::string& team)
{
    int n = 0, ippFree = w.offseason_roster() ? w.rules.roster.internationalOffseasonExemption : 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        if (ippFree > 0 && w.files.at(p->id).ipp) { --ippFree; continue; }
        ++n;
    }
    if (w.offseason_roster()) {
        // offseason: practice squads don't exist; futures / PUP / NFI players count to the 90
        for (const Player* p : w.on_team(team, Status::PracticeSquad)) { (void)p; ++n; }
        for (const Player* p : w.on_team(team, Status::Reserve)) {
            const Reserve r = w.files.at(p->id).reserve;
            n += r == Reserve::PUP || r == Reserve::NFI;
        }
    }
    return n;
}

void drop_waiver_state(PlayerFile& f)
{
    f.waivedBy.clear();
    f.waiverDay = -1;
}

// The contract a signing uses: the caller's (w.pendingContract) or the default for the kind of move.
Contract contract_for(World& w, const std::string& team, const Player& p, const std::string& kind)
{
    if (w.pendingContract && w.pendingContract->playerId == p.id) {
        Contract c = *w.pendingContract;
        w.pendingContract.reset();
        c.teamId = team;
        return c;
    }
    w.pendingContract.reset();
    const int s = cap_season(w);
    const PlayerFile& f = w.file(p.id);
    if (kind == "draft") return rookie_contract(w, p, team, std::max(1, f.draftRound), std::max(1, f.draftPick), s);
    if (kind == "udfa") return udfa_contract(w, p, team, s);
    if (kind == "futures") return minimum_contract(w, p, team, s + 1, 1, "futures");
    if (kind == "sign_ps") return practice_squad_contract(w, p, team, s);
    return minimum_contract(w, p, team, s);
}

} // namespace

bool vested(const World& w, const std::string& id)
{
    auto it = w.files.find(id);
    return it != w.files.end() && it->second.accrued >= w.rules.roster.vestedVeteranSeasons;
}

bool practice_squad_veteran(const World& w, const std::string& id)
{
    auto it = w.files.find(id);
    return it != w.files.end() && it->second.accrued > w.rules.roster.practiceSquadMaxAccruedSeasons;
}

int roster_limit(const World& w) { return w.offseason_roster() ? w.rules.roster.offseasonRosterSize : w.rules.roster.rosterSize; }
int roster_limit_count(const World& w, const std::string& team) { return limit_count(w, team); }

std::vector<std::string> waiver_order(const World& w)
{
    // Through week N (and all offseason): the draft order (worst record first). Then current standings.
    const int wk = w.current_week();
    std::vector<std::string> order;
    if (w.part() == "regular" && wk > w.rules.waivers.draftOrderThroughWeek && !w.season.results.empty()) {
        std::map<std::string, std::pair<int, int>> rec; // wins*2+ties, net points
        for (const auto& t : w.L.teams) rec[t.id] = {0, 0};
        for (const auto& g : w.season.results) {
            const int d = g.homeScore - g.awayScore;
            rec[g.home].first += d > 0 ? 2 : d == 0 ? 1 : 0;
            rec[g.away].first += d < 0 ? 2 : d == 0 ? 1 : 0;
            rec[g.home].second += d;
            rec[g.away].second -= d;
        }
        for (const auto& t : w.L.teams) order.push_back(t.id);
        std::stable_sort(order.begin(), order.end(), [&](const std::string& a, const std::string& b) {
            if (rec[a].first != rec[b].first) return rec[a].first < rec[b].first;
            return rec[a].second < rec[b].second;
        });
        return order;
    }
    if (!w.lastDraftOrder.empty()) return w.lastDraftOrder;
    for (const auto& t : w.L.teams) order.push_back(t.id);
    return order;
}

std::string sign_player(World& w, const std::string& team, const std::string& id, Status to, const std::string& kind)
{
    if (!known_team(w, team)) return "unknown team " + team;
    Player* p = w.player(id);
    if (!p) return "unknown player " + id;
    if (p->status != Status::FreeAgent && p->status != Status::DraftProspect) return p->name() + " is not a free agent";
    if (p->status == Status::DraftProspect && kind != "draft" && kind != "udfa") return p->name() + " is still a draft prospect";
    if (settlement_blocks(w, team, id)) return p->name() + " took an injury settlement from " + team + ": he can't be re-signed yet"; // #5 A4
    if (to == Status::PracticeSquad) return sign_to_practice_squad(w, team, id);
    if (to != Status::Roster) return "players are signed to the roster or the practice squad";
    // the offseason exemption covers one international player over the 90 (only while that slot is free)
    auto ippSlotFree = [&]() {
        if (!w.offseason_roster() || !w.file(id).ipp) return false;
        int on = 0;
        for (const Player* q : w.on_team(team, Status::Roster)) on += w.files.at(q->id).ipp;
        return on < w.rules.roster.internationalOffseasonExemption;
    };
    if (limit_count(w, team) + 1 > roster_limit(w) && !ippSlotFree()) { w.pendingContract.reset(); return team + " has no roster spot (limit " + std::to_string(roster_limit(w)) + ")"; }
    Contract c = contract_for(w, team, *p, kind);
    if (!fits_under_cap(w, team, c)) return team + " has no cap room for " + p->name();
    p->teamId = team;
    p->status = Status::Roster;
    p->yearsWithTeam = 0;
    PlayerFile& f = w.file(id);
    f.reserve = Reserve::None;
    drop_waiver_state(f);
    const std::string err = attach_contract(w, c);
    if (!err.empty()) { p->teamId.clear(); p->status = Status::FreeAgent; return err; }
    if (kind == "sign") record_cfa_signing(w, id, team); // compensatory-pick bookkeeping
    if (kind == "sign" || kind == "claim") rep_event(w, team, "churn");
    const Money apy = w.contracts.at(id).apy();
    w.log_tx(team, kind, id, apy > 0 ? std::to_string(w.contracts.at(id).years.size()) + " yr, $" + std::to_string(apy / 1000) + "K a year" : "");
    return "";
}

std::string release_player(World& w, const std::string& team, const std::string& id, const std::string& why)
{
    Player* p = w.player(id);
    if (!p || p->teamId != team) return id + " is not on " + team;
    PlayerFile& f = w.file(id);
    if (p->status == Status::Roster && f.poachedLockUntil > w.today) return p->name() + " was poached and must stay on the active roster until " + date_label(f.poachedLockUntil);
    const bool fromPs = p->status == Status::PracticeSquad;
    f.lastTeam = team;
    p->status = Status::FreeAgent;
    p->teamId.clear();
    f.reserve = Reserve::None;
    f.psProtected = false;
    f.elevated = false;
    f.irDesignatedForReturn = false;
    // vested veterans go straight to free agency until the trade deadline; everyone else through waivers
    // (practice-squad players are free agents at once: they were never on the 53)
    const bool toWaivers = !fromPs && w.rules.leagueAndCap.waivers && (!vested(w, id) || (w.afterTradeDeadline && w.rules.waivers.vestedVeteransExemptUntilDeadline));
    if (w.injured(*p) && !fromPs) rep_event(w, team, "cuts_injured");
    if (!fromPs) rep_event(w, team, "churn");
    on_release(w, team, id, toWaivers);
    if (toWaivers) {
        p->status = Status::Waivers;
        f.waivedBy = team;
        f.waiverDay = w.today;
        w.log_tx(team, "waive", id, why);
    } else {
        drop_waiver_state(f);
        w.log_tx(team, fromPs ? "release_ps" : "release", id, why);
    }
    return "";
}

std::string claim_player(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->status != Status::Waivers) return id + " is not on waivers";
    if (w.file(id).waivedBy == team) return "a team can't claim its own player";
    if (limit_count(w, team) + 1 > roster_limit(w)) return team + " has no roster spot";
    {
        // the claiming team takes on the remaining base salaries
        Contract probe;
        if (auto wc = w.waivedContracts.find(id); wc != w.waivedContracts.end()) {
            probe = wc->second;
            probe.teamId = team;
            probe.vetBenefit = false;
            for (auto& y : probe.years) y.proration = 0;
        } else {
            probe = minimum_contract(w, *p, team, cap_season(w));
        }
        probe.playerId = id;
        if (!fits_under_cap(w, team, probe)) return team + " has no cap room to claim " + p->name();
    }
    record_acquisition(w, team, *p, "claim");
    p->teamId = team;
    p->status = Status::Roster;
    p->yearsWithTeam = 0;
    on_claim(w, team, id);
    const std::string from = w.file(id).waivedBy;
    drop_waiver_state(w.file(id));
    w.log_tx(team, "claim", id, "", from);
    return "";
}

std::string sign_to_practice_squad(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p) return "unknown player " + id;
    if (p->status != Status::FreeAgent) return p->name() + " is not a free agent";
    if (w.offseason_roster()) return "practice squads exist only after the cut-down";
    PlayerFile& f = w.file(id);
    bool hasIpp = false;
    int vets = 0;
    const int n = ps_count(w, team, hasIpp, vets);
    const bool usesIppSlot = f.ipp && !hasIpp && w.rules.roster.practiceSquadInternationalSlot > 0;
    if (!usesIppSlot) {
        if (n + 1 > w.rules.roster.practiceSquadSize) return team + "'s practice squad is full";
        if (practice_squad_veteran(w, id) && vets + 1 > w.rules.roster.practiceSquadVeterans) return team + " has no veteran practice-squad spot left";
    }
    w.pendingContract.reset();
    p->teamId = team;
    p->status = Status::PracticeSquad;
    f.reserve = Reserve::None;
    f.psProtected = false;
    f.ippSlot = usesIppSlot;
    drop_waiver_state(f);
    w.contracts[id] = practice_squad_contract(w, *p, team, cap_season(w));
    w.contracts[id].id = "C" + std::to_string(w.nextContractId++);
    w.log_tx(team, "sign_ps", id, usesIppSlot ? "international slot" : "");
    return "";
}

std::string promote_from_practice_squad(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->teamId != team || p->status != Status::PracticeSquad) return id + " is not on " + team + "'s practice squad";
    if (limit_count(w, team) + 1 > roster_limit(w)) return team + " has no roster spot";
    Contract c = contract_for(w, team, *p, "promote");
    if (!fits_under_cap(w, team, c)) return team + " has no cap room to promote " + p->name();
    w.contracts.erase(id);
    p->status = Status::Roster;
    w.file(id).psProtected = false;
    w.file(id).elevated = false;
    attach_contract(w, c);
    w.log_tx(team, "promote", id);
    return "";
}

std::string poach_blocked(const World& w, const std::string& team, const std::string& id)
{
    const Player* p = w.player(id);
    if (!p || p->status != Status::PracticeSquad) return id + " is not on a practice squad";
    if (p->teamId == team) return "use a promotion for your own practice-squad player";
    if (auto f = w.files.find(id); f != w.files.end() && f->second.psProtected) return p->name() + " is protected";
    const int wk = w.current_week();
    if (wk >= 1) {
        const int gameDay = w.year.weekGames[static_cast<std::size_t>(wk - 1)];
        if (gameDay - w.today <= w.rules.roster.poachNextOpponentBlockDays)
            for (const auto& g : w.season.schedule.games)
                if (g.week == wk && ((g.home == team && g.away == p->teamId) || (g.away == team && g.home == p->teamId)))
                    return "can't sign a player off this week's opponent's practice squad";
    }
    // (a full 53 doesn't block the offer: the poaching team cuts to make room if he accepts)
    return "";
}

std::string poach_player(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->status != Status::PracticeSquad) return id + " is not on a practice squad";
    if (p->teamId == team) return "use a promotion for your own practice-squad player";
    PlayerFile& f = w.file(id);
    if (f.psProtected) return p->name() + " is protected";
    // no signing off next week's opponent's squad in the days before the game
    const int wk = w.current_week();
    if (wk >= 1) {
        const int gameDay = w.year.weekGames[static_cast<std::size_t>(wk - 1)];
        if (gameDay - w.today <= w.rules.roster.poachNextOpponentBlockDays)
            for (const auto& g : w.season.schedule.games)
                if (g.week == wk && ((g.home == team && g.away == p->teamId) || (g.away == team && g.home == p->teamId)))
                    return "can't sign a player off this week's opponent's practice squad";
    }
    if (limit_count(w, team) + 1 > roster_limit(w)) return team + " has no roster spot";
    // (#58 A1: his team's answer and his choice come first, in roster_games.h's keep window)
    // #45 A9: a real 53-man contract: at least the minimum, more years and money for a player the team values
    Contract c = contract_for(w, team, *p, "poach");
    if (!w.pendingContract) {
        const Json& Q = w.structureData.at("poaching");
        if (p->age <= Q.value("twoYearsUntil", 24) && w.value(*p, team) >= Q.value("twoYearsFrom", 60.0))
            c = minimum_contract(w, *p, team, cap_season(w), 2);
    }
    if (!fits_under_cap(w, team, c)) return team + " has no cap room to sign " + p->name();
    const std::string from = p->teamId;
    w.contracts.erase(id);
    p->teamId = team;
    p->status = Status::Roster;
    p->yearsWithTeam = 0;
    f.elevated = false;
    f.poachedLockUntil = w.today + 7 * w.rules.roster.poachedPlayerActiveWeeks;
    w.teams[team].lastPoachDay = w.today;
    attach_contract(w, c);
    w.log_tx(team, "poach", id, "", from);
    return "";
}

std::string elevate_player(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->teamId != team || p->status != Status::PracticeSquad) return id + " is not on " + team + "'s practice squad";
    PlayerFile& f = w.file(id);
    if (f.elevated) return p->name() + " is already elevated";
    if (w.teams[team].elevatedThisGame + 1 > w.rules.roster.elevationsPerGame) return team + " has used its elevations for this game";
    if (f.elevations + 1 > w.rules.roster.elevationsPerPlayerPerSeason) return p->name() + " has been elevated the maximum times this season";
    f.elevated = true;
    f.elevations++;
    w.teams[team].elevatedThisGame++;
    w.log_tx(team, "elevate", id);
    return "";
}

std::string unelevate_player(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->teamId != team || p->status != Status::PracticeSquad) return id + " is not on " + team + "'s practice squad";
    PlayerFile& f = w.file(id);
    if (!f.elevated) return p->name() + " isn't elevated";
    f.elevated = false;
    f.elevations = std::max(0, f.elevations - 1);
    w.teams[team].elevatedThisGame = std::max(0, w.teams[team].elevatedThisGame - 1);
    w.log_tx(team, "elevate_back", id);
    return "";
}

std::string place_on_reserve(World& w, const std::string& team, const std::string& id, Reserve list, bool designate)
{
    Player* p = w.player(id);
    if (!p || p->teamId != team || (p->status != Status::Roster && p->status != Status::PracticeSquad)) return id + " is not on " + team + "'s roster";
    if (list == Reserve::None) return "pick a reserve list";
    PlayerFile& f = w.file(id);
    const bool beforeCut = w.today < w.year.day_of("cutdown") && w.today >= w.year.start;
    // #82: only a player the doctor expects to miss the IR minimum can go on IR (no stashing healthy players)
    if (list == Reserve::IR && doctor_expected(f) < w.rules.roster.injuredReserveMinGames) {
        ++w.irBlockedShort;
        return p->name() + " isn't hurt long enough for IR (the doctor expects " + std::to_string(static_cast<int>(doctor_expected(f) + 0.5)) + " games)";
    }
    if (list == Reserve::IR) {
        ++w.irPlacements; // #82 soak: and how often the true time out was under the minimum (the doctor's read was off)
        w.irPlacementsTrueShort += f.injuryGames < w.rules.roster.injuredReserveMinGames;
        f.practiceWindowOpenedDay = -1;
        f.irPlacedDay = w.today;
        f.irSeasonOver = false;
        f.irDesignatedForReturn = false;
        if (designate) {
            if (beforeCut) {
                if (w.teams[team].cutdownDesignationsUsed + 1 > w.rules.roster.cutdownReturnDesignations) return team + " has used its cut-down return designations";
                w.teams[team].cutdownDesignationsUsed++;
            }
            f.irDesignatedForReturn = true;
        } else if (beforeCut && w.rules.roster.injuredReserveBeforeCutEndsSeason) {
            f.irSeasonOver = true;
        }
        // earliest return: after missing the minimum number of games
        const int wk = std::max(1, w.current_week());
        const std::size_t ret = static_cast<std::size_t>(std::min<int>(static_cast<int>(w.year.weekGames.size()) - 1, wk - 1 + w.rules.roster.injuredReserveMinGames));
        f.irEarliestReturnDay = w.year.weekGames.empty() ? w.today : w.year.weekGames[ret] - 6;
    }
    if (list == Reserve::PUP || list == Reserve::NFI) {
        const int wk = std::max(1, w.current_week());
        const int minGames = list == Reserve::PUP ? w.rules.roster.pupMinGames : w.rules.roster.nfiMinGames;
        const std::size_t ret = static_cast<std::size_t>(std::min<int>(static_cast<int>(w.year.weekGames.size()) - 1, wk - 1 + minGames));
        f.irEarliestReturnDay = w.year.weekGames.empty() ? w.today : w.year.weekGames[ret] - 6;
    }
    p->status = Status::Reserve;
    f.reserve = list;
    f.elevated = false;
    f.psProtected = false;
    w.log_tx(team, std::string("reserve_") + to_string(list), id, designate ? "designated to return" : "");
    return "";
}

std::string activate_from_reserve(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->teamId != team || p->status != Status::Reserve) return id + " is not on " + team + "'s reserve lists";
    PlayerFile& f = w.file(id);
    if (f.reserve == Reserve::IR) {
        if (f.irSeasonOver || !f.irDesignatedForReturn) return p->name() + " is out for the season";
        // #82 A2: the return designation (designate_for_return) opened his practice window and used the return
        if (f.practiceWindowOpenedDay < 0) return p->name() + " needs a return designation first (it opens his practice window)";
        if (w.today < f.irEarliestReturnDay) return p->name() + " can't return before " + date_label(f.irEarliestReturnDay);
        if (limit_count(w, team) + 1 > roster_limit(w)) return team + " has no roster spot";
        ++w.irActivations;
    } else if ((f.reserve == Reserve::PUP || f.reserve == Reserve::NFI) && !w.offseason_roster() && w.today < f.irEarliestReturnDay) {
        return p->name() + " can't come off the list before " + date_label(f.irEarliestReturnDay);
    } else if (limit_count(w, team) + 1 > roster_limit(w)) {
        return team + " has no roster spot";
    }
    p->status = Status::Roster;
    f.reserve = Reserve::None;
    f.irDesignatedForReturn = false;
    f.practiceWindowOpenedDay = -1;
    w.log_tx(team, "activate", id);
    return "";
}

std::string set_protected(World& w, const std::string& team, const std::vector<std::string>& ids)
{
    if (static_cast<int>(ids.size()) > w.rules.roster.practiceSquadProtected) return "at most " + std::to_string(w.rules.roster.practiceSquadProtected) + " protected players";
    for (const auto& id : ids) {
        const Player* p = w.player(id);
        if (!p || p->teamId != team || p->status != Status::PracticeSquad) return id + " is not on " + team + "'s practice squad";
    }
    for (Player* p : w.on_team(team, Status::PracticeSquad)) { w.file(p->id).psProtected = false; w.file(p->id).psProtectThroughWeek = -1; }
    for (const auto& id : ids) { w.file(id).psProtected = true; w.file(id).psProtectThroughWeek = kProtectIndefinitely; }
    w.log_tx(team, "protect", "", std::to_string(ids.size()) + " practice-squad players protected");
    return "";
}

std::string protect_player(World& w, const std::string& team, const std::string& id, int weeks)
{
    const Player* p = w.player(id);
    if (!p || p->teamId != team || p->status != Status::PracticeSquad) return id + " is not on " + team + "'s practice squad";
    PlayerFile& f = w.file(id);
    if (!f.psProtected) {
        int n = 0;
        for (const Player* q : w.on_team(team, Status::PracticeSquad)) n += w.files.at(q->id).psProtected;
        if (n >= w.rules.roster.practiceSquadProtected) return "at most " + std::to_string(w.rules.roster.practiceSquadProtected) + " protected players";
    }
    const int wk = std::max(1, w.current_week());
    f.psProtected = true;
    f.psProtectThroughWeek = weeks <= 0 ? kProtectIndefinitely : wk + weeks - 1;
    w.log_tx(team, "protect", id, weeks <= 0 ? "protected indefinitely" : weeks == 1 ? "protected this week" : "protected for " + std::to_string(weeks) + " weeks");
    return "";
}

std::string unprotect_player(World& w, const std::string& team, const std::string& id)
{
    const Player* p = w.player(id);
    if (!p || p->teamId != team || !w.files.at(id).psProtected) return id + " is not protected by " + team;
    w.file(id).psProtected = false;
    w.file(id).psProtectThroughWeek = -1;
    return "";
}

void expire_protections(World& w, int week)
{
    for (auto& [id, f] : w.files)
        if (f.psProtected && f.psProtectThroughWeek < week) { f.psProtected = false; f.psProtectThroughWeek = -1; }
}

std::string sign_futures(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p) return "unknown player";
    if (!((p->status == Status::PracticeSquad && p->teamId == team) || p->status == Status::FreeAgent)) return p->name() + " can't sign a futures deal with " + team;
    Contract c = contract_for(w, team, *p, "futures");
    w.contracts.erase(id);
    p->teamId = team;
    p->status = Status::Roster; // counts against the 90 of the new league year
    w.file(id).psProtected = false;
    drop_waiver_state(w.file(id));
    attach_contract(w, c);
    w.log_tx(team, "futures", id);
    return "";
}

GameDay game_day_actives(const World& w, const std::string& team)
{
    GameDay gd;
    // yours, set at the game-day check-in (Rob 2026-12-08): as you set them, less anyone the readiness roll sat
    if (const TeamFile& tf = w.teams.at(team); tf.activesDay == w.today && !tf.actives.empty()) {
        for (const auto& id : tf.actives) {
            const Player* p = w.player(id);
            if (!p || p->teamId != team || w.injured(*p)) continue;
            if (p->status == Status::PracticeSquad && !w.files.at(id).elevated) continue;
            if (p->status != Status::Roster && p->status != Status::PracticeSquad) continue;
            gd.actives.push_back(id);
            gd.offensiveLinemen += p->group == "OL";
        }
        return gd;
    }
    return staff_game_day_actives(w, team);
}

GameDay staff_game_day_actives(const World& w, const std::string& team)
{
    GameDay gd;
    std::vector<const Player*> pool;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (!w.injured(*p)) pool.push_back(p);
    for (const Player* p : w.on_team(team, Status::PracticeSquad))
        if (w.files.at(p->id).elevated && !w.injured(*p)) pool.push_back(p);
    std::stable_sort(pool.begin(), pool.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) > w.value(*b, team); });
    // keep a sane mix: the policy minimums first, then the best of the rest
    std::map<std::string, int> taken;
    std::vector<const Player*> chosen;
    std::set<std::string> in;
    auto take = [&](const Player* p) { chosen.push_back(p); in.insert(p->id); taken[p->group]++; };
    for (const auto& [g, n] : w.policy.minimumByGroup)
        for (const Player* p : pool)
            if (p->group == g && taken[g] < n && !in.count(p->id)) take(p);
    for (const Player* p : pool)
        if (!in.count(p->id)) take(p);
    int ol = 0;
    for (const Player* p : chosen) ol += p->group == "OL";
    // 48 only with 8 offensive linemen active
    const int limit = std::min<int>(ol >= 8 ? w.rules.roster.gameDayActives : w.rules.roster.gameDayActivesWithoutEightOffensiveLinemen, static_cast<int>(chosen.size()));
    // the 48th spot goes to an OL when possible
    std::vector<const Player*> act(chosen.begin(), chosen.begin() + limit);
    for (const Player* p : act) {
        gd.actives.push_back(p->id);
        gd.offensiveLinemen += p->group == "OL";
    }
    if (w.rules.roster.emergencyThirdQuarterback) {
        int qbs = 0;
        for (const Player* p : act) qbs += p->group == "QB";
        if (qbs >= 2)
            for (const Player* p : chosen)
                if (p->group == "QB" && std::find(gd.actives.begin(), gd.actives.end(), p->id) == gd.actives.end()) { gd.emergencyQb = p->id; break; }
    }
    return gd;
}

std::vector<std::string> check_rosters(const World& w)
{
    std::vector<std::string> out;
    const std::string when = date_label(w.today) + ": ";
    // every player in one place only, statuses consistent
    std::set<std::string> ids;
    for (const auto& p : w.st.players) {
        if (!ids.insert(p.id).second) out.push_back(when + "player " + p.id + " appears twice");
        const bool needsTeam = p.status == Status::Roster || p.status == Status::PracticeSquad || p.status == Status::Reserve;
        if (needsTeam && !w.teams.count(p.teamId)) out.push_back(when + p.id + " is " + to_string(p.status) + " without a team");
        if (!needsTeam && !p.teamId.empty()) out.push_back(when + p.id + " is " + to_string(p.status) + " but listed with " + p.teamId);
        auto f = w.files.find(p.id);
        if (p.status == Status::Reserve && (f == w.files.end() || f->second.reserve == Reserve::None)) out.push_back(when + p.id + " is on reserve without a list");
        if (p.status != Status::Reserve && f != w.files.end() && f->second.reserve != Reserve::None) out.push_back(when + p.id + " has a reserve list but status " + to_string(p.status));
        if (p.status == Status::Waivers && (f == w.files.end() || f->second.waivedBy.empty())) out.push_back(when + p.id + " is on waivers with no team that waived him");
        if (f != w.files.end() && f->second.elevated && p.status != Status::PracticeSquad) out.push_back(when + p.id + " is elevated but not on a practice squad");
        if (f != w.files.end() && f->second.elevations > w.rules.roster.elevationsPerPlayerPerSeason) out.push_back(when + p.id + " elevated too often");
        if (f != w.files.end() && f->second.irDesignations > w.rules.roster.injuredReserveReturnsPerPlayer) out.push_back(when + p.id + " returned from IR too often");
    }
    for (const auto& [id, t] : w.teams) {
        const int lim = roster_limit(w), n = limit_count(w, id);
        if (n > lim) out.push_back(when + id + " has " + std::to_string(n) + " players against a limit of " + std::to_string(lim));
        if (!w.offseason_roster()) {
            bool hasIpp = false;
            int vets = 0;
            const int ps = ps_count(w, id, hasIpp, vets);
            if (ps > w.rules.roster.practiceSquadSize) out.push_back(when + id + " practice squad has " + std::to_string(ps));
            if (vets > w.rules.roster.practiceSquadVeterans) out.push_back(when + id + " has " + std::to_string(vets) + " practice-squad veterans");
            int prot = 0;
            for (const Player* p : w.on_team(id, Status::PracticeSquad)) prot += w.files.at(p->id).psProtected;
            if (prot > w.rules.roster.practiceSquadProtected) out.push_back(when + id + " protects " + std::to_string(prot) + " practice-squad players");
        } else if (w.count(id, Status::PracticeSquad) > 0 && w.today < w.year.day_of("season_end") && w.today >= w.year.start) {
            out.push_back(when + id + " has a practice squad in the offseason");
        }
        if (t.elevatedThisGame > w.rules.roster.elevationsPerGame) out.push_back(when + id + " elevated " + std::to_string(t.elevatedThisGame) + " for one game");
        if (t.irReturnsUsed > w.rules.roster.injuredReserveReturns) out.push_back(when + id + " used " + std::to_string(t.irReturnsUsed) + " IR returns");
        if (t.irPlayoffReturnsUsed > w.rules.roster.injuredReservePlayoffReturns) out.push_back(when + id + " used too many playoff IR returns");
    }
    return out;
}

void process_waivers(World& w)
{
    std::vector<std::string> due;
    for (const auto& p : w.st.players)
        if (p.status == Status::Waivers) {
            const auto& f = w.files.at(p.id);
            if (w.today - f.waiverDay >= std::max(1, w.rules.waivers.claimPeriodHours / 24)) due.push_back(p.id);
        }
    if (due.empty()) return;
    std::sort(due.begin(), due.end());
    const auto order = waiver_order(w);
    for (const auto& id : due) {
        Player* p = w.player(id);
        // claims are decided by the teams' AI (roster AI registers interest through w.waiverInterest)
        bool claimed = false;
        auto it = w.waiverInterest.find(id);
        if (it != w.waiverInterest.end())
            for (const auto& team : order) {
                if (!it->second.count(team)) continue;
                if (limit_count(w, team) + 1 > roster_limit(w) && !(w.makeRoom && w.makeRoom(w, team, *p))) continue;
                if (claim_player(w, team, id).empty()) { claimed = true; break; }
            }
        if (claimed)
            if (auto st = w.stashes.find(id); st != w.stashes.end()) { // #58 A2: a stash claimed away
                // #114 point 8: the claim's debug why says whose stash it was (lost on waivers)
                for (auto t = w.log.rbegin(); t != w.log.rend() && t->day == w.today; ++t)
                    if (t->kind == "claim" && t->playerId == id) { t->why += "; off " + st->second + "'s stash list (lost on waivers)"; break; }
                w.stashes.erase(st);
                ++w.stashClaimed;
            }
        if (!claimed) {
            w.waivedContracts.erase(id);
            const std::string from = w.file(id).waivedBy;
            p->status = Status::FreeAgent;
            w.file(id).waivedBy.clear();
            w.file(id).waiverDay = -1;
            w.log_tx(from, "cleared_waivers", id);
            stash_cleared(w, id); // #58 A2: a stash comes back by odds
        }
        w.waiverInterest.erase(id);
    }
}

void revert_elevations(World& w)
{
    for (auto& [id, t] : w.teams) t.elevatedThisGame = 0;
    for (auto& [id, f] : w.files)
        if (f.elevated) f.elevated = false;
}

int roster_count(const World& w, const std::string& team) { return limit_count(w, team); }

} // namespace fmgmt
