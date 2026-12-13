// The business (Topic 6 B-C, MG32). See business.h and data/business/business.json.
#include "footballmgmt/business.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/brand.h"
#include "footballmgmt/facilities.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/season_tickets.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/stadium.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

namespace {

const Json& B(const World& w) { return w.businessData; }

const char* kTypes[] = {"hardcore", "core", "family", "fairweather", "corporate", "casual", "international"};
const char* kRoles[] = {"President of business operations", "Marketing and sales director", "PR director"};

// #17: the league price index (each season's base growth), not a fixed 6 %
double inflation(const World& w, int season = 0) { return price_index(w, season ? season : w.year.season); }
// TV money: the index and the TV deals' jumps
double tv_money(const World& w, int season = 0) { return league_tv_money_m(w, season ? season : w.year.season); }

const Staff* staff_in(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

double fit_of(const World& w, const std::string& team, const std::string& role)
{
    const Staff* s = staff_in(w, team, role);
    return s ? role_fit(w.sd, *s, role) : 10.0;
}

const Json* trait_json(const World& w, const std::string& team, const std::string& role)
{
    const Staff* s = staff_in(w, team, role);
    if (!s) return nullptr;
    const Json& list = B(w).at("traits").at(role);
    if (list.empty()) return nullptr;
    return &list.at(Rng::hash("biz-trait/" + s->id) % list.size());
}

// Trait effects across the three roles: multipliers multiply, additive keys add.
double trait_mult(const World& w, const std::string& team, const std::string& key)
{
    double m = 1.0;
    for (const char* r : kRoles)
        if (const Json* t = trait_json(w, team, r))
            if (t->at("effects").contains(key)) m *= t->at("effects").at(key).get<double>();
    return m;
}

double trait_add(const World& w, const std::string& team, const std::string& key)
{
    double a = 0.0;
    for (const char* r : kRoles)
        if (const Json* t = trait_json(w, team, r))
            if (t->at("effects").contains(key)) a += t->at("effects").at(key).get<double>();
    return a;
}

double role_term(const World& w, const std::string& team, const std::string& role)
{
    return B(w).value("perPoint", 0.012) * (fit_of(w, team, role) - 10.0);
}

double marketing_mult(const World& w, const std::string& team) { return 1.0 + role_term(w, team, "Marketing and sales director"); }

double season_share(const World& w, const std::string& team)
{
    int g = 0;
    double won = 0;
    for (const auto& r : w.season.results) {
        if (r.home != team && r.away != team) continue;
        ++g;
        const int m = r.home == team ? r.homeScore : r.awayScore, o = r.home == team ? r.awayScore : r.homeScore;
        won += m > o ? 1.0 : m == o ? 0.5 : 0.0;
    }
    if (g == 0) return w.history.empty() ? 0.5 : w.history.back().standings.of(team).pct();
    return won / g;
}

double recent_share(const World& w, const std::string& team, int n)
{
    int g = 0;
    double won = 0;
    for (auto it = w.season.results.rbegin(); it != w.season.results.rend() && g < n; ++it) {
        if (it->home != team && it->away != team) continue;
        ++g;
        const int m = it->home == team ? it->homeScore : it->awayScore, o = it->home == team ? it->awayScore : it->homeScore;
        won += m > o ? 1.0 : m == o ? 0.5 : 0.0;
    }
    return g ? won / g : season_share(w, team);
}

double multi_year_share(const World& w, const std::string& team)
{
    double sum = season_share(w, team);
    int n = 1;
    for (auto it = w.history.rbegin(); it != w.history.rend() && n < 3; ++it, ++n) sum += it->standings.of(team).pct();
    return sum / n;
}

// Ticket demand's memory of winning: this season's win share and the last two seasons', weighted by
// `tickets.form`. This season's weight grows with the games played, so before the season (when the season
// price is set) only the past counts, and years of losing wear down the season-ticket base.
double ticket_form(const World& w, const std::string& team)
{
    const Json& F = B(w).at("tickets").at("form");
    int played = 0, scheduled = 0;
    for (const auto& r : w.season.results) played += r.home == team || r.away == team;
    for (const auto& g : w.season.schedule.games) scheduled += g.home == team || g.away == team;
    const double wThis = F.value("thisSeason", 0.5) * (scheduled > 0 ? std::min(1.0, static_cast<double>(played) / scheduled) : 0.0);
    double sum = played > 0 ? wThis * season_share(w, team) : 0.0, wsum = played > 0 ? wThis : 0.0;
    const Json& past = F.at("past");
    auto it = w.history.rbegin();
    for (std::size_t i = 0; i < past.size(); ++i) {
        const double wt = past[i].get<double>();
        sum += wt * (it != w.history.rend() ? it->standings.of(team).pct() : 0.5);
        wsum += wt;
        if (it != w.history.rend()) ++it;
    }
    return wsum > 0 ? sum / wsum : 0.5;
}

int stars(const World& w, const std::string& team, bool internationalOnly)
{
    int n = 0;
    // the fans' stars: the public's read (Rob 2026-12-12: fogged), never the truth
    for (const Player* p : w.on_team(team, Status::Roster)) n += (!internationalOnly || p->international) && seen_as_star(w, "", *p);
    return n;
}

int international_players(const World& w, const std::string& team)
{
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) n += p->international;
    return n;
}


bool rival_game(const World& w, const std::string& team, const std::string& opp)
{
    if (opp.empty() || w.L.team_index(opp) < 0) return false;
    const Team& a = w.L.team(team);
    const Team& b = w.L.team(opp);
    return a.rivalId == opp || b.rivalId == team || a.divisionId == b.divisionId;
}

int capacity_of(const World& w, const std::string& team)
{
    const int c = w.L.team(team).stadium.capacity;
    return static_cast<int>(std::lround((c > 0 ? c : 65000) * (1.0 + facility_value(w, team, "capacity")))); // #78: seating capacity
}

// Premium-seat demand at the reference price (1 = every premium seat sold): corporate fans, the stadium's premium
// parts, the market, the business staff, and the share of seats sold as premium
double suite_demand_of(const World& w, const std::string& home)
{
    const BusinessState& b = w.teams.at(home).business;
    const Json& S = B(w).at("suites");
    const double corporate = b.mix.count("corporate") ? b.mix.at("corporate") : 0.08;
    return (corporate / 0.08) * (1.0 + facility_value(w, home, "suites")) * (1.0 + 0.15 * (w.L.city_of(home).marketIndex - 3)) * trait_mult(w, home, "suites") *
           marketing_mult(w, home) * std::sqrt(S.at("shareDefault").get<double>() / std::max(0.005, b.suiteShare));
}

// Normal fan mix for the club's city, market and age (business_init; a relocated club drifts back to it)
std::map<std::string, double> city_mix(const World& w, const std::string& team)
{
    const Json& J = B(w);
    const Team& t = w.L.team(team);
    const City& c = w.L.city_of(team);
    const bool abroad = c.region != "north_america" || c.country == "Mexico";
    std::map<std::string, double> mix;
    for (const char* k : kTypes) mix[k] = J.at("mix").at(k).get<double>();
    const Json& A = J.at("mixAdjust");
    if (c.marketIndex >= 4) { mix["corporate"] += A.at("bigMarketCorporate").get<double>(); mix["casual"] += A.at("bigMarketCasual").get<double>(); }
    if (t.founded > 0 && t.founded <= 1960) mix["hardcore"] += A.at("oldClubHardcore").get<double>();
    if (abroad) mix["international"] += A.at("internationalAbroad").get<double>();
    return mix;
}

std::string priority_for(const World& w, const std::string& team)
{
    const auto& sc = w.teams.at(team).owner.scales;
    auto m = sc.find("motive");
    const int motive = m == sc.end() ? 10 : m->second;
    return motive >= 14 ? "profit" : motive <= 7 ? "fill_seats" : "balanced";
}

void normalise(std::map<std::string, double>& mix, double minShare)
{
    for (auto& [k, v] : mix) v = std::max(v, minShare);
    double s = 0;
    for (const auto& [k, v] : mix) s += v;
    for (auto& [k, v] : mix) v /= s;
}

void set_levers(World& w, const std::string& team)
{
    BusinessState& b = w.teams.at(team).business;
    const bool mine = team == w.userTeam && business_layer(w) != "off"; // M8: what you set stays yours
    if (!(mine && b.priorityByUser)) b.priority = priority_for(w, team);
    const Json& P = B(w).at("priorities").at(b.priority);
    if (!(mine && b.concessionsByUser)) b.concessionPrice = P.at("concessions").get<double>();
    if (!(mine && b.merchByUser)) b.merchPrice = P.at("merch").get<double>();
    b.suiteShare = std::clamp(P.at("suites").get<double>(), B(w).at("suites").at("shareMin").get<double>(), B(w).at("suites").at("shareMax").get<double>());
}

void set_budget(World& w, const std::string& team, double revenueM, int season)
{
    budget_letter(w, team, revenueM, season); // #49: the owner's letter (budget.cpp)
}

// What a season should bring in at today's state: the first budget and the owner's forecast.
double projected_revenue(const World& w, const std::string& team)
{
    const BusinessState& b = w.teams.at(team).business;
    int homeGames = 0;
    for (const auto& g : w.season.schedule.games) homeGames += g.home == team && !g.neutral;
    if (homeGames == 0) homeGames = 8;
    const GateQuote q = ticket_quote(w, team, "", b.ticketPrice);
    const double perGame = q.revenueM + q.attendance * B(w).at("concessions").at("perFan").get<double>() * inflation(w) / 1e6 +
                           capacity_of(w, team) * b.suiteShare * B(w).at("suites").at("pricePerSeat").get<double>() * inflation(w) / 1e6 * 0.9;
    return tv_money(w) + homeGames * perGame + 40.0 * inflation(w);
}

double merch_week(const World& w, const std::string& team)
{
    const BusinessState& b = w.teams.at(team).business;
    const Json& M = B(w).at("merch");
    double weighted = 0;
    for (const auto& [k, v] : b.mix) weighted += v * M.at("typeWeight").value(k, 1.0);
    const int weeks = std::max<int>(1, static_cast<int>(w.year.weekGames.size()) - 1);
    const double price = b.merchPrice;
    return b.fanBaseK * M.at("perThousandFans").get<double>() * weighted * (1.0 + M.at("perStar").get<double>() * stars(w, team, false)) *
           (1.0 + M.at("winShare").get<double>() * (season_share(w, team) - 0.5)) * std::pow(price, 1.0 - M.at("elasticity").get<double>()) *
           trait_mult(w, team, "merch") * marketing_mult(w, team) * brand_merch_mult(w, team) * inflation(w) / weeks; // #23: a new jersey sells
}

double fan_target(const World& w, const std::string& team, const std::string& type)
{
    const TeamFile& tf = w.teams.at(team);
    const BusinessState& b = tf.business;
    const double ws = season_share(w, team);
    const double over = std::max(0.0, b.ticketPrice - 1.0);
    const double mk = B(w).at("marketing").value("satisfaction", 12.0) * (b.budget.count("marketing") ? b.budget.at("marketing") / (B(w).at("marketing").value("refM", 12.0) * inflation(w)) - 1.0 : 0.0);
    const int mi = w.L.city_of(team).marketIndex;
    double t = 50;
    if (type == "hardcore") t = 55 + 30 * (tf.locker.buyIn - 50) / 50 + 10 * (ws - 0.5) + trait_add(w, team, "hardcoreSat");
    else if (type == "core") t = 50 + 70 * (multi_year_share(w, team) - 0.5) - 30 * over;
    else if (type == "family") t = 60 - 50 * over - 40 * (b.concessionPrice - 1.0) + 0.5 * mk + trait_add(w, team, "familySat");
    else if (type == "fairweather") t = 50 + 120 * (recent_share(w, team, 4) - 0.5);
    else if (type == "corporate") t = 50 + 4 * (mi - 3) + 40 * (ws - 0.5);
    else if (type == "casual") t = 45 + 4 * stars(w, team, false) + mk + 40 * (ws - 0.5) + trait_add(w, team, "casualSat");
    else if (type == "international") t = 45 + 3 * international_players(w, team) + 10 * stars(w, team, true) + 20 * (ws - 0.5);
    t += facility_value(w, team, "fans", type);  // #78: the stadium parts (seat quality, boxes, restrooms, ...)
    t -= sponsor_sat_down(w, team, type); // #49 B7: a sponsor's grumble (C7, C8)
    t += brand_fan_term(w, team, type);   // #23: a rebrand's pull, fading out
    t += stadium_fan_term(w, team, type); // #104: a new stadium's pull, fading out
    return std::clamp(t, 0.0, 100.0);
}

double atmosphere_at(const World& w, const std::string& team, double fill)
{
    const BusinessState& b = w.teams.at(team).business;
    const Json& A = B(w).at("atmosphere");
    double loud = 0;
    for (const auto& [k, v] : b.mix) loud += v * A.at("loud").value(k, 1.0);
    return std::clamp(100.0 * fill * loud * (0.5 + 0.5 * b.confidence / 100.0) - B(w).at("suites").value("quiet", 2.5) * b.suiteShare * 100.0 +
                          facility_value(w, team, "atmosphere"), 0.0, 100.0); // #78: stadium audio
}

} // namespace

double business_role_term(const World& w, const std::string& team, const std::string& role) { return role_term(w, team, role); }

double general_seats(const World& w, const std::string& team) { return capacity_of(w, team) * (1.0 - w.teams.at(team).business.suiteShare); }

double suite_demand(const World& w, const std::string& team) { return suite_demand_of(w, team); }

void business_relocated(World& w, const std::string& team, double fanBaseShare, const std::map<std::string, double>& mix)
{
    const Json& J = B(w);
    BusinessState& b = w.teams.at(team).business;
    const City& c = w.L.city_of(team);
    const bool abroad = c.region != "north_america" || c.country == "Mexico";
    // the old city's fans are lost; the new city's start fresh, mostly casual, and drift toward the city's own mix
    b.fanBaseK = fanBaseShare * J.at("fanBase").at("basePerMarket").get<double>() * c.marketIndex * (abroad ? J.at("fanBase").at("europeMexico").get<double>() : 1.0);
    b.baseMix = city_mix(w, team);
    normalise(b.baseMix, J.value("minShare", 0.02));
    b.mix.clear();
    for (const char* k : kTypes) b.mix[k] = mix.count(k) ? mix.at(k) : b.baseMix.at(k);
    normalise(b.mix, J.value("minShare", 0.02));
    for (const char* k : kTypes) b.sat[k] = 55;
    b.confidence = b.confidenceWeekAgo = 55;
    b.atmosphere = 60;
}

std::string business_layer(const World& w)
{
    const std::string l = B(w).value("layer", std::string("full"));
    return l == "light" ? "delegate" : l; // Topic 9 7a renamed light to delegate; older data files still read
}

std::string business_trait(const World& w, const std::string& team, const std::string& role)
{
    const Json* t = trait_json(w, team, role);
    return t ? t->at("id").get<std::string>() : "";
}

GateQuote ticket_quote(const World& w, const std::string& team, const std::string& opponent, double priceIndex)
{
    const BusinessState& b = w.teams.at(team).business;
    const Json& T = B(w).at("tickets");
    const int mi = std::clamp(w.L.city_of(team).marketIndex, 1, 5);
    const double cap = capacity_of(w, team) * (1.0 - b.suiteShare);
    GateQuote q;
    q.price = priceIndex;
    q.demand = T.at("base")[mi].get<double>() * (0.55 + 0.45 * b.confidence / 100.0) * std::clamp(1.0 + T.at("winShare").get<double>() * (ticket_form(w, team) - 0.5), T.at("winRange")[0].get<double>(), T.at("winRange")[1].get<double>()) *
               (1.0 + (rival_game(w, team, opponent) ? T.at("rival").get<double>() : 0.0)) * trait_mult(w, team, "tickets") * marketing_mult(w, team) *
               std::pow(priceIndex, -T.at("elasticity").get<double>());
    q.fill = std::min(1.0, q.demand);
    q.attendance = cap * q.fill;
    q.revenueM = q.attendance * T.at("refPrice")[mi].get<double>() * priceIndex * inflation(w) / 1e6;
    return q;
}

double atmosphere_edge(const World& w, const std::string& team)
{
    if (business_layer(w) == "off") return 0.0;
    return (w.teams.at(team).business.atmosphere - 60.0) * B(w).at("atmosphere").value("edgePerPoint", 0.03);
}

double fan_confidence(const World& w, const std::string& team)
{
    if (business_layer(w) == "off") return -1.0;
    return w.teams.at(team).business.confidence;
}

double operating_result(const World& w, const std::string& team)
{
    const BusinessBooks& k = w.teams.at(team).business.books;
    return k.revenue() - k.playerCashM - k.operationsM;
}

double projected_operating_result(const World& w, const std::string& team)
{
    const TeamFile& tf = w.teams.at(team);
    const BusinessState& b = tf.business;
    if (b.books.season == w.year.season) return operating_result(w, team); // closed already
    const double tv = business_layer(w) != "off" ? tv_money(w) : 0.0;
    const auto cash = tf.cap.cash.find(w.year.season);
    const double playerCash = cash == tf.cap.cash.end() ? 0.0 : static_cast<double>(cash->second) / 1e6;
    // #49: staff and facilities as committed, plus the owner's running costs (out of sight)
    const double ops = area_committed_m(w, team, "staff") + area_committed_m(w, team, "facilities") +
                       b.runningM * (1.0 - role_term(w, team, "President of business operations")) * trait_mult(w, team, "costs");
    return b.books.revenue() + tv - playerCash - ops;
}

double facilities_budget(const World& w, const std::string& team)
{
    const TeamFile& tf = w.teams.at(team);
    // #49: the Facilities area's free money (Off keeps the areas too; no letter yet: the placeholder)
    if (!tf.business.budget.count("facilities")) return w.facilityData.value("placeholderBudgetM", 18.0);
    return tf.business.budget.at("facilities");
}

double facility_cost_mult(const World& w, const std::string& team)
{
    if (business_layer(w) == "off") return 1.0;
    return trait_mult(w, team, "facilityCost") * (1.0 - role_term(w, team, "President of business operations"));
}

double pr_media_term(const World& w, const std::string& team)
{
    if (business_layer(w) == "off") return 0.0;
    return 0.5 * (fit_of(w, team, "PR director") - 10.0) + trait_add(w, team, "media");
}

double pr_incident_shield(const World& w, const std::string& team)
{
    if (business_layer(w) == "off") return 1.0;
    return trait_mult(w, team, "mediaShield");
}

// The season ticket price, set before the season: the price that would sell the priority's fill rate on
// past form and today's fan confidence (the president's forecast has an error), never below the floor.
static void set_season_price(World& w, const std::string& team, int season = -1)
{
    BusinessState& b = w.teams.at(team).business;
    const Json& T = B(w).at("tickets");
    // the staff pop-up (Rob 2026-12-12): with the business yours (full layer) the president sets the price only when
    // you let him; left alone, last season's price stands
    if (business_layer(w) == "full" && b.seasonPrice > 0 && !season_tickets_user_price(w, team, nullptr) && staff_hold(w, team, "business")) {
        b.ticketPrice = b.seasonPrice;
        w.log_tx(team, "season_price", "", "season ticket price kept at last season's");
        return;
    }
    const double fill = B(w).at("priorities").at(b.priority).at("fill").get<double>();
    double price = std::pow(ticket_quote(w, team, "", 1.0).demand / fill, 1.0 / T.at("elasticity").get<double>());
    const bool forecaster = business_trait(w, team, "President of business operations") == "forecaster";
    Rng r(w.seed ^ Rng::hash("season-price/" + team + "/" + std::to_string(season < 0 ? w.year.season : season)), 37);
    const double err = forecaster ? 0.0 : std::max(0.0, 0.03 - 0.003 * (fit_of(w, team, "President of business operations") - 10.0));
    price *= 1.0 + r.gauss(0.0, err);
    b.seasonPrice = b.ticketPrice = std::clamp(price, T.at("priceMin").get<double>(), T.at("priceMax").get<double>());
    if (double mine = 0; season_tickets_user_price(w, team, &mine)) b.seasonPrice = b.ticketPrice = mine; // #105: you took the prices over
    else if (team == w.userTeam) { // (the staff pop-up's preview reads it)
        char buf[96];
        std::snprintf(buf, sizeof buf, "season ticket price set at %.2f of the reference", b.seasonPrice);
        w.log_tx(team, "season_price", "", buf);
    }
}

void season_price_preview(World& w, const std::string& team) { set_season_price(w, team, w.year.season + 1); } // (next season's draw: the forecast the new league year makes)

void business_init(World& w)
{
    const Json& J = B(w);
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        BusinessState& b = tf.business;
        const City& c = w.L.city_of(t.id);
        const bool abroad = c.region != "north_america" || c.country == "Mexico";
        b.fanBaseK = J.at("fanBase").at("basePerMarket").get<double>() * c.marketIndex * (abroad ? J.at("fanBase").at("europeMexico").get<double>() : 1.0);
        b.mix.clear();
        for (const char* k : kTypes) b.mix[k] = J.at("mix").at(k).get<double>();
        const Json& A = J.at("mixAdjust");
        if (c.marketIndex >= 4) { b.mix["corporate"] += A.at("bigMarketCorporate").get<double>(); b.mix["casual"] += A.at("bigMarketCasual").get<double>(); }
        if (t.founded > 0 && t.founded <= 1960) b.mix["hardcore"] += A.at("oldClubHardcore").get<double>();
        if (abroad) b.mix["international"] += A.at("internationalAbroad").get<double>();
        normalise(b.mix, J.value("minShare", 0.02));
        b.baseMix = b.mix;
        for (const char* k : kTypes) b.sat[k] = 55;
        b.confidence = b.confidenceWeekAgo = 55;
        b.atmosphere = 60;
        set_levers(w, t.id);
        set_season_price(w, t.id);
        b.books = BusinessBooks{};
        b.books.season = w.year.season;
        set_budget(w, t.id, projected_revenue(w, t.id), w.year.season);
        season_tickets_start(w, t.id, w.year.season); // #105: the first holders, from demand
    }
    stadium_init(w); // #104: each stadium's age at the save's start
}

std::string business_set_priority(World& w, const std::string& team, const std::string& priority, bool you)
{
    if (!w.teams.count(team)) return "unknown team " + team;
    if (business_layer(w) == "off") return "the business layer is off: your business staff run it";
    BusinessState& b = w.teams.at(team).business;
    if (!you) {
        b.priorityByUser = false;
        set_levers(w, team);
        w.log_tx(team, "business_priority", "", "the business priority back with your staff: " + b.priority);
        return "";
    }
    if (!B(w).at("priorities").contains(priority)) return "unknown priority '" + priority + "' (fill_seats, balanced, profit)";
    b.priority = priority;
    b.priorityByUser = true;
    set_levers(w, team); // the staff's levers follow the new priority (yours stay)
    w.log_tx(team, "business_priority", "", "business priority: " + priority);
    return "";
}

std::string business_set_lever(World& w, const std::string& team, const std::string& lever, double value, bool you)
{
    if (!w.teams.count(team)) return "unknown team " + team;
    if (business_layer(w) == "off") return "the business layer is off: your business staff run it";
    BusinessState& b = w.teams.at(team).business;
    char buf[128];
    if (lever == "concessions" || lever == "merch") {
        const Json& L = B(w).at(lever);
        bool& by = lever == "concessions" ? b.concessionsByUser : b.merchByUser;
        double& price = lever == "concessions" ? b.concessionPrice : b.merchPrice;
        by = you;
        if (!you) set_levers(w, team);
        else price = std::clamp(value, L.at("priceMin").get<double>(), L.at("priceMax").get<double>());
        std::snprintf(buf, sizeof buf, "%s price %.2f of the reference%s", lever == "concessions" ? "concession" : "merchandise", price, you ? "" : " (your staff's)");
    } else if (lever == "game_ticket") {
        const double band = B(w).at("tickets").value("inSeasonBand", 0.1);
        b.gamePriceByUser = you;
        b.gamePriceShift = you ? std::clamp(value, -band, band) : 0.0;
        if (you) std::snprintf(buf, sizeof buf, "single-game tickets at %+.0f%% of the season price", b.gamePriceShift * 100);
        else std::snprintf(buf, sizeof buf, "single-game ticket prices back with your staff");
    } else
        return "unknown lever '" + lever + "' (concessions, merch, game_ticket)";
    w.log_tx(team, "business_lever", "", buf);
    return "";
}

void business_new_league_year(World& w, int season)
{
    const int s = season;
    // #17: the cap is set on cap day by the league (cap_economy.cpp), whatever the business layer is
    for (const auto& t : w.L.teams) {
        BusinessState& b = w.teams.at(t.id).business;
        set_levers(w, t.id);
        set_season_price(w, t.id);
        // last season's revenue at this season's prices, TV at this season's deal
        const double lastRevenue = b.history.empty() ? projected_revenue(w, t.id)
                                                     : (b.history.back().revenue() - b.history.back().tvM) * inflation(w, s) / inflation(w, b.history.back().season) + tv_money(w, s);
        b.books = BusinessBooks{};
        b.books.season = s;
        b.gates.clear();
        set_budget(w, t.id, lastRevenue, s);
    }
    season_tickets_spring(w, s); // #105: spring renewals at the new season price, the waiting list, new sales
    budget_news(w, s);           // #103: the biggest budget moves make the league news
    budget_ai_moves(w); // #49 B9: AI clubs move money by their plan before free agency
}

GateQuote home_game_quote(const World& w, const std::string& home, const std::string& away, bool playoff)
{
    const BusinessState& b = w.teams.at(home).business;
    const Json& T = B(w).at("tickets");
    // Most seats are sold before the season at the season price; single-game pricing moves within a band of
    // it toward the priority's fill rate for this opponent and today's form. It cannot go below the floor, so a
    // collapsing season shows as empty seats rather than giveaway tickets.
    const double fill = B(w).at("priorities").at(b.priority).at("fill").get<double>();
    const GateQuote at1 = ticket_quote(w, home, away, 1.0);
    const double want = std::pow(at1.demand / fill, 1.0 / T.at("elasticity").get<double>());
    const double band = T.value("inSeasonBand", 0.1);
    double price = std::clamp(want, b.seasonPrice * (1.0 - band), b.seasonPrice * (1.0 + band));
    if (b.gamePriceByUser && home == w.userTeam && business_layer(w) != "off") // M8: your single-game price, inside the band
        price = b.seasonPrice * (1.0 + std::clamp(b.gamePriceShift, -band, band));
    if (playoff) price = b.seasonPrice * std::pow(T.value("playoffMultiplier", 1.6), 1.0 / T.at("elasticity").get<double>());
    price = std::clamp(price, T.at("priceMin").get<double>(), T.at("priceMax").get<double>());
    GateQuote q = ticket_quote(w, home, away, price);
    const double refPrice = T.at("refPrice")[std::clamp(w.L.city_of(home).marketIndex, 1, 5)].get<double>();
    if (playoff) { // playoff demand: every seat
        q.fill = 1.0;
        q.attendance = capacity_of(w, home) * (1.0 - b.suiteShare);
        q.revenueM = q.attendance * refPrice * price * inflation(w) / 1e6;
    } else if (const double held = std::min(season_ticket_holders(w, home), capacity_of(w, home) * (1.0 - b.suiteShare)); held > 0) {
        // #105: season-ticket holders paid the season price for every home game and come (a floor under the crowd);
        // single games sell the rest at this game's price
        const double single = std::max(0.0, q.attendance - held);
        q.attendance = held + single;
        q.fill = q.attendance / std::max(1.0, capacity_of(w, home) * (1.0 - b.suiteShare));
        q.revenueM = (held * b.seasonPrice + single * price) * refPrice * inflation(w) / 1e6;
    }
    return q;
}

void business_home_game(World& w, const std::string& home, const std::string& away, bool playoff)
{
    if (business_layer(w) == "off") return;
    BusinessState& b = w.teams.at(home).business;
    const GateQuote q = home_game_quote(w, home, away, playoff);
    const double price = q.price;
    b.ticketPrice = playoff ? b.ticketPrice : price;
    const Json& S = B(w).at("suites");
    const double seats = capacity_of(w, home) * b.suiteShare;
    const double suiteDemand = suite_demand_of(w, home);
    // #105: premium seats by tier (club, loge, luxury), each at its price index (1 = the reference: as before #105)
    double premium = 0;
    {
        const Json& ST = B(w).at("seasonTickets");
        const double e = ST.value("premiumElasticity", 1.2);
        for (const auto& [tier, share] : ST.at("premiumSplit").items()) {
            const double p = season_tier_price(w, home, tier);
            premium += share.get<double>() * std::min(1.0, suiteDemand * std::pow(p, -e)) * p;
        }
    }
    const double suitesM = seats * premium * S.at("pricePerSeat").get<double>() * inflation(w) / 1e6;
    const Json& C = B(w).at("concessions");
    const double concM = q.attendance * C.at("perFan").get<double>() * std::pow(b.concessionPrice, 1.0 - C.at("elasticity").get<double>()) * inflation(w) / 1e6;
    GateRecord g;
    g.day = w.today;
    g.opponent = away;
    g.playoff = playoff;
    g.price = price;
    g.attendance = q.attendance;
    g.capacity = capacity_of(w, home) * (1.0 - b.suiteShare);
    g.ticketsM = q.revenueM;
    g.suitesM = suitesM;
    g.concessionsM = concM;
    b.atmosphere = std::max(0.0, atmosphere_at(w, home, q.fill * (playoff ? 1.08 : 1.0)) - sponsor_atmosphere_down(w, home)); // #49 B7 C11
    g.atmosphere = b.atmosphere;
    b.gates.push_back(g);
    BusinessBooks& k = b.books;
    // #49 B7: a sponsor's stream (C8 tickets, C11 suites) and fans kept away by a sponsor (every fan stream)
    const double tk = q.revenueM * sponsor_stream_mult(w, home, "tickets"), su = suitesM * sponsor_stream_mult(w, home, "suites"),
                 co = concM * sponsor_stream_mult(w, home, "concessions");
    if (playoff) k.playoffsM += tk + su + co;
    else {
        k.ticketsM += tk;
        k.suitesM += su;
        k.concessionsM += co;
        k.attendance += q.attendance;
        k.capacity += g.capacity;
        ++k.homeGames;
    }
}

void fans_week(World& w, const std::string& team)
{
    if (business_layer(w) == "off") return;
    BusinessState& b = w.teams.at(team).business;
    const double pace = B(w).value("fanPace", 0.2);
    const double shield = trait_mult(w, team, "fanShield") * std::clamp(1.0 - 2.0 * role_term(w, team, "PR director"), 0.6, 1.2);
    for (const char* k : kTypes) {
        const double t = fan_target(w, team, k);
        double p = pace;
        if (t < b.sat[k]) p *= shield * direction_fan_shield(w, team); // #80: a declared rebuild buys patience
        if (std::string(k) == "fairweather" && t < b.sat[k]) p *= trait_mult(w, team, "fairweatherHold");
        b.sat[k] += p * (t - b.sat[k]);
    }
    b.confidenceWeekAgo = b.confidence;
    double c = 0;
    for (const auto& [k, v] : b.mix) c += v * b.sat[k];
    b.confidence = c;
    b.books.merchM += merch_week(w, team) * sponsor_stream_mult(w, team, "merch"); // #49 B7 C7
}

void fans_preseason_game(World& w, const std::string& team, const GameResult& result, double scale)
{
    if (business_layer(w) == "off" || scale <= 0) return;
    BusinessState& b = w.teams.at(team).business;
    // the same move a regular week with this result would make (its result counted as a game), x scale
    w.season.results.push_back(result);
    const double pace = B(w).value("fanPace", 0.2) * scale;
    const double shield = trait_mult(w, team, "fanShield") * std::clamp(1.0 - 2.0 * role_term(w, team, "PR director"), 0.6, 1.2);
    for (const char* k : kTypes) {
        const double t = fan_target(w, team, k);
        double p = pace;
        if (t < b.sat[k]) p *= shield * direction_fan_shield(w, team);
        if (std::string(k) == "fairweather" && t < b.sat[k]) p *= trait_mult(w, team, "fairweatherHold");
        b.sat[k] += p * (t - b.sat[k]);
    }
    w.season.results.pop_back();
    double c = 0;
    for (const auto& [k, v] : b.mix) c += v * b.sat[k];
    b.confidence = c;
}

void business_preseason_gate(World& w, const std::string& home, const std::string& away)
{
    if (business_layer(w) == "off") return;
    BusinessState& b = w.teams.at(home).business;
    const Json& T = B(w).at("tickets");
    const Json& G = w.practiceData.at("preseason").at("gate");
    // the crowd a regular-season game at the season price would draw, less 0-5 % (preseason no-shows)
    GateQuote q = ticket_quote(w, home, away, b.seasonPrice);
    Rng r = w.rng("preseason-gate/" + home);
    const auto& drop = G.at("attendanceDrop");
    q.attendance *= 1.0 - (drop[0].get<double>() + r.unit() * (drop[1].get<double>() - drop[0].get<double>()));
    // season-ticket holders pay the season price for it; single games sell at singleGamePrice of it
    const double share = G.value("seasonTicketShare", 0.75);
    const double price = b.seasonPrice * (share + (1.0 - share) * G.value("singleGamePrice", 0.8));
    const int mi = std::clamp(w.L.city_of(home).marketIndex, 1, 5);
    const double ticketsM = q.attendance * T.at("refPrice")[mi].get<double>() * price * inflation(w) / 1e6;
    const Json& C = B(w).at("concessions");
    const double concM = q.attendance * C.at("perFan").get<double>() * std::pow(b.concessionPrice, 1.0 - C.at("elasticity").get<double>()) * inflation(w) / 1e6;
    GateRecord g;
    g.day = w.today;
    g.opponent = away;
    g.preseason = true;
    g.price = price;
    g.attendance = q.attendance;
    g.capacity = capacity_of(w, home) * (1.0 - b.suiteShare);
    g.ticketsM = ticketsM;
    g.concessionsM = concM;
    g.atmosphere = b.atmosphere;
    b.gates.push_back(g);
    b.books.ticketsM += ticketsM * sponsor_stream_mult(w, home, "tickets");
    b.books.concessionsM += concM * sponsor_stream_mult(w, home, "concessions");
}

void business_season_end(World& w)
{
    const Json& J = B(w);
    const Json& Sh = J.at("shift");
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        BusinessState& b = tf.business;
        BusinessBooks& k = b.books;
        k.season = w.year.season;
        if (business_layer(w) != "off") k.tvM = tv_money(w);
        k.playerCashM = static_cast<double>(tf.cap.cash[w.year.season]) / 1e6;
        // #49: staff and facilities as committed, plus the owner's running costs
        k.operationsM = area_committed_m(w, t.id, "staff") + area_committed_m(w, t.id, "facilities") +
                        b.runningM * (1.0 - role_term(w, t.id, "President of business operations")) * trait_mult(w, t.id, "costs");
        // the owner's own payments outside the budget areas: #17 a missed cash floor (it was added before the line above
        // replaced the total, so it never reached the books: fixed in group 10 M6), #23 a rebrand
        if (auto fp = b.floorPaidM.find(w.year.season); fp != b.floorPaidM.end()) k.operationsM += fp->second;
        if (const auto bt = w.brand.teams.find(t.id); bt != w.brand.teams.end())
            if (const auto bp = bt->second.paidM.find(w.year.season); bp != bt->second.paidM.end()) k.operationsM += bp->second;
        k.confidence = b.confidence;
        k.atmosphere = b.atmosphere;
        k.mix = b.mix;
        b.history.push_back(k);
        if (business_layer(w) == "off") continue;
        // the fan mix shifts (O7)
        const double ws = season_share(w, t.id);
        auto& m = b.mix;
        m["fairweather"] *= 1.0 + Sh.at("fairweatherWin").get<double>() * (ws - 0.5) * (ws < 0.5 ? trait_mult(w, t.id, "fairweatherHold") : 1.0);
        const double toCore = m["family"] * Sh.at("familyToCore").get<double>();
        m["family"] -= toCore;
        m["core"] += toCore;
        const double toHard = m["core"] * Sh.at("hardcoreFromCore").get<double>() * (tf.locker.buyIn / 50.0);
        m["core"] -= toHard;
        m["hardcore"] += toHard;
        m["corporate"] *= 1.0 + Sh.at("corporateSuites").get<double>() * (b.suiteShare / J.at("suites").at("shareDefault").get<double>() - 1.0) * 0.2;
        // #49 settled 2: the fan lean follows the marketing director's rating (no marketing money of yours)
        const double mk = std::clamp(J.at("marketing").value("directorK", 2.5) * role_term(w, t.id, "Marketing and sales director"), -0.5, 1.0);
        const double growth = trait_mult(w, t.id, "marketing") * marketing_mult(w, t.id);
        m["casual"] *= 1.0 + J.at("marketing").value("casualGrowth", 0.06) * mk * growth + 0.01 * stars(w, t.id, false);
        m["family"] *= 1.0 + J.at("marketing").value("familyGrowth", 0.03) * mk * growth;
        for (const char* k : kTypes) m[k] *= 1.0 + facility_value(w, t.id, "growth", k); // #78: video board, family zone, store, party deck
        int abroadGames = 0;
        for (const auto& g : w.season.schedule.games) abroadGames += g.neutral && (g.home == t.id || g.away == t.id);
        m["international"] *= 1.0 + Sh.at("internationalPerPlayer").get<double>() * international_players(w, t.id) / 5.0 + Sh.at("internationalAbroadGame").get<double>() * abroadGames;
        for (auto& [k, v] : m) v += J.value("mixReversion", 0.1) * (b.baseMix.count(k) ? b.baseMix.at(k) - v : 0.0); // the club's nature pulls back
        normalise(m, J.value("minShare", 0.02));
        // the fan base grows with confidence
        b.fanBaseK *= 1.0 + 0.02 * (b.confidence - 50.0) / 50.0;
    }
}

} // namespace fmgmt
