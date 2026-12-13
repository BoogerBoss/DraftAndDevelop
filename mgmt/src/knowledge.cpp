#include "footballmgmt/knowledge.h"
#include "footballmgmt/hot_seat.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/draft.h"
#include "footballmgmt/health.h"
#include "footballmgmt/progression.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/reports.h"
#include "footballmgmt/spring_league.h"
#include "footballmgmt/scout_review.h"

namespace fmgmt {

namespace {

const Json& TR(const World& w) { return w.fog.tracks; }

// How far through the regular season we are (0 before week 1, 1 from the last week): the starter floor rises with TV.
double season_progress(const World& w)
{
    const auto& g = w.year.weekGames;
    if (g.size() < 2) return 0;
    return std::clamp(static_cast<double>(w.today - g.front()) / static_cast<double>(g.back() - g.front()), 0.0, 1.0);
}

bool combine_done(const World& w)
{
    // the combine of the upcoming class is in the winter before its draft
    try {
        const int combine = w.year.day_of("combine");
        const int draft = w.year.day_of("draft");
        return w.today >= combine || w.today >= draft;
    } catch (const DataError&) { return false; }
}

} // namespace

int consensus_rank(const World& w, const std::string& playerId)
{
    struct Cache {
        std::uint64_t w = 0;
        int year = 0, week = -1;
        std::size_t n = 0;
        std::map<std::string, int> rank;
    };
    static thread_local Cache c;
    const int year = w.upcoming_draft_year(), week = w.today / 7;
    if (c.w != w.serial || c.year != year || c.week != week || c.n != w.st.players.size()) {
        c.w = w.serial;
        c.year = year;
        c.week = week;
        c.n = w.st.players.size();
        c.rank.clear();
        for (const auto& e : consensus_board(w)) c.rank[e.playerId] = e.rank;
    }
    auto it = c.rank.find(playerId);
    return it == c.rank.end() ? 0 : it->second;
}

bool on_team(const Player& p, const std::string& team)
{
    return !team.empty() && p.teamId == team && (p.status == Status::Roster || p.status == Status::PracticeSquad || p.status == Status::Reserve);
}

namespace {
double public_floor_base(const World& w, const Player& p, int track)
{
    const Json& F = TR(w).at("floors");
    if (p.status == Status::DraftProspect) {
        const int rank = consensus_rank(w, p.id);
        if (track == TrFootball) {
            const Json& f = F.at("football");
            if (p.international || p.bg.newToGame) return f.value("prospectUnknown", 5.0);
            if (rank > 0 && rank <= 32) return f.value("prospectR1", 40.0);
            if (rank > 0 && rank <= 128) return f.value("prospectR2to4", 25.0);
            return f.value("prospectLate", 10.0);
        }
        if (track == TrCharacter) return rank > 0 && rank <= 32 ? F.at("character").value("prospectR1", 10.0) : F.at("character").value("prospect", 5.0);
        const int invitees = TR(w).at("sources").value("combineInvitees", 300);
        if (rank > 0 && rank <= invitees && p.classYear == w.upcoming_draft_year() && combine_done(w)) return F.at("medical").value("combineInvitee", 50.0);
        return F.at("medical").value("prospect", 0.0);
    }
    const bool star = p.overall >= 85;
    if (track == TrFootball) {
        const Json& f = F.at("football");
        if (p.yearsPro == 0) { // a rookie: by the round he went in (the draft is on TV)
            const auto it = w.files.find(p.id);
            const int round = it == w.files.end() ? 0 : it->second.draftRound;
            if (round == 1) return f.value("rookieR1", 60.0);
            if (round >= 2 && round <= 3) return f.value("rookieR2to3", 50.0);
            if (round >= 4) return f.value("rookieR4to7", 40.0);
            return f.value("rookieUndrafted", 25.0);
        }
        if (star) return f.value("star", 90.0);
        const bool starter = p.snapsLastSeason >= 500;
        if (starter && p.yearsPro >= 3) return f.value("established", 80.0);
        if (starter) {
            const Json& s = f.at("starter");
            return s[0].get<double>() + (s[1].get<double>() - s[0].get<double>()) * season_progress(w);
        }
        return f.value("backup", 40.0);
    }
    if (track == TrCharacter) return star ? F.at("character").value("star", 35.0) : F.at("character").value("pro", 20.0);
    return F.at("medical").value("pro", 25.0);
}
} // namespace

double public_floor(const World& w, const Player& p, int track)
{
    const double base = public_floor_base(w, p, track);
    if (track != TrFootball || p.status == Status::DraftProspect) return base;
    // #84: spring league tape this league year raises every team's read (as FLA tape does)
    const int games = spring_games_this_year(w, p);
    if (games <= 0) return base;
    const Json& S = w.dir.cached("league/spring.json");
    return std::max(base, std::min(S.value("tapeMax", 50.0), S.value("tapeBase", 30.0) + S.value("tapePerGame", 2.0) * games));
}

const Known* known_of(const World& w, const std::string& team, const std::string& playerId)
{
    auto t = w.know.find(team);
    if (t == w.know.end()) return nullptr;
    auto it = t->second.find(playerId);
    return it == t->second.end() ? nullptr : &it->second;
}

Known& known(World& w, const std::string& team, const std::string& playerId) { return w.know[team][playerId]; }

double known_pct(const World& w, const std::string& team, const Player& p, int track)
{
    const Known* k = known_of(w, team, p.id);
    const double mine = k ? k->pct[static_cast<std::size_t>(track)] : 0.0;
    double v = on_team(p, team) && k ? mine : std::max(public_floor(w, p, track), mine);
    if (track == TrMedical && !(k && k->physical)) v = std::min(v, w.fog.medicalCap);
    return std::clamp(v, 0.0, 100.0);
}

void knowledge_gain(World& w, const std::string& team, const Player& p, const std::array<double, 3>& gain, const std::string& scoutId)
{
    if (team.empty()) return;
    const bool own = on_team(p, team);
    Known& k = known(w, team, p.id);
    for (int t = 0; t < 3; ++t) {
        const double g = gain[static_cast<std::size_t>(t)];
        if (g <= 0) continue;
        const double from = own ? k.pct[static_cast<std::size_t>(t)] : std::max(public_floor(w, p, t), k.pct[static_cast<std::size_t>(t)]);
        k.pct[static_cast<std::size_t>(t)] = std::min(100.0, from + g);
    }
    if (!scoutId.empty()) {
        k.scout = scoutId;
        ++k.weeks;
    }
}

void knowledge_join(World& w, const std::string& team, const Player& p)
{
    // what this team had on him the day before he joined (as another team's player)
    const Known* before = known_of(w, team, p.id);
    double fb = public_floor(w, p, TrFootball);
    if (before) fb = std::max(fb, before->pct[TrFootball]);
    Known& k = known(w, team, p.id);
    k.arrivalBand = others_half_width(w.fog, fb);
    for (int t = 0; t < 3; ++t) k.pct[static_cast<std::size_t>(t)] = std::max(k.pct[static_cast<std::size_t>(t)], public_floor(w, p, t));
    k.physical = true; // your physical (#36 section 3)
    k.pct[TrMedical] = 100;
    w.file(p.id).knownTeam = team;
}

void knowledge_daily(World& w)
{
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || p.status == Status::DraftProspect || p.status == Status::Retired) continue;
        if (!on_team(p, p.teamId)) continue;
        auto f = w.files.find(p.id);
        if (f != w.files.end() && f->second.knownTeam == p.teamId) continue;
        knowledge_join(w, p.teamId, p);
    }
}

void knowledge_init(World& w)
{
    for (const auto& p : w.st.players) {
        if (!on_team(p, p.teamId)) continue;
        knowledge_join(w, p.teamId, p);
        if (p.yearsWithTeam >= 1) { // a year or more with you: fully known (#25: he reaches 100 after a year)
            Known& k = known(w, p.teamId, p.id);
            k.pct = {100, 100, 100};
        }
    }
}

void knowledge_new_league_year(World& w)
{
    const Json& F = TR(w).at("fall");
    const double fall[3] = {F.value("football", 25.0), F.value("character", 10.0), F.value("medical", 25.0)};
    const double moved = F.value("movedExtra", 10.0);
    for (auto& [team, players] : w.know) {
        for (auto it = players.begin(); it != players.end();) {
            const Player* p = w.player(it->first);
            if (!p || p->status == Status::Retired) { it = players.erase(it); continue; }
            Known& k = it->second;
            if (!on_team(*p, team) && p->status != Status::DraftProspect) { // the coming class is still being scouted: no fall
                const auto f = w.files.find(p->id);
                const bool changed = f != w.files.end() && !f->second.knownTeam.empty() && p->teamId != f->second.knownTeam;
                for (int t = 0; t < 3; ++t)
                    k.pct[static_cast<std::size_t>(t)] = std::max(0.0, k.pct[static_cast<std::size_t>(t)] - fall[t] - (changed && t != TrCharacter ? moved : 0.0));
                k.physical = false; // new injuries possible: your old physical no longer covers him
            }
            ++it;
        }
    }
}

std::string knowledge_phase(const World& w)
{
    try {
        const int p1 = w.year.day_of("offseason_phase1"), summer = w.year.day_of("summer"), camp = w.year.day_of("rookies_report");
        const int first = w.year.weekGames.empty() ? camp + 50 : w.year.weekGames.front(), end = w.year.day_of("season_end");
        if (w.today >= p1 && w.today < summer) return "programme";
        if (w.today >= camp && w.today < first) return "camp";
        if (w.today >= first && w.today <= end) return "season";
    } catch (const DataError&) {}
    return "";
}

void knowledge_week(World& w)
{
    const std::string phase = knowledge_phase(w);
    if (phase.empty()) return;
    const Json& O = TR(w).at("own");
    for (auto& p : w.st.players) {
        if (!on_team(p, p.teamId)) continue;
        const bool hurt = w.injured(p);
        double fb = 0, ch = 0;
        if (phase == "programme") {
            if (hurt) continue;
            fb = O.value("offseasonFootball", 1.5);
            band_narrow(w, p.teamId, p, w.fog.bands.offseasonExposure); // #25: programme weeks at the facility count 0.5
        } else if (phase == "camp") {
            const double e = hurt ? 0.0 : 1.0;
            fb = O.value("campFootball", 8.0) * e;
            ch = O.value("campCharacter", 6.0) * e;
        } else {
            const auto f = w.files.find(p.id);
            const double e = hurt ? 0.0 : (f != w.files.end() && f->second.lastGameShare > 0 ? 1.0 : 0.6);
            fb = O.value("seasonFootball", 3.0) * e;
            ch = O.value("seasonCharacter", 2.0) * e;
        }
        if (fb > 0 || ch > 0) knowledge_gain(w, p.teamId, p, {fb, ch, 0});
    }
}

void knowledge_meeting(World& w)
{
    const double m = TR(w).at("own").value("meeting", 10.0);
    for (const auto& p : w.st.players)
        if (on_team(p, p.teamId)) knowledge_gain(w, p.teamId, p, {0, m, 0});
}

namespace {

// A team's director's judging (overall: athleticism, technique, mental; Projection for potential), cached per week.
std::pair<double, double> director_judging(const World& w, const std::string& team)
{
    struct Cache {
        std::uint64_t w = 0;
        int week = -1;
        std::map<std::string, std::pair<double, double>> byTeam;
    };
    static thread_local Cache c;
    if (c.w != w.serial || c.week != w.today / 7) {
        c.w = w.serial;
        c.week = w.today / 7;
        c.byTeam.clear();
        for (const auto& s : w.st.staff)
            if (s.role == "Director of player personnel" && !c.byTeam.count(s.teamId)) {
                const ScoutSkills k = scout_skills(w.sd, s);
                c.byTeam[s.teamId] = {(k.athleticism + k.technique + k.mental) / 3.0, k.potential};
            }
    }
    auto it = c.byTeam.find(team);
    return it == c.byTeam.end() ? std::pair<double, double>{10.0, 10.0} : it->second;
}

} // namespace

int shown_overall(const World& w, const Player& p)
{
    if (w.userTeam.empty() || w.fogOff) return p.overall;
    if (p.teamId == w.userTeam) return static_cast<int>(std::lround(season_band(w, w.userTeam, p).first));
    return static_cast<int>(std::lround(believed(w, w.userTeam, p).overall));
}

int shown_potential(const World& w, const Player& p)
{
    if (w.userTeam.empty() || w.fogOff) return p.overallPotential;
    return static_cast<int>(std::lround(believed(w, w.userTeam, p).potential));
}

std::pair<int, int> own_overall_range(const World& w, const std::string& team, const Player& p)
{
    if (w.fogOff) return {p.overall, p.overall};
    const auto [centre, half] = season_band(w, team, p);
    return {std::clamp(static_cast<int>(std::lround(centre - half)), 0, 99), std::clamp(static_cast<int>(std::lround(centre + half)), 0, 99)};
}

std::pair<int, int> own_potential_range(const World& w, const std::string& team, const Player& p)
{
    if (w.fogOff) return {static_cast<int>(p.overallPotential), static_cast<int>(p.overallPotential)};
    const double centre = believed(w, team, p).potential;
    const double half = potential_width(w.fog, p, known_pct(w, team, p, TrFootball), true, false) / 2.0;
    const int lo = std::max(own_overall_range(w, team, p).first, static_cast<int>(std::lround(centre - half)));
    return {std::clamp(lo, 0, 99), std::clamp(std::max(lo, static_cast<int>(std::lround(centre + half))), 0, 99)};
}

std::string range_text(std::pair<int, int> r)
{
    return r.first == r.second ? std::to_string(r.first) : std::to_string(r.first) + "-" + std::to_string(r.second);
}

std::string shown_overall_text(const World& w, const Player& p)
{
    if (!w.userTeam.empty() && p.teamId == w.userTeam) return range_text(own_overall_range(w, w.userTeam, p));
    return std::to_string(shown_overall(w, p));
}

std::string shown_potential_text(const World& w, const Player& p)
{
    if (!w.userTeam.empty() && p.teamId == w.userTeam) return range_text(own_potential_range(w, w.userTeam, p));
    return std::to_string(shown_potential(w, p));
}

std::string read_development_label(const World& w, const std::string& team, const Player& p)
{
    if (team.empty() || w.fogOff) return development_label(w.pd, w.gen.prog, p);
    const Belief b = believed(w, team, p);
    const int gap = static_cast<int>(std::lround(b.potential)) - static_cast<int>(std::lround(b.overall));
    return development_label(w.pd, w.gen.prog, p, gap);
}

double public_overall(const World& w, const Player& p)
{
    if (w.fogOff) return p.overall;
    const FogSettings& fs = w.fog;
    const double floor = public_floor(w, p, TrFootball);
    const KeyedNoise kn{w.seed ^ Rng::hash("belief/public/" + std::to_string(w.year.season))};
    const double sd = others_half_width(fs, floor) * 0.5 * (fs.skillHigh - 0.5 * fs.skillSpan); // an average judge (10 of 20)
    return std::clamp(p.overall + kn.gauss(p.id + "/o") * sd, 0.0, 99.0);
}

bool seen_as_star(const World& w, const std::string& team, const Player& p)
{
    return (team.empty() ? public_overall(w, p) : believed(w, team, p).overall) >= 85.0 - 1e-9;
}

Belief believed(const World& w, const std::string& team, const Player& p)
{
    Belief b{static_cast<double>(p.overall), p.overallPotential};
    if (team.empty() || w.fogOff) return b; // #62: the referee's fog-off view
    const FogSettings& fs = w.fog;
    const double fb = known_pct(w, team, p, TrFootball) / 100.0;
    const KeyedNoise kn{w.seed ^ Rng::hash("belief/" + team + "/" + std::to_string(w.year.season))};
    const auto [judge, projection] = director_judging(w, team);
    const double zo = kn.gauss(p.id + "/o"), zp = kn.gauss(p.id + "/p");
    if (on_team(p, team)) {
        // his seasonal band's centre (#25 section 2; health.h): leaning toward last year's overall until it narrows
        const auto band = season_band(w, team, p);
        b.overall = band.first;
        b.overallSd = 0; // your own players: no discount (the band is what your staff show, not a reason to doubt him)
    } else {
        // inside the band the team would show (#25 section 3): half its half-width, by the director's judging. The
        // new-year reset (Rob 2026-12-07): leaning toward last year's overall like his own team's band from the new
        // league year, wider from the offseason programme, fading with his games this season (an offseason change is
        // hidden from everyone)
        const Json& SB = w.healthData.at("seasonBands");
        const double open = others_new_year_open(w, team, p);
        const double last = p.prevOverall > 0 ? p.prevOverall : p.overall;
        b.overallSd = others_half_width(fs, fb * 100.0) * 0.5 * (fs.skillHigh - judge / 20.0 * fs.skillSpan) * (1.0 + others_new_year_widen(w) * open);
        b.overall = p.overall + SB.value("othersLean", 1.0) * open * (last - p.overall) + zo * b.overallSd;
    }
    // potential: a quarter of the band the team would show (its width comes from his years and the %, #25 section 4),
    // by the judge's Projection: tight on an established veteran, loose on an unknown youngster
    const bool own = on_team(p, team);
    const double pw = potential_width(fs, p, std::max(1.0, fb * 100.0), own, false);
    const double psd = pw / 4.0 * (fs.skillHigh - projection / 20.0 * fs.skillSpan);
    b.potential = p.overallPotential + zp * psd;
    b.potentialSd = own ? 0.0 : psd;
    b.overall = std::clamp(b.overall, 0.0, 99.0);
    b.potential = std::clamp(std::max(b.potential, b.overall - 3.0), 0.0, 99.0);
    return b;
}

double normal_quantile(double q)
{
    // Acklam's rational approximation (relative error under 1.2e-9); deterministic, no library maths beyond log/sqrt
    q = std::clamp(q, 1e-9, 1.0 - 1e-9);
    static const double a[6] = {-3.969683028665376e+01, 2.209460984245205e+02, -2.759285104469687e+02, 1.383577518672690e+02, -3.066479806614716e+01, 2.506628277459239e+00};
    static const double b[5] = {-5.447609879822406e+01, 1.615858368580409e+02, -1.556989798598866e+02, 6.680131188771972e+01, -1.328068155288572e+01};
    static const double c[6] = {-7.784894002430293e-03, -3.223964580411365e-01, -2.400758277161838e+00, -2.549671010422225e+00, 4.374664141464968e+00, 2.938163982698783e+00};
    static const double d[4] = {7.784695709041462e-03, 3.224671290700398e-01, 2.445134137142996e+00, 3.754408661907416e+00};
    const double lo = 0.02425;
    if (q < lo) {
        const double r = std::sqrt(-2 * std::log(q));
        return (((((c[0] * r + c[1]) * r + c[2]) * r + c[3]) * r + c[4]) * r + c[5]) / ((((d[0] * r + d[1]) * r + d[2]) * r + d[3]) * r + 1);
    }
    if (q > 1 - lo) return -normal_quantile(1 - q);
    const double s = q - 0.5, r = s * s;
    return (((((a[0] * r + a[1]) * r + a[2]) * r + a[3]) * r + a[4]) * r + a[5]) * s / (((((b[0] * r + b[1]) * r + b[2]) * r + b[3]) * r + b[4]) * r + 1);
}

double risk_quantile(const World& w, const std::string& team)
{
    const RosterPolicy& P = w.policy;
    const auto it = w.teams.find(team);
    const double a = std::clamp(static_cast<double>(it == w.teams.end() ? 10 : it->second.philosophy.get("aggressive")), 1.0, 20.0);
    const double q = a <= 10 ? P.riskCautious + (P.riskBalanced - P.riskCautious) * (a - 1) / 9.0 : P.riskBalanced + (P.riskAggressive - P.riskBalanced) * (a - 10) / 10.0;
    return std::clamp(q + hot_seat_risk_shift(w, team), 0.02, 0.98); // #125: All in prices the upside, Play it safe the downside
}

Belief risk_read(const World& w, const std::string& team, const Player& p)
{
    Belief b = believed(w, team, p);
    if (team.empty() || (b.overallSd <= 0 && b.potentialSd <= 0)) return b;
    const double z = normal_quantile(risk_quantile(w, team));
    b.overall = std::clamp(b.overall + z * b.overallSd, 0.0, 99.0);
    b.potential = std::clamp(std::max(b.potential + z * b.potentialSd, b.overall - 3.0), 0.0, 99.0);
    return b;
}

void record_acquisition(World& w, const std::string& team, const Player& p, const std::string& kind)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end()) return;
    World::Acquisition a;
    a.season = w.year.season;
    a.team = team;
    a.playerId = p.id;
    a.kind = kind;
    a.aggressive = it->second.philosophy.get("aggressive");
    a.read = risk_read(w, team, p).overall;
    a.centre = believed(w, team, p).overall;
    a.truth = p.overall;
    w.acquisitions.push_back(a);
    record_pro_read(w, team, p); // #111: the pro scout's read, measured against what he does next
}

void migrate_knowledge(World& w, const std::map<std::string, std::map<std::string, int>>& oldPct)
{
    for (const auto& [team, m] : oldPct)
        for (const auto& [id, pct] : m) {
            const Player* p = w.player(id);
            if (!p) continue;
            Known& k = known(w, team, id);
            k.pct[TrFootball] = std::clamp(static_cast<double>(pct), 0.0, 100.0);
            k.pct[TrCharacter] = public_floor(w, *p, TrCharacter);
            k.pct[TrMedical] = public_floor(w, *p, TrMedical);
            if (on_team(*p, team)) {
                k.pct[TrMedical] = 100;
                k.physical = true;
                w.file(id).knownTeam = team;
            }
        }
}

} // namespace fmgmt
