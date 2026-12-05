// #45 A1-A3, A11. See contract_value.h.
#include "footballmgmt/contract_value.h"

#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/contract_bets.h"
#include "footballmgmt/negotiation.h"

namespace fmgmt {

namespace {
const Json& ST(const World& w) { return w.structureData; }
int trait_of(const World& w, const Player& p, const char* key) { return p.personality[static_cast<std::size_t>(w.pd.trait(key))]; }
// 0..1: how much he wants security (the contract-length preference, when it points to long deals)
double security_need(const Player& p)
{
    int dir = 1;
    const int imp = preference_importance(p, "contract_length", &dir);
    return dir > 0 ? std::clamp((imp - 5) / 15.0, 0.0, 1.0) : 0.0;
}
// a stable -1..1 number per player and purpose (his read doesn't change day to day)
double unit_noise(const std::string& key) { return static_cast<double>(Rng::hash(key) % 20001) / 10000.0 - 1.0; }
} // namespace

const char* const kOfferShapes[4] = {"cap_friendly", "even", "team_friendly", "max_guarantees"};

bool valid_shape(const std::string& shape)
{
    for (const char* s : kOfferShapes)
        if (shape == s) return true;
    return false;
}

ContractTerms shape_terms(const World& w, const Player& p, Money apy, int years, const std::string& shape, int voidYears)
{
    ContractTerms t = market_terms(w, p, apy);
    t.years = std::max(1, years);
    t.voidYears = std::clamp(voidYears, 0, ST(w).value("maxVoidYears", 4));
    t.fullGuaranteedYears = std::min(t.fullGuaranteedYears, t.years);
    t.injuryGuaranteedYears = std::min(t.injuryGuaranteedYears, t.years - t.fullGuaranteedYears);
    if (t.bonusShare <= 0 && t.fullGuaranteedYears == 0) return t; // a minimum-type deal has no shape
    const Json& S = ST(w).at("shapes");
    if (!S.contains(shape)) return t;
    const Json& x = S.at(shape);
    t.bonusShare = std::clamp(t.bonusShare * x.value("bonusFactor", 1.0), 0.0, x.value("bonusMax", 0.7));
    t.raisePerYear = x.value("raisePerYear", t.raisePerYear);
    t.fullGuaranteedYears = std::min(t.years, t.fullGuaranteedYears + x.value("extraFullYears", 0));
    t.injuryGuaranteedYears = std::min(t.years - t.fullGuaranteedYears, t.injuryGuaranteedYears + x.value("extraInjuryYears", 0));
    return t;
}

PartWeights part_weights(const World& w, const Player& p, const std::string& team, int years)
{
    (void)team;
    const Json& V = ST(w).at("value");
    PartWeights pw;
    const double sec = security_need(p);
    const double amb = (trait_of(w, p, "financial_ambition") - 10) / 10.0;
    const double conf = (trait_of(w, p, "ego") + trait_of(w, p, "competitiveness") - 20) / 20.0;
    pw.bonus = V.value("bonus", 1.0);
    pw.fullGuar = std::min(1.0, V.value("fullGuar", 0.95) + V.value("securityGuar", 0.03) * sec + (p.age >= V.value("oldFrom", 30) ? V.value("oldGuar", 0.02) : 0.0));
    pw.injuryGuar = std::min(pw.fullGuar, V.value("injuryGuar", 0.80) + V.value("securityGuar", 0.03) * sec);
    pw.early = V.value("early", 1.02);
    pw.discount = std::max(0.0, V.value("discount", 0.04) - V.value("ambitionDiscount", 0.01) * amb);
    // his own read of the chance he's cut before each year's money: from how good he thinks he is, lower when he's sure
    // of himself, compounding by year
    const double belief = self_belief(w, p, 0);
    double r = V.value("cutAt85", 0.05) + (85.0 - belief) * V.value("cutPerPoint", 0.012) - V.value("cutConfidence", 0.04) * conf;
    r = std::clamp(r, V.value("cutMin", 0.02), V.value("cutMax", 0.45));
    double keep = 1.0;
    for (int y = 0; y < std::max(1, years) + 6; ++y) {
        keep *= 1.0 - r;
        pw.keepChance.push_back(keep);
    }
    pw.incentive = std::clamp(V.value("incentive", 0.5) + V.value("incentiveConfidence", 0.2) * conf, 0.3, 0.7);
    return pw;
}

double value_to_player(const World& w, const Player& p, const Contract& c, const PartWeights& pw)
{
    const int first = c.first_season();
    double v = 0;
    for (const auto& b : c.bonuses)
        if (b.kind == "signing" || b.kind == "extension" || b.kind == "option") v += pw.bonus * static_cast<double>(b.amount) * std::pow(1.0 - pw.discount, std::max(0, b.firstSeason - first));
    for (const auto& y : c.years) {
        if (y.isVoid || y.option) continue;
        const int t = y.season - first;
        if (t < 0) continue;
        const double disc = std::pow(1.0 - pw.discount, t);
        const double keep = pw.keepChance.empty() ? 1.0 : pw.keepChance[std::min(static_cast<std::size_t>(t), pw.keepChance.size() - 1)];
        const double g = static_cast<double>(std::min(y.guaranteed, y.base));
        // a guaranteed dollar is never worth less to him than the same dollar unguaranteed
        const double gw = std::max(keep, y.guarantee == Guarantee::Full ? pw.fullGuar : y.guarantee == Guarantee::Injury ? pw.injuryGuar : keep);
        // guaranteed base at its guarantee's weight, the rest at his read of the chance he's still paid that year
        v += disc * (g * gw + (static_cast<double>(y.base) - g) * keep + static_cast<double>(y.rosterBonus + y.workoutBonus) * keep * pw.early +
                     static_cast<double>(y.ltbe + y.nltbe) * pw.incentive);
    }
    // #45 A4 contract bets: incentives and escalators at his own odds of hitting them
    for (const auto& inc : c.incentives) {
        if (inc.settled) continue;
        const int t = std::max(0, inc.season - first + (inc.escalator ? 1 : 0));
        const double keep = pw.keepChance.empty() ? 1.0 : pw.keepChance[std::min(static_cast<std::size_t>(t), pw.keepChance.size() - 1)];
        v += std::pow(1.0 - pw.discount, t) * static_cast<double>(inc.amount) * incentive_odds(w, p, inc, "") * (inc.escalator ? keep : 1.0);
    }
    return v;
}

double value_to_player(const World& w, const Player& p, const std::string& team, const ContractTerms& t, int firstSeason)
{
    const Contract c = build_contract(w, p, team, "veteran", firstSeason, t);
    return value_to_player(w, p, c, part_weights(w, p, team, t.years));
}

double self_belief(const World& w, const Player& p, int yearsAhead)
{
    const Json& B = ST(w).at("belief");
    const double pot = p.potential(w.pd);
    const double sd = std::clamp(B.value("noiseAt21", 8.0) - B.value("noisePerYear", 0.6) * (p.age - 21), B.value("noiseMin", 1.5), B.value("noiseAt21", 8.0));
    const double noise = sd * unit_noise("belief/" + p.id);
    const double shift = B.value("egoPush", 0.3) * (trait_of(w, p, "ego") - 10) + B.value("ambitionPush", 0.2) * (trait_of(w, p, "financial_ambition") - 10) -
                         B.value("securityPull", 3.0) * security_need(p);
    const double believedPot = std::max(static_cast<double>(p.overall), pot + noise + shift);
    const double today = p.overall + B.value("todayShare", 0.2) * std::max(0.0, shift);
    if (yearsAhead <= 0 || p.age > B.value("growsUntil", 27)) return std::clamp(today, 30.0, 99.0);
    const double share = std::min(1.0, yearsAhead / B.value("yearsToPotential", 3.0));
    return std::clamp(today + (believedPot - today) * share, 30.0, 99.0);
}

Money market_apy_at(const World& w, const Player& p, int season, double overall)
{
    Player q = p;
    q.overall = static_cast<int>(std::lround(std::clamp(overall, 1.0, 99.0)));
    return market_apy(w, q, season);
}

std::string position_key(const Player& p)
{
    if (p.group == "ST") return p.position;
    if (p.group == "OL") return p.position == "LT" || p.position == "RT" ? "OT" : "IOL";
    return p.group;
}

Money guaranteed_at_signing(const Contract& c)
{
    Money g = 0;
    for (const auto& b : c.bonuses)
        if (b.kind == "signing" || b.kind == "extension") g += b.amount;
    for (const auto& y : c.years)
        if (!y.isVoid && y.guarantee != Guarantee::None) g += std::min(y.guaranteed, y.base);
    return g;
}

const std::vector<MarketRow>& market_table(const World& w, const std::string& posKey)
{
    static struct { int day = -1; std::uint64_t serial = 0; std::size_t n = 0; std::map<std::string, std::vector<MarketRow>> by; } cache;
    if (cache.day != w.today || cache.serial != w.serial || cache.n != w.contracts.size()) {
        cache.day = w.today;
        cache.serial = w.serial;
        cache.n = w.contracts.size();
        cache.by.clear();
        for (const auto& [id, c] : w.contracts) {
            // negotiated deals only: a tag's salary is a formula (and a repeat tag climbs 120 %, then 144 % a year), not a
            // market price. Counted as comparables, repeat tags lifted every star's ask past what clubs pay, so stars
            // were tagged again instead of signed (group 9 soak: 18 tags at the end, a QB at 48 % of the cap).
            if (c.kind != "veteran" && c.kind != "extension") continue;
            const Player* p = w.player(id);
            if (!p) continue;
            const double cap = static_cast<double>(std::max<Money>(1, league_cap(w, c.signedSeason)));
            cache.by[position_key(*p)].push_back({id, c.teamId, static_cast<double>(c.apy()) / cap, static_cast<double>(guaranteed_at_signing(c)) / cap});
        }
        for (auto& [k, v] : cache.by)
            std::stable_sort(v.begin(), v.end(), [](const MarketRow& a, const MarketRow& b) {
                if (a.apyShare != b.apyShare) return a.apyShare > b.apyShare;
                return a.playerId < b.playerId;
            });
    }
    static const std::vector<MarketRow> none;
    auto it = cache.by.find(posKey);
    return it == cache.by.end() ? none : it->second;
}

Standing standing(const World& w, const Player& p, int season, double overallRead)
{
    Standing st;
    const Json& A = ST(w).at("anchor");
    const std::string key = position_key(p);
    // his believed rank: the rostered players at his position he thinks are better than him (others by what they are);
    // each position's overalls sorted once a day
    static struct { int day = -1; std::uint64_t serial = 0; std::map<std::string, std::vector<int>> by; } ov;
    if (ov.day != w.today || ov.serial != w.serial) {
        ov.day = w.today;
        ov.serial = w.serial;
        ov.by.clear();
        for (const auto& q : w.st.players)
            if (!q.teamId.empty() && (q.status == Status::Roster || q.status == Status::Reserve)) ov.by[position_key(q)].push_back(q.overall);
        for (auto& [k, v] : ov.by) std::sort(v.rbegin(), v.rend());
    }
    const double me = overallRead >= 0 ? overallRead : self_belief(w, p, 0);
    int better = 0;
    if (auto it = ov.by.find(key); it != ov.by.end())
        for (int o : it->second) {
            if (o <= me) break;
            ++better;
        }
    if (p.overall > me && !p.teamId.empty()) --better; // never count himself
    st.rank = std::max(0, better) + 1;
    const std::vector<MarketRow>& rows = market_table(w, key);
    if (rows.empty()) { st.band = "none"; return st; }
    const double cap = static_cast<double>(league_cap(w, season));
    // how hard he pushes inside his band: ego and financial ambition
    const double push = std::clamp(((trait_of(w, p, "ego") + trait_of(w, p, "financial_ambition")) / 2.0 - 5.0) / 15.0, 0.0, 1.0);
    std::vector<MarketRow> byGuar = rows;
    std::stable_sort(byGuar.begin(), byGuar.end(), [](const MarketRow& a, const MarketRow& b) { return a.guarShare > b.guarShare; });
    auto avg = [&](const std::vector<MarketRow>& v, int from, int to, bool guar) {
        double sum = 0;
        int n = 0;
        for (int i = std::max(0, from); i <= to && i < static_cast<int>(v.size()); ++i) {
            if (v[static_cast<std::size_t>(i)].playerId == p.id) continue;
            sum += guar ? v[static_cast<std::size_t>(i)].guarShare : v[static_cast<std::size_t>(i)].apyShare;
            ++n;
        }
        return n ? sum / n : 0.0;
    };
    double apyShare = 0, guarShare = 0, up = 0;
    int from = 0, to = 0;
    if (st.rank <= A.value("bestRanks", 3)) {
        st.band = "best";
        apyShare = rows.front().playerId == p.id && rows.size() > 1 ? rows[1].apyShare : rows.front().apyShare;
        guarShare = byGuar.front().playerId == p.id && byGuar.size() > 1 ? byGuar[1].guarShare : byGuar.front().guarShare;
        up = A.value("bestMin", 0.02) + (A.value("bestMax", 0.08) - A.value("bestMin", 0.02)) * push;
        from = 0;
        to = 0;
    } else if (st.rank <= A.value("top10Ranks", 10)) {
        st.band = "top10";
        from = A.value("top10From", 4) - 1;
        to = A.value("top10Ranks", 10) - 1;
        apyShare = avg(rows, from, to, false);
        guarShare = avg(byGuar, from, to, true);
        up = A.value("top10Max", 0.03) * push;
    } else if (st.rank <= A.value("top25Ranks", 25)) {
        st.band = "top25";
        from = st.rank - 1 - A.value("peerSpan", 3);
        to = st.rank - 1 + A.value("peerSpan", 3);
        apyShare = avg(rows, from, to, false);
        guarShare = avg(byGuar, from, to, true);
        up = A.value("top25Max", 0.03) * push;
    } else {
        st.band = "none";
        return st;
    }
    st.anchorApy = static_cast<Money>(apyShare * (1.0 + up) * cap);
    st.anchorGuar = static_cast<Money>(guarShare * (1.0 + up) * cap);
    for (int i = std::max(0, from); i <= to && i < static_cast<int>(rows.size()); ++i)
        if (rows[static_cast<std::size_t>(i)].playerId != p.id) st.comparables.push_back(rows[static_cast<std::size_t>(i)].playerId);
    return st;
}

} // namespace fmgmt
