#include "reports.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>

using namespace fmgmt;

namespace freport {

bool write_file(const std::string& path, const std::string& text)
{
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out << text;
    return static_cast<bool>(out);
}

namespace {

std::string csv(std::string s)
{
    std::replace(s.begin(), s.end(), '"', '\'');
    return "\"" + s + "\"";
}

std::string bar(int n, int scale) { return std::string(static_cast<std::size_t>(std::max(0, (n + scale - 1) / scale)), '#'); }

std::string fixed1(double v)
{
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.1f", v);
    return buf;
}

std::string height(int in) { return std::to_string(in / 12) + "'" + std::to_string(in % 12) + "\""; }

std::string header(const LeagueReport& r, const std::string& title)
{
    return "# " + title + "\n\n_" + r.state.league.name + " · configuration `" + r.state.league.configId + "` · seed " + std::to_string(r.state.seed) +
           " · season " + std::to_string(r.state.season) + " · written by `league.exe` (tools/league)._\n\n";
}

// ------------------------------------------------------------------ league + rules
void league_report(const std::string& out, const LeagueReport& r)
{
    const League& L = r.state.league;
    std::ostringstream md;
    md << header(r, L.name + " — the league");
    md << "**" << L.team_count() << " teams** in " << L.conferences.size() << " conferences and " << L.divisions.size() << " divisions. Founded " << L.founded
       << "; championship: the " << L.championship << " (" << L.championshipSite << "). Rules: **" << L.rules.name << "** — " << L.rules.description << "\n\n";
    md << "## Alignment\n\n| Conference | Division | Teams |\n|---|---|---|\n";
    for (const auto& c : L.conferences)
        for (const auto& did : c.divisions) {
            const auto& d = L.division(did);
            std::string ts;
            for (const auto& t : d.teams) ts += (ts.empty() ? "" : ", ") + L.team(t).fullName;
            md << "| " << c.name << " | " << d.name << " | " << ts << " |\n";
        }
    md << "\n## Teams\n\n| Team | Founded | Identity | Rival | Colours | Stadium | Roof | Surface | Capacity |\n|---|---|---|---|---|---|---|---|---|\n";
    for (const auto& t : L.teams)
        md << "| " << t.fullName << " | " << t.founded << " | " << t.identity << " | " << L.team(t.rivalId).fullName << (t.rivalFromData ? "" : " (stand-in)") << " | "
           << t.primary << " / " << t.secondary << " | " << t.stadium.name << " (" << t.stadium.naming << ") | " << t.stadium.roof << " | " << t.stadium.surface << " | "
           << t.stadium.capacity << " |\n";
    md << "\n## Cities\n\n| City | Country | Region | Lat / long | UTC | Altitude m | Climate | Cold | Dec. high °C | Market | Tax |\n|---|---|---|---|---|---|---|---|---|---|---|\n";
    for (const auto& c : L.cities)
        md << "| " << c.name << " | " << c.country << " | " << c.region << " | " << c.lat << ", " << c.lon << " | " << (c.utcOffset >= 0 ? "+" : "") << c.utcOffset << " | "
           << c.altitudeM << " | " << c.climate << " | " << (c.cold ? "yes" : "") << " | " << c.decemberHighC << " | " << c.market << " (" << c.marketIndex << "/5) | " << c.tax << " |\n";
    md << "\n## Travel tiers\n\n| Tier | Up to km | Placeholder home edge (points) |\n|---|---|---|\n";
    for (const auto& t : L.travelTiers) md << "| " << t.name << " | " << (t.maxKm ? std::to_string(*t.maxKm) : "no limit") << " | " << L.baseHomeEdgePoints << " + " << t.homeEdgePoints << " |\n";
    write_file(out + "/league.md", md.str());
}

void flatten(const Json& j, const std::string& prefix, std::map<std::string, std::string>& outMap)
{
    if (j.is_object())
        for (auto it = j.begin(); it != j.end(); ++it) flatten(it.value(), prefix.empty() ? it.key() : prefix + "." + it.key(), outMap);
    else outMap[prefix] = j.dump();
}

void rules_report(const std::string& out, const LeagueReport& r, const DataDir& dir)
{
    std::ostringstream md;
    md << header(r, "Rules — the presets side by side");
    const auto presets = rule_presets(dir);
    std::vector<Rules> rules;
    for (const auto& p : presets) rules.push_back(load_rules(dir, p));
    md << "Every rule the sim must read (design Topic 1 #20). This league uses **" << r.state.league.rules.name << "**";
    if (r.state.league.rules.raw != load_rules(dir, r.state.league.rules.id).raw) md << " with configuration overrides";
    md << ". Rows in **bold** differ between presets. Sliders (realism, not rules) are the `sliders.` rows.\n\n";
    std::vector<std::map<std::string, std::string>> flat(rules.size());
    std::set<std::string> keys;
    for (std::size_t i = 0; i < rules.size(); ++i) {
        flatten(rules[i].raw, "", flat[i]);
        for (const auto& [k, v] : flat[i]) keys.insert(k);
    }
    md << "| Setting";
    for (const auto& x : rules) md << " | " << x.name;
    md << " |\n|---";
    for (std::size_t i = 0; i < rules.size(); ++i) md << "|---";
    md << "|\n";
    for (const auto& k : keys) {
        if (k == "id" || k == "name" || k == "description") continue;
        bool differ = false;
        for (std::size_t i = 1; i < rules.size(); ++i) differ = differ || flat[i][k] != flat[0][k];
        md << "| " << (differ ? "**" + k + "**" : k);
        for (std::size_t i = 0; i < rules.size(); ++i) md << " | " << (flat[i].count(k) ? flat[i][k] : "—");
        md << " |\n";
    }
    write_file(out + "/rules.md", md.str());
}

// ------------------------------------------------------------------ season
std::string seed_str(const Standings& S, const std::string& id)
{
    const int s = S.of(id).seed;
    return s ? " (" + std::to_string(s) + ")" : "";
}

void season_report(const std::string& outDir, const LeagueReport& rep)
{
    const League& L = rep.state.league;
    const SeasonResult& s = rep.season;
    std::ostringstream md;
    md << header(rep, L.name + " — " + std::to_string(s.season) + " season");
    md << "_**Placeholder results** (seeded, driven by roster strength and the home edge) until the 11v11 sim plays the games._\n\n";
    md << "**Champion: " << L.team(s.bracket.champion).fullName << "**\n\n## Standings\n\n";
    for (const auto& c : L.conferences) {
        md << "### " << c.name << " conference\n\n";
        for (const auto& did : c.divisions) {
            const auto& d = L.division(did);
            md << "**" << d.name << "**\n\n| # | Team | W-L-T | PF | PA | Diff | Div | Conf | Strength | Seed | Note |\n|---|---|---|---|---|---|---|---|---|---|---|\n";
            std::vector<const TeamRecord*> rows;
            for (const auto& t : d.teams) rows.push_back(&s.standings.of(t));
            std::sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->divRank < b->divRank; });
            for (const auto* r : rows)
                md << "| " << r->divRank << " | " << L.team(r->teamId).fullName << " | " << r->w << "-" << r->l << "-" << r->t << " | " << r->pf << " | " << r->pa
                   << " | " << (r->pf - r->pa > 0 ? "+" : "") << (r->pf - r->pa) << " | " << r->div_record() << " | " << r->confW << "-" << r->confL
                   << (r->confT ? "-" + std::to_string(r->confT) : "") << " | " << fixed1(s.strength.at(r->teamId)) << " | " << (r->seed ? std::to_string(r->seed) : "") << " | "
                   << r->divRankReason << " |\n";
            md << "\n";
        }
        md << "**Playoff seeds — and why**\n\n| Seed | Team | Record | Why |\n|---|---|---|---|\n";
        const auto& seeds = s.standings.seeds.at(c.id);
        for (std::size_t i = 0; i < seeds.size(); ++i) {
            const auto& r = s.standings.of(seeds[i]);
            md << "| " << i + 1 << " | " << L.team(r.teamId).fullName << " | " << r.record() << " | " << r.seedReason << " |\n";
        }
        md << "\n";
    }
    md << "## Playoffs\n\n| Round | Conference | Home | Score | Away | Winner |\n|---|---|---|---|---|---|\n";
    for (const auto& r : s.bracket.rounds)
        for (const auto& g : r.games)
            md << "| " << r.name << " | " << (r.conference.empty() ? (g.site.empty() ? "—" : g.site) : L.conference(r.conference).name) << " | "
               << L.team(g.home).fullName << seed_str(s.standings, g.home) << " | " << g.homeScore << "–" << g.awayScore << " | " << L.team(g.away).fullName
               << seed_str(s.standings, g.away) << " | " << L.team(g.winner).fullName << " |\n";
    md << "\n## Schedule check\n\n";
    const auto problems = check_schedule(L, s.schedule);
    md << "- Method: **" << s.schedule.method << "** (" << s.schedule.weeks << " weeks, " << s.schedule.games.size() << " games)\n";
    md << "- Rule check: " << (problems.empty() ? "**all rules met** (games per team, division twice, byes in the window, division games in the first and last two weeks, European road blocks, one Thursday a team, primetime cap)" : std::to_string(problems.size()) + " problem(s)") << "\n";
    for (const auto& p : problems) md << "  - " << p << "\n";
    int ta = 0, ties = 0, pts = 0;
    for (const auto& g : s.schedule.games) ta += g.transatlantic;
    for (const auto& g : s.results) { ties += g.homeScore == g.awayScore; pts += g.homeScore + g.awayScore; }
    md << "- Transatlantic games: " << ta << " · ties: " << ties << " · points per team-game: " << fixed1(pts / (2.0 * std::max<std::size_t>(1, s.results.size()))) << "\n";
    {
        // #132 Q5: the fairness report (no last season here: strength of schedule reads 0.5)
        const ScheduleFairness f = schedule_fairness(L, s.schedule, {});
        md << "- Fairness: rest differential " << f.restDiffMin << " to " << f.restDiffMax << " days · short weeks at most " << f.shortWeeksMax << " · primetime "
           << f.primetimeMin << "-" << f.primetimeMax << " a team · Thursday games at most " << f.thursdayMax << " · miles " << static_cast<int>(f.milesMean) << " a team (sd "
           << static_cast<int>(f.milesSd) << ") · " << f.flagged << " team(s) flagged\n";
        for (const auto& r : f.rows)
            if (!r.flags.empty()) {
                md << "  - " << L.team(r.team).fullName << ":";
                for (const auto& x : r.flags) md << " " << x << ";";
                md << "\n";
            }
    }
    md << "\nWeek-by-week schedule with scores: `schedule.csv`; standings: `standings.csv`.\n";
    write_file(outDir + "/season.md", md.str());

    std::ostringstream st;
    st << "team,conference,division,div_rank,w,l,t,pf,pa,div_record,seed,seed_reason,strength\n";
    for (const auto& r : s.standings.teams) {
        const auto& t = L.team(r.teamId);
        st << r.teamId << "," << t.conferenceId << "," << t.divisionId << "," << r.divRank << "," << r.w << "," << r.l << "," << r.t << "," << r.pf << "," << r.pa << ","
           << r.div_record() << "," << (r.seed ? std::to_string(r.seed) : "") << "," << csv(r.seedReason) << "," << fixed1(s.strength.at(r.teamId)) << "\n";
    }
    write_file(outDir + "/standings.csv", st.str());
    std::map<std::string, const GameResult*> res;
    for (const auto& g : s.results) res[g.gameId] = &g;
    std::ostringstream sc;
    sc << "game,week,home,away,home_score,away_score,travel_km,travel_tier,transatlantic,kind,slot\n";
    for (const auto& g : s.schedule.games)
        sc << g.id << "," << g.week << "," << g.home << "," << g.away << "," << res[g.id]->homeScore << "," << res[g.id]->awayScore << "," << g.travelKm << "," << g.travelTier
           << "," << (g.transatlantic ? "yes" : "no") << "," << g.kind << "," << g.slot << "\n";
    write_file(outDir + "/schedule.csv", sc.str());
}

// #2: a prospect's hidden rolls in words for the truth reports (no types)
std::string rolls_text(const Player& p)
{
    char buf[96];
    std::snprintf(buf, sizeof buf, "talent %+.1f / room %.0f / timing %.1f", p.talent, p.room, p.dials.timing);
    return buf;
}
std::string rolls_band(const Player& p)
{
    return p.room <= 3 ? "room 3 or less (flat)" : p.room < 10 ? "room 4-9" : p.room < 15 ? "room 10-14" : "room 15+ (good later)";
}
// ------------------------------------------------------------------ teams + staff
void team_reports(const std::string& outDir, const LeagueReport& r)
{
    const League& L = r.state.league;
    const PlayerDefs& d = r.playerDefs;
    for (const auto& t : L.teams) {
        std::ostringstream md;
        md << header(r, t.fullName);
        const auto& c = L.city(t.cityId);
        const auto& rec = r.season.standings.of(t.id);
        md << "_" << t.identity << "_\n\n";
        md << "- **Division:** " << L.conference(t.conferenceId).name << " " << L.division(t.divisionId).name << " · founded " << t.founded << " · rival: "
           << L.team(t.rivalId).fullName << "\n";
        md << "- **Stadium:** " << t.stadium.name << " (" << t.stadium.naming << " name) · " << t.stadium.roof << " · " << t.stadium.surface << " · "
           << t.stadium.capacity << " seats\n";
        md << "- **City:** " << c.name << ", " << c.country << " · UTC" << (c.utcOffset >= 0 ? "+" : "") << c.utcOffset << " · " << c.altitudeM << " m · " << c.climate
           << " · market " << c.market << " · tax " << c.tax << "\n";
        md << "- **" << r.season.season << ":** " << rec.record() << " (" << rec.pf << "–" << rec.pa << ")" << (rec.seed ? ", playoff seed " + std::to_string(rec.seed) : "")
           << " · roster strength " << fixed1(r.season.strength.at(t.id)) << "\n\n";
        md << "## Staff\n\n| Role | Name | Age | Fit for role (1–20) | Scout grade | Expertise | Personality |\n|---|---|---|---|---|---|---|\n";
        for (const auto& s : r.state.staff) {
            if (s.teamId != t.id) continue;
            std::string ex;
            for (const auto& e : s.expertise) ex += (ex.empty() ? "" : ", ") + e;
            md << "| " << s.role << (s.side.empty() ? "" : " (" + s.side + ")") << " | " << s.name() << " | " << s.age << " | " << fixed1(s.roleFit.at(s.role)) << " | "
               << s.scoutGrade << " | " << ex << " | " << derive_personality(d, s.personality) << " |\n";
        }
        const auto depth = depth_chart(r.state, t.id);
        auto row = [&](const Player* p) {
            md << "| " << p->group << " | " << p->bestRole << " | " << p->name() << " | " << p->age << " | " << p->overall << " | " << p->overallPotential << " | "
               << p->archetype << " | " << height(p->body.heightIn) << " / " << p->body.weightLb << " | " << p->personalityArchetype << " | " << hindsight_words(d, *p) << " | "
               << p->college << " |\n";
        };
        const char* cols = "| Group | Role | Name | Age | Ovr | Pot | Archetype | Ht / Wt | Personality | Hindsight | College |\n|---|---|---|---|---|---|---|---|---|---|---|\n";
        md << "\n## Roster (true ratings)\n\n" << cols;
        std::vector<const Player*> ps;
        for (const auto& g : d.groupOrder) {
            if (!depth.count(g)) continue;
            for (const Player* p : depth.at(g)) {
                if (p->status == Status::Roster) row(p);
                else ps.push_back(p);
            }
        }
        md << "\n## Practice squad\n\n" << cols;
        for (const Player* p : ps) row(p);
        write_file(outDir + "/teams/" + t.id + ".md", md.str());
    }
}

void staff_report(const std::string& outDir, const LeagueReport& r)
{
    const League& L = r.state.league;
    const StaffDefs& sd = r.staffDefs;
    std::ostringstream md;
    md << header(r, "Staff");
    md << "Every team's stage 4–5 staff (v1: head coach, coordinators, GM, director of player personnel, two college scouts, a pro scout). "
          "Ratings are 1–20 in four groups (Scouting, Coaching, Medical, Business); fit = (2 × primary + secondary) / 3 for the role (design P9b). "
          "Biases are hidden: no team knows its scouts' biases.\n\n";
    std::map<std::string, int> grades;
    for (const auto& s : r.state.staff)
        if (s.role.find("scout") != std::string::npos) grades[s.scoutGrade]++;
    md << "**Scout grades across the league:**";
    for (const char* g : {"Poor", "Average", "Good", "Great", "Elite"}) md << " " << g << " " << grades[g] << " ·";
    md << "\n\n";
    std::map<std::string, std::pair<int, int>> work; // scout -> weeks, players
    for (const auto& a : r.assignments) { work[a.scoutId].first += a.weeks; work[a.scoutId].second++; }
    for (const auto& t : L.teams) {
        md << "## " << t.fullName << "\n\n| Role | Name | Age | Fit | Best-fit role | Scout grade | Expertise | Hidden bias | Assigned |\n|---|---|---|---|---|---|---|---|---|\n";
        for (const auto& s : r.state.staff) {
            if (s.teamId != t.id) continue;
            std::string best;
            double bv = -1;
            for (const auto& role : sd.roleOrder)
                if (s.roleFit.at(role) > bv) { bv = s.roleFit.at(role); best = role; }
            std::string ex, bias;
            for (const auto& e : s.expertise) ex += (ex.empty() ? "" : ", ") + e;
            for (const auto& b : s.biases) bias += (bias.empty() ? "" : " + ") + b;
            md << "| " << s.role << " | " << s.name() << " | " << s.age << " | " << fixed1(s.roleFit.at(s.role)) << " | " << best << " | " << s.scoutGrade << " | " << ex << " | "
               << bias << " | " << (work.count(s.id) ? std::to_string(work[s.id].first) + " weeks, " + std::to_string(work[s.id].second) + " players" : "") << " |\n";
        }
        md << "\n";
    }
    write_file(outDir + "/staff.md", md.str());
}

// ------------------------------------------------------------------ draft: truth and scouting
void draft_class_report(const std::string& outDir, const LeagueReport& r)
{
    const PlayerDefs& d = r.playerDefs;
    std::vector<const Player*> ps = r.state.draft_class();
    std::stable_sort(ps.begin(), ps.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
    std::ostringstream md;
    md << header(r, std::to_string(r.state.season + 1) + " draft class — the truth");
    md << "_This report shows TRUE ratings and the HIDDEN development rolls (#2), which no team sees. What teams believe is in `draft-scouting.md`._\n\n";
    int intl = 0;
    std::map<std::string, int> groups, types, schools;
    for (const auto* p : ps) {
        intl += p->international;
        groups[p->group]++;
        types[rolls_band(*p)]++;
        schools[p->college == r.gen.internationalPathway ? "International pathway" : p->smallSchool ? "Small school" : "Top-level school"]++;
    }
    md << "**" << ps.size() << " prospects** · born abroad " << intl << " (" << fixed1(100.0 * intl / std::max<std::size_t>(1, ps.size())) << " %)\n\n";
    md << "## Guardrails\n\n| Check | Value | Allowed | Result |\n|---|---|---|---|\n";
    for (const auto& c : r.classChecks) md << "| " << c.check << " | " << c.value << " | " << c.min << " – " << c.max << " | " << (c.pass ? "pass" : "**FAIL**") << " |\n";
    md << "\n## True overall (one # = 2 prospects)\n\n```\n";
    for (int lo = 75; lo >= 35; lo -= 5) {
        int n = 0;
        for (const auto* p : ps) n += p->overall >= lo && p->overall < lo + 5;
        char buf[64];
        std::snprintf(buf, sizeof buf, "%2d-%2d %3d ", lo, lo + 4, n);
        md << buf << bar(n, 2) << "\n";
    }
    md << "```\n\n## By position group\n\n| Group | Prospects |\n|---|---|\n";
    for (const auto& g : d.groupOrder)
        if (groups.count(g)) md << "| " << g << " | " << groups[g] << " |\n";
    md << "\n## By room (hidden rolls, #2: no types)\n\n| Room | Prospects |\n|---|---|\n";
    for (const auto& [k, v] : types) md << "| " << k << " | " << v << " |\n";
    md << "\n## Schools\n\n";
    for (const auto& [k, v] : schools) md << "- " << k << ": " << v << "\n";
    md << "\n## Top 60 by true overall\n\n| # | Name | Pos | Age | Ht / Wt | College | Hometown | Ovr | Pot | Archetype | Rolls (talent / room / timing) | Personality | Hindsight |\n|---|---|---|---|---|---|---|---|---|---|---|---|---|\n";
    for (std::size_t i = 0; i < ps.size() && i < 60; ++i) {
        const Player& p = *ps[i];
        md << "| " << i + 1 << " | " << p.name() << " | " << p.bestRole << " | " << p.age << " | " << height(p.body.heightIn) << " / " << p.body.weightLb << " | " << p.college
           << " | " << p.hometown << " | " << p.overall << " | " << p.overallPotential << " | " << p.archetype << " | " << rolls_text(p) << " | " << p.personalityArchetype << " | " << hindsight_words(d, p) << " |\n";
    }
    md << "\nEvery prospect: `draft-class.csv`.\n";
    write_file(outDir + "/draft-class.md", md.str());

    std::ostringstream cs;
    cs << "id,name,group,role,age,height_in,weight_lb,college,hometown,country,overall,potential,archetype,talent,room,personality,hindsight\n";
    for (const auto* p : ps)
        cs << p->id << "," << csv(p->name()) << "," << p->group << "," << csv(p->bestRole) << "," << p->age << "," << p->body.heightIn << "," << p->body.weightLb << ","
           << csv(p->college) << "," << csv(p->hometown) << "," << csv(p->country) << "," << p->overall << "," << p->overallPotential << ","
           << csv(p->archetype) << "," << fixed1(p->talent) << "," << fixed1(p->room) << "," << csv(p->personalityArchetype) << "," << csv(hindsight_words(d, *p)) << "\n";
    write_file(outDir + "/draft-class.csv", cs.str());
}

void draft_scouting_report(const std::string& outDir, const LeagueReport& r)
{
    const PlayerDefs& d = r.playerDefs;
    const FogSettings& fs = r.fog;
    const League& L = r.state.league;
    std::ostringstream md;
    md << header(r, std::to_string(r.state.season + 1) + " draft — what the teams believe");
    md << "Teams never see the truth. Each team's scouts spend weeks on prospects (assignments in `staff.md`); the more a prospect is scouted, the more "
          "letters appear and the tighter the bands get. Poor scouts can be confidently wrong. The truth is shown next to each view for review only.\n\n";
    std::map<std::string, const Player*> byId;
    for (const Player* p : r.state.draft_class()) byId[p->id] = p;
    md << "## Public consensus board — top 40\n\n| Rank | Player | Pos | College | True ovr | True pot | Hidden rolls |\n|---|---|---|---|---|---|---|\n";
    for (std::size_t i = 0; i < r.publicBoard.size() && i < 40; ++i) {
        const Player* p = byId[r.publicBoard[i].playerId];
        md << "| " << r.publicBoard[i].rank << " | " << p->name() << " | " << p->bestRole << " | " << p->college << " | " << p->overall << " | " << p->overallPotential
           << " | " << rolls_text(*p) << " |\n";
    }
    std::map<std::string, int> pubRank;
    for (const auto& b : r.publicBoard) pubRank[b.playerId] = b.rank;
    std::map<std::string, std::string> staffName;
    for (const auto& s : r.state.staff) staffName[s.id] = s.name() + " (" + s.role + ", " + s.scoutGrade + ")";
    for (const auto& tk : r.knowledge) {
        if (!tk.full) continue;
        md << "\n## " << L.team(tk.teamId).fullName << " — director's board vs the consensus (⚑ = 25+ places apart)\n\n";
        md << "| Dir. | Cons. | Diff | Player | Pos | Scouted | Verdict | Overall band | Potential band | True ovr | True pot |\n|---|---|---|---|---|---|---|---|---|---|---|\n";
        std::map<std::string, const PlayerKnowledge*> k;
        for (const auto& e : tk.players) k[e.playerId] = &e;
        for (std::size_t i = 0; i < tk.directorBoard.size() && i < 40; ++i) {
            const auto& b = tk.directorBoard[i];
            const Player* p = byId[b.playerId];
            const PlayerKnowledge* e = k[b.playerId];
            const int diff = pubRank[b.playerId] - b.rank;
            md << "| " << b.rank << " | " << pubRank[b.playerId] << " | " << (diff > 0 ? "+" : "") << diff << (std::abs(diff) >= 25 ? " ⚑" : "") << " | " << p->name() << " | "
               << p->bestRole << " | " << e->pctScouted << " % | " << (e->verdict ? *e->verdict : "—") << " | "
               << (e->overallBand ? std::to_string(e->overallBand->first) + "–" + std::to_string(e->overallBand->second) : "?") << " | " << e->potentialBand.first << "–"
               << e->potentialBand.second << " | " << p->overall << " | " << p->overallPotential << " |\n";
        }
        struct Acc { int players = 0, letters = 0, within = 0, overallIn = 0, overallN = 0; };
        std::map<std::string, Acc> acc;
        for (const auto& e : tk.players) {
            auto it = byId.find(e.playerId);
            if (it == byId.end()) continue;
            Acc& a = acc[e.scoutId];
            a.players++;
            for (const auto& [i, l] : e.letters) {
                a.letters++;
                a.within += std::abs(fs.letter_index(l.grade) - fs.letter_index(fs.letter(it->second->ratings[static_cast<std::size_t>(i)]))) <= 1;
            }
            if (e.overallBand) { a.overallN++; a.overallIn += it->second->overall >= e.overallBand->first && it->second->overall <= e.overallBand->second; }
        }
        md << "\n**Scout accuracy on the class** (letters within one step of the truth; true overall inside the overall band)\n\n| Scout | Prospects led | Letters | Within one step | Overall inside band |\n|---|---|---|---|---|\n";
        for (const auto& [sid, a] : acc)
            md << "| " << (staffName.count(sid) ? staffName[sid] : sid) << " | " << a.players << " | " << a.letters << " | "
               << (a.letters ? fixed1(100.0 * a.within / a.letters) + " %" : "—") << " | " << (a.overallN ? fixed1(100.0 * a.overallIn / a.overallN) + " %" : "—") << " |\n";
    }
    write_file(outDir + "/draft-scouting.md", md.str());
}

// ------------------------------------------------------------------ development
void development_report(const std::string& outDir, const LeagueReport& rep)
{
    const League& L = rep.state.league;
    const SoakResult& r = rep.soak;
    std::ostringstream md;
    md << header(rep, "Development soak — " + std::to_string(r.seasons.size()) + " seasons");
    md << "_The whole league lives " << r.seasons.size() << " seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, "
       << "a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). " << r.tracked.size() - 1
       << " players are tracked (the first draft class + a roster sample), plus the guardrail test player._\n\n";
    int fails = 0;
    for (const auto& s : r.sanity) fails += !s.pass;
    md << "## Stat-sanity checks — " << (fails ? std::to_string(fails) + " FAILED" : "all pass") << "\n\n| Check | Value | Allowed | Result |\n|---|---|---|---|\n";
    for (const auto& s : r.sanity) md << "| " << s.check << " | " << s.value << " | " << s.min << " – " << s.max << " | " << (s.pass ? "pass" : "**FAIL**") << " |\n";
    md << "\n## The league season by season\n\n| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |\n|---|---|---|---|---|---|---|---|---|\n";
    for (const auto& s : r.perSeason)
        md << "| " << s.season << " | " << L.team(s.champion).fullName << " | " << s.meanOverall << " | " << s.meanAge << " | " << s.elite << " | " << s.retirements << " | " << s.leftLeague << " | "
           << s.drafted << " | " << s.released << " |\n";
    {
        const SoakReview& v = r.review;
        auto table = [&](const char* title, const char* what, const std::vector<SpreadRow>& rows, const char* keyName, bool meanIsTop32 = false) {
            md << "\n## " << title << "\n\n_" << what << "_\n\n| " << keyName << " | n | 10th pct | Median | 90th pct | Max | " << (meanIsTop32 ? "Top-32 mean" : "Mean") << " |\n|---|---|---|---|---|---|---|\n";
            for (const auto& x : rows) md << "| " << x.key << " | " << x.n << " | " << x.p10 << " | " << x.median << " | " << x.p90 << " | " << x.max << " | " << x.mean << " |\n";
        };
        table("Review: overall by position at the end", "Active roster players after the last season.", v.overallByGroup, "Group");
        table("Review: retirement ages", "Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below.", v.retirementAgeByGroup, "Group");
        table("Review: unsigned players leaving the league", "Free agents nobody signed who left (not retirements).", {v.leftLeagueAge}, "Who");
        table("Review: age at peak overall", "Tracked players followed for 6+ seasons: the age of their best overall.", v.peakAgeByGroup, "Group");
        table("Review: draft-class quality", "Each generated class (key = draft year). Top-32 mean = the first round's worth of talent.", v.draftClasses, "Draft year", true);
        md << "\nProspects with potential 85+ per class: ";
        for (std::size_t i = 0; i < v.draftClassHighPotential.size(); ++i) md << (i ? ", " : "") << v.draftClassHighPotential[i];
        md << "\n\n## Review: tiebreaker steps used\n\n_" << v.tiesDecided << " tied division places or seeds over the soak; the step that settled each._\n\n| Step | Times |\n|---|---|\n";
        std::vector<std::pair<int, std::string>> steps;
        for (const auto& [k, n] : v.tiebreakerSteps) steps.push_back({n, k});
        std::sort(steps.rbegin(), steps.rend());
        for (const auto& [n, k] : steps) md << "| " << k << " | " << n << " |\n";
    }
    md << "\n_Position ages (peak and peak end per area) are placeholders awaiting a tuning pass (Rob, 2026-11-17); the QB overall peak was moved to 30-32._\n";
    for (const auto& t : r.tracked) {
        if (!t.guardrail) continue;
        md << "\n## Early-decline guardrail — a 99-acceleration rookie (must be 97+ at 26)\n\n| Age | Acceleration | Physical | Technical | Mental | Overall |\n|---|---|---|---|---|---|\n";
        for (const auto& y : t.years)
            md << "| " << y.age << " | " << fixed1(y.acceleration ? *y.acceleration : 0.0) << " | " << fixed1(y.physical) << " | " << fixed1(y.technical) << " | " << fixed1(y.mental)
               << " | " << fixed1(y.overall) << " |\n";
    }
    std::map<int, std::vector<double>> ov, ph, te, me;
    for (const auto& t : r.tracked) {
        if (t.guardrail) continue;
        for (const auto& y : t.years)
            if (!y.retired) { ov[y.age].push_back(y.overall); ph[y.age].push_back(y.physical); te[y.age].push_back(y.technical); me[y.age].push_back(y.mental); }
    }
    auto med = [](std::vector<double> v) { std::sort(v.begin(), v.end()); return v.empty() ? 0.0 : v.size() % 2 ? v[v.size() / 2] : (v[v.size() / 2 - 1] + v[v.size() / 2]) / 2; };
    md << "\n## Tracked players: medians by age (physical should turn first, technical keep growing, mental hold longest)\n\n| Age | Players | Overall | Physical | Technical | Mental |\n|---|---|---|---|---|---|\n";
    for (const auto& [age, v] : ov)
        if (v.size() >= 5) md << "| " << age << " | " << v.size() << " | " << fixed1(med(v)) << " | " << fixed1(med(ph[age])) << " | " << fixed1(med(te[age])) << " | " << fixed1(med(me[age])) << " |\n";
    std::vector<std::pair<double, const SoakTracked*>> change;
    for (const auto& t : r.tracked)
        if (!t.guardrail && !t.years.back().retired) change.push_back({t.years.back().overall - t.years.front().overall, &t});
    std::sort(change.begin(), change.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    auto table = [&](const char* title, bool top) {
        md << "\n## " << title << "\n\n| Player | Group | Development archetype | Start | End | Change |\n|---|---|---|---|---|---|\n";
        for (int i = 0; i < 10 && i < static_cast<int>(change.size()); ++i) {
            const auto& [dd, t] = top ? change[static_cast<std::size_t>(i)] : change[change.size() - 1 - static_cast<std::size_t>(i)];
            md << "| " << t->name << " | " << t->group << " | " << t->developmentArchetype << " | " << fixed1(t->years.front().overall) << " (age " << t->years.front().age << ") | "
               << fixed1(t->years.back().overall) << " | " << (dd > 0 ? "+" : "") << fixed1(dd) << " |\n";
        }
    };
    table("Biggest risers (still active at the end)", true);
    table("Biggest fallers (still active at the end)", false);
    write_file(outDir + "/development.md", md.str());
}

// Draft-value tuning page (Rob, 2026-11-17): example prospects per position group with their value parts,
// and where each would rank with his group's shift moved by -2 / +2.
void draft_value_report(const std::string& outDir, const LeagueReport& r)
{
    const PlayerDefs& d = r.playerDefs;
    std::ostringstream md;
    md << header(r, "Draft value — tuning examples");
    md << "_Draft value = 0.6 × overall + 0.4 × potential + the position group's shift (`data/players/positions.json` → `draftValueShift`). "
          "Every board and the AI draft use it (GMs add their own small shift). For each group: the shift now, its 4 best prospects and one "
          "mid-class example, and where each would rank in the class if the shift were 2 lower or 2 higher. True numbers (the class is "
          "the snapshot's next draft)._\n\n";
    const auto cls = r.state.draft_class();
    auto value_with = [&](const Player& p, double shift) { return 0.6 * p.overall + 0.4 * p.potential(d) + shift; };
    auto rank_with = [&](const Player& who, double whoShift) {
        int rank = 1;
        const double mine = value_with(who, whoShift);
        for (const Player* q : cls)
            if (q != &who && value_with(*q, q->group == who.group ? whoShift : d.group(q->group).draftValueShift) > mine) ++rank;
        return rank;
    };
    for (const auto& g : d.groupOrder) {
        const double shift = d.group(g).draftValueShift;
        std::vector<const Player*> v;
        for (const Player* p : cls)
            if (p->group == g) v.push_back(p);
        if (v.empty()) continue;
        std::sort(v.begin(), v.end(), [&](const Player* a, const Player* b) { return value_with(*a, shift) > value_with(*b, shift); });
        md << "## " << d.group(g).label << " — shift " << shift << "\n\n| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at " << shift - 2
           << " | Rank at " << shift + 2 << " |\n|---|---|---|---|---|---|---|---|---|---|\n";
        std::vector<const Player*> show(v.begin(), v.begin() + std::min<std::size_t>(4, v.size()));
        if (v.size() > 8) show.push_back(v[v.size() / 2]);
        for (const Player* p : show) {
            char buf[256];
            std::snprintf(buf, sizeof buf, "| %s | %s | %d | %d | %.1f | %+.0f | %.1f | %d | %d | %d |\n", p->name().c_str(), p->bestRole.c_str(), p->overall, p->potential(d),
                          0.6 * p->overall + 0.4 * p->potential(d), shift, value_with(*p, shift), rank_with(*p, shift), rank_with(*p, shift - 2), rank_with(*p, shift + 2));
            md << buf;
        }
        md << "\n";
    }
    write_file(outDir + "/draft-value.md", md.str());
}

void readme(const std::string& outDir, const LeagueReport& r, bool viewer)
{
    std::ostringstream md;
    md << header(r, "Reports");
    md << "Everything here is written by one command (seed " << r.state.seed << ", configuration `" << r.state.league.configId << "`):\n\n```\n"
       << "build\\all\\tools\\league\\Release\\league.exe --out docs\\reports --seed " << r.state.seed << " --config " << r.state.league.configId
       << " --fog-teams " << r.fullFogTeams.size() << "\n```\n\n";
    if (viewer) md << "**Start with the viewer:** double-click `index.html` (no server, no internet). Open the **Fog** tab first.\n\n";
    md << "| File | What it shows |\n|---|---|\n"
       << "| `index.html` | The report viewer: league map, schedule grid, standings + bracket, teams, player cards, draft charts and boards, the fog overlay (truth vs what a team believes), development curves, staff |\n"
       << "| `league.md` | Teams, alignment, cities, stadiums, travel tiers |\n"
       << "| `rules.md` | Classic pro and Modern pro presets side by side |\n"
       << "| `season.md`, `standings.csv`, `schedule.csv` | The " << r.season.season << " season: standings with tiebreaker notes, seeds and why, bracket, schedule check |\n"
       << "| `teams/<ID>.md` | One page per team: identity, stadium, staff, roster with true ratings |\n"
       << "| `staff.md` | Every team's staff, fits, scout grades, hidden biases, scouting workload |\n"
       << "| `draft-class.md`, `draft-class.csv` | The next draft class — the truth, guardrails, hidden prospect types |\n"
       << "| `draft-scouting.md` | The public board and the full-fog teams' boards and scout accuracy |\n"
       << "| `development.md` | The " << r.soak.seasons.size() << "-season development soak and its stat-sanity checks |\n"
       << "| `json/` | The data behind the viewer (contract: `json/SCHEMA.md`) |\n"
       << "| `screenshots/` | One screenshot per viewer tab (from `check_viewer.py --shots`) |\n\n"
       << "Full-detail fog teams in this run:";
    for (const auto& t : r.fullFogTeams) md << " " << r.state.league.team(t).fullName << " ·";
    md << "\n";
    write_file(outDir + "/README.md", md.str());
}

} // namespace

void write_all_reports(const std::string& outDir, const LeagueReport& r, const DataDir& dir, bool viewer)
{
    draft_value_report(outDir, r);
    readme(outDir, r, viewer);
    league_report(outDir, r);
    rules_report(outDir, r, dir);
    season_report(outDir, r);
    team_reports(outDir, r);
    staff_report(outDir, r);
    draft_class_report(outDir, r);
    draft_scouting_report(outDir, r);
    development_report(outDir, r);
}

} // namespace freport
