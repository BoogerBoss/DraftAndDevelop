// #13 staff loop (group 8 M2), sections 2-3 read through S5-S7, S10: raise and release requests (the shared cards:
// Pay / Negotiate / Promise / Talk / Decline; Release / Keep / Talk), coach promises judged as #7 (kept or broken:
// morale and his tie with you), and coaching clinics. Odds, not caps (S7). AI clubs answer with their GM's philosophy
// (S10); your club's requests wait for you until the deadline, then your staff decide. Data: career.json "requests",
// "clinics".
#include "footballmgmt/budget.h"
#include "footballmgmt/staff_career.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/duties.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/relations.h"

namespace fmgmt {

namespace {

const Json& RQ(const World& w) { return w.dir.cached("staff/career.json").at("requests"); }
const Json& CL(const World& w) { return w.dir.cached("staff/career.json").at("clinics"); }

int trait_of(const World& w, const Staff& s, const char* key)
{
    const int i = w.pd.trait(key);
    return i >= 0 && static_cast<std::size_t>(i) < s.personality.size() ? s.personality[static_cast<std::size_t>(i)] : 10;
}

int philo(const World& w, const std::string& team, const char* k)
{
    const std::string gm = gm_of(w, team);
    const auto it = w.gmPhilosophy.find(gm);
    return it == w.gmPhilosophy.end() ? 10 : it->second.get(k);
}

bool key_man(const std::string& role) { return role == "Head coach" || role == "Offensive coordinator" || role == "Defensive coordinator"; }

void count(World& w, const std::string& k, double n = 1) { w.staffSoak[w.year.season][k] += n; }

bool offseason(const World& w) { return regular_season_over(w); }

World::StaffRequest* request_of(World& w, int id)
{
    for (auto& r : w.staffRequests)
        if (r.id == id) return &r;
    return nullptr;
}

// The AI's answer (or your staff's when you let the deadline pass).
std::string ai_answer(World& w, const World::StaffRequest& q)
{
    const Staff* s = find_staff(w, q.staffId);
    if (!s) return "decline";
    Rng r(w.seed ^ Rng::hash("staff-request-answer/" + std::to_string(q.id)), 97);
    const Json& A = RQ(w).at("ai");
    if (q.kind == "raise") {
        // thrifty and ruthless GMs refuse more; a win-now GM keeps a contender's coordinators; key men more often
        double p = A.value("payBase", 0.5) + A.value("spender", 0.02) * (philo(w, q.team, "fa_spender") - 10) - A.value("ruthless", 0.02) * (philo(w, q.team, "ruthless") - 10);
        if (key_man(s->role)) p += A.value("keyMan", 0.15);
        if (philo(w, q.team, "win_now") >= 14 && s->role.find("coordinator") != std::string::npos) p += A.value("winNowCoordinator", 0.15);
        return r.chance(std::clamp(p, 0.05, 0.95)) ? "pay" : r.chance(0.3) ? "negotiate" : "decline";
    }
    // release: let a man go unless he's key and the club can't do better
    return key_man(s->role) && r.chance(A.value("keepKeyMan", 0.5)) ? "keep" : "release";
}

void open_request(World& w, Staff& s, const std::string& kind, const std::string& trigger)
{
    for (const auto& q : w.staffRequests)
        if (q.staffId == s.id && q.answer.empty()) return; // one open at a time
    World::StaffRequest q;
    q.id = ++w.nextStaffRequestId;
    q.team = s.teamId;
    q.staffId = s.id;
    q.kind = kind;
    q.trigger = trigger;
    q.day = w.today;
    q.deadline = w.today + (offseason(w) ? RQ(w).value("offseasonDays", 14) : RQ(w).value("inSeasonDays", 7));
    q.ask = kind == "raise" ? std::max(s.salary, market_value(w, s, s.role)) : 0;
    w.staffRequests.push_back(q);
    s.lastRequestDay = w.today;
    count(w, kind == "raise" ? "raiseRequests" : "releaseRequests");
    w.log_tx(s.teamId, kind == "raise" ? "staff_raise_request" : "staff_release_request", s.id, trigger);
    if (s.teamId != w.userTeam) answer_staff_request(w, q.id, ai_answer(w, q));
}

// Odds, not caps (S7): after a request his odds of asking again drop sharply and recover over `recover` days.
double ask_odds(const World& w, const Staff& s, double base)
{
    if (s.lastRequestDay < 0) return base;
    const double t = std::clamp(static_cast<double>(w.today - s.lastRequestDay) / RQ(w).value("recover", 182), 0.0, 1.0);
    return base * t;
}

} // namespace

void staff_raise_trigger(World& w, Staff& s, const std::string& trigger)
{
    if (s.teamId.empty() || s.leaving || business_role(w, s.role)) return;
    Rng r(w.seed ^ Rng::hash("raise-trigger/" + s.id + "/" + std::to_string(w.today) + "/" + trigger), 101);
    double base = RQ(w).value("askChance", 0.6) * std::clamp((trait_of(w, s, "financial_ambition") + trait_of(w, s, "ego")) / 21.0, 0.4, 1.4);
    if (r.chance(ask_odds(w, s, base))) open_request(w, s, "raise", trigger);
}

std::string answer_staff_request(World& w, int id, const std::string& answer, const std::string& promise)
{
    World::StaffRequest* q = request_of(w, id);
    if (!q) return "no such request";
    if (!q->answer.empty()) return "already answered";
    Staff* s = find_staff(w, q->staffId);
    if (!s || s->teamId != q->team) { q->answer = "void"; return ""; }
    const std::string kind = q->kind;
    Rng r(w.seed ^ Rng::hash("staff-request/" + std::to_string(id) + "/" + answer), 103);
    if (kind == "raise") {
        if (answer == "pay") {
            s->salary = q->ask;
            staff_morale_event(w, *s, "raiseGiven", "Given his raise");
        } else if (answer == "negotiate") {
            // talks with his agent: he takes half the gap with these odds, else it ends as a refusal
            if (r.chance(RQ(w).value("negotiateAccept", 0.6))) {
                s->salary = s->salary + (q->ask - s->salary) / 2;
                staff_morale_event(w, *s, "raiseGiven", "Met him halfway on a raise", 0.6);
            } else staff_morale_event(w, *s, "raiseRefused", "Raise talks went nowhere", 0.7);
        } else if (answer == "promise") {
            const std::string err = make_coach_promise(w, q->team, s->id, promise.empty() ? "first_in_line" : promise);
            if (!err.empty()) return err;
        } else if (answer == "talk") {
            // #88's one-on-one, for staff: lands by his tie with you and the head coach's (or your) standing with him
            const double tie = tie_score(w, s->id, decision_maker(w, q->team));
            const double land = std::clamp(RQ(w).value("talkBase", 0.35) + tie / 200.0, 0.05, 0.9);
            if (r.chance(land)) staff_morale_event(w, *s, "promiseKept", "A good talk about his future", 0.5);
            else staff_morale_event(w, *s, "raiseRefused", "Talked out of a raise", 0.6);
        } else if (answer == "decline") {
            staff_morale_event(w, *s, "raiseRefused", "Raise refused");
        } else return "answer: pay | negotiate | promise | talk | decline";
    } else if (kind == "release") {
        if (answer == "release") {
            s->leaving = true;
            s->contractEnd = w.year.season; // no payout: he asked to go
            count(w, "releasedByMood");
        } else if (answer == "keep") {
            staff_morale_event(w, *s, "keptAgainstWill", "Kept against his will");
        } else if (answer == "talk") {
            const double tie = tie_score(w, s->id, decision_maker(w, q->team));
            if (r.chance(std::clamp(RQ(w).value("talkBase", 0.35) + tie / 200.0, 0.05, 0.9))) staff_morale_event(w, *s, "promiseKept", "Talked him into staying", 1.0);
            else { staff_morale_event(w, *s, "keptAgainstWill", "Kept against his will"); }
        } else return "answer: release | keep | talk";
    }
    q->answer = answer;
    w.log_tx(q->team, "staff_request_answer", s->id, kind + ": " + answer);
    return "";
}

std::string make_coach_promise(World& w, const std::string& team, const std::string& staffId, const std::string& kind)
{
    Staff* s = find_staff(w, staffId);
    if (!s || s->teamId != team) return "not on this staff";
    if (kind != "play_calling" && kind != "first_in_line" && kind != "hiring_control" && kind != "facility") return "promise: play_calling | first_in_line | hiring_control | facility";
    Staff::CoachPromise p;
    p.kind = kind;
    p.made = w.today;
    p.dueSeason = w.year.season + 1;
    if (kind == "facility") {
        int best = 99;
        for (const auto& [type, f] : w.teams.at(team).facilities) // #78: the training parts are a coach's
            if (f.level < best && w.facilityData.at("subs").contains(type) && w.facilityData.at("subs").at(type).value("group", std::string()) == "training") { best = f.level; p.param = type; }
        p.level = best;
    }
    s->promises.push_back(p);
    w.log_tx(team, "staff_promise", s->id, kind);
    count(w, "coachPromises");
    return "";
}

void staff_requests_daily(World& w)
{
    // your club's requests past their deadline: your staff decide
    for (auto& q : w.staffRequests)
        if (q.answer.empty() && w.today >= q.deadline) // the staff pop-up (Rob 2026-12-12): left to you, it lapses as declined
            answer_staff_request(w, q.id, staff_hold(w, q.team, "staff_requests") ? (q.kind == "raise" ? "decline" : "keep") : ai_answer(w, q));
    // old answered requests go
    w.staffRequests.erase(std::remove_if(w.staffRequests.begin(), w.staffRequests.end(), [&](const World::StaffRequest& q) { return !q.answer.empty() && w.today - q.day > 400; }),
                          w.staffRequests.end());
}

void staff_requests_window(World& w, const std::string& window)
{
    // Black Monday and after the draft: outgrown pay (Black Monday), release requests from the Checked out
    const Json& R = RQ(w);
    for (std::size_t i = 0; i < w.st.staff.size(); ++i) {
        Staff& s = w.st.staff[i];
        if (s.teamId.empty() || s.leaving || business_role(w, s.role)) continue;
        if (window == "black_monday" && static_cast<double>(market_value(w, s, s.role)) >= R.value("outgrown", 1.25) * static_cast<double>(s.salary) && s.salary > 0)
            staff_raise_trigger(w, s, "Outgrown his pay");
        if (staff_morale_word(w, s) == "Checked out") {
            Rng r(w.seed ^ Rng::hash("release-ask/" + s.id + "/" + std::to_string(w.today)), 107);
            if (r.chance(ask_odds(w, s, R.value("releaseChance", 0.6)))) open_request(w, w.st.staff[i], "release", "Checked out");
        }
    }
}

void staff_promises_season(World& w)
{
    // judged at the start of the season they were due (play-calling) or its end (the rest), as #7: kept or broken
    for (auto& s : w.st.staff) {
        for (auto& p : s.promises) {
            if (!p.state.empty()) continue;
            if (s.teamId.empty()) { p.state = "void"; continue; }
            bool due = w.year.season >= p.dueSeason;
            if (!due) continue;
            bool kept = true;
            if (p.kind == "play_calling") {
                kept = false;
                for (const auto& d : duties_of(w, s))
                    if (d == "calls_offence" || d == "calls_defence") kept = true;
            } else if (p.kind == "facility") {
                const auto& f = w.teams.at(s.teamId).facilities;
                kept = f.count(p.param) && (f.at(p.param).level > p.level || f.at(p.param).target > p.level);
            } else if (p.kind == "first_in_line") kept = !p.broken;
            p.state = kept ? "kept" : "broken";
            staff_morale_event(w, s, kept ? "promiseKept" : "promiseBroken", std::string(kept ? "Kept" : "Broke") + " a promise (" + p.kind + ")");
            count(w, kept ? "coachPromisesKept" : "coachPromisesBroken");
        }
    }
}

void staff_promise_passed_over(World& w, const std::string& team, const std::string& role, const std::string& hiredId)
{
    // a first-in-line promise breaks when the next rung's job on his club goes to someone else
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.id != hiredId && is_promotion(w, s.role, role))
            for (auto& p : s.promises)
                if (p.kind == "first_in_line" && p.state.empty()) {
                    p.broken = true;
                    p.state = "broken";
                    staff_morale_event(w, s, "promiseBroken", "Broke a promise: first in line for " + role);
                    count(w, "coachPromisesBroken");
                }
}

// ---- clinics (section 3, S7)

std::string book_clinic(World& w, const std::string& team, const std::string& staffId, const std::string& kind, const std::string& target)
{
    Staff* s = find_staff(w, staffId);
    if (!s || s->teamId != team) return "not on this staff";
    const Json& C = CL(w);
    if (!C.at("kinds").contains(kind)) return "no clinic " + kind;
    const int from = w.year.day_of("draft_day3") + 1, to = w.year.day_of("camp") - 1;
    if (w.today < from || w.today > to) return "clinics run from the day after the draft until camp";
    const double cost = C.at("kinds").at(kind).value("costM", 0.05);
    if (cost > area_free_m(w, team, "staff") + 1e-9) return "over the Staff budget"; // #49
    w.teams.at(team).clinicSpendM += cost;
    s->clinics.push_back({w.year.season, kind, target});
    // an ambitious young coach likes it; a veteran who'd rather not go minds a little
    if (s->age < 45 && (trait_of(w, *s, "ego") + trait_of(w, *s, "competitiveness")) / 2 >= 12) staff_morale_event(w, *s, "clinic", "Sent to a clinic");
    else if (s->age >= 55 && trait_of(w, *s, "work_ethic") <= 9) staff_morale_event(w, *s, "clinic", "Sent to a clinic he didn't want", -0.5);
    w.log_tx(team, "staff_clinic", s->id, kind + (target.empty() ? "" : " (" + target + ")"));
    count(w, "clinics");
    return "";
}

std::vector<int> clinic_targets(const World& w, const std::string& kind, const std::string& target)
{
    std::vector<int> v;
    const Json& K = CL(w).at("kinds").at(kind);
    for (const auto& k : K.at("ratings")) v.push_back(w.sd.rating(k.get<std::string>()));
    if (kind == "position" && !target.empty()) {
        // the group's teaching rating: technical for skill groups, physical for the trenches, mental for QB and LB
        const std::string t = target == "OL" || target == "DL" || target == "Edge" ? "co_physical" : target == "QB" || target == "LB" ? "co_mental" : "co_technical";
        v.push_back(w.sd.rating(t));
    }
    return v;
}

void ai_book_clinics(World& w)
{
    // the owner's spending and the GM's horizon decide how many; a rebuilding club sends young coaches (S10)
    const Json& C = CL(w);
    for (const auto& t : w.L.teams) {
        if (t.id == w.userTeam) continue;
        Rng r(w.seed ^ Rng::hash("clinics/" + t.id + "/" + std::to_string(w.year.season)), 109);
        const double spend = w.teams.at(t.id).owner.scales.count("spending") ? w.teams.at(t.id).owner.scales.at("spending") / 20.0 : 0.5;
        const double horizon = (20 - philo(w, t.id, "win_now")) / 20.0;
        const std::string dir = w.teams.at(t.id).direction;
        const double young = dir == "rebuild" || dir == "blow_it_up" ? 1.5 : 1.0;
        const int n = std::clamp(static_cast<int>(std::lround(C.value("aiMean", 2.5) * (0.5 + spend) * (0.6 + 0.8 * horizon) + r.gauss(0.0, 0.8))), 0, C.value("aiMax", 5));
        std::vector<Staff*> pool;
        for (auto& s : w.st.staff)
            if (s.teamId == t.id && is_coach_role(w, s.role) && s.age < 58) pool.push_back(&s);
        std::stable_sort(pool.begin(), pool.end(), [&](const Staff* a, const Staff* b) { return a->age * (a->age < 40 ? 1.0 / young : 1.0) < b->age * (b->age < 40 ? 1.0 / young : 1.0); });
        for (int k = 0; k < n && k < static_cast<int>(pool.size()); ++k) {
            Staff* s = pool[static_cast<std::size_t>(k)];
            std::string kind = "game", target;
            if (s->role == "Position coach" || s->role == "Quality control coach") {
                kind = "position";
                const auto& G = w.dir.cached("staff/career.json").at("groupSliders").at(s->side == "defence" ? "defence" : "offence");
                double low = 99;
                for (const auto& g : G)
                    if (s->groups.count(g.get<std::string>()) && s->groups.at(g.get<std::string>()) < low) { low = s->groups.at(g.get<std::string>()); target = g.get<std::string>(); }
            } else if (s->role == "Head coach") kind = "leadership";
            else if (s->role == "Strength and conditioning coach") kind = "medical";
            book_clinic(w, t.id, s->id, kind, target);
        }
    }
}

void staff_clinic_growth(World& w, Staff& s)
{
    // a clinic adds about +0.6 to each target rating over the next 12 months (applied at the league year), by his
    // learning, age and room; a second clinic in the same year grows him half as much (S7's dilution)
    const Json& C = CL(w);
    int n = 0;
    for (const auto& c : s.clinics) {
        if (c.season != w.year.season - 1) continue;
        const double learn = 0.8 + 0.4 * (s.mind_of("learning") - 1.0) / 19.0;
        const double age = s.age <= 35 ? 1.0 : s.age <= 50 ? 1.0 - 0.5 * (s.age - 35) / 15.0 : s.age < 60 ? 0.5 - 0.4 * (s.age - 50) / 10.0 : 0.1;
        const double g = C.value("growth", 0.6) * learn * age * (n == 0 ? 1.0 : 0.5);
        if (s.exact.size() != s.ratings.size()) s.exact.assign(s.ratings.begin(), s.ratings.end());
        for (int i : clinic_targets(w, c.kind, c.target)) s.exact[static_cast<std::size_t>(i)] = std::min(20.0, s.exact[static_cast<std::size_t>(i)] + g);
        if (c.kind == "position" && s.groups.count(c.target)) s.groups[c.target] = std::min(20.0, s.groups[c.target] + g);
        ++n;
    }
}

} // namespace fmgmt
