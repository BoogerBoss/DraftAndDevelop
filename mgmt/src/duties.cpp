#include "footballmgmt/sponsors.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/tendencies.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/schemes.h"

namespace fmgmt {

namespace {

const Json& D(const World& w) { return w.sd.duties; }

// A per-world staff index (staff id -> staff), rebuilt when the staff vector moves or changes size.
const Staff* staff_by_id(const World& w, const std::string& id)
{
    struct Index {
        std::uint64_t w = 0;
        const Staff* data = nullptr;
        std::size_t n = 0;
        std::map<std::string, const Staff*> byId;
    };
    static thread_local Index ix;
    if (ix.w != w.serial || ix.data != w.st.staff.data() || ix.n != w.st.staff.size()) {
        ix.w = w.serial;
        ix.data = w.st.staff.data();
        ix.n = w.st.staff.size();
        ix.byId.clear();
        for (const auto& s : w.st.staff) ix.byId[s.id] = &s;
    }
    auto it = ix.byId.find(id);
    return it == ix.byId.end() ? nullptr : it->second;
}

// team -> role -> staff in order, rebuilt when the staff vector moves or changes size (staff never change teams)
const Staff* first_of(const World& w, const std::string& team, const std::string& role, int index = 0)
{
    struct Index {
        std::uint64_t w = 0;
        const Staff* data = nullptr;
        std::size_t n = 0;
        std::map<std::string, std::map<std::string, std::vector<const Staff*>>> byTeam;
    };
    static thread_local Index ix;
    if (ix.w != w.serial || ix.data != w.st.staff.data() || ix.n != w.st.staff.size()) {
        ix.w = w.serial;
        ix.data = w.st.staff.data();
        ix.n = w.st.staff.size();
        ix.byTeam.clear();
        for (const auto& s : w.st.staff) ix.byTeam[s.teamId][s.role].push_back(&s);
    }
    const auto t = ix.byTeam.find(team);
    if (t == ix.byTeam.end()) return nullptr;
    const auto r = t->second.find(role);
    if (r == t->second.end() || index < 0 || index >= static_cast<int>(r->second.size())) return nullptr;
    return r->second[static_cast<std::size_t>(index)];
}

// The holders of every duty and every coach's load for one team, cached until a duty list or the staff changes.
struct TeamDuties {
    std::uint64_t key = 0;
    std::map<std::string, std::vector<const Staff*>> holders;
    std::map<const Staff*, double> load;
};

std::vector<const Staff*> holders_uncached(const World& w, const std::string& team, const std::string& duty);

const TeamDuties& team_duties(const World& w, const std::string& team)
{
    static thread_local std::map<std::pair<std::uint64_t, std::string>, TeamDuties> cache;
    std::uint64_t key = reinterpret_cast<std::uintptr_t>(w.st.staff.data()) * 1000003ULL + w.st.staff.size();
    if (const auto t = w.teams.find(team); t != w.teams.end())
        for (const auto& [id, v] : t->second.duties) {
            key = key * 1099511628211ULL + v.size() + 1;
            for (const auto& s : v) key = key * 31ULL + std::hash<std::string>{}(s);
        }
    TeamDuties& c = cache[{w.serial, team}];
    if (c.key == key && !c.holders.empty()) return c;
    if (cache.size() > 4096) { cache.clear(); return team_duties(w, team); } // old worlds' entries
    c = TeamDuties{};
    c.key = key;
    for (const auto& d : w.sd.dutyList) {
        auto h = holders_uncached(w, team, d.id);
        for (const Staff* s : h) c.load[s] += std::ceil(d.load / static_cast<double>(h.size()));
        c.holders[d.id] = std::move(h);
    }
    return c;
}

double srating(const World& w, const Staff& s, const std::string& key) { return s.ratings[static_cast<std::size_t>(w.sd.rating(key))]; }

// Which side a coach works on: coordinators theirs; the first position coach offence, the second defence (the
// MG25 convention); the head coach, QC and later position coaches by their own side; S&C none.
std::string coach_side(const World& w, const Staff& s)
{
    if (s.role == "Offensive coordinator") return "offence";
    if (s.role == "Defensive coordinator") return "defence";
    if (s.role == "Special teams coordinator") return "special";
    if (s.role == "Position coach") {
        if (first_of(w, s.teamId, "Position coach", 0) == &s) return "offence";
        if (first_of(w, s.teamId, "Position coach", 1) == &s) return "defence";
    }
    return s.side;
}

double duty_rating_of(const World& w, const Staff& s, const DutyDef& d)
{
    if (d.ratings.empty()) return 10;
    double sum = 0;
    for (const auto& k : d.ratings) {
        if (k == "offence|defence") {
            const std::string side = !d.side.empty() ? d.side : coach_side(w, s);
            sum += side == "offence" ? effective_rating(w, s, "offence") : side == "defence" ? effective_rating(w, s, "defence")
                                                                         : std::max(effective_rating(w, s, "offence"), effective_rating(w, s, "defence"));
        } else sum += effective_rating(w, s, k);
    }
    return sum / static_cast<double>(d.ratings.size());
}

bool holds(const std::vector<const Staff*>& v, const Staff& s) { return std::find(v.begin(), v.end(), &s) != v.end(); }

} // namespace

const std::vector<DutyDef>& duty_defs(const World& w) { return w.sd.dutyList; }

const DutyDef* duty_def(const World& w, const std::string& id)
{
    for (const auto& d : w.sd.dutyList)
        if (d.id == id) return &d;
    return nullptr;
}

bool is_coach(const World& w, const Staff& s)
{
    if (!D(w).contains("coachRoles")) return false;
    for (const auto& r : D(w).at("coachRoles"))
        if (r.get<std::string>() == s.role) return true;
    return false;
}

std::vector<const Staff*> duty_holders(const World& w, const std::string& team, const std::string& duty)
{
    const TeamDuties& c = team_duties(w, team);
    const auto it = c.holders.find(duty);
    return it == c.holders.end() ? std::vector<const Staff*>{} : it->second;
}

namespace {

std::vector<const Staff*> holders_uncached(const World& w, const std::string& team, const std::string& duty)
{
    std::vector<const Staff*> out;
    const auto t = w.teams.find(team);
    if (t != w.teams.end())
        if (auto it = t->second.duties.find(duty); it != t->second.duties.end()) {
            for (const auto& id : it->second)
                if (const Staff* s = staff_by_id(w, id); s && s->teamId == team) out.push_back(s);
            if (!out.empty() || it->second.empty()) return out; // set (an empty list = left uncovered)
        }
    if (const DutyDef* d = duty_def(w, duty); d && !d->defaultRole.empty())
        if (const Staff* s = first_of(w, team, d->defaultRole)) out.push_back(s);
    return out;
}

} // namespace

std::string set_duty(World& w, const std::string& team, const std::string& duty, const std::vector<std::string>& staffIds)
{
    const DutyDef* d = duty_def(w, duty);
    if (!d) return "no duty " + duty;
    const int maxH = d->shareable ? D(w).value("maxHolders", 3) : 1;
    if (static_cast<int>(staffIds.size()) > maxH) return d->shareable ? "at most " + std::to_string(maxH) + " coaches can share it" : d->label + " takes one coach";
    std::set<std::string> seen;
    for (const auto& id : staffIds) {
        const Staff* s = staff_by_id(w, id);
        if (!s || s->teamId != team) return id + " is not on this staff";
        if (!is_coach(w, *s)) return s->name() + " (" + s->role + ") can't hold it: coaches only";
        if (!d->only.empty() && s->role != d->only) return d->label + " is the " + d->only + "'s";
        if (!seen.insert(id).second) return id + " is listed twice";
    }
    auto& v = w.teams.at(team).duties[duty];
    if (v != staffIds && (duty == "calls_offence" || duty == "calls_defence") && w.today > 0) { // #13 S2: control
        for (const auto& id : v)
            if (std::find(staffIds.begin(), staffIds.end(), id) == staffIds.end())
                if (Staff* s = find_staff(w, id); s && s->teamId == team) staff_morale_event(w, *s, "playCallingTaken", "Play-calling taken away");
        for (const auto& id : staffIds)
            if (std::find(v.begin(), v.end(), id) == v.end())
                if (Staff* s = find_staff(w, id); s && s->teamId == team && s->role != "Head coach") {
                    staff_morale_event(w, *s, "playCallingGiven", "Given the play-calling");
                    staff_raise_trigger(w, *s, "More responsibility"); // S6: a new duty can bring a raise request
                }
    }
    if (v != staffIds) {
        v = staffIds;
        std::string names;
        for (const auto& id : staffIds) names += (names.empty() ? "" : ", ") + staff_by_id(w, id)->name();
        w.log_tx(team, "duty", "", d->label + ": " + (names.empty() ? "uncovered" : names));
    }
    return "";
}

std::string user_set_duty(World& w, const std::string& team, const std::string& duty, const std::vector<std::string>& staffIds)
{
    const std::string e = set_duty(w, team, duty, staffIds);
    if (e.empty()) w.teams.at(team).userDuties.insert(duty);
    return e;
}

void clear_user_duty(World& w, const std::string& team, const std::string& duty) { w.teams.at(team).userDuties.erase(duty); }

std::vector<std::string> duties_of(const World& w, const Staff& s)
{
    std::vector<std::string> out;
    for (const auto& d : duty_defs(w))
        if (holds(duty_holders(w, s.teamId, d.id), s)) out.push_back(d.id);
    return out;
}

double coach_capacity(const World& w, const Staff& s)
{
    const Json& C = D(w).at("capacity");
    return C.value("base", 10.0) + C.value("perOrganisation", 0.2) * (srating(w, s, "organisation") - 10.0);
}

double coach_load(const World& w, const Staff& s)
{
    const TeamDuties& c = team_duties(w, s.teamId);
    const auto it = c.load.find(&s);
    return (it == c.load.end() ? 0.0 : it->second) + sponsor_coach_load(w, s); // #49 B7 C4: sponsor appearances
}

double coach_effectiveness(const World& w, const Staff& s)
{
    const double load = coach_load(w, s);
    return load <= 0 ? 1.0 : std::min(1.0, coach_capacity(w, s) / load);
}

std::string load_word(const World& w, const Staff& s)
{
    // Light under the first cut; then each word up to and including its cut (Full to 100 %, Stretched to 150 %)
    const double r = coach_load(w, s) / std::max(1e-9, coach_capacity(w, s));
    const Json& L = D(w).at("loadWords");
    if (!L.empty() && r < L[0][0].get<double>()) return L[0][1].get<std::string>();
    for (std::size_t i = 1; i < L.size(); ++i)
        if (r <= L[i][0].get<double>() + 1e-9) return L[i][1].get<std::string>();
    return L.empty() ? "" : L.back()[1].get<std::string>();
}

double effective_rating(const World& w, const Staff& s, const std::string& key)
{
    const Json& S = D(w).at("stretch");
    return srating(w, s, key) * (S[0].get<double>() + S[1].get<double>() * coach_effectiveness(w, s)) * staff_morale_mult(w, s); // #13 S11: the morale step
}

double duty_rating(const World& w, const std::string& team, const std::string& duty, bool* covered)
{
    if (covered) *covered = false;
    const DutyDef* d = duty_def(w, duty);
    if (!d) return -1;
    const auto h = duty_holders(w, team, duty);
    if (h.empty()) {
        if (d->coverDuty.empty() || d->coverShare <= 0) return -1;
        const double c = duty_rating(w, team, d->coverDuty);
        if (c < 0) return -1;
        if (covered) *covered = true;
        return c * d->coverShare;
    }
    double sum = 0;
    for (const Staff* s : h) sum += duty_rating_of(w, *s, *d);
    return sum / static_cast<double>(h.size());
}

void duties_init(World& w)
{
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        for (const auto& d : duty_defs(w)) {
            if (d.defaultRole.empty() || tf.duties.count(d.id)) continue;
            const Staff* s = first_of(w, t.id, d.defaultRole);
            tf.duties[d.id] = s ? std::vector<std::string>{s->id} : std::vector<std::string>{};
        }
    }
}

void duties_ai_layout(World& w, const std::string& team)
{
    TeamFile& tf = w.teams.at(team);
    std::vector<const Staff*> coaches;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && is_coach(w, s)) coaches.push_back(&s);
    auto set_ids = [&](const std::string& duty, const std::vector<const Staff*>& who) {
        std::vector<std::string> ids;
        for (const Staff* s : who) ids.push_back(s->id);
        set_duty(w, team, duty, ids);
    };
    // required duties: their default role (a holder who left is replaced)
    for (const auto& d : duty_defs(w)) {
        if (d.defaultRole.empty() || tf.userDuties.count(d.id)) continue;
        if (!duty_holders(w, team, d.id).empty()) continue;
        if (const Staff* s = first_of(w, team, d.defaultRole)) set_ids(d.id, {s});
    }
    // play calling (Answers 4, Rob 2026-11-20): one duty per side, any coach on staff. Each side goes to the best caller
    // among the other coaches (Play-calling, less offSidePenalty for a coach from the other side or neither; two
    // different coaches); the head coach takes a side himself only when he is at least hcCallsMargin better than the
    // coach who'd call it (the bigger edge, one side at most). A side the user picked is left alone.
    const Staff* hc = first_of(w, team, "Head coach");
    {
        const double margin = D(w).value("hcCallsMargin", 3.0), offPen = D(w).value("offSidePenalty", 2.0);
        const char* sides[2] = {"offence", "defence"};
        bool userSide[2];
        for (int i = 0; i < 2; ++i) userSide[i] = tf.userDuties.count(std::string("calls_") + sides[i]) > 0;
        auto score = [&](const Staff* s, int i) { return srating(w, *s, "play_calling") - (coach_side(w, *s) == sides[i] ? 0.0 : offPen); };
        std::vector<const Staff*> pool;
        for (const Staff* s : coaches)
            if (s != hc) pool.push_back(s);
        // a user-picked side keeps its caller, who isn't offered to the other side
        const Staff* pick[2] = {nullptr, nullptr};
        for (int i = 0; i < 2; ++i)
            if (userSide[i]) {
                const auto h = duty_holders(w, team, std::string("calls_") + sides[i]);
                pick[i] = h.empty() ? nullptr : h.front();
            }
        double best = -1e18;
        const Staff* bo = nullptr;
        const Staff* bd = nullptr;
        for (const Staff* o : userSide[0] ? std::vector<const Staff*>{pick[0]} : pool)
            for (const Staff* d : userSide[1] ? std::vector<const Staff*>{pick[1]} : pool) {
                if (o && d && o == d) continue;
                const double v = (o && !userSide[0] ? score(o, 0) : 0) + (d && !userSide[1] ? score(d, 1) : 0);
                if (v > best) { best = v; bo = o; bd = d; }
            }
        const Staff* caller[2] = {bo, bd};
        if (hc) {
            int take = -1;
            double edge = margin - 1e-9;
            for (int i = 0; i < 2; ++i) {
                if (userSide[i] || (userSide[1 - i] && pick[1 - i] == hc)) continue;
                const double e = caller[i] ? srating(w, *hc, "play_calling") - srating(w, *caller[i], "play_calling") : 1e9;
                if (e > edge) { edge = e; take = i; }
            }
            if (take >= 0) caller[take] = hc;
        }
        for (int i = 0; i < 2; ++i)
            if (!userSide[i] && caller[i]) set_ids(std::string("calls_") + sides[i], {caller[i]});
    }
    // optional duties from scratch, in order, each to the eligible coach with the most room who stays within capacity
    std::set<std::string> optional;
    for (const auto& x : D(w).at("aiOrder")) optional.insert(x.get<std::string>());
    for (const auto& id : optional)
        if (!tf.userDuties.count(id)) tf.duties[id] = {};
    for (const auto& x : D(w).at("aiOrder")) {
        const DutyDef* d = duty_def(w, x.get<std::string>());
        if (!d || tf.userDuties.count(d->id)) continue;
        // preference tiers: position / QC coaches (of the duty's side), the side's coordinator, the head coach of that side
        std::vector<std::vector<const Staff*>> tiers(3);
        for (const Staff* s : coaches) {
            const std::string side = coach_side(w, *s);
            const bool sideOk = d->side.empty() || d->side == side;
            if (s->role == "Position coach" || s->role == "Quality control coach") { if (sideOk) tiers[0].push_back(s); }
            else if ((s->role == "Offensive coordinator" || s->role == "Defensive coordinator") && sideOk && !d->side.empty()) tiers[1].push_back(s);
            else if (s->role == "Head coach" && sideOk && !d->side.empty()) tiers[2].push_back(s);
        }
        for (const auto& tier : tiers) {
            const Staff* pick = nullptr;
            double room = -1e9;
            for (const Staff* s : tier) {
                const double r = coach_capacity(w, *s) - coach_load(w, *s) - d->load;
                if (r >= -1e-9 && r > room) { room = r; pick = s; }
            }
            if (pick) { set_ids(d->id, {pick}); break; }
        }
    }
    // practice reports: a stretched holder hands the side to the best reader of that side with room
    for (const char* side : {"offence", "defence"}) {
        const std::string duty = std::string("reports_") + side;
        auto h = duty_holders(w, team, duty);
        bool stretched = h.empty();
        for (const Staff* s : h)
            if (coach_effectiveness(w, *s) < 1.0) stretched = true;
        if (!stretched) continue;
        const DutyDef* d = duty_def(w, duty);
        const Staff* best = nullptr;
        double bestScore = -1;
        for (const Staff* s : coaches) {
            const bool mine = holds(h, *s);
            const double after = coach_load(w, *s) + (mine ? 0.0 : d->load);
            if (after > coach_capacity(w, *s) + 1e-9) continue;
            const ScoutSkills k = scout_skills(w.sd, *s);
            double score = (k.athleticism + k.technique + k.mental) / 3.0;
            if (coach_side(w, *s) == side) score += 2.0;
            if (s->role == "Head coach") score -= 4.0; // he has enough on
            if (score > bestScore) { bestScore = score; best = s; }
        }
        if (best) set_ids(duty, {best});
    }
}

CoachingRecord coaching_record(const World& w, const std::string& team)
{
    CoachingRecord r;
    const Staff* hc = first_of(w, team, "Head coach");
    const Staff* oc = first_of(w, team, "Offensive coordinator");
    const Staff* dc = first_of(w, team, "Defensive coordinator");
    auto caller_of = [&](const Staff* s) {
        CoachingRecord::Caller c;
        if (!s) return c;
        c.staffId = s->id;
        c.playCalling = srating(w, *s, "play_calling");
        c.consistency = s->mind_of("consistency");
        c.concentration = s->mind_of("concentration");
        c.clutch = s->mind_of("clutch");
        const int ri = w.pd.trait("resilience");
        if (ri >= 0 && static_cast<std::size_t>(ri) < s->personality.size()) c.resilience = s->personality[static_cast<std::size_t>(ri)];
        return c;
    };
    if (hc) r.effectHc = coach_effectiveness(w, *hc);
    if (oc) r.effectOc = coach_effectiveness(w, *oc);
    if (dc) r.effectDc = coach_effectiveness(w, *dc);
    for (const bool off : {true, false}) {
        const auto h = duty_holders(w, team, off ? "calls_offence" : "calls_defence");
        const Staff* caller = h.empty() ? (off ? oc : dc) : h.front();
        if (!caller) caller = hc;
        (off ? r.offCaller : r.defCaller) = caller_of(caller);
        // Answers 4: any coach may call a side; the side's stretch is its caller's (the head coach's stays effectHc)
        if (caller && caller != hc) (off ? r.effectOc : r.effectDc) = coach_effectiveness(w, *caller);
        (off ? r.hcCallsOffence : r.hcCallsDefence) = caller && caller == hc;
        if (caller) (off ? r.schemeOff : r.schemeDef) = effective_scheme(w, caller->schemes, team_scheme(w, team, off));
        const double plan = duty_rating(w, team, off ? "plan_offence" : "plan_defence");
        (off ? r.planOff : r.planDef) = plan < 0 ? 10.0 : plan;
        bool covered = false;
        const double sit = duty_rating(w, team, off ? "situational_offence" : "situational_defence", &covered);
        (off ? r.situationalOff : r.situationalDef) = covered || sit < 0 ? -1.0 : sit;
        // influence: the side's position-group coaches (distinct), else its coordinator
        std::set<const Staff*> pcs;
        for (const auto& d : duty_defs(w))
            if (!d.group.empty() && d.side == (off ? "offence" : "defence"))
                for (const Staff* s : duty_holders(w, team, d.id))
                    if (s->role == "Position coach" || s->role == "Quality control coach") pcs.insert(s);
        double inf = 0;
        for (const Staff* s : pcs) inf += effective_rating(w, *s, "influence");
        const Staff* co = off ? oc : dc;
        (off ? r.influenceOff : r.influenceDef) = !pcs.empty() ? inf / static_cast<double>(pcs.size()) : co ? effective_rating(w, *co, "influence") : 10.0;
    }
    const double st = duty_rating(w, team, "special_teams");
    r.specialTeams = st < 0 ? 10.0 : st;
    // #95: the callers' tendencies (looked up by the record's caller ids)
    auto staff_id = [&](const std::string& id) -> const Staff* {
        for (const auto& s : w.st.staff)
            if (s.id == id) return &s;
        return nullptr;
    };
    const Staff* offC = staff_id(r.offCaller.staffId);
    const Staff* defC = staff_id(r.defCaller.staffId);
    r.offRunPass = coach_tendency(w, offC, "run_pass");
    r.offTempo = coach_tendency(w, offC, "tempo");
    r.defRunPass = coach_tendency(w, defC, "run_pass");
    r.trickPlays = (coach_tendency(w, offC, "trick_plays") + coach_tendency(w, hc, "trick_plays")) / 2.0;
    if (hc) {
        r.influenceHc = effective_rating(w, *hc, "influence");
        r.hc = caller_of(hc);
        r.hcGameManagement = srating(w, *hc, "game_management");
        r.hcAggression = coach_tendency(w, hc, "aggression");
        r.hcPatience = coach_tendency(w, hc, "patience");
        r.hcPlayCalling = srating(w, *hc, "play_calling");
    }
    return r;
}

Json coaching_record_json(const CoachingRecord& r)
{
    auto r1 = [](double x) { return std::round(x * 10.0) / 10.0; };
    auto caller = [&](const CoachingRecord::Caller& c) {
        return Json{{"staffId", c.staffId}, {"playCalling", r1(c.playCalling)}, {"consistency", r1(c.consistency)}, {"concentration", r1(c.concentration)},
                    {"clutch", r1(c.clutch)}, {"resilience", r1(c.resilience)}};
    };
    return Json{{"hcCallsOffence", r.hcCallsOffence}, {"hcCallsDefence", r.hcCallsDefence},
                {"effectHc", r1(r.effectHc * 100) / 100}, {"effectOc", r1(r.effectOc * 100) / 100}, {"effectDc", r1(r.effectDc * 100) / 100},
                {"schemeOff", r1(r.schemeOff)}, {"schemeDef", r1(r.schemeDef)}, {"planOff", r1(r.planOff)}, {"planDef", r1(r.planDef)},
                {"situationalOff", r1(r.situationalOff)}, {"situationalDef", r1(r.situationalDef)},
                {"influenceHc", r1(r.influenceHc)}, {"influenceOff", r1(r.influenceOff)}, {"influenceDef", r1(r.influenceDef)},
                {"offCaller", caller(r.offCaller)}, {"defCaller", caller(r.defCaller)},
                {"hcGameManagement", r1(r.hcGameManagement)}, {"hcPlayCalling", r1(r.hcPlayCalling)}, {"headCoach", caller(r.hc)},
                {"specialTeams", r1(r.specialTeams)}};
}

Json staff_chart_json(const World& w, const std::string& team)
{
    auto r1 = [](double x) { return std::round(x * 10.0) / 10.0; };
    Json duties = Json::array();
    for (const auto& d : duty_defs(w)) {
        Json h = Json::array();
        for (const Staff* s : duty_holders(w, team, d.id)) h.push_back({{"id", s->id}, {"name", s->name()}, {"role", s->role}});
        bool covered = false;
        const double r = duty_rating(w, team, d.id, &covered);
        duties.push_back({{"id", d.id}, {"label", d.label}, {"load", d.load}, {"shareable", d.shareable}, {"holders", h},
                          {"rating", r < 0 ? -1.0 : r1(r)}, {"coveredBy", covered ? d.coverDuty : ""}});
    }
    Json coaches = Json::array();
    for (const auto& s : w.st.staff) {
        if (s.teamId != team || !is_coach(w, s)) continue;
        coaches.push_back({{"id", s.id}, {"name", s.name()}, {"role", s.role}, {"load", r1(coach_load(w, s))}, {"capacity", r1(coach_capacity(w, s))},
                           {"effectivenessPct", r1(coach_effectiveness(w, s) * 100)}, {"loadWord", load_word(w, s)}, {"duties", duties_of(w, s)}});
    }
    return Json{{"duties", duties}, {"coaches", coaches}, {"coaching", coaching_record_json(coaching_record(w, team))}};
}

} // namespace fmgmt
