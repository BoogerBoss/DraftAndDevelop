#include "footballmgmt/roster_games.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/audit.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

namespace {

const Json& RG(const World& w) { return w.dir.cached("roster/roster_games.json"); }

int personality_of(const World& w, const Player& p, const char* trait)
{
    const int i = w.pd.trait(trait);
    return i < 0 || static_cast<std::size_t>(i) >= p.personality.size() ? 10 : p.personality[static_cast<std::size_t>(i)];
}

int gm_trait(const World& w, const std::string& team, const char* trait)
{
    const std::string id = gm_of(w, team);
    const Staff* g = nullptr;
    for (const auto& st : w.st.staff)
        if (st.id == id) { g = &st; break; }
    const int i = w.pd.trait(trait);
    return !g || i < 0 || static_cast<std::size_t>(i) >= g->personality.size() ? 10 : g->personality[static_cast<std::size_t>(i)];
}

// the weakest value at the group among the team's active players (0 when it has none)
double weakest_at(const World& w, const std::string& team, const std::string& group)
{
    double v = 1e9;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->group == group) v = std::min(v, w.value(*q, team));
    return v > 1e8 ? 0 : v;
}

double weakest_any(const World& w, const std::string& team)
{
    double v = 1e9;
    for (const Player* q : w.on_team(team, Status::Roster)) v = std::min(v, w.value(*q, team));
    return v > 1e8 ? 0 : v;
}

int limit_room(const World& w, const std::string& team) { return roster_limit(w) - roster_count(w, team); }

} // namespace

int group_rank(const World& w, const std::string& team, const Player& p)
{
    const double mine = w.value(p, team);
    int rank = 1;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->id != p.id && q->group == p.group && w.value(*q, team) > mine) ++rank;
    return rank;
}

double poach_chance(const World& w, const std::string& team, double gap)
{
    const Json& P = RG(w).at("poach");
    const int winNow = w.teams.count(team) ? w.teams.at(team).philosophy.get("win_now") : 10;
    const double lean = 1.0 + (10 - winNow) * P.value("perRebuild", 0.04);
    return std::clamp(P.value("base", 0.12) * (1.0 + std::max(0.0, gap) / P.value("gapScale", 6.0)) * lean, 0.0, P.value("max", 0.6));
}

std::pair<std::string, std::string> staff_poach_pick(const World& w, const std::string& team, const Player& p)
{
    const Json& K = RG(w).at("keep");
    const double v = w.value(p, team), worst = weakest_any(w, team);
    const Contract keep = minimum_contract(w, p, team, cap_season(w));
    if (v > worst + K.value("promoteMargin", 2.0) && fits_under_cap(w, team, keep))
        return {"promote", "worth more than our weakest on the 53"};
    if (v > worst + K.value("raiseMargin", -2.0)) return {"raise", "close to our weakest on the 53: pay him to stay"};
    return {"let_go", "we have better at his spot"};
}

std::string poach_offer(World& w, const std::string& team, const std::string& id)
{
    const Player* p = w.player(id);
    if (!p || p->status != Status::PracticeSquad) return id + " is not on a practice squad";
    if (p->teamId == team) return "use a promotion for your own practice-squad player";
    for (const auto& o : w.poachOffers)
        if (o.playerId == id) return p->name() + " already has an offer to answer";
    if (const std::string e = poach_blocked(w, team, id); !e.empty()) return e;
    World::PoachOffer o;
    o.id = ++w.nextPoachId;
    o.day = w.today;
    o.decideDay = w.today + RG(w).at("keep").value("days", 1);
    o.team = team;
    o.from = p->teamId;
    o.playerId = id;
    // your window: a to-do; unanswered, it lapses (the staff pop-up, Rob 2026-12-12); delegated, the staff answer now
    const bool you = !w.userTeam.empty() && o.from == w.userTeam && (!w.rosterHold || staff_hold(w, o.from, "practice_squad")); // (headless: a to-do as before)
    const auto pick = staff_poach_pick(w, o.from, *p);
    o.staffPick = pick.first;
    o.staffWhy = pick.second;
    if (!you) o.answer = pick.first; // AI teams and delegated staff answer at once by value
    else o.userTodo = true;
    w.poachOffers.push_back(o);
    ++w.poachOffersMade;
    w.log_tx(team, "poach_offer", id, "a 53-man offer for " + p->name(), o.from);
    return "";
}

std::string answer_poach(World& w, int offerId, const std::string& answer)
{
    if (answer != "promote" && answer != "raise" && answer != "let_go") return "answer is promote, raise or let_go";
    for (auto& o : w.poachOffers)
        if (o.id == offerId) {
            o.answer = answer;
            o.userTodo = false;
            return "";
        }
    return "no such offer";
}

double poach_stay_chance(const World& w, const World::PoachOffer& o, const std::string& answer)
{
    const Json& C = RG(w).at("choice");
    const Player* p = w.player(o.playerId);
    if (!p) return 0;
    double s = answer == "promote" ? C.value("promoted", 0.85) : answer == "raise" ? C.value("raised", 0.35) : C.value("none", 0.08);
    s += (personality_of(w, *p, "loyalty") - 10) * C.value("perLoyalty", 0.02);
    // the better path: his spot there against his spot at home (on the 53 when promoted; otherwise behind all of them)
    const int there = group_rank(w, o.team, *p);
    int home = 1;
    for (const Player* q : w.on_team(o.from, Status::Roster)) if (q->group == p->group) ++home;
    if (answer == "promote") home = group_rank(w, o.from, *p);
    s += (there - home) * C.value("perRank", 0.05);
    return std::clamp(s, C.value("min", 0.02), C.value("max", 0.97));
}

void poach_daily(World& w)
{
    std::vector<World::PoachOffer> open;
    for (auto& o : w.poachOffers) {
        if (w.today < o.decideDay) { open.push_back(o); continue; }
        Player* p = w.player(o.playerId);
        if (!p || p->status != Status::PracticeSquad || p->teamId != o.from) continue; // he moved meanwhile
        // your window closed unanswered: it lapses (the NFL default: nothing offered, he may leave)
        std::string answer = o.answer.empty() ? (o.userTodo && staff_hold(w, o.from, "practice_squad") ? "let_go" : o.staffPick) : o.answer;
        if (answer == "promote") {
            const Contract keep = minimum_contract(w, *p, o.from, cap_season(w));
            if (limit_room(w, o.from) <= 0 && !staff_hold(w, o.from, "room")) { // (yours: no release for room; a full 53 raises instead)
                Player* c = cut_candidate(w, o.from, p->group);
                if (c && w.value(*c, o.from) < w.value(*p, o.from)) release_player(w, o.from, c->id, "made room to keep a practice-squad player");
            }
            if (limit_room(w, o.from) <= 0 || !fits_under_cap(w, o.from, keep)) answer = "raise";
        }
        // he weighs the two offers (his team's answer against the 53-man deal) and picks one
        Rng r = w.rng("poach-choice|" + o.playerId + "|" + std::to_string(o.id));
        const bool stays = r.chance(poach_stay_chance(w, o, answer));
        if (stays && answer == "raise") {
            if (auto c = w.contracts.find(o.playerId); c != w.contracts.end())
                if (ContractYear* y = c->second.year(cap_season(w)))
                    y->base = static_cast<Money>(static_cast<double>(y->base) * RG(w).at("keep").value("raiseFactor", 1.6));
            w.log_tx(o.from, "ps_raise", o.playerId, "raised his practice-squad pay to keep him");
        }
        if (stays && answer == "promote") {
            Contract keep = minimum_contract(w, *p, o.from, cap_season(w));
            w.contracts.erase(o.playerId);
            p->status = Status::Roster;
            w.file(o.playerId).elevated = false;
            attach_contract(w, keep);
            w.log_tx(o.from, "ps_promoted", o.playerId, "promoted to the 53 to keep him from " + w.L.team(o.team).fullName);
        }
        if (stays) {
            ++w.poachKept;
            if (answer == "promote") ++w.poachKeptPromoted;
            if (answer == "raise") ++w.poachKeptRaised;
            w.log_tx(o.from, "poach_refused", o.playerId, p->name() + " stayed (" + answer + ")", o.team);
            continue;
        }
        // he takes the offer: the poaching team signs him (making room if it must)
        if (limit_room(w, o.team) <= 0) {
            Player* c = cut_candidate(w, o.team, p->group);
            if (c && w.value(*c, o.team) < w.value(*p, o.team)) release_player(w, o.team, c->id, "made room for a poached player");
        }
        if (poach_player(w, o.team, o.playerId).empty()) {
            ++w.poachTaken;
            fill_active_roster(w, o.from);
        }
    }
    w.poachOffers = std::move(open);
}

void ai_poach_week(World& w)
{
    const Json& P = RG(w).at("poach");
    Rng r = w.rng("poach-week");
    for (const auto& t : w.L.teams) {
        const std::string& team = t.id;
        if (!w.userTeam.empty() && team == w.userTeam) continue; // you poach through "Sign off practice squad"
        const std::string g = neediest_group(w, team);
        if (g.empty() || (P.value("needOnly", true) && !need_open(w, team, g))) continue;
        const double worst = weakest_at(w, team, g);
        const Player* target = nullptr;
        double best = P.value("margin", 3.0);
        for (const auto& p : w.st.players) {
            if (p.status != Status::PracticeSquad || p.teamId == team || p.group != g || w.files.at(p.id).psProtected) continue;
            const double gap = w.value(p, team) - worst;
            if (gap > best) { best = gap; target = &p; }
        }
        if (!target || !r.chance(poach_chance(w, team, best))) continue;
        poach_offer(w, team, target->id);
    }
}

double claim_value(const World& w, const std::string& team, const Player& p)
{
    const Json& C = RG(w).at("claims");
    const int s = cap_season(w);
    Money hit = 0;
    if (auto c = w.waivedContracts.find(p.id); c != w.waivedContracts.end()) {
        if (const ContractYear* y = c->second.year(s)) hit = y->base;
    } else if (auto c2 = w.contracts.find(p.id); c2 != w.contracts.end()) {
        if (const ContractYear* y = c2->second.year(s)) hit = y->base;
    }
    const Money minS = minimum_salary(w, 0, s);
    const double overMin = std::max<Money>(0, hit - minS) / 1e6;
    return w.value(p, team) - overMin * C.value("costPerMillion", 1.5);
}

double guessed_claim_want(const World& w, const std::string& team, const std::string& rival, const Player& p)
{
    const Json& C = RG(w).at("claims");
    // the rival's healthy players at his group (depth and injuries are public), as `team` reads them
    double worst = 1e9;
    int n = 0;
    for (const Player* q : w.on_team(rival, Status::Roster))
        if (q->group == p.group && !w.injured(*q)) { worst = std::min(worst, w.value(*q, team)); ++n; }
    const int minN = w.policy.minimumByGroup.count(p.group) ? w.policy.minimumByGroup.at(p.group) : 1;
    // a need it just filled (a public signing) takes a clearly better player only, as the claim rule itself
    const double margin = w.policy.claimMargin * (need_open(w, rival, p.group) ? 1.0 : w.valuationData.at("audit").value("filledClaimFactor", 2.0));
    const double cv = claim_value(w, team, p); // his value after his contract's cost, as `team` reads him
    if (n < std::max(1, minN)) {
        // short of its minimum there: the rival takes anyone worth the margin; `team` is only as sure of him as its read
        const double sd = std::hypot(believed(w, team, p).overallSd, C.value("guessNoise", 3.0));
        return 0.5 * std::erfc(-(cv - margin) / (std::max(0.1, sd) * std::sqrt(2.0)));
    }
    // full depth there: a rival rarely claims, however good he reads from outside (it knows its own players better and
    // values an outside cut lower); measured at the cut-down, at most about one in ten
    const double x = (cv - worst - margin - C.value("fullMid", 2.0)) / C.value("fullScale", 4.0);
    return C.value("fullCap", 0.11) / (1.0 + std::exp(-x));
}

bool blocking_claim(const World& w, const std::string& team, const Player& p, const std::vector<std::string>& order, std::string* rival)
{
    const Json& C = RG(w).at("claims");
    // cheap
    Money hit = 0;
    if (auto c = w.waivedContracts.find(p.id); c != w.waivedContracts.end())
        if (const ContractYear* y = c->second.year(cap_season(w))) hit = y->base;
    if (static_cast<double>(hit) > C.value("cheapMax", 1.3) * static_cast<double>(minimum_salary(w, 0, cap_season(w)))) return false;
    // a division rival just behind in the order, guessed to want him at "Likely" or better (never read)
    const auto me = std::find(order.begin(), order.end(), team);
    if (me == order.end() || me + 1 == order.end()) return false;
    const std::string& next = *(me + 1);
    if (w.L.team(team).divisionId != w.L.team(next).divisionId) return false;
    const int comp = gm_trait(w, team, "competitiveness");
    if (comp <= 10) return false;
    if (guessed_claim_want(w, team, next, p) < C.value("likelyAt", 0.65)) return false;
    if (rival) *rival = next;
    Rng r = w.rng("block-claim|" + team + "|" + p.id);
    return r.chance(C.value("block", 0.25) * (comp - 10) / 10.0);
}

bool would_stash(const World& w, const std::string& team, const Player& p)
{
    if (!w.rules.roster.practiceSquadSize || practice_squad_veteran(w, p.id)) return false;
    double worst = 1e9;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->group == p.group) worst = std::min(worst, w.value(*q, team));
    if (worst > 1e8) return false;
    return w.value(p, team) >= worst - RG(w).at("stash").value("stashMargin", 3.0);
}

std::vector<std::string> likely_takers(const World& w, const std::string& fromTeam, const Player& p)
{
    std::vector<std::pair<double, std::string>> v;
    const double cv = claim_value(w, fromTeam, p);
    for (const auto& t : w.L.teams) {
        if (t.id == fromTeam) continue;
        const double gap = cv - visible_weakest(w, fromTeam, t.id, p.group);
        if (gap > w.policy.claimMargin) v.push_back({gap, t.id});
    }
    std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<std::string> out;
    const std::size_t n = static_cast<std::size_t>(RG(w).value("takers", 3));
    for (std::size_t i = 0; i < v.size() && i < n; ++i) out.push_back(v[i].second);
    return out;
}

double visible_weakest(const World& w, const std::string& viewer, const std::string& team, const std::string& group)
{
    double v = 1e9;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->group == group && !w.injured(*q)) v = std::min(v, w.value(*q, viewer));
    return v > 1e8 ? 0 : v;
}

double stash_return_estimate(const World& w, const std::string& team, const Player& p)
{
    const Json& S = RG(w).at("stash");
    // the teams its staff think would want him: his value as they read him over the weakest they can see there
    const double mine = w.value(p, team);
    int rivals = 0;
    for (const auto& t : w.L.teams)
        if (t.id != team && mine > visible_weakest(w, team, t.id, p.group)) ++rivals;
    // his loyalty: his own club knows him
    const double c = S.value("comeBack", 0.8) + (personality_of(w, p, "loyalty") - 10) * S.value("perLoyalty", 0.02) - rivals * S.value("perRival", 0.06);
    return std::clamp(c, S.value("min", 0.15), S.value("max", 0.95));
}

int stash_limit(const World& w) { return static_cast<int>(RG(w).at("stash").value("maxPerTeam", 6)); }

double stash_return_chance(const World& w, const std::string& team, const Player& p)
{
    const Json& S = RG(w).at("stash");
    // other teams that would want him: those he'd beat their weakest active player at his group (their squads may be
    // empty at the cut-down, so the 53 is the yardstick)
    int rivals = 0;
    for (const auto& t : w.L.teams)
        if (t.id != team && w.value(p, t.id) > weakest_at(w, t.id, p.group)) ++rivals;
    const double c = S.value("comeBack", 0.8) + (personality_of(w, p, "loyalty") - 10) * S.value("perLoyalty", 0.02) - rivals * S.value("perRival", 0.06);
    return std::clamp(c, S.value("min", 0.15), S.value("max", 0.95));
}

void stash_cleared(World& w, const std::string& id)
{
    auto it = w.stashes.find(id);
    if (it == w.stashes.end()) return;
    const std::string team = it->second;
    w.stashes.erase(it);
    Player* p = w.player(id);
    if (!p || p->status != Status::FreeAgent) return;
    if (staff_hold(w, team, "practice_squad")) { // the staff pop-up (Rob 2026-12-12): left alone, he stays a free agent
        staff_ask(w, team, "practice_squad", "re-sign " + p->position + " " + p->name() + " to the practice squad (he cleared waivers; the squad's least valuable goes if it's full)",
                  "stash|" + id);
        return;
    }
    stash_return(w, team, id);
}

std::string stash_return(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->status != Status::FreeAgent) return "he signed elsewhere";
    Rng r = w.rng("stash|" + id);
    const bool comes = r.chance(stash_return_chance(w, team, *p));
    if (comes && !sign_to_practice_squad(w, team, id).empty()) {
        // the squad filled while he was on waivers: his spot goes back to him over its least valuable player
        const Player* worst = nullptr;
        for (const Player* q : w.on_team(team, Status::PracticeSquad))
            if (!worst || w.value(*q, team) < w.value(*worst, team)) worst = q;
        if (worst && w.value(*worst, team) < w.value(*p, team)) release_player(w, team, worst->id, "made room for a returning stash");
    }
    if (comes && (w.player(id)->status == Status::PracticeSquad || sign_to_practice_squad(w, team, id).empty())) {
        ++w.stashReturned;
        w.log_tx(team, "stash_returned", id, p->name() + " cleared waivers and came back to the practice squad");
        return "";
    }
    ++w.stashLost;
    return comes ? "no spot on the practice squad" : "he chose to go elsewhere";
}

} // namespace fmgmt
