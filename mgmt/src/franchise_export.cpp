#include "footballmgmt/agency.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/eras.h"
#include "footballmgmt/season_review.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/season_tickets.h"
#include "footballmgmt/stadium.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/trade3.h"
#include "footballmgmt/injured_list.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/talks.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/escalation.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/fa_pool.h"
#include "footballmgmt/franchise_export.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/agents.h"
#include "footballmgmt/roster_view.h"
#include "footballmgmt/roster_games.h"
#include "footballmgmt/contract_grades.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/cap_planner.h"
#include "footballmgmt/contract_bets.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/trade_tools.h"

#include "footballmgmt/duties.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/likelihood.h"

#include <algorithm>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/reports.h"
#include "footballmgmt/health.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/business.h"
#include "footballmgmt/staff.h"
#include "footballmgmt/class_tiers.h"
#include "footballmgmt/export.h"
#include "footballmgmt/plan_mode.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/brand.h"
#include "footballmgmt/spring_league.h"
#include "footballmgmt/league_timeline.h"

namespace fmgmt {

namespace {

OJson meta(const World& w, const FranchiseRun& run, const char* kind, const char* note)
{
    OJson m;
    m["schemaVersion"] = kSchemaVersion;
    m["kind"] = kind;
    m["sample"] = false;
    m["seed"] = run.seed;
    m["config"] = run.config;
    m["league"] = w.L.name;
    m["season"] = w.history.empty() ? w.year.season : w.history.back().season;
    m["phase"] = w.part();
    m["years"] = run.years;
    m["firstSeason"] = w.history.empty() ? w.year.season : w.history.front().season;
    m["date"] = iso_date(w.today);
    m["note"] = note;
    return m;
}

} // namespace

OJson person_row(const World& w, const Player& p)
{
    (void)w;
    return OJson::array({p.name(), p.group, p.position, p.age, p.overall, p.teamId, to_string(p.status)});
}

// progression.md section 10 and #30: each rostered player's development label, this season's sources by sign only
// ("Snaps ++", "Age -"; nothing for a source with no clear effect), his rolls as hindsight words after his fourth season.
OJson development_rows(const World& w, const std::string& team)
{
    static const std::vector<std::pair<std::string, std::string>> names{{"natural", "Natural growth"}, {"practice", "Practice"}, {"games", "Snaps"},
                                                                         {"study", "Extra study"}, {"recovery", "Earning back"}, {"age", "Age"}};
    OJson rows = OJson::array();
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const PlayerFile& f = w.files.at(p->id);
        std::string src;
        for (const auto& [k, label] : names) {
            auto it = f.devSources.find(k);
            if (it == f.devSources.end()) continue;
            const double v = it->second;
            const std::string sign = v >= 1.5 ? "++" : v >= 0.3 ? "+" : v <= -1.5 ? "−−" : v <= -0.3 ? "−" : "";
            if (!sign.empty()) src += (src.empty() ? "" : " · ") + label + " " + sign;
        }
        double owed = 0;
        for (std::size_t i = 0; i < p->mark.size(); ++i)
            if (p->mark[i] >= 0) owed += p->mark[i] - p->ratings[i];
        rows.push_back(OJson::array({p->id, development_label(w.pd, w.gen.prog, *p), src, p->yearsPro >= 4 ? hindsight_words(w.pd, *p) : std::string(), round1(owed)}));
    }
    return rows;
}
std::map<std::string, OJson> export_franchise(const World& w, const FranchiseRun& run)
{
    std::map<std::string, OJson> files;
    // ---- franchise.json: rosters, transactions, seasons
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise", "A franchise run: every day simulated. Rosters as of the export date; the full transaction log.");
        // people referenced anywhere (current players + everyone in the log who still exists)
        std::set<std::string> ids;
        for (const auto& p : w.st.players)
            if (!p.teamId.empty() || p.status == Status::FreeAgent || p.status == Status::Waivers) ids.insert(p.id);
        for (const auto& t : w.log)
            if (!t.playerId.empty()) ids.insert(t.playerId);
        OJson people = OJson::object();
        for (const auto& id : ids) {
            const Player* p = w.player(id);
            if (p) people[id] = person_row(w, *p);
            else people[id] = OJson::array({"(retired)", "", "", 0, 0, "", "retired"});
        }
        j["people"] = people;
        j["peopleColumns"] = OJson::array({"name", "group", "position", "age", "overall", "teamId", "status"});
        OJson teams = OJson::array();
        for (const auto& t : w.L.teams) {
            OJson active = OJson::array(), ps = OJson::array(), reserve = OJson::array();
            for (const Player* p : w.on_team(t.id, Status::Roster)) active.push_back(p->id);
            for (const Player* p : w.on_team(t.id, Status::PracticeSquad)) ps.push_back(OJson::array({p->id, w.files.at(p->id).psProtected, w.files.at(p->id).ipp, w.files.at(p->id).psProtectThroughWeek})); // queue 7: the last week he is protected (1000 = indefinitely)
            for (const Player* p : w.on_team(t.id, Status::Reserve)) {
                const auto& f = w.files.at(p->id);
                reserve.push_back(OJson::array({p->id, to_string(f.reserve), f.irDesignatedForReturn}));
            }
            const auto& tf = w.teams.at(t.id);
            // depth chart: package -> slot -> [[id, true grade, staff grade], ...]
            OJson depth = OJson::object();
            OJson teamPks = OJson::array(); // this team's packages (its schemes' shares and roles, MG24)
            for (const auto& pk : team_packages(w, t.id)) {
                OJson sl = OJson::array();
                for (const auto& s : pk.slots) sl.push_back(OJson::array({s.id, s.role}));
                teamPks.push_back({{"id", pk.id}, {"label", pk.label}, {"side", pk.side}, {"share", pk.share}, {"slots", sl}});
            }
            for (const auto& pk : team_packages(w, t.id)) {
                auto it = tf.depth.chart.find(pk.id);
                if (it == tf.depth.chart.end()) continue;
                OJson slots = OJson::object();
                for (const auto& sl : pk.slots) {
                    OJson list = OJson::array();
                    if (auto s = it->second.find(sl.id); s != it->second.end())
                        for (const auto& id : s->second)
                            if (const Player* p = w.player(id))
                                list.push_back(OJson::array({id, round1(role_overall(w.pd, *p, sl.role)), round1(staff_grade(w, t.id, *p, sl.role, pk.side))}));
                    slots[sl.id] = list;
                }
                depth[pk.id] = slots;
            }
            OJson overrides = OJson::object();
            for (const auto& [k, v] : tf.depth.overrides) overrides[k] = v;
            teams.push_back({{"id", t.id}, {"active", active}, {"practiceSquad", ps}, {"reserve", reserve},
                             {"irReturnsUsed", tf.irReturnsUsed}, {"cutdownDesignationsUsed", tf.cutdownDesignationsUsed},
                             {"depth", depth}, {"packages", teamPks}, {"schemes", {{"offence", tf.offScheme}, {"defence", tf.defScheme}, {"coverage", tf.coverage}}}, {"depthOverrides", overrides}, {"brokenPromises", tf.brokenPromises}});
        }
        j["teams"] = teams;
        OJson tx = OJson::array();
        for (const auto& t : w.log) tx.push_back(OJson::array({iso_date(t.day), t.teamId, t.kind, t.playerId, t.detail, t.otherTeamId, t.reason.empty() ? "unknown" : t.reason, t.decider, t.lean, t.line, t.why}));
        j["transactions"] = tx;
        j["transactionColumns"] = OJson::array({"date", "teamId", "kind", "playerId", "detail", "otherTeamId", "reason", "decider", "lean", "line", "why"});
        // line: the public line (facts); reason, decider, lean and why are the debug truth (the fog, Rob 2026-12-06)
        OJson seasons = OJson::array();
        for (const auto& s : w.history) {
            OJson st = OJson::array();
            for (const auto& r : s.standings.teams) st.push_back(OJson::array({r.teamId, r.w, r.l, r.t, r.seed}));
            seasons.push_back({{"season", s.season}, {"champion", s.bracket.champion}, {"standings", st}});
        }
        j["seasons"] = seasons;
        // service time
        OJson service = OJson::object();
        for (const auto& [id, f] : w.files)
            if (const Player* p = w.player(id); p && !p->teamId.empty()) service[id] = OJson::array({f.accrued, f.credited});
        j["service"] = service;
        // packages and public tags
        OJson pks = OJson::array();
        for (const auto& pk : w.depthData.packages) {
            OJson sl = OJson::array();
            for (const auto& s : pk.slots) sl.push_back(OJson::array({s.id, s.role}));
            pks.push_back({{"id", pk.id}, {"label", pk.label}, {"side", pk.side}, {"share", pk.share}, {"slots", sl}});
        }
        j["packages"] = pks;
        OJson tagDefs = OJson::array();
        for (const auto& td : w.depthData.tags)
            tagDefs.push_back({{"id", td.id}, {"label", td.label}, {"promise", td.promise}, {"ask", td.ask}, {"offerRate", td.offerRate}, {"mood", td.mood}});
        j["tagDefs"] = tagDefs;
        OJson tags = OJson::object();
        for (const auto& [id, f] : w.files)
            if (!f.tag.empty())
                if (const Player* p = w.player(id); p && !p->teamId.empty()) tags[id] = f.tag;
        j["tags"] = tags;
        // front office: reputation, credibility, promises (MG20)
        OJson fo = OJson::object();
        for (const auto& [id, t] : w.teams) {
            OJson counts = OJson::object();
            for (const auto& [s, m] : t.reputation.bySeason) {
                OJson x = OJson::object();
                for (const auto& [k, v] : m) x[k] = v;
                counts[std::to_string(s)] = x;
            }
            fo[id] = {{"tags", t.reputation.tags}, {"credibility", t.reputation.credibility}, {"patterns", counts}};
        }
        j["frontOffice"] = fo;
        // #80 team direction: every team's (yours real, the rest as the media read them; the real one for the debug
        // view), its history, and your staff's suggestion
        {
            OJson dir = OJson::object();
            OJson labels = OJson::object();
            for (const auto& id : direction_ids()) labels[id] = direction_label(w, id);
            dir["labels"] = labels;
            OJson teams = OJson::object();
            for (const auto& t : w.L.teams) {
                const TeamFile& tf = w.teams.at(t.id);
                OJson hist = OJson::array();
                for (const auto& h : tf.directionHistory) hist.push_back(OJson::array({iso_date(h.day), h.id, h.by}));
                teams[t.id] = {{"direction", tf.direction}, {"read", tf.directionRead}, {"since", tf.directionSince}, {"history", hist}};
            }
            dir["teams"] = teams;
            if (!w.userTeam.empty()) {
                const DirectionSuggestion s = suggest_direction(w, w.userTeam);
                dir["suggestion"] = {{"team", w.userTeam}, {"direction", s.id}, {"reason", s.reason}};
            }
            j["directions"] = dir;
        }
        OJson prom = OJson::array();
        // #7: every promise with its condition, status word, progress line and deadline (the Promises view, the to-do)
        for (const auto& p : w.promises) {
            std::string cond;
            if (p.measure == "grade") cond = "grade " + std::to_string(static_cast<int>(p.target)) + "+ over " + std::to_string(p.windowGames) + " games";
            else if (p.measure == "conduct") cond = "no fines for " + std::to_string(p.windowGames) + " weeks";
            prom.push_back(OJson::array({p.team, p.playerId, p.kind, iso_date(p.madeDay), p.dueSeason, p.resolved, p.kept, p.param, cond,
                                         promise_status_word(w, p), promise_progress(w, p), p.deliverBy >= 0 ? iso_date(p.deliverBy) : std::string("")}));
        }
        j["promises"] = prom;
        j["promiseColumns"] = OJson::array({"team", "playerId", "commitment", "made", "dueSeason", "resolved", "kept", "detail", "condition", "status", "progress", "deliverBy"});
        j["reputationDefs"] = OJson::parse(w.reputationData.at("patterns").dump());
        // group 10 M1: the league timeline (dated league events), rules changed by season, pending changes, and which
        // rules the game engine reads (only those are votable)
        OJson tl = OJson::parse(timeline_view(w).dump());
        for (auto& e : tl["events"]) e["date"] = iso_date(e.at("day").get<int>());
        j["leagueTimeline"] = tl;
        // group 10 M3 (#83): the League office card - the commissioner, his two words, recent rulings, the eras
        OJson off = OJson::parse(office_view(w).dump());
        if (off.contains("rulings"))
            for (auto& r : off["rulings"]) r["date"] = iso_date(r.at("day").get<int>());
        j["leagueOffice"] = off;
        // group 10 M4 (#18): the committee - ballots and votes, changes and their measured effects, Commissioner mode,
        // the trends, the State of the League reports, the almanac's eras
        j["committee"] = OJson::parse(committee_view(w).dump());
        // #123: the almanac's Eras page - scheme shares and style by season, each era, its teams, coaches, rules and stars
        j["schemeEras"] = OJson::parse(era_view(w).dump());
        // #124: every season in review as your team reads it (the almanac's season pages)
        OJson reviews = OJson::array();
        for (int season : season_review_seasons(w)) reviews.push_back(season_review_view(w, season, w.userTeam));
        j["seasonReviews"] = std::move(reviews);
        // group 10 M5 (#84): the Other leagues page - the spring league's standings, results, leaders, top FLA prospects
        // (your scouts' read), champions and this spring's lines
        OJson spr = OJson::parse(spring_view(w, w.userTeam).dump());
        for (auto& g : spr["games"]) g["date"] = iso_date(g.at("day").get<int>());
        j["springLeague"] = spr;
        // #23 (group 10 M6): every slot's identities by season (the History tab, the almanac); your club's Brand view
        OJson brands = OJson::object();
        for (const auto& t : w.L.teams) brands[t.id] = OJson::parse(brand_view(w, t.id).dump());
        j["identities"] = brands;
        if (!w.userTeam.empty()) j["brand"] = brands[w.userTeam];
        files["franchise.json"] = j;
    }
    // ---- franchise-cap.json: contracts and cap books (true), and what other teams see
    {
        const Json vis = w.dir.load("contracts/visibility.json");
        const double gLo = vis.at("guaranteeHeadline")[0], gHi = vis.at("guaranteeHeadline")[1];
        const bool hideInc = vis.value("hideIncentives", true);
        OJson j;
        j["meta"] = meta(w, run, "franchise-cap", "Contracts and cap books per team. True numbers, plus the public view other teams have (incentives hidden, guarantees from the agent's headline).");
        const int s = cap_season(w);
        j["capSeason"] = s;
        j["capModel"] = w.rules.leagueAndCap.capModel == CapModel::Full ? "full" : "simple";
        OJson caps = OJson::object();
        for (int y = s - 2; y <= s + 3; ++y) caps[std::to_string(y)] = league_cap(w, y);
        j["leagueCap"] = caps;
        j["capEconomy"] = OJson::parse(cap_economy_view(w, "").dump()); // #17: announced and projected caps, the TV deal
        j["minimumSalary"] = minimum_salary(w, 0, s);
        OJson teams = OJson::array();
        for (const auto& t : w.L.teams) {
            const TeamCap& tc = w.teams.at(t.id).cap;
            OJson books = OJson::object();
            for (int y = s; y <= s + 3; ++y)
                books[std::to_string(y)] = {{"cap", league_cap(w, y)}, {"rollover", tc.rollover.count(y) ? tc.rollover.at(y) : 0},
                                            {"dead", tc.dead_in(y)}, {"adjustments", tc.adjustments.count(y) ? tc.adjustments.at(y) : 0},
                                            {"used", team_cap_used(w, t.id, y)}, {"cash", tc.cash.count(y) ? tc.cash.at(y) : 0}};
            OJson dead = OJson::array();
            for (const auto& d : tc.dead)
                if (d.season >= s - 1) dead.push_back(OJson::array({d.season, iso_date(d.day), d.playerId, d.reason, d.amount}));
            OJson cash = OJson::object();
            for (const auto& [y, m] : tc.cash) cash[std::to_string(y)] = m;
            const Json ce = cap_economy_view(w, t.id); // #17: the staff's projection and the cash-floor tracker
            teams.push_back({{"id", t.id}, {"books", books}, {"dead", dead}, {"cashBySeason", cash}, {"top51", top51_now(w)},
                             {"capColumns", OJson::parse(ce.at("columns").dump())}, {"projectionBy", ce.value("projectionBy", std::string())},
                             {"cashFloor", OJson::parse(ce.at("floor").dump())}});
        }
        j["teams"] = teams;
        // every contract: years [season, base, proration, rosterBonus, workoutBonus, ltbe, nltbe, capHit, guaranteed, guarantee, void, option]
        OJson cs = OJson::object();
        for (const auto& [id, c] : w.contracts) {
            if (c.kind == "practice_squad") continue;
            OJson years = OJson::array(), pub = OJson::array();
            for (const auto& y : c.years) {
                const Money hit = cap_hit(w, c, y.season);
                years.push_back(OJson::array({y.season, y.base, y.proration, y.rosterBonus, y.workoutBonus, y.ltbe, y.nltbe, hit, y.guaranteed, to_string(y.guarantee), y.isVoid, y.option}));
                pub.push_back(OJson::array({y.season, hideInc ? hit - y.ltbe : hit}));
            }
            Money g = c.bonus_total();
            for (const auto& y : c.years) g += y.guarantee == Guarantee::None ? 0 : y.guaranteed;
            const double u = static_cast<double>(Rng::hash("headline/" + c.id) % 1000) / 1000.0;
            OJson bonuses = OJson::array();
            for (const auto& b : c.bonuses) bonuses.push_back(OJson::array({b.kind, b.amount, b.firstSeason, b.years}));
            cs[id] = {{"id", c.id}, {"teamId", c.teamId}, {"kind", c.kind}, {"signed", iso_date(c.signedDay)}, {"signedSeason", c.signedSeason},
                      {"value", c.total_value()}, {"apy", c.apy()}, {"guaranteedTotal", g}, {"bonuses", bonuses}, {"accelerated", c.accelerated},
                      {"vetBenefit", c.vetBenefit}, {"draftRound", c.draftRound}, {"draftPick", c.draftPick}, {"fifthYearOption", c.fifthYearOption},
                      {"ppeLevel", c.ppeLevel}, {"tagCount", c.tagCount}, {"years", years},
                      {"public", {{"years", pub}, {"guaranteedHeadline", static_cast<Money>(static_cast<double>(g) * (gLo + u * (gHi - gLo)) / 1000) * 1000}}}};
        }
        j["contracts"] = cs;
        j["contractYearColumns"] = OJson::array({"season", "base", "proration", "rosterBonus", "workoutBonus", "ltbe", "nltbe", "capHit", "guaranteed", "guarantee", "void", "option"});
        files["franchise-cap.json"] = j;
    }
    // ---- franchise-draft.json: every draft, trades, picks owned, class strength (truth vs pundits), GM philosophies
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-draft", "Draft rooms (pick by pick with consensus, team-board and true ranks), draft-day trades, every pick still owned, class strength by position (hidden truth vs what pundits said), GM philosophies.");
        std::map<int, OJson> drafts;
        for (const auto& r : w.draftHistory)
            drafts[r.year].push_back(OJson::array({r.number, r.round, r.team, r.original, r.playerId, r.consensusRank, r.boardRank, r.trueRank, r.note}));
        OJson ds = OJson::array();
        for (auto& [y, picks] : drafts) ds.push_back({{"year", y}, {"picks", picks}});
        j["drafts"] = ds;
        j["pickColumns"] = OJson::array({"number", "round", "team", "original", "playerId", "consensusRank", "boardRank", "trueRank", "note"});
        OJson tr = OJson::array();
        for (const auto& t : w.pickTrades)
            tr.push_back({{"date", iso_date(t.day)}, {"year", t.year}, {"from", t.from}, {"to", t.to}, {"gave", t.gave}, {"got", t.got},
                          {"valueGiven", round1(t.valueGiven)}, {"valueGot", round1(t.valueGot)}, {"note", t.note}});
        j["trades"] = tr;
        OJson owned = OJson::array();
        for (const auto& p : w.picks) {
            if (!p.usedOn.empty() || p.year < w.upcoming_draft_year()) continue;
            OJson cond = nullptr;
            if (p.condition) cond = {{"kind", p.condition->kind}, {"playerId", p.condition->playerId}, {"threshold", p.condition->threshold}, {"text", p.condition->text}, {"resolved", p.condition->resolved}, {"met", p.condition->met}};
            owned.push_back({{"id", p.id}, {"year", p.year}, {"round", p.round}, {"original", p.original}, {"owner", p.owner}, {"comp", p.comp},
                             {"reason", p.compReason}, {"value", round1(pick_value(w, p))}, {"condition", cond}});
        }
        j["picks"] = owned;
        OJson strength = OJson::object();
        for (const auto& [y, cs] : w.classStrength) {
            OJson truth = OJson::object(), pundit = OJson::object();
            for (const auto& [g, l] : cs.groupLevel) truth[g] = l;
            auto pv = w.classPundits.count(y) ? w.classPundits.at(y) : pundit_view(w, y);
            for (const auto& [g, l] : pv) pundit[g] = l;
            strength[std::to_string(y)] = {{"class", cs.classLevel}, {"truth", truth}, {"pundits", pundit}, {"drafted", w.classPundits.count(y) > 0}};
        }
        j["classStrength"] = strength;
        // #44: the Philosophy tab (labels public; scale words for others, numbers for your own GM; sliders, theme,
        // scheme leans and preference, background, mentor, drift history)
        OJson phil = OJson::object();
        for (const auto& [id, t] : w.teams) {
            const Philosophy& ph = t.philosophy;
            OJson sc = OJson::object(), words = OJson::object(), sl = OJson::object(), leans = OJson::object();
            for (const auto& [k, v] : ph.scale) { sc[k] = v; words[k] = scale_word(w, k, v); }
            for (const auto& [g, v] : ph.positionalValue) sl[g] = v;
            for (const auto& [f, v] : ph.schemeLean) leans[f] = v;
            const std::string gmId = gm_of(w, id);
            phil[id] = {{"gm", gmId}, {"scales", sc}, {"scaleWords", words}, {"labels", ph.labels}, {"summary", philosophy_summary(ph)}, {"theme", ph.theme},
                        {"sliders", sl}, {"schemeLeans", leans}, {"preferOffence", scheme_preference(w, ph, "offence")}, {"preferDefence", scheme_preference(w, ph, "defence")},
                        {"background", ph.background}, {"coachingSide", ph.coachingSide}, {"mentor", ph.mentor}, {"drift", ph.driftLog},
                        {"priceFactors", [&] { OJson o = OJson::object(); for (const auto& [g, v] : ph.positionalValue) o[g] = std::round(gm_price_factor(w, id, g) * 1000) / 1000; return o; }()}};
        }
        j["philosophies"] = phil;
        // classes on the board now (for the big board on the Draft value tab)
        OJson classes = OJson::object();
        const RatingRefs refs = rating_refs(w.pd, w.st.players); // #184 scout lines
        for (const auto& p : w.st.players)
            if (p.status == Status::DraftProspect)
            {
                OJson grades = OJson::object(); // the group's roles (MG22B: the board picks the best role after shifts)
                for (const auto& r : w.pd.group(p.group).roles) grades[r] = std::round(role_overall(w.pd, p, r) * 10.0) / 10.0;
                // #2 section 9: what an average scout says at 60 % scouted, his potential band's width, a hard read's reason
                static const ScoutSkills average{};
                AssessContext actx{"", &average, 60, false, false, w.seed, w.year.season};
                actx.refs = &refs;
                const PlayerKnowledge k = assess(w.fog, w.pd, p, actx);
                classes[std::to_string(p.classYear)].push_back(OJson::array({p.id, p.name(), p.group, p.bestRole, p.overall, p.potential(w.pd), grades, k.scoutLines,
                                                                             k.potentialBand.second - k.potentialBand.first, k.readReason, round1(p.readability * 100)}));
            }
        j["classes"] = classes;
        j["classColumns"] = OJson::array({"id", "name", "group", "role", "overall", "potential", "roleGrades", "scoutLines", "potentialBandWidth", "readReason", "difficultyPct"});
        OJson shares = OJson::object(), shifts = OJson::object(), roleShifts = OJson::object();
        for (const auto& [g, s] : w.gen.classGroupShares) shares[g] = s;
        for (const auto& g : w.pd.groupOrder) {
            shifts[g] = w.pd.group(g).draftValueShift;
            OJson rs = OJson::object();
            for (const auto& r : w.pd.group(g).roles) rs[r] = w.pd.group(g).role_shift(r);
            roleShifts[g] = rs;
        }
        j["boardModel"] = {{"groupShares", shares}, {"shifts", shifts}, {"roleShifts", roleShifts}, {"scarcityPoints", w.draftData.scarcityPoints}};
        // MG24M class tiers: the coming classes now (truth, public, each team, miss chance) and every past draft day
        OJson tiers = OJson::object();
        for (int y = w.upcoming_draft_year(); y <= w.upcoming_draft_year() + 1; ++y) {
            OJson yj = OJson::object();
            for (const auto& [tier, level] : class_tier_truth(w, y)) {
                OJson teams = OJson::object();
                for (const auto& t : w.L.teams) teams[t.id] = class_tier_view(w, t.id, y, tier);
                yj[tier] = {{"truth", level}, {"public", class_tier_view(w, "", y, tier)}, {"teams", teams}};
            }
            OJson miss = OJson::object();
            for (const auto& t : w.L.teams) miss[t.id] = round1(class_tier_miss(w, t.id, y) * 100);
            tiers[std::to_string(y)] = {{"tiers", yj}, {"missPct", miss}};
        }
        j["classTiersNow"] = tiers;
        OJson hist = OJson::object();
        for (const auto& [y, h] : w.tierHistory) hist[std::to_string(y)] = OJson::parse(h.dump());
        j["classTiersAtDraft"] = hist;
        OJson adj = OJson::parse(w.draftData.classTiers.at("pickValueAdj").dump());
        j["tierModel"] = {{"levels", OJson::parse(w.draftData.classTiers.at("levels").dump())}, {"pickValueAdj", adj}, {"nextYearFactor", w.draftData.classTiers.value("nextYearFactor", 0.5)}};
        // FS5-FS7 (#36): one team's scouting page (its jobs, scouts, this week's report, the searches its staff
        // recommend, the three %s on every prospect with the next unlock) and every team's coverage of the class
        {
            const std::string me = w.L.teams.front().id;
            OJson sc = OJson::parse(scouting_json(w, me).dump());
            sc["team"] = me;
            OJson rows = OJson::array();
            const char* names[3] = {"football", "character", "medical"};
            for (const Player* p : current_class(w)) {
                OJson r = OJson::array({p->id, p->name(), p->group, consensus_rank(w, p->id)});
                for (int t = 0; t < 3; ++t) {
                    const double pct = known_pct(w, me, *p, t);
                    const auto nu = next_unlock(w, t, pct);
                    r.push_back(round1(pct));
                    r.push_back(nu.first < 0 ? OJson(w.fog.tracks.at("complete").value(names[t], "")) : OJson(std::to_string(nu.first) + " %: " + nu.second));
                }
                const Known* k = known_of(w, me, p->id);
                OJson notes = OJson::array();
                for (int i = 0; k && i < w.fog.note_count(); ++i)
                    if (k->found >> i & 1ULL) notes.push_back(note_spec(w.fog, w.pd, *p, i).text);
                r.push_back(notes);
                rows.push_back(r);
            }
            sc["prospects"] = rows;
            // Answers 5: the draft board's "will he declare" for underclassmen before the declare date
            sc["likelihood"] = OJson::parse(likelihood_json(w, me).dump());
            sc["prospectColumns"] = OJson::array({"id", "name", "group", "consensusRank", "football", "footballNext", "character", "characterNext", "medical", "medicalNext", "notes"});
            OJson cov = OJson::object();
            for (const auto& t : w.L.teams) {
                int deep = 0, fund = 0, light = 0, floor = 0, ch50 = 0, md50 = 0;
                for (const Player* p : current_class(w)) {
                    const double f = known_pct(w, t.id, *p, TrFootball);
                    (f >= 75 ? deep : f >= 50 ? fund : f >= 25 ? light : floor)++;
                    ch50 += known_pct(w, t.id, *p, TrCharacter) >= 50;
                    md50 += known_pct(w, t.id, *p, TrMedical) >= 50;
                }
                cov[t.id] = {{"deep", deep}, {"fundamental", fund}, {"light", light}, {"floor", floor}, {"character50", ch50}, {"medical50", md50},
                             {"interviews", w.teams.at(t.id).interviewsUsed}, {"visits", w.teams.at(t.id).visitsUsed}};
            }
            sc["coverage"] = cov;
            j["scouting"] = sc;
        }
        files["franchise-draft.json"] = j;
    }
    // ---- franchise-trades.json: every trade with each side's valuation, and the pro scouts' reports (MG22)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-trades", "Trades with what each side gave and got in pick-chart points as that team valued it; each team's head pro scout report now.");
        OJson ts = OJson::array();
        for (const auto& t : w.trades) {
            OJson pvs = OJson::array();
            for (const auto& [pid, a, b] : t.pickValues) pvs.push_back(OJson::array({pid, round1(a), round1(b)}));
            ts.push_back({{"kind", t.kind}, {"pickValues", pvs}, {"date", iso_date(t.day)}, {"from", t.from}, {"to", t.to}, {"fromPlayers", t.fromPlayers}, {"toPlayers", t.toPlayers},
                          {"fromPicks", t.fromPicks}, {"toPicks", t.toPicks}, {"fromGive", round1(t.fromGive)}, {"fromGet", round1(t.fromGet)},
                          {"toGive", round1(t.toGive)}, {"toGet", round1(t.toGet)}});
        }
        j["trades"] = ts;
        // #61 three-team deals: every leg, the reason and each team's own view when it was made
        OJson t3 = OJson::array();
        for (const auto& d : w.threeTeamDeals) {
            OJson legs = OJson::array();
            for (const auto& l : d.legs) legs.push_back({{"asset", l.asset}, {"pick", l.pick}, {"from", l.from}, {"to", l.to}});
            OJson views = OJson::array();
            for (std::size_t i = 0; i < d.teams.size(); ++i)
                views.push_back({{"team", d.teams[i]}, {"get", round1(i < d.get.size() ? d.get[i] : 0.0)}, {"give", round1(i < d.give.size() ? d.give[i] : 0.0)}});
            t3.push_back({{"date", iso_date(d.day)}, {"why", d.why}, {"teams", d.teams}, {"legs", legs}, {"views", views}});
        }
        j["threeTeamTrades"] = t3;
        OJson reports = OJson::object();
        for (const auto& t : w.L.teams) {
            OJson lines = OJson::array();
            for (const auto& l : pro_scout_report(w, t.id)) lines.push_back(OJson::array({l.kind, l.teamId, l.playerId, l.text, round1(l.estimate)}));
            reports[t.id] = lines;
        }
        j["scoutReports"] = reports;
        files["franchise-trades.json"] = j;
    }
    // ---- franchise-schemes.json: schemes, stock playbooks, scheme fit and weekly game plans (MG24)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-schemes", "Each team's schemes (offence from its offensive coordinator, defence and coverage from its defensive coordinator), the stock playbooks, every rostered player's scheme fit, and every game's plan with how well the opponent read it.");
        OJson schemes = OJson::array();
        for (const auto* list : {&w.schemes.offence, &w.schemes.defence, &w.schemes.coverage})
            for (const auto& s : *list) {
                OJson plays = OJson::array();
                for (const auto& p : s.playbook) plays.push_back(OJson::array({p.name, p.idea, p.kind, p.package, p.situations}));
                OJson pk = OJson::object();
                for (const auto& [k, v] : s.packages) pk[k] = v;
                OJson ro = OJson::object();
                for (const auto& [k, v] : s.roleOverrides) ro[k] = v;
                OJson td = OJson::object();
                for (const auto& [k, v] : s.tendencies) td[k] = v;
                schemes.push_back({{"id", s.id}, {"label", s.label}, {"side", s.side}, {"packages", pk}, {"roleOverrides", ro}, {"tendencies", td}, {"manRate", s.manRate}, {"playbook", plays}});
            }
        j["schemes"] = schemes;
        j["playColumns"] = OJson::array({"name", "concept", "kind", "package", "situations"});
        OJson teams = OJson::object();
        for (const auto& t : w.L.teams) {
            const TeamFile& tf = w.teams.at(t.id);
            OJson fit = OJson::array();
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                const double P = p->group == "ST" ? 0.0 : effective_scheme(w, p->schemes, team_scheme(w, t.id, p->group == "QB" || p->group == "RB" || p->group == "FB" || p->group == "WR" || p->group == "TE" || p->group == "OL"));
                fit.push_back(OJson::array({p->id, p->overall, round1(scheme_fit(w, t.id, *p)), round1(P), p->group == "ST" ? std::string() : scheme_word(w, P)}));
            }
            OJson plans = OJson::array();
            for (const auto& g : tf.plans)
                plans.push_back(OJson::array({g.season, g.week, g.opponent, round1(g.passRate * 100), round1(g.playAction * 100), round1(g.blitzRate * 100), round1(g.manRate * 100),
                                              round1(g.tilt * 100), round1(g.target), round1(g.readOfUs * 100), std::round(g.edge * 100) / 100.0, g.featured}));
            OJson snaps = OJson::object();
            for (const auto& [r, v] : tf.roleSnaps) snaps[r] = std::round(v * 100) / 100.0;
            // #3: team proficiency per side (display and AI), the staff's numbers in both schemes
            OJson staffK = OJson::array();
            for (const auto& s : w.st.staff)
                if (s.teamId == t.id && !s.schemes.empty())
                    staffK.push_back(OJson::array({s.id, s.name(), s.role, round1(effective_scheme(w, s.schemes, tf.offScheme)), round1(effective_scheme(w, s.schemes, tf.defFamily))}));
            const double ko = team_scheme_proficiency(w, t.id, true), kd = team_scheme_proficiency(w, t.id, false);
            teams[t.id] = {{"offence", tf.offScheme}, {"defence", tf.defScheme}, {"coverage", tf.coverage}, {"family", tf.defFamily}, {"roleSnaps", snaps},
                           {"knowledge", {{"offence", round1(ko)}, {"offenceWord", scheme_word(w, ko)}, {"defence", round1(kd)}, {"defenceWord", scheme_word(w, kd)}}},
                           {"staffKnowledge", staffK},
                           {"predictability", std::round(predictability(w, t.id) * 100) / 100.0}, {"fit", fit}, {"plans", plans}};
        }
        j["teams"] = teams;
        j["fitColumns"] = OJson::array({"id", "overall", "fit", "scheme", "schemeWord"});
        j["staffKnowledgeColumns"] = OJson::array({"id", "name", "role", "offence", "defence"});
        OJson fams = OJson::array();
        for (const auto& f : w.schemes.families) fams.push_back({{"id", f.id}, {"label", f.label}, {"front", f.front}, {"coverage", f.coverage}});
        j["families"] = fams;
        j["planColumns"] = OJson::array({"season", "week", "opponent", "passPct", "playActionPct", "blitzPct", "manPct", "tiltPct", "target", "readOfUsPct", "edge", "featured"});
        files["franchise-schemes.json"] = j;
    }
    // ---- franchise-practice.json: practice weeks (#22: blocks, rep plan, participation, extra work, grades), the
    // limits, rust / fatigue / wear words, individual training, the offseason programme (MG25, #22, #32)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-practice", "Each team's practice this season (camp and every week: three blocks a day, level and focus, the rep plan, participation, extra work, install, injuries, grades), the limits bar, and every rostered player's fatigue, wear and rust, practice group, weekly grade, individual training and offseason programme.");
        OJson levels = OJson::object(), focuses = OJson::object(), plans = OJson::object();
        for (auto it = w.practiceData.at("levels").begin(); it != w.practiceData.at("levels").end(); ++it) levels[it.key()] = it.value().value("label", it.key());
        for (auto it = w.practiceData.at("focuses").begin(); it != w.practiceData.at("focuses").end(); ++it) focuses[it.key()] = it.value().value("label", it.key());
        for (auto it = w.practiceData.at("repPlans").begin(); it != w.practiceData.at("repPlans").end(); ++it) plans[it.key()] = it.value().value("label", it.key());
        j["levels"] = levels;
        j["focuses"] = focuses;
        j["repPlans"] = plans;
        const auto& R = w.rules.practice;
        j["limits"] = {{"seasonFullPads", R.seasonFullPads}, {"earlyWeeks", R.earlyWeeks}, {"earlyWeeksFullPads", R.earlyWeeksFullPads}, {"fullPadsPerWeek", R.fullPadsPerWeek}, {"fullPadsPerDay", R.fullPadsPerDay},
                       {"doubleFullPadsWeeks", R.doubleFullPadsWeeks}, {"fieldMinutesPerDay", R.fieldMinutesPerDay}, {"extraWorkMinutes", R.extraWorkMinutes},
                       {"campPaddedPerDay", R.campPaddedPerDay}, {"byeDaysOff", R.byeDaysOff}};
        OJson teams = OJson::object();
        for (const auto& t : w.L.teams) {
            const TeamFile& tf = w.teams.at(t.id);
            OJson weeks = OJson::array();
            for (const auto& wk : tf.practiceLog) {
                OJson days = OJson::array();
                for (const auto& d : wk.days) {
                    OJson blocks = OJson::array();
                    for (const auto& b : d.blocks) blocks.push_back(b.focus.empty() ? b.level : b.level + ":" + b.focus);
                    days.push_back(blocks);
                }
                weeks.push_back({{"season", wk.season}, {"week", wk.week}, {"kind", wk.kind}, {"repPlan", wk.repPlan}, {"days", days}, {"install", wk.install},
                                 {"meanFatigue", wk.meanFatigue}, {"meanRust", wk.meanRust}, {"meanWear", wk.meanWear}, {"meanGrade", wk.meanGrade},
                                 {"injuries", wk.injuries}, {"fullPads", wk.fullPads}, {"maxFieldMinutes", wk.maxFieldMinutes},
                                 {"full", wk.full}, {"limited", wk.limited}, {"dnp", wk.dnp}, {"rested", wk.rested}, {"extraDays", wk.extraDays}, {"extraStayed", wk.extraStayed}});
            }
            OJson players = OJson::array();
            static const char* groups[] = {"first", "second", "scout"};
            auto add = [&](const Player* p) {
                const PlayerFile& f = w.files.at(p->id);
                players.push_back(OJson::array({p->id, fatigue_word(w, f.fatigue), round1(f.fatigue * 100), wear_word(w, f.wear), round1(f.wear * 100), rust_word(w, f.rust),
                                                round1(f.rust * 100), groups[practice_group(w, t.id, p->id)], f.lastGrade < 0 ? OJson() : OJson(f.lastGrade),
                                                f.partFull, f.partLimited, f.partDnp, f.trainFocus, f.retrainRole, f.extraDays, f.extraStayed,
                                                round1(extra_work_benefit(w, *p) * 100), f.offseasonFocus, round1(f.offseasonAdherence * 100), round1(f.offseasonGain),
                                                round1(practice_quality(w, p->id) * 100), round1(individual_quality(w, t.id, *p) * 100), f.outOfShape, round1(f.seasonPeakWear * 100),
                                                f.shownGrade < 0 ? OJson() : OJson(f.shownGrade)}));
            };
            for (const Player* p : w.on_team(t.id, Status::Roster)) add(p);
            for (const Player* p : w.on_team(t.id, Status::PracticeSquad)) add(p);
            // #28 practice reports: the duty holders (or who covers), the latest week's notes, the latest evaluations
            OJson duty = OJson::object();
            for (const char* side : {"offence", "defence"}) {
                const ReportReader rd = report_reader(w, t.id, side == std::string("offence") ? "QB" : "LB");
                OJson holders = OJson::array();
                for (const Staff* s : duty_holders(w, t.id, std::string("reports_") + side))
                    holders.push_back({{"id", s->id}, {"name", s->name()}, {"role", s->role}, {"load", round1(coach_load(w, *s))}, {"capacity", round1(coach_capacity(w, *s))},
                                       {"effectivenessPct", round1(coach_effectiveness(w, *s) * 100)}});
                std::string coverName;
                for (const auto& s : w.st.staff)
                    if (s.id == rd.who) coverName = s.name() + " (" + s.role + ")";
                duty[side] = {{"holders", holders}, {"covering", rd.covering}, {"reader", coverName}, {"judging", round1(rd.judging())}, {"evaluator", rd.evaluator}};
            }
            OJson notes = OJson::array();
            int lastWeek = -1, lastSeason = 0;
            for (const auto& n : tf.practiceNotes)
                if (n.season > lastSeason || (n.season == lastSeason && n.week >= lastWeek)) { lastSeason = n.season; lastWeek = n.week; }
            for (const auto& n : tf.practiceNotes)
                if (n.season == lastSeason && n.week == lastWeek)
                    notes.push_back({{"player", n.playerId}, {"grade", n.shownGrade}, {"meter", n.meter}, {"participation", n.participation}, {"note", n.note},
                                     {"news", n.news}, {"notable", n.notable}});
            OJson evals = OJson::object();
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                const PlayerFile& f = w.files.at(p->id);
                if (f.evaluations.empty()) continue;
                const PracticeEvaluation& e = f.evaluations.back();
                evals[p->id] = {{"kind", e.kind}, {"date", iso_date(e.day)}, {"verdict", e.verdict}, {"letters", e.letters}, {"strengths", e.strengths},
                                {"weaknesses", e.weaknesses}, {"roleFit", e.roleFit}, {"outlook", e.outlook}, {"comparison", e.comparison}};
            }
            // #19 joint practices this camp
            OJson joint = OJson::array();
            for (const auto& b : tf.joint) {
                OJson days = OJson::array();
                for (int d : b.days) days.push_back(d + 1);
                joint.push_back({{"partner", b.partner}, {"host", b.host}, {"campDays", days}, {"scuffles", b.scuffles}, {"brawls", b.brawls},
                                 {"injuries", b.injuries}, {"scouted", b.scouted}});
            }
            teams[t.id] = {{"reports", {{"duty", duty}, {"week", lastWeek}, {"notes", notes}, {"evaluations", evals}}}, {"joint", joint},
                           {"fullPadsUsed", tf.fullPadsUsed}, {"fullPadsEarly", tf.fullPadsEarly}, {"doubleWeeksUsed", tf.doubleWeeksUsed}, {"campProgramme", tf.campProgramme},
                           {"outOfShapeCamp", tf.outOfShapeCamp}, {"limitsLine", practice_limits_line(w, t.id)},
                           {"installEdge", round1(install_edge(w, t.id))}, {"rustPenalty", round1(rust_penalty(w, t.id))}, {"weeks", weeks}, {"players", players},
                           {"development", development_rows(w, t.id)}, {"staffChart", OJson::parse(staff_chart_json(w, t.id).dump())}};
        }
        j["teams"] = teams;
        // progression.md section 10: label, sources of growth and decline by sign only (#30), hindsight words after year 4
        j["developmentColumns"] = OJson::array({"id", "label", "sources", "hindsight", "owedPoints"});
        j["playerColumns"] = OJson::array({"id", "fatigue", "fatiguePct", "wear", "wearPct", "rust", "rustPct", "group", "grade", "daysFull", "daysLimited", "daysDnp",
                                           "trainFocus", "retrainRole", "extraDays", "extraStayed", "extraBenefitPct", "offseasonFocus", "adherencePct", "offseasonGain",
                                           "practiceQualityPct", "trainingQualityPct", "outOfShape", "peakWearPct", "shownGrade"});
        j["jointLimits"] = {{"partnersMax", R.jointPartnersMax}, {"daysPerPartner", R.jointDaysPerPartner}, {"hostMax", R.jointHostMax}, {"maxTravelTier", R.jointMaxTravelTier}};
        files["franchise-practice.json"] = j;
    }
    // ---- franchise-health.json: injuries (truth vs what's reported), wear, seasonal bands, coaches, facilities (MG26)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-health", "Each team's Wednesday injury reports (the truth and what it listed), current injuries with the recovery range the team sees, wear and seasonal fog bands for its players, its coaches' special traits and its facilities.");
        OJson traits = OJson::array();
        for (const auto& t : w.traitData.at("traits")) traits.push_back({{"id", t.at("id")}, {"label", t.at("label")}});
        j["traitDefs"] = traits;
        OJson ftypes = OJson::object();
        // #78: the sub-facilities (each with its group, label and job)
        for (auto it = w.facilityData.at("subs").begin(); it != w.facilityData.at("subs").end(); ++it)
            ftypes[it.key()] = {{"group", it.value().at("group")}, {"label", it.value().at("label")}, {"effect", it.value().value("job", std::string())}};
        j["facilityTypes"] = ftypes;
        OJson teams = OJson::object();
        for (const auto& t : w.L.teams) {
            const TeamFile& tf = w.teams.at(t.id);
            OJson reps = OJson::array();
            for (const auto& r : tf.injuryReports) {
                OJson lines = OJson::array();
                for (const auto& l : r.lines)
                    lines.push_back(OJson::array({l.playerId, l.bodyPart, l.designation, l.days[0], l.days[1], l.days[2], l.practice[0], l.practice[1], l.practice[2], l.type, l.tier, l.call, l.nagging,
                                                  l.note, l.timeline, l.played}));
                reps.push_back({{"season", r.season}, {"week", r.week}, {"lines", lines}});
            }
            OJson players = OJson::array();
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                const PlayerFile& f = w.files.at(p->id);
                const auto band = season_band(w, t.id, *p);
                const std::string typeLabel = f.injuryType.empty() ? "" : w.healthData.at("injuryTypes").at(f.injuryType).value("label", f.injuryType);
                players.push_back(OJson::array({p->id, f.injuryGames, f.injuryPart, f.injurySeverity, f.injuryLo, f.injuryHi, f.playingThrough, round1(f.wear * 100),
                                                round1(band.first), round1(band.second), p->overall, p->prevOverall, typeLabel, f.injuryTier, f.hurtLimited, f.hurtWish, f.injuryNagging,
                                                f.injuryNagging && f.injuryNagExt > 0 ? w.healthData.at("nagging").value("doctorNote", std::string()) : std::string()}));
            }
            OJson coaches = OJson::array();
            for (const auto& s : w.st.staff) {
                if (s.teamId != t.id || s.tendencies.empty()) continue;
                bool coachRole = s.role == "General manager";
                for (const auto& r : w.traitData.at("coachRoles")) coachRole = coachRole || r.get<std::string>() == s.role;
                if (!coachRole) continue;
                OJson tends = OJson::array(); // #95: the six a coach's job reads
                for (const auto& k : w.dir.cached("players/tendencies.json").at("coaches").at("read")) {
                    const std::string key = k.get<std::string>();
                    const int v = coach_tendency(w, &s, key);
                    const auto [lo, hi] = coach_tendency_ends(w, key, s.role);
                    tends.push_back({{"key", key}, {"label", w.pd.tendencies[static_cast<std::size_t>(w.pd.tendency(key))].label}, {"value", v},
                                     {"word", coach_tendency_word(w, key, v)}, {"low", lo}, {"high", hi}});
                }
                // #13: reputation, pay and deal, morale (its biggest reasons), career lines, group sliders
                OJson why = OJson::array();
                for (const auto& [cause, v] : staff_morale_why(w, s))
                    if (why.size() < 4) why.push_back({{"cause", cause}, {"sign", v >= 2 ? "++" : v > 0 ? "+" : v <= -2 ? "--" : "-"}});
                OJson career = OJson::array();
                for (const auto& j : s.career)
                    career.push_back({{"from", j.from}, {"to", j.to}, {"team", j.team}, {"place", j.place}, {"role", j.role}, {"note", j.note}});
                OJson groups = OJson::object();
                for (const auto& [g, v] : s.groups) groups[g] = round1(v);
                coaches.push_back({{"id", s.id}, {"name", s.name()}, {"role", s.role}, {"age", s.age}, {"traits", s.traits}, {"tendencies", tends},
                                   {"reputation", reputation_word(w, s.reputation)}, {"salaryM", round1(static_cast<double>(s.salary) / 1e5) / 10.0},
                                   {"contractEnd", s.contractEnd}, {"morale", staff_morale_word(w, s)}, {"moraleWhy", why}, {"career", career},
                                   {"groups", groups}, {"formerPlayer", s.seasonsPlayed > 0}, {"leaving", s.leaving}});
            }
            const OJson fac = OJson::parse(facilities_view(w, t.id).dump()); // #78: words, arrows, ranks, projects, upkeep
            teams[t.id] = {{"reports", reps}, {"players", players}, {"coaches", coaches}, {"facilities", fac}};
        }
        j["teams"] = teams;
        // #94: the doctor's Injuries section, one line per hurt player (published for every team)
        j["reportColumns"] = OJson::array({"id", "bodyPart", "designation", "wed", "thu", "fri", "practiceWed", "practiceThu", "practiceFri", "injuryType", "tier", "call", "nagging", "note",
                                            "timeline", "playedSunday"});
        j["playerColumns"] = OJson::array({"id", "gamesOut", "bodyPart", "severity", "rangeLo", "rangeHi", "playingThrough", "wearPct", "bandCentre", "bandHalfWidth", "overall", "prevOverall", "injuryType", "tier", "hurtLimited", "hurtWish", "nagging", "doctorNote"});
        j["hurtPolicy"] = OJson::object();
        for (const auto& t : w.L.teams) j["hurtPolicy"][t.id] = w.teams.at(t.id).hurtPolicy;
        // #82 Part B: the Injuries and medical screen's four tabs, for the sample team
        if (!w.L.teams.empty()) {
            const std::string me = w.L.teams.front().id;
            const Json& IL = w.dir.cached("health/injured_list.json");
            auto typeLabel = [&](const PlayerFile& f) { return f.injuryType.empty() ? std::string() : w.healthData.at("injuryTypes").at(f.injuryType).value("label", f.injuryType); };
            std::map<std::string, const InjuryReportLine*> myReport;
            const auto& reps = w.teams.at(me).injuryReports;
            if (!reps.empty())
                for (const auto& l : reps.back().lines) myReport[l.playerId] = &l;
            OJson inj;
            // Day to day: hurt players on the active roster (the screen's check box adds the Reserve rows below)
            OJson dtd = OJson::array();
            for (const Player* p : w.on_team(me, Status::Roster)) {
                const PlayerFile& f = w.files.at(p->id);
                if (f.injuryGames <= 0) continue;
                const IrAdvice a = ir_advice(w, me, p->id);
                const auto r = myReport.find(p->id);
                dtd.push_back({{"playerId", p->id}, {"injury", typeLabel(f)}, {"bodyPart", f.injuryPart}, {"tier", f.injuryTier}, {"nagging", f.injuryNagging},
                               {"doctorNote", f.injuryNagging && f.injuryNagExt > 0 ? w.healthData.at("nagging").value("doctorNote", std::string()) : std::string()},
                               {"status", r != myReport.end() ? r->second->designation : std::string()},
                               {"practice", r != myReport.end() ? OJson::array({r->second->practice[0], r->second->practice[1], r->second->practice[2]}) : OJson::array()},
                               {"expected", OJson::array({round1(a.lo), round1(a.hi)})}, {"suggest", a.suggest}, {"canGoOnIr", a.canGoOnIr}, {"cost", a.cost}});
            }
            inj["dayToDay"] = dtd;
            // Reserve lists: counters, then one row a player by earliest return
            OJson counts = OJson::object();
            std::vector<const Player*> res = w.on_team(me, Status::Reserve);
            std::stable_sort(res.begin(), res.end(), [&](const Player* a, const Player* b) { return w.files.at(a->id).irEarliestReturnDay < w.files.at(b->id).irEarliestReturnDay; });
            OJson rows = OJson::array();
            for (const Player* p : res) {
                const PlayerFile& f = w.files.at(p->id);
                const std::string list = to_string(f.reserve);
                counts[list] = counts.value(list, 0) + 1;
                const WindowState ws = window_state(w, p->id);
                const bool seasonOver = f.reserve == Reserve::IR && (f.irSeasonOver || !f.irDesignatedForReturn);
                const bool nextWeek = !seasonOver && f.irEarliestReturnDay <= w.today + 7 && f.injuryLo <= 1;
                rows.push_back({{"playerId", p->id}, {"list", list}, {"since", f.irPlacedDay >= 0 ? iso_date(f.irPlacedDay) : std::string()},
                                {"firstEligible", f.irEarliestReturnDay >= 0 ? iso_date(f.irEarliestReturnDay) : std::string()},
                                {"designation", ws.open ? "practice window: day " + std::to_string(ws.day) + " of " + std::to_string(ws.length) : seasonOver ? "out for the season" : "not designated"},
                                {"readyOdds", ws.readyWord}, {"injury", typeLabel(f)}, {"expected", OJson::array({round1(f.injuryLo), round1(f.injuryHi)})},
                                {"availableNextWeek", nextWeek}});
            }
            inj["reserve"] = {{"returnsLeft", returns_left(w, me)}, {"returnsTotal", w.rules.roster.injuredReserveReturns}, {"lists", counts}, {"rows", rows},
                              {"warning", designation_warning(w, me)}};
            // At risk: healthy players with high wear, fatigue or proneness, and the doctor's suggestion
            OJson risk = OJson::array();
            const Json& AR = IL.at("atRisk");
            const int prIdx = w.pd.hidden_index("injury_proneness");
            for (const Player* p : w.on_team(me, Status::Roster)) {
                const PlayerFile& f = w.files.at(p->id);
                if (f.injuryGames > 0) continue;
                std::vector<std::string> flags;
                std::string suggest;
                if (f.fatigue >= AR.value("fatigue", 0.6)) { flags.push_back("fatigue " + fatigue_word(w, f.fatigue)); suggest = "a rest day"; }
                if (f.wear >= AR.value("wear", 0.6)) { flags.push_back("wear " + wear_word(w, f.wear)); if (suggest.empty()) suggest = "a lighter load"; }
                if (p->hidden[static_cast<std::size_t>(prIdx)] >= AR.value("proneness", 15)) { flags.push_back("injury prone"); if (suggest.empty()) suggest = "watch his load"; }
                if (!flags.empty()) risk.push_back({{"playerId", p->id}, {"flags", flags}, {"suggest", suggest}});
            }
            inj["atRisk"] = risk;
            // League: every other team's published lines (#94: honest; name, body part, participation, designation, the
            // timeline word). Your doctor's range and odds stay yours (dayToDay above).
            auto published = [&](const std::string& team) {
                const auto& last = w.teams.at(team).injuryReports.back();
                OJson ls = OJson::array();
                for (const auto& l : last.lines)
                    ls.push_back({{"playerId", l.playerId}, {"bodyPart", l.bodyPart}, {"practice", OJson::array({l.practice[0], l.practice[1], l.practice[2]})},
                                  {"designation", l.designation}, {"timeline", l.timeline}});
                return OJson{{"team", team}, {"week", last.week}, {"lines", ls}};
            };
            OJson league = OJson::array();
            for (const auto& t : w.L.teams)
                if (t.id != me && !w.teams.at(t.id).injuryReports.empty()) league.push_back(published(t.id));
            inj["league"] = league;
            // the practice report's toggle: this week's opponent's lines beside yours (the same public lines)
            {
                const int wk = w.current_week();
                std::string opp;
                for (const auto& g : w.season.schedule.games)
                    if (g.week == wk && (g.home == me || g.away == me)) opp = g.home == me ? g.away : g.home;
                inj["opponentThisWeek"] = !opp.empty() && !w.teams.at(opp).injuryReports.empty() ? published(opp) : OJson();
            }
            j["injuries"] = inj;
        }
        files["franchise-health.json"] = j;
    }
    // ---- franchise-locker.json: mood and morale (MG27; the locker room joins in MG28)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-locker", "Every rostered player's mood: his morale level (the truth), what his coaches estimate, and his live reasons (sign, the coaches' estimate of the size, the true size, date, cause).");
        OJson levels = OJson::array();
        for (const auto& l : w.moodData.at("levels")) levels.push_back({{"id", l.at("id")}, {"label", l.at("label")}, {"min", l.at("min")}, {"rating", l.at("rating")}});
        j["levels"] = levels;
        OJson rl = OJson::object();
        for (auto it = w.moodData.at("reasons").begin(); it != w.moodData.at("reasons").end(); ++it) rl[it.key()] = it.value().value("label", it.key());
        j["reasonLabels"] = rl;
        auto level_of = [&](double score) {
            for (const auto& l : w.moodData.at("levels"))
                if (score >= l.at("min").get<double>()) return l.at("id").get<std::string>();
            return std::string("checked_out");
        };
        OJson teams = OJson::object();
        for (const auto& t : w.L.teams) {
            OJson players = OJson::array();
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                const PlayerFile& f = w.files.at(p->id);
                OJson reasons = OJson::array();
                double est = 0;
                for (const auto& r : f.mood) {
                    const double now = reason_now(w, r);
                    if (now == 0.0) continue;
                    const double e = coach_estimate(w, t.id, *p, r);
                    est += e;
                    reasons.push_back(OJson::array({r.kind, now > 0 ? "+" : "-", round1(e), round1(now), iso_date(r.day), r.cause}));
                }
                const double score = mood_score(w, p->id);
                players.push_back(OJson::array({p->id, level_of(score), round1(score), level_of(est), round1(morale_rating_delta(w, *p)), round1(loaf_chance(w, *p) * 100), reasons}));
            }
            // the locker room (MG28)
            const LockerRoom& R = w.teams.at(t.id).locker;
            OJson tiers = OJson::object(), groups = OJson::array(), loners = OJson::array();
            for (const auto& [id, tr] : R.tier) tiers[id] = tr;
            for (std::size_t g = 0; g < R.groupSeeds.size(); ++g) {
                OJson members = OJson::array();
                for (const auto& [id, gi] : R.group)
                    if (gi == static_cast<int>(g)) members.push_back(id);
                groups.push_back({{"leader", R.groupSeeds[g]}, {"members", members}});
            }
            for (const auto& [id, gi] : R.group)
                if (gi < 0) loners.push_back(id);
            OJson requests = OJson::array();
            for (const Player* p : w.on_team(t.id, Status::Roster))
                if (w.files.at(p->id).tradeRequested) requests.push_back(p->id);
            // #87: the chemistry ladder (team, sides, groups: word, arrow, reasons), buy-in with its two lines, the voices
            // ladder with what put each there, the Room with its trend. Words only.
            auto arrow = [](double now, double before) { return before < 0 ? std::string("steady") : now > before + 0.02 ? std::string("up") : now < before - 0.02 ? std::string("down") : std::string("steady"); };
            OJson chem = OJson::object(), sides = OJson::object(), gl = OJson::array();
            const auto cg = chemistry_groups(w, t.id);
            std::map<std::string, std::pair<double, int>> sideSum;
            for (const auto& g : cg) {
                gl.push_back({{"id", g.id}, {"label", g.label}, {"side", g.side}, {"word", chemistry_word(w, g.share, g.fresh)}, {"trend", arrow(g.share, g.before)}, {"reasons", g.reasons}});
                sideSum[g.side].first += g.share;
                sideSum[g.side].second += 1;
            }
            double teamShare = 0;
            for (const auto& [sd, v] : sideSum) {
                const double sh = v.second ? v.first / v.second : 0.0;
                sides[sd] = chemistry_word(w, sh);
                teamShare += sh * (sd == "special" ? 0.1 : 0.45);
            }
            chem["team"] = chemistry_word(w, teamShare);
            chem["sides"] = sides;
            chem["groups"] = gl;
            double coachLine = 0, youLine = 0;
            const double bi = team_buy_in(w, t.id, &coachLine, &youLine);
            OJson buy = {{"word", tie_word(w, bi)}, {"withCoach", tie_word(w, coachLine)}, {"withYou", tie_word(w, youLine)}};
            OJson voices = OJson::array();
            for (const auto& [id, tr] : R.tier)
                if (tr == "leader" || tr == "voice")
                    if (const Player* vp = w.player(id)) {
                        const double b = player_buy_in_score(w, *vp);
                        voices.push_back({{"playerId", id}, {"tier", tier_label(tr)}, {"pulling", mood_score(w, id) >= 0 && b >= -15 ? "up" : "down"},
                                          {"why", mood_score(w, id) < 0 ? "pulling the room's mood down" : b < -15 ? "turning the room against the coach" : ""}});
                    }
            OJson roomHist = OJson::array();
            for (const auto& h : R.roomHist) roomHist.push_back(h);
            OJson tierLabels = OJson::object();
            for (const auto& [id, tr] : R.tier) tierLabels[id] = tier_label(tr);
            OJson room = {{"tiers", tierLabels}, {"groups", groups}, {"loners", loners}, {"captains", R.captains}, {"chemistry", chem},
                          {"buyIn", buy}, {"atmosphere", R.atmosphere}, {"roomTrend", roomHist}, {"voices", voices},
                          {"bonded", R.bonded}, {"tradeRequests", requests}};
            teams[t.id] = {{"players", players}, {"moraleStrength", round1(morale_strength(w, t.id))}, {"room", room}};
        }
        j["teams"] = teams;
        j["playerColumns"] = OJson::array({"id", "level", "score", "coachLevel", "ratingDelta", "loafPct", "reasons"});
        j["reasonColumns"] = OJson::array({"kind", "sign", "coachEstimate", "trueSize", "date", "cause"});
        // #5 relationships (player page: Relationships and With us; Team -> Locker room's ties; negotiation lines), for
        // the sample team (yours when there is one): words only, your staff's read for ties between players
        {
            const std::string me = w.userTeam.empty() ? w.L.teams.front().id : w.userTeam;
            const std::string dm = decision_maker(w, me);
            OJson rel = OJson::object();
            OJson players = OJson::array();
            OJson pairs = OJson::array();
            std::map<std::string, bool> starter;
            for (const auto& [pk, slots] : w.teams.at(me).depth.chart)
                if (pk == "base_off" || pk == "base_def")
                    for (const auto& [sl, list] : slots)
                        if (!list.empty()) starter[list.front()] = true;
            for (const Player* p : w.on_team(me, Status::Roster)) {
                OJson ties = OJson::array();
                for (const auto& n : notable_ties(w, p->id)) {
                    const Player* o = w.player(n.other);
                    const bool mate = o && o->teamId == me;
                    const std::string word = mate ? staff_tie_word(w, me, p->id, n.other) : n.word;
                    ties.push_back({{"other", n.other}, {"word", word}, {"reasons", n.reasons}});
                    if (mate && p->id < n.other)
                        pairs.push_back({{"a", p->id}, {"b", n.other}, {"word", word}, {"bad", n.score < 0}, {"starters", starter.count(p->id) && starter.count(n.other)}});
                }
                OJson withUs = OJson::array();
                for (const std::string& who : {dm, person_team(me)}) {
                    const auto it = w.ties.find(p->id + "|" + who);
                    if (it == w.ties.end()) continue;
                    for (const auto& r : it->second.lasting) withUs.push_back(r.cause);
                    break;
                }
                players.push_back({{"playerId", p->id}, {"ties", ties}, {"withUs", {{"word", tie_word(w, tie_score(w, p->id, dm))}, {"reasons", withUs}}}});
            }
            rel["team"] = me;
            rel["players"] = players;
            rel["pairs"] = pairs; // filters: "bad" (Bad ties only), "starters" (Starters only)
            // negotiation lines for the free agents your staff list first (what matters to him)
            OJson lines = OJson::object();
            int shown = 0;
            for (const auto& p : w.st.players) {
                if (p.status != Status::FreeAgent || shown >= 60) continue;
                OJson ls = OJson::array();
                for (const auto& n : notable_ties(w, p.id)) {
                    const Player* o = w.player(n.other);
                    if (!o || o->teamId != me) continue;
                    if (n.score <= -50) ls.push_back("Doesn't get on with " + o->name());
                    else if (n.score >= 15) ls.push_back("Wants to play with " + o->name());
                }
                if (const auto it = w.ties.find(p.id + "|" + dm); it != w.ties.end())
                    for (const auto& r : it->second.lasting)
                        if (r.size < 0) ls.push_back("Remembers: " + r.cause);
                if (!ls.empty()) { lines[p.id] = ls; ++shown; }
            }
            rel["negotiationLines"] = lines;
            OJson fights = OJson::array();
            for (const auto& t : w.log)
                if ((t.kind == "practice_fight" || t.kind == "fight_leak") && t.teamId == me && t.day >= w.year.start) fights.push_back(OJson::array({iso_date(t.day), t.kind, t.detail}));
            rel["fights"] = fights;
            j["relationships"] = rel;
            // #41 "How you're seen" (the Relationships screen's first tab): five words, arrows and Why? lines
            {
                OJson seen = OJson::object();
                const TeamFile& tfm = w.teams.at(me);
                for (const char* g : {"owner", "fans", "players", "staff", "media"}) {
                    OJson why = OJson::array();
                    for (const auto& [c, v] : approval_why(w, me, g)) why.push_back({{"reason", c}, {"sign", v >= 0 ? "+" : "-"}});
                    const double v = tfm.approval.count(g) ? tfm.approval.at(g) : 50.0;
                    seen[g] = {{"word", approval_label(w, v)}, {"trend", approval_trend(w, me, g)}, {"why", why},
                               {"tab", std::string(g) == "players" ? "Locker room" : std::string(g) == "staff" ? "Staff" : ""}};
                }
                j["howYoureSeen"] = seen;
                // the Staff tab: each staff member's tie with you as a word, with its reasons
                OJson staffTab = OJson::array();
                for (const auto& st : w.st.staff) {
                    if (st.teamId != me || st.role == "General manager") continue;
                    OJson rs = OJson::array();
                    if (const auto it = w.ties.find(st.id + "|" + dm); it != w.ties.end())
                        for (const auto& r : it->second.lasting) rs.push_back(r.cause);
                    staffTab.push_back({{"staffId", st.id}, {"role", st.role}, {"word", tie_word(w, tie_score(w, st.id, dm))}, {"reasons", rs}});
                }
                j["staffTies"] = staffTab;
                j["relationshipsScreen"] = OJson::array({"How you're seen: howYoureSeen", "Locker room: relationships.pairs", "Staff: staffTies", "Agents: franchise-agents.json"});
            }
            // #88: open talks (the to-do: the situation, the staff's recommendation and each option's line and
            // likelihood word), the talk log and the meetings, for the sample team
            OJson openTalks = OJson::array(), talkLog = OJson::array(), meet = OJson::array();
            for (const auto& t : w.oneOnOnes) {
                if (t.team != me) continue;
                if (t.open) {
                    OJson opts = OJson::array();
                    for (const auto& o : talk_options(w, me, t.playerId, t.situation)) opts.push_back({{"approach", o.approach}, {"label", o.label}, {"line", o.line}, {"likelihood", o.likelihood}});
                    openTalks.push_back({{"playerId", t.playerId}, {"situation", t.situation}, {"offered", iso_date(t.day)}, {"options", opts}});
                } else
                    talkLog.push_back(OJson::array({iso_date(t.day), t.playerId, t.situation, t.approach, t.speaker, t.outcome}));
            }
            for (const auto& m : w.meetings)
                if (m.team == me) meet.push_back(OJson::array({iso_date(m.day), m.tone, m.why, m.stance, m.well, m.badly}));
            // #6 the Pressure view (the coaches' read as words) and the Causes strip
            {
                OJson pres = OJson::object(), cs = OJson::array();
                for (const Player* p : w.on_team(me, Status::Roster)) pres[p->id] = pressure_word(w, me, *p);
                for (const auto& [k, c] : w.teams.at(me).locker.causes) {
                    const char* stage = c.ultimatumDay >= 0 ? "Ready to act" : c.clout >= 0.25 ? "Growing" : "Talk in the room";
                    cs.push_back({{"kind", c.kind}, {"subject", c.subject}, {"stage", stage}, {"answer", c.answer}, {"members", c.joiners}});
                }
                j["pressure"] = pres;
                j["causes"] = cs;
            }
            // #8 the Mentoring view
            {
                OJson men = OJson::array();
                const LockerRoom& LR = w.teams.at(me).locker;
                for (const auto& [mentee, mentor] : LR.mentorOf) {
                    const Player* e = w.player(mentee);
                    const Player* m = w.player(mentor);
                    if (!e || !m) continue;
                    const double v = mentor_effectiveness(w, me, *m, *e) * mentor_dilution(w, me, mentor);
                    const auto fl = LR.flagWeeks.find(mentee);
                    men.push_back({{"room", mentoring_room(w, *e)}, {"mentor", mentor}, {"mentee", mentee}, {"fit", mentor_fit_word(w, v)},
                                   {"since", LR.mentorSince.count(mentee) ? iso_date(LR.mentorSince.at(mentee)) : std::string("")},
                                   {"rubbingOff", fl != LR.flagWeeks.end() && fl->second > 0 ? "watch: " + m->name() + "'s habits" : std::string("")},
                                   {"growth", mentoring_room(w, *m) == mentoring_room(w, *e) ? "mental growth +" : "personality only"}});
                }
                j["mentoring"] = men;
            }
            j["talks"] = {{"open", openTalks}, {"log", talkLog}, {"logColumns", OJson::array({"date", "playerId", "situation", "approach", "speaker", "outcome"})},
                          {"meetings", meet}, {"meetingColumns", OJson::array({"date", "tone", "why", "leaders", "tookItWell", "tookItBadly"})},
                          {"leadersStance", leaders_stance(w, me)}};
        }
        files["franchise-locker.json"] = j;
    }
    // ---- franchise-club.json: approval, identity, rivalries, discipline, meetings (MG29)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-club", "Each team's approval by group (a label and a trend, the value kept for the viewer), its earned identity, its camp-opening tone, its discipline (team fines, league incidents, rulings, flagrant fines) and its exit interviews; the league's rivalries.");
        OJson idl = OJson::array();
        for (const auto& e : w.cultureData.at("identity").at("list")) idl.push_back({{"id", e.at("id")}, {"label", e.at("label")}});
        j["identityDefs"] = idl;
        OJson teams = OJson::object();
        for (const auto& t : w.L.teams) {
            const TeamFile& tf = w.teams.at(t.id);
            OJson appr = OJson::object();
            for (const auto& [g, v] : tf.approval) appr[g] = {{"label", approval_label(w, v)}, {"trend", approval_trend(w, t.id, g)}, {"value", round1(v)}};
            OJson ident = OJson::object();
            for (const auto& [k, v] : tf.identity) ident[k] = round1(v);
            const auto [label, strength] = team_identity(w, t.id);
            OJson disc = OJson::array(), exits = OJson::array();
            for (const auto& x : w.log) {
                if (x.teamId != t.id) continue;
                if (x.kind == "conduct_fine" || x.kind == "league_incident" || x.kind == "league_ruling" || x.kind == "flagrant_fine")
                    disc.push_back(OJson::array({iso_date(x.day), x.kind, x.playerId, x.detail}));
                else if (x.kind == "exit_interview") exits.push_back(OJson::array({iso_date(x.day), x.playerId, x.detail}));
            }
            if (disc.size() > 60) disc.erase(disc.begin(), disc.begin() + static_cast<long>(disc.size() - 60));
            if (exits.size() > 40) exits.erase(exits.begin(), exits.begin() + static_cast<long>(exits.size() - 40));
            teams[t.id] = {{"approval", appr}, {"identity", ident}, {"identityLabel", label}, {"identityStrength", strength}, {"campTone", tf.campTone}, {"campTheme", tf.campThemeSeason == w.year.season ? tf.campTheme : std::string()},
                           {"incidentsThisSeason", tf.incidentsThisSeason}, {"discipline", disc}, {"exitInterviews", exits}};
        }
        j["teams"] = teams;
        OJson riv = OJson::array();
        for (const auto& [k, v] : w.rivalries)
            if (v >= 1.0) riv.push_back(OJson::array({k.substr(0, k.find('|')), k.substr(k.find('|') + 1), round1(v)}));
        j["rivalries"] = riv;
        files["franchise-club.json"] = j;
    }
    // ---- franchise-story.json: the storyteller's events (with causes), decision cards, press conferences, news, recaps (MG30)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-story", "The storyteller's events with their causes and decision cards, press conferences, the news feed (last 400 items), weekly recaps (this season) and the core cast.");
        OJson ev = OJson::array();
        for (const auto& e : w.stories) ev.push_back(OJson::array({iso_date(e.day), e.team, e.kind, e.major, e.cause, e.people, e.card, e.choice}));
        j["events"] = ev;
        j["eventColumns"] = OJson::array({"date", "team", "kind", "major", "cause", "people", "card", "choice"});
        OJson labels = OJson::object();
        for (auto it = w.storyData.at("events").begin(); it != w.storyData.at("events").end(); ++it) labels[it.key()] = it.value().value("label", it.key());
        j["eventLabels"] = labels;
        OJson pc = OJson::array();
        for (const auto& p : w.pressers) pc.push_back({{"date", iso_date(p.day)}, {"team", p.team}, {"moment", p.moment}, {"tone", p.tone}, {"player", p.playerId}, {"opponent", p.opponent}, {"questions", p.questions}});
        j["pressConferences"] = pc;
        OJson news = OJson::array();
        const std::size_t from = w.news.size() > 400 ? w.news.size() - 400 : 0;
        for (std::size_t i = from; i < w.news.size(); ++i) news.push_back(OJson::array({iso_date(w.news[i].day), w.news[i].team, w.news[i].kind, w.news[i].playerId, w.news[i].headline, w.news[i].tier, w.news[i].why}));
        j["news"] = news;
        j["newsColumns"] = OJson::array({"date", "team", "kind", "playerId", "headline", "tier", "why"});
        // AV8 (#10 sections 6-7): rumours (last 200) and this season's power rankings
        OJson rum = OJson::array();
        const std::size_t rf = w.rumours.size() > 200 ? w.rumours.size() - 200 : 0;
        for (std::size_t i = rf; i < w.rumours.size(); ++i) {
            const Rumour& r = w.rumours[i];
            rum.push_back(OJson::array({iso_date(r.day), r.team, r.otherTeam, r.playerId, r.kind, r.word, r.text}));
        }
        j["rumours"] = rum;
        j["rumourColumns"] = OJson::array({"date", "team", "otherTeam", "playerId", "kind", "word", "text"});
        OJson pr = OJson::array();
        for (const auto& wk : w.powerRankings) {
            if (wk.season != w.year.season) continue;
            OJson rows = OJson::array();
            for (const auto& r : wk.rows) rows.push_back(OJson::array({r.rank, r.prev, r.team, r.blurb}));
            pr.push_back({{"season", wk.season}, {"week", wk.week}, {"rows", rows}});
        }
        j["powerRankings"] = pr;
        j["powerRankingColumns"] = OJson::array({"rank", "previous", "team", "blurb"});
        OJson rec = OJson::array();
        for (const auto& r : w.recaps)
            if (r.season == w.year.season || r.season == w.year.season - 1) rec.push_back({{"season", r.season}, {"week", r.week}, {"lines", r.lines}});
        j["recaps"] = rec;
        j["cast"] = w.cast;
        j["settings"] = OJson::parse(w.storyData.at("settings").dump());
        // #56 the Posts feed (last 400; a player's page filters it by playerId), #121 fans' lines (last 200) and the
        // latest talk radio per team, #122 this season's community work and each team's Q6 line and programme choice
        OJson posts = OJson::array();
        const std::size_t pf = w.social.posts.size() > 400 ? w.social.posts.size() - 400 : 0;
        for (std::size_t i = pf; i < w.social.posts.size(); ++i) {
            const Post& p = w.social.posts[i];
            posts.push_back(OJson::array({iso_date(p.day), p.team, p.playerId, p.trigger, p.tone, p.text, p.cause, p.about, p.major}));
        }
        j["posts"] = posts;
        j["postColumns"] = OJson::array({"date", "team", "playerId", "trigger", "tone", "text", "cause", "about", "major"});
        OJson fl = OJson::array();
        const std::size_t ff = w.social.fanLines.size() > 200 ? w.social.fanLines.size() - 200 : 0;
        for (std::size_t i = ff; i < w.social.fanLines.size(); ++i) {
            const FanLine& f = w.social.fanLines[i];
            fl.push_back(OJson::array({iso_date(f.day), f.team, f.type, f.cause, f.text, std::round(f.moved * 10) / 10}));
        }
        j["fanLines"] = fl;
        j["fanLineColumns"] = OJson::array({"date", "team", "type", "cause", "text", "moved"});
        OJson radio = OJson::array();
        for (const auto& r : w.social.radio) {
            OJson calls = OJson::array();
            for (const auto& c : r.calls) calls.push_back(OJson::array({c.first, c.second}));
            radio.push_back({{"date", iso_date(r.day)}, {"team", r.team}, {"calls", calls}});
        }
        j["talkRadio"] = radio;
        OJson com = OJson::array();
        for (const auto& e : w.social.community)
            if (e.season == w.year.season) com.push_back(OJson::array({iso_date(e.day), e.team, e.playerId, e.kind, e.text}));
        j["community"] = com;
        j["communityColumns"] = OJson::array({"date", "team", "playerId", "kind", "text"});
        OJson lines = OJson::object();
        for (const auto& t : w.L.teams) lines[t.id] = {{"socialLine", social_line(w, t.id)}, {"programme", community_programme_choice(w, t.id)}};
        j["voicesSettings"] = lines;
        files["franchise-story.json"] = j;
    }
    // ---- franchise-owner.json: owners, goals, standing, reviews, talks, firings (MG31)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-owner", "Each team's owner: personality (the truth and the GM's fogged read), this year's goals and the vision, standing (a label and a trend), reviews, meetings and talks; every firing.");
        j["scaleWords"] = OJson::parse(w.ownerData.at("scaleWords").dump());
        OJson teams = OJson::object();
        for (const auto& t : w.L.teams) {
            const OwnerState& o = w.teams.at(t.id).owner;
            OJson scales = OJson::object(), seen = OJson::object();
            for (const auto& [k, v] : o.scales) { scales[k] = v; seen[k] = owner_scale_seen(w, t.id, k); }
            OJson goals = OJson::array();
            for (const auto& g : o.goals) goals.push_back({{"tier", g.tier}, {"label", g.label}, {"met", g.met}});
            OJson log = OJson::array();
            for (const auto& x : w.log)
                if (x.teamId == t.id && (x.kind == "owner_review" || x.kind == "owner_meeting" || x.kind == "owner_talk" || x.kind == "owner_swap" || x.kind == "owner_season_start" || x.kind == "owner_final_warning" || x.kind == "owner_reopen" || x.kind == "gm_fired" || x.kind == "hc_fired"))
                    log.push_back(OJson::array({iso_date(x.day), x.kind, x.detail}));
            // #16: the warning state (a spell at Low or Very low, warned in it, a final warning's condition) and Why? lines
            OJson lines = OJson::array();
            for (const auto& l : o.lines) lines.push_back(OJson::array({iso_date(l.day), l.area, l.text, round1(l.size)}));
            OJson warning = {{"inSpell", o.inSpell}, {"warned", o.spellWarned}, {"finalSeason", o.finalSeason}, {"finalCondition", o.finalCondition.text}};
            teams[t.id] = {{"seat", seat_holder(w, t.id)}, {"warning", warning}, {"lines", lines}, {"scales", scales}, {"seen", seen}, {"seasonsKnown", o.seasonsKnown}, {"standing", round1(o.standing)}, {"standingLabel", standing_label(w, o.standing)},
                           {"trend", standing_trend(w, t.id)}, {"goals", goals}, {"vision", {{"id", o.vision.id}, {"label", o.vision.label}, {"kind", o.vision.kind}, {"mode", o.vision.mode}, {"deadline", o.visionDeadline}, {"met", o.vision.met}, {"progress", o.vision.progress}, {"need", o.vision.need}, {"since", o.vision.startSeason}}},
                           {"gmSeasons", o.gmSeasons}, {"talksThisSeason", o.talksThisSeason}, {"log", log}};
            teams[t.id]["view"] = OJson::parse(owner_view(w, t.id).dump()); // #15: areas, expectation, culture goals, swaps, warnings
        }
        j["teams"] = teams;
        OJson fired = OJson::array();
        for (const auto& f : w.firings) fired.push_back(OJson::array({f.season, iso_date(f.day), f.team, f.role, f.reason}));
        j["firings"] = fired;
        files["franchise-owner.json"] = j;
    }
    // ---- franchise-business.json: budget, revenue, the demand curve, fans, business staff (MG32)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-business", "Each team's business: the budget by area (with the owner's limits), the season's books and past seasons, every home gate, the ticket demand curve, the seven fan types with fan confidence and atmosphere, and the three business staff with their strength and drawback.");
        const Json& BD = w.businessData;
        j["layer"] = business_layer(w);
        OJson areas = OJson::object();
        for (const auto& [k, a] : BD.at("areas").items()) areas[k] = {{"label", a.at("label").get<std::string>()}}; // #49: each team's floor and ceiling are in its budget view
        j["areas"] = areas;
        OJson caps = OJson::array();
        for (const auto& [s, c] : w.capBySeason) caps.push_back(OJson::array({s, round1(static_cast<double>(c) / 1e6)}));
        j["capBySeason"] = caps;
        auto books = [](const BusinessBooks& k) {
            return OJson{{"season", k.season}, {"tickets", round1(k.ticketsM)}, {"suites", round1(k.suitesM)}, {"concessions", round1(k.concessionsM)}, {"merch", round1(k.merchM)},
                         {"tv", round1(k.tvM)}, {"playoffs", round1(k.playoffsM)}, {"revenue", round1(k.revenue())}, {"playerCash", round1(k.playerCashM)},
                         {"operations", round1(k.operationsM)}, {"result", round1(k.result())}, {"fill", k.capacity > 0 ? round1(100.0 * k.attendance / k.capacity) : 0.0},
                         {"confidence", round1(k.confidence)}, {"atmosphere", round1(k.atmosphere)}};
        };
        OJson teams = OJson::object();
        for (const auto& t : w.L.teams) {
            const BusinessState& b = w.teams.at(t.id).business;
            OJson budget = OJson::object();
            for (const auto& [k, v] : b.budget) budget[k] = round1(v);
            budget["view"] = OJson::parse(budget_view(w, t.id).dump()); // #49: letter, areas, outlook, the ask
            budget["sponsor"] = OJson::parse(sponsor_view(w, t.id).dump()); // #49 B7: the three offers, the choice, its terms
            OJson mix = OJson::object(), sat = OJson::object();
            for (const auto& [k, v] : b.mix) mix[k] = round1(100.0 * v);
            for (const auto& [k, v] : b.sat) sat[k] = round1(v);
            OJson hist = OJson::array();
            for (const auto& k : b.history) hist.push_back(books(k));
            OJson gates = OJson::array();
            for (const auto& g : b.gates)
                gates.push_back(OJson::array({iso_date(g.day), g.opponent, g.playoff, round1(100.0 * g.price) / 100.0, static_cast<int>(g.attendance), static_cast<int>(g.capacity),
                                              round1(g.ticketsM + g.suitesM + g.concessionsM), round1(g.atmosphere), g.preseason}));
            OJson curve = OJson::array();
            for (int i = 6; i <= 20; ++i) {
                const GateQuote q = ticket_quote(w, t.id, "", i / 10.0);
                curve.push_back(OJson::array({i / 10.0, round1(100.0 * q.fill), round1(q.revenueM * 10.0) / 10.0}));
            }
            OJson staff = OJson::array();
            for (const char* role : {"President of business operations", "Marketing and sales director", "PR director"})
                for (const auto& s : w.st.staff)
                    if (s.teamId == t.id && s.role == role) {
                        const std::string tr = business_trait(w, t.id, role);
                        OJson trait = OJson::object();
                        for (const auto& x : BD.at("traits").at(role))
                            if (x.at("id").get<std::string>() == tr)
                                trait = {{"label", x.at("label").get<std::string>()}, {"strength", x.at("strength").get<std::string>()}, {"drawback", x.at("drawback").get<std::string>()}};
                        staff.push_back({{"role", role}, {"id", s.id}, {"name", s.first + " " + s.last}, {"fit", round1(role_fit(w.sd, s, role))}, {"trait", trait}});
                    }
            teams[t.id] = {{"priority", b.priority}, {"levers", {{"ticketPrice", round1(100.0 * b.ticketPrice) / 100.0}, {"seasonPrice", round1(100.0 * b.seasonPrice) / 100.0}, {"concessionPrice", b.concessionPrice}, {"merchPrice", b.merchPrice}, {"suiteShare", b.suiteShare}}},
                           {"totalBudget", round1(b.totalBudgetM)}, {"ownerShare", round1(100.0 * b.ownerShare)}, {"budget", budget}, {"fanBaseK", static_cast<int>(b.fanBaseK)},
                           {"mix", mix}, {"satisfaction", sat}, {"confidence", round1(b.confidence)}, {"atmosphere", round1(b.atmosphere)},
                           {"fansWord", label_for(w, "attitude", b.confidence)}, {"homeFieldWord", label_for(w, "attitude", b.atmosphere)},
                           {"capacity", w.L.team(t.id).stadium.capacity}, {"books", books(b.books)}, {"history", hist}, {"gates", gates}, {"curve", curve}, {"staff", staff},
                           {"seasonTickets", OJson::parse(season_tickets_view(w, t.id).dump())}, // #105
                           {"stadium", OJson::parse(stadium_view(w, t.id).dump())}};              // #104
        }
        j["teams"] = teams;
        files["franchise-business.json"] = j;
    }
    // ---- franchise-soak.json: one snapshot per season, sanity checks, retirements, daily invariants (MG23)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-soak", "League health over the run: one snapshot per season at week 1 (ages, rosters, cap, churn since the last one, free-agent prices), sanity checks against the targets, every retirement, and the daily legality checks.");
        j["seasons"] = OJson::parse(w.seasonSnapshots.dump());
        OJson checks = OJson::array();
        for (const auto& c : franchise_sanity(w))
            checks.push_back({{"group", c.group}, {"check", c.check}, {"value", c.value}, {"target", c.target}, {"verdict", c.verdict}});
        j["checks"] = checks;
        OJson ret = OJson::array();
        for (const auto& r : w.retirements)
            ret.push_back(OJson::array({r.season, r.playerId, r.group, r.position, r.age, r.careerSeasons, r.peakAge, r.peakOverall, r.overall}));
        j["retirements"] = ret;
        j["retirementColumns"] = OJson::array({"season", "id", "group", "position", "age", "careerSeasons", "peakAge", "peakOverall", "overall"});
        j["invariants"] = {{"daysChecked", w.invariantDays}, {"daysWithViolation", w.invariantViolations}, {"samples", w.invariantSamples}};
        j["market"] = OJson::parse(market_report(w).dump()); // MG24M
        j["scheduleFairness"] = OJson::parse(fairness_json(schedule_fairness_now(w)).dump()); // #132 Q5: this season's schedule
        OJson cr = OJson::object(); // the progression soak: each class at its draft (#2 sections 5, 8)
        for (const auto& [y, r] : w.classReports) cr[std::to_string(y)] = OJson::parse(r.dump());
        j["classReports"] = cr;
        OJson fr = OJson::object(); // FS10 (#25, #36)
        for (const auto& [y, r] : w.fogReports) fr[std::to_string(y)] = OJson::parse(r.dump());
        j["fogReports"] = fr;
        files["franchise-soak.json"] = j;
    }
    // ---- franchise-fa.json: free agency day by day (MG21)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-fa", "Free agency: every signing with its day, terms, how it came about and the other teams in the running (public: names only); offer sheets.");
        OJson sg = OJson::array();
        for (const auto& s : w.faLog)
            sg.push_back(OJson::array({iso_date(s.day), s.playerId, s.team, s.apy, s.years, s.how, s.considering,
                                       w.files.count(s.playerId) ? w.files.at(s.playerId).expiredFrom : std::string()}));
        j["signings"] = sg;
        j["signingColumns"] = OJson::array({"date", "playerId", "team", "apy", "years", "how", "considering", "lastTeam"});
        OJson sh = OJson::array();
        for (const auto& s : w.offerSheets)
            sh.push_back({{"date", iso_date(s.day)}, {"playerId", s.playerId}, {"newTeam", s.newTeam}, {"oldTeam", s.oldTeam}, {"apy", s.apy}, {"years", s.years},
                          {"tender", s.tenderKind}, {"decided", s.decided}, {"matched", s.matched}});
        j["offerSheets"] = sh;
        OJson league = OJson::array();
        for (const auto& s : w.history) league.push_back({{"season", s.season}, {"start", iso_date(day_number(s.season, w.yearData.startMonth, w.yearData.startDay))}});
        j["leagueYears"] = league;
        // #81: the in-season pool (weeks unsigned, rust word, ask, who tried him out), tryouts, the sample team's shortlists
        // and its futures to-do
        {
            const std::string me = w.L.teams.empty() ? std::string() : w.L.teams.front().id;
            std::map<std::string, std::vector<std::string>> triedBy;
            for (const auto& t : w.tryouts)
                if (t.day >= w.year.start) {
                    auto& v = triedBy[t.playerId];
                    if (std::find(v.begin(), v.end(), t.team) == v.end()) v.push_back(t.team);
                }
            std::vector<std::pair<double, const Player*>> fas;
            for (const auto& p : w.st.players)
                if (p.status == Status::FreeAgent) fas.push_back({me.empty() ? 0.0 : w.value(p, me), &p});
            std::stable_sort(fas.begin(), fas.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            OJson pool = OJson::array();
            for (std::size_t i = 0; i < fas.size() && i < 150; ++i) {
                const Player& p = *fas[i].second;
                const PlayerFile* f = w.files.count(p.id) ? &w.files.at(p.id) : nullptr;
                pool.push_back(OJson::array({p.id, p.position, p.age, f ? f->weeksUnsigned : 0, f ? rust_word(w, f->rust) : std::string(),
                                             me.empty() ? 0 : player_ask(w, p.id, me).apy, triedBy.count(p.id) ? triedBy.at(p.id) : std::vector<std::string>()}));
            }
            j["pool"] = pool;
            j["poolColumns"] = OJson::array({"playerId", "position", "age", "weeksUnsigned", "rust", "ask", "triedOutBy"});
            OJson tr = OJson::array();
            const std::size_t from = w.tryouts.size() > 300 ? w.tryouts.size() - 300 : 0;
            for (std::size_t i = from; i < w.tryouts.size(); ++i) {
                const auto& t = w.tryouts[i];
                tr.push_back(OJson::array({iso_date(t.day), t.team, t.playerId, round1(t.pctBefore), round1(t.pctAfter), round1(t.rust * 100)}));
            }
            j["tryouts"] = tr;
            j["tryoutColumns"] = OJson::array({"date", "team", "playerId", "scoutedBefore", "scoutedAfter", "rust"});
            OJson lists = OJson::array();
            for (const auto& l : w.shortlists) {
                if (l.team != me) continue;
                OJson es = OJson::array();
                for (const auto& e : l.entries) {
                    const Player* p = w.player(e.playerId);
                    es.push_back({{"playerId", e.playerId}, {"position", p ? p->position : std::string()}, {"pinned", e.pinned},
                                  {"available", p && (p->status == Status::FreeAgent || p->status == Status::DraftProspect)}});
                }
                lists.push_back({{"id", l.id}, {"name", l.name}, {"kind", l.kind}, {"managedBy", l.managedBy}, {"entries", es}});
            }
            j["shortlists"] = lists;
            if (w.futuresTodo && w.futuresTodo->team == me)
                j["futuresTodo"] = {{"decide", iso_date(w.futuresTodo->decideDay)}, {"staffPicks", w.futuresTodo->staffPicks}};
        }
        files["franchise-fa.json"] = j;
    }
    // ---- franchise-contracts.json: #40 + #45 for the screens (headless): the cap planner, expiring contracts, the deal
    // kinds, contract parts and bets, role terms, the comparables, free agency's considering list / fit marks / interest
    // words, comp-pick projections, the trade block and finder, incoming offers
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-contracts", "Contracts and deals (#40 + #45): each team's four-season cap plan, expiring contracts with the staff's call, contract parts (incentives with each side's odds, options, role terms, no-trade), the market tables, and for the sample team the finder, fit marks, considering lists and interest words.");
        const int s = cap_season(w);
        const std::string me = w.L.teams.empty() ? std::string() : w.L.teams.front().id; // the sample "your team" for team-view rows
        j["sampleTeam"] = me;
        OJson teams = OJson::array();
        for (const auto& t : w.L.teams) {
            const CapPlan& plan = cap_plan(w, t.id);
            OJson seasons = OJson::array();
            for (const auto& c : plan.seasons)
                seasons.push_back(OJson::array({c.season, c.cap, c.committed, c.dead, c.rollover, c.mustSpend, c.room, std::round(c.tightness * 1000) / 1000, std::round(c.pressure * 100) / 100}));
            OJson exp = OJson::array();
            for (const auto& x : expiring_contracts(w, t.id))
                exp.push_back(OJson::array({x.playerId, x.freeAgentClass, x.choice, x.decided, x.why, x.askApy, x.askYears}));
            OJson comp = OJson::array();
            for (const auto& c : projected_comp_picks(w, t.id)) comp.push_back(OJson::array({c.playerId, c.round, c.cancelled}));
            teams.push_back({{"id", t.id}, {"planSeasons", seasons}, {"floorShortfall", plan.floorShortfall}, {"structuresTried", plan.structuresTried},
                             {"expiring", exp}, {"compPicks", comp}});
        }
        j["teams"] = teams;
        j["planColumns"] = OJson::array({"season", "cap", "committed", "dead", "rollover", "mustSpend", "room", "tightness", "pressure"});
        j["expiringColumns"] = OJson::array({"playerId", "class", "staffCall", "decided", "why", "askApy", "askYears"});
        j["compPickColumns"] = OJson::array({"playerId", "round", "cancelled"});
        // contract parts
        OJson parts = OJson::object();
        for (const auto& [id, c] : w.contracts) {
            if (c.kind == "practice_squad") continue;
            const bool extra = !c.incentives.empty() || !c.role.empty() || c.noTrade || c.teamOptionSeason || c.playerOptionSeason || c.offsets || c.renegotiations > 0;
            const std::string pl = proration_line(w, id);
            if (!extra && pl.empty() && c.teamId != me) continue;
            const Player* p = w.player(id);
            OJson inc = OJson::array();
            for (const auto& i : c.incentives)
                inc.push_back(OJson::array({i.type, i.threshold, i.amount, i.season, i.escalator, i.likely, i.settled, i.earned,
                                            p ? std::round(incentive_odds(w, *p, i, c.teamId) * 100) / 100 : 0.0, p ? std::round(incentive_odds(w, *p, i, "") * 100) / 100 : 0.0}));
            OJson o = {{"incentives", inc}, {"role", c.role}, {"noTrade", c.noTrade}, {"teamOptionSeason", c.teamOptionSeason},
                       {"playerOptionSeason", c.playerOptionSeason}, {"optionBonus", c.optionBonus}, {"offsets", c.offsets},
                       {"renegotiations", c.renegotiations}, {"lastRaise", c.lastRaiseDay >= 0 ? iso_date(c.lastRaiseDay) : std::string()}, {"proration", pl}};
            if (!c.role.empty()) o["roleKeptSoFar"] = role_kept(w, id, c.role, s);
            if (c.teamId == me) {
                OJson kinds = OJson::array();
                for (const auto& k : deal_kinds(w, me, id)) kinds.push_back(OJson::array({k.kind, k.allowed, k.why}));
                o["dealKinds"] = kinds;
                if (p) {
                    const Standing st = standing(w, *p, s);
                    o["standing"] = {{"rank", st.rank}, {"band", st.band}, {"anchorApy", st.anchorApy}, {"anchorGuarantee", st.anchorGuar}, {"comparables", st.comparables}};
                    o["expectedRole"] = expected_role(w, *p, me);
                }
            }
            parts[id] = o;
        }
        j["contractParts"] = parts;
        j["incentiveColumns"] = OJson::array({"type", "threshold", "amount", "season", "escalator", "likely", "settled", "earned", "teamOdds", "playerOdds"});
        // the market tables: the top 10 deals at each position (money a year and guarantees as cap shares when signed)
        OJson market = OJson::object();
        std::set<std::string> keys;
        for (const auto& p : w.st.players) if (!p.teamId.empty()) keys.insert(position_key(p));
        for (const auto& k : keys) {
            OJson rows = OJson::array();
            const auto& tbl = market_table(w, k);
            for (std::size_t i = 0; i < tbl.size() && i < 10; ++i)
                rows.push_back(OJson::array({tbl[i].playerId, tbl[i].teamId, std::round(tbl[i].apyShare * 10000) / 10000, std::round(tbl[i].guarShare * 10000) / 10000}));
            market[k] = rows;
        }
        j["marketTables"] = market;
        j["marketColumns"] = OJson::array({"playerId", "teamId", "apyShare", "guaranteedShare"});
        // free agents as the sample team sees them: fit marks, overall fit, the considering list, the interest word
        OJson fas = OJson::array();
        int n = 0;
        for (const auto& p : w.st.players) {
            if (p.status != Status::FreeAgent || n >= 60) continue;
            ++n;
            OJson marks = OJson::array();
            for (const auto& m : fit_marks(w, me, p.id)) marks.push_back(OJson::array({m.key, m.mark, m.word, m.importance}));
            OJson cons = OJson::array();
            for (const auto& c : teams_considering(w, me, p.id)) cons.push_back(OJson::array({c.team, c.word}));
            fas.push_back({{"playerId", p.id}, {"fitMarks", marks}, {"overallFit", overall_fit(w, me, p.id)}, {"considering", cons},
                           {"interest", interest_word(w, me, p.id)}, {"visited", visited(w, me, p.id)}, {"compPickCost", comp_pick_cost(w, me, p.id, market_apy(w, p, s))}});
        }
        j["freeAgents"] = fas;
        // the trade block and the finder (the sample team's top need)
        OJson block = OJson::array();
        for (const auto& b : trade_block(w)) block.push_back(OJson::array({b.playerId, b.teamId, b.tag}));
        j["tradeBlock"] = block;
        OJson finder = OJson::array();
        if (!me.empty()) {
            const std::string need = top_need(w, me);
            for (const auto& idea : find_trades_for_position(w, me, need.empty() ? "WR" : need)) {
                OJson pk = OJson::array();
                for (std::size_t i = 0; i < idea.packages.size(); ++i) {
                    const auto& t = idea.packages[i];
                    pk.push_back({{"give", t.fromPlayers}, {"givePicks", t.fromPicks}, {"get", t.toPlayers}, {"ourGive", std::round(idea.give[i] * 10) / 10}, {"ourGet", std::round(idea.get[i] * 10) / 10}});
                }
                finder.push_back({{"team", idea.team}, {"fit", idea.fitWord}, {"packages", pk}});
            }
            j["finderGroup"] = need.empty() ? "WR" : need;
        }
        j["finder"] = finder;
        OJson offers = OJson::array();
        for (const auto& o : w.incomingOffers)
            offers.push_back({{"id", o.id}, {"from", o.from}, {"to", o.to}, {"fromPlayers", o.fromPlayers}, {"toPlayers", o.toPlayers}, {"fromPicks", o.fromPicks},
                              {"toPicks", o.toPicks}, {"date", iso_date(o.day)}, {"deadline", iso_date(o.deadline)}});
        j["incomingOffers"] = offers;
        // #61 AI-built three-team deals waiting for your answer: the three columns and each team's likelihood word
        OJson offers3 = OJson::array();
        for (const auto& o : w.threeTeamOffers) {
            OJson legs = OJson::array();
            for (const auto& l : o.deal.legs) legs.push_back({{"asset", l.asset}, {"pick", l.pick}, {"from", l.from}, {"to", l.to}});
            OJson verdicts = OJson::array();
            for (const auto& v : three_team_verdicts(w, o.deal))
                verdicts.push_back({{"team", v.team}, {"word", v.word}, {"get", round1(v.value.get)}, {"give", round1(v.value.give)}});
            offers3.push_back({{"id", o.id}, {"why", o.deal.why}, {"teams", o.deal.teams}, {"legs", legs}, {"verdicts", verdicts},
                               {"date", iso_date(o.day)}, {"deadline", iso_date(o.deadline)}});
        }
        j["threeTeamOffers"] = offers3;
        files["franchise-contracts.json"] = j;
    }
    // ---- franchise-agents.json: #42 the Agents list and each Agent page, as the sample team sees them (public facts
    // always; style, hardline and honesty words once known; the relationship with its GM, with reasons), plus the
    // sample team's Shopping to-do rows
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-agents", "Agents (#42): every agent with his agency, clients and notable deals; style, hardline reputation and honesty once the sample team knows him; its relationship with each, with the reasons; the Shopping to-do.");
        const std::string me = w.L.teams.empty() ? std::string() : w.L.teams.front().id;
        const std::string gm = gm_of(w, me);
        j["sampleTeam"] = me;
        std::map<std::string, std::vector<const Player*>> clients;
        for (const auto& [pid, aid] : w.agentOf)
            if (const Player* p = w.player(pid); p && p->status != Status::Retired) clients[aid].push_back(p);
        OJson list = OJson::array();
        for (const auto& a : w.agents) {
            if (a.retired) continue;
            auto& cl = clients[a.id];
            std::stable_sort(cl.begin(), cl.end(), [](const Player* x, const Player* y) { return x->overall > y->overall; });
            OJson ids = OJson::array(), ours = OJson::array(), notable = OJson::array();
            for (const Player* p : cl) {
                ids.push_back(p->id);
                if (p->teamId == me) ours.push_back(p->id);
            }
            std::vector<std::pair<Money, std::string>> deals;
            for (const Player* p : cl)
                if (auto c = w.contracts.find(p->id); c != w.contracts.end()) deals.push_back({c->second.apy(), p->id});
            std::stable_sort(deals.begin(), deals.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
            for (std::size_t i = 0; i < deals.size() && i < 3; ++i) notable.push_back(OJson::array({deals[i].second, deals[i].first}));
            const bool known = agent_known(w, a.id, me);
            OJson rel = OJson::object();
            if (!gm.empty()) {
                const double sc = agent_relation_score(w, a.id, gm);
                OJson why = OJson::array();
                if (auto it = w.ties.find(a.id + "|" + gm); it != w.ties.end())
                    for (const auto& [day, r] : it->second.reasons) why.push_back(OJson::array({iso_date(day), r}));
                rel = {{"score", std::round(sc)}, {"word", relation_word(w, sc)}, {"reasons", why}};
            }
            const int dealings = w.agentDealings.count(a.id + "|" + me) ? w.agentDealings.at(a.id + "|" + me) : 0;
            list.push_back({{"id", a.id}, {"name", a.name()}, {"agency", a.agency.empty() ? "Independent" : a.agency}, {"age", a.age}, {"career", a.career},
                            {"formerPlayer", a.formerPlayer}, {"clients", ids.size()}, {"clientIds", ids}, {"ourClients", ours}, {"notableDeals", notable},
                            {"style", known ? a.style : "?"}, {"hardliner", known ? OJson(a.hardliner) : OJson("?")},
                            {"honesty", known ? (a.trait(w.pd, "professionalism") >= 14 ? "Straight" : a.trait(w.pd, "professionalism") <= 7 ? "Loose with the truth" : "Ordinary") : "?"},
                            {"relationship", rel}, {"dealingsWithUs", dealings}});
        }
        j["agents"] = list;
        OJson shop = OJson::array();
        for (const auto& s : w.shopping)
            if (s.team == me) shop.push_back({{"date", iso_date(s.day)}, {"playerId", s.playerId}, {"from", s.from}, {"kind", s.kind}, {"flagged", s.flagged}, {"scoutLine", s.scoutLine}});
        j["shopping"] = shop;
        OJson leaks = OJson::array();
        for (const auto& r : w.rumours)
            if (r.source == "agent") leaks.push_back({{"date", iso_date(r.day)}, {"team", r.team}, {"playerId", r.playerId}, {"text", r.text}});
        j["agentLeaks"] = leaks;
        files["franchise-agents.json"] = j;
    }
    // ---- franchise-agencies.json: #65 the agency business - agencies (size, trend, history), client moves with their
    // reasons (headless: every reason; the views fog them), notices, packages in talks, rival pitches the sample team heard
    {
        OJson j = agency_export(w, w.L.teams.empty() ? std::string() : w.L.teams.front().id);
        j["meta"] = meta(w, run, "franchise-agencies", "The agency business (#65): agencies with their size, trend and history; every client move (recruited, switched, poached, followed, handed on, chose again) with its reason; agent switches in their notice period; packages (discount and leverage) offered to the sample team and league-wide; rival agents' pitches the sample team heard.");
        files["franchise-agencies.json"] = j;
    }
    // ---- franchise-roster.json: #12 the roster tabs for the sample team: All / Active / Practice squad / Reserve /
    // Waivers, the counter strip, the depth chart with pins (Locked / Set, waiting pins greyed in their spot), saved
    // charts and triggers, snap limits, FYI notes and to-do items, the cut-down table with counts against the staff's
    // minimums, and the waiver flags
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-roster", "Roster management (#12): the roster tabs and counter strip, the depth chart with pins and waiting pins, saved charts, snap limits, the cut-down table and the waiver flags, for the sample team.");
        const std::string me = w.L.teams.empty() ? std::string() : w.L.teams.front().id;
        j["sampleTeam"] = me;
        if (!me.empty()) {
            OJson tabs = OJson::object();
            auto ids = [&](Status st) { OJson a = OJson::array(); for (const Player* p : w.on_team(me, st)) a.push_back(p->id); return a; };
            tabs["Active"] = ids(Status::Roster);
            tabs["Practice squad"] = ids(Status::PracticeSquad);
            tabs["Reserve"] = ids(Status::Reserve);
            OJson wv = OJson::array();
            for (const auto& p : w.st.players) if (p.status == Status::Waivers) wv.push_back(p.id);
            tabs["Waivers"] = wv;
            OJson all = OJson::array();
            for (const char* k : {"Active", "Practice squad", "Reserve"}) for (const auto& x : tabs[k]) all.push_back(x);
            tabs["All"] = all;
            j["tabs"] = tabs;
            const CounterStrip cs = counter_strip(w, me);
            j["counters"] = {{"active", cs.active}, {"activeMax", cs.activeMax}, {"practiceSquad", cs.ps}, {"practiceSquadMax", cs.psMax},
                             {"returnsUsed", cs.returnsUsed}, {"returnsMax", cs.returnsMax}, {"callUpsUsed", cs.callUpsUsed}};
            // the chart as shown: each entry in your order, a waiting pin greyed in its spot (no number), numbers moving up
            const TeamDepth& td = w.teams.at(me).depth;
            OJson chart = OJson::object();
            for (const auto& [pk, slots] : td.chart) {
                OJson ps = OJson::object();
                for (const auto& [sl, list] : slots) {
                    OJson rows = OJson::array();
                    int number = 1;
                    std::vector<std::pair<int, const DepthPin*>> waiting;
                    for (const auto& pin : td.pins)
                        if (pin.package == pk && pin.slot == sl && std::find(list.begin(), list.end(), pin.player) == list.end()) waiting.push_back({pin.rank, &pin});
                    std::size_t li = 0;
                    for (int rank = 0; li < list.size() || !waiting.empty(); ++rank) {
                        auto wt = std::find_if(waiting.begin(), waiting.end(), [&](const auto& x) { return x.first == rank; });
                        if (wt != waiting.end()) {
                            rows.push_back({{"player", wt->second->player}, {"number", nullptr}, {"waiting", true}, {"pin", wt->second->locked ? "Locked" : "Set"}});
                            waiting.erase(wt);
                            continue;
                        }
                        if (li >= list.size()) { if (!waiting.empty()) { const auto* x = waiting.front().second; rows.push_back({{"player", x->player}, {"number", nullptr}, {"waiting", true}, {"pin", x->locked ? "Locked" : "Set"}}); waiting.erase(waiting.begin()); } continue; }
                        const std::string& pid = list[li++];
                        std::string pin = "Auto";
                        for (const auto& x : td.pins) if (x.package == pk && x.slot == sl && x.player == pid) pin = x.locked ? "Locked" : "Set";
                        rows.push_back({{"player", pid}, {"number", number++}, {"waiting", false}, {"pin", pin}});
                    }
                    ps[sl] = rows;
                }
                chart[pk] = ps;
            }
            j["chart"] = chart;
            OJson pins = OJson::array();
            for (const auto& x : td.pins)
                pins.push_back({{"package", x.package}, {"slot", x.slot}, {"rank", x.rank}, {"player", x.player}, {"kind", x.locked ? "Locked" : "Set"}, {"length", x.length},
                                {"untilDay", x.untilDay >= 0 ? iso_date(x.untilDay) : std::string()}, {"untilPlayer", x.untilPlayer}, {"across", x.across}});
            j["pins"] = pins;
            OJson saved = OJson::array();
            for (const auto& c : td.saved) saved.push_back({{"name", c.name}, {"scope", c.scope}, {"pins", c.pins.size()}, {"trigger", c.trigger}, {"triggerPlayer", c.triggerPlayer}, {"triggerGameType", c.triggerGameType}});
            j["savedCharts"] = saved;
            j["activeChart"] = td.activeChart;
            OJson limits = OJson::object();
            for (const auto& [pid, tag] : td.snapLimits) limits[pid] = tag;
            j["snapLimits"] = limits;
            j["notes"] = td.notes;
            OJson todos = OJson::array();
            for (const auto& t : w.depthTodos) if (t.team == me) todos.push_back({{"date", iso_date(t.day)}, {"chart", t.chart}, {"text", t.text}});
            j["todos"] = todos;
            OJson cut = OJson::array();
            for (const auto& r : cutdown_table(w, me)) {
                // debug (the fog, Rob 2026-12-06): beside the staff's estimates, the truth: the real come-back odds and the
                // teams that would really claim him by their own reads
                const Player* cp = w.player(r.playerId);
                OJson realTakers = OJson::array();
                if (cp)
                    for (const auto& t : w.L.teams) {
                        if (t.id == me) continue;
                        double weakest = 1e9;
                        for (const Player* q : w.on_team(t.id, Status::Roster))
                            if (q->group == cp->group) weakest = std::min(weakest, w.value(*q, t.id));
                        if (weakest < 1e9 && claim_value(w, t.id, *cp) - weakest > w.policy.claimMargin) realTakers.push_back(t.id);
                    }
                cut.push_back(OJson::array({r.playerId, r.position, r.keepRank, r.suggestedCut, r.bubble, r.psEligible, r.claimWord, r.deadMoney, r.saving,
                                            r.comeBackWord, r.takers, r.psEligible && cp ? std::lround(100.0 * stash_return_chance(w, me, *cp)) : -1, realTakers}));
            }
            j["cutdown"] = cut;
            // #58 A2: comeBack = the chance he returns to your practice squad if he clears; takers = teams that might claim him
            // (both the staff's estimates); comeBackTrue (%, -1 if not eligible) and takersTrue are the debug truth
            j["cutdownColumns"] = OJson::array({"playerId", "position", "keepRank", "suggestedCut", "bubble", "psEligible", "claimChance", "deadMoney", "saving", "comeBack", "takers",
                                                "comeBackTrue", "takersTrue"});
            // #58 A1: poaching offers for your practice-squad players (the keep window) and offers you made
            OJson poach = OJson::array();
            for (const auto& o : w.poachOffers)
                if (o.from == me || o.team == me)
                    poach.push_back({{"id", o.id}, {"player", o.playerId}, {"poachingTeam", o.team}, {"from", o.from}, {"decide", iso_date(o.decideDay)},
                                     {"staffPick", o.staffPick}, {"staffWhy", o.staffWhy}, {"answer", o.answer}, {"todo", o.userTodo}});
            j["poachOffers"] = poach;
            OJson counts = OJson::array();
            for (const auto& c : position_counts(w, me)) counts.push_back({{"group", c.group}, {"have", c.have}, {"minimum", c.minimum}, {"under", c.under}});
            j["positionCounts"] = counts;
            OJson flags = OJson::array();
            for (const auto& fl : w.waiverFlags) if (fl.team == me && fl.day >= w.today - 30) flags.push_back({{"date", iso_date(fl.day)}, {"playerId", fl.playerId}, {"why", fl.why}});
            j["waiverFlags"] = flags;
        }
        files["franchise-roster.json"] = j;
    }
    // ---- franchise-grades.json: #72 every deal's grades (staff, media and fans at signing; each season; the whole deal,
    // running then final), the best and worst lists, contract records, each GM's Deals tab, and the sample team's
    // staff grade of an offer before sending
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-grades", "Contract grades (#72): grades at signing by staff, media and fans, season and whole-deal hindsight, best and worst lists, records and each GM's deal record.");
        auto deal = [&](const DealRecord& d) {
            OJson at = OJson::array();
            for (const auto& g : d.atSigning) at.push_back({{"grader", g.grader}, {"letter", g.letter}, {"reason", g.reason}, {"surplus", g.surplus}});
            OJson seasons = OJson::object();
            for (const auto& [s, g] : d.seasons) seasons[std::to_string(s)] = g.first;
            return OJson{{"id", d.id}, {"date", iso_date(d.day)}, {"team", d.team}, {"gm", d.gm}, {"kind", d.kind}, {"playerId", d.playerId}, {"otherTeam", d.otherTeam},
                         {"playersIn", d.playersIn}, {"playersOut", d.playersOut}, {"picksIn", d.picksIn}, {"picksOut", d.picksOut}, {"apy", d.apy}, {"apyRank", d.apyRank}, {"atSigning", at}, {"seasons", seasons},
                         {"wholeDeal", d.locked ? d.final_ : d.running}, {"final", d.locked}, {"note", d.note}};
        };
        const std::string me = w.L.teams.empty() ? std::string() : w.L.teams.front().id;
        j["sampleTeam"] = me;
        OJson all = OJson::array();
        for (const auto& d : w.deals)
            if (d.team == me || d.apyRank <= 3 || d.kind == "trade") all.push_back(deal(d));
        j["deals"] = all;
        auto list = [&](const std::string& team, bool worst, bool season) { OJson a = OJson::array(); for (const DealRecord* d : best_deals(w, team, worst, season, 10)) a.push_back(d->id); return a; };
        j["lists"] = {{"leagueBestWhole", list("", false, false)}, {"leagueWorstWhole", list("", true, false)}, {"leagueBestSeason", list("", false, true)}, {"leagueWorstSeason", list("", true, true)},
                      {"oursBestWhole", list(me, false, false)}, {"oursWorstWhole", list(me, true, false)}};
        // records: the biggest surplus, the worst dead money, the best deal for an undrafted player
        const DealRecord* surplus = nullptr;
        const DealRecord* deadest = nullptr;
        const DealRecord* udfa = nullptr;
        for (const auto& d : w.deals) {
            if (d.kind == "trade") continue;
            if (!surplus || d.valueSum - d.costSum > surplus->valueSum - surplus->costSum) surplus = &d;
            if (d.valueSum == 0 && d.costSum > 0 && (!deadest || d.costSum > deadest->costSum)) deadest = &d;
            if (const auto f = w.files.find(d.playerId); f != w.files.end() && f->second.draftRound == 0 && (!udfa || d.valueSum - d.costSum > udfa->valueSum - udfa->costSum)) udfa = &d;
        }
        j["records"] = {{"biggestSurplus", surplus ? surplus->id : 0}, {"worstDeadMoney", deadest ? deadest->id : 0}, {"bestUndrafted", udfa ? udfa->id : 0}};
        OJson gms = OJson::array();
        for (const auto& t : w.L.teams) {
            const GmRecord r = gm_record(w, gm_of(w, t.id));
            gms.push_back({{"team", t.id}, {"gm", r.gm}, {"deals", r.deals}, {"finals", r.finals}, {"meanFinalStep", std::round(r.meanFinal * 100) / 100}, {"bigHitRate", std::round(r.bigHitRate * 100) / 100}});
        }
        j["gmRecords"] = gms;
        // the staff's grade of a market offer to the first free agents (A2 / Part B)
        OJson offers = OJson::array();
        int n = 0;
        for (const auto& p : w.st.players) {
            if (p.status != Status::FreeAgent || n >= 20 || me.empty()) continue;
            ++n;
            const Money apy = market_apy(w, p, cap_season(w));
            const DealGrade g = grade_offer(w, me, p.id, 2, apy);
            offers.push_back({{"playerId", p.id}, {"apy", apy}, {"letter", g.letter}, {"reason", g.reason}, {"surplus", g.surplus}});
        }
        j["offerGrades"] = offers;
        files["franchise-grades.json"] = j;
    }
    // ---- franchise-plan.json: #54 Plan mode for the sample team: a sample plan (its weakest cut, a restructure of its
    // top base salary, the best free agent at his market price), the strip now -> planned, the Plan list (cap effect,
    // odds word, flags, comp notes), previews of the next three free agents, and the team's real plan state (current
    // plan, saved alternatives, queued to-do deals, the delegated GM's reports)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-plan", "Plan mode (#54): a sample plan for the sample team over a copy of the league: the strip now and planned, the Plan list, previews, and the team's saved plans, queued deals and delegated reports.");
        const std::string me = w.L.teams.empty() ? std::string() : w.L.teams.front().id;
        j["sampleTeam"] = me;
        auto strip = [](const PlanStrip& s) {
            OJson o{{"roomNow", s.roomNow}, {"roomNext", s.roomNext}, {"deadNow", s.deadNow}, {"rosterCount", s.rosterCount}};
            o["shortGroups"] = s.shortGroups;
            o["compPicks"] = s.compPicks;
            return o;
        };
        auto move = [](const World::PlanMove& m) {
            return OJson{{"kind", m.kind}, {"playerId", m.playerId}, {"otherTeam", m.otherTeam}, {"years", m.years}, {"apy", m.apy},
                         {"amount", m.amount}, {"who", m.who}, {"day", m.day}};
        };
        if (!me.empty()) {
            World::Plan plan;
            plan.team = me;
            const Player* cut = nullptr;
            const Player* top = nullptr;
            Money topBase = 0;
            for (const Player* p : w.on_team(me, Status::Roster)) {
                auto c = w.contracts.find(p->id);
                if (c == w.contracts.end()) continue;
                if (release_saving(w, p->id) > 0 && (!cut || w.value(*p, me) < w.value(*cut, me))) cut = p;
                if (const ContractYear* y = c->second.year(cap_season(w)); y && !y->isVoid && y->base > topBase) { topBase = y->base; top = p; }
            }
            if (cut) plan.moves.push_back({"cut", cut->id});
            if (top && top != cut) { World::PlanMove m{"restructure", top->id}; m.amount = topBase / 2; plan.moves.push_back(m); }
            std::vector<const Player*> fas;
            for (const auto& p : w.st.players) if (p.status == Status::FreeAgent) fas.push_back(&p);
            std::stable_sort(fas.begin(), fas.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
            if (!fas.empty()) {
                World::PlanMove m{"sign", fas[0]->id};
                m.years = 2;
                m.apy = market_apy(w, *fas[0], cap_season(w));
                m.staffTerms = true;
                plan.moves.push_back(m);
            }
            const PlanView v = plan_view(w, plan);
            j["now"] = strip(v.now);
            j["planned"] = strip(v.planned);
            OJson lines = OJson::array();
            for (const auto& l : v.lines) {
                OJson o = move(l.move);
                o["capNow"] = l.capNow;
                o["capNext"] = l.capNext;
                o["odds"] = l.odds;
                o["oddsWord"] = l.oddsWord;
                o["possible"] = l.possible;
                o["flag"] = l.flag;
                o["compNote"] = l.compNote;
                lines.push_back(o);
            }
            j["lines"] = lines;
            OJson prev = OJson::array();
            for (std::size_t i = 1; i < fas.size() && i <= 3; ++i) {
                World::PlanMove m{"sign", fas[i]->id};
                m.years = 2;
                m.apy = market_apy(w, *fas[i], cap_season(w));
                prev.push_back({{"playerId", fas[i]->id}, {"strip", strip(plan_preview(w, plan, m))}});
            }
            j["previews"] = prev;
            // the team's real plan state
            OJson real = OJson::object();
            real["planMode"] = w.planMode.count(me) > 0;
            OJson cur = OJson::array();
            if (auto it = w.plans.find(me); it != w.plans.end()) for (const auto& m : it->second.moves) cur.push_back(move(m));
            real["current"] = cur;
            OJson saved = OJson::array();
            if (auto it = w.savedPlans.find(me); it != w.savedPlans.end())
                for (const auto& s : it->second) {
                    OJson mv = OJson::array();
                    for (const auto& m : s.moves) mv.push_back(move(m));
                    saved.push_back({{"name", s.name}, {"day", s.savedDay}, {"moves", mv}});
                }
            real["saved"] = saved;
            OJson todos = OJson::array();
            for (const auto& t : w.planTodos) if (t.team == me) todos.push_back({{"day", t.day}, {"due", t.due}, {"text", t.text}, {"isDue", t.isDue}, {"move", move(t.move)}});
            real["todos"] = todos;
            OJson reps = OJson::array();
            for (const auto& r : w.planReports) if (r.team == me) reps.push_back({{"day", r.day}, {"playerId", r.playerId}, {"kind", r.kind}, {"who", r.who}, {"result", r.result}, {"why", r.why}});
            real["reports"] = reps;
            j["team"] = real;
        }
        files["franchise-plan.json"] = j;
    }
    // ---- franchise-career.json: #16 your career - you, the seat holders' resumes, the job market, the trees
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-career", "#16: you (status, reputation, pay, contract, career and resume), every club's head of football and his resume, open searches, your interviews, offers and approaches, your coaches' offers (keep him), Executive of the Year, front-office trees.");
        const You& y = w.you;
        OJson you = {{"active", y.active}, {"proxy", y.proxy}, {"name", y.name}, {"background", y.background}, {"team", y.team}, {"retired", y.retired},
                     {"status", !y.active ? "none" : y.retired ? "retired" : y.team.empty() ? "out of work" : "employed"},
                     {"reputation", round1(y.reputation)}, {"reputationWord", reputation_word(w, y.reputation)}, {"salaryM", round1(static_cast<double>(y.salary) / 1e6)},
                     {"contractEnd", y.contractEnd}, {"seatSince", y.seatSince}, {"earningsM", round1(y.earningsM)}, {"cyclesOut", y.cyclesOut}, {"seeking", y.seeking},
                     {"conditions", OJson(std::vector<std::string>(y.conditions.begin(), y.conditions.end()))}};
        OJson career = OJson::array();
        for (const auto& c : y.career) career.push_back({{"from", c.from}, {"to", c.to}, {"team", c.team}, {"role", c.role}, {"note", c.note}});
        you["career"] = career;
        if (y.active || y.proxy) you["resume"] = OJson::parse(resume_json(w, "you").dump());
        j["you"] = you;
        OJson seats = OJson::object();
        for (const auto& t : w.L.teams) {
            const std::string h = seat_holder(w, t.id);
            if (h.empty()) continue;
            OJson r = OJson::parse(resume_json(w, h).dump());
            if (const Staff* g = find_staff(w, h)) { r["name"] = g->name(); r["age"] = g->age; r["interim"] = g->interimSeat; r["leaving"] = g->leaving; }
            seats[t.id] = r;
        }
        j["seats"] = seats;
        OJson searches = OJson::array();
        for (const auto& s : w.seatSearches)
            searches.push_back({{"team", s.team}, {"season", s.season}, {"why", s.why}, {"interim", s.interim}, {"stage", s.stage}, {"opened", s.opened >= 0 ? iso_date(s.opened) : ""},
                                {"invited", s.invited}, {"shortlist", s.shortlist}, {"hired", s.hired}, {"hiredOn", s.hiredDay >= 0 ? iso_date(s.hiredDay) : ""}, {"direct", s.direct}});
        j["searches"] = searches;
        OJson todo = OJson::array();
        for (const auto& iv : w.youInterviews)
            if (!iv.done) todo.push_back({{"kind", "interview"}, {"id", iv.id}, {"team", iv.team}, {"stage", iv.stage}, {"deadline", iso_date(iv.deadline)}, {"questions", iv.questions}});
        for (const auto& o : w.seatOffers)
            if (o.state == "open") todo.push_back({{"kind", "offer"}, {"id", o.id}, {"team", o.team}, {"years", o.years}, {"askM", round1(static_cast<double>(o.ask) / 1e6)}, {"deadline", iso_date(o.deadline)}, {"vision", o.vision}, {"conditions", o.conditions}});
        for (const auto& a : w.youApproaches)
            if (a.answer.empty()) todo.push_back({{"kind", "approach"}, {"id", a.id}, {"team", a.team}, {"granted", a.granted}, {"deadline", iso_date(a.deadline)}});
        for (const auto& k : w.keepHim)
            if (k.answer.empty()) todo.push_back({{"kind", "keep_him"}, {"id", k.id}, {"staffId", k.staffId}, {"team", k.team}, {"role", k.role}, {"salaryM", round1(static_cast<double>(k.salary) / 1e6)}, {"promotion", k.promotion}, {"deadline", iso_date(k.deadline)}});
        j["todo"] = todo;
        OJson eoy = OJson::object();
        for (const auto& [season, id] : w.execOfYear) eoy[std::to_string(season)] = id;
        j["execOfYear"] = eoy;
        OJson trees = OJson::object();
        for (const auto& st : w.st.staff)
            if (!st.mentor.empty()) trees[st.id] = st.mentor;
        j["mentors"] = trees;
        files["franchise-career.json"] = j;
    }
    // ---- franchise-people.json: #71 one person page - a quick card for everyone and one full page of each kind, as
    // the sample team sees them (its own people numbers, everyone else words)
    {
        OJson j;
        j["meta"] = meta(w, run, "franchise-people", "#71: the person page model (header, four shared tabs, job tabs) and the quick card, as the sample team sees them; a quick card for every person and a sample page of each kind.");
        const std::string me = w.userTeam.empty() ? w.L.teams.front().id : w.userTeam;
        j["viewer"] = me;
        OJson cards = OJson::array();
        for (const auto& id : people_ids(w)) cards.push_back(quick_card(w, id, me));
        j["cards"] = cards;
        // one page of each kind
        std::vector<std::pair<std::string, std::string>> sample;
        auto add = [&](const std::string& label, const std::string& id) { if (!id.empty() && !person_kind(w, id).empty()) sample.push_back({label, id}); };
        auto staff_of = [&](const std::string& team, const std::string& role) {
            for (const auto& x : w.st.staff) if (x.teamId == team && x.role == role) return x.id;
            return std::string();
        };
        const std::string other = w.L.teams.size() > 1 ? (w.L.teams[0].id == me ? w.L.teams[1].id : w.L.teams[0].id) : me;
        for (const Player* p : w.on_team(me, Status::Roster)) { add("your player", p->id); break; }
        for (const Player* p : w.on_team(other, Status::Roster)) { add("another club's player", p->id); break; }
        for (const auto& p : w.st.players) if (p.status == Status::FreeAgent) { add("a free agent", p.id); break; }
        for (const auto& p : w.st.players) if (p.status == Status::DraftProspect) { add("a draft prospect", p.id); break; }
        add("your head coach", staff_of(me, "Head coach"));
        add("your GM", staff_of(me, "General manager"));
        add("another club's GM", staff_of(other, "General manager"));
        add("another club's coordinator", staff_of(other, "Offensive coordinator"));
        for (const auto& x : w.st.staff) if (x.teamId == me && !is_coach_role(w, x.role) && x.role != "General manager") { add("your scout or other staff", x.id); break; }
        for (const auto& x : w.st.staff) if (x.seasonsPlayed > 0 && !x.teamId.empty()) { add("a former player who coaches", x.id); break; }
        for (const auto& x : w.st.staff) if (x.teamId.empty()) { add("a coach out of work", x.id); break; }
        for (const auto& q : w.seatSearches) if (q.stage < 4 && !q.interim.empty()) { add("an interim GM", q.interim); break; }
        if (!w.agents.empty()) add("an agent", w.agents.front().id);
        add("your owner", "owner:" + me);
        add("another club's owner", "owner:" + other);
        if (w.you.active) add("you", "you");
        for (auto it = w.retiredPeople.rbegin(); it != w.retiredPeople.rend(); ++it) if (it->kind == "player") { add("a retired player", it->id); break; }
        for (auto it = w.retiredPeople.rbegin(); it != w.retiredPeople.rend(); ++it) if (it->kind == "staff") { add("a retired coach or executive", it->id); break; }
        OJson pages = OJson::array();
        for (const auto& [label, id] : sample) pages.push_back({{"label", label}, {"page", person_page(w, id, me)}});
        j["pages"] = pages;
        j["retired"] = w.retiredPeople.size();
        files["franchise-people.json"] = j;
    }
    return files;
}

} // namespace fmgmt
