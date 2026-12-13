// #119 the Hall of Fame (group 13b). See hall_of_fame.h; data: data/league/hall_of_fame.json.
#include "footballmgmt/hall_of_fame.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/person_page.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

const Json& HF(const World& w) { return w.dir.cached("league/hall_of_fame.json"); }
const Json& CASE(const World& w) { return HF(w).at("case"); }
int season_now(const World& w) { return w.year.season; }
double jv(const Json& j, const char* k, double d) { return j.value(k, d); }

const char* kGM = "General manager";

bool front_office_role(const World& w, const std::string& role)
{
    if (role == kGM || role == "President of Football Operations") return true;
    for (const auto& r : w.dir.cached("owner/career.json").at("trees").at("roles"))
        if (r.get<std::string>() == role) return true;
    return false;
}

const SeasonResult* history_of(const World& w, int season)
{
    for (const auto& h : w.history)
        if (h.season == season) return &h;
    return nullptr;
}

std::string champion_of(const World& w, int season)
{
    const SeasonResult* h = history_of(w, season);
    return h ? h->bracket.champion : std::string();
}

std::string name_of(const World& w, const std::string& id)
{
    if (id == "you") return w.you.name;
    if (const Player* p = w.player(id)) return p->name();
    if (const Staff* s = find_staff(w, id)) return s->name();
    if (const RetiredPerson* r = retired_person(w, id)) return r->name();
    return id;
}

// The shared reads, built once per vote (or per page): every player's group, and each (group, season)'s mean
// production among starters, for "his numbers against his position and era".
struct Ctx {
    std::map<std::string, std::string> group;                    // file id -> position group
    std::map<std::pair<std::string, int>, std::pair<double, int>> norm; // (group, season) -> production sum, count
};

// A season's measured value (#119: "the measured value of his peak"). M6 fix: a season the sim played reads his WAR
// (analytics.h, B6); the production line is a placeholder, kept for a season without the sim's numbers.
double season_value(const World& w, const std::string& id, const SeasonLine& l)
{
    const auto s = w.analytics.war.find(l.season);
    if (s == w.analytics.war.end() || s->second.empty()) return l.production;
    const auto it = s->second.find(id);
    return it == s->second.end() ? 0.0 : static_cast<double>(it->second);
}

Ctx build_ctx(const World& w)
{
    Ctx c;
    for (const auto& p : w.st.players) c.group[p.id] = p.group;
    for (const auto& r : w.retiredPeople) {
        if (r.kind == "player" && !r.group.empty()) c.group[r.id] = r.group;
        if (r.kind == "staff" && r.seasonsPlayed > 0) // a player who went into coaching: his playing rows read "Player (QB)"
            for (const auto& j : r.career)
                if (j.role.rfind("Player (", 0) == 0 && j.role.size() > 9) { c.group[r.id] = j.role.substr(8, j.role.size() - 9); break; }
    }
    for (const auto& s : w.st.staff) {
        if (s.seasonsPlayed <= 0) continue;
        for (const auto& j : s.career)
            if (j.role.rfind("Player (", 0) == 0 && j.role.size() > 9) { c.group[s.id] = j.role.substr(8, j.role.size() - 9); break; }
        if (!c.group.count(s.id) && !s.playedGroups.empty()) c.group[s.id] = s.playedGroups.front();
    }
    const int starts = CASE(w).at("player").value("peakStarts", 8);
    for (const auto& [id, f] : w.files) {
        const auto g = c.group.find(id);
        if (g == c.group.end()) continue;
        for (const auto& l : f.seasons)
            if (l.gamesStarted >= starts) {
                auto& n = c.norm[{g->second, l.season}];
                n.first += season_value(w, id, l);
                n.second++;
            }
    }
    return c;
}

std::string word_of(const World& w, double score)
{
    for (const auto& x : CASE(w).at("words"))
        if (score >= x.at("from").get<double>()) return x.at("word").get<std::string>();
    return "Long shot";
}

// ---- the routes

// Player: All-League, Pro Bowls, titles, starter seasons, the peak's measured value against his position and era.
bool player_case(const World& w, const Ctx& c, const std::string& id, HofCase& out)
{
    const auto f = w.files.find(id);
    const auto g = c.group.find(id);
    if (f == w.files.end() || g == c.group.end() || f->second.seasons.empty()) return false;
    // a player still in the league has no playing case yet (his page shows nothing until he's done)
    if (const Player* p = w.player(id); p && p->status != Status::Retired) return false;
    const Json& P = CASE(w).at("player");
    int ap = 0, pb = 0, titles = 0, starter = 0, last = -1;
    std::map<std::string, int> teamSeasons;
    std::vector<double> peaks;
    for (const auto& l : f->second.seasons) {
        last = std::max(last, l.season);
        if (l.allPro > 0) ++ap;
        else if (l.proBowl > 0) ++pb;
        if (!l.teamId.empty() && l.teamId == champion_of(w, l.season)) ++titles;
        if (l.gamesStarted >= P.value("starterStarts", 10)) ++starter;
        if (!l.teamId.empty()) teamSeasons[l.teamId]++;
        if (l.gamesStarted >= P.value("peakStarts", 8)) {
            const auto n = c.norm.find({g->second, l.season});
            if (n != c.norm.end() && n->second.second > 0 && n->second.first > 0) peaks.push_back(season_value(w, id, l) / (n->second.first / n->second.second));
        }
    }
    std::sort(peaks.rbegin(), peaks.rend());
    const std::size_t k = std::min<std::size_t>(peaks.size(), static_cast<std::size_t>(P.value("peakSeasons", 5)));
    double ratio = 1.0;
    if (k > 0) {
        double s = 0;
        for (std::size_t i = 0; i < k; ++i) s += peaks[i];
        ratio = s / static_cast<double>(k);
    }
    const double peak = std::clamp((ratio - 1.0) * jv(P, "peak", 10.0), jv(P, "peakMin", -3.0), jv(P, "peakMax", 6.0));
    out.route = "player";
    out.position = g->second;
    out.score = jv(P, "allLeague", 4.0) * ap + jv(P, "proBowl", 1.5) * pb + jv(P, "title", 1.5) * titles + jv(P, "starterSeason", 0.5) * starter + peak;
    out.value = ratio;
    out.stars = 2.0 * ap + 0.5 * pb + titles;
    out.lastSeason = last;
    std::string team;
    int most = 0;
    for (const auto& [t, n] : teamSeasons)
        if (n > most) { most = n; team = t; }
    out.team = team;
    out.lines.clear();
    if (ap) out.lines.push_back(std::to_string(ap) + " All-League");
    if (pb) out.lines.push_back(std::to_string(pb) + " more Pro Bowls");
    if (titles) out.lines.push_back(std::to_string(titles) + (titles == 1 ? " title" : " titles"));
    out.lines.push_back(std::to_string(starter) + " seasons as a starter");
    out.lines.push_back(ratio >= 1.15 ? "Peak well above his position" : ratio >= 1.0 ? "Peak above his position" : "Peak below his position's starters");
    return true;
}

// Coach: wins and win rate as a head coach, playoff wins, titles, his tree. (Coach of the Year and a coordinator's
// unit ranks aren't kept yet: not counted.)
bool coach_case(const World& w, const std::string& id, HofCase& out)
{
    std::vector<CareerJob> jobs;
    int lastCoaching = -1;
    bool retired = false;
    if (const Staff* s = find_staff(w, id)) jobs = s->career;
    else if (const RetiredPerson* r = retired_person(w, id); r && r->kind == "staff") { jobs = r->career; retired = true; }
    else return false;
    if (!retired) return false; // eligible 5 seasons after his last game: a working coach has no case yet
    const RetiredPerson* r = retired_person(w, id);
    int wins = 0, losses = 0, ties = 0, pw = 0, titles = 0, seasons = 0;
    std::map<std::string, int> teamSeasons;
    bool any = false;
    for (const auto& j : jobs) {
        if (j.team.empty() || !is_coach_role(w, j.role)) continue;
        any = true;
        const int to = j.to ? j.to : r->season;
        lastCoaching = std::max(lastCoaching, to);
        if (j.role != "Head coach") continue;
        for (int s = j.from; s <= to; ++s) {
            const SeasonResult* h = history_of(w, s);
            if (!h) continue;
            for (const auto& rec : h->standings.teams)
                if (rec.teamId == j.team) {
                    wins += rec.w; losses += rec.l; ties += rec.t;
                    ++seasons;
                    teamSeasons[j.team]++;
                }
            for (const auto& rd : h->bracket.rounds)
                for (const auto& g : rd.games) pw += g.winner == j.team;
            titles += h->bracket.champion == j.team;
        }
    }
    if (!any) return false;
    const Json& C = CASE(w).at("coach");
    const int games = wins + losses + ties;
    const double pct = games ? (wins + 0.5 * ties) / games : 0.5;
    int tree = 0;
    for (const auto& s : w.st.staff) tree += s.mentor == id;
    out.route = "coach";
    out.position = "Head coach";
    out.score = jv(C, "win", 0.08) * wins + jv(C, "playoffWin", 1.0) * pw + jv(C, "title", 5.0) * titles + jv(C, "treeMember", 0.5) * tree +
                (seasons >= C.value("winPctSeasons", 5) ? jv(C, "winPct", 20.0) * (pct - 0.5) : 0.0);
    out.value = pct;
    out.stars = 2.0 * titles + 0.5 * pw;
    out.lastSeason = lastCoaching;
    int most = 0;
    for (const auto& [t, n] : teamSeasons)
        if (n > most) { most = n; out.team = t; }
    out.lines.clear();
    out.lines.push_back(std::to_string(wins) + "-" + std::to_string(losses) + (ties ? "-" + std::to_string(ties) : "") + " as a head coach");
    if (pw) out.lines.push_back(std::to_string(pw) + " playoff wins");
    if (titles) out.lines.push_back(std::to_string(titles) + (titles == 1 ? " title" : " titles"));
    if (tree) out.lines.push_back(std::to_string(tree) + " from his tree");
    return true;
}

// Contributor: titles and playoff runs under him, Executive of the Year, deal grades and drafted starters, his tree.
bool contributor_case(const World& w, const std::string& id, HofCase& out)
{
    int titles = 0, conf = 0, pw = 0, trips = 0, eoy = 0, dev = 0, last = -1, seasons = 0;
    bool open = false, any = false;
    std::map<std::string, int> teamSeasons;
    std::vector<const SeatTerm*> terms;
    for (const auto& t : w.seatTerms) {
        if (t.person != id) continue;
        any = true;
        terms.push_back(&t);
        titles += t.titles; conf += t.confTitles; pw += t.playoffWins; trips += t.trips; eoy += t.eoy; dev += t.devStarts; seasons += t.seasons;
        teamSeasons[t.team] += t.seasons;
        if (t.to == 0) open = true;
        last = std::max(last, t.to ? t.to : season_now(w));
    }
    if (!any) return false;
    // still working: eligible at 70 (an AI executive; you have no age, so you wait for your retirement)
    bool working = open;
    int age = -1;
    if (id == "you") working = working || !w.you.retired;
    else if (const Staff* s = find_staff(w, id)) {
        age = s->age;
        working = working || (!s->teamId.empty() && front_office_role(w, s->role));
    }
    if (working) {
        if (age < 0 || age < HF(w).value("contributorAge", 70)) last = 99999; // not yet
        else last = season_now(w) - HF(w).value("eligibleAfter", 5);        // at 70: eligible now
    } else if (id == "you" && w.you.retiredSeason >= 0) last = std::max(last, w.you.retiredSeason);
    // deals graded B or better (his clubs, his years)
    int dealN = 0, good = 0;
    for (const SeatTerm* t : terms)
        for (const auto& d : w.deals) {
            if (d.team != t->team || d.season < t->from || (t->to && d.season > t->to)) continue;
            const std::string letter = !d.final_.empty() ? d.final_ : d.running;
            if (letter.empty()) continue;
            ++dealN;
            good += letter[0] == 'A' || letter[0] == 'B';
        }
    const double share = dealN >= 5 ? static_cast<double>(good) / dealN : 0.5;
    const Json& C = CASE(w).at("contributor");
    const int tree = static_cast<int>(tree_of(w, id).size());
    out.route = "contributor";
    out.position = id == "you" ? "President of Football Operations" : kGM;
    out.score = jv(C, "title", 6.0) * titles + jv(C, "conferenceTitle", 1.5) * conf + jv(C, "playoffWin", 0.8) * pw + jv(C, "trip", 0.5) * trips +
                jv(C, "execOfYear", 3.0) * eoy + jv(C, "dealsBOrBetter", 4.0) * (share - 0.5) * 2.0 + jv(C, "draftedStarter", 0.1) * dev + jv(C, "treeMember", 0.5) * tree;
    out.value = share;
    out.stars = 2.0 * titles + eoy;
    out.lastSeason = last;
    int most = 0;
    for (const auto& [t, n] : teamSeasons)
        if (n > most) { most = n; out.team = t; }
    out.lines.clear();
    out.lines.push_back(std::to_string(seasons) + " seasons running a club");
    if (titles) out.lines.push_back(std::to_string(titles) + (titles == 1 ? " title" : " titles"));
    if (trips) out.lines.push_back(std::to_string(trips) + " playoff trips, " + std::to_string(pw) + " playoff wins");
    if (eoy) out.lines.push_back(std::to_string(eoy) + " Executive of the Year");
    if (dealN >= 5) out.lines.push_back(std::to_string(static_cast<int>(std::lround(100.0 * share))) + " % of his deals graded B or better");
    if (tree) out.lines.push_back(std::to_string(tree) + " executives from his tree");
    return true;
}

HofCase case_with(const World& w, const Ctx& c, const std::string& id)
{
    HofCase best;
    bool have = false;
    auto consider = [&](HofCase x) {
        x.word = word_of(w, x.score);
        if (!have || x.score > best.score) { best = x; have = true; }
    };
    HofCase x;
    if (player_case(w, c, id, x)) consider(x);
    HofCase y;
    if (coach_case(w, id, y)) consider(y);
    HofCase z;
    if (contributor_case(w, id, z)) consider(z);
    if (!have) return HofCase{};
    best.person = id;
    best.name = name_of(w, id);
    best.eligibleFrom = best.lastSeason >= 99999 ? -1 : best.lastSeason + HF(w).value("eligibleAfter", 5);
    return best;
}

// everyone who might have a case: retired players and staff, ex-players coaching now, every seat holder
std::vector<std::string> case_ids(const World& w)
{
    std::set<std::string> ids;
    for (const auto& r : w.retiredPeople) ids.insert(r.id);
    for (const auto& s : w.st.staff)
        if (s.seasonsPlayed > 0) ids.insert(s.id);
    for (const auto& t : w.seatTerms) ids.insert(t.person);
    return {ids.begin(), ids.end()};
}

std::vector<HofCase> candidates_with(const World& w, const Ctx& c)
{
    std::vector<HofCase> v;
    for (const auto& id : case_ids(w)) {
        if (id == "you" && !w.you.active) continue;
        HofCase k = case_with(w, c, id);
        if (k.person.empty() || !hof_eligible(w, k)) continue;
        v.push_back(std::move(k));
    }
    std::stable_sort(v.begin(), v.end(), [](const HofCase& a, const HofCase& b) { return a.score != b.score ? a.score > b.score : a.person < b.person; });
    return v;
}

std::string route_label(const std::string& route, const std::string& position)
{
    if (route == "player") return position;
    if (route == "coach") return "coach";
    return "contributor";
}

void announce(World& w, const HofEntry& e)
{
    const std::string what = "Hall of Fame class of " + std::to_string(e.classYear) + ": " + e.name + " (" + route_label(e.route, e.position) + ")" +
                             (e.senior ? ", the seniors ballot" : "");
    w.log_tx(w.teams.count(e.team) ? e.team : std::string(), "hof_class", e.person, what);
    // section 8: a former player or coach of yours going in names you if you drafted or hired him (a small nod)
    if (!w.you.active || e.person == "you") return;
    bool yours = false;
    for (const auto& t : w.seatTerms) {
        if (t.person != "you") continue;
        const int to = t.to ? t.to : season_now(w);
        if (const auto f = w.files.find(e.person); f != w.files.end() && f->second.draftedBy == t.team && f->second.draftYear >= t.from && f->second.draftYear <= to) yours = true;
        if (std::count(t.hcHired.begin(), t.hcHired.end(), e.person)) yours = true;
    }
    if (!yours) return;
    w.you.reputation = std::clamp(w.you.reputation + HF(w).value("yourNod", 0.2), 1.0, 20.0);
    w.log_tx(w.you.team, "hof_you", e.person, e.name + " goes into the Hall of Fame; " + w.you.name + " brought him in");
}

} // namespace

// ---------------------------------------------------------------- the API

HofCase hof_case(const World& w, const std::string& id)
{
    if (id == "you" && !w.you.active) return HofCase{};
    const Ctx c = build_ctx(w);
    return case_with(w, c, id);
}

bool hof_eligible(const World& w, const HofCase& c)
{
    if (c.person.empty() || c.eligibleFrom < 0 || hof_member(w, c.person) || w.hall.removed.count(c.person)) return false;
    return season_now(w) >= c.eligibleFrom;
}

std::vector<HofCase> hof_candidates(const World& w)
{
    const Ctx c = build_ctx(w);
    return candidates_with(w, c);
}

const HofEntry* hof_member(const World& w, const std::string& id)
{
    for (const auto& e : w.hall.members)
        if (e.person == id) return &e;
    return nullptr;
}

std::string hof_line(const World& w, const std::string& id)
{
    const HofEntry* e = hof_member(w, id);
    return e ? "Hall of Fame, class of " + std::to_string(e->classYear) : std::string();
}

void hall_of_fame_init(World& w)
{
    if (w.hall.seeded) return;
    w.hall.seeded = true;
    const Json& H = HF(w);
    // the committee: a beat writer per market, national writers to about 40
    Rng r(w.seed ^ Rng::hash("hall-of-fame/committee"), 59);
    int n = 0;
    auto add = [&](const std::string& lean, const std::string& market) {
        HofVoter v;
        v.id = "hofv:" + std::to_string(++n);
        v.name = (w.gen.first.empty() ? std::string("Pat") : r.pick(w.gen.first)) + " " + (w.gen.last.empty() ? std::string("Writer") : r.pick(w.gen.last));
        v.lean = lean;
        v.market = market;
        w.hall.committee.push_back(v);
    };
    for (const auto& t : w.L.teams) add("beat", t.id);
    const Json& C = H.at("committee");
    const int national = std::max(C.value("minNational", 4), C.value("size", 40) - static_cast<int>(w.L.teams.size()));
    const Json& leans = C.at("nationalLeans");
    for (int i = 0; i < national; ++i) add(leans[static_cast<std::size_t>(i) % leans.size()].get<std::string>(), "");
    // the set history's classes (Q6): generated people until the shipped history exists
    const Json& S = H.at("seed");
    std::vector<double> sizes;
    for (const auto& x : S.at("classSize")) sizes.push_back(x.get<double>());
    std::vector<std::string> routes;
    std::vector<double> routeW;
    for (auto it = S.at("routes").begin(); it != S.at("routes").end(); ++it) { routes.push_back(it.key()); routeW.push_back(it.value().get<double>()); }
    const Json& honours = w.dir.cached("league/honours.json").at("allLeague");
    std::vector<std::string> positions;
    std::vector<double> posW;
    for (auto it = honours.begin(); it != honours.end(); ++it) { positions.push_back(it.key()); posW.push_back(it.value().get<double>()); }
    Rng s(w.seed ^ Rng::hash("hall-of-fame/seed"), 67);
    const int first = w.L.founded + S.value("firstClassAfter", 17), lastClass = season_now(w); // the save's first vote elects next year's class
    int k = 0;
    for (int y = first; y <= lastClass; ++y) {
        const int count = s.weighted(sizes);
        for (int i = 0; i < count; ++i) {
            HofEntry e;
            e.person = "seed:" + std::to_string(++k);
            e.name = (w.gen.first.empty() ? std::string("Hall") : s.pick(w.gen.first)) + " " + (w.gen.last.empty() ? std::string("Famer") : s.pick(w.gen.last));
            e.route = routes[static_cast<std::size_t>(s.weighted(routeW))];
            e.position = e.route == "player" ? positions[static_cast<std::size_t>(s.weighted(posW))] : e.route == "coach" ? "Head coach" : kGM;
            e.team = w.L.teams[static_cast<std::size_t>(s.below(static_cast<int>(w.L.teams.size())))].id;
            e.classYear = y;
            e.seeded = e.inducted = true;
            e.share = 1.0;
            w.hall.members.push_back(e);
        }
    }
}

const HofVote& hall_of_fame_vote(World& w)
{
    hall_of_fame_init(w);
    const Json& H = HF(w);
    const int season = season_now(w);
    for (const auto& v : w.hall.votes)
        if (v.season == season) return v;
    HofVote vote;
    vote.season = season;
    vote.classYear = season + 1;
    vote.day = w.today;
    const Ctx c = build_ctx(w);
    const std::vector<HofCase> all = candidates_with(w, c);
    const int seniorsAfter = H.value("seniorsAfter", 25);
    std::vector<const HofCase*> regular, seniors;
    for (const auto& k : all) (season - k.eligibleFrom >= seniorsAfter ? seniors : regular).push_back(&k);
    // semifinalists: the best cases; finalists: the committee's cut (the case with its year-to-year read)
    std::vector<const HofCase*> semis(regular.begin(), regular.begin() + std::min<std::ptrdiff_t>(static_cast<std::ptrdiff_t>(regular.size()), H.value("semifinalists", 25)));
    for (const HofCase* k : semis) vote.semifinalists.push_back(k->person);
    const double noise = H.value("finalistNoise", 1.0);
    KeyedNoise kn{w.seed ^ Rng::hash("hall-of-fame/finalists")};
    std::vector<std::pair<double, const HofCase*>> cut;
    for (const HofCase* k : semis) cut.push_back({k->score + kn.gauss(k->person + "/" + std::to_string(season)) * noise, k});
    std::stable_sort(cut.begin(), cut.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second->person < b.second->person; });
    std::vector<const HofCase*> ballot;
    for (std::size_t i = 0; i < cut.size() && static_cast<int>(i) < H.value("finalists", 15); ++i) ballot.push_back(cut[i].second);
    // the seniors nominee (one a year at most; never a long shot)
    int sn = 0;
    std::vector<bool> senior(ballot.size(), false);
    for (const HofCase* k : seniors) {
        if (sn >= H.value("seniorsPerYear", 1)) break;
        if (k->word == "Long shot") continue;
        ballot.push_back(k);
        senior.push_back(true);
        ++sn;
    }
    // the ballots: each voter yes or no on each finalist, by the case word, his lean and the wait
    const Json& O = H.at("odds");
    double mv = 0, ms = 0, sv = 0, ss = 0;
    for (const HofCase* k : ballot) { mv += k->value; ms += k->stars; }
    if (!ballot.empty()) { mv /= ballot.size(); ms /= ballot.size(); }
    for (const HofCase* k : ballot) { sv += (k->value - mv) * (k->value - mv); ss += (k->stars - ms) * (k->stars - ms); }
    sv = ballot.size() > 1 ? std::sqrt(sv / ballot.size()) : 0.0;
    ss = ballot.size() > 1 ? std::sqrt(ss / ballot.size()) : 0.0;
    const double lean = O.value("lean", 0.04);
    Rng r(w.seed ^ Rng::hash("hall-of-fame/vote/" + std::to_string(season)), 61);
    std::vector<int> yes(ballot.size(), 0);
    for (const auto& v : w.hall.committee) {
        std::vector<std::string>& mine = vote.ballots[v.id];
        for (std::size_t i = 0; i < ballot.size(); ++i) {
            const HofCase& k = *ballot[i];
            double p = O.at("base").value(k.word, 0.5);
            if (v.lean == "analytics" && sv > 1e-9) p += lean * std::clamp((k.value - mv) / sv, -1.0, 1.0);
            if (v.lean == "hot_take" && ss > 1e-9) p += lean * std::clamp((k.stars - ms) / ss, -1.0, 1.0);
            if (v.lean == "beat" && !v.market.empty() && v.market == k.team) p += lean;
            p += std::min(O.value("waitMax", 0.03), O.value("waitPerSeason", 0.003) * std::max(0, season - k.eligibleFrom));
            if (r.chance(std::clamp(p, 0.01, 0.999))) { ++yes[i]; mine.push_back(k.person); }
        }
    }
    const double size = static_cast<double>(std::max<std::size_t>(1, w.hall.committee.size()));
    std::vector<std::size_t> order;
    for (std::size_t i = 0; i < ballot.size(); ++i) {
        HofFinalist f;
        f.person = ballot[i]->person;
        f.name = ballot[i]->name;
        f.route = ballot[i]->route;
        f.word = ballot[i]->word;
        f.caseScore = round1(ballot[i]->score);
        f.yes = yes[i];
        f.share = yes[i] / size;
        f.seasonsEligible = season - ballot[i]->eligibleFrom;
        f.senior = senior[i];
        vote.finalists.push_back(f);
        if (f.share >= H.value("threshold", 0.95)) order.push_back(i);
    }
    std::stable_sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        const auto& x = vote.finalists[a];
        const auto& y = vote.finalists[b];
        return x.share != y.share ? x.share > y.share : x.caseScore != y.caseScore ? x.caseScore > y.caseScore : x.person < y.person;
    });
    if (order.size() > static_cast<std::size_t>(H.value("maxClass", 4))) order.resize(static_cast<std::size_t>(H.value("maxClass", 4)));
    for (std::size_t i : order) {
        HofFinalist& f = vote.finalists[i];
        f.elected = true;
        HofEntry e;
        e.person = f.person;
        e.name = f.name;
        e.route = f.route;
        e.position = ballot[i]->position;
        e.team = ballot[i]->team;
        e.classYear = vote.classYear;
        e.voteSeason = season;
        e.share = f.share;
        e.senior = f.senior;
        w.hall.members.push_back(e);
        announce(w, e);
    }
    if (order.empty()) w.log_tx("", "hof_none", "", "No one reaches 95 % for the Hall of Fame class of " + std::to_string(vote.classYear));
    w.hall.votes.push_back(std::move(vote));
    return w.hall.votes.back();
}

void hall_of_fame_ceremony(World& w)
{
    for (auto& e : w.hall.members) {
        if (e.inducted) continue;
        e.inducted = true;
        w.log_tx(w.teams.count(e.team) ? e.team : std::string(), "hof_inducted", e.person,
                 e.name + " inducted into the Hall of Fame (class of " + std::to_string(e.classYear) + ")");
    }
}

void hall_of_fame_daily(World& w)
{
    if (!w.hall.seeded) hall_of_fame_init(w);
    const Json& H = HF(w);
    if (!w.year.playoffRounds.empty() && w.today == w.year.playoffRounds.back() - H.value("voteDaysBeforeChampionship", 7)) hall_of_fame_vote(w);
    bool hasEvent = false;
    for (const auto& e : w.year.events) hasEvent = hasEvent || e.id == H.value("inductionEvent", std::string("summer"));
    if (hasEvent && w.today == w.year.day_of(H.value("inductionEvent", std::string("summer")))) hall_of_fame_ceremony(w);
}

// ---------------------------------------------------------------- views

OJson hof_person_json(const World& w, const std::string& id)
{
    OJson out = OJson::object();
    if (const HofEntry* e = hof_member(w, id)) {
        out["status"] = e->inducted ? "member" : "elected";
        out["line"] = "Hall of Fame, class of " + std::to_string(e->classYear);
        out["route"] = e->route;
        out["share"] = round1(100.0 * e->share);
        if (e->byCommissioner) out["byCommissioner"] = true;
        return out;
    }
    const HofCase c = hof_case(w, id);
    if (c.person.empty()) return out;
    out["route"] = c.route;
    out["caseWord"] = c.word; // #119 Q4 (the proposal's own four words; see the inferences note on #24 ladder E)
    out["case"] = c.lines;
    if (w.hall.removed.count(id)) out["status"] = "removed";
    else if (c.eligibleFrom < 0) out["status"] = "still working";
    else if (season_now(w) < c.eligibleFrom) {
        out["status"] = "not yet eligible";
        out["eligibleFrom"] = c.eligibleFrom;
    } else out["status"] = season_now(w) - c.eligibleFrom >= HF(w).value("seniorsAfter", 25) ? "seniors ballot" : "eligible";
    // his ballots so far (public after each vote)
    OJson ballots = OJson::array();
    for (const auto& v : w.hall.votes)
        for (const auto& f : v.finalists)
            if (f.person == id) ballots.push_back({{"class", v.classYear}, {"sharePct", round1(100.0 * f.share)}, {"elected", f.elected}});
    int semis = 0;
    for (const auto& v : w.hall.votes) semis += std::count(v.semifinalists.begin(), v.semifinalists.end(), id) > 0;
    out["finalistBallots"] = ballots;
    out["semifinalistYears"] = semis;
    return out;
}

OJson hall_of_fame_json(const World& w)
{
    OJson classes = OJson::object();
    for (const auto& e : w.hall.members) {
        const std::string y = std::to_string(e.classYear);
        if (!classes.contains(y)) classes[y] = OJson::array();
        OJson m = {{"person", e.person}, {"name", e.name}, {"route", e.route}, {"position", e.position}, {"team", e.team}, {"inducted", e.inducted}};
        if (e.seeded) m["setHistory"] = true;
        if (e.senior) m["senior"] = true;
        if (e.byCommissioner) m["byCommissioner"] = true;
        if (!e.seeded && !e.byCommissioner) m["sharePct"] = round1(100.0 * e.share);
        classes[y].push_back(m);
    }
    OJson votes = OJson::array();
    for (const auto& v : w.hall.votes) {
        OJson fin = OJson::array();
        for (const auto& f : v.finalists)
            fin.push_back({{"person", f.person}, {"name", f.name}, {"route", f.route}, {"caseWord", f.word}, {"yes", f.yes}, {"sharePct", round1(100.0 * f.share)},
                           {"elected", f.elected}, {"senior", f.senior}, {"seasonsEligible", f.seasonsEligible}});
        OJson ballots = OJson::object();
        for (const auto& [vid, list] : v.ballots) ballots[vid] = list;
        votes.push_back({{"season", v.season}, {"classYear", v.classYear}, {"semifinalists", v.semifinalists}, {"finalists", fin}, {"ballots", ballots}});
    }
    OJson committee = OJson::array();
    for (const auto& v : w.hall.committee) committee.push_back({{"id", v.id}, {"name", v.name}, {"lean", v.lean}, {"market", v.market}});
    return {{"members", static_cast<int>(w.hall.members.size())}, {"classes", classes}, {"votes", votes}, {"committee", committee}};
}

OJson hof_team_json(const World& w, const std::string& team)
{
    OJson out = OJson::array();
    for (const auto& e : w.hall.members)
        if (e.team == team) out.push_back({{"person", e.person}, {"name", e.name}, {"route", e.route}, {"position", e.position}, {"class", e.classYear}});
    return out;
}

// ---------------------------------------------------------------- Commissioner mode

std::string hof_commissioner_induct(World& w, const std::string& id)
{
    if (hof_member(w, id)) return "already in the Hall of Fame";
    HofCase c = hof_case(w, id);
    if (c.person.empty()) return "no Hall of Fame case (no record as a player, coach or executive)";
    hall_of_fame_init(w);
    w.hall.removed.erase(id);
    HofEntry e;
    e.person = id;
    e.name = c.name;
    e.route = c.route;
    e.position = c.position;
    e.team = c.team;
    e.classYear = season_now(w) + 1;
    e.byCommissioner = e.inducted = true;
    e.share = 0;
    w.hall.members.push_back(e);
    w.log_tx(w.teams.count(e.team) ? e.team : std::string(), "hof_inducted", id, e.name + " inducted into the Hall of Fame by the commissioner");
    return "";
}

std::string hof_commissioner_remove(World& w, const std::string& id)
{
    const auto it = std::find_if(w.hall.members.begin(), w.hall.members.end(), [&](const HofEntry& e) { return e.person == id; });
    if (it == w.hall.members.end()) return "not in the Hall of Fame";
    const std::string name = it->name, team = it->team;
    w.hall.members.erase(it);
    w.hall.removed.insert(id);
    w.log_tx(w.teams.count(team) ? team : std::string(), "hof_removed", id, name + " removed from the Hall of Fame by the commissioner");
    return "";
}

// ---------------------------------------------------------------- soak

Json hall_soak_report(const World& w)
{
    Json out = Json::object();
    const Json& H = HF(w);
    double sum = 0;
    int mn = 1 << 30, mx = 0;
    for (const auto& v : w.hall.votes) {
        int n = 0;
        for (const auto& f : v.finalists) n += f.elected;
        sum += n;
        mn = std::min(mn, n);
        mx = std::max(mx, n);
    }
    const int votes = static_cast<int>(w.hall.votes.size());
    out["votes"] = votes;
    out["perYear"] = votes ? sum / votes : -1.0;
    out["minYear"] = votes ? mn : -1;
    out["maxYear"] = votes ? mx : -1;
    // only era-defining careers: inducted players among long careers (retired in the save, eligible)
    const int longCareer = H.value("longCareer", 8);
    int longN = 0, longIn = 0;
    std::map<std::string, int> byGroup;
    for (const auto& r : w.retiredPeople) {
        if (r.kind != "player" || r.seasonsPlayed < longCareer) continue;
        ++longN;
        const HofEntry* e = hof_member(w, r.id);
        longIn += e && !e->seeded;
    }
    for (const auto& e : w.hall.members)
        if (!e.seeded && e.route == "player") byGroup[e.position]++;
    out["longCareers"] = longN;
    out["longCareersInducted"] = longIn;
    out["longCareerOneIn"] = longIn ? static_cast<double>(longN) / longIn : -1.0;
    Json g = Json::object();
    for (const auto& [k, n] : byGroup) g[k] = n;
    out["playersByGroup"] = g;
    // executives: long-serving GMs (10+ seasons) out of the game, inducted or not; titles and awards of those inducted
    std::map<std::string, std::pair<int, double>> exec; // person -> seasons, titles + EOY
    for (const auto& t : w.seatTerms) {
        auto& x = exec[t.person];
        x.first += t.seasons;
        x.second += t.titles + t.eoy;
    }
    int longGm = 0, longGmIn = 0;
    double inMerit = 0, outMerit = 0;
    int inN = 0, outN = 0;
    for (const auto& [id, x] : exec) {
        if (x.first < 10) continue;
        const bool gone = id != "you" ? !find_staff(w, id) || find_staff(w, id)->role != kGM : w.you.retired;
        if (!gone) continue;
        ++longGm;
        if (const HofEntry* e = hof_member(w, id); e && !e->seeded) { ++longGmIn; inMerit += x.second; ++inN; }
        else { outMerit += x.second; ++outN; }
    }
    out["longServingGms"] = longGm;
    out["longServingGmsInductedPct"] = longGm ? 100.0 * longGmIn / longGm : -1.0;
    out["contributorsTitlesAwardsIn"] = inN ? inMerit / inN : -1.0;
    out["contributorsTitlesAwardsOut"] = outN ? outMerit / outN : -1.0;
    return out;
}

} // namespace fmgmt
