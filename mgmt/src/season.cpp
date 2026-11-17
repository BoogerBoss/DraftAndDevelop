#include "footballmgmt/season.h"

#include <cmath>

namespace fmgmt {

PlaceholderModel load_placeholder_model(const DataDir& dir)
{
    const Json j = dir.load("league/placeholder-results.json");
    Problems p("league/placeholder-results.json");
    PlaceholderModel m;
    m.meanPoints = get_num(j, "meanPoints", p);
    m.pointsPerStrength = get_num(j, "pointsPerStrength", p);
    m.touchdownShare = get_num(j, "touchdownShare", p);
    m.twoPointTryChance = get_num(j, "twoPointTryChance", p);
    m.twoPointSuccess = get_num(j, "twoPointSuccess", p);
    m.patSuccess = get_num(j, "patSuccess", p);
    m.safetyChancePerGame = get_num(j, "safetyChancePerGame", p);
    m.altitudeBonusPoints = get_num(j, "altitudeBonusPoints", p);
    m.altitudeThresholdM = get_int(j, "altitudeThresholdM", p);
    m.overtimeChance = get_num(j, "overtimeChance", p);
    m.overtimeTieChance = get_num(j, "overtimeTieChance", p);
    m.placeholderStrengthSd = get_num(j, "placeholderStrengthSd", p);
    if (m.meanPoints < 3 || m.meanPoints > 60) p.add("meanPoints out of range");
    if (m.touchdownShare < 0 || m.touchdownShare > 1) p.add("touchdownShare must be 0–1");
    p.throw_if_any();
    return m;
}

double home_edge_points(const League& L, const PlaceholderModel& m, const std::string& home, const std::string& away, bool neutral)
{
    if (neutral) return 0.0;
    double edge = L.baseHomeEdgePoints + L.tier_for(L.distance_km(home, away)).homeEdgePoints;
    if (L.city_of(home).altitudeM >= m.altitudeThresholdM) edge += m.altitudeBonusPoints;
    return edge;
}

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

int team_points(const PlaceholderModel& m, double expected, Rng& rng, int& tds)
{
    expected = std::max(3.0, expected);
    tds = poisson(rng, expected * m.touchdownShare / 7.0);
    const int fgs = poisson(rng, expected * (1.0 - m.touchdownShare) / 3.0);
    int pts = 3 * fgs;
    for (int i = 0; i < tds; ++i) {
        pts += 6;
        if (rng.chance(m.twoPointTryChance)) pts += rng.chance(m.twoPointSuccess) ? 2 : 0;
        else pts += rng.chance(m.patSuccess) ? 1 : 0;
    }
    if (rng.chance(m.safetyChancePerGame)) pts += 2;
    return pts;
}

Rng game_rng(std::uint64_t seed, int season, const std::string& key)
{
    return Rng(seed ^ Rng::hash("game/" + std::to_string(season) + "/" + key), Rng::hash(key) | 1u);
}

Rng schedule_rng(std::uint64_t seed) { return Rng(seed ^ Rng::hash("schedule")); }

std::vector<GameResult> play_week(const League& L, const PlaceholderModel& m, const Schedule& s, int week,
                                  const std::map<std::string, double>& strength, std::uint64_t seed)
{
    std::vector<GameResult> out;
    for (const auto& g : s.games) {
        if (g.week != week) continue;
        Rng r = game_rng(seed, s.season, g.id);
        const ScoreLine sc = placeholder_score(L, m, strength, g.home, g.away, g.neutral, L.rules.overtime.tiesAllowedRegularSeason, r);
        GameResult res{g.id, g.week, g.home, g.away, sc.home, sc.away};
        res.homeTd = sc.homeTd;
        res.awayTd = sc.awayTd;
        out.push_back(res);
    }
    return out;
}

Bracket play_bracket(const League& L, const PlaceholderModel& m, const Standings& st, int season,
                     const std::map<std::string, double>& strength, std::uint64_t seed)
{
    return run_playoffs(L, st, season, [&](const std::string& h, const std::string& a, bool neutral) {
        Rng r = game_rng(seed, season, "playoff/" + h + "-" + a);
        const ScoreLine sc = placeholder_score(L, m, strength, h, a, neutral, false, r);
        return std::pair<int, int>{sc.home, sc.away};
    });
}

} // namespace

ScoreLine placeholder_score(const League& L, const PlaceholderModel& m, const std::map<std::string, double>& strength,
                            const std::string& home, const std::string& away, bool neutral, bool allowTie, Rng& rng)
{
    auto str = [&](const std::string& t) { auto it = strength.find(t); return it == strength.end() ? 0.0 : it->second; };
    const double edge = home_edge_points(L, m, home, away, neutral);
    const double diff = (str(home) - str(away)) * m.pointsPerStrength + edge;
    ScoreLine sc;
    sc.home = team_points(m, m.meanPoints + diff / 2.0, rng, sc.homeTd);
    sc.away = team_points(m, m.meanPoints - diff / 2.0, rng, sc.awayTd);
    if (sc.home == sc.away && rng.chance(m.overtimeChance)) {
        if (!(allowTie && rng.chance(m.overtimeTieChance))) {
            const double pHome = 1.0 / (1.0 + std::exp(-diff / 7.0));
            const int add = rng.chance(0.75) ? 3 : 6;
            const bool homeScores = rng.chance(pHome);
            (homeScores ? sc.home : sc.away) += add;
            if (add == 6) (homeScores ? sc.homeTd : sc.awayTd) += 1;
        }
    }
    if (sc.home == sc.away && !allowTie) (rng.chance(0.5) ? sc.home : sc.away) += 3;
    return sc;
}

std::map<std::string, double> placeholder_strengths(const League& L, const PlaceholderModel& m, Rng& rngIn)
{
    Rng rng = rngIn.fork("placeholder-strength");
    std::map<std::string, double> s;
    for (const auto& t : L.teams) s[t.id] = round1(clampd(rng.gauss(0, m.placeholderStrengthSd), -3 * m.placeholderStrengthSd, 3 * m.placeholderStrengthSd));
    return s;
}

SeasonResult play_full_season(const League& L, const Tiebreakers& tb, const PlaceholderModel& m, int season,
                              const std::map<std::string, int>& lastFinish, const std::map<std::string, double>& strength, std::uint64_t seed)
{
    SeasonResult r;
    r.season = season;
    r.strength = strength;
    Rng srng = schedule_rng(seed);
    r.schedule = make_schedule(L, season, lastFinish, srng);
    for (int w = 1; w <= r.schedule.weeks; ++w) {
        auto wk = play_week(L, m, r.schedule, w, strength, seed);
        r.results.insert(r.results.end(), wk.begin(), wk.end());
    }
    r.standings = compute_standings(L, r.results, tb, seed ^ Rng::hash("coin/" + std::to_string(season)));
    r.bracket = play_bracket(L, m, r.standings, season, strength, seed);
    r.complete = true;
    return r;
}

std::uint64_t season_hash(const SeasonResult& s)
{
    std::uint64_t h = Rng::hash("season");
    auto add = [&](const std::string& x) { h = Rng::hash(x, h); };
    for (const auto& g : s.results) add(g.gameId + g.home + g.away + std::to_string(g.week) + ":" + std::to_string(g.homeScore) + "-" + std::to_string(g.awayScore));
    for (const auto& t : s.standings.teams) add(t.teamId + std::to_string(t.divRank) + "/" + std::to_string(t.seed) + t.seedReason);
    for (const auto& r : s.bracket.rounds)
        for (const auto& g : r.games) add(r.name + g.home + g.away + std::to_string(g.homeScore) + "-" + std::to_string(g.awayScore));
    add(s.bracket.champion);
    return h;
}

// ------------------------------------------------------------------ runner
SeasonRunner::SeasonRunner(const League& league, const DataDir& dir, std::uint64_t seed)
    : L_(league), C_(load_calendar(dir, league)), TB_(load_tiebreakers(dir)), M_(load_placeholder_model(dir)), rng_(seed), seed_(seed)
{
    now_ = C_.start(L_.firstSeason);
    cur_.season = now_.season;
    strength_ = placeholder_strengths(L_, M_, rng_);
}

void SeasonRunner::start_regular_season()
{
    cur_ = SeasonResult{};
    cur_.season = now_.season;
    cur_.strength = strength_;
    Rng srng = schedule_rng(seed_);
    cur_.schedule = make_schedule(L_, now_.season, lastFinish_, srng);
    playoffRoundsShown_ = 0;
}

void SeasonRunner::arrive(const CalendarState& s)
{
    const Phase& ph = C_.phase(s);
    if (ph.newLeagueYear && s.step == 0) {
        cur_ = SeasonResult{};
        cur_.season = s.season;
    }
    if (ph.id == "regular_season") {
        if (s.step == 0) start_regular_season();
        const auto wk = play_week(L_, M_, cur_.schedule, s.step + 1, cur_.strength, seed_);
        cur_.results.insert(cur_.results.end(), wk.begin(), wk.end());
        if (s.step + 1 == ph.steps) cur_.standings = compute_standings(L_, cur_.results, TB_, seed_ ^ Rng::hash("coin/" + std::to_string(cur_.season)));
    } else if (ph.id == "playoffs") {
        if (s.step == 0) cur_.bracket = play_bracket(L_, M_, cur_.standings, cur_.season, cur_.strength, seed_);
        playoffRoundsShown_ = s.step + 1;
        if (s.step + 1 == ph.steps) {
            cur_.complete = true;
            history_.push_back(cur_);
            lastFinish_ = cur_.standings.division_finish();
        }
    }
    if (onStop) onStop(*this, s);
}

void SeasonRunner::step()
{
    now_ = C_.next(now_);
    arrive(now_);
}

void SeasonRunner::sim_to_next_decision()
{
    now_ = C_.sim_to_next_decision(now_, [&](const CalendarState& s, const std::vector<CalendarEvent>&) { arrive(s); });
}

void SeasonRunner::play_season()
{
    const int season = now_.season;
    const std::size_t before = history_.size();
    for (int guard = 0; guard < C_.steps_per_year() * 2 && history_.size() == before; ++guard) step();
    (void)season;
}

} // namespace fmgmt
