// #49 B7 sponsors: one choice a season (group 9 M3). See sponsors.h and data/business/sponsors.json.
#include "footballmgmt/sponsors.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

namespace {

const Json& S(const World& w) { return w.dir.cached("business/sponsors.json"); }

double idx(const World& w, int season)
{
    return price_index(w, season); // #17
}

std::string money(double m)
{
    char buf[32];
    std::snprintf(buf, sizeof buf, std::abs(m) >= 9.95 ? "$%.0fM" : "$%.1fM", m);
    return buf;
}

// The marketing director's quality 0-1 (his fit for the role); no director reads as a weak one
double director_q(const World& w, const std::string& team)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Marketing and sales director") return std::clamp((role_fit(w.sd, s, s.role) - 1.0) / 19.0, 0.0, 1.0);
    return 0.25;
}

double up_mult(const World& w, double q) { const auto& d = S(w).at("director").at("upside"); return d[0].get<double>() + d[1].get<double>() * q; }
double down_mult(const World& w, double q) { const auto& d = S(w).at("director").at("downside"); return d[0].get<double>() - d[1].get<double>() * q; }

// The word for odds as he reads them; the AI and your director act on the same word
std::string risk_word(const World& w, double seen)
{
    const auto& t = S(w).at("director").at("words");
    return seen < t[0].get<double>() ? "a slight chance" : seen < t[1].get<double>() ? "some chance" : "a good chance";
}
double word_chance(const std::string& word) { return word == "a slight chance" ? 0.12 : word == "some chance" ? 0.3 : word == "a good chance" ? 0.55 : 0.0; }

const Json& pool_entry(const World& w, const std::string& id)
{
    for (const auto& e : S(w).at("pool"))
        if (e.at("id").get<std::string>() == id) return e;
    return S(w).at("pool").at(0);
}

double scale_of(const World& w, const std::string& team, const char* k)
{
    const auto& s = w.teams.at(team).owner.scales;
    auto it = s.find(k);
    return it == s.end() ? 10.5 : it->second;
}

bool pride_owner(const World& w, const std::string& team) { return scale_of(w, team, "motive") <= 8; }

double last_pct(const World& w, const std::string& team) { return w.history.empty() ? 0.5 : w.history.back().standings.of(team).pct(); }

// Last season's fan revenue (tickets, suites, concessions, merchandise) and one stream's, $M
double fan_revenue_m(const World& w, const std::string& team, const std::string& stream = "")
{
    const auto& h = w.teams.at(team).business.history;
    if (h.empty()) return stream.empty() ? 220.0 * idx(w, w.year.season) : 50.0 * idx(w, w.year.season);
    const BusinessBooks& k = h.back();
    if (stream == "tickets") return k.ticketsM;
    if (stream == "suites") return k.suitesM;
    if (stream == "merch") return k.merchM;
    if (stream == "concessions") return k.concessionsM;
    return k.ticketsM + k.suitesM + k.concessionsM + k.merchM;
}

// Where an "any" offer goes: a contender (#44 win_now high, or last season above .600) into Players, a rebuilder
// into Facilities, else Players
std::string ai_area(const World& w, const std::string& team)
{
    const int wn = w.teams.at(team).philosophy.get("win_now");
    if (wn >= 12 || last_pct(w, team) >= 0.6) return "players";
    if (wn <= 8) return "facilities";
    return "players";
}

// The AI's value of an offer in $M (what your director uses too): the money, less each cost priced (sponsors.json ai)
double offer_value(const World& w, const std::string& team, const SponsorOffer& o)
{
    const Json& A = S(w).at("ai");
    const Json& d = pool_entry(w, o.id).at("down");
    const std::string k = d.at("kind").get<std::string>();
    double v = 0;
    for (const auto& [a, m] : o.upM) {
        if (a.rfind("stream:", 0) == 0) v += m * fan_revenue_m(w, team, a.substr(7));
        else if (a.rfind("fans:", 0) == 0) v += m * 100.0 * A.value("fanValueM", 1.6) * 0.3;
        else v += a == "each" ? 3 * m : m;
    }
    const double seen = word_chance(o.word);
    // a risk lean: an aggressive GM or a pride owner shrugs off risk, a profit-minded owner minds it more
    const double lean = std::clamp(1.0 - A.value("riskLean", 0.04) * (w.teams.at(team).philosophy.get("aggressive") - 10) - (pride_owner(w, team) ? 0.1 : 0.0) +
                                       (scale_of(w, team, "motive") >= 13 ? 0.1 : 0.0), 0.4, 1.6);
    const double p = std::clamp(last_pct(w, team) * 1.3 - 0.15, 0.08, 0.85); // playoff odds, roughly
    const double games = std::max(1, w.rules.leagueAndCap.seasonGames);
    const int back = S(w).value("backSeasons", 3);
    const double before = v;
    if (k == "fans") v -= lean * seen * o.size * fan_revenue_m(w, team) * (back + 1) / 2.0;
    else if (k == "shaky") v -= lean * seen * (1.0 - o.size) * o.upM.begin()->second;
    else if (k == "morale") v -= A.value("moraleM", 3.0);
    else if (k == "coachLoad") v -= A.value("loadM", 2.5);
    else if (k == "lock") v -= 1.0;
    else if (k == "nextYear") v -= o.size;
    else if (k == "sat") v -= A.value("satM", 0.5) * o.size;
    else if (k == "atmosphere") v -= A.value("atmoM", 0.6) * o.size;
    else if (k == "slot") v -= A.value("slotM", 3.0);
    else if (k == "camp") v -= A.value("campM", 4.0);
    else if (k == "culture") v -= pride_owner(w, team) ? A.value("cultureM", 3.0) : 0.0;
    else if (k == "media") v -= A.value("mediaM", 2.0) * (1.0 - last_pct(w, team)) * 2.0;
    else if (k == "playoffBet") v += p * o.size - (1.0 - p) * o.chance * lean;
    else if (k == "perWin") v += o.size * games * last_pct(w, team);
    else if (k == "discount") v += A.value("useDiscount", 0.35) * o.size;
    if (v < before) v = before + (v - before) * A.value("costWeight", 1.0); // clubs value a sure thing
    return v;
}

int ai_pick(const World& w, const std::string& team)
{
    const SponsorState& s = w.teams.at(team).business.sponsor;
    int best = -1;
    double bv = 0;
    for (int i = 0; i < static_cast<int>(s.offers.size()); ++i) {
        const double v = offer_value(w, team, s.offers[static_cast<std::size_t>(i)]);
        if (v > bv + 1e-9) { bv = v; best = i; }
    }
    return best;
}

// A fan-revenue cut's size this season (the first season whole, then a step less each season)
double cut_now(const SponsorState::FanCut& c) { return c.of > 0 ? c.cut * c.left / c.of : 0.0; }

void make_offers(World& w, const std::string& team, int season)
{
    BusinessState& b = w.teams.at(team).business;
    SponsorState& s = b.sponsor;
    const Json& J = S(w);
    const double q = director_q(w, team), up = up_mult(w, q), dn = down_mult(w, q), ix = idx(w, season);
    Rng r(w.seed ^ Rng::hash("sponsor/" + team + "/" + std::to_string(season)), 97);
    std::vector<const Json*> safe, cost;
    for (const auto& e : J.at("pool")) (e.at("kind").get<std::string>() == "safe" ? safe : cost).push_back(&e);
    std::vector<const Json*> pick;
    pick.push_back(safe[static_cast<std::size_t>(r.below(static_cast<int>(safe.size())))]);
    for (int k = 0; k < 2 && !cost.empty(); ++k) {
        const int i = r.below(static_cast<int>(cost.size()));
        pick.push_back(cost[static_cast<std::size_t>(i)]);
        cost.erase(cost.begin() + i);
    }
    // the safe one sits at a random place among the three
    std::swap(pick[0], pick[static_cast<std::size_t>(r.below(3))]);
    const auto& names = J.at("names");
    const double fog = J.at("director").at("fog")[0].get<double>() - J.at("director").at("fog")[1].get<double>() * q;
    s.offers.clear();
    for (const Json* e : pick) {
        SponsorOffer o;
        o.id = e->at("id").get<std::string>();
        o.kind = e->at("kind").get<std::string>();
        o.label = e->at("label").get<std::string>();
        o.name = names.at("first")[static_cast<std::size_t>(r.below(static_cast<int>(names.at("first").size())))].get<std::string>() + " " +
                 names.at("second")[static_cast<std::size_t>(r.below(static_cast<int>(names.at("second").size())))].get<std::string>();
        for (const auto& u : e->at("up")) {
            if (u.contains("area")) o.upM[u.at("area").get<std::string>()] += u.at("m").get<double>() * ix * up;
            else if (u.contains("stream")) o.upM["stream:" + u.at("stream").get<std::string>()] = u.at("up").get<double>() * up;
            else if (u.contains("fans"))
                for (const auto& t : u.at("fans")) o.upM["fans:" + t.get<std::string>()] = u.at("gain").get<double>() * up;
        }
        const Json& d = e->at("down");
        const std::string k = d.at("kind").get<std::string>();
        if (k == "fans") {
            const auto& types = d.at("type");
            o.fanType = types[static_cast<std::size_t>(r.below(static_cast<int>(types.size())))].get<std::string>();
            o.chance = std::clamp(d.at("chance").get<double>() * dn, 0.0, 0.95);
            o.size = d.at("loss").get<double>() * dn;
        } else if (k == "shaky") {
            o.chance = std::clamp(d.at("chance").get<double>() * dn, 0.0, 0.95);
            o.size = d.at("pays")[0].get<double>() + (d.at("pays")[1].get<double>() - d.at("pays")[0].get<double>()) * q; // the share it pays if it fails
        } else if (k == "nextYear") o.size = d.at("m").get<double>() * ix;
        else if (k == "sat") { o.fanType = d.at("type").get<std::string>(); o.size = d.at("points").get<double>() * dn; }
        else if (k == "atmosphere") o.size = d.at("points").get<double>() * dn;
        else if (k == "playoffBet") { o.size = d.at("win").get<double>() * ix * up; o.chance = d.at("lose").get<double>() * ix; }
        else if (k == "perWin") o.size = d.at("m").get<double>() * ix * up;
        else if (k == "discount") { o.size = d.at("off").get<double>() * ix * up; o.chance = d.at("minSize").get<double>() * ix; }
        // the director's word on odds (fans, a shaky firm): the truth plus his fog
        if (k == "fans" || k == "shaky") o.word = risk_word(w, std::clamp(o.chance + fog * r.gauss(), 0.0, 1.0));
        s.offers.push_back(std::move(o));
    }
}

// The terms of offer `o` and its money, applied
void apply(World& w, const std::string& team, const SponsorOffer& o, const std::string& anyArea)
{
    TeamFile& tf = w.teams.at(team);
    BusinessState& b = tf.business;
    SponsorState& s = b.sponsor;
    const Json& J = S(w);
    const Json& d = pool_entry(w, o.id).at("down");
    const std::string k = d.at("kind").get<std::string>();
    const double q = director_q(w, team), dn = down_mult(w, q);
    Rng r(w.seed ^ Rng::hash("sponsor-take/" + team + "/" + std::to_string(w.year.season)), 101);
    // a shaky firm may not pay in full
    double paid = 1.0;
    if (k == "shaky" && r.chance(o.chance)) {
        paid = o.size;
        seat_count(w, "sponsor:shakyShort");
    }
    auto give = [&](const std::string& a, double m) {
        if (!b.budget.count(a)) return;
        b.budget[a] += m;
        b.ceiling[a] += m; // the sponsor's money is on top of the owner's limits
        b.totalBudgetM += m;
        seat_count(w, "sponsor:moneyM", m);
    };
    for (const auto& [a, m] : o.upM) {
        if (a == "each") for (const auto& x : budget_areas()) give(x, m * paid);
        else if (a == "any") give(anyArea, m * paid);
        else if (a.rfind("stream:", 0) == 0) s.streamUp[a.substr(7)] = m;
        else if (a.rfind("fans:", 0) == 0) {
            const std::string t = a.substr(5);
            double sum = 0;
            b.mix[t] *= 1.0 + m;
            for (const auto& [x, v] : b.mix) sum += v;
            if (sum > 0) for (auto& [x, v] : b.mix) v /= sum;
            b.fanBaseK *= 1.0 + m * 0.3;
        } else give(a, m * paid);
    }
    if (k == "fans" && r.chance(o.chance)) {
        const int back = J.value("backSeasons", 3);
        s.fanCuts.push_back({o.fanType, o.size, back, back});
        seat_count(w, "sponsor:fanHits");
        w.log_tx(team, "sponsor_fans", "", o.name + ": " + o.fanType + " fans stay away");
    } else if (k == "morale") {
        for (const auto& p : w.st.players)
            if (p.teamId == team && p.status == Status::Roster && p.personality[static_cast<std::size_t>(w.pd.trait("media"))] < J.value("lowMedia", 9))
                add_mood_reason(w, p.id, "sponsor_appearances", o.name);
    } else if (k == "coachLoad") s.coachLoad = J.value("coachLoad", 3.0) * dn;
    else if (k == "lock") s.lockFacilities = true;
    else if (k == "nextYear") s.nextYearM -= o.size;
    else if (k == "sat") s.satDown[o.fanType] = o.size;
    else if (k == "atmosphere") s.atmosphereDown = o.size;
    else if (k == "slot") ++s.slots;
    else if (k == "camp") s.campAway = true;
    else if (k == "culture" && pride_owner(w, team)) owner_add_area(w, team, "culture", J.value("prideCulture", -3.0) * dn, "A sponsor he didn't want");
    else if (k == "playoffBet") { s.betWinM = o.size; s.betLoseM = o.chance; }
    else if (k == "perWin") s.perWinM = o.size;
    else if (k == "media") s.media = true;
    else if (k == "discount") { s.discountM = o.size; s.discountMinM = o.chance; }
}

void reset_terms(SponsorState& s)
{
    s.lockFacilities = s.campAway = s.media = false;
    s.slots = 0;
    s.coachLoad = s.discountM = s.discountMinM = s.atmosphereDown = s.perWinM = s.betWinM = s.betLoseM = 0;
    s.streamUp.clear();
    s.satDown.clear();
}

std::string take(World& w, const std::string& team, int index, const std::string& area, const std::string& by)
{
    BusinessState& b = w.teams.at(team).business;
    SponsorState& s = b.sponsor;
    if (s.season != w.year.season || s.offers.empty()) return "no offers this season";
    if (s.taken != -2) return "this season's choice is made";
    if (index < -1 || index >= static_cast<int>(s.offers.size())) return "no such offer";
    if (!area.empty() && !b.budget.count(area)) return "no such area";
    s.taken = index;
    s.by = by;
    seat_count(w, "sponsor:choices");
    if (index < 0) {
        seat_count(w, "sponsor:none");
        s.past.push_back(std::to_string(w.year.season) + ": none taken (" + by + ")");
        w.log_tx(team, "sponsor", "", "all three sponsor offers turned down");
        return "";
    }
    const SponsorOffer& o = s.offers[static_cast<std::size_t>(index)];
    s.area = o.upM.count("any") ? (area.empty() ? ai_area(w, team) : area) : "";
    seat_count(w, o.kind == "safe" ? "sponsor:safe" : "sponsor:cost");
    seat_count(w, "sponsor:took:" + o.id);
    apply(w, team, o, s.area);
    s.past.push_back(std::to_string(w.year.season) + ": " + o.name + " (" + o.id + "), " + by);
    w.log_tx(team, "sponsor", "", o.name + ": " + o.label + (s.area.empty() ? "" : " (into " + s.area + ")"));
    return "";
}

bool you_run(const World& w, const std::string& team) { return !w.userTeam.empty() && team == w.userTeam; }

} // namespace

void sponsor_new_league_year(World& w)
{
    for (const auto& t : w.L.teams) {
        SponsorState& s = w.teams.at(t.id).business.sponsor;
        reset_terms(s);
        s.season = w.year.season;
        s.offerDay = w.today;
        s.taken = -2;
        s.by.clear();
        s.area.clear();
        make_offers(w, t.id, w.year.season);
        if (!you_run(w, t.id) || s.delegated) take(w, t.id, ai_pick(w, t.id), "", you_run(w, t.id) ? "director" : "ai");
    }
}

int sponsor_due_day(const World& w, const std::string& team)
{
    const SponsorState& s = w.teams.at(team).business.sponsor;
    if (s.season != w.year.season || s.taken != -2 || s.offers.empty()) return -1;
    return s.offerDay + S(w).value("answerDays", 7);
}

std::string sponsor_take(World& w, const std::string& team, int index, const std::string& area)
{
    if (!w.teams.count(team)) return "no such team";
    return take(w, team, index, area, "you");
}

void sponsor_daily(World& w)
{
    if (w.userTeam.empty() || !w.teams.count(w.userTeam)) return;
    SponsorState& s = w.teams.at(w.userTeam).business.sponsor;
    if (s.season == w.year.season && s.taken == -2 && w.today >= s.offerDay + S(w).value("answerDays", 7)) {
        if (staff_hold(w, w.userTeam, "sponsor")) take(w, w.userTeam, -1, "", "you"); // the staff pop-up (Rob 2026-12-12): left alone, none taken
        else take(w, w.userTeam, ai_pick(w, w.userTeam), "", "director");
    }
}

void sponsor_week(World& w, const std::string& team)
{
    SponsorState& s = w.teams.at(team).business.sponsor;
    if (!s.media || s.season != w.year.season) return;
    const Json& J = S(w);
    int g = 0;
    double won = 0;
    for (const auto& r : w.season.results) {
        if (r.home != team && r.away != team) continue;
        ++g;
        const int m = r.home == team ? r.homeScore : r.awayScore, o = r.home == team ? r.awayScore : r.homeScore;
        won += m > o ? 1.0 : m == o ? 0.5 : 0.0;
    }
    if (g < J.value("mediaFromWeek", 4) || won / g >= J.value("struggling", 0.4)) return;
    Rng r(w.seed ^ Rng::hash("sponsor-media/" + team + "/" + std::to_string(w.today)), 103);
    if (!r.chance(J.value("mediaChance", 0.25))) return;
    MoodReason m;
    m.day = w.today;
    m.fadeDays = 42;
    m.kind = "sponsor";
    m.cause = "Sponsor duties while losing";
    m.size = -J.value("mediaDip", 4.0) * down_mult(w, director_q(w, team));
    w.teams.at(team).mediaReasons.push_back(m);
    seat_count(w, "sponsor:mediaDips");
}

void sponsor_season_end(World& w)
{
    for (const auto& t : w.L.teams) {
        SponsorState& s = w.teams.at(t.id).business.sponsor;
        if (s.betWinM > 0 || s.betLoseM > 0) {
            bool in = false;
            for (const auto& rd : w.season.bracket.rounds)
                for (const auto& g : rd.games) in = in || g.home == t.id || g.away == t.id;
            s.nextYearM += in ? s.betWinM : -s.betLoseM;
            seat_count(w, in ? "sponsor:betWon" : "sponsor:betLost");
        }
        if (s.perWinM > 0) {
            int wins = 0;
            for (const auto& r : w.season.results)
                if ((r.home == t.id && r.homeScore > r.awayScore) || (r.away == t.id && r.awayScore > r.homeScore)) ++wins;
            s.nextYearM += s.perWinM * wins;
        }
        // fan revenue comes back a step; the soak reads what the cuts cost this season (2027 $)
        double cut = 0;
        for (const auto& c : s.fanCuts) cut += cut_now(c);
        if (cut > 0 && cut < 1 && !w.teams.at(t.id).business.history.empty()) {
            const BusinessBooks& k = w.teams.at(t.id).business.history.back();
            seat_count(w, "sponsor:fanCostM", (k.ticketsM + k.suitesM + k.concessionsM + k.merchM) * cut / (1.0 - cut) / idx(w, w.year.season));
        }
        for (auto& c : s.fanCuts) --c.left;
        s.fanCuts.erase(std::remove_if(s.fanCuts.begin(), s.fanCuts.end(), [](const SponsorState::FanCut& c) { return c.left <= 0; }), s.fanCuts.end());
        s.betWinM = s.betLoseM = s.perWinM = 0;
    }
}

double sponsor_stream_mult(const World& w, const std::string& team, const std::string& stream)
{
    const SponsorState& s = w.teams.at(team).business.sponsor;
    double m = 1.0;
    if (s.season == w.year.season)
        if (auto it = s.streamUp.find(stream); it != s.streamUp.end()) m *= 1.0 + it->second;
    double cut = 0;
    for (const auto& c : s.fanCuts) cut += cut_now(c);
    return m * std::max(0.0, 1.0 - cut);
}

double sponsor_sat_down(const World& w, const std::string& team, const std::string& fanType)
{
    const SponsorState& s = w.teams.at(team).business.sponsor;
    if (s.season != w.year.season) return 0;
    auto it = s.satDown.find(fanType);
    return it == s.satDown.end() ? 0.0 : it->second;
}

double sponsor_atmosphere_down(const World& w, const std::string& team)
{
    const SponsorState& s = w.teams.at(team).business.sponsor;
    return s.season == w.year.season ? s.atmosphereDown : 0.0;
}

double sponsor_programme_mult(const World& w, const std::string& team)
{
    if (!w.teams.count(team)) return 1.0;
    const SponsorState& s = w.teams.at(team).business.sponsor;
    return s.season == w.year.season ? std::max(0.0, 1.0 - S(w).value("slotCost", 0.12) * s.slots) : 1.0;
}

bool sponsor_camp_away(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end()) return false;
    const SponsorState& s = it->second.business.sponsor;
    if (!s.campAway || s.season != w.year.season || w.year.weekGames.empty()) return false;
    return w.today >= w.year.day_of("camp") && w.today < w.year.weekGames.front();
}

double sponsor_coach_load(const World& w, const Staff& s)
{
    if (s.teamId.empty() || !w.teams.count(s.teamId)) return 0;
    if (s.role != "Head coach" && s.role != "Offensive coordinator" && s.role != "Defensive coordinator") return 0;
    const SponsorState& sp = w.teams.at(s.teamId).business.sponsor;
    return sp.season == w.year.season ? sp.coachLoad : 0.0;
}

bool sponsor_facilities_locked(const World& w, const std::string& team)
{
    const SponsorState& s = w.teams.at(team).business.sponsor;
    return s.lockFacilities && s.season == w.year.season;
}

double sponsor_discount(World& w, const std::string& team, double costM, bool use)
{
    SponsorState& s = w.teams.at(team).business.sponsor;
    if (s.season != w.year.season || s.discountM <= 0 || costM + 1e-9 < s.discountMinM) return costM;
    const double out = std::max(0.0, costM - s.discountM);
    if (use) {
        seat_count(w, "sponsor:discountUsed");
        w.log_tx(team, "sponsor_discount", "", money(s.discountM) + " off a " + money(costM) + " project");
        s.discountM = 0;
    }
    return out;
}

double sponsor_take_next_year(World& w, const std::string& team)
{
    SponsorState& s = w.teams.at(team).business.sponsor;
    const double m = s.nextYearM;
    s.nextYearM = 0;
    return m;
}

Json sponsor_view(const World& w, const std::string& team)
{
    const SponsorState& s = w.teams.at(team).business.sponsor;
    Json v = {{"season", s.season}, {"open", s.taken == -2}, {"by", s.by}, {"offers", Json::array()}, {"past", s.past}};
    for (std::size_t i = 0; i < s.offers.size(); ++i) {
        const SponsorOffer& o = s.offers[i];
        std::string pays;
        for (const auto& [a, m] : o.upM) {
            if (a.rfind("stream:", 0) == 0 || a.rfind("fans:", 0) == 0) continue;
            pays += (pays.empty() ? "" : ", ") + money(m) + " " + (a == "each" ? "to each area" : a == "any" ? "to an area of your choice" : a);
        }
        v["offers"].push_back({{"name", o.name}, {"what", o.label}, {"kind", o.kind}, {"pays", pays}, {"risk", o.word}, {"taken", s.taken == static_cast<int>(i)}});
    }
    if (s.taken >= 0) v["area"] = s.area;
    v["terms"] = {{"facilitiesLocked", s.lockFacilities}, {"campAway", s.campAway}, {"programmeSlots", s.slots}, {"nextYear", std::round(s.nextYearM * 10) / 10},
                  {"discount", std::round(s.discountM * 10) / 10}, {"discountFrom", std::round(s.discountMinM * 10) / 10}};
    double cut = 0;
    for (const auto& c : s.fanCuts) cut += cut_now(c);
    v["fanRevenueCutPct"] = std::round(cut * 1000) / 10;
    return v;
}

} // namespace fmgmt
