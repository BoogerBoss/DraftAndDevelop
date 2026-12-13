#include "footballmgmt/valuation.h"
#include "footballmgmt/hot_seat.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/direction.h"

#include <cstdint>
#include <map>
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

double strength_of(const World& w, const std::string& viewer, const std::vector<const Player*>& players)
{
    double sum = 0;
    int n = 0;
    std::map<std::string, std::vector<double>> by;
    for (const Player* p : players) {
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

double strength_seen_team(const World& w, const std::string& viewer, const std::string& team)
{
    return strength_of(w, viewer, w.on_team(team, Status::Roster));
}

struct LeagueStrength { int day = -1; std::uint64_t serial = 0; double mean = 70, sd = 2; std::map<std::string, double> own; };

const LeagueStrength& league_strength(const World& w)
{
    static LeagueStrength c;
    if (c.day == w.today && c.serial == w.serial) return c;
    c = {};
    c.day = w.today;
    c.serial = w.serial;
    const SnapSharesHold hold(w); // read-only: each team's snap shares once
    double s = 0, s2 = 0;
    for (const auto& t : w.L.teams) {
        const double v = strength_seen_team(w, t.id, t.id);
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

double strength_seen(const World& w, const std::string& viewer, const std::vector<const Player*>& players) { return strength_of(w, viewer, players); }

std::pair<double, double> league_strength_mean_sd(const World& w)
{
    const LeagueStrength& ls = league_strength(w);
    return {ls.mean, ls.sd};
}

double win_share_from_strength(const World& w, double strength)
{
    const auto [mean, sd] = league_strength_mean_sd(w);
    return std::clamp(1.0 / (1.0 + std::exp(-V(w).at("outlook").value("perSd", 0.45) * (strength - mean) / sd)), 0.1, 0.9);
}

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
    const double pGame = win_share_from_strength(w, ls.own.count(team) ? ls.own.at(team) : ls.mean);
    const double expWins = won + left * pGame;
    const double line = O.value("playoffLine", 0.56) * full;
    const double spread = std::sqrt(std::max(0.25, left * pGame * (1.0 - pGame))) + O.value("extraSpread", 1.0);
    o.odds = std::clamp(norm_cdf((expWins - line + 0.5) / spread), 0.0, 1.0);
    o.playoffGames = o.odds * O.value("playoffGames", 1.5);
    o.worth = (left + o.playoffGames) / static_cast<double>(full) * (O.value("base", 0.3) + (1.0 - O.value("base", 0.3)) * o.odds);
    o.worth = std::clamp(o.worth, 0.0, O.value("maxWorth", 1.2));
    return o;
}

std::array<double, 4> horizon_weights_uncached(const World& w, const std::string& team, double lean);

std::array<double, 4> horizon_weights(const World& w, const std::string& team)
{
    const double lean = effective_lean(w, team);
    // #46: called millions of times a season (inside every team's read of a player), so the answer is kept per team
    // and reused while every input is unchanged: the World and day (league strength is per day), the season, its
    // games played and state, the team's direction and lean. Any change recomputes it, so nothing reads a stale value.
    struct Key {
        std::uint64_t serial = 0;
        int day = -1, season = -1, year = -1;
        std::size_t results = 0, games = 0;
        bool complete = false;
        std::string direction;
        double lean = -1, hotSeat = -1;
        bool operator==(const Key&) const = default;
    };
    static std::map<std::string, std::pair<Key, std::array<double, 4>>> memo;
    const auto tf = w.teams.find(team);
    const Key key{w.serial, w.today, w.season.season, w.year.season, w.season.results.size(), w.season.schedule.games.size(), w.season.complete,
                  tf == w.teams.end() ? std::string() : tf->second.direction, lean, hot_seat_horizon_pull(w, team)};
    if (auto m = memo.find(team); m != memo.end() && m->second.first == key) return m->second.second;
    std::array<double, 4>& out = (memo[team] = {key, {}}).second;
    out = horizon_weights_uncached(w, team, lean);
    return out;
}

std::array<double, 4> horizon_weights_uncached(const World& w, const std::string& team, double lean)
{
    const Json& rows = V(w).at("horizon");
    std::array<double, 4> wt{};
    for (std::size_t y = 0; y < 4; ++y) wt[y] = interp_rows(rows, lean, y + 1);
    // #80: a team's direction replaces its GM's lean (the lean still nudges inside it)
    if (const auto t = w.teams.find(team); t != w.teams.end() && is_direction(w, t->second.direction)) {
        const std::array<double, 4> dw = direction_weights(w, t->second.direction);
        const double n = w.dir.cached("ai/direction.json").value("leanNudge", 0.2);
        double ls = wt[0] + wt[1] + wt[2] + wt[3];
        for (std::size_t y = 0; y < 4; ++y) wt[y] = (1.0 - n) * dw[y] + n * wt[y] / std::max(1e-9, ls);
    }
    double sum = wt[0] + wt[1] + wt[2] + wt[3];
    for (auto& x : wt) x /= sum;
    // #125: a GM on the hot seat leans toward Win now's weights (All in all the way at full pressure, the others a quarter)
    if (const double pull = hot_seat_horizon_pull(w, team); pull > 0) {
        const std::array<double, 4> wn = direction_weights(w, "win_now");
        for (std::size_t y = 0; y < 4; ++y) wt[y] = (1.0 - pull) * wt[y] + pull * wn[y];
    }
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
    if (ts != w.market.topShare.end()) out.positionFactor *= committee_role_factor(w, team, ts->first); // #18: passed rule changes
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
    const double z = normal_quantile(std::clamp(q, 0.001, 0.999)); // SeasonProjection::at's quantile, once (M6 speed)
    double s = 0, k = 0;
    for (std::size_t y = 0; y < 4 && y < pr.seasons.size(); ++y) {
        const SeasonProjection& sp = pr.seasons[y];
        const double keep = sp.control != "none" ? sp.keep : y == 0 ? 1.0 : K.at("ufaBase").get<double>() * std::pow(K.at("ufaDecay").get<double>(), static_cast<double>(y) - 1.0);
        s += wt[y] * (keep * (sp.median + sp.sd * z) + (1.0 - keep) * rep);
        k += wt[y];
    }
    return k > 0 ? s / k : pr.seasons.front().at(q);
}

std::vector<const Player*> roster_of(const World& w, const std::string& team)
{
    std::vector<const Player*> v = w.on_team(team, Status::Roster);
    for (const Player* p : w.on_team(team, Status::Reserve)) v.push_back(p);
    return v;
}

double roster_value(const World& w, const std::string& team, const std::vector<const Player*>& players)
{
    const Json& J = V(w);
    const Json& RV = J.at("roster");
    const double q = risk_quantile(w, team);
    const std::array<double, 4> wt = horizon_weights(w, team);
    const bool inSeason = w.today >= w.year.day_of("cutdown") && w.today < w.year.day_of("season_end");
    // contributions per season and group
    std::array<std::map<std::string, std::vector<double>>, 4> by;
    for (const Player* p : players) {
        const Projection& pr = project(w, team, *p);
        const double rep = value_curve(w, replacement_level(w, p->group));
        auto ts = w.market.topShare.find(p->group == "OL" ? (p->position == "LT" || p->position == "RT" ? "OT" : "IOL") : p->group == "ST" ? p->position : p->group);
        double pos = std::pow((ts == w.market.topShare.end() ? 0.05 : ts->second) / w.tradeData.at("position").at("reference").get<double>(), w.tradeData.at("position").at("exponent").get<double>());
        if (w.teams.count(team)) pos *= std::max(0.5, 1.0 + J.value("positionalPerPoint", 0.03) * w.teams.at(team).philosophy.pos(p->group));
        if (ts != w.market.topShare.end()) pos *= committee_role_factor(w, team, ts->first); // #18: passed rule changes
        const Money mkt = market_apy(w, *p, cap_season(w));
        for (std::size_t y = 0; y < 4 && y < pr.seasons.size(); ++y) {
            const SeasonProjection& sp = pr.seasons[y];
            const double keep = sp.control == "none" ? (y == 0 ? 1.0 : 0.0) : sp.keep;
            double money = 1.0;
            if (sp.capHit > 0 && mkt > 0) money = 1.0 + std::clamp(J.value("contractPerYear", 0.5) * static_cast<double>(mkt - sp.capHit) / static_cast<double>(mkt), -J.value("contractMax", 0.6), J.value("contractMax", 0.6));
            const double c = (value_curve(w, sp.at(q)) - rep) * keep * pos * money;
            by[y][p->group].push_back(c * (c > 0 ? sp.games : 1.0));
        }
    }
    double total = 0;
    for (std::size_t y = 0; y < 4; ++y) {
        double season = 0;
        for (const auto& [g, n] : w.gen.starters) {
            auto it = by[y].find(g);
            std::vector<double> v = it == by[y].end() ? std::vector<double>{} : it->second;
            std::sort(v.rbegin(), v.rend());
            for (int i = 0; i < static_cast<int>(v.size()); ++i) {
                const double x = v[static_cast<std::size_t>(i)];
                const double weight = i < n ? 1.0 : i < 2 * n ? RV.value("insurance", 0.15) : RV.value("depth", 0.02);
                season += weight * (i < n ? x : std::max(0.0, x)); // a weak starter counts below replacement; a weak backup costs nothing
            }
            // an empty starting slot: in season only who the team can get now plays (below replacement); later seasons fill it
            const int missing = n - static_cast<int>(v.size());
            if (missing > 0 && y == 0 && inSeason) {
                const double rep = replacement_level(w, g);
                season += missing * (value_curve(w, rep - RV.value("nowGap", 5.0)) - value_curve(w, rep));
            }
        }
        total += wt[y] * season;
    }
    return total;
}

double pick_horizon_factor(const World& w, const std::string& team, int draftYear)
{
    const Json& H = V(w).at("picks");
    const int k = std::max(0, draftYear - horizon_first_season(w));
    const std::array<double, 4> mine = horizon_weights(w, team);
    // a balanced GM in the same season
    const Json& rows = V(w).at("horizon");
    std::array<double, 4> bal{};
    double sum = 0;
    for (std::size_t y = 0; y < 4; ++y) { bal[y] = interp_rows(rows, 10.0, y + 1); sum += bal[y]; }
    const double worth = season_outlook(w, team).worth;
    for (auto& x : bal) x /= sum;
    const double lost = bal[0] * (1.0 - worth), rest = bal[1] + bal[2] + bal[3];
    bal[0] *= worth;
    for (std::size_t y = 1; y < 4; ++y) bal[y] += lost * bal[y] / rest;
    double a = 0, b = 0;
    for (std::size_t y = static_cast<std::size_t>(std::min(k, 3)); y < 4; ++y) { a += mine[y]; b += bal[y]; }
    const double f = b > 0 ? a / b : 1.0;
    return std::clamp(f, H.value("horizonMin", 0.75), H.value("horizonMax", 1.2));
}

bool top_at_position(const World& w, const std::string& team, const Player& p, double share)
{
    static struct { int day = -1; std::uint64_t serial = 0; std::map<std::string, std::vector<double>> by; } c;
    if (c.day != w.today || c.serial != w.serial) { c.day = w.today; c.serial = w.serial; c.by.clear(); }
    const std::string key = team + "|" + p.group;
    auto it = c.by.find(key);
    if (it == c.by.end()) {
        std::vector<double> v;
        for (const auto& q : w.st.players)
            if (!q.teamId.empty() && q.status == Status::Roster && q.group == p.group) v.push_back(believed(w, team, q).overall);
        std::sort(v.rbegin(), v.rend());
        it = c.by.emplace(key, std::move(v)).first;
    }
    const auto& v = it->second;
    if (v.empty()) return false;
    const std::size_t k = std::min(v.size() - 1, static_cast<std::size_t>(std::max(0.0, std::ceil(share * static_cast<double>(v.size())) - 1)));
    return believed(w, team, p).overall >= v[k];
}

} // namespace fmgmt
