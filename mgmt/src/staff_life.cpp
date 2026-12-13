// #13 staff loop (group 8 M2), sections 5-7: the yearly life (age, growth, decline, retirement, the pool), where new
// staff come from (inflow, retired players: M0), and the carousel (firings, expiring deals, hiring, permission,
// staff-hire picks). Data: data/staff/career.json. See staff_career.h.
#include "footballmgmt/budget.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/person_page.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/draft.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/health.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/tendencies.h"

namespace fmgmt {

namespace {

const Json& CR(const World& w) { return w.dir.cached("staff/career.json"); }

int season_now(const World& w) { return w.year.season; }

// the first season of a deal signed today: after the regular season, the next league year's
int deal_start(const World& w) { return w.today > w.year.weekGames.back() ? season_now(w) + 1 : season_now(w); }

double jv(const Json& j, const char* k, double d) { return j.value(k, d); }

int rung(const World& w, const std::string& role, std::string* ladder = nullptr)
{
    for (auto it = CR(w).at("rungs").begin(); it != CR(w).at("rungs").end(); ++it)
        if (it.value().contains(role)) {
            if (ladder) *ladder = it.key();
            return it.value().at(role).get<int>();
        }
    return -1;
}

int years_in(const World& w, const Staff& s, const Json& roles)
{
    int y = 0;
    for (const auto& j : s.career)
        for (const auto& r : roles)
            if (j.role == r.get<std::string>()) y += std::max(0, (j.to ? j.to : season_now(w)) - j.from + 1);
    return y;
}

bool held(const Staff& s, const std::string& role)
{
    for (const auto& j : s.career)
        if (j.role == role) return true;
    return false;
}

Rng rng_for(const World& w, const std::string& what) { return Rng(w.seed ^ Rng::hash("staff-life/" + std::to_string(w.today) + "/" + what), 59); }

std::vector<std::string> team_ids(const World& w)
{
    std::vector<std::string> v;
    for (const auto& t : w.L.teams) v.push_back(t.id);
    return v;
}

Staff* holder(World& w, const std::string& team, const std::string& role, int index = 0)
{
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.role == role && index-- == 0) return &s;
    return nullptr;
}

void count(World& w, const std::string& key, double n = 1) { w.staffSoak[season_now(w)][key] += n; }

// Swaps two people's places in the staff list (a seat's place says which side a position coach coaches).
void swap_places(World& w, const std::string& a, const std::string& b)
{
    if (a == b) return;
    std::size_t ia = w.st.staff.size(), ib = ia;
    for (std::size_t i = 0; i < w.st.staff.size(); ++i) {
        if (w.st.staff[i].id == a) ia = i;
        if (w.st.staff[i].id == b) ib = i;
    }
    if (ia < w.st.staff.size() && ib < w.st.staff.size()) std::swap(w.st.staff[ia], w.st.staff[ib]);
}

// A generated person for the pool (inflow, a top-up), with a history and a reputation.
Staff& generate_pool_person(World& w, const std::string& role, double quality, int ageLo, int ageHi, Rng& r, const std::string& stream)
{
    Staff s = generate_staff(w.sd, w.pd, w.gen, w.fog, role, quality, "", w.st.nextStaffId, r);
    s.age = std::clamp(r.range(ageLo, ageHi), 24, 72);
    refresh_staff(w.sd, s);
    w.st.staff.push_back(s);
    Staff& n = w.st.staff.back();
    if (role == "General manager") {
        Rng pr(w.seed ^ Rng::hash("pool-philosophy/" + n.id), 61);
        w.gmPhilosophy[n.id] = roll_philosophy(w, n, "", pr);
    }
    // his past: generated jobs at colleges and other clubs (the league-start #68 history), ending last season
    assign_coach_traits(w);
    seed_coach_tendencies(w);
    staff_career_seed(w);
    if (!n.career.empty() && n.career.back().to == 0) n.career.back().to = season_now(w);
    n.teamSince = 0;
    count(w, "inflow:" + stream);
    if (stream == "topUp") count(w, "topUp:" + role);
    w.log_tx("", "staff_pool", n.id, role + " (" + stream + ")");
    return n;
}

// The club's fogged read of a candidate for a role, its head coach's pull toward his tree (a tie, or a shared club).
double club_read(const World& w, const std::string& team, const Staff& c, const std::string& role)
{
    const Json& K = CR(w).at("carousel");
    Rng r(w.seed ^ Rng::hash("staff-read/" + team + "/" + c.id + "/" + role), 67);
    double v = market_rating(w, c, role) + r.gauss(0.0, jv(K, "readSd", 1.0));
    v += coach_trend_term(w, c, role); // #18: hot schemes and profiles, a champion's staff
    if (role != "Head coach" && role != "General manager") {
        const Staff* hc = team_coach(w, team, "Head coach");
        if (hc && hc->id != c.id) {
            v += jv(K, "tieWeight", 0.02) * tie_score(w, hc->id, c.id);
            bool together = false;
            for (const auto& a : hc->career)
                for (const auto& b : c.career)
                    if (!a.team.empty() && a.team == b.team && a.from <= (b.to ? b.to : season_now(w)) && b.from <= (a.to ? a.to : season_now(w))) together = true;
            if (together) v += jv(K, "treeBonus", 1.0);
        }
    }
    return v;
}

long long ask_of(const World& w, const Staff& c, const std::string& role)
{
    const Json& K = CR(w).at("carousel");
    const double v = static_cast<double>(market_value(w, c, role)) * (c.teamId.empty() ? jv(K, "unemployedAsk", 0.95) : jv(K, "employedAsk", 1.1)) *
                     coach_fashion_pay(w, c, role); // #18: hot profiles ask for more
    return static_cast<long long>(std::llround(v / 1000.0)) * 1000;
}

double budget_room_m(const World& w, const std::string& team, const Staff* outgoing)
{
    // #49: the Staff area's free money (every hired person's pay, buyouts, clinics), plus the man leaving
    return area_free_m(w, team, "staff") + (outgoing ? static_cast<double>(outgoing->salary) / 1e6 : 0.0);
}

// Who could take this seat: the pool any time; another club's staff only after the regular season (a promotion
// can't be refused; a lateral move needs permission); his own club's staff as a promotion. `today`: only men who
// can join today.
std::vector<Staff*> candidates(World& w, const std::string& team, const std::string& role, bool today, bool poolOnly = false)
{
    std::vector<Staff*> v;
    const bool open = regular_season_over(w);
    for (auto& c : w.st.staff) {
        if (c.retiring || !c.pendingTeam.empty()) continue;
        if (c.teamId == team && c.role == role) continue;
        if (business_role(w, c.role) != business_role(w, role)) continue;
        if (!ready_for(w, c, role)) continue;
        if (!c.teamId.empty()) {
            if (poolOnly) continue;  // a seat refilled on the spot takes no one else's man (no chain of moves)
            if (c.leaving) continue; // his club is replacing him: he joins the pool then
            const bool promo = is_promotion(w, c.role, role);
            if (c.teamId == team) { if (!promo) continue; }
            else {
                if (!open) continue;
                if (today && !team_season_over(w, c.teamId)) continue;
                if (!promo && !w.userTeam.empty() && c.teamId == w.userTeam) { // #16 R9: yours: you may refuse a sideways move
                    if (interviews_refused(w, c.id)) {
                        const std::string key = "refused|" + c.id + "|" + std::to_string(season_now(w));
                        if (w.staffTried.insert(key).second) tie_reason(w, c.id, "you", "permission_refused", -8.0, "Refused permission to interview with " + team, {}, 1.0);
                        continue;
                    }
                } else if (!promo) {
                    Rng r(w.seed ^ Rng::hash("staff-permission/" + c.teamId + "/" + c.id + "/" + std::to_string(season_now(w))), 71);
                    if (!r.chance(jv(CR(w).at("carousel"), "permission", 0.5))) {
                    // his club refused a lateral move (S2: career): once a season
                    const std::string key = "blocked|" + c.id + "|" + std::to_string(season_now(w));
                    if (w.staffTried.insert(key).second) {
                        const bool unhappy = staff_morale_word(w, c) == "Unhappy" || staff_morale_word(w, c) == "Checked out";
                        staff_morale_event(w, c, "blocked", "Blocked from a move to " + team, unhappy ? 2.5 : 1.0);
                        count(w, "blocked");
                    }
                    continue;
                }
                }
            }
            // a club's head coach or GM isn't taken for a lower job
            if (c.role == "Head coach" || c.role == "General manager") continue;
        }
        if (w.staffTried.count(team + "|" + role + "|" + c.id)) continue;
        v.push_back(&c);
    }
    std::vector<std::pair<double, Staff*>> scored;
    for (Staff* c : v) scored.push_back({club_read(w, team, *c, role), c});
    std::stable_sort(scored.begin(), scored.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    v.clear();
    for (const auto& x : scored) v.push_back(x.second);
    return v;
}

bool accepts(World& w, const std::string& team, const Staff& c, const std::string& role)
{
    const Json& A = CR(w).at("carousel").at("accept");
    double p = c.teamId.empty() ? jv(A, "unemployed", 0.9) : is_promotion(w, c.role, role) ? jv(A, "promotion", 0.8) : jv(A, "lateral", 0.25);
    const auto& recs = w.season.standings.teams;
    for (const auto& t : recs)
        if (t.teamId == team && t.pct() >= 0.6) p += jv(A, "winningBonus", 0.1);
    // #16 R9: passed over twice running, he's likelier to go; an AI club may counter for its man
    if (!c.teamId.empty() && !is_promotion(w, c.role, role)) {
        const Json& Am = w.dir.cached("owner/career.json").at("ambition");
        if (c.passedOverRuns >= 2) p *= Am.value("passedOverTwice", 1.5);
        if (c.teamId != w.userTeam) {
            const std::string gm = gm_of(w, c.teamId);
            const double spend = w.gmPhilosophy.count(gm) && w.gmPhilosophy.at(gm).scale.count("spending") ? w.gmPhilosophy.at(gm).scale.at("spending") / 10.0 : 1.0;
            Rng rc(w.seed ^ Rng::hash("staff-counter/" + c.id + "/" + team + "/" + std::to_string(w.today)), 79);
            if (rc.chance(std::clamp(Am.value("aiCounter", 0.3) * spend, 0.0, 0.9))) p *= 0.5;
        }
    }
    Rng r(w.seed ^ Rng::hash("staff-accept/" + team + "/" + role + "/" + c.id + "/" + std::to_string(w.today)), 73);
    p += facility_value(w, team, "staffInterest"); // #78: staff offices
    return r.chance(std::clamp(p, 0.0, 1.0));
}

// After a head coach or GM changes: schemes, traits, tendencies, philosophy (as fire_gm did).
void after_change(World& w, const std::string& team, const std::string& role)
{
    if (role == "General manager") {
        const std::string gm = gm_of(w, team);
        if (!gm.empty() && !w.gmPhilosophy.count(gm)) {
            Rng pr(w.seed ^ Rng::hash("pool-philosophy/" + gm), 61);
            if (const Staff* s = find_staff(w, gm)) w.gmPhilosophy[gm] = roll_philosophy(w, *s, team, pr);
        }
        sync_team_philosophy(w, team);
    }
    if (role == "Head coach") pick_schemes_for_head_coach(w, team);
    assign_coach_traits(w);
    seed_coach_tendencies(w);
    staff_career_seed(w);
    duties_ai_layout(w, team);
}

// Moves him into the seat now. The seat's holder joins the pool (paid out if he still has years); his own old seat is
// refilled at once, so no seat is ever empty.
void join_now(World& w, Staff& c, const std::string& team, const std::string& role, long long salary, int years, const std::string& why, bool vacated = false)
{
    const std::string oldTeam = c.teamId, oldRole = c.role, cId = c.id;
    const int start = deal_start(w);
    // the seat's holder leaves (the first holder of the role marked leaving, else none: an added seat)
    Staff* out = nullptr;
    for (auto& s : w.st.staff)
        if (!vacated && s.teamId == team && s.role == role && s.leaving && &s != &c) { out = &s; break; } // a seat someone already left takes nobody else's
    if (!out && !vacated && role != "Quality control coach" && role != "College scout" && role != "Pro scout" && role != "Position coach")
        for (auto& s : w.st.staff)
            if (s.teamId == team && s.role == role && &s != &c) { out = &s; break; }
    std::string outId;
    if (out) {
        outId = out->id;
        if (out->contractEnd >= start && !out->retiring) w.staffOwed.push_back({team, out->id, out->salary, out->contractEnd});
        if (!out->career.empty() && out->career.back().to == 0) out->career.back().to = season_now(w);
        out->teamId.clear();
        out->leaving = false;
        out->fired = false;
        out->salary = 0;
        out->contractEnd = 0;
        out->unhiredSeasons = 0;
        w.log_tx(team, "staff_left", outId, role);
    }
    // staff-hire picks (Rob 2026-11-24): three continuous seasons on a club, leaving to be a head coach or GM elsewhere
    if (!oldTeam.empty() && oldTeam != team && (role == "Head coach" || role == "General manager") && c.teamSince > 0 && season_now(w) - c.teamSince + 1 >= 3) {
        award_staff_hire_picks(w, oldTeam, c.name() + " left to be " + team + "'s " + role);
        count(w, "staffHirePicks");
        seat_hire_pick(w, oldTeam); // #16: the resume's Hires line
    }
    if (!c.career.empty() && c.career.back().to == 0) c.career.back().to = season_now(w);
    // offsets on: his new pay reduces what his old club still owes him
    if (CR(w).at("market").value("offsets", true))
        for (auto& o : w.staffOwed)
            if (o.staffId == c.id) o.perYear = std::max(0LL, o.perYear - salary);
    c.teamId = team;
    c.role = role;
    c.salary = salary;
    c.contractEnd = start + years - 1;
    c.leaving = false;
    c.pendingTeam.clear();
    c.pendingRole.clear();
    c.unhiredSeasons = 0;
    if (oldTeam != team) c.teamSince = start;
    CareerJob j;
    j.team = team;
    j.role = role;
    j.from = start;
    c.career.push_back(j);
    refresh_staff(w.sd, c);
    w.log_tx(team, "staff_hired", c.id, role + " (" + why + ")");
    // career (S2): promoted from within; an ambitious man who was ready for it and passed over
    if (oldTeam == team && is_promotion(w, oldRole, role)) staff_morale_event(w, c, "promoted", "Promoted to " + role);
    staff_promise_passed_over(w, team, role, c.id);
    for (auto& o : w.st.staff)
        if (&o != &c && o.teamId == team && !o.leaving && is_promotion(w, o.role, role) && ready_for(w, o, role) && (oldTeam != team || o.role == oldRole))
            staff_morale_event(w, o, "passedOver", "Passed over for " + role);
    if (role == "Head coach") count(w, "hcChanges");
    if (role == "Offensive coordinator" || role == "Defensive coordinator" || role == "Special teams coordinator") count(w, "coordChanges");
    if (role == "Head coach") {
        int pro = c.seasonsPlayed > 0 ? 1 : 0;
        count(w, "hcHires");
        count(w, "hcHiresPlayers", pro);
        if (!held(c, "Head coach") || std::count_if(c.career.begin(), c.career.end(), [](const CareerJob& x) { return x.role == "Head coach"; }) == 1) {
            count(w, "hcFirstTime");
            count(w, "hcFirstTimeAge", c.age);
        }
        // a new head coach brings his own coordinators
        const Json& K = CR(w).at("carousel");
        Rng r = rng_for(w, "sweep/" + team);
        for (auto& s : w.st.staff)
            if (s.teamId == team && (s.role == "Offensive coordinator" || s.role == "Defensive coordinator" || s.role == "Special teams coordinator") && !s.leaving)
                if (tie_score(w, c.id, s.id) < 20 && r.chance(jv(K, "newHcSweep", 0.6))) s.leaving = true;
    }
    const std::string name = c.name();
    // he takes the leaving man's place in the list; whoever then sits in his old place hands it to his replacement
    if (!outId.empty()) swap_places(w, cId, outId);
    const std::string oldSlot = outId.empty() ? cId : outId;
    after_change(w, team, role);
    // #16: a GM seat's new holder (a term, the owner's fresh start, trees), or an interim; a head coach on the
    // resume's Hires line; R9: the coaches this club interviewed and didn't hire were passed over
    if (role == "General manager") seat_gm_joined(w, team, cId, outId, oldRole, why == "interim");
    if (role == "Head coach") seat_hc_hired(w, team, cId);
    staff_hired_after_interviews(w, team, role, cId);
    std::string repl;
    // a GM who left an AI club for another seat: an interim from the pool, and that club's search (#16 AI section)
    const bool gmVacancy = oldRole == "General manager" && !oldTeam.empty() && oldTeam != team && oldTeam != w.userTeam;
    if (!oldTeam.empty() && oldTeam != team) repl = fill_seat_now(w, oldTeam, oldRole, gmVacancy ? "interim" : name + " left for " + team, true);
    else if (oldTeam == team && oldRole != role) repl = fill_seat_now(w, team, oldRole, name + " was promoted", true);
    if (!repl.empty()) {
        swap_places(w, repl, oldSlot);
        duties_ai_layout(w, oldTeam);
        duties_ai_layout(w, team);
    }
}

int open_seats(const World& w, const std::string& role)
{
    int n = 0;
    for (const auto& s : w.st.staff)
        if (!s.teamId.empty() && s.role == role && s.leaving) ++n;
    return n;
}

} // namespace

bool regular_season_over(const World& w)
{
    if (w.year.weekGames.empty()) return true;
    return w.today > w.year.weekGames.back() || w.today < w.year.weekGames.front();
}

bool team_season_over(const World& w, const std::string& team)
{
    if (!regular_season_over(w)) return false;
    if (w.today < w.year.weekGames.front() || w.season.complete) return true;
    for (const auto& t : w.season.standings.teams)
        if (t.teamId == team) return t.seed == 0;
    return true;
}

double fit_in(const World& w, const Staff& s, const std::string& role)
{
    if (w.sd.roles.count(role)) return role_fit(w.sd, s, role);
    const auto it = s.roleFit.find(s.role);
    return it == s.roleFit.end() ? 10.0 : it->second;
}

bool ready_for(const World& w, const Staff& s, const std::string& role)
{
    const Json& R = CR(w).at("ready");
    if (!R.contains(role)) return w.sd.roles.count(role) > 0 || s.role == role;
    const Json& r = R.at(role);
    const bool before = held(s, role);
    if (s.age > r.value("ageCap", 70) && !before) return false;
    if (fit_in(w, s, role) < r.value("fit", 10.0) - (before ? R.value("again", 1.5) : 0.0)) return false;
    return before || years_in(w, s, r.at("from")) >= r.value("years", 0);
}

bool is_promotion(const World& w, const std::string& fromRole, const std::string& toRole)
{
    std::string a, b;
    const int x = rung(w, fromRole, &a), y = rung(w, toRole, &b);
    return x >= 0 && y >= 0 && a == b && y > x;
}

double staff_owed_m(const World& w, const std::string& team)
{
    double m = 0;
    for (const auto& o : w.staffOwed)
        if (o.team == team && o.lastSeason >= season_now(w)) m += static_cast<double>(o.perYear) / 1e6;
    return m;
}

std::string hire_staff(World& w, const std::string& team, const std::string& staffId, const std::string& role, long long salary, int years)
{
    Staff* c = find_staff(w, staffId);
    if (!c) return "unknown staff " + staffId;
    if (!w.teams.count(team)) return "unknown team " + team;
    if (years < 1) return "a deal needs at least a year";
    if (!c->teamId.empty() && c->teamId != team) {
        if (!regular_season_over(w)) return "no contact with another club's staff in the regular season";
        if (!team_season_over(w, c->teamId)) { // agreed now, joins when his club is done
            c->pendingTeam = team;
            c->pendingRole = role;
            c->pendingSalary = salary;
            c->pendingYears = years;
            w.log_tx(team, "staff_agreed", c->id, role + ": joins when " + c->teamId + "'s season is over");
            return "";
        }
    }
    join_now(w, *c, team, role, salary, years, "hired");
    return "";
}

std::string fire_staff(World& w, const std::string& team, const std::string& staffId, const std::string& why)
{
    Staff* s = find_staff(w, staffId);
    if (!s || s->teamId != team) return "not on this staff";
    s->leaving = true;
    s->fired = true;
    // #16 section 4: you told the owner you'd keep him: firing him in your first season costs standing
    if (!w.userTeam.empty() && team == w.userTeam && s->role == "Head coach" && w.you.active && w.you.conditions.count("keep_him") && season_now(w) <= w.you.seatSince)
        owner_culture(w, team, w.dir.cached("owner/career.json").at("conditions").value("keepHimCost", -6.0), "Fired the head coach you promised to keep");
    staff_coach_fired(w, team, *s); // S3: players who liked him hold it against you
    w.log_tx(team, "staff_fired", s->id, s->role + ": " + why);
    count(w, "fired");
    return "";
}

std::string fill_seat_now(World& w, const std::string& team, const std::string& role, const std::string& why, bool vacated)
{
    if (team.empty() || !w.teams.count(team)) return "";
    // a non-seat (an extra position coach or scout who left) needn't be refilled when the club still has one
    for (auto* c : candidates(w, team, role, true, true)) {
        const long long ask = ask_of(w, *c, role);
        if (static_cast<double>(ask) / 1e6 > budget_room_m(w, team, nullptr) + 5.0 && !c->teamId.empty()) continue;
        if (!c->teamId.empty() && !accepts(w, team, *c, role)) { w.staffTried.insert(team + "|" + role + "|" + c->id); continue; }
        const auto [lo, hi] = contract_years(w, role);
        Rng r = rng_for(w, "years/" + c->id);
        const std::string id = c->id;
        join_now(w, *c, team, role, ask, r.range(lo, hi), why, vacated);
        budget_cover_staff(w, team, role); // #49: a seat that must be filled is filled; the owner covers a short Staff area
        return id;
    }
    // nobody can join today: a generated man from the pool (the soak watches how often)
    Rng r = rng_for(w, "topup/" + team + "/" + role);
    Staff& n = generate_pool_person(w, role, -0.5, 32, 58, r, "topUp");
    count(w, "topUps");
    const auto [lo, hi] = contract_years(w, role);
    const std::string id = n.id;
    Staff* np = find_staff(w, id);
    join_now(w, *np, team, role, ask_of(w, *np, role), r.range(lo, hi), why, vacated);
    budget_cover_staff(w, team, role);
    return id;
}

void staff_black_monday(World& w)
{
    const Json& K = CR(w).at("carousel");
    const int season = season_now(w);
    w.staffTried.clear();
    // records: this season's and last's win share; units' ranks by points for and against
    std::map<std::string, double> pct, last, pf, pa;
    for (const auto& t : w.season.standings.teams) { pct[t.teamId] = t.pct(); pf[t.teamId] = t.pf; pa[t.teamId] = t.pa; }
    if (!w.history.empty())
        for (const auto& t : w.history.back().standings.teams) last[t.teamId] = t.pct();
    auto rank_of = [&](const std::map<std::string, double>& m, const std::string& team, bool high) {
        int r = 1;
        for (const auto& [id, v] : m)
            if (id != team && (high ? v > m.at(team) : v < m.at(team))) ++r;
        return r;
    };
    for (const std::string& team : team_ids(w)) {
        if (team == w.userTeam) continue; // you decide your own firings
        Rng r = rng_for(w, "black-monday/" + team);
        if (Staff* hc = holder(w, team, "Head coach"); hc && !hc->leaving && season - hc->teamSince + 1 >= K.at("hcFire").value("minSeasons", 2)) {
            const Json& F = K.at("hcFire");
            const double tw = F.value("thisWeight", 0.65);
            const double res = tw * pct[team] + (1.0 - tw) * (last.count(team) ? last[team] : pct[team]);
            const double p = std::clamp((F.value("cut", 0.42) - res) * F.value("slope", 2.5), 0.0, F.value("max", 0.85));
            if (r.chance(p)) fire_staff(w, team, hc->id, "the results");
        }
        for (const char* role : {"Offensive coordinator", "Defensive coordinator"}) {
            Staff* co = holder(w, team, role);
            if (!co || co->leaving || !pf.count(team)) continue;
            const bool off = std::string(role) == "Offensive coordinator";
            const int rank = off ? rank_of(pf, team, true) : rank_of(pa, team, false);
            const Json& F = K.at("coordFire");
            if (rank > static_cast<int>(w.L.teams.size()) - F.value("bottom", 6) && season - co->teamSince + 1 >= F.value("minSeasons", 2) && r.chance(F.value("chance", 0.35)))
                fire_staff(w, team, co->id, std::string("the unit ranked ") + std::to_string(rank));
        }
    }
    // expiring deals: the club re-signs a man it wants (at his value), the rest leave when replaced
    std::map<std::string, std::vector<double>> fits;
    for (const auto& s : w.st.staff)
        if (!s.teamId.empty()) fits[s.role].push_back(fit_in(w, s, s.role));
    for (auto& [role, v] : fits) std::sort(v.begin(), v.end());
    const Json& E = K.at("expiring");
    for (auto& s : w.st.staff) {
        if (s.teamId.empty() || s.leaving || s.contractEnd > season) continue;
        if (s.role == "General manager" && s.teamId != w.userTeam) continue; // #16: the owner's review decides the seat's deal
        Rng r = rng_for(w, "expiring/" + s.id);
        const auto& v = fits[s.role];
        const double median = v.empty() ? 10.0 : v[v.size() / 2];
        const bool want = business_role(w, s.role) || (fit_in(w, s, s.role) >= median - E.value("fitMargin", 0.5) && s.age < E.value("maxAge", 64) && r.chance(E.value("keep", 0.8)));
        if (want) {
            const auto [lo, hi] = contract_years(w, s.role);
            s.contractEnd = season + r.range(lo, hi);
            s.salary = std::max(s.salary, market_value(w, s, s.role));
            w.log_tx(s.teamId, "staff_extended", s.id, s.role);
            staff_morale_event(w, s, "extension", "Given an extension");
        } else {
            s.leaving = true;
            s.contractEnd = season; // he's paid to the end of his deal; nothing owed after
            w.log_tx(s.teamId, "staff_expiring", s.id, s.role + ": not re-signed");
            count(w, "expiredLeft");
        }
    }
    // inflow: the streams into the pool
    {
        Rng r = rng_for(w, "inflow");
        for (const char* stream : {"college", "young", "other"}) {
            const Json& I = CR(w).at("inflow").at(stream);
            const int n = r.range(I.at("n")[0].get<int>(), I.at("n")[1].get<int>());
            std::vector<std::string> roles;
            std::vector<double> wts;
            for (auto it = I.at("roles").begin(); it != I.at("roles").end(); ++it) { roles.push_back(it.key()); wts.push_back(it.value().get<double>()); }
            for (int k = 0; k < n; ++k) {
                const std::string role = roles[static_cast<std::size_t>(r.weighted(wts))];
                generate_pool_person(w, role, I.value("quality", 0.0) + r.gauss(0.0, I.value("qualitySd", 1.0)), I.at("age")[0].get<int>(), I.at("age")[1].get<int>(), r, stream);
            }
        }
    }
    staff_requests_window(w, "black_monday"); // outgrown pay; the Checked out ask to go
    // the pool floor: at least `floor` eligible candidates per opening (head coach 3), topped up with generated people
    {
        std::map<std::string, int> openings;
        for (const auto& s : w.st.staff)
            if (!s.teamId.empty() && s.leaving) openings[s.role]++;
        Rng r = rng_for(w, "floor");
        const Json& F = CR(w).at("inflow").at("floor");
        for (const auto& [role, n] : openings) {
            int have = 0;
            for (const auto& c : w.st.staff)
                if (c.teamId.empty() && !c.retiring && ready_for(w, c, role)) ++have;
            const int need = n * (F.contains(role) ? F.at(role).get<int>() : F.value("default", 2));
            // demand: openings against candidates (pool and ready men elsewhere)
            w.staffDemand[role] = std::clamp(0.85 + 0.35 * (need - have) / std::max(1.0, static_cast<double>(need)), CR(w).at("market").at("demandRange")[0].get<double>(),
                                             CR(w).at("market").at("demandRange")[1].get<double>());
            for (int k = have; k < need; ++k) {
                generate_pool_person(w, role, r.gauss(0.0, 1.0), 34, 60, r, "topUp");
                count(w, "topUps");
            }
            count(w, "openings:" + role, n);
            count(w, "poolPerOpening:" + role, static_cast<double>(std::max(have, need)) / n);
        }
    }
}

void staff_carousel_daily(World& w)
{
    // agreed men whose club is now done join
    for (std::size_t i = 0; i < w.st.staff.size(); ++i) {
        Staff& c = w.st.staff[i];
        if (c.pendingTeam.empty() || (!c.teamId.empty() && !team_season_over(w, c.teamId))) continue;
        const std::string team = c.pendingTeam, role = c.pendingRole;
        const long long sal = c.pendingSalary;
        const int yrs = c.pendingYears;
        join_now(w, w.st.staff[i], team, role, sal, yrs, "agreed earlier");
    }
    if (!regular_season_over(w)) return;
    // the deadline is this league year's camp: after the regular season (January) that's next summer's, not the last
    const int camp = w.year.day_of("camp");
    const bool beforeSeason = w.today < w.year.weekGames.front();
    const bool campPassed = beforeSeason && w.today >= camp;
    const bool campNear = beforeSeason && w.today >= camp - 7;
    const Json& K = CR(w).at("carousel");
    for (const std::string& team : team_ids(w)) {
        // the club's open seats, the head coach first, then the GM, the coordinators and the rest
        std::vector<std::pair<int, std::string>> open;
        for (const auto& s : w.st.staff)
            if (s.teamId == team && s.leaving) {
                if (s.role == "General manager" && team != w.userTeam) continue; // #16: the owner's search
                if (keep_him_open(w, team, s.role)) continue;                   // #16 R9: your coach is deciding
                const int pri = s.role == "Head coach" ? 0 : s.role == "General manager" ? 1 : rung(w, s.role) >= 3 ? 2 : 3;
                open.push_back({pri, s.role});
            }
        if (open.empty()) continue;
        if (staff_hold(w, team, "hiring")) continue; // M3/M4 / the staff pop-up: your seats are yours (camp opening holds Continue until they're filled)
        std::stable_sort(open.begin(), open.end());
        int offers = 0;
        for (const auto& [pri, role] : open) {
            if (offers >= K.value("offersPerDay", 2)) break;
            // still open? (an earlier hire today may have filled it)
            bool still = false;
            for (const auto& s : w.st.staff) still = still || (s.teamId == team && s.role == role && s.leaving);
            if (!still) continue;
            // wait for a new head coach before the coordinators (he brings his own)
            if (pri >= 2 && std::any_of(open.begin(), open.end(), [](const auto& o) { return o.first == 0; })) {
                bool hcOpen = false;
                for (const auto& s : w.st.staff) hcOpen = hcOpen || (s.teamId == team && s.role == "Head coach" && s.leaving);
                if (hcOpen && !campNear) continue;
            }
            if (campPassed) { fill_seat_now(w, team, role, "camp"); ++offers; continue; }
            const auto list = candidates(w, team, role, false);
            if (list.empty()) { fill_seat_now(w, team, role, "nobody else"); ++offers; continue; }
            // #16 R9: a promotion seat interviews its top three (a leak, a hot candidate; the rest passed over)
            if (role == "Head coach" || role == "Offensive coordinator" || role == "Defensive coordinator" || role == "Special teams coordinator") {
                std::vector<std::string> top;
                for (std::size_t k = 0; k < list.size() && k < 3; ++k) top.push_back(list[k]->id);
                staff_interviewed(w, team, role, top);
            }
            Staff* c = list.front();
            ++offers;
            const long long ask = ask_of(w, *c, role);
            Staff* out = nullptr;
            for (auto& s : w.st.staff)
                if (s.teamId == team && s.role == role && s.leaving) { out = &s; break; }
            if (static_cast<double>(ask) / 1e6 > budget_room_m(w, team, out)) { w.staffTried.insert(team + "|" + role + "|" + c->id); continue; }
            if (!c->teamId.empty() && !is_promotion(w, c->role, role)) staff_raise_trigger(w, *c, "Rival interest"); // S6: a rival asked for him
            if (!accepts(w, team, *c, role)) { w.staffTried.insert(team + "|" + role + "|" + c->id); continue; }
            const auto [lo, hi] = contract_years(w, role);
            Rng r = rng_for(w, "years/" + c->id);
            const int yrs = r.range(lo, hi);
            if (keep_him_first(w, *c, team, role, ask, yrs)) continue; // #16 R9: a Good tie: he comes to you first
            hire_staff(w, team, c->id, role, ask, yrs);
        }
    }
}

void staff_season_end(World& w)
{
    // reputation moves a third of the way toward his record: head coaches and GMs by results, coordinators by their
    // unit's rank; the rest hold (their records come with later steps)
    const double pace = CR(w).at("reputation").value("pace", 0.33);
    std::map<std::string, double> pct, pf, pa;
    std::map<std::string, int> wins;
    for (const auto& t : w.season.standings.teams) { pct[t.teamId] = t.pct(); pf[t.teamId] = t.pf; pa[t.teamId] = t.pa; }
    for (const auto& rd : w.season.bracket.rounds)
        for (const auto& g : rd.games) wins[g.winner]++;
    const double n = static_cast<double>(std::max<std::size_t>(1, w.L.teams.size()));
    auto rank = [&](const std::map<std::string, double>& m, const std::string& team, bool high) {
        int r = 1;
        for (const auto& [id, v] : m)
            if (id != team && (high ? v > m.at(team) : v < m.at(team))) ++r;
        return r;
    };
    for (auto& s : w.st.staff) {
        if (s.teamId.empty() || !pct.count(s.teamId)) continue;
        double rec = -1;
        if (s.role == "General manager") continue; // #16: the seat's reputation reads his resume (seat_season_end)
        if (s.role == "Head coach") rec = std::clamp(10.0 + 20.0 * (pct[s.teamId] - 0.5) + 1.5 * wins[s.teamId], 1.0, 20.0);
        else if (s.role == "Offensive coordinator") rec = 20.0 - 19.0 * (rank(pf, s.teamId, true) - 1) / (n - 1);
        else if (s.role == "Defensive coordinator") rec = 20.0 - 19.0 * (rank(pa, s.teamId, false) - 1) / (n - 1);
        if (rec >= 0) s.reputation = std::clamp(std::round(10.0 * (s.reputation + pace * (rec - s.reputation))) / 10.0, 1.0, 20.0);
        // a breakout: a coordinator's unit in the top five (pride; he may ask for a raise)
        if ((s.role == "Offensive coordinator" && rank(pf, s.teamId, true) <= 5) || (s.role == "Defensive coordinator" && rank(pa, s.teamId, false) <= 5)) {
            staff_morale_event(w, s, "pride", "His unit ranked in the top five");
            staff_raise_trigger(w, s, "A breakout season");
        }
    }
    staff_promises_season(w);
}

void staff_new_league_year(World& w)
{
    for (auto& [id, tf] : w.teams) tf.clinicSpendM = 0;
    const Json& L = CR(w).at("life");
    const Json& G = L.at("growth");
    const int season = season_now(w);
    auto keys = [&](const char* k) {
        std::vector<int> v;
        for (const auto& x : L.at(k)) v.push_back(w.sd.rating(x.get<std::string>()));
        return v;
    };
    const auto know = keys("knowledgeKeys"), teach = keys("teachingKeys");
    const int org = w.sd.rating("organisation");
    std::vector<int> behind;
    for (const auto& x : L.at("behind").at("keys")) behind.push_back(w.sd.rating(x.get<std::string>()));
    std::vector<std::string> gone;
    for (auto& s : w.st.staff) {
        if (s.exact.size() != s.ratings.size()) s.exact.assign(s.ratings.begin(), s.ratings.end());
        Rng r(w.seed ^ Rng::hash("staff-year/" + std::to_string(season) + "/" + s.id), 79);
        s.age++;
        const double learn = s.mind_of("learning");
        const double lf = G.at("learning")[0].get<double>() + (G.at("learning")[1].get<double>() - G.at("learning")[0].get<double>()) * (learn - 1.0) / 19.0;
        const double taper = s.age <= G.value("fullTo", 35) ? 1.0 : s.age <= G.value("halfAt", 50) ? 1.0 - 0.5 * (s.age - G.value("fullTo", 35)) / (G.value("halfAt", 50) - G.value("fullTo", 35))
                           : s.age < G.value("noneAt", 62) ? 0.5 * (G.value("noneAt", 62) - s.age) / (G.value("noneAt", 62) - G.value("halfAt", 50)) : 0.0;
        // growth: his job's ratings toward his potential
        if (w.sd.roles.count(s.role)) {
            const StaffRole& role = w.sd.role(s.role);
            const double room = std::clamp((s.potential - fit_in(w, s, s.role)) / G.value("roomFull", 4.0), 0.0, 1.0);
            const double g = G.value("perYear", 0.35) * lf * taper * room;
            if (g > 0)
                for (const auto* list : {&role.primary, &role.secondary})
                    for (const auto& alts : *list)
                        for (int i : alts) s.exact[static_cast<std::size_t>(i)] = std::min(20.0, s.exact[static_cast<std::size_t>(i)] + g * (list == &role.primary ? 1.0 : 0.5));
        }
        // decline from 60: knowledge barely, teaching more, organisation slips
        const Json& D = L.at("decline");
        if (s.age >= D.value("from", 60)) {
            for (std::size_t i = 0; i < s.exact.size(); ++i) {
                const int k = static_cast<int>(i);
                const double d = std::find(know.begin(), know.end(), k) != know.end() ? D.value("knowledge", 0.05)
                               : std::find(teach.begin(), teach.end(), k) != teach.end() ? D.value("teaching", 0.15)
                               : k == org ? D.value("organisation", 0.2) : D.value("other", 0.1);
                s.exact[i] = std::max(1.0, s.exact[i] - d * (0.5 + r.unit()));
            }
        }
        // play-calling and game preparation fall behind unless learning keeps him current
        if (s.age >= L.at("behind").value("from", 50))
            for (int i : behind) s.exact[static_cast<std::size_t>(i)] = std::max(1.0, s.exact[static_cast<std::size_t>(i)] - L.at("behind").value("perYear", 0.2) * (20.0 - learn) / 19.0);
        staff_clinic_growth(w, s); // last year's clinics
        for (std::size_t i = 0; i < s.exact.size(); ++i) s.ratings[i] = std::clamp(static_cast<int>(std::lround(s.exact[i])), 1, 20);
        // sliders: coaching a group grows it; young coaches drift up toward the head coach's and his side's coordinator's
        if (!s.groups.empty() && !s.teamId.empty()) {
            const Json& SL = L.at("sliders");
            for (const auto& d : duties_of(w, s))
                if (d.rfind("group_", 0) == 0) {
                    auto& g = s.groups[d.substr(6)];
                    g = std::min(20.0, g + SL.value("coaching", 0.4) * lf * taper);
                }
            const Staff* hc = team_coach(w, s.teamId, "Head coach");
            if (hc && hc != &s && taper > 0)
                for (auto& [k, v] : s.groups) {
                    const auto it = hc->groups.find(k);
                    if (it != hc->groups.end() && it->second > v) v = std::min(20.0, v + SL.value("drift", 0.15) * (it->second - v) * taper * lf);
                }
        }
        refresh_staff(w.sd, s);
        if (s.teamId.empty()) s.unhiredSeasons++;
        // retirement
        const Json& R = L.at("retire");
        if (s.age >= R.value("from", 58) && !(s.role == "General manager" && !s.teamId.empty() && s.teamId != w.userTeam)) {
            double p = std::min(R.value("max", 0.6), R.value("base", 0.04) + R.value("perYear", 0.035) * (s.age - R.value("from", 58)));
            if (!s.teamId.empty() && coach_capacity(w, s) > 0 && coach_load(w, s) / coach_capacity(w, s) > 1.5) p *= R.value("burnout", 1.5);
            if (s.teamId.empty()) p *= R.value("poolMult", 1.5);
            if (r.chance(std::min(0.95, p))) {
                s.retiring = true;
                count(w, "retired");
            }
        }
        // the pool: after two seasons unhired, he may drop out (more with age); a few take college jobs
        const Json& P = L.at("pool");
        if (s.teamId.empty() && !s.retiring) {
            const double p = s.unhiredSeasons >= P.value("exitAfter", 2) ? P.value("exitChance", 0.4) + P.value("exitPerYearOver55", 0.04) * std::max(0, s.age - 55) : P.value("collegeJobs", 0.03);
            if (r.chance(std::min(0.95, p))) { s.retiring = true; count(w, "poolExits"); }
        }
    }
    // retirements and exits: a man on a club leaves his seat to a replacement now (every club's season is over)
    std::vector<std::pair<std::string, std::string>> seats;
    for (auto& s : w.st.staff)
        if (s.retiring && !s.teamId.empty()) {
            s.leaving = true;
            if (s.role == "General manager" && s.teamId != w.userTeam && seat_search_open(w, s.teamId)) continue; // #16: the search fills it
            if (staff_hold(w, s.teamId, "hiring")) continue; // yours: the seat is open for you to fill (Staff: Hiring)
            seats.push_back({s.teamId, s.role});
        }
    for (const auto& [team, role] : seats) fill_seat_now(w, team, role, "a retirement");
    for (const auto& s : w.st.staff)
        if (s.retiring && s.teamId.empty()) gone.push_back(s.id);
    if (!gone.empty()) {
        std::set<std::string> g(gone.begin(), gone.end());
        for (const auto& id : gone) {
            if (const Staff* st = find_staff(w, id)) archive_retired_staff(w, *st); // #71: his page lives on
            w.gmPhilosophy.erase(id);
            w.log_tx("", "staff_retired", id);
        }
        w.st.staff.erase(std::remove_if(w.st.staff.begin(), w.st.staff.end(), [&](const Staff& s) { return g.count(s.id) > 0; }), w.st.staff.end());
    }
    // owed money ends with each deal
    w.staffOwed.erase(std::remove_if(w.staffOwed.begin(), w.staffOwed.end(), [&](const World::StaffOwed& o) { return o.lastSeason < season || o.perYear <= 0; }), w.staffOwed.end());
}

void staff_seed_pool(World& w)
{
    const Json& P = CR(w).at("startPool");
    Rng r(w.seed ^ Rng::hash("start-pool"), 113);
    for (auto it = P.begin(); it != P.end(); ++it)
        for (int k = 0; k < it.value().get<int>(); ++k) {
            Staff s = generate_staff(w.sd, w.pd, w.gen, w.fog, it.key(), r.gauss(-1.0, 1.0), "", w.st.nextStaffId, r); // a little below the clubs' own
            refresh_staff(w.sd, s);
            w.st.staff.push_back(s);
            const std::string id = s.id;
            if (it.key() == "General manager") {
                Rng pr(w.seed ^ Rng::hash("pool-philosophy/" + id), 61);
                w.gmPhilosophy[id] = roll_philosophy(w, w.st.staff.back(), "", pr);
            }
        }
}

void staff_pool_jobs_ended(World& w)
{
    // the starting pool's current job (from the history seeding) ended last season at a club
    for (auto& s : w.st.staff)
        if (s.teamId.empty() && !s.career.empty() && s.career.back().to == 0 && s.seasonsPlayed >= 0) {
            CareerJob& j = s.career.back();
            j.to = season_now(w) > 0 ? season_now(w) - 1 : w.st.season - 1;
            if (j.from > j.to) j.from = j.to;
            if (j.team.empty() && !w.L.teams.empty()) {
                Rng r(w.seed ^ Rng::hash("pool-last-club/" + s.id), 127);
                j.team = w.L.teams[static_cast<std::size_t>(r.range(0, static_cast<int>(w.L.teams.size()) - 1))].id;
            }
            s.teamSince = 0;
        }
}

void staff_add_qc_coaches(World& w)
{
    const Json& Q = CR(w).at("qcCoaches");
    for (const auto& t : w.L.teams) {
        int have = 0;
        for (const auto& s : w.st.staff) have += s.teamId == t.id && s.role == "Quality control coach";
        if (have > 0) continue;
        Rng r(w.seed ^ Rng::hash("qc-coaches/" + t.id), 89);
        for (const char* side : {"offence", "defence"})
            for (int k = 0; k < Q.value("perSide", 1); ++k) {
                Staff s = generate_staff(w.sd, w.pd, w.gen, w.fog, "Quality control coach", Q.value("quality", -1.5) + r.gauss(0.0, 1.0), t.id, w.st.nextStaffId, r);
                s.side = side;
                refresh_staff(w.sd, s);
                w.st.staff.push_back(s);
            }
    }
}

bool retired_player_to_coach(World& w, const Player& p)
{
    const Json& R = CR(w).at("retiredPlayers");
    const PlayerFile& f = w.file(p.id);
    int seasons = f.priorSeasons;
    for (const auto& l : f.seasons) seasons += l.gamesActive > 0;
    double chance = R.value("base", 0.04);
    const int lead = p.personality[static_cast<std::size_t>(w.pd.trait("leadership"))]; // #184 73: a 1-20 trait
    if (lead >= R.at("leadership")[0].get<double>()) chance *= R.at("leadership")[1].get<double>();
    if (area_score(w.pd, p, Area::Mental) >= R.at("mental")[0].get<double>()) chance *= R.at("mental")[1].get<double>();
    if (seasons >= R.at("seasons")[0].get<int>()) chance *= R.at("seasons")[1].get<double>();
    if (p.personality[static_cast<std::size_t>(w.pd.trait("competitiveness"))] >= R.at("competitiveness")[0].get<int>()) chance *= R.at("competitiveness")[1].get<double>();
    if (p.personality[static_cast<std::size_t>(w.pd.trait("professionalism"))] <= R.at("professionalism")[0].get<int>()) chance *= R.at("professionalism")[1].get<double>();
    Rng r(w.seed ^ Rng::hash("player-to-coach/" + p.id), 83);
    if (!r.chance(chance) || find_staff(w, p.id)) return false;
    // his first job
    std::vector<std::string> roles;
    std::vector<double> wts;
    // #184 78: leadership and seasons weight the position coach's share (no gate)
    const Json PC = R.value("positionCoachWeight", Json::object());
    for (auto it = R.at("roles").begin(); it != R.at("roles").end(); ++it) {
        double x = it.value().get<double>();
        if (it.key() == "Position coach")
            x *= std::clamp(1.0 + PC.value("perLeadership", 0.15) * (lead - 10.5), 0.2, 3.0) * std::clamp(1.0 + PC.value("perSeason", 0.1) * (seasons - 8), 0.2, 3.0);
        roles.push_back(it.key());
        wts.push_back(x);
    }
    const std::string role = roles[static_cast<std::size_t>(r.weighted(wts))];
    int dummy = 0;
    Staff s = generate_staff(w.sd, w.pd, w.gen, w.fog, role, -1.0, "", dummy, r);
    // M0: the same person - id, name, age, origin, personality, mind, schemes, tendencies (the four asleep wake up)
    s.id = p.id;
    s.first = p.first;
    s.last = p.last;
    s.age = p.age;
    s.personality = p.personality;
    s.body = p.body; // #184 3, 10, 16, 19: a former player keeps his playing body
    for (const char* k : {"learning", "adaptability", "consistency", "clutch"}) // #184 107: players carry no concentration; a coach keeps his rolled one
        if (w.pd.hidden_index(k) >= 0) s.mind[k] = p.trait_h(w.pd, k);
    s.schemes = p.schemes;
    s.tendencies = p.tendencies;
    for (auto& cp : s.preferences) // the preferences both lists share stay his
        for (const auto& pp : p.preferences)
            if (pp.key == cp.key) cp = pp;
    const bool off = p.group == "QB" || p.group == "RB" || p.group == "FB" || p.group == "WR" || p.group == "TE" || p.group == "OL";
    s.side = off ? "offence" : "defence";
    // a fresh start in coaching: teaching 5-10, his side's knowledge 7-11, influence up for a fine career
    for (const auto& k : CR(w).at("life").at("teachingKeys")) s.ratings[static_cast<std::size_t>(w.sd.rating(k.get<std::string>()))] = r.range(R.at("teaching")[0].get<int>(), R.at("teaching")[1].get<int>());
    s.ratings[static_cast<std::size_t>(w.sd.rating(s.side))] = r.range(R.at("knowledge")[0].get<int>(), R.at("knowledge")[1].get<int>());
    if (f.peakOverall >= 80) {
        auto& inf = s.ratings[static_cast<std::size_t>(w.sd.rating("influence"))];
        inf = std::min(20, inf + R.value("influenceForSuccess", 2));
    }
    s.exact.assign(s.ratings.begin(), s.ratings.end());
    // his groups: every group he played 14-18 by seasons played (#95 T8), nearby groups 8-12
    s.seasonsPlayed = seasons;
    const std::string mine = slider_group(p.group);
    if (!mine.empty()) s.playedGroups.push_back(mine);
    refresh_staff(w.sd, s);
    w.st.staff.push_back(s);
    Staff& n = w.st.staff.back();
    staff_career_seed(w); // sliders (rolled), then his played groups set below
    const Json& PL = CR(w).at("groupSliders").at("played");
    const Json& side = CR(w).at("groupSliders").at(off ? "offence" : "defence");
    for (const auto& g : side) {
        const std::string k = g.get<std::string>();
        if (k == mine) n.groups[k] = std::min(20.0, PL.value("low", 14.0) + (PL.value("high", 18.0) - PL.value("low", 14.0)) * std::min(1.0, (seasons - 1.0) / (PL.value("fullAt", 12.0) - 1.0)));
        else n.groups[k] = r.range(PL.at("nearby")[0].get<int>(), PL.at("nearby")[1].get<int>());
    }
    // his career: the playing years, club by club (#68), then nothing yet in coaching
    n.career.clear();
    for (const auto& l : f.seasons) {
        if (l.gamesActive <= 0) continue;
        if (!n.career.empty() && n.career.back().team == l.teamId && n.career.back().to == l.season - 1) n.career.back().to = l.season;
        else n.career.push_back({l.season, l.season, l.teamId, "Player (" + p.group + ")", "", ""});
    }
    if (n.career.empty()) n.career.push_back({season_now(w) - std::max(1, seasons), season_now(w) - 1, p.teamId, "Player (" + p.group + ")", "", ""});
    n.teamSince = 0;
    n.reputation = std::clamp(std::round(10.0 * (perceived_fit(w, n, role) + std::clamp((f.peakOverall - 70) / 10.0, -1.0, 3.0))) / 10.0, 1.0, 20.0);
    count(w, "inflow:retiredPlayers");
    w.log_tx("", "player_to_coach", n.id, role);
    return true;
}

} // namespace fmgmt
