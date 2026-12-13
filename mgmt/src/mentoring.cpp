// #8 Mentoring and the personality drift limits (mentoring.h).
#include "footballmgmt/mentoring.h"

#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/locker.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"

namespace fmgmt {

namespace {

const Json& M(const World& w) { return w.dir.cached("locker/mentoring.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
int trait(const World& w, const Player& p, const std::string& k)
{
    const int i = w.pd.trait(k.c_str());
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}
double rating(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.rating(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.ratings.size() ? p.ratings[static_cast<std::size_t>(i)] : 50.0;
}
int seasons_of(const World& w, const Player& p)
{
    const auto it = w.files.find(p.id);
    return it == w.files.end() ? p.yearsPro : std::max(p.yearsPro, it->second.accrued);
}
// the coaches' Character read (head coach and position coach): how well they see personality
int character_read(const World& w, const std::string& team)
{
    int best = 1;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && (s.role == "Head coach" || s.role == "Position coach")) {
            const int i = w.sd.rating("sc_character");
            if (i >= 0 && static_cast<std::size_t>(i) < s.ratings.size()) best = std::max(best, s.ratings[static_cast<std::size_t>(i)]);
        }
    return best;
}
// a staff read of a trait (fogged by the Character read: up to +-4 for poor staff, +-1 for the best)
double read_trait(const World& w, const std::string& team, const Player& p, const char* k)
{
    const double err = 4.0 - 3.0 * (character_read(w, team) - 1) / 19.0;
    const double u = static_cast<double>(Rng::hash("mentorread/" + team + "/" + p.id + "/" + k) % 1000) / 1000.0 * 2.0 - 1.0;
    return trait(w, p, k) + u * err;
}
bool same_room(const World& w, const Player& a, const Player& b) { return !mentoring_room(w, a).empty() && mentoring_room(w, a) == mentoring_room(w, b); }

} // namespace

std::string mentoring_room(const World& w, const Player& p)
{
    const Json& R = M(w).at("rooms");
    return R.contains(p.group) ? R.at(p.group).get<std::string>() : "";
}

bool can_mentee(const World& w, const Player& p)
{
    return (p.status == Status::Roster || p.status == Status::PracticeSquad) && (seasons_of(w, p) <= num(M(w), "menteeSeasons", 3) || p.age <= num(M(w), "menteeAge", 25));
}

bool can_mentor(const World& w, const Player& m, const Player& e)
{
    return m.id != e.id && m.status == Status::Roster && m.teamId == e.teamId && m.yearsPro >= num(M(w), "mentorSeasons", 5) && m.age >= e.age + num(M(w), "olderBy", 3) &&
           !can_mentee(w, m) && !(tie_score(w, m.id, e.id) <= -50 || tie_score(w, e.id, m.id) <= -50); // never a Hostile pair
}

double mentor_effectiveness(const World& w, const std::string& team, const Player& m, const Player& e)
{
    const Json& E = M(w).at("effectiveness");
    double v = num(E, "leadership", 0.35) * std::clamp((trait(w, m, "leadership") - 5.0) / 14.0, 0.0, 1.0) /* #184 77: 1-20, 5 to 19 */ +
               num(E, "professionalism", 0.3) * (trait(w, m, "professionalism") - 1) / 19.0 +
               num(E, "years", 0.15) * std::min(1.0, m.yearsPro / num(E, "yearsTaper", 10));
    const std::string tier = tier_of(w, team, m.id);
    v += num(E, "tier", 0.1) * (tier == "leader" ? 1.0 : tier == "voice" ? 0.6 : tier == "core" ? 0.3 : 0.0);
    int honours = 0;
    if (const auto it = w.files.find(m.id); it != w.files.end())
        for (const auto& l : it->second.seasons) honours += l.proBowl + 2 * l.allPro;
    v += num(E, "success", 0.1) * std::min(1.0, honours / 6.0);
    // standing multipliers (M9); a captain +0.1
    v *= E.at("tierMult").contains(tier) ? E.at("tierMult").at(tier).get<double>() : 1.0;
    const auto& caps = w.teams.at(team).locker.captains;
    if (std::find(caps.begin(), caps.end(), m.id) != caps.end()) v += num(E, "captain", 0.1);
    // the mentee: coachability, ego
    v *= 0.5 + trait(w, e, "coachability") / 20.0;
    if (trait(w, e, "ego") > 10) v *= std::max(0.2, 1.0 - num(E, "egoPer", 0.03) * (trait(w, e, "ego") - 10));
    // their tie
    const double t = 0.5 * (tie_score(w, m.id, e.id) + tie_score(w, e.id, m.id));
    v *= t >= 50 ? num(E, "close", 1.2) : t >= 15 ? num(E, "good", 1.1) : t <= -15 ? num(E, "wary", 0.8) : 1.0;
    // the heir problem: a proud veteran training his likely replacement
    if (trait(w, m, "ego") >= num(E, "heirEgo", 15) && m.position == e.position && e.overall >= m.overall - num(E, "heirGap", 6)) v *= num(E, "heir", 0.5);
    return std::clamp(v, 0.0, 1.0);
}

double mentor_dilution(const World& w, const std::string& team, const std::string& mentorId)
{
    int n = 0;
    for (const auto& [mentee, mentor] : w.teams.at(team).locker.mentorOf) n += mentor == mentorId;
    const Json& D = M(w).at("dilution");
    if (n <= 0) return 1.0;
    return D[std::min<std::size_t>(static_cast<std::size_t>(n - 1), D.size() - 1)].get<double>();
}

std::string mentor_fit_word(const World& w, double v)
{
    std::string word = "Poor fit";
    for (const auto& b : M(w).at("words"))
        if (v >= b[0].get<double>()) word = b[1].get<std::string>();
    return word;
}

bool mentoring_pair(const World& w, const std::string& team, const std::string& a, const std::string& b)
{
    if (!w.teams.count(team)) return false;
    const auto& mo = w.teams.at(team).locker.mentorOf;
    const auto ia = mo.find(a), ib = mo.find(b);
    return (ia != mo.end() && ia->second == b) || (ib != mo.end() && ib->second == a);
}

double mentoring_mental_mult(const World& w, const Player& p)
{
    if (p.teamId.empty() || !w.teams.count(p.teamId)) return 1.0;
    const auto& mo = w.teams.at(p.teamId).locker.mentorOf;
    const auto it = mo.find(p.id);
    if (it == mo.end()) return 1.0;
    const Player* m = w.player(it->second);
    if (!m || m->teamId != p.teamId || !same_room(w, *m, p)) return 1.0; // other rooms: personality only
    const Json& G = M(w).at("growth");
    const double gap = m->overall - p.overall;
    const double factor = num(G, "floor", 0.3) + (1.0 - num(G, "floor", 0.3)) * std::clamp(gap / num(G, "fullGap", 10), 0.0, 1.0);
    return 1.0 + num(G, "mental", 0.10) * mentor_effectiveness(w, p.teamId, *m, p) * mentor_dilution(w, p.teamId, m->id) * factor;
}

std::string set_mentor(World& w, const std::string& team, const std::string& menteeId, const std::string& mentorId)
{
    Player* e = w.player(menteeId);
    Player* m = w.player(mentorId);
    if (!e || !m || e->teamId != team || m->teamId != team) return "both must be on " + team;
    if (!can_mentee(w, *e)) return e->name() + " is past mentoring age";
    if (!can_mentor(w, *m, *e)) return m->name() + " can't mentor " + e->name();
    LockerRoom& L = w.teams.at(team).locker;
    L.mentorOf[menteeId] = mentorId;
    L.mentorSince[menteeId] = w.today;
    L.flagWeeks.erase(menteeId);
    w.log_tx(team, "mentor", menteeId, m->name() + " mentors him");
    return "";
}

void mentoring_assign(World& w, const std::string& team)
{
    LockerRoom& L = w.teams.at(team).locker;
    auto roster = w.on_team(team, Status::Roster);
    for (Player* p : w.on_team(team, Status::PracticeSquad)) roster.push_back(p);
    // mentees without a mentor, best prospects first
    std::vector<Player*> mentees;
    for (Player* p : roster)
        if (can_mentee(w, *p) && !L.mentorOf.count(p->id) && !mentoring_room(w, *p).empty()) mentees.push_back(p);
    std::stable_sort(mentees.begin(), mentees.end(), [](const Player* a, const Player* b) { return a->overallPotential > b->overallPotential; });
    const bool held = staff_hold(w, team, "mentoring"); // the staff pop-up (Rob 2026-12-12): each pairing asked; left alone, none made
    std::map<std::string, int> asked;                     // (held: the pairings asked so far count toward a mentor's load)
    for (Player* e : mentees) {
        // the staff's pick: the best believed effectiveness x dilution in his room, never a worse example on work ethic or
        // professionalism as they read it (M9)
        Player* best = nullptr;
        double bestV = num(M(w), "minFit", 0.15); // below this, no pairing beats none
        for (Player* m : roster) {
            if (!can_mentor(w, *m, *e) || !same_room(w, *m, *e)) continue;
            if (read_trait(w, team, *m, "work_ethic") < read_trait(w, team, *e, "work_ethic") || read_trait(w, team, *m, "professionalism") < read_trait(w, team, *e, "professionalism"))
                continue;
            int n = asked[m->id];
            for (const auto& [x, y] : L.mentorOf) n += y == m->id;
            const Json& D = M(w).at("dilution");
            const double dil = D[std::min<std::size_t>(static_cast<std::size_t>(n), D.size() - 1)].get<double>();
            const double v = mentor_effectiveness(w, team, *m, *e) * dil;
            if (v > bestV) { bestV = v; best = m; }
        }
        if (best && held) {
            ++asked[best->id];
            staff_ask(w, team, "mentoring", best->position + " " + best->name() + " mentors " + e->position + " " + e->name(), "mentor|" + e->id + "|" + best->id);
        } else if (best)
            set_mentor(w, team, e->id, best->id);
    }
}

double drift_limit(const World& w, int age)
{
    for (const auto& b : M(w).at("drift").at("limits"))
        if (age <= b[0].get<int>()) return b[1].get<double>();
    return 0.05;
}

void mentoring_week(World& w)
{
    const Json& D = M(w).at("drift");
    const double perWeek = 1.0 / 52.0;
    std::vector<std::string> traits;
    for (const auto& t : D.at("traits")) traits.push_back(t.get<std::string>());
    for (const auto& tm : w.L.teams) {
        LockerRoom& L = w.teams.at(tm.id).locker;
        // endings: either left; a Hostile tie formed
        for (auto it = L.mentorOf.begin(); it != L.mentorOf.end();) {
            const Player* e = w.player(it->first);
            const Player* m = w.player(it->second);
            const bool gone = !e || !m || e->teamId != tm.id || m->teamId != tm.id || (e->status != Status::Roster && e->status != Status::PracticeSquad && e->status != Status::Reserve);
            const bool hostile = e && m && (tie_score(w, e->id, m->id) <= -50 || tie_score(w, m->id, e->id) <= -50);
            if (gone || hostile) {
                if (e && m && tie_score(w, e->id, m->id) >= 15 && w.today - L.mentorSince[it->first] >= 300)
                    tie_reason(w, e->id, m->id, "mentored_by", num(M(w), "mentoredBy", 10), "Mentored by him", {}, num(M(w), "mentoredSeasons", 4));
                L.mentorSince.erase(it->first);
                L.flagWeeks.erase(it->first);
                it = L.mentorOf.erase(it);
            } else
                ++it;
        }
        // the room's and the team's pull: voice-weighted means of the room's longer-serving players, and the leaders'
        std::map<std::string, std::vector<std::pair<const Player*, double>>> rooms;
        std::vector<const Player*> leaders;
        auto all = w.on_team(tm.id, Status::Roster);
        for (const Player* p : all) {
            const std::string r = mentoring_room(w, *p), t = tier_of(w, tm.id, p->id);
            const double v = D.at("roomVoices").contains(t) ? D.at("roomVoices").at(t).get<double>() : 0.0;
            if (!r.empty() && v > 0) rooms[r].push_back({p, v});
            if (t == "leader") leaders.push_back(p);
        }
        for (const Player* p : w.on_team(tm.id, Status::PracticeSquad))
            if (const std::string r = mentoring_room(w, *p); !r.empty() && p->yearsPro >= 3) rooms[r].push_back({p, num(D, "practiceSquadVeteran", 0.5)});
        std::vector<Player*> people = w.on_team(tm.id, Status::Roster);
        for (Player* p : w.on_team(tm.id, Status::PracticeSquad)) people.push_back(p);
        for (Player* p : people) {
            PlayerFile& f = w.file(p->id);
            const std::size_t nt = p->personality.size();
            if (f.traitCarry.size() != nt) f.traitCarry.assign(nt, 0.0);
            if (f.traitSeason.size() != nt) f.traitSeason.assign(nt, 0.0);
            const double cap = drift_limit(w, p->age);
            const Player* mentor = nullptr;
            double eff = 0, scale = 1.0;
            if (const auto it = L.mentorOf.find(p->id); it != L.mentorOf.end()) {
                mentor = w.player(it->second);
                if (mentor) {
                    eff = mentor_effectiveness(w, tm.id, *mentor, *p) * mentor_dilution(w, tm.id, mentor->id);
                    if (!same_room(w, *mentor, *p)) scale *= num(D, "acrossRooms", 0.5);
                    if (p->overall > mentor->overall) scale *= num(D, "aboveMentor", 0.5);
                }
            }
            const auto& room = rooms[mentoring_room(w, *p)];
            for (const auto& k : traits) {
                const int ti = w.pd.trait(k.c_str());
                if (ti < 0 || static_cast<std::size_t>(ti) >= nt) continue;
                const auto i = static_cast<std::size_t>(ti);
                const double mine = p->personality[i];
                double pull = 0;
                if (mentor) pull += num(D, "mentor", 0.10) * (mentor->personality[i] - mine) * eff * scale;
                double s = 0, ws = 0;
                for (const auto& [q, v] : room)
                    if (q->id != p->id && q->yearsPro > p->yearsPro) { s += v * q->personality[i]; ws += v; }
                if (ws > 0) pull += num(D, "room", 0.04) * (s / ws - mine);
                double ls = 0;
                int ln = 0;
                for (const Player* q : leaders)
                    if (q->id != p->id) { ls += q->personality[i]; ++ln; }
                if (ln > 0) pull += num(D, "team", 0.015) * (ls / ln - mine);
                // the shared budget: held to the per-season limit by age
                double step = pull * perWeek;
                const double used = f.traitSeason[i];
                step = std::clamp(used + step, -cap, cap) - used;
                f.traitSeason[i] += step;
                f.traitCarry[i] += step;
                const int whole = f.traitCarry[i] >= 1.0 ? 1 : f.traitCarry[i] <= -1.0 ? -1 : 0;
                if (whole != 0) {
                    f.traitCarry[i] -= whole;
                    p->personality[i] = std::clamp(p->personality[i] + whole, 1, 20);
                }
            }
            // the staff flag a bad influence (work ethic or professionalism slipping), seen through their Character read
            if (mentor) {
                const int we = w.pd.trait("work_ethic"), pr = w.pd.trait("professionalism");
                const bool slipping = (we >= 0 && mentor->personality[static_cast<std::size_t>(we)] < p->personality[static_cast<std::size_t>(we)] - 1) ||
                                      (pr >= 0 && mentor->personality[static_cast<std::size_t>(pr)] < p->personality[static_cast<std::size_t>(pr)] - 1);
                const bool seen = slipping && character_read(w, tm.id) >= 8 + static_cast<int>(Rng::hash("flag/" + p->id + std::to_string(w.today)) % 8);
                L.flagWeeks[p->id] = seen ? L.flagWeeks[p->id] + 1 : 0;
                if (L.flagWeeks[p->id] == static_cast<int>(num(M(w), "flagWeeks", 4))) {
                    w.log_tx(tm.id, "mentor_flag", p->id, "watch: " + mentor->name() + "'s habits are rubbing off");
                    if (tm.id != w.userTeam) { // the AI replaces him; yours is a to-do suggestion
                        L.mentorOf.erase(p->id);
                        L.mentorSince.erase(p->id);
                        L.flagWeeks.erase(p->id);
                    }
                }
            }
        }
        // the mentor's morale: a standing "Mentoring role" for professional mentors
        std::set<std::string> mentors;
        for (const auto& [e, m] : L.mentorOf) mentors.insert(m);
        for (const auto& id : mentors)
            if (const Player* m = w.player(id); m && trait(w, *m, "professionalism") >= num(M(w), "moodProfessionalism", 12)) add_mood_reason(w, id, "mentoring_role", "mentoring the young players");
    }
}

void mentoring_cutdown(World& w)
{
    for (const auto& tm : w.L.teams) {
        LockerRoom& L = w.teams.at(tm.id).locker;
        // graduations; the season's bond on their ties
        for (auto it = L.mentorOf.begin(); it != L.mentorOf.end();) {
            const Player* e = w.player(it->first);
            const Player* m = w.player(it->second);
            if (e && m) {
                tie_reason(w, e->id, m->id, "mentor_bond", num(M(w), "bond", 4), "Mentored by him (" + std::to_string(w.year.season) + ")");
                tie_reason(w, m->id, e->id, "mentor_bond", num(M(w), "bond", 4), "Mentored him (" + std::to_string(w.year.season) + ")");
            }
            const bool grad = !e || seasons_of(w, *e) >= num(M(w), "graduateSeasons", 4) || e->age >= num(M(w), "graduateAge", 26);
            if (grad) {
                if (e && m && tie_score(w, e->id, m->id) >= 15) tie_reason(w, e->id, m->id, "mentored_by", num(M(w), "mentoredBy", 10), "Mentored by him", {}, num(M(w), "mentoredSeasons", 4));
                L.mentorSince.erase(it->first);
                it = L.mentorOf.erase(it);
            } else
                ++it;
        }
        mentoring_assign(w, tm.id);
    }
}

void mentoring_new_league_year(World& w)
{
    for (auto& [id, f] : w.files) std::fill(f.traitSeason.begin(), f.traitSeason.end(), 0.0);
}

} // namespace fmgmt
