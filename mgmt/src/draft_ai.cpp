// #109 AI draft logic and mock drafts (proposals/109-ai-draft-logic.md). Settings: data/draft/ai.json. Every number is
// a placeholder; the terms Rob's answers added have no sizes in the proposal (#156) and wait for his tuning yes.
#include "footballmgmt/draft_ai.h"

#include <algorithm>
#include <cctype>
#include <cmath>

#include "footballmgmt/audit.h"
#include "footballmgmt/consensus.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {

const Json& AJ(const World& w) { return w.dir.cached("draft/ai.json"); }

std::string lower(std::string s)
{
    for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string group_word(const World& w, const std::string& g)
{
    auto it = w.pd.groups.find(g);
    return it == w.pd.groups.end() ? g : lower(it->second.label);
}

bool on_club(const Player& p, const std::string& team)
{
    return p.teamId == team && (p.status == Status::Roster || p.status == Status::Reserve || p.status == Status::PracticeSquad);
}

double starter_line(const World& w, const std::string& group)
{
    return replacement_level(w, group) + w.valuationData.at("audit").value("starterMargin", 2.0);
}

// A team's draft context for its next pick, recomputed when the league moves (a pick, a day)
struct Ctx {
    std::uint64_t serial = 0;
    int day = -1;
    std::size_t hist = 0, players = 0;
    int round = 1, pickNo = 0, nextNo = 0;
    std::map<std::string, double> settled;   // slot -> the minus while settled minuses apply (rounds 1-3)
    std::map<std::string, int> starterAge;   // one-starter slot -> his starter's age (starter-quality only)
    std::map<std::string, double> picked;    // slot -> the minus for a slot picked this draft
    std::map<std::string, int> cliffTier;    // group -> the tier that runs out before the next pick
};

Ctx build_ctx(const World& w, const std::string& team)
{
    const Json& A = AJ(w);
    const Json& S = A.at("settled");
    Ctx c;
    const int year = w.upcoming_draft_year();
    // the team's next pick and the one after (numbers are set once the order is: on draft days)
    std::vector<const DraftPick*> mine;
    for (const auto& pk : w.picks)
        if (pk.year == year && pk.owner == team && pk.usedOn.empty()) mine.push_back(&pk);
    std::stable_sort(mine.begin(), mine.end(), [](const DraftPick* a, const DraftPick* b) { return a->round != b->round ? a->round < b->round : a->number < b->number; });
    if (!mine.empty()) {
        c.round = mine[0]->round;
        c.pickNo = mine[0]->number;
        c.nextNo = mine.size() > 1 ? mine[1]->number : c.pickNo + w.L.team_count();
    }
    // settled positions
    const double big = S.value("bigMinus", 8.0), mild = S.value("mildMinus", 1.5);
    const int fullAge = S.value("fullAge", 31), goneAge = S.value("goneAge", 35);
    std::vector<const Player*> club;
    for (const auto& p : w.st.players)
        if (on_club(p, team)) club.push_back(&p);
    for (const auto& slotJ : S.at("oneStarter")) {
        const std::string slot = slotJ.get<std::string>();
        const Player* best = nullptr;
        double bestOv = -1;
        for (const Player* p : club)
            if (slot_key(*p) == slot)
                if (const double ov = seen_overall(w, team, *p); ov > bestOv) { bestOv = ov; best = p; }
        double minus = 0;
        if (best && bestOv >= starter_line(w, best->group)) {
            c.starterAge[slot] = best->age;
            const double f = best->age <= fullAge ? 1.0 : best->age >= goneAge ? 0.0 : static_cast<double>(goneAge - best->age) / (goneAge - fullAge);
            minus = big * f;
        }
        for (const auto& r : w.draftHistory) // a high pick there in the last few drafts, still here
            if (r.team == team && r.year < year && r.year >= year - S.value("recentDrafts", 3) && r.round <= S.value("highPickRound", 2))
                if (const Player* p = w.player(r.playerId); p && on_club(*p, team) && slot_key(*p) == slot) minus = big;
        if (minus > 0) c.settled[slot] = minus;
    }
    for (const auto& [g, n] : w.gen.starters) {
        if (one_starter_slot(w, g) || g == "ST") continue;
        const int need = g == "OL" ? n - 1 : n; // the centre is its own slot
        int young = 0;
        for (const Player* p : club)
            if (slot_key(*p) == g && p->age <= fullAge && seen_overall(w, team, *p) >= starter_line(w, g)) ++young;
        if (need > 0 && young >= need) c.settled[g] = mild;
    }
    // picked here this draft: the minus by the earlier pick's round (the largest)
    const Json& P = A.at("pickedHere");
    for (const auto& r : w.draftHistory) {
        if (r.year != year || r.team != team) continue;
        const Player* p = w.player(r.playerId);
        if (!p) continue;
        const std::string slot = slot_key(*p);
        const auto& byRound = P.at("byRound");
        const double base = byRound[static_cast<std::size_t>(std::clamp(r.round, 1, static_cast<int>(byRound.size())) - 1)].get<double>();
        const double m = base * (one_starter_slot(w, slot) ? P.value("oneStarter", 1.0) : P.value("multi", 0.15));
        c.picked[slot] = std::max(c.picked[slot], m);
    }
    // tier cliffs: a need group whose tier runs out before the next pick
    if (c.pickNo > 0) {
        const double minNeed = A.value("cliffMinNeed", 0.5);
        std::map<std::string, std::vector<int>> tiers; // group -> tiers of the available players, board order
        for (const auto& b : team_board(w, team))
            if (const Player* p = w.player(b.playerId); p && p->status == Status::DraftProspect && p->classYear == year) tiers[p->group].push_back(tier_of_value(w, b.value));
        std::set<std::string> between;
        for (const auto& pk : w.picks)
            if (pk.year == year && pk.usedOn.empty() && pk.owner != team && pk.number > c.pickNo && pk.number < c.nextNo) between.insert(pk.owner);
        for (const auto& [g, ts] : tiers) {
            if (ts.empty() || ts.front() > 7 || need_level(w, team, g) < minNeed) continue;
            const int t = ts.front();
            const int left = static_cast<int>(std::count(ts.begin(), ts.end(), t));
            int demand = 0;
            for (const auto& o : between) demand += need_level(w, o, g) >= minNeed;
            if (demand > 0 && left <= demand) c.cliffTier[g] = t;
        }
    }
    return c;
}

const Ctx& ctx(const World& w, const std::string& team)
{
    static thread_local std::map<std::string, Ctx> cache;
    Ctx& c = cache[team];
    if (c.serial != w.serial || c.day != w.today || c.hist != w.draftHistory.size() || c.players != w.st.players.size()) {
        c = build_ctx(w, team);
        c.serial = w.serial;
        c.day = w.today;
        c.hist = w.draftHistory.size();
        c.players = w.st.players.size();
    }
    return c;
}

double need_part(const World& w, const std::string& team, const Player& p)
{
    return std::min(draft_need_bonus(w, team, p), AJ(w).value("needCap", 3.0));
}

std::string reason_of(const World& w, const std::string& team, const Player& p, const ScoreParts& s)
{
    const std::string slot = slot_key(p);
    const Ctx& c = ctx(w, team);
    if (slot == "QB" && s.settled < 1e-9 && c.starterAge.count("QB") && c.starterAge.at("QB") > AJ(w).at("settled").value("fullAge", 31))
        return "QB of the future behind a " + std::to_string(c.starterAge.at("QB")) + "-year-old starter";
    const double need = s.need, cliff = s.cliff, scar = s.scarcity;
    if (cliff > 0 && cliff >= need && cliff >= scar) return "jumped before the " + group_word(w, p.group) + " run";
    if (need >= 0.75 && need >= scar) return "fills their need at " + group_word(w, p.group);
    if (scar >= 1.0) return "the class is thin at " + group_word(w, p.group);
    return "best on their board";
}

std::vector<std::string> top_needs(const World& w, const std::string& team, std::size_t n)
{
    std::vector<std::string> out;
    for (const auto& nd : roster_audit(w, team).needs)
        if (std::find(out.begin(), out.end(), nd.group) == out.end() && out.size() < n) out.push_back(nd.group);
    return out;
}

// the research's labels for the positions-by-round mix
std::string mix_key(const Player& p)
{
    if (p.group == "OL") return p.position == "C" ? "C" : (p.position == "LG" || p.position == "RG") ? "G" : "OT";
    if (p.group == "DL") return "DT";
    if (p.group == "ST") return p.position;
    return p.group;
}

} // namespace

std::string slot_key(const Player& p)
{
    if (p.group == "OL" && p.position == "C") return "C";
    if (p.group == "ST") return p.position; // K, P, LS
    return p.group;
}

bool one_starter_slot(const World& w, const std::string& slot)
{
    for (const auto& s : AJ(w).at("settled").at("oneStarter"))
        if (s.get<std::string>() == slot) return true;
    return false;
}

double settled_minus(const World& w, const std::string& team, const Player& p, int round)
{
    if (round > AJ(w).at("settled").value("lastRound", 3)) return 0;
    const Ctx& c = ctx(w, team);
    auto it = c.settled.find(slot_key(p));
    return it == c.settled.end() ? 0.0 : it->second;
}

int settled_starter_age(const World& w, const std::string& team, const std::string& slot)
{
    const Ctx& c = ctx(w, team);
    auto it = c.starterAge.find(slot);
    return it == c.starterAge.end() ? 0 : it->second;
}

double picked_here_minus(const World& w, const std::string& team, const Player& p)
{
    const Ctx& c = ctx(w, team);
    auto it = c.picked.find(slot_key(p));
    return it == c.picked.end() ? 0.0 : it->second;
}

double need_overlay(const World& w, const std::string& team, const Player& p)
{
    return need_part(w, team, p) - settled_minus(w, team, p, ctx(w, team).round);
}

ScoreParts pick_score(const World& w, const std::string& team, const BoardEntry& b)
{
    ScoreParts s;
    const Player* p = w.player(b.playerId);
    if (!p || !w.teams.count(team)) { s.total = -1e9; return s; }
    const Json& A = AJ(w);
    const Philosophy& ph = w.teams.at(team).philosophy;
    const Ctx& c = ctx(w, team);
    s.board = b.value;
    s.lean = ph.pos(p->group);
    s.need = need_part(w, team, *p);
    s.scarcity = draft_scarcity_bonus(w, team, *p);
    s.settled = settled_minus(w, team, *p, c.round);
    s.picked = picked_here_minus(w, team, *p);
    s.character = draft_character_cost(w, team, *p);
    s.smallSchool = draft_small_school_cost(w, team, *p);
    if (auto it = c.cliffTier.find(p->group); it != c.cliffTier.end() && tier_of_value(w, b.value) == it->second) s.cliff = A.value("cliffPoints", 2.0);
    s.age = A.at("age").value("perYear", 0.1) * (A.at("age").value("refAge", 22) - p->age);
    s.total = s.board + s.lean + s.need + s.scarcity - s.settled - s.picked - s.character - s.smallSchool + s.cliff + s.age;
    s.reason = reason_of(w, team, *p, s);
    return s;
}

void draft_ai_opening(World& w, int year)
{
    Json pre = Json::object();
    for (const auto& t : w.L.teams) {
        Json tj;
        tj["needs"] = top_needs(w, t.id, 4);
        Json st = Json::object();
        for (const auto& [slot, m] : ctx(w, t.id).settled) st[slot] = m;
        tj["settled"] = st;
        tj["qbAge"] = settled_starter_age(w, t.id, "QB");
        pre[t.id] = tj;
    }
    w.draftPre[year] = pre;
}

void draft_ai_after_pick(World& w, const std::string& team)
{
    roster_audit_refresh(w, team); // point 4: the needs recomputed after every pick (the audit's cache for the team)
}

void draft_ai_close(World& w, int year)
{
    // the mocks graded against what happened
    std::map<std::string, std::string> r1; // player -> team (round 1)
    for (const auto& r : w.draftHistory)
        if (r.year == year && r.round == 1) r1[r.playerId] = r.team;
    if (auto it = w.mocks.find(year); it != w.mocks.end())
        for (auto& m : it->second) {
            m.right = m.exact = 0;
            for (const auto& mp : m.picks)
                if (auto f = r1.find(mp.playerId); f != r1.end()) { ++m.right; m.exact += f->second == mp.team; }
        }
    w.draftReports[year] = draft_report(w, year);
}

Json draft_report(const World& w, int year)
{
    const Json& O = AJ(w).at("odd");
    Json out;
    const Json pre = w.draftPre.count(year) ? w.draftPre.at(year) : Json::object();
    std::vector<const DraftRecord*> recs;
    for (const auto& r : w.draftHistory)
        if (r.year == year) recs.push_back(&r);
    const int teams = std::max(1, w.L.team_count());
    // positions by round band, per 32 picks
    std::map<std::string, std::map<std::string, double>> mix;
    std::map<std::string, int> bandPicks;
    for (const auto* r : recs) {
        const Player* p = w.player(r->playerId);
        if (!p) continue;
        const std::string band = r->round == 1 ? "r1" : r->round <= 3 ? "r2-3" : "r4-7";
        mix[band][mix_key(*p)] += 1;
        bandPicks[band]++;
    }
    Json mj;
    for (auto& [band, m] : mix) {
        Json bj;
        for (auto& [k, n] : m) bj[k] = 32.0 * n / std::max(1, bandPicks[band]);
        mj[band] = bj;
    }
    out["mixPer32"] = mj;
    // need hit rate: first-round picks at one of the team's top-4 needs before the draft
    int r1 = 0, r1Hit = 0;
    for (const auto* r : recs) {
        if (r->round != 1) continue;
        const Player* p = w.player(r->playerId);
        if (!p) continue;
        ++r1;
        if (pre.contains(r->team))
            for (const auto& g : pre.at(r->team).at("needs"))
                if (g.get<std::string>() == p->group) { ++r1Hit; break; }
    }
    out["needHitPct"] = r1 ? 100.0 * r1Hit / r1 : 0.0;
    // QBs in rounds 1-2 onto a settled QB (young starter or a recent high pick) and successors (an aging starter)
    int qbOnto = 0, qbSuccessor = 0;
    Json odd = Json::array();
    auto addOdd = [&](const DraftRecord& r, const Player& p, const std::string& why) {
        odd.push_back({{"number", r.number}, {"team", r.team}, {"player", r.playerId}, {"position", p.position}, {"why", why}, {"reason", r.reason}});
    };
    // doubling up: two at one group in rounds 1-4; a one-starter slot twice
    std::map<std::string, std::map<std::string, int>> early; // team -> group -> picks in rounds 1-4
    std::map<std::string, std::map<std::string, int>> slots;  // team -> one-starter slot -> picks
    std::map<std::string, std::vector<int>> specialists;      // K / P / LS -> rounds
    int matchR1 = 0, matchAll = 0;
    const int picks = static_cast<int>(recs.size());
    for (const auto* r : recs) {
        const Player* p = w.player(r->playerId);
        if (!p) continue;
        const std::string slot = slot_key(*p);
        if (p->group == "QB" && r->round <= 2 && pre.contains(r->team)) {
            const Json& st = pre.at(r->team).at("settled");
            const int age = pre.at(r->team).value("qbAge", 0);
            if (st.contains("QB") && st.at("QB").get<double>() >= AJ(w).at("settled").value("bigMinus", 8.0) - 1e-9) { ++qbOnto; addOdd(*r, *p, "a QB onto a young starter or a recent high pick"); }
            else if (age > 0) ++qbSuccessor;
        }
        if (r->round <= 4) early[r->team][p->group]++;
        if (one_starter_slot(w, slot)) slots[r->team][slot]++;
        if (p->group == "ST") specialists[p->position].push_back(r->round);
        if (p->group == "ST" && r->round < O.value("minSpecialistRound", 4)) addOdd(*r, *p, "a specialist before round " + std::to_string(O.value("minSpecialistRound", 4)));
        const std::string mk = mix_key(*p);
        if (r->number <= O.value("topFive", 5) && (mk == "C" || mk == "G" || p->group == "S" || p->group == "TE")) addOdd(*r, *p, "a " + mk + " in the top " + std::to_string(O.value("topFive", 5)));
        if (r->number <= O.value("topTen", 10) && p->group == "RB") addOdd(*r, *p, "a running back in the top " + std::to_string(O.value("topTen", 10)));
        if (r->round == 1 && r->consensusRank > 0 && r->consensusRank <= teams) ++matchR1;
        if (r->consensusRank > 0 && r->consensusRank <= picks) ++matchAll;
    }
    out["qbOntoSettled"] = qbOnto;
    out["qbSuccessors"] = qbSuccessor;
    int doubled = 0, slotTwice = 0;
    for (const auto& [t, gs] : early)
        for (const auto& [g, n] : gs)
            if (n >= 2) { ++doubled; break; }
    for (const auto& [t, ss] : slots)
        for (const auto& [s, n] : ss) slotTwice += n >= 2;
    out["doubledTeamsPct"] = 100.0 * doubled / teams;
    out["oneStarterTwice"] = slotTwice;
    Json sp;
    for (const auto& [k, rounds] : specialists) sp[k] = rounds;
    out["specialistRounds"] = sp;
    // trades by round (the round of the pick that moved)
    std::map<int, int> trades;
    for (const auto& t : w.pickTrades) {
        if (t.year != year || t.got.empty()) continue;
        int round = 0;
        for (const auto& pk : w.picks)
            if (pk.id == t.got.front()) round = pk.round;
        trades[round]++;
    }
    Json tj = Json::object();
    for (const auto& [r, n] : trades) tj[std::to_string(r)] = n;
    out["tradesByRound"] = tj;
    out["consensusMatchR1Pct"] = 100.0 * matchR1 / teams;
    out["consensusMatchPct"] = picks ? 100.0 * matchAll / picks : 0.0;
    out["oddPicks"] = odd;
    // the undrafted (point 10): signings per team, by group, on a roster now
    int udfa = 0, onRoster = 0;
    std::map<std::string, int> udfaGroup;
    for (const auto& p : w.st.players) {
        const auto f = w.files.find(p.id);
        if (p.classYear != year || p.bg.draftAge == 0 || p.teamId.empty() || f == w.files.end() || f->second.draftYear == year) continue;
        if (p.status == Status::DraftProspect) continue;
        ++udfa;
        udfaGroup[p.group]++;
        onRoster += p.status == Status::Roster;
    }
    out["udfaPerTeam"] = static_cast<double>(udfa) / teams;
    out["udfaOnRoster"] = onRoster;
    out["udfaByGroup"] = udfaGroup;
    out["picks"] = picks;
    return out;
}

// ------------------------------------------------------------------ mocks
namespace {

std::vector<std::string> projected_round1(const World& w, int year)
{
    // round-1 picks of the class, ordered by this season's record so far (worst first), else last season's order
    std::map<std::string, std::pair<int, int>> rec; // won, games
    for (const auto& r : w.season.results) {
        rec[r.home].second++;
        rec[r.away].second++;
        if (r.homeScore > r.awayScore) rec[r.home].first++;
        else if (r.awayScore > r.homeScore) rec[r.away].first++;
    }
    std::map<std::string, int> last;
    for (std::size_t i = 0; i < w.lastDraftOrder.size(); ++i) last[w.lastDraftOrder[i]] = static_cast<int>(i);
    std::vector<const DraftPick*> r1;
    for (const auto& pk : w.picks)
        if (pk.year == year && pk.round == 1 && !pk.comp) r1.push_back(&pk);
    const bool useSeason = year == w.year.season + 1 && !w.season.results.empty();
    std::stable_sort(r1.begin(), r1.end(), [&](const DraftPick* a, const DraftPick* b) {
        if (useSeason) {
            const auto ra = rec[a->original], rb = rec[b->original];
            const double pa = ra.second ? static_cast<double>(ra.first) / ra.second : 0.5, pb = rb.second ? static_cast<double>(rb.first) / rb.second : 0.5;
            if (pa != pb) return pa < pb;
        }
        return last[a->original] < last[b->original];
    });
    std::vector<std::string> out;
    for (const DraftPick* p : r1) out.push_back(p->owner);
    return out;
}

} // namespace

MockDraft run_mock(const World& w, const std::string& outletId, const std::string& label)
{
    const Json& M = AJ(w).at("mocks");
    Json outlet;
    for (const auto& o : M.at("outlets"))
        if (o.value("id", "") == outletId) outlet = o;
    MockDraft m;
    m.year = w.upcoming_draft_year();
    m.day = w.today;
    m.outlet = outletId;
    m.label = label;
    if (outlet.is_null()) return m;
    const auto board = consensus_on(w, m.year, -1);
    const KeyedNoise kn{w.seed ^ Rng::hash("mock/" + outletId + "/" + std::to_string(m.year) + "/" + std::to_string(w.today))};
    const double noise = outlet.value("noise", 2.0), needW = outlet.value("needWeight", 1.0);
    const Json& P = AJ(w).at("pickedHere");
    std::set<std::string> taken;
    std::map<std::string, std::set<std::string>> mine; // team -> slots it took in this mock
    int n = 0;
    for (const auto& team : projected_round1(w, m.year)) {
        ++n;
        std::string best;
        double bestS = -1e18;
        ScoreParts bp;
        for (std::size_t i = 0; i < board.size() && i < 120; ++i) {
            const auto& b = board[i];
            const Player* p = w.player(b.playerId);
            if (!p || taken.count(b.playerId)) continue;
            ScoreParts s;
            s.board = b.value;
            s.need = needW * need_part(w, team, *p);
            s.settled = settled_minus(w, team, *p, 1);
            s.picked = mine[team].count(slot_key(*p)) ? P.at("byRound")[0].get<double>() * (one_starter_slot(w, slot_key(*p)) ? P.value("oneStarter", 1.0) : P.value("multi", 0.15)) : 0.0;
            s.total = s.board + s.need - s.settled - s.picked + noise * kn.gauss(b.playerId);
            if (s.total > bestS) { bestS = s.total; best = b.playerId; bp = s; }
        }
        if (best.empty()) break;
        taken.insert(best);
        mine[team].insert(slot_key(*w.player(best)));
        m.picks.push_back({n, team, best, reason_of(w, team, *w.player(best), bp)});
    }
    return m;
}

void mocks_daily(World& w)
{
    const int year = w.upcoming_draft_year();
    const PublicCalendar cal = public_calendar(w, year);
    if (w.today >= cal.draft) return;
    const Json& M = AJ(w).at("mocks");
    std::string label;
    const CivilDate cd = civil(w.today);
    if (cd.day == 1 && w.today > cal.august)
        for (const auto& m : M.at("months"))
            if (m.get<int>() == cd.month) label = "month " + std::to_string(cd.month);
    for (const auto& e : M.at("afterEvents")) {
        const std::string ev = e.get<std::string>();
        if ((ev == "combine" && w.today == cal.combine + 1) || (ev == "prodays" && w.today == cal.proDays + 1)) label = "after " + ev;
    }
    if (label.empty()) return;
    for (const auto& o : M.at("outlets")) w.mocks[year].push_back(run_mock(w, o.value("id", ""), label));
    for (auto it = w.mocks.begin(); it != w.mocks.end();) // keep ten drafts of mocks (track records)
        it = it->first < year - 10 ? w.mocks.erase(it) : std::next(it);
}

MockRange mock_range(const World& w, const std::string& playerId)
{
    MockRange r;
    auto it = w.mocks.find(w.upcoming_draft_year());
    if (it == w.mocks.end()) return r;
    std::map<std::string, const MockDraft*> latest;
    for (const auto& m : it->second) latest[m.outlet] = &m;
    for (const auto& [o, m] : latest)
        for (const auto& p : m->picks)
            if (p.playerId == playerId) {
                r.lo = r.n == 0 ? p.number : std::min(r.lo, p.number);
                r.hi = std::max(r.hi, p.number);
                ++r.n;
            }
    return r;
}

std::vector<OutletRecord> mock_track_records(const World& w)
{
    std::vector<OutletRecord> out;
    for (const auto& o : AJ(w).at("mocks").at("outlets")) {
        OutletRecord r;
        r.outlet = o.value("id", "");
        r.name = o.value("name", r.outlet);
        double right = 0, exact = 0;
        for (const auto& [y, ms] : w.mocks) {
            const MockDraft* last = nullptr;
            for (const auto& m : ms)
                if (m.outlet == r.outlet && m.right >= 0) last = &m;
            if (!last) continue;
            ++r.mocks;
            right += last->right;
            exact += last->exact;
        }
        if (r.mocks) { r.right = right / r.mocks; r.exact = exact / r.mocks; }
        out.push_back(r);
    }
    return out;
}

PostDraftPage post_draft_page(const World& w, const std::string& team, int year)
{
    PostDraftPage pg;
    pg.team = team;
    pg.year = year;
    std::set<std::string> groups;
    for (const auto& r : w.draftHistory)
        if (r.year == year && r.team == team) {
            pg.picks.push_back(r);
            if (const Player* p = w.player(r.playerId)) groups.insert(p->group);
        }
    if (auto it = w.draftPre.find(year); it != w.draftPre.end() && it->second.contains(team))
        for (const auto& g : it->second.at(team).at("needs")) {
            const std::string s = g.get<std::string>();
            pg.needsBefore.push_back(s);
            (groups.count(s) ? pg.needsFilled : pg.needsLeft).push_back(s);
        }
    for (const auto& t : w.pickTrades)
        if (t.year == year && (t.from == team || t.to == team)) pg.trades.push_back(t);
    return pg;
}

} // namespace fmgmt
