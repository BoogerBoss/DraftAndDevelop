#include "footballmgmt/export.h"

#include <algorithm>
#include <filesystem>
#include <fstream>

namespace fmgmt {

LeagueReport build_league_report(const DataDir& dir, const ReportOptions& opt)
{
    LeagueReport r;
    r.playerDefs = load_player_defs(dir);
    r.gen = load_generator_data(dir, r.playerDefs);
    r.dev = load_dev_settings(dir, r.playerDefs);
    r.fog = load_fog_settings(dir, r.playerDefs);
    r.staffDefs = load_staff_defs(dir);
    r.state = generate_league(dir, {opt.config, opt.seed}, r.playerDefs, r.gen);
    add_staff(r.state, r.staffDefs, r.playerDefs, r.gen, r.fog);
    r.classChecks = check_class(r.playerDefs, r.gen, [&] {
        std::vector<Player> cls;
        for (const Player* p : r.state.draft_class()) cls.push_back(*p);
        return cls;
    }(), r.state.league.team_count());
    // the first season, with team strength from the rosters
    const League& L = r.state.league;
    r.season = play_full_season(L, load_tiebreakers(dir), load_placeholder_model(dir), r.state.season, {}, team_strength(r.state, r.gen), opt.seed);

    // scouting: public board, assignments, every team's knowledge
    r.publicBoard = public_board(r.fog, r.playerDefs, r.state.draft_class(), opt.seed);
    r.assignments = make_assignments(r.state, r.staffDefs, r.publicBoard, opt.seed);
    const int n = L.team_count();
    const int nf = std::clamp(opt.fogTeams, 0, n);
    for (int i = 0; i < nf; ++i) r.fullFogTeams.push_back(L.teams[static_cast<std::size_t>(i * n / std::max(1, nf))].id);
    ScoutingInputs in{&r.state, &r.staffDefs, &r.fog, &r.playerDefs, &r.gen, &r.assignments, &r.publicBoard, 60};
    for (const auto& t : L.teams) {
        const bool full = std::find(r.fullFogTeams.begin(), r.fullFogTeams.end(), t.id) != r.fullFogTeams.end();
        r.knowledge.push_back(build_team_knowledge(in, t.id, full));
    }

    // the development soak on a copy of the league
    SoakOptions so;
    so.seasons = opt.soakSeasons;
    r.soak = run_soak(dir, r.state, r.playerDefs, r.gen, r.dev, so);
    return r;
}

namespace {

OJson meta(const LeagueReport& r, const char* kind, const std::string& note = {})
{
    OJson m;
    m["schemaVersion"] = kSchemaVersion;
    m["kind"] = kind;
    m["sample"] = false;
    m["seed"] = r.state.seed;
    m["config"] = r.state.league.configId;
    m["league"] = r.state.league.name;
    m["season"] = r.state.season;
    m["phase"] = r.phase;
    if (!note.empty()) m["note"] = note;
    return m;
}

OJson nullable(const std::string& s) { return s.empty() ? OJson(nullptr) : OJson(s); }

OJson player_json(const LeagueReport& r, const Player& p)
{
    const PlayerDefs& d = r.playerDefs;
    OJson j;
    j["id"] = p.id;
    j["name"] = p.name();
    j["age"] = p.age;
    j["hometown"] = p.hometown;
    j["country"] = p.country;
    j["college"] = p.college;
    j["teamId"] = nullable(p.teamId);
    j["status"] = to_string(p.status);
    j["group"] = p.group;
    j["position"] = p.position;
    j["body"] = {{"heightIn", p.body.heightIn}, {"weightLb", p.body.weightLb}, {"armIn", p.body.armIn}, {"handIn", p.body.handIn},
                 {"bodyGroup", p.body.group}, {"throws", p.body.leftHanded ? "L" : "R"}}; // #184: eighths of an inch, body group, throwing hand
    OJson ratings = OJson::object();
    for (std::size_t i = 0; i < d.ratings.size(); ++i) ratings[d.ratings[i].key] = p.rating_i(static_cast<int>(i));
    j["ratings"] = ratings;
    OJson derived = OJson::object();
    for (const auto& dd : d.derived) derived[dd.key] = derived_rating(d, p, dd);
    j["derived"] = derived;
    OJson hidden = OJson::object();
    for (std::size_t i = 0; i < d.hidden.size(); ++i) hidden[d.hidden[i].key] = p.hidden[i];
    j["hidden"] = hidden;
    OJson tend = OJson::object();
    for (std::size_t i = 0; i < d.tendencies.size(); ++i)
        if (!d.tendencies[i].coachOnly) tend[d.tendencies[i].key] = p.tendencies[i]; // #95 T7: the coach-only four stay hidden
    j["tendencies"] = tend; // #74: 1-20
    OJson prof = OJson::object();
    for (const auto& role : d.graded_roles(p.group)) prof[role] = p.proficiency.count(role) ? p.proficiency.at(role) : d.floor(p.position, role);
    j["proficiency"] = prof;
    OJson ro = OJson::object();
    for (const auto& role : d.graded_roles(p.group)) ro[role] = p.roleOverall.at(role);
    j["roleOverall"] = ro;
    if (p.status == Status::DraftProspect) {
        const DraftRole dr = draft_role(d, p);
        j["draftRole"] = {{"role", dr.role}, {"shift", dr.shift}, {"adj", dr.adj}}; // MG22B
    }
    j["bestRole"] = p.bestRole;
    j["overall"] = p.overall;
    j["archetype"] = p.archetype;
    j["personalityArchetype"] = p.personalityArchetype;
    OJson pers = OJson::object();
    for (std::size_t i = 0; i < d.traits.size(); ++i) pers[d.traits[i].key] = p.personality[i];
    j["personality"] = pers;
    OJson prefs = OJson::object(); // key -> importance (1-20) x direction (sign); see preferenceDefs
    for (const auto& pr : p.preferences) prefs[pr.key] = pr.importance * pr.direction;
    j["preferences"] = prefs;
    OJson ages = OJson::object(); // per growth column (progression.md section 6): peak start and peak end
    for (int c = 0; c < kColumns; ++c) ages[column_name(c)] = {{"peak", p.colAges[static_cast<std::size_t>(c)].peak}, {"end", p.colAges[static_cast<std::size_t>(c)].end}};
    j["ages"] = ages;
    j["cliffAge"] = p.cliffAge; // MG22A: steep decline from this age (hidden)
    // the development rolls (#2, hidden truth): talent, room, dials, rating potentials, background facts
    OJson pots = OJson::object();
    for (std::size_t i = 0; i < d.ratings.size() && i < p.pot.size(); ++i) pots[d.ratings[i].key] = roundi(p.pot[i]);
    j["development"] = {{"talent", round1(p.talent)}, {"room", round1(p.room)}, {"overallPotential", p.overallPotential},
                        {"dials", {{"timing", round1(p.dials.timing)}, {"peakStart", round1(p.dials.peakStart)}, {"peakLength", round1(p.dials.peakLength)}, {"decline", std::round(p.dials.decline * 100) / 100}}},
                        {"potentials", pots}, {"hindsight", hindsight_words(d, p)}};
    j["background"] = {{"draftAge", p.bg.draftAge}, {"school", p.bg.school}, {"convert", p.bg.convert}, {"convertFrom", p.bg.convertFrom}, {"twoSport", p.bg.twoSport},
                       {"newToGame", p.bg.newToGame}, {"junior", p.bg.junior}, {"readability", round1(p.readability * 10) / 10}, {"readReason", p.readReason}};
    // additions to the contract (keys may be added)
    j["international"] = p.international;
    j["smallSchool"] = p.smallSchool;
    j["yearsPro"] = p.yearsPro;
    j["draftYear"] = p.draftYear;
    j["prevOverall"] = p.prevOverall >= 0 ? OJson(p.prevOverall) : OJson(nullptr);
    j["snapsLastSeason"] = p.snapsLastSeason;
    j["personalityRecipe"] = p.personalityRecipe;
    return j;
}

OJson knowledge_entry(const LeagueReport& r, const PlayerKnowledge& k)
{
    const PlayerDefs& d = r.playerDefs;
    OJson e;
    e["playerId"] = k.playerId;
    e["pctScouted"] = k.pctScouted;
    e["source"] = k.source;
    e["scoutId"] = nullable(k.scoutId);
    e["verdict"] = k.verdict ? OJson(*k.verdict) : OJson(nullptr);
    OJson vh = OJson::array();
    for (const auto& [at, v] : k.verdictHistory) vh.push_back({{"atPct", at}, {"verdict", v}});
    e["verdictHistory"] = vh;
    e["archetypeGuess"] = nullable(k.archetypeGuess);
    e["personalityGuess"] = nullable(k.personalityGuess);
    OJson ag = OJson::object();
    for (const char* a : {"athleticism", "technical", "mental"})
        if (k.areaGrades.count(a)) ag[a] = k.areaGrades.at(a);
    e["areaGrades"] = ag;
    e["overallBand"] = k.overallBand ? OJson::array({k.overallBand->first, k.overallBand->second}) : OJson(nullptr);
    e["potentialBand"] = OJson::array({k.potentialBand.first, k.potentialBand.second});
    if (k.full) {
        if (!k.letters.empty() || k.bands.empty()) {
            const Player* p = r.state.player(k.playerId);
            if (p && p->status == Status::DraftProspect) {
                OJson letters = OJson::object();
                for (const auto& [i, l] : k.letters) letters[d.ratings[static_cast<std::size_t>(i)].key] = {{"grade", l.grade}, {"confidence", std::round(l.confidence * 100) / 100}};
                e["letters"] = letters;
            }
        }
        if (!k.bands.empty()) {
            OJson bands = OJson::object();
            for (const auto& [i, b] : k.bands) bands[d.ratings[static_cast<std::size_t>(i)].key] = OJson::array({b.first, b.second});
            e["bands"] = bands;
        }
        OJson notes = OJson::array();
        for (const auto& n : k.notes) notes.push_back({{"text", n.text}, {"source", n.source}, {"staffId", nullable(n.staffId)}});
        e["notes"] = notes;
        if (!k.potentialLetters.empty()) e["potentialLetters"] = k.potentialLetters; // #36: not on this team
    }
    return e;
}

} // namespace

std::map<std::string, OJson> export_json(const LeagueReport& r)
{
    std::map<std::string, OJson> files;
    const League& L = r.state.league;
    const PlayerDefs& d = r.playerDefs;

    // ---- league.json
    {
        OJson j;
        j["meta"] = meta(r, "league");
        OJson confs = OJson::array();
        for (const auto& c : L.conferences) {
            OJson divs = OJson::array();
            for (const auto& did : c.divisions) {
                const auto& dv = L.division(did);
                divs.push_back({{"id", dv.id}, {"name", dv.name}, {"teams", dv.teams}});
            }
            confs.push_back({{"id", c.id}, {"name", c.name}, {"divisions", divs}});
        }
        j["conferences"] = confs;
        OJson teams = OJson::array();
        for (const auto& t : L.teams)
            teams.push_back({{"id", t.id}, {"slotId", t.id}, {"logo", t.logo}, {"city", t.city}, {"name", t.name}, {"fullName", t.fullName}, {"abbrev", t.id},
                             {"colours", {{"primary", t.primary}, {"secondary", t.secondary}}}, {"cityId", t.cityId}, {"conferenceId", t.conferenceId},
                             {"divisionId", t.divisionId}, {"founded", t.founded}, {"identity", t.identity}, {"rivalId", t.rivalId},
                             {"stadium", {{"name", t.stadium.name}, {"naming", t.stadium.naming}, {"roof", t.stadium.roof}, {"surface", t.stadium.surface}, {"capacity", t.stadium.capacity}}},
                             {"logoConcept", t.logoConcept}, {"rivalFromData", t.rivalFromData}});
        j["teams"] = teams;
        OJson cities = OJson::array();
        for (const auto& c : L.cities)
            cities.push_back({{"id", c.id}, {"name", c.name}, {"country", c.country}, {"lat", c.lat}, {"lon", c.lon}, {"utcOffset", c.utcOffset},
                              {"altitudeM", c.altitudeM}, {"climate", c.climate}, {"market", c.marketIndex}, {"marketSize", c.market}, {"tax", c.tax},
                              {"region", c.region}, {"cold", c.cold}, {"decemberHighC", c.decemberHighC}});
        j["cities"] = cities;
        OJson tiers = OJson::array();
        for (const auto& t : L.travelTiers)
            tiers.push_back({{"id", t.id}, {"name", t.name}, {"maxKm", t.maxKm ? OJson(*t.maxKm) : OJson(nullptr)}, {"homeEdgePoints", t.homeEdgePoints}});
        j["travelTiers"] = tiers;
        j["rules"] = {{"preset", L.rules.id}, {"name", L.rules.name}, {"description", L.rules.description},
                      {"seasonGames", L.rules.leagueAndCap.seasonGames}, {"playoffTeams", L.rules.leagueAndCap.playoffTeams}, {"playoffByes", L.rules.leagueAndCap.playoffByes}};
        files["league.json"] = j;
    }

    // ---- schedule.json
    {
        const Schedule& s = r.season.schedule;
        OJson j;
        j["meta"] = meta(r, "schedule", "Generated with the " + s.method + " method; every rule checked (games, division twice, byes, division games opening and closing the season, European road blocks, Thursday and primetime limits).");
        j["weeks"] = s.weeks;
        j["method"] = s.method;
        OJson games = OJson::array();
        for (const auto& g : s.games)
            games.push_back({{"id", g.id}, {"week", g.week}, {"home", g.home}, {"away", g.away}, {"neutral", g.neutral}, {"travelKm", g.travelKm},
                             {"travelTier", g.travelTier}, {"transatlantic", g.transatlantic}, {"kind", g.kind}, {"slot", g.slot}, {"flexed", g.flexed}});
        for (std::size_t i = 0; i < s.games.size(); ++i)
            if (!s.games[i].site.empty()) { games[i]["site"] = s.games[i].site; games[i]["siteName"] = s.games[i].siteName; }
        j["games"] = games;
        j["fairness"] = OJson::parse(fairness_json(schedule_fairness(r.state.league, s, {})).dump()); // #132 Q5 (no last season here: strength of schedule 0.5)
        OJson byes = OJson::object(), byeWeeks = OJson::object();
        for (const auto& [t, w] : s.byes) {
            if (!w.empty()) byes[t] = w.front();
            byeWeeks[t] = w;
        }
        j["byes"] = byes;
        j["byeWeeks"] = byeWeeks;
        files["schedule.json"] = j;
    }

    // ---- season.json
    {
        const SeasonResult& s = r.season;
        OJson j;
        j["meta"] = meta(r, "season", "Placeholder results (seeded, driven by roster strength and the home edge) until the 11v11 sim plays the games.");
        OJson res = OJson::array();
        for (const auto& g : s.results) res.push_back({{"gameId", g.gameId}, {"homeScore", g.homeScore}, {"awayScore", g.awayScore}});
        j["results"] = res;
        OJson st = OJson::array();
        for (const auto& t : s.standings.teams) {
            OJson e = {{"teamId", t.teamId}, {"w", t.w}, {"l", t.l}, {"t", t.t}, {"pf", t.pf}, {"pa", t.pa}, {"divRecord", t.div_record()}, {"divRank", t.divRank}};
            if (t.seed) { e["seed"] = t.seed; e["seedReason"] = t.seedReason; }
            if (!t.divRankReason.empty()) e["divRankReason"] = t.divRankReason;
            e["confRecord"] = std::to_string(t.confW) + "-" + std::to_string(t.confL) + (t.confT ? "-" + std::to_string(t.confT) : "");
            st.push_back(e);
        }
        j["standings"] = st;
        OJson strength = OJson::object();
        for (const auto& [t, v] : s.strength) strength[t] = round1(v);
        j["teamStrength"] = strength;
        OJson rounds = OJson::array();
        for (const auto& pr : s.bracket.rounds) {
            OJson games = OJson::array();
            for (const auto& g : pr.games) {
                OJson x = {{"home", g.home}, {"away", g.away}, {"homeScore", g.homeScore}, {"awayScore", g.awayScore}, {"neutral", g.neutral}, {"winner", g.winner}};
                if (!g.site.empty()) x["site"] = g.site;
                games.push_back(x);
            }
            rounds.push_back({{"round", pr.name}, {"conference", nullable(pr.conference)}, {"games", games}});
        }
        j["playoffs"] = {{"rounds", rounds}, {"champion", s.bracket.champion}};
        files["season.json"] = j;
    }

    // ---- players.json (truth)
    {
        OJson j;
        j["meta"] = meta(r, "players", "The TRUE player model: what the sim reads. No team sees this; compare with knowledge/<team>.json.");
        OJson rd = OJson::array();
        for (const auto& x : d.ratings) rd.push_back({{"key", x.key}, {"label", x.label}, {"group", x.group}, {"groupLabel", x.groupLabel}, {"scale", {0, 99}}, {"column", column_name(x.column)}, {"area", to_string(x.area)}});
        for (const auto& x : d.derived) {
            OJson from = OJson::array();
            for (int i : x.from) from.push_back(d.ratings[static_cast<std::size_t>(i)].key);
            std::string gl;
            for (const auto& rr : d.ratings) if (rr.group == x.group) gl = rr.groupLabel;
            rd.push_back({{"key", x.key}, {"label", x.label}, {"group", x.group}, {"groupLabel", gl}, {"derived", true}, {"from", from}, {"scale", {0, 99}}});
        }
        j["ratingDefs"] = rd;
        OJson hd = OJson::array();
        for (const auto& x : d.hidden) hd.push_back({{"key", x.key}, {"label", x.label}, {"scale", {1, 20}}}); // #27: hidden traits 1-20
        j["hiddenDefs"] = hd;
        OJson td = OJson::array();
        for (const auto& x : d.tendencies)
            if (!x.coachOnly) td.push_back({{"key", x.key}, {"label", x.label}, {"low", x.low}, {"high", x.high}});
        j["tendencyDefs"] = td;
        OJson trd = OJson::array();
        for (const auto& x : d.traits) trd.push_back({{"key", x.key}, {"label", x.label}, {"scale", {1, 20}}, {"drives", x.drives}});
        j["traitDefs"] = trd;
        OJson groups = OJson::object();
        for (const auto& gid : d.groupOrder) {
            const GroupDef& g = d.group(gid);
            OJson arch = OJson::array();
            for (const auto& a : g.archetypes) arch.push_back(a.name);
            OJson aa = OJson::object();
            for (int a = 0; a < 3; ++a) aa[to_string(static_cast<Area>(a))] = {{"peak", g.areaAges[static_cast<std::size_t>(a)][0]}, {"end", g.areaAges[static_cast<std::size_t>(a)][1]}};
            groups[gid] = {{"label", g.label}, {"roles", g.roles}, {"extraRoles", g.extraRoles}, {"archetypes", arch}, {"draftValueShift", g.draftValueShift}, {"roleDraftShift", g.roleDraftShift},
                           {"defaultAges", {{"peak", g.defaultPeak}, {"regression", g.defaultRegression}}}, {"areaAges", aa}};
        }
        j["groups"] = groups;
        OJson ls = OJson::array();
        for (const auto& [grade, min] : r.fog.letterScale) ls.push_back({{"grade", grade}, {"min", min}});
        j["letterScale"] = ls;
        auto pdefs = [](const std::vector<PreferenceDef>& v) {
            OJson a = OJson::array();
            for (const auto& x : v) {
                OJson dl = OJson::object();
                for (const auto& [dir, lab] : x.dirLabels) dl[std::to_string(dir)] = lab;
                a.push_back({{"key", x.key}, {"label", x.label}, {"low", x.low}, {"high", x.high}, {"dirLabels", dl}, {"twoWay", x.directions.size() > 1}});
            }
            return a;
        };
        j["preferenceDefs"] = {{"players", pdefs(d.preferences)}, {"coaches", pdefs(d.coachPreferences)},
                               {"note", "preferences: key -> importance 1-20; a negative value means the second direction (dirLabels \"-1\")"}};
        OJson ps = OJson::array();
        std::vector<const Player*> sorted;
        for (const auto& p : r.state.players) sorted.push_back(&p);
        std::stable_sort(sorted.begin(), sorted.end(), [](const Player* a, const Player* b) { return a->id < b->id; });
        for (const Player* p : sorted) ps.push_back(player_json(r, *p));
        j["players"] = ps;
        OJson checks = OJson::array();
        for (const auto& c : r.classChecks) checks.push_back({{"check", c.check}, {"value", c.value}, {"min", c.min}, {"max", c.max}, {"pass", c.pass}});
        j["draftClass"] = {{"draftYear", r.state.season + 1}, {"size", static_cast<int>(r.state.draft_class().size())}, {"guardrails", checks}};
        files["players.json"] = j;
    }

    // ---- knowledge/<team>.json (fog)
    for (const auto& tk : r.knowledge) {
        OJson j;
        OJson m = meta(r, "knowledge", tk.full ? "Everything this team believes, rating by rating." : "Summary only: verdicts and bands (full detail is written for --fog-teams teams).");
        m["teamId"] = tk.teamId;
        m["detail"] = tk.full ? "full" : "summary";
        j["meta"] = m;
        j["teamId"] = tk.teamId;
        j["detail"] = tk.full ? "full" : "summary";
        OJson ps = OJson::array();
        for (const auto& k : tk.players) ps.push_back(knowledge_entry(r, k));
        j["players"] = ps;
        files["knowledge/" + tk.teamId + ".json"] = j;
    }

    // ---- boards.json
    {
        OJson j;
        j["meta"] = meta(r, "boards", "Public consensus board and every team's director-of-player-personnel board.");
        OJson cons = OJson::array();
        for (const auto& b : r.publicBoard) cons.push_back({{"rank", b.rank}, {"playerId", b.playerId}});
        j["consensus"] = cons;
        OJson dirs = OJson::object();
        // full-fog teams first (the viewer opens the first one), then the rest in league order
        std::vector<const TeamKnowledge*> order;
        for (const auto& tk : r.knowledge) if (tk.full) order.push_back(&tk);
        for (const auto& tk : r.knowledge) if (!tk.full) order.push_back(&tk);
        for (const TeamKnowledge* tk : order) {
            OJson b = OJson::array();
            for (const auto& e : tk->directorBoard) b.push_back({{"rank", e.rank}, {"playerId", e.playerId}});
            dirs[tk->teamId] = b;
        }
        j["directors"] = dirs;
        files["boards.json"] = j;
    }

    // ---- development.json
    {
        OJson j;
        j["meta"] = meta(r, "development", "A " + std::to_string(r.soak.seasons.size()) + "-season soak of the whole league (placeholder draft and roster moves). Tracked: the first draft class, a roster sample and the guardrail test player.");
        j["seasons"] = r.soak.seasons;
        OJson tracked = OJson::array();
        for (const auto& t : r.soak.tracked) {
            OJson years = OJson::array();
            for (const auto& y : t.years) {
                OJson x = {{"season", y.season}, {"age", y.age}};
                if (y.retired) {
                    x["overall"] = nullptr; x["physical"] = nullptr; x["technical"] = nullptr; x["mental"] = nullptr; x["snaps"] = 0; x["retired"] = true;
                } else {
                    x["overall"] = round1(y.overall); x["physical"] = round1(y.physical); x["technical"] = round1(y.technical); x["mental"] = round1(y.mental); x["snaps"] = y.snaps;
                }
                if (y.acceleration) x["acceleration"] = round1(*y.acceleration);
                years.push_back(x);
            }
            tracked.push_back({{"playerId", t.playerId}, {"name", t.name}, {"group", t.group}, {"developmentArchetype", t.developmentArchetype},
                               {"guardrail", t.guardrail}, {"startStatus", t.startStatus}, {"years", years}});
        }
        j["tracked"] = tracked;
        OJson sanity = OJson::array();
        for (const auto& s : r.soak.sanity) sanity.push_back({{"check", s.check}, {"value", s.value}, {"min", s.min}, {"max", s.max}, {"pass", s.pass}});
        j["sanity"] = sanity;
        OJson per = OJson::array();
        for (const auto& s : r.soak.perSeason)
            per.push_back({{"season", s.season}, {"champion", s.champion}, {"meanOverall", s.meanOverall}, {"meanAge", s.meanAge}, {"players", s.players},
                           {"elite", s.elite}, {"retirements", s.retirements}, {"leftLeague", s.leftLeague}, {"drafted", s.drafted}, {"released", s.released}});
        j["perSeason"] = per;
        auto rows = [](const std::vector<SpreadRow>& v) {
            OJson a = OJson::array();
            for (const auto& x : v) a.push_back({{"key", x.key}, {"n", x.n}, {"p10", x.p10}, {"median", x.median}, {"p90", x.p90}, {"max", x.max}, {"mean", x.mean}});
            return a;
        };
        const SoakReview& rv = r.soak.review;
        OJson steps = OJson::object();
        for (const auto& [k, n] : rv.tiebreakerSteps) steps[k] = n;
        j["review"] = {{"overallByGroup", rows(rv.overallByGroup)}, {"retirementAgeByGroup", rows(rv.retirementAgeByGroup)}, {"leftLeagueAge", rows({rv.leftLeagueAge})},
                       {"peakAgeByGroup", rows(rv.peakAgeByGroup)}, {"draftClasses", rows(rv.draftClasses)},
                       {"draftClassHighPotential", rv.draftClassHighPotential}, {"tiebreakerSteps", steps}, {"tiesDecided", rv.tiesDecided}};
        files["development.json"] = j;
    }

    // ---- staff.json (truth)
    {
        const StaffDefs& sd = r.staffDefs;
        OJson j;
        j["meta"] = meta(r, "staff");
        OJson rd = OJson::array();
        for (const auto& x : sd.ratings) rd.push_back({{"key", x.key}, {"label", x.label}, {"group", x.group}, {"groupLabel", x.groupLabel}, {"scale", {1, 20}}});
        j["ratingDefs"] = rd;
        OJson roles = OJson::object();
        for (const auto& id : sd.roleOrder) {
            const auto& role = sd.role(id);
            roles[id] = {{"primary", role.primaryKeys}, {"secondary", role.secondaryKeys}};
        }
        j["roles"] = roles;
        OJson staff = OJson::array();
        for (const auto& s : r.state.staff) {
            OJson ratings = OJson::object();
            for (std::size_t i = 0; i < sd.ratings.size(); ++i) ratings[sd.ratings[i].key] = s.ratings[i];
            OJson fit = OJson::object();
            for (const auto& id : sd.roleOrder) fit[id] = s.roleFit.at(id);
            OJson pers = OJson::object();
            for (std::size_t i = 0; i < d.traits.size(); ++i) pers[d.traits[i].key] = s.personality[i];
            std::string bias;
            for (const auto& b : s.biases) bias += (bias.empty() ? "" : " + ") + b;
            OJson sprefs = OJson::object();
            for (const auto& pr : s.preferences) sprefs[pr.key] = pr.importance * pr.direction;
            staff.push_back({{"id", s.id}, {"name", s.name()}, {"teamId", s.teamId}, {"role", s.role}, {"age", s.age}, {"ratings", ratings},
                             {"roleFit", fit}, {"personality", pers}, {"ages", {{"peak", s.ages.peak}, {"end", s.ages.end}}}, {"scoutGrade", s.scoutGrade},
                             {"positionExpertise", s.expertise}, {"bias", nullable(bias)}, {"biases", s.biases}, {"potential", s.potential},
                             {"side", nullable(s.side)}, {"personalityArchetype", derive_personality(d, s.personality)}, {"preferences", sprefs}});
        }
        j["staff"] = staff;
        OJson as = OJson::array();
        for (const auto& a : r.assignments) as.push_back({{"scoutId", a.scoutId}, {"teamId", a.teamId}, {"playerId", a.playerId}, {"weeks", a.weeks}});
        j["assignments"] = as;
        files["staff.json"] = j;
    }
    return files;
}

std::string dump_json(const OJson& doc)
{
    return doc.dump(-1, ' ', false, nlohmann::json::error_handler_t::strict);
}

std::size_t write_json_files(const std::string& dir, const std::map<std::string, OJson>& files)
{
    std::size_t total = 0;
    for (const auto& [rel, doc] : files) {
        const std::filesystem::path path = std::filesystem::path(dir) / rel;
        std::filesystem::create_directories(path.parent_path());
        std::ofstream out(path, std::ios::binary);
        const std::string text = dump_json(doc);
        out << text;
        total += text.size();
    }
    return total;
}

} // namespace fmgmt
