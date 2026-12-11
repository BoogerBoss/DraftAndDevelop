// #105 season tickets. See season_tickets.h, rulebook 64 and data/business/business.json `seasonTickets`.
#include "footballmgmt/season_tickets.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/business.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/seat.h"

namespace fmgmt {

namespace {

const char* kTypes[] = {"hardcore", "core", "family", "fairweather", "corporate", "casual", "international"};

const Json& ST(const World& w) { return w.businessData.at("seasonTickets"); }
const Json& TK(const World& w) { return w.businessData.at("tickets"); }

double sum_of(const std::map<std::string, double>& m)
{
    double s = 0;
    for (const auto& [k, v] : m) s += v;
    return s;
}

double get(const std::map<std::string, double>& m, const std::string& k, double d = 0.0)
{
    auto it = m.find(k);
    return it == m.end() ? d : it->second;
}

double last_win_share(const World& w, const std::string& team) { return w.history.empty() ? 0.5 : w.history.back().standings.of(team).pct(); }

// The seats sold as season tickets this spring
double ticket_seats(const World& w, const std::string& team) { return general_seats(w, team) * ST(w).value("seatShare", 0.75); }

// This spring's demand for season tickets by fan type (people): the seats x ticket demand at the market reference over
// the priority's fill x the standard price ^ -holderElasticity, split over the types by mix x holder share
std::map<std::string, double> demand_by_type(const World& w, const std::string& team, double seats)
{
    const BusinessState& b = w.teams.at(team).business;
    const double fill = w.businessData.at("priorities").at(b.priority).value("fill", 0.97);
    const double d1 = ticket_quote(w, team, "", 1.0).demand;
    const double total = seats * d1 / std::max(0.1, fill) * std::pow(std::max(0.1, b.seasonPrice), -ST(w).value("holderElasticity", 0.8));
    std::map<std::string, double> weight, out;
    double ws = 0;
    for (const char* k : kTypes) {
        weight[k] = get(b.mix, k) * ST(w).at("holderShare").value(k, 0.0);
        ws += weight[k];
    }
    for (const char* k : kTypes) out[k] = ws > 0 ? total * weight[k] / ws : 0.0;
    return out;
}

// A fan type's spring renewal: base + satisfaction + last season's winning - a price rise, within the range
double renew_rate(const World& w, const std::string& team, const std::string& type, double priceRise)
{
    const Json& R = ST(w).at("renew").at(type);
    const double sat = get(w.teams.at(team).business.sat, type, 50.0);
    const double r = R.value("base", 0.85) + R.value("sat", 0.05) * (sat - 50.0) / 50.0 + R.value("win", 0.2) * (last_win_share(w, team) - 0.5) -
                     R.value("price", 0.5) * std::max(0.0, priceRise);
    const Json& range = ST(w).at("renewRange");
    return std::clamp(r, range[0].get<double>(), range[1].get<double>());
}

bool in_regular_season(const World& w)
{
    if (w.year.weekGames.empty()) return false;
    return w.today >= w.year.weekGames.front() && w.today <= w.year.weekGames.back();
}

int home_games(const World& w, const std::string& team)
{
    int n = 0;
    for (const auto& g : w.season.schedule.games) n += g.home == team && !g.neutral;
    return n;
}

void default_tiers(SeasonTicketState& s, double standard)
{
    for (const auto& t : season_ticket_tiers())
        if (!s.tierPrice.count(t)) s.tierPrice[t] = t == "standard" ? standard : 1.0;
}

} // namespace

const std::vector<std::string>& season_ticket_tiers()
{
    static const std::vector<std::string> t = {"standard", "club", "loge", "luxury"};
    return t;
}

void season_tickets_start(World& w, const std::string& team, int season)
{
    BusinessState& b = w.teams.at(team).business;
    SeasonTicketState& s = b.tickets;
    const bool mine = s.userPrices;
    const auto prices = s.tierPrice;
    s = SeasonTicketState{};
    s.userPrices = mine; // your take-over and prices survive a fresh start (a relocation)
    s.tierPrice = prices;
    default_tiers(s, b.seasonPrice);
    s.seats = ticket_seats(w, team);
    const auto d = demand_by_type(w, team, s.seats);
    s.demand = sum_of(d);
    const double scale = s.demand > s.seats && s.demand > 0 ? s.seats / s.demand : 1.0;
    for (const char* k : kTypes) {
        s.holders[k] = get(d, k) * scale;
        s.waiting[k] = get(d, k) - s.holders[k];
        s.renewRate[k] = 0;
    }
    s.newSales = sum_of(s.holders);
    s.unsold = std::max(0.0, s.seats - s.newSales);
    s.lastPrice = b.seasonPrice;
    s.season = season;
}

void season_tickets_spring(World& w, int season)
{
    if (business_layer(w) == "off") return; // the staff handle it unseen: nothing changes hands in the model
    const double bad = ST(w).value("badYear", 0.4);
    for (const auto& t : w.L.teams) {
        BusinessState& b = w.teams.at(t.id).business;
        SeasonTicketState& s = b.tickets;
        if (s.season < 0) { season_tickets_start(w, t.id, season); continue; }
        if (s.season >= season) continue;
        default_tiers(s, b.seasonPrice);
        if (!s.userPrices) s.tierPrice["standard"] = b.seasonPrice;
        const double rise = s.lastPrice > 0 ? b.seasonPrice / s.lastPrice - 1.0 : 0.0;
        const double seats = ticket_seats(w, t.id);
        // renewals by type
        std::map<std::string, double> kept;
        s.before = sum_of(s.holders);
        for (const char* k : kTypes) {
            s.renewRate[k] = renew_rate(w, t.id, k, rise);
            kept[k] = get(s.holders, k) * s.renewRate[k];
        }
        double keptAll = sum_of(kept);
        if (keptAll > seats && keptAll > 0) { // fewer seats than holders (a smaller stadium): trimmed evenly
            for (auto& [k, v] : kept) v *= seats / keptAll;
            keptAll = seats;
        }
        s.renewed = keptAll;
        s.lapsed = std::max(0.0, s.before - keptAll);
        double open = seats - keptAll;
        // lapsed seats go back on sale: the waiting list first
        const double listAll = sum_of(s.waiting);
        const double take = std::min(open, listAll);
        s.fromList = take;
        for (const char* k : kTypes) {
            const double fromList = listAll > 0 ? get(s.waiting, k) * take / listAll : 0.0;
            s.holders[k] = kept[k] + fromList;
            s.waiting[k] = std::max(0.0, get(s.waiting, k) - fromList);
        }
        open -= take;
        // then this spring's new demand
        const auto d = demand_by_type(w, t.id, seats);
        std::map<std::string, double> want;
        for (const char* k : kTypes) want[k] = std::max(0.0, get(d, k) - s.holders[k]);
        const double wantAll = sum_of(want), sell = std::max(0.0, std::min(open, wantAll));
        s.newSales = sell;
        for (const char* k : kTypes) s.holders[k] += wantAll > 0 ? want[k] * sell / wantAll : 0.0;
        open -= sell;
        // the list: the names left keep their type's renewal share; demand still unmet joins it
        for (const char* k : kTypes) s.waiting[k] = std::max(s.waiting[k] * s.renewRate[k], get(d, k) - s.holders[k]);
        s.seats = seats;
        s.unsold = std::max(0.0, open);
        s.demand = sum_of(d);
        s.lastPrice = b.seasonPrice;
        s.season = season;
        // the soak's reads (#20 register #104): renewals by fan type, a bad year's above all
        if (s.before > 0) {
            seat_count(w, "st:teams");
            seat_count(w, "st:renewSum", s.renewed / s.before);
            if (sum_of(s.waiting) >= 1.0) seat_count(w, "st:waitingTeams");
            if (s.unsold >= 1.0) seat_count(w, "st:unsoldTeams");
            if (last_win_share(w, t.id) < bad) {
                seat_count(w, "st:badN");
                seat_count(w, "st:badHardcore", s.renewRate["hardcore"]);
                seat_count(w, "st:badFairweather", s.renewRate["fairweather"]);
                seat_count(w, "st:badCorporate", s.renewRate["corporate"]);
            }
        }
    }
}

double season_ticket_holders(const World& w, const std::string& team)
{
    if (business_layer(w) == "off") return 0.0;
    const auto it = w.teams.find(team);
    if (it == w.teams.end() || it->second.business.tickets.season < 0) return 0.0;
    return sum_of(it->second.business.tickets.holders);
}

double season_tier_price(const World& w, const std::string& team, const std::string& tier)
{
    const BusinessState& b = w.teams.at(team).business;
    if (tier == "standard") return b.seasonPrice;
    return get(b.tickets.tierPrice, tier, 1.0);
}

bool season_tickets_user_price(const World& w, const std::string& team, double* standard)
{
    const SeasonTicketState& s = w.teams.at(team).business.tickets;
    if (!s.userPrices || !s.tierPrice.count("standard")) return false;
    if (standard) *standard = s.tierPrice.at("standard");
    return true;
}

std::string season_tickets_take_over(World& w, const std::string& team, bool you)
{
    if (!w.teams.count(team)) return "unknown team " + team;
    if (business_layer(w) == "off") return "the business layer is off: your business staff handle season tickets";
    BusinessState& b = w.teams.at(team).business;
    SeasonTicketState& s = b.tickets;
    default_tiers(s, b.seasonPrice);
    if (you) {
        if (s.userPrices) return "you set the prices already";
        s.userPrices = true;
        s.tierPrice["standard"] = b.seasonPrice; // you start from the staff's prices
        return "";
    }
    if (!s.userPrices) return "your business staff set the prices already";
    s.userPrices = false;
    for (const auto& t : season_ticket_tiers())
        if (t != "standard") s.tierPrice[t] = 1.0; // the staff keep the premium tiers at the reference; the standard price is theirs at the next league year
    return "";
}

std::string season_ticket_price(World& w, const std::string& team, const std::string& tier, double index)
{
    if (!w.teams.count(team)) return "unknown team " + team;
    if (business_layer(w) == "off") return "the business layer is off: your business staff handle season tickets";
    const auto& tiers = season_ticket_tiers();
    if (std::find(tiers.begin(), tiers.end(), tier) == tiers.end()) return "unknown tier '" + tier + "' (standard, club, loge, luxury)";
    const double lo = TK(w).at("priceMin").get<double>(), hi = TK(w).at("priceMax").get<double>();
    if (!(index >= lo && index <= hi)) {
        char buf[96];
        std::snprintf(buf, sizeof buf, "a price index between %.2f and %.2f", lo, hi);
        return buf;
    }
    BusinessState& b = w.teams.at(team).business;
    SeasonTicketState& s = b.tickets;
    if (tier == "standard" && in_regular_season(w)) return "season tickets are sold for this season: set next season's price after the last regular-season game";
    default_tiers(s, b.seasonPrice);
    if (!s.userPrices) {
        s.userPrices = true;
        s.tierPrice["standard"] = b.seasonPrice;
    }
    s.tierPrice[tier] = index;
    // before the season the standard price applies at once; after the last game it waits for the next league year
    if (tier == "standard" && (w.year.weekGames.empty() || w.today < w.year.weekGames.front())) b.seasonPrice = b.ticketPrice = index;
    return "";
}

Json season_tickets_view(const World& w, const std::string& team)
{
    Json v = Json::object();
    const BusinessState& b = w.teams.at(team).business;
    const SeasonTicketState& s = b.tickets;
    v["layer"] = business_layer(w);
    v["setBy"] = s.userPrices ? "you" : "business staff";
    if (business_layer(w) == "off" || s.season < 0) {
        v["note"] = "Your business staff handle season tickets";
        return v;
    }
    const double holders = sum_of(s.holders);
    v["season"] = s.season;
    v["holders"] = static_cast<long long>(std::llround(holders));
    v["seats"] = static_cast<long long>(std::llround(s.seats));
    v["waiting"] = static_cast<long long>(std::llround(sum_of(s.waiting)));
    v["unsold"] = static_cast<long long>(std::llround(s.unsold));
    v["renewalRate"] = s.before > 0 ? std::round(1000.0 * s.renewed / s.before) / 10.0 : -1.0;
    v["lapsed"] = static_cast<long long>(std::llround(s.lapsed));
    v["fromList"] = static_cast<long long>(std::llround(s.fromList));
    v["newSales"] = static_cast<long long>(std::llround(s.newSales));
    Json types = Json::array();
    for (const char* k : kTypes) {
        Json x = Json::object();
        x["type"] = k;
        x["holders"] = static_cast<long long>(std::llround(get(s.holders, k)));
        x["waiting"] = static_cast<long long>(std::llround(get(s.waiting, k)));
        x["renewal"] = s.before > 0 ? std::round(1000.0 * get(s.renewRate, k)) / 10.0 : -1.0;
        types.push_back(x);
    }
    v["byType"] = types;
    // this season's season-ticket revenue: every holder pays the season price for each regular-season home game
    const int mi = std::clamp(w.L.city_of(team).marketIndex, 1, 5);
    const double rev = holders * home_games(w, team) * TK(w).at("refPrice")[static_cast<std::size_t>(mi)].get<double>() * b.seasonPrice * price_index(w, w.year.season) / 1e6;
    v["revenueM"] = std::round(rev * 10) / 10;
    Json tiers = Json::array();
    for (const auto& t : season_ticket_tiers())
        tiers.push_back({{"id", t}, {"label", ST(w).at("tiers").value(t, t)}, {"price", std::round(100.0 * season_tier_price(w, team, t)) / 100.0}});
    v["tiers"] = tiers;
    v["standardOpen"] = !in_regular_season(w);
    // a business risk: holders lost faster than the list and new sales replace them
    std::string risk;
    if (s.before > 0 && s.renewed / s.before < ST(w).value("riskRenewal", 0.85) && s.unsold >= 1.0) {
        char buf[200];
        std::snprintf(buf, sizeof buf, "Business risk: %lld season-ticket holders lost this spring (%.0f%% renewed) and %lld seats unsold", static_cast<long long>(std::llround(s.lapsed)),
                      100.0 * s.renewed / s.before, static_cast<long long>(std::llround(s.unsold)));
        risk = buf;
    }
    v["risk"] = risk;
    return v;
}

} // namespace fmgmt
