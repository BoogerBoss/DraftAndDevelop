// M6 League > History, records and almanac (docs/design/09-ui-flow.md: the League row; 6c the team page's History
// tab; the Handbook note: "almanac" stays the League section's history and records). Tabs: Season by season (the
// champion, the final, the honours, the hall's class, the season in review #124), the Record book (single game, season,
// career; players and clubs), the Hall of Fame (#119: classes, the vote's finalists and ballots, the next ballot's
// cases), Clubs (a club's history: seasons, titles, playoff runs, coaches and GMs, its members, records and draft
// picks) and the Set history (what the league ships with). History is public: no rating pills, fogged or true.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>

#include "footballmgmt/almanac.h"
#include "footballmgmt/eras.h"
#include "footballmgmt/hall_of_fame.h"
#include "footballmgmt/season_review.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

Block muted_line(const std::string& t) { return text_block("", {span(t, Tone::Muted)}); }

std::string tname(const World& w, const std::string& id) { return id.empty() ? "-" : team_name(w, id); }

// A person's name as history shows it: no rating pill (history is public), a link to his page.
Cell who_cell(const World& w, const std::string& id, const std::string& after = "")
{
    Cell c = cell(id.empty() ? "-" : almanac_name(w, id) + (after.empty() ? "" : "  " + after));
    if (!id.empty() && id.rfind("seed:", 0) != 0) c.action = "go:People/Person?id=" + id;
    if (const Player* p = w.player(id)) c.group = p->group;
    return c;
}

std::string week_label(int week) { return week ? fmt("Week %d", week) : "Playoffs"; }

std::string num(double v) { return std::abs(v - std::round(v)) < 1e-6 ? fmt("%.0f", v) : fmt("%.1f", v); }

std::string route_label(const std::string& r) { return r == "player" ? "Player" : r == "coach" ? "Coach" : r == "contributor" ? "Contributor" : r; }

// ---- Season by season

// One season's review (#124) as cards: the tab row, the team picker on the first tab, each section's cards.
void review_blocks(const GameSession& s, Page& p, const PageArgs& a, int season)
{
    const World& w = s.w();
    const OJson r = season_review_view(w, season, arg(a, "rteam"));
    if (!r.is_object() || !r.contains("tabs")) return;
    p.blocks.push_back(text_block("The season in review", {span(r.value("title", std::string()), Tone::Accent, true)}));
    std::vector<std::string> labels;
    for (const auto& t : r.at("tabs")) labels.push_back(t.value("title", std::string()));
    if (labels.empty()) return;
    std::string tab = arg(a, "rtab", labels.front());
    if (std::find(labels.begin(), labels.end(), tab) == labels.end()) tab = labels.front();
    p.blocks.push_back(tabs("rtab", labels, tab));
    const bool first = tab == labels.front();
    if (first && r.contains("picker")) { // the team picker on the first tab (#124 Q6)
        const std::string cur = r.value("team", std::string());
        std::vector<Button> bs;
        for (const auto& t : r.at("picker")) {
            const std::string id = t.value("id", std::string());
            bs.push_back({id, "arg:rteam=" + id, id == cur});
        }
        p.blocks.push_back(buttons_block(bs));
    }
    for (const auto& t : r.at("tabs")) {
        if (t.value("title", std::string()) != tab) continue;
        for (const auto& sec : t.at("sections")) {
            Block b = table_block(sec.value("title", std::string()), {col("", 0)});
            b.header = false;
            if (sec.contains("note")) b.rows.push_back({cell(sec.value("note", std::string()), Tone::Muted)});
            for (const auto& c : sec.at("cards")) {
                Cell x;
                x.lines.push_back({c.value("title", std::string()), Tone::Accent, true});
                x.lines.push_back({c.value("blurb", std::string()), Tone::Plain});
                for (const auto& l : c.value("links", OJson::array())) {
                    const std::string kind = l.value("kind", std::string()), id = l.value("id", std::string());
                    if (kind == "player" || kind == "staff" || kind == "person") { x.action = "go:People/Person?id=" + id; break; }
                    if (kind == "team") { x.action = "arg:tab=Clubs;team=" + id; break; }
                }
                b.rows.push_back({x});
            }
            p.blocks.push_back(b);
        }
    }
}

void season_detail(const GameSession& s, Page& p, const PageArgs& a, const AlmanacSeason& x)
{
    const World& w = s.w();
    const SeasonResult* h = nullptr;
    for (const auto& r : w.history)
        if (r.season == x.season) h = &r;
    p.blocks.push_back(buttons_block({{"All seasons", "arg:season=;rtab=;rteam="}}));
    p.face = {{"All seasons", "arg:season=;rtab=;rteam="}};
    const std::string cup = w.L.championship.empty() ? "the title" : "the " + w.L.championship;
    Block head = text_block("", {span(fmt("%d: %s win %s", x.season, tname(w, x.champion).c_str(), cup.c_str()), Tone::Plain, true)});
    if (!x.runnerUp.empty()) head.text.push_back(span(fmt("Beat %s %s in the final.", tname(w, x.runnerUp).c_str(), x.finalScore.c_str()), Tone::Muted));
    p.blocks.push_back(head);
    if (h) {
        Block br = text_block("Playoffs", {}, 1);
        for (const auto& r : h->bracket.rounds) {
            br.text.push_back(span(r.name + (r.conference.empty() ? "" : " (" + w.L.conference(r.conference).name + ")"), Tone::Accent, true));
            for (const auto& g : r.games)
                br.text.push_back(span(fmt("%s %d at %s %d", tname(w, g.away).c_str(), g.awayScore, tname(w, g.home).c_str(), g.homeScore), g.winner == x.champion ? Tone::Plain : Tone::Muted));
        }
        p.blocks.push_back(br);
        p.side = 0.36f;
        // the final table: every club, best record first
        std::vector<const TeamRecord*> rows;
        for (const auto& r : h->standings.teams) rows.push_back(&r);
        std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->pct() != b->pct() ? a->pct() > b->pct() : a->pf - a->pa > b->pf - b->pa; });
        Block t = table_block("The final table", {col("Club", 0), col("W-L-T", 90, true), col("PF", 70, true), col("PA", 70, true), col("Seed", 60, true)});
        for (const TeamRecord* r : rows) {
            Cell c = cell(tname(w, r->teamId), r->teamId == x.champion ? Tone::Accent : Tone::Plain, r->teamId == x.champion);
            c.action = "arg:tab=Clubs;team=" + r->teamId;
            c.mark = r->teamId == s.team();
            t.rows.push_back({c, cell(fmt("%d-%d-%d", r->w, r->l, r->t)), cell(std::to_string(r->pf)), cell(std::to_string(r->pa)), cell(r->seed ? std::to_string(r->seed) : "")});
        }
        p.blocks.push_back(t);
    }
    // the honours: the All-League first team, Executive of the Year, the hall's class from the season's vote
    Block al = table_block("All-League, first team", {col("Pos", 70), col("Player", 0), col("Club", 220)});
    std::vector<std::string> ids = x.allLeague;
    std::stable_sort(ids.begin(), ids.end(), [&](const std::string& l, const std::string& r) {
        const Player* a = w.player(l);
        const Player* b = w.player(r);
        return (a ? a->group : "") < (b ? b->group : "");
    });
    for (const auto& id : ids) {
        std::string team;
        if (const auto f = w.files.find(id); f != w.files.end())
            if (const SeasonLine* l = f->second.line_of(x.season)) team = l->teamId;
        const Player* pl = w.player(id);
        al.rows.push_back({cell(pl ? pl->position : ""), who_cell(w, id), cell(tname(w, team))});
    }
    al.empty = "No All-League team was named.";
    p.blocks.push_back(al);
    Block aw = text_block("Awards", {});
    aw.text.push_back(span(x.execOfYear.empty() ? "Executive of the Year: not named." : "Executive of the Year: " + almanac_name(w, x.execOfYear)));
    aw.text.push_back(span(fmt("Pro Bowl: %d players picked.", x.proBowls), Tone::Muted));
    std::vector<std::string> cls;
    for (const auto& m : w.hall.members)
        if (m.voteSeason == x.season) cls.push_back(m.name);
    aw.text.push_back(span(cls.empty() ? "Hall of Fame: nobody elected in this season's vote." : "Hall of Fame class elected: " + [&] {
        std::string t;
        for (const auto& n : cls) t += (t.empty() ? "" : ", ") + n;
        return t;
    }()));
    p.blocks.push_back(aw);
    if (x.review) review_blocks(s, p, a, x.season);
    else p.blocks.push_back(muted_line("The season in review opens the day after the awards."));
}

void seasons_tab(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const auto list = almanac_seasons(w);
    if (list.empty()) {
        p.blocks.push_back(muted_line("No season has finished yet: each season's champion, honours and review join the almanac when it ends."));
        return;
    }
    const int pick = arg_int(a, "season", 0);
    for (const auto& x : list)
        if (x.season == pick) return season_detail(s, p, a, x);
    // the champions' roll: a club's titles in the save at a glance
    std::map<std::string, int> titles;
    for (const auto& x : list) titles[x.champion]++;
    Block t = table_block("Season by season", {col("Season", 80), col("Champion", 0), col("Final", 80, true), col("Runner-up", 0), col("Best record", 0),
                                               col("Executive of the Year", 0), col("Hall class", 90, true), col("", 90)});
    for (const auto& x : list) {
        Cell champ = cell(tname(w, x.champion) + (titles[x.champion] > 1 ? fmt("  (%d)", titles[x.champion]) : ""), x.champion == s.team() ? Tone::Accent : Tone::Plain, true);
        champ.action = "arg:tab=Clubs;team=" + x.champion;
        Cell open;
        open.buttons = {{"Open", fmt("arg:season=%d;rtab=;rteam=", x.season)}};
        t.rows.push_back({cell(std::to_string(x.season), Tone::Accent), champ, cell(x.finalScore), cell(tname(w, x.runnerUp)),
                          cell(tname(w, x.bestTeam) + "  " + x.bestRecord), who_cell(w, x.execOfYear), cell(x.hallClass ? std::to_string(x.hallClass) : "-"), open});
    }
    p.blocks.push_back(t);
    Block roll = table_block("Titles", {col("Club", 0), col("Titles", 80, true)}, 1);
    std::vector<std::pair<int, std::string>> v;
    for (const auto& [team, n] : titles) v.push_back({n, team});
    std::stable_sort(v.begin(), v.end(), [](const auto& l, const auto& r) { return l.first > r.first; });
    for (const auto& [n, team] : v) roll.rows.push_back({cell(tname(w, team)), cell(std::to_string(n))});
    p.blocks.push_back(roll);
    p.side = 0.26f;
}

// ---- the Record book

void record_book(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const bool clubs = arg(a, "who") == "clubs";
    std::string scope = arg(a, "scope", "season");
    if (scope != "game" && scope != "season" && scope != "career") scope = "season";
    const std::string team = arg(a, "rbteam");
    p.blocks.push_back(buttons_block({{"Players", "arg:who=;stat=", !clubs}, {"Clubs", "arg:who=clubs;stat=", clubs}}));
    p.blocks.push_back(buttons_block({{"Single game", "arg:scope=game", scope == "game"}, {"Season", "arg:scope=season", scope == "season"},
                                      {clubs ? "All time" : "Career", "arg:scope=career", scope == "career"},
                                      {"Your club only", team.empty() ? "arg:rbteam=" + s.team() : "arg:rbteam=", !team.empty()}}));
    if (clubs) {
        const auto marks = almanac_team_marks(w, scope, team);
        Block t = table_block("", {col("Record", 300), col("Value", 80, true), col("Club", 0), col(scope == "career" ? "Seasons" : "Season", 100), col(scope == "game" ? "Game" : "Record", 160)});
        for (const auto& m : marks)
            t.rows.push_back({cell(m.stat, Tone::Accent), cell(num(m.value), Tone::Plain, true), cell(tname(w, m.holder)),
                              cell(scope == "career" ? std::to_string(m.seasons) : std::to_string(m.season)),
                              cell(scope == "game" ? week_label(m.week) + " vs " + tname(w, m.opp) : m.opp, Tone::Muted)});
        t.empty = "No games finished yet.";
        p.blocks.push_back(t);
        p.blocks.push_back(muted_line("From the league's results since the save began (playoffs included in single games)."));
        return;
    }
    const auto& stats = almanac_stats();
    const int stat = arg_int(a, "stat", -1);
    if (stat >= 0 && stat < static_cast<int>(stats.size())) {
        p.blocks.push_back(buttons_block({{"Every record", "arg:stat="}}));
        p.face = {{"Every record", "arg:stat="}};
        const auto marks = almanac_player_marks(w, scope, stat, team, 10);
        Block t = table_block(stats[static_cast<std::size_t>(stat)].name, {col("#", 40, true), col("Value", 80, true), col("Player", 0), col("Club", 200), col(scope == "career" ? "Seasons" : "Season", 90)});
        if (scope == "game") t.cols.push_back(col("Game", 200));
        int k = 0;
        for (const auto& m : marks) {
            std::vector<Cell> row{cell(std::to_string(++k), Tone::Muted), cell(num(m.value), Tone::Plain, true), who_cell(w, m.holder), cell(tname(w, m.team)),
                                  cell(scope == "career" ? fmt("%d (to %d)", m.seasons, m.season) : std::to_string(m.season))};
            if (scope == "game") row.push_back(cell(week_label(m.week) + " vs " + tname(w, m.opp), Tone::Muted));
            t.rows.push_back(row);
        }
        t.empty = "Nobody yet.";
        p.blocks.push_back(t);
        return;
    }
    const auto marks = almanac_player_marks(w, scope, -1, team, 1);
    Block t = table_block("", {col("Record", 240), col("Value", 80, true), col("Player", 0), col("Club", 200), col(scope == "career" ? "Seasons" : "Season", 90)});
    if (scope == "game") t.cols.push_back(col("Game", 200));
    for (const auto& m : marks) {
        std::size_t k = 0;
        while (k < stats.size() && m.stat != stats[k].name) ++k;
        Cell rec = cell(m.stat, Tone::Accent);
        rec.action = fmt("arg:stat=%d", static_cast<int>(k));
        std::vector<Cell> row{rec, cell(num(m.value), Tone::Plain, true), who_cell(w, m.holder), cell(tname(w, m.team)),
                              cell(scope == "career" ? fmt("%d (to %d)", m.seasons, m.season) : std::to_string(m.season))};
        if (scope == "game") row.push_back(cell(week_label(m.week) + " vs " + tname(w, m.opp), Tone::Muted));
        t.rows.push_back(row);
    }
    t.empty = "No sim games yet.";
    p.blocks.push_back(t);
    p.blocks.push_back(muted_line(scope == "game" ? "The best single games the sim has played since the save began (a record's name opens its top ten)."
                                                  : "The sim's box-score counts since the save began, playoffs included (a record's name opens its top ten)."));
}

// ---- the Hall of Fame

void hall_tab(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const auto& H = w.hall;
    int seeded = 0;
    for (const auto& m : H.members) seeded += m.seeded;
    p.blocks.push_back(text_block("", {span(fmt("%d members, %d of them from the set history. A committee of %d of the league's reporters votes the week before the championship game: "
                                                "at most 4 go in a year, each on 95%% of the ballots.",
                                                static_cast<int>(H.members.size()), seeded, static_cast<int>(H.committee.size())),
                                            Tone::Muted)}));
    const bool vote = arg(a, "hof") == "vote", next = arg(a, "hof") == "next";
    p.blocks.push_back(buttons_block({{"Classes", "arg:hof=", !vote && !next}, {"The votes", "arg:hof=vote", vote}, {"Next ballot", "arg:hof=next", next}}));
    if (vote) {
        if (H.votes.empty()) {
            p.blocks.push_back(muted_line("No vote yet: the first is the week before this season's championship game."));
            return;
        }
        int pick = arg_int(a, "class", H.votes.back().classYear);
        const HofVote* v = &H.votes.back();
        for (const auto& x : H.votes)
            if (x.classYear == pick) v = &x;
        std::vector<Button> bs;
        for (auto it = H.votes.rbegin(); it != H.votes.rend() && bs.size() < 12; ++it) bs.push_back({std::to_string(it->classYear), fmt("arg:class=%d", it->classYear), it->classYear == v->classYear});
        p.blocks.push_back(buttons_block(bs));
        Block t = table_block(fmt("Class of %d: the finalists (%d semifinalists)", v->classYear, static_cast<int>(v->semifinalists.size())),
                              {col("Finalist", 0), col("Route", 110), col("Case", 130), col("Ballots", 90, true), col("Share", 80, true), col("", 110)});
        std::vector<const HofFinalist*> fs;
        for (const auto& f : v->finalists) fs.push_back(&f);
        std::stable_sort(fs.begin(), fs.end(), [](const HofFinalist* l, const HofFinalist* r) { return l->share > r->share; });
        for (const HofFinalist* f : fs)
            t.rows.push_back({who_cell(w, f->person), cell(route_label(f->route) + (f->senior ? " (senior)" : "")), cell(f->word),
                              cell(std::to_string(f->yes)), cell(fmt("%.0f%%", 100.0 * f->share)), cell(f->elected ? "Elected" : "", Tone::Good, true)});
        p.blocks.push_back(t);
        p.blocks.push_back(muted_line("The ballots are public after the vote: each reporter's picks are on his page."));
        return;
    }
    if (next) {
        const auto cands = hof_candidates(w);
        Block t = table_block("Eligible for the next vote, best case first", {col("Candidate", 0), col("Route", 110), col("Position", 110), col("Club", 200), col("Case", 130), col("The case", 0)});
        for (std::size_t i = 0; i < cands.size() && i < 25; ++i) {
            const HofCase& c = cands[i];
            std::string lines;
            for (const auto& l : c.lines) lines += (lines.empty() ? "" : ", ") + l;
            t.rows.push_back({who_cell(w, c.person), cell(route_label(c.route)), cell(c.position), cell(tname(w, c.team)), cell(c.word, c.word == "Lock" ? Tone::Good : Tone::Plain), cell(lines, Tone::Muted)});
        }
        t.empty = "Nobody is eligible yet: players and coaches five seasons after their last game, executives five after their last job.";
        p.blocks.push_back(t);
        return;
    }
    std::map<int, std::vector<const HofEntry*>, std::greater<int>> classes;
    for (const auto& m : H.members) classes[m.classYear].push_back(&m);
    Block t = table_block("Classes, newest first", {col("Class", 70), col("Member", 0), col("Route", 110), col("Position", 120), col("Club", 220), col("Ballots", 80, true), col("", 140)});
    int shown = 0;
    const bool all = arg(a, "all") == "1";
    for (const auto& [year, list] : classes) {
        if (!all && ++shown > 15) break;
        for (const HofEntry* m : list) {
            const std::string note = m->seeded ? "set history" : m->byCommissioner ? "by the commissioner" : m->senior ? "seniors ballot" : !m->inducted ? "inducted this summer" : "";
            t.rows.push_back({cell(std::to_string(year), Tone::Accent), m->seeded ? cell(m->name) : who_cell(w, m->person), cell(route_label(m->route)), cell(m->position),
                              cell(tname(w, m->team)), cell(m->seeded || m->byCommissioner ? "" : fmt("%.0f%%", 100.0 * m->share)), cell(note, Tone::Muted)});
        }
    }
    t.empty = "The hall is empty.";
    p.blocks.push_back(t);
    if (!all && classes.size() > 15) p.blocks.push_back(buttons_block({{fmt("Every class (%d)", static_cast<int>(classes.size())), "arg:all=1"}}));
}

// ---- a club's history (6c's History tab)

void club_tab(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string team = team_bar(s, p, a);
    const Team& T = w.L.team(team);
    const auto seasons = almanac_team_seasons(w, team);
    int wins = 0, losses = 0, ties = 0, trips = 0, divs = 0;
    std::string titleYears;
    for (const auto& x : seasons) {
        wins += x.wins;
        losses += x.losses;
        ties += x.ties;
        trips += x.playoff;
        divs += x.divisionTitle;
        if (x.champion) titleYears = std::to_string(x.season) + (titleYears.empty() ? "" : ", " + titleYears);
    }
    Block head = text_block("", {span(T.fullName, Tone::Plain, true)});
    head.text.push_back(span(fmt("Founded %d. Since the save began: %d-%d%s, %d playoff trip%s, %d division title%s, ", T.founded, wins, losses, ties ? fmt("-%d", ties).c_str() : "",
                                 trips, trips == 1 ? "" : "s", divs, divs == 1 ? "" : "s") +
                                 (titleYears.empty() ? std::string("no titles.") : "titles in " + titleYears + "."),
                             Tone::Muted));
    p.blocks.push_back(head);
    Block st = table_block("Seasons", {col("Season", 80), col("Record", 90, true), col("Finish", 0), col("Playoffs", 0), col("Head coach", 0), col("GM", 0)});
    for (const auto& x : seasons)
        st.rows.push_back({cell(std::to_string(x.season), Tone::Accent), cell(x.record), cell(x.finish, x.divisionTitle ? Tone::Plain : Tone::Muted),
                           cell(x.playoffs.empty() ? "-" : x.playoffs, x.champion ? Tone::Good : Tone::Plain, x.champion), who_cell(w, x.headCoach), who_cell(w, x.gm)});
    st.empty = "No season finished yet.";
    p.blocks.push_back(st);
    // its members and its records
    Block hof = table_block("Hall of Fame", {col("Member", 0), col("Class", 70, true)}, 1);
    for (const auto& m : w.hall.members)
        if (m.team == team) hof.rows.push_back({m.seeded ? cell(m.name + "  (" + m.position + ")") : who_cell(w, m.person, "(" + m.position + ")"), cell(std::to_string(m.classYear))});
    hof.empty = "No members yet.";
    p.blocks.push_back(hof);
    Block rec = table_block("Club records", {col("Record", 0), col("Value", 70, true), col("Holder", 0)}, 1);
    for (const char* sc : {"season", "career"})
        for (const auto& m : almanac_player_marks(w, sc, -1, team, 1))
            rec.rows.push_back({cell(m.stat + (std::string(sc) == "season" ? fmt(", season (%d)", m.season) : std::string(", career")), Tone::Muted), cell(num(m.value)), who_cell(w, m.holder)});
    for (const char* sc : {"game", "season"})
        for (const auto& m : almanac_team_marks(w, sc, team)) rec.rows.push_back({cell(m.stat + fmt(" (%d)", m.season), Tone::Muted), cell(num(m.value)), cell(m.opp.empty() ? "" : (std::string(sc) == "game" ? "vs " + tname(w, m.opp) : m.opp))});
    rec.empty = "No sim games yet.";
    p.blocks.push_back(rec);
    p.side = 0.36f;
    for (const char* role : {"Head coach", "General manager"}) {
        Block t = table_block(std::string(role) == "Head coach" ? "Head coaches" : "General managers", {col("Name", 0), col("Seasons", 120), col("Record", 100, true), col("Titles", 70, true)});
        for (const auto& x : almanac_tenures(w, team, role))
            t.rows.push_back({who_cell(w, x.person), cell(x.to ? fmt("%d-%d", x.from, x.to) : fmt("%d-", x.from)), cell(x.wins + x.losses + x.ties ? fmt("%d-%d", x.wins, x.losses) + (x.ties ? fmt("-%d", x.ties) : "") : "-"),
                              cell(x.titles ? std::to_string(x.titles) : "")});
        t.empty = "None on record.";
        p.blocks.push_back(t);
    }
    const bool allRounds = arg(a, "rounds") == "all";
    Block dr = table_block(allRounds ? "Draft history" : "Draft history, first round", {col("Year", 70), col("Pick", 90), col("Player", 0), col("Pos", 70), col("Seasons", 80, true), col("Starts", 80, true), col("Honours", 0), col("", 90)});
    for (const auto& x : almanac_draft(w, team, allRounds ? 0 : 1)) {
        std::string hon;
        if (x.allLeague) hon = fmt("%d All-League", x.allLeague);
        if (x.proBowls) hon += (hon.empty() ? "" : ", ") + fmt("%d Pro Bowl%s", x.proBowls, x.proBowls == 1 ? "" : "s");
        dr.rows.push_back({cell(std::to_string(x.year), Tone::Accent), cell(fmt("Rd %d, #%d", x.round, x.number)), who_cell(w, x.playerId), cell(x.position), cell(std::to_string(x.seasons)),
                           cell(std::to_string(x.starts)), cell(hon), cell(x.stillHere ? "on the roster" : "", Tone::Muted)});
    }
    dr.empty = "No picks made since the save began.";
    p.blocks.push_back(dr);
    p.blocks.push_back(buttons_block({{"First round", "arg:rounds=", !allRounds}, {"Every round", "arg:rounds=all", allRounds}}));
}

// ---- the set history

void set_history_tab(const GameSession& s, Page& p)
{
    const World& w = s.w();
    p.blocks.push_back(text_block("", {span(fmt("The %s, founded %d.", w.L.name.c_str(), w.L.founded), Tone::Plain, true),
                                       span("What the league brings into the save: its clubs and when each began, the Hall of Fame's classes and the scheme eras before the first season.", Tone::Muted)}));
    std::vector<const Team*> ts;
    for (const auto& t : w.L.teams) ts.push_back(&t);
    std::stable_sort(ts.begin(), ts.end(), [](const Team* l, const Team* r) { return l->founded < r->founded; });
    Block t = table_block("The clubs", {col("Club", 0), col("Founded", 90, true), col("Division", 0)});
    for (const Team* x : ts) {
        Cell c = cell(x->fullName);
        c.action = "arg:tab=Clubs;team=" + x->id;
        t.rows.push_back({c, cell(std::to_string(x->founded)), cell(w.L.division(x->divisionId).name, Tone::Muted)});
    }
    p.blocks.push_back(t);
    Block er = text_block("The eras before the save", {}, 1);
    for (const auto& e : all_eras(w))
        if (e.seeded || e.carried) er.text.push_back(span(era_title(e) + (e.carried ? "  (still running)" : ""), e.carried ? Tone::Accent : Tone::Plain));
    if (er.text.empty()) er.text.push_back(span("None shipped.", Tone::Muted));
    p.blocks.push_back(er);
    std::map<int, int, std::greater<int>> byClass;
    for (const auto& m : w.hall.members)
        if (m.seeded) byClass[m.classYear]++;
    Block hf = table_block("The Hall of Fame's set-history classes", {col("Class", 90), col("Members", 90, true)}, 1);
    for (const auto& [y, n] : byClass) hf.rows.push_back({cell(std::to_string(y)), cell(std::to_string(n))});
    hf.empty = "None.";
    p.blocks.push_back(hf);
    p.side = 0.4f;
}

} // namespace

bool history_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section != "League" || p.screen != "History") return false;
    static const std::vector<std::string> labels = {"Season by season", "Record book", "Hall of Fame", "Clubs", "Set history"};
    std::string tab = arg(a, "tab", labels.front());
    if (std::find(labels.begin(), labels.end(), tab) == labels.end()) tab = labels.front();
    p.blocks.push_back(text_block("", {span("History, records and almanac", Tone::Plain, true)}));
    p.blocks.push_back(tabs("tab", labels, tab));
    if (tab == "Season by season") seasons_tab(s, p, a);
    else if (tab == "Record book") record_book(s, p, a);
    else if (tab == "Hall of Fame") hall_tab(s, p, a);
    else if (tab == "Clubs") club_tab(s, p, a);
    else set_history_tab(s, p);
    return true;
}

} // namespace fmgmt::ui::pg
