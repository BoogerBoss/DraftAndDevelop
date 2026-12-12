// #76 draft grades and hindsight (proposals/76-draft-grades.md). Settings: data/draft/grades.json; letters from #72's
// contracts/grades.json. Every number is a placeholder to tune.
#include "footballmgmt/draft_grades.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/audit.h"
#include "footballmgmt/consensus.h"
#include "footballmgmt/contract_grades.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

namespace {

const Json& DG(const World& w) { return w.dir.cached("draft/grades.json"); }
const Json& CG(const World& w) { return w.dir.cached("contracts/grades.json"); }

std::string ordinal(int n)
{
    const int t = n % 100, u = n % 10;
    return std::to_string(n) + ((t >= 11 && t <= 13) ? "th" : u == 1 ? "st" : u == 2 ? "nd" : u == 3 ? "rd" : "th");
}

int board_rank(const World& w, const std::string& team, const std::string& playerId)
{
    auto it = w.boardCache.find(team);
    if (it == w.boardCache.end()) return 0;
    for (const auto& b : it->second)
        if (b.playerId == playerId) return b.rank;
    return 0;
}

int class_size(const World& w) { return w.draftData.rounds * w.L.team_count() + 100; }

double cap_of(const World& w, int season) { return std::max(1.0, static_cast<double>(league_cap(w, season))); }

bool in_list(const Json& a, const std::string& s)
{
    for (const auto& x : a)
        if (x.get<std::string>() == s) return true;
    return false;
}

std::string bias_words(const std::string& kind, const std::string& favoured)
{
    if (kind == "size") return "big prospects";
    if (kind == "speed") return "fast prospects";
    if (kind == "production") return "polished college producers";
    if (kind == "technique") return "technicians";
    if (kind == "small schools") return "small-school prospects";
    if (kind == "avoids character risks") return "character risks";
    if (kind == "favours a position") return (favoured.empty() ? std::string("one position's") : favoured) + " prospects";
    return kind;
}

// the round a 3-year value earned on the slot curve (8 = the undrafted level)
int became_round(const World& w, double value3)
{
    const int teams = std::max(1, w.L.team_count()), n = w.draftData.rounds * teams;
    for (int k = 1; k <= n; ++k)
        if (slot_expected(w, k) <= value3) return (k - 1) / teams + 1;
    return 8;
}

void record_college_reads(World& w, int year)
{
    std::vector<const Player*> cls;
    for (const auto& r : w.draftHistory)
        if (r.year == year)
            if (const Player* p = w.player(r.playerId)) cls.push_back(p);
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == year) cls.push_back(&p);
    std::map<std::string, const Staff*> staffById;
    for (const auto& s : w.st.staff) staffById[s.id] = &s;
    for (const auto& t : w.L.teams)
        for (const Player* p : cls) {
            const Known* k = known_of(w, t.id, p->id);
            if (!k || k->weeks <= 0 || k->scout.empty()) continue;
            auto sit = staffById.find(k->scout);
            if (sit == staffById.end() || sit->second->teamId != t.id) continue;
            const ScoutSkills sk = scout_skills(w.sd, *sit->second);
            const int pct = std::clamp(static_cast<int>(std::lround(known_pct(w, t.id, *p, TrFootball))), 0, 100);
            AssessContext ctx{t.id, &sk, pct, false, false, w.st.seed, w.st.season};
            ctx.known = k;
            ScoutRead r;
            r.kind = "college";
            r.year = year;
            r.team = t.id;
            r.scoutId = k->scout;
            r.playerId = p->id;
            r.group = p->group;
            r.value = assess(w.fog, w.pd, *p, ctx).draftValue;
            r.round = std::min(8, tier_of_value(w, r.value));
            for (const auto& b : w.fog.biasTypes) { // the kinds of player each bias would read differently
                ScoutSkills one = sk;
                one.biases = {b};
                if (std::abs(bias_shift(w.fog, w.pd, *p, one)) >= 1.0) r.kinds.push_back(b);
            }
            w.scoutReads.push_back(std::move(r));
        }
}

} // namespace

double slot_expected(const World& w, int number)
{
    const Json& G = DG(w);
    const int lock = G.value("lockSeasons", 3);
    if (number <= 0) return G.value("undrafted", 0.002);
    std::vector<std::pair<int, double>> a;
    for (const auto& x : G.at("slotCurve")) a.push_back({x[0].get<int>(), x[1].get<double>()});
    double base = a.back().second;
    if (number <= a.front().first) base = a.front().second;
    else
        for (std::size_t i = 1; i < a.size(); ++i)
            if (number <= a[i].first) {
                const double t = static_cast<double>(number - a[i - 1].first) / (a[i].first - a[i - 1].first);
                base = std::exp(std::log(a[i - 1].second) + t * (std::log(a[i].second) - std::log(a[i - 1].second)));
                break;
            }
    // learned from the league's own history (by round), once enough drafts have locked (cached: value / expected by
    // round, rebuilt when the records change)
    struct Learned { std::uint64_t serial = 0; int day = -1; std::size_t n = 0; bool on = false; std::map<int, double> factor; };
    static thread_local Learned L;
    if (L.serial != w.serial || L.day != w.today || L.n != w.pickGrades.size()) {
        L = Learned{};
        L.serial = w.serial;
        L.day = w.today;
        L.n = w.pickGrades.size();
        std::set<int> lockedYears;
        std::map<int, std::pair<double, double>> byRound;
        for (const auto& pg : w.pickGrades)
            if (pg.locked && pg.number > 0) { lockedYears.insert(pg.year); byRound[pg.round].first += pg.value3; byRound[pg.round].second += pg.expected; }
        L.on = static_cast<int>(lockedYears.size()) >= G.value("learnAfter", 10);
        for (const auto& [r, ve] : byRound)
            if (ve.second > 0) L.factor[r] = ve.first / ve.second;
    }
    (void)lock;
    if (!L.on) return base;
    const int teams = std::max(1, w.L.team_count()), round = (number - 1) / teams + 1;
    auto it = L.factor.find(round);
    if (it == L.factor.end()) return base;
    const double lw = G.value("learnWeight", 0.5);
    return base * (1.0 - lw + lw * it->second);
}

std::string hindsight_letter(const World& w, double value, double expected)
{
    const Json& G = DG(w);
    const double x = G.value("hindScale", 0.25) * std::log(std::max(G.value("valueFloor", 0.0005), value) / std::max(1e-6, expected)) + G.value("hindCentre", -0.21);
    return grade_letter(w, x);
}

// ------------------------------------------------------------------ draft night
NightGrade grade_pick_for(const World& w, const DraftRecord& r, const std::string& grader, const std::string& viewTeam)
{
    const Json& G = DG(w);
    NightGrade g;
    g.grader = grader;
    const Player* p = w.player(r.playerId);
    if (!p) return g;
    int rank = (grader == "staff" || grader == "you") ? board_rank(w, viewTeam, r.playerId) : r.consensusRank;
    if (rank <= 0) rank = class_size(w);
    double x = G.value("nightScale", 0.3) * std::log(pick_value(w, rank) / std::max(1e-6, pick_value(w, r.number)));
    const bool need = need_level(w, r.team, p->group) > 0;
    if (need) x += G.value("needFit", 0.06);
    if (grader == "media") x *= CG(w).at("media").value("hotTake", 1.3);
    if (grader == "fans" && r.round == 1 && in_list(G.at("fanStarGroups"), p->group)) x += G.value("fanStar", 0.06);
    g.score = x;
    g.letter = grade_letter(w, x);
    const Json& R = G.at("reasonSpots");
    const int spots = rank - r.number;
    if (spots >= R.value("big", 30)) g.reason = "Took the " + ordinal(rank) + "-best player at " + std::to_string(r.number) + ": a big reach" + (need ? " for need" : "");
    else if (spots >= R.value("some", 10)) g.reason = "A reach at " + std::to_string(r.number) + " (" + ordinal(rank) + " on the board)" + (need ? ", for need" : "");
    else if (-spots >= R.value("big", 30)) g.reason = "A steal: the " + ordinal(rank) + "-best player at " + std::to_string(r.number);
    else if (-spots >= R.value("some", 10)) g.reason = "Good value at " + std::to_string(r.number) + " (" + ordinal(rank) + " on the board)";
    else g.reason = "About right at " + std::to_string(r.number) + (need ? ", and fills a need" : "");
    return g;
}

void grade_pick_night(World& w, const DraftRecord& r)
{
    const Json& G = DG(w);
    PickGrade pg;
    pg.year = r.year;
    pg.number = r.number;
    pg.round = r.round;
    pg.team = r.team;
    pg.gm = gm_of(w, r.team);
    pg.playerId = r.playerId;
    if (const Player* p = w.player(r.playerId)) pg.group = p->group;
    pg.consensusRank = r.consensusRank;
    pg.boardRank = r.boardRank;
    pg.night.push_back(grade_pick_for(w, r, "staff", r.team));
    if (!w.userTeam.empty()) {
        pg.yourRank = board_rank(w, w.userTeam, r.playerId);
        if (w.userTeam != r.team) pg.night.push_back(grade_pick_for(w, r, "you", w.userTeam));
    }
    if (r.round <= G.value("mediaRounds", 3)) pg.night.push_back(grade_pick_for(w, r, "media", ""));
    if (r.round <= G.value("fanRounds", 1) || r.team == w.userTeam) pg.night.push_back(grade_pick_for(w, r, "fans", ""));
    pg.expected = slot_expected(w, r.number);
    w.pickGrades.push_back(std::move(pg));
}

NightGrade preview_pick_grade(const World& w, const std::string& team, const std::string& playerId)
{
    const int year = w.upcoming_draft_year();
    const DraftPick* clock = nullptr;
    for (const auto& pk : w.picks)
        if (pk.year == year && pk.usedOn.empty() && pk.number > 0 && (!clock || pk.number < clock->number)) clock = &pk;
    if (!clock || clock->owner != team) return {};
    DraftRecord r;
    r.year = year;
    r.number = clock->number;
    r.round = clock->round;
    r.team = team;
    r.playerId = playerId;
    r.consensusRank = board_rank(w, "", playerId);
    return grade_pick_for(w, r, "staff", team);
}

void draft_grades_close(World& w, int year)
{
    const Json& G = DG(w);
    const double scale = G.value("nightScale", 0.3);
    std::map<std::string, std::vector<const DraftRecord*>> byTeam;
    for (const auto& r : w.draftHistory)
        if (r.year == year) byTeam[r.team].push_back(&r);
    std::vector<std::pair<double, std::string>> media;
    for (const auto& [team, recs] : byTeam) {
        ClassGrade cg;
        cg.year = year;
        cg.team = team;
        cg.gm = gm_of(w, team);
        double net = 0; // trades: value in against value out (chart points)
        for (const auto& t : w.pickTrades)
            if (t.year == year) {
                if (t.to == team) net += t.valueGot - t.valueGiven;
                if (t.from == team) net += t.valueGiven - t.valueGot;
            }
        for (const char* grader : {"staff", "media", "fans"}) {
            if (std::string(grader) == "fans" && team != w.userTeam) continue; // fans grade your class (and first-rounders)
            double in = 0, out = 0;
            for (const DraftRecord* r : recs) {
                int rank = std::string(grader) == "staff" ? board_rank(w, team, r->playerId) : r->consensusRank;
                if (rank <= 0) rank = class_size(w);
                in += pick_value(w, rank);
                out += pick_value(w, r->number);
            }
            double x = scale * std::log(std::max(1.0, in + net) / std::max(1.0, out));
            if (std::string(grader) == "media") x *= CG(w).at("media").value("hotTake", 1.3);
            cg.night.push_back({grader, grade_letter(w, x), std::to_string(recs.size()) + " picks", x});
            if (std::string(grader) == "media") media.push_back({x, team});
        }
        for (const DraftRecord* r : recs) cg.expected += slot_expected(w, r->number);
        w.classGrades.push_back(std::move(cg));
    }
    // the fans' confidence: a big draft night lifts it a little (your class by its fans' grade; others by their
    // first-rounders' fan grades)
    for (auto& [id, t] : w.teams) {
        double sum = 0;
        int n = 0;
        for (const auto& cg : w.classGrades)
            if (cg.year == year && cg.team == id)
                for (const auto& g : cg.night)
                    if (g.grader == "fans") { sum += grade_step(w, g.letter); ++n; }
        if (n == 0)
            for (const auto& pg : w.pickGrades)
                if (pg.year == year && pg.team == id)
                    for (const auto& g : pg.night)
                        if (g.grader == "fans") { sum += grade_step(w, g.letter); ++n; }
        if (n == 0) continue;
        t.business.confidence = std::clamp(t.business.confidence + G.value("fanNudge", 1.0) * (4.0 - sum / n) / 4.0, 0.0, 100.0);
    }
    // the analyst's best and worst class as news
    if (!media.empty()) {
        std::stable_sort(media.begin(), media.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        NewsItem n;
        n.day = w.today;
        n.kind = "draft_grades";
        n.headline = "The draft analyst's class grades: best " + w.L.team(media.front().second).fullName + " (" + grade_letter(w, media.front().first) + "), worst " +
                     w.L.team(media.back().second).fullName + " (" + grade_letter(w, media.back().first) + ")";
        w.news.push_back(n);
    }
    record_college_reads(w, year); // #76 6 / #111: each scout's reads on this class
}

void draft_grades_daily(World& w)
{
    if (w.today != w.year.day_of("rookie_minicamp")) return;
    const int year = w.year.season;
    std::set<std::string> graded;
    for (const auto& pg : w.pickGrades)
        if (pg.year == year) graded.insert(pg.playerId);
    for (const auto& p : w.st.players) {
        if (p.classYear != year || p.bg.draftAge == 0 || p.teamId.empty() || graded.count(p.id)) continue;
        if (!(p.status == Status::Roster || p.status == Status::PracticeSquad || p.status == Status::Reserve)) continue;
        auto f = w.files.find(p.id);
        if (f != w.files.end() && f->second.draftYear == year) continue;
        PickGrade pg; // Q5: an undrafted player graded against "undrafted", credited to the team that signed him
        pg.year = year;
        pg.round = 8;
        pg.team = p.teamId;
        pg.gm = gm_of(w, p.teamId);
        pg.playerId = p.id;
        pg.group = p.group;
        pg.expected = slot_expected(w, 0);
        w.pickGrades.push_back(std::move(pg));
    }
}

void draft_grades_season_end(World& w)
{
    const Json& G = DG(w);
    const int s = w.year.season, lock = G.value("lockSeasons", 3);
    const int games = std::max(1, static_cast<int>(w.year.weekGames.size()));
    const double cap = cap_of(w, s);
    std::map<std::string, const PickGrade*> byPlayer;
    for (auto& pg : w.pickGrades) {
        if (pg.year > s) continue;
        const Player* p = w.player(pg.playerId);
        const bool line = p && w.files.count(p->id) && w.files.at(p->id).line_of(s);
        if (!line && (!p || p->status == Status::Retired) && pg.locked) continue; // his career is over: the grades stand
        int missed = 0;
        const double v = line ? season_market_value(w, *p, s, &missed) / cap : 0.0;
        pg.seasons[s] = v;
        pg.valueAll += v;
        if (s < pg.year + lock) pg.value3 += v;
        if (missed >= G.value("injuryShare", 0.33) * games && pg.note.empty()) pg.note = "injury: missed " + std::to_string(missed) + " games in " + std::to_string(s);
        const int since = s - pg.year + 1;
        pg.career = hindsight_letter(w, pg.valueAll, pg.expected / lock * since);
        if (!pg.locked && s >= pg.year + lock - 1) {
            pg.grade3 = hindsight_letter(w, pg.value3, pg.expected);
            pg.locked = true;
        }
    }
    for (const auto& pg : w.pickGrades) byPlayer[pg.playerId] = &pg;
    // class grades: the sum of its picks against the sum of their slots
    for (auto& cg : w.classGrades) {
        if (cg.year > s) continue;
        cg.value3 = cg.valueAll = 0;
        for (const auto& pg : w.pickGrades)
            if (pg.year == cg.year && pg.team == cg.team && pg.number > 0) { cg.value3 += pg.value3; cg.valueAll += pg.valueAll; }
        const int since = s - cg.year + 1;
        cg.career = hindsight_letter(w, cg.valueAll, cg.expected / lock * since);
        if (!cg.locked && s >= cg.year + lock - 1) { cg.grade3 = hindsight_letter(w, cg.value3, cg.expected); cg.locked = true; }
    }
    // the redraft for the class locking now, and its news
    const int ly = s - lock + 1;
    if (!w.redrafts.count(ly)) {
        std::vector<std::pair<double, std::string>> v;
        for (const auto& pg : w.pickGrades)
            if (pg.year == ly) v.push_back({pg.value3, pg.playerId});
        if (!v.empty()) {
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            auto& list = w.redrafts[ly];
            for (const auto& [val, id] : v) list.push_back(id);
            const PickGrade* top = byPlayer.count(list.front()) ? byPlayer.at(list.front()) : nullptr;
            if (top && (top->number == 0 || top->number >= G.value("redraftNewsFrom", 64))) {
                NewsItem n;
                n.day = w.today;
                n.kind = "redraft";
                n.playerId = top->playerId;
                n.headline = "Re-drafted " + std::to_string(ly) + ": number 1 was " + (top->number == 0 ? std::string("undrafted") : "taken " + ordinal(top->number));
                w.news.push_back(n);
            }
        }
    }
    // the scouts' reads settle: college reads when their class locks, pro reads after their seasons
    const Json& SR = w.dir.cached("staff/scout_review.json");
    const int proSeasons = SR.value("proSeasons", 2);
    for (auto& r : w.scoutReads) {
        if (r.settled) continue;
        if (r.kind == "college" && r.year == ly) {
            auto it = byPlayer.find(r.playerId);
            r.became = became_round(w, it == byPlayer.end() ? 0.0 : it->second->value3);
            r.miss = r.became - r.round; // + = he read him earlier than he became (overrated)
            r.hit = std::abs(r.miss) <= G.value("stepRounds", 1);
            r.settled = true;
        } else if (r.kind == "pro" && s >= r.year + proSeasons - 1) {
            double actual = 0;
            int n = 0;
            if (const Player* p = w.player(r.playerId))
                for (int k = r.year; k < r.year + proSeasons; ++k) { actual += season_market_value(w, *p, k) / cap_of(w, k); ++n; }
            actual = n ? actual / n : 0.0;
            r.miss = std::log(std::max(G.value("valueFloor", 0.0005), actual) / std::max(1e-6, r.expected));
            r.hit = std::abs(r.miss) <= SR.value("proStep", 0.35);
            r.settled = true;
        }
    }
    // the GMs' bets push (#44 drift): their locked classes against their staff's night grades, blended into #72's
    std::map<std::string, std::pair<double, int>> bets;
    const int betsSeasons = CG(w).value("betsSeasons", 3);
    for (const auto& cg : w.classGrades) {
        if (!cg.locked || cg.gm.empty() || cg.year < s - lock - betsSeasons || cg.night.empty() || cg.grade3.empty()) continue;
        bets[cg.gm].first += (grade_step(w, cg.night[0].letter) - grade_step(w, cg.grade3)) / 4.0;
        ++bets[cg.gm].second;
    }
    const double bw = G.value("betWeight", 0.5);
    for (const auto& [gm, b] : bets) {
        const double d = std::clamp(b.first / b.second, -1.0, 1.0);
        auto it = w.gmBets.find(gm);
        w.gmBets[gm] = it == w.gmBets.end() ? bw * d : std::clamp((1.0 - bw) * it->second + bw * d, -1.0, 1.0);
    }
    // bounded records: picks and classes from the last 25 drafts; settled reads from the last 15 seasons
    w.pickGrades.erase(std::remove_if(w.pickGrades.begin(), w.pickGrades.end(), [&](const PickGrade& g) { return g.year < s - 25; }), w.pickGrades.end());
    w.classGrades.erase(std::remove_if(w.classGrades.begin(), w.classGrades.end(), [&](const ClassGrade& g) { return g.year < s - 25; }), w.classGrades.end());
    w.scoutReads.erase(std::remove_if(w.scoutReads.begin(), w.scoutReads.end(), [&](const ScoutRead& r) { return r.settled && r.year < s - 15; }), w.scoutReads.end());
}

// ------------------------------------------------------------------ where you see it
const PickGrade* pick_grade_of(const World& w, const std::string& playerId)
{
    for (const auto& pg : w.pickGrades)
        if (pg.playerId == playerId) return &pg;
    return nullptr;
}

std::vector<const PickGrade*> draft_history(const World& w, int year)
{
    std::vector<const PickGrade*> out;
    for (const auto& pg : w.pickGrades)
        if (pg.year == year) out.push_back(&pg);
    std::stable_sort(out.begin(), out.end(), [](const PickGrade* a, const PickGrade* b) { return (a->number == 0 ? 9999 : a->number) < (b->number == 0 ? 9999 : b->number); });
    return out;
}

std::vector<const ClassGrade*> team_classes(const World& w, const std::string& team)
{
    std::vector<const ClassGrade*> out;
    for (const auto& cg : w.classGrades)
        if (cg.team == team) out.push_back(&cg);
    return out;
}

std::vector<const PickGrade*> best_picks(const World& w, const std::string& team, bool worst, int n, bool outsideRound1)
{
    std::vector<std::pair<double, const PickGrade*>> v;
    for (const auto& pg : w.pickGrades) {
        if (!pg.locked || (!team.empty() && pg.team != team) || (outsideRound1 && pg.round == 1)) continue;
        v.push_back({std::log(std::max(1e-4, pg.value3) / std::max(1e-6, pg.expected)), &pg});
    }
    std::stable_sort(v.begin(), v.end(), [&](const auto& a, const auto& b) { return worst ? a.first < b.first : a.first > b.first; });
    std::vector<const PickGrade*> out;
    for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < n; ++i) out.push_back(v[i].second);
    return out;
}

std::string draft_line(const World& w, const std::string& playerId)
{
    const PickGrade* pg = pick_grade_of(w, playerId);
    if (!pg) return "";
    const std::string grade = pg->locked ? pg->grade3 : pg->career;
    if (pg->number == 0) return "Undrafted " + std::to_string(pg->year) + (grade.empty() ? "" : ": hindsight " + grade);
    return "Drafted " + std::to_string(pg->year) + ", round " + std::to_string(pg->round) + ", pick " + std::to_string(pg->number) + (grade.empty() ? "" : ": hindsight " + grade);
}

std::vector<std::string> redraft(const World& w, int year)
{
    auto it = w.redrafts.find(year);
    if (it == w.redrafts.end()) return {};
    std::vector<std::string> v = it->second;
    const std::size_t n = static_cast<std::size_t>(DG(w).value("redraftList", 32));
    if (v.size() > n) v.resize(n);
    return v;
}

GmDraftRecord gm_draft_record(const World& w, const std::string& gmId)
{
    GmDraftRecord r;
    r.gm = gmId;
    double sum = 0;
    for (const auto& cg : w.classGrades) {
        if (cg.gm != gmId) continue;
        ++r.classes;
        if (cg.locked) { ++r.locked; sum += grade_step(w, cg.grade3); }
    }
    r.meanClassStep = r.locked ? sum / r.locked : 0.0;
    const int hitStep = grade_step(w, "B-");
    for (const auto& pg : w.pickGrades)
        if (pg.gm == gmId && pg.locked && pg.number > 0) {
            auto& h = r.hitsByRound[pg.round];
            h.first += grade_step(w, pg.grade3) <= hitStep;
            ++h.second;
        }
    return r;
}

ScoutHindsight scout_hindsight(const World& w, const std::string& scoutId)
{
    const Json& G = DG(w);
    ScoutHindsight h;
    h.scoutId = scoutId;
    std::string favoured;
    for (const auto& s : w.st.staff)
        if (s.id == scoutId) favoured = scout_skills(w.sd, s).favouredGroup;
    std::map<std::string, std::pair<double, int>> kinds;
    double best = -1e9, worst = -1e9;
    for (const auto& r : w.scoutReads) {
        if (r.scoutId != scoutId || r.kind != "college") continue;
        ++h.reads;
        if (!r.settled) continue;
        ++h.settled;
        h.hits += r.hit;
        auto& g = h.byGroup[r.group];
        g.first += r.hit;
        ++g.second;
        for (const auto& k : r.kinds) { kinds[k].first += r.miss; ++kinds[k].second; }
        const PickGrade* pg = pick_grade_of(w, r.playerId);
        const int taken = pg && pg->number > 0 ? pg->round : 8;
        if (r.hit && taken - r.became > best) { best = taken - r.became; h.bestCall = r.playerId; } // a steal he pushed
        if (r.miss > worst) { worst = r.miss; h.worstCall = r.playerId; }                         // a bust he loved
    }
    for (const auto& [k, m] : kinds) {
        if (m.second < G.value("biasMinReads", 6)) continue;
        const double mean = m.first / m.second;
        if (mean >= G.value("biasMinRounds", 0.75)) h.biases.push_back("overrates " + bias_words(k, favoured));
        else if (mean <= -G.value("biasMinRounds", 0.75)) h.biases.push_back("underrates " + bias_words(k, favoured));
    }
    return h;
}

MediaRecord media_track_record(const World& w)
{
    MediaRecord m;
    std::vector<std::pair<double, double>> xy;
    double apart = 0;
    for (const auto& pg : w.pickGrades) {
        if (!pg.locked || pg.grade3.empty()) continue;
        for (const auto& g : pg.night)
            if (g.grader == "media") {
                const double a = grade_step(w, g.letter), b = grade_step(w, pg.grade3);
                apart += std::abs(a - b);
                xy.push_back({a, b});
            }
    }
    m.graded = static_cast<int>(xy.size());
    if (xy.size() >= 3) {
        m.meanStepsApart = apart / xy.size();
        double mx = 0, my = 0;
        for (const auto& [x, y] : xy) { mx += x; my += y; }
        mx /= xy.size();
        my /= xy.size();
        double sxy = 0, sxx = 0, syy = 0;
        for (const auto& [x, y] : xy) { sxy += (x - mx) * (y - my); sxx += (x - mx) * (x - mx); syy += (y - my) * (y - my); }
        m.nightHindCorr = sxx > 0 && syy > 0 ? sxy / std::sqrt(sxx * syy) : 0.0;
    }
    return m;
}

BoardVsPublic board_vs_consensus(const World& w, const std::string& team, int spots)
{
    BoardVsPublic b;
    for (const auto& [year, list] : w.redrafts) {
        std::map<std::string, int> became;
        for (std::size_t i = 0; i < list.size(); ++i) became[list[i]] = static_cast<int>(i) + 1;
        for (const auto& pg : w.pickGrades) {
            if (pg.year != year || !became.count(pg.playerId) || pg.consensusRank <= 0) continue;
            const int mine = pg.team == team && pg.boardRank > 0 ? pg.boardRank : team == w.userTeam ? pg.yourRank : 0;
            if (mine <= 0 || std::abs(mine - pg.consensusRank) < spots) continue;
            ++b.disagreements;
            const int truth = became.at(pg.playerId);
            if (std::abs(mine - truth) < std::abs(pg.consensusRank - truth)) ++b.youCloser;
            else if (std::abs(mine - truth) > std::abs(pg.consensusRank - truth)) ++b.publicCloser;
        }
    }
    return b;
}

} // namespace fmgmt
