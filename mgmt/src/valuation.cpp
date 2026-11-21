#include "footballmgmt/valuation.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/projection.h"

namespace fmgmt {

namespace {

const Json& V(const World& w) { return w.valuationData.at("value"); }

double interp_rows(const Json& rows, double lean, std::size_t col)
{
    // rows: [[lean, y1, y2, y3, y4], ...] sorted by lean descending or ascending
    std::vector<std::pair<double, double>> pts;
    for (const auto& r : rows) pts.push_back({r[0].get<double>(), r[col].get<double>()});
    std::sort(pts.begin(), pts.end());
    if (lean <= pts.front().first) return pts.front().second;
    if (lean >= pts.back().first) return pts.back().second;
    for (std::size_t i = 1; i < pts.size(); ++i)
        if (lean <= pts[i].first) {
            const double t = (lean - pts[i - 1].first) / (pts[i].first - pts[i - 1].first);
            return pts[i - 1].second + t * (pts[i].second - pts[i - 1].second);
        }
    return pts.back().second;
}

// A team's strength as `viewer` sees it: the mean projected Y1 overall of the best `starters` at each group.
double strength_seen(const World& w, const std::string& viewer, const std::string& team)
{
    double sum = 0;
    int n = 0;
    std::map<std::string, std::vector<double>> by;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const SeasonProjection& sp = project(w, viewer, *p).seasons.front();
        by[p->group].push_back(sp.median * sp.games + (1.0 - sp.games) * 50.0);
    }
    for (auto& [g, v] : by) {
        if (g == "ST") continue;
        const int st = w.gen.starters.count(g) ? w.gen.starters.at(g) : 1;
        std::sort(v.rbegin(), v.rend());
        for (int i = 0; i < st; ++i) { sum += i < static_cast<int>(v.size()) ? v[static_cast<std::size_t>(i)] : 45.0; ++n; }
    }
    return n ? sum / n : 60.0;
}

struct LeagueStrength { int day = -1; std::uint64_t serial = 0; double mean = 70, sd = 2; std::map<std::string, double> own; };

const LeagueStrength& league_strength(const World& w)
{
    static LeagueStrength c;
    if (c.day == w.today && c.serial == w.serial) return c;
    c = {};
    c.day = w.today;
    c.serial = w.serial;
    double s = 0, s2 = 0;
    for (const auto& t : w.L.teams) {
        const double v = strength_seen(w, t.id, t.id);
        c.own[t.id] = v;
        s += v;
        s2 += v * v;
    }
    const double n = static_cast<double>(std::max<std::size_t>(1, w.L.teams.size()));
    c.mean = s / n;
    c.sd = std::max(0.5, std::sqrt(std::max(0.0, s2 / n - c.mean * c.mean)));
    return c;
}

double norm_cdf(double z) { return 0.5 * std::erfc(-z / std::sqrt(2.0)); }

} // namespace

double effective_lean(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end()) return 10;
    double lean = it->second.philosophy.get("win_now");
    // the owner's time horizon (1 win now .. 20 long term) moves it up to ownerShift points
    const auto& os = it->second.owner.scales;
    if (auto h = os.find("horizon"); h != os.end()) lean += V(w).value("ownerShift", 2.0) * (10.5 - h->second) / 9.5;
    return std::clamp(lean, 1.0, 20.0);
}

SeasonOutlook season_outlook(const World& w, const std::string& team)
{
    const Json& O = V(w).at("outlook");
    SeasonOutlook o;
    int full = 0, played = 0;
    double won = 0;
    const bool thisSeason = w.season.season == horizon_first_season(w);
    if (thisSeason)
        for (const auto& g : w.season.schedule.games) full += g.home == team || g.away == team;
    if (full == 0) full = O.value("fullSeason", 17);
    if (thisSeason && !w.season.complete)
        for (const auto& g : w.season.results) {
            if (g.home != team && g.away != team) continue;
            ++played;
            const int mine = g.home == team ? g.homeScore : g.awayScore, theirs = g.home == team ? g.awayScore : g.homeScore;
            won += mine > theirs ? 1.0 : mine == theirs ? 0.5 : 0.0;
        }
    const bool over = thisSeason && (w.season.complete || w.part() == "playoffs" || (w.today > w.year.day_of("season_end") && w.today >= w.year.start));
    o.fullSeason = full;
    if (over) {
        o.gamesLeft = 0;
        o.odds = 0;
        o.playoffGames = 0;
        o.worth = 0;
        return o;
    }
    const int left = std::max(0, full - played);
    o.gamesLeft = left;
    // the chance of winning a game from the strength it sees in its own roster
    const LeagueStrength& ls = league_strength(w);
    const double z = (ls.own.count(team) ? ls.own.at(team) - ls.mean : 0.0) / ls.sd;
    const double pGame = std::clamp(1.0 / (1.0 + std::exp(-O.value("perSd", 0.45) * z)), 0.1, 0.9);
    const double expWins = won + left * pGame;
    const double line = O.value("playoffLine", 0.56) * full;
    const double spread = std::sqrt(std::max(0.25, left * pGame * (1.0 - pGame))) + O.value("extraSpread", 1.0);
    o.odds = std::clamp(norm_cdf((expWins - line + 0.5) / spread), 0.0, 1.0);
    o.playoffGames = o.odds * O.value("playoffGames", 1.5);
    o.worth = (left + o.playoffGames) / static_cast<double>(full) * (O.value("base", 0.3) + (1.0 - O.value("base", 0.3)) * o.odds);
    o.worth = std::clamp(o.worth, 0.0, O.value("maxWorth", 1.2));
    return o;
}

std::array<double, 4> horizon_weights(const World& w, const std::string& team)
{
    const Json& rows = V(w).at("horizon");
    const double lean = effective_lean(w, team);
    std::array<double, 4> wt{};
    for (std::size_t y = 0; y < 4; ++y) wt[y] = interp_rows(rows, lean, y + 1);
    double sum = wt[0] + wt[1] + wt[2] + wt[3];
    for (auto& x : wt) x /= sum;
    const double worth = season_outlook(w, team).worth;
    const double lost = wt[0] * (1.0 - worth);
    const double rest = wt[1] + wt[2] + wt[3];
    wt[0] *= worth;
    if (rest > 0)
        for (std::size_t y = 1; y < 4; ++y) wt[y] += lost * wt[y] / rest;
    return wt;
}

double value_curve(const World& w, double r)
{
    const Json& pv = w.tradeData.at("playerValue");
    return pv.at("unit").get<double>() * std::pow(pv.at("growth").get<double>(), (r - pv.at("pivot").get<double>()) / pv.at("step").get<double>());
}

double replacement_level(const World& w, const std::string& group)
{
    static struct { int day = -1; std::uint64_t serial = 0; std::map<std::string, double> by; } c;
    if (c.day != w.today || c.serial != w.serial) {
        c.day = w.today;
        c.serial = w.serial;
        c.by.clear();
        std::map<std::string, std::vector<int>> all;
        for (const auto& p : w.st.players)
            if (!p.teamId.empty() && p.status == Status::Roster) all[p.group].push_back(p.overall);
        const double share = V(w).value("replacementRank", 1.5);
        const int teams = w.L.team_count();
        for (auto& [g, v] : all) {
            std::sort(v.rbegin(), v.rend());
            const int st = w.gen.starters.count(g) ? w.gen.starters.at(g) : 1;
            const std::size_t k = std::min(v.size() - 1, static_cast<std::size_t>(std::max(1.0, share * st * teams)));
            c.by[g] = v[k];
        }
    }
    auto it = c.by.find(group);
    return it == c.by.end() ? 55.0 : it->second;
}

PlayerValue player_value(const World& w, const std::string& team, const Player& p, bool asOwner)
{
    PlayerValue out;
    const Json& J = V(w);
    const Projection& pr = project(w, team, p);
    const double q = risk_quantile(w, team);
    const std::array<double, 4> wt = horizon_weights(w, team);
    const double rep = value_curve(w, replacement_level(w, p.group));
    // position: the market's top share (MG24M; #34 isn't ready), x the GM's positional shift (board points -> share)
    auto ts = w.market.topShare.find(p.group == "OL" ? (p.position == "LT" || p.position == "RT" ? "OT" : "IOL") : p.group == "ST" ? p.position : p.group);
    out.positionFactor = std::pow((ts == w.market.topShare.end() ? 0.05 : ts->second) / w.tradeData.at("position").at("reference").get<double>(), w.tradeData.at("position").at("exponent").get<double>());
    if (w.teams.count(team)) out.positionFactor *= std::max(0.5, 1.0 + J.value("positionalPerPoint", 0.03) * w.teams.at(team).philosophy.pos(p.group));
    // his role here each season: how many of the players the team expects to hold project better
    const Json& R = w.tradeData.at("roleScale");
    const ProjectedDepth* depth = nullptr;
    static struct { int day = -1; std::uint64_t serial = 0; std::map<std::string, ProjectedDepth> by; } dc;
    if (dc.day != w.today || dc.serial != w.serial) { dc.day = w.today; dc.serial = w.serial; dc.by.clear(); }
    if (w.teams.count(team)) {
        auto it = dc.by.find(team);
        if (it == dc.by.end()) it = dc.by.emplace(team, project_depth(w, team, J.value("depthMinKeep", 0.5))).first;
        depth = &it->second;
    }
    const int st = w.gen.starters.count(p.group) ? w.gen.starters.at(p.group) : 1;
    const Money mkt = p.teamId.empty() && !w.contracts.count(p.id) ? 0 : market_apy(w, p, cap_season(w));
    double roleSum = 0, wSum = 0;
    for (std::size_t y = 0; y < 4 && y < pr.seasons.size(); ++y) {
        const SeasonProjection& sp = pr.seasons[y];
        const bool held = sp.control != "none";
        const double keep = held ? sp.keep : 1.0; // a free agent is valued as if signed (the offer sets the years)
        const double r = sp.at(q);
        double role = R.at("starter").get<double>();
        if (depth && y < depth->seasons.size()) {
            int better = 0;
            if (auto g = depth->seasons[y].find(p.group); g != depth->seasons[y].end())
                for (const auto& s : g->second)
                    if (s.playerId != p.id && s.overall > sp.median) ++better;
            role = better < st ? R.at("starter").get<double>() : better < st * 2 ? R.at("firstBackup").get<double>() : R.at("backup").get<double>();
        }
        // the contract: surplus (market - cap hit) as a share of market while under contract
        double money = 1.0;
        if (sp.capHit > 0 && mkt > 0) money = 1.0 + std::clamp(J.value("contractPerYear", 0.5) * static_cast<double>(mkt - sp.capHit) / static_cast<double>(mkt), -J.value("contractMax", 0.6), J.value("contractMax", 0.6));
        const double c = std::max(0.0, value_curve(w, r) - rep) * keep * sp.games * role * out.positionFactor;
        out.bySeason[y] = wt[y] * c;
        out.cost += wt[y] * c * (money - 1.0);
        out.value += wt[y] * c * money;
        roleSum += wt[y] * role;
        wSum += wt[y];
    }
    out.roleFactor = wSum > 0 ? roleSum / wSum : 1.0;
    if (asOwner) {
        // a deadline seller lets go cheaper of players whose value is mostly this season (veterans, expiring deals)
        const double total = out.bySeason[0] + out.bySeason[1] + out.bySeason[2] + out.bySeason[3];
        if (w.teams.count(team) && w.teams.at(team).selling && total > 0 && out.bySeason[0] / total >= J.value("sellerY1Share", 0.5))
            out.value *= w.tradeData.at("deadline").at("sellerDiscount").get<double>();
        out.value *= tag_reaction(w, p.id).ask;
    }
    return out;
}

double horizon_overall(const World& w, const std::string& team, const Player& p)
{
    const Projection& pr = project(w, team, p);
    const double q = risk_quantile(w, team);
    const std::array<double, 4> wt = horizon_weights(w, team);
    // a free agent is read as a one-year signing he may re-sign after (the projection's UFA chances); a season the
    // team doesn't expect to have him counts at the position's replacement level (what it would play instead)
    const Json& K = w.valuationData.at("projection").at("keep");
    const double rep = replacement_level(w, p.group);
    double s = 0, k = 0;
    for (std::size_t y = 0; y < 4 && y < pr.seasons.size(); ++y) {
        const SeasonProjection& sp = pr.seasons[y];
        const double keep = sp.control != "none" ? sp.keep : y == 0 ? 1.0 : K.at("ufaBase").get<double>() * std::pow(K.at("ufaDecay").get<double>(), static_cast<double>(y) - 1.0);
        s += wt[y] * (keep * sp.at(q) + (1.0 - keep) * rep);
        k += wt[y];
    }
    return k > 0 ? s / k : pr.seasons.front().at(q);
}

} // namespace fmgmt
