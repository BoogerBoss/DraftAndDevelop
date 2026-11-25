// #40 A6-A10. See trade_tools.h.
#include "footballmgmt/trade_tools.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/audit.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/standings.h"
#include "footballmgmt/trade_review.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {
const Json& TT(const World& w) { return w.tradeData; }
double unit(const std::string& key) { return static_cast<double>(Rng::hash(key) % 10000) / 10000.0; }

struct Asset { bool pick = false; std::string id; double value = 0; };

// The team's tradeable assets as ITS staff value them (players on the roster, picks within the trade window).
std::vector<Asset> assets_of(const World& w, const std::string& owner, const std::string& viewer, const std::string& skipGroup)
{
    std::vector<Asset> out;
    for (const Player* p : w.on_team(owner, Status::Roster)) {
        if (!skipGroup.empty() && p->group == skipGroup && owner == viewer) continue; // don't pay with the position you need
        out.push_back({false, p->id, player_trade_value(w, viewer, *p, owner == viewer)});
    }
    for (const auto& pk : w.picks)
        if (pk.owner == owner && pk.usedOn.empty() && pk.year >= w.upcoming_draft_year() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts)
            out.push_back({true, pk.id, pick_trade_value(w, viewer, pk)});
    std::stable_sort(out.begin(), out.end(), [](const Asset& a, const Asset& b) { return a.value > b.value; });
    return out;
}

// Up to three packages from `assets` worth at least `need` (your staff's read): the smallest single asset that covers it,
// the best two-asset pair, and a picks-only one.
std::vector<std::vector<Asset>> packages_for(const std::vector<Asset>& assets, double need)
{
    std::vector<std::vector<Asset>> out;
    // one asset
    const Asset* single = nullptr;
    for (const auto& a : assets)
        if (a.value >= need && (!single || a.value < single->value)) single = &a;
    if (single) out.push_back({*single});
    // two assets: the biggest under the need plus the smallest that completes it
    for (std::size_t i = 0; i < assets.size() && out.size() < 2; ++i) {
        if (assets[i].value >= need) continue;
        const Asset* fill = nullptr;
        for (std::size_t j = 0; j < assets.size(); ++j)
            if (j != i && assets[i].value + assets[j].value >= need && (!fill || assets[j].value < fill->value)) fill = &assets[j];
        if (fill) { out.push_back({assets[i], *fill}); break; }
    }
    // picks only
    std::vector<Asset> picks;
    double sum = 0;
    for (const auto& a : assets)
        if (a.pick && sum < need) { picks.push_back(a); sum += a.value; }
    if (sum >= need && !picks.empty() && picks.size() <= 3) out.push_back(picks);
    if (out.size() > 3) out.resize(3);
    return out;
}

TradeProposal to_proposal(const std::string& from, const std::string& to, const std::vector<Asset>& give, const std::vector<std::string>& getPlayers)
{
    TradeProposal t;
    t.from = from;
    t.to = to;
    for (const auto& a : give) (a.pick ? t.fromPicks : t.fromPlayers).push_back(a.id);
    t.toPlayers = getPlayers;
    return t;
}

std::string need_word(const World& w, const std::string& team, const std::string& group)
{
    const double n = need_level(w, team, group);
    return n >= 1.5 ? "a big need" : n >= 0.5 ? "a need" : "no need";
}
} // namespace

std::vector<TradeIdea> find_trades_for_player(const World& w, const std::string& team, const std::string& playerId)
{
    std::vector<TradeIdea> out;
    const Player* target = w.player(playerId);
    if (!target || target->teamId.empty() || target->teamId == team) return out;
    const double margin = TT(w).at("finder").value("margin", 0.05);
    // your staff's read of his price: their value of him, times what his team's tag asks
    const double price = player_trade_value(w, team, *target, false) * tag_reaction(w, playerId).ask * (1.0 + margin);
    TradeIdea idea;
    idea.team = target->teamId;
    idea.fitWord = need_word(w, target->teamId, target->group);
    for (const auto& pkg : packages_for(assets_of(w, team, team, target->group), price)) {
        const TradeProposal t = to_proposal(team, target->teamId, pkg, {playerId});
        if (!check_trade(w, t).empty()) continue;
        double give = 0;
        for (const auto& a : pkg) give += a.value;
        idea.packages.push_back(t);
        idea.give.push_back(give);
        idea.get.push_back(player_trade_value(w, team, *target, false));
    }
    if (!idea.packages.empty()) out.push_back(idea);
    return out;
}

std::vector<TradeIdea> find_trades_for_position(const World& w, const std::string& team, const std::string& group)
{
    // the best players at the position on other teams who aren't their starters' core (backups and surplus first), by
    // your staff's value; one target per partner, up to `partners` partners
    std::vector<std::pair<double, const Player*>> cands;
    for (const auto& p : w.st.players)
        if (p.status == Status::Roster && !p.teamId.empty() && p.teamId != team && p.group == group)
            cands.push_back({player_trade_value(w, team, p, false), &p});
    std::stable_sort(cands.begin(), cands.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<TradeIdea> out;
    std::set<std::string> seen;
    const int partners = TT(w).at("finder").value("partners", 8);
    for (const auto& [v, p] : cands) {
        if (static_cast<int>(out.size()) >= partners) break;
        if (seen.count(p->teamId)) continue;
        auto ideas = find_trades_for_player(w, team, p->id);
        if (ideas.empty()) continue;
        seen.insert(p->teamId);
        out.push_back(ideas.front());
    }
    return out;
}

std::vector<TradeIdea> shop_player(const World& w, const std::string& team, const std::string& playerId)
{
    std::vector<TradeIdea> out;
    const Player* mine = w.player(playerId);
    if (!mine || mine->teamId != team) return out;
    // partners by their need at his position (your staff's read of their needs)
    std::vector<std::pair<double, std::string>> partners;
    for (const auto& t : w.L.teams)
        if (t.id != team) partners.push_back({need_level(w, t.id, mine->group), t.id});
    std::stable_sort(partners.begin(), partners.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    const double price = player_trade_value(w, team, *mine, true);
    const int n = TT(w).at("finder").value("partners", 8);
    for (const auto& [need, other] : partners) {
        if (static_cast<int>(out.size()) >= n) break;
        TradeIdea idea;
        idea.team = other;
        idea.fitWord = need_word(w, other, mine->group);
        for (const auto& pkg : packages_for(assets_of(w, other, team, ""), price)) {
            TradeProposal t;
            t.from = other;
            t.to = team;
            t.toPlayers = {playerId};
            for (const auto& a : pkg) (a.pick ? t.fromPicks : t.fromPlayers).push_back(a.id);
            if (!check_trade(w, t).empty()) continue;
            double get = 0;
            for (const auto& a : pkg) get += a.value;
            idea.packages.push_back(t);
            idea.give.push_back(price);
            idea.get.push_back(get);
        }
        if (!idea.packages.empty()) out.push_back(idea);
    }
    return out;
}

std::vector<BlockLine> trade_block(const World& w)
{
    std::vector<BlockLine> out;
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || p.status != Status::Roster) continue;
        const std::string& tag = tag_of(w, p.id);
        if (tag == "listening" || tag == "for_sale") out.push_back({p.id, p.teamId, tag});
    }
    std::stable_sort(out.begin(), out.end(), [](const BlockLine& a, const BlockLine& b) { return a.teamId != b.teamId ? a.teamId < b.teamId : a.playerId < b.playerId; });
    return out;
}

void offer_to_user(World& w, const TradeProposal& t)
{
    review_trace(w, t, "an AI offer to you"); // #62 Part A
    World::IncomingOffer o;
    o.id = ++w.nextOfferId;
    o.from = t.from;
    o.to = t.to;
    o.kind = t.kind;
    o.fromPlayers = t.fromPlayers;
    o.toPlayers = t.toPlayers;
    o.fromPicks = t.fromPicks;
    o.toPicks = t.toPicks;
    o.day = w.today;
    // deadline day: hours (the offer lasts the day); else deadlineDays
    o.deadline = w.today == w.year.tradeDeadline ? w.today : w.today + TT(w).at("offers").value("deadlineDays", 2);
    w.incomingOffers.push_back(o);
    w.log_tx(t.to, "offer_in", "", w.L.team(t.from).fullName + " made a trade offer (answer by " + date_label(o.deadline) + ")", t.from);
}

std::string respond_to_offer(World& w, int id, const std::string& answer)
{
    auto it = std::find_if(w.incomingOffers.begin(), w.incomingOffers.end(), [&](const World::IncomingOffer& o) { return o.id == id; });
    if (it == w.incomingOffers.end()) return "no such offer";
    const World::IncomingOffer o = *it;
    w.incomingOffers.erase(it);
    if (w.today > o.deadline) return "the offer has expired";
    if (answer == "decline") {
        w.log_tx(o.to, "offer_declined", "", "declined " + w.L.team(o.from).fullName + "'s offer", o.from);
        return "";
    }
    if (answer != "accept") return "answer accept or decline";
    TradeProposal t;
    t.from = o.from;
    t.to = o.to;
    t.kind = o.kind;
    t.fromPlayers = o.fromPlayers;
    t.toPlayers = o.toPlayers;
    t.fromPicks = o.fromPicks;
    t.toPicks = o.toPicks;
    return execute_trade(w, t);
}

void expire_offers(World& w)
{
    w.incomingOffers.erase(std::remove_if(w.incomingOffers.begin(), w.incomingOffers.end(), [&](const World::IncomingOffer& o) { return w.today > o.deadline; }), w.incomingOffers.end());
    w.threeTeamOffers.erase(std::remove_if(w.threeTeamOffers.begin(), w.threeTeamOffers.end(), [&](const World::ThreeTeamOffer& o) { return w.today > o.deadline; }), w.threeTeamOffers.end()); // #61
}

bool waives_no_trade(const World& w, const std::string& id, const std::string& to)
{
    const Player* p = w.player(id);
    if (!p || !w.teams.count(to)) return false;
    const Json& N = TT(w).at("noTrade");
    double chance = N.value("base", 0.5);
    // a contender, a starting role, a place he likes, and his mood with his current team
    chance += N.value("contender", 0.25) * (season_outlook(w, to).odds - 0.5) * 2.0;
    chance += N.value("role", 0.15) * (trade_role_scale(w, to, *p) >= w.tradeData.at("roleScale").at("starter").get<double>() - 1e-9 ? 1.0 : -1.0);
    double fitSum = 0;
    int n = 0;
    for (const char* k : {"climate", "market", "hometown", "taxes"}) {
        int dir = 1;
        const int imp = preference_importance(*p, k, &dir);
        if (imp >= 12) { fitSum += preference_fit(w, to, *p, k, dir); ++n; }
    }
    if (n) chance += N.value("location", 0.15) * fitSum / n;
    const std::string mood = morale_level(w, id).at("id").get<std::string>();
    if (mood == "unhappy" || mood == "checked_out") chance += N.value("unhappy", 0.3);
    chance = std::clamp(chance, 0.02, 0.98);
    return unit("waive/" + id + "/" + to + "/" + std::to_string(w.today / 7)) < chance;
}

bool wants_no_trade(const World& w, const Player& p)
{
    const Json& N = TT(w).at("noTrade");
    if (standing(w, p, cap_season(w)).band != "best") return false;
    return agent_style(w, p.id) == "tough" || p.personality[static_cast<std::size_t>(w.pd.trait("loyalty"))] >= N.value("loyaltyFrom", 15);
}

std::string grant_trade_permission(World& w, const std::string& team, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->teamId != team) return id + " is not on " + team;
    if (const std::string err = set_tag(w, team, id, "for_sale"); !err.empty()) return err;
    w.file(id).tradePermission = true;
    add_mood_reason(w, id, "allowed_to_seek_trade", team);
    w.log_tx(team, "trade_permission", id, "given permission to seek a trade: his agent is shopping him");
    return "";
}

bool needs_approval_signing(const World& w, const std::string& team, Money guaranteed)
{
    auto it = w.delegationLimits.find(team);
    if (it == w.delegationLimits.end() || !it->second.on) return false;
    return it->second.maxGuarantee > 0 && guaranteed > it->second.maxGuarantee;
}

bool needs_approval_trade(const World& w, const std::string& team, const TradeProposal& t)
{
    auto it = w.delegationLimits.find(team);
    if (it == w.delegationLimits.end() || !it->second.on || !it->second.firstRoundPicks) return false;
    const auto& mine = t.from == team ? t.fromPicks : t.toPicks;
    for (const auto& id : mine)
        for (const auto& pk : w.picks)
            if (pk.id == id && pk.round == 1) return true;
    return false;
}

} // namespace fmgmt
