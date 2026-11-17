#include "footballmgmt/free_agency.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/roster.h"

namespace fmgmt {

namespace {

const Json& F(const World& w) { return w.faData; }

double interp(const Json& pts, double x)
{
    double px = pts[0][0], py = pts[0][1];
    if (x <= px) return py;
    for (std::size_t i = 1; i < pts.size(); ++i) {
        const double nx = pts[i][0], ny = pts[i][1];
        if (x <= nx) return py + (ny - py) * (x - px) / (nx - px);
        px = nx;
        py = ny;
    }
    return py;
}

int fa_day(const World& w) { return w.today - w.year.start; }

Money outstanding(const World& w, const std::string& team)
{
    Money m = 0;
    for (const auto& o : w.faOffers)
        if (o.team == team) m += o.apy;
    return m;
}

void drop_offers(World& w, const std::string& playerId)
{
    w.faOffers.erase(std::remove_if(w.faOffers.begin(), w.faOffers.end(), [&](const FaOffer& o) { return o.playerId == playerId; }), w.faOffers.end());
}

std::string sign_offer(World& w, const FaOffer& o, const std::string& how)
{
    Player* p = w.player(o.playerId);
    if (!p || p->status != Status::FreeAgent) return "not a free agent";
    ContractTerms t = market_terms(w, *p, o.apy);
    t.years = o.years;
    Contract c = build_contract(w, *p, o.team, "veteran", cap_season(w), t);
    w.pendingContract = c;
    const std::string err = sign_player(w, o.team, o.playerId, Status::Roster, "sign");
    if (!err.empty()) return err;
    std::vector<std::string> considering;
    for (const auto& x : w.faOffers)
        if (x.playerId == o.playerId && x.team != o.team) considering.push_back(x.team);
    w.faLog.push_back({w.today, o.playerId, o.team, o.apy, o.years, how, considering, p->overall, p->age, p->group == "ST" ? p->position : p->group});
    drop_offers(w, o.playerId);
    return "";
}

int need_gap(const World& w, const std::string& team, const std::string& group)
{
    auto it = w.gen.rosterShape.find(group);
    if (it == w.gen.rosterShape.end()) return 0;
    int have = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) have += p->group == group && p->age <= 31;
    return it->second - have;
}

double worst_starter(const World& w, const std::string& team, const std::string& group)
{
    std::vector<double> v;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (p->group == group) v.push_back(w.value(*p, team));
    std::sort(v.rbegin(), v.rend());
    const int n = w.gen.starters.count(group) ? w.gen.starters.at(group) : 1;
    return v.size() >= static_cast<std::size_t>(n) ? v[static_cast<std::size_t>(n - 1)] : 0.0;
}

// AI teams make offers (also used in the negotiating window for pending free agents).
void ai_offers(World& w, const std::vector<std::string>& pool, bool window)
{
    const int s = cap_season(w) + (window ? 1 : 0);
    Rng r = w.rng(window ? "fa-window" : "fa-offers");
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams) teams.push_back(t.id);
    r.shuffle(teams);
    const Money reserve = static_cast<Money>(F(w).at("reserveShare").get<double>() * static_cast<double>(league_cap(w, s)));
    for (const auto& team : teams) {
        const Philosophy& ph = w.teams.at(team).philosophy;
        const double share = F(w).at("offerShare").at("base").get<double>() + F(w).at("offerShare").at("perSpenderPoint").get<double>() * ph.get("fa_spender");
        // the players worth chasing: starters / top backups at its thin positions, best value first
        std::vector<std::pair<double, std::string>> targets;
        for (const auto& id : pool) {
            const Player* p = w.player(id);
            if (!p || p->age > 33) continue;
            const double v = w.value(*p, team);
            const double gain = v - worst_starter(w, team, p->group);
            if (gain <= 0 && need_gap(w, team, p->group) <= 0) continue;
            targets.push_back({gain + 2.0 * std::max(0, need_gap(w, team, p->group)), id});
        }
        std::sort(targets.rbegin(), targets.rend());
        if (static_cast<int>(targets.size()) > F(w).at("targetsPerTeam").get<int>()) targets.resize(static_cast<std::size_t>(F(w).at("targetsPerTeam").get<int>()));
        int made = 0;
        for (const auto& [score, id] : targets) {
            if (made >= F(w).at("offersPerTeamPerDay").get<int>()) break;
            const Player* p = w.player(id);
            if (window && p->teamId == team) continue;
            const Money market = market_apy(w, *p, s);
            // already offering? raise when another team is bidding too
            FaOffer* mine = nullptr;
            int rivals = 0;
            for (auto& o : w.faOffers)
                if (o.playerId == id) {
                    if (o.team == team) mine = &o;
                    else ++rivals;
                }
            Money apy = static_cast<Money>(static_cast<double>(market) * share);
            if (mine) {
                if (rivals == 0) continue;
                apy = std::min(static_cast<Money>(static_cast<double>(market) * F(w).at("ceiling").get<double>()),
                               static_cast<Money>(static_cast<double>(mine->apy) * (1.0 + F(w).at("raisePerDay").get<double>())));
                if (apy <= mine->apy) continue;
            }
            const Money room = window ? league_cap(w, s) - team_cap_used(w, team, s) : cap_room(w, team, s);
            if (apy > room - reserve - outstanding(w, team) + (mine ? mine->apy : 0)) continue;
            const ContractTerms t = market_terms(w, *p, apy);
            if (mine) { mine->apy = apy; mine->day = w.today; }
            else w.faOffers.push_back({team, id, t.years, apy, w.today, false, false});
            ++made;
        }
    }
}

} // namespace

double fa_bar(const World& w, int day) { return interp(F(w).at("bar"), day); }

double offer_pull(const World& w, const FaOffer& o)
{
    const Ask a = player_ask(w, o.playerId, o.team);
    if (a.apy <= 0) return 0;
    return static_cast<double>(o.apy) / static_cast<double>(a.apy) * (1.0 + rep_effect(w, o.team, "faInterest") + trait_add(w, o.team, "faPull") + facility_effect(w, o.team, "amenities") + (w.player(o.playerId) ? identity_fa_pull(w, o.team, *w.player(o.playerId)) : 0.0));
}

std::string make_fa_offer(World& w, const std::string& team, const std::string& id, int years, Money apy)
{
    const Player* p = w.player(id);
    if (!p || p->status != Status::FreeAgent) return id + " is not a free agent";
    if (!w.teams.count(team)) return "unknown team";
    if (apy > cap_room(w, team, cap_season(w)) - outstanding(w, team)) return team + " lacks the cap room for that offer";
    drop_offers(w, id); // (keeps it simple: one live offer per player from this call)
    w.faOffers.push_back({team, id, years, apy, w.today, false, false});
    return "";
}

void fa_negotiating_window(World& w)
{
    const int s = cap_season(w);
    // RFA / ERFA tenders before anyone else may talk to them
    for (auto& [id, c] : w.contracts) {
        if (c.last_real_season() != s || c.kind == "practice_squad" || c.kind == "franchise" || c.kind == "transition") continue;
        Player* p = w.player(id);
        if (!p) continue;
        const std::string cls = free_agent_class(w, id);
        if (cls == "ufa") continue;
        const Money value = market_apy(w, *p, s + 1);
        std::string kind;
        if (cls == "erfa") {
            if (w.value(*p, c.teamId) >= w.policy.inSeasonSignMinimumValue + 6) kind = "erfa";
        } else {
            const int round = w.file(id).draftRound;
            const double lv = F(w).at("rfaLevelValue");
            for (const char* k : {"first_round", "second_round", "original_round"})
                if (static_cast<double>(tender_amount(w, id, k)) <= lv * static_cast<double>(value) && (std::string(k) != "original_round" || round > 0)) { kind = k; break; }
            if (kind.empty() && round == 0 && static_cast<double>(tender_amount(w, id, "right_of_first_refusal")) <= lv * static_cast<double>(value)) kind = "right_of_first_refusal";
        }
        if (kind.empty()) continue;
        const Money amt = tender_amount(w, id, kind);
        if (ContractYear* nx = c.year(s + 1)) { // a void or option year becomes the tender year (its proration stays)
            nx->isVoid = nx->option = false;
            nx->base = amt;
        } else {
            ContractYear y;
            y.season = s + 1;
            y.base = amt;
            c.years.push_back(y);
        }
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season > s + 1 && (y.isVoid || y.option) && y.proration == 0; }), c.years.end());
        ContractYear yv;
        yv.base = amt;
        c.kind = kind == "erfa" ? "erfa_tender" : "rfa_tender";
        c.tenderKind = kind;
        w.log_tx(c.teamId, "tender", id, kind + ": $" + std::to_string(yv.base / 1000) + "K");
    }
    // pending unrestricted free agents: offers and verbal agreements
    std::vector<std::string> pool;
    for (const auto& [id, c] : w.contracts)
        if (c.last_real_season() == s && c.kind != "practice_squad" && free_agent_class(w, id) == "ufa") pool.push_back(id);
    for (const auto& id : pool)
        if (const Player* p = w.player(id)) w.windowTeam[id] = p->teamId;
    ai_offers(w, pool, true);
    for (const auto& id : pool) {
        // the player agrees verbally to the best offer that clears the bar
        FaOffer* best = nullptr;
        double bestPull = 0;
        for (auto& o : w.faOffers)
            if (o.playerId == id && o.team != w.windowTeam[id]) {
                const double pl = offer_pull(w, o);
                if (pl > bestPull) { bestPull = pl; best = &o; }
            }
        if (best && bestPull >= F(w).at("verbalBar").get<double>()) {
            best->verbal = true;
            w.log_tx(best->team, "verbal_agreement", id, "agreed terms: $" + std::to_string(best->apy / 1000) + "K a year");
        }
    }
}

void fa_open(World& w)
{
    // MG24M reports: veterans 30+ on the market and stars (85+) who reached it, tagged or extended first
    {
        const int s = cap_season(w);
        const int minAge = w.faData.at("veteranAnchor").value("retireMinAge", 30);
        std::array<int, 3> stars{};
        for (const auto& p : w.st.players) {
            if (p.status == Status::FreeAgent && p.age >= minAge && w.files.count(p.id) && !w.files.at(p.id).seasons.empty()) {
                const Money m = market_apy(w, p, s);
                w.vetFa.push_back({s, p.id, p.age, m > 0 ? static_cast<double>(veteran_anchor(w, p)) / static_cast<double>(m) : 0.0});
            }
            if (p.overall < 85) continue;
            if (p.status == Status::FreeAgent && w.files.count(p.id) && !w.files.at(p.id).seasons.empty()) ++stars[0];
            if (auto c = w.contracts.find(p.id); c != w.contracts.end() && (c->second.kind == "franchise" || c->second.kind == "transition")) ++stars[1];
        }
        for (const auto& t : w.log)
            if (t.day > w.today - 365 && (t.kind == "extension" || t.kind == "core_extension"))
                if (const Player* p = w.player(t.playerId); p && p->overall >= 85) ++stars[2];
        w.starFa[s] = stars;
    }
    Rng r = w.rng("fa-open");
    std::vector<FaOffer> verbals;
    for (const auto& o : w.faOffers)
        if (o.verbal) verbals.push_back(o);
    for (const auto& o : verbals) {
        if (r.chance(F(w).at("verbalFallThrough").get<double>())) {
            w.log_tx(o.team, "verbal_fell_through", o.playerId);
            for (auto& x : w.faOffers)
                if (x.playerId == o.playerId && x.team == o.team) x.verbal = false;
            continue;
        }
        if (!sign_offer(w, o, "verbal agreement").empty())
            for (auto& x : w.faOffers)
                if (x.playerId == o.playerId && x.team == o.team) x.verbal = false;
    }
    // remaining window offers stay on the table for free agency
    w.windowTeam.clear();
}

void fa_daily(World& w)
{
    const int day = fa_day(w);
    if (day < 0 || day > F(w).at("activeDays").get<int>()) return;
    std::vector<std::string> pool;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && p.age <= 34) pool.push_back(p.id);
    ai_offers(w, pool, false);
    // players decide, best offers first
    const double bar = fa_bar(w, day);
    std::set<std::string> withOffers;
    for (const auto& o : w.faOffers) withOffers.insert(o.playerId);
    for (const auto& id : withOffers) {
        const FaOffer* best = nullptr;
        double bestPull = 0;
        for (const auto& o : w.faOffers)
            if (o.playerId == id) {
                const double pl = offer_pull(w, o);
                if (pl > bestPull) { bestPull = pl; best = &o; }
            }
        if (!best || bestPull < bar) continue;
        const FaOffer chosen = *best;
        if (!sign_offer(w, chosen, "free agency").empty())
            w.faOffers.erase(std::remove_if(w.faOffers.begin(), w.faOffers.end(), [&](const FaOffer& o) { return o.playerId == id && o.team == chosen.team; }), w.faOffers.end());
    }
    // offer sheets for tendered RFAs, until the deadline
    if (w.today <= w.year.day_of("rfa_offer_deadline")) {
        Rng r = w.rng("offer-sheets");
        for (const auto& [id, c] : w.contracts) {
            if (c.kind != "rfa_tender" || c.tenderKind == "erfa") continue;
            const Player* p = w.player(id);
            if (!p || !r.chance(F(w).at("sheetChancePerDay").get<double>())) continue;
            for (const auto& t : w.L.teams) {
                if (t.id == c.teamId) continue;
                if (w.value(*p, t.id) < worst_starter(w, t.id, p->group) + F(w).at("sheetMargin").get<double>()) continue;
                const Money apy = static_cast<Money>(static_cast<double>(market_apy(w, *p, cap_season(w))) * 1.05);
                if (offer_sheet(w, t.id, id, 4, apy).empty()) break;
            }
        }
    }
    // the old team decides on sheets after the match window
    std::vector<OfferSheet> due;
    for (const auto& sh : w.offerSheets)
        if (!sh.decided && w.today - sh.day >= w.figures.offerSheetMatchDays) due.push_back(sh);
    for (const auto& sh : due) {
        const Player* p = w.player(sh.playerId);
        bool match = p && static_cast<double>(market_apy(w, *p, cap_season(w))) * 1.1 >= static_cast<double>(sh.apy);
        if (match) {
            const Money cost = offer_sheet_match_cost(w, sh);
            if (cap_room(w, sh.oldTeam, cap_season(w)) < cost) ai_make_cap_room(w, sh.oldTeam, cost, false); // restructures only: not worth cutting players for
            match = cap_room(w, sh.oldTeam, cap_season(w)) >= cost;
        }
        if (!match_offer_sheet(w, sh.oldTeam, sh.playerId, match).empty() && match) match_offer_sheet(w, sh.oldTeam, sh.playerId, false);
    }
}

std::string offer_sheet(World& w, const std::string& team, const std::string& id, int years, Money apy)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.kind != "rfa_tender" || it->second.tenderKind == "erfa") return id + " is not a tendered restricted free agent";
    if (w.today > w.year.day_of("rfa_offer_deadline")) return "the offer-sheet deadline has passed";
    if (it->second.teamId == team) return "his own team can't sign him to a sheet";
    for (const auto& sh : w.offerSheets)
        if (sh.playerId == id && !sh.decided) return "he already has a sheet to decide";
    if (apy > cap_room(w, team, cap_season(w)) - outstanding(w, team)) return team + " lacks the cap room";
    w.offerSheets.push_back({id, team, it->second.teamId, years, apy, w.today, it->second.tenderKind, false, false});
    w.log_tx(team, "offer_sheet", id, "$" + std::to_string(apy / 1000) + "K a year for " + std::to_string(years) + " years", it->second.teamId);
    return "";
}

Money offer_sheet_match_cost(const World& w, const OfferSheet& sh)
{
    const Player* p = w.player(sh.playerId);
    auto it = w.contracts.find(sh.playerId);
    if (!p || it == w.contracts.end()) return 0;
    ContractTerms t = market_terms(w, *p, sh.apy);
    t.years = sh.years;
    const Contract n = build_contract(w, *p, sh.oldTeam, "veteran", cap_season(w), t);
    return cap_hit(w, n, cap_season(w)) - cap_hit(w, it->second, cap_season(w));
}

std::string match_offer_sheet(World& w, const std::string& oldTeam, const std::string& id, bool match)
{
    OfferSheet* sh = nullptr;
    for (auto& x : w.offerSheets)
        if (x.playerId == id && x.oldTeam == oldTeam && !x.decided) sh = &x;
    if (!sh) return "no offer sheet to decide";
    sh->decided = true;
    sh->matched = match;
    Player* p = w.player(id);
    if (!p || p->teamId != oldTeam || !w.contracts.count(id)) return "he is no longer with " + oldTeam; // cut or retired meanwhile
    if (match) {
        // the old team keeps him on the sheet's terms, if it has the cap room for them
        const Money cost = offer_sheet_match_cost(w, *sh);
        if (cost > cap_room(w, oldTeam, cap_season(w))) {
            sh->decided = false;
            return oldTeam + " lacks the cap room to match";
        }
        Contract& c = w.contracts.at(id);
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season >= cap_season(w); }), c.years.end());
        ContractTerms t = market_terms(w, *p, sh->apy);
        t.years = sh->years;
        Contract n = build_contract(w, *p, oldTeam, "veteran", cap_season(w), t);
        n.id = c.id;
        c = n;
        w.log_tx(oldTeam, "offer_sheet_matched", id, "", sh->newTeam);
        return "";
    }
    // not matched: he goes to the new team; the old team gets the tender's pick from it
    w.contracts.erase(id);
    p->status = Status::FreeAgent;
    p->teamId.clear();
    ContractTerms t = market_terms(w, *p, sh->apy);
    t.years = sh->years;
    w.pendingContract = build_contract(w, *p, sh->newTeam, "veteran", cap_season(w), t);
    if (!sign_player(w, sh->newTeam, id, Status::Roster, "offer_sheet").empty()) {
        // couldn't fit after all: he returns on his tender
        w.pendingContract.reset();
        p->status = Status::Roster;
        p->teamId = oldTeam;
        return "the new team could not fit him";
    }
    const int round = sh->tenderKind == "first_round" ? 1 : sh->tenderKind == "second_round" ? 2 : sh->tenderKind == "original_round" ? std::max(1, w.file(id).draftRound) : 0;
    if (round > 0)
        for (DraftPick* pk : picks_of(w, sh->newTeam, w.upcoming_draft_year()))
            if (pk->round == round) { trade_picks(w, sh->newTeam, oldTeam, {pk->id}); break; }
    w.log_tx(sh->newTeam, "offer_sheet_not_matched", id, round > 0 ? "round " + std::to_string(round) + " pick to " + oldTeam : "no compensation", oldTeam);
    return "";
}

void fa_june1(World& w)
{
    // unsigned 80+ unrestricted free agents: their old team can tender 110 % of last salary for exclusive
    // rights after July 22 (B6). The AI tenders when the player would start for it.
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent || p.overall < F(w).at("june1TenderMinOverall").get<int>()) continue;
        auto fit = w.files.find(p.id);
        if (fit == w.files.end()) continue;
        const PlayerFile& f = fit->second;
        if (f.expiredFrom.empty() || f.expiredSeason != w.year.season) continue;
        w.june1Rights[p.id] = f.expiredFrom;
        w.log_tx(f.expiredFrom, "june1_tender", p.id, "110 % tender: exclusive rights after July 22 if unsigned");
    }
}

} // namespace fmgmt
