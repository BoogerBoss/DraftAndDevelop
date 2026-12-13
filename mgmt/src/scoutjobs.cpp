#include "footballmgmt/scoutjobs.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/spring_league.h"

namespace fmgmt {

namespace {

const Json& TR(const World& w) { return w.fog.tracks; }
const Json& SRC(const World& w) { return TR(w).at("sources"); }

double org(const World& w, const Staff& s) { return s.ratings[static_cast<std::size_t>(w.sd.rating("organisation"))]; }

bool is_prospect_scout(const Staff& s) { return s.role == "College scout" || s.role == "Director of player personnel"; }

const Staff* staff_by(const World& w, const std::string& id)
{
    for (const auto& s : w.st.staff)
        if (s.id == id) return &s;
    return nullptr;
}

ScoutJob* job_of(TeamFile& tf, int id)
{
    for (auto& j : tf.scoutJobs)
        if (j.id == id) return &j;
    return nullptr;
}

std::array<double, 3> split(const World& w, const std::string& focus)
{
    const Json& F = TR(w).at("focus");
    const Json& s = F.contains(focus) ? F.at(focus).at("split") : F.at("full").at("split");
    return {s[0].get<double>(), s[1].get<double>(), s[2].get<double>()};
}

std::string focus_label(const World& w, const std::string& focus)
{
    const Json& F = TR(w).at("focus");
    return F.contains(focus) ? F.at(focus).value("label", focus) : focus;
}

// The scouting window for prospects: from the rookies reporting (late July) to the draft, not between the draft and
// the next camp (the class just drafted is gone; the next one isn't on anyone's list yet).
bool prospect_season(const World& w)
{
    try {
        const int draft = w.year.day_of("draft"), camp = w.year.day_of("rookies_report");
        return !(w.today >= draft && w.today < camp);
    } catch (const DataError&) { return true; }
}

std::string college_conference(const World& w, const std::string& college)
{
    for (const auto& [prestige, list] : w.gen.colleges)
        for (const auto& c : list)
            if (c.name == college) return c.conference;
    return "";
}

// A team's board for the upcoming class: its beliefs (never the truth), best first.
std::vector<const Player*> team_board_order(const World& w, const std::string& team)
{
    std::vector<std::pair<double, const Player*>> v;
    for (const Player* p : current_class(w)) {
        if (p->classYear != 0 && p->classYear != w.upcoming_draft_year()) continue;
        const Belief b = believed(w, team, *p);
        v.push_back({draft_value(w.pd, *p, b.overall, b.potential), p});
    }
    std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second->id < b.second->id; });
    std::vector<const Player*> out;
    for (const auto& [x, p] : v) out.push_back(p);
    return out;
}

void report(World& w, const std::string& team, const std::string& scout, const std::string& player, const std::string& label, const std::array<double, 3>& g,
            const std::vector<std::string>& unlocked)
{
    TeamFile& tf = w.teams.at(team);
    if (tf.scoutReportDay != w.today) {
        tf.scoutReport.clear();
        tf.scoutReportDay = w.today;
    }
    tf.scoutReport.push_back({scout, player, label, g, unlocked});
}

// One covered player: the scout's gain x focus x access (x the all-star week), then the unlock rolls.
void cover(World& w, const std::string& team, const Staff& s, const Player& p, const ScoutJob& job, double size)
{
    const auto sp = split(w, job.focus);
    double g = scout_gain(w, s) * size * access_factor(w, p);
    if (w.allStars.count(p.id) && w.today <= w.allStarUntil) g *= 1.0 + SRC(w).value("allStarBoost", 0.25);
    const std::array<double, 3> gain{g * sp[0], g * sp[1], g * sp[2]};
    const Known* before = known_of(w, team, p.id);
    const std::uint64_t had = before ? before->found : 0;
    knowledge_gain(w, team, p, gain, s.id);
    ScoutSkills sk = scout_skills(w.sd, s);
    if (w.teams.at(team).scoutOverloadWeeks[s.id] >= 3) { // overload slips his concentration (#36 3b, as #28's workload)
        sk.athleticism *= 0.85;
        sk.technique *= 0.85;
        sk.mental *= 0.85;
        sk.character *= 0.85;
    }
    roll_notes(w, team, p, sk);
    std::vector<std::string> unlocked;
    const Known* k = known_of(w, team, p.id);
    for (int i = 0; k && i < w.fog.note_count(); ++i)
        if ((k->found >> i & 1ULL) && !(had >> i & 1ULL)) unlocked.push_back(note_spec(w.fog, w.pd, p, i).text);
    report(w, team, s.id, p.id, job.label, gain, unlocked);
}

bool matches(const World& w, const Player& p, const Json& f, const std::string& team)
{
    const bool prospects = f.value("prospects", true);
    if (prospects != (p.status == Status::DraftProspect)) return false;
    if (!prospects && (p.status == Status::Retired || p.teamId == team)) return false;
    if (f.contains("group") && f.at("group").get<std::string>() != p.group) return false;
    if (f.contains("role") && f.at("role").get<std::string>() != (p.bestRole.empty() ? p.position : p.bestRole)) return false;
    if (f.contains("maxAge") && p.age > f.at("maxAge").get<int>()) return false;
    if (f.contains("minHeight") && p.body.heightIn < f.at("minHeight").get<double>()) return false;
    if (f.contains("minWeight") && p.body.weightLb < f.at("minWeight").get<double>()) return false;
    if (f.contains("team") && p.teamId != f.at("team").get<std::string>()) return false;
    if (f.contains("schoolLevel")) {
        const std::string lvl = f.at("schoolLevel").get<std::string>();
        const std::string mine = p.international ? "international" : p.smallSchool ? "small" : "major";
        if (lvl != mine) return false;
    }
    if (f.contains("contractYearsLeft") && !prospects) {
        const auto c = w.contracts.find(p.id);
        const int left = c == w.contracts.end() ? 0 : c->second.last_real_season() - w.year.season;
        if (left > f.at("contractYearsLeft").get<int>()) return false;
    }
    if (f.contains("freeAgent") && f.at("freeAgent").get<bool>() != (p.status == Status::FreeAgent)) return false;
    return true;
}

// A week of a scout's time on a job itself: a roster, a search, a region, a part of the draft, hidden gems.
void sweep(World& w, const std::string& team, const Staff& s, ScoutJob& job)
{
    const Json& J = SRC(w);
    const int cap = scout_capacity(w, s);
    if (job.type == "roster") {
        // by playing time (#36 3b): starters ~+6, rotation ~+3, backups ~+1, practice squad 0, over the job's weeks
        const double weeks = std::max(1, job.total);
        for (const auto& p : w.st.players) {
            if (p.teamId != job.team || !on_team(p, job.team)) continue;
            const auto f = w.files.find(p.id);
            const double share = f == w.files.end() ? 0.0 : f->second.lastGameShare;
            double g = p.status == Status::PracticeSquad ? 0.0 : (p.snapsLastSeason >= 500 || share >= 0.6) ? 6.0 : (p.snapsLastSeason >= 150 || share >= 0.2) ? 3.0 : 1.0;
            g /= weeks;
            if (g <= 0) continue;
            const auto sp = split(w, job.focus);
            knowledge_gain(w, team, p, {g * sp[0] / 0.6 * 0.6, g * sp[1], g * sp[2]}, s.id);
            roll_notes(w, team, p, scout_skills(w.sd, s));
        }
        if (job.done + 1 >= job.total) w.teams.at(team).teamIntel[job.team] = w.today; // scheme, real depth chart, needs
        report(w, team, s.id, "", job.label, {0, 0, 0}, {});
        return;
    }
    if (job.type == "spring") {
        // #84: the spring league's players by their spring starts: starters ~+6, the rest ~+1, over the job's weeks
        const double weeks = std::max(1, job.total);
        for (const auto& [st, ids] : w.spring.rosters)
            for (const auto& id : ids) {
                const Player* p = w.player(id);
                if (!p || p->status != Status::FreeAgent) continue;
                const SpringStatLine* l = spring_line(w, id, w.spring.season);
                const double g = (l && l->gp > 0 && l->gs * 2 >= l->gp ? 6.0 : 1.0) / weeks;
                const auto sp = split(w, job.focus);
                knowledge_gain(w, team, *p, {g * sp[0], g * sp[1], g * sp[2]}, s.id);
                roll_notes(w, team, *p, scout_skills(w.sd, s));
                if (std::find(job.players.begin(), job.players.end(), id) == job.players.end()) job.players.push_back(id);
            }
        report(w, team, s.id, "", job.label, {0, 0, 0}, {});
        return;
    }
    std::vector<const Player*> pool;
    if (job.type == "search") {
        for (const auto& p : w.st.players)
            if (matches(w, p, job.filters, team)) pool.push_back(&p);
    } else {
        for (const Player* p : current_class(w)) {
            if (job.type == "region" && college_conference(w, p->college) != job.region) continue;
            const int rank = consensus_rank(w, p->id);
            if (job.type == "draft_part" && (rank < job.rankFrom || rank > job.rankTo || rank == 0)) continue;
            if (job.type == "gems" && rank > 0 && rank <= 160) continue; // where hidden gems hide: off the top of the board
            pool.push_back(p);
        }
    }
    // the least known first (a sweep surfaces names), gems leaning to small schools and the unknown
    const KeyedNoise kn{w.seed ^ Rng::hash("sweep/" + team + "/" + s.id + "/" + std::to_string(w.today))};
    std::vector<std::pair<double, const Player*>> order;
    for (const Player* p : pool) {
        // closest under the next stage first (25 / 50 %): a sweep is there to lift names into a light read
        const double have = known_pct(w, team, *p, TrFootball);
        const double next = have < 25 ? 25.0 : have < 50 ? 50.0 : 200.0;
        double key = (next - have) + kn.unit(p->id) * 8.0;
        if (job.type == "gems") key -= (p->smallSchool ? 15.0 : 0.0) + (p->international || p->bg.newToGame ? 15.0 : 0.0);
        order.push_back({key, p});
    }
    std::sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first < b.first : a.second->id < b.second->id; });
    const int n = std::min<int>(static_cast<int>(order.size()), cap * (job.type == "gems" ? 3 : 4));
    const double each = job.type == "search" ? J.value("searchFind", 5.0) : J.value("sweepEach", 3.0);
    for (int i = 0; i < n; ++i) {
        const Player& p = *order[static_cast<std::size_t>(i)].second;
        cover(w, team, s, p, job, each / std::max(1.0, scout_gain(w, s)));
        if (std::find(job.players.begin(), job.players.end(), p.id) == job.players.end()) job.players.push_back(p.id);
    }
}

} // namespace

// ------------------------------------------------------------------ scouts

int scouts_funded(const World& w, const std::string& team, bool college)
{
    // #49 B1: a hard cap on scouting personnel (placeholder 6 college + 2 pro), paid from the Staff area; a short
    // Staff area stops new scout hires (staff_life's room check), it never fires a scout
    (void)team;
    const Json B = TR(w).value("scoutBudget", Json::object());
    return B.value(college ? "collegeMax" : "proMax", college ? 6 : 2);
}

std::vector<const Staff*> team_scouts(const World& w, const std::string& team, bool prospects)
{
    std::vector<const Staff*> out;
    const int funded = scouts_funded(w, team, prospects);
    int n = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && (prospects ? is_prospect_scout(s) : s.role == "Pro scout")) {
            if (s.role != "Director of player personnel" && n++ >= funded) continue; // a post the budget doesn't fund
            out.push_back(&s);
        }
    return out;
}

bool scout_funded(const World& w, const Staff& s)
{
    if (!(is_prospect_scout(s) || s.role == "Pro scout")) return false;
    for (const Staff* x : team_scouts(w, s.teamId, s.role != "Pro scout"))
        if (x == &s) return true;
    return false;
}

ScoutPlan scout_plan_default(const World& w)
{
    const Json& P = TR(w).at("plan");
    ScoutPlan p;
    for (const auto& t : P.at("tiers")) {
        ScoutPlanTier x;
        x.name = t.value("name", std::string());
        x.size = t.value("size", 0);
        x.to = t.value("to", 0.0);
        x.focus = t.value("focus", std::string("tape"));
        x.mix = t.value("mix", 1);
        p.tiers.push_back(x);
    }
    p.sweepEvery = P.value("sweepEvery", 3);
    p.sweepFrom = P.value("sweepFrom", 60);
    p.sweepTo = P.value("sweepTo", 384);
    p.sweepFocus = P.value("sweepFocus", std::string("tape"));
    return p;
}

const ScoutPlan& scout_plan(World& w, const std::string& team)
{
    ScoutPlan& p = w.teams.at(team).scoutPlan;
    if (p.tiers.empty()) {
        const bool on = p.on;
        p = scout_plan_default(w);
        p.on = on;
    }
    return p;
}

std::string set_scout_plan(World& w, const std::string& team, const ScoutPlan& plan)
{
    if (!w.teams.count(team)) return "no team " + team;
    if (plan.tiers.empty() || plan.tiers.size() > 5) return "a plan has 1 to 5 tiers";
    int mixSum = 0;
    for (const auto& t : plan.tiers) {
        if (t.size < 1 || t.size > 600) return "a tier covers 1 to 600 board places";
        if (t.to <= 0 || t.to > 100) return "a tier aims for 1 to 100 %";
        if (!TR(w).at("focus").contains(t.focus)) return "unknown focus " + t.focus;
        if (t.mix < 0 || t.mix > 6) return "a tier takes 0 to 6 slots in the mix";
        mixSum += t.mix;
    }
    if (mixSum == 0) return "at least one tier needs slots in the mix";
    if (plan.sweepEvery != 0 && plan.sweepEvery < 2) return "a sweep at most one week in two (or none)";
    if (plan.sweepEvery != 0 && (plan.sweepFrom < 1 || plan.sweepTo < plan.sweepFrom)) return "a sweep needs a rank range";
    if (!TR(w).at("focus").contains(plan.sweepFocus)) return "unknown focus " + plan.sweepFocus;
    ScoutPlan& p = w.teams.at(team).scoutPlan;
    p = plan;
    p.edited = true;
    w.log_tx(team, "scout_plan", "", "the scouting plan changed");
    return "";
}

int scout_capacity(const World& w, const Staff& s)
{
    const Json& W = TR(w).at("scoutWeek");
    return std::max(1, static_cast<int>(std::lround(W.value("playersBase", 2.0) + W.value("playersPerOrganisation", 0.25) * org(w, s))));
}

double scout_gain(const World& w, const Staff& s)
{
    const Json& W = TR(w).at("scoutWeek");
    return W.value("gainBase", 4.0) + W.value("gainPerOrganisation", 0.35) * org(w, s);
}

double access_factor(const World& w, const Player& p)
{
    const Json& A = TR(w).at("access");
    double f = 1.0;
    if (p.status == Status::DraftProspect) {
        if (p.international || p.bg.newToGame) f *= A.value("international", 0.5);
        else if (p.smallSchool) f *= A.value("smallSchool", 0.75);
        if (p.bg.junior || p.bg.convert) f *= A.value("shortCareer", 0.8);
        const auto it = w.files.find(p.id);
        if (p.bg.collegeInjury || (it != w.files.end() && it->second.medicalFlag)) f *= A.value("injured", 0.7);
    } else if (w.injured(p)) f *= A.value("injured", 0.7);
    return std::max(A.value("floor", 0.4), f);
}

std::vector<ScoutOption> scout_options(const World& w, const std::string& team, const ScoutJob& job)
{
    std::vector<ScoutOption> out;
    const auto tf = w.teams.find(team);
    std::set<std::string> groups;
    if (job.filters.contains("group")) groups.insert(job.filters.at("group").get<std::string>());
    for (const auto& id : job.players)
        if (const Player* p = w.player(id)) groups.insert(p->group);
    for (const Staff* s : team_scouts(w, team, job.prospects)) {
        ScoutOption o;
        o.staffId = s->id;
        o.name = s->name();
        o.role = s->role;
        o.capacity = scout_capacity(w, *s);
        if (tf != w.teams.end())
            if (auto q = tf->second.scoutQueue.find(s->id); q != tf->second.scoutQueue.end()) o.queued = static_cast<int>(q->second.size());
        const ScoutSkills k = scout_skills(w.sd, *s);
        int expert = 0;
        for (const auto& g : groups) expert += std::count(k.expertise.begin(), k.expertise.end(), g) > 0;
        const double judge = job.prospects ? (k.potential * 2 + k.athleticism + k.technique + k.mental) / 5.0 : (k.athleticism + k.technique + k.mental) / 3.0;
        o.fit = judge / 20.0 * 2.0 + (groups.empty() ? 0.0 : 2.0 * expert / static_cast<double>(groups.size())) - static_cast<double>(o.queued) / o.capacity * 0.5;
        const int items = job.type == "players" || job.type == "list" ? static_cast<int>(job.players.size()) : o.capacity * std::max(1, job.total);
        o.etaWeeks = (o.queued + items + o.capacity - 1) / o.capacity;
        out.push_back(o);
    }
    std::stable_sort(out.begin(), out.end(), [](const ScoutOption& a, const ScoutOption& b) { return a.fit > b.fit; });
    return out;
}

int create_scout_job(World& w, const std::string& team, ScoutJob job, std::string* error)
{
    auto fail = [&](const std::string& e) { if (error) *error = e; return 0; };
    static const std::set<std::string> types{"players", "list", "roster", "search", "region", "draft_part", "gems", "spring"};
    if (!w.teams.count(team)) return fail("no team " + team);
    if (!types.count(job.type)) return fail("unknown job type " + job.type);
    if (!TR(w).at("focus").contains(job.focus)) return fail("unknown focus " + job.focus);
    if (job.type == "players" || job.type == "list") {
        if (job.players.empty()) return fail("a " + job.type + " job needs players");
        std::vector<std::string> keep;
        for (const auto& id : job.players) {
            const Player* p = w.player(id);
            if (!p || p->status == Status::Retired) return fail("no player " + id);
            if (on_team(*p, team)) continue; // your own players are read by your coaches, not your scouts
            keep.push_back(id);
        }
        if (keep.empty()) return fail("those are your own players");
        job.players = keep;
        job.prospects = w.player(keep.front())->status == Status::DraftProspect;
        for (const auto& id : keep)
            if ((w.player(id)->status == Status::DraftProspect) != job.prospects) return fail("prospects or pros, not both in one job");
    } else if (job.type == "roster") {
        if (!w.teams.count(job.team) || job.team == team) return fail("pick another team's roster");
        job.prospects = false;
    } else if (job.type == "spring") { // #84: a pro scout on the spring league (its rosters, by playing time)
        if (spring_teams(w).empty()) return fail("there is no spring league");
        job.prospects = false;
    } else if (job.type == "search") {
        if (!job.filters.is_object()) return fail("a search needs filters");
        job.prospects = job.filters.value("prospects", true);
    } else {
        job.prospects = true;
        if (job.type == "draft_part" && (job.rankFrom < 1 || job.rankTo < job.rankFrom)) return fail("a part of the draft needs a rank range");
        if (job.type == "region" && job.region.empty()) return fail("a region needs a conference");
    }
    TeamFile& tf = w.teams.at(team);
    const Staff* s = nullptr;
    if (!job.scoutId.empty()) {
        s = staff_by(w, job.scoutId);
        if (!s || s->teamId != team || !scout_funded(w, *s)) return fail(job.scoutId + " is not one of your scouts");
        if (job.prospects ? !is_prospect_scout(*s) : s->role != "Pro scout") return fail(s->name() + " scouts " + (job.prospects ? "pros" : "prospects") + ", not " + (job.prospects ? "prospects" : "pros"));
    } else {
        const auto opts = scout_options(w, team, job);
        if (opts.empty()) return fail("no scout for this job");
        s = staff_by(w, opts.front().staffId); // Auto-assign
    }
    job.scoutId = s->id;
    job.id = tf.nextScoutJob++;
    job.created = w.today;
    if (job.label.empty()) {
        if (job.type == "roster") job.label = job.team + " roster";
        else if (job.type == "spring") job.label = "spring league";
        else if (job.type == "players") job.label = job.players.size() == 1 ? w.player(job.players.front())->name() : std::to_string(job.players.size()) + " players";
        else if (job.type == "list") job.label = "list (" + std::to_string(job.players.size()) + ")";
        else if (job.type == "draft_part") job.label = "draft ranks " + std::to_string(job.rankFrom) + "-" + std::to_string(job.rankTo);
        else if (job.type == "region") job.label = job.region;
        else job.label = job.type == "gems" ? "hidden gems" : "search";
    }
    auto& q = tf.scoutQueue[s->id];
    // Answers 3: the jobs you make yourself go ahead of the standing plan's
    auto at = q.end();
    if (!job.automatic)
        at = std::find_if(q.begin(), q.end(), [&](const ScoutQueueItem& it) { const ScoutJob* o = job_of(tf, it.job); return o && o->automatic; });
    std::vector<ScoutQueueItem> items;
    if (job.type == "players" || job.type == "list") {
        for (const auto& id : job.players) items.push_back({job.id, id});
        job.total = static_cast<int>(job.players.size());
    } else {
        job.total = job.type == "roster" || job.type == "spring" ? (org(w, *s) >= 12 ? 1 : 2) : std::max(1, job.total);
        for (int k = 0; k < job.total; ++k) items.push_back({job.id, ""});
    }
    q.insert(at, items.begin(), items.end());
    tf.scoutJobs.push_back(job);
    return job.id;
}

std::string reassign_player(World& w, const std::string& team, int jobId, const std::string& playerId, const std::string& scoutId)
{
    TeamFile& tf = w.teams.at(team);
    ScoutJob* job = job_of(tf, jobId);
    if (!job) return "no job " + std::to_string(jobId);
    const Staff* s = staff_by(w, scoutId);
    if (!s || s->teamId != team || (job->prospects ? !is_prospect_scout(*s) : s->role != "Pro scout")) return scoutId + " can't take it";
    bool moved = false;
    for (auto& [sid, q] : tf.scoutQueue)
        for (auto it = q.begin(); it != q.end();)
            if (it->job == jobId && it->playerId == playerId) { it = q.erase(it); moved = true; }
            else ++it;
    if (!moved) return playerId + " isn't waiting in that job";
    tf.scoutQueue[scoutId].push_back({jobId, playerId});
    return "";
}

// ------------------------------------------------------------------ the week

void roll_notes(World& w, const std::string& team, const Player& p, const ScoutSkills& sk)
{
    Known& k = known(w, team, p.id);
    const KeyedNoise kn{w.seed ^ Rng::hash("notes/" + team)};
    const std::string key = p.id + "/" + std::to_string(w.today / 7) + "/";
    const bool expert = std::find(sk.expertise.begin(), sk.expertise.end(), p.group) != sk.expertise.end();
    for (int i = 0; i < w.fog.note_count(); ++i) {
        const std::uint64_t bit = 1ULL << i;
        if (k.found & bit) continue;
        const NoteSpec ns = note_spec(w.fog, w.pd, p, i);
        const double tp = known_pct(w, team, p, ns.track);
        if (tp < ns.from) continue;
        if (ns.hit) {
            const double skill = ns.track == TrMedical ? 12.0 : ns.track == TrCharacter ? clampd(sk.character, 1, 20) : clampd(sk.mental + (expert ? w.fog.expertiseBonus : 0.0), 1, 20);
            // 100 % on its track: everything this scout can find is found (#36 section 2, "the 100 % payoff")
            const double scale = w.fog.tracks.at("unlocks").value("noteChanceScale", 1.0); // tuned: rolled at every look, not once
            if (tp >= 100 || kn.unit(key + std::to_string(i)) < tp / 100.0 * (0.5 + skill / 40.0) * scale) k.found |= bit;
        } else if (!(k.rolledWrong & bit)) {
            k.rolledWrong |= bit; // one roll per note: a wrong note now and then, more often the more he's been looked at
            const double skill = ns.track == TrMedical ? 12.0 : ns.track == TrCharacter ? clampd(sk.character, 1, 20) : clampd(sk.mental, 1, 20);
            if (kn.unit(key + "w" + std::to_string(i)) < w.fog.falseNoteChance * tp / 100.0 * (w.fog.skillHigh - skill / 20.0 * w.fog.skillSpan)) {
                k.found |= bit;
                k.wrong |= bit;
            }
        }
    }
}

void ai_scouting(World& w, const std::string& team)
{
    // the staff pop-up (Rob 2026-12-12): the director's auto-assign runs for your club only once you hand scouting over
    // (Auto-assign on does); left alone, your scouts work the jobs you give them
    if (staff_hold(w, team, "scouting")) return;
    TeamFile& tf = w.teams.at(team);
    const int week = w.today / 7;
    // college scouts and the director: deep on the targets, fundamental and light further down, a sweep now and then
    const ScoutPlan& plan = scout_plan(w, team);
    if (prospect_season(w) && plan.on) {
        const auto board = team_board_order(w, team);
        const std::size_t nt = plan.tiers.size();
        auto tier_of = [&](int r) { // the plan tier of board place r (nt = past the plan)
            int end = 0;
            for (std::size_t i = 0; i < nt; ++i) { end += plan.tiers[i].size; if (r < end) return i; }
            return nt;
        };
        std::set<std::string> queued;
        for (const auto& [sid, q] : tf.scoutQueue)
            for (const auto& it : q) queued.insert(it.playerId);
        int idx = 0;
        for (const Staff* s : team_scouts(w, team, true)) {
            ++idx;
            const int cap = scout_capacity(w, *s);
            auto& q = tf.scoutQueue[s->id];
            if (static_cast<int>(q.size()) >= cap) continue;
            const bool dpp = s->role == "Director of player personnel";
            if (!dpp && plan.sweepEvery > 0 && (week + idx) % plan.sweepEvery == 0) { // a week on a sweep: a part of the draft or hidden gems
                ScoutJob j;
                j.automatic = true;
                j.scoutId = s->id;
                j.focus = plan.sweepFocus; // a sweep is film work
                if ((week / 4 + idx) % 3 == 0) j.type = "gems";
                else {
                    j.type = "draft_part";
                    j.rankFrom = plan.sweepFrom;
                    j.rankTo = plan.sweepTo;
                }
                create_scout_job(w, team, j);
                continue;
            }
            const ScoutSkills k = scout_skills(w.sd, *s);
            std::vector<std::pair<double, std::string>> want; // (priority, player)
            for (int r = 0; r < static_cast<int>(board.size()); ++r) {
                const Player* p = board[static_cast<std::size_t>(r)];
                if (queued.count(p->id)) continue;
                const std::size_t tier = tier_of(r);
                if (tier >= nt || (dpp && tier > 0)) break; // the director works the top tier himself
                const double have = known_pct(w, team, *p, TrFootball);
                if (have >= plan.tiers[tier].to) continue;
                const bool expert = std::find(k.expertise.begin(), k.expertise.end(), p->group) != k.expertise.end();
                want.push_back({static_cast<double>(tier) * 1000 + r - (expert ? 25 : 0), p->id});
            }
            std::sort(want.begin(), want.end());
            // one job per tier, each with the tier's focus (the default: Full workup on the deep targets, Tape below);
            // the week's slots interleave the tiers by the plan's mix (2 deep : 2 fundamental : 1 light), so the
            // fundamental evaluation keeps moving while the targets go deep
            std::vector<ScoutJob> jobs(nt);
            std::vector<std::vector<std::string>> byTier(nt);
            for (std::size_t i = 0; i < nt; ++i) {
                jobs[i].type = "list";
                jobs[i].automatic = true;
                jobs[i].scoutId = s->id;
                jobs[i].focus = plan.tiers[i].focus;
            }
            for (const auto& [pr, id] : want) byTier[std::min(nt - 1, static_cast<std::size_t>(std::max(0, static_cast<int>(pr + 100) / 1000)))].push_back(id);
            std::vector<std::size_t> at(nt, 0);
            int room = cap - static_cast<int>(q.size());
            while (room > 0) {
                bool any = false;
                for (std::size_t tr = 0; tr < nt && room > 0; ++tr)
                    for (int k2 = 0; k2 < plan.tiers[tr].mix && room > 0 && at[tr] < byTier[tr].size(); ++k2) {
                        const std::string& id = byTier[tr][at[tr]++];
                        jobs[tr].players.push_back(id);
                        queued.insert(id);
                        --room;
                        any = true;
                    }
                if (!any) break;
            }
            for (auto& j : jobs)
                if (!j.players.empty()) create_scout_job(w, team, j);
        }
    }
    // pro scouts: in season the next opponents' rosters (team knowledge) and players at the team's thin groups
    for (const Staff* s : team_scouts(w, team, false)) {
        auto& q = tf.scoutQueue[s->id];
        const int cap = scout_capacity(w, *s);
        if (!q.empty()) continue;
        const bool season = !w.year.weekGames.empty() && w.today >= w.year.weekGames.front() - 14 && w.today <= w.year.weekGames.back();
        if (season && week % 2 == 0) {
            std::string opp; // the next opponent we have no fresh read on
            for (const auto& g : w.season.schedule.games)
                if (g.week >= 1 && g.week <= static_cast<int>(w.year.weekGames.size()) && w.year.weekGames[static_cast<std::size_t>(g.week - 1)] >= w.today &&
                    (g.home == team || g.away == team)) {
                    const std::string o = g.home == team ? g.away : g.home;
                    if (!tf.teamIntel.count(o) || w.today - tf.teamIntel.at(o) > 120) { opp = o; break; }
                }
            if (!opp.empty()) {
                ScoutJob j;
                j.type = "roster";
                j.team = opp;
                j.automatic = true;
                j.scoutId = s->id;
                create_scout_job(w, team, j);
                continue;
            }
        }
        // the thinnest group's possible additions (free agents and other teams' players), the least known first
        std::map<std::string, std::vector<double>> mine;
        for (const auto& p : w.st.players)
            if (on_team(p, team)) mine[p.group].push_back(believed(w, team, p).overall);
        std::string need;
        double worst = 1e9;
        for (auto& [g, v] : mine) {
            if (g == "ST") continue;
            std::sort(v.rbegin(), v.rend());
            const double top = v.empty() ? 0 : v.front();
            if (top < worst) { worst = top; need = g; }
        }
        std::vector<std::pair<double, std::string>> cands;
        for (const auto& p : w.st.players) {
            if (p.group != need || p.status == Status::DraftProspect || p.status == Status::Retired || on_team(p, team) || p.age > 31) continue;
            if (p.status != Status::FreeAgent && p.snapsLastSeason < 200) continue;
            const double have = known_pct(w, team, p, TrFootball);
            if (have >= 90) continue;
            cands.push_back({have - believed(w, team, p).overall * 0.5, p.id});
        }
        std::sort(cands.begin(), cands.end());
        ScoutJob j;
        j.type = "list";
        j.automatic = true;
        j.scoutId = s->id;
        for (const auto& [x, id] : cands) {
            if (static_cast<int>(j.players.size()) >= cap) break;
            j.players.push_back(id);
        }
        if (!j.players.empty()) create_scout_job(w, team, j);
    }
}

void scouting_week(World& w)
{
    for (const auto& t : w.L.teams) {
        const std::string& team = t.id;
        ai_scouting(w, team);
        TeamFile& tf = w.teams.at(team);
        for (const auto& s : w.st.staff) {
            if (s.teamId != team || !scout_funded(w, s)) continue; // a post the budget doesn't fund does no scouting
            auto& q = tf.scoutQueue[s.id];
            const int cap = scout_capacity(w, s);
            int used = 0;
            while (used < cap && !q.empty()) {
                const ScoutQueueItem it = q.front();
                ScoutJob* job = job_of(tf, it.job);
                if (!job || job->finished) { q.erase(q.begin()); continue; }
                if (it.playerId.empty()) {
                    if (used > 0) break; // a week on the job itself needs a fresh week
                    sweep(w, team, s, *job);
                    used = cap;
                } else {
                    const Player* p = w.player(it.playerId);
                    const bool gone = !p || p->status == Status::Retired || (job->prospects && p->status != Status::DraftProspect) || on_team(*p, team);
                    if (!gone) {
                        cover(w, team, s, *p, *job, 1.0);
                        ++used;
                    }
                }
                q.erase(q.begin());
                ++job->done;
            }
            tf.scoutOverloadWeeks[s.id] = static_cast<int>(q.size()) > 2 * cap ? tf.scoutOverloadWeeks[s.id] + 1 : 0;
        }
        // jobs with nothing left queued are finished; keep a season's worth
        std::set<int> open;
        for (const auto& [sid, q] : tf.scoutQueue)
            for (const auto& it : q) open.insert(it.job);
        for (auto& j : tf.scoutJobs)
            if (!open.count(j.id)) j.finished = true;
        tf.scoutJobs.erase(std::remove_if(tf.scoutJobs.begin(), tf.scoutJobs.end(), [&](const ScoutJob& j) { return j.finished && w.today - j.created > 120; }),
                           tf.scoutJobs.end());
    }
}

// ------------------------------------------------------------------ sources

void scouting_all_star(World& w)
{
    w.allStars.clear();
    std::vector<std::pair<int, std::string>> seniors;
    for (const Player* p : current_class(w))
        if (!p->bg.junior)
            if (const int r = consensus_rank(w, p->id); r > 0) seniors.push_back({r, p->id});
    std::sort(seniors.begin(), seniors.end());
    const int n = SRC(w).value("allStarAttendees", 110);
    for (int i = 0; i < n && i < static_cast<int>(seniors.size()); ++i) w.allStars.insert(seniors[static_cast<std::size_t>(i)].second);
    w.allStarUntil = w.today + 7;
    w.log_tx("", "event", "", "All-star week: " + std::to_string(w.allStars.size()) + " seniors on show");
}

namespace {

ScoutSkills director_skills(const World& w, const std::string& team)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Director of player personnel") return scout_skills(w.sd, s);
    return ScoutSkills{};
}

void lump(World& w, const std::string& team, const Player& p, const Json& g, const char* what)
{
    const std::array<double, 3> gain{g[0].get<double>(), g[1].get<double>(), g[2].get<double>()};
    const Known* before = known_of(w, team, p.id);
    const std::uint64_t had = before ? before->found : 0;
    knowledge_gain(w, team, p, gain);
    roll_notes(w, team, p, director_skills(w, team));
    std::vector<std::string> unlocked;
    const Known* k = known_of(w, team, p.id);
    for (int i = 0; k && i < w.fog.note_count(); ++i)
        if ((k->found >> i & 1ULL) && !(had >> i & 1ULL)) unlocked.push_back(note_spec(w.fog, w.pd, p, i).text);
    report(w, team, "", p.id, what, gain, unlocked);
}

} // namespace

void scouting_combine(World& w)
{
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "scouting")) { // the staff pop-up (Rob 2026-12-12): left alone, no interviews spent
            staff_ask(w, t.id, "scouting", "combine interviews: the top of your board, as it stands", "combine");
            continue;
        }
        scouting_combine_team(w, t.id);
    }
}

void scouting_combine_team(World& w, const std::string& team)
{
    const int invitees = SRC(w).value("combineInvitees", 300), n = SRC(w).value("interviewsPerTeam", 45);
    TeamFile& tf = w.teams.at(team);
    int used = 0;
    for (const Player* p : team_board_order(w, team)) {
        if (used >= n - tf.interviewsUsed) break;
        const int r = consensus_rank(w, p->id);
        if (r <= 0 || r > invitees) continue;
        lump(w, team, *p, SRC(w).at("interview"), "combine interview");
        ++used;
    }
    tf.interviewsUsed += used;
}

void scouting_pro_days(World& w)
{
    const int top = SRC(w).value("proDaysTop", 100);
    for (const auto& t : w.L.teams) {
        int k = 0;
        for (const Player* p : team_board_order(w, t.id)) {
            if (k++ >= top) break;
            lump(w, t.id, *p, SRC(w).at("proDay"), "pro day");
        }
        w.teams.at(t.id).proDaysAttended = k;
    }
}

void scouting_visits(World& w)
{
    for (const auto& t : w.L.teams) {
        if (staff_hold(w, t.id, "scouting")) { // the staff pop-up (Rob 2026-12-12): left alone, no visits spent
            staff_ask(w, t.id, "scouting", "top-30 visits: the top of your board whose character is still thin", "visits");
            continue;
        }
        scouting_visits_team(w, t.id);
    }
}

void scouting_visits_team(World& w, const std::string& team)
{
    const int n = SRC(w).value("visitsPerTeam", 30);
    TeamFile& tf = w.teams.at(team);
    int used = 0;
    const auto board = team_board_order(w, team);
    // the top of the board whose character is still thin first
    std::vector<std::pair<int, const Player*>> pick;
    for (int r = 0; r < static_cast<int>(board.size()) && r < 90; ++r) {
        const Player* p = board[static_cast<std::size_t>(r)];
        pick.push_back({r + (known_pct(w, team, *p, TrCharacter) >= 60 ? 60 : 0), p});
    }
    std::stable_sort(pick.begin(), pick.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    for (const auto& [x, p] : pick) {
        if (used >= n - tf.visitsUsed) break;
        lump(w, team, *p, SRC(w).at("visit"), "visit");
        known(w, team, p->id).physical = true; // your doctors examined him
        ++used;
    }
    tf.visitsUsed += used;
}

void scouting_after_game(World& w, const std::string& home, const std::string& away)
{
    const double share = SRC(w).value("gameStarterShare", 0.3);
    for (const auto& [me, them] : {std::pair<std::string, std::string>{home, away}, {away, home}})
        for (const auto& p : w.st.players) {
            if (p.teamId != them || !on_team(p, them)) continue;
            const auto f = w.files.find(p.id);
            const double s = f == w.files.end() ? 0.0 : f->second.lastGameShare;
            if (s <= 0) continue;
            const Json& g = SRC(w).at(s >= share ? "gameStarter" : "gameBit");
            knowledge_gain(w, me, p, {g[0].get<double>(), g[1].get<double>(), g[2].get<double>()});
        }
}

void scouting_fa_talk(World& w, const std::string& team, const std::string& playerId)
{
    const Player* p = w.player(playerId);
    if (!p || team.empty()) return;
    const Json& g = SRC(w).at("freeAgentTalks");
    knowledge_gain(w, team, *p, {g[0].get<double>(), g[1].get<double>(), g[2].get<double>()});
}

void scouting_new_class(World& w)
{
    for (auto& [id, tf] : w.teams) {
        tf.interviewsUsed = tf.visitsUsed = tf.proDaysAttended = 0;
        for (auto& [sid, q] : tf.scoutQueue)
            q.erase(std::remove_if(q.begin(), q.end(), [&](const ScoutQueueItem& it) {
                        const Player* p = it.playerId.empty() ? nullptr : w.player(it.playerId);
                        return p && p->status != Status::DraftProspect && !(p->status == Status::FreeAgent || p->status == Status::Roster);
                    }),
                    q.end());
    }
    w.allStars.clear();
}

// ------------------------------------------------------------------ advice and export

std::vector<SearchSuggestion> recommended_searches(const World& w, const std::string& team)
{
    std::vector<SearchSuggestion> out;
    std::map<std::string, std::vector<double>> byGroup;
    for (const auto& p : w.st.players)
        if (on_team(p, team) && p.status == Status::Roster) byGroup[p.group].push_back(believed(w, team, p).overall);
    const double starter = w.fog.roleVerdicts.size() >= 3 ? w.fog.roleVerdicts[2].first : 73;
    for (auto& [g, v] : byGroup) {
        if (g == "ST") continue;
        std::sort(v.rbegin(), v.rend());
        if (!v.empty() && v.front() < starter)
            out.push_back({"All your " + g + "s grade below Starter: search for " + g + "s?", Json{{"group", g}, {"prospects", false}, {"maxAge", 30}}});
    }
    for (const auto& p : w.st.players) {
        if (!on_team(p, team) || p.snapsLastSeason < 500) continue;
        const auto c = w.contracts.find(p.id);
        if (c != w.contracts.end() && c->second.last_real_season() <= w.year.season)
            out.push_back({p.name() + "'s contract ends this year: search for " + p.group + "s?", Json{{"group", p.group}, {"prospects", false}, {"maxAge", 29}}});
        const auto f = w.files.find(p.id);
        if (f != w.files.end() && f->second.injuryGames >= 6)
            out.push_back({p.name() + " is out " + std::to_string(f->second.injuryGames) + " games: search for " + p.group + "s?",
                           Json{{"group", p.group}, {"prospects", false}, {"freeAgent", true}}});
    }
    return out;
}

std::pair<int, std::string> next_unlock(const World& w, int track, double pct)
{
    const char* names[3] = {"football", "character", "medical"};
    for (const auto& x : TR(w).at("unlocks").at(names[track]))
        if (x[0].get<double>() > pct) return {x[0].get<int>(), x[1].get<std::string>()};
    return {-1, ""};
}

Json scouting_json(const World& w, const std::string& team)
{
    const TeamFile& tf = w.teams.at(team);
    auto r1 = [](double x) { return std::round(x * 10.0) / 10.0; };
    Json jobs = Json::array();
    for (const auto& j : tf.scoutJobs) {
        const Staff* s = staff_by(w, j.scoutId);
        jobs.push_back({{"id", j.id}, {"type", j.type}, {"focus", focus_label(w, j.focus)}, {"scout", s ? s->name() : ""}, {"label", j.label},
                        {"players", static_cast<int>(j.players.size())}, {"done", j.done}, {"total", j.total}, {"finished", j.finished}, {"automatic", j.automatic},
                        {"created", j.created}});
    }
    Json scouts = Json::array();
    for (const bool pro : {false, true})
        for (const Staff* s : team_scouts(w, team, !pro)) {
            const auto q = tf.scoutQueue.find(s->id);
            const int queued = q == tf.scoutQueue.end() ? 0 : static_cast<int>(q->second.size());
            const int cap = scout_capacity(w, *s);
            const auto ov = tf.scoutOverloadWeeks.find(s->id);
            scouts.push_back({{"id", s->id}, {"name", s->name()}, {"role", s->role}, {"capacity", cap}, {"gain", r1(scout_gain(w, *s))}, {"queued", queued},
                              {"etaWeeks", (queued + cap - 1) / cap}, {"overloadWeeks", ov == tf.scoutOverloadWeeks.end() ? 0 : ov->second},
                              {"expertise", s->expertise}});
        }
    Json rep = Json::array();
    for (const auto& l : tf.scoutReport)
        rep.push_back({{"scout", l.scoutId}, {"player", l.playerId}, {"job", l.jobLabel}, {"football", r1(l.gain[0])}, {"character", r1(l.gain[1])},
                       {"medical", r1(l.gain[2])}, {"unlocked", l.unlocked}});
    Json rec = Json::array();
    for (const auto& s : recommended_searches(w, team)) rec.push_back({{"reason", s.reason}, {"filters", s.filters}});
    Json intel = Json::object();
    for (const auto& [t, d] : tf.teamIntel) intel[t] = d;
    Json plan;
    {
        const ScoutPlan& P = tf.scoutPlan.tiers.empty() ? scout_plan_default(w) : tf.scoutPlan;
        Json tiers = Json::array();
        int from = 1;
        for (const auto& t : P.tiers) {
            tiers.push_back({{"name", t.name}, {"from", from}, {"to", from + t.size - 1}, {"aimPct", t.to}, {"focus", focus_label(w, t.focus)}, {"mix", t.mix}});
            from += t.size;
        }
        plan = {{"on", tf.scoutPlan.on}, {"edited", tf.scoutPlan.edited}, {"tiers", tiers}, {"sweepEvery", P.sweepEvery}, {"sweepRanks", {P.sweepFrom, P.sweepTo}},
                {"sweepFocus", focus_label(w, P.sweepFocus)}, {"fundedCollege", scouts_funded(w, team, true)}, {"fundedPro", scouts_funded(w, team, false)}};
    }
    return Json{{"plan", plan}, {"jobs", jobs}, {"scouts", scouts}, {"report", rep}, {"reportDay", tf.scoutReportDay}, {"recommended", rec}, {"teamIntel", intel},
                {"interviewsUsed", tf.interviewsUsed}, {"visitsUsed", tf.visitsUsed}, {"proDaysAttended", tf.proDaysAttended}};
}

} // namespace fmgmt
