#include "reports.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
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

} // namespace freport
