// #16 your career (group 8 M3). See seat.h. Data: data/owner/career.json, data/owner/interviews.json.
#include "footballmgmt/seat.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/legacy.h"
#include "footballmgmt/news.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

const char* kGM = "General manager";
const char* kYouRole = "President of Football Operations";

const Json& SC(const World& w) { return w.dir.cached("owner/career.json"); }
const Json& IV(const World& w) { return w.dir.cached("owner/interviews.json"); }
const Json& SCR(const World& w) { return w.dir.cached("staff/career.json"); }
double jv(const Json& j, const char* k, double d) { return j.value(k, d); }
int season_now(const World& w) { return w.year.season; }
std::string owner_id(const std::string& team) { return "owner:" + team; }
Rng rng_of(const World& w, const std::string& key) { return Rng(w.seed ^ Rng::hash("seat/" + key), 97); }
double gaussk(const World& w, const std::string& key, double sd) { return KeyedNoise{w.seed ^ Rng::hash("seat-noise")}.gauss(key) * sd; }

// the last season he served: in the offseason before the next season's games, the one just played
int last_served(const World& w)
{
    if (w.year.weekGames.empty()) return season_now(w);
    return w.today < w.year.weekGames.front() ? season_now(w) - 1 : season_now(w);
}

Staff* gm_staff(World& w, const std::string& team)
{
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.role == kGM) return &s;
    return nullptr;
}
const Staff* gm_staff(const World& w, const std::string& team)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == kGM) return &s;
    return nullptr;
}

const TeamRecord* record_now(const World& w, const std::string& team)
{
    for (const auto& r : w.season.standings.teams)
        if (r.teamId == team) return &r;
    return nullptr;
}

double share_in(const World& w, int season, const std::string& team)
{
    if (w.season.season == season)
        if (const TeamRecord* r = record_now(w, team); r && r->w + r->l + r->t > 0) return r->pct();
    for (auto it = w.history.rbegin(); it != w.history.rend(); ++it)
        if (it->season == season)
            for (const auto& r : it->standings.teams)
                if (r.teamId == team) return r.pct();
    return -1;
}

// the club's win share the season before he arrived (the turnaround's base)
double share_before_arrival(const World& w, const std::string& team)
{
    const double s = share_in(w, seat_deal_start(w) - 1, team);
    return s < 0 ? 0.5 : s;
}

SeatTerm* open_term(World& w, const std::string& person, const std::string& team)
{
    for (auto& t : w.seatTerms)
        if (t.person == person && t.team == team && t.to == 0) return &t;
    return nullptr;
}

SeatTerm& start_term(World& w, const std::string& person, const std::string& team)
{
    SeatTerm t;
    t.person = person;
    t.team = team;
    t.from = seat_deal_start(w);
    t.fromDay = w.today;
    t.baseShare = share_before_arrival(w, team);
    w.seatTerms.push_back(t);
    return w.seatTerms.back();
}

std::string record_line(const SeatTerm& t)
{
    return std::to_string(t.wins) + "-" + std::to_string(t.losses) + (t.ties ? "-" + std::to_string(t.ties) : "") + " in " + std::to_string(t.seasons) +
           (t.seasons == 1 ? " season" : " seasons");
}

void end_term(World& w, const std::string& person, const std::string& team, const std::string& ended, const std::string& why)
{
    SeatTerm* t = open_term(w, person, team);
    if (!t) return;
    t->to = std::max(t->from, last_served(w));
    if (t->seasons == 0) t->to = t->from; // gone before his first season
    t->ended = ended;
    t->endDay = w.today;
    const std::string what = ended == "fired" ? "Fired" : ended == "not_renewed" ? "Not renewed" : ended == "retired" ? "Retired" : ended == "left" ? "Left" : ended == "resigned" ? "Resigned" : "Replaced";
    t->endLine = what + ", " + std::to_string(t->to) + ": " + record_line(*t) + (why.empty() ? "" : " (" + why + ")");
    // cap health when he left
    const int cs = cap_season(w);
    const Money cap = league_cap(w, cs);
    if (cap > 0) {
        t->capSpaceAtExit = static_cast<double>(cap_room(w, team, cs)) / 1e6;
        t->commitAtExit = static_cast<double>(team_cap_used(w, team, cs + 1)) / 1e6;
    }
    double age = 0;
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) { age += p->age; ++n; }
    t->ageAtExit = n ? age / n : -1;
    seat_count(w, "termsEnded");
    seat_count(w, "tenureSum", t->seasons);
}

// ---- the owner's read of a candidate (section 4): the same formula for everyone
struct ResumeRead {
    bool any = false;
    double recent = 0, playoffs = 0, turnaround = 0, development = 0, cap = 0, titles = 0, goals = 0;
};

ResumeRead read_resume(const World& w, const std::string& id)
{
    ResumeRead r;
    std::vector<double> shares;
    int seasons = 0, trips = 0, pw = 0, titles = 0, conf = 0, dev = 0, met = 0, goals = 0;
    double turn = 0, dead = 0;
    for (const auto& t : w.seatTerms) {
        if (t.person != id || t.seasons == 0) continue;
        r.any = true;
        for (double s : t.shares) shares.push_back(s);
        seasons += t.seasons;
        trips += t.trips;
        pw += t.playoffWins;
        titles += t.titles;
        conf += t.confTitles;
        dev += t.devStarts;
        met += t.primaryMet + t.secondaryMet;
        goals += t.primaryN + t.secondaryN;
        double mean = 0;
        for (double s : t.shares) mean += s;
        if (!t.shares.empty()) turn += (mean / t.shares.size() - t.baseShare) * t.seasons;
        dead += t.deadSum;
    }
    if (!r.any || seasons == 0) return r;
    // recent seasons weigh most (the last three)
    double rs = 0, rw = 0;
    for (std::size_t i = 0; i < shares.size(); ++i) {
        const double wt = shares.size() - i <= 3 ? 1.0 : 0.3;
        rs += wt * shares[i];
        rw += wt;
    }
    r.recent = std::clamp((rs / rw - 0.5) * 4.0, -1.5, 1.5);
    r.playoffs = std::clamp((trips + 0.5 * pw) / static_cast<double>(seasons) * 2.0 - 0.8, -1.0, 1.5);
    r.turnaround = std::clamp(turn / seasons * 4.0, -1.5, 1.5);
    r.development = std::clamp((dev / static_cast<double>(seasons) - 2.5) / 2.5, -1.0, 1.5);
    r.cap = std::clamp(-(dead / seasons - 6.0) / 6.0, -1.0, 1.0);
    r.titles = std::clamp(titles + 0.3 * conf + 0.05 * pw, 0.0, 2.0);
    r.goals = goals ? std::clamp((static_cast<double>(met) / goals - 0.5) * 2.0, -1.0, 1.0) : 0.0;
    return r;
}

double lean(const World& w, const std::string& team, const char* scale, bool high)
{
    const OwnerState& o = w.teams.at(team).owner;
    const int v = o.scales.count(scale) ? o.scales.at(scale) : 10;
    const double x = (v - 10.5) / 9.5;
    return 1.0 + jv(SC(w).at("rank"), "lean", 0.8) * (high ? x : -x);
}

int seasons_out(const World& w, const std::string& id)
{
    if (id == "you") return w.you.outSince < 0 ? 0 : std::max(0, season_now(w) - w.you.outSince);
    const Staff* s = find_staff(w, id);
    return s && s->teamId.empty() ? s->unhiredSeasons : 0;
}

// days since he was last fired from a seat (-1 never)
int days_since_fired(const World& w, const std::string& id)
{
    int best = -1;
    for (const auto& t : w.seatTerms)
        if (t.person == id && t.ended == "fired" && t.endDay >= 0) best = std::max(best, t.endDay);
    return best < 0 ? -1 : w.today - best;
}

double tree_standing(const World& w, const std::string& id)
{
    const std::string m = mentor_of(w, id);
    if (m.empty()) return 0;
    std::vector<std::string> members = tree_of(w, m);
    members.push_back(m);
    double sum = 0;
    int n = 0;
    for (const auto& x : members)
        if (x != id) { sum += person_reputation(w, x); ++n; }
    return n ? sum / n - 10.0 : 0.0;
}

double owner_rank(const World& w, const std::string& team, const std::string& id)
{
    const Json& K = SC(w).at("rank");
    const double rep = person_reputation(w, id);
    const double market = w.L.city_of(team).marketIndex;
    double s = (jv(K, "reputation", 0.35) + jv(K, "marketRep", 0.05) * (market - 3)) * lean(w, team, "spending", true) * (rep - 10.0);
    const ResumeRead r = read_resume(w, id);
    if (r.any) {
        s += jv(K, "seatBefore", 0.6);
        s += jv(K, "recent", 1.6) * lean(w, team, "patience", false) * r.recent;
        s += jv(K, "playoffs", 1.0) * lean(w, team, "patience", false) * lean(w, team, "motive", false) * r.playoffs;
        s += jv(K, "turnaround", 1.2) * lean(w, team, "patience", false) * r.turnaround;
        s += jv(K, "development", 1.0) * lean(w, team, "horizon", true) * r.development;
        s += jv(K, "cap", 0.8) * lean(w, team, "horizon", true) * lean(w, team, "motive", true) * r.cap;
        s += jv(K, "titles", 1.2) * lean(w, team, "motive", false) * r.titles;
        s += jv(K, "goals", 0.8) * lean(w, team, "motive", true) * r.goals;
    }
    s += jv(K, "tie", 0.03) * tie_score(w, owner_id(team), id);
    // another club's sitting GM: permission, compensation and a burned bridge; owners rarely poach
    if (const Staff* c = find_staff(w, id); c && c->role == kGM && !c->teamId.empty() && c->teamId != team && !c->interimSeat) s += jv(K, "lateral", 0.0);
    if (const int d = days_since_fired(w, id); d >= 0 && d < 365) s -= jv(K, "justFired", 2.0) * (1.0 - d / 365.0);
    const int out = seasons_out(w, id);
    double outPen = 0;
    for (const auto& p : K.at("outOfGame"))
        if (out >= p[0].get<int>()) outPen = p[1].get<double>();
    s -= outPen;
    s += jv(K, "tree", 0.12) * tree_standing(w, id);
    s += gaussk(w, "read/" + team + "/" + id + "/" + std::to_string(season_now(w)), jv(SC(w).at("search"), "readSd", 1.0));
    return s;
}

// ---- interviews
const Json* question(const World& w, const std::string& id)
{
    for (const auto& q : IV(w).at("questions"))
        if (q.at("id").get<std::string>() == id) return &q;
    return nullptr;
}
const Json* reply(const Json& q, const std::string& id)
{
    for (const auto& r : q.at("replies"))
        if (r.at("id").get<std::string>() == id) return &r;
    return nullptr;
}

double reply_fit(const World& w, const std::string& team, const Json& r)
{
    const OwnerState& o = w.teams.at(team).owner;
    double f = 0;
    if (r.contains("weights"))
        for (auto it = r.at("weights").begin(); it != r.at("weights").end(); ++it) {
            const int v = o.scales.count(it.key()) ? o.scales.at(it.key()) : 10;
            f += it.value().get<double>() * (v - 10.5) / 9.5;
        }
    return f;
}

double answers_fit(const World& w, const std::string& team, const std::map<std::string, std::string>& answers)
{
    double f = 0;
    for (const auto& [qid, rid] : answers)
        if (const Json* q = question(w, qid))
            if (const Json* r = reply(*q, rid)) f += reply_fit(w, team, *r);
    return f;
}

// the scripted proxy reads the owner through the outsider's fog and picks the reply that fits best
std::map<std::string, std::string> proxy_answers(const World& w, const std::string& team, const std::vector<std::string>& qs)
{
    std::map<std::string, std::string> a;
    const OwnerState& o = w.teams.at(team).owner;
    for (const auto& qid : qs) {
        const Json* q = question(w, qid);
        if (!q) continue;
        double best = -1e9;
        std::string pick;
        for (const auto& r : q->at("replies")) {
            double f = 0;
            if (r.contains("weights"))
                for (auto it = r.at("weights").begin(); it != r.at("weights").end(); ++it) {
                    const int v = o.scales.count(it.key()) ? o.scales.at(it.key()) : 10;
                    const double seen = std::clamp(v + 3.0 * gaussk(w, "proxy-read/" + team + "/" + it.key(), 1.0), 1.0, 20.0);
                    f += it.value().get<double>() * (seen - 10.5) / 9.5;
                }
            if (f > best) { best = f; pick = r.at("id").get<std::string>(); }
        }
        a[qid] = pick;
    }
    return a;
}

bool you_in_market(const World& w)
{
    const You& y = w.you;
    if (y.proxy) return y.proxyFiredCycle >= 0;
    return y.active && !y.retired && y.team.empty() && y.seeking;
}

SeatSearch* search_by_id(World& w, int id)
{
    for (auto& s : w.seatSearches)
        if (s.id == id) return &s;
    return nullptr;
}

SeatSearch* open_search_of(World& w, const std::string& team)
{
    for (auto& s : w.seatSearches)
        if (s.team == team && s.stage < 4) return &s;
    return nullptr;
}

void open_search(World& w, const std::string& team, const std::string& why, const std::string& interim)
{
    if (open_search_of(w, team)) return;
    SeatSearch s;
    s.id = ++w.nextJobId;
    s.season = season_now(w);
    s.team = team;
    s.why = why;
    s.interim = interim;
    w.seatSearches.push_back(s);
    w.log_tx(team, "seat_open", interim, why);
    seat_count(w, "seatsOpened");
    if (w.you.proxy) (!w.year.weekGames.empty() && w.today == w.year.weekGames.back() + 1 ? w.you.proxySeatsNext : w.you.proxySeatsInCycle)++;
    seat_count(w, "open:" + why);
}

int search_deadline(const World& w)
{
    int d = w.year.day_of("combine");
    if (!w.year.weekGames.empty() && d <= w.year.weekGames.back()) d += w.year.nextStart - w.year.start;
    return d - 1;
}

int black_monday(const World& w) { return w.year.weekGames.empty() ? -1 : w.year.weekGames.back() + 1; }

// may another club's GM talk to this club (his owner's permission; section 6)
bool owner_permits(const World& w, const std::string& hisTeam, const Staff& c)
{
    const Json& P = SC(w).at("search").at("permission");
    const OwnerState& o = w.teams.at(hisTeam).owner;
    // a GM in his first seasons isn't for sale (else a hire opens a search that poaches the next club's GM)
    for (const auto& t : w.seatTerms)
        if (t.person == c.id && t.team == hisTeam && t.to == 0 && t.seasons < jv(P, "minSeasons", 2.0)) return false;
    const std::string label = standing_label(w, o.standing);
    if (label == "Low" || label == "Very low") return true;
    if (c.contractEnd <= season_now(w)) return true;
    double p = jv(P, "aiBase", 0.0); // an AI GM in good standing with years left: his owner keeps him
    if (o.scales.count("patience") && o.scales.at("patience") >= 13 && o.scales.count("motive") && o.scales.at("motive") <= 8) p += jv(P, "patientPride", -0.25);
    Rng r = rng_of(w, "permission/" + hisTeam + "/" + c.id + "/" + std::to_string(season_now(w)));
    return r.chance(std::clamp(p, 0.0, 1.0));
}

bool taken_elsewhere(const World& w, const SeatSearch& s, const std::string& id)
{
    for (const auto& o : w.seatSearches)
        if (o.id != s.id && o.stage == 3 && o.offerTo == id) return true;
    return false;
}

// an owner doesn't take back a man he fired within the year
bool fired_here_lately(const World& w, const std::string& team, const std::string& id)
{
    for (const auto& t : w.seatTerms)
        if (t.person == id && t.team == team && t.ended == "fired" && t.endDay >= 0 && w.today - t.endDay < 365) return true;
    return false;
}

std::vector<std::string> seat_candidates(World& w, const SeatSearch& s)
{
    std::vector<std::string> v;
    if (you_in_market(w) && !std::count(s.refused.begin(), s.refused.end(), "you") && !fired_here_lately(w, s.team, "you")) v.push_back("you");
    const Json& roles = SC(w).at("trees").at("roles");
    auto office = [&](const std::string& r) {
        for (const auto& x : roles)
            if (x.get<std::string>() == r) return true;
        return false;
    };
    for (auto& c : w.st.staff) {
        if (c.retiring || c.leaving || !c.pendingTeam.empty()) continue;
        if (std::count(s.refused.begin(), s.refused.end(), c.id)) continue;
        if (taken_elsewhere(w, s, c.id) || fired_here_lately(w, s.team, c.id)) continue;
        bool ok = false;
        if (c.teamId.empty()) ok = ready_for(w, c, kGM);
        else if (c.role == kGM) {
            if (c.teamId == s.team) ok = true;                                  // the interim
            else if (!w.userTeam.empty() && c.teamId == w.userTeam) ok = ready_for(w, c, kGM); // your number two: a promotion
            else ok = owner_permits(w, c.teamId, c);                            // a lateral move, with permission
        } else if (office(c.role)) ok = ready_for(w, c, kGM) || fit_in(w, c, kGM) >= jv(SC(w).at("search"), "directorFit", 99.0); // a promotion can't be refused; owners look deeper than the carousel's bar
        if (ok) v.push_back(c.id);
    }
    return v;
}

std::vector<std::string> by_score(const std::map<std::string, double>& m, const std::vector<std::string>& ids)
{
    std::vector<std::string> v = ids;
    std::stable_sort(v.begin(), v.end(), [&](const std::string& a, const std::string& b) {
        const double x = m.count(a) ? m.at(a) : -1e9, y = m.count(b) ? m.at(b) : -1e9;
        return x != y ? x > y : a < b;
    });
    return v;
}

int offer_years(const World& w, const std::string& team)
{
    const Json& Y = SC(w).at("contract").at("years");
    const int lo = Y[0].get<int>(), hi = Y[1].get<int>();
    const OwnerState& o = w.teams.at(team).owner;
    const int pat = o.scales.count("patience") ? o.scales.at("patience") : 10;
    return std::clamp(lo + static_cast<int>(std::lround((pat - 1) / 19.0 * (hi - lo))), lo, hi);
}

YouInterview& invite_you(World& w, SeatSearch& s, int deadline)
{
    YouInterview iv;
    iv.id = ++w.nextJobId;
    iv.search = s.id;
    iv.team = s.team;
    iv.stage = 1;
    iv.day = w.today;
    iv.deadline = deadline;
    iv.questions = interview_questions(w, s.team, IV(w).value("first", 3));
    if (!std::count(s.invited.begin(), s.invited.end(), "you")) s.invited.push_back("you");
    w.you.interviewedThisCycle = true;
    if (just_hired_cycle(w)) seat_count(w, "jhInterviews"); // #99 soak
    if (w.you.proxy) {
        iv.answers = proxy_answers(w, s.team, iv.questions);
        iv.done = true;
    }
    w.youInterviews.push_back(iv);
    w.log_tx(s.team, "you_interview", "", "first interview (answer by day " + std::to_string(deadline) + ")");
    return w.youInterviews.back();
}

YouInterview* your_interview(World& w, int search, int stage)
{
    for (auto& iv : w.youInterviews)
        if (iv.search == search && iv.stage == stage) return &iv;
    return nullptr;
}

void make_offer_to_you(World& w, SeatSearch& s)
{
    SeatOffer o;
    o.id = ++w.nextJobId;
    o.search = s.id;
    o.team = s.team;
    o.day = w.today;
    o.deadline = w.today + SC(w).at("search").value("reply", 3);
    o.years = offer_years(w, s.team);
    o.ask = seat_ask(w, w.you.reputation);
    if (const YouInterview* iv = your_interview(w, s.id, 1))
        for (const auto& [qid, rid] : iv->answers)
            if (const Json* q = question(w, qid))
                if (const Json* r = reply(*q, rid)) {
                    if (r->contains("vision")) { o.vision = r->at("vision").get<std::string>(); o.visionYears = r->value("visionYears", 0); }
                    if (r->contains("condition")) o.conditions.push_back(r->at("condition").get<std::string>());
                }
    s.offerTo = "you";
    s.offerDay = w.today;
    s.offerDeadline = o.deadline;
    s.offerYears = o.years;
    s.offerSalary = o.ask;
    s.stage = 3;
    if (just_hired_cycle(w)) { // #99 soak: offers in the start's first cycle, and how many came from the weaker half
        seat_count(w, "jhOffers");
        const double sh = share_in(w, last_served(w), s.team);
        if (sh >= 0 && sh < 0.5) seat_count(w, "jhOffersWeaker");
        bool first = true;
        for (const auto& x : w.seatOffers) first = first && x.day < just_hired_black_monday(w); // the cycle's first offer
        if (first) seat_count(w, "jhOffered");
    }
    w.seatOffers.push_back(o);
    w.log_tx(s.team, "you_offer", "", std::to_string(o.years) + " years (reply by day " + std::to_string(o.deadline) + ")");
    if (w.you.proxy) accept_offer(w, o.id); // the scripted you takes the first offer
}

void hire_ai(World& w, SeatSearch& s, Staff& c)
{
    const int years = offer_years(w, s.team);
    const long long salary = market_value(w, c, kGM);
    const std::string id = c.id;
    s.hired = id;
    s.hiredDay = w.today;
    s.stage = 4;
    if (c.teamId == s.team && c.role == kGM) { // the interim keeps the seat
        c.interimSeat = false;
        c.salary = salary;
        c.contractEnd = seat_deal_start(w) + years - 1;
        seat_gm_joined(w, s.team, id, "", kGM, false);
        return;
    }
    const std::string team = s.team; // (the hire may open another club's search)
    hire_staff(w, team, id, kGM, salary, years);
}

void next_offer(World& w, SeatSearch& s)
{
    const Json& A = SC(w).at("search").at("accept");
    std::vector<std::string> queue = s.shortlist;
    for (const auto& id : by_score(s.score, s.invited))
        if (!std::count(queue.begin(), queue.end(), id)) queue.push_back(id);
    // then everyone else the owner would take, by his read
    std::vector<std::string> rest = seat_candidates(w, s);
    for (const auto& id : rest)
        if (!s.score.count(id)) s.score[id] = owner_rank(w, s.team, id);
    for (const auto& id : by_score(s.score, rest))
        if (!std::count(queue.begin(), queue.end(), id)) queue.push_back(id);
    for (const auto& id : queue) {
        if (std::count(s.refused.begin(), s.refused.end(), id)) continue;
        if (id == "you") {
            if (!you_in_market(w) && !(w.you.active && std::count(s.invited.begin(), s.invited.end(), "you") && !w.you.team.empty() && w.you.team != s.team)) continue;
            make_offer_to_you(w, s);
            return;
        }
        Staff* c = find_staff(w, id);
        if (!c || c->retiring || c->leaving || !c->pendingTeam.empty() || taken_elsewhere(w, s, id)) continue;
        if (c->teamId == s.team && c->role == kGM) { hire_ai(w, s, *c); return; } // the interim: he stays
        const bool promo = !c->teamId.empty() && c->role != kGM;
        const double p = c->teamId.empty() ? jv(A, "unemployed", 0.92) : promo || c->teamId == w.userTeam ? jv(A, "promotion", 0.9) : jv(A, "lateral", 0.45);
        Rng r = rng_of(w, "accept/" + s.team + "/" + id + "/" + std::to_string(w.today));
        if (r.chance(p)) { hire_ai(w, s, *c); return; }
        s.refused.push_back(id);
        seat_count(w, "offersRefused");
    }
    // nobody: the staff loop's fill (a generated man if no one can join)
    s.stage = 4;
    s.hired = fill_seat_now(w, s.team, kGM, "the search found no one", false);
    s.hiredDay = w.today;
}

void begin_search(World& w, SeatSearch& s)
{
    const Json& S = SC(w).at("search");
    s.stage = 1;
    s.opened = w.today;
    std::vector<std::string> cands = seat_candidates(w, s);
    // you while employed: ranked like anyone, approached through your owner (section 6)
    const bool youEmployed = w.you.active && !w.you.team.empty() && w.you.team != s.team && !w.you.retired;
    if (youEmployed) cands.push_back("you");
    for (const auto& id : cands) s.score[id] = owner_rank(w, s.team, id);
    const std::vector<std::string> order = by_score(s.score, cands);
    const int top = S.value("invite", 3), itop = S.value("interestTop", 6);
    int rank = 0;
    for (const auto& id : order) {
        ++rank;
        if (id == "you") {
            if (youEmployed) {
                const bool asked = w.you.interest.count(s.team) > 0;
                if (rank <= top || (asked && rank <= itop)) {
                    YouApproach a;
                    a.id = ++w.nextJobId;
                    a.day = w.today;
                    a.deadline = w.today + 1;
                    a.team = s.team;
                    a.applied = asked;
                    // your owner's permission (granted at Low or worse, or in your last contract year)
                    const OwnerState& mine = w.teams.at(w.you.team).owner;
                    const std::string label = standing_label(w, mine.standing);
                    a.granted = asked || label == "Low" || label == "Very low" || w.you.contractEnd <= season_now(w);
                    if (!a.granted) {
                        double p = S.at("permission").value("base", 0.45);
                        if (mine.scales.count("patience") && mine.scales.at("patience") >= 13 && mine.scales.count("motive") && mine.scales.at("motive") <= 8) p += S.at("permission").value("patientPride", -0.25);
                        a.granted = rng_of(w, "your-permission/" + s.team + "/" + std::to_string(season_now(w))).chance(std::clamp(p, 0.0, 1.0));
                    }
                    w.youApproaches.push_back(a);
                    w.log_tx(w.you.team, "you_approach", "", s.team + (a.granted ? " asked to talk to you (your owner said yes)" : " asked to talk to you (your owner said no)"), s.team);
                }
            } else if (rank <= top || (w.you.interest.count(s.team) && rank <= itop)) invite_you(w, s, w.today + S.value("firstBy", 3));
            continue;
        }
        if (rank <= top) {
            s.invited.push_back(id);
            s.fit[id] = gaussk(w, "interview/" + s.team + "/" + id + "/" + std::to_string(season_now(w)), S.value("aiInterviewSd", 1.0));
            if (Staff* c = find_staff(w, id)) c->hotSeason = season_now(w);
        }
    }
    // the guarantee's direct offer: you're due one and this seat is the first to open
    if (w.you.directDue && you_in_market(w) && tie_score(w, owner_id(s.team), "you") >= 0) {
        w.you.directDue = false;
        s.direct = true;
        seat_count(w, "guaranteeOffers");
        make_offer_to_you(w, s);
    }
}

double total_of(const World& w, const SeatSearch& s, const std::string& id)
{
    const double base = s.score.count(id) ? s.score.at(id) : -1e9;
    return base + jv(SC(w).at("rank"), "interview", 1.0) * (s.fit.count(id) ? s.fit.at(id) : 0.0);
}

void close_first(World& w, SeatSearch& s)
{
    const Json& S = SC(w).at("search");
    if (YouInterview* iv = your_interview(w, s.id, 1)) {
        s.fit["you"] = iv->done ? answers_fit(w, s.team, iv->answers) : -1.5; // a no-show
        iv->done = true;
    }
    std::vector<std::string> ids = s.invited;
    std::stable_sort(ids.begin(), ids.end(), [&](const std::string& a, const std::string& b) { return total_of(w, s, a) > total_of(w, s, b); });
    if (ids.size() > static_cast<std::size_t>(S.value("shortlist", 2))) ids.resize(static_cast<std::size_t>(S.value("shortlist", 2)));
    s.shortlist = ids;
    s.stage = 2;
    if (std::count(ids.begin(), ids.end(), "you")) {
        const YouInterview* first = your_interview(w, s.id, 1);
        YouInterview iv;
        iv.id = ++w.nextJobId;
        iv.search = s.id;
        iv.team = s.team;
        iv.stage = 2;
        iv.day = w.today;
        iv.deadline = s.opened + S.value("secondBy", 6);
        if (first && !first->questions.empty()) {
            Rng r = rng_of(w, "second/" + s.team + "/" + std::to_string(s.id));
            iv.questions.push_back(first->questions[static_cast<std::size_t>(r.range(0, static_cast<int>(first->questions.size()) - 1))]);
        }
        if (w.you.proxy && first) {
            iv.answers = first->answers.count(iv.questions.empty() ? "" : iv.questions[0]) ? std::map<std::string, std::string>{{iv.questions[0], first->answers.at(iv.questions[0])}} : std::map<std::string, std::string>{};
            iv.done = true;
        }
        w.youInterviews.push_back(iv);
        w.log_tx(s.team, "you_interview", "", "second interview (answer by day " + std::to_string(iv.deadline) + ")");
    }
}

void close_second(World& w, SeatSearch& s)
{
    if (YouInterview* iv = your_interview(w, s.id, 2)) {
        const YouInterview* first = your_interview(w, s.id, 1);
        if (first)
            for (const auto& [qid, rid] : iv->answers)
                if (first->answers.count(qid) && first->answers.at(qid) != rid) s.fit["you"] -= IV(w).value("contradiction", 1.0);
        if (!iv->done) s.fit["you"] -= 0.5; // didn't come back
        iv->done = true;
    }
    std::stable_sort(s.shortlist.begin(), s.shortlist.end(), [&](const std::string& a, const std::string& b) { return total_of(w, s, a) > total_of(w, s, b); });
    next_offer(w, s);
}

void withdraw_you(World& w, const std::string& keepTeam)
{
    for (std::size_t i = 0; i < w.seatOffers.size(); ++i)
        if (w.seatOffers[i].state == "open" && w.seatOffers[i].team != keepTeam) {
            w.seatOffers[i].state = "withdrawn";
            if (SeatSearch* s = search_by_id(w, w.seatOffers[i].search); s && s->stage == 3 && s->offerTo == "you") {
                s->refused.push_back("you");
                s->stage = 2;
                next_offer(w, *s);
            }
        }
    for (auto& s : w.seatSearches)
        if (s.stage < 4 && s.team != keepTeam) {
            s.invited.erase(std::remove(s.invited.begin(), s.invited.end(), "you"), s.invited.end());
            s.shortlist.erase(std::remove(s.shortlist.begin(), s.shortlist.end(), "you"), s.shortlist.end());
            if (std::find(s.refused.begin(), s.refused.end(), "you") == s.refused.end()) s.refused.push_back("you");
        }
}

// the owner's fresh start with a new head of football (#179: the fog returns; a new mandate at the league year)
void owner_fresh_start(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    o.standing = o.standingWeekAgo = w.ownerData.at("standing").value("start", 55.0);
    o.areas.clear(); // #15: every area starts fresh with the new man
    o.areasWeekAgo.clear();
    o.finalCondition = OwnerCondition{};
    o.meeting = OwnerCondition{};
    o.veryLowWeeks = 0;
    o.gmSeasons = 0;
    o.seasonsKnown = 0;
    o.visionDeadline = 0;
    o.vision.met = -1;
    o.inSpell = o.spellWarned = false;
    o.finalSeason = -1;
}

std::string compute_mentor(const World& w, const std::string& id)
{
    const Staff* c = find_staff(w, id);
    if (!c) return "";
    const Json& T = SC(w).at("trees");
    std::map<std::string, int> overlap;
    for (const auto& j : c->career) {
        bool office = false;
        for (const auto& r : T.at("roles")) office = office || r.get<std::string>() == j.role;
        if (!office || j.team.empty()) continue;
        const int jto = j.to ? j.to : last_served(w);
        for (const auto& t : w.seatTerms) {
            if (t.team != j.team || t.person == id) continue;
            const int tto = t.to ? t.to : last_served(w);
            const int o = std::min(jto, tto) - std::max(j.from, t.from) + 1;
            if (o > 0) overlap[t.person] += o;
        }
    }
    std::string best;
    int most = 0;
    for (const auto& [p, n] : overlap)
        if (n > most || (n == most && p < best)) { best = p; most = n; }
    return most >= T.value("mentorSeasons", 3) ? best : "";
}

// a new GM brings a director from his own tree (R8)
void bring_own_director(World& w, const std::string& team, const Staff& gm)
{
    const Json& T = SC(w).at("trees");
    Rng r = rng_of(w, "bring/" + team + "/" + gm.id);
    if (!r.chance(T.value("bringOwn", 0.5))) return;
    const char* dpp = "Director of player personnel";
    Staff* mine = nullptr;
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.role == dpp && !s.leaving) { mine = &s; break; }
    if (!mine || mine->mentor == gm.id) return;
    for (auto& c : w.st.staff) {
        if (!c.teamId.empty() || c.retiring || !c.pendingTeam.empty()) continue;
        if (!(c.mentor == gm.id || (!gm.mentor.empty() && c.mentor == gm.mentor) || (!c.mentor.empty() && c.mentor == gm.mentor))) continue;
        if (!ready_for(w, c, dpp)) continue;
        mine->leaving = true;
        const auto [lo, hi] = contract_years(w, dpp);
        hire_staff(w, team, c.id, dpp, market_value(w, c, dpp), r.range(lo, hi));
        seat_count(w, "treeDirectors");
        return;
    }
}

void you_leave(World& w, const std::string& how, const std::string& reason);

// The proxy (soak): fired at random at a cycle's start with a median resume; goes through the market.
void proxy_cycle_start(World& w)
{
    You& y = w.you;
    if (!y.proxy) return;
    const int season = season_now(w);
    if (y.proxyFiredCycle >= 0) {
        // a cycle in which no seat opened doesn't count: the guarantee is the next open seat, and there was none (as
        // for you: your direct offer stays due until one opens). Found in group 10's soak: a season with no GM change.
        const int seats = y.proxySeatsInCycle;
        y.proxySeatsInCycle = y.proxySeatsNext;
        y.proxySeatsNext = 0;
        if (seats == 0) {
            seat_count(w, "proxyNoSeatCycles");
            return;
        }
        // a cycle passed without an offer: count it; after two, the episode failed
        if (++y.proxyCycles >= SC(w).at("guarantee").value("cycles", 2)) {
            w.seatSoak[y.proxyFiredCycle]["proxyFailed"] += 1;
            y.proxyFiredCycle = -1;
            w.seatTerms.erase(std::remove_if(w.seatTerms.begin(), w.seatTerms.end(), [](const SeatTerm& t) { return t.person == "you"; }), w.seatTerms.end());
        }
        else if (y.proxyCycles + 1 >= SC(w).at("guarantee").value("cycles", 2)) y.directDue = true;
        return;
    }
    y.proxySeatsInCycle = y.proxySeatsNext; // this cycle's Black Monday seats
    y.proxySeatsNext = 0;
    Rng r = rng_of(w, "proxy/" + std::to_string(season));
    if (!r.chance(0.5)) return;
    // a median fired GM: four seasons a little under .500, fired last winter
    std::vector<double> reps;
    for (const auto& t : w.L.teams)
        if (const Staff* g = gm_staff(w, t.id)) reps.push_back(person_reputation(w, g->id));
    std::sort(reps.begin(), reps.end());
    y.reputation = reps.empty() ? 9.0 : reps[reps.size() / 2] - 1.0;
    SeatTerm t;
    t.person = "you";
    t.team = w.L.teams[static_cast<std::size_t>(r.range(0, static_cast<int>(w.L.teams.size()) - 1))].id;
    t.from = season - 3;
    t.to = season;
    t.seasons = 4;
    t.wins = 30;
    t.losses = 38;
    t.trips = 1;
    t.shares = {0.41, 0.47, 0.53, 0.35};
    t.baseShare = 0.45;
    t.primaryN = t.secondaryN = 4;
    t.primaryMet = t.secondaryMet = 2;
    t.devStarts = 10;
    t.deadSum = 24;
    t.ended = "fired";
    t.endDay = w.today;
    t.generated = true;
    w.seatTerms.push_back(t);
    y.proxyFiredCycle = season;
    y.proxyCycles = 0;
    y.interviewedThisCycle = false;
    y.directDue = false;
    w.seatSoak[season]["proxyFired"] += 1;
}

// #99: how attractive an opening is (the guarantee's own read: last season's win share, plus the market)
double seat_appeal(const World& w, const std::string& team)
{
    const double sh = share_in(w, last_served(w), team);
    return (sh < 0 ? 0.5 : sh) + 0.05 * w.L.city_of(team).marketIndex;
}

// #99 the "just hired" start's first cycle, each day before the searches move (seat_daily)
void just_hired_day(World& w, int bm)
{
    if (!just_hired_cycle(w) || bm < 0 || w.today < bm) return;
    if (!w.you.seeking && w.today > bm) return; // sitting the season out
    const Json& J = SC(w).at("justHired");
    You& y = w.you;
    // Black Monday: at least 3 open seats (the shakiest seats over the line), and the seat that guarantees your offer
    if (w.today == bm) {
        auto open_count = [&]() {
            int n = 0;
            for (const auto& s : w.seatSearches) n += s.stage < 4 && s.season == season_now(w);
            return n;
        };
        // clubs whose season is over first (a playoff club only in a small league), lowest owner standing first
        std::vector<std::pair<std::pair<int, double>, std::string>> shaky;
        for (const auto& t : w.L.teams) {
            if (seat_search_open(w, t.id) || seat_holder(w, t.id).empty() || seat_holder(w, t.id) == "you") continue;
            shaky.push_back({{team_season_over(w, t.id) ? 0 : 1, w.teams.at(t.id).owner.standing}, t.id});
        }
        std::stable_sort(shaky.begin(), shaky.end());
        const std::string why = J.value("pushReason", std::string("the owner wants a fresh start"));
        for (const auto& [standing, team] : shaky) {
            if (open_count() >= J.value("openings", 3)) break;
            w.firings.push_back({season_now(w), w.today, team, kGM, why});
            w.log_tx(team, "gm_fired", "", why);
            seat_fired(w, team, why);
            seat_count(w, "jhPushed");
        }
        seat_count(w, "jhOpenings", open_count());
        std::string least;
        double lowest = 1e18;
        for (const auto& s : w.seatSearches)
            if (s.stage < 4 && s.season == season_now(w) && tie_score(w, owner_id(s.team), "you") >= 0)
                if (const double a = seat_appeal(w, s.team); a < lowest) { lowest = a; least = s.team; }
        y.guaranteeTeam = least;
        return; // the searches begin today (seat_daily's loop); the interviews follow
    }
    // at least 2 interviews, the weaker seats first
    if (w.today >= bm + SC(w).at("guarantee").value("byDay", 2)) {
        int had = 0;
        for (const auto& iv : w.youInterviews) had += iv.stage == 1 && iv.day >= bm;
        std::vector<std::pair<double, SeatSearch*>> open;
        for (auto& s : w.seatSearches)
            if (s.stage == 1 && !std::count(s.invited.begin(), s.invited.end(), "you") && !std::count(s.refused.begin(), s.refused.end(), "you") &&
                tie_score(w, owner_id(s.team), "you") >= 0)
                open.push_back({seat_appeal(w, s.team), &s});
        std::stable_sort(open.begin(), open.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first < b.first : a.second->team < b.second->team; });
        for (auto& [a, s] : open) {
            if (had >= J.value("interviews", 2)) break;
            if (!s->score.count("you")) s->score["you"] = owner_rank(w, s->team, "you");
            invite_you(w, *s, std::max(w.today + 1, s->opened + SC(w).at("search").value("firstBy", 3)));
            seat_count(w, "guaranteeInterviews");
            ++had;
        }
    }
    // the guaranteed offer: the least attractive opening offers you the job when its interviews close, and holds it
    if (y.guaranteeOffer != -1) return; // made (or answered)
    SeatSearch* g = y.guaranteeTeam.empty() ? nullptr : open_search_of(w, y.guaranteeTeam);
    if (g && g->stage == 3 && g->offerTo == "you") { // its own offer came first
        for (const auto& o : w.seatOffers)
            if (o.search == g->id && o.state == "open") y.guaranteeOffer = o.id;
        return;
    }
    if (!g || g->stage > 2) { // gone to someone else: the least attractive search still interviewing
        g = nullptr;
        double lowest = 1e18;
        for (auto& s : w.seatSearches)
            if (s.stage >= 1 && s.stage <= 2 && tie_score(w, owner_id(s.team), "you") >= 0 && !std::count(s.refused.begin(), s.refused.end(), "you"))
                if (const double a = seat_appeal(w, s.team); a < lowest) { lowest = a; g = &s; }
        if (!g) return;
        y.guaranteeTeam = g->team;
    }
    if (g->stage < 1 || w.today < g->opened + SC(w).at("search").value("secondBy", 6)) return;
    g->direct = true;
    seat_count(w, "guaranteeOffers");
    make_offer_to_you(w, *g);
    SeatOffer& o = w.seatOffers.back();
    o.deadline = w.today + J.value("replyDays", 10);
    g->offerDeadline = o.deadline;
    y.guaranteeOffer = o.id;
}

} // namespace

// ---------------------------------------------------------------- the seat

std::string seat_holder(const World& w, const std::string& team)
{
    if (w.you.active && !w.you.team.empty() && w.you.team == team) return "you";
    return gm_of(w, team);
}

bool you_employed(const World& w) { return w.you.active && !w.you.team.empty(); }

double person_reputation(const World& w, const std::string& id)
{
    if (id == "you") return w.you.reputation;
    const Staff* s = find_staff(w, id);
    return s && s->reputation >= 0 ? s->reputation : 10.0;
}

long long seat_ask(const World& w, double reputation)
{
    const Json& M = SCR(w).at("market");
    const Json& c = M.at("curve").contains(kGM) ? M.at("curve").at(kGM) : M.at("curve").at("default");
    double v = c[0].get<double>() + (c[1].get<double>() - c[0].get<double>()) * std::pow((std::clamp(reputation, 1.0, 20.0) - 1.0) / 19.0, M.value("exponent", 2.2));
    if (const auto it = w.staffDemand.find(kGM); it != w.staffDemand.end()) v *= it->second;
    return static_cast<long long>(std::llround(v * 1e6 / 1000.0)) * 1000;
}

int seat_deal_start(const World& w)
{
    if (w.year.weekGames.empty()) return season_now(w);
    return w.today > w.year.weekGames.back() ? season_now(w) + 1 : season_now(w);
}

bool seat_search_open(const World& w, const std::string& team)
{
    for (const auto& s : w.seatSearches)
        if (s.team == team && s.stage < 4) return true;
    return false;
}

const SeatSearch* seat_search_of(const World& w, const std::string& team)
{
    const SeatSearch* last = nullptr;
    for (const auto& s : w.seatSearches)
        if (s.team == team) last = &s;
    return last;
}

void seat_count(World& w, const std::string& key, double n) { w.seatSoak[season_now(w)][key] += n; }

void seat_init(World& w)
{
    const int season = season_now(w);
    const int games = w.rules.leagueAndCap.seasonGames > 0 ? w.rules.leagueAndCap.seasonGames : 17;
    for (const auto& tm : w.L.teams) {
        Staff* g = gm_staff(w, tm.id);
        if (!g || (!w.userTeam.empty() && tm.id == w.userTeam)) continue;
        const int tenure = w.teams.at(tm.id).owner.gmSeasons;
        Rng r = rng_of(w, "past/" + g->id);
        auto synth = [&](SeatTerm& t, int n) {
            const double q = 0.5 + 0.02 * (person_reputation(w, g->id) - 10.0);
            for (int k = 0; k < n; ++k) {
                const double sh = std::clamp(q + r.gauss(0.0, 0.13), 0.12, 0.88);
                const int wi = static_cast<int>(std::lround(sh * games));
                t.wins += wi;
                t.losses += games - wi;
                t.shares.push_back(static_cast<double>(wi) / games);
                if (sh > 0.6 && r.chance(0.8)) {
                    ++t.trips;
                    if (r.chance(0.45)) ++t.playoffWins;
                    if (sh > 0.7 && r.chance(0.12)) { ++t.confTitles; if (r.chance(0.5)) ++t.titles; }
                }
                if (sh > 0.62 && r.chance(0.5)) ++t.divTitles;
                t.primaryN++;
                t.secondaryN++;
                t.primaryMet += sh >= 0.5;
                t.secondaryMet += r.chance(0.5);
                t.devStarts += r.range(1, 5);
                t.deadSum += std::clamp(r.gauss(6.0, 3.0), 0.0, 20.0);
            }
            t.seasons = n;
        };
        // his past seats elsewhere (his career history's GM jobs)
        for (const auto& j : g->career) {
            if (j.role != kGM || j.team.empty() || j.team == tm.id || j.to == 0) continue;
            SeatTerm t;
            t.person = g->id;
            t.team = j.team;
            t.from = j.from;
            t.to = j.to;
            t.generated = true;
            t.baseShare = std::clamp(0.5 + r.gauss(0.0, 0.12), 0.15, 0.85);
            synth(t, std::max(1, j.to - j.from + 1));
            double mean = 0;
            for (double s : t.shares) mean += s;
            t.ended = mean / t.seasons < 0.47 ? "fired" : "left";
            t.endDay = -1;
            t.endLine = std::string(t.ended == "fired" ? "Fired" : "Left") + ", " + std::to_string(t.to) + ": " + record_line(t);
            w.seatTerms.push_back(t);
        }
        // his seat now: `tenure` seasons behind him already
        SeatTerm t;
        t.person = g->id;
        t.team = tm.id;
        t.from = season - tenure;
        t.fromDay = -1;
        t.generated = true;
        t.baseShare = std::clamp(0.5 + r.gauss(0.0, 0.12), 0.15, 0.85);
        synth(t, tenure);
        w.seatTerms.push_back(t);
        g->interimSeat = false;
    }
    if (!w.userTeam.empty() && !w.you.active) start_your_career(w, w.userTeam);
}

void start_your_career(World& w, const std::string& team, const std::string& name, const std::string& background)
{
    You& y = w.you;
    const Json& Y = SC(w).at("you");
    y.active = true;
    y.proxy = false;
    y.retired = false;
    y.name = name.empty() ? "You" : name;
    y.background = background;
    y.team = team;
    y.reputation = Y.value("startReputation", 6.5);
    w.userTeam = team;
    Rng r = rng_of(w, "you-start/" + team);
    const int years = r.range(Y.at("startYears")[0].get<int>(), Y.at("startYears")[1].get<int>());
    y.seatSince = seat_deal_start(w);
    y.seatSinceDay = w.today;
    y.contractEnd = y.seatSince + years - 1;
    y.salary = seat_ask(w, y.reputation);
    y.outSince = -1;
    CareerJob j;
    j.from = y.seatSince;
    j.team = team;
    j.role = kYouRole;
    y.career.push_back(j);
    start_term(w, "you", team);
    OwnerState& o = w.teams.at(team).owner;
    o.gmSeasons = o.seasonsKnown = 0; // newly hired: the stagger is for AI clubs only
    w.log_tx(team, "you_hired", "", "President of Football Operations (" + std::to_string(years) + " years)");
}

void start_just_hired(World& w, const std::string& name, const std::string& background)
{
    You& y = w.you;
    y.active = true;
    y.proxy = false;
    y.retired = false;
    y.name = name.empty() ? "You" : name;
    y.background = background;
    y.team.clear();
    w.userTeam.clear();
    y.reputation = SC(w).at("you").value("startReputation", 6.5); // Unproven, an empty resume
    y.salary = 0;
    y.contractEnd = 0;
    y.outSince = -1; // new to the market, not fired: no slips
    y.cyclesOut = 0;
    y.directDue = false;
    y.seeking = true;
    y.interviewedThisCycle = false;
    y.interest.clear();
    y.justHiredSeason = season_now(w);
    y.guaranteeTeam.clear();
    y.guaranteeOffer = -1;
    y.guaranteeAsked = false;
    seat_count(w, "jhStarts");
    w.log_tx("", "you_just_hired", "", "out of work: the league's owners decide");
}

int just_hired_black_monday(const World& w) { return black_monday(w); }

bool just_hired_cycle(const World& w)
{
    const You& y = w.you;
    return y.active && !y.proxy && !y.retired && y.team.empty() && y.justHiredSeason >= 0 && y.justHiredSeason == season_now(w);
}

std::string just_hired_question(const World& w)
{
    const You& y = w.you;
    if (!just_hired_cycle(w) || !y.guaranteeAsked) return "";
    for (const auto& o : w.seatOffers)
        if (o.id == y.guaranteeOffer && o.state == "open")
            return "You've turned down every other offer. Sit out a season, or take the " + w.L.team(o.team).fullName + " job?";
    return "";
}

// ---------------------------------------------------------------- the owner's side

void owner_culture(World& w, const std::string& team, double size, const std::string& text)
{
    owner_add_area(w, team, "culture", size, text); // #15: the Culture area (overall follows)
}

std::string owner_big_move(World& w, const std::string& team, const std::string& what)
{
    if (!w.you.active || w.you.team != team || !w.you.conditions.count("owner_say")) return "";
    const OwnerState& o = w.teams.at(team).owner;
    // an O2-style answer: more often yes when standing is good, less for a meddling owner
    const double yes = std::clamp(0.45 + o.standing / 200.0 - ((o.scales.count("involvement") ? o.scales.at("involvement") : 10) - 10.5) / 40.0, 0.1, 0.95);
    const bool ok = rng_of(w, "owner-say/" + team + "/" + std::to_string(w.today) + "/" + what).chance(yes);
    w.log_tx(team, "owner_say", "", what + ": " + (ok ? "yes" : "no"));
    return ok ? "" : "the owner said no (" + what + ")";
}

void seat_review(World& w, const std::string& team, int visionResult)
{
    const std::string holder = seat_holder(w, team);
    if (holder.empty()) return;
    SeatTerm* t = open_term(w, holder, team);
    if (!t) t = &start_term(w, holder, team);
    const int season = season_now(w);
    if (t->lastSeason == season) return;
    t->lastSeason = season;
    const TeamRecord* r = record_now(w, team);
    if (r) {
        t->seasons++;
        t->wins += r->w;
        t->losses += r->l;
        t->ties += r->t;
        t->shares.push_back(r->pct());
        t->divTitles += r->divRank == 1;
        t->trips += r->seed > 0;
    }
    for (const auto& rd : w.season.bracket.rounds)
        for (const auto& g : rd.games) {
            if (g.winner == team) ++t->playoffWins;
            if (rd.conference.empty() && (g.home == team || g.away == team)) ++t->confTitles;
        }
    t->titles += w.season.bracket.champion == team;
    const OwnerState& o = w.teams.at(team).owner;
    for (const auto& g : o.goals) {
        if (g.tier == "primary") { t->primaryN++; t->primaryMet += g.met > 0; }
        else if (g.tier == "secondary") { t->secondaryN++; t->secondaryMet += g.met > 0; }
    }
    if (visionResult != 0) { t->visionsN++; t->visionsMet += visionResult > 0; }
    const Money cap = league_cap(w, season);
    if (cap > 0) t->deadSum += 100.0 * static_cast<double>(w.teams.at(team).cap.dead_in(season)) / static_cast<double>(cap);
    for (const auto& p : w.st.players)
        if (p.teamId == team && w.files.count(p.id) && w.files.at(p.id).draftedBy == team)
            if (const SeasonLine* l = w.files.at(p.id).line_of(season); l && l->gamesStarted >= 8) ++t->devStarts;
}

void seat_contract_review(World& w, const std::string& team)
{
    const Json& C = SC(w).at("contract");
    const OwnerState& o = w.teams.at(team).owner;
    const std::string label = standing_label(w, o.standing);
    const bool high = label == "High" || label == "Very high", low = label == "Low" || label == "Very low";
    const int season = season_now(w);
    const std::string holder = seat_holder(w, team);
    Rng r = rng_of(w, "contract/" + team + "/" + std::to_string(season));
    const int ex = r.range(C.at("extendYears")[0].get<int>(), C.at("extendYears")[1].get<int>());
    if (holder == "you") {
        You& y = w.you;
        if (y.contractEnd <= season) {
            if (low) { you_leave(w, "not_renewed", "the owner didn't renew your contract"); return; }
            y.contractEnd = season + (high ? ex : C.value("neutralYears", 1));
            if (high) y.salary = std::max(y.salary, seat_ask(w, y.reputation));
            w.log_tx(team, "you_extended", "", "through " + std::to_string(y.contractEnd));
        } else if (high && y.contractEnd - season + 1 <= C.value("extendWhenLeft", 2)) {
            y.contractEnd += ex;
            y.salary = std::max(y.salary, seat_ask(w, y.reputation));
            w.log_tx(team, "you_extended", "", "through " + std::to_string(y.contractEnd));
        }
        return;
    }
    Staff* g = find_staff(w, holder);
    if (!g || g->leaving) return;
    if (g->contractEnd <= season) {
        if (low) {
            g->leaving = true;
            end_term(w, g->id, team, "not_renewed", "");
            open_search(w, team, "not_renewed", g->id);
            w.log_tx(team, "gm_not_renewed", g->id);
            return;
        }
        g->contractEnd = season + (high ? ex : C.value("neutralYears", 1));
        g->salary = std::max(g->salary, market_value(w, *g, kGM));
        w.log_tx(team, "gm_extended", g->id, "through " + std::to_string(g->contractEnd));
    } else if (high && g->contractEnd - season + 1 <= C.value("extendWhenLeft", 2)) {
        g->contractEnd += ex;
        g->salary = std::max(g->salary, market_value(w, *g, kGM));
        w.log_tx(team, "gm_extended", g->id, "through " + std::to_string(g->contractEnd));
    }
    // an AI GM retires (60+; more after a title, more when worn down)
    const Json& R = SC(w).at("gmRetire");
    if (g->age >= R.value("from", 60)) {
        double p = R.value("base", 0.1) + R.value("perYear", 0.05) * (g->age - R.value("from", 60));
        if (w.season.bracket.champion == team) p *= R.value("afterTitle", 1.5);
        if (low) p *= R.value("low", 1.3);
        if (rng_of(w, "gm-retire/" + g->id + "/" + std::to_string(season)).chance(std::min(R.value("max", 0.8), p))) {
            g->retiring = true;
            g->leaving = true;
            end_term(w, g->id, team, "retired", "");
            open_search(w, team, "retired", g->id);
            w.log_tx(team, "gm_retired", g->id);
        }
    }
}

namespace {

void you_leave(World& w, const std::string& how, const std::string& reason)
{
    You& y = w.you;
    const std::string team = y.team;
    if (team.empty()) return;
    const Json& M = SC(w).at("memory");
    end_term(w, "you", team, how, how == "fired" ? "" : reason);
    if (!y.career.empty() && y.career.back().to == 0) {
        y.career.back().to = std::max(y.career.back().from, last_served(w));
        y.career.back().note = how;
    }
    if (how == "fired") {
        y.firedSeason = season_now(w);
        tie_reason(w, owner_id(team), "you", "fired_him", jv(M, "fired", -30.0), "Fired you (" + std::to_string(season_now(w)) + ")", {}, jv(M, "seasons", 3.0));
        y.reputation = std::clamp(y.reputation + jv(SC(w).at("reputation"), "fired", -1.0), 1.0, 20.0);
    }
    if (how == "left") tie_reason(w, owner_id(team), "you", "walked_out", jv(M, "walkedOut", -30.0), "Walked out on us (" + std::to_string(season_now(w)) + ")", {}, jv(M, "seasons", 3.0));
    y.team.clear();
    w.userTeam.clear();
    y.salary = 0;
    y.contractEnd = 0;
    y.conditions.clear();
    y.outSince = how == "left" ? -1 : seat_deal_start(w);
    // the club: your number two (its GM) runs it as interim; the search opens when its season is over
    Staff* two = gm_staff(w, team);
    if (two) two->interimSeat = true;
    open_search(w, team, how, two ? two->id : "");
    w.log_tx(team, "you_" + how, "", reason);
}

} // namespace

void seat_fired(World& w, const std::string& team, const std::string& reason)
{
    const std::string holder = seat_holder(w, team);
    seat_count(w, "gmFired");
    if (holder == "you") { you_leave(w, "fired", reason); return; }
    Staff* g = find_staff(w, holder);
    if (!g) return;
    g->leaving = true;
    g->fired = true;
    const Json& M = SC(w).at("memory");
    tie_reason(w, owner_id(team), g->id, "fired_him", jv(M, "fired", -30.0), "Fired him (" + std::to_string(season_now(w)) + ")", {}, jv(M, "seasons", 3.0));
    g->reputation = std::clamp(g->reputation + jv(SC(w).at("reputation"), "fired", -1.0), 1.0, 20.0);
    end_term(w, g->id, team, "fired", "");
    // the interim: the director of player personnel (or the assistant GM)
    std::string interim;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && (s.role == "Assistant GM" || s.role == "Director of player personnel") && !s.leaving) { interim = s.id; if (s.role == "Assistant GM") break; }
    open_search(w, team, "fired", interim);
}

// ---------------------------------------------------------------- the calendar

void seat_reviews_due(World& w)
{
    if (w.year.weekGames.empty() || w.today <= w.year.weekGames.back()) return;
    for (const auto& t : w.L.teams)
        if (w.teams.at(t.id).owner.reviewedSeason != season_now(w) && team_season_over(w, t.id)) owner_review_team(w, t.id);
}

void seat_daily(World& w)
{
    if (!w.you.active && !w.you.proxy && !w.userTeam.empty()) start_your_career(w, w.userTeam);
    const Json& S = SC(w).at("search");
    const int bm = black_monday(w);
    const bool offseason = !w.year.weekGames.empty() && (w.today > w.year.weekGames.back() || w.today < w.year.weekGames.front());
    if (w.today == bm) {
        w.you.interviewedThisCycle = false;
        w.you.interest.clear();
        proxy_cycle_start(w);
    }
    just_hired_day(w, bm); // #99: the start's openings, interviews and guaranteed offer
    // your deadlines: interviews pass, offers expire, approaches lapse (a quiet no)
    for (std::size_t i = 0; i < w.seatOffers.size(); ++i)
        if (w.seatOffers[i].state == "open" && w.today > w.seatOffers[i].deadline) {
            w.seatOffers[i].state = "expired";
            if (SeatSearch* s = search_by_id(w, w.seatOffers[i].search); s && s->stage == 3 && s->offerTo == "you") {
                s->refused.push_back("you");
                s->stage = 2;
                next_offer(w, *s);
            }
        }
    for (auto& a : w.youApproaches)
        if (a.answer.empty() && w.today > a.deadline) a.answer = "decline";
    if (offseason) {
        for (std::size_t i = 0; i < w.seatSearches.size(); ++i) {
            SeatSearch& s = w.seatSearches[i];
            if (s.stage == 0 && team_season_over(w, s.team)) begin_search(w, w.seatSearches[i]);
            SeatSearch& t = w.seatSearches[i];
            if (t.stage == 1 && w.today >= t.opened + S.value("firstBy", 3)) close_first(w, w.seatSearches[i]);
            SeatSearch& u = w.seatSearches[i];
            if (u.stage == 2 && w.today >= u.opened + S.value("secondBy", 6)) close_second(w, w.seatSearches[i]);
            SeatSearch& v = w.seatSearches[i];
            // the day before the combine: anyone still searching hires his best man now (no refusals)
            if (v.stage >= 1 && v.stage < 4 && v.offerTo != "you" && w.today >= search_deadline(w) && w.today < w.year.weekGames.front() + 400) {
                std::vector<std::string> ids = seat_candidates(w, v);
                for (const auto& id : ids)
                    if (!v.score.count(id)) w.seatSearches[i].score[id] = owner_rank(w, v.team, id);
                SeatSearch& x = w.seatSearches[i];
                bool done = false;
                for (const auto& id : by_score(x.score, ids)) {
                    if (id == "you") continue;
                    Staff* c = find_staff(w, id);
                    if (!c || c->leaving || !c->pendingTeam.empty()) continue;
                    // no lateral move at the deadline: taking another club's GM would open its search past the
                    // deadline too, and that one would take a third club's GM, without end
                    if (c->role == kGM && !c->teamId.empty() && c->teamId != x.team) continue;
                    hire_ai(w, w.seatSearches[i], *c);
                    done = true;
                    break;
                }
                if (!done) { w.seatSearches[i].stage = 4; w.seatSearches[i].hired = fill_seat_now(w, x.team, kGM, "the combine", false); }
                seat_count(w, "forcedByCombine");
            }
        }
        // the guarantee (Q2): an interview every cycle with an opening; a direct offer in your second cycle out
        if (you_in_market(w) && bm >= 0 && w.today >= bm + SC(w).at("guarantee").value("byDay", 2)) {
            if (!w.you.interviewedThisCycle) {
                SeatSearch* best = nullptr;
                double bestScore = -1e18;
                for (auto& s : w.seatSearches)
                    if ((s.stage == 1) && tie_score(w, owner_id(s.team), "you") >= 0 && !std::count(s.refused.begin(), s.refused.end(), "you")) {
                        const double sc = s.score.count("you") ? s.score.at("you") : owner_rank(w, s.team, "you");
                        if (sc > bestScore) { bestScore = sc; best = &s; }
                    }
                if (best) {
                    best->score["you"] = bestScore;
                    invite_you(w, *best, std::max(w.today + 1, best->opened + S.value("firstBy", 3)));
                    seat_count(w, "guaranteeInterviews");
                }
            }
            if (w.you.directDue) {
                SeatSearch* least = nullptr;
                double lowest = 1e18;
                for (auto& s : w.seatSearches) {
                    if (s.stage < 1 || s.stage > 2 || tie_score(w, owner_id(s.team), "you") < 0) continue;
                    const double sh = share_in(w, last_served(w), s.team);
                    const double a = (sh < 0 ? 0.5 : sh) + 0.05 * w.L.city_of(s.team).marketIndex;
                    if (a < lowest) { lowest = a; least = &s; }
                }
                if (least) {
                    w.you.directDue = false;
                    least->direct = true;
                    seat_count(w, "guaranteeOffers");
                    make_offer_to_you(w, *least);
                }
            }
        }
        // soak: the proxy interviewed in its first cycle; any search still open past the combine
        if (w.today == search_deadline(w) + 1) {
            if (w.you.proxy && w.you.proxyFiredCycle >= 0 && w.you.proxyCycles == 0 && w.you.interviewedThisCycle) w.seatSoak[w.you.proxyFiredCycle]["proxyInterviewed"] += 1;
            for (const auto& s : w.seatSearches) seat_count(w, "pastCombine", s.stage < 4 && s.opened >= 0 ? 1 : 0);
        }
        // the cycle's end: a cycle out of work (seeking) counts toward the guarantee's direct offer
        if (w.today == search_deadline(w) && w.you.active && !w.you.retired && w.you.team.empty() && w.you.seeking) {
            ++w.you.cyclesOut;
            if (w.you.cyclesOut + 1 >= SC(w).at("guarantee").value("cycles", 2)) w.you.directDue = true;
        }
    }
    // R9: your coaches' offers past their deadline: he goes
    for (std::size_t i = 0; i < w.keepHim.size(); ++i)
        if (w.keepHim[i].answer.empty() && w.today > w.keepHim[i].deadline) answer_keep_him(w, w.keepHim[i].id, "let_go");
}

void seat_season_end(World& w)
{
    const int season = season_now(w);
    const Json& R = SC(w).at("reputation");
    // Executive of the Year (R7): every seat holder whose season was reviewed
    std::vector<const SeatTerm*> field;
    for (const auto& t : w.seatTerms)
        if (t.lastSeason == season && !t.generated) field.push_back(&t);
    for (const auto& t : w.seatTerms)
        if (t.lastSeason == season && t.generated && t.to == 0) field.push_back(&t);
    std::map<std::string, double> points;
    std::map<std::string, std::string> teamOf;
    if (!field.empty()) {
        std::map<std::string, double> jump, play, grade, draft;
        for (const SeatTerm* t : field) {
            const double now = share_in(w, season, t->team), before = share_in(w, season - 1, t->team);
            jump[t->person] = (now - (before < 0 ? 0.5 : before)) * 4.0;
            double p = 0;
            if (const TeamRecord* r = record_now(w, t->team)) p += r->seed > 0;
            for (const auto& rd : w.season.bracket.rounds)
                for (const auto& g : rd.games) p += 0.5 * (g.winner == t->team);
            p += w.season.bracket.champion == t->team;
            play[t->person] = p;
            double gs = 0;
            int gn = 0;
            for (const auto& d : w.deals)
                if (d.team == t->team && d.season == season)
                    for (const auto& g : d.atSigning)
                        if (g.grader == "staff") { gs += g.score; ++gn; }
            grade[t->person] = gn ? std::clamp(gs / gn * 3.0, -2.0, 2.0) : 0.0;
            int hits = 0, picks = 0;
            for (const auto& p2 : w.st.players)
                if (w.files.count(p2.id) && w.files.at(p2.id).draftedBy == t->team && p2.yearsPro >= 1 && p2.yearsPro <= 3) {
                    ++picks;
                    if (const SeasonLine* l = w.files.at(p2.id).line_of(season); l && l->gamesStarted >= 8) ++hits;
                }
            draft[t->person] = picks ? (static_cast<double>(hits) / picks - 0.35) * 4.0 : 0.0;
            teamOf[t->person] = t->team;
        }
        const Json& E = SC(w).at("eoy");
        for (const auto& v : E.at("voters")) {
            const std::string vid = v.at("id").get<std::string>();
            for (int k = 0; k < v.value("n", 1); ++k) {
                std::vector<std::pair<double, std::string>> ballot;
                for (const SeatTerm* t : field) {
                    const std::string& id = t->person;
                    const double s = v.value("winJump", 1.0) * jump[id] + v.value("playoffs", 1.0) * play[id] + v.value("grades", 1.0) * grade[id] + v.value("draft", 1.0) * draft[id] +
                                     gaussk(w, "eoy/" + std::to_string(season) + "/" + vid + std::to_string(k) + "/" + id, E.value("sd", 0.6));
                    ballot.push_back({s, id});
                }
                std::sort(ballot.begin(), ballot.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
                const double pts[] = {5, 3, 1};
                for (std::size_t i = 0; i < ballot.size() && i < 3; ++i) points[ballot[i].second] += pts[i];
            }
        }
        std::string winner;
        double most = -1;
        for (const auto& [id, p] : points)
            if (p > most) { most = p; winner = id; }
        if (!winner.empty()) {
            w.execOfYear[season] = winner;
            seat_count(w, "eoyNamed");
            for (auto& t : w.seatTerms)
                if (t.person == winner && t.team == teamOf[winner] && t.lastSeason == season) t.eoy++;
            w.log_tx(teamOf[winner], "exec_of_year", winner == "you" ? "" : winner, "Executive of the Year " + std::to_string(season));
        }
    }
    // reputation: a third of the way toward the season's read (recent seasons weigh most)
    for (const SeatTerm* t : field) {
        const double now = share_in(w, season, t->team), before = share_in(w, season - 1, t->team);
        if (now < 0) continue;
        double rec = 10.0 + jv(R, "share", 18.0) * (now - 0.5) + jv(R, "turnaround", 8.0) * (now - (before < 0 ? 0.5 : before));
        if (const TeamRecord* r = record_now(w, t->team)) rec += jv(R, "trip", 0.8) * (r->seed > 0);
        for (const auto& rd : w.season.bracket.rounds)
            for (const auto& g : rd.games) rec += jv(R, "playoffWin", 1.2) * (g.winner == t->team);
        rec += jv(R, "title", 2.5) * (w.season.bracket.champion == t->team);
        int met = 0, n = 0;
        const OwnerState& ow = w.teams.at(t->team).owner; // #15: the review has drawn next season's goals; read the judged ones
        for (const auto& g : ow.lastGoalsSeason == season ? ow.lastGoals : ow.goals)
            if (g.tier == "primary" || g.tier == "secondary") { ++n; met += g.met > 0; }
        if (n) rec += jv(R, "goals", 2.0) * (static_cast<double>(met) / n - 0.5);
        if (w.execOfYear.count(season) && w.execOfYear.at(season) == t->person) rec += jv(R, "eoy", 1.5) / jv(R, "pace", 0.21) * 0.5;
        rec = std::clamp(rec, 1.0, 20.0);
        const double pace = jv(R, "pace", 0.21);
        if (t->person == "you") w.you.reputation = std::clamp(std::round(10.0 * (w.you.reputation + pace * (rec - w.you.reputation))) / 10.0, 1.0, 20.0);
        else if (Staff* s = find_staff(w, t->person)) s->reputation = std::clamp(std::round(10.0 * (s->reputation + pace * (rec - s->reputation))) / 10.0, 1.0, 20.0);
    }
    // a title: the owner remembers it (R5)
    if (!w.season.bracket.champion.empty())
        for (const SeatTerm* t : field)
            if (t->team == w.season.bracket.champion)
                tie_reason(w, owner_id(t->team), t->person, "won_title", jv(SC(w).at("memory"), "title", 25.0), "Won us a title (" + std::to_string(season) + ")", {}, 99.0);
}

void seat_new_league_year(World& w)
{
    You& y = w.you;
    if (!y.active) return;
    if (!y.team.empty()) {
        y.earningsM += static_cast<double>(y.salary) / 1e6;
        y.earningsByTeam[y.team] += static_cast<double>(y.salary) / 1e6; // #100: the clubs that paid you
    }
    else if (!y.retired && y.outSince >= 0) {
        const int out = season_now(w) - y.outSince;
        for (const auto& s : SC(w).at("outOfWork").at("slip"))
            if (out == s[0].get<int>()) {
                y.reputation = std::clamp(y.reputation + s[1].get<double>(), 1.0, 20.0);
                ++y.slips;
            }
    }
}

// ---------------------------------------------------------------- the job market (you)

std::vector<std::string> job_openings(const World& w)
{
    std::vector<std::string> v;
    for (const auto& s : w.seatSearches)
        if (s.stage < 4) v.push_back(s.team);
    return v;
}

std::vector<std::string> interview_questions(const World& w, const std::string& team, int count)
{
    const OwnerState& o = w.teams.at(team).owner;
    std::vector<std::string> v;
    std::vector<std::pair<double, std::string>> rest;
    for (const auto& q : IV(w).at("questions")) {
        const std::string id = q.at("id").get<std::string>();
        if (q.value("always", false)) { v.push_back(id); continue; }
        double care = 0;
        if (q.contains("scales"))
            for (const auto& sc : q.at("scales")) {
                const std::string k = sc.get<std::string>();
                care = std::max(care, std::abs((o.scales.count(k) ? o.scales.at(k) : 10) - 10.5));
            }
        rest.push_back({care, id});
    }
    std::stable_sort(rest.begin(), rest.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    for (const auto& [c, id] : rest)
        if (static_cast<int>(v.size()) < count) v.push_back(id);
    return v;
}

std::string express_interest(World& w, const std::string& team)
{
    You& y = w.you;
    if (!y.active || y.retired) return "no career";
    SeatSearch* s = open_search_of(w, team);
    if (!s) return "no opening at " + team;
    if (y.team == team) return "that's your club";
    if (y.interest.count(team)) return "";
    if (!y.team.empty()) { // employed: you ask your owner first; asking costs you (section 6)
        const Json& I = SC(w).at("interest");
        const OwnerState& mine = w.teams.at(y.team).owner;
        double cost = jv(I, "ask", -6.0) * (mine.scales.count("motive") && mine.scales.at("motive") <= 8 ? jv(I, "pride", 1.5) : 1.0);
        const std::string label = standing_label(w, mine.standing);
        if (label == "Low" || label == "Very low") cost *= jv(I, "lowAlready", 0.5);
        owner_culture(w, y.team, cost, "Asked to apply to " + team);
        double p = SC(w).at("search").at("permission").value("base", 0.45);
        if (label == "Low" || label == "Very low" || y.contractEnd <= season_now(w)) p = 1.0;
        if (!rng_of(w, "apply/" + team + "/" + std::to_string(season_now(w))).chance(p)) {
            w.log_tx(y.team, "you_apply_refused", "", "your owner refused: " + team, team);
            return "your owner refused";
        }
    }
    y.interest.insert(team);
    // an open search with interviews under way takes you if he'd rank you in his top few
    if (s->stage == 1) {
        if (!s->score.count("you")) s->score["you"] = owner_rank(w, team, "you");
        std::vector<std::string> ids;
        for (const auto& [id, sc] : s->score) ids.push_back(id);
        const auto order = by_score(s->score, ids);
        const auto pos = std::find(order.begin(), order.end(), "you") - order.begin();
        if (pos < SC(w).at("search").value("interestTop", 6)) invite_you(w, *s, std::max(w.today + 1, s->opened + SC(w).at("search").value("firstBy", 3)));
    }
    w.log_tx(team, "you_interest", "", "you asked about the job");
    return "";
}

std::string answer_interview(World& w, int id, const std::map<std::string, std::string>& answers)
{
    for (auto& iv : w.youInterviews) {
        if (iv.id != id) continue;
        if (iv.done) return "that interview is over";
        if (w.today > iv.deadline) return "past the deadline";
        for (const auto& [qid, rid] : answers) {
            if (!std::count(iv.questions.begin(), iv.questions.end(), qid)) return "not asked: " + qid;
            const Json* q = question(w, qid);
            if (!q || !reply(*q, rid)) return "no such reply: " + rid;
        }
        if (answers.size() != iv.questions.size()) return "answer every question";
        iv.answers = answers;
        iv.done = true;
        return "";
    }
    return "no such interview";
}

std::string accept_offer(World& w, int id, long long salary)
{
    SeatOffer* of = nullptr;
    for (auto& o : w.seatOffers)
        if (o.id == id) of = &o;
    if (!of || of->state != "open") return "no open offer";
    if (w.today > of->deadline) return "past the deadline";
    if (salary == 0) salary = of->ask;
    const SeatOffer offer = *of;
    const double cut = SC(w).at("you").value("offerCut", 0.1);
    if (salary > of->ask || static_cast<double>(salary) < static_cast<double>(of->ask) * (1.0 - cut) - 1) return "between 90 % of your price and your price";
    of->state = "accepted";
    of = nullptr;
    SeatSearch* s = search_by_id(w, offer.search);
    You& y = w.you;
    if (y.proxy) { // the soak's scripted you: counted as hired; the seat goes to the next man
        if (y.proxyCycles == 0 && y.interviewedThisCycle) w.seatSoak[y.proxyFiredCycle]["proxyInterviewed"] += 1;
        w.seatSoak[y.proxyFiredCycle]["proxyHired"] += 1;
        w.seatSoak[y.proxyFiredCycle]["proxyHiredCycles"] += y.proxyCycles + 1;
        y.proxyFiredCycle = -1;
        y.directDue = false;
        w.seatTerms.erase(std::remove_if(w.seatTerms.begin(), w.seatTerms.end(), [](const SeatTerm& t) { return t.person == "you"; }), w.seatTerms.end());
        if (s) { s->refused.push_back("you"); s->stage = 2; next_offer(w, *s); }
        for (auto& o : w.seatOffers)
            if (o.state == "open") o.state = "withdrawn";
        for (auto& x : w.seatSearches) x.invited.erase(std::remove(x.invited.begin(), x.invited.end(), "you"), x.invited.end());
        return "";
    }
    const std::string team = offer.team;
    if (!y.team.empty()) you_leave(w, "left", "Left for " + w.L.team(team).fullName);
    withdraw_you(w, team);
    y.team = team;
    w.userTeam = team;
    y.salary = salary;
    y.seatSince = seat_deal_start(w);
    y.seatSinceDay = w.today;
    y.contractEnd = y.seatSince + offer.years - 1;
    y.conditions = std::set<std::string>(offer.conditions.begin(), offer.conditions.end());
    y.outSince = -1;
    y.cyclesOut = 0;
    y.directDue = false;
    y.seeking = true;
    y.interest.clear();
    CareerJob j;
    j.from = y.seatSince;
    j.team = team;
    j.role = kYouRole;
    y.career.push_back(j);
    // the seat's last holder: an interim stays on as your number two; a fired or leaving one goes when the
    // carousel fills your number-two job
    if (Staff* g = gm_staff(w, team); g && g->interimSeat) g->interimSeat = false;
    for (auto& t : w.seatTerms)
        if (t.team == team && t.to == 0 && t.person != "you") end_term(w, t.person, team, "replaced", "");
    start_term(w, "you", team);
    owner_fresh_start(w, team);
    OwnerState& o = w.teams.at(team).owner;
    o.nextVision = offer.vision;
    o.nextVisionYears = offer.visionYears;
    if (SeatSearch* mine = search_by_id(w, offer.search)) { mine->hired = "you"; mine->hiredDay = w.today; mine->stage = 4; }
    // "Hire my own": the head coach goes (you hire; the carousel fills it unless you hire first)
    if (y.conditions.count("own_coach"))
        for (auto& c : w.st.staff)
            if (c.teamId == team && c.role == "Head coach" && !c.leaving) { fire_staff(w, team, c.id, "the new president hires his own"); break; }
    // on your first day agents read a blend: half your personal tags, half the club's (section 5)
    auto& club = w.teams.at(team).reputation.bySeason;
    std::set<int> seasons;
    for (const auto& [s2, m] : club) seasons.insert(s2);
    for (const auto& [s2, m] : y.tags) seasons.insert(s2);
    for (int s2 : seasons) {
        std::set<std::string> pats;
        for (const auto& [k, v] : club[s2]) pats.insert(k);
        if (y.tags.count(s2))
            for (const auto& [k, v] : y.tags.at(s2)) pats.insert(k);
        for (const auto& k : pats) club[s2][k] = 0.5 * club[s2][k] + 0.5 * (y.tags.count(s2) && y.tags.at(s2).count(k) ? y.tags.at(s2).at(k) : 0.0);
    }
    w.log_tx(team, "you_hired", "", "President of Football Operations (" + std::to_string(offer.years) + " years, $" + std::to_string(salary / 1000) + "K a year)");
    return "";
}

std::string decline_offer(World& w, int id)
{
    for (std::size_t i = 0; i < w.seatOffers.size(); ++i) {
        if (w.seatOffers[i].id != id) continue;
        if (w.seatOffers[i].state != "open") return "no open offer";
        // #99: declining the guaranteed offer when it's your last: the game asks first (sit out a season, or take it)
        if (just_hired_cycle(w) && id == w.you.guaranteeOffer && !w.you.guaranteeAsked) {
            int others = 0;
            for (const auto& o : w.seatOffers) others += o.state == "open" && o.id != id;
            if (others == 0) {
                w.you.guaranteeAsked = true;
                return "your last offer: sit out a season, or take this job";
            }
        }
        w.seatOffers[i].state = "declined";
        const std::string team = w.seatOffers[i].team;
        const int search = w.seatOffers[i].search;
        if (SeatSearch* s = search_by_id(w, search); s && s->stage == 3 && s->offerTo == "you") {
            s->refused.push_back("you");
            s->stage = 2;
            next_offer(w, *s);
        }
        w.log_tx(team, "you_declined", "", "you turned down the job");
        return "";
    }
    return "no such offer";
}

std::string answer_approach(World& w, int id, const std::string& answer)
{
    for (auto& a : w.youApproaches) {
        if (a.id != id) continue;
        if (!a.answer.empty()) return "already answered";
        if (!a.granted) return "your owner said no";
        if (answer != "listen" && answer != "decline" && answer != "decline_publicly") return "listen | decline | decline_publicly";
        a.answer = answer;
        const Json& I = SC(w).at("interest");
        You& y = w.you;
        if (y.team.empty()) return "";
        const OwnerState& mine = w.teams.at(y.team).owner;
        const bool pride = mine.scales.count("motive") && mine.scales.at("motive") <= 8;
        const std::string label = standing_label(w, mine.standing);
        if (answer == "listen") {
            double cost = jv(I, "listen", -4.0) * (pride ? jv(I, "pride", 1.5) : 1.0);
            if (label == "Low" || label == "Very low") cost *= jv(I, "lowAlready", 0.5);
            owner_culture(w, y.team, cost, "Listened to " + a.team);
            // it can leak (R4): the usual leak odds
            add_rumour(w, y.team, "", "job_interest", 1.0, "The president talked to " + w.L.team(a.team).fullName, a.team);
            if (!w.rumours.empty() && w.rumours.back().text.find(w.L.team(a.team).fullName) != std::string::npos) media_reason(w, y.team, jv(I, "leakMedia", -3.0), "Talking to other clubs", 6, "interest_elsewhere");
            if (SeatSearch* s = open_search_of(w, a.team); s && s->stage <= 1) {
                if (s->stage == 0) { y.interest.insert(a.team); }
                else invite_you(w, *s, std::max(w.today + 1, s->opened + SC(w).at("search").value("firstBy", 3)));
            }
        } else if (answer == "decline_publicly") {
            owner_culture(w, y.team, jv(I, "decline", 2.0), "Declined " + a.team + " publicly");
            media_reason(w, y.team, jv(I, "declineMedia", 1.0), "\"I'm staying\"", 4, "loyalty");
        }
        return "";
    }
    return "no such approach";
}

std::string sit_out(World& w, bool out)
{
    if (!w.you.active || !w.you.team.empty()) return "only out of work";
    // #99: the answer to "sit out a season, or take the guaranteed offer?": sitting out turns it down
    if (out && !just_hired_question(w).empty()) {
        const int id = w.you.guaranteeOffer;
        w.you.guaranteeAsked = false;
        w.you.guaranteeOffer = -2; // answered: no second guarantee this cycle
        w.you.seeking = false;
        return decline_offer(w, id);
    }
    w.you.seeking = !out;
    return "";
}

std::string retire_you(World& w)
{
    You& y = w.you;
    if (!y.active || y.retired) return "no career";
    const std::string lastTeam = !y.team.empty() ? y.team : y.career.empty() ? std::string() : y.career.back().team;
    if (!y.team.empty()) you_leave(w, "retired", "You retired");
    y.retired = true;
    y.seeking = false;
    withdraw_you(w, "");
    w.log_tx("", "you_retired", "", "you retired");
    legacy_send_off(w, lastTeam); // #100: the send-off and the news; the legacy page becomes final
    return "";
}

// ---------------------------------------------------------------- the resume and the trees

std::string mentor_of(const World& w, const std::string& id)
{
    const Staff* s = find_staff(w, id);
    return s ? s->mentor : "";
}

std::vector<std::string> tree_of(const World& w, const std::string& id)
{
    std::vector<std::string> v;
    for (const auto& s : w.st.staff) {
        if (s.mentor != id) continue;
        bool gm = s.role == kGM;
        for (const auto& t : w.seatTerms) gm = gm || t.person == s.id;
        if (gm) v.push_back(s.id);
    }
    return v;
}

Json resume_json(const World& w, const std::string& person)
{
    Json rows = Json::array();
    int seasons = 0, wins = 0, losses = 0, ties = 0, div = 0, trips = 0, pw = 0, conf = 0, titles = 0, eoy = 0, picks = 0, dev = 0;
    std::vector<std::string> hcs;
    for (const auto& t : w.seatTerms) {
        if (t.person != person) continue;
        double mean = 0;
        for (double s : t.shares) mean += s;
        mean = t.shares.empty() ? 0.5 : mean / t.shares.size();
        Json r{{"team", t.team}, {"from", t.from}, {"to", t.to}, {"seasons", t.seasons}, {"wins", t.wins}, {"losses", t.losses}, {"ties", t.ties},
               {"winPct", std::round(1000 * mean) / 1000}, {"divisionTitles", t.divTitles}, {"playoffTrips", t.trips}, {"playoffWins", t.playoffWins},
               {"conferenceTitles", t.confTitles}, {"titles", t.titles}, {"turnaround", std::round(1000 * (mean - t.baseShare)) / 1000},
               {"goals", {{"primary", {t.primaryMet, t.primaryN}}, {"secondary", {t.secondaryMet, t.secondaryN}}, {"visions", {t.visionsMet, t.visionsN}}}},
               {"draftedStarters", t.devStarts}, {"deadMoneyPct", t.seasons ? std::round(10 * t.deadSum / t.seasons) / 10 : 0.0},
               {"capSpaceAtExitM", t.capSpaceAtExit}, {"commitNextAtExitM", t.commitAtExit}, {"rosterAgeAtExit", t.ageAtExit},
               {"execOfYear", t.eoy}, {"staffHirePicks", t.hirePicks}, {"headCoachesHired", t.hcHired}, {"ended", t.ended}, {"endLine", t.endLine},
               {"generated", t.generated}};
        // Deals (#72): the share graded B or better, the best and the worst (this team, his years)
        int dealN = 0, good = 0;
        double best = -1e9, worst = 1e9;
        std::string bestId, worstId;
        for (const auto& d : w.deals) {
            if (d.team != t.team || d.season < t.from || (t.to && d.season > t.to)) continue;
            const std::string letter = !d.final_.empty() ? d.final_ : d.running;
            if (letter.empty()) continue;
            ++dealN;
            good += letter[0] == 'A' || letter[0] == 'B';
            double sc = 0;
            for (const auto& [s2, v] : d.seasons) sc += v.second;
            if (sc > best) { best = sc; bestId = d.playerId; }
            if (sc < worst) { worst = sc; worstId = d.playerId; }
        }
        r["deals"] = {{"graded", dealN}, {"bOrBetterPct", dealN ? std::round(1000.0 * good / dealN) / 10 : 0.0}, {"best", bestId}, {"worst", worstId}};
        rows.push_back(r);
        seasons += t.seasons; wins += t.wins; losses += t.losses; ties += t.ties; div += t.divTitles; trips += t.trips; pw += t.playoffWins;
        conf += t.confTitles; titles += t.titles; eoy += t.eoy; picks += t.hirePicks; dev += t.devStarts;
        for (const auto& h : t.hcHired) hcs.push_back(h);
    }
    // coordinators who became head coaches elsewhere (his tree in coaching) and executives from his front office
    std::vector<std::string> tree = tree_of(w, person);
    Json out{{"person", person}, {"rows", rows},
             {"totals", {{"seasons", seasons}, {"wins", wins}, {"losses", losses}, {"ties", ties}, {"divisionTitles", div}, {"playoffTrips", trips},
                         {"playoffWins", pw}, {"conferenceTitles", conf}, {"titles", titles}, {"execOfYear", eoy}, {"staffHirePicks", picks}, {"draftedStarters", dev}}},
             {"reputation", person_reputation(w, person)}, {"reputationWord", reputation_word(w, person_reputation(w, person))},
             {"mentor", person == "you" ? "" : mentor_of(w, person)}, {"tree", tree}, {"headCoachesHired", hcs}};
    if (person == "you") {
        Json tags = Json::object();
        for (const auto& [s, m] : w.you.tags)
            for (const auto& [k, v] : m) tags[k] = tags.value(k, 0.0) + v;
        out["personalPatterns"] = tags;
        out["background"] = w.you.background;
        out["earningsM"] = std::round(10 * w.you.earningsM) / 10;
    }
    return out;
}

double inherited_promise_scale(const World& w, const std::string& team, int madeDay)
{
    int startDay = -1, startSeason = -1;
    if (w.you.active && w.you.team == team) { startDay = w.you.seatSinceDay; startSeason = w.you.seatSince; }
    else
        for (const auto& t : w.seatTerms)
            if (t.team == team && t.to == 0 && !t.generated) { startDay = t.fromDay; startSeason = t.from; }
    if (startDay < 0 || madeDay >= startDay || season_now(w) > startSeason) return 1.0;
    return SC(w).at("inherited").value("breakScale", 0.5);
}

// ---------------------------------------------------------------- assistants' ambitions (R9)

bool open_to_interviews(const World& w, const Staff& s)
{
    if (s.teamId.empty() || !is_coach_role(w, s.role) || s.role == "Head coach") return false;
    if (!regular_season_over(w) || !team_season_over(w, s.teamId)) return false;
    const int amb = SC(w).at("ambition").value("ambitious", 14);
    const int ego = w.pd.trait("ego"), comp = w.pd.trait("competitiveness");
    auto t = [&](int i) { return i >= 0 && static_cast<std::size_t>(i) < s.personality.size() ? s.personality[static_cast<std::size_t>(i)] : 0; };
    if (t(ego) < amb && t(comp) < amb) return false;
    for (const char* r : {"Head coach", "Offensive coordinator", "Defensive coordinator", "Special teams coordinator"})
        if (is_promotion(w, s.role, r) && ready_for(w, s, r)) return true;
    return false;
}

bool hot_candidate(const World& w, const Staff& s) { return s.hotSeason == season_now(w); }

bool keep_him_first(World& w, Staff& c, const std::string& team, const std::string& role, long long salary, int years)
{
    if (w.userTeam.empty() || c.teamId != w.userTeam) return false;
    const Json& A = SC(w).at("ambition");
    if (tie_score(w, c.id, "you") < A.value("goodTie", 15.0)) {
        w.log_tx(c.teamId, "staff_leaving_fyi", c.id, c.role + " -> " + team + "'s " + role);
        return false;
    }
    KeepHim k;
    k.id = ++w.nextJobId;
    k.day = w.today;
    k.deadline = w.today + A.value("deadline", 2);
    k.staffId = c.id;
    k.team = team;
    k.role = role;
    k.salary = salary;
    k.years = years;
    k.promotion = is_promotion(w, c.role, role);
    w.keepHim.push_back(k);
    w.log_tx(c.teamId, "staff_offer_to_you", c.id, w.L.team(team).fullName + " offered me their " + role + " job", team);
    return true;
}

bool keep_him_open(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& k : w.keepHim)
        if (k.answer.empty() && k.team == team && k.role == role) return true;
    return false;
}

std::string answer_keep_him(World& w, int id, const std::string& answer, long long raise, int years, const std::string& promise)
{
    for (auto& k : w.keepHim) {
        if (k.id != id) continue;
        if (!k.answer.empty()) return "already answered";
        if (answer != "counter" && answer != "let_go") return "counter | let_go";
        Staff* c = find_staff(w, k.staffId);
        k.answer = answer;
        if (!c || c->teamId != w.userTeam) return "";
        bool goes = answer == "let_go";
        if (!goes) {
            const Json& C = SC(w).at("ambition").at("counter");
            double p = C.value("base", 0.45);
            const long long mine = c->salary + std::max(0LL, raise);
            if (raise > 0 && static_cast<double>(raise) >= 0.1 * static_cast<double>(c->salary)) p += C.value("raise", 0.25);
            if (!promise.empty() && make_coach_promise(w, c->teamId, c->id, promise).empty()) p += C.value("promise", 0.15);
            p += C.value("tie", 0.004) * tie_score(w, c->id, "you");
            // his morale, on its own scale (centred on 0; Happy from +10, Unhappy from -10): -1..+1 (audit F15: it was
            // (score - 50) / 50, about -1 for everyone)
            p += C.value("morale", 0.1) * std::clamp(staff_morale_score(w, *c) / 10.0, -1.0, 1.0);
            p -= std::clamp(static_cast<double>(k.salary - mine) / std::max(1.0, static_cast<double>(k.salary)), -0.3, 0.6);
            if (k.promotion) p = std::min(p, C.value("promotion", 0.05)); // a step up he takes nearly every time
            goes = !rng_of(w, "keep/" + c->id + "/" + std::to_string(k.id)).chance(std::clamp(p, 0.0, 0.95));
            if (!goes) {
                c->salary = mine;
                c->contractEnd += std::max(0, years);
                w.staffTried.insert(k.team + "|" + k.role + "|" + c->id);
                tie_reason(w, c->id, "you", "kept", 5.0, "You fought to keep him", {}, 2.0);
                w.log_tx(c->teamId, "staff_stayed", c->id, "turned down " + k.team);
                return "";
            }
        }
        hire_staff(w, k.team, c->id, k.role, k.salary, k.years);
        return "";
    }
    return "no such decision";
}

void staff_interviewed(World& w, const std::string& team, const std::string& role, const std::vector<std::string>& ids)
{
    const std::string key = team + "|" + role;
    if (w.staffInterviews.count(key)) return;
    std::vector<std::string>& v = w.staffInterviews[key];
    for (const auto& id : ids) {
        Staff* c = find_staff(w, id);
        if (!c || c->teamId.empty() || c->teamId == team || !is_promotion(w, c->role, role)) continue;
        v.push_back(id);
        c->hotSeason = season_now(w);
        // an interview can leak (#63): "Coordinator X interviewed in Denver"
        add_rumour(w, c->teamId, "", "staff_interview", 1.0, c->name() + " interviewed with " + w.L.team(team).fullName + " (" + role + ")", team);
    }
}

void staff_hired_after_interviews(World& w, const std::string& team, const std::string& role, const std::string& hiredId)
{
    const auto it = w.staffInterviews.find(team + "|" + role);
    if (it == w.staffInterviews.end()) return;
    const int season = season_now(w);
    for (const auto& id : it->second) {
        if (id == hiredId) continue;
        Staff* c = find_staff(w, id);
        if (!c || c->teamId.empty()) continue;
        staff_morale_event(w, *c, "passedOver", "Interviewed with " + w.L.team(team).fullName + ", not hired");
        c->passedOverRuns = c->passedOverSeason == season - 1 || c->passedOverSeason == season ? c->passedOverRuns + (c->passedOverSeason == season ? 0 : 1) : 1;
        c->passedOverSeason = season;
        seat_count(w, "staffPassedOver");
    }
    w.staffInterviews.erase(it);
}

std::string refuse_interviews(World& w, const std::string& staffId, bool refuse)
{
    const Staff* s = find_staff(w, staffId);
    if (!s || s->teamId != w.userTeam || w.userTeam.empty()) return "not on your staff";
    const std::string key = staffId + "|" + std::to_string(season_now(w));
    if (refuse) w.interviewsRefused.insert(key);
    else w.interviewsRefused.erase(key);
    return "";
}

bool interviews_refused(const World& w, const std::string& staffId) { return w.interviewsRefused.count(staffId + "|" + std::to_string(season_now(w))) > 0; }

// ---------------------------------------------------------------- hooks from the staff loop

void seat_gm_joined(World& w, const std::string& team, const std::string& newId, const std::string& outId, const std::string& fromRole, bool interim)
{
    if (!w.userTeam.empty() && team == w.userTeam) return; // your number two
    Staff* c = find_staff(w, newId);
    if (!c) return;
    if (interim) {
        c->interimSeat = true;
        c->contractEnd = seat_deal_start(w);
        open_search(w, team, "left", c->id);
        return;
    }
    c->interimSeat = false;
    // the outgoing holder's row (not renewed, retired, left: closed already when it opened; else now)
    for (auto& t : w.seatTerms)
        if (t.team == team && t.to == 0 && t.person != newId) end_term(w, t.person, team, outId == t.person ? "replaced" : "replaced", "");
    // stats: a retread, a promotion, a fired man back within two cycles
    bool before = false;
    for (const auto& t : w.seatTerms)
        if (t.person == newId) {
            before = true;
            if (t.ended == "fired" && t.to >= 0 && seat_deal_start(w) - t.to <= 2) w.seatSoak[t.to]["firedRehired"] += 1;
        }
    for (const auto& j : c->career) before = before || (j.role == kGM && !j.team.empty() && j.team != team);
    seat_count(w, "seatHires");
    if (before) seat_count(w, "retreads");
    const Json& roles = SC(w).at("trees").at("roles");
    bool promoted = false;
    for (const auto& r : roles) promoted = promoted || r.get<std::string>() == fromRole;
    if (promoted) seat_count(w, "promoted");
    start_term(w, newId, team);
    if (c->mentor.empty()) c->mentor = compute_mentor(w, newId);
    if (!c->mentor.empty()) seat_count(w, "withMentor");
    owner_fresh_start(w, team);
    if (SeatSearch* s = open_search_of(w, team)) { s->hired = newId; s->hiredDay = w.today; s->stage = 4; }
    w.log_tx(team, "gm_hired", newId, fromRole.empty() ? "" : "from " + fromRole);
    bring_own_director(w, team, *c);
}

void seat_hire_pick(World& w, const std::string& team)
{
    const std::string h = seat_holder(w, team);
    if (h.empty()) return;
    for (auto& t : w.seatTerms)
        if (t.person == h && t.team == team && t.to == 0) t.hirePicks++;
}

void seat_hc_hired(World& w, const std::string& team, const std::string& hcId)
{
    const std::string h = seat_holder(w, team);
    if (h.empty()) return;
    for (auto& t : w.seatTerms)
        if (t.person == h && t.team == team && t.to == 0) t.hcHired.push_back(hcId);
}

void seat_rep_event(World& w, const std::string& team, const std::string& pattern, double amount)
{
    if (w.you.active && w.you.team == team) w.you.tags[season_now(w)][pattern] += amount;
}

} // namespace fmgmt
