// Group 10 M4: #18 changes between seasons (committee.h).

#include "footballmgmt/committee.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/schedule.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff.h"
#include "footballmgmt/tendencies.h"

namespace fmgmt {

namespace {

const Json& CJ(const World& w) { return w.dir.cached("league/committee.json"); }
const Json& IS(const World& w) { return w.dir.cached("league/international-sites.json"); }

bool enabled(const World& w) { return w.committee.ready && CJ(w).value("enabled", true); }

std::vector<std::string> split_key(const std::string& key)
{
    std::vector<std::string> out;
    std::string cur;
    for (char c : key) {
        if (c == '.') { out.push_back(cur); cur.clear(); }
        else cur += c;
    }
    out.push_back(cur);
    return out;
}

Json value_at(const Json& raw, const std::string& key)
{
    const Json* j = &raw;
    for (const auto& k : split_key(key)) {
        if (!j->is_object() || !j->contains(k)) return Json();
        j = &(*j)[k];
    }
    return *j;
}

void put(Json& patch, const std::string& key, const Json& v)
{
    Json* j = &patch;
    const auto parts = split_key(key);
    for (std::size_t i = 0; i + 1 < parts.size(); ++i) {
        if (!j->contains(parts[i])) (*j)[parts[i]] = Json::object();
        j = &(*j)[parts[i]];
    }
    (*j)[parts.back()] = v;
}

// An entry's values (one per key) in some rules.
Json values_of(const Json& e, const Json& raw)
{
    Json out = Json::array();
    for (const auto& k : e.at("keys")) out.push_back(value_at(raw, k.get<std::string>()));
    return out;
}

// The step a value set stands on (-1: off the catalogue's steps).
int step_of(const Json& e, const Json& vals)
{
    if (!e.contains("steps")) return -1;
    const Json& steps = e.at("steps");
    for (std::size_t i = 0; i < steps.size(); ++i) {
        const Json s = steps[i].is_array() ? steps[i] : Json::array({steps[i]});
        if (s == vals) return static_cast<int>(i);
    }
    return -1;
}

Json patch_of(const Json& e, const Json& vals)
{
    Json p = Json::object();
    for (std::size_t i = 0; i < e.at("keys").size(); ++i) put(p, e.at("keys")[i].get<std::string>(), vals[i]);
    return p;
}

std::string val_text(const Json& vals)
{
    std::string s;
    for (const auto& v : vals) s += (s.empty() ? "" : " / ") + v.dump();
    return s;
}

std::string fill(std::string t, const Json& from, const Json& to)
{
    auto rep = [&](const std::string& k, const std::string& v) {
        for (std::size_t i; (i = t.find(k)) != std::string::npos;) t.replace(i, k.size(), v);
    };
    rep("{from}", from.size() ? from[0].dump() : "");
    rep("{to}", to.size() ? to[0].dump() : "");
    return t;
}

const Json* entry(const World& w, const std::string& id)
{
    for (const auto& e : CJ(w).at("entries"))
        if (e.value("id", "") == id) return &e;
    return nullptr;
}

bool is_voted_key(const std::string& key) { return rule_votable(key); }

bool entry_votable(const Json& e)
{
    for (const auto& k : e.at("keys"))
        if (!is_voted_key(k.get<std::string>())) return false;
    return true;
}

bool tv_talks_open(const World& w)
{
    if (!w.capEco.ready) return false;
    const TvDeal& tv = w.capEco.tv;
    return tv.status == "talks" || (tv.status == "signed" && tv.signDay >= w.year.start);
}

bool crosses(const std::string& a, const std::string& b) { return a != b && (a == "europe" || b == "europe"); }

const std::string& region_of(const World& w, const std::string& team) { return w.L.city_of(team).region; }

std::string last_champion(const World& w)
{
    for (auto it = w.history.rbegin(); it != w.history.rend(); ++it)
        if (!it->bracket.champion.empty()) return it->bracket.champion;
    return "";
}

// Win share since a season (inclusive) for a team, and whether it won a title then.
std::pair<double, bool> record_since(const World& w, const std::string& team, int from, int to)
{
    int won = 0, games = 0;
    bool title = false;
    for (const auto& s : w.history) {
        if (s.season < from || s.season > to) continue;
        for (const auto& r : s.standings.teams)
            if (r.teamId == team) {
                won += 2 * r.w + r.t;
                games += 2 * (r.w + r.l + r.t);
            }
        title = title || s.bracket.champion == team;
    }
    return {games ? static_cast<double>(won) / games : 0.5, title};
}

void recompute_role_factors(World& w)
{
    LeagueCommittee& c = w.committee;
    c.roleFactor.clear();
    const int ly = w.year.season;
    const int from = CJ(w).at("vote").value("analyticsFrom", 11);
    for (const auto& t : w.L.teams) {
        const bool analytics = w.teams.at(t.id).philosophy.get("analytics") >= from;
        auto& f = c.roleFactor[t.id];
        for (const auto& ch : c.changes) {
            if (!(ch.announced < ly || (analytics && ch.announced <= ly))) continue;
            for (const auto& [pos, pct] : ch.nudges) {
                double& v = f.emplace(pos, 1.0).first->second;
                v *= std::max(0.5, 1.0 + pct / 100.0 * ch.scale);
            }
        }
        if (f.empty()) c.roleFactor.erase(t.id);
    }
}

double in_force_points(const World& w, int season)
{
    double s = 0;
    for (const auto& ch : w.committee.changes)
        if (ch.effective <= season) s += ch.expectPoints;
    return s;
}

void assign_international(World& w, int season, int n)
{
    LeagueCommittee& c = w.committee;
    const Json& I = IS(w);
    std::vector<const Json*> sites;
    for (const auto& s : I.at("sites")) {
        bool leagueCity = false;
        for (const auto& t : w.L.teams) leagueCity = leagueCity || w.L.team(t.id).cityId == s.value("id", "");
        if (!leagueCity) sites.push_back(&s);
    }
    if (sites.empty() || n <= 0) return;
    Schedule& sch = w.season.schedule;
    Rng r = w.rng("committee/intl/" + std::to_string(season));
    const int rot = I.value("rotationSeasons", 4);
    // hosts: North American clubs (the European clubs' home games are international already), not within the rotation
    std::vector<std::string> volunteers, rest;
    std::vector<std::pair<int, std::string>> byLast;
    for (const auto& t : w.L.teams) {
        if (region_of(w, t.id) != "north_america") continue;
        const int last = c.hosted.count(t.id) ? c.hosted.at(t.id) : -100;
        if (season - last < rot) continue;
        if (c.refused.count(t.id) && c.refused.at(t.id) == season) continue;
        const double motive = w.teams.at(t.id).owner.scales.count("motive") ? w.teams.at(t.id).owner.scales.at("motive") : 10;
        if (t.id != w.userTeam && r.chance(std::clamp(I.value("volunteerBase", 0.15) * (1.0 + 0.1 * (motive - 10.5)), 0.0, 1.0))) volunteers.push_back(t.id);
        else byLast.push_back({last, t.id});
    }
    r.shuffle(volunteers);
    r.shuffle(byLast);
    std::stable_sort(byLast.begin(), byLast.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    std::vector<std::string> order = volunteers;
    for (const auto& [l, id] : byLast) order.push_back(id);
    auto games_of = [&](const std::string& team) {
        std::vector<Game*> g;
        for (auto& x : sch.games)
            if (x.home == team || x.away == team) g.push_back(&x);
        std::sort(g.begin(), g.end(), [](const Game* a, const Game* b) { return a->week < b->week; });
        return g;
    };
    int placed = 0;
    std::set<int> usedWeeks;
    // #132: an international game may not break a schedule rule that held before it (the road blocks, the Thursday
    // rules); the problems before any placement, for the soak's count
    const auto road_problems = [&] {
        int k = 0;
        for (const auto& p : check_schedule(w.L, sch)) k += p.find("road block") != std::string::npos ? 1 : 0;
        return k;
    };
    const int roadBefore = road_problems();
    const bool live = w.year.season == season && !w.year.weekGames.empty(); // a refusal mid-year: only games still to come
    for (const auto& g : sch.games)
        if (!g.site.empty()) usedWeeks.insert(g.week);
    for (const auto& host : order) {
        if (placed >= n) break;
        std::vector<Game*> cands;
        for (Game* g : games_of(host))
            if (g->home == host && !g->neutral && g->week > 1 && !usedWeeks.count(g->week) && !is_thursday(g->slot) &&
                !(live && w.year.weekGames[static_cast<std::size_t>(g->week - 1)] <= w.today))
                cands.push_back(g);
        r.shuffle(cands);
        bool done = false;
        for (Game* g : cands) {
            const Json& site = *sites[static_cast<std::size_t>(r.below(static_cast<int>(sites.size())))];
            const std::string sr = site.value("region", "");
            // #132: try it, and keep it only if no schedule rule breaks that held before (the road blocks replace the
            // old no-back-to-back-transatlantic rule; a game abroad is a road game for both teams)
            const Game before = *g;
            const std::size_t problemsBefore = check_schedule(w.L, sch).size();
            g->neutral = true;
            g->site = site.value("id", "");
            g->siteName = site.value("name", "");
            g->siteRegion = sr;
            g->siteLat = site.value("lat", 0.0);
            g->siteLon = site.value("lon", 0.0);
            g->siteUtc = site.value("utcOffset", 0);
            g->transatlantic = crosses(region_of(w, g->away), sr);
            if (sr == "europe" || is_primetime(g->slot)) g->slot = "sunday_early"; // a European afternoon; never primetime abroad
            if (check_schedule(w.L, sch).size() > problemsBefore) {
                *g = before;
                continue;
            }
            c.hosted[host] = season;
            usedWeeks.insert(g->week);
            ++placed;
            done = true;
            seat_count(w, "cm:intl");
            for (const std::string* team : {&g->home, &g->away})
                if (crosses(region_of(w, *team), sr)) seat_count(w, "cm:intlTA");
            const bool volunteered = std::find(volunteers.begin(), volunteers.end(), host) != volunteers.end();
            league_event(w, "international_game",
                         w.L.team(g->away).name + " at " + w.L.team(host).name + " in " + g->siteName + ", week " + std::to_string(g->week) +
                             (volunteered ? " (the host volunteered)" : " (the league's rotation)"),
                         {{"game", g->id}, {"home", g->home}, {"away", g->away}, {"site", g->site}, {"week", g->week}, {"volunteered", volunteered}});
            break;
        }
        (void)done;
    }
    seat_count(w, "cm:travelBad", std::max(0, road_problems() - roadBefore)); // #132: the road-block rule
}

double scoring_strength(const Json& T, double ppg, int dir)
{
    if (dir == 0) return 0;
    const double d = (T.value("scoringMid", 23.0) - ppg) / T.value("scoringScale", 3.0);
    return std::max(0.0, dir > 0 ? d : -d);
}

} // namespace

double league_points_per_game(const World& w, int seasons)
{
    long long pts = 0, games = 0;
    int k = 0;
    for (auto it = w.history.rbegin(); it != w.history.rend() && k < seasons; ++it, ++k)
        for (const auto& r : it->results) {
            pts += r.homeScore + r.awayScore;
            games += 2;
        }
    return games ? static_cast<double>(pts) / static_cast<double>(games) : 0.0;
}

double league_ties_per_season(const World& w, int seasons)
{
    int ties = 0, k = 0;
    for (auto it = w.history.rbegin(); it != w.history.rend() && k < seasons; ++it, ++k)
        for (const auto& r : it->results) ties += r.homeScore == r.awayScore;
    return k ? static_cast<double>(ties) / k : 0.0;
}

void committee_before_schedule(World& w, int season)
{
    (void)season;
    LeagueCommittee& c = w.committee;
    if (!c.ready) {
        c.ready = true;
        c.basePoints = w.placeholder.meanPoints;
        c.baseTie = w.placeholder.overtimeTieChance;
        c.baseByes = w.L.schedule.byesPerTeam;
        c.baseWindowLast = w.L.schedule.byeWindowLast;
    }
    // #18 section 6: a second bye with 18 or more games (the window widens to hold the byes)
    const int games = w.rules.leagueAndCap.seasonGames;
    if (games >= 18 && c.baseByes == 1) {
        w.st.league.schedule.byesPerTeam = 2;
        w.st.league.schedule.byeWindowLast = std::max(c.baseWindowLast, games + 2 - 3);
    } else {
        w.st.league.schedule.byesPerTeam = c.baseByes;
        w.st.league.schedule.byeWindowLast = c.baseWindowLast;
    }
}

void committee_after_schedule(World& w, int season)
{
    LeagueCommittee& c = w.committee;
    if (!c.ready) return;
    assign_international(w, season, w.rules.leagueAndCap.internationalGames);
    // the placeholder engine's scoring: an era drift plus the changes in force; overtime ties by its length
    const Json& P = CJ(w).at("placeholder");
    if (!w.history.empty()) {
        Rng r = w.rng("committee/drift/" + std::to_string(season));
        c.drift = c.drift * (1.0 - P.value("driftRevert", 0.15)) + r.gauss(0.0, P.value("driftSd", 0.5));
    }
    w.placeholder.meanPoints = c.basePoints + c.drift + in_force_points(w, season);
    w.placeholder.overtimeTieChance = std::clamp(c.baseTie * P.value("tieAtMinutes", 10.0) / std::max(1, w.rules.overtime.lengthMinutes), 0.0, 1.0);
}

void committee_new_league_year(World& w, int season)
{
    LeagueCommittee& c = w.committee;
    if (!c.ready) return;
    const Json& T = CJ(w).at("trends");
    // the clubs' families this season (head coaches hired since Black Monday have set theirs)
    Json teams = Json::object();
    for (const auto& t : w.L.teams) teams[t.id] = {team_scheme(w, t.id, true), team_scheme(w, t.id, false)};
    c.schemeSeasons[season]["teams"] = teams;
    // hot families: win share over the last two seasons, the champion's games counted twice
    std::map<std::string, std::pair<double, double>> wg;
    for (int s = season - 2; s < season; ++s) {
        auto it = c.schemeSeasons.find(s);
        if (it == c.schemeSeasons.end() || !it->second.contains("teams")) continue;
        const SeasonResult* sr = nullptr;
        for (const auto& h : w.history)
            if (h.season == s) sr = &h;
        if (!sr) continue;
        for (const auto& r : sr->standings.teams) {
            if (!it->second.at("teams").contains(r.teamId)) continue;
            const double mult = r.teamId == sr->bracket.champion ? T.value("championWeight", 2.0) : 1.0;
            for (const auto& fam : it->second.at("teams").at(r.teamId)) {
                auto& p = wg[fam.get<std::string>()];
                p.first += mult * (r.w + 0.5 * r.t);
                p.second += mult * (r.w + r.l + r.t);
            }
        }
    }
    c.hot.clear();
    for (const auto& [f, p] : wg)
        if (p.second > 0) c.hot[f] = p.first / p.second - 0.5;
    // counters: an offensive family past 35 % of the clubs
    c.counter.clear();
    std::map<std::string, int> share;
    for (const auto& t : w.L.teams) share[team_scheme(w, t.id, true)]++;
    const Json& counters = w.dir.cached("schemes/schemes.json").value("counters", Json::object());
    for (const auto& [f, n] : share) {
        const double sh = static_cast<double>(n) / std::max<std::size_t>(1, w.L.teams.size());
        if (sh <= T.value("counterFrom", 0.35) || !counters.contains(f)) continue;
        for (const auto& d : counters.at(f)) {
            double& v = c.counter[d.get<std::string>()];
            v = std::min(2.0, v + T.value("counterPull", 1.5) * (sh - T.value("counterFrom", 0.35)) / 0.15);
        }
    }
    // coaching fashion: the profiles of successful head-coach hires of the last seasons
    c.fashion.clear();
    std::map<std::string, int> wins;
    int total = 0;
    const int back = T.value("fashionSeasons", 3);
    for (const auto& s : w.st.staff) {
        for (std::size_t i = 0; i < s.career.size(); ++i) {
            const CareerJob& j = s.career[i];
            if (j.role != "Head coach" || j.team.empty() || j.from < season - back || j.from > season - 1) continue;
            const auto [ws, title] = record_since(w, j.team, j.from, j.to ? std::min(j.to, season - 1) : season - 1);
            if (!(title || ws >= T.value("successWinShare", 0.55))) continue;
            std::string side = "other";
            for (std::size_t k = i; k-- > 0;) {
                if (s.career[k].role == "Offensive coordinator") { side = "offence"; break; }
                if (s.career[k].role == "Defensive coordinator") { side = "defence"; break; }
            }
            const int ageAtHire = s.age - (season - j.from);
            wins[side + (ageAtHire < T.value("youngUnder", 45) ? "/young" : "/experienced")]++;
            ++total;
        }
    }
    if (total >= 3)
        for (const auto& [p, n] : wins) c.fashion[p] = static_cast<double>(n) / total;
    recompute_role_factors(w);
}

void committee_publish(World& w)
{
    if (!enabled(w)) return;
    LeagueCommittee& c = w.committee;
    const Json& C = CJ(w);
    const Json& T = C.at("triggers");
    const int voteSeason = w.year.season + 1;
    for (const auto& p : c.proposals)
        if (p.voteSeason == voteSeason) return; // once a year
    const Rules ahead = rules_for_season(w, voteSeason); // the rules as they will stand at the vote (pending changes in)
    const double ppg = league_points_per_game(w, 2);
    const double ties = league_ties_per_season(w, 2);
    const bool talks = tv_talks_open(w);
    Rng r = w.rng("committee/publish/" + std::to_string(voteSeason));
    struct Cand { const Json* e; Json from, to; int dir; bool repeal; double strength; std::string trigger; };
    std::vector<Cand> cands;
    char buf[160];
    for (const auto& e : C.at("entries")) {
        if (!entry_votable(e)) continue;
        const std::string id = e.value("id", "");
        if (c.lockedUntil.count(id) && c.lockedUntil.at(id) > voteSeason) continue;
        if (c.waitUntil.count(id) && c.waitUntil.at(id) > voteSeason) continue;
        const Json now = values_of(e, ahead.raw);
        const std::string kind = e.value("kind", "rule");
        const int edir = e.value("direction", "neutral") == "offence" ? 1 : e.value("direction", "neutral") == "defence" ? -1 : 0;
        std::vector<std::tuple<Json, int, bool>> moves; // to, direction, repeal
        if (e.contains("add")) {
            Json to = now;
            bool ok = true;
            for (std::size_t i = 0; i < now.size(); ++i) {
                if (!now[i].is_number_integer()) { ok = false; break; }
                const int v = now[i].get<int>() + e.at("add")[i].get<int>();
                if (v > e.at("max")[i].get<int>() && e.at("add")[i].get<int>() > 0) ok = false;
                to[i] = std::max(e.at("min")[i].get<int>(), v);
            }
            if (ok && to != now) moves.push_back({to, edir, false});
        } else {
            const int at = step_of(e, now);
            if (at < 0) continue;
            const Json& steps = e.at("steps");
            auto vals = [&](int i) { return steps[static_cast<std::size_t>(i)].is_array() ? steps[static_cast<std::size_t>(i)] : Json::array({steps[static_cast<std::size_t>(i)]}); };
            if (at + 1 < static_cast<int>(steps.size())) moves.push_back({vals(at + 1), edir, false});
            if (at > 0 && !e.value("ratchet", false)) moves.push_back({vals(at - 1), -edir, true});
        }
        for (const auto& [to, dir, repeal] : moves) {
            double s = T.value("baseStrength", 0.2) + (c.carry.count(id) ? c.carry.at(id) : 0.0) + r.gauss(0.0, T.value("noise", 0.1));
            std::string why = "the committee's routine review";
            if (kind == "revenue") {
                if (e.value("tvTalksOnly", false)) {
                    if (!talks) continue;
                    s += T.value("tvTalksStrength", 0.8);
                    why = "the owners, during the TV talks";
                } else {
                    s += T.value("revenueStrength", 0.35);
                    why = "the owners (revenue)";
                }
            } else if (e.value("trigger", "") == "ties") {
                if (repeal) continue;
                s += ties / T.value("tiesHigh", 1.5);
                std::snprintf(buf, sizeof buf, "%.1f ties a season over two seasons", ties);
                why = buf;
            } else {
                const double ss = scoring_strength(T, ppg, dir);
                if (ss > 0) {
                    s += ss;
                    std::snprintf(buf, sizeof buf, "league scoring %.1f points a team-game over two seasons (%s)", ppg,
                                  ppg < T.value("scoringLow", 20.0) ? "below the band" : ppg > T.value("scoringHigh", 26.0) ? "above the band" : dir > 0 ? "on the low side" : "on the high side");
                    why = buf;
                }
            }
            cands.push_back({&e, now, to, dir, repeal, s, why});
        }
    }
    std::stable_sort(cands.begin(), cands.end(), [](const Cand& a, const Cand& b) { return a.strength > b.strength; });
    // one move per entry
    std::vector<Cand> uniq;
    std::set<std::string> seen;
    for (const auto& k : cands)
        if (seen.insert(k.e->value("id", "")).second) uniq.push_back(k);
    const Json& ppy = C.at("proposalsPerYear");
    const int want = r.range(ppy[0].get<int>(), ppy[1].get<int>());
    std::vector<Cand> drafted;
    for (const auto& k : uniq) {
        if (static_cast<int>(drafted.size()) >= want) break;
        if (k.strength >= C.value("minStrength", 0.25) || static_cast<int>(drafted.size()) < ppy[0].get<int>()) drafted.push_back(k);
    }
    for (const auto& k : drafted) c.carry.erase(k.e->value("id", ""));
    seat_count(w, "cm:drafted", static_cast<double>(drafted.size()));
    seat_count(w, "cm:publish");
    if (drafted.empty()) return;
    // the commissioner's ballot: the top 3 with his stance (#83)
    std::vector<BallotItem> items;
    for (std::size_t i = 0; i < drafted.size(); ++i) items.push_back({std::to_string(i), drafted[i].strength, false, ""});
    const auto ballot = office_ballot(w, items);
    std::string list;
    Json ids = Json::array();
    for (const auto& b : ballot) {
        const Cand& k = drafted[static_cast<std::size_t>(std::stoi(b.id))];
        CommitteeProposal p;
        p.id = "P" + std::to_string(voteSeason) + "-" + std::to_string(c.nextId++);
        p.entry = k.e->value("id", "");
        p.published = w.today;
        p.voteSeason = voteSeason;
        p.from = k.from;
        p.to = k.to;
        p.direction = k.dir;
        p.kind = k.e->value("kind", "rule");
        p.trigger = k.trigger;
        p.stance = b.stance;
        p.strength = k.strength;
        p.repeal = k.repeal;
        c.proposals.push_back(p);
        list += (list.empty() ? "" : "; ") + fill(k.e->value("text", p.entry), p.from, p.to);
        ids.push_back(p.id);
        seat_count(w, "cm:ballot");
    }
    league_event(w, "committee_proposals", "The competition committee's proposals for the " + std::to_string(voteSeason) + " annual meeting: " + list,
                 {{"proposals", ids}, {"drafted", static_cast<int>(drafted.size())}, {"voteSeason", voteSeason}});
}

void committee_annual_meeting(World& w)
{
    if (!enabled(w)) return;
    LeagueCommittee& c = w.committee;
    const Json& C = CJ(w);
    const Json& V = C.at("vote");
    const int season = w.year.season;
    const int teams = static_cast<int>(w.L.teams.size());
    const int need = static_cast<int>(std::ceil(C.value("majority", 0.75) * teams));
    // each club's scoring lean (its games' points over the league's) and the dynasty, from the last full season
    std::map<std::string, double> lean;
    const SeasonResult* last = w.history.empty() ? nullptr : &w.history.back();
    const double lppg = league_points_per_game(w, 1);
    if (last)
        for (const auto& r : last->standings.teams) {
            const int g = r.w + r.l + r.t;
            if (g) lean[r.teamId] = static_cast<double>(r.pf + r.pa) / g - 2.0 * lppg;
        }
    std::string dynasty;
    {
        std::map<std::string, int> titles;
        const int span = C.at("triggers").value("dynastySeasons", 4);
        int k = 0;
        for (auto it = w.history.rbegin(); it != w.history.rend() && k < span; ++it, ++k)
            if (!it->bracket.champion.empty()) titles[it->bracket.champion]++;
        for (const auto& [t, n] : titles)
            if (n >= C.at("triggers").value("dynastyTitles", 2)) dynasty = t;
    }
    const double dynLean = dynasty.empty() || !lean.count(dynasty) ? 0.0 : (lean.at(dynasty) >= 0 ? 1.0 : -1.0);
    int votedHere = 0, passedHere = 0;
    for (auto& p : c.proposals) {
        if (p.voteSeason != season || p.voted) continue;
        const Json* e = entry(w, p.entry);
        if (!e) continue;
        Rng r = w.rng("committee/vote/" + p.id);
        const double mood = r.gauss(0.0, V.value("mood", 0.3)); // the room, shared by every club
        p.yes = 0;
        for (const auto& t : w.L.teams) {
            bool yes;
            const double noise = r.gauss(0.0, V.value("noise", 0.45));
            if (t.id == w.userTeam && c.userVotes.count(p.id)) yes = c.userVotes.at(p.id);
            else if (staff_hold(w, t.id, "committee")) continue; // the staff pop-up (Rob 2026-12-12): you didn't vote: you abstain
            else {
                const Staff* hc = team_coach(w, t.id, "Head coach");
                const double agg = hc ? coach_tendency(w, hc, "aggression") : 10.0;
                double s = -V.value("statusQuo", 0.3) + V.value("triggerPull", 0.35) * std::min(p.strength, 2.0) + mood + noise;
                s += p.stance == "supports" ? V.value("stanceSupports", 0.35) : p.stance == "opposes" ? V.value("stanceOpposes", -0.35) : 0.0;
                if (p.direction != 0) {
                    s += p.direction * (V.value("interest", 0.06) * (lean.count(t.id) ? lean.at(t.id) : 0.0) + V.value("aggression", 0.04) * (agg - 10.5));
                    if (!dynasty.empty()) s += (t.id == dynasty ? 1.0 : -1.0) * V.value("dynasty", 0.5) * p.direction * dynLean;
                } else s += 0.5 * V.value("aggression", 0.04) * (agg - 10.5);
                if (p.kind == "revenue") {
                    const double motive = w.teams.at(t.id).owner.scales.count("motive") ? w.teams.at(t.id).owner.scales.at("motive") : 10;
                    s += V.value("revenueBase", 0.35) + V.value("profitRevenue", 0.08) * (motive - 10.5);
                }
                yes = s > 0;
            }
            p.votes[t.id] = yes;
            p.yes += yes;
            if (t.id == w.userTeam && !c.userVotes.count(p.id)) w.log_tx(t.id, "committee_vote", "", std::string(yes ? "yes" : "no") + " on " + p.id + " (your staff's vote)");
        }
        p.need = need;
        p.voted = true;
        p.passed = p.yes >= need;
        ++votedHere;
        seat_count(w, "cm:voted");
        const std::string text = fill(e->value("text", p.entry), p.from, p.to);
        const std::string tally = std::to_string(p.yes) + " of " + std::to_string(teams) + ", " + std::to_string(need) + " needed";
        if (p.passed) {
            const std::string why = schedule_rule_change(w, season + 1, patch_of(*e, p.to), "the owners' vote (" + p.id + ")");
            if (!why.empty()) {
                p.passed = false;
                league_event(w, "committee_vote", "Passed but can't take effect: " + text + " (" + why + ")", {{"proposal", p.id}, {"passed", false}});
                continue;
            }
            CommitteeChange ch;
            ch.proposal = p.id;
            ch.entry = p.entry;
            ch.announced = season;
            ch.effective = season + 1;
            ch.direction = p.direction;
            ch.expectPoints = (p.repeal ? -1.0 : 1.0) * e->value("pointsEffect", 0.0);
            const Json nudges = e->value("nudges", Json::object()); // a named copy: items() of a temporary would dangle
            for (const auto& [pos, v] : nudges.items()) ch.nudges[pos] = (p.repeal ? -1.0 : 1.0) * v.get<double>();
            c.changes.push_back(ch);
            c.lockedUntil[p.entry] = season + C.value("changedLock", 5);
            ++passedHere;
            seat_count(w, "cm:passed");
            // a step back within 5 seasons of a change the other way (the soak's flip-backs)
            for (const auto& o : c.changes)
                if (&o != &c.changes.back() && o.entry == p.entry && season - o.announced <= 5 && o.expectPoints * ch.expectPoints < 0) seat_count(w, "cm:flipBack");
            league_event(w, "committee_vote", "The owners pass it (" + tally + "): " + text + ", from the " + std::to_string(season + 1) + " season",
                         {{"proposal", p.id}, {"passed", true}, {"yes", p.yes}, {"need", need}, {"effective", season + 1}});
        } else {
            const bool narrow = p.yes >= need - C.value("narrowFail", 0.1) * teams;
            if (narrow) {
                c.waitUntil[p.entry] = season + 1;
                c.carry[p.entry] = C.at("triggers").value("narrowCarry", 0.3);
            } else c.waitUntil[p.entry] = season + C.value("failedWait", 2) + 1;
            league_event(w, "committee_vote", "The owners turn it down (" + tally + "): " + text, {{"proposal", p.id}, {"passed", false}, {"yes", p.yes}, {"need", need}, {"narrow", narrow}});
        }
    }
    if (votedHere) {
        seat_count(w, "cm:meetings");
        if (!passedHere) seat_count(w, "cm:noPass");
    }
    recompute_role_factors(w);
}

std::vector<const CommitteeProposal*> committee_ballot(const World& w)
{
    std::vector<const CommitteeProposal*> out;
    for (const auto& p : w.committee.proposals)
        if (!p.voted) out.push_back(&p);
    return out;
}

std::string committee_cast(World& w, const std::string& proposalId, bool yes)
{
    for (const auto& p : w.committee.proposals)
        if (p.id == proposalId) {
            if (p.voted) return "the vote has been held";
            w.committee.userVotes[proposalId] = yes;
            return "";
        }
    return "no such proposal";
}

std::string committee_override(World& w, const std::string& proposalId)
{
    LeagueCommittee& c = w.committee;
    for (auto& p : c.proposals) {
        if (p.id != proposalId) continue;
        if (!p.voted) return "the vote hasn't been held";
        if (p.overridden) return "already overridden";
        if (p.voteSeason != w.year.season) return "only this league year's votes can be overridden";
        const Json* e = entry(w, p.entry);
        if (!e) return "not in the catalogue";
        const std::string why = schedule_rule_change(w, w.year.season + 1, patch_of(*e, p.passed ? p.from : p.to), "Commissioner mode: " + p.id + " overridden");
        if (!why.empty()) return why;
        if (p.passed) {
            c.changes.erase(std::remove_if(c.changes.begin(), c.changes.end(), [&](const CommitteeChange& ch) { return ch.proposal == p.id; }), c.changes.end());
        } else {
            CommitteeChange ch;
            ch.proposal = p.id;
            ch.entry = p.entry;
            ch.announced = w.year.season;
            ch.effective = w.year.season + 1;
            ch.direction = p.direction;
            ch.expectPoints = (p.repeal ? -1.0 : 1.0) * e->value("pointsEffect", 0.0);
            const Json nudges = e->value("nudges", Json::object()); // a named copy: items() of a temporary would dangle
            for (const auto& [pos, v] : nudges.items()) ch.nudges[pos] = (p.repeal ? -1.0 : 1.0) * v.get<double>();
            c.changes.push_back(ch);
        }
        p.overridden = true;
        p.passed = !p.passed;
        c.commissionerMode = true;
        seat_count(w, "cm:override");
        league_event(w, "committee_override", "Commissioner mode: the vote on \"" + fill(e->value("text", p.entry), p.from, p.to) + "\" is overridden (" +
                         (p.passed ? "in force" : "kept out") + " from " + std::to_string(w.year.season + 1) + ")",
                     {{"proposal", p.id}, {"passed", p.passed}});
        recompute_role_factors(w);
        return "";
    }
    return "no such proposal";
}

std::string international_refuse(World& w, const std::string& team, const std::string& reason)
{
    LeagueCommittee& c = w.committee;
    if (reason.empty()) return "a refusal needs a reason";
    const int every = IS(w).value("refuseEvery", 4);
    if (c.refused.count(team) && w.year.season - c.refused.at(team) < every) return "refused within the last " + std::to_string(every) + " seasons";
    Game* mine = nullptr;
    for (auto& g : w.season.schedule.games)
        if (g.home == team && !g.site.empty()) mine = &g;
    if (!mine) return "no international game to refuse";
    if (!w.year.weekGames.empty() && w.today >= w.year.weekGames[static_cast<std::size_t>(std::max(0, mine->week - 1))]) return "the game has been played";
    // the game comes home; the league moves the site to the next club in its rotation
    const int week = mine->week;
    mine->neutral = false;
    mine->site.clear();
    mine->siteName.clear();
    mine->siteRegion.clear();
    mine->transatlantic = w.L.transatlantic(mine->home, mine->away);
    c.refused[team] = w.year.season;
    c.hosted.erase(team);
    league_event(w, "international_refused", w.L.team(team).name + " keeps its week " + std::to_string(week) + " game at home (" + reason + ")", {{"team", team}, {"reason", reason}});
    // another host for the slot (games after today only)
    const int before = static_cast<int>(std::count_if(w.season.schedule.games.begin(), w.season.schedule.games.end(), [](const Game& g) { return !g.site.empty(); }));
    assign_international(w, w.year.season, 1);
    (void)before;
    return "";
}

double committee_role_factor(const World& w, const std::string& team, const std::string& posKey)
{
    const auto it = w.committee.roleFactor.find(team);
    if (it == w.committee.roleFactor.end()) return 1.0;
    const auto jt = it->second.find(posKey);
    return jt == it->second.end() ? 1.0 : jt->second;
}

double scheme_trend_mult(const World& w, const std::string& family)
{
    const LeagueCommittee& c = w.committee;
    if (!c.ready) return 1.0;
    const double hot = c.hot.count(family) ? c.hot.at(family) : 0.0;
    const double ctr = c.counter.count(family) ? c.counter.at(family) : 0.0;
    return std::clamp(std::exp(CJ(w).at("trends").value("pick", 3.0) * hot + ctr), 1.0 / 3.0, 3.0);
}

std::string coach_profile(const World& w, const Staff& s)
{
    std::string side = s.role == "Offensive coordinator" ? "offence" : s.role == "Defensive coordinator" ? "defence" : "";
    for (auto it = s.career.rbegin(); it != s.career.rend() && side.empty(); ++it) {
        if (it->role == "Offensive coordinator") side = "offence";
        else if (it->role == "Defensive coordinator") side = "defence";
    }
    if (side.empty()) side = "other";
    return side + (s.age < CJ(w).at("trends").value("youngUnder", 45) ? "/young" : "/experienced");
}

double coach_trend_term(const World& w, const Staff& s, const std::string& role)
{
    const LeagueCommittee& c = w.committee;
    if (!c.ready) return 0.0;
    const Json& T = CJ(w).at("trends");
    double v = 0;
    const bool hc = role == "Head coach", oc = role == "Offensive coordinator", dc = role == "Defensive coordinator";
    if (hc || oc || dc) {
        const std::string prof = coach_profile(w, s);
        const bool off = oc || (hc && prof.rfind("defence", 0) != 0);
        std::string main;
        double best = -1;
        if (off) {
            for (const auto& sc : w.schemes.offence)
                if (auto it = s.schemes.find(sc.id); it != s.schemes.end() && it->second.value > best) { best = it->second.value; main = sc.id; }
        } else {
            for (const auto& f : w.schemes.families)
                if (auto it = s.schemes.find(f.id); it != s.schemes.end() && it->second.value > best) { best = it->second.value; main = f.id; }
        }
        if (!main.empty() && c.hot.count(main)) v += T.value("hire", 3.0) * c.hot.at(main);
        if (hc && c.fashion.count(prof)) v += T.value("fashionHire", 1.5) * c.fashion.at(prof);
    }
    if ((hc || oc || dc || role == "Position coach") && !s.teamId.empty() && s.teamId == last_champion(w)) v += T.value("championBonus", 1.0);
    return v;
}

double coach_fashion_pay(const World& w, const Staff& s, const std::string& role)
{
    const LeagueCommittee& c = w.committee;
    if (!c.ready || role != "Head coach" || c.fashion.empty()) return 1.0;
    const auto it = c.fashion.find(coach_profile(w, s));
    return 1.0 + CJ(w).at("trends").value("fashionPay", 0.15) * (it == c.fashion.end() ? 0.0 : it->second);
}

void committee_report(World& w)
{
    LeagueCommittee& c = w.committee;
    if (!c.ready || w.history.empty()) return;
    const SeasonResult& sr = w.history.back();
    const int season = sr.season;
    if (c.reports.count(season)) return;
    const Json& T = CJ(w).at("triggers");
    const double ppg = league_points_per_game(w, 1);
    const double ties = league_ties_per_season(w, 1);
    // the season's schemes: shares and wins per family; the champion's
    Json& ss = c.schemeSeasons[season];
    Json off = Json::object(), def = Json::object();
    if (ss.contains("teams"))
        for (const auto& r : sr.standings.teams) {
            if (!ss.at("teams").contains(r.teamId)) continue;
            const auto& fam = ss.at("teams").at(r.teamId);
            for (int side = 0; side < 2; ++side) {
                Json& m = side == 0 ? off : def;
                const std::string f = fam[static_cast<std::size_t>(side)].get<std::string>();
                if (!m.contains(f)) m[f] = {{"teams", 0}, {"wins", 0.0}, {"games", 0}};
                m[f]["teams"] = m[f]["teams"].get<int>() + 1;
                m[f]["wins"] = m[f]["wins"].get<double>() + r.w + 0.5 * r.t;
                m[f]["games"] = m[f]["games"].get<int>() + r.w + r.l + r.t;
            }
        }
    ss["offence"] = off;
    ss["defence"] = def;
    if (ss.contains("teams") && ss.at("teams").contains(sr.bracket.champion)) {
        ss["champOff"] = ss.at("teams").at(sr.bracket.champion)[0];
        ss["champDef"] = ss.at("teams").at(sr.bracket.champion)[1];
    }
    // rule changes in force this season and their measured effect (points a team-game against the season before)
    Json changes = Json::array();
    const double before = [&] {
        long long pts = 0, g = 0;
        if (w.history.size() >= 2)
            for (const auto& r : w.history[w.history.size() - 2].results) { pts += r.homeScore + r.awayScore; g += 2; }
        return g ? static_cast<double>(pts) / g : ppg;
    }();
    for (auto& ch : c.changes) {
        if (ch.effective != season) continue;
        if (!ch.measuredDone) {
            ch.measured = ppg - before;
            ch.scale = std::abs(ch.expectPoints) < 0.1 ? 1.0 : std::clamp(ch.measured / ch.expectPoints, 0.0, 2.0);
            ch.measuredDone = true;
        }
        const Json* e = entry(w, ch.entry);
        changes.push_back({{"entry", ch.entry}, {"name", e ? e->value("name", ch.entry) : ch.entry}, {"expected", ch.expectPoints}, {"measured", ch.measured}});
    }
    Json pending = Json::array();
    for (const auto& ch : c.changes)
        if (ch.effective > season) {
            const Json* e = entry(w, ch.entry);
            pending.push_back({{"entry", ch.entry}, {"name", e ? e->value("name", ch.entry) : ch.entry}, {"from", ch.effective}});
        }
    // the carousel: this cycle's head-coach hires by profile
    std::map<std::string, int> hires;
    int nh = 0;
    for (const auto& s : w.st.staff)
        for (const auto& j : s.career)
            if (j.role == "Head coach" && j.from == season + 1) {
                hires[coach_profile(w, s).substr(0, coach_profile(w, s).find('/'))]++;
                ++nh;
            }
    std::string carousel;
    if (nh) {
        auto top = std::max_element(hires.begin(), hires.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
        carousel = std::to_string(top->second) + " of " + std::to_string(nh) + " head coach hires came from " +
                   (top->first == "offence" ? "offence" : top->first == "defence" ? "defence" : "elsewhere");
    }
    const Rules next = rules_for_season(w, season + 1);
    Json rep = {{"season", season},
                {"champion", sr.bracket.champion},
                {"scoring", {{"pointsPerTeamGame", ppg}, {"ties", ties}, {"band", {T.value("scoringLow", 20.0), T.value("scoringHigh", 26.0)}}}},
                {"changesInForce", changes},
                {"comingNextSeason", pending},
                {"schemes", {{"offence", off}, {"defence", def}}},
                {"carousel", carousel},
                {"capOutlook", {{"nextCap", league_cap(w, season + 1)}, {"tv", w.capEco.ready ? w.capEco.tv.status : std::string("")}}},
                {"schedule", {{"games", next.leagueAndCap.seasonGames}, {"playoffTeams", next.leagueAndCap.playoffTeams}, {"internationalGames", next.leagueAndCap.internationalGames}}},
                {"commissionerMode", c.commissionerMode}};
    c.reports[season] = rep;
    league_event(w, "state_of_league", "The State of the League report for " + std::to_string(season), {{"season", season}});
    // soak reads
    seat_count(w, "cm:ppgSeasons");
    seat_count(w, "cm:ppgSum", ppg);
    if (ppg < T.value("scoringLow", 20.0) || ppg > T.value("scoringHigh", 26.0)) seat_count(w, "cm:ppgOut");
    seat_count(w, "cm:ties", ties);
}

Json committee_view(const World& w)
{
    const LeagueCommittee& c = w.committee;
    Json j;
    j["commissionerMode"] = c.commissionerMode;
    Json props = Json::array();
    for (const auto& p : c.proposals) {
        const Json* e = entry(w, p.entry);
        Json v = {{"id", p.id}, {"entry", p.entry}, {"name", e ? e->value("name", p.entry) : p.entry}, {"text", e ? fill(e->value("text", p.entry), p.from, p.to) : p.entry},
                  {"from", p.from}, {"to", p.to}, {"voteSeason", p.voteSeason}, {"trigger", p.trigger}, {"stance", p.stance}, {"repeal", p.repeal},
                  {"voted", p.voted}, {"passed", p.passed}, {"overridden", p.overridden}, {"yes", p.yes}, {"need", p.need}};
        if (e) {
            Json nudges = e->value("nudges", Json::object());
            if (p.repeal)
                for (auto& [k, x] : nudges.items()) x = -x.get<double>();
            v["nudges"] = nudges;
        }
        if (p.voted) {
            Json votes = Json::object();
            for (const auto& [t, y] : p.votes) votes[t] = y;
            v["votes"] = votes;
        }
        if (w.committee.userVotes.count(p.id)) v["yourVote"] = w.committee.userVotes.at(p.id);
        props.push_back(v);
    }
    j["proposals"] = props;
    Json ch = Json::array();
    for (const auto& x : c.changes)
        ch.push_back({{"proposal", x.proposal}, {"entry", x.entry}, {"announced", x.announced}, {"effective", x.effective}, {"expectedPoints", x.expectPoints},
                      {"measuredPoints", x.measured}, {"measured", x.measuredDone}, {"scale", x.scale}});
    j["changes"] = ch;
    j["hot"] = c.hot;
    j["counter"] = c.counter;
    j["fashion"] = c.fashion;
    Json reps = Json::array();
    for (const auto& [s, r] : c.reports) reps.push_back(r);
    j["stateOfTheLeague"] = reps;
    // the almanac's eras: runs of seasons with the same voted rules
    Json eras = Json::array();
    if (!w.history.empty()) {
        const int first = w.history.front().season, last = w.year.season;
        Json prev;
        for (int s = first; s <= last; ++s) {
            const Rules r = rules_for_season(w, s);
            Json cur = Json::object();
            for (const auto& e : CJ(w).at("entries"))
                for (const auto& k : e.at("keys")) cur[k.get<std::string>()] = value_at(r.raw, k.get<std::string>());
            if (eras.empty() || cur != prev) eras.push_back({{"from", s}, {"to", s}, {"rules", cur}});
            else eras.back()["to"] = s;
            prev = cur;
        }
    }
    j["eras"] = eras;
    return j;
}

} // namespace fmgmt
