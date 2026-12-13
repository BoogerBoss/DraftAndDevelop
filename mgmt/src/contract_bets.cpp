// #45 A4-A7. See contract_bets.h.
#include "footballmgmt/contract_bets.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/cap_planner.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {
const Json& ST(const World& w) { return w.structureData; }
int trait_of(const World& w, const Player& p, const char* key) { return p.personality[static_cast<std::size_t>(w.pd.trait(key))]; }
double phi(double z) { return 0.5 * std::erfc(-z / std::sqrt(2.0)); }
double over(double mean, double sd, double threshold) { return 1.0 - phi((threshold - mean) / std::max(1e-6, sd)); }

const TeamRecord* record_of(const World& w, const std::string& team, int season)
{
    const SeasonResult* sr = w.season.season == season ? &w.season : nullptr;
    if (!sr)
        for (const auto& h : w.history)
            if (h.season == season) sr = &h;
    if (!sr || sr->standings.teams.empty()) return nullptr;
    for (const auto& t : sr->standings.teams)
        if (t.teamId == team) return &t;
    return nullptr;
}

// How `viewer` reads him ("" = his own belief) and how it reads a teammate (a team reads its own view; he sees others as
// they are).
double read_of(const World& w, const Player& p, const std::string& viewer) { return viewer.empty() ? self_belief(w, p, 0) : seen_overall(w, viewer, p); }

// His place on his team's chart at his group by that read: 0 = the best.
int chart_place(const World& w, const Player& p, const std::string& team, const std::string& viewer)
{
    const double me = read_of(w, p, viewer);
    int better = 0;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->id != p.id && q->group == p.group && (viewer.empty() ? q->overall : seen_overall(w, viewer, *q)) > me) ++better;
    return better;
}

// The snap share a viewer projects for him (starter, first backup, the rest), times the games he plays.
double projected_snaps(const World& w, const Player& p, const std::string& team, const std::string& viewer)
{
    const Json& B = ST(w).at("bets");
    const int st = w.gen.starters.count(p.group) ? w.gen.starters.at(p.group) : 1;
    const int place = chart_place(w, p, team, viewer);
    const double share = place < st ? B.value("starterSnaps", 0.85) : place < 2 * st ? B.value("backupSnaps", 0.35) : B.value("depthSnaps", 0.1);
    return share * B.value("availability", 0.9);
}

// His believed rank at his position league-wide by that read.
int league_rank(const World& w, const Player& p, const std::string& viewer)
{
    return standing(w, p, cap_season(w), read_of(w, p, viewer)).rank;
}
} // namespace

const char* const kIncentiveTypes[7] = {"snaps", "starts", "production", "pro_bowl", "all_league", "playoffs", "wins"};
const char* const kRoles[5] = {"star", "starter", "rotation", "backup", "bottom"};

int role_rank(const std::string& role)
{
    for (int i = 0; i < 5; ++i)
        if (role == kRoles[i]) return i;
    return -1;
}

Incentive make_incentive(const World& w, const Player& p, const std::string& type, int season, Money amount, bool escalator)
{
    const Json& T = ST(w).at("bets").at("thresholds");
    Incentive inc;
    inc.type = type;
    inc.season = season;
    inc.amount = amount;
    inc.escalator = escalator;
    if (type == "production") {
        double last = 0;
        if (auto f = w.files.find(p.id); f != w.files.end())
            if (const SeasonLine* l = f->second.line_of(cap_season(w) - 1)) last = l->production;
        inc.threshold = last > 0 ? last * T.value("productionOverLast", 1.1) : T.value("productionDefault", 8.0);
    } else {
        inc.threshold = T.value(type, 1.0);
    }
    return inc;
}

double incentive_odds(const World& w, const Player& p, const Incentive& inc, const std::string& viewer)
{
    const Json& B = ST(w).at("bets");
    const std::string team = p.teamId;
    const double games = static_cast<double>(w.rules.leagueAndCap.seasonGames);
    if (inc.type == "snaps" || inc.type == "starts") {
        const double mean = team.empty() ? 0.3 : projected_snaps(w, p, team, viewer);
        const double thr = inc.type == "snaps" ? inc.threshold : inc.threshold / games;
        return std::clamp(over(mean, B.value("snapSd", 0.15), thr), 0.01, 0.99);
    }
    if (inc.type == "production") {
        double last = 0;
        if (auto f = w.files.find(p.id); f != w.files.end())
            if (const SeasonLine* l = f->second.line_of(cap_season(w) - 1)) last = l->production;
        const double mean = std::max(0.1, last) * (1.0 + B.value("productionPerPoint", 0.02) * (read_of(w, p, viewer) - p.overall));
        return std::clamp(over(mean, mean * B.value("productionSd", 0.2), inc.threshold), 0.01, 0.99);
    }
    if (inc.type == "pro_bowl" || inc.type == "all_league") {
        const int rank = league_rank(w, p, viewer);
        const Json& H = B.at(inc.type == "pro_bowl" ? "proBowlByRank" : "allLeagueByRank");
        for (const auto& row : H)
            if (rank <= row.at(0).get<int>()) return row.at(1).get<double>();
        return H.back().at(1).get<double>();
    }
    if (inc.type == "playoffs" || inc.type == "wins") {
        if (team.empty()) return 0.3;
        const SeasonOutlook o = season_outlook(w, team);
        const double conf = viewer.empty() ? B.value("teamConfidence", 0.05) * (trait_of(w, p, "competitiveness") - 10) / 10.0 : 0.0;
        if (inc.type == "playoffs") return std::clamp(o.odds + conf, 0.01, 0.99);
        const double share = std::clamp(o.odds * 0.4 + 0.3 + conf, 0.05, 0.95); // a team's expected win share from its playoff odds
        return std::clamp(over(share * games, B.value("winsSd", 2.5), inc.threshold), 0.01, 0.99);
    }
    return 0.5;
}

bool incentive_earned(const World& w, const std::string& id, const std::string& teamId, const Incentive& inc)
{
    const SeasonLine* l = nullptr;
    if (auto f = w.files.find(id); f != w.files.end()) l = f->second.line_of(inc.season);
    const double games = static_cast<double>(w.rules.leagueAndCap.seasonGames);
    if (inc.type == "snaps") return l && l->snaps / games >= inc.threshold;
    if (inc.type == "starts") return l && l->gamesStarted >= inc.threshold;
    if (inc.type == "production") return l && l->production >= inc.threshold;
    if (inc.type == "pro_bowl") return l && l->proBowl > 0;
    if (inc.type == "all_league") return l && l->allPro > 0;
    const TeamRecord* r = record_of(w, teamId, inc.season);
    if (inc.type == "playoffs") return r && r->seed > 0;
    if (inc.type == "wins") return r && r->w >= inc.threshold;
    return false;
}

bool incentive_likely(const World& w, const std::string& id, const std::string& teamId, const Incentive& inc)
{
    Incentive last = inc;
    last.season = inc.season - 1;
    return incentive_earned(w, id, teamId, last);
}

Money likely_incentives(const Contract& c, int season)
{
    Money m = 0;
    for (const auto& i : c.incentives)
        if (i.season == season && i.likely && !i.escalator) m += i.amount;
    return m;
}

void settle_incentives(World& w, int prev)
{
    const int s = prev + 1;
    for (auto& [id, c] : w.contracts)
        for (auto& inc : c.incentives) {
            if (inc.season != prev || inc.settled) continue;
            inc.settled = true;
            inc.earned = incentive_earned(w, id, c.teamId, inc);
            if (inc.escalator) {
                if (inc.earned)
                    if (ContractYear* y = c.year(s); y && !y->isVoid) {
                        y->base += inc.amount;
                        w.log_tx(c.teamId, "escalator_earned", id, inc.type + ": next season's base +$" + std::to_string(inc.amount / 1000) + "K");
                    }
                continue;
            }
            Money adj = 0;
            if (inc.likely && !inc.earned) adj -= inc.amount;
            if (!inc.likely && inc.earned) adj += inc.amount;
            if (adj != 0) w.teams[c.teamId].cap.adjustments[s] += adj;
            if (inc.earned) w.log_tx(c.teamId, "incentive_earned", id, inc.type + ": $" + std::to_string(inc.amount / 1000) + "K");
        }
}

void add_terms(const World& w, const Player& p, Contract& c, Money escalator, const std::string& role)
{
    if (escalator > 0) {
        const int last = c.last_real_season();
        for (const auto& y : c.years)
            if (!y.isVoid && !y.option && y.season < last && y.season >= cap_season(w)) {
                Incentive inc = make_incentive(w, p, "production", y.season, escalator, true);
                c.incentives.push_back(inc);
            }
    }
    if (role_rank(role) >= 0) c.role = role;
}

// --- A5
void player_options(World& w)
{
    const int s = cap_season(w);
    const double margin = ST(w).at("options").value("optOutMargin", 0.1);
    for (auto& [id, c] : w.contracts) {
        if (c.playerOptionSeason != s + 1) continue;
        const Player* p = w.player(id);
        ContractYear* y = c.year(s + 1);
        if (!p || !y || y->isVoid) continue;
        const Money worth = market_apy_at(w, *p, s + 1, self_belief(w, *p, 1));
        if (static_cast<double>(worth) > (1.0 + margin) * static_cast<double>(y->base)) {
            for (auto& yy : c.years)
                if (yy.season >= s + 1) yy.isVoid = true; // voids at the league year; its proration accelerates
            w.log_tx(c.teamId, "player_option", id, "voided his option year: tests the market");
        }
        c.playerOptionSeason = 0;
    }
}

// M3: one team option decided (yes keeps the option year and prorates its bonus; no drops the years after this one)
std::string decide_team_option(World& w, const std::string& id, bool yes)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end()) return "no contract";
    Contract& c = it->second;
    const int s = cap_season(w);
    if (c.teamOptionSeason != s + 1 || c.fifthYearOption) return "no team option to decide this year";
    ContractYear* y = c.year(s + 1);
    if (!y) return "no option year";
    if (yes) {
        y->option = false;
        if (c.optionBonus > 0) {
            int n = 0;
            for (const auto& yy : c.years) n += yy.season >= s + 1;
            n = std::max(1, std::min(n, w.figures.maxProration));
            c.bonuses.push_back({"option", c.optionBonus, s + 1, n});
            Money left = c.optionBonus;
            int k = 0;
            for (auto& yy : c.years)
                if (yy.season >= s + 1 && k < n) {
                    const Money part = ++k == n ? left : c.optionBonus / n;
                    yy.proration += part;
                    left -= part;
                }
        }
        w.log_tx(c.teamId, "team_option", id, "exercised the option");
    } else {
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& yy) { return yy.season >= s + 1 && !yy.isVoid; }), c.years.end());
        w.log_tx(c.teamId, "team_option", id, "declined the option");
    }
    c.teamOptionSeason = 0;
    return "";
}

void team_options(World& w, const std::string& only)
{
    const int s = cap_season(w);
    const double margin = ST(w).at("options").value("exerciseMargin", 3.0);
    for (auto& [id, c] : w.contracts) {
        if (c.teamOptionSeason != s + 1 || c.fifthYearOption) continue;
        const Player* p = w.player(id);
        ContractYear* y = c.year(s + 1);
        if (!p || !y) continue;
        if (!only.empty() && c.teamId != only) continue;
        if (staff_hold(w, c.teamId, "contracts")) { // the staff pop-up (Rob 2026-12-12): left to you, an option not exercised is declined
            decide_team_option(w, id, false);
            w.log_tx(c.teamId, "option_lapsed", id, "team option not exercised by the deadline: declined");
            continue;
        }
        decide_team_option(w, id, price_deal(w, c.teamId, *p, y->base + c.optionBonus, 1, s + 1) >= -margin);
    }
}

void apply_offset(World& w, const std::string& id, const std::string& newTeam)
{
    auto f = w.files.find(id);
    auto c = w.contracts.find(id);
    if (f == w.files.end() || c == w.contracts.end() || f->second.offsetTeam.empty() || f->second.offsetTeam == newTeam) return;
    const int s = cap_season(w);
    const ContractYear* y = c->second.year(s);
    if (!y) return;
    TeamCap& tc = w.teams[f->second.offsetTeam].cap;
    Money guaranteedDead = 0;
    for (const auto& d : tc.dead)
        if (d.playerId == id && d.season == s && d.reason.find("guarantee") != std::string::npos) guaranteedDead += d.amount;
    const Money relief = std::min(guaranteedDead, y->base);
    if (relief > 0) {
        tc.dead.push_back({s, w.today, id, "offset", -relief});
        w.log_tx(f->second.offsetTeam, "offset", id, "his new team's pay offsets $" + std::to_string(relief / 1000) + "K of the guarantee");
    }
    f->second.offsetTeam.clear();
}

// --- A6
std::string expected_role(const World& w, const Player& p, const std::string& team)
{
    const Standing st = standing(w, p, cap_season(w));
    if (st.band == "best" || st.band == "top10") return "star";
    const int starters = w.gen.starters.count(p.group) ? w.gen.starters.at(p.group) : 1;
    const double me = self_belief(w, p, 0);
    int better = 0;
    if (!team.empty())
        for (const Player* q : w.on_team(team, Status::Roster))
            if (q->id != p.id && q->group == p.group && q->overall > me) ++better;
    if (better < starters) return "starter";
    if (better < starters + std::max(1, starters / 2)) return "rotation";
    if (better < 2 * starters + 1) return "backup";
    return "bottom";
}

double role_ask_factor(const World& w, const Player& p, const std::string& team, const std::string& offered, bool* dealbreaker)
{
    if (dealbreaker) *dealbreaker = false;
    const int o = role_rank(offered);
    if (o < 0) return 1.0;
    const Json& R = ST(w).at("roles");
    const int diff = o - role_rank(expected_role(w, p, team)); // + = below what he expects
    if (diff <= 0) return diff < 0 ? 1.0 - R.value("aboveDiscount", 0.05) : 1.0;
    int dir = 1;
    const int pt = preference_importance(p, "playing_time", &dir);
    const bool moneyFirst = trait_of(w, p, "financial_ambition") >= R.value("moneyFirstAmbition", 15) && pt <= R.value("moneyFirstPlayingTime", 8);
    double up = diff == 1 ? R.value("oneBelow", 0.15) : R.value("twoBelow", 0.50) * (diff - 1);
    if (moneyFirst) up *= R.value("moneyFirstShare", 0.5);
    if (dealbreaker && diff >= 2 && pt >= R.value("dealbreakerPlayingTime", 14) && trait_of(w, p, "ego") >= R.value("dealbreakerEgo", 12) && !moneyFirst) *dealbreaker = true;
    return 1.0 + up;
}

bool role_kept(const World& w, const std::string& id, const std::string& role, int season)
{
    const int r = role_rank(role);
    if (r < 0) return true;
    auto f = w.files.find(id);
    const SeasonLine* l = f == w.files.end() ? nullptr : f->second.line_of(season);
    const Json& R = ST(w).at("roles");
    if (!l || l->gamesActive < R.value("minGames", 4)) return true; // hurt or unavailable: nothing to break (#7's nuance)
    const double perGame = l->snaps / std::max(1, l->gamesActive);
    return perGame >= R.at("snapLines").at(static_cast<std::size_t>(r)).get<double>();
}

void resolve_roles(World& w)
{
    const int s = w.year.season;
    for (auto& [id, c] : w.contracts) {
        if (c.role.empty() || c.signedSeason > s) continue;
        if (role_kept(w, id, c.role, s)) { agent_event(w, id, c.teamId, "role_given"); continue; } // #42 A2
        add_mood_reason(w, id, "role_broken", c.teamId);
        agent_event(w, id, c.teamId, "role_broken"); // #42 A2
        w.log_tx(c.teamId, "role_broken", id, "his " + c.role + " role (written into his deal) wasn't kept");
    }
}

std::string team_role_term(const World& w, const Player& p, const std::string& team)
{
    // the team's own read of where he'd play; written in only when it meets what he expects
    const std::string his = expected_role(w, p, team);
    const int starters = w.gen.starters.count(p.group) ? w.gen.starters.at(p.group) : 1;
    const double me = seen_overall(w, team, p);
    int better = 0;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->id != p.id && q->group == p.group && seen_overall(w, team, *q) > me) ++better;
    const std::string ours = better < starters ? (his == "star" ? "star" : "starter") : better < starters + std::max(1, starters / 2) ? "rotation" : better < 2 * starters + 1 ? "backup" : "bottom";
    return role_rank(ours) <= role_rank(his) ? his : "";
}

// --- A7
AiStructure ai_structure(const World& w, const std::string& team, const Player& p, Money apy, int years)
{
    const Json& A = ST(w).at("aiStructure");
    AiStructure s;
    s.years = std::max(1, years);
    if (!w.teams.count(team)) return s;
    const CapPlan& plan = cap_plan(w, team);
    const Philosophy& ph = w.teams.at(team).philosophy;
    const double now = plan.seasons[0].pressure, later = (plan.seasons[1].pressure + plan.seasons[2].pressure + plan.seasons[3].pressure) / 3.0;
    // a better negotiator finds the better structure more often (fixed per team, player and season)
    double rating = 10;
    for (const auto& st : w.st.staff)
        if (st.teamId == team && st.role == "General manager") rating = st.ratings[static_cast<std::size_t>(w.sd.rating("negotiation"))];
    const double u = static_cast<double>(Rng::hash("ai-structure/" + team + "/" + p.id + "/" + std::to_string(cap_season(w))) % 1000) / 1000.0;
    const bool finds = u < A.value("findBase", 0.4) + A.value("findPerPoint", 0.03) * rating;
    const double margin = A.value("pressureMargin", 0.3);
    if (finds) {
        if (now > later + margin || ph.get("win_now") >= A.value("winNowFrom", 14)) {
            s.shape = "cap_friendly"; // cap-tight now or win now: bonuses lower this year's hit, money pushed later
            if (now > later + 2 * margin && s.years < 3) s.voidYears = 1;
        } else if (later > now + margin) {
            s.shape = "team_friendly"; // room now, tight later: front-load
        }
    }
    // the agent: a tough agent pushes guarantees for a player with a standing
    if (agent_style(w, p.id) == "tough") {
        const std::string band = standing(w, p, cap_season(w)).band;
        if (band == "best" || band == "top10") s.shape = "max_guarantees";
    }
    // the GM's scales: aggressive GMs lock young players in long, cautious ones go short
    if (ph.get("aggressive") >= A.value("aggressiveFrom", 14) && p.age <= A.value("lockInUntil", 27)) s.years += 1;
    if (ph.get("aggressive") <= A.value("cautiousTo", 6)) s.years = std::max(1, s.years - 1);
    // a contract bet: when he believes in more than the team does, an escalator pays only if he gets there
    if (p.age <= A.value("betUntil", 27)) {
        const Incentive inc = make_incentive(w, p, "production", cap_season(w) + 1, 0, true);
        const double his = incentive_odds(w, p, inc, ""), ours = incentive_odds(w, p, inc, team);
        if (his - ours >= A.value("betGap", 0.15) && ph.get("aggressive") <= A.value("betCautiousTo", 12)) s.escalator = static_cast<Money>(static_cast<double>(apy) * A.value("escalatorShare", 0.1));
    }
    return s;
}

} // namespace fmgmt
