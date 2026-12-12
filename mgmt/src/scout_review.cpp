// #111 scouting staff review (proposals/111-scouting-staff-review.md). Settings: data/staff/scout_review.json. Every
// number is a placeholder to tune; the scouting staff cap stays as today (#159 open).
#include "footballmgmt/scout_review.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contract_grades.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/draft_grades.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

const Json& SR(const World& w) { return w.dir.cached("staff/scout_review.json"); }

bool scout_role(const std::string& role) { return role == "College scout" || role == "Pro scout" || role == "Director of player personnel"; }

struct Tally { int reads = 0, settled = 0, hits = 0, cs = 0, ch = 0, ps = 0, ph = 0; };

// every scout's settled reads, and his percentile among the league's scouts with enough of them (cached per day)
struct ScoutLeague {
    std::uint64_t serial = 0;
    int day = -1;
    std::size_t n = 0;
    std::map<std::string, Tally> tally;
    std::map<std::string, int> pct, collegePct, proPct;
};

std::map<std::string, int> percentiles(const std::vector<std::pair<std::string, double>>& v)
{
    std::map<std::string, int> out;
    for (const auto& [id, x] : v) {
        int below = 0, equal = 0;
        for (const auto& [id2, y] : v) { below += y < x; equal += y == x; }
        out[id] = static_cast<int>(std::lround(100.0 * (below + 0.5 * equal) / static_cast<double>(v.size())));
    }
    return out;
}

const ScoutLeague& league(const World& w)
{
    static thread_local ScoutLeague L;
    if (L.serial == w.serial && L.day == w.today && L.n == w.scoutReads.size()) return L;
    L = ScoutLeague{};
    L.serial = w.serial;
    L.day = w.today;
    L.n = w.scoutReads.size();
    for (const auto& r : w.scoutReads) {
        Tally& t = L.tally[r.scoutId];
        ++t.reads;
        if (!r.settled) continue;
        ++t.settled;
        t.hits += r.hit;
        if (r.kind == "college") { ++t.cs; t.ch += r.hit; }
        else { ++t.ps; t.ph += r.hit; }
    }
    const int minReads = SR(w).value("minReads", 15);
    std::vector<std::pair<std::string, double>> all, col, pro;
    for (const auto& [id, t] : L.tally) {
        if (t.settled >= minReads) all.push_back({id, static_cast<double>(t.hits) / t.settled});
        if (t.cs >= minReads) col.push_back({id, static_cast<double>(t.ch) / t.cs});
        if (t.ps >= minReads) pro.push_back({id, static_cast<double>(t.ph) / t.ps});
    }
    L.pct = percentiles(all);
    L.collegePct = percentiles(col);
    L.proPct = percentiles(pro);
    return L;
}

int get(const std::map<std::string, int>& m, const std::string& k) { auto it = m.find(k); return it == m.end() ? -1 : it->second; }

double judging(const World& w, const Staff& s)
{
    const ScoutSkills k = scout_skills(w.sd, s);
    return (k.athleticism + k.technique + k.mental + k.potential) / 4.0;
}

ScoutAdvice advise(const World& w, const Staff& dir, const Staff& s, int season)
{
    const Json& R = SR(w);
    const ScoutLeague& L = league(w);
    ScoutAdvice a;
    a.scoutId = s.id;
    const int pct = get(L.pct, s.id);
    if (pct < 0) { a.advice = "keep"; a.why = "too early to tell"; return a; }
    // his read of the record is as good as his own judging
    const KeyedNoise kn{w.seed ^ Rng::hash("scout-review/" + std::to_string(season))};
    const double seen = pct + (20.0 - judging(w, dir)) * R.value("adviceError", 2.0) * kn.gauss(s.id);
    const int cp = get(L.collegePct, s.id), pp = get(L.proPct, s.id);
    if (seen <= R.value("letGoBelow", 25)) { a.advice = "let_go"; a.why = "his reads have missed more than most"; }
    else if (cp >= 0 && pp >= 0 && std::abs(cp - pp) >= R.value("moveGap", 30) && ((s.role == "College scout" && pp > cp) || (s.role == "Pro scout" && cp > pp))) {
        a.advice = s.role == "College scout" ? "to_pro" : "to_college";
        a.why = "sharper on " + std::string(pp > cp ? "pros" : "prospects");
    } else if (seen >= R.value("extendFrom", 70)) {
        a.advice = s.contractEnd <= season + 1 ? "extend" : "keep";
        a.why = "one of the sharpest in the league";
    } else { a.advice = "keep"; a.why = "a steady record"; }
    return a;
}

const Staff* director_of(const World& w, const std::string& team)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Director of player personnel") return &s;
    return nullptr;
}

Staff* staff_mut(World& w, const std::string& id)
{
    for (auto& s : w.st.staff)
        if (s.id == id) return &s;
    return nullptr;
}

} // namespace

std::vector<ScoutRow> scout_review_table(const World& w, const std::string& team)
{
    const ScoutLeague& L = league(w);
    const int minReads = SR(w).value("minReads", 15);
    const ScoutReview* rev = nullptr;
    for (const auto& r : w.scoutReviews)
        if (r.team == team) rev = &r; // the latest
    std::vector<ScoutRow> out;
    for (const auto& s : w.st.staff) {
        if (s.teamId != team || !scout_role(s.role)) continue;
        ScoutRow row;
        row.scoutId = s.id;
        row.name = s.first + " " + s.last;
        row.role = s.role;
        if (auto it = L.tally.find(s.id); it != L.tally.end()) {
            row.reads = it->second.reads;
            row.settled = it->second.settled;
            row.hits = it->second.hits;
            row.collegeSettled = it->second.cs;
            row.proSettled = it->second.ps;
        }
        row.hitRate = row.settled ? static_cast<double>(row.hits) / row.settled : 0.0;
        row.tooEarly = row.settled < minReads;
        row.percentile = get(L.pct, s.id);
        row.collegePct = get(L.collegePct, s.id);
        row.proPct = get(L.proPct, s.id);
        const ScoutHindsight h = scout_hindsight(w, s.id); // #76's report (college reads)
        row.byGroup = h.byGroup;
        row.biases = h.biases;
        row.bestCall = h.bestCall;
        row.worstCall = h.worstCall;
        row.pay = s.salary;
        row.contractEnd = s.contractEnd;
        row.age = s.age;
        if (rev)
            for (const auto& a : rev->advice)
                if (a.scoutId == s.id) { row.advice = a.advice; row.why = a.why; }
        out.push_back(row);
    }
    return out;
}

void record_pro_read(World& w, const std::string& team, const Player& p)
{
    if (p.status == Status::DraftProspect) return;
    const Known* k = known_of(w, team, p.id);
    const Staff* scout = nullptr;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Pro scout" && (!scout || (k && s.id == k->scout))) scout = &s;
    if (!scout) return;
    ScoutRead r;
    r.kind = "pro";
    r.year = cap_season(w);
    r.team = team;
    r.scoutId = scout->id;
    r.playerId = p.id;
    r.group = p.group;
    r.value = believed(w, team, p).overall;
    r.expected = read_season_value(w, p, r.year, r.value) / std::max(1.0, static_cast<double>(league_cap(w, r.year)));
    w.scoutReads.push_back(std::move(r));
}

double scout_pay_factor(const World& w, const Staff& s)
{
    if (!scout_role(s.role)) return 1.0;
    const int pct = get(league(w).pct, s.id);
    if (pct < 0) return 1.0;
    const Json& R = SR(w);
    return std::clamp(1.0 + R.value("payPerPct", 0.004) * (pct - 50), R.value("payMin", 0.8), R.value("payMax", 1.25));
}

std::string scout_market_line(const World& w, const std::string& scoutId)
{
    const Staff* s = nullptr;
    for (const auto& x : w.st.staff)
        if (x.id == scoutId) s = &x;
    if (!s) return "";
    std::string line = reputation_word(w, s->reputation);
    std::set<std::string> clubs;
    for (const auto& j : s->career)
        if (!j.team.empty()) clubs.insert(j.team);
    if (!s->teamId.empty()) clubs.insert(s->teamId);
    for (const auto& c : clubs) {
        double sum = 0;
        int n = 0;
        for (const auto& cg : w.classGrades)
            if (cg.team == c && cg.locked) { sum += grade_step(w, cg.grade3); ++n; }
        if (n == 0 || !w.teams.count(c)) continue;
        // the letter nearest the clubs' mean locked class step
        std::string letter = "C";
        for (const auto& l : w.dir.cached("contracts/grades.json").at("letters"))
            if (grade_step(w, l.at("letter").get<std::string>()) == static_cast<int>(std::lround(sum / n))) letter = l.at("letter").get<std::string>();
        line += "; " + w.L.team(c).fullName + " drafts: " + letter + " (" + std::to_string(n) + " classes)";
    }
    return line;
}

void scout_review_season_end(World& w)
{
    const Json& R = SR(w);
    const int season = w.year.season;
    const ScoutLeague& L = league(w);
    int letGo = 0, extended = 0, clubs = 0;
    for (const auto& t : w.L.teams) {
        const Staff* dir = director_of(w, t.id);
        ScoutReview rev;
        rev.season = season;
        rev.day = w.today;
        rev.team = t.id;
        std::vector<std::string> scouts;
        for (const auto& s : w.st.staff)
            if (s.teamId == t.id && (s.role == "College scout" || s.role == "Pro scout")) scouts.push_back(s.id);
        if (scouts.empty()) continue;
        ++clubs;
        if (dir)
            for (const auto& id : scouts)
                if (const Staff* s = find_staff(w, id)) rev.advice.push_back(advise(w, *dir, *s, season));
        if (t.id == w.userTeam) { // yours: a to-do with his advice; nothing happens without you
            rev.open = true;
            w.scoutReviews.push_back(rev);
            continue;
        }
        // AI clubs: keep the sharp, let go the poor, by the GM's analytics lean
        rev.open = false;
        const double analytics = t.id.empty() ? 10.0 : w.teams.at(t.id).philosophy.get("analytics");
        Rng r = w.rng("scout-review/" + t.id);
        int gone = 0;
        for (const auto& a : rev.advice) {
            if (a.advice == "let_go" && gone < R.value("maxLetGo", 2) && r.chance(R.value("letGoChance", 0.6) * (0.5 + analytics / 20.0))) {
                if (fire_staff(w, t.id, a.scoutId, "the scouting review").empty()) { ++gone; ++letGo; }
            } else if (a.advice == "extend")
                if (Staff* s = staff_mut(w, a.scoutId)) { s->contractEnd += contract_years(w, s->role).first; ++extended; }
        }
        rev.outcome = std::to_string(gone) + " let go";
        w.scoutReviews.push_back(rev);
    }
    // the record moves reputation (the market reads it)
    for (auto& s : w.st.staff) {
        if (!scout_role(s.role) || s.reputation < 0) continue;
        const int pct = get(L.pct, s.id);
        if (pct >= 0) s.reputation = std::clamp(s.reputation + R.value("repPerSeason", 0.5) * (pct - 50) / 50.0, 1.0, 20.0);
    }
    // soak counters (#111): turnover per club, hit rate against judging, pay by record
    std::vector<std::pair<double, double>> xy;
    double payHi = 0, payLo = 0;
    int nHi = 0, nLo = 0;
    for (const auto& s : w.st.staff) {
        if (!scout_role(s.role) || s.teamId.empty()) continue;
        const auto it = L.tally.find(s.id);
        if (it == L.tally.end() || it->second.settled < R.value("minReads", 15)) continue;
        xy.push_back({judging(w, s), static_cast<double>(it->second.hits) / it->second.settled});
        const int pct = get(L.pct, s.id);
        if (pct >= 75) { payHi += static_cast<double>(s.salary); ++nHi; }
        if (pct >= 0 && pct <= 25) { payLo += static_cast<double>(s.salary); ++nLo; }
    }
    double corr = 0;
    if (xy.size() >= 5) {
        double mx = 0, my = 0;
        for (const auto& [x, y] : xy) { mx += x; my += y; }
        mx /= xy.size();
        my /= xy.size();
        double sxy = 0, sxx = 0, syy = 0;
        for (const auto& [x, y] : xy) { sxy += (x - mx) * (y - my); sxx += (x - mx) * (x - mx); syy += (y - my) * (y - my); }
        corr = sxx > 0 && syy > 0 ? sxy / std::sqrt(sxx * syy) : 0.0;
    }
    w.scoutReviewStats[season] = {{"clubs", clubs}, {"letGo", letGo}, {"extended", extended}, {"letGoPerClub", clubs ? static_cast<double>(letGo) / clubs : 0.0},
                                  {"scoutsRated", xy.size()}, {"hitVsJudgingCorr", corr},
                                  {"payTopToBottom", nHi && nLo && payLo > 0 ? (payHi / nHi) / (payLo / nLo) : 0.0}};
    // keep ten seasons of reviews
    w.scoutReviews.erase(std::remove_if(w.scoutReviews.begin(), w.scoutReviews.end(), [&](const ScoutReview& r) { return r.season < season - 10; }), w.scoutReviews.end());
}

const ScoutReview* open_scout_review(const World& w, const std::string& team)
{
    for (auto it = w.scoutReviews.rbegin(); it != w.scoutReviews.rend(); ++it)
        if (it->team == team && it->open) return &*it;
    return nullptr;
}

std::string answer_scout_review(World& w, const std::string& team, const std::string& scoutId, const std::string& action)
{
    Staff* s = staff_mut(w, scoutId);
    if (!s || s->teamId != team || !scout_role(s->role)) return scoutId + " is not one of your scouts";
    if (action == "keep") return "";
    if (action == "let_go") return fire_staff(w, team, scoutId, "the scouting review");
    if (action == "extend") { s->contractEnd = std::max(s->contractEnd, w.year.season) + contract_years(w, s->role).first; return ""; }
    if (action == "to_pro" || action == "to_college") {
        const std::string role = action == "to_pro" ? "Pro scout" : "College scout";
        if (s->role == "Director of player personnel") return "the director stays the director";
        s->role = role;
        return "";
    }
    return "unknown answer " + action + " (keep | let_go | extend | to_pro | to_college)";
}

std::string accept_scout_review(World& w, const std::string& team)
{
    ScoutReview* rev = nullptr;
    for (auto it = w.scoutReviews.rbegin(); it != w.scoutReviews.rend(); ++it)
        if (it->team == team && it->open) { rev = &*it; break; }
    if (!rev) return "no open scouting review";
    const auto advice = rev->advice; // answers may change the staff list
    int done = 0;
    for (const auto& a : advice)
        if (a.advice != "keep" && answer_scout_review(w, team, a.scoutId, a.advice).empty()) ++done;
    for (auto& r : w.scoutReviews)
        if (r.team == team && r.open) { r.open = false; r.outcome = "the director's advice taken (" + std::to_string(done) + " changes)"; }
    return "";
}

} // namespace fmgmt
