#include "reports.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <map>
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

std::string seed_str(const Standings& S, const std::string& id)
{
    const int s = S.of(id).seed;
    return s ? " (" + std::to_string(s) + ")" : "";
}

} // namespace

void write_season_report(const std::string& outDir, const League& L, const SeasonResult& s, std::uint64_t seed)
{
    std::ostringstream md;
    md << "# " << L.name << " — " << s.season << " season\n\n";
    md << "_Configuration `" << L.configId << "` · seed " << seed << " · **placeholder results** (seeded, driven by team strength "
       << "and the home edge) until the 11v11 sim plays the games._\n\n";
    md << "**Champion: " << L.team(s.bracket.champion).fullName << "**\n\n";

    md << "## Standings\n\n";
    for (const auto& c : L.conferences) {
        md << "### " << c.name << " conference\n\n";
        for (const auto& did : c.divisions) {
            const auto& d = L.division(did);
            md << "**" << d.name << "**\n\n| # | Team | W-L-T | PF | PA | Diff | Div | Conf | Seed | Note |\n|---|---|---|---|---|---|---|---|---|---|\n";
            std::vector<const TeamRecord*> rows;
            for (const auto& t : d.teams) rows.push_back(&s.standings.of(t));
            std::sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->divRank < b->divRank; });
            for (const auto* r : rows) {
                md << "| " << r->divRank << " | " << L.team(r->teamId).fullName << " | " << r->w << "-" << r->l << "-" << r->t << " | " << r->pf << " | " << r->pa
                   << " | " << (r->pf - r->pa > 0 ? "+" : "") << (r->pf - r->pa) << " | " << r->div_record() << " | " << r->confW << "-" << r->confL
                   << (r->confT ? "-" + std::to_string(r->confT) : "") << " | " << (r->seed ? std::to_string(r->seed) : "") << " | " << r->divRankReason << " |\n";
            }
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
    md << "- Rule check: " << (problems.empty() ? "**all rules met** (games per team, division twice, byes in the window, no back-to-back transatlantic trips)" : std::to_string(problems.size()) + " problem(s)") << "\n";
    for (const auto& p : problems) md << "  - " << p << "\n";
    int ta = 0, ties = 0;
    for (const auto& g : s.schedule.games) ta += g.transatlantic;
    for (const auto& g : s.results) ties += g.homeScore == g.awayScore;
    md << "- Transatlantic games: " << ta << " · ties: " << ties << "\n";
    md << "\nFull week-by-week schedule: `schedule.csv`; standings: `standings.csv`.\n";
    write_file(outDir + "/season.md", md.str());

    std::ostringstream st;
    st << "team,conference,division,div_rank,w,l,t,pf,pa,div_record,seed,seed_reason,strength\n";
    for (const auto& r : s.standings.teams) {
        const auto& t = L.team(r.teamId);
        std::string why = r.seedReason;
        std::replace(why.begin(), why.end(), '"', '\'');
        st << r.teamId << "," << t.conferenceId << "," << t.divisionId << "," << r.divRank << "," << r.w << "," << r.l << "," << r.t << "," << r.pf << "," << r.pa
           << "," << r.div_record() << "," << (r.seed ? std::to_string(r.seed) : "") << ",\"" << why << "\"," << round1(s.strength.count(r.teamId) ? s.strength.at(r.teamId) : 0.0) << "\n";
    }
    write_file(outDir + "/standings.csv", st.str());

    std::ostringstream sc;
    sc << "game,week,home,away,home_score,away_score,travel_km,travel_tier,transatlantic,kind\n";
    for (std::size_t i = 0; i < s.schedule.games.size(); ++i) {
        const auto& g = s.schedule.games[i];
        int hs = 0, as = 0;
        for (const auto& r : s.results)
            if (r.gameId == g.id) { hs = r.homeScore; as = r.awayScore; }
        sc << g.id << "," << g.week << "," << g.home << "," << g.away << "," << hs << "," << as << "," << g.travelKm << "," << g.travelTier << ","
           << (g.transatlantic ? "yes" : "no") << "," << g.kind << "\n";
    }
    write_file(outDir + "/schedule.csv", sc.str());
}

namespace {

std::string csv(std::string s)
{
    std::replace(s.begin(), s.end(), '"', '\'');
    return "\"" + s + "\"";
}

std::string bar(int n, int scale)
{
    return std::string(static_cast<std::size_t>(std::max(0, (n + scale - 1) / scale)), '#');
}

} // namespace

void write_draft_report(const std::string& outDir, const PlayerDefs& d, const std::vector<Player>& cls,
                        const std::vector<GuardrailCheck>& checks, int draftYear, std::uint64_t seed)
{
    std::vector<const Player*> ps;
    for (const auto& p : cls) ps.push_back(&p);
    std::stable_sort(ps.begin(), ps.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
    const int pot = d.hidden_index("potential");
    std::ostringstream md;
    md << "# " << draftYear << " draft class — the truth\n\n";
    md << "_Seed " << seed << ". This report shows TRUE ratings and the HIDDEN prospect type, which no team sees. "
       << "Scouting views (letters, bands, boards) are in `draft-scouting.md` once scouting runs._\n\n";
    int intl = 0;
    std::map<std::string, int> groups, profiles, types, colleges;
    for (const auto* p : ps) {
        intl += p->international;
        groups[p->group]++;
        profiles[p->prospectProfile]++;
        types[p->prospectProfile + " → " + p->prospectType]++;
        colleges[p->college == "International pathway" ? "International pathway" : p->smallSchool ? "Small school" : "Top-level school"]++;
    }
    md << "**" << ps.size() << " prospects** · international " << intl << " (" << (100 * intl / std::max<std::size_t>(1, ps.size())) << " %)\n\n";
    md << "## Guardrails\n\n| Check | Value | Allowed | Result |\n|---|---|---|---|\n";
    for (const auto& c : checks) md << "| " << c.check << " | " << c.value << " | " << c.min << " – " << c.max << " | " << (c.pass ? "pass" : "**FAIL**") << " |\n";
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
    md << "\n## By prospect type (hidden) — visible profile → type\n\n| Profile → type | Prospects |\n|---|---|\n";
    for (const auto& [k, v] : types) md << "| " << k << " | " << v << " |\n";
    md << "\n## Schools\n\n";
    for (const auto& [k, v] : colleges) md << "- " << k << ": " << v << "\n";
    md << "\n## Top 60 by true overall\n\n| # | Name | Pos | Age | Ht / Wt | College | Hometown | Ovr | Pot | Archetype | Profile → type | Personality | Development |\n|---|---|---|---|---|---|---|---|---|---|---|---|---|\n";
    for (std::size_t i = 0; i < ps.size() && i < 60; ++i) {
        const Player& p = *ps[i];
        md << "| " << i + 1 << " | " << p.name() << " | " << p.bestRole << " | " << p.age << " | " << p.body.heightIn / 12 << "'" << p.body.heightIn % 12 << "\" / " << p.body.weightLb
           << " | " << p.college << " | " << p.hometown << " | " << p.overall << " | " << p.hidden[static_cast<std::size_t>(pot)] << " | " << p.archetype << " | "
           << p.prospectProfile << " → " << p.prospectType << " | " << p.personalityArchetype << " | " << p.devArchetype << " |\n";
    }
    md << "\nEvery prospect: `draft-class.csv`.\n";
    write_file(outDir + "/draft-class.md", md.str());

    std::ostringstream cs;
    cs << "id,name,group,role,age,height_in,weight_lb,college,hometown,country,overall,potential,archetype,profile,type,personality,development\n";
    for (const auto* p : ps)
        cs << p->id << "," << csv(p->name()) << "," << p->group << "," << csv(p->bestRole) << "," << p->age << "," << p->body.heightIn << "," << p->body.weightLb << ","
           << csv(p->college) << "," << csv(p->hometown) << "," << csv(p->country) << "," << p->overall << "," << p->hidden[static_cast<std::size_t>(pot)] << ","
           << csv(p->archetype) << "," << csv(p->prospectProfile) << "," << csv(p->prospectType) << "," << csv(p->personalityArchetype) << "," << csv(p->devArchetype) << "\n";
    write_file(outDir + "/draft-class.csv", cs.str());
}

void write_development_report(const std::string& outDir, const League& L, const SoakResult& r, std::uint64_t seed)
{
    std::ostringstream md;
    md << "# Development soak — " << r.seasons.size() << " seasons\n\n";
    md << "_Seed " << seed << ", configuration `" << L.configId << "`. The whole league lives " << r.seasons.size()
       << " seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft "
       << "(worst record first, best available) and roster rebuilds (stand-ins for Topic 3). " << r.tracked.size() - 1
       << " players are tracked (the first draft class + a roster sample), plus the guardrail test player._\n\n";
    int fails = 0;
    for (const auto& s : r.sanity) fails += !s.pass;
    md << "## Stat-sanity checks — " << (fails ? std::to_string(fails) + " FAILED" : "all pass") << "\n\n| Check | Value | Allowed | Result |\n|---|---|---|---|\n";
    for (const auto& s : r.sanity) md << "| " << s.check << " | " << s.value << " | " << s.min << " – " << s.max << " | " << (s.pass ? "pass" : "**FAIL**") << " |\n";
    md << "\n## The league season by season\n\n| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Drafted | Released |\n|---|---|---|---|---|---|---|---|\n";
    for (const auto& s : r.perSeason)
        md << "| " << s.season << " | " << L.team(s.champion).fullName << " | " << s.meanOverall << " | " << s.meanAge << " | " << s.elite << " | " << s.retirements << " | " << s.drafted << " | " << s.released << " |\n";
    for (const auto& t : r.tracked) {
        if (!t.guardrail) continue;
        md << "\n## Early-decline guardrail — a 99-acceleration rookie (must be 97+ at 26)\n\n| Age | Acceleration | Physical | Technical | Mental | Overall |\n|---|---|---|---|---|---|\n";
        for (const auto& y : t.years) md << "| " << y.age << " | " << (y.acceleration ? *y.acceleration : 0.0) << " | " << y.physical << " | " << y.technical << " | " << y.mental << " | " << y.overall << " |\n";
    }
    // medians by age per area
    std::map<int, std::vector<double>> ov, ph, te, me;
    for (const auto& t : r.tracked) {
        if (t.guardrail) continue;
        for (const auto& y : t.years)
            if (!y.retired) { ov[y.age].push_back(y.overall); ph[y.age].push_back(y.physical); te[y.age].push_back(y.technical); me[y.age].push_back(y.mental); }
    }
    auto med = [](std::vector<double> v) { std::sort(v.begin(), v.end()); return v.empty() ? 0.0 : v.size() % 2 ? v[v.size() / 2] : (v[v.size() / 2 - 1] + v[v.size() / 2]) / 2; };
    md << "\n## Tracked players: medians by age (physical should turn first, technical keep growing, mental hold longest)\n\n| Age | Players | Overall | Physical | Technical | Mental |\n|---|---|---|---|---|---|\n";
    for (const auto& [age, v] : ov)
        if (v.size() >= 5) md << "| " << age << " | " << v.size() << " | " << round1(med(v)) << " | " << round1(med(ph[age])) << " | " << round1(med(te[age])) << " | " << round1(med(me[age])) << " |\n";
    // risers / fallers over the whole soak (players who never retired)
    std::vector<std::pair<double, const SoakTracked*>> change;
    for (const auto& t : r.tracked)
        if (!t.guardrail && !t.years.back().retired) change.push_back({t.years.back().overall - t.years.front().overall, &t});
    std::sort(change.begin(), change.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    auto table = [&](const char* title, bool top) {
        md << "\n## " << title << "\n\n| Player | Group | Development archetype | Start | End | Change |\n|---|---|---|---|---|---|\n";
        for (int i = 0; i < 10 && i < static_cast<int>(change.size()); ++i) {
            const auto& [d, t] = top ? change[static_cast<std::size_t>(i)] : change[change.size() - 1 - static_cast<std::size_t>(i)];
            md << "| " << t->name << " | " << t->group << " | " << t->developmentArchetype << " | " << t->years.front().overall << " (age " << t->years.front().age << ") | "
               << t->years.back().overall << " | " << (d > 0 ? "+" : "") << round1(d) << " |\n";
        }
    };
    table("Biggest risers (still active at the end)", true);
    table("Biggest fallers (still active at the end)", false);
    write_file(outDir + "/development.md", md.str());
}

} // namespace freport