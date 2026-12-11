#include "franchise_reports.h"

#include <algorithm>
#include <cstdio>
#include <map>
#include <sstream>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/sense_soak.h"
#include "footballmgmt/schemes.h"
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

void depth_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "Depth charts and tags");
    md << "_Topic 3 #2, #4 / R2 (MG17). Charts by position and formation package, filled by each team's coordinators (their grade of a "
          "player = the truth + noise that shrinks with the coordinator's rating), with promises from tags first and the user's overrides "
          "on top. Tags are public: other teams price and call accordingly._\n\n";
    const auto& t = w.L.teams.front();
    const auto& chart = w.teams.at(t.id).depth.chart;
    md << "## " << t.fullName << " — every package\n\n";
    for (const auto& pk : team_packages(w, t.id)) {
        auto it = chart.find(pk.id);
        if (it == chart.end()) continue;
        md << "### " << pk.label << " (" << pk.side;
        if (pk.side != "special") md << ", " << static_cast<int>(pk.share * 100 + 0.5) << " % of snaps";
        md << ")\n\n| Slot | Role | Starter (true / staff grade) | 2nd | 3rd |\n|---|---|---|---|---|\n";
        for (const auto& sl : pk.slots) {
            md << "| " << sl.id << " | " << sl.role << " |";
            auto s = it->second.find(sl.id);
            for (int k = 0; k < 3; ++k) {
                if (s == it->second.end() || k >= static_cast<int>(s->second.size())) { md << " — |"; continue; }
                const Player* p = w.player(s->second[static_cast<std::size_t>(k)]);
                char buf[64];
                std::snprintf(buf, sizeof buf, " (%.0f / %.0f)", role_overall(w.pd, *p, sl.role), staff_grade(w, t.id, *p, sl.role, pk.side));
                md << " " << p->name() << (k == 0 ? buf : "") << " |";
            }
            md << "\n";
        }
        md << "\n";
    }
    md << "## Public tags across the league\n\n| Team | Player | Pos | Age | Ovr | Tag |\n|---|---|---|---|---|---|\n";
    for (const auto& team : w.L.teams)
        for (const Player* p : w.on_team(team.id, Status::Roster)) {
            const std::string& tg = tag_of(w, p->id);
            if (tg.empty()) continue;
            md << "| " << team.fullName << " | " << p->name() << " | " << p->position << " | " << p->age << " | " << p->overall << " | "
               << w.depthData.tag(tg)->label << " |\n";
        }
    md << "\n## How other teams react to a tag\n\n| Tag | Promise | Asking price × | Calls × |\n|---|---|---|---|\n";
    for (const auto& td : w.depthData.tags) md << "| " << td.label << " | " << td.promise << " | " << td.ask << " | " << td.offerRate << " |\n";
    write_file(outDir + "/franchise/depth.md", md.str());
}

std::string money(Money m)
{
    char buf[32];
    std::snprintf(buf, sizeof buf, "%s$%.1fM", m < 0 ? "-" : "", static_cast<double>(m < 0 ? -m : m) / 1e6);
    return buf;
}

void cap_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "Contracts and the salary cap");
    const int s = cap_season(w);
    md << "_Topic 3 D, B1–B8 (MG18). Cap model: **" << (w.rules.leagueAndCap.capModel == CapModel::Full ? "full pro-style" : "simple (salary = cap hit)")
       << "**; offseason rule: " << (w.rules.leagueAndCap.offseasonCapRule == OffseasonCapRule::Top51 ? "top 51" : "over-cap window")
       << ". Every team is checked cap-legal every simulated day in the tests. Free agency and re-signing are stand-ins until MG20–MG21._\n\n";
    md << "## The cap\n\n| Season | Cap | Minimum salary (rookie) |\n|---|---|---|\n";
    for (int y = s - 2; y <= s + 2; ++y) md << "| " << y << " | " << money(league_cap(w, y)) << " | " << money(minimum_salary(w, 0, y)) << " |\n";
    md << "\n## Every team's books for " << s << (top51_now(w) ? " (offseason: top 51 count)" : "")
       << "\n\n| Team | Used | Room | Dead money | Rollover in | Next season committed |\n|---|---|---|---|---|---|\n";
    for (const auto& t : w.L.teams) {
        const TeamCap& tc = w.teams.at(t.id).cap;
        md << "| " << t.fullName << " | " << money(team_cap_used(w, t.id, s)) << " | " << money(cap_room(w, t.id, s)) << " | " << money(tc.dead_in(s)) << " | "
           << money(tc.rollover.count(s) ? tc.rollover.at(s) : 0) << " | " << money(team_cap_used(w, t.id, s + 1)) << " |\n";
    }
    std::vector<std::pair<Money, std::string>> top;
    for (const auto& [id, c] : w.contracts)
        if (c.kind != "practice_squad") top.push_back({c.apy(), id});
    std::sort(top.rbegin(), top.rend());
    md << "\n## The 25 biggest contracts (average per year)\n\n| Player | Team | Pos | Age | Ovr | Kind | Years left | APY | Cap hit " << s
       << " |\n|---|---|---|---|---|---|---|---|---|\n";
    for (std::size_t i = 0; i < top.size() && i < 25; ++i) {
        const Contract& c = w.contracts.at(top[i].second);
        const Player* p = w.player(top[i].second);
        int left = 0;
        for (const auto& y : c.years) left += !y.isVoid && !y.option;
        md << "| " << p->name() << " | " << c.teamId << " | " << p->position << " | " << p->age << " | " << p->overall << " | " << c.kind << " | " << left << " | "
           << money(c.apy()) << " | " << money(cap_hit(w, c, s)) << " |\n";
    }
    const auto& t = w.L.teams.front();
    md << "\n## " << t.fullName << " — every contract\n\n| Player | Pos | Kind | " << s << " | " << s + 1 << " | " << s + 2 << " | " << s + 3
       << " | Guaranteed |\n|---|---|---|---|---|---|---|---|\n";
    std::vector<std::pair<Money, std::string>> mine;
    for (const auto& [id, c] : w.contracts)
        if (c.teamId == t.id && c.kind != "practice_squad") mine.push_back({cap_hit(w, c, s), id});
    std::sort(mine.rbegin(), mine.rend());
    for (const auto& [hit, id] : mine) {
        const Contract& c = w.contracts.at(id);
        Money g = 0;
        for (const auto& y : c.years) g += y.guarantee == Guarantee::None ? 0 : y.guaranteed;
        md << "| " << w.player(id)->name() << " | " << w.player(id)->position << " | " << c.kind << " |";
        for (int y = s; y <= s + 3; ++y) md << " " << (c.year(y) ? money(cap_hit(w, c, y)) : std::string("—")) << " |";
        md << " " << money(g) << " |\n";
    }
    md << "\n## Dead money this season — " << t.fullName << "\n\n| Date | Player | Why | Amount |\n|---|---|---|---|\n";
    for (const auto& d : w.teams.at(t.id).cap.dead)
        if (d.season == s) md << "| " << date_label(d.day) << " | " << name_of(w, d.playerId) << " | " << d.reason << " | " << money(d.amount) << " |\n";
    write_file(outDir + "/franchise/cap.md", md.str());
}

void draft_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "Draft rooms");
    md << "_Topic 3 C (MG19). Classes are generated two years ahead with juniors who declare or go back to school; each class rolls a hidden "
          "strength per position group (barren / weak / normal / deep / elite) plus a smaller whole-class roll. Teams draft from their own "
          "director's board (fog) by value, need and their GM's philosophy, and a thin position is worth more (scarcity). Ranks: consensus = "
          "the public board; board = the drafting team's own; true = by real draft value (hindsight)._\n\n";
    // class strength across seasons
    std::vector<std::string> groups = w.pd.groupOrder;
    md << "## Class strength by position — hidden truth / what pundits said\n\n| Draft | Class |";
    for (const auto& g : groups) md << " " << g << " |";
    md << "\n|---|---|";
    for (std::size_t i = 0; i < groups.size(); ++i) md << "---|";
    md << "\n";
    for (const auto& [y, cs] : w.classStrength) {
        md << "| " << y << " | " << cs.classLevel << " |";
        const auto pv = w.classPundits.count(y) ? w.classPundits.at(y) : pundit_view(w, y);
        for (const auto& g : groups) {
            const std::string t = cs.groupLevel.count(g) ? cs.groupLevel.at(g) : "normal";
            const std::string p = pv.count(g) ? pv.at(g) : "?";
            md << " " << (t == "normal" ? "·" : t) << " / " << (p == "normal" ? "·" : p) << " |";
        }
        md << "\n";
    }
    md << "\n_· = normal. Pundits read the public board, so they can be wrong; the truth shows in hindsight._\n";
    // each draft's first round
    std::map<int, std::vector<const DraftRecord*>> by;
    for (const auto& r : w.draftHistory) by[r.year].push_back(&r);
    for (const auto& [y, recs] : by) {
        md << "\n## " << y << " draft — round 1\n\n| Pick | Team | Player | Pos | College | Consensus | Team board | True | Note |\n|---|---|---|---|---|---|---|---|---|\n";
        for (const DraftRecord* r : recs) {
            if (r->round != 1) continue;
            const Player* p = w.player(r->playerId);
            md << "| " << r->number << " | " << r->team << " | " << (p ? p->name() : r->playerId) << " | " << (p ? p->position : "") << " | " << (p ? p->college : "")
               << " | " << r->consensusRank << " | " << r->boardRank << " | " << r->trueRank << " | " << r->note << " |\n";
        }
        // steals and busts so far (true rank vs pick)
        std::vector<const DraftRecord*> v(recs.begin(), recs.end());
        std::sort(v.begin(), v.end(), [](const DraftRecord* a, const DraftRecord* b) { return (a->number - a->trueRank) > (b->number - b->trueRank); });
        md << "\nBiggest steals (picked much later than their true value): ";
        for (std::size_t i = 0; i < v.size() && i < 5; ++i) md << (i ? "; " : "") << (w.player(v[i]->playerId) ? w.player(v[i]->playerId)->name() : v[i]->playerId) << " #" << v[i]->number << " (true " << v[i]->trueRank << ")";
        md << "\n";
    }
    md << "\n## Draft-day trades\n\n| Date | Moved up | From | Gave (chart value) | Got (chart value) |\n|---|---|---|---|---|\n";
    for (const auto& t : w.pickTrades) {
        std::string gave;
        for (const auto& g : t.gave) gave += (gave.empty() ? "" : ", ") + g;
        md << "| " << date_label(t.day) << " | " << t.to << " | " << t.from << " | " << gave << " (" << static_cast<int>(t.valueGiven) << ") | " << t.got.front() << " ("
           << static_cast<int>(t.valueGot) << ") |\n";
    }
    md << "\n## GM philosophies (B9)\n\n| Team | Win now | Analytics | Ruthless | Aggressive | Trades picks | FA spender | Labels |\n|---|---|---|---|---|---|---|---|\n";
    for (const auto& t : w.L.teams) {
        const Philosophy& ph = w.teams.at(t.id).philosophy;
        md << "| " << t.fullName << " | " << ph.get("win_now") << " | " << ph.get("analytics") << " | " << ph.get("ruthless") << " | " << ph.get("aggressive") << " | "
           << ph.get("trades_picks") << " | " << ph.get("fa_spender") << " | " << philosophy_summary(ph) << " |\n";
    }
    write_file(outDir + "/franchise/draft.md", md.str());
}

void front_office_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "Front office: negotiation, reputation, promises, holdouts");
    md << "_Topic 3 #24-29, R4, R13 (MG20). Asks start from market value and move with the player's preferences (the team only "
          "sees those through its own read), the team's reputation and its GM's negotiation rating. Promises are worth the team's "
          "credibility. Reputation tags come from what teams actually do over the last 3 seasons._\n\n";
    md << "## Reputation and credibility\n\n| Team | Credibility | Reputation tags |\n|---|---|---|\n";
    for (const auto& t : w.L.teams) {
        const Reputation& r = w.teams.at(t.id).reputation;
        std::string tags;
        for (const auto& tg : r.tags) {
            for (const auto& pat : w.reputationData.at("patterns"))
                if (pat.at("id") == tg) tags += (tags.empty() ? "" : ", ") + pat.at("label").get<std::string>();
        }
        md << "| " << t.fullName << " | " << r.credibility << " | " << (tags.empty() ? "—" : tags) << " |\n";
    }
    std::map<std::string, int> kinds;
    for (const auto& t : w.log)
        if (t.kind == "negotiation" || t.kind == "extension" || t.kind == "holdout" || t.kind == "hold_in" || t.kind == "holdout_over" || t.kind == "promise" ||
            t.kind == "promise_kept" || t.kind == "promise_broken" || t.kind == "reputation")
            kinds[t.kind]++;
    md << "\n## What happened\n\n| Event | Count |\n|---|---|\n";
    for (const auto& [k, n] : kinds) md << "| " << k << " | " << n << " |\n";
    md << "\n## Holdouts and failed talks (latest 40)\n\n| Date | Team | Player | What |\n|---|---|---|---|\n";
    std::vector<const Transaction*> v;
    for (const auto& t : w.log)
        if (t.kind == "holdout" || t.kind == "hold_in" || (t.kind == "negotiation")) v.push_back(&t);
    for (std::size_t i = v.size() > 40 ? v.size() - 40 : 0; i < v.size(); ++i)
        md << "| " << date_label(v[i]->day) << " | " << v[i]->teamId << " | " << name_of(w, v[i]->playerId) << " | " << v[i]->kind << ": " << v[i]->detail << " |\n";
    write_file(outDir + "/franchise/front-office.md", md.str());
}

void fa_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "Free agency");
    md << "_Topic 3 E, R5, B6 (MG21). In the negotiating window teams may agree terms with pending free agents (verbal, can fall through). "
          "From the new league year every free agent reviews his offers each day: an offer's pull is its APY against what he asks that team "
          "for (his preferences, the team's reputation); he signs once the best pull clears the day's bar, which falls as the market cools. "
          "Restricted free agents are tendered; other teams may sign them to offer sheets, matched within 5 days or answered with the "
          "tender's draft pick._\n\n";
    std::map<int, std::vector<const FaSigning*>> bySeason;
    for (const auto& s : w.faLog) bySeason[civil(s.day).year].push_back(&s);
    for (const auto& [y, list] : bySeason) {
        const int start = day_number(y, w.yearData.startMonth, w.yearData.startDay);
        std::map<int, int> perDay;
        for (const auto* s : list) perDay[std::min(40, std::max(-2, s->day - start))]++;
        md << "## " << y << " — " << list.size() << " signings\n\n| Day | Signings |\n|---|---|\n";
        for (const auto& [d, n] : perDay) md << "| " << (d < 0 ? "window " : "day ") << d << (d == 40 ? "+" : "") << " | " << n << " |\n";
        std::vector<const FaSigning*> top(list.begin(), list.end());
        std::sort(top.begin(), top.end(), [](const FaSigning* a, const FaSigning* b) { return a->apy > b->apy; });
        md << "\n| Player | Pos | Age | Ovr | From | To | Day | APY | Years | How | Also in the running |\n|---|---|---|---|---|---|---|---|---|---|---|\n";
        for (std::size_t i = 0; i < top.size() && i < 25; ++i) {
            const FaSigning* s = top[i];
            const Player* p = w.player(s->playerId);
            std::string others;
            for (const auto& o : s->considering) others += (others.empty() ? "" : ", ") + o;
            const std::string from = w.files.count(s->playerId) ? w.files.at(s->playerId).expiredFrom : "";
            md << "| " << (p ? p->name() : s->playerId) << " | " << (p ? p->position : "") << " | " << (p ? std::to_string(p->age) : "") << " | " << (p ? std::to_string(p->overall) : "")
               << " | " << (from.empty() ? "—" : from) << " | " << s->team << " | " << s->day - start << " | " << money(s->apy) << " | " << s->years << " | " << s->how << " | "
               << (others.empty() ? "—" : others) << " |\n";
        }
        md << "\n";
    }
    md << "## Offer sheets\n\n| Date | Player | Old team | New team | APY | Tender | Outcome |\n|---|---|---|---|---|---|---|\n";
    for (const auto& s : w.offerSheets)
        md << "| " << date_label(s.day) << " | " << name_of(w, s.playerId) << " | " << s.oldTeam << " | " << s.newTeam << " | " << money(s.apy) << " | " << s.tenderKind << " | "
           << (!s.decided ? "pending" : s.matched ? "matched" : "not matched") << " |\n";
    write_file(outDir + "/franchise/free-agency.md", md.str());
}

void trades_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "Trades and AI GMs");
    md << "_Topic 3 F, R7, B9 (MG22). One trade AI for every team: players and picks are valued in pick-chart points (talent, "
          "position, age, contract surplus, need, the GM's philosophy; the owner's asking price follows the player's public tag). A deal "
          "happens when the answering team gets at least 5 % more than it gives (more if the caller has a trade-caution reputation). "
          "No trades from the deadline to the new league year. Draft-day pick trades are in draft.md._\n\n";
    md << "## Every trade (" << w.trades.size() << ")\n\n| Date | Caller | Gets | Partner | Gets | Caller's view (give / get) | Partner's view (give / get) |\n|---|---|---|---|---|---|---|\n";
    auto assets = [&](const std::vector<std::string>& ps, const std::vector<std::string>& picks) {
        std::string s;
        for (const auto& id : ps) {
            const Player* p = w.player(id);
            s += (s.empty() ? "" : ", ") + (p ? p->name() + " (" + p->position + ", " + std::to_string(p->age) + ")" : id);
        }
        for (const auto& id : picks) s += (s.empty() ? "" : ", ") + id;
        return s.empty() ? std::string("—") : s;
    };
    for (const auto& t : w.trades) {
        char a[64], b[64];
        std::snprintf(a, sizeof a, "%.0f / %.0f", t.fromGive, t.fromGet);
        std::snprintf(b, sizeof b, "%.0f / %.0f", t.toGive, t.toGet);
        md << "| " << date_label(t.day) << " | " << t.from << " | " << assets(t.toPlayers, t.toPicks) << " | " << t.to << " | " << assets(t.fromPlayers, t.fromPicks) << " | " << a
           << " | " << b << " |\n";
    }
    const auto& team = w.L.teams.front();
    md << "\n## " << team.fullName << " — head pro scout report\n\n| Kind | Team | Note | Estimated cost (chart points) |\n|---|---|---|---|\n";
    for (const auto& l : pro_scout_report(w, team.id)) md << "| " << l.kind << " | " << l.teamId << " | " << l.text << " | " << (l.estimate > 0 ? std::to_string(static_cast<int>(l.estimate)) : "") << " |\n";
    write_file(outDir + "/franchise/trades.md", md.str());
}

} // namespace

void soak_report(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    std::ostringstream md;
    md << fheader(w, run, "League health over the run (soak)");
    md << "_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the "
          "previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) "
          "(equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._\n\n";
    md << "Daily legality: " << w.invariantDays << " days checked, " << w.invariantViolations << " with a roster or cap violation.\n\n";
    for (const auto& s : w.invariantSamples) md << "- " << s << "\n";
    md << "## Sanity checks\n\n| Area | Check | Value | Target | Verdict |\n|---|---|---|---|---|\n";
    for (const auto& c : franchise_sanity(w)) {
        char v[32];
        std::snprintf(v, sizeof v, "%.2f", c.value);
        md << "| " << c.group << " | " << c.check << " | " << v << " | " << c.target << " | " << (c.verdict == "ok" ? "ok" : "**" + c.verdict + "**") << " |\n";
    }
    md << "\n## Season by season\n\n| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | "
          "Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |\n|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|\n";
    for (const auto& s : w.seasonSnapshots) {
        const auto& a = s.at("age");
        const auto& c = s.at("cap");
        const auto& ch = s.at("churn");
        const auto& r = s.at("retired");
        md << "| " << s.at("season").get<int>() << " | " << a.at("mean").get<double>() << " | " << a.at("startersMean").get<double>() << " | "
           << a.at("share30").get<double>() << " | " << a.at("share33").get<double>() << " | " << a.at("n40").get<int>() << " | " << a.at("oldest").get<int>()
           << " | " << a.at("rookiesPerTeam").get<double>() << " | " << s.at("meanOverall").get<double>() << " | " << s.at("n90").get<int>() << " | "
           << s.at("shortTeams").get<int>() << " | " << c.at("usePctMean").get<double>() << " | " << c.at("deadPctMean").get<double>() << " | "
           << c.at("overCap").get<int>() << " | " << ch.at("sign").get<int>() << " | " << ch.at("trades").get<int>() << " | "
           << ch.at("holdout").get<int>() + ch.at("hold_in").get<int>() << " | " << r.at("n").get<int>() << " (" << r.at("medianAge").get<double>() << ", "
           << r.at("medianCareer").get<double>() << ") |\n";
    }
    // Answers (#9 section 3; Rob's soak check): acquisitions by the GM's aggressive <-> cautious scale
    if (const Json A = acquisition_report(w); A.value("seasons", 0) > 0) {
        md << "\n## Claims and trades by GM type (the AI's risk read)\n\nEach AI team reads other teams' players at a quantile of its band, "
              "set by its GM's aggressive scale (policy.json value.riskQuantile). \"Worse\" = his true overall that day is below the "
              "acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= "
           << A.at("fifths").at("bottomTo").get<int>() << ", middle " << A.at("fifths").at("middle")[0].get<int>() << "-" << A.at("fifths").at("middle")[1].get<int>()
           << ", aggressive >= " << A.at("fifths").at("topFrom").get<int>() << ". Over " << A.at("seasons").get<int>() << " seasons: "
           << A.at("claimsPerSeason").get<double>() << " claims and " << A.at("tradesPerSeason").get<double>() << " trades a season; "
           << A.at("worsePct").get<double>() << " % of acquisitions worse than the read (mean read minus truth " << A.at("meanOverRead").get<double>() << ").\n\n"
           << "| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |\n|---|---|---|---|---|---|---|\n";
        for (const char* k : {"cautious", "middle", "aggressive"}) {
            const Json& g = A.at("byGm").at(k);
            md << "| " << k << " | " << g.at("teamSeasons").get<int>() << " | " << g.at("claimsPerTeamSeason").get<double>() << " | " << g.at("tradedForPerTeamSeason").get<double>()
               << " | " << g.at("acquisitions").get<int>() << " | " << g.at("worsePct").get<double>() << " | " << g.at("meanOverRead").get<double>() << " |\n";
        }
    }
    // MG24M: trades by kind, free-agent prices, stars and veterans
    md << "\n## Trades by kind and holdouts (MG24M)\n\n| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor misses (the owner pays, #17) |\n|---|---|---|---|---|---|---|---|---|---|\n";
    for (const auto& s : w.seasonSnapshots) {
        const auto& ch = s.at("churn");
        md << "| " << s.at("season").get<int>() << " | " << ch.value("playerTrades", 0) << " | " << ch.value("deadlineDeals", 0) << " | " << ch.value("capDumps", 0) << " | "
           << ch.value("pickTrades", 0) << " | " << ch.value("holdout", 0) << " | " << ch.value("hold_in", 0) << " | " << ch.value("core_extension", 0) << " | "
           << ch.value("room_extension", 0) << " | " << ch.value("cash_floor", 0) << " |\n";
    }
    {
        // #132 Q5: this season's schedule, as the league would publish it
        const ScheduleFairness f = schedule_fairness_now(w);
        md << "\n## Schedule fairness (#132), season " << w.season.schedule.season << "\n\nStrength of schedule on last season's records; rest differential = days of rest vs the "
              "opponent over the season; short weeks = games on 5 days' rest or fewer; miles = every flight, out and home.\n\n"
              "| Team | SOS | Rest diff | Short weeks | Primetime | Thursday | Miles | Trips abroad | Toughest stretch | Flags |\n|---|---|---|---|---|---|---|---|---|---|\n";
        for (const auto& r : f.rows) {
            std::string flags;
            for (const auto& x : r.flags) flags += (flags.empty() ? "" : "; ") + x;
            char sos[16];
            std::snprintf(sos, sizeof sos, "%.3f", r.sos);
            md << "| " << r.team << " | " << sos << " | " << r.restDiff << " | " << r.shortWeeks << " | " << r.primetime << " | " << r.thursday << " | " << r.miles << " | "
               << r.trips << " | weeks " << r.toughFrom << "-" << r.toughTo << " | " << flags << " |\n";
        }
    }
    {
        const Json M = market_report(w);
        md << "\n## Free-agent prices by position (MG24M, report only), seasons " << M.at("seasons")[0].get<int>() << "-" << M.at("seasons")[1].get<int>()
           << "\n\nAPY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.\n\n"
              "| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |\n|---|---|---|---|---|---|---|---|\n";
        for (auto it = M.at("lastSeasons").begin(); it != M.at("lastSeasons").end(); ++it) {
            const auto& g = it.value();
            md << "| " << it.key() << " | " << g.at("n").get<int>() << " | " << g.at("top5Pct").get<double>() << " | " << g.at("top10Pct").get<double>() << " | "
               << g.at("medianPct").get<double>() << " | " << g.at("p90Pct").get<double>() << " | " << g.at("modelTop5Pct").get<double>() << " | "
               << g.at("top5Overall").get<double>() << " / " << g.at("top5Age").get<double>() << " |\n";
        }
        md << "\n### Stars (85+) at free agency\n\n| Season | Reached FA | Tagged | Extended in the 12 months before |\n|---|---|---|---|\n";
        for (auto it = M.at("stars85").begin(); it != M.at("stars85").end(); ++it)
            md << "| " << it.key() << " | " << it.value().at("reachedFa").get<int>() << " | " << it.value().at("tagged").get<int>() << " | " << it.value().at("extendedLastYear").get<int>() << " |\n";
        md << "\n### Veterans 30+ on the market: when they signed\n\n| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |\n|---|---|---|---|---|---|---|---|---|---|\n";
        for (auto it = M.at("veterans30").begin(); it != M.at("veterans30").end(); ++it) {
            const auto& v = it.value();
            md << "| " << it.key() << " | " << v.at("n").get<int>() << " | " << v.at("anchorMeanPct").get<double>();
            for (const char* p : {"fa_week1", "fa_rest", "camp", "cutdown", "weeks1_4", "later", "never"}) md << " | " << v.at("phases").value(p, 0);
            md << " |\n";
        }
    }
    md << "\n## Talent flow (MG24T)\n\nChange in mean rostered overall since the previous snapshot, per rostered player: the "
          "players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the "
          "players in and out.\n\n| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | "
          "Others in | Retired out | Others out | Size | Above potential |\n|---|---|---|---|---|---|---|---|---|---|---|---|---|---|\n";
    for (const auto& s : w.seasonSnapshots) {
        const auto& f = s.at("talentFlow");
        if (!f.contains("perPlayer")) continue;
        const auto& pp = f.at("perPlayer");
        md << "| " << s.at("season").get<int>() << " | " << f.at("meanChange").get<double>();
        for (const char* k : {"natural", "invested", "softCeiling", "decline", "cliff", "stayersOther", "rookiesIn", "othersIn", "retiredOut", "othersOut", "sizeEffect"})
            md << " | " << pp.at(k).get<double>();
        md << " | " << f.at("abovePotential").at("n").get<int>() << " (" << f.at("abovePotential").at("meanBy").get<double>() << ") |\n";
    }
    if (!w.seasonSnapshots.empty()) {
        const auto& last = w.seasonSnapshots.back();
        md << "\n## Mean age by group (last snapshot)\n\n| Group | Mean age |\n|---|---|\n";
        for (auto it = last.at("age").at("byGroup").begin(); it != last.at("age").at("byGroup").end(); ++it) md << "| " << it.key() << " | " << it.value().get<double>() << " |\n";
        md << "\n## Free-agent prices by position (last snapshot's year; APY as % of the cap)\n\n| Position | Signings | Top-5 mean % | Median % |\n|---|---|---|---|\n";
        for (auto it = last.at("faPrices").begin(); it != last.at("faPrices").end(); ++it)
            md << "| " << it.key() << " | " << it.value().at("n").get<int>() << " | " << it.value().at("top5Pct").get<double>() << " | " << it.value().at("medianPct").get<double>() << " |\n";
    }
    write_file(outDir + "/franchise/soak.md", md.str());
}

// #114 / #115: one sense report (rows against the proposal's targets, team spreads, the odd-moves list with reasons)
void sense_md(const std::string& outDir, const World& w, const FranchiseRun& run, const Json& R, const std::string& file, const std::string& title,
              const std::string& intro)
{
    std::ostringstream md;
    md << fheader(w, run, title) << intro << "\n\n";
    md << "Seasons recorded: " << R.value("seasons", 0) << ". Targets are the proposal's first pass (placeholders to tune); "
       << "a row outside its target is a finding to propose to Rob, not a fix.\n\n";
    md << "| Check (target) | Value | Range | Verdict |\n|---|---|---|---|\n";
    for (const auto& r : R.at("rows")) {
        const std::string v = r.at("verdict").get<std::string>();
        char b[32];
        std::snprintf(b, sizeof b, "%.2f", r.at("value").get<double>());
        md << "| " << r.at("check").get<std::string>() << " | " << b << " | " << r.at("target").get<std::string>() << " | " << (v == "ok" ? v : "**" + v + "**") << " |\n";
    }
    auto spread = [&](const char* key, const std::string& label) {
        if (!R.contains(key) || !R.at(key).contains("median")) return;
        const Json& s = R.at(key);
        md << "| " << label << " | " << s.at("min") << " | " << s.at("p10") << " | " << s.at("median") << " | " << s.at("p90") << " | " << s.at("max") << " |\n";
    };
    md << "\n## Team spread (each team's mean over the seasons)\n\n| Measure | Min | 10th | Median | 90th | Max |\n|---|---|---|---|---|---|\n";
    if (R.contains("shape"))
        for (auto it = R.at("shape").begin(); it != R.at("shape").end(); ++it)
            if (it.value().contains("median")) {
                const Json& s = it.value();
                md << "| On the 53: " << it.key() << " (league mean " << s.value("mean", 0.0) << ") | " << s.at("min") << " | " << s.at("p10") << " | " << s.at("median") << " | "
                   << s.at("p90") << " | " << s.at("max") << " |\n";
            }
    spread("claimsPerTeam", "Cut-down claims");
    spread("playersUsedPerTeam", "Players used a season");
    spread("elevationsPerTeam", "Elevations a season");
    spread("irPerTeam", "IR placements a season");
    spread("faMoneyPct", "New FA money, % of cap");
    spread("faSignings", "FA signings");
    spread("capRoomPct", "Cap room at week 1, % of cap");
    spread("deadPct", "Dead money at week 1, % of cap");
    if (R.contains("picksCutByRound")) {
        md << "\n## Draft picks cut at the cut-down, by round\n\n| Round | Drafted | Cut | % |\n|---|---|---|---|\n";
        for (auto it = R.at("picksCutByRound").begin(); it != R.at("picksCutByRound").end(); ++it)
            md << "| " << it.key() << " | " << it.value().at("drafted") << " | " << it.value().at("cut") << " | " << it.value().at("cutPct") << " |\n";
    }
    for (const char* k : {"fifthYear", "ownPickExtensionsByYear", "hcHireBackground"})
        if (R.contains(k) && !R.at(k).empty()) {
            md << "\n**" << k << ":**";
            for (auto it = R.at(k).begin(); it != R.at(k).end(); ++it) md << " " << it.key() << " " << it.value() << ";";
            md << "\n";
        }
    const Json& odd = R.at("odd");
    md << "\n## Odd moves (" << odd.size() << "), each with the deciding code's reason\n\n| Season | Team | Move | Reason |\n|---|---|---|---|\n";
    for (const auto& o : odd)
        md << "| " << o.value("season", 0) << " | " << o.value("team", std::string()) << " | " << o.value("what", std::string()) << " | " << o.value("why", std::string()) << " |\n";
    write_file(outDir + "/franchise/" + file, md.str());
}

void write_franchise_reports(const std::string& outDir, const World& w, const FranchiseRun& run)
{
    sense_md(outDir, w, run, cuts_report(w), "cuts.md", "AI roster cuts check (#114)",
             "_The cut-down's roster shapes, picks cut by round, undrafted rookies kept, claims, stashes and practice squads, "
             "in-season churn and the roster kept into next year, against docs/research/ai-roster-cuts.md. AI teams only. "
             "Soak rows: `league --rows cuts`._");
    sense_md(outDir, w, run, sense_report(w), "sense.md", "AI sense audit, areas 1-8 (#115)",
             "_Free agency, re-signings, trades, depth charts, cap health, direction, in-season replacements and staff, against "
             "docs/research/ai-sense-front-office.md. Areas 9-10 (play-calling, game planning) are sim work and not here. AI teams "
             "only. Soak rows: `league --rows sense`._");
    soak_report(outDir, w, run);
    roster_report(outDir, w, run);
    depth_report(outDir, w, run);
    cap_report(outDir, w, run);
    draft_report(outDir, w, run);
    front_office_report(outDir, w, run);
    fa_report(outDir, w, run);
    trades_report(outDir, w, run);
    std::ostringstream md;
    md << fheader(w, run, "Franchise reports (Topics 3–6)");
    md << "| Report | What it shows |\n|---|---|\n";
    md << "| [rosters.md](rosters.md) | Roster rules: transactions by kind and season, every team's lists now, a sample log |\n";
    md << "| [depth.md](depth.md) | Depth charts by package (true vs staff grades) and every public tag |\n";
    md << "| [cap.md](cap.md) | The cap, every team's books, the biggest contracts, one team's contracts and dead money |\n";
    md << "| [front-office.md](front-office.md) | Negotiation: reputation tags and credibility, promises, holdouts, how talks went |\n";
    md << "| [free-agency.md](free-agency.md) | Free agency day by day: signings per day, the biggest deals with who else was in the running, offer sheets |\n";
    md << "| [trades.md](trades.md) | Every trade with each side's valuation; one team's head pro scout report |\n";
    md << "| [soak.md](soak.md) | League health season by season: ages, rosters, cap, churn, retirements; sanity checks and daily legality |\n";
    md << "| [cuts.md](cuts.md) | #114 AI roster cuts: shapes, picks cut by round, claims, churn, odd moves with reasons |\n";
    md << "| [sense.md](sense.md) | #115 AI sense audit, areas 1-8: free agency, re-signings, trades, depth, cap, direction, replacements, staff |\n";
    md << "| [draft.md](draft.md) | Class strength by position across seasons (truth vs pundits), each draft's first round with ranks, draft-day trades, GM philosophies |\n";
    md << "\nSeasons played:\n\n| Season | Champion |\n|---|---|\n";
    for (const auto& s : w.history) md << "| " << s.season << " | " << w.L.team(s.bracket.champion).fullName << " |\n";
    write_file(outDir + "/franchise/README.md", md.str());
}

} // namespace freport
