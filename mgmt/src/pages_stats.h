#pragma once

// The stat tables (box scores, the league's stats): sections of a stat line and their columns, as the prototype has
// them (tools/proto). Private to management's pages.

#include <algorithm>
#include <string>
#include <vector>

#include "footballsim/game.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

inline double passer_rating(const fsim::StatLine& l)
{
    if (l.pass_att <= 0) return 0;
    const double att = l.pass_att;
    auto c = [](double v) { return std::clamp(v, 0.0, 2.375); };
    const double a = c((l.completions / att - 0.3) * 5), b = c((l.pass_yards / att - 3) * 0.25), t = c(l.pass_td / att * 20), i = c(2.375 - l.ints_thrown / att * 25);
    return (a + b + t + i) / 6 * 100;
}

inline std::string per(int n, int d) { return d > 0 ? fmt("%.1f", static_cast<double>(n) / d) : "-"; }

// One column of a stat table: its heading and its value from a stat line.
struct StatCol {
    const char* head;
    std::string (*value)(const fsim::StatLine&);
};
// A box-score section: who's in it, how they're ordered, its columns.
struct StatCat {
    const char* name;
    bool (*has)(const fsim::StatLine&);
    int (*key)(const fsim::StatLine&);
    std::vector<StatCol> cols;
};

inline std::string n_(int v) { return std::to_string(v); }

inline const std::vector<StatCat>& stat_cats()
{
    static const std::vector<StatCat> cats = {
        {"Passing", [](const fsim::StatLine& l) { return l.pass_att > 0; }, [](const fsim::StatLine& l) { return l.pass_yards; },
         {{"C/ATT", [](const fsim::StatLine& l) { return fmt("%d/%d", l.completions, l.pass_att); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.pass_yards); }},
          {"Y/A", [](const fsim::StatLine& l) { return per(l.pass_yards, l.pass_att); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.pass_td); }},
          {"INT", [](const fsim::StatLine& l) { return n_(l.ints_thrown); }},
          {"SCK", [](const fsim::StatLine& l) { return fmt("%d-%d", l.sacked, l.sack_yards); }},
          {"RTG", [](const fsim::StatLine& l) { return fmt("%.1f", passer_rating(l)); }}}},
        {"Rushing", [](const fsim::StatLine& l) { return l.rush_att > 0; }, [](const fsim::StatLine& l) { return l.rush_yards; },
         {{"CAR", [](const fsim::StatLine& l) { return n_(l.rush_att); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.rush_yards); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.rush_yards, l.rush_att); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.rush_td); }},
          {"FUM", [](const fsim::StatLine& l) { return n_(l.fumbles_lost); }}}},
        {"Receiving", [](const fsim::StatLine& l) { return l.targets > 0 || l.receptions > 0; }, [](const fsim::StatLine& l) { return l.rec_yards; },
         {{"REC", [](const fsim::StatLine& l) { return n_(l.receptions); }},
          {"TGT", [](const fsim::StatLine& l) { return n_(l.targets); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.rec_yards); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.rec_yards, l.receptions); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.rec_td); }}}},
        {"Defence", [](const fsim::StatLine& l) { return l.tackles + l.assists + l.sacks + l.interceptions + l.pass_breakups + l.forced_fumbles + l.pressures > 0; },
         [](const fsim::StatLine& l) { return 2 * l.tackles + l.assists + 6 * l.sacks + 8 * l.interceptions; },
         {{"TKL", [](const fsim::StatLine& l) { return n_(l.tackles); }},
          {"AST", [](const fsim::StatLine& l) { return n_(l.assists); }},
          {"SCK", [](const fsim::StatLine& l) { return n_(l.sacks); }},
          {"PRS", [](const fsim::StatLine& l) { return n_(l.pressures); }},
          {"PD", [](const fsim::StatLine& l) { return n_(l.pass_breakups); }},
          {"INT", [](const fsim::StatLine& l) { return n_(l.interceptions); }},
          {"FF", [](const fsim::StatLine& l) { return n_(l.forced_fumbles); }},
          {"MISS", [](const fsim::StatLine& l) { return n_(l.missed_tackles); }}}},
        {"Kicking", [](const fsim::StatLine& l) { return l.fg_att + l.xp_att > 0; }, [](const fsim::StatLine& l) { return 3 * l.fg_made + l.xp_made; },
         {{"FG", [](const fsim::StatLine& l) { return fmt("%d/%d", l.fg_made, l.fg_att); }},
          {"50+", [](const fsim::StatLine& l) { return fmt("%d/%d", l.fg_made_by[4], l.fg_att_by[4]); }},
          {"LNG", [](const fsim::StatLine& l) { return n_(l.fg_long); }},
          {"XP", [](const fsim::StatLine& l) { return fmt("%d/%d", l.xp_made, l.xp_att); }},
          {"PTS", [](const fsim::StatLine& l) { return n_(3 * l.fg_made + l.xp_made); }}}},
        {"Punting", [](const fsim::StatLine& l) { return l.punts > 0; }, [](const fsim::StatLine& l) { return l.punt_yards; },
         {{"NO", [](const fsim::StatLine& l) { return n_(l.punts); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.punt_yards, l.punts); }},
          {"NET", [](const fsim::StatLine& l) { return per(l.punt_net, l.punts); }},
          {"LNG", [](const fsim::StatLine& l) { return n_(l.punt_long); }},
          {"IN20", [](const fsim::StatLine& l) { return n_(l.punts_in20); }},
          {"TB", [](const fsim::StatLine& l) { return n_(l.punt_touchbacks); }}}},
        {"Returns", [](const fsim::StatLine& l) { return l.kick_ret + l.punt_ret + l.fair_catches > 0; },
         [](const fsim::StatLine& l) { return l.kick_ret_yards + l.punt_ret_yards; },
         {{"KR", [](const fsim::StatLine& l) { return n_(l.kick_ret); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.kick_ret_yards); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.kick_ret_td); }},
          {"PR", [](const fsim::StatLine& l) { return n_(l.punt_ret); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.punt_ret_yards); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.punt_ret_td); }},
          {"FC", [](const fsim::StatLine& l) { return n_(l.fair_catches); }}}},
    };
    return cats;
}

// A league leaders category: its value (x10 for one decimal) and who qualifies (a share of the most of that count).
struct LeaderCat {
    const char* name;
    double (*value)(const fsim::StatLine&);
    int (*volume)(const fsim::StatLine&); // nullptr: everyone with any
    bool decimal = false;
};

inline const std::vector<LeaderCat>& leader_cats()
{
    static const std::vector<LeaderCat> cats = {
        {"Passing yards", [](const fsim::StatLine& l) { return double(l.pass_yards); }, nullptr},
        {"Passing touchdowns", [](const fsim::StatLine& l) { return double(l.pass_td); }, nullptr},
        {"Passer rating", [](const fsim::StatLine& l) { return passer_rating(l); }, [](const fsim::StatLine& l) { return l.pass_att; }, true},
        {"Rushing yards", [](const fsim::StatLine& l) { return double(l.rush_yards); }, nullptr},
        {"Rushing touchdowns", [](const fsim::StatLine& l) { return double(l.rush_td); }, nullptr},
        {"Yards a carry", [](const fsim::StatLine& l) { return l.rush_att ? double(l.rush_yards) / l.rush_att : 0.0; }, [](const fsim::StatLine& l) { return l.rush_att; }, true},
        {"Receiving yards", [](const fsim::StatLine& l) { return double(l.rec_yards); }, nullptr},
        {"Receptions", [](const fsim::StatLine& l) { return double(l.receptions); }, nullptr},
        {"Receiving touchdowns", [](const fsim::StatLine& l) { return double(l.rec_td); }, nullptr},
        {"Tackles (solo + assists)", [](const fsim::StatLine& l) { return double(l.tackles + l.assists); }, nullptr},
        {"Sacks", [](const fsim::StatLine& l) { return double(l.sacks); }, nullptr},
        {"Interceptions", [](const fsim::StatLine& l) { return double(l.interceptions); }, nullptr},
        {"Passes defended", [](const fsim::StatLine& l) { return double(l.pass_breakups + l.interceptions); }, nullptr},
        {"Field goals made", [](const fsim::StatLine& l) { return double(l.fg_made); }, nullptr},
        {"Net punting average", [](const fsim::StatLine& l) { return l.punts ? double(l.punt_net) / l.punts : 0.0; }, [](const fsim::StatLine& l) { return l.punts; }, true},
        {"Return yards", [](const fsim::StatLine& l) { return double(l.kick_ret_yards + l.punt_ret_yards); }, nullptr},
    };
    return cats;
}

// One row of a stat table: a label (or a player link) and his line.
struct StatRow {
    std::string label, playerId;
    fsim::StatLine line;
};


// One section's table: rows (a player, or a label) with the section's columns; sorted by its key when asked.
inline Block stat_block(const World& w, const StatCat& c, std::vector<StatRow> rows, bool sortByKey, std::size_t maxRows)
{
    rows.erase(std::remove_if(rows.begin(), rows.end(), [&](const StatRow& r) { return !c.has(r.line); }), rows.end());
    if (sortByKey) std::stable_sort(rows.begin(), rows.end(), [&](const StatRow& a, const StatRow& b) { return c.key(a.line) > c.key(b.line); });
    if (maxRows && rows.size() > maxRows) rows.resize(maxRows);
    Block b = table_block("", {col(c.name, 0)});
    for (const auto& k : c.cols) b.cols.push_back(col(k.head, 62, true));
    for (const auto& r : rows) {
        std::vector<Cell> row;
        if (!r.playerId.empty()) row.push_back(player_cell(w, r.playerId, true, r.label));
        else row.push_back(cell(r.label));
        for (const auto& k : c.cols) row.push_back(cell(k.value(r.line)));
        b.rows.push_back(row);
    }
    return b;
}

} // namespace fmgmt::ui::pg
