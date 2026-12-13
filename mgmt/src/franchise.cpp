#include "footballmgmt/prof.h"
#include "footballmgmt/eras.h"
#include "footballmgmt/season_review.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/analytics.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/hot_seat.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/fa_pool.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/talks.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/injured_list.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/agency.h"
#include "footballmgmt/agents.h"
#include "footballmgmt/roster_view.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/contract_grades.h"
#include "footballmgmt/consensus.h"
#include "footballmgmt/draft_ai.h"
#include "footballmgmt/draft_grades.h"
#include "footballmgmt/scout_review.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/contract_bets.h"
#include "footballmgmt/trade_tools.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/news.h"
#include "footballmgmt/odds.h"
#include "footballmgmt/av_soak.h"
#include "footballmgmt/sense_soak.h"
#include "footballmgmt/weekly.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/likelihood.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/offseason_plan.h"
#include "footballmgmt/camp_theme.h"
#include "footballmgmt/reports.h"
#include "footballmgmt/health.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/discipline.h"
#include "footballmgmt/story.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/business.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/generator.h"
#include "footballmgmt/hall_of_fame.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/plan_mode.h"
#include "footballmgmt/roster_games.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/tx_history.h"
#include "footballmgmt/staff.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/brand.h"
#include "footballmgmt/spring_league.h"
#include "footballmgmt/stadium.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/almanac.h"

namespace fmgmt {

namespace {

int poisson(Rng& rng, double lambda)
{
    const double limit = std::exp(-lambda);
    int k = 0;
    double p = 1.0;
    do {
        ++k;
        p *= rng.unit();
    } while (p > limit && k < 30);
    return k - 1;
}

int playoff_rounds(const League& L)
{
    const int seeds = L.seeds_per_conference(), byes = L.rules.leagueAndCap.playoffByes;
    int survivors = byes + (seeds - byes) / 2, rounds = 1;
    while (survivors > 1) { survivors /= 2; ++rounds; }
    return rounds + (L.conferences.size() > 1 ? 1 : 0);
}

bool is_specialist_last(World& w, const Player& p)
{
    if (p.group != "ST") return false;
    int same = 0;
    for (const Player* q : w.on_team(p.teamId, Status::Roster)) same += q->position == p.position && !w.injured(*q);
    return same <= 1;
}

int group_count(World& w, const std::string& team, const std::string& g, bool healthyOnly)
{
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) n += p->group == g && (!healthyOnly || !w.injured(*p));
    return n;
}

// The draft order for next season: non-playoff teams worst first, then playoff teams by the round they
// went out in (record breaks ties), the champion last.
std::vector<std::string> draft_order_after(const World& w, const SeasonResult& s)
{
    std::map<std::string, int> out; // round eliminated (higher = later); non-playoff 0
    for (const auto& t : s.standings.teams) out[t.teamId] = t.seed > 0 ? 1 : 0;
    int r = 1;
    for (const auto& round : s.bracket.rounds) {
        for (const auto& g : round.games) {
            const std::string loser = g.winner == g.home ? g.away : g.home;
            out[loser] = std::max(out[loser], r + 1);
        }
        if (round.conference.empty() || round.conference == w.L.conferences.back().id) ++r;
    }
    if (!s.bracket.champion.empty()) out[s.bracket.champion] = 1000;
    std::vector<std::string> order;
    for (const auto& t : w.L.teams) order.push_back(t.id);
    std::stable_sort(order.begin(), order.end(), [&](const std::string& a, const std::string& b) {
        if (out[a] != out[b]) return out[a] < out[b];
        const auto& ra = s.standings.of(a);
        const auto& rb = s.standings.of(b);
        if (ra.pct() != rb.pct()) return ra.pct() < rb.pct();
        return ra.pf - ra.pa < rb.pf - rb.pa;
    });
    return order;
}

double ps_value_impl(const World& w, const Player& p, const std::string& team)
{
    // practice squads favour young players with room to grow
    return w.value(p, team) + 0.4 * std::max(0, p.potential(w.pd) - p.overall) - 0.8 * std::max(0, p.age - 24);
}

std::map<std::string, double> healthy_strength(World& w)
{
    build_all_depth_charts(w);
    std::map<std::string, double> s;
    for (const auto& t : w.L.teams) s[t.id] = chart_strength(w, t.id);
    return s;
}

void record_game(World& w, const std::string& team)
{
    const GameDay gd = game_day_actives(w, team);
    if (w.part() == "regular") ++w.dressed[static_cast<int>(gd.actives.size())]; // roster cover soak
    const auto shares = snap_shares(w, team);
    Rng r = w.rng("production/" + team);
    std::set<std::string> special;
    const auto& chart = w.teams.at(team).depth.chart;
    if (auto it = chart.find("special"); it != chart.end())
        for (const auto& [slot, ids] : it->second)
            if (!ids.empty()) special.insert(ids.front());
    for (const auto& id : gd.actives) {
        const Player* p = w.player(id);
        auto it = shares.find(id);
        const double share = it == shares.end() ? 0.0 : it->second;
        SeasonLine& l = w.file(id).line(w.year.season, team);
        l.gamesActive++;
        l.gamesStarted += share >= 0.5;
        l.snaps += share > 0 ? share : (special.count(id) ? 0.25 : 0.02); // specialists and core special-teamers
        if (share > 0) l.production += share * ((p->overall - 50) / 25.0 + r.gauss(0, 0.35));
        else if (special.count(id)) l.production += 0.25 * ((p->overall - 50) / 25.0);
    }
    // progression 5c / #26 5: the week's snaps by the role he filled; #27: late-and-close games count as big-game snaps
    {
        int margin = 99;
        for (const auto& res : w.season.results)
            if ((res.home == team || res.away == team) && res.week == w.current_week()) margin = std::abs(res.homeScore - res.awayScore);
        const auto roles = role_snap_shares(w, team);
        for (const auto& id : gd.actives) {
            auto it = roles.find(id);
            if (it == roles.end()) continue;
            PlayerFile& f = w.file(id);
            double total = 0;
            for (const auto& [role, sh] : it->second) { f.devGame[role] += std::min(1.0, sh); total += sh; }
            if (margin <= w.gen.prog.classes.value("clutch", Json::object()).value("closeMargin", 8)) f.bigSnaps += std::min(1.0, total);
        }
    }
    rust_after_game(w, team, shares); // MG25
    health_after_game(w, team, shares); // MG26: wear, aggravation
    for (const Player* p : w.on_team(team, Status::Roster)) w.file(p->id).line(w.year.season, team).gamesOnPay++;
    for (const Player* p : w.on_team(team, Status::PracticeSquad))
        if (w.files.at(p->id).elevated) w.file(p->id).line(w.year.season, team).gamesOnPay++;
    for (const Player* p : w.on_team(team, Status::Reserve)) {
        const Reserve res = w.files.at(p->id).reserve;
        if (res == Reserve::IR || res == Reserve::PUP) w.file(p->id).line(w.year.season, team).gamesOnPay++;
    }
}

void injuries_after_game(World& w, const std::string& team, const std::vector<GameInjuryReport>* fromGame)
{
    // the game just played counts as one missed for everyone already hurt
    for (auto& p : w.st.players)
        if (p.teamId == team) {
            PlayerFile& f = w.file(p.id);
            if (f.injuryGames > 0) { f.injuryGames--; ++f.injurySpellGames; } // queue 20 soak: the spell in games
            if (f.suspendedGames > 0) f.suspendedGames--; // MG29: a game served
        }
    if (!w.rules.sliders.injuries) return;
    Rng r = w.rng("injury/" + team);
    const GameDay gd = game_day_actives(w, team);
    if (fromGame) {
        // #93: the game engine (the sim) had them on plays: each recorded as it happened (its body area and class), the
        // injury slider thinning them; illness, which no play causes, still rolls here at its share of the rate.
        for (const GameInjuryReport& g : *fromGame)
            if (g.team == team && !g.playerId.empty() && (w.rules.sliders.injuryRate >= 1.0 || r.chance(w.rules.sliders.injuryRate)))
                inflict_game_injury(w, team, g, r);
        const double ill = w.policy.injuriesPerTeamPerGame * w.rules.sliders.injuryRate * 3.0 / 101.0; // illness: 3 of #33's 101 shares
        for (int k = poisson(r, ill); k > 0 && !gd.actives.empty(); --k)
            inflict_injury(w, team, gd.actives[static_cast<std::size_t>(r.range(0, static_cast<int>(gd.actives.size()) - 1))], "illness", r, "illness");
        return;
    }
    const int n = poisson(r, w.policy.injuriesPerTeamPerGame * w.rules.sliders.injuryRate * prevention_mult(w, team)); // #32: prevention
    // MG26 / #32 / #33: the tired, the worn, the rusty, those in a re-injury window and the high-risk positions
    // are hurt more often
    std::vector<double> pw;
    for (const auto& id : gd.actives) pw.push_back(injury_pick_weight(w, *w.player(id), w.files.at(id)));
    for (int k = 0; k < n && !gd.actives.empty(); ++k) {
        const std::string& id = gd.actives[static_cast<std::size_t>(r.weighted(pw))];
        inflict_injury(w, team, id, "injury", r);
    }
}

void register_waiver_interest(World& w)
{
    std::set<std::string> blockedToday; // #58 A3 "rare": one blocking claim a club a day (a cut-down day has dozens of players)
    for (auto& p : w.st.players) {
        if (p.status != Status::Waivers || w.files.at(p.id).waiverDay != w.today) continue;
        for (const auto& t : w.L.teams) {
            if (t.id == w.files.at(p.id).waivedBy) continue;
            if (staff_hold(w, t.id, "waivers")) continue; // M3: your claims are yours (claim_waiver)
            auto ks = keepers(w, t.id, p.group);
            const int minN = w.policy.minimumByGroup.count(p.group) ? w.policy.minimumByGroup.at(p.group) : 1;
            const double worst = ks.size() > static_cast<std::size_t>(std::max(0, minN - 1)) && !ks.empty() ? w.value(*ks.back(), t.id) : 0;
            // AV7: a need filled this week takes a clearly better player only
            const double margin = w.policy.claimMargin * (need_open(w, t.id, p.group) ? 1.0 : w.valuationData.at("audit").value("filledClaimFactor", 2.0));
            if (claim_value(w, t.id, p) > worst + margin) w.waiverInterest[p.id].insert(t.id); // #58 A3: after his contract's cost
        }
        // #58 A3: a rare blocking claim, just ahead of a division rival it guesses wants him (Rob 2026-12-02: a guess
        // from what it can see; no team's real claim, the human team's included, is read to decide it)
        {
            const auto order = waiver_order(w);
            auto& claims = w.waiverInterest[p.id];
            for (const auto& t : order) {
                std::string rival;
                if (!claims.count(t) && t != w.files.at(p.id).waivedBy && !blockedToday.count(t) && blocking_claim(w, t, p, order, &rival)) {
                    if (!claims.count(rival)) ++w.blockClaimsWasted; // the soak's tally only: the rival never wanted him
                    claims.insert(t);
                    blockedToday.insert(t);
                    ++w.blockClaims;
                    w.log_tx(t, "blocking_claim", p.id, "claims him ahead of a division rival");
                    break;
                }
            }
            if (claims.empty()) w.waiverInterest.erase(p.id);
        }
    }
}

// MG24M: after the cut-down an anchored veteran signs only when the team's offer (his market value x the
// role he'd have there: an injury hole raises it) covers his ask.
bool takes_in_season_offer(const World& w, const std::string& team, const Player& p)
{
    if (w.today < w.year.day_of("cutdown") || veteran_anchor(w, p) <= 0) return true;
    const double offer = static_cast<double>(market_apy(w, p, cap_season(w))) * trade_role_scale(w, team, p);
    return offer >= static_cast<double>(player_ask(w, p.id, team).apy);
}

Player* best_free_agent(World& w, const std::string& team, const std::string& group, double minValue)
{
    // #81 A3: the emergency list first (the best ones the team knows), then the pool
    w.lastFaFromList = false;
    if (const Shortlist* l = find_shortlist(w, team, "emergency")) {
        Player* pick = nullptr;
        for (const auto& e : l->entries) {
            Player* p = w.player(e.playerId);
            if (p && p->status == Status::FreeAgent && (group.empty() || p->group == group) && w.value(*p, team) >= minValue &&
                (!pick || w.value(*p, team) > w.value(*pick, team)) && takes_in_season_offer(w, team, *p))
                pick = p;
        }
        if (pick) { w.lastFaFromList = true; return pick; }
    }
    Player* best = nullptr;
    for (auto& p : w.st.players)
        if (p.status == Status::FreeAgent && (group.empty() || p.group == group) && w.value(p, team) >= minValue && (!best || w.value(p, team) > w.value(*best, team)) &&
            takes_in_season_offer(w, team, p))
            best = &p;
    return best;
}

// MG24M: still unsigned after week N, a veteran may retire (weekly, by age and competitiveness).
void unsigned_veterans_retire(World& w)
{
    const Json& A = w.faData.at("veteranAnchor");
    const int zw = A.value("zeroAfterWeek", 4);
    bool weekly = false;
    for (std::size_t i = static_cast<std::size_t>(std::max(0, zw - 1)); i < w.year.weekGames.size(); ++i) weekly = weekly || w.today == w.year.weekGames[i] + 1;
    if (!weekly) return;
    Rng r = w.rng("unsigned-retire");
    const int minAge = A.value("retireMinAge", 30);
    std::set<std::string> gone;
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent || p.age < minAge) continue;
        auto f = w.files.find(p.id);
        if (f == w.files.end() || f->second.seasons.empty()) continue;
        const double comp = p.personality[static_cast<std::size_t>(w.pd.trait("competitiveness"))];
        const double chance = (A.value("weeklyBase", 0.06) + A.value("perYearOver", 0.01) * (p.age - minAge)) * std::max(0.1, 1.0 - A.value("competitivenessPull", 0.3) * (comp - 10) / 10.0);
        if (!r.chance(chance)) continue;
        record_retirement(w, p);
        archive_retired_player(w, p); // #71: his page lives on
        w.log_tx("", "retire", p.id, "unsigned veteran");
        ++w.unsignedRetired; // #81 soak
        w.unsignedRetired31 += p.age >= 31;
        gone.insert(p.id);
    }
    if (gone.empty()) return;
    w.st.players.erase(std::remove_if(w.st.players.begin(), w.st.players.end(), [&](const Player& p) { return gone.count(p.id) > 0; }), w.st.players.end());
    w.reindex();
}

} // namespace

// (#58: shared with roster_games.cpp)
std::string neediest_group(World& w, const std::string& team)
{
    // a group below its legal minimum first; then the audit's most urgent open need (AV7); then the thinnest group
    std::string need;
    double gap = -1e9;
    for (const auto& [g, n] : w.policy.minimumByGroup) {
        const double d = n - group_count(w, team, g, true);
        if (d > gap) { gap = d; need = g; }
    }
    if (gap > 0) return need;
    if (const std::string t = top_need(w, team); !t.empty()) return t;
    // tuning (2026-11-21): the thinnest group not already filled this week (a filled need stays closed for 7 days)
    std::string open;
    double openGap = -1e9;
    for (const auto& [g, n] : w.policy.minimumByGroup) {
        const double d = n - group_count(w, team, g, true);
        if (d > openGap && need_open(w, team, g)) { openGap = d; open = g; }
    }
    return open.empty() ? need : open;
}

void fill_active_roster(World& w, const std::string& team)
{
    if (staff_hold(w, team, "cover")) return; // M3: yours (roster cover to-dos)
    for (int guard = 0; guard < 10 && w.count(team, Status::Roster) < w.rules.roster.rosterSize; ++guard) {
        const std::string g = neediest_group(w, team);
        // promote the best practice-squad player at that group, else sign the best free agent
        Player* best = nullptr;
        for (Player* p : w.on_team(team, Status::PracticeSquad))
            if (p->group == g && !w.injured(*p) && (!best || w.value(*p, team) > w.value(*best, team))) best = p;
        if (best && promote_from_practice_squad(w, team, best->id).empty()) { ++w.shortPromoted; continue; } // #81 soak
        Player* fa = best_free_agent(w, team, g, w.policy.inSeasonSignMinimumValue);
        // tuning (2026-11-21): else the best free agent at a group whose need is still open; only then anyone
        if (!fa) {
            Player* open = nullptr;
            for (const auto& [og, n] : w.policy.minimumByGroup) {
                if (!need_open(w, team, og)) continue;
                Player* c = best_free_agent(w, team, og, w.policy.inSeasonSignMinimumValue);
                if (c && (!open || w.value(*c, team) > w.value(*open, team))) open = c;
            }
            fa = open;
        }
        if (!fa) fa = best_free_agent(w, team, "", w.policy.inSeasonSignMinimumValue);
        if (!fa) break;
        const bool fromList = w.lastFaFromList;
        if (sign_player(w, team, fa->id, Status::Roster).empty()) { ++w.shortSigned; w.shortFromList += fromList; continue; } // #81 soak
        {
            // cap-tight: restructure only (releasing someone to sign someone leaves the roster just as short,
            // which looped daily), then try the cheapest free agent who clears the bar; else stay short
            ai_make_cap_room(w, team, minimum_salary(w, w.file(fa->id).credited, cap_season(w)) * 2, false);
            if (sign_player(w, team, fa->id, Status::Roster).empty()) continue;
            Player* cheap = nullptr;
            for (auto& p : w.st.players)
                if (p.status == Status::FreeAgent && w.value(p, team) >= w.policy.inSeasonSignMinimumValue &&
                    (!cheap || w.file(p.id).credited < w.file(cheap->id).credited || (w.file(p.id).credited == w.file(cheap->id).credited && w.value(p, team) > w.value(*cheap, team))))
                    cheap = &p;
            if (!cheap || !sign_player(w, team, cheap->id, Status::Roster).empty()) break;
        }
    }
}

namespace {

} // namespace

double ps_value(const World& w, const Player& p, const std::string& team) { return ps_value_impl(w, p, team); }

std::vector<Player*> keepers(World& w, const std::string& team, const std::string& group)
{
    std::vector<Player*> out;
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == group && !w.injured(*p)) out.push_back(p);
    std::stable_sort(out.begin(), out.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) > w.value(*b, team); });
    return out;
}

Player* cut_candidate(World& w, const std::string& team, const std::string& groupHint, bool healthyOnly)
{
    Player* worst = nullptr;
    double worstV = 1e9;
    for (Player* p : w.on_team(team, Status::Roster)) {
        if (w.files.at(p->id).poachedLockUntil > w.today) continue;
        if (is_specialist_last(w, *p)) continue;
        if (healthyOnly && w.injured(*p)) continue;
        const int minN = w.policy.minimumByGroup.count(p->group) ? w.policy.minimumByGroup.at(p->group) : 0;
        if (p->group != groupHint && group_count(w, team, p->group, healthyOnly) <= minN) continue;
        double v = w.value(*p, team);
        if (p->group == groupHint) v -= 1.0; // a like-for-like swap is preferred
        if (v < worstV) { worstV = v; worst = p; }
    }
    return worst;
}

// A group below its policy minimum on the 53 (a roster with two defensive linemen and nine edge rushers): promote
// the best practice-squad player there, else sign the best free agent there, releasing the weakest player of a group
// above its own minimum when the roster is full. Game-day elevations cover injuries; this covers the roster itself.
static void fill_group_minimums(World& w, const std::string& team)
{
    if (staff_hold(w, team, "cover")) return; // M3: yours (roster cover to-dos)
    for (const auto& [g, n] : w.policy.minimumByGroup)
        for (int guard = 0; guard < n && group_count(w, team, g, false) < n; ++guard) {
            Player* ps = nullptr;
            for (Player* p : w.on_team(team, Status::PracticeSquad))
                if (p->group == g && !w.injured(*p) && (!ps || w.value(*p, team) > w.value(*ps, team))) ps = p;
            Player* fa = ps ? nullptr : best_free_agent(w, team, g, -1e9);
            if (!ps && !fa) break;
            if (w.count(team, Status::Roster) >= w.rules.roster.rosterSize) {
                Player* c = cut_candidate(w, team, "", true); // never from a group at its minimum, never the hurt
                if (!c || c->group == g || !release_player(w, team, c->id, "made room: " + g + " below its minimum").empty()) break;
            }
            const bool fromList = w.lastFaFromList;
            if (!(ps ? promote_from_practice_squad(w, team, ps->id) : sign_player(w, team, fa->id, Status::Roster)).empty()) break; // no room: stay short (elevations cover game day)
            if (ps) ++w.shortPromoted; else { ++w.shortSigned; w.shortFromList += fromList; } // #81 soak
        }
}

// ------------------------------------------------------------------ roster cover (Rob 2026-12-08)
// docs/design/roster-injury-methodology.md: a team dresses a full, balanced 48 through its injuries with the cheapest
// tool: elevations game by game, a promotion or a signing once a hole lasts, room from the least valuable healthy player.
namespace {

const Json& CV(const World& w)
{
    static const Json empty = Json::object();
    return w.policy.cover.is_object() ? w.policy.cover : empty;
}
double cv_num(const World& w, const char* k, double d) { return CV(w).value(k, d); }
int group_minimum(const World& w, const std::string& g)
{
    auto it = w.policy.minimumByGroup.find(g);
    return it == w.policy.minimumByGroup.end() ? 0 : it->second;
}
const InjuryReportWeek* report_for(const World& w, const std::string& team, int week)
{
    const auto& rs = w.teams.at(team).injuryReports;
    if (rs.empty() || rs.back().week != week || rs.back().season != w.year.season) return nullptr;
    return &rs.back();
}
// the doctor's odds he plays: healthy 1; on this week's report by its designation (cover.odds); else 0
double play_odds(const World& w, const InjuryReportWeek* rep, const Player& p)
{
    if (!w.injured(p)) return 1.0;
    if (rep)
        for (const auto& l : rep->lines)
            if (l.playerId == p.id) {
                if (l.designation == "Out" || !CV(w).contains("odds")) return 0.0;
                return CV(w).at("odds").value(l.designation, 0.0);
            }
    return 0.0;
}
bool can_elevate(const World& w, const Player& p)
{
    const PlayerFile& f = w.files.at(p.id);
    return !f.elevated && !w.injured(p) && f.elevations < w.rules.roster.elevationsPerPlayerPerSeason;
}
Player* best_on_squad(World& w, const std::string& team, const std::string& g, bool toElevate)
{
    Player* best = nullptr;
    for (Player* p : w.on_team(team, Status::PracticeSquad)) {
        if (!g.empty() && p->group != g) continue;
        if (toElevate ? !can_elevate(w, *p) : w.injured(*p)) continue;
        if (!best || w.value(*p, team) > w.value(*best, team)) best = p;
    }
    return best;
}

// a street free agent (no one left at the group in the pool): a fringe young player looking for a camp, made like the
// undrafted pool's (udfaPool's mean less cover.streetBelow)
Player* street_free_agent(World& w, const std::string& g)
{
    PlayerGenerator pg(w.pd, w.gen);
    pg.next_id = w.st.nextPlayerId;
    pg.note(w.st.players);
    Rng r(w.seed ^ Rng::hash("street/" + std::to_string(w.year.season) + "/" + g + "/" + std::to_string(w.today) + "/" + std::to_string(w.campBodies)));
    PlayerSpec s;
    s.group = g;
    s.role = w.gen.depthRoles.at(g).front();
    s.targetOverall = std::clamp(r.gauss(w.policy.udfaPoolMean - cv_num(w, "streetBelow", 2), w.policy.udfaPoolSd), 40.0, 60.0);
    s.age = r.range(23, 26);
    s.status = Status::FreeAgent;
    s.season = w.year.season;
    Player p = pg.make(s, r);
    p.classYear = w.year.season - (p.age - 22);
    const std::string id = p.id;
    w.st.players.push_back(std::move(p));
    w.st.nextPlayerId = pg.next_id;
    w.reindex();
    return w.player(id);
}

} // namespace

void cover_game_day(World& w, const std::string& team, int week, bool elevate)
{
    const InjuryReportWeek* rep = report_for(w, team, week);
    std::map<std::string, double> have;
    double total = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const double o = play_odds(w, rep, *p);
        have[p->group] += o;
        total += o;
    }
    for (const Player* p : w.on_team(team, Status::PracticeSquad))
        if (w.files.at(p->id).elevated && !w.injured(*p)) { have[p->group] += 1; total += 1; }
    TeamFile& tf = w.teams.at(team);
    const int limit = w.rules.roster.elevationsPerGame;
    auto lift = [&](Player* p) {
        if (!elevate || !p || !elevate_player(w, team, p->id).empty()) return false;
        have[p->group] += 1;
        total += 1;
        ++w.coverElevations;
        return true;
    };
    // 1. a group short of its game-day need
    std::set<std::string> shortAt;
    for (const auto& [g, n] : w.policy.minimumByGroup) {
        if (have[g] >= n - 1e-9) continue;
        shortAt.insert(g);
        while (have[g] < n - 1e-9 && tf.elevatedThisGame < limit)
            if (!lift(best_on_squad(w, team, g, true))) break;
    }
    // 2. the total: up to the actives (and a cushion), the best fit (value, more where a group is thin)
    const double target = cv_num(w, "activesTarget", 48) + cv_num(w, "cushion", 0);
    const double thinBonus = cv_num(w, "thinBonus", 4);
    while (total < target - 1e-9 && tf.elevatedThisGame < limit) {
        Player* best = nullptr;
        double bestV = -1e18;
        for (Player* p : w.on_team(team, Status::PracticeSquad)) {
            if (!can_elevate(w, *p)) continue;
            const double v = w.value(*p, team) + thinBonus * std::max(0.0, group_minimum(w, p->group) + 1 - have[p->group]);
            if (v > bestV) { bestV = v; best = p; }
        }
        if (!lift(best)) break;
    }
    // 3. a better player than the one who'd dress last: a practice-squad man worth more (by betterBy) than the 48th of
    // the expected actives comes up over a healthy scratch (real teams elevate about 1.4 a game, short or not)
    while (tf.elevatedThisGame < limit) {
        std::vector<double> vals;
        for (const Player* p : w.on_team(team, Status::Roster))
            if (play_odds(w, rep, *p) >= 0.5) vals.push_back(w.value(*p, team));
        for (const Player* p : w.on_team(team, Status::PracticeSquad))
            if (w.files.at(p->id).elevated && !w.injured(*p)) vals.push_back(w.value(*p, team));
        const std::size_t n48 = static_cast<std::size_t>(cv_num(w, "activesTarget", 48));
        if (vals.size() < n48) break; // (step 2 couldn't fill: nobody left)
        std::nth_element(vals.begin(), vals.begin() + static_cast<std::ptrdiff_t>(n48 - 1), vals.end(), std::greater<double>());
        const double last = vals[n48 - 1];
        Player* best = best_on_squad(w, team, "", true);
        if (!best || w.value(*best, team) < last + cv_num(w, "betterBy", 0) || !lift(best)) break;
    }
    for (const auto& [g, n] : w.policy.minimumByGroup) tf.coverStreak[g] = shortAt.count(g) ? tf.coverStreak[g] + 1 : 0;
    ++w.coverTeamGames;
    // the soak: injured players held on the 53 this week (out, not on IR)
    int held = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) held += w.injured(*p);
    ++w.heldWeeks;
    w.heldPlayers += held;
}

void cover_week(World& w, const std::string& team)
{
    TeamFile& tf = w.teams.at(team);
    const int streakTo = static_cast<int>(cv_num(w, "streakToPromote", 2));
    const int outAt = static_cast<int>(cv_num(w, "outAtGroup", 2));
    for (const auto& [g, n] : w.policy.minimumByGroup) {
        if (g == "ST") continue; // specialists: the existing fills (a kicker for a kicker)
        if (group_count(w, team, g, true) >= n) continue;
        int out = 0;
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->group == g && w.injured(*p) && doctor_expected(w.files.at(p->id)) >= 2) ++out;
        const bool noneToLift = best_on_squad(w, team, g, true) == nullptr;
        if (tf.coverStreak[g] < streakTo && out < outAt && !noneToLift) continue;
        // who comes: his own practice squad first, else the best free agent there worth a spot
        Player* in = best_on_squad(w, team, g, false);
        if (!in) in = best_free_agent(w, team, g, w.policy.inSeasonSignMinimumValue);
        if (!in) continue;
        const bool fromList = w.lastFaFromList;
        if (w.coverGate) { // a game session holds it for the user: the staff's pick and the other choices (a to-do)
            CoverMove m{"sign", team, in->id, g, cover_options(w, team, g)};
            if (w.coverGate(w, m)) continue;
        }
        if (cover_sign(w, team, g, in->id).empty()) w.shortFromList += fromList && in->status != Status::PracticeSquad;
    }
}

std::vector<std::string> cover_options(World& w, const std::string& team, const std::string& g)
{
    std::vector<std::string> out;
    if (const Player* ps = best_on_squad(w, team, g, false)) out.push_back(ps->id);
    // the best free agents there worth a spot who'd sign (the emergency list's pick first, as the staff would)
    if (const Player* fa = best_free_agent(w, team, g, w.policy.inSeasonSignMinimumValue)) out.push_back(fa->id);
    std::vector<const Player*> pool;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && p.group == g && w.value(p, team) >= w.policy.inSeasonSignMinimumValue &&
            std::find(out.begin(), out.end(), p.id) == out.end() && takes_in_season_offer(w, team, p))
            pool.push_back(&p);
    std::stable_sort(pool.begin(), pool.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) > w.value(*b, team); });
    for (const Player* p : pool) {
        if (out.size() >= 3) break;
        out.push_back(p->id);
    }
    return out;
}

Player* cover_room_candidate(World& w, const std::string& team, const std::string& g)
{
    if (w.count(team, Status::Roster) < w.rules.roster.rosterSize) return nullptr;
    Player* c = cut_candidate(w, team, "", true); // the least valuable healthy player, never the hurt
    return c && c->group != g ? c : nullptr;
}

std::string cover_sign(World& w, const std::string& team, const std::string& g, const std::string& playerId)
{
    Player* in = w.player(playerId);
    if (!in) return "no player " + playerId;
    const bool promote = in->status == Status::PracticeSquad && in->teamId == team;
    if (!promote && in->status != Status::FreeAgent) return in->name() + " is no longer available";
    if (w.count(team, Status::Roster) >= w.rules.roster.rosterSize) {
        Player* c = cover_room_candidate(w, team, g);
        if (!c) return "no room on the 53 (every healthy player left is needed at " + g + ")";
        const bool stash = would_stash(w, team, *c);
        const std::string id = c->id;
        if (const std::string e = release_player(w, team, id, "made room: cover at " + g); !e.empty()) return e;
        ++w.coverReleased;
        if (stash) { w.stashes[id] = team; ++w.coverStashed; }
    }
    const std::string e = promote ? promote_from_practice_squad(w, team, playerId) : sign_player(w, team, playerId, Status::Roster);
    if (!e.empty()) return e;
    if (promote) ++w.coverPromoted;
    else { ++w.coverSigned; ++w.inSeasonSignings; }
    w.teams.at(team).coverStreak[g] = 0;
    return "";
}

void practice_squad_restock(World& w, const std::string& team)
{
    const int size = w.rules.roster.practiceSquadSize;
    const Json keep = CV(w).contains("psKeep") ? CV(w).at("psKeep") : Json::object();
    for (int guard = 0; guard < 4 && w.count(team, Status::PracticeSquad) < size; ++guard) {
        // only with room for next week's squad pay, one more man included (the cap keeps a squad short)
        const int n = static_cast<int>(w.count(team, Status::PracticeSquad));
        const Money week = practice_squad_week_cost(w, team);
        if (cap_room(w, team, cap_season(w)) < (n > 0 ? week + week / n : week)) break;
        std::map<std::string, int> have;
        for (const Player* p : w.on_team(team, Status::PracticeSquad)) ++have[p->group];
        Player* best = nullptr;
        double bestV = -1e18;
        for (auto& p : w.st.players) {
            if (p.status != Status::FreeAgent || p.age > 27) continue;
            double v = ps_value_impl(w, p, team);
            if (keep.contains(p.group) && have[p.group] < keep.at(p.group).get<int>()) v += cv_num(w, "keepBonus", 6);
            if (practice_squad_veteran(w, p.id)) v -= w.policy.psVeteranMargin;
            if (v > bestV) { bestV = v; best = &p; }
        }
        if (!best || !sign_to_practice_squad(w, team, best->id).empty()) break;
        ++w.psRestocked;
    }
}

void camp_bodies(World& w, const std::string& team)
{
    if (!CV(w).contains("campThin")) return;
    const Json& thin = CV(w).at("campThin");
    const int cap = w.rules.roster.offseasonRosterSize;
    for (auto it = thin.begin(); it != thin.end(); ++it) {
        const std::string g = it.key();
        const int want = it.value().get<int>();
        for (int guard = 0; guard < 3 && group_count(w, team, g, true) < want; ++guard) {
            // a camp body: the young free agent with the most to him at the position
            Player* body = nullptr;
            double bestV = -1e18;
            for (auto& p : w.st.players) {
                if (p.status != Status::FreeAgent || p.group != g || p.age > 28) continue;
                const double v = ps_value_impl(w, p, team);
                if (v > bestV) { bestV = v; body = &p; }
            }
            if (!body) body = street_free_agent(w, g);
            if (!body) break;
            if (w.count(team, Status::Roster) >= cap) {
                // the 90 are full: a swap from a group with bodies to spare (its least valuable healthy player)
                Player* out = nullptr;
                double outV = 1e18;
                for (Player* p : w.on_team(team, Status::Roster)) {
                    if (w.injured(*p) || p->group == "ST" || !thin.contains(p->group)) continue;
                    if (group_count(w, team, p->group, true) <= thin.at(p->group).get<int>() + 2) continue;
                    const double v = w.value(*p, team);
                    if (v < outV) { outV = v; out = p; }
                }
                if (!out || !release_player(w, team, out->id, "made room: camp body at " + g).empty()) break;
                ++w.campSwaps;
            }
            if (!sign_player(w, team, body->id, Status::Roster).empty()) break;
            ++w.campBodies;
        }
    }
}

// ------------------------------------------------------------------ Franchise
static void install_make_room(World& W)
{
    W.makeRoom = [](World& w, const std::string& team, const Player& incoming) {
        Player* c = cut_candidate(w, team, incoming.group);
        if (!c || w.value(*c, team) >= w.value(incoming, team)) return false;
        if (staff_hold(w, team, "room")) { // the staff pop-up (Rob 2026-12-12): your cuts are yours
            staff_ask(w, team, "room", "release " + c->position + " " + c->name() + " to make room for " + incoming.position + " " + incoming.name() + " (no spot for him otherwise)");
            return false;
        }
        return release_player(w, team, c->id, "made room for a claim").empty();
    };
}

Franchise::Franchise(const DataDir& d, Empty) : dir(d), pd(load_player_defs(d)), gen(load_generator_data(d, pd))
{
    world = std::make_unique<World>(dir, LeagueState{}, pd, gen);
    install_make_room(*world);
}

Franchise::Franchise(const DataDir& d, const LeagueGenOptions& opt) : dir(d), pd(load_player_defs(d)), gen(load_generator_data(d, pd))
{
    LeagueState st = generate_league(d, opt, pd, gen);
    // generated veterans are rolled at their draft age and aged forward by the generator (#2: one generator)
    const StaffDefs sd = load_staff_defs(d);
    const FogSettings fog = load_fog_settings(d, pd);
    add_staff(st, sd, pd, gen, fog);
    const int season = st.season;
    world = std::make_unique<World>(dir, std::move(st), pd, gen); // the member, not the argument: World keeps a reference
    World& W = *world;
    install_make_room(W);
    // the first draft order: weakest generated teams first
    std::vector<std::string> order;
    for (const auto& t : W.L.teams) order.push_back(t.id);
    std::stable_sort(order.begin(), order.end(), [&](const std::string& a, const std::string& b) { return W.st.teamQuality[a] < W.st.teamQuality[b]; });
    W.lastDraftOrder = order;
    for (const auto& p : W.st.players) // a generated veteran's career began before the simulation (#181)
        if (p.status != Status::DraftProspect) W.file(p.id).priorSeasons = p.yearsPro;
    assign_coach_traits(W); // MG26
    seed_coach_tendencies(W); // #95
    reports_init_duties(W); // #28: the coordinators hold the practice-reports duty
    for (const auto& t : W.L.teams) reports_ai_layout(W, t.id);
    rivalry_init(W);        // MG29
    story_cast_refresh(W);  // MG30
    const int facilitiesDay = W.today; // (the calendar isn't set yet: rebased below)
    init_facilities(W);     // MG26
    generate_philosophies(W); // #44: before the schemes (the GM's leans pick them)
    generate_agents(W);       // #42: the agents and every player's agent
    assign_schemes(W); // Topic 4 A: coordinators bring their schemes (MG24)
    staff_add_qc_coaches(W); // #13: a QC coach a side (section 7's first rung)
    staff_add_analytics_directors(W); // #14: a director of analytics on every club
    staff_seed_pool(W);      // #13: men out of work at league start
    assign_coach_traits(W); seed_coach_tendencies(W); // the new men get their traits and tendencies (both keep what exists)
    staff_career_seed(W); // #13: group sliders, reputation, pay and contracts; #68 histories (a GM's follow his background)
    staff_pool_jobs_ended(W);
    for (const auto& t : W.L.teams) duties_ai_layout(W, t.id); // the QC coaches take their duties
    init_scheme_knowledge(W); // #3: players' and coaches' starting scheme knowledge
    build_all_depth_charts(W); // Rob 2026-12-07: every club's chart exists from league creation (one continuous chart)
    begin_league_year(W, season);
    // M8 fix: the parts' ageing clocks were stamped before the first day was set (decades back, so every part aged a
    // step every league year); moved to the first day, staggered as init_facilities drew them
    for (auto& [id, ts] : W.teams)
        for (auto& [part, f] : ts.facilities) f.clockDay += W.today - facilitiesDay;
    generate_initial_contracts(W);
    ensure_picks(W);
    generate_classes(W);
    roll_prospect_injuries(W); // #33 9
    owner_init(W); // MG31: after the first league year is set (goals need the schedule)
    seat_init(W);  // #16: league-start GMs' pasts and seats; you, when the save has a club of yours
    hall_of_fame_init(W); // #119: the committee and the set history's classes
    for (const auto& p : W.st.players) // #42: everyone generated during setup has an agent; #65 A1: except an undeclared
        if (p.status != Status::Retired && !W.agentOf.count(p.id) && prospect_declared(W, p)) assign_agent(W, p.id); // prospect (recruited when he declares)
    business_init(W); // MG32: fans, levers and the first budget (the owner's personality sets it)
    brand_init(W);    // #23 (group 10 M6): every slot's identity at the start (a built team: its slot's and its own)
    knowledge_init(W); // FS2: own players a year or more with their team are fully known
    chemistry_seed(W); // #87 A1: who joined when, and the generated rosters' starts together
}

static std::vector<std::string> retiring;

// ------------------------------------------------------------------ #132 the schedule review

std::map<std::string, double> last_win_share(const World& w)
{
    std::map<std::string, double> out;
    if (w.history.empty()) return out;
    for (const auto& r : w.history.back().standings.teams) {
        const int g = r.w + r.l + r.t;
        if (g > 0) out[r.teamId] = (r.w + 0.5 * r.t) / g;
    }
    return out;
}

std::map<std::string, double> win_share_now(const World& w)
{
    std::map<std::string, std::pair<double, int>> acc;
    for (const auto& r : w.season.results) {
        const double h = r.homeScore > r.awayScore ? 1.0 : r.homeScore == r.awayScore ? 0.5 : 0.0;
        acc[r.home].first += h;
        acc[r.home].second++;
        acc[r.away].first += 1.0 - h;
        acc[r.away].second++;
    }
    std::map<std::string, double> out;
    for (const auto& t : w.L.teams) {
        const auto it = acc.find(t.id);
        out[t.id] = it == acc.end() || it->second.second == 0 ? 0.5 : it->second.first / it->second.second;
    }
    return out;
}

bool schedule_released(const World& w)
{
    for (const auto& e : w.year.events)
        if (e.id == "schedule_release") return w.today >= e.day;
    return true;
}

ScheduleFairness schedule_fairness_now(const World& w) { return schedule_fairness(w.L, w.season.schedule, last_win_share(w)); }

namespace {

// The soak's per-season schedule counts (#132 soak checks), after the international games are placed.
void record_schedule_soak(World& w)
{
    const Schedule& s = w.season.schedule;
    seat_count(w, "sch:seasons");
    for (const auto& p : check_schedule(w.L, s)) {
        if (p.find("road block") != std::string::npos) seat_count(w, "sch:roadBlockBad");
        else if (p.find("division game in week") != std::string::npos) seat_count(w, "sch:divEdgeBad");
        else if (p.find("division rival") != std::string::npos) seat_count(w, "sch:divTwiceBad");
        else if (p.find("Thursday") != std::string::npos) seat_count(w, "sch:thursdayBad");
        else if (p.find("primetime") != std::string::npos) seat_count(w, "sch:primetimeBad");
        else seat_count(w, "sch:otherBad");
    }
    if (s.ruleShortfall > 0) seat_count(w, "sch:shortfall");
    // home and away: 9 / 8 alternating by conference (the formula; an even season splits evenly)
    if (s.method == "rotation") {
        const int G = w.rules.leagueAndCap.seasonGames;
        const int ym = (((s.season - w.L.firstSeason) % 12) + 12) % 12;
        const std::string hostConf = w.L.conferences[ym % 2 == 0 ? 0 : 1].id;
        for (const auto& t : w.L.teams) {
            int home = 0;
            for (const Game* g : s.games_of(t.id)) home += g->home == t.id ? 1 : 0; // the host of a game abroad keeps it as its home game
            const int want = G / 2 + (G % 2 == 1 && t.conferenceId == hostConf ? 1 : 0);
            if (home != want) seat_count(w, "sch:nineEightBad");
        }
    }
    const ScheduleFairness f = schedule_fairness_now(w);
    double sosLo = 1, sosHi = 0;
    for (const auto& r : f.rows) { sosLo = std::min(sosLo, r.sos); sosHi = std::max(sosHi, r.sos); }
    seat_count(w, "sch:thursdayMax", f.thursdayMax);
    seat_count(w, "sch:primetimeMax", f.primetimeMax);
    seat_count(w, "sch:primetimeMin", f.primetimeMin);
    seat_count(w, "sch:shortWeeksMax", f.shortWeeksMax);
    seat_count(w, "sch:restSpread", f.restDiffMax - f.restDiffMin);
    if (!w.history.empty()) { seat_count(w, "sch:sosSpread", sosHi - sosLo); seat_count(w, "sch:sosSeasons"); }
    seat_count(w, "sch:flagged", f.flagged);
}

// Q6: the release day's news - the primetime games, the international games, each team's toughest stretch
void schedule_release(World& w)
{
    const Schedule& s = w.season.schedule;
    const ScheduleFairness f = schedule_fairness_now(w);
    int prime = 0, intl = 0;
    for (const auto& g : s.games) {
        prime += is_primetime(g.slot) ? 1 : 0;
        intl += g.site.empty() ? 0 : 1;
    }
    Json teams = Json::object();
    for (const auto& r : f.rows)
        teams[r.team] = {{"primetime", r.primetime}, {"toughFrom", r.toughFrom}, {"toughTo", r.toughTo}, {"restDiff", r.restDiff}, {"shortWeeks", r.shortWeeks}, {"miles", r.miles}};
    std::string opener;
    for (const auto& g : s.games)
        if (g.week == 1 && g.slot == "thursday") opener = w.L.team(g.away).name + " at " + w.L.team(g.home).name;
    const std::string text = "The " + std::to_string(s.season) + " schedule is out: " + std::to_string(prime) + " primetime games, " + std::to_string(intl) +
                             " international game" + (intl == 1 ? "" : "s") + (opener.empty() ? "" : "; the season opens with " + opener);
    league_event(w, "schedule_release", text, {{"season", s.season}, {"primetime", prime}, {"international", intl}, {"teams", teams}, {"fairness", fairness_json(f)}});
    NewsItem n;
    n.day = w.today;
    n.kind = "schedule";
    n.headline = text;
    n.tier = "headline";
    w.news.push_back(n);
    for (const auto& r : f.rows) {
        if (r.team != w.userTeam && r.flags.empty()) continue; // your team's draw, and any draw far out of line
        NewsItem t;
        t.day = w.today;
        t.team = r.team;
        t.kind = "schedule";
        t.headline = w.L.team(r.team).fullName + "'s schedule: toughest stretch weeks " + std::to_string(r.toughFrom) + "-" + std::to_string(r.toughTo) + ", " +
                     std::to_string(r.primetime) + " primetime game" + (r.primetime == 1 ? "" : "s") + ", " + std::to_string(r.miles) + " miles" +
                     (r.flags.empty() ? "" : " (" + r.flags.front() + ")");
        t.tier = r.team == w.userTeam ? "headline" : "feed";
        w.news.push_back(t);
    }
}

// Q4: late-season flex - `noticeWeeks` ahead, from `fromWeeksLeft` weeks before the end
void schedule_flex(World& w, int playedWeek)
{
    const Json& FX = w.L.schedule.flex;
    if (!FX.is_object() || FX.empty()) return;
    const int W = w.season.schedule.weeks;
    const int target = playedWeek + FX.value("noticeWeeks", 2);
    if (target > W || target <= W - FX.value("fromWeeksLeft", 7)) return;
    const std::string id = flex_week(w.L, w.season.schedule, target, win_share_now(w));
    if (id.empty()) return;
    seat_count(w, "sch:flex");
    for (const auto& g : w.season.schedule.games)
        if (g.id == id)
            league_event(w, "flex", w.L.team(g.away).name + " at " + w.L.team(g.home).name + " moves to Sunday night in week " + std::to_string(g.week),
                         {{"game", g.id}, {"week", g.week}, {"home", g.home}, {"away", g.away}});
}

} // namespace

void begin_league_year(World& w, int season)
{
    analytics_new_league_year(w); // #14: old game logs and halves go
    preseason_new_league_year(w); // Rob 2026-12-07: last year's preseason games and joint practices; the Preseason plan opens
    const bool first = w.year.season == 0;
    if (!first) {
        const int last = w.year.season;
        Rng r = w.rng("league-year");
        // service from last season
        for (auto& [id, f] : w.files)
            if (const SeasonLine* l = f.line_of(last)) {
                if (l->gamesOnPay >= w.rules.roster.accruedSeasonGames) f.accrued++;
                if (l->gamesOnPay >= w.rules.roster.creditedSeasonGames) f.credited++;
            }
        // development, retirement, aging
        std::vector<Player> keep;
        retiring.clear();
        for (auto& p : w.st.players) {
            PlayerFile& f = w.file(p.id);
            const SeasonLine* l = f.line_of(last);
            p.prevOverall = p.overall;
            // development runs weekly (progression.md section 5; development_week); a prospect gets his college year
            // here (#2 section 6), rolled per prospect and following his growth timing
            if (p.status == Status::DraftProspect) {
                Rng cr(w.seed ^ Rng::hash("college-year/" + std::to_string(season) + "/" + p.id), 37);
                college_year(w.pd, w.gen.prog, p, cr);
            }
            drift_preferences(w.pd, p.preferences, p.age); // importance drifts slowly with age (Topic 5 S2)
            double retireChance = p.status == Status::DraftProspect ? 0.0 : retirement_chance(w.pd, w.dev, p, p.status == Status::FreeAgent);
            if (p.status == Status::FreeAgent && !l && !f.seasons.empty()) retireChance = std::max(retireChance, w.dev.retireOutOfLeague);
            if (p.status != Status::DraftProspect && r.chance(retireChance)) {
                retiring.push_back(p.id); // leaves once the new league year's books are open
                keep.push_back(std::move(p));
                continue;
            }
            p.age++;
            if (p.status != Status::DraftProspect && l && l->gamesOnPay > 0) p.yearsPro++;
            if (!p.teamId.empty()) p.yearsWithTeam++;
            keep.push_back(std::move(p));
        }
        w.st.players = std::move(keep);
        w.reindex();
        practice_new_league_year(w); // MG25: practice counters were read by development above
        health_new_league_year(w);   // #33 7b: proneness and healing by age; last season's injuries clear
        knowledge_new_league_year(w); // FS2 (#36 section 4): others' players fall back toward the public floors
        reports_new_league_year(w);  // #28: own-player bands reopen; notes and evaluations clear
        coach_personality_season(w); // #27: coaches' personality drift
        // MG26: reports clear; facilities decline or are kept up (#32: wear clears week by week in the offseason)
        for (auto& [id, tf] : w.teams) tf.injuryReports.clear();
        stadium_new_league_year(w, season); // #104: moves, openings, new builds (before the parts' upkeep and the letter)
        facilities_year_start(w); // #78: ageing, then upkeep committed first (the letter's Facilities floor covers it)
        business_new_league_year(w, season); // MG32: the budget from last season's revenue (facilities spend from it)
        facilities_new_league_year(w); // #78 F7: the AI's renovations and upgrades
        sponsor_new_league_year(w); // #49 B7: the marketing director's three offers, after the letter and before free agency
        mood_new_league_year(w); // MG27: how each team fits each player's preferences
        locker_new_league_year(w); // MG28: turnover, duos, groups re-form
        mentoring_new_league_year(w); // #8: the per-season drift budget resets
        rivalry_new_league_year(w); // MG29
        discipline_new_league_year(w); // #107: the head coaches draft their codes; counts and benchings reset
        owner_new_league_year(w);   // MG31: this year's goals
        story_cast_refresh(w);      // MG30: the core cast
    }
    // reserve lists clear at the new league year; offseason injuries heal (MG26 replaces)
    for (auto& p : w.st.players) {
        PlayerFile& f = w.file(p.id);
        f.injuryGames = 0;
        f.elevations = 0;
        f.irDesignations = 0;
        f.elevated = false;
        f.psProtected = false;
        f.poachedLockUntil = -1;
        f.irSeasonOver = f.irDesignatedForReturn = false;
        if (p.status == Status::Reserve) {
            f.reserve = Reserve::None;
            p.status = Status::Roster;
        }
        if (p.status == Status::PracticeSquad) p.status = Status::Roster; // the first year: practice squads become futures signings
    }
    for (auto& [id, t] : w.teams) {
        t.irReturnsUsed = t.irPlayoffReturnsUsed = t.cutdownDesignationsUsed = t.elevatedThisGame = 0;
        t.lastPoachDay = -100;
    }
    w.st.season = season;
    w.afterTradeDeadline = false;
    // group 10 M1: rule changes due this season take effect before the schedule is made (it reads the season's games)
    rules_new_league_year(w, season);
    committee_before_schedule(w, season); // group 10 M4 (#18): a second bye at 18+ games
    // schedule and dates
    Rng srng(w.seed ^ Rng::hash("schedule"));
    SeasonResult s;
    s.season = season;
    s.schedule = make_schedule(w.L, season, w.lastFinish, srng);
    w.season = s;
    committee_after_schedule(w, season); // #18: international games; the placeholder engine's league scoring
    w.year = resolve_year(w.yearData, season, w.rules.leagueAndCap.preseasonGames, s.schedule.weeks, playoff_rounds(w.L), w.rules.leagueAndCap.tradeDeadlineWeek);
    w.today = w.year.start;
    record_schedule_soak(w); // #132: the schedule's rule and fairness counts (in the new season)
    w.log_tx("", "league_year", "", "League year " + std::to_string(season) + " begins");
    cap_economy_new_league_year(w, season); // group 10 M2 (#17): the save's TV deal at the start; then a new deal, talks
    office_new_league_year(w, season);      // group 10 M3 (#83): the commissioner in office; approval; retirement
    committee_new_league_year(w, season);   // group 10 M4 (#18): scheme trends, coaching fashion, AI value after changes
    spring_new_league_year(w);              // group 10 M5 (#84): last spring's returns, starters and late bloomers (soak)
    brand_new_league_year(w);               // group 10 M6 (#23): faded rebrand effects dropped
    if (!first) {
        contracts_new_league_year(w);
        // retirements: a retiring player's remaining bonus proration accelerates (pre-June 1 rules)
        std::set<std::string> gone(retiring.begin(), retiring.end());
        for (const auto& id : retiring) {
            Player* p = w.player(id);
            if (!p) continue;
            record_retirement(w, *p);
            if (!retired_player_to_coach(w, *p)) archive_retired_player(w, *p); // #13 / M0: the few the odds pick go into coaching, the same person; #71: the rest keep their page
            if (!p->teamId.empty()) {
                if (w.contracts.count(id)) on_release(w, p->teamId, id, false);
                w.log_tx(p->teamId, "retire", id);
            }
            w.contracts.erase(id);
            w.waivedContracts.erase(id);
        }
        w.st.players.erase(std::remove_if(w.st.players.begin(), w.st.players.end(), [&](const Player& p) { return gone.count(p.id) > 0; }), w.st.players.end());
        w.reindex();
        for (const auto& id : retiring) w.file(id).reserve = Reserve::None;
        staff_new_league_year(w); // #13: staff age, grow and decline, retire; the pool thins
        seat_new_league_year(w);  // #16: your earnings; time out of work
        for (auto it = w.files.begin(); it != w.files.end();) it = w.player(it->first) || !it->second.seasons.empty() ? std::next(it) : w.files.erase(it);
        ai_position_moves(w);
    }
}

namespace {

// his best role in the new group, with proficiency at the cross-role floor ("" if none); `trial` is him there
std::string position_trial(const World& w, const Player& p, const Json& m, Player& trial, double& bestG)
{
    const std::string to = m.at("to");
    trial = p;
    trial.group = to;
    std::string best;
    bestG = -1;
    for (const auto& role : w.pd.graded_roles(to)) {
        trial.proficiency[role] = std::max({trial.proficiency.count(role) ? trial.proficiency[role] : 0, w.pd.floor(p.position, role), m.value("proficiency", 0)});
        const double g = role_overall(w.pd, trial, role);
        const auto& main = w.pd.group(to).roles; // extra roles (returner, gunner) are not a position
        if (g > bestG && std::find(main.begin(), main.end(), role) != main.end()) { bestG = g; best = role; }
    }
    return best;
}

void position_apply(World& w, Player& p, Player&& trial, const std::string& best, const Json& m)
{
    const std::string from = m.at("from"), to = m.at("to");
    const std::string was = p.position;
    trial.position = best;
    trial.cliffAge += m.at("cliffGain").get<int>();
    refresh(w.pd, trial);
    p = std::move(trial);
    w.log_tx(p.teamId, "position_change", p.id, from + " (" + was + ") to " + to + " (" + best + "): the staff moved him as his speed went");
}

} // namespace

int ai_position_moves(World& w)
{
    int moved = 0;
    Rng r = w.rng("position-moves");
    for (const auto& m : w.positionMoves.at("moves")) {
        const std::string from = m.at("from"), to = m.at("to");
        for (auto& p : w.st.players) {
            if (p.group != from || p.teamId.empty() || p.age < m.at("minAge").get<int>() || p.age > m.at("maxAge").get<int>()) continue;
            const double phys = area_score(w.pd, p, Area::Physical);
            if (phys >= area_score(w.pd, p, Area::Technical) || phys >= area_score(w.pd, p, Area::Mental)) continue;
            Player trial;
            double bestG = -1;
            const std::string best = position_trial(w, p, m, trial, bestG);
            if (best.empty() || bestG < p.overall - m.at("maxOverallLoss").get<double>() || !r.chance(m.at("chance").get<double>())) continue;
            if (staff_hold(w, p.teamId, "positions")) { // the staff pop-up (Rob 2026-12-12): left alone, he stays where he is
                staff_ask(w, p.teamId, "positions", "move " + p.position + " " + p.name() + " from " + from + " to " + to + " (" + best + "): his speed is going",
                          "position|" + p.id + "|" + from + "|" + to);
                continue;
            }
            position_apply(w, p, std::move(trial), best, m);
            ++moved;
        }
    }
    if (moved) w.reindex();
    return moved;
}

std::string position_move_now(World& w, const std::string& id, const std::string& from, const std::string& to)
{
    Player* p = w.player(id);
    if (!p || p->group != from) return "he has moved on";
    for (const auto& m : w.positionMoves.at("moves")) {
        if (m.at("from").get<std::string>() != from || m.at("to").get<std::string>() != to) continue;
        Player trial;
        double bestG = -1;
        const std::string best = position_trial(w, *p, m, trial, bestG);
        if (best.empty()) return "no role for him there";
        position_apply(w, *p, std::move(trial), best, m);
        w.reindex();
        return "";
    }
    return "no such move";
}

void ai_offseason_fill(World& w)
{
    const int target = std::min(w.policy.offseasonFillTo, w.rules.roster.offseasonRosterSize);
    // the undrafted pool beyond the class (MG24T): fringe young players
    if (w.policy.udfaPoolPerTeam > 0) {
        PlayerGenerator pg(w.pd, w.gen);
        pg.next_id = w.st.nextPlayerId;
        pg.note(w.st.players);
        Rng r(w.seed ^ Rng::hash("udfa-pool/" + std::to_string(w.year.season)));
        std::vector<std::string> groups;
        std::vector<double> shares;
        for (const auto& [g, s] : w.gen.classGroupShares) { groups.push_back(g); shares.push_back(s); }
        const int n = w.policy.udfaPoolPerTeam * w.L.team_count();
        for (int i = 0; i < n && !groups.empty(); ++i) {
            PlayerSpec s;
            s.group = groups[static_cast<std::size_t>(r.weighted(shares))];
            s.role = s.group == "ST" ? r.pick(w.gen.specialistRoles) : w.gen.depthRoles.at(s.group).front();
            s.targetOverall = std::clamp(r.gauss(w.policy.udfaPoolMean, w.policy.udfaPoolSd), 40.0, 66.0);
            s.age = r.range(22, 23);
            s.status = Status::DraftProspect;
            s.season = w.year.season;
            Player p = pg.make(s, r);
            p.classYear = w.year.season;
            w.st.players.push_back(std::move(p));
        }
        w.st.nextPlayerId = pg.next_id;
        w.reindex();
    }
    // #40 A8: the undrafted scramble (budgets, bids, players choose), then the old fill for the rest
    udfa_scramble(w, target);
    std::map<std::string, int> vetsFilled; // #184: a few veterans per team now, the rest wait for the late market
    // #84: the fill (camp bodies) leaves players under a spring deal until its final; free agency proper (value and
    // need) can still sign them any time
    std::set<std::string> spring;
    for (const auto& [st, ids] : w.spring.rosters) spring.insert(ids.begin(), ids.end());
    for (int round = 0; round < 40; ++round) {
        bool any = false;
        for (const auto& team : w.lastDraftOrder) {
            if (w.count(team, Status::Roster) >= target) continue;
            if (staff_hold(w, team, "udfa")) continue; // M3: yours (your bids went into the scramble)
            Player* best = nullptr;
            for (auto& p : w.st.players)
                if (p.status == Status::DraftProspect && p.classYear <= w.year.season && (!best || ps_value_impl(w, p, team) > ps_value_impl(w, *best, team))) best = &p;
            if (!best) { // past the undrafted pool: young free agents, plus up to `fillVeterans` veterans a team (#184)
                const Json& L = w.faData.at("late");
                const int maxAge = vetsFilled[team] < L.value("fillVeterans", 99) ? 99 : L.value("fillMaxAge", 99);
                for (auto& p : w.st.players)
                    if (p.status == Status::FreeAgent && p.age <= maxAge && !spring.count(p.id) && (!best || w.value(p, team) > w.value(*best, team))) best = &p;
                if (best && sign_player(w, team, best->id, Status::Roster).empty()) {
                    any = true;
                    vetsFilled[team] += best->age > L.value("fillMaxAge", 99);
                }
                continue;
            }
            if (sign_player(w, team, best->id, Status::Roster, "udfa").empty()) any = true;
        }
        if (!any) break;
    }
    // prospects of this year's class nobody signed become free agents
    for (auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear <= w.year.season) {
            p.status = Status::FreeAgent;
            w.log_tx("", "undrafted_unsigned", p.id);
        }
}

// #114 point 8: the cut-down's reason in the move's detail (the AV8 reason code reads it): "cap room" when cutting him
// saves more than a minimum-salary replacement costs (the value charge for his pay counted, World::value), else the
// lowest value left outside the groups at their minimum; a pick from the last three drafts is named.
static std::string cutdown_detail(const World& w, const std::string& team, const Player& p)
{
    std::string d = "cut-down: the lowest value left";
    if (w.policy.costPerMillion > 0)
        if (auto c = w.contracts.find(p.id); c != w.contracts.end() && c->second.teamId == team) {
            const Money excess = release_saving(w, p.id) - minimum_salary(w, 0, cap_season(w));
            if (excess > 0) {
                char b[64];
                std::snprintf(b, sizeof b, "cut-down (cap room: saves $%.1fM)", static_cast<double>(excess) / 1e6);
                d = b;
            }
        }
    if (auto f = w.files.find(p.id); f != w.files.end() && f->second.draftRound >= 1 && f->second.draftYear >= w.year.season - 2)
        d += "; a round-" + std::to_string(f->second.draftRound) + " pick (" + std::to_string(f->second.draftYear) + ")";
    return d;
}

static void cutdown_soak(World& w);

void ai_cutdown(World& w)
{
    for (const auto& t : w.L.teams) {
        // M3 / the staff pop-up (Rob 2026-12-12): your cut-down is yours; Continue holds on cut-down day until you're at
        // 53, take your staff's cuts once, or hand them the cut-down
        if (staff_hold(w, t.id, "cutdown")) continue;
        ai_cutdown_team(w, t.id);
    }
    register_waiver_interest(w);
    cutdown_soak(w);
}

void ai_cutdown_team(World& w, const std::string& team)
{
    {
        ai_cutdown_reserve(w, team); // #82: camp lists (PUP / NFI), then IR, by the doctor's read
        std::vector<std::pair<double, std::string>> stashable; // #58 A2: cuts it hopes clear (the best few are stashed)
        for (int guard = 0; guard < 200 && w.count(team, Status::Roster) > w.rules.roster.rosterSize; ++guard) {
            Player* c = cut_candidate(w, team);
            if (!c) break;
            const bool stash = would_stash(w, team, *c);
            const std::string id = c->id;
            const double v = w.value(*c, team);
            if (!release_player(w, team, id, cutdown_detail(w, team, *c)).empty()) break;
            if (stash) stashable.push_back({v, id});
        }
        std::stable_sort(stashable.begin(), stashable.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (std::size_t i = 0; i < stashable.size() && static_cast<int>(i) < stash_limit(w); ++i) {
            w.stashes[stashable[i].second] = team;
            ++w.stashCount;
            // #114 point 8: the stash's reason on the cut's own move (debug why: the AI's real reason)
            for (auto it = w.log.rbegin(); it != w.log.rend() && it->day == w.today; ++it)
                if (it->playerId == stashable[i].second && it->teamId == team && (it->kind == "waive" || it->kind == "release")) {
                    it->why += "; stashed: hoped he clears waivers for the practice squad";
                    break;
                }
        }
    }
}

// #58 soak: claims at the cut-down, and how many come from the top half of the order with a need
static void cutdown_soak(World& w)
{
    {
        const auto order = waiver_order(w);
        for (const auto& [id, teams] : w.waiverInterest) {
            const Player* p = w.player(id);
            if (!p) continue;
            for (std::size_t i = 0; i < order.size(); ++i)
                if (teams.count(order[i])) {
                    ++w.cutdownClaims;
                    if (i < order.size() / 2 && need_open(w, order[i], p->group)) ++w.cutdownClaimsTopNeed;
                    break;
                }
        }
    }
}

void ai_form_practice_squads(World& w)
{
    process_waivers(w);
    std::vector<Player*> pool;
    for (auto& p : w.st.players)
        if (p.status == Status::FreeAgent) pool.push_back(&p);
    const int size = w.rules.roster.practiceSquadSize + w.rules.roster.practiceSquadInternationalSlot;
    for (int round = 0; round < size; ++round)
        for (const auto& team : waiver_order(w)) {
            if (staff_hold(w, team, "practice_squad")) continue; // M3: yours
            Player* best = nullptr;
            double bestV = -1e9;
            for (Player* p : pool) {
                if (p->status != Status::FreeAgent) continue;
                double v = ps_value_impl(w, *p, team);
                if (auto fi = w.files.find(p->id); fi != w.files.end() && fi->second.lastTeam == team) v += 2.0; // teams keep their own
                if (practice_squad_veteran(w, p->id)) v -= w.policy.psVeteranMargin;
                if (v > bestV) {
                    // only someone the rules allow right now
                    bestV = v;
                    best = p;
                }
            }
            if (best && !sign_to_practice_squad(w, team, best->id).empty()) {
                // fall back to the best non-veteran
                for (Player* p : pool)
                    if (p->status == Status::FreeAgent && !practice_squad_veteran(w, p->id) && sign_to_practice_squad(w, team, p->id).empty()) break;
            }
        }
    build_all_depth_charts(w);
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "practice_squad")) continue; // M3: yours
        auto ps = w.on_team(t.id, Status::PracticeSquad);
        std::stable_sort(ps.begin(), ps.end(), [&](const Player* a, const Player* b) { return w.value(*a, t.id) > w.value(*b, t.id); });
        std::vector<std::string> prot;
        for (std::size_t i = 0; i < ps.size() && static_cast<int>(prot.size()) < w.rules.roster.practiceSquadProtected; ++i) prot.push_back(ps[i]->id);
        set_protected(w, t.id, prot);
    }
}

void ai_season_end(World& w)
{
    futures_season_end(w); // #81 A4: futures by value and need from the practice squad and the pool (was a fixed 10)
    for (auto& [id, f] : w.files) f.elevated = false;
}

// Queue 7 (#12, Rob 2026-11-21): the pro weekly rule. On game day (with the Wednesday injury report) protections that
// ran out end, then each team fills its free slots for this week only, best first by its own #9 value times the
// poaching risk: the share of other teams whose poach bar at his group he clears (their second keeper + poachMargin).
// Longer protections a team chose (indefinitely or X weeks) stay. Poaching runs the Tuesday after the game.
void weekly_protections(World& w, int wk)
{
    expire_protections(w, wk);
    std::map<std::pair<std::string, std::string>, double> bars;
    auto bar = [&](const std::string& team, const std::string& g) {
        const auto key = std::make_pair(team, g);
        auto it = bars.find(key);
        if (it != bars.end()) return it->second;
        auto ks = keepers(w, team, g);
        const double b = (ks.size() >= 2 ? w.value(*ks[1], team) : 0) + w.policy.poachMargin;
        bars.emplace(key, b);
        return b;
    };
    const double others = static_cast<double>(std::max<std::size_t>(1, w.L.teams.size() - 1));
    for (const auto& t : w.L.teams) {
        const std::string& team = t.id;
        if (staff_hold(w, team, "practice_squad")) continue; // M3: your protections are yours
        auto ps = w.on_team(team, Status::PracticeSquad);
        int free = w.rules.roster.practiceSquadProtected;
        for (const Player* p : ps) free -= w.files.at(p->id).psProtected;
        if (free <= 0) continue;
        std::vector<std::pair<double, Player*>> scored;
        for (Player* p : ps) {
            if (w.files.at(p->id).psProtected) continue;
            int risk = 0;
            for (const auto& u : w.L.teams)
                if (u.id != team && w.value(*p, u.id) > bar(u.id, p->group)) ++risk;
            if (risk > 0) scored.push_back({w.value(*p, team) * (risk / others), p});
        }
        std::stable_sort(scored.begin(), scored.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        int n = 0;
        for (const auto& [s, p] : scored) {
            if (n >= free) break;
            PlayerFile& f = w.file(p->id);
            f.psProtected = true;
            f.psProtectThroughWeek = wk;
            ++n;
        }
        if (n > 0) w.log_tx(team, "protect", "", std::to_string(n) + " practice-squad players protected this week");
    }
}

int game_week_today(const World& w)
{
    for (std::size_t i = 0; i < w.year.weekGames.size(); ++i)
        if (w.year.weekGames[i] == w.today) return static_cast<int>(i) + 1;
    return 0;
}

void game_day_morning(World& w)
{
    const int wk = game_week_today(w);
    if (wk == 0 || w.morningDay == w.today) return;
    w.morningDay = w.today;
    std::set<std::string> playing;
    for (const auto& g : w.season.schedule.games)
        if (g.week == wk) { playing.insert(g.home); playing.insert(g.away); }
    if (w.rules.roster.practiceSquadProtectionScope == "week") weekly_protections(w, wk); // queue 7
    for (const auto& team : playing) {
        prof::mark("game:health_week"); health_week(w, team, wk);   // MG26: treatment, ranges, playing hurt; #94 the doctor's Injuries section
        prof::mark("game:practice_week"); practice_week(w, team, wk); // Topic 4 B (MG25, #22): the practice week before the game
        // roster cover (Rob 2026-12-08): elevations on the doctor's report, before the readiness roll (the real deadline
        // is the day before, so a game-day scratch isn't replaced)
        // the staff pop-up (Rob 2026-12-12): your 48 owned, the staff's elevations are only in their proposed 48
        prof::mark("game:elevations"); if (w.policy.elevateWhenShort) cover_game_day(w, team, wk, !w.teams.at(team).activesOwned);
    }
}

void play_game_day(World& w)
{
    int wk = 0;
    for (std::size_t i = 0; i < w.year.weekGames.size(); ++i)
        if (w.year.weekGames[i] == w.today) wk = static_cast<int>(i) + 1;
    if (wk == 0) return;
    GameDayCharts gameCharts(w); // your chart's holes and injured covered by the head coach for today only (Rob 2026-12-07)
    std::set<std::string> playing;
    for (const auto& g : w.season.schedule.games)
        if (g.week == wk) { playing.insert(g.home); playing.insert(g.away); }
    game_day_morning(w); // the doctor's report, the practice week, elevations (already run at your check-in, if any)
    for (const auto& team : playing) {
        prof::mark("game:health_game_day"); health_game_day(w, team, wk); // #94: the readiness roll for Doubtful and Questionable players
    }
    for (const auto& t : w.L.teams)
        if (!playing.count(t.id)) practice_week(w, t.id, wk); // #22: the bye week
    prof::mark("game:odds_kickoff"); odds_kickoff(w, wk); // #126: the week's line moves (the injury report, late news, weather, public money) and the closing line
    prof::mark("game:depth_game_day"); depth_game_day(w, "regular"); // #12: saved-chart triggers, AI snap limits
    prof::mark("game:sense_game_day"); sense_game_day(w, playing); // #115 area 7 soak: groups and starting slots covered
    prof::mark("game:healthy_strength"); const auto strength = healthy_strength(w);
    prof::mark("game:make_game_plans"); make_game_plans(w, wk); // Topic 4 #3 / P7 (MG24): each side's plan and how well the other reads it
    prof::mark("game:ai_game_plan_dials"); for (const auto& g : w.season.schedule.games) // #74 A5: the coordinators set the unit dials from the matchup
        if (g.week == wk) {
            const double gh = strength.count(g.home) ? strength.at(g.home) : 0.0, ga = strength.count(g.away) ? strength.at(g.away) : 0.0;
            prof::mark("game:ai_game_plan_dials"); ai_game_plan_dials(w, g.home, g.away, ga - gh);
            prof::mark("game:ai_game_plan_dials"); ai_game_plan_dials(w, g.away, g.home, gh - ga);
        }
    if (w.planHook) w.planHook(w, wk); // ui-prototype: your game plan over your staff's
    // ui-prototype: an outside engine (the sim bridge) plays the week's games at once, in schedule order
    std::vector<ScoreLine> engineScores;
    if (w.gameEngine) {
        std::vector<GameRequest> req;
        for (const auto& g : w.season.schedule.games)
            if (g.week == wk)
                req.push_back({g.id, w.year.season, wk, g.home, g.away, g.neutral, false, w.rules.overtime.tiesAllowedRegularSeason,
                               w.seed ^ Rng::hash("simgame/" + std::to_string(w.year.season) + "/" + g.id)});
        prof::mark("game:sim engine"); engineScores = w.gameEngine(w, req);
    }
    std::size_t engineNext = 0;
    std::map<std::string, std::vector<GameInjuryReport>> gameInjured; // #93: by team, from the game engine
    prof::mark("game:scores and gates"); for (const auto& g : w.season.schedule.games) {
        if (g.week != wk) continue;
        Rng r(w.seed ^ Rng::hash("game/" + std::to_string(w.year.season) + "/" + g.id), Rng::hash(g.id) | 1u);
        auto withPlans = strength;
        for (const std::string* side : {&g.home, &g.away}) {
            const auto& plans = w.teams.at(*side).plans;
            if (!plans.empty() && plans.back().week == wk && plans.back().season == w.year.season) withPlans[*side] += plans.back().edge;
            withPlans[*side] += install_edge(w, *side) - rust_penalty(w, *side); // MG25: install quality, starters' rust
            if (*side == g.away && !g.neutral) withPlans[*side] -= travel_penalty(w, g, *side); // MG26: travel fatigue; #132: the leg he flew
            withPlans[*side] += morale_strength(w, *side); // MG27: the starters' morale
            withPlans[*side] += chemistry_strength(w, *side); // MG28: chemistry and pairings
            if (*side == g.home && !g.neutral) withPlans[*side] += atmosphere_edge(w, *side); // MG32: the home crowd
            if (*side == g.home && !g.neutral) withPlans[*side] += w.facilityData.value("homeRestEdge", 0.3) * facility_value(w, *side, "homeRest"); // #78: the team hotel
        }
        ScoreLine sc = w.gameEngine ? engineScores.at(engineNext++)
                                          : placeholder_score(w.L, w.placeholder, withPlans, g.home, g.away, g.neutral, w.rules.overtime.tiesAllowedRegularSeason, r);
        if (sc.engine) { // #93: the game's injuries, for after the game
            gameInjured[g.home];
            gameInjured[g.away];
            for (auto& gi : sc.injuries) gameInjured[gi.team].push_back(gi);
        }
        GameResult res{g.id, g.week, g.home, g.away, sc.home, sc.away};
        res.homeTd = sc.homeTd;
        res.awayTd = sc.awayTd;
        w.season.results.push_back(res);
        prof::mark("game:rivalry_after_game"); rivalry_after_game(w, res, false); // MG29
        if (!g.neutral || !g.site.empty()) business_home_game(w, g.home, g.away, false); // MG32: the gate (#18: abroad, the league's fee equals it)
    }
    for (const auto& team : playing) {
        prof::mark("game:record_game"); record_game(w, team);
        prof::mark("game:chemistry_after_game"); chemistry_after_game(w, team); // #87 A1: starts together (before injuries take anyone out)
        prof::mark("game:record_game_grades"); record_game_grades(w, team);   // #7: the placeholder game grades (conditions read them)
        {
            const auto it = gameInjured.find(team);
            prof::mark("game:injuries_after_game"); injuries_after_game(w, team, it == gameInjured.end() ? nullptr : &it->second); // #93: the sim's, when it played it
        }
        prof::mark("game:promises_week"); promises_week(w, team); // #7: progress, conditions met, deliveries
        prof::mark("game:mood_week"); mood_week(w, team); // MG27
        prof::mark("game:staff_morale_week"); staff_morale_week(w, team); // #13: the result lands on the staff's morale
        prof::mark("game:locker_week"); locker_week(w, team); // MG28
        prof::mark("game:relations_week"); relations_week(w, team); // #5 A6: the morale reasons ties carry
        prof::mark("game:talks_week"); talks_week(w, team);     // #88: one-on-ones when something changed
        prof::mark("game:meetings_week"); meetings_week(w, team);  // #88: a meeting when something changed; players-only meetings
        // MG29: discipline, the post-game meeting, approval
        prof::mark("game:conduct_week"); conduct_week(w, team);
        prof::mark("game:league_discipline_week"); league_discipline_week(w, team);
        prof::mark("game:flagrant_fouls"); flagrant_fouls(w, team);
        prof::mark("game:post_game_meeting"); post_game_meeting(w, team);
        prof::mark("game:fans_week"); fans_week(w, team);     // MG32: fan types, confidence, merchandise
        prof::mark("game:voices_week"); voices_week(w, team);   // #56 posts, #121 fan lines and talk radio, #122 community work
        prof::mark("game:approval_week"); approval_week(w, team);
        prof::mark("game:owner_week"); owner_week(w, team); // MG31: standing, the emergency meeting, firing
        prof::mark("game:sponsor_week"); sponsor_week(w, team); // #49 B7 C15: media duties while losing
    }
    for (const auto& g : w.season.schedule.games)
        if (g.week == wk) scouting_after_game(w, g.home, g.away); // #36: games against him
    prof::mark("game:story_week"); story_week(w, wk); // MG30: the storyteller, press conferences, the recap
    schedule_flex(w, wk); // #132 Q4: a better game into Sunday night, a few weeks ahead
    prof::mark("game:news_scan"); news_scan(w);
    prof::mark("game:power_rankings_week"); power_rankings_week(w, wk); // AV8 (#10 section 7): the media's power rankings
    prof::mark("game:rumour_week"); rumour_week(w);             // AV8 (#10 section 6): shopped players leak
    prof::mark("game:av_week"); av_week(w, wk);             // AV9 soak
    prof::mark("game:analytics_week"); analytics_week(w, wk);      // #14 Part B: percentiles, WAR, the reports' tidbits, the writer (with the sim engine)
    prof::mark("game:pay_game_week"); pay_game_week(w);
    if (wk == static_cast<int>(w.year.weekGames.size()))
        prof::mark("game:standings"), w.season.standings = compute_standings(w.L, w.season.results, w.tiebreakers, w.seed ^ Rng::hash("coin/" + std::to_string(w.year.season)));
}

void play_playoffs_if_due(World& w)
{
    if (w.year.playoffRounds.empty() || w.today != w.year.playoffRounds.front() || w.season.complete) return;
    GameDayCharts gameCharts(w); // Rob 2026-12-07
    depth_game_day(w, "playoffs"); // #12
    const auto strength = healthy_strength(w);
    const int season = w.year.season;
    w.season.bracket = run_playoffs(w.L, w.season.standings, season, [&](const std::string& h, const std::string& a, bool neutral) {
        Rng r(w.seed ^ Rng::hash("game/" + std::to_string(season) + "/playoff/" + h + "-" + a), Rng::hash(h + a) | 1u);
        const ScoreLine sc = w.gameEngine ? w.gameEngine(w, {GameRequest{"P" + std::to_string(season) + "-" + h + "-" + a, season, 0, h, a, neutral, true, false,
                                                                           w.seed ^ Rng::hash("simgame/" + std::to_string(season) + "/playoff/" + h + "-" + a)}}).at(0)
                                          : placeholder_score(w.L, w.placeholder, strength, h, a, neutral, false, r);
        for (const std::string* side : {&h, &a}) // #27: playoff snaps are big-game experience
            for (const auto& [id, sh] : snap_shares(w, *side)) w.file(id).bigSnaps += sh;
        rivalry_after_game(w, GameResult{"", 0, h, a, sc.home, sc.away}, true); // MG29: a playoff elimination
        if (!neutral) business_home_game(w, h, a, true); // MG32: a playoff gate
        return std::pair<int, int>{sc.home, sc.away};
    });
    w.season.strength = strength;
    story_playoffs(w); // MG30: playoff press conferences
    w.season.complete = true;
    w.history.push_back(w.season);
    w.lastFinish = w.season.standings.division_finish();
    w.lastDraftOrder = draft_order_after(w, w.season);
    w.log_tx(w.season.bracket.champion, "champion", "", "Won the " + w.L.championship);
}

// London fix: an AI team keeps a playable offseason roster: every group at its minimum, then offseasonFloor players.
// A cap-tight team restructures for room first (never cuts to sign), then takes the best free agent it can afford.
static void offseason_floor(World& w, const std::string& team)
{
    auto short_group = [&]() -> std::string {
        for (const auto& [g, n] : w.policy.minimumByGroup)
            if (group_count(w, team, g, false) < n) return g;
        return "";
    };
    for (int guard = 0; guard < 40; ++guard) {
        std::string g = short_group();
        const bool belowFloor = w.count(team, Status::Roster) < w.policy.offseasonFloor;
        if (g.empty() && !belowFloor) return;
        if (g.empty()) g = neediest_group(w, team);
        Player* fa = best_free_agent(w, team, g, -1e9);
        if (!fa) fa = best_free_agent(w, team, "", w.policy.inSeasonSignMinimumValue);
        if (!fa) return;
        if (sign_player(w, team, fa->id, Status::Roster).empty()) { ++w.offseasonFloorSignings; continue; }
        ai_make_cap_room(w, team, minimum_salary(w, w.file(fa->id).credited, cap_season(w)) * 2, false);
        if (sign_player(w, team, fa->id, Status::Roster).empty()) { ++w.offseasonFloorSignings; continue; }
        // the cheapest body at the group who clears the bar
        Player* cheap = nullptr;
        for (auto& p : w.st.players)
            if (p.status == Status::FreeAgent && p.group == g && (!cheap || w.file(p.id).credited < w.file(cheap->id).credited)) cheap = &p;
        if (!cheap || !sign_player(w, team, cheap->id, Status::Roster).empty()) return;
        ++w.offseasonFloorSignings;
    }
}

void ai_roster_daily(World& w)
{
    register_waiver_interest(w);
    waiver_flags_daily(w); // #12: scouts flag waiver players worth a claim (a stop for the user's team)
    const bool inSeason = !w.offseason_roster() && w.today > w.year.day_of("waivers_ps");
    if (!inSeason) {
        const int udfa = w.year.day_of("udfa");
        if (w.today > udfa && w.today < w.year.day_of("cutdown") && (w.today - udfa) % 7 == 1)
            for (const auto& t : w.L.teams)
                if (t.id != w.userTeam) offseason_floor(w, t.id);
        // camp bodies (Rob 2026-12-08): a group too thin to practise
        const int camp = w.year.day_of("camp"), every = std::max(1, static_cast<int>(w.policy.cover.value("campEveryDays", 3)));
        if (w.today >= camp && w.today < w.year.day_of("cutdown") && (w.today - camp) % every == 0)
            for (const auto& t : w.L.teams)
                if (t.id != w.userTeam) camp_bodies(w, t.id);
        return;
    }
    const int wk = w.current_week();
    const int remaining = wk == 0 ? 0 : static_cast<int>(w.year.weekGames.size()) - wk + 1;
    Rng r = w.rng("roster-ai");
    for (const auto& t : w.L.teams) {
        const std::string& team = t.id;
        if (cap_room(w, team, cap_season(w)) < 0 && !staff_hold(w, team, "cap")) ai_make_cap_room(w, team, 0); // practice-squad pay accrues weekly (yours: the staff pop-up)
        // #81 verify fix: room for next week's practice-squad pay and call-ups (a team at the cap went over the day of its
        // first game and stayed over all season). Restructures first; else the squad's least valuable players go.
        if (team != w.userTeam) {
            const int s = cap_season(w);
            if (cap_room(w, team, s) < practice_squad_week_cost(w, team)) ai_make_cap_room(w, team, practice_squad_week_cost(w, team), false);
            for (int guard = 0; guard < 20 && cap_room(w, team, s) < practice_squad_week_cost(w, team); ++guard) {
                auto ps = w.on_team(team, Status::PracticeSquad);
                if (ps.empty()) break;
                Player* worst = *std::min_element(ps.begin(), ps.end(), [&](const Player* a, const Player* b) { return ps_value(w, *a, team) < ps_value(w, *b, team); });
                if (!release_player(w, team, worst->id, "cap room: practice-squad pay").empty()) break;
            }
        }
        // #82: IR or keep active by the doctor's read, return designations and practice windows, camp lists coming off
        injured_list_daily(w, team, remaining);
        // roster cover (Rob 2026-12-08): the Tuesday after a game, a lasting hole gets a promotion or a signing
        if (wk > 1 && w.today == w.year.weekGames[static_cast<std::size_t>(wk - 2)] + 2) cover_week(w, team);
        fill_active_roster(w, team);
        fill_group_minimums(w, team);
        if (team != w.userTeam) practice_squad_restock(w, team);
    }
    // #58 A1: poaching by need, value gap and the GM's lean (the Tuesday after the game), then the keep windows
    if (wk > 0 && w.today == w.year.weekGames[static_cast<std::size_t>(std::max(0, wk - 2))] + 2) ai_poach_week(w);
    poach_daily(w);
}

void Franchise::advance_day() { advance_day_checked({}); }

void Franchise::advance_day_checked(const std::function<void(const World&)>& endOfDay)
{
    World& W = *world;
    std::string step = "new league year";
    try {
        prof::mark("begin_league_year"); if (W.today >= W.year.nextStart) begin_league_year(W, W.year.season + 1);
        for (const YearEvent* e : W.year.on(W.today)) {
            step = e->id; prof::mark("ev:" + e->id);
            W.log_tx("", "event", "", e->name);
            if (e->id == "draft") { brand_draft_day(W); record_fog_draft(W); run_draft_rounds(W, 1, 1); } // #23: new identities unveiled on draft day // FS10: the class's coverage on draft day
            else if (e->id == "draft_day2") run_draft_rounds(W, 2, 3);
            else if (e->id == "draft_day3") {
                prof::mark("run_draft_rounds"); run_draft_rounds(W, 4, W.draftData.rounds);
                prof::mark("record_class_report"); record_class_report(W, W.year.season); // the progression soak: this class at its draft
                prof::mark("draft_ai_close"); draft_ai_close(W, W.year.season);      // #109: the draft report, the mocks graded
                prof::mark("draft_grades_close"); draft_grades_close(W, W.year.season);  // #76: class grades, the scouts' reads
                W.boardCache.clear();
            }
            else if (e->id == "declare_deadline") { junior_declarations(W); record_declare_outcomes(W); } // Answers 5 soak
            else if (e->id == "december_projection" || e->id == "cap_day" || e->id == "annual_meeting") timeline_calendar_event(W, e->id); // group 10 M1
            else if (e->id == "offseason_phase1") { prof::mark("preseason_plan_book"); preseason_plan_book(W); } // Rob 2026-12-07: the Preseason plan closes; the head coaches book
            else if (e->id == "camp") {
                prof::mark("ai_individual_training"); ai_individual_training(W); // MG25
                prof::mark("camp_opening_meetings"); camp_opening_meetings(W);  // MG29
                prof::mark("owner_season_start"); owner_season_start(W);     // #15: the expectation fixed, culture goals, the swap opens
                prof::mark("knowledge_meeting"); knowledge_meeting(W);      // FS3 (#36): the camp-opening meeting reads character
                prof::mark("record_fog_reopen"); record_fog_reopen(W);      // FS10 (#25): is the offseason's change still hidden at camp?
                prof::mark("ai_front_load"); ai_front_load(W);          // MG24P
                prof::mark("ai_assign_tags"); ai_assign_tags(W);
                prof::mark("holdouts_at_camp"); holdouts_at_camp(W);
                prof::mark("offseason_plans_camp"); offseason_plans_camp(W);  // #128: the plans' results (before out of shape reads a badly missed cut)
                prof::mark("training_camp_start"); training_camp_start(W);    // #32 5b: who reports out of shape
                prof::mark("discipline_camp"); discipline_camp(W);          // #107: the codes announced; the conditioning test
                prof::mark("camp_theme_camp_open"); camp_theme_camp_open(W);  // #127: every team's camp theme named; AI position battles
                for (std::size_t i = 0; i < W.L.teams.size(); i += 8) plan_soak_probe(W, W.L.teams[i].id); // #54 soak, on copies
                prof::mark("college_injuries_at_camp"); college_injuries_at_camp(W); // #33 9: rookies still hurt from college
                for (const auto& t : W.L.teams) // #28: the staff's duty layout for the season (the staff pop-up: yours stand unless you let them)
                    if (!staff_hold(W, t.id, "duties")) reports_ai_layout(W, t.id);
                // (the Preseason plan books in the offseason programme; a league that began after it books here)
                prof::mark("preseason_plan_book"); if (W.preseasonBookedSeason != W.year.season) preseason_plan_book(W);
                prof::mark("ai_core_extensions"); ai_core_extensions(W);
                prof::mark("ai_room_extensions"); ai_room_extensions(W);     // cap-use fix: room-rich teams extend early and front-load
            }
            else if (e->id == "league_year") {
                prof::mark("record_market_outcomes"); record_market_outcomes(W); // Answers 5 soak: who reached the market
                prof::mark("plan_comp_forecast"); plan_comp_forecast(W); // #54 soak: the plan's projection, just before the award
                prof::mark("award_comp_picks"); award_comp_picks(W);
                prof::mark("plan_comp_check"); plan_comp_check(W); // #54 soak: the forecast against what was awarded
                prof::mark("ai_dead_weight_cuts"); ai_dead_weight_cuts(W); // #40 A1 / #10: before free agency opens
                prof::mark("fa_open"); fa_open(W);
                prof::mark("ai_cap_compliance"); ai_cap_compliance(W);
            }
            else if (e->id == "tag_window_close") ai_tags(W);
            else if (e->id == "expiring_contracts") expiring_stop(W); // #40 A2: the hard stop before the negotiating window
            else if (e->id == "negotiating_window") {
                prof::mark("player_options"); player_options(W); // #45 A5: players void their option years before the market opens
                prof::mark("team_options"); team_options(W);   // #45 A5: teams decide their veteran options
                prof::mark("ai_resign"); ai_resign(W);
                prof::mark("fa_negotiating_window"); fa_negotiating_window(W);
            }
            else if (e->id == "june1") fa_june1(W);
            else if (e->id == "schedule_release") schedule_release(W); // #132 Q6
            else if (e->id == "minicamp") holdouts_minicamp(W); // #40 A9
            else if (e->id == "tag_deadline") ai_tag_extensions(W); // tuning (2026-11-21): tags into long deals
            else if (e->id == "awards") { award_honours(W); committee_report(W); eras_season_end(W); } // #18: the State of the League report; #123 eras
            else if (e->id == "season_review") {
                season_review_day(W); // #124: the season in review, the day after the awards
                if (!W.history.empty()) almanac_fold_season(W, W.history.back().season); // M6: its best games, before the logs are pruned
            }
            else if (e->id == "combine") committee_publish(W); // #18: the committee's proposals published
            else if (e->id == "udfa") {
                prof::mark("ai_offseason_fill"); ai_offseason_fill(W);
                prof::mark("ensure_picks"); ensure_picks(W);
                prof::mark("generate_classes"); generate_classes(W);
                prof::mark("roll_prospect_injuries"); roll_prospect_injuries(W); // #33 9
                prof::mark("scouting_new_class"); scouting_new_class(W);     // FS7: a new class: interviews and visits reset
            }
            else if (e->id == "cutdown") {
                prof::mark("camp_theme_cutdown"); camp_theme_cutdown(W); // #127: the battles closed, the end-of-camp theme line (before the cuts)
                prof::mark("training_camp_end"); training_camp_end(W); ai_cutdown(W); ai_cap_compliance(W); cuts_after_cutdown(W); locker_cutdown(W); // MG25: camp first; MG28: the room re-forms; #114 soak
                prof::mark("mentoring_cutdown"); mentoring_cutdown(W); // #8: graduations, the season's bond, the head coach's assignments
                prof::mark("ai_front_load"); ai_front_load(W); // Answers (cap use): the cut-down frees room; a team well under spends it forward too, so it doesn't roll over and pile up
            }
            else if (e->id == "waivers_ps") { ai_form_practice_squads(W); cuts_after_waivers(W); pool_cutdown(W); } // #81: the in-season pool starts; #114 soak
            else if (e->id == "season_end") {
                prof::mark("resolve_pick_conditions"); resolve_pick_conditions(W);
                prof::mark("resolve_promises"); resolve_promises(W);
                prof::mark("resolve_roles"); resolve_roles(W); // #45 A6: role terms kept or broken
                // reputation: rookies who played
                for (const auto& p : W.st.players)
                    if (!p.teamId.empty() && p.yearsPro == 0)
                        if (const SeasonLine* l = W.file(p.id).line_of(W.year.season); l && l->snaps >= 0.5 * W.rules.leagueAndCap.seasonGames) rep_event(W, p.teamId, "plays_rookies");
                prof::mark("update_reputation_tags"); update_reputation_tags(W);
                prof::mark("discipline_season_end"); discipline_season_end(W); // #107 soak: buy-in over the season
                prof::mark("exit_interviews"); exit_interviews(W);      // MG29
                prof::mark("knowledge_meeting"); knowledge_meeting(W);    // FS3 (#36): the exit interview
                prof::mark("voices_season_end"); voices_season_end(W);    // #56: the champions' and playoff exits' posts
                prof::mark("identity_season_end"); identity_season_end(W);  // MG29
                prof::mark("brand_season_end"); brand_season_end(W);     // #23: AI rebrands start (unveiled next draft day); before the books close
                prof::mark("business_season_end"); business_season_end(W);  // MG32: the books close before the owner reads them
                prof::mark("budget_season_end"); budget_season_end(W);    // #49 B5: unspent money back to the owner (his share moves Money)
                prof::mark("sponsor_season_end"); sponsor_season_end(W);   // #49 B7: C13 and C14 settle into next year's letter; fans come back a step
                prof::mark("owner_review"); owner_review(W);         // MG31
                prof::mark("grades_season_end"); grades_season_end(W);        // #72: season grades, whole-deal grades, the GMs' bets (before their drift)
                prof::mark("trade_history_season_end"); trade_history_season_end(W); // #86: settled trades feed the GMs' ties (after #72's grades lock)
                prof::mark("draft_grades_season_end"); draft_grades_season_end(W);  // #76: hindsight, the redraft, the scouts' reads settle, draft bets
                prof::mark("scout_review_season_end"); scout_review_season_end(W);  // #111: the scouting review (yours a to-do)
                prof::mark("gm_philosophy_season_end"); gm_philosophy_season_end(W); // #44 A7: GMs drift a little (after the owner's review)
                prof::mark("directions_season_review"); directions_season_review(W); // #80: AI teams pick next season's direction (after the GM's drift)
                prof::mark("hot_seat_season_review"); hot_seat_season_review(W); // #125: a hot seat that lasts is rolled again (after the direction pick)
                prof::mark("relations_season_end"); relations_season_end(W);     // #5: a season together (groups, duos, lines), titles, first starts; apart fades
                prof::mark("agents_season_end"); agents_season_end(W);        // #42: relationships fade; agents' careers move
                prof::mark("tendencies_season_end"); tendencies_season_end(W);    // #74 A4: tendencies drift (at most a step)
                prof::mark("seat_season_end"); seat_season_end(W);          // #16: Executive of the Year; seat holders' reputation; titles remembered
                prof::mark("staff_season_end"); staff_season_end(W);         // #13: reputation follows the record
                prof::mark("staff_ties_season_end"); staff_ties_season_end(W);    // #13 S3: players' ties with their coaches
                for (const auto& t : W.L.teams) evaluations_for_team(W, t.id, "season_end"); // #28
                prof::mark("record_fog_week"); record_fog_week(W, "seasonEnd"); // FS10 (#25): own players' bands at season end
                prof::mark("clutch_season_end"); clutch_season_end(W);    // #27: clutch grows with big-game experience
                W.lastPracticeSummary = practice_season_summary(W); // #22 / #32 (soak)
                prof::mark("sense_season_end"); sense_season_end(W); // #114 / #115 soak
                prof::mark("av_season_end"); av_season_end(W); // AV9 soak
                prof::mark("ai_season_end"); ai_season_end(W);
            }
        }
        step = "seat_reviews";
        prof::mark("seat_reviews_due"); seat_reviews_due(W); // #16: each club's owner review the day after its last game (before Black Monday's staff step)
        if (!W.year.weekGames.empty() && W.today == W.year.weekGames.back() + 1) {
            step = "staff_black_monday";
            prof::mark("league_event"); league_event(W, "black_monday", "Black Monday: the day after the regular season"); // group 10 M1: the timeline
            prof::mark("staff_black_monday"); staff_black_monday(W); // #13
        }
        step = "seat_daily";
        prof::mark("seat_daily"); seat_daily(W); // #16: the searches, your interviews and offers, approaches, the guarantee
        prof::mark("hall_of_fame_daily"); hall_of_fame_daily(W); // #119: the vote (the week before the championship) and the summer ceremony
        step = "staff_carousel";
        prof::mark("staff_carousel_daily"); staff_carousel_daily(W); // #13: offers until every seat is filled
        prof::mark("staff_requests_daily"); staff_requests_daily(W); // #13: your requests' deadlines
        prof::mark("staff_requests_window"); if (W.today == W.year.day_of("draft_day3") + 1) { staff_requests_window(W, "after_draft"); ai_book_clinics(W); } // #13: the second window; clinics open
        step = "directions_daily";
        prof::mark("directions_daily"); directions_daily(W); // #80: a team without a direction picks one; the deadline weeks' re-pick
        prof::mark("hot_seat_daily"); hot_seat_daily(W); // #125: AI GMs at Low or Very low standing respond
        // trade calls: Tuesdays in season before the deadline, and weekly in the early offseason
        {
            prof::mark("trade day check"); bool tradeDay = false;
            for (int gd : W.year.weekGames) tradeDay = tradeDay || W.today == gd + 2;
            const auto& ow = W.tradeData.at("offseasonWeeks");
            for (int k = ow[0].get<int>(); k <= ow[1].get<int>(); ++k) tradeDay = tradeDay || W.today == W.year.start + 7 * k + 3;
            // MG24M timing: the weeks before the cut-down, its day, and deadline day
            const int cut = W.year.day_of("cutdown");
            for (int k = 1; k <= W.tradeData.value("cutdownWeeks", 3); ++k) tradeDay = tradeDay || W.today == cut - 7 * k;
            tradeDay = tradeDay || W.today == cut || W.today == W.year.tradeDeadline;
            if (tradeDay) {
                step = "ai_trade_week";
                prof::mark("ai_trade_week"); ai_trade_week(W);
            }
        }
        {
            // MG25: the offseason programme starts (attendance for its weeks; it ends with phase 3, OTAs and minicamps)
            prof::mark("trade/offseason checks"); const Json& O = W.practiceData.at("offseason");
            int weeks = 0;
            for (const auto& x : O.at("phaseWeeks")) weeks += x.get<int>();
            if (W.today == W.year.start + O.value("startDays", 35)) { step = "offseason_programme"; offseason_programme_start(W); voices_programme(W); /* #122: the community programme */ } // attendance and focus for the programme's weeks (progression section 8)
            (void)weeks;
        }
        prof::mark("knowledge_daily"); knowledge_daily(W);  // FS2: who joined a team since yesterday (your physical, his arrival band)
        prof::mark("facilities_daily"); facilities_daily(W); // MG26
        prof::mark("budget_daily"); budget_daily(W);     // #49: Staff commitments that must be paid are covered (moves first, then the owner)
        prof::mark("sponsor_daily"); sponsor_daily(W);    // #49 B7: your sponsor choice, if unanswered, goes to the director
        prof::mark("cap_economy_daily"); cap_economy_daily(W); // #17: the TV deal signed on its day
        step = "spring_daily";
        prof::mark("spring_daily"); spring_daily(W);      // group 10 M5 (#84): the spring league (rosters, games, the final)
        prof::mark("office_offseason_week"); if (development_day(W) && (W.year.part(W.today) == "offseason" || W.year.part(W.today) == "postseason") && W.cultureData.at("league").value("enabled", true))
            (prof::mark("office_offseason_week"), office_offseason_week(W)); // #83: offseason weeks roll league incidents at half rate
        prof::mark("practice_daily"); practice_daily(W);   // #22: camp, day by day
        prof::mark("development_week"); if (development_day(W)) { step = "development_week"; development_week(W); prof::mark("mentoring_week"); mentoring_week(W); /* #8: drift, bonds, flags */ prof::mark("knowledge_week"); knowledge_week(W); step = "scouting_week"; prof::mark("scouting_week"); scouting_week(W); } // progression.md 5; FS3 own reads; FS7 scouting jobs
        {   // FS6 (#36 section 3): the draft-process sources, dated from the combine and the draft
            prof::mark("scouting sources"); const int combine = W.year.day_of("combine"), draft = W.year.day_of("draft");
            const Json& D = W.fog.tracks.at("sources").at("dates");
            if (W.today == combine + D.value("allStarFromCombine", -35)) scouting_all_star(W);
            if (W.today == combine) { step = "scouting_combine"; scouting_combine(W); }
            if (W.today == draft + D.value("proDaysFromDraft", -30)) scouting_pro_days(W);
            if (W.today == draft + D.value("visitsFromDraft", -21)) scouting_visits(W);
        }
        prof::mark("consensus_daily"); consensus_daily(W); prof::mark("mocks_daily"); mocks_daily(W); prof::mark("draft_grades_daily"); draft_grades_daily(W); // #38 the public board; #109 mocks; #76 the undrafted
        prof::mark("health_daily"); health_daily(W);     // #32: the offseason's recovery, wear clearing and rust
        prof::mark("mood_scan_log"); mood_scan_log(W);    // MG27: reasons from the day's transactions
        prof::mark("relations_daily"); relations_daily(W);  // #5: reasons on ties from the day's transactions; monthly rivals and clashes; seeds
        prof::mark("league_discipline_daily"); league_discipline_daily(W); // MG29: rulings
        prof::mark("rivalry_scan"); rivalry_scan(W);            // MG29: trades and departures between teams
        prof::mark("news_scan"); news_scan(W);               // MG30: the news feed
        prof::mark("voices_daily"); voices_daily(W);            // #56: players' posts from the day's transactions
        prof::mark("odds_daily"); odds_daily(W);              // #126: lines graded the Monday after, the next week's openers, the futures
        step = "plan_daily";
        prof::mark("plan_daily"); plan_daily(W); // #54: dated plan lines
        step = "agents_daily";
        prof::mark("agents_daily"); agents_daily(W); // #42 A4: agents shop clients and leak (before the day's free-agent offers)
        step = "fa_daily";
        prof::mark("fa_daily"); fa_daily(W);
        prof::mark("fa_late"); fa_late(W); // MG24R (#184): the late market
        prof::mark("fifth year options"); if (W.today == W.year.start + W.figures.optionDeadlineDays) ai_fifth_year_options(W);
        step = "contracts_daily";
        prof::mark("contracts_daily"); contracts_daily(W);
        prof::mark("expiring_reminders"); expiring_reminders(W); // #40 A2
        prof::mark("expire_offers"); expire_offers(W);      // #40 A6
        step = "holdouts_daily";
        prof::mark("holdouts_daily"); holdouts_daily(W);
        step = "unsigned_veterans_retire";
        prof::mark("unsigned_veterans_retire"); unsigned_veterans_retire(W);
        prof::mark("trade deadline"); if (W.today == W.year.tradeDeadline) {
            // MG31: a contender's one-off talk with the owner about a deadline addition
            for (const auto& t : W.L.teams) {
                int g = 0, won = 0;
                for (const auto& r : W.season.results)
                    if (r.home == t.id || r.away == t.id) { ++g; won += (r.home == t.id ? r.homeScore > r.awayScore : r.awayScore > r.homeScore); }
                if (g >= 6 && won * 10 >= g * 6 && !staff_hold(W, t.id, "owner_talk")) owner_talk(W, t.id, "a deadline addition"); // (the staff pop-up: left alone, no talk)
            }
            W.afterTradeDeadline = true;
            W.log_tx("", "event", "", "Trade deadline");
        }
        prof::mark("misc daily"); for (int gd : W.year.weekGames)
            if (W.today == gd + 1) revert_elevations(W);
        prof::mark("fog week records"); if (W.year.weekGames.size() >= 9 && (W.today == W.year.weekGames[3] || W.today == W.year.weekGames[8])) {
            prof::mark("record_fog_week"); record_fog_week(W, W.today == W.year.weekGames[3] ? "week4" : "week9"); // FS10 (#25)
            if (W.today == W.year.weekGames[8]) record_likelihood_predictions(W);   // Answers 5 soak (week 9)
        }
        prof::mark("season_snapshot"); if (!W.year.weekGames.empty() && W.today == W.year.weekGames.front() && W.lastSnapshotDay != W.today) {
            step = "season_snapshot";
            GameDayCharts gameCharts(W); // (the game's charts: your holes covered; yours is put back after)
            prof::mark("build_all_depth_charts"); build_all_depth_charts(W); // (London fix: the snapshot reads the charts the game will use, as play_game_day builds them)
            prof::mark("take_season_snapshot"); take_season_snapshot(W);
        }
        step = "play_preseason_if_due";
        prof::mark("play_preseason_if_due"); play_preseason_if_due(W); // Rob 2026-12-07
        step = "play_game_day";
        prof::mark("play_game_day"); play_game_day(W);
        step = "play_playoffs_if_due";
        prof::mark("play_playoffs_if_due"); play_playoffs_if_due(W);
        prof::mark("depth_daily"); depth_daily(W); // Rob 2026-12-07: head coaches' charts follow every move; yours loses who left
        step = "process_waivers";
        prof::mark("process_waivers"); process_waivers(W);
        step = "pool_week";
        prof::mark("pool_week"); pool_week(W);     // #81: rust, tryouts and the staff's lists (the Monday after each game)
        prof::mark("futures_daily"); futures_daily(W); // #81 A4: your futures to-do, past its day
        prof::mark("camp_theme_daily"); camp_theme_daily(W); // #127: the suggestion, battle reads, Conditioning's fix, the theme's end
        prof::mark("offseason_plans_daily"); offseason_plans_daily(W); // #128: the plan step after the futures; phase 1's check-in; the plan's end
        step = "ai_roster_daily";
        prof::mark("ai_roster_daily"); ai_roster_daily(W);
        prof::mark("dailyHooks"); for (auto& [name, hook] : W.dailyHooks) hook(W);
        // a team is never over the cap in the league year: last thing each day, after waivers and roster moves
        // (MG23: offer-sheet matches and waiving bonus-carrying rookies for claims broke it in the offseason)
        step = "ai_cap_compliance";
        prof::mark("ai_cap_compliance"); ai_cap_compliance(W);
        prof::mark("endOfDay hook (soak records)"); if (endOfDay) endOfDay(W); // the state at the end of the day, before the date moves on
        W.today++; prof::mark("outside the day loop");

    } catch (const std::exception& ex) {
        // say when and where a day went wrong (the message names the date and the step)
        throw DataError(date_label(W.today) + " (" + step + "): " + ex.what());
    }
}

void Franchise::run_until(int day, const std::function<void(const World&)>& everyDay)
{
    while (world->today < day) advance_day_checked(everyDay);
}

void Franchise::run_league_year(const std::function<void(const World&)>& everyDay)
{
    if (world->today >= world->year.nextStart) begin_league_year(*world, world->year.season + 1);
    run_until(world->year.nextStart, everyDay);
}

} // namespace fmgmt
