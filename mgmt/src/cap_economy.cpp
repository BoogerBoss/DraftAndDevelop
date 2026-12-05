// Group 10 M2: #17 cap changes. See cap_economy.h.
#include "footballmgmt/cap_economy.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/seat.h"

namespace fmgmt {

namespace {

const Json& EC(const World& w) { return w.businessData.at("capEconomy"); }

const std::vector<std::string>& type_order()
{
    static const std::vector<std::string> v = {"flat", "normal", "big"};
    return v;
}

Money round_cap(double v) { return static_cast<Money>(std::llround(v / 1e5)) * 100000; }

std::string money_m(Money m)
{
    char b[32];
    std::snprintf(b, sizeof b, "$%.1fM", static_cast<double>(m) / 1e6);
    return b;
}

std::string pct(double g)
{
    char b[32];
    std::snprintf(b, sizeof b, "%+.1f %%", 100.0 * g);
    return b;
}

bool fixed_model(const World& w) { return w.capEco.ready ? w.capEco.model == "fixed" : w.rules.leagueAndCap.capGrowthModel == "fixed"; }
double fixed_growth(const World& w) { return w.rules.leagueAndCap.capGrowthPercent / 100.0; }

// The cap before the save (and before any is set): today's figures, grown at capGrowthPercent from the base season.
Money formula_cap(const World& w, int season)
{
    const auto& lc = w.rules.leagueAndCap;
    return round_cap(static_cast<double>(lc.capAmount) * std::pow(1.0 + lc.capGrowthPercent / 100.0, season - w.figures.baseSeason));
}

std::string type_label(const World& w, const std::string& t)
{
    const Json& T = EC(w).at("yearTypes");
    return T.contains(t) ? T.at(t).value("label", t) : t;
}

std::string category_label(const World& w, const std::string& id)
{
    for (const auto& c : EC(w).at("tvDeal").at("categories"))
        if (c.at("id") == id) return c.value("label", id);
    return id;
}

// The TV odds' shift: league fan confidence and international fans over the last 3 seasons, and games a season.
int tv_shift(const World& w)
{
    const Json& T = EC(w).at("tvDeal");
    double conf = 0, intl = 0;
    int n = 0;
    for (const auto& t : w.L.teams) {
        const auto& h = w.teams.at(t.id).business.history;
        for (std::size_t i = h.size() > 3 ? h.size() - 3 : 0; i < h.size(); ++i) {
            conf += h[i].confidence;
            double all = 0;
            for (const auto& [k, v] : h[i].mix) all += v;
            auto it = h[i].mix.find("international");
            intl += all > 0 && it != h[i].mix.end() ? it->second / all : 0.0;
            ++n;
        }
    }
    int shift = 0;
    if (n > 0) {
        conf /= n;
        intl /= n;
        if (conf >= T.value("confidenceUp", 62.0)) ++shift;
        else if (conf < T.value("confidenceDown", 45.0)) --shift;
        if (intl >= T.value("internationalUp", 0.08)) ++shift;
    }
    if (w.rules.leagueAndCap.seasonGames >= T.value("gamesUp", 18)) ++shift;
    return shift;
}

void sign_next_deal(World& w, int season, bool beforeSave)
{
    CapEconomy& ce = w.capEco;
    Rng r(w.seed ^ Rng::hash("tv-deal/" + std::to_string(ce.tv.end)), Rng::hash("tv-deal") | 1u);
    const int shift = fixed_model(w) ? 0 : tv_shift(w);
    const TvDraw d = draw_tv_deal(EC(w), shift, r);
    ce.tv.category = d.category;
    ce.tv.jump = fixed_model(w) ? 0.0 : d.jump;
    ce.tv.nextLength = draw_deal_length(EC(w), r);
    ce.tv.status = "signed";
    ce.tv.signDay = w.today;
    const int first = ce.tv.end + 1;
    char buf[256];
    if (d.category == "disappointing")
        std::snprintf(buf, sizeof buf, "%s: %d seasons from %d, a Disappointing deal - the %d cap rises little more than usual",
                      beforeSave ? "The league's next TV deal (signed before this season)" : "New TV deal", ce.tv.nextLength, first, first);
    else
        std::snprintf(buf, sizeof buf, "%s: %d seasons from %d, a %s deal - the %d cap rises about %.0f %% more than usual",
                      beforeSave ? "The league's next TV deal (signed before this season)" : "New TV deal", ce.tv.nextLength, first,
                      category_label(w, d.category).c_str(), first, 100.0 * ce.tv.jump);
    const std::string text = buf;
    league_event(w, "tv_deal", text, {{"first", first}, {"length", ce.tv.nextLength}, {"category", d.category}, {"jump", ce.tv.jump}, {"shift", shift}}, season);
    w.log_tx("", "tv_deal", "", text);
}

double pay_left(const World& w)
{
    if (w.year.weekGames.empty()) return 1.0;
    int left = 0;
    for (int d : w.year.weekGames) left += d >= w.today;
    return static_cast<double>(left) / static_cast<double>(w.year.weekGames.size());
}

} // namespace

// ------------------------------------------------------------------ the model's draws
std::string draw_year_type(const Json& E, const std::string& lastType, Rng& r)
{
    const Json& T = E.at("yearTypes");
    const double streak = E.value("streakFactor", 1.5);
    std::vector<double> wts;
    for (const auto& t : type_order()) wts.push_back(T.at(t).at("chance").get<double>() * (t == lastType ? streak : 1.0));
    return type_order()[static_cast<std::size_t>(r.weighted(wts))];
}

double draw_base_growth(const Json& E, const std::string& type, Rng& r)
{
    const Json& b = E.at("yearTypes").at(type).at("band");
    return r.uniform(b[0].get<double>(), b[1].get<double>());
}

int draw_deal_length(const Json& E, Rng& r)
{
    std::vector<int> lens;
    std::vector<double> wts;
    for (const auto& [k, v] : E.at("tvDeal").at("length").items()) {
        lens.push_back(std::stoi(k));
        wts.push_back(v.get<double>());
    }
    return lens[static_cast<std::size_t>(r.weighted(wts))];
}

TvDraw draw_tv_deal(const Json& E, int shift, Rng& r)
{
    const Json& C = E.at("tvDeal").at("categories");
    // categories ordered worst to best by their bands
    std::vector<const Json*> cats;
    for (const auto& c : C) cats.push_back(&c);
    std::stable_sort(cats.begin(), cats.end(), [](const Json* a, const Json* b) { return a->at("band")[0].get<double>() < b->at("band")[0].get<double>(); });
    std::vector<double> wts;
    for (const Json* c : cats) wts.push_back(c->at("chance").get<double>());
    const double share = E.at("tvDeal").value("shiftShare", 0.3);
    for (int step = 0; step < std::abs(shift); ++step) {
        std::vector<double> next = wts;
        for (std::size_t i = 0; i < wts.size(); ++i) {
            const std::size_t to = shift > 0 ? i + 1 : i - 1;
            if ((shift > 0 && i + 1 >= wts.size()) || (shift < 0 && i == 0)) continue;
            next[i] -= share * wts[i];
            next[to] += share * wts[i];
        }
        wts = next;
    }
    const Json& c = *cats[static_cast<std::size_t>(r.weighted(wts))];
    TvDraw d;
    d.category = c.at("id").get<std::string>();
    d.jump = r.uniform(c.at("band")[0].get<double>(), c.at("band")[1].get<double>());
    return d;
}

double expected_base_growth(const Json& E)
{
    double g = 0, n = 0;
    for (const auto& t : type_order()) {
        const Json& y = E.at("yearTypes").at(t);
        g += y.at("chance").get<double>() * (y.at("band")[0].get<double>() + y.at("band")[1].get<double>()) / 2.0;
        n += y.at("chance").get<double>();
    }
    return n > 0 ? g / n : 0.0;
}

double expected_tv_jump(const Json& E)
{
    double g = 0, n = 0;
    for (const auto& c : E.at("tvDeal").at("categories")) {
        g += c.at("chance").get<double>() * (c.at("band")[0].get<double>() + c.at("band")[1].get<double>()) / 2.0;
        n += c.at("chance").get<double>();
    }
    return n > 0 ? g / n : 0.0;
}

std::vector<CapPathSeason> cap_model_run(const Json& E, std::uint64_t seed, int seasons, std::vector<int>* dealLengths)
{
    Rng r(seed, Rng::hash("cap-model-run") | 1u);
    std::vector<CapPathSeason> out;
    const auto& L = E.at("tvDeal").at("seasonsLeft");
    int dealEnd = r.range(L[0].get<int>(), L[1].get<int>()) - 1; // the running deal's last season (0 = the first)
    std::string last = "normal";
    for (int y = 0; y < seasons; ++y) {
        CapPathSeason s;
        s.type = draw_year_type(E, last, r);
        last = s.type;
        double g = draw_base_growth(E, s.type, r);
        if (y == dealEnd + 1) {
            const TvDraw d = draw_tv_deal(E, 0, r);
            s.tvCategory = d.category;
            g += d.jump;
            const int len = draw_deal_length(E, r);
            if (dealLengths) dealLengths->push_back(len);
            dealEnd = y + len - 1;
        }
        s.growth = std::max(0.0, g);
        out.push_back(s);
    }
    return out;
}

// ------------------------------------------------------------------ the league
double price_index(const World& w, int season)
{
    const CapEconomy& ce = w.capEco;
    const double hist = w.businessData.contains("capEconomy") ? EC(w).value("historyGrowth", 0.06) : 0.06;
    if (!ce.ready || ce.index.empty()) return std::pow(1.0 + hist, season - w.figures.baseSeason);
    if (auto it = ce.index.find(season); it != ce.index.end()) return it->second;
    if (season < ce.index.begin()->first) return ce.index.begin()->second / std::pow(1.0 + hist, ce.index.begin()->first - season);
    const auto& [last, v] = *ce.index.rbegin();
    const double g = fixed_model(w) ? fixed_growth(w) : expected_base_growth(EC(w));
    return v * std::pow(1.0 + g, season - last); // seasons not announced: the expected base growth
}

double tv_factor(const World& w, int season)
{
    const CapEconomy& ce = w.capEco;
    if (!ce.ready || ce.tvFactor.empty()) return 1.0;
    if (auto it = ce.tvFactor.find(season); it != ce.tvFactor.end()) return it->second;
    if (season < ce.tvFactor.begin()->first) return ce.tvFactor.begin()->second;
    double f = ce.tvFactor.rbegin()->second;
    for (int y = ce.tvFactor.rbegin()->first + 1; y <= season; ++y)
        if (tv_jump_in(w, y)) f *= 1.0 + ce.tv.jump * EC(w).at("tvDeal").value("revenueScale", 1.3);
    return f;
}

double league_tv_money_m(const World& w, int season) { return w.businessData.at("tvM").get<double>() * price_index(w, season) * tv_factor(w, season); }

bool tv_jump_in(const World& w, int season)
{
    const CapEconomy& ce = w.capEco;
    if (!ce.ready) return false;
    if (auto it = ce.seasons.find(season); it != ce.seasons.end() && !it->second.tvCategory.empty()) return true;
    return ce.tv.status == "signed" && ce.tv.end + 1 == season && ce.tv.jump > 0;
}

Money cap_projection(const World& w, int season)
{
    const CapEconomy& ce = w.capEco;
    if (!ce.ready || w.capBySeason.empty()) {
        // before the economy starts (and in tools without a league year): today's rule
        if (!w.capBySeason.empty() && w.capBySeason.begin()->first < season) {
            auto last = w.capBySeason.lower_bound(season);
            --last;
            return round_cap(static_cast<double>(last->second) * std::pow(1.0 + w.rules.leagueAndCap.capGrowthPercent / 100.0, season - last->first));
        }
        return formula_cap(w, season);
    }
    if (season < w.capBySeason.begin()->first) return formula_cap(w, season);
    auto last = w.capBySeason.lower_bound(season);
    --last;
    double c = static_cast<double>(last->second);
    const double eb = fixed_model(w) ? fixed_growth(w) : expected_base_growth(EC(w));
    const double ej = expected_tv_jump(EC(w));
    for (int y = last->first + 1; y <= season; ++y) {
        auto s = ce.seasons.find(y);
        double g = eb;
        if (s != ce.seasons.end() && s->second.lo > 0 && y == last->first + 1) {
            c = (static_cast<double>(s->second.lo) + static_cast<double>(s->second.hi)) / 2.0; // the December range's midpoint
            continue;
        }
        if (!fixed_model(w)) {
            if (tv_jump_in(w, y)) g += ce.tv.jump;
            else if ((ce.tv.status == "talks" || ce.tv.status == "running") && ce.tv.end + 1 == y) g += ej; // a new deal due: its expected jump
        }
        c = static_cast<double>(round_cap(c * (1.0 + g)));
    }
    return round_cap(c);
}

CapRange public_cap_range(const World& w, int season)
{
    CapRange r;
    if (auto it = w.capBySeason.find(season); it != w.capBySeason.end() && (!w.capEco.ready || w.capEco.seasons.count(season) == 0 || w.capEco.seasons.at(season).announced)) {
        r.lo = r.hi = it->second;
        return r;
    }
    if (auto s = w.capEco.seasons.find(season); s != w.capEco.seasons.end() && s->second.lo > 0) {
        r.lo = s->second.lo;
        r.hi = s->second.hi;
        return r;
    }
    // further out: wide (the year types' whole spread a season, around the projection)
    const Money mid = cap_projection(w, season);
    int ahead = 1;
    if (!w.capBySeason.empty()) ahead = std::max(1, season - w.capBySeason.rbegin()->first);
    double spread = 0.05 * ahead;
    if (w.capEco.ready && !fixed_model(w)) {
        const Json& T = EC(w).at("yearTypes");
        spread = (T.at("big").at("band")[1].get<double>() - T.at("flat").at("band")[0].get<double>()) / 2.0 * std::sqrt(static_cast<double>(ahead));
    } else if (fixed_model(w)) spread = 0.0;
    r.lo = round_cap(static_cast<double>(mid) * (1.0 - spread));
    r.hi = round_cap(static_cast<double>(mid) * (1.0 + spread));
    return r;
}

std::string cap_best_rater(const World& w, const std::string& team, double* rating)
{
    double best = 0;
    std::string who;
    const std::size_t k = static_cast<std::size_t>(w.sd.rating("cap_management"));
    for (const auto& st : w.st.staff)
        if (st.teamId == team && (st.role == "General manager" || st.role == "Assistant GM" || st.role == "President of business operations") && k < st.ratings.size() &&
            st.ratings[k] > best) {
            best = st.ratings[k];
            who = st.role;
        }
    if (rating) *rating = who.empty() ? 10.0 : best;
    return who;
}

CapRange staff_cap_range(const World& w, const std::string& team, int season)
{
    const CapRange pub = public_cap_range(w, season);
    if (pub.lo == pub.hi) return pub;
    if (auto t = w.capEco.staffRange.find(team); t != w.capEco.staffRange.end())
        if (auto s = t->second.find(season); s != t->second.end()) return {s->second.first, s->second.second};
    // no December read yet: the staff narrow the wide range by their rating around the public projection
    double rating = 10;
    cap_best_rater(w, team, &rating);
    const Json& SR = EC(w).at("staffRange");
    const double f = SR.value("narrowBest", 0.33) + (1.0 - SR.value("narrowBest", 0.33)) * (20.0 - rating) / 19.0;
    const double mid = (static_cast<double>(pub.lo) + static_cast<double>(pub.hi)) / 2.0, half = (static_cast<double>(pub.hi) - static_cast<double>(pub.lo)) / 2.0 * f;
    return {round_cap(mid - half), round_cap(mid + half)};
}

Money planning_cap(const World& w, const std::string& team, int season)
{
    if (!w.capEco.ready) return league_cap(w, season);
    const CapRange r = staff_cap_range(w, team, season);
    if (r.lo == r.hi) return r.lo;
    double ag = 10;
    if (auto it = w.teams.find(team); it != w.teams.end()) ag = it->second.philosophy.get("aggressive");
    const double t = std::clamp((ag - 1.0) / 19.0, 0.0, 1.0);
    const double mid = (static_cast<double>(r.lo) + static_cast<double>(r.hi)) / 2.0;
    return round_cap(static_cast<double>(r.lo) + t * (mid - static_cast<double>(r.lo)));
}

std::string cap_outlook(const World& w, const std::string& team, int season)
{
    const CapEconomy& ce = w.capEco;
    if (!ce.ready || fixed_model(w)) return "normal";
    if (tv_jump_in(w, season)) return "big";
    if (auto s = ce.seasons.find(season); s != ce.seasons.end() && s->second.announced) return s->second.type;
    const Json& P = EC(w).at("planning");
    const Money prev = league_cap(w, season - 1);
    const CapRange r = staff_cap_range(w, team, season);
    const double g = (static_cast<double>(r.lo) + static_cast<double>(r.hi)) / 2.0 / static_cast<double>(std::max<Money>(1, prev)) - 1.0;
    if (ce.seasons.count(season) == 0 || ce.seasons.at(season).lo == 0) return "normal"; // no December read yet
    if (g < P.value("flatBelow", 0.025)) return "flat";
    if (g >= P.value("bigFrom", 0.07)) return "big";
    return "normal";
}

double planned_cap_growth(const World& w, const std::string& team, int from, int years)
{
    if (years <= 1) return 0.0;
    const Money a = team.empty() ? league_cap(w, from) : (from <= cap_season(w) ? league_cap(w, from) : planning_cap(w, team, from));
    const int to = from + years - 1;
    const Money b = team.empty() ? league_cap(w, to) : planning_cap(w, team, to);
    if (a <= 0 || b <= 0) return 0.0;
    return std::pow(static_cast<double>(b) / static_cast<double>(a), 1.0 / (years - 1)) - 1.0;
}

void cap_economy_new_league_year(World& w, int season)
{
    CapEconomy& ce = w.capEco;
    const Json& E = EC(w);
    if (!ce.ready) {
        ce.ready = true;
        ce.model = w.rules.leagueAndCap.capGrowthModel; // locks at save start
        ce.index[season] = std::pow(1.0 + E.value("historyGrowth", 0.06), season - w.figures.baseSeason);
        ce.tvFactor[season] = 1.0;
        if (!w.capBySeason.count(season)) w.capBySeason[season] = formula_cap(w, season);
        CapSeason& cs = ce.seasons[season];
        cs.type = "normal";
        cs.base = cs.growth = w.rules.leagueAndCap.capGrowthPercent / 100.0;
        cs.announced = true;
        // the running TV deal: 1-8 seasons left, so the first jump comes at a different time in every save
        Rng r(w.seed ^ Rng::hash("tv-deal-start"), Rng::hash("tv-deal") | 1u);
        const auto& L = E.at("tvDeal").at("seasonsLeft");
        const int left = r.range(L[0].get<int>(), L[1].get<int>());
        const int len = std::max(left, draw_deal_length(E, r));
        ce.tv.end = season + left - 1;
        ce.tv.start = ce.tv.end - len + 1;
        ce.tv.status = "running";
        ce.deals.push_back({{"start", ce.tv.start}, {"end", ce.tv.end}, {"category", "running"}, {"jump", 0.0}});
        if (ce.tv.end == season) sign_next_deal(w, season, true); // its successor was agreed before the save
        else if (ce.tv.end == season + 1) {
            ce.tv.status = "talks";
            ce.tv.talksDay = w.today;
            league_event(w, "tv_talks", "TV talks are open (the league's deal ends after " + std::to_string(ce.tv.end) + ")", {{"dealEnds", ce.tv.end}}, season);
        }
        return;
    }
    // a new deal starts this season
    if (ce.tv.status == "signed" && ce.tv.end + 1 == season) {
        ce.deals.push_back({{"start", season}, {"end", season + ce.tv.nextLength - 1}, {"category", ce.tv.category}, {"jump", ce.tv.jump}});
        ce.tv.start = season;
        ce.tv.end = season + ce.tv.nextLength - 1;
        ce.tv.status = "running";
        ce.tv.signDay = ce.tv.talksDay = -1;
    }
    // talks open the league year before the deal's last season
    if (ce.tv.status == "running" && ce.tv.end == season + 1) {
        ce.tv.status = "talks";
        ce.tv.talksDay = w.today;
        ce.tv.signDay = -1;
        league_event(w, "tv_talks", "TV talks are open (the league's deal ends after " + std::to_string(ce.tv.end) + ")", {{"dealEnds", ce.tv.end}}, season);
        w.log_tx("", "tv_talks", "", "TV talks open: the deal ends after " + std::to_string(ce.tv.end));
    }
    // the soak: seasons before and after a TV jump
    if (tv_jump_in(w, season + 1)) seat_count(w, "cap:seasonBeforeJump");
    if (auto prev = ce.seasons.find(season - 1); prev != ce.seasons.end() && !prev->second.tvCategory.empty()) seat_count(w, "cap:seasonAfterJump");
    // a league year that began without its cap day (a save from before #17): set it now
    if (!w.capBySeason.count(season)) w.capBySeason[season] = cap_projection(w, season);
    if (!ce.index.count(season)) ce.index[season] = price_index(w, season);
    if (!ce.tvFactor.count(season)) ce.tvFactor[season] = tv_factor(w, season);
}

void cap_economy_daily(World& w)
{
    CapEconomy& ce = w.capEco;
    if (!ce.ready || ce.tv.status != "talks") return;
    const int s = w.year.season;
    if (ce.tv.signDay < 0) {
        const Json& from = EC(w).at("tvDeal").at("signFrom");
        const int open = day_number(s, from[0].get<int>(), from[1].get<int>());
        if (w.today < open) return;
        const int capDay = w.year.day_of("cap_day");
        Rng r(w.seed ^ Rng::hash("tv-sign-day/" + std::to_string(ce.tv.end)), Rng::hash("tv-deal") | 1u);
        ce.tv.signDay = std::max(w.today, std::min(capDay - 1, open + r.below(std::max(1, capDay - open))));
    }
    if (w.today >= ce.tv.signDay) sign_next_deal(w, s, false);
}

void cap_economy_december(World& w)
{
    CapEconomy& ce = w.capEco;
    if (!ce.ready) return;
    const int s = w.year.season, y = s + 1;
    const Money now = league_cap(w, s);
    CapSeason& cs = ce.seasons[y];
    const Json& E = EC(w);
    double tv = 0;
    if (fixed_model(w)) {
        cs.type = "";
        cs.base = fixed_growth(w);
        cs.lo = cs.hi = round_cap(static_cast<double>(now) * (1.0 + cs.base));
    } else {
        Rng r(w.seed ^ Rng::hash("cap-year/" + std::to_string(y)), Rng::hash("cap-year") | 1u);
        const auto prev = ce.seasons.find(s);
        cs.type = draw_year_type(E, prev == ce.seasons.end() ? "normal" : prev->second.type, r);
        cs.base = draw_base_growth(E, cs.type, r);
        tv = tv_jump_in(w, y) ? ce.tv.jump : 0.0;
        const Json& band = E.at("yearTypes").at(cs.type).at("band");
        const double lm = E.value("localTermMax", 0.015);
        cs.lo = std::max(now, round_cap(static_cast<double>(now) * (1.0 + std::max(0.0, band[0].get<double>() + tv - lm))));
        cs.hi = round_cap(static_cast<double>(now) * (1.0 + band[1].get<double>() + tv + lm));
        // each club's staff read: narrower by the best cap management, a little off-centre
        const Json& SR = E.at("staffRange");
        for (const auto& t : w.L.teams) {
            double rating = 10;
            cap_best_rater(w, t.id, &rating);
            const double weak = std::clamp((20.0 - rating) / 19.0, 0.0, 1.0);
            const double width = static_cast<double>(cs.hi - cs.lo) * (SR.value("narrowBest", 0.33) + (1.0 - SR.value("narrowBest", 0.33)) * weak);
            Rng tr(w.seed ^ Rng::hash("cap-staff/" + t.id + "/" + std::to_string(y)), Rng::hash("cap-staff") | 1u);
            double centre = static_cast<double>(now) * (1.0 + cs.base + tv) + tr.gauss(0.0, SR.value("biasSd", 0.12)) * static_cast<double>(cs.hi - cs.lo) * weak;
            double lo = centre - width / 2.0, hi = centre + width / 2.0;
            if (lo < static_cast<double>(cs.lo)) { hi += static_cast<double>(cs.lo) - lo; lo = static_cast<double>(cs.lo); }
            if (hi > static_cast<double>(cs.hi)) { lo -= hi - static_cast<double>(cs.hi); hi = static_cast<double>(cs.hi); }
            ce.staffRange[t.id][y] = {round_cap(std::max(lo, static_cast<double>(cs.lo))), round_cap(hi)};
        }
    }
    std::string text = "The league's cap projection for " + std::to_string(y) + ": " + money_m(cs.lo) + (cs.hi != cs.lo ? "-" + money_m(cs.hi) : "");
    if (tv > 0) text += " (with the new TV deal)";
    league_event(w, "cap_projection", text, {{"forSeason", y}, {"lo", cs.lo}, {"hi", cs.hi}, {"cap", (cs.lo + cs.hi) / 2}, {"tv", tv > 0}});
}

void cap_economy_cap_day(World& w)
{
    CapEconomy& ce = w.capEco;
    if (!ce.ready) return;
    const int s = w.year.season, y = s + 1;
    if (ce.seasons[y].lo == 0 && !fixed_model(w)) cap_economy_december(w); // a save that missed December
    CapSeason& cs = ce.seasons[y];
    const Money now = league_cap(w, s);
    const Json& E = EC(w);
    if (fixed_model(w)) {
        cs.base = cs.growth = fixed_growth(w);
    } else {
        // the local term: last season's league local revenue against the index
        double last = 0, before = 0;
        int sl = -1, sb = -1;
        for (const auto& t : w.L.teams) {
            const auto& h = w.teams.at(t.id).business.history;
            if (h.size() < 2) continue;
            last += h.back().revenue() - h.back().tvM;
            before += h[h.size() - 2].revenue() - h[h.size() - 2].tvM;
            sl = h.back().season;
            sb = h[h.size() - 2].season;
        }
        cs.local = 0;
        if (last > 0 && before > 0 && sl > sb) {
            const double ig = price_index(w, sl) / price_index(w, sb) - 1.0;
            cs.local = std::clamp((last / before - 1.0 - ig) * E.value("localWeight", 0.3), -E.value("localTermMax", 0.015), E.value("localTermMax", 0.015));
        }
        cs.tv = tv_jump_in(w, y) ? ce.tv.jump : 0.0;
        if (cs.tv > 0) cs.tvCategory = ce.tv.category;
        cs.growth = std::max(0.0, cs.base + cs.local + cs.tv); // the cap never falls
    }
    const Money cap = std::max(now, round_cap(static_cast<double>(now) * (1.0 + cs.growth)));
    w.capBySeason[y] = cap;
    cs.announced = true;
    ce.index[y] = price_index(w, s) * (1.0 + cs.base);
    ce.tvFactor[y] = tv_factor(w, s) * (cs.tv > 0 ? 1.0 + cs.tv * E.at("tvDeal").value("revenueScale", 1.3) : 1.0);
    for (auto& [team, by] : ce.staffRange) by.erase(y);
    const double g = static_cast<double>(cap) / static_cast<double>(std::max<Money>(1, now)) - 1.0;
    std::string text = "The " + std::to_string(y) + " salary cap is set: " + money_m(cap);
    if (!cs.type.empty()) text += " - a " + type_label(w, cs.type) + " year";
    text += " (" + pct(g) + (cs.tv > 0 ? ", with the new TV deal" : "") + ")";
    league_event(w, "cap_day", text, {{"forSeason", y}, {"cap", cap}, {"type", cs.type}, {"growth", g}, {"base", cs.base}, {"local", cs.local}, {"tv", cs.tv}});
    w.log_tx("", "cap_set", "", text);
}

// ------------------------------------------------------------------ the cash floor
FloorTracker floor_tracker(const World& w, const std::string& team)
{
    FloorTracker f;
    const auto& lc = w.rules.leagueAndCap;
    const int s = cap_season(w);
    const auto [first, last] = cap_floor_block(w, s);
    f.first = first;
    f.last = last;
    const TeamCap& tc = w.teams.at(team).cap;
    double floor = 0, toDate = 0;
    for (int y = std::max(first, w.figures.baseSeason); y <= last; ++y) {
        const double part = static_cast<double>(league_cap(w, y)) * lc.capFloorPercent / 100.0;
        floor += part;
        if (y <= s) toDate += part;
        if (y < s)
            if (auto it = tc.cash.find(y); it != tc.cash.end()) f.cashSoFar += it->second;
    }
    f.floor = static_cast<Money>(floor);
    Money due = 0;
    if (auto it = tc.cash.find(s); it != tc.cash.end()) due += it->second;
    const double left = pay_left(w);
    for (const auto& [id, c] : w.contracts) {
        if (c.teamId != team) continue;
        if (const ContractYear* y = c.year(s); y && !y->isVoid && !y->option) due += static_cast<Money>(static_cast<double>(y->base) * y->payShare * left);
    }
    f.dueThisSeason = due;
    const int yearsLeft = last - s;
    const Money need = std::max<Money>(0, f.floor - f.cashSoFar - due);
    f.yearlyNeed = yearsLeft > 0 ? need / yearsLeft : need;
    f.pace = toDate > 0 ? static_cast<double>(f.cashSoFar + due) / toDate : 1.0;
    const Json& F = EC(w).at("floor");
    f.word = f.pace >= F.value("onTrack", 1.0) ? "On track" : f.pace >= F.value("behind", 0.93) ? "Behind" : "Short";
    return f;
}

void cap_floor_settle(World& w, int s)
{
    const auto& lc = w.rules.leagueAndCap;
    if (lc.capFloorBlockYears.empty() || s <= lc.capFloorBlockYears.front() || cap_floor_block(w, s).first != s) return;
    const int from = cap_floor_block(w, s - 1).first;
    const Json& F = EC(w).at("floor");
    for (auto& [team, t] : w.teams) {
        Money cash = 0, caps = 0;
        for (int y = std::max(from, w.figures.baseSeason); y < s; ++y) {
            if (auto it = t.cap.cash.find(y); it != t.cap.cash.end()) cash += it->second;
            caps += league_cap(w, y);
        }
        const Money floor = static_cast<Money>(static_cast<double>(caps) * lc.capFloorPercent / 100.0);
        if (cash >= floor || caps <= 0) continue;
        const Money short_ = floor - cash;
        t.business.floorPaidM[s] += static_cast<double>(short_) / 1e6; // the owner pays it, outside the budget
        w.log_tx(team, "cash_floor", "", "short of the " + std::to_string(from) + "-" + std::to_string(s - 1) + " cash floor: the owner paid the players the $" + std::to_string(short_ / 1000) + "K shortfall");
        const double points = 100.0 * static_cast<double>(short_) / static_cast<double>(caps);
        const double hit = std::min(F.value("moneyMax", 12.0), F.value("moneyPerPoint", 2.0) * std::max(0.5, points));
        owner_add_area(w, team, "money", -hit, "Short of the cash floor (he paid it)");
        seat_count(w, "capFloorMiss");
    }
}

// ------------------------------------------------------------------ the export
Json cap_economy_view(const World& w, const std::string& team)
{
    const CapEconomy& ce = w.capEco;
    const int s = cap_season(w);
    Json cols = Json::array();
    for (int y = s - 1; y <= s + 3; ++y) {
        Json c;
        c["season"] = y;
        auto cs = ce.seasons.find(y);
        const bool announced = w.capBySeason.count(y) && (cs == ce.seasons.end() || cs->second.announced);
        if (announced) {
            c["status"] = "announced";
            c["cap"] = league_cap(w, y);
            if (cs != ce.seasons.end() && !cs->second.type.empty() && y > ce.seasons.begin()->first) c["type"] = type_label(w, cs->second.type);
        } else {
            const CapRange pub = public_cap_range(w, y);
            const bool dec = cs != ce.seasons.end() && cs->second.lo > 0;
            c["status"] = dec ? "projected" : "projected, wide";
            c["publicLo"] = pub.lo;
            c["publicHi"] = pub.hi;
            if (!team.empty()) {
                const CapRange st = staff_cap_range(w, team, y);
                c["staffLo"] = st.lo;
                c["staffHi"] = st.hi;
            }
        }
        // the TV marker: a new deal's first season
        if (tv_jump_in(w, y)) c["tv"] = "New TV deal (" + category_label(w, cs != ce.seasons.end() && !cs->second.tvCategory.empty() ? cs->second.tvCategory : ce.tv.category) + ")";
        else if (ce.tv.status == "talks" && ce.tv.end + 1 == y) c["tv"] = "TV talks";
        cols.push_back(c);
    }
    Json v;
    v["columns"] = cols;
    v["model"] = ce.model;
    v["tv"] = {{"start", ce.tv.start}, {"end", ce.tv.end}, {"status", ce.tv.status}};
    if (ce.tv.status == "signed") v["tv"]["next"] = {{"first", ce.tv.end + 1}, {"length", ce.tv.nextLength}, {"category", category_label(w, ce.tv.category)}};
    if (!team.empty() && w.teams.count(team)) {
        double rating = 10;
        const std::string who = cap_best_rater(w, team, &rating);
        v["projectionBy"] = who; // whose rating narrows the range (the Why?); never the number
        const FloorTracker f = floor_tracker(w, team);
        v["floor"] = {{"block", std::to_string(f.first) + "-" + std::to_string(f.last)}, {"floor", f.floor}, {"cashSoFar", f.cashSoFar},
                      {"thisSeason", f.dueThisSeason}, {"yearlyNeed", f.yearlyNeed}, {"word", f.word}};
    }
    return v;
}

} // namespace fmgmt
