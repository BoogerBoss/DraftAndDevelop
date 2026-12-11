#include "footballmgmt/tx_history.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contract_grades.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

const Json& TX(const World& w) { return w.dir.cached("league/transactions.json"); }
const Json& H(const World& w) { return TX(w).at("history"); }

bool in_list(const Json& list, const std::string& kind)
{
    for (const auto& k : list)
        if (k.get<std::string>() == kind) return true;
    return false;
}

// League-year starts (the log's "league_year" lines and this year's start), for a day's season.
struct Years {
    std::vector<int> starts;
    int season = 0;
    explicit Years(const World& w) : season(w.year.season)
    {
        for (const auto& t : w.log)
            if (t.kind == "league_year") starts.push_back(t.day);
        starts.push_back(w.year.start);
        std::sort(starts.begin(), starts.end());
        starts.erase(std::unique(starts.begin(), starts.end()), starts.end());
    }
    int of(int day) const
    {
        const auto after = static_cast<int>(starts.end() - std::upper_bound(starts.begin(), starts.end(), day));
        return season - after;
    }
};

std::string team_name(const World& w, const std::string& id)
{
    for (const auto& t : w.L.teams)
        if (t.id == id) return t.name;
    return id;
}

const TradeRecord* record_of(const World& w, const Transaction& t)
{
    for (const auto& r : w.trades)
        if (r.day == t.day && r.from == t.teamId && r.to == t.otherTeamId) return &r;
    return nullptr;
}

const DealRecord* deal_side(const World& w, const TradeRecord& r, const std::string& team)
{
    const std::string other = team == r.from ? r.to : r.from;
    const std::vector<std::string>& out = team == r.from ? r.fromPlayers : r.toPlayers;
    for (const auto& d : w.deals)
        if (d.kind == "trade" && d.day == r.day && d.team == team && d.otherTeam == other && d.playersOut == out) return &d;
    return nullptr;
}

std::string grade_now(const DealRecord* d) { return !d ? "" : !d->final_.empty() ? d->final_ : d->running; }

// The winner by hindsight: a team, "even" (the grades within evenSteps), or "" (not graded yet).
std::string winner_of(const World& w, const TradeRecord& r, const DealRecord* a, const DealRecord* b)
{
    const std::string ga = grade_now(a), gb = grade_now(b);
    if (ga.empty() || gb.empty()) return "";
    const int diff = grade_step(w, gb) - grade_step(w, ga); // steps: lower is better
    if (std::abs(diff) <= H(w).value("evenSteps", 1)) return "even";
    return diff > 0 ? r.from : r.to;
}

TxRow trade_row(const World& w, const Years& y, const TradeRecord& r, const Transaction* t)
{
    TxRow row;
    row.day = r.day;
    row.season = y.of(r.day);
    row.team = r.from;
    row.other = r.to;
    row.kind = t ? t->kind : "trade";
    row.type = "trades";
    row.line = t ? (t->line.empty() ? t->detail : t->line) : r.kind + " trade with " + r.to;
    row.trade = true;
    const DealRecord* da = deal_side(w, r, r.from);
    const DealRecord* db = deal_side(w, r, r.to);
    for (int s = 0; s < 2; ++s) {
        TradeSide side;
        side.team = s == 0 ? r.from : r.to;
        const DealRecord* d = s == 0 ? da : db;
        side.gm = seat_holder_on(w, side.team, r.day);
        if (side.gm.empty() && d) side.gm = d->gm;
        side.players = s == 0 ? r.fromPlayers : r.toPlayers;
        side.picks = s == 0 ? r.fromPicks : r.toPicks;
        if (d) {
            for (const auto& g : d->atSigning) side.signing.push_back(g.grader + " " + g.letter);
            side.hindsight = grade_now(d);
            side.settled = d->locked;
        }
        row.sides.push_back(side);
    }
    row.winner = winner_of(w, r, da, db);
    return row;
}

bool involves_picks(const TxRow& row, const Json& pickKinds)
{
    if (in_list(pickKinds, row.kind)) return true;
    for (const auto& s : row.sides)
        if (!s.picks.empty()) return true;
    return false;
}

} // namespace

std::vector<TxType> tx_types(const World& w)
{
    std::vector<TxType> v;
    for (const auto& t : TX(w).at("types")) v.push_back({t.at("id").get<std::string>(), t.at("label").get<std::string>()});
    return v;
}

std::string tx_type_of(const World& w, const std::string& kind)
{
    for (const auto& t : TX(w).at("types"))
        if (in_list(t.at("kinds"), kind)) return t.at("id").get<std::string>();
    return "";
}

int season_of_day(const World& w, int day) { return Years(w).of(day); }

std::string seat_holder_on(const World& w, const std::string& team, int day)
{
    const int season = season_of_day(w, day);
    std::string best;
    for (const auto& s : w.seatTerms) {
        if (s.team != team) continue;
        const bool started = s.fromDay >= 0 ? s.fromDay <= day : s.from <= season;
        const bool ongoing = s.endDay >= 0 ? s.endDay >= day : (s.to == 0 || s.to >= season);
        if (started && ongoing) best = s.person; // the latest term that covers the day
    }
    return best;
}

std::string holder_name(const World& w, const std::string& holder)
{
    if (holder.empty()) return "unknown";
    if (holder == "you") return w.you.name;
    if (const Staff* s = find_staff(w, holder)) return s->name();
    for (const auto& r : w.retiredPeople)
        if (r.id == holder) return r.name();
    return holder;
}

std::vector<TxRow> transaction_rows(const World& w, const TxFilter& f)
{
    const Json& D = TX(w);
    const Years y(w);
    std::vector<TxRow> out;
    for (auto it = w.log.rbegin(); it != w.log.rend() && out.size() < f.max; ++it) {
        const Transaction& t = *it;
        if (t.kind == "event") continue;
        if (in_list(D.at("inDeal"), t.kind)) continue; // folded into its deal's row
        const bool mine = !f.viewer.empty() && (t.teamId == f.viewer);
        const std::string type = tx_type_of(w, t.kind);
        if (type.empty() && !mine) continue; // private: only your own club's log
        if (!f.type.empty() && (f.type == "other" ? !type.empty() : type != f.type)) continue;
        if (!f.team.empty() && t.teamId != f.team && t.otherTeamId != f.team) continue;
        if (!f.other.empty()) {
            const std::string otherSide = f.team.empty() ? "" : (t.teamId == f.team ? t.otherTeamId : t.teamId);
            if (f.team.empty() ? (t.teamId != f.other && t.otherTeamId != f.other) : otherSide != f.other) continue;
        }
        const int season = y.of(t.day);
        if (f.season >= 0 && season != f.season) continue;
        TxRow row;
        const TradeRecord* r = t.kind == "trade" ? record_of(w, t) : nullptr;
        if (r) row = trade_row(w, y, *r, &t);
        else {
            row.day = t.day;
            row.season = season;
            row.team = t.teamId;
            row.other = t.otherTeamId;
            row.kind = t.kind;
            row.type = type.empty() ? "other" : type;
            row.playerId = t.playerId;
            row.line = t.line.empty() ? t.detail : t.line;
        }
        if (f.picksOnly && !involves_picks(row, D.at("pickKinds"))) continue;
        if (!f.gm.empty()) {
            bool his = seat_holder_on(w, row.team, row.day) == f.gm;
            for (const auto& s : row.sides) his = his || s.gm == f.gm;
            if (!his) continue;
        }
        out.push_back(std::move(row));
    }
    return out;
}

std::vector<TxRow> trades_between(const World& w, const std::string& a, const std::string& b)
{
    const Years y(w);
    std::vector<TxRow> out;
    for (auto it = w.trades.rbegin(); it != w.trades.rend(); ++it)
        if (it->kind != "three_team" && ((it->from == a && it->to == b) || (it->from == b && it->to == a))) out.push_back(trade_row(w, y, *it, nullptr));
    return out;
}

TradeSummary trade_summary(const World& w, const std::string& a, const std::string& b)
{
    TradeSummary s;
    s.bGm = decision_maker(w, b);
    for (const TxRow& r : trades_between(w, a, b)) {
        ++s.trades;
        if (r.winner.empty()) ++s.open;
        else if (r.winner == "even") ++s.even;
        else if (r.winner == a) ++s.aAhead;
        else ++s.bAhead;
        const TradeSide& theirs = r.sides[0].team == b ? r.sides[0] : r.sides[1];
        if (!s.bGm.empty() && theirs.gm == s.bGm) {
            ++s.withGm;
            if (r.winner == b) ++s.gmWon;
            else if (r.winner == a) ++s.gmLost;
        }
    }
    if (s.trades == 0) {
        s.line = "No trades between " + team_name(w, a) + " and " + team_name(w, b);
        return s;
    }
    s.line = std::to_string(s.trades) + " trade" + (s.trades == 1 ? "" : "s") + ": " + team_name(w, a) + " ahead in " + std::to_string(s.aAhead) + ", " +
             team_name(w, b) + " in " + std::to_string(s.bAhead) + ", " + std::to_string(s.even) + " even" +
             (s.open ? ", " + std::to_string(s.open) + " not graded yet" : "");
    if (s.withGm > 0 && s.bGm != "you")
        s.line += ". " + std::to_string(s.withGm) + " trade" + (s.withGm == 1 ? "" : "s") + " with " + holder_name(w, s.bGm) + ": he's won " + std::to_string(s.gmWon);
    return s;
}

std::string trade_screen_line(const World& w, const std::string& mine, const std::string& them)
{
    const TradeSummary s = trade_summary(w, mine, them);
    if (s.withGm == 0) return "";
    return std::to_string(s.withGm) + " trade" + (s.withGm == 1 ? "" : "s") + " with this GM, you won " + std::to_string(s.gmLost) + ", he won " + std::to_string(s.gmWon);
}

void trade_history_season_end(World& w)
{
    const Json& J = H(w);
    TradeHistoryState& S = w.tradeHistory;
    const int lopsided = J.value("lopsidedSteps", 6), even = J.value("evenSteps", 1);
    const int works = grade_step(w, J.value("worksFor", std::string("B-")));
    const double fade = J.value("fadeSeasons", 3.0);
    for (const TradeRecord& r : w.trades) {
        if (r.kind == "three_team") continue;
        const DealRecord* da = deal_side(w, r, r.from);
        const DealRecord* db = deal_side(w, r, r.to);
        if (!da || !db || !da->locked || !db->locked || S.judged.count(da->id)) continue;
        S.judged.insert(da->id);
        ++S.settled;
        const int sa = grade_step(w, da->final_), sb = grade_step(w, db->final_);
        const std::string dmA = seat_holder_on(w, r.from, r.day).empty() ? da->gm : seat_holder_on(w, r.from, r.day);
        const std::string dmB = seat_holder_on(w, r.to, r.day).empty() ? db->gm : seat_holder_on(w, r.to, r.day);
        if (dmA.empty() || dmB.empty() || dmA == dmB) continue;
        const std::string when = std::to_string(season_of_day(w, r.day));
        if (std::abs(sa - sb) >= lopsided) {
            ++S.lopsided;
            const bool aLost = sa > sb;
            const std::string loser = aLost ? dmA : dmB, winner = aLost ? dmB : dmA;
            const std::string loserTeam = aLost ? r.from : r.to, winnerTeam = aLost ? r.to : r.from;
            if (loser == "you") continue; // your own feelings are yours
            Rng rng = w.rng("trade-burn/" + std::to_string(da->id));
            if (!rng.chance(J.value("dropChance", 0.5))) continue;
            tie_reason(w, loser, winner, "trade_fleeced", J.value("dropSize", -25.0), "Lost a lopsided trade to him (" + when + ")", {}, fade);
            ++S.tieDrops;
            S.burns.push_back({w.year.season, loser, winner, loserTeam, winnerTeam});
        } else if (std::abs(sa - sb) <= even && sa <= works && sb <= works) {
            // a trade that worked for both: both ties up a little
            for (const auto& [from, to] : {std::pair<std::string, std::string>{dmA, dmB}, {dmB, dmA}}) {
                if (from == "you") continue;
                tie_reason(w, from, to, "trade_both_won", J.value("nudgeSize", 3.0), "A trade that worked for both (" + when + ")", {}, fade);
                ++S.tieNudges;
            }
        }
    }
    // burns older than the fade are done
    auto& B = S.burns;
    B.erase(std::remove_if(B.begin(), B.end(), [&](const TradeBurn& b) { return w.year.season - b.season >= fade; }), B.end());
}

double trade_history_margin(const World& w, const std::string& answering, const std::string& other)
{
    const auto& B = w.tradeHistory.burns;
    if (B.empty()) return 0.0;
    double m = 0;
    std::string dmA, dmO;
    for (const TradeBurn& b : B) {
        if (b.loserTeam != answering || b.winnerTeam != other) continue; // cheap first: the clubs
        if (dmA.empty()) { dmA = decision_maker(w, answering); dmO = decision_maker(w, other); }
        if (b.loser != dmA || b.winner != dmO) continue;                 // the same two people still in the seats
        const double fade = H(w).value("fadeSeasons", 3.0);
        m += H(w).value("askUp", 0.05) * std::max(0.0, 1.0 - (w.year.season - b.season) / fade);
    }
    return m;
}

} // namespace fmgmt
