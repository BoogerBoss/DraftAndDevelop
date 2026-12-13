#include "footballmgmt/agency.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/news.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/contract_bets.h"
#include "footballmgmt/trade_tools.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/health.h"
#include "footballmgmt/mood.h"

namespace fmgmt {

namespace {

const Json& neg(const World& w) { return w.negotiationData; }

int pref_importance(const Player& p, const std::string& key, int* direction = nullptr)
{
    for (const auto& pr : p.preferences)
        if (pr.key == key) {
            if (direction) *direction = pr.direction;
            return pr.importance;
        }
    return 1;
}

int trait(const World& w, const Player& p, const char* key) { return p.personality[static_cast<std::size_t>(w.pd.trait(key))]; }

double last_pct(const World& w, const std::string& team)
{
    if (w.history.empty()) return 0.5;
    const auto& r = w.history.back().standings.of(team);
    return r.pct();
}

bool would_start(const World& w, const std::string& team, const Player& p)
{
    // a starter on this team's chart at his group, or better than its worst starter there
    const auto shares = snap_shares(w, team);
    if (auto it = shares.find(p.id); it != shares.end() && it->second >= 0.5) return true;
    double worst = 1e9;
    for (const auto& [id, s] : shares)
        if (s >= 0.5)
            if (const Player* q = w.player(id); q && q->group == p.group) worst = std::min(worst, static_cast<double>(q->overall));
    return worst < 1e9 && p.overall > worst;
}

// How this team fits one preference: -1 (bad) .. +1 (good).
double fit(const World& w, const std::string& team, const Player& p, const std::string& key, int dir)
{
    const City& c = w.L.city_of(team);
    if (key == "winning") return std::clamp((last_pct(w, team) - 0.5) * 2.5, -1.0, 1.0);
    if (key == "playing_time") return would_start(w, team, p) ? 1.0 : -0.6;
    if (key == "loyalty") return w.files.count(p.id) && w.files.at(p.id).draftedBy == team ? 1.0 : 0.0;
    if (key == "hometown") return p.hometown.find(c.name) != std::string::npos ? 1.0 : (p.international && p.country == c.country ? 0.6 : 0.0);
    if (key == "home_country") return p.international ? (p.country == c.country ? 1.0 : (c.region == "europe" && p.country != "USA" && p.country != "Canada" && p.country != "Mexico" ? 0.4 : -0.5)) : 0.0;
    if (key == "climate") return dir * std::clamp((c.decemberHighC - 10) / 8.0, -1.0, 1.0);
    if (key == "market") return dir * std::clamp((c.marketIndex - 3) / 2.0, -1.0, 1.0);
    // #45 A8: five levels (none +1, low +0.5, medium 0, high -0.5, very high -1)
    if (key == "taxes") return c.tax == "none" ? 1.0 : c.tax == "low" ? 0.5 : c.tax == "high" ? -0.5 : c.tax == "very_high" ? -1.0 : 0.0;
    if (key == "scheme_fit") return std::clamp((scheme_fit(w, team, p) - p.overall) / 4.0, -1.0, 1.0); // MG27: MG24 schemes
    if (key == "coaching_style") { // #95 T5: against the head coach's coaching style (dir 1 = wants a Player's coach)
        const int style = coach_tendency(w, team_coach(w, team, "Head coach"), "coaching_style");
        return std::clamp(dir * (10.0 - style) / 9.0, -1.0, 1.0);
    }
    if (key == "friends") { // #5 A6: friends on that roster (a Hostile teammate there counts against)
        double v = std::min(1.0, friends_on_team(w, p.id, team) / 2.0);
        for (const auto& n : notable_ties(w, p.id))
            if (n.score <= -50)
                if (const Player* o = w.player(n.other); o && o->teamId == team) v -= 1.0;
        return std::clamp(v, -1.0, 1.0);
    }
    return 0.0;
}

} // namespace

double preference_fit(const World& w, const std::string& team, const Player& p, const std::string& key, int dir) { return fit(w, team, p, key, dir); }
int preference_importance(const Player& p, const std::string& key, int* direction) { return pref_importance(p, key, direction); }

// ------------------------------------------------------------------ asks
double veteran_anchor_share(const World& w, const Player& p)
{
    const Json& A = w.faData.at("veteranAnchor");
    double s = A.value("base", 0.5);
    for (const char* k : {"ambition", "ego", "coachability", "loyalty", "professionalism"}) {
        const std::string trait_key = std::string(k) == "ambition" ? "financial_ambition" : k;
        s += A.value(k, 0.0) * (trait(w, p, trait_key.c_str()) - 10);
    }
    const auto f = w.files.find(p.id);
    if (f != w.files.end())
        s += std::min(A.value("honoursMax", 0.3), A.value("perProBowl", 0.04) * f->second.proBowls + A.value("perAllPro", 0.08) * f->second.allPros);
    return std::clamp(s, 0.0, 1.0);
}

double veteran_anchor_fade(const World& w)
{
    const Json& A = w.faData.at("veteranAnchor");
    const double hl = A.value("halfLifeWeeks", 8.5) * 7.0;
    const int open = w.year.start, cut = w.year.day_of("cutdown");
    const int zw = A.value("zeroAfterWeek", 4);
    const int end = static_cast<int>(w.year.weekGames.size()) >= zw ? w.year.weekGames[static_cast<std::size_t>(zw - 1)] + 1 : cut + 28;
    if (w.today < open) return 1.0;
    if (w.today < cut) return std::pow(0.5, (w.today - open) / hl);
    const double atCut = std::pow(0.5, (cut - open) / hl);
    return atCut * std::max(0.0, 1.0 - static_cast<double>(w.today - cut) / std::max(1, end - cut));
}

Money veteran_anchor(const World& w, const Player& p)
{
    if (p.status != Status::FreeAgent) return 0;
    const auto f = w.files.find(p.id);
    if (f == w.files.end() || f->second.lastApy <= 0) return 0;
    const Money market = market_apy(w, p, cap_season(w));
    if (f->second.lastApy <= market) return 0;
    const double a = w.faData.at("veteranAnchor").value("maxShare", 0.2) * static_cast<double>(f->second.lastApy - market) * veteran_anchor_share(w, p) * veteran_anchor_fade(w);
    return static_cast<Money>(std::llround(a / 10000.0)) * 10000;
}

Ask player_ask(const World& w, const std::string& id, const std::string& team, const std::vector<std::string>& promises)
{
    Ask a;
    const Player* p = w.player(id);
    if (!p) { a.willing = false; a.why = "unknown player"; return a; }
    const int s = cap_season(w);
    const int askSeason = s + (w.today >= w.year.day_of("season_end") ? 1 : 0);
    Money market = market_apy(w, *p, askSeason);
    // #45 A3: he prices the seasons he asks for at what he believes he'll be then (futureWeight of it; the rest today)
    {
        const Json& B = w.structureData.at("belief");
        const int yrs = std::max(1, market_terms(w, *p, market).years);
        double future = 0;
        for (int y = 0; y < yrs; ++y) future += static_cast<double>(market_apy_at(w, *p, askSeason + y, self_belief(w, *p, y + 1)));
        future /= yrs;
        const bool leverage = static_cast<double>(market) >= B.value("minMarketShare", 2.0) * static_cast<double>(minimum_salary(w, w.files.count(id) ? w.files.at(id).credited : 0, askSeason));
        if (leverage && future > static_cast<double>(market)) {
            const Money was = market;
            market = static_cast<Money>(static_cast<double>(market) + B.value("futureWeight", 0.5) * (future - static_cast<double>(market)));
            a.reasons.push_back({"belief", static_cast<double>(market - was) / std::max(1.0, static_cast<double>(was))});
        }
    }
    double mult = 1.0;
    const Json& eff = neg(w).at("preferenceEffects");
    for (auto it = eff.begin(); it != eff.end(); ++it) {
        int dir = 1;
        const int imp = pref_importance(*p, it.key(), &dir);
        const double e = it.value().at("effect");
        double share;
        if (it.key() == "money") share = (imp - 10) / 10.0 * e; // top dollar asks more from everyone
        else share = -(imp / 20.0) * e * fit(w, team, *p, it.key(), dir);
        if (std::fabs(share) > 0.004) a.reasons.push_back({it.key(), share});
        mult += share;
    }
    // reputation and the GM's skill
    const double rep = rep_effect(w, team, "ask");
    if (rep != 0) { a.reasons.push_back({"reputation", rep}); mult += rep; }
    for (const auto& st : w.st.staff)
        if (st.teamId == team && st.role == "General manager") {
            const double g = -neg(w).at("gmSkill").get<double>() * (st.ratings[static_cast<std::size_t>(w.sd.rating("negotiation"))] - 10) / 10.0;
            a.reasons.push_back({"gm", g});
            mult += g;
        }
    // promises are worth what the team's word is worth
    const Json& pv = neg(w).at("promises");
    (void)pv;
    for (const auto& pr : promises)
        if (pv.at("base").contains(pr)) {
            PromiseSpec ps;
            ps.commitment = pr;
            const double v = -promise_value(w, team, id, ps); // #7: base x credibility x his belief (falls as you promise more)
            a.reasons.push_back({"promise:" + pr, v});
            mult += v;
        }
    a.apy = std::max(minimum_salary(w, w.files.count(id) ? w.files.at(id).credited : 0, s), static_cast<Money>(std::llround(static_cast<double>(market) * std::max(0.6, mult) / 10000.0)) * 10000);
    // #45 A11: a better player's ask starts from the contracts of the players he compares himself with
    {
        const Standing st = standing(w, *p, askSeason);
        if (st.anchorApy > 0) {
            a.band = st.band;
            a.guaranteed = st.anchorGuar;
            a.comparables = st.comparables;
            const Money anchor = static_cast<Money>(static_cast<double>(st.anchorApy) * w.structureData.at("anchor").value("anchorWeight", 1.0));
            if (anchor > a.apy) {
                a.reasons.push_back({"comparables", static_cast<double>(anchor - a.apy) / std::max(1.0, static_cast<double>(a.apy))});
                a.apy = anchor / 10000 * 10000;
            }
        }
    }
    // his mood with his own team (MG27): unhappy players ask more; a checked-out one won't extend
    if (p->teamId == team && !team.empty()) {
        const std::string lvl = morale_level(w, id).at("id").get<std::string>();
        if (lvl == "unhappy" || lvl == "checked_out") {
            const double up = w.moodData.at("effects").value("unhappyAsk", 0.1);
            a.apy = static_cast<Money>(static_cast<double>(a.apy) * (1.0 + up));
            a.reasons.push_back({"mood", up});
        }
        if (lvl == "checked_out") { a.willing = false; a.why = "unhappy here: wants out"; }
    }
    // a veteran anchors on his previous contract, fading as he sits unsigned (MG24M)
    if (const Money anchor = veteran_anchor(w, *p); anchor > 0) {
        a.apy += anchor;
        a.reasons.push_back({"anchor", static_cast<double>(anchor) / std::max(1.0, static_cast<double>(market))});
    }
    // AV4 (#9 section 7): a free agent's ask follows his market (the pre-pass's M) and moves day by day
    if (p->status == Status::FreeAgent) {
        const double f = fa_ask_factor(w, *p);
        if (std::abs(f - 1.0) > 1e-9) {
            a.reasons.push_back({"market", f - 1.0});
            a.apy = std::max(minimum_salary(w, w.files.count(id) ? w.files.at(id).credited : 0, s), static_cast<Money>(std::llround(static_cast<double>(a.apy) * f / 10000.0)) * 10000);
        }
    }
    // length: security wants a year more, "prove it" a short deal
    ContractTerms t = market_terms(w, *p, a.apy);
    int dir = 1;
    const int lenImp = pref_importance(*p, "contract_length", &dir);
    a.years = t.years;
    if (lenImp >= 12) a.years = dir > 0 ? t.years + neg(w).at("lengthPreferenceYears").get<int>() : std::min(2, t.years);
    // #17: before a known TV jump a money-minded player wants a shorter deal (back on the market after it); before a
    // flat year a security-minded one wants a longer one
    if (w.capEco.ready) {
        const Json& P = w.businessData.at("capEconomy").at("planning");
        const int amb = trait(w, *p, "financial_ambition");
        const auto dec = w.capEco.seasons.find(s + 1);
        const bool flatAhead = dec != w.capEco.seasons.end() && !dec->second.announced && dec->second.lo > 0 &&
                               (static_cast<double>(dec->second.lo + dec->second.hi) / 2.0) / static_cast<double>(std::max<Money>(1, league_cap(w, s))) - 1.0 < P.value("flatBelow", 0.025);
        if ((tv_jump_in(w, s + 1) || tv_jump_in(w, s + 2)) && amb >= P.value("ambitionFrom", 12) && a.years > 1) {
            a.years = std::max(1, a.years - P.value("lengthShorterBeforeJump", 1));
            a.reasons.push_back({"tv_jump_ahead", 0.0});
        } else if (flatAhead && amb <= P.value("securityTo", 9)) {
            a.years += P.value("lengthLongerBeforeFlat", 1);
            a.reasons.push_back({"flat_year_ahead", 0.0});
        }
    }
    // #45 A3: a young player who believes he's much better than today: ego asks for a short "prove it" deal (the higher
    // price is already in his ask)
    {
        const Json& B = w.structureData.at("belief");
        if (p->age <= B.value("youngUntil", 26) && self_belief(w, *p, 3) - p->overall >= B.value("gapFrom", 4.0) && trait(w, *p, "ego") >= 13 && a.years > B.value("proveItYears", 2)) {
            a.years = B.value("proveItYears", 2);
            a.reasons.push_back({"prove_it", 0.0});
        }
    }
    // #45 A11: his guarantee ask, bounded by the share of the deal his position's value supports
    if (a.guaranteed > 0) {
        const Json& G = w.structureData.at("guaranteeAskShare");
        const std::string k = position_key(*p);
        bool premium = false;
        for (const auto& x : w.structureData.at("guaranteeByValue").at("premiumKeys")) premium = premium || x.get<std::string>() == k;
        const double share = k == "QB" ? G.value("QB", 0.85) : premium ? G.value("premium", 0.7) : G.value("other", 0.55);
        a.guaranteed = std::min(a.guaranteed, static_cast<Money>(share * static_cast<double>(a.apy) * a.years));
    }
    // #40 taking less: an Extension tears up the years he has left from next season, so he won't take less for them
    // than he expects to keep of them; the years it adds stay at his ask
    if (auto ck = w.contracts.find(id); ck != w.contracts.end() && ck->second.teamId == team && !team.empty()) {
        const KeepView k = expected_keep(w, id, s + 1);
        if (k.years > 0) {
            const int yrs = std::max(a.years, k.years + 1);
            const Money floor = (k.keep + a.apy * (yrs - k.years)) / yrs / 10000 * 10000;
            if (floor > a.apy) {
                a.reasons.push_back({"current_deal", static_cast<double>(floor - a.apy) / std::max(1.0, static_cast<double>(a.apy))});
                a.apy = floor;
            }
        }
    }
    // will he talk at all?
    if (const int until = agent_notice_until(w, id); until >= 0) { // #65 A2: changing agents, he can't sign during the notice
        a.willing = false;
        a.why = "changing agents: he can't sign until " + date_label(until);
    }
    auto c = w.contracts.find(id);
    if (c != w.contracts.end() && c->second.teamId == team) {
        const Contract& k = c->second;
        // #40 A2: "I just signed" is the player's choice, not a rule: most refuse within contractCooldownWeeks of signing,
        // a money-driven player (financial ambition from justSigned.ambitionFrom) is happy to talk
        if (neg(w).value("coolingOff", true) && k.kind != "franchise" && k.kind != "transition" && k.kind != "rookie" &&
            w.today - k.signedDay < 7 * w.rules.leagueAndCap.contractCooldownWeeks &&
            trait(w, *p, "financial_ambition") < neg(w).at("justSigned").value("ambitionFrom", 15)) {
            a.willing = false;
            a.why = "I just signed (on " + date_label(k.signedDay) + ")";
        }
        // #40 A2 the real renegotiation rule: a raise only 12 months after the last one (a deal's first renegotiation any time)
        if (const std::string lock = raise_lock(w, k); !lock.empty()) {
            a.willing = false;
            a.why = lock;
        }
        if ((k.kind == "franchise" || k.kind == "transition") && w.today > w.year.day_of("tag_deadline") && w.part() != "postseason" && w.today < w.year.day_of("season_end")) {
            a.willing = false;
            a.why = "tagged players can't sign long-term after the July deadline until the season ends";
        }
        if (const std::string lock = rookie_deal_lock(w, k); !lock.empty()) { // #40 A2: after his 3rd season's last regular-season game
            a.willing = false;
            a.why = lock;
        }
        // tests the market: big money / winning priorities and a final year, seeded per player and season
        const Json& tm = neg(w).at("testsMarket");
        if (a.willing && k.last_real_season() == s && (pref_importance(*p, "money") >= tm.at("minImportance").get<int>() ||
                                                       (pref_importance(*p, "winning") >= tm.at("minImportance").get<int>() && fit(w, team, *p, "winning", 1) < 0))) {
            const double u = static_cast<double>(Rng::hash("tests/" + id + "/" + std::to_string(s)) % 1000) / 1000.0;
            if (u < tm.at("chance").get<double>()) {
                a.willing = false;
                a.why = "wants to test free agency";
            }
        }
    }
    return a;
}

std::map<std::string, int> believed_preferences(const World& w, const std::string& team, const std::string& id)
{
    std::map<std::string, int> out;
    const Player* p = w.player(id);
    if (!p) return out;
    const double know = p->teamId == team ? std::min(1.0, 0.4 + 0.25 * p->yearsWithTeam) : 0.2;
    for (const auto& pr : p->preferences) {
        const std::uint64_t h = Rng::hash(team + "/pref/" + id + "/" + pr.key);
        const double z = (static_cast<double>(h % 1000) / 1000.0 - 0.5) * 2.0;
        out[pr.key] = std::clamp(static_cast<int>(std::lround(pr.importance + z * 8.0 * (1.0 - know))), 1, 20);
    }
    return out;
}

double offer_value_factor(const World& w, const std::string& team, const Player& p, const Offer& o)
{
    const bool plainRole = o.role.empty();
    double roleFactor = agency_offer_factor(w, team, p.id); // #65 A5: a package standing with this team (1 when none)
    if (!plainRole) roleFactor *= 1.0 / role_ask_factor(w, p, team, o.role, nullptr); // #45 A6: a role below his expectation costs
    if ((o.shape.empty() || o.shape == "even") && o.voidYears == 0 && o.escalator <= 0) return roleFactor;
    const int first = cap_season(w) + (w.today >= w.year.day_of("season_end") ? 1 : 0);
    const double even = value_to_player(w, p, team, shape_terms(w, p, o.apy, o.years, "even", 0), first);
    Contract mine = build_contract(w, p, team, "veteran", first, shape_terms(w, p, o.apy, o.years, o.shape, o.voidYears));
    add_terms(w, p, mine, o.escalator, "");
    const double v = value_to_player(w, p, mine, part_weights(w, p, team, o.years));
    return even > 0 ? v / even * roleFactor : roleFactor;
}

bool guarantee_lowball(const World& w, const std::string& team, const Player& p, const Offer& o, const Ask& a)
{
    if (a.guaranteed <= 0) return false;
    const int first = cap_season(w) + (w.today >= w.year.day_of("season_end") ? 1 : 0);
    const Contract c = build_contract(w, p, team, "veteran", first, shape_terms(w, p, o.apy, o.years, o.shape, o.voidYears));
    return static_cast<double>(guaranteed_at_signing(c)) < w.structureData.at("anchor").value("lowballGuarantee", 0.7) * static_cast<double>(a.guaranteed);
}

// ------------------------------------------------------------------ #40 pay cuts and taking less
namespace {
const Json& PayCutData(const World& w) { return neg(w).at("payCut"); }
// a deal's real years from `from`: not void, not an undecided option
bool real_year(const ContractYear& y, int from) { return y.season >= from && !y.isVoid && !y.option; }
Money year_pay(const ContractYear& y) { return y.base + y.rosterBonus + y.workoutBonus; }
// his pay over the real years from this season after a Rework pay cut of `cut` a year (as rework_contract applies it)
Money pay_after_cut(const World& w, const Contract& c, const std::string& id, Money cut)
{
    const int s = cap_season(w);
    const int cred = w.files.count(id) ? w.files.at(id).credited : 0;
    Money sum = 0;
    for (const auto& y : c.years) {
        if (!real_year(y, s)) continue;
        const Money base = std::max({y.base - cut, minimum_salary(w, cred + (y.season - s), y.season), y.guaranteed});
        sum += base + y.rosterBonus + y.workoutBonus;
    }
    return sum;
}
} // namespace

double stay_chance(const World& w, const Player& p, double overall)
{
    const Json& S = PayCutData(w).at("stay");
    double stay = S.value("starter", 0.95);
    if (!p.teamId.empty()) {
        int better = 0;
        for (const Player* q : w.on_team(p.teamId, Status::Roster))
            if (q->id != p.id && q->group == p.group && q->overall > overall) ++better;
        const int st = w.gen.starters.count(p.group) ? w.gen.starters.at(p.group) : 1;
        stay = better < st ? S.value("starter", 0.95) : better < 2 * st ? S.value("firstBackup", 0.8) : S.value("depth", 0.6);
    }
    // paid over his market: the cut saves the team money, so it's likelier
    if (auto c = w.contracts.find(p.id); c != w.contracts.end()) {
        const ContractYear* y = c->second.year(cap_season(w));
        Player q = p;
        q.overall = static_cast<int>(std::lround(overall));
        const Money market = market_apy(w, q, cap_season(w));
        if (y && year_pay(*y) > market && year_pay(*y) > 0) stay -= S.value("overpaidPer", 0.6) * (1.0 - static_cast<double>(market) / static_cast<double>(year_pay(*y)));
    }
    return std::clamp(stay, S.value("min", 0.05), S.value("max", 0.98));
}

KeepView expected_keep(const World& w, const std::string& id, int from, double overall)
{
    KeepView k;
    const Player* p = w.player(id);
    auto c = w.contracts.find(id);
    if (!p || c == w.contracts.end()) return k;
    const double ov = overall < 0 ? p->overall : overall;
    Player q = *p;
    q.overall = static_cast<int>(std::lround(ov));
    k.market = market_apy(w, q, cap_season(w));
    k.stay = stay_chance(w, *p, ov);
    const double fallback = PayCutData(w).value("cutFallback", 0.9) * static_cast<double>(k.market);
    double keep = 0;
    for (const auto& y : c->second.years) {
        if (!real_year(y, from)) continue;
        const Money pay = year_pay(y);
        const double rest = static_cast<double>(std::max<Money>(0, pay - y.guaranteed));
        keep += static_cast<double>(std::min(pay, y.guaranteed)) + k.stay * rest + (1.0 - k.stay) * std::min(rest, fallback);
        k.pay += pay;
        ++k.years;
    }
    k.keep = static_cast<Money>(std::llround(keep / 10000.0)) * 10000;
    return k;
}

Money acceptable_pay_cut(const World& w, const std::string& id, double overall)
{
    auto c = w.contracts.find(id);
    if (c == w.contracts.end()) return 0;
    const KeepView k = expected_keep(w, id, cap_season(w), overall);
    if (k.years == 0 || k.pay <= k.keep) return 0;
    Money lo = 0, hi = 0; // the largest cut (to $10K) whose pay stays at or above his keep
    for (const auto& y : c->second.years)
        if (real_year(y, cap_season(w))) hi = std::max(hi, y.base);
    if (pay_after_cut(w, c->second, id, hi) >= k.keep) return hi / 10000 * 10000;
    while (hi - lo > 10000) {
        const Money mid = (lo + hi) / 2;
        (pay_after_cut(w, c->second, id, mid) >= k.keep ? lo : hi) = mid;
    }
    return lo / 10000 * 10000;
}

void pay_cut_sting(World& w, const std::string& team, const std::string& id, Money newApy)
{
    const Player* p = w.player(id);
    if (auto c = w.contracts.find(id); c == w.contracts.end() || c->second.teamId != team) return;
    const KeepView k = expected_keep(w, id, cap_season(w));
    if (!p || k.years == 0 || newApy >= k.pay / k.years) return;
    if (const auto f = w.files.find(id); f != w.files.end()) // one sting a week: a talk's rounds are one request
        for (const auto& m : f->second.mood)
            if (m.kind == "asked_pay_cut" && w.today - m.day < 7) return;
    const Json& M = PayCutData(w).at("mood");
    const double market = static_cast<double>(std::max<Money>(1, k.market));
    const double unfair = std::clamp((market - static_cast<double>(newApy)) / (market * M.value("unfairAt", 0.25)), 0.0, 1.0);
    double scale = M.value("fairScale", 0.3) + (1.0 - M.value("fairScale", 0.3)) * unfair;
    scale *= std::max(0.2, 1.0 + M.value("perAmbition", 0.04) * (trait(w, *p, "financial_ambition") - 10));
    add_mood_reason(w, id, "asked_pay_cut", team + " asked him to take less", scale);
    agent_event(w, id, team, PayCutData(w).value("payCutAgent", std::string("pay_cut_asked")));
}

NegotiationResult evaluate_offer(const World& w, const std::string& team, const std::string& id, const Offer& o)
{
    NegotiationResult r;
    r.ask = player_ask(w, id, team, o.promises);
    if (!r.ask.willing) { r.message = r.ask.why; return r; }
    const Player* p = w.player(id);
    const Json& fx = neg(w).at("flexibility");
    const double flex = fx.at("base").get<double>() + fx.at("perLoyalty").get<double>() * trait(w, *p, "loyalty") +
                        fx.at("perAmbition").get<double>() * trait(w, *p, "financial_ambition");
    const bool lengthOk = std::abs(o.years - r.ask.years) <= 1;
    // #45 A6: a role far below what he expects can be a dealbreaker (personality, not a rule)
    bool dealbreaker = false;
    if (!o.role.empty()) role_ask_factor(w, *p, team, o.role, &dealbreaker);
    if (dealbreaker) { r.message = "won't sign for a " + o.role + " role"; return r; }
    // #45 A2: judged by his value of the structure (apy x the structure's worth to him against the market's shape)
    const double eff = static_cast<double>(o.apy) * offer_value_factor(w, team, *p, o);
    const bool lowGuar = guarantee_lowball(w, team, *p, o, r.ask);
    r.accepted = lengthOk && !lowGuar && eff >= static_cast<double>(r.ask.apy) * (1.0 - std::max(0.0, flex));
    r.message = r.accepted ? "accepted" : (!lengthOk ? "wants about " + std::to_string(r.ask.years) + " years" : lowGuar ? "wants more guaranteed (about $" + std::to_string(r.ask.guaranteed / 100000 / 10.0).substr(0, 5) + "M)" : "asks $" + std::to_string(r.ask.apy / 10000 / 100.0).substr(0, 5) + "M a year");
    return r;
}

NegotiationResult negotiate_extension(World& w, const std::string& team, const std::string& id, const Offer& o)
{
    NegotiationResult r = evaluate_offer(w, team, id, o);
    const Player* p = w.player(id);
    if (r.ask.willing) pay_cut_sting(w, team, id, o.apy); // #40: an offer under his current pay stings (no-op otherwise)
    if (!r.accepted) {
        if (r.ask.willing && static_cast<double>(o.apy) < 0.85 * static_cast<double>(r.ask.apy)) rep_event(w, team, "hard_ball");
        w.log_tx(team, "negotiation", id, "no deal: " + r.message);
        return r;
    }
    const ContractTerms t = shape_terms(w, *p, o.apy, o.years, o.shape, o.voidYears); // #45 A1: the offer's shape
    const Money bonus = static_cast<Money>(static_cast<double>(o.apy * o.years) * t.bonusShare);
    const Money escalator = o.escalator;
    const std::string roleTerm = o.role;
    auto c = w.contracts.find(id);
    const bool early = c != w.contracts.end() && c->second.last_real_season() > cap_season(w);
    const std::string err = extend_contract(w, team, id, o.years, o.apy, bonus);
    if (!err.empty()) {
        r.accepted = false;
        r.message = err;
        return r;
    }
    if (escalator > 0 || !roleTerm.empty()) add_terms(w, *p, w.contracts.at(id), escalator, roleTerm); // #45 A4 / A6
    if (wants_no_trade(w, *p)) w.contracts.at(id).noTrade = true; // #40 A10: a star who asks gets a no-trade clause
    if (early) rep_event(w, team, "pays_own");
    for (const auto& pr : o.promises) make_promise(w, team, id, pr, cap_season(w) + 1);
    return r;
}

// ------------------------------------------------------------------ reputation
void rep_event(World& w, const std::string& team, const std::string& pattern, double amount)
{
    if (!w.teams.count(team)) return;
    w.teams[team].reputation.bySeason[w.year.season][pattern] += amount;
    seat_rep_event(w, team, pattern, amount); // #16: your personal patterns follow you to a new club
}

void update_reputation_tags(World& w)
{
    const Json& R = w.reputationData;
    const int n = R.at("seasons");
    for (auto& [team, t] : w.teams) {
        std::vector<std::string> tags;
        for (const auto& pat : R.at("patterns")) {
            const std::string id = pat.at("id");
            double sum = 0;
            for (int s = w.year.season - n + 1; s <= w.year.season; ++s)
                if (auto it = t.reputation.bySeason.find(s); it != t.reputation.bySeason.end() && it->second.count(id)) sum += it->second.at(id);
            if (sum >= pat.at("threshold").get<double>()) tags.push_back(id);
        }
        if (tags != t.reputation.tags) {
            for (const auto& tg : tags)
                if (std::find(t.reputation.tags.begin(), t.reputation.tags.end(), tg) == t.reputation.tags.end()) w.log_tx(team, "reputation", "", "now known as: " + tg);
        }
        t.reputation.tags = tags;
    }
}

double rep_effect(const World& w, const std::string& team, const std::string& what)
{
    auto it = w.teams.find(team);
    if (it == w.teams.end()) return 0;
    double e = 0;
    for (const auto& pat : w.reputationData.at("patterns"))
        if (std::find(it->second.reputation.tags.begin(), it->second.reputation.tags.end(), pat.at("id").get<std::string>()) != it->second.reputation.tags.end())
            e += pat.value(what, 0.0);
    return e;
}

int credibility(const World& w, const std::string& team)
{
    auto it = w.teams.find(team);
    return it == w.teams.end() ? 60 : it->second.reputation.credibility;
}

// ------------------------------------------------------------------ promises
std::string make_promise(World& w, const std::string& team, const std::string& id, const std::string& kind, int dueSeason)
{
    if (kind != "start" && kind != "no_trade" && kind != "extension") return "unknown promise " + kind; // (talks offer these three; promises.h has the rest)
    PromiseSpec s;
    s.commitment = kind;
    s.dueSeason = dueSeason;
    return make_promise(w, team, id, s);
}
// (resolve_promises: promises.cpp, #7)

// ------------------------------------------------------------------ holdouts
void holdouts_at_camp(World& w)
{
    const Json& H = w.negotiationData.at("holdout");
    const int s = cap_season(w);
    Rng r = w.rng("holdouts");
    for (auto& [id, c] : w.contracts) {
        Player* p = w.player(id);
        if (!p || p->status != Status::Roster || p->teamId != c.teamId || c.kind == "practice_squad") continue;
        if (seen_overall(w, c.teamId, *p) < H.at("minOverall").get<int>()) continue; // #40: the team's read of its own player
        int left = 0;
        for (const auto& y : c.years) left += y.season >= s && !y.isVoid && !y.option;
        if (left > H.at("maxYearsLeft").get<int>()) continue;
        const Money hit = std::max<Money>(1, cap_hit(w, c, s));
        if (static_cast<double>(market_apy(w, *p, s)) / static_cast<double>(hit) < H.at("marketRatio").get<double>()) continue;
        const std::string lvl = morale_level(w, id).at("id").get<std::string>(); // MG27: unhappy players hold out sooner
        if (lvl == "happy") continue; // #6 goodwill: a Happy player won't hold out
        const int drop = lvl == "unhappy" || lvl == "checked_out" ? w.moodData.at("effects").value("holdoutAmbitionDrop", 2) : 0;
        // #42 A5: a tough or hardline agent talks him into it more easily (the player still decides)
        if (trait(w, *p, "financial_ambition") < H.at("ambitionMin").get<int>() - drop - static_cast<int>(std::lround(agent_holdout_push(w, id)))) continue;
        if (w.file(id).accrued < H.value("minAccrued", 0)) continue; // MG24M
        const std::string team = c.teamId;
        // the team may simply pay him (AI; a user decides himself: the staff pop-up, Rob 2026-12-12)
        if (r.chance(H.at("teamExtendChance").get<double>()) && !staff_hold(w, team, "contracts")) {
            const Ask a = player_ask(w, id, team);
            if (a.willing && ai_extend(w, team, id, a.years, a.apy)) { rep_event(w, team, "pays_own"); continue; }
        }
        PlayerFile& f = w.file(id);
        f.holdoutUntil = std::min(w.year.day_of("cutdown") - 1, w.today + 7 + r.below(35));
        // #40 A9: rarely a holdout lasts past the cut-down into the season (a few weeks)
        if (r.chance(H.value("inSeasonChance", 0.04)))
            f.holdoutUntil = w.year.day_of("cutdown") + 7 * r.range(1, H.value("inSeasonMaxWeeks", 6));
        const bool stayAway = trait(w, *p, "financial_ambition") >= H.value("holdOutAmbition", 17) && trait(w, *p, "professionalism") <= H.value("holdOutMaxProfessionalism", 8);
        if (!stayAway) {
            f.holdIn = true;
            w.log_tx(team, "hold_in", id, "reports but won't practise until his deal is fixed");
        } else {
            place_on_reserve(w, team, id, Reserve::DidNotReport);
            w.log_tx(team, "holdout", id, "stays away from camp");
            add_rumour(w, team, id, "holdout", 0.7, p->name() + " may stay away from " + w.L.team(team).fullName + " until his deal is fixed"); // AV8
        }
    }
}

// #40 A9: the mandatory minicamp: players set to hold out skip it and are fined per day (the team keeps it).
void holdouts_minicamp(World& w)
{
    const Json& H = w.negotiationData.at("holdout");
    const int s = cap_season(w);
    for (auto& [id, c] : w.contracts) {
        Player* p = w.player(id);
        if (!p || p->status != Status::Roster || p->teamId != c.teamId || c.kind == "practice_squad" || c.kind == "rookie") continue;
        if (seen_overall(w, c.teamId, *p) < H.at("minOverall").get<int>()) continue;
        int left = 0;
        for (const auto& y : c.years) left += y.season >= s && !y.isVoid && !y.option;
        if (left > H.at("maxYearsLeft").get<int>()) continue;
        if (static_cast<double>(market_apy(w, *p, s)) / static_cast<double>(std::max<Money>(1, cap_hit(w, c, s))) < H.at("marketRatio").get<double>()) continue;
        if (trait(w, *p, "financial_ambition") < H.value("holdOutAmbition", 17) || trait(w, *p, "professionalism") > H.value("holdOutMaxProfessionalism", 8)) continue;
        Money fine = 0;
        for (Money m : w.figures.fineMinicamp) fine += m;
        if (fine <= 0) continue;
        w.teams[c.teamId].cap.cash[s] -= fine;
        w.log_tx(c.teamId, "minicamp_absence", id, "skipped mandatory minicamp: fined $" + std::to_string(fine / 1000) + "K");
    }
}

void holdouts_daily(World& w)
{
    for (auto& [id, f] : w.files) {
        if (f.holdoutUntil < 0) continue;
        Player* p = w.player(id);
        if (!p || p->teamId.empty()) { f.holdoutUntil = -1; f.holdIn = false; continue; }
        if (f.reserve == Reserve::DidNotReport) {
            // daily camp fine (the team keeps it)
            const bool rookie = w.contracts.count(id) && w.contracts.at(id).kind == "rookie";
            w.teams[p->teamId].cap.cash[cap_season(w)] -= rookie ? w.figures.fineCampRookie : w.figures.fineCampVet;
            // #40 A9: he forfeits a share of this season's prorated bonus for each day away (credited to the team's cap
            // next season, the pro rule)
            if (auto c = w.contracts.find(id); c != w.contracts.end())
                if (const ContractYear* y = c->second.year(cap_season(w)); y && y->proration > 0) {
                    const Json& H = w.negotiationData.at("holdout");
                    const Money part = static_cast<Money>(static_cast<double>(y->proration) * H.value("forfeitPerDay", 0.0025));
                    w.teams[p->teamId].cap.adjustments[cap_season(w) + 1] -= part;
                    f.forfeited += part;
                }
        }
        if (w.today >= f.holdoutUntil) {
            if (f.reserve == Reserve::DidNotReport) activate_from_reserve(w, p->teamId, id);
            w.log_tx(p->teamId, "holdout_over", id, f.holdIn ? "practises again" : "reports to the team");
            f.holdoutUntil = -1;
            f.holdIn = false;
            f.heldOut++;
        }
    }
}

// ------------------------------------------------------------------ AI re-signing
// #40 principle 2 (never the truth): the AI's contract gates read the team's own view of a player.
double seen_overall(const World& w, const std::string& team, const Player& p) { return believed(w, team, p).overall; }
double seen_upside(const World& w, const std::string& team, const Player& p)
{
    const Belief b = believed(w, team, p);
    return b.potential - b.overall;
}

bool premium_star(const World& w, const std::string& team, const Player& p)
{
    const Json& P = w.negotiationData.at("starRetention").at("premium");
    const std::string key = p.group == "OL" ? p.position : p.group;
    bool premium = false;
    for (const auto& g : P.at("positions")) premium = premium || g.get<std::string>() == key;
    if (!premium) return false;
    const Json& ages = P.at("maxAge");
    if (p.age > (ages.contains(key) ? ages.at(key).get<int>() : ages.at("other").get<int>())) return false;
    // his rank at the position, league-wide, by the team's own read (cached per day)
    static struct { int day = -1; std::uint64_t serial = 0; std::map<std::string, std::vector<double>> by; } c;
    if (c.day != w.today || c.serial != w.serial) { c.day = w.today; c.serial = w.serial; c.by.clear(); }
    auto it = c.by.find(team + "|" + key);
    if (it == c.by.end()) {
        std::vector<double> v;
        for (const auto& q : w.st.players)
            if (!q.teamId.empty() && (q.status == Status::Roster || q.status == Status::Reserve) && (q.group == "OL" ? q.position : q.group) == key)
                v.push_back(believed(w, team, q).overall);
        std::sort(v.rbegin(), v.rend());
        it = c.by.emplace(team + "|" + key, std::move(v)).first;
    }
    const auto& v = it->second;
    const std::size_t n = static_cast<std::size_t>(P.value("topN", 12));
    if (v.empty()) return false;
    return believed(w, team, p).overall >= v[std::min(v.size(), n) - 1];
}

void ai_resign(World& w)
{
    const int s = cap_season(w);
    for (const auto& t : w.L.teams) {
        Money committed = w.teams.at(t.id).cap.dead_in(s + 1);
        for (const auto& [id, c] : w.contracts)
            if (c.teamId == t.id) committed += cap_hit(w, c, s + 1);
        const Money cap = next_cap_budget(w, t.id); // the cap plus the carryover
        std::vector<Player*> exp;
        for (auto& [id, c] : w.contracts)
            if (c.teamId == t.id && c.last_real_season() == s && c.kind != "practice_squad") // tagged players too (their tag year ends)
                if (Player* p = w.player(id)) exp.push_back(p);
        std::stable_sort(exp.begin(), exp.end(), [&](const Player* a, const Player* b) { return w.value(*a, t.id) > w.value(*b, t.id); });
        const auto shares = snap_shares(w, t.id);
        const Philosophy& ph = w.teams.at(t.id).philosophy;
        for (Player* p : exp) {
            // #40 A2: the expiring-contracts stop decided him first (let walk, a tender or the tag end it here)
            if (const std::string d = expiring_decision(w, t.id, p->id); !d.empty() && d != "re-sign") continue;
            const bool premium = premium_star(w, t.id, *p);
            const bool contributor = premium || (shares.count(p->id) && shares.at(p->id) >= 0.3) || (p->age <= 25 && seen_upside(w, t.id, *p) >= 8);
            const int ageLimit = 31 + (10 - ph.get("ruthless")) / 4; // loyal GMs keep veterans longer
            if (!contributor || (!premium && p->age > ageLimit)) {
                if (p->overall >= 80) rep_event(w, t.id, "lets_stars_walk");
                continue;
            }
            const Ask a = player_ask(w, p->id, t.id);
            if (!a.willing) {
                w.log_tx(t.id, "negotiation", p->id, "won't re-sign: " + a.why);
                continue;
            }
            // the GM's limit: market value, a little more for loyal GMs
            const Json& SR = w.negotiationData.at("starRetention");
            const bool star = seen_overall(w, t.id, *p) >= SR.value("minOverall", 85) && p->age <= SR.value("maxAge", 31); // MG24P: keep the stars (its view, #40)
            const double mult = premium ? SR.at("premium").value("limitMultiplier", 1.4) : star ? SR.value("limitMultiplier", 1.25) : 1.05;
            double limit = static_cast<double>(market_apy(w, *p, s + 1)) * (mult + (10 - ph.get("ruthless")) * 0.01);
            // #45 A11: the team prices a star from the same comparables table, with its own read of his rank
            if (premium || star) limit = std::max(limit, static_cast<double>(standing(w, *p, s + 1, seen_overall(w, t.id, *p)).anchorApy));
            // a premium star may take the team to the cap's edge (the league-year cap check clears room after)
            const Money edge = premium ? cap : cap * 97 / 100;
            if (static_cast<double>(a.apy) > limit || committed + a.apy > edge) {
                if (p->overall >= 80) rep_event(w, t.id, "lets_stars_walk");
                continue;
            }
            if (staff_hold(w, t.id, "contracts")) { // the staff pop-up (Rob 2026-12-12): left alone, he isn't re-signed (free agency)
                char buf[200];
                std::snprintf(buf, sizeof buf, "re-sign %s %s: %d yr%s, about $%.1fM a year", p->position.c_str(), p->name().c_str(), a.years, a.years == 1 ? "" : "s",
                              static_cast<double>(a.apy) / 1e6);
                staff_ask(w, t.id, "contracts", buf, "extend|" + p->id + "|" + std::to_string(a.years) + "|" + std::to_string(static_cast<Money>(limit)));
                continue;
            }
            if (ai_extend(w, t.id, p->id, a.years, static_cast<Money>(limit))) committed += a.apy;
        }
    }
}

void ai_core_extensions(World& w)
{
    const int s = cap_season(w);
    // MG24M: young core starters on rookie deals, from the end of their third season
    {
        const Json& E = w.negotiationData.at("coreExtension");
        Rng r = w.rng("core-extensions");
        for (const auto& t : w.L.teams) {
            if (staff_hold(w, t.id, "contracts")) continue; // M3: yours
            const Philosophy& ph = w.teams.at(t.id).philosophy;
            double cm = 10;
            for (const auto& st : w.st.staff)
                if (st.teamId == t.id && st.role == "General manager") cm = st.ratings[static_cast<std::size_t>(w.sd.rating("cap_management"))];
            double chance = E.value("chance", 0.7) * (1.0 - E.value("ruthlessPerPoint", 0.04) * (ph.get("ruthless") - 10)) * (1.0 + E.value("capPlanningPerPoint", 0.02) * (cm - 10));
            // #17: a big year or a TV jump ahead: extend the core before the cap (and his share-of-cap ask) rises
            if (cap_outlook(w, t.id, s + 1) == "big" || tv_jump_in(w, s + 2)) chance = std::min(1.0, chance * w.businessData.at("capEconomy").at("planning").value("bigCoreChance", 1.5));
            std::vector<std::string> ids;
            for (const auto& [id, c] : w.contracts)
                if (c.teamId == t.id && c.kind == "rookie") ids.push_back(id);
            for (const auto& id : ids) {
                Player* p = w.player(id);
                if (!p || p->teamId != t.id || p->status != Status::Roster) continue;
                // the end of his third season on the rookie deal (the rules' first chance)
                if (!rookie_deal_lock(w, w.contracts.at(id)).empty() || seen_overall(w, t.id, *p) < E.value("minOverall", 78) || p->age > E.value("maxAge", 27)) continue;
                if (!r.chance(chance)) continue;
                const Ask a = player_ask(w, id, t.id);
                if (!a.willing || cap_room(w, t.id, s) < a.apy / 3) continue;
                if (ai_extend(w, t.id, id, a.years, a.apy)) {
                    w.log_tx(t.id, "core_extension", id, "extended early (season " + std::to_string(s - w.contracts.at(id).signedSeason + 1) + " of his rookie deal)");
                    if (tv_jump_in(w, s + 1)) seat_count(w, "cap:coreExtBefore"); // the soak: extensions before / after a TV jump
                    else if (tv_jump_in(w, s - 1) || (w.capEco.seasons.count(s - 1) && !w.capEco.seasons.at(s - 1).tvCategory.empty())) seat_count(w, "cap:coreExtAfter");
                }
            }
        }
    }
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "contracts")) continue; // M3: yours
        const Philosophy& ph = w.teams.at(t.id).philosophy;
        // next season's commitments: an extension must fit under next year's cap (MG24P)
        Money committed = w.teams.at(t.id).cap.dead_in(s + 1);
        for (const auto& [cid, cc] : w.contracts)
            if (cc.teamId == t.id) committed += cap_hit(w, cc, s + 1);
        const Money nextCap = next_cap_budget(w, t.id); // the cap plus the carryover
        std::vector<std::string> ids;
        for (const auto& [id, c] : w.contracts)
            if (c.teamId == t.id) ids.push_back(id);
        for (const auto& id : ids) {
            auto cit = w.contracts.find(id);
            if (cit == w.contracts.end()) continue;
            const Contract& c = cit->second;
            if (c.kind == "practice_squad" || c.kind == "franchise" || c.kind == "transition" || c.kind == "rookie") continue;
            Player* p = w.player(id);
            if (!p) continue;
            const Json& SR = w.negotiationData.at("starRetention");
            // MG24P; tuning (Rob, 2026-11-21): premium stars count as stars
            const bool star = (seen_overall(w, t.id, *p) >= SR.value("minOverall", 85) && p->age <= SR.value("maxAge", 31)) || premium_star(w, t.id, *p);
            // stars a year early (two seasons left: before the final-year market test), others in their final year
            if (!(c.last_real_season() == s || (star && c.last_real_season() == s + SR.value("yearsEarly", 1)))) continue;
            if (!star && (p->age > 27 || seen_overall(w, t.id, *p) < 78)) continue;
            if (!star && ph.get("ruthless") > 15) continue; // ruthless GMs let the market set the price
            const Ask a = player_ask(w, id, t.id);
            if (!a.willing || cap_room(w, t.id, s) < a.apy / 3) continue;
            const Money nextNow = cap_hit(w, c, s + 1);
            if (committed - nextNow + a.apy > nextCap * 95 / 100) continue;
            if (ai_extend(w, t.id, id, a.years, a.apy)) committed += a.apy - nextNow;
        }
    }
}

// Tuning (Rob, 2026-11-21): on the July tag deadline, AI teams try to turn their tagged stars into long deals (the
// real league does for most tags); a tag not turned into a deal plays out its year and may be tagged again.
void ai_tag_extensions(World& w)
{
    const int s = cap_season(w);
    const Json& P = w.negotiationData.at("starRetention").at("premium");
    Rng r = w.rng("tag-extensions");
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "contracts")) continue; // M3: yours
        Money committed = w.teams.at(t.id).cap.dead_in(s + 1);
        for (const auto& [cid, cc] : w.contracts)
            if (cc.teamId == t.id) committed += cap_hit(w, cc, s + 1);
        const Money nextCap = next_cap_budget(w, t.id);
        std::vector<std::string> ids;
        for (const auto& [id, c] : w.contracts)
            if (c.teamId == t.id && (c.kind == "franchise" || c.kind == "transition") && c.last_real_season() == s) ids.push_back(id);
        for (const auto& id : ids) {
            const Player* p = w.player(id);
            if (!p || !r.chance(P.value("tagDealChance", 0.8))) continue;
            const Ask a = player_ask(w, id, t.id);
            if (!a.willing || committed + a.apy > nextCap) continue;
            const double limit = static_cast<double>(market_apy(w, *p, s + 1)) * (premium_star(w, t.id, *p) ? P.value("limitMultiplier", 1.4) : 1.25);
            if (static_cast<double>(a.apy) > limit) continue;
            if (ai_extend(w, t.id, id, a.years, static_cast<Money>(limit))) {
                committed += a.apy;
                w.log_tx(t.id, "tag_extension", id, "the tag turned into a long deal before the July deadline");
            }
        }
    }
}

// Cap-use fix (Rob, 2026-11-20): a team with a lot of room, or behind the cash floor's pace, extends its young
// players and its own expiring-soon contributors early and front-loads the new money into this season (real teams
// spend big room this way instead of letting it roll over and pile up). Runs at camp after the core extensions.
int ai_room_extensions(World& w)
{
    const Json& E = w.negotiationData.at("roomExtension");
    const int s = cap_season(w);
    const Money cap = league_cap(w, s);
    int done = 0;
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "contracts")) continue; // M3: yours
        const Money nextCap = next_cap_budget(w, t.id);
        const Money room = cap_room(w, t.id, s);
        const double share = static_cast<double>(room) / static_cast<double>(std::max<Money>(1, cap));
        const bool behind = cash_floor_pace(w, t.id) < E.value("behindPace", 0.97);
        if (share < E.value("roomFrom", 0.12) && !behind) continue;
        Money budget = room - static_cast<Money>(E.value("keepShare", 0.05) * static_cast<double>(cap));
        if (budget <= 0) continue;
        Money committed = w.teams.at(t.id).cap.dead_in(s + 1);
        for (const auto& [cid, cc] : w.contracts)
            if (cc.teamId == t.id) committed += cap_hit(w, cc, s + 1);
        std::vector<std::pair<double, std::string>> cands;
        for (const auto& [id, c] : w.contracts) {
            if (c.teamId != t.id || c.kind == "practice_squad" || c.kind == "franchise" || c.kind == "transition") continue;
            const Player* p = w.player(id);
            if (!p || p->status != Status::Roster || seen_overall(w, t.id, *p) < E.value("minOverall", 70) || p->age > E.value("maxAge", 28)) continue;
            const bool rookieReady = c.kind == "rookie" && rookie_deal_lock(w, c).empty(); // #40 A2
            const bool soon = c.kind != "rookie" && c.last_real_season() <= s + E.value("yearsLeftMax", 2) && c.last_real_season() > s;
            if (!rookieReady && !soon) continue;
            cands.push_back({-w.value(*p, t.id), id});
        }
        std::sort(cands.begin(), cands.end());
        int n = 0;
        for (const auto& [v, id] : cands) {
            if (n >= E.value("maxPerTeam", 4) || budget < 1000000) break;
            const Player* p = w.player(id);
            const Ask a = player_ask(w, id, t.id);
            if (!a.willing || static_cast<double>(a.apy) > E.value("priceLimit", 1.15) * static_cast<double>(market_apy(w, *p, s + 1))) continue;
            const Money nextNow = cap_hit(w, w.contracts.at(id), s + 1);
            if (static_cast<double>(committed - nextNow + a.apy) > E.value("nextCapShare", 0.95) * static_cast<double>(nextCap)) continue;
            if (!ai_extend(w, t.id, id, a.years, a.apy)) continue;
            budget -= front_load_contract(w, id, budget);
            committed += cap_hit(w, w.contracts.at(id), s + 1) - nextNow;
            ++n;
            ++done;
            w.log_tx(t.id, "room_extension", id, behind ? "extended early: behind the cash floor's pace" : "extended early: room to spend");
        }
    }
    return done;
}


// ------------------------------------------------------------------ AV5 talks (#9 section 8)
namespace {

const Json& TK(const World& w) { return w.negotiationData.at("talks"); }

int gm_rating(const World& w, const std::string& team, const char* key)
{
    for (const auto& st : w.st.staff)
        if (st.teamId == team && st.role == "General manager") return st.ratings[static_cast<std::size_t>(w.sd.rating(key))];
    return 10;
}

double unit_hash(const std::string& k) { return static_cast<double>(Rng::hash(k) % 100000) / 100000.0; }

double player_flex(const World& w, const Player& p)
{
    const Json& fx = neg(w).at("flexibility");
    return std::max(0.0, fx.at("base").get<double>() + fx.at("perLoyalty").get<double>() * trait(w, p, "loyalty") + fx.at("perAmbition").get<double>() * trait(w, p, "financial_ambition"));
}

int now_hours(const World& w) { return w.today * 24 + w.hour; }

// When a walk-away's cooling-off ends, in hours (#9 section 8): opening day 6 hours (#42 fix, Rob 2026-11-21: was a
// day); the others in whole days, from the start of that day (the negotiating window: the rest of it; free-agency
// daily rounds 2 days; extension talks 4 weeks or the season's end)
int cooling_end_hours(const World& w)
{
    const Json& C = TK(w).at("coolingDays");
    const int faDay = w.today - w.year.start;
    if (faDay == 0) return now_hours(w) + TK(w).value("openingDayHours", 6);
    int days = 0;
    if (w.today < w.year.start && w.today >= w.year.start - 2) days = std::max(1, w.year.start - w.today);
    else if (faDay > 0 && faDay <= w.faData.value("activeDays", 40)) days = C.value("freeAgency", 2);
    else {
        const int season_end = w.year.day_of("season_end");
        days = std::max(1, std::min(C.value("extension", 28), w.today < season_end ? season_end - w.today : C.value("extension", 28)));
    }
    return (w.today + days) * 24;
}

void start_cooling(const World& w, TalkState& st)
{
    st.walked = true;
    st.coolUntilHour = cooling_end_hours(w);
    st.coolUntil = st.coolUntilHour / 24;
}

} // namespace

Money opening_ask(const World& w, const std::string& team, const std::string& id)
{
    const Ask real = player_ask(w, id, team);
    const Player* p = w.player(id);
    if (!p || real.apy <= 0) return real.apy;
    const Json& I = TK(w).at("inflation").at(agent_style(w, id));
    // #42 A1: his own point inside his style's band (a person, not a dice roll); a little variation by talk
    const Agent* ag = agent_for(w, id);
    const double u = ag ? std::clamp(ag->bandPoint + (unit_hash("open/" + id + "/" + team + "/" + std::to_string(w.year.season)) - 0.5) * 0.2, 0.0, 1.0)
                        : unit_hash("open/" + id + "/" + team + "/" + std::to_string(w.year.season));
    double up = I[0].get<double>() + u * (I[1].get<double>() - I[0].get<double>());
    // leverage: a contract year, a star, a hot market
    const Json& L = TK(w).at("leverage");
    if (auto c = w.contracts.find(id); c != w.contracts.end() && c->second.last_real_season() == cap_season(w)) up += L.value("contractYear", 0.03);
    if (p->overall >= L.value("starFrom", 85)) up += L.value("star", 0.03);
    if (p->status == Status::FreeAgent) up += std::max(0.0, fa_market_factor(w, *p) - 1.0);
    // #42 A3: the relationship and the player's feeling for the team; A1: how well his agent prices him
    const double f = (1.0 + up) * agent_opening_factor(w, id, team) * agent_price_read(w, id);
    return static_cast<Money>(std::llround(static_cast<double>(real.apy) * f / 10000.0)) * 10000;
}

ValuationBand our_valuation(const World& w, const std::string& team, const Player& p)
{
    // #9 section 8: your staff's read of his price, as wide as your scouting
    const Belief b = believed(w, team, p);
    ValuationBand v;
    Player x = p;
    const int s = cap_season(w) + (w.today >= w.year.day_of("season_end") ? 1 : 0);
    const double sd = std::max(0.5, b.overallSd);
    x.overall = static_cast<int>(std::lround(b.overall - 0.674 * sd));
    v.lo = market_apy(w, x, s);
    x.overall = static_cast<int>(std::lround(b.overall));
    v.mid = market_apy(w, x, s);
    x.overall = static_cast<int>(std::lround(b.overall + 0.674 * sd));
    v.hi = market_apy(w, x, s);
    return v;
}

TalkState& talk_state(World& w, const std::string& team, const std::string& id)
{
    TalkState& st = w.talks[team + "|" + id];
    if (st.season != w.year.season) {
        st = TalkState{};
        st.season = w.year.season;
        const Json& R = TK(w).at("rounds");
        const int rel = agent_relationship(w, id, team);
        st.base = R.value(agent_style(w, id), 3) + (rel >= 1 ? 1 : rel <= -1 ? -1 : 0) + (gm_rating(w, team, "negotiation") >= TK(w).value("extraRoundFrom", 16) ? 1 : 0);
        st.base += agent_patience_rounds(w, id); // #42 A3: his resilience
        st.base = std::max(1, st.base);
        st.opening = opening_ask(w, team, id);
        st.askNow = st.opening;
        // #42 soak: the opening inflation by style (his opening over the player's own price)
        if (const Ask real = player_ask(w, id, team); real.apy > 0) {
            w.agentInflation[agent_style(w, id)].push_back(static_cast<double>(st.opening) / static_cast<double>(real.apy) - 1.0);
            agency_note_opening(w, id, static_cast<double>(st.opening) / static_cast<double>(real.apy) - 1.0); // #65 soak: statement deals
        }
    }
    return st;
}

TalkResult submit_offer(World& w, const std::string& team, const std::string& id, const Offer& o)
{
    TalkResult r;
    const Player* p = w.player(id);
    if (!p) { r.kind = "none"; r.message = "unknown player"; return r; }
    TalkState& st = talk_state(w, team, id);
    if (now_hours(w) < st.coolUntilHour) {
        r.kind = "cooling";
        r.coolUntil = st.coolUntil;
        r.coolUntilHour = st.coolUntilHour;
        r.message = st.coolUntil == w.today ? "He won't take your call until " + std::to_string(st.coolUntilHour % 24) + ":00"
                                            : "He won't take your call until " + date_label(st.coolUntil);
        return r;
    }
    if (st.walked) { // back after a cooling-off: base - 1 rounds, your best earlier offer as the floor
        st.walked = false;
        st.roundsUsed = 0;
        st.bonus = 0;
        st.base = std::max(1, st.base - 1);
        ++st.returns;
    }
    const Ask real = player_ask(w, id, team, o.promises);
    if (!real.willing) { r.kind = "unwilling"; r.message = real.why; return r; }
    pay_cut_sting(w, team, id, o.apy); // #40: an offer under his current pay stings (no-op otherwise)
    if (st.askNow < real.apy) st.askNow = real.apy; // a rival offer or a priority shift moved him up
    const Json& G = TK(w).at("gaps");
    const bool lengthOk = std::abs(o.years - real.years) <= 1;
    const double floor = static_cast<double>(real.apy) * (1.0 - player_flex(w, *p));
    // #45 A2: the offer counts at his value of its structure; A11: well under his standing's guarantee is a lowball
    const Money effApy = static_cast<Money>(static_cast<double>(o.apy) * offer_value_factor(w, team, *p, o));
    const bool lowGuar = guarantee_lowball(w, team, *p, o, real);
    // meeting his current terms signs; so does anything at or above his hidden floor
    if (lengthOk && !lowGuar && (effApy >= st.askNow || static_cast<double>(effApy) >= floor)) {
        r.accepted = true;
        r.kind = "accept";
        r.askNow = st.askNow;
        r.roundsLeft = st.base + st.bonus - st.roundsUsed;
        st.best = std::max(st.best, o.apy);
        agent_event(w, id, team, st.lowballs == 0 ? "deal_done" : "fair_offer"); // #42 A2: a deal without drama builds goodwill
        return r;
    }
    const double gap = 1.0 - static_cast<double>(effApy) / static_cast<double>(std::max<Money>(1, st.askNow));
    const bool repeat = std::find(st.sent.begin(), st.sent.end(), o.apy) != st.sent.end();
    const bool below = st.best > 0 && o.apy < st.best;
    std::string kind;
    int used = 0;
    if (!lengthOk && gap <= G.value("close", 0.05)) { kind = "counter"; used = 1; }
    else if (repeat || below || (lowGuar && gap <= G.value("counter", 0.20))) { kind = "lowball"; used = 2; } // #45 A11: right money, too little guaranteed
    else if (gap <= G.value("close", 0.05)) {
        // #42 fix (09 5a, Rob 2026-11-21): a close offer earns an extra round (once per talk), later ones use one
        kind = "close";
        if (!st.closeUsed) agent_event(w, id, team, "fair_offer"); // #42 A2
        if (st.closeUsed) used = 1;
        else st.bonus += TK(w).value("closeExtraRounds", 1);
        st.closeUsed = true;
    }
    else if (gap <= G.value("counter", 0.20)) { kind = "counter"; used = 1; }
    else if (gap <= G.value("lowball", 0.35)) { kind = "lowball"; used = 2; }
    else kind = "insult";
    const Json& E = TK(w).at("effects");
    if (kind == "lowball") {
        st.askNow = static_cast<Money>(static_cast<double>(st.askNow) * (1.0 + E.value("lowballAsk", 0.02)));
        ++st.lowballs;
        agent_event(w, id, team, "lowball"); // #42 A2
        rep_event(w, team, "hard_ball");
    } else if (kind == "insult") {
        st.askNow = static_cast<Money>(static_cast<double>(st.askNow) * (1.0 + E.value("insultAsk", 0.04)));
        st.roundsUsed = std::max(st.roundsUsed + 1, st.base + st.bonus - 1); // leaves one round (a second insult uses it)
        ++st.lowballs;
        agent_event(w, id, team, "insult"); // #42 A2
        rep_event(w, team, "hard_ball");
    } else {
        // he comes down toward his real price, faster for a quick closer and against a good negotiator
        const double concede = TK(w).at("concede").value(agent_style(w, id), 0.35) + TK(w).value("concedePerRating", 0.01) * (gm_rating(w, team, "negotiation") - 10);
        st.askNow = std::max(real.apy, static_cast<Money>(static_cast<double>(st.askNow) - std::clamp(concede, 0.05, 0.9) * static_cast<double>(st.askNow - real.apy)));
    }
    st.roundsUsed += used;
    st.sent.push_back(o.apy);
    st.best = std::max(st.best, o.apy);
    r.kind = kind;
    r.askNow = st.askNow;
    r.roundsLeft = std::max(0, st.base + st.bonus - st.roundsUsed);
    r.message = kind == "close" ? "Close" : kind == "counter" ? (lengthOk ? "He counters" : "He wants about " + std::to_string(real.years) + " years") : kind == "lowball" ? "That's a lowball" : "That's not a serious offer";
    if (st.roundsUsed >= st.base + st.bonus) { // out of rounds: he walks for now
        start_cooling(w, st);
        r.kind = "walk";
        r.coolUntil = st.coolUntil;
        r.coolUntilHour = st.coolUntilHour;
        r.message = st.coolUntil == w.today ? "He walks away for now: talks again from " + std::to_string(st.coolUntilHour % 24) + ":00"
                                            : "He walks away for now: talks again from " + date_label(st.coolUntil);
        w.log_tx(team, "talks_walked", id, std::to_string(st.lowballs) + " lowballs");
        add_rumour(w, team, id, "extension_stalled", 0.2, p->name() + "'s talks with " + w.L.team(team).fullName + " have stalled"); // AV8
    }
    return r;
}

void withdraw_offer(World& w, const std::string& team, const std::string& id)
{
    TalkState& st = talk_state(w, team, id);
    ++st.roundsUsed; // a withdrawn offer is a used round, and his interest drops a step
    ++st.interestDrop;
    if (st.roundsUsed >= st.base + st.bonus) start_cooling(w, st);
}

bool ai_extend(World& w, const std::string& team, const std::string& id, int years, Money limit)
{
    // AI GMs and your delegated GM negotiate by the same rules (#9 section 8): open near his ask as the GM reads it
    // (a better negotiator reads it closer and opens a little lower), meet his current terms when they are inside the
    // limit; never more than maxUnder under the believed ask.
    const Player* p = w.player(id);
    if (!p) return false;
    const Ask real = player_ask(w, id, team);
    if (!real.willing) return false;
    const Json& A = TK(w).at("ai");
    const int rating = gm_rating(w, team, "negotiation");
    const double noise = (unit_hash("read/" + team + "/" + id + "/" + std::to_string(w.year.season)) * 2.0 - 1.0) * A.value("readNoise", 0.08) * (20 - rating) / 19.0;
    const double believedAsk = static_cast<double>(real.apy) * (1.0 + noise);
    const double cut = A.value("openCut", 0.03) + A.value("openCutPerRating", 0.002) * (rating - 10);
    Money offer = static_cast<Money>(std::max(believedAsk * (1.0 - std::max(0.0, cut)), believedAsk * (1.0 - A.value("maxUnder", 0.2))));
    limit = static_cast<Money>(static_cast<double>(limit) * gm_price_factor(w, team, p->group)); // #44 A2: he pays more where he values the position
    offer = std::min(offer, limit);
    // #45 A11: a star's agent wants guarantees by his standing; the GM offers the max-guarantee shape when the market's
    // own shape would fall short of it
    // #45 A7: the AI's structure (the planner, its GM's scales and negotiation, the agent); a star's guarantees by his
    // standing (A11) take the max-guarantee shape when the market's own would fall short
    const AiStructure ai = ai_structure(w, team, *p, offer, years);
    std::string shape = ai.shape;
    if (guarantee_lowball(w, team, *p, Offer{years, offer, {}, shape, ai.voidYears}, real)) shape = "max_guarantees";
    // a role term for a player who cares about playing time: the role he expects (it costs nothing extra)
    int ptDir = 1;
    const std::string role = preference_importance(*p, "playing_time", &ptDir) >= TK(w).at("ai").value("roleTermFrom", 14) ? team_role_term(w, *p, team) : "";
    std::vector<std::string> promised;
    for (int round = 0; round < A.value("maxRounds", 6); ++round) {
        const Offer o{years, offer, promised, shape, ai.voidYears, ai.escalator, role};
        const TalkResult r = submit_offer(w, team, id, o);
        if (r.accepted) return negotiate_extension(w, team, id, o).accepted;
        if (r.kind == "walk" || r.kind == "cooling" || r.kind == "unwilling" || r.kind == "none") return false;
        const Money next = r.askNow <= limit ? r.askNow : limit;
        if (next <= offer) {
            // #7: out of money, a promise instead: a start he'd get anyway, else no trade for a veteran (once)
            if (!promised.empty() || !A.value("promiseAtLimit", true)) return false;
            if (would_start(w, team, *p)) promised.push_back("start");
            else if (p->age >= A.value("noTradeAge", 29)) promised.push_back("no_trade");
            else return false;
            continue;
        }
        offer = next;
    }
    return false;
}

} // namespace fmgmt
