// League's pages (plan step 6, batch 4): Standings, Schedule and results, Stats, Advanced, News. Moved from the UI
// prototype's screens (tools/proto: standings_screen, schedule, dh_stats, dh_advanced, news).

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <set>
#include <tuple>

#include "footballmgmt/analytics.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/standings.h"
#include "pages_stats.h"

namespace fmgmt::ui::pg {

// The standings by conference and division (compact: your division only, record and pct), then the playoffs.
void standings_blocks(const GameSession& s, Page& p, bool compact)
{
    const World& w = s.w();
    const std::string me = s.team();
    const Standings st = s.standings_now();
    for (const auto& conf : w.L.conferences) {
        if (!compact) p.blocks.push_back(text_block(conf.name, {}));
        for (const auto& div : w.L.divisions) {
            if (div.conferenceId != conf.id) continue;
            if (compact && std::find(div.teams.begin(), div.teams.end(), me) == div.teams.end()) continue;
            Block t = table_block("", {col(div.name, compact ? 260.f : 320.f), col("W-L-T", 90, true), col("Pct", 80, true)});
            if (!compact)
                for (const char* c : {"PF", "PA", "Div", "Conf", "Seed"}) t.cols.push_back(col(c, 80, true));
            std::vector<const TeamRecord*> rows;
            for (const auto& r : st.teams)
                if (std::find(div.teams.begin(), div.teams.end(), r.teamId) != div.teams.end()) rows.push_back(&r);
            std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->divRank && b->divRank ? a->divRank < b->divRank : a->pct() > b->pct(); });
            for (const TeamRecord* r : rows) {
                const bool mine = r->teamId == me;
                std::vector<Cell> row{cell(team_name(w, r->teamId), mine ? Tone::Accent : Tone::Plain, mine), cell(fmt("%d-%d-%d", r->w, r->l, r->t)), cell(fmt("%.3f", r->pct()))};
                if (!compact) {
                    row.push_back(cell(std::to_string(r->pf)));
                    row.push_back(cell(std::to_string(r->pa)));
                    row.push_back(cell(fmt("%d-%d", r->divW, r->divL)));
                    row.push_back(cell(fmt("%d-%d", r->confW, r->confL)));
                    row.push_back(cell(r->seed ? std::to_string(r->seed) : ""));
                }
                for (auto& c : row) c.mark = mine;
                t.rows.push_back(row);
            }
            p.blocks.push_back(t);
        }
    }
    if (!compact && !w.history.empty() && w.history.back().season == w.year.season && w.history.back().complete) {
        const auto& b = w.history.back().bracket;
        Block t = text_block("Playoffs", {});
        for (const auto& r : b.rounds) {
            t.text.push_back(span(r.name, Tone::Accent, true));
            for (const auto& g : r.games) t.text.push_back(span(fmt("%s %d at %s %d", team_name(w, g.away).c_str(), g.awayScore, team_name(w, g.home).c_str(), g.homeScore)));
        }
        if (!b.champion.empty()) t.text.push_back(span("Champion: " + team_name(w, b.champion), Tone::Accent, true));
        p.blocks.push_back(t);
    }
}

bool league_page(const GameSession&, Page&, const PageArgs&) { return false; }

bool league_act(GameSession&, const std::string&, const std::vector<std::string>&, std::string&) { return false; }

} // namespace fmgmt::ui::pg
