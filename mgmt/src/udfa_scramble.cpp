// #40 A8 the undrafted scramble (09 5d): after the last pick, in rounds. Each team has a signing-bonus budget (a share
// of the cap) shared across its undrafted signings; it bids on the best prospects on its own board; each prospect
// chooses by money, opportunity on the depth chart (#11's projection: his projected role there), coaching and the
// team's reputation. Replaces the turn order by draft order with a fixed bonus. Settings: draft/udfa.json.
#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/contracts.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/roster.h"

namespace fmgmt {

int udfa_scramble(World& w, int target)
{
    const Json& U = w.dir.load("draft/udfa.json");
    const int s = cap_season(w);
    const Money budget = static_cast<Money>(U.value("budgetShare", 0.00088) * static_cast<double>(league_cap(w, s)));
    std::map<std::string, Money> left;
    for (const auto& t : w.L.teams) left[t.id] = budget;
    int signed_ = 0;
    const int rounds = U.value("rounds", 12), bidsPerRound = U.value("bidsPerRound", 2);
    for (int round = 0; round < rounds; ++round) {
        // each team bids on the best unsigned prospects on its own board (its own read)
        struct Bid { std::string team; Money bonus = 0; };
        std::map<std::string, std::vector<Bid>> bids;
        for (const auto& t : w.L.teams) {
            if (w.count(t.id, Status::Roster) >= target) continue;
            if (staff_hold(w, t.id, "udfa")) { // M3: your bids, every round until he signs somewhere (your budget limits them)
                for (const auto& [id, bonus] : w.userUdfaBids) {
                    const Player* p = w.player(id);
                    if (!p || p->status != Status::DraftProspect || p->classYear > w.year.season) continue;
                    bids[id].push_back({t.id, std::min<Money>(bonus, left[t.id])});
                }
                continue;
            }
            std::vector<std::pair<double, std::string>> board;
            for (const auto& p : w.st.players)
                if (p.status == Status::DraftProspect && p.classYear <= w.year.season) board.push_back({ps_value(w, p, t.id), p.id});
            std::stable_sort(board.begin(), board.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            for (int k = 0; k < bidsPerRound && k < static_cast<int>(board.size()); ++k) {
                // the bonus: a share of what's left, more for the first target; at least the minimum bid if there's budget
                const double share = k == 0 ? U.value("firstShare", 0.3) : U.value("nextShare", 0.15);
                Money bonus = static_cast<Money>(static_cast<double>(left[t.id]) * share) / 1000 * 1000;
                if (bonus < U.value("minBid", 0)) bonus = std::min<Money>(left[t.id], U.value("minBid", 0));
                bids[board[static_cast<std::size_t>(k)].second].push_back({t.id, bonus});
            }
        }
        if (bids.empty()) break;
        bool any = false;
        for (const auto& [id, list] : bids) {
            Player* p = w.player(id);
            if (!p || p->status != Status::DraftProspect) continue;
            // he chooses: money, then opportunity and coaching (signing reasons), then the team's reputation
            const Bid* best = nullptr;
            double bestScore = -1e18;
            for (const auto& b : list) {
                if (w.count(b.team, Status::Roster) >= target) continue;
                const double score = static_cast<double>(b.bonus) / U.value("moneyPer", 10000.0) + U.value("opportunityWeight", 100.0) * (signing_reasons_factor(w, b.team, *p) - 1.0) +
                                     U.value("reputationWeight", 50.0) * rep_effect(w, b.team, "faInterest") +
                                     w.dir.cached("contracts/agents.json").value("udfaSteer", 8.0) * agent_relationship(w, id, b.team); // #42 A6: his agent steers him
                if (score > bestScore || (score == bestScore && best && b.team < best->team)) { bestScore = score; best = &b; }
            }
            if (!best) continue;
            // two of a team's bids can land in the same round: pay from what is actually left of its budget
            const Money pay = std::max<Money>(0, std::min(best->bonus, left[best->team]));
            w.pendingContract = udfa_contract(w, *p, best->team, s, pay);
            if (sign_player(w, best->team, id, Status::Roster, "udfa").empty()) {
                if (staff_hold(w, best->team, "udfa")) // M3: your own bid landed: your move, not the staff's
                    for (auto it = w.log.rbegin(); it != w.log.rend(); ++it)
                        if (it->kind == "udfa" && it->playerId == id) { it->decider = "you"; break; }
                left[best->team] -= pay;
                ++signed_;
                any = true;
            }
        }
        if (!any) break;
    }
    w.userUdfaBids.clear(); // M3: the scramble is over; who's left signs as a free agent
    for (const auto& [team, l] : left) w.udfaBudgetUsed[s][team] = static_cast<double>(budget - l) / static_cast<double>(std::max<Money>(1, budget));
    return signed_;
}

} // namespace fmgmt
