// #100 your legacy page (group 13b). See legacy.h; data: data/owner/legacy.json.
#include "footballmgmt/legacy.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/hall_of_fame.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

const Json& LG(const World& w) { return w.dir.cached("owner/legacy.json"); }
int season_now(const World& w) { return w.year.season; }

std::string person_name(const World& w, const std::string& id)
{
    if (id == "you") return w.you.name;
    if (const Player* p = w.player(id)) return p->name();
    if (const Staff* s = find_staff(w, id)) return s->name();
    if (const RetiredPerson* r = retired_person(w, id)) return r->name();
    return id;
}

std::string team_name(const World& w, const std::string& team)
{
    for (const auto& t : w.L.teams)
        if (t.id == team) return t.fullName.empty() ? t.city + " " + t.name : t.fullName;
    return team;
}

std::vector<const SeatTerm*> terms_of(const World& w, const std::string& id)
{
    std::vector<const SeatTerm*> v;
    for (const auto& t : w.seatTerms)
        if (t.person == id) v.push_back(&t);
    return v;
}

int term_to(const World& w, const SeatTerm& t) { return t.to ? t.to : season_now(w); }

bool in_term(const World& w, const SeatTerm& t, const std::string& team, int season) { return t.team == team && season >= t.from && season <= term_to(w, t); }

std::string champion_of(const World& w, int season)
{
    for (const auto& h : w.history)
        if (h.season == season) return h.bracket.champion;
    return "";
}

bool retired_now(const World& w, const std::string& id)
{
    if (id == "you") return w.you.retired;
    return !find_staff(w, id) && retired_person(w, id);
}

// a drafted player's career, from his file (his file outlives him)
struct DraftCareer { int seasons = 0, starts = 0, proBowls = 0, allPros = 0, hitSeasons = 0; bool playing = false; };
DraftCareer draft_career(const World& w, const std::string& pid)
{
    DraftCareer c;
    const int hit = LG(w).value("hitStarts", 8);
    if (const auto f = w.files.find(pid); f != w.files.end())
        for (const auto& l : f->second.seasons) {
            ++c.seasons;
            c.starts += l.gamesStarted;
            c.proBowls += l.proBowl > 0;
            c.allPros += l.allPro > 0;
            c.hitSeasons += l.gamesStarted >= hit;
        }
    if (const Player* p = w.player(pid)) c.playing = p->status == Status::Roster || p->status == Status::PracticeSquad || p->status == Status::Reserve;
    return c;
}

double draft_worth(const DraftCareer& c) { return 4.0 * c.allPros + 1.5 * c.proBowls + c.starts / 16.0; }

OJson pick_json(const World& w, const DraftRecord& d, const DraftCareer& c)
{
    return {{"year", d.year}, {"round", d.round}, {"pick", d.number}, {"team", d.team}, {"player", d.playerId}, {"name", person_name(w, d.playerId)},
            {"seasons", c.seasons}, {"starts", c.starts}, {"proBowls", c.proBowls}, {"allLeague", c.allPros}, {"stillPlaying", c.playing}};
}

double deal_hindsight(const DealRecord& d)
{
    double s = 0;
    for (const auto& [season, v] : d.seasons) s += v.second;
    return s;
}

bool cond(const Json& r, const char* k, double v, bool min)
{
    if (!r.contains(k)) return true;
    const double x = r.at(k).get<double>();
    return min ? v >= x : v <= x;
}

} // namespace

bool has_legacy(const World& w, const std::string& id)
{
    if (id == "you") return w.you.active;
    for (const auto& t : w.seatTerms)
        if (t.person == id) return true;
    return false;
}

std::string legacy_verdict(const World& w, const std::string& id)
{
    int seasons = 0, wins = 0, losses = 0, ties = 0, titles = 0, trips = 0;
    double turn = 0;
    int turnN = 0;
    for (const SeatTerm* t : terms_of(w, id)) {
        seasons += t->seasons; wins += t->wins; losses += t->losses; ties += t->ties; titles += t->titles; trips += t->trips;
        if (!t->shares.empty()) {
            double m = 0;
            for (double s : t->shares) m += s;
            turn += m / t->shares.size() - t->baseShare;
            ++turnN;
        }
    }
    const int games = wins + losses + ties;
    const double pct = games ? (wins + 0.5 * ties) / games : 0.5;
    const double turnaround = turnN ? turn / turnN : 0.0;
    for (const auto& r : LG(w).at("verdicts")) {
        if (!cond(r, "titlesMin", titles, true) || !cond(r, "titlesMax", titles, false) || !cond(r, "tripsMin", trips, true) || !cond(r, "seasonsMin", seasons, true) ||
            !cond(r, "seasonsMax", seasons, false) || !cond(r, "winPctMin", pct, true) || !cond(r, "winPctMax", pct, false) || !cond(r, "turnaroundMin", turnaround, true))
            continue;
        return r.at("line").get<std::string>();
    }
    return "";
}

OJson executive_table(const World& w)
{
    struct Row { std::string id; int seasons = 0, wins = 0, losses = 0, titles = 0, eoy = 0; };
    std::map<std::string, Row> rows;
    for (const auto& t : w.seatTerms) {
        if (t.person == "you" && !w.you.active) continue; // the soak's scripted you isn't a career
        Row& r = rows[t.person];
        r.id = t.person;
        r.seasons += t.seasons; r.wins += t.wins; r.losses += t.losses; r.titles += t.titles; r.eoy += t.eoy;
    }
    std::vector<Row> v;
    for (const auto& [id, r] : rows) v.push_back(r);
    std::stable_sort(v.begin(), v.end(), [](const Row& a, const Row& b) {
        return a.wins != b.wins ? a.wins > b.wins : a.titles != b.titles ? a.titles > b.titles : a.id < b.id;
    });
    OJson out = OJson::array();
    int rank = 0;
    for (const Row& r : v)
        out.push_back({{"rank", ++rank}, {"person", r.id}, {"name", person_name(w, r.id)}, {"seasons", r.seasons}, {"wins", r.wins}, {"losses", r.losses},
                       {"titles", r.titles}, {"execOfYear", r.eoy}, {"hallOfFame", hof_member(w, r.id) != nullptr}});
    return out;
}

OJson legacy_json(const World& w, const std::string& id)
{
    if (!has_legacy(w, id)) return OJson::object();
    const Json& G = LG(w);
    const OJson resume = OJson::parse(resume_json(w, id).dump());
    const std::vector<const SeatTerm*> terms = terms_of(w, id);
    const bool retired = retired_now(w, id);
    OJson page = OJson::object();
    page["title"] = retired ? "Legacy" : "Career so far";
    page["final"] = retired;

    // 1. header
    int first = 0, last = 0;
    std::vector<std::string> clubs;
    for (const SeatTerm* t : terms) {
        first = first ? std::min(first, t->from) : t->from;
        last = std::max(last, term_to(w, *t));
        if (!std::count(clubs.begin(), clubs.end(), t->team)) clubs.push_back(t->team);
    }
    OJson clubNames = OJson::array();
    for (const auto& c : clubs) clubNames.push_back(team_name(w, c));
    const bool knownRep = id == "you" || find_staff(w, id);
    page["header"] = {{"name", person_name(w, id)},
                      {"years", first ? std::to_string(first) + "-" + std::to_string(last) : std::string()},
                      {"clubs", clubNames},
                      {"reputation", knownRep ? resume.value("reputationWord", std::string()) : std::string()},
                      {"difficulty", nullptr}, // #51's badge isn't built: shown when it is
                      {"verdict", legacy_verdict(w, id)}};

    // 2. headline numbers
    page["numbers"] = resume.value("totals", OJson::object());

    // 3. timeline
    struct Ev { int season = 0, order = 0; std::string kind, text; };
    std::vector<Ev> ev;
    std::vector<CareerJob> jobs;
    if (id == "you") jobs = w.you.career;
    else if (const Staff* s = find_staff(w, id)) jobs = s->career;
    else if (const RetiredPerson* r = retired_person(w, id)) jobs = r->career;
    for (const auto& j : jobs)
        if (!j.team.empty()) ev.push_back({j.from, 0, "job", j.role + ", " + team_name(w, j.team)});
    for (const SeatTerm* t : terms) {
        for (int s = t->from; s <= term_to(w, *t); ++s)
            if (champion_of(w, s) == t->team) ev.push_back({s, 3, "title", "Won the championship with the " + team_name(w, t->team)});
        if (t->ended == "fired") ev.push_back({t->to, 9, "fired", t->endLine});
        else if (!t->ended.empty() && !t->endLine.empty()) ev.push_back({t->to, 9, "left", t->endLine});
    }
    const int bigRank = G.value("bigSigningApyRank", 3);
    for (const auto& d : w.deals) {
        bool mine = d.gm == id;
        for (const SeatTerm* t : terms) mine = mine || in_term(w, *t, d.team, d.season);
        if (!mine) continue;
        if (d.kind == "trade") {
            std::string got;
            for (const auto& p : d.playersIn) got += (got.empty() ? "" : ", ") + person_name(w, p);
            if (!got.empty()) ev.push_back({d.season, 5, "trade", "Traded for " + got});
        } else if (d.apyRank > 0 && d.apyRank <= bigRank)
            ev.push_back({d.season, 6, "signing", "Signed " + person_name(w, d.playerId) + " (" + std::to_string(static_cast<int>(std::lround(d.apy / 1e6))) + "M a year)"});
    }
    std::map<int, std::vector<const DraftRecord*>> drafts;
    for (const auto& d : w.draftHistory)
        for (const SeatTerm* t : terms)
            if (in_term(w, *t, d.team, d.year)) { drafts[d.year].push_back(&d); break; }
    for (const auto& [y, picks] : drafts) {
        const DraftRecord* top = picks.front();
        for (const DraftRecord* p : picks)
            if (p->number < top->number) top = p;
        ev.push_back({y, 7, "draft", std::to_string(y) + " draft: " + std::to_string(picks.size()) + " picks, first " + person_name(w, top->playerId) + " (round " +
                                         std::to_string(top->round) + ", pick " + std::to_string(top->number) + ")"});
    }
    std::stable_sort(ev.begin(), ev.end(), [](const Ev& a, const Ev& b) { return a.season != b.season ? a.season < b.season : a.order < b.order; });
    OJson tl = OJson::array();
    for (const auto& e : ev) tl.push_back({{"season", e.season}, {"kind", e.kind}, {"text", e.text}});
    page["timeline"] = tl;

    // 4. per job: the resume's rows
    page["jobs"] = resume.value("rows", OJson::array());

    // 5. the deals: best and worst by hindsight, the share graded B or better
    {
        std::vector<const DealRecord*> mine;
        for (const auto& d : w.deals) {
            bool m = d.gm == id;
            for (const SeatTerm* t : terms) m = m || in_term(w, *t, d.team, d.season);
            if (m && (!d.final_.empty() || !d.running.empty())) mine.push_back(&d);
        }
        std::stable_sort(mine.begin(), mine.end(), [](const DealRecord* a, const DealRecord* b) { return deal_hindsight(*a) > deal_hindsight(*b); });
        int good = 0;
        for (const DealRecord* d : mine) {
            const std::string l = !d->final_.empty() ? d->final_ : d->running;
            good += !l.empty() && (l[0] == 'A' || l[0] == 'B');
        }
        auto row = [&](const DealRecord* d) {
            return OJson{{"season", d->season}, {"team", d->team}, {"kind", d->kind}, {"player", d->playerId}, {"name", person_name(w, d->playerId)},
                         {"grade", !d->final_.empty() ? d->final_ : d->running}};
        };
        const std::size_t n = static_cast<std::size_t>(G.value("listSize", 5));
        OJson best = OJson::array(), worst = OJson::array();
        for (std::size_t i = 0; i < mine.size() && i < n; ++i) best.push_back(row(mine[i]));
        for (std::size_t i = 0; i < mine.size() && i < n; ++i) worst.push_back(row(mine[mine.size() - 1 - i]));
        page["deals"] = {{"graded", static_cast<int>(mine.size())}, {"bOrBetterPct", mine.empty() ? 0.0 : round1(100.0 * good / mine.size())}, {"best", best}, {"worst", worst}};
    }

    // 6. the drafts: best picks, steals, busts, hit rate by round against the league, draftees still playing
    {
        std::vector<std::pair<const DraftRecord*, DraftCareer>> mine;
        std::set<int> years;
        for (const auto& [y, picks] : drafts) {
            years.insert(y);
            for (const DraftRecord* d : picks) mine.push_back({d, draft_career(w, d->playerId)});
        }
        std::map<int, std::pair<int, int>> byRound, league; // round -> picks, hits
        for (const auto& [d, c] : mine) { byRound[d->round].first++; byRound[d->round].second += c.hitSeasons > 0; }
        for (const auto& d : w.draftHistory)
            if (years.count(d.year)) { league[d.round].first++; league[d.round].second += draft_career(w, d.playerId).hitSeasons > 0; }
        const std::size_t n = static_cast<std::size_t>(G.value("listSize", 5));
        auto sorted = mine;
        std::stable_sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) { return draft_worth(a.second) > draft_worth(b.second); });
        OJson best = OJson::array(), steals = OJson::array(), busts = OJson::array(), playing = OJson::array();
        for (const auto& [d, c] : sorted) {
            if (best.size() < n && c.hitSeasons > 0) best.push_back(pick_json(w, *d, c));
            if (steals.size() < n && d->round >= G.value("stealRound", 4) && c.hitSeasons > 0) steals.push_back(pick_json(w, *d, c));
            if (c.playing) playing.push_back(pick_json(w, *d, c));
        }
        for (auto it = sorted.rbegin(); it != sorted.rend() && busts.size() < n; ++it)
            if (it->first->round == 1 && season_now(w) - it->first->year >= G.value("bustSeasons", 3) && it->second.starts < G.value("bustStarts", 16))
                busts.push_back(pick_json(w, *it->first, it->second));
        OJson rounds = OJson::array();
        for (const auto& [r, x] : byRound) {
            const auto l = league.count(r) ? league.at(r) : std::pair<int, int>{0, 0};
            rounds.push_back({{"round", r}, {"picks", x.first}, {"hitPct", x.first ? round1(100.0 * x.second / x.first) : 0.0},
                              {"leagueHitPct", l.first ? round1(100.0 * l.second / l.first) : 0.0}});
        }
        page["drafts"] = {{"picks", static_cast<int>(mine.size())}, {"best", best}, {"steals", steals}, {"busts", busts}, {"hitRateByRound", rounds}, {"stillPlaying", playing}};
    }

    // 7. the trees: executives who came up under him, and the head coaches he hired
    {
        OJson tree = OJson::array();
        for (const auto& t : tree_of(w, id)) {
            const Staff* s = find_staff(w, t);
            tree.push_back({{"person", t}, {"name", person_name(w, t)}, {"now", s ? s->role + (s->teamId.empty() ? std::string() : ", " + team_name(w, s->teamId)) : std::string("Retired")}});
        }
        OJson hcs = OJson::array();
        for (const SeatTerm* t : terms)
            for (const auto& h : t->hcHired) hcs.push_back({{"person", h}, {"name", person_name(w, h)}, {"team", t->team}});
        page["trees"] = {{"executives", tree}, {"headCoachesHired", hcs}};
    }

    // 8. career earnings and the clubs that paid them (kept for you; an AI executive's past pay isn't)
    if (id == "you") {
        OJson by = OJson::array();
        for (const auto& [team, m] : w.you.earningsByTeam) by.push_back({{"team", team}, {"name", team_name(w, team)}, {"earningsM", round1(m)}});
        page["earnings"] = {{"totalM", round1(w.you.earningsM)}, {"byClub", by}};
    } else if (const Staff* s = find_staff(w, id))
        page["earnings"] = {{"salaryNowM", round1(static_cast<double>(s->salary) / 1e6)}, {"note", "past pay isn't kept for other executives"}};

    // 9. where he ranks all-time (the same table AI GMs appear in)
    {
        const OJson table = executive_table(w);
        std::map<std::string, std::vector<std::pair<int, std::string>>> cols;
        for (const auto& r : table)
            for (const char* k : {"seasons", "wins", "titles", "execOfYear"}) cols[k].push_back({r.at(k).get<int>(), r.at("person").get<std::string>()});
        OJson ranks = OJson::object();
        for (auto& [k, v] : cols) {
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            for (std::size_t i = 0; i < v.size(); ++i)
                if (v[i].second == id) {
                    // ties share the better rank
                    std::size_t r = i;
                    while (r > 0 && v[r - 1].first == v[i].first) --r;
                    ranks[k] = static_cast<int>(r + 1);
                }
        }
        OJson top = OJson::array();
        const std::size_t n = static_cast<std::size_t>(G.value("tableSize", 20));
        for (std::size_t i = 0; i < table.size(); ++i)
            if (i < n || table[i].at("person").get<std::string>() == id) top.push_back(table[i]);
        page["rank"] = {{"of", static_cast<int>(table.size())}, {"ranks", ranks}, {"table", top}};
    }

    // 10. the Hall of Fame case (#119): the case word while he works, the vote after he retires
    OJson hof = hof_person_json(w, id);
    hof["difficulty"] = nullptr; // #51: shown beside your case, not a bonus (not built)
    page["hallOfFame"] = hof;

    if (id == "you" && w.you.retired) page["sendOff"] = w.you.sendOff;
    page["notBuilt"] = OJson::array({"difficulty badge (#51)", "the media panel's own voices (#55): the verdict is a rule's line", "Coach of the Year and coordinators' unit ranks (#119 coaches)"});
    return page;
}

void legacy_send_off(World& w, const std::string& lastTeam)
{
    const Json& S = LG(w).at("sendOff");
    You& y = w.you;
    y.retiredSeason = season_now(w);
    y.sendOff.clear();
    auto fill = [](std::string t, const std::string& key, const std::string& v) {
        const auto p = t.find(key);
        if (p != std::string::npos) t.replace(p, key.size(), v);
        return t;
    };
    if (!lastTeam.empty() && w.teams.count(lastTeam)) {
        const double tie = tie_score(w, "owner:" + lastTeam, "you");
        const std::string owner = "The owner of the " + team_name(w, lastTeam);
        y.sendOff.push_back(fill(tie >= S.value("warmFrom", 0.0) ? S.value("ownerWarm", std::string()) : S.value("ownerCold", std::string()), "{owner}", owner));
        // players close to you (#5): their tie to you, strongest first
        std::vector<std::pair<double, std::string>> close;
        for (const auto& p : w.st.players)
            if (p.teamId == lastTeam && p.status != Status::FreeAgent && p.status != Status::DraftProspect)
                if (const double t = tie_score(w, p.id, "you"); t >= S.value("closeTie", 15.0)) close.push_back({t, p.id});
        std::stable_sort(close.begin(), close.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
        for (std::size_t i = 0; i < close.size() && static_cast<int>(i) < S.value("players", 3); ++i)
            y.sendOff.push_back(fill(S.value("player", std::string()), "{player}", person_name(w, close[i].second)));
    }
    int seasons = 0;
    for (const SeatTerm* t : terms_of(w, "you")) seasons += t->seasons;
    const std::string verdict = legacy_verdict(w, "you");
    w.log_tx(lastTeam, "you_send_off", "", y.name + " retires after " + std::to_string(seasons) + (seasons == 1 ? " season" : " seasons") + (verdict.empty() ? "" : ": " + verdict));
}

} // namespace fmgmt
