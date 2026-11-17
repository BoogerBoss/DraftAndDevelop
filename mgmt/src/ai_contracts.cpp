// AI GM contract work (MG18): staying cap-legal, tags, options, honours, and stand-ins for re-signing
// and free agency until negotiation (MG20) and free agency (MG21) replace them. Every move goes through
// the same calls a user makes (contracts.h, roster.h).
#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"

namespace fmgmt {

namespace {

std::string pos_key(const Player& p) { return p.group == "ST" ? p.position : p.group; }

// What releasing `id` today would save this season (cap hit minus the dead money it creates now).
Money release_saving(const World& w, const std::string& id)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end()) return 0;
    const Contract& c = it->second;
    const int s = cap_season(w);
    Money hit = cap_hit(w, c, s), dead = 0;
    const bool afterJune1 = w.today >= day_number(s, 6, 1);
    if (w.rules.leagueAndCap.capModel == CapModel::Full)
        for (const auto& y : c.years) {
            if (y.season < s) continue;
            if (y.season == s || !afterJune1) dead += y.proration + (y.guarantee == Guarantee::Full ? y.guaranteed : 0);
        }
    return hit - dead;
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
        for (Player* p : w.on_team(team, Status::Roster)) {
            const Money save = release_saving(w, p->id);
            if (save <= 0 || w.files.at(p->id).poachedLockUntil > w.today) continue;
            const double score = w.value(*p, team) - static_cast<double>(save) / 1.5e6;
            if (score < worstScore) { worstScore = score; worst = p; }
        }
        if (!worst || !release_player(w, team, worst->id, "cap room").empty()) return false;
    }
    return cap_room(w, team, s) >= need;
}

void ai_cap_compliance(World& w)
{
    for (const auto& t : w.L.teams) ai_make_cap_room(w, t.id, 0);
}

void ai_tags(World& w)
{
    const int s = cap_season(w);
    for (const auto& t : w.L.teams) {
        Player* best = nullptr;
        for (const auto& [id, c] : w.contracts) {
            if (c.teamId != t.id || c.last_real_season() != s || c.kind == "practice_squad") continue;
            Player* p = w.player(id);
            if (!p || p->overall < 82 || p->age > 30) continue;
            if (!best || p->overall > best->overall) best = p;
        }
        if (!best) continue;
        // tag him when the tag is fair value for him (the AI would rather extend him later)
        const Money tag = tag_amount_for(w, best->id, "franchise");
        if (static_cast<double>(tag) <= 1.25 * static_cast<double>(market_apy(w, *best, s + 1))) apply_tag(w, t.id, best->id, "franchise");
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
        const Money cap = league_cap(w, s + 1);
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
