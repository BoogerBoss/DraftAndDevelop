#include "footballmgmt/draft.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/class_tiers.h"
#include "footballmgmt/consensus.h"
#include "footballmgmt/draft_ai.h"
#include "footballmgmt/draft_grades.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/likelihood.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/scouting.h"

namespace fmgmt {

DraftData load_draft_data(const DataDir& dir)
{
    const Json j = dir.load("draft/draft.json");
    Problems p("draft/draft.json");
    DraftData d;
    d.rounds = get_int(j, "rounds", p);
    d.classesAhead = get_int(j, "classesAhead", p);
    d.juniorShare = get_num(j, "juniorShare", p);
    const Json& dc = j.at("declareChance");
    d.declareTop = dc.at("top");
    d.declareBottom = dc.at("bottom");
    d.declareTopRank = dc.at("topRank");
    d.declareBottomRank = dc.at("bottomRank");
    for (const auto& x : j.at("clockMinutes")) d.clockMinutes.push_back(x);
    for (const auto& x : j.at("pickValue")) d.pickValue.push_back({x[0].get<int>(), x[1].get<double>()});
    d.futureDiscount = get_num(j, "futureDiscount", p);
    const Json& tu = j.at("tradeUp");
    d.tuMinGap = tu.at("minBoardGap");
    d.tuPremium = tu.at("premium");
    d.tuOwnerGain = tu.at("ownerMinGain");
    d.tuMaxPicks = tu.at("maxPicksPackage");
    d.tuMaxTrades = tu.at("maxTradesPerDraft");
    d.tuCallScale = tu.value("callScale", 1.0);
    d.tuLookAhead = tu.at("lookAhead");
    d.needPerStarter = j.at("need").at("perMissingStarter");
    d.scarcityPoints = j.at("need").value("scarcityPoints", 3.0);
    for (auto it = j.at("need").at("depthGoal").begin(); it != j.at("need").at("depthGoal").end(); ++it) d.depthGoal[it.key()] = it.value();
    const Json& c = j.at("comp");
    d.compMinApyShare = c.at("minApyShareOfCap");
    for (const auto& x : c.at("rounds")) d.compRounds.push_back({x[0].get<double>(), x[1].get<int>()});
    d.compSnapBonus = c.at("snapBonus");
    d.compProBowlBonus = c.at("proBowlBonus");
    d.compMaxPerTeam = c.at("maxPerTeam");
    d.compPerYear = c.at("perYear");
    d.compTopUp = c.at("topUp");
    d.compFirstRound = c.at("firstRound");
    d.compLastRound = c.at("lastRound");
    d.staffHireRound = j.at("staffHirePicks").at("round");
    d.staffHireDrafts = j.at("staffHirePicks").at("drafts");
    for (std::size_t i = 1; i < d.pickValue.size(); ++i)
        if (d.pickValue[i].first <= d.pickValue[i - 1].first || d.pickValue[i].second > d.pickValue[i - 1].second) p.add("pickValue must fall as picks rise");
    d.philosophy = dir.load("ai/philosophies.json");
    d.tradeDown = j.value("tradeDown", Json::object());
    d.futurePicks = j.value("futurePicks", Json::object());
    d.tuPremiumMin = tu.value("premiumMin", 0.05);
    d.tuPremiumMax = tu.value("premiumMax", 0.25);
    d.tuQbPremiumMax = tu.value("qbPremiumMax", 0.4);
    d.classTiers = j.at("classTiers");
    p.throw_if_any();
    return d;
}

namespace {

double interp_log(const std::vector<std::pair<int, double>>& a, double x)
{
    if (x <= a.front().first) return a.front().second;
    if (x >= a.back().first) return a.back().second;
    for (std::size_t i = 1; i < a.size(); ++i)
        if (x <= a[i].first) {
            const double t = (x - a[i - 1].first) / (a[i].first - a[i - 1].first);
            return std::exp(std::log(a[i - 1].second) + t * (std::log(a[i].second) - std::log(a[i - 1].second)));
        }
    return a.back().second;
}

int first_tradable_year(const World& w) { return w.upcoming_draft_year(); }

std::string pick_id(int year, int round, const std::string& team, const std::string& suffix = "") { return std::to_string(year) + "-R" + std::to_string(round) + "-" + team + suffix; }

// true draft-value rank of the class (the truth, for the draft-room report only)
std::map<std::string, int> true_ranks(const World& w, const std::vector<const Player*>& cls)
{
    std::vector<std::pair<double, std::string>> v;
    for (const Player* p : cls) v.push_back({draft_value(w.pd, *p, p->overall, p->potential(w.pd)), p->id});
    std::sort(v.rbegin(), v.rend());
    std::map<std::string, int> r;
    for (std::size_t i = 0; i < v.size(); ++i) r[v[i].second] = static_cast<int>(i) + 1;
    return r;
}

// Scarcity (class-strength swings): how many prospects at a position the team's board rates in the
// class's top 64, against what an average class would hold. A thin group lifts each of its prospects.
double scarcity_bonus(const World& w, const std::string& team, const Player& p)
{
    const auto board = w.boardCache.count(team) ? w.boardCache.at(team) : std::vector<BoardEntry>{};
    if (board.empty()) return 0;
    int have = 0;
    for (std::size_t i = 0; i < board.size() && i < 64; ++i)
        if (const Player* q = w.player(board[i].playerId); q && q->group == p.group) ++have;
    double share = 0, sum = 0;
    for (const auto& [g, s] : w.gen.classGroupShares) { sum += s; if (g == p.group) share = s; }
    const double expected = sum > 0 ? 64.0 * share / sum : 0;
    if (expected <= 0) return 0;
    return std::clamp((expected - have) / expected, -0.5, 0.8) * w.draftData.scarcityPoints;
}

// The AI's score for a prospect at this pick.
double ai_score(const World& w, const std::string& team, const BoardEntry& b)
{
    const Player* p = w.player(b.playerId);
    if (!p) return -1e9;
    const Philosophy& ph = w.teams.at(team).philosophy;
    // #44 A3: the GM's method acts through value: his sliders, his horizon's need, his tolerance for character risk and
    // his trust in small-school reads. #109: the score rebuilt from those parts (need a capped tiebreak, settled
    // positions and positions already picked push away, tier cliffs, an age tiebreak): draft_ai.h
    (void)ph;
    return pick_score(w, team, b).total;
}

std::set<std::string> drafted_ids(const World& w, int year)
{
    std::set<std::string> s;
    for (const auto& pk : w.picks)
        if (pk.year == year && !pk.usedOn.empty()) s.insert(pk.usedOn);
    return s;
}

} // namespace

double draft_scarcity_bonus(const World& w, const std::string& team, const Player& p) { return scarcity_bonus(w, team, p); }

// ------------------------------------------------------------------ picks
void ensure_picks(World& w)
{
    const int first = first_tradable_year(w);
    std::set<std::string> have;
    for (const auto& p : w.picks) have.insert(p.id);
    for (int y = first; y < first + w.rules.leagueAndCap.tradeFutureDrafts; ++y)
        for (const auto& t : w.L.teams)
            for (int r = 1; r <= w.draftData.rounds; ++r) {
                const std::string id = pick_id(y, r, t.id);
                if (have.count(id)) continue;
                DraftPick pk;
                pk.id = id;
                pk.year = y;
                pk.round = r;
                pk.original = pk.owner = t.id;
                w.picks.push_back(pk);
            }
}

std::vector<DraftPick*> draft_order(World& w, int year)
{
    std::map<std::string, int> pos;
    for (std::size_t i = 0; i < w.lastDraftOrder.size(); ++i) pos[w.lastDraftOrder[i]] = static_cast<int>(i);
    std::vector<DraftPick*> out;
    for (auto& p : w.picks)
        if (p.year == year) out.push_back(&p);
    std::stable_sort(out.begin(), out.end(), [&](const DraftPick* a, const DraftPick* b) {
        if (a->round != b->round) return a->round < b->round;
        if (a->comp != b->comp) return !a->comp; // comp picks at the end of the round
        if (a->comp) return a->compValue > b->compValue;
        return pos[a->original] < pos[b->original];
    });
    for (std::size_t i = 0; i < out.size(); ++i) out[i]->number = static_cast<int>(i) + 1;
    return out;
}

double pick_value(const World& w, int n) { return interp_log(w.draftData.pickValue, n); }

double future_pick_factor(const World& w, int yearsOut, bool draftDay, const std::string& team)
{
    if (yearsOut <= 0) return 1.0;
    const Json& F = w.draftData.futurePicks;
    if (F.is_null() || F.empty()) return std::pow(w.draftData.futureDiscount, yearsOut);
    const Json& arr = F.at(draftDay ? "draftDay" : "playerTrades");
    double f = arr[static_cast<std::size_t>(std::min<int>(yearsOut, static_cast<int>(arr.size())) - 1)].get<double>();
    (void)team; // AV2 (#9 section 5): the GM's lean no longer shifts future picks; AV3's horizon factor prices it once
    return std::clamp(f, 0.2, 1.0);
}

double pick_value(const World& w, const DraftPick& p) { return pick_value(w, p, false, ""); }

double pick_value(const World& w, const DraftPick& p, bool draftDay, const std::string& team)
{
    if (p.number > 0 && p.year == w.upcoming_draft_year()) return pick_value(w, p.number);
    const int teams = w.L.team_count();
    const double mid = (p.round - 1) * teams + teams / 2.0;
    return pick_value(w, static_cast<int>(mid)) * future_pick_factor(w, p.year - w.upcoming_draft_year(), draftDay, team);
}

DraftPick* find_pick(World& w, const std::string& id)
{
    for (auto& p : w.picks)
        if (p.id == id) return &p;
    return nullptr;
}

std::vector<DraftPick*> picks_of(World& w, const std::string& team, int year)
{
    std::vector<DraftPick*> out;
    for (auto& p : w.picks)
        if (p.owner == team && p.usedOn.empty() && (year == 0 || p.year == year) && p.year >= w.upcoming_draft_year()) out.push_back(&p);
    std::stable_sort(out.begin(), out.end(), [](const DraftPick* a, const DraftPick* b) { return a->year != b->year ? a->year < b->year : a->round != b->round ? a->round < b->round : a->number < b->number; });
    return out;
}

std::string trade_picks(World& w, const std::string& from, const std::string& to, const std::vector<std::string>& ids)
{
    const int first = first_tradable_year(w), last = first + w.rules.leagueAndCap.tradeFutureDrafts - 1;
    for (const auto& id : ids) {
        DraftPick* p = find_pick(w, id);
        if (!p) return "unknown pick " + id;
        if (p->owner != from) return id + " belongs to " + p->owner + ", not " + from;
        if (!p->usedOn.empty()) return id + " has been used";
        if (p->year < first || p->year > last) return id + " is outside the tradable drafts (" + std::to_string(first) + "-" + std::to_string(last) + ")";
    }
    for (const auto& id : ids) {
        DraftPick* p = find_pick(w, id);
        p->owner = to;
        w.log_tx(from, "pick_traded", "", id, to);
    }
    return "";
}

std::string set_pick_condition(World& w, const std::string& id, const PickCondition& c)
{
    DraftPick* p = find_pick(w, id);
    if (!p) return "unknown pick " + id;
    if (!p->usedOn.empty()) return "the pick has been used";
    static const std::set<std::string> kinds = {"snap_share", "games_started", "playoffs", "re_signed", "pro_bowl"};
    if (!kinds.count(c.kind)) return "unknown condition " + c.kind;
    p->condition = c;
    return "";
}

void resolve_pick_conditions(World& w)
{
    const int s = w.year.season;
    for (auto& p : w.picks) {
        if (!p.condition || p.condition->resolved || p.condition->season != s) continue;
        PickCondition& c = *p.condition;
        bool met = false;
        const SeasonLine* l = w.files.count(c.playerId) ? w.files.at(c.playerId).line_of(s) : nullptr;
        if (c.kind == "snap_share") met = l && l->snaps / std::max(1.0, static_cast<double>(w.rules.leagueAndCap.seasonGames)) >= c.threshold;
        else if (c.kind == "games_started") met = l && l->gamesStarted >= c.threshold;
        else if (c.kind == "pro_bowl") met = l && l->proBowl > 0;
        else if (c.kind == "playoffs") met = !w.season.standings.teams.empty() && w.season.standings.of(c.playerId).seed > 0;
        else if (c.kind == "re_signed") {
            auto it = w.contracts.find(c.playerId);
            met = it != w.contracts.end() && it->second.last_real_season() > s;
        }
        c.resolved = true;
        c.met = met;
        if (met) p.round = std::clamp(p.round + c.roundShift, 1, w.draftData.rounds);
        w.log_tx(p.owner, "pick_condition", c.playerId, p.id + ": " + c.text + (met ? " — met, now round " + std::to_string(p.round) : " — not met"));
    }
}

// ------------------------------------------------------------------ classes
std::vector<const Player*> current_class(const World& w)
{
    const int y = w.upcoming_draft_year();
    std::vector<const Player*> out;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == y) out.push_back(&p);
    return out;
}

void generate_classes(World& w)
{
    const int first = w.upcoming_draft_year();
    for (int y = first; y < first + w.draftData.classesAhead; ++y) {
        int have = 0;
        for (const auto& p : w.st.players) have += p.status == Status::DraftProspect && p.classYear == y;
        if (have > 0) continue;
        PlayerGenerator pg(w.pd, w.gen);
        pg.next_id = w.st.nextPlayerId;
        pg.note(w.st.players); // the class's surnames spread over openings the league uses least
        Rng r(w.seed ^ Rng::hash("class/" + std::to_string(y)));
        ClassStrength cs;
        auto cls = pg.draft_class(w.L.team_count(), y, r, nullptr, &cs, &w.positionTrend);
        w.classStrength[y] = cs;
        w.st.nextPlayerId = pg.next_id;
        Rng br = r.fork("backdate");
        for (auto& p : cls) {
            p.classYear = y;
            // #2 section 6: a class is generated at its draft-day truth; one generated a year early is back-dated a
            // college year (a year younger, the year's growth undone; the real college year is rolled at the rollover)
            for (int k = 0; k < y - first; ++k) {
                college_year(w.pd, w.gen.prog, p, br, true);
                p.age -= 1;
                p.bg.draftAge = p.age + 1;
            }
            w.st.players.push_back(std::move(p));
        }
        w.reindex();
        for (auto& p : w.st.players)
            if (p.status == Status::DraftProspect && p.classYear == y) w.file(p.id).junior = p.bg.junior; // every prospect gets his file now
        w.log_tx("", "class", "", std::to_string(y) + " draft class generated (" + std::to_string(cls.size()) + " prospects)");
        init_scheme_knowledge(w); // #3: the new class's college schemes
    }
}

void junior_declarations(World& w)
{
    // the upcoming draft is next league year's
    const int y = w.year.season + 1;
    std::vector<const Player*> cls;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == y) cls.push_back(&p);
    const auto board = consensus_on(w, y, -1); // #38: his public rank on the day (the full rank, hidden past 200)
    (void)cls;
    Rng r = w.rng("declarations");
    int back = 0;
    for (const auto& b : board) {
        Player* p = w.player(b.playerId);
        PlayerFile& f = w.file(b.playerId);
        if (!f.junior) continue;
        // by his public rank; #2 section 6: personality moves it (likelihood.h; the same sum the draft board's word reads)
        const double chance = declare_chance(w, *p, b.rank, 1.0);
        f.junior = false;
        if (r.chance(chance)) continue;
        p->classYear = y + 1; // back to school for another year
        ++back;
        w.log_tx("", "returns_to_school", p->id, "projected #" + std::to_string(b.rank) + " on the consensus board");
    }
    w.boardCache.clear();
    w.log_tx("", "event", "", std::to_string(back) + " underclassmen went back to school");
}

// ------------------------------------------------------------------ boards
std::vector<BoardEntry> consensus_board(const World& w)
{
    return consensus_on(w, 0, -1); // #38: the crowd that learns (consensus.h)
}

namespace {

void build_boards(World& w)
{
    const int y = w.upcoming_draft_year();
    if (w.boardCacheYear == y && !w.boardCache.empty()) return;
    w.boardCache.clear();
    w.boardCacheYear = y;
    w.st.draftClassYear = y;
    const auto pub = consensus_board(w);
    w.boardCache[""] = pub;
    const std::vector<ScoutAssignment> assign; // FS7: the scouting jobs have already put the weeks into the stored knowledge
    ScoutingInputs in{&w.st, &w.sd, &w.fog, &w.pd, &w.gen, &assign, &pub, 0};
    std::set<std::string> medical; // #33 9: injured prospects and those with a history
    for (const Player* p : w.st.draft_class())
        if (auto f = w.files.find(p->id); f != w.files.end() && f->second.medicalFlag) medical.insert(p->id);
    in.lowCertainty = &medical;
    in.world = &w; // FS2: the stored knowledge
    in.lowCertaintyMult = w.healthData.at("prospects").value("certainty", 0.7);
    for (const auto& t : w.L.teams) {
        w.boardCache[t.id] = build_team_knowledge(in, t.id, false).directorBoard;
        apply_blind_spots(w, t.id, w.boardCache[t.id]); // #38 7: the public's blind spots, by the team's scouting
    }
}

} // namespace

std::vector<BoardEntry> team_board(const World& w, const std::string& team)
{
    auto it = w.boardCache.find(team);
    if (it != w.boardCache.end() && w.boardCacheYear == w.upcoming_draft_year()) return it->second;
    return consensus_board(w);
}

std::map<std::string, std::string> pundit_view(const World& w, int year)
{
    std::vector<const Player*> cls;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == year) cls.push_back(&p);
    const auto board = public_board(w.fog, w.pd, cls, w.seed ^ Rng::hash("pundits/" + std::to_string(year)));
    // judge talent without the positional draft-value shift (or kickers would always look barren)
    std::vector<std::pair<double, std::string>> v;
    for (const auto& b : board)
        if (const Player* q = w.player(b.playerId)) v.push_back({b.value - draft_role(w.pd, *q).shift, q->group});
    std::sort(v.rbegin(), v.rend());
    const std::size_t top = std::min<std::size_t>(128, v.size());
    std::map<std::string, int> have;
    for (std::size_t i = 0; i < top; ++i) have[v[i].second]++;
    double sum = 0;
    for (const auto& [g, s] : w.gen.classGroupShares) sum += s;
    std::map<std::string, std::string> out;
    for (const auto& [g, s] : w.gen.classGroupShares) {
        const double expected = static_cast<double>(top) * s / sum, r = expected > 0 ? have[g] / expected : 1.0;
        out[g] = r >= 1.9 ? "elite" : r >= 1.35 ? "deep" : r <= 0.25 ? "barren" : r <= 0.6 ? "weak" : "normal";
    }    return out;
}

// ------------------------------------------------------------------ the draft
namespace {

void execute_pick(World& w, DraftPick& pk, const std::string& playerId, const std::string& note)
{
    // soak diagnostic: what the drafting staff saw of a character risk when they took him
    if (const Player* cp = w.player(playerId); cp && w.pd.trait("professionalism") >= 0 && cp->personality[static_cast<std::size_t>(w.pd.trait("professionalism"))] <= 7) {
        const std::string band = pk.round <= 2 ? "early" : "late";
        const double known = known_pct(w, pk.owner, *cp, TrCharacter);
        const double cost = draft_character_cost(w, pk.owner, *cp);
        auto& D = w.charDiag;
        D[band + "Picks"] += 1;
        D[band + "Known"] += known;
        D[band + "Seen"] += cost > 0 ? 1 : 0;
        D[band + "Cost"] += cost;
    }
    Player* p = w.player(playerId);
    PlayerFile& f = w.file(playerId);
    f.draftRound = pk.round;
    f.draftPick = pk.number;
    // room on the 90 if needed
    // (yours: the staff pop-up makes room before the draft day, or you do)
    if (w.count(pk.owner, Status::Roster) >= w.rules.roster.offseasonRosterSize && !staff_hold(w, pk.owner, "room"))
        if (Player* c = cut_candidate(w, pk.owner, p->group)) release_player(w, pk.owner, c->id, "room for a draft pick");
    if (!sign_player(w, pk.owner, playerId, Status::Roster, "draft").empty() && !staff_hold(w, pk.owner, "cap")) {
        // no cap room for the rookie deal: make some and try again
        const auto [total, bonus] = rookie_scale(w, rookie_scale_pick(w, pk.number), w.year.season);
        ai_make_cap_room(w, pk.owner, total / 4 + bonus);
        sign_player(w, pk.owner, playerId, Status::Roster, "draft");
    }
    // #42 A6: a tough agent sometimes holds a top pick out of camp over his deal's terms
    if (const int delay = rookie_signing_delay(w, playerId, pk.number); delay > 0) {
        f.holdoutUntil = std::max(f.holdoutUntil, w.today + delay);
        w.log_tx(pk.owner, "rookie_holdout", playerId, "his agent holds out for better terms (" + std::to_string(delay) + " days)");
    }
    pk.usedOn = playerId;
    f.draftedBy = pk.owner;
    f.draftYear = pk.year;
    p->draftYear = pk.year;
    DraftRecord rec;
    rec.year = pk.year;
    rec.number = pk.number;
    rec.round = pk.round;
    rec.team = pk.owner;
    rec.original = pk.original;
    rec.playerId = playerId;
    rec.note = note;
    const auto& cons = w.boardCache.count("") ? w.boardCache.at("") : std::vector<BoardEntry>{};
    for (const auto& b : cons)
        if (b.playerId == playerId) rec.consensusRank = b.rank;
    for (const auto& b : team_board(w, pk.owner))
        if (b.playerId == playerId) rec.boardRank = b.rank;
    w.draftHistory.push_back(rec);
    grade_pick_night(w, w.draftHistory.back()); // #76: the instant grades on the pick's card
}

// The value the team's board puts on the k-th best still-available prospect.
double kth_available(const World& w, const std::string& team, const std::set<std::string>& gone, int k)
{
    std::vector<double> s;
    for (const auto& b : team_board(w, team))
        if (!gone.count(b.playerId)) s.push_back(ai_score(w, team, b));
    std::sort(s.rbegin(), s.rend());
    return k >= 1 && k <= static_cast<int>(s.size()) ? s[static_cast<std::size_t>(k - 1)] : 0;
}

// This draft's trades so far, from the saved pick trades (audit Part 3: a file-static counter, which a save loaded
// mid-draft - or a second league in the same process - reset). Every pick trade is a draft-day one (try_trade_up).
int trades_this_draft(const World& w, int year)
{
    int n = 0;
    for (const auto& t : w.pickTrades) n += t.year == year;
    return n;
}

// A team moves up to `pk` (or, MG24M, the owner shops `pk` and moves down: `ownerShops`).
void try_trade_up(World& w, DraftPick& pk, std::vector<DraftPick*>& order, std::set<std::string>& gone, bool ownerShops = false)
{
    const auto& d = w.draftData;
    if (trades_this_draft(w, pk.year) >= d.tuMaxTrades) return;
    Rng r = w.rng((ownerShops ? "trade-down/" : "trade-up/") + pk.id);
    if (!r.chance(d.tuCallScale)) return; // #62: is this pick in play at all (the count comes from odds, not the cap)
    const double ownerTop = kth_available(w, pk.owner, gone, 1), ownerNext = kth_available(w, pk.owner, gone, 4);
    if (!ownerShops && ownerTop - ownerNext > d.tuMinGap * 1.5) return; // the owner wants his man
    if (ownerShops) {
        // nobody it rates is left (its best now is about what it could still get `lookAhead` picks later), or
        // it reads this year's class as weak in the pick's tier and would rather move into next year
        const int ahead = d.tradeDown.value("lookAhead", 10);
        const std::string view = class_tier_view(w, pk.owner, pk.year, tier_of_round(w, pk.round));
        const bool weak = view == "weak" || view == "barren";
        const Philosophy& oph = w.teams.at(pk.owner).philosophy;
        const double lean = (21.0 - oph.get("draft_lean")) / 10.0; // trade-down GMs shop more
        if (!weak && ownerTop - kth_available(w, pk.owner, gone, ahead) > d.tradeDown.value("maxBoardGap", 1.0)) return;
        if (!r.chance((weak ? d.tradeDown.value("weakClassChance", 0.5) : d.tradeDown.value("chance", 0.45)) * oph.get("aggressive") / 10.0 * lean)) return;
    }
    // the premium for moving up: 5-25 %, up to 40 % when a QB is the target (MG24M)
    bool qbTarget = false;
    {
        double best = -1e18;
        for (const auto& b : team_board(w, pk.owner))
            if (!gone.count(b.playerId) && b.value > best) { best = b.value; const Player* q = w.player(b.playerId); qbTarget = q && q->group == "QB"; }
    }
    const double premium = d.tuPremiumMin + r.unit() * ((qbTarget ? d.tuQbPremiumMax : d.tuPremiumMax) - d.tuPremiumMin);
    const double need = pick_value(w, pk.number) * (1.0 + premium);
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams)
        if (t.id != pk.owner) teams.push_back(t.id);
    r.shuffle(teams);
    for (const auto& t : teams) {
        const Philosophy& ph = w.teams.at(t).philosophy;
        if (!r.chance(ph.get("aggressive") / (ownerShops ? 20.0 : 40.0) * ph.get("draft_lean") / 10.0)) continue; // trade-up GMs call more
        // this team's next pick this draft
        DraftPick* mine = nullptr;
        for (DraftPick* q : order)
            if (q->owner == t && q->usedOn.empty() && q->number > pk.number) { mine = q; break; }
        if (!mine || mine->number - pk.number > d.tuLookAhead * 3 || mine->number - pk.number < 3) continue;
        const double top = kth_available(w, t, gone, 1), atMine = kth_available(w, t, gone, mine->number - pk.number + 1);
        if (top - atMine < d.tuMinGap) continue;
        // package: my pick, then my later picks (this year, then next) until the chart says it's enough
        std::vector<DraftPick*> pkg{mine};
        double val = pick_value(w, *mine);
        for (DraftPick* q : picks_of(w, t))
            if (val < need && q != mine && static_cast<int>(pkg.size()) < d.tuMaxPicks) { pkg.push_back(q); val += pick_value(w, *q, true, t); }
        if (val < pick_value(w, pk.number)) continue; // the mover pays at least the chart value (the package hit its size limit short of it)
        double ownerSees = 0;
        for (DraftPick* q : pkg) ownerSees += pick_value(w, *q, true, pk.owner) * (1.0 + pick_class_adj(w, pk.owner, *q));
        if (ownerSees < pick_value(w, pk.number) * (1.0 + pick_class_adj(w, pk.owner, pk)) * (1.0 + d.tuOwnerGain)) continue;
        std::vector<std::string> gave;
        for (DraftPick* q : pkg) gave.push_back(q->id);
        const std::string owner = pk.owner;
        if (!trade_picks(w, t, owner, gave).empty() || !trade_picks(w, owner, t, {pk.id}).empty()) continue;
        PickTrade tr;
        tr.day = w.today;
        tr.year = pk.year;
        tr.from = owner;
        tr.to = t;
        tr.gave = gave;
        tr.got = {pk.id};
        tr.valueGiven = val;
        tr.valueGot = pick_value(w, pk.number);
        tr.note = ownerShops ? owner + " trades down from #" + std::to_string(pk.number) + " (" + t + " moves up)" : t + " moves up to #" + std::to_string(pk.number);
        w.pickTrades.push_back(tr);
        w.log_tx(t, "draft_trade", "", tr.note + " from " + owner, owner);
        return;
    }
}

} // namespace

void run_draft_rounds(World& w, int firstRound, int lastRound)
{
    const int year = w.upcoming_draft_year();
    // the draft's opening (once: a live draft runs the first round in several calls)
    bool opening = firstRound == 1;
    if (opening)
        for (const DraftPick* pk : draft_order(w, year))
            if (pk->round == 1 && !pk->usedOn.empty()) opening = false;
    if (opening) {
        w.classPundits[year] = pundit_view(w, year);
        // MG24M: each tier's truth and every team's (and the public's) view on draft day
        Json h = Json::object();
        const auto truth = class_tier_truth(w, year);
        for (const auto& [tier, level] : truth) {
            Json tj;
            tj["truth"] = level;
            tj["public"] = class_tier_view(w, "", year, tier);
            Json teams = Json::object();
            for (const auto& t : w.L.teams) teams[t.id] = class_tier_view(w, t.id, year, tier);
            tj["teams"] = teams;
            h[tier] = tj;
        }
        w.tierHistory[year] = h;
    }
    build_boards(w);
    auto order = draft_order(w, year);
    if (opening) draft_ai_opening(w, year); // #109: each team's needs and settled positions before the draft
    std::set<std::string> gone = drafted_ids(w, year);
    const auto cls = current_class(w);
    std::set<std::string> eligible;
    for (const Player* p : cls) eligible.insert(p->id);
    for (DraftPick* pk : order) {
        if (pk->round < firstRound || pk->round > lastRound || !pk->usedOn.empty()) continue;
        if (w.draftStop && w.draftStop(w, *pk)) break; // ui-prototype: the live draft stops here
        if (staff_hold(w, pk->owner, "draft")) break;  // the staff pop-up (Rob 2026-12-12): your pick is yours; the draft waits on it
        try_trade_up(w, *pk, order, gone);
        try_trade_up(w, *pk, order, gone, true); // MG24M: or the owner trades down
        // the owner's choice: best AI score among the available prospects on his board
        const std::string team = pk->owner;
        std::string pid;
        double bestS = -1e18;
        const auto board = team_board(w, team);
        // #38 5: the team's marks on its board (the user's director picks by them): a pinned player still there first,
        // never one flagged don't-draft
        const BoardMarks* marks = w.boardMarks.count(team) ? &w.boardMarks.at(team) : nullptr;
        bool pinned = false;
        if (marks)
            for (const auto& pin : marks->pins)
                if (!gone.count(pin) && eligible.count(pin) && !marks->dontDraft.count(pin)) { pid = pin; pinned = true; break; }
        if (pid.empty())
            for (const auto& b : board) {
                if (gone.count(b.playerId) || !eligible.count(b.playerId) || (marks && marks->dontDraft.count(b.playerId))) continue;
                const double s = ai_score(w, team, b);
                if (s > bestS) { bestS = s; pid = b.playerId; }
            }
        if (pid.empty()) continue;
        std::string why = pinned ? "pinned on the board" : "best on their board";
        if (!pinned)
            for (const auto& b : board)
                if (b.playerId == pid) why = pick_score(w, team, b).reason;
        execute_pick(w, *pk, pid, pk->original != team ? "via " + pk->original : "");
        w.draftHistory.back().reason = why; // #109 9: the pick's reason in the ticker
        draft_ai_after_pick(w, team);       // #109 4: its needs recomputed now
        gone.insert(pid);
    }
    // true ranks for the report once the round range is done
    const auto tr = true_ranks(w, cls);
    for (auto& rec : w.draftHistory)
        if (rec.year == year && rec.trueRank == 0 && tr.count(rec.playerId)) rec.trueRank = tr.at(rec.playerId);
}

std::string make_pick(World& w, const std::string& team, const std::string& playerId)
{
    const int year = w.upcoming_draft_year();
    auto order = draft_order(w, year);
    DraftPick* clock = nullptr;
    for (DraftPick* p : order)
        if (p->usedOn.empty()) { clock = p; break; }
    if (!clock) return "the draft is over";
    if (clock->owner != team) return team + " is not on the clock (" + clock->owner + " is)";
    const Player* p = w.player(playerId);
    if (!p || p->status != Status::DraftProspect || p->classYear != year) return playerId + " is not in this draft";
    build_boards(w);
    execute_pick(w, *clock, playerId, "");
    draft_ai_after_pick(w, team); // #109 4
    return "";
}

// ------------------------------------------------------------------ compensatory and staff-hire picks
void record_cfa_signing(World& w, const std::string& playerId, const std::string& newTeam)
{
    PlayerFile& f = w.file(playerId);
    if (f.expiredFrom.empty() || f.expiredFrom == newTeam || f.expiredSeason != w.year.season) return;
    if (w.today > w.year.day_of("comp_pick_deadline")) return;
    auto it = w.contracts.find(playerId);
    w.cfa.push_back({w.year.season, playerId, f.expiredFrom, newTeam, it == w.contracts.end() ? 0 : it->second.apy()});
}

void award_comp_picks(World& w)
{
    const int faSeason = w.year.season - 1, draftYear = w.year.season;
    const auto& d = w.draftData;
    // value of each compensatory free agent: APY percentile + playing time + honours
    std::vector<long long> apys;
    for (const auto& [id, c] : w.contracts)
        if (c.kind != "practice_squad") apys.push_back(c.apy());
    std::sort(apys.begin(), apys.end());
    auto pct = [&](long long a) { return apys.empty() ? 0.0 : static_cast<double>(std::upper_bound(apys.begin(), apys.end(), a) - apys.begin()) / apys.size(); };
    auto round_of = [&](double v) {
        for (const auto& [min, r] : d.compRounds)
            if (v >= min) return r;
        return d.compLastRound;
    };
    struct Item { std::string player; double value; int round; };
    std::map<std::string, std::vector<Item>> losses, gains;
    const long long minApy = static_cast<long long>(d.compMinApyShare * static_cast<double>(league_cap(w, faSeason)));
    for (const auto& r : w.cfa) {
        if (r.season != faSeason || r.apy < minApy) continue;
        double v = pct(r.apy);
        if (const SeasonLine* l = w.file(r.playerId).line_of(faSeason)) {
            if (l->snaps / std::max(1.0, static_cast<double>(w.rules.leagueAndCap.seasonGames)) >= 0.5) v += d.compSnapBonus;
            if (l->proBowl) v += d.compProBowlBonus;
        }
        v = std::min(1.0, v);
        losses[r.fromTeam].push_back({r.playerId, v, round_of(v)});
        gains[r.toTeam].push_back({r.playerId, v, round_of(v)});
    }
    struct Cand { std::string team; double value; int round; std::string player; };
    std::vector<Cand> cands;
    for (auto& [team, ls] : losses) {
        auto gs = gains[team];
        std::sort(ls.begin(), ls.end(), [](const Item& a, const Item& b) { return a.value > b.value; });
        std::sort(gs.begin(), gs.end(), [](const Item& a, const Item& b) { return a.value > b.value; });
        // a gain cancels a loss of the same round or better
        std::vector<bool> used(ls.size(), false);
        for (const auto& g : gs)
            for (std::size_t i = 0; i < ls.size(); ++i)
                if (!used[i] && ls[i].round >= g.round) { used[i] = true; break; }
        int n = 0;
        for (std::size_t i = 0; i < ls.size() && n < d.compMaxPerTeam; ++i)
            if (!used[i]) { cands.push_back({team, ls[i].value, ls[i].round, ls[i].player}); ++n; }
    }
    std::stable_sort(cands.begin(), cands.end(), [](const Cand& a, const Cand& b) { return a.value > b.value; });
    if (static_cast<int>(cands.size()) > d.compPerYear) cands.resize(static_cast<std::size_t>(d.compPerYear));
    int k = 0;
    for (const auto& c : cands) {
        DraftPick pk;
        pk.id = pick_id(draftYear, c.round, c.team, "-comp" + std::to_string(++k));
        pk.year = draftYear;
        pk.round = c.round;
        pk.original = pk.owner = c.team;
        pk.comp = true;
        pk.compValue = c.value;
        pk.compReason = "lost " + (w.player(c.player) ? w.player(c.player)->name() : c.player) + " in free agency";
        w.picks.push_back(pk);
        w.log_tx(c.team, "comp_pick", c.player, "round " + std::to_string(c.round) + " compensatory pick");
    }
    // top up to the yearly total at the end of round 7, in draft order
    if (d.compTopUp)
        for (std::size_t i = 0; static_cast<int>(cands.size()) + static_cast<int>(i) < d.compPerYear && i < w.lastDraftOrder.size(); ++i) {
            DraftPick pk;
            pk.id = pick_id(draftYear, d.compLastRound, w.lastDraftOrder[i], "-topup");
            pk.year = draftYear;
            pk.round = d.compLastRound;
            pk.original = pk.owner = w.lastDraftOrder[i];
            pk.comp = true;
            pk.compValue = -static_cast<double>(i);
            pk.compReason = "top-up to " + std::to_string(d.compPerYear) + " compensatory picks";
            w.picks.push_back(pk);
        }
}

std::string award_staff_hire_picks(World& w, const std::string& team, const std::string& reason)
{
    if (!w.teams.count(team)) return "unknown team";
    const auto& d = w.draftData;
    for (int k = 1; k <= d.staffHireDrafts; ++k) {
        DraftPick pk;
        pk.year = w.upcoming_draft_year() + k - 1;
        pk.id = pick_id(pk.year, d.staffHireRound, team, "-staff" + std::to_string(w.today) + "-" + std::to_string(k));
        pk.round = d.staffHireRound;
        pk.original = pk.owner = team;
        pk.comp = true;
        pk.compValue = 1.0;
        pk.compReason = reason;
        w.picks.push_back(pk);
    }
    w.log_tx(team, "staff_hire_picks", "", reason);
    return "";
}

// ------------------------------------------------------------------ philosophies
void generate_philosophies(World& w)
{
    // #44 A1: each GM's philosophy from who he is; GMs seeded earlier in league order can be mentors
    const Json& S = w.draftData.philosophy.at("seed");
    std::vector<std::string> seeded;
    for (const auto& t : w.L.teams) {
        Rng r(w.seed ^ Rng::hash("philosophy/" + t.id));
        const std::string gmId = gm_of(w, t.id);
        const Staff* gm = nullptr;
        for (const auto& s : w.st.staff)
            if (s.id == gmId) gm = &s;
        Staff stand;
        if (!gm) { stand.age = 50; stand.personality.assign(w.pd.traits.size(), 10); gm = &stand; }
        Philosophy ph;
        if (!seeded.empty() && r.chance(S.value("mentorShare", 0.4))) {
            const std::string m = seeded[static_cast<std::size_t>(r.below(static_cast<int>(seeded.size())))];
            ph = seed_philosophy(w, *gm, t.id, &w.gmPhilosophy.at(m), m, r);
        }
        else ph = seed_philosophy(w, *gm, t.id, nullptr, "", r);
        w.teams.at(t.id).philosophy = ph;
        if (!gmId.empty()) { w.gmPhilosophy[gmId] = ph; seeded.push_back(gmId); }
    }
    migrate_gm_philosophies(w); // AV6: on the GM
}

std::string gm_of(const World& w, const std::string& team)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "General manager") return s.id;
    return "";
}

void migrate_gm_philosophies(World& w)
{
    for (auto& [id, t] : w.teams) {
        const std::string gm = gm_of(w, id);
        if (gm.empty()) continue;
        if (!w.gmPhilosophy.count(gm)) w.gmPhilosophy[gm] = t.philosophy;
        t.philosophy = w.gmPhilosophy.at(gm);
    }
}

void sync_team_philosophy(World& w, const std::string& team)
{
    const std::string gm = gm_of(w, team);
    if (!gm.empty() && w.gmPhilosophy.count(gm)) w.teams.at(team).philosophy = w.gmPhilosophy.at(gm);
}

std::string philosophy_summary(const Philosophy& p)
{
    std::string s;
    for (const auto& l : p.labels) s += (s.empty() ? "" : ", ") + l;
    return s.empty() ? "Balanced" : s;
}

} // namespace fmgmt
