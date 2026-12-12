// #71 one person page (group 8 M4). See person_page.h. Reads only; every slot comes from a system that holds it.
#include "footballmgmt/agency.h"
#include "footballmgmt/analytics.h"
#include "footballmgmt/eras.h"
#include "footballmgmt/measurables.h"
#include "footballmgmt/person_page.h"

#include <cstdio>

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/agents.h"
#include "footballmgmt/contract_grades.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/escalation.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/hall_of_fame.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/legacy.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/camp_theme.h"
#include "footballmgmt/progression.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/room.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/tendencies.h"

namespace fmgmt {

namespace {

const char* kGM = "General manager";

std::string owner_team(const std::string& id) { return id.rfind("owner:", 0) == 0 ? id.substr(6) : std::string(); }
bool is_team(const World& w, const std::string& t)
{
    for (const auto& x : w.L.teams)
        if (x.id == t) return true;
    return false;
}
const Agent* agent_of_id(const World& w, const std::string& id) { return agent_by_id(w, id); }

int season_now(const World& w) { return w.year.season; }
double money_m(Money m) { return round1(static_cast<double>(m) / 1e6); }

// ---- shared reads

// A player's team as a word: his club, or his status.
std::string player_place(const Player& p)
{
    if (!p.teamId.empty() && p.status != Status::FreeAgent && p.status != Status::DraftProspect) return p.teamId;
    if (p.status == Status::DraftProspect) return "Draft prospect";
    return "Free agent";
}
bool own_player(const Player& p, const std::string& viewer) { return !viewer.empty() && p.teamId == viewer && p.status != Status::FreeAgent && p.status != Status::DraftProspect; }
bool own_staff(const Staff& s, const std::string& viewer) { return !viewer.empty() && s.teamId == viewer; }

// The viewer's decision maker: you on your club, its GM elsewhere ("" for the public view).
std::string viewer_dm(const World& w, const std::string& viewer) { return viewer.empty() || !is_team(w, viewer) ? std::string() : decision_maker(w, viewer); }

// His tie with the viewer's decision maker (#5's words), "None" if they've never dealt.
OJson tie_with_viewer(const World& w, const std::string& id, const std::string& viewer)
{
    const std::string dm = viewer_dm(w, viewer);
    if (dm.empty() || dm == id) return {{"word", "None"}};
    const bool any = w.ties.count(id + "|" + dm) || w.ties.count(dm + "|" + id) || (!viewer.empty() && w.ties.count(id + "|" + person_team(viewer)));
    if (!any) return {{"word", "None"}};
    OJson reasons = OJson::array();
    for (const std::string& who : {dm, person_team(viewer)})
        if (const auto it = w.ties.find(id + "|" + who); it != w.ties.end()) {
            for (const auto& r : it->second.lasting) reasons.push_back(r.cause);
            if (!reasons.empty()) break;
        }
    return {{"word", tie_word(w, tie_score(w, id, dm))}, {"reasons", reasons}};
}

// His strongest ties with anyone (the stored relationships, both ways), strongest first.
// Is this person one of the viewer's own (his club's players and staff, or its decision maker)?
bool viewer_side(const World& w, const std::string& id, const std::string& viewer)
{
    if (viewer.empty()) return false;
    if (id == viewer_dm(w, viewer)) return true;
    if (const Player* p = w.player(id)) return own_player(*p, viewer);
    if (const Staff* s = find_staff(w, id)) return own_staff(*s, viewer);
    return false;
}

// His strongest ties (the stored relationships, both ways, memories once each), strongest first. The fog: your own
// people show every tie, a teammate's in your staff's read (#5's staff_tie_word); anyone else shows only his ties
// with your people (you can't see inside another club's room).
OJson ties_of(const World& w, const std::string& id, std::size_t n, const std::string& viewer)
{
    struct T { std::string other; double score = 0; std::vector<std::string> why; };
    std::map<std::string, T> best;
    const bool mine = viewer_side(w, id, viewer);
    const std::string pre = id + "|", post = "|" + id;
    for (const auto& [key, tie] : w.ties) {
        std::string other;
        if (key.rfind(pre, 0) == 0) other = key.substr(pre.size());
        else if (key.size() > post.size() && key.compare(key.size() - post.size(), std::string::npos, post) == 0) other = key.substr(0, key.size() - post.size());
        else continue;
        if (other.rfind("team:", 0) == 0) continue;
        if (!mine && !viewer_side(w, other, viewer)) continue;
        T& t = best[other];
        t.other = other;
        t.score = tie_score(w, id, other);
        for (const auto& r : tie.lasting)
            if (!std::count(t.why.begin(), t.why.end(), r.cause)) t.why.push_back(r.cause);
    }
    std::vector<T> v;
    for (auto& [k, t] : best)
        if (std::fabs(t.score) >= 15 || !t.why.empty()) v.push_back(t);
    std::stable_sort(v.begin(), v.end(), [](const T& a, const T& b) { return std::fabs(a.score) > std::fabs(b.score); });
    OJson out = OJson::array();
    for (const auto& t : v) {
        if (out.size() >= n) break;
        const bool mates = mine && viewer_side(w, t.other, viewer) && t.other != viewer_dm(w, viewer);
        out.push_back({{"other", t.other}, {"word", mates ? staff_tie_word(w, viewer, id, t.other) : tie_word(w, t.score)}, {"memories", t.why}});
    }
    return out;
}

// News, rumours and stories that name him, newest first.
OJson media_about(const World& w, const std::string& id, std::size_t n)
{
    struct M { int day; std::string kind, text; };
    std::vector<M> v;
    for (const auto& x : w.news)
        if (x.playerId == id) v.push_back({x.day, "news", x.headline});
    for (const auto& x : w.rumours)
        if (x.playerId == id) v.push_back({x.day, "rumour", x.text + (x.word.empty() ? "" : " (" + x.word + ")")});
    for (const auto& x : w.stories)
        if (std::count(x.people.begin(), x.people.end(), id)) v.push_back({x.day, "story", x.kind});
    std::stable_sort(v.begin(), v.end(), [](const M& a, const M& b) { return a.day > b.day; });
    OJson out = OJson::array();
    for (const auto& m : v) {
        if (out.size() >= n) break;
        out.push_back({{"date", iso_date(m.day)}, {"kind", m.kind}, {"text", m.text}});
    }
    return out;
}

// His transactions (signings, trades, releases...), newest first.
OJson transactions_of(const World& w, const std::string& id, std::size_t n)
{
    OJson out = OJson::array();
    for (auto it = w.log.rbegin(); it != w.log.rend() && out.size() < n; ++it)
        if (it->playerId == id) out.push_back({{"date", iso_date(it->day)}, {"team", it->teamId}, {"kind", it->kind}, {"detail", it->detail}});
    return out;
}

OJson jobs_json(const std::vector<CareerJob>& jobs)
{
    OJson out = OJson::array();
    for (const auto& j : jobs) out.push_back({{"from", j.from}, {"to", j.to}, {"team", j.team}, {"place", j.place}, {"role", j.role}, {"note", j.note}});
    return out;
}

// A player's seasons in the league as job rows (one per stint at a club).
std::vector<CareerJob> playing_jobs(const World& w, const std::string& id, const std::string& group)
{
    std::vector<CareerJob> v;
    const auto f = w.files.find(id);
    if (f == w.files.end()) return v;
    for (const auto& s : f->second.seasons) {
        if (!v.empty() && v.back().team == s.teamId && v.back().to == s.season - 1) { v.back().to = s.season; continue; }
        v.push_back({s.season, s.season, s.teamId, "Player (" + group + ")", s.teamId.empty() ? "out of the league" : "", ""}); // as the staff loop writes it
    }
    return v;
}

// A player's season lines and honours (his file survives his retirement).
OJson season_rows(const World& w, const std::string& id)
{
    OJson rows = OJson::array();
    const auto f = w.files.find(id);
    if (f == w.files.end()) return rows;
    for (const auto& s : f->second.seasons)
        rows.push_back({{"season", s.season}, {"team", s.teamId}, {"games", s.gamesActive}, {"starts", s.gamesStarted}, {"snaps", round1(s.snaps)},
                        {"proBowl", s.proBowl > 0}, {"allPro", s.allPro > 0}});
    return rows;
}

OJson awards_of(const World& w, const std::string& id)
{
    OJson out = OJson::array();
    if (const auto f = w.files.find(id); f != w.files.end())
        for (const auto& s : f->second.seasons) {
            if (s.allPro > 0) out.push_back(std::to_string(s.season) + " All-Pro");
            else if (s.proBowl > 0) out.push_back(std::to_string(s.season) + " Pro Bowl");
        }
    for (const auto& [season, who] : w.execOfYear)
        if (who == id) out.push_back(std::to_string(season) + " Executive of the Year");
    return out;
}

// ---- players

// The grade line: his own club sees numbers (overall, the potential band); others read him through their knowledge.
OJson player_grade(const World& w, const Player& p, const std::string& viewer)
{
    if (own_player(p, viewer) || viewer.empty() || !is_team(w, viewer)) {
        if (own_player(p, viewer)) { // #25 on screen (Rob 2026-12-12): bands, one number once exact
            const auto o = own_overall_range(w, viewer, p), q = own_potential_range(w, viewer, p);
            const auto val = [](std::pair<int, int> r) { return r.first == r.second ? OJson(r.first) : OJson(range_text(r)); };
            return {{"overall", val(o)}, {"potential", val(q)}, {"exact", o.first == o.second}};
        }
        return {{"overall", OJson()}, {"words", "Public: " + p.bestRole}};
    }
    const Belief b = believed(w, viewer, p);
    const auto band = [&](double v, double sd) {
        const int lo = static_cast<int>(std::lround(v - sd)), hi = static_cast<int>(std::lround(v + sd));
        return letter_range(w.fog, lo, hi);
    };
    return {{"overall", band(b.overall, b.overallSd)}, {"potential", band(b.potential, b.potentialSd)}, {"exact", false}};
}

std::string player_personality(const World& w, const Player& p, const std::string& viewer)
{
    if (own_player(p, viewer)) return p.personalityArchetype;
    if (viewer.empty() || !is_team(w, viewer)) return "Not known";
    return known_pct(w, viewer, p, TrCharacter) >= 50 ? p.personalityArchetype : "Not known";
}

// The notes the viewer's people have found (#35's traits as words, through the fog).
OJson player_notes(const World& w, const Player& p, const std::string& viewer)
{
    OJson out = OJson::array();
    if (viewer.empty()) return out;
    const Known* k = known_of(w, viewer, p.id);
    if (!k) return out;
    for (int i = 0; i < w.fog.note_count() && i < 64; ++i)
        if (k->found & (std::uint64_t{1} << i)) {
            const NoteSpec n = note_spec(w.fog, w.pd, p, i);
            if (!n.text.empty()) out.push_back(n.text);
        }
    return out;
}

OJson player_contract(const World& w, const Player& p)
{
    const auto it = w.contracts.find(p.id);
    if (it == w.contracts.end()) return OJson::object();
    const Contract& c = it->second;
    const int left = std::max(0, c.last_real_season() - season_now(w) + 1);
    return {{"capHitM", money_m(cap_hit(w, c, season_now(w)))}, {"apyM", money_m(c.apy())}, {"years", left}, {"through", c.last_real_season()},
            {"kind", c.kind}, {"noTrade", c.noTrade}};
}

OJson player_flags(const World& w, const Player& p, const std::string& viewer)
{
    OJson f = OJson::array();
    const auto fi = w.files.find(p.id);
    if (fi != w.files.end()) {
        if (fi->second.injuryGames > 0 || !fi->second.injuryPart.empty()) f.push_back("Injured");
        if (fi->second.tradeRequested) f.push_back("Wants a trade");
    }
    if (const auto c = w.contracts.find(p.id); c != w.contracts.end() && c->second.last_real_season() == season_now(w)) f.push_back("Expiring");
    if (own_player(p, viewer)) {
        const std::string pw = pressure_word(w, viewer, p);
        if (pw != "Settled") f.push_back("Unrest: " + pw); // Frustrated / Close to speaking out (audit F10: it checked words pressure_word never says)
    }
    return f;
}

OJson player_actions(const World& w, const Player& p, const std::string& viewer)
{
    OJson a = OJson::array({"Shortlist", "Follow", "Compare"});
    if (own_player(p, viewer)) {
        a.push_back("Extend");
        a.push_back("Release");
        a.push_back("Trade");
    } else if (p.status == Status::FreeAgent) a.push_back("Offer");
    else if (p.status == Status::DraftProspect) a.push_back("Scout");
    else a.push_back("Trade for");
    (void)w;
    return a;
}

// ---- staff

// The grade line: your own staff a number for his job, everyone else the quality word (09 6b); GMs their reputation.
OJson staff_grade(const World& w, const Staff& s, const std::string& viewer)
{
    if (s.role == kGM) return {{"reputation", reputation_word(w, s.reputation)}};
    const double fit = s.roleFit.count(s.role) ? s.roleFit.at(s.role) : 0.0;
    if (own_staff(s, viewer)) return {{"fit", round1(fit)}, {"reputation", reputation_word(w, s.reputation)}, {"exact", true}};
    return {{"verdict", label_for(w, "quality", perceived_fit(w, s, s.role), "1-20")}, {"reputation", reputation_word(w, s.reputation)}, {"exact", false}};
}

OJson staff_contract(const World& w, const Staff& s, const std::string& viewer)
{
    if (s.teamId.empty()) return OJson::object();
    OJson c = {{"through", s.contractEnd}};
    if (own_staff(s, viewer)) c["salaryM"] = money_m(s.salary);
    (void)w;
    return c;
}

bool on_hot_seat(const World& w, const Staff& s)
{
    for (auto it = w.stories.rbegin(); it != w.stories.rend(); ++it) {
        if (it->day < w.year.start) break;
        if (it->kind == "hot_seat" && std::count(it->people.begin(), it->people.end(), s.id)) return true;
    }
    return false;
}

OJson staff_flags(const World& w, const Staff& s, const std::string& viewer)
{
    OJson f = OJson::array();
    if (hot_candidate(w, s)) f.push_back("Hot candidate");
    if (open_to_interviews(w, s)) f.push_back("Open to interviews");
    if (own_staff(s, viewer) && is_coach_role(w, s.role) && load_word(w, s) == "Overloaded") f.push_back("Burnout risk");
    if (on_hot_seat(w, s)) f.push_back("On the hot seat");
    if (s.contractEnd == season_now(w) && !s.teamId.empty()) f.push_back("Expiring");
    if (s.leaving) f.push_back("Leaving");
    if (s.interimSeat) f.push_back("Interim");
    return f;
}

OJson staff_actions(const World& w, const Staff& s, const std::string& viewer)
{
    OJson a = OJson::array({"Shortlist", "Follow", "Compare"});
    if (own_staff(s, viewer)) {
        a.push_back("Extend");
        a.push_back("Promote");
        a.push_back("Fire");
    } else if (s.teamId.empty()) a.push_back("Offer");
    else if (hot_candidate(w, s) || open_to_interviews(w, s)) a.push_back("Interview");
    return a;
}

// M1 (fog on every screen): another club's man is known as his make-up is (staff_personality): your own staff and
// a man you have dealt with (a tie); else only his reputation and the market's word (the verdict line).
bool staff_known(const World& w, const Staff& s, const std::string& viewer)
{
    return viewer.empty() || own_staff(s, viewer) || tie_with_viewer(w, s.id, viewer).value("word", std::string("None")) != "None";
}

// Ratings by group: numbers for your own staff, the quality word for a man you know; nothing for the rest.
OJson staff_ratings(const World& w, const Staff& s, const std::string& viewer)
{
    OJson out = OJson::object();
    if (!staff_known(w, s, viewer)) return out;
    const bool own = own_staff(s, viewer);
    for (std::size_t i = 0; i < w.sd.ratings.size() && i < s.ratings.size(); ++i) {
        const auto& d = w.sd.ratings[i];
        out[d.groupLabel][d.label] = own ? OJson(s.ratings[i]) : OJson(label_for(w, "quality", s.ratings[i], "1-20"));
    }
    return out;
}

// The fog (Rob 2026-12-06): his make-up is known at his own club and to a decision maker who has dealt with him; else
// "Not known" (the debug view has the truth).
std::string staff_personality(const World& w, const Staff& s, const std::string& viewer)
{
    if (s.personality.empty()) return "Not known";
    if (!own_staff(s, viewer) && tie_with_viewer(w, s.id, viewer).value("word", std::string("None")) == "None") return "Not known";
    return derive_personality(w.pd, s.personality);
}

// ---- jobs

struct Job { std::string kind, title, team; };

std::vector<Job> jobs_of(const World& w, const std::string& id)
{
    std::vector<Job> v;
    const std::string kind = person_kind(w, id);
    if (kind == "player") {
        const Player* p = w.player(id);
        v.push_back({"player", p->position.empty() ? p->group : p->position, p->teamId});
    } else if (kind == "staff") {
        const Staff* s = find_staff(w, id);
        if (s->role == kGM) v.push_back({"gm", s->role, s->teamId});
        else if (is_coach_role(w, s->role)) v.push_back({"coach", s->role, s->teamId});
        else v.push_back({"staff", s->role, s->teamId});
        // a second job: the head coach who calls his side's plays; a director acting as the club's interim GM
        if (s->role == "Head coach" && !s->teamId.empty()) {
            for (bool off : {true, false})
                if (const Staff* c = play_caller(w, s->teamId, off); c && c->id == s->id) v.push_back({"coach", off ? "Offensive play caller" : "Defensive play caller", s->teamId});
        }
        if (s->role != kGM && !s->teamId.empty())
            if (const SeatSearch* q = seat_search_of(w, s->teamId); q && q->interim == s->id && q->stage < 4) v.push_back({"gm", "Interim general manager", s->teamId});
    } else if (kind == "you") v.push_back({"you", "President of Football Operations", w.you.team});
    else if (kind == "agent") v.push_back({"agent", "Agent", ""});
    else if (kind == "owner") v.push_back({"owner", "Owner", owner_team(id)});
    return v;
}

std::vector<std::string> tabs_for(const std::string& job)
{
    if (job == "player") return {"development", "stats", "contract"};
    if (job == "coach") return {"duties", "staff_development"};
    if (job == "staff") return {"assignments", "staff_development"};
    if (job == "gm") return {"philosophy", "deals", "resume", "legacy"};
    if (job == "you") return {"philosophy", "deals", "resume", "job_market", "legacy"};
    if (job == "agent") return {"clients"};
    if (job == "owner") return {"standing"};
    return {};
}

const char* tab_title(const std::string& t)
{
    static const std::map<std::string, const char*> m = {
        {"profile", "Profile"}, {"personality", "Personality and relationships"}, {"career", "Career and history"}, {"reports", "Reports"},
        {"development", "Development and health"}, {"stats", "Stats"}, {"contract", "Contract"}, {"duties", "Duties and workload"},
        {"staff_development", "Development"}, {"assignments", "Assignments"}, {"philosophy", "Philosophy"}, {"deals", "Deals"},
        {"resume", "Resume"}, {"job_market", "Job market"}, {"clients", "Clients and deals"}, {"standing", "Standing and goals"}, {"legacy", "Legacy"}};
    const auto it = m.find(t);
    return it == m.end() ? "?" : it->second;
}

// ---- tab bodies

OJson philosophy_tab(const World& w, const std::string& gmId, const std::string& viewer)
{
    const auto it = w.gmPhilosophy.find(gmId);
    if (it == w.gmPhilosophy.end()) return {{"note", "No philosophy on record"}};
    const Philosophy& ph = it->second;
    // the fog: another club's GM shows his labels once his record does, never his scales or drift
    const Staff* g = find_staff(w, gmId);
    const bool own = (g && own_staff(*g, viewer)) || (!viewer.empty() && viewer_dm(w, viewer) == gmId);
    if (!own) {
        if (!philosophy_seen(w, gmId, viewer)) return {{"note", "Not known yet: too few deals on his record"}, {"background", ph.background}, {"mentor", ph.mentor}};
        return {{"labels", ph.labels}, {"theme", ph.theme}, {"background", ph.background}, {"mentor", ph.mentor}, {"note", "What his record shows"}};
    }
    OJson scales = OJson::object();
    for (const auto& [k, v] : ph.scale) scales[k] = scale_word(w, k, v);
    return {{"labels", ph.labels}, {"theme", ph.theme}, {"scales", scales}, {"background", ph.background}, {"mentor", ph.mentor}, {"drift", ph.driftLog}};
}

OJson deals_tab(const World& w, const std::string& gmId)
{
    const GmRecord r = gm_record(w, gmId);
    OJson rows = OJson::array();
    for (auto it = w.deals.rbegin(); it != w.deals.rend() && rows.size() < 20; ++it)
        if (it->gm == gmId)
            rows.push_back({{"season", it->season}, {"team", it->team}, {"kind", it->kind}, {"player", it->playerId}, {"apyM", money_m(it->apy)},
                            {"running", it->running}, {"final", it->final_}});
    return {{"deals", r.deals}, {"graded", r.finals}, {"bigHitRate", round1(r.bigHitRate * 100)}, {"recent", rows}};
}

OJson duties_tab(const World& w, const Staff& s, const std::string& viewer)
{
    OJson d = {{"duties", duties_of(w, s)}, {"load", load_word(w, s)}};
    if (own_staff(s, viewer)) {
        d["loadPct"] = round1(100.0 * coach_load(w, s) / std::max(0.01, coach_capacity(w, s)));
        OJson tends = OJson::array();
        for (const auto& k : w.dir.cached("players/tendencies.json").at("coaches").at("read")) {
            const std::string key = k.get<std::string>();
            tends.push_back({{"key", key}, {"word", coach_tendency_word(w, key, coach_tendency(w, &s, key))}});
        }
        d["tendencies"] = tends;
    }
    return d;
}

OJson staff_dev_tab(const World& w, const Staff& s, const std::string& viewer)
{
    OJson clinics = OJson::array();
    for (const auto& c : s.clinics) clinics.push_back({{"season", c.season}, {"kind", c.kind}, {"target", c.target}});
    OJson d = {{"ratings", staff_ratings(w, s, viewer)}, {"clinics", clinics}};
    if (own_staff(s, viewer)) {
        OJson g = OJson::object();
        for (const auto& [k, v] : s.groups) g[k] = round1(v);
        d["groups"] = g;
        d["potential"] = s.potential;
    }
    return d;
}

OJson assignments_tab(const World& w, const Staff& s, const std::string& viewer)
{
    OJson jobs = OJson::array();
    if (own_staff(s, viewer) && w.teams.count(s.teamId))
        for (const auto& j : w.teams.at(s.teamId).scoutJobs)
            if (j.scoutId == s.id) jobs.push_back({{"type", j.type}, {"label", j.label}, {"focus", j.focus}, {"players", j.players.size()}});
    return {{"expertise", s.expertise}, {"scoutGrade", s.scoutGrade}, {"jobs", jobs}};
}

OJson owner_tab(const World& w, const std::string& team, const std::string& viewer)
{
    if (viewer.empty() || viewer != team || !w.teams.count(team)) return {{"note", "Only his own club's owner shows his standing"}};
    const OwnerState& o = w.teams.at(team).owner;
    OJson lines = OJson::array();
    for (const auto& l : o.lines) lines.push_back({{"date", iso_date(l.day)}, {"area", l.area}, {"text", l.text}});
    // #15: the five areas, the expectation, this season's goals with progress (culture goals marked)
    OJson v = OJson::parse(owner_view(w, team).dump());
    for (auto& a : v["areas"]) a.erase("score"); // M1 (#24: words, never a number): each area shows its label and trend
    return {{"standing", standing_label(w, o.standing)}, {"trend", standing_trend(w, team)}, {"areas", v["areas"]}, {"expectation", v["expectation"]},
            {"goals", v["goals"]}, {"lastGoals", v["lastGoals"]}, {"vision", o.vision.label}, {"lines", lines}};
}

OJson clients_tab(const World& w, const std::string& agentId)
{
    OJson out = OJson::array();
    for (const auto& [pid, aid] : w.agentOf)
        if (aid == agentId)
            if (const Player* p = w.player(pid)) {
                const auto c = w.contracts.find(pid);
                out.push_back({{"player", pid}, {"name", p->name()}, {"team", player_place(*p)}, {"apyM", c == w.contracts.end() ? 0.0 : money_m(c->second.apy())}});
            }
    return out;
}

OJson job_market_tab(const World& w)
{
    OJson openings = OJson::array();
    for (const auto& t : job_openings(w)) openings.push_back(t);
    OJson offers = OJson::array(), interviews = OJson::array();
    for (const auto& o : w.seatOffers)
        if (o.state == "open") offers.push_back({{"team", o.team}, {"years", o.years}, {"askM", money_m(o.ask)}, {"deadline", iso_date(o.deadline)}});
    for (const auto& iv : w.youInterviews)
        if (!iv.done) interviews.push_back({{"team", iv.team}, {"stage", iv.stage}, {"deadline", iso_date(iv.deadline)}});
    return {{"status", w.you.team.empty() ? "Out of work" : "Employed"}, {"openings", openings}, {"offers", offers}, {"interviews", interviews}};
}

// The player's development and health tab.
OJson player_dev_tab(const World& w, const Player& p, const std::string& viewer)
{
    OJson d = OJson::object();
    if (own_player(p, viewer)) d["development"] = development_label(w.pd, w.gen.prog, p);
    const auto f = w.files.find(p.id);
    if (f != w.files.end()) {
        const PlayerFile& pf = f->second;
        if (!pf.injuryPart.empty() || pf.injuryGames > 0) d["injury"] = {{"part", pf.injuryPart}, {"type", pf.injuryType}, {"tier", pf.injuryTier}, {"games", pf.injuryGames}};
        if (own_player(p, viewer) && !pf.devSources.empty()) {
            OJson src = OJson::object();
            for (const auto& [k, v] : pf.devSources) src[k] = round1(v);
            d["sources"] = src;
        }
    }
    // #133 the Training tab's facts (your own players)
    if (own_player(p, viewer) && w.teams.count(p.teamId)) d["training"] = OJson::parse(training_tab(w, p.teamId, p).dump());
    // the doctor's latest designation (#94; published for every team)
    if (w.teams.count(p.teamId) && !w.teams.at(p.teamId).injuryReports.empty())
        for (const auto& l : w.teams.at(p.teamId).injuryReports.back().lines)
            if (l.playerId == p.id) d["designation"] = {{"designation", l.designation}, {"timeline", l.timeline}, {"note", l.note}};
    return d;
}

// ---- the header

OJson header_of(const World& w, const std::string& id, const std::string& viewer)
{
    const std::string kind = person_kind(w, id);
    OJson h = {{"id", id}, {"kind", kind}};
    if (kind == "player") {
        const Player& p = *w.player(id);
        h["name"] = p.name();
        h["age"] = p.age;
        h["team"] = player_place(p);
        h["position"] = p.position;
        h["roleLine"] = p.bestRole + (p.archetype.empty() ? "" : " · " + p.archetype);
        h["personality"] = player_personality(w, p, viewer);
        h["tie"] = tie_with_viewer(w, id, viewer);
        h["grade"] = player_grade(w, p, viewer);
        h["contract"] = player_contract(w, p);
        h["flags"] = player_flags(w, p, viewer);
        h["actions"] = player_actions(w, p, viewer);
    } else if (kind == "staff") {
        const Staff& s = *find_staff(w, id);
        h["name"] = s.name();
        h["age"] = s.age;
        h["team"] = s.teamId.empty() ? "Unemployed" : s.teamId;
        std::string line = s.role;
        if (const auto it = w.gmPhilosophy.find(s.id); it != w.gmPhilosophy.end() && !it->second.theme.empty() && philosophy_seen(w, s.id, viewer)) line += " · " + it->second.theme;
        h["roleLine"] = line;
        h["personality"] = staff_personality(w, s, viewer);
        h["tie"] = tie_with_viewer(w, id, viewer);
        h["grade"] = staff_grade(w, s, viewer);
        h["contract"] = staff_contract(w, s, viewer);
        h["flags"] = staff_flags(w, s, viewer);
        h["actions"] = staff_actions(w, s, viewer);
    } else if (kind == "you") {
        const You& y = w.you;
        h["name"] = y.name;
        h["team"] = y.retired ? "Retired" : y.team.empty() ? "Unemployed" : y.team;
        h["roleLine"] = "President of Football Operations" + std::string(y.background.empty() ? "" : " · " + y.background);
        h["tie"] = {{"word", "None"}};
        h["grade"] = {{"reputation", reputation_word(w, y.reputation)}};
        h["contract"] = y.team.empty() ? OJson::object() : OJson{{"salaryM", money_m(y.salary)}, {"through", y.contractEnd}};
        OJson f = OJson::array();
        if (y.team.empty() && !y.retired) f.push_back("Out of work");
        h["flags"] = f;
        h["actions"] = OJson::array();
    } else if (kind == "agent") {
        const Agent& a = *agent_of_id(w, id);
        h["name"] = a.name();
        h["age"] = a.age;
        h["team"] = a.retired ? "Retired" : a.agency.empty() ? "Independent" : a.agency;
        h["roleLine"] = "Agent · " + agent_style_of(w, a);
        h["personality"] = a.personality.empty() ? std::string("Not known") : derive_personality(w.pd, a.personality);
        h["tie"] = tie_with_viewer(w, id, viewer);
        h["flags"] = a.hardliner ? OJson::array({"Hardliner"}) : OJson::array();
        h["actions"] = OJson::array({"Follow"});
    } else if (kind == "owner") {
        const std::string team = owner_team(id);
        h["name"] = "Owner of " + team;
        h["team"] = team;
        h["roleLine"] = "Owner";
        // the scale words his GM has read (fogged by time known); other clubs' owners aren't known
        if (viewer == team) {
            OJson words = OJson::array();
            for (const auto& s : w.ownerData.at("scales")) {
                const std::string word = owner_scale_word(w, team, s.get<std::string>(), true); // #15 section 7 / #24
                if (word != "Balanced") words.push_back(word);                                   // his clear leanings only
            }
            h["personality"] = words;
        } else
            h["personality"] = "Not known";
        h["tie"] = tie_with_viewer(w, id, viewer);
        h["flags"] = OJson::array();
        h["actions"] = OJson::array({"Follow"});
    } else if (kind == "retired") {
        const RetiredPerson& r = *retired_person(w, id);
        h["name"] = r.name();
        h["age"] = r.age + (season_now(w) - r.season);
        h["team"] = "Retired";
        h["roleLine"] = r.kind == "player" ? "Former player · " + r.position : "Former " + r.role;
        h["personality"] = r.personality;
        h["tie"] = tie_with_viewer(w, id, viewer);
        h["flags"] = OJson::array();
        h["actions"] = OJson::array({"Follow"});
    }
    return h;
}

// ---- the shared tabs

OJson profile_tab(const World& w, const std::string& id, const std::string& viewer)
{
    const std::string kind = person_kind(w, id);
    OJson t = OJson::object();
    if (kind == "player") {
        const Player& p = *w.player(id);
        t["verdict"] = own_player(p, viewer) ? development_label(w.pd, w.gen.prog, p) : std::string();
        t["notes"] = player_notes(w, p, viewer);
        // #184 7, 18, 21, 23, 28, 33, 37, 43, 47, 91, 94: the body and the drills (workout readings; your own exact)
        const Measurables ms = measurables(w, p, viewer);
        t["body"] = measurables_json(w, p, viewer);
        if (own_player(p, viewer)) {
            // ratings by group, his best role's key ratings bold; role fit for every role of his group
            const RoleDef& role = w.pd.role(p.bestRole);
            std::set<int> key;
            for (const auto& [i, wgt] : role.weights) if (wgt >= 0.08 * std::max(0.01, role.weightSum)) key.insert(i);
            OJson groups = OJson::object();
            std::vector<std::pair<double, std::string>> ranked;
            for (std::size_t i = 0; i < w.pd.ratings.size() && i < p.ratings.size(); ++i) {
                const auto& d = w.pd.ratings[i];
                OJson row = {{"label", d.label}, {"value", p.rating_i(static_cast<int>(i))}, {"key", key.count(static_cast<int>(i)) > 0}};
                char dr[32] = "";
                if (d.key == "speed") std::snprintf(dr, sizeof dr, "%.2f s 40", ms.forty);
                else if (d.key == "acceleration") std::snprintf(dr, sizeof dr, "%.2f s 10-yd split", ms.split);
                else if (d.key == "quickness") std::snprintf(dr, sizeof dr, "%.2f s short shuttle", ms.shuttle);
                else if (d.key == "change_of_direction") std::snprintf(dr, sizeof dr, "%.2f s 3-cone", ms.cone);
                else if (d.key == "strength") std::snprintf(dr, sizeof dr, "%d reps", ms.bench);
                else if (d.key == "jumping") std::snprintf(dr, sizeof dr, "%.1f in vertical", ms.vertical);
                else if (d.key == "arm_strength") std::snprintf(dr, sizeof dr, "%.0f mph", ms.mph);
                if (dr[0]) row["drill"] = dr;
                // #127: the camp theme's lift on this rating (from its naming through week 4), with its marker
                if (const int ct = camp_theme_boost(w, p, static_cast<int>(i)); ct != 0)
                    row["campTheme"] = {{"marker", "Camp theme"}, {"delta", ct}, {"on", camp_theme_game_weeks(w)}};
                groups[d.groupLabel].push_back(row);
                if (key.count(static_cast<int>(i))) ranked.push_back({p.ratings[i], d.label});
            }
            std::sort(ranked.begin(), ranked.end());
            OJson strong = OJson::array(), weak = OJson::array();
            for (std::size_t i = 0; i < ranked.size() && i < 3; ++i) weak.push_back(ranked[i].second);
            for (std::size_t i = 0; i < ranked.size() && i < 3; ++i) strong.push_back(ranked[ranked.size() - 1 - i].second);
            t["ratings"] = groups;
            t["strengths"] = strong;
            t["weaknesses"] = weak;
            OJson fit = OJson::object();
            for (const auto& [r, v] : p.roleOverall) fit[r] = v;
            t["roleFit"] = fit;
        } else
            t["grade"] = player_grade(w, p, viewer);
        // the doctor's and the coaches' evaluation for his own club (#28): the latest full evaluation
        if (own_player(p, viewer))
            if (const auto f = w.files.find(id); f != w.files.end() && !f->second.evaluations.empty()) {
                const auto& e = f->second.evaluations.back();
                t["evaluation"] = {{"verdict", e.verdict}, {"strengths", e.strengths}, {"weaknesses", e.weaknesses}, {"letters", e.letters}};
            }
    } else if (kind == "staff") {
        const Staff& s = *find_staff(w, id);
        t["verdict"] = staff_grade(w, s, viewer);
        t["body"] = body_json(s.body); // #184 3, 10, 16, 19, 94: shown on staff pages
        t["ratings"] = staff_ratings(w, s, viewer);
        const bool known = staff_known(w, s, viewer);
        t["traits"] = known ? OJson(s.traits) : OJson::array(); // M1: another club's coach's traits are his to show
        if (known && !s.tendencies.empty() && is_coach_role(w, s.role)) {
            OJson tends = OJson::array();
            for (const auto& k : w.dir.cached("players/tendencies.json").at("coaches").at("read")) {
                const std::string key = k.get<std::string>();
                tends.push_back({{"key", key}, {"word", coach_tendency_word(w, key, coach_tendency(w, &s, key))}});
            }
            t["tendencies"] = tends;
        }
        if (own_staff(s, viewer)) {
            OJson g = OJson::object();
            for (const auto& [k, v] : s.groups) g[k] = round1(v);
            t["groupGrid"] = g;
        }
    } else if (kind == "you") {
        t["reputation"] = reputation_word(w, w.you.reputation);
        t["background"] = w.you.background;
    } else if (kind == "agent") {
        const Agent& a = *agent_of_id(w, id);
        t["style"] = agent_style_of(w, a);
        t["career"] = a.career;
        t["formerPlayer"] = a.formerPlayer;
    } else if (kind == "owner") {
        t["note"] = "Owners are known by their decisions";
    } else if (kind == "retired") {
        const RetiredPerson& r = *retired_person(w, id);
        t["lastJob"] = r.role;
        t["lastTeam"] = r.lastTeam;
        t["retired"] = r.season;
    }
    return t;
}

OJson personality_tab(const World& w, const std::string& id, const std::string& viewer)
{
    const std::string kind = person_kind(w, id);
    OJson t = OJson::object();
    t["relationships"] = ties_of(w, id, 8, viewer);
    t["tieWithYou"] = tie_with_viewer(w, id, viewer);
    if (kind == "player") {
        const Player& p = *w.player(id);
        t["personality"] = player_personality(w, p, viewer);
        if (own_player(p, viewer)) {
            t["morale"] = morale_level(w, id).value("label", std::string());
            OJson why = OJson::array();
            if (const auto f = w.files.find(id); f != w.files.end())
                for (const auto& r : f->second.mood) {
                    const double v = coach_estimate(w, viewer, p, r); // what the coaches can see (audit F11: was the truth)
                    if (std::fabs(v) >= 0.5) why.push_back({{"cause", r.cause.empty() ? r.kind : r.cause}, {"sign", v > 0 ? "+" : "-"}});
                }
            t["moraleWhy"] = why;
            t["lockerRole"] = tier_label(tier_of(w, viewer, id));
            const LockerRoom& LR = w.teams.at(viewer).locker;
            if (const auto m = LR.mentorOf.find(id); m != LR.mentorOf.end()) t["mentor"] = m->second;
            OJson mentees = OJson::array();
            for (const auto& [mentee, mentor] : LR.mentorOf)
                if (mentor == id) mentees.push_back(mentee);
            t["mentees"] = mentees;
        }
    } else if (kind == "staff") {
        const Staff& s = *find_staff(w, id);
        t["personality"] = staff_personality(w, s, viewer);
        if (own_staff(s, viewer)) {
            t["morale"] = staff_morale_word(w, s);
            OJson why = OJson::array();
            for (const auto& [cause, v] : staff_morale_why(w, s))
                if (why.size() < 6) why.push_back({{"cause", cause}, {"sign", v >= 0 ? "+" : "-"}});
            t["moraleWhy"] = why;
        }
        t["mentor"] = mentor_of(w, id);
        t["mentees"] = tree_of(w, id);
    } else if (kind == "agent") {
        const Agent& a = *agent_of_id(w, id);
        t["personality"] = a.personality.empty() ? std::string("Not known") : derive_personality(w.pd, a.personality);
    } else if (kind == "you") {
        t["mentees"] = tree_of(w, "you");
    } else if (kind == "retired") {
        t["personality"] = retired_person(w, id)->personality;
    }
    return t;
}

OJson career_tab(const World& w, const std::string& id)
{
    const std::string kind = person_kind(w, id);
    OJson t = OJson::object();
    std::vector<CareerJob> jobs;
    if (kind == "player") jobs = playing_jobs(w, id, w.player(id)->group);
    else if (kind == "staff") jobs = find_staff(w, id)->career;
    else if (kind == "you") jobs = w.you.career;
    else if (kind == "retired") jobs = retired_person(w, id)->career;
    t["timeline"] = jobs_json(jobs);
    t["seasons"] = season_rows(w, id); // a former player's season lines stay in his file
    if (const auto f = w.files.find(id); f != w.files.end() && f->second.priorSeasons > 0) t["seasonsBeforeTheLeague"] = f->second.priorSeasons; // a generated veteran's past
    if (const auto f = w.files.find(id); f != w.files.end() && !f->second.draftedBy.empty())
        t["draft"] = {{"team", f->second.draftedBy}, {"year", f->second.draftYear}, {"round", f->second.draftRound}, {"pick", f->second.draftPick}};
    t["awards"] = awards_of(w, id);
    t["transactions"] = transactions_of(w, id, 25);
    // a head of football's seats (#16's resume rows)
    if (kind == "you" || (kind == "staff" && std::any_of(w.seatTerms.begin(), w.seatTerms.end(), [&](const SeatTerm& s) { return s.person == id; })))
        t["seats"] = OJson::parse(resume_json(w, id).dump()).value("rows", OJson::array());
    // #119: "Hall of Fame, class of 2034", or his case word (Lock · Strong · On the bubble · Long shot)
    if (OJson hof = hof_person_json(w, id); !hof.empty()) t["hallOfFame"] = hof;
    return t;
}

OJson reports_tab(const World& w, const std::string& id, const std::string& viewer)
{
    OJson t = OJson::object();
    if (const Player* p = w.player(id)) {
        OJson ev = OJson::array();
        if (own_player(*p, viewer))
            if (const auto f = w.files.find(id); f != w.files.end())
                for (const auto& e : f->second.evaluations)
                    ev.push_back({{"season", e.season}, {"date", iso_date(e.day)}, {"kind", e.kind}, {"verdict", e.verdict}, {"outlook", e.outlook}, {"comparison", e.comparison}});
        t["practice"] = ev;
        if (!viewer.empty() && is_team(w, viewer))
            if (const Known* k = known_of(w, viewer, id))
                t["scouting"] = {{"football", round1(k->pct[0])}, {"character", round1(k->pct[1])}, {"medical", round1(k->pct[2])}, {"scout", k->scout}, {"weeks", k->weeks},
                                 {"notes", player_notes(w, *p, viewer)}};
    }
    t["media"] = media_about(w, id, 12);
    // #14 B7: the director's Scouting and Contract tidbits on him
    OJson tb = OJson::array();
    if (w.player(id) && !viewer.empty() && is_team(w, viewer))
        for (const Tidbit& x : player_tidbits(w, viewer, id)) tb.push_back({{"tag", x.tag}, {"text", x.text}});
    t["tidbits"] = tb;
    OJson summary = OJson::array();
    if (t.contains("practice") && !t["practice"].empty()) summary.push_back("Practice: " + t["practice"].back()["verdict"].get<std::string>());
    if (!t["media"].empty()) summary.push_back("Latest: " + t["media"][0]["text"].get<std::string>());
    t["summary"] = summary;
    return t;
}

OJson job_tab(const World& w, const std::string& id, const std::string& tab, const std::string& viewer)
{
    const Player* p = w.player(id);
    const Staff* s = find_staff(w, id);
    if (tab == "development" && p) return player_dev_tab(w, *p, viewer);
    if (tab == "stats" && p) {
        OJson style = OJson::object();
        if (const auto f = w.files.find(id); f != w.files.end())
            for (const auto& [season, st] : f->second.style)
                style[std::to_string(season)] = {{"games", st.games}, {"throws", st.throws}, {"scrambles", st.scrambles}, {"missedTackles", st.missedTackles}, {"interceptions", st.interceptions}};
        return {{"seasons", season_rows(w, id)}, {"style", style}, {"advanced", analytics_player_card(w, id)}, // #14: the Advanced pill
                {"eraIndex", OJson::parse(era_index_card(w, id).dump())}};                                // #123: 100 = his era's average
    }
    if (tab == "contract" && p) {
        OJson c = player_contract(w, *p);
        c["agent"] = player_agent_line(w, p->id, viewer); // #65: his agent and since when; a notice period; a rival's pitch you heard
        return c;
    }
    if (tab == "duties" && s) return duties_tab(w, *s, viewer);
    if (tab == "staff_development" && s) return staff_dev_tab(w, *s, viewer);
    if (tab == "assignments" && s) return assignments_tab(w, *s, viewer);
    if (tab == "philosophy") {
        if (s && s->role != kGM && w.teams.count(s->teamId)) { // the interim: the club's plan until the hire
            const Staff* g = nullptr;
            for (const auto& x : w.st.staff)
                if (x.teamId == s->teamId && x.role == kGM) g = &x;
            return g ? philosophy_tab(w, g->id, viewer) : OJson{{"note", "No philosophy on record"}};
        }
        return philosophy_tab(w, id, viewer);
    }
    if (tab == "deals") return deals_tab(w, id);
    if (tab == "resume") return OJson::parse(resume_json(w, id).dump());
    if (tab == "job_market") return job_market_tab(w);
    if (tab == "legacy") return legacy_json(w, id); // #100: "Career so far", final when he retires
    if (tab == "clients") // #65: client history (gained, lost, why through your business side) and his agency moves
        return {{"clients", clients_tab(w, id)}, {"history", agent_client_history(w, id, viewer)}, {"agencyHistory", agent_agency_history(w, id)}};
    if (tab == "standing") return owner_tab(w, owner_team(id), viewer);
    return OJson::object();
}

} // namespace

// ---------------------------------------------------------------- the API

std::string person_kind(const World& w, const std::string& id)
{
    if (id.empty()) return "";
    if (id == "you") return w.you.active || w.you.proxy ? "you" : "";
    if (const std::string t = owner_team(id); !t.empty()) return is_team(w, t) ? "owner" : "";
    if (w.player(id)) return "player";
    if (find_staff(w, id)) return "staff";
    if (agent_of_id(w, id)) return "agent";
    if (retired_person(w, id)) return "retired";
    return "";
}

std::vector<std::string> person_jobs(const World& w, const std::string& id)
{
    std::vector<std::string> v;
    for (const auto& j : jobs_of(w, id)) v.push_back(j.kind);
    return v;
}

std::vector<std::string> person_tabs(const World& w, const std::string& id)
{
    std::vector<std::string> v = {"profile", "personality", "career", "reports"};
    for (const auto& j : jobs_of(w, id))
        for (const auto& t : tabs_for(j.kind))
            if (!std::count(v.begin(), v.end(), t)) v.push_back(t);
    // #100: an executive keeps his Legacy tab when he leaves the seat or retires (one person page); you always have it
    if (!std::count(v.begin(), v.end(), "legacy") && has_legacy(w, id) && (id != "you" || w.you.active)) v.push_back("legacy");
    return v;
}

OJson person_page(const World& w, const std::string& id, const std::string& viewer)
{
    const std::string kind = person_kind(w, id);
    if (kind.empty()) return OJson::object();
    OJson page;
    page["id"] = id;
    page["viewer"] = viewer;
    page["header"] = header_of(w, id, viewer);
    OJson jobs = OJson::array();
    for (const auto& j : jobs_of(w, id)) jobs.push_back({{"kind", j.kind}, {"title", j.title}, {"team", j.team}});
    page["jobs"] = jobs;
    OJson tabs = OJson::array();
    for (const auto& t : person_tabs(w, id)) {
        if (t == "standing" && owner_team(id) != viewer) continue; // P4: another club's owner has no job tab
        OJson body;
        if (t == "profile") body = profile_tab(w, id, viewer);
        else if (t == "personality") body = personality_tab(w, id, viewer);
        else if (t == "career") body = career_tab(w, id);
        else if (t == "reports") body = reports_tab(w, id, viewer);
        else body = job_tab(w, id, t, viewer);
        tabs.push_back({{"id", t}, {"title", tab_title(t)}, {"shared", t == "profile" || t == "personality" || t == "career" || t == "reports"}, {"body", body}});
    }
    page["tabs"] = tabs;
    // slots whose systems aren't built yet (shown when they are)
    page["notBuilt"] = w.analytics.on ? OJson::array({"interview reports", "a coach's growth by season", "medical caseload", "media coverage tab (#55)"})
                                      : OJson::array({"stats percentiles (#14 D2b: with the sim engine)", "interview reports", "a coach's growth by season", "medical caseload", "media coverage tab (#55)"});
    return page;
}

OJson quick_card(const World& w, const std::string& id, const std::string& viewer)
{
    const std::string kind = person_kind(w, id);
    if (kind.empty()) return OJson::object();
    const OJson h = header_of(w, id, viewer);
    OJson lines = OJson::array();
    if (kind == "player") {
        const Player& p = *w.player(id);
        if (own_player(p, viewer)) {
            const RoleDef& role = w.pd.role(p.bestRole);
            std::vector<std::pair<double, int>> key;
            for (const auto& [i, wgt] : role.weights) key.push_back({wgt, i});
            std::sort(key.rbegin(), key.rend());
            for (std::size_t i = 0; i < key.size() && lines.size() < 6; ++i)
                lines.push_back(w.pd.ratings[static_cast<std::size_t>(key[i].second)].label + " " + std::to_string(p.rating_i(key[i].second)));
        } else {
            const OJson g = player_grade(w, p, viewer);
            if (g.contains("overall") && !g["overall"].is_null()) lines.push_back("Overall " + (g["overall"].is_string() ? g["overall"].get<std::string>() : std::to_string(g["overall"].get<int>())));
            for (const auto& n : player_notes(w, p, viewer))
                if (lines.size() < 6) lines.push_back(n.get<std::string>());
        }
    } else if (kind == "staff") {
        const Staff& s = *find_staff(w, id);
        if (s.role == kGM) {
            lines.push_back("Reputation: " + reputation_word(w, s.reputation));
            const OJson r = OJson::parse(resume_json(w, id).dump());
            for (const auto& row : r.value("rows", OJson::array()))
                if (row.value("to", 0) == 0 && lines.size() < 6) lines.push_back("Record here: " + std::to_string(row.value("wins", 0)) + "-" + std::to_string(row.value("losses", 0)));
            if (const auto it = w.gmPhilosophy.find(id); it != w.gmPhilosophy.end())
                for (const auto& l : it->second.labels)
                    if (lines.size() < 6) lines.push_back(l);
        } else {
            std::vector<std::string> d = duties_of(w, s);
            for (std::size_t i = 0; i < d.size() && i < 3; ++i) lines.push_back(d[i]);
            const OJson g = staff_grade(w, s, viewer);
            lines.push_back(g.contains("fit") ? "Fit " + std::to_string(g["fit"].get<double>()).substr(0, 4) : "Verdict: " + g.value("verdict", std::string()));
        }
    } else if (kind == "you") {
        lines.push_back("Reputation: " + reputation_word(w, w.you.reputation));
    } else if (kind == "agent") {
        const Agent& a = *agent_of_id(w, id);
        lines.push_back("Style: " + agent_style_of(w, a));
        lines.push_back("Clients: " + std::to_string(clients_tab(w, id).size()));
    } else if (kind == "owner") {
        if (h["personality"].is_array())
            for (const auto& x : h["personality"])
                if (lines.size() < 6) lines.push_back(x.get<std::string>());
    } else if (kind == "retired") {
        const RetiredPerson& r = *retired_person(w, id);
        lines.push_back("Retired " + std::to_string(r.season));
        if (r.seasonsPlayed > 0) lines.push_back(std::to_string(r.seasonsPlayed) + " seasons played");
    }
    OJson card = {{"id", id}, {"kind", kind}, {"name", h.value("name", std::string())}, {"age", h.value("age", 0)}, {"team", h.value("team", std::string())},
                  {"roleLine", h.value("roleLine", std::string())}, {"tie", h.contains("tie") ? h["tie"].value("word", std::string("None")) : std::string("None")},
                  {"lines", lines}, {"flags", h.value("flags", OJson::array())}, {"open", id}};
    return card;
}

std::vector<std::string> people_ids(const World& w)
{
    std::vector<std::string> v;
    for (const auto& p : w.st.players) v.push_back(p.id);
    for (const auto& s : w.st.staff) v.push_back(s.id);
    for (const auto& a : w.agents) v.push_back(a.id);
    for (const auto& t : w.L.teams) v.push_back("owner:" + t.id);
    if (w.you.active) v.push_back("you");
    for (const auto& r : w.retiredPeople) v.push_back(r.id);
    return v;
}

const RetiredPerson* retired_person(const World& w, const std::string& id)
{
    for (const auto& r : w.retiredPeople)
        if (r.id == id) return &r;
    return nullptr;
}

void archive_retired_player(World& w, const Player& p)
{
    if (retired_person(w, p.id)) return;
    RetiredPerson r;
    r.id = p.id;
    r.first = p.first;
    r.last = p.last;
    r.kind = "player";
    r.role = "Player";
    r.group = p.group;
    r.position = p.position;
    r.lastTeam = p.status == Status::FreeAgent ? std::string() : p.teamId;
    r.season = w.year.season;
    r.age = p.age;
    r.personality = p.personalityArchetype;
    r.career = playing_jobs(w, p.id, p.group);
    if (const auto f = w.files.find(p.id); f != w.files.end()) r.seasonsPlayed = static_cast<int>(f->second.seasons.size());
    w.retiredPeople.push_back(r);
}

void archive_retired_staff(World& w, const Staff& s)
{
    if (retired_person(w, s.id)) return;
    RetiredPerson r;
    r.id = s.id;
    r.first = s.first;
    r.last = s.last;
    r.kind = "staff";
    std::string lastRole = s.role, lastTeam = s.teamId;
    if (!s.career.empty()) { lastRole = s.career.back().role; lastTeam = s.career.back().team; }
    r.role = lastRole;
    r.lastTeam = lastTeam;
    r.season = w.year.season;
    r.age = s.age;
    r.personality = s.personality.empty() ? std::string() : derive_personality(w.pd, s.personality);
    r.career = s.career;
    r.seasonsPlayed = s.seasonsPlayed;
    w.retiredPeople.push_back(r);
}

} // namespace fmgmt
