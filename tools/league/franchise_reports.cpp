#include "franchise_reports.h"

#include <algorithm>
#include <map>
#include <sstream>

#include "footballmgmt/roster.h"
#include "reports.h"

namespace freport {

using namespace fmgmt;

namespace {

std::string fheader(const World& w, const FranchiseRun& run, const std::string& title)
{
    std::ostringstream md;
    md << "# " << title << "\n\n_" << w.L.name << " · configuration `" << run.config << "` · seed " << run.seed << " · " << run.years
       << " league year(s) simulated day by day, " << (w.history.empty() ? w.year.season : w.history.front().season) << "–" << (w.history.empty() ? w.year.season : w.history.back().season)
       << " · as of " << date_label(w.today) << " · written by `league.exe` (tools/league)._\n\n";
    return md.str();
}

std::string name_of(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    return p ? p->name() : id;
}

void roster_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "Roster rules and moves");
    md << "_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the "
          "cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), "
          "IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft "
          "stand in until the health model (MG26) and the real draft (MG19)._\n\n";
    // transactions by kind and season
    std::map<std::string, std::map<int, int>> byKind;
    std::vector<int> seasons;
    for (const auto& s : w.history) seasons.push_back(s.season);
    auto season_of = [&](int day) {
        int s = seasons.empty() ? w.year.season : seasons.front();
        for (int x : seasons)
            if (day >= day_number(x, 3, 1)) s = x;
        return s;
    };
    for (const auto& t : w.log)
        if (t.kind != "event") byKind[t.kind][season_of(t.day)]++;
    md << "## Transactions by kind\n\n| Kind |";
    for (int s : seasons) md << " " << s << " |";
    md << "\n|---|";
    for (std::size_t i = 0; i < seasons.size(); ++i) md << "---|";
    md << "\n";
    for (const auto& [k, m] : byKind) {
        md << "| " << k << " |";
        for (int s : seasons) md << " " << (m.count(s) ? m.at(s) : 0) << " |";
        md << "\n";
    }
    md << "\n## Rosters now\n\n| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |\n|---|---|---|---|---|---|\n";
    for (const auto& t : w.L.teams) {
        int prot = 0, ir = 0, other = 0;
        for (const Player* p : w.on_team(t.id, Status::PracticeSquad)) prot += w.files.at(p->id).psProtected;
        for (const Player* p : w.on_team(t.id, Status::Reserve)) (w.files.at(p->id).reserve == Reserve::IR ? ir : other)++;
        md << "| " << t.fullName << " | " << w.count(t.id, Status::Roster) << " | " << w.count(t.id, Status::PracticeSquad) << " (" << prot << ") | " << ir << " | "
           << other << " | " << w.teams.at(t.id).irReturnsUsed << " |\n";
    }
    // the last 40 moves of the first team, as a sample
    const std::string team = w.L.teams.front().id;
    md << "\n## Sample: the last 40 moves of the " << w.L.teams.front().fullName << "\n\n| Date | Move | Player | Detail |\n|---|---|---|---|\n";
    std::vector<const Transaction*> mine;
    for (const auto& t : w.log)
        if (t.teamId == team && t.kind != "event") mine.push_back(&t);
    for (std::size_t i = mine.size() > 40 ? mine.size() - 40 : 0; i < mine.size(); ++i)
        md << "| " << date_label(mine[i]->day) << " | " << mine[i]->kind << " | " << name_of(w, mine[i]->playerId) << " | " << mine[i]->detail
           << (mine[i]->otherTeamId.empty() ? "" : " (" + mine[i]->otherTeamId + ")") << " |\n";
    md << "\nThe full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.\n";
    write_file(outDir + "/franchise/rosters.md", md.str());
}

} // namespace

void write_franchise_reports(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    roster_report(outDir, w, run);
    std::ostringstream md;
    md << fheader(w, run, "Franchise reports (Topics 3–6)");
    md << "| Report | What it shows |\n|---|---|\n";
    md << "| [rosters.md](rosters.md) | Roster rules: transactions by kind and season, every team's lists now, a sample log |\n";
    md << "\nSeasons played:\n\n| Season | Champion |\n|---|---|\n";
    for (const auto& s : w.history) md << "| " << s.season << " | " << w.L.team(s.bracket.champion).fullName << " |\n";
    write_file(outDir + "/franchise/README.md", md.str());
}

} // namespace freport
