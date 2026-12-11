// #23 league identity (group 10 M6): slots wear identities; build your own team, rebrands, throwbacks, AI rebrands,
// the name check. See brand.h and rulebook section 51.
#include "footballmgmt/brand.h"

#include <algorithm>
#include <cctype>
#include <functional>
#include <cmath>
#include <map>
#include <regex>
#include <set>

#include "footballmgmt/business.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/leaguegen.h"
#include "footballmgmt/seat.h"

namespace fmgmt {

namespace {

const char* kFanTypes[] = {"hardcore", "core", "family", "casual", "international"};

const Json& R(const World& w) { return w.businessData.at("rebrand"); }

bool is_hex(const std::string& s)
{
    static const std::regex hex("^#[0-9A-Fa-f]{6}$");
    return std::regex_match(s, hex);
}

double colour_distance(const std::string& a, const std::string& b)
{
    if (!is_hex(a) || !is_hex(b)) return 0;
    double d = 0;
    for (int i = 1; i < 7; i += 2) {
        const double x = std::stoi(a.substr(static_cast<std::size_t>(i), 2), nullptr, 16), y = std::stoi(b.substr(static_cast<std::size_t>(i), 2), nullptr, 16);
        d += (x - y) * (x - y);
    }
    return std::sqrt(d);
}

// Colours: #RRGGBB, primary and secondary far enough apart, and the pair far enough from every division mate's
// (01 1b: colours distinct within each division). Shipped data: the closest pair in a division is 139, the lowest
// primary-secondary contrast 128.
std::string colour_problem(const League& league, const std::string& slot, const std::string& primary, const std::string& secondary)
{
    if (!is_hex(primary) || !is_hex(secondary)) return "colours must be #RRGGBB";
    if (colour_distance(primary, secondary) < 100) return "the primary and secondary colours are too close to tell apart";
    const Team& me = league.team(slot);
    for (const auto& t : league.teams)
        if (t.id != slot && t.divisionId == me.divisionId && colour_distance(primary, t.primary) + colour_distance(secondary, t.secondary) < 100)
            return "the colours are too close to " + t.fullName + "'s, in the same division";
    return "";
}

bool logo_known(const Json& logos, const std::string& id)
{
    for (const auto& l : logos.at("logos"))
        if (l.value("id", "") == id) return true;
    return false;
}

std::string norm(std::string s)
{
    std::string out;
    for (char c : s)
        if (std::isalnum(static_cast<unsigned char>(c))) out += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (out.size() > 3 && out.back() == 's') out.pop_back();
    return out;
}

Team* team_mut(World& w, const std::string& id)
{
    for (auto& t : w.st.league.teams)
        if (t.id == id) return &t;
    return nullptr;
}

void wear(World& w, const std::string& id, const IdentityEra& e)
{
    Team* t = team_mut(w, id);
    if (!t) return;
    t->name = e.name;
    t->fullName = e.fullName;
    t->city = e.city;
    t->primary = e.primary;
    t->secondary = e.secondary;
    t->logo = e.logo;
    t->logoConcept = e.logoConcept;
    t->stadium.name = e.stadiumName;
}

IdentityEra era_of(const Team& t, int from, const std::string& how)
{
    IdentityEra e;
    e.from = from;
    e.name = t.name;
    e.fullName = t.fullName;
    e.city = t.city;
    e.primary = t.primary;
    e.secondary = t.secondary;
    e.logo = t.logo;
    e.logoConcept = t.logoConcept;
    e.stadiumName = t.stadium.name;
    e.how = how;
    return e;
}

int titles_in(const World& w, const std::string& team, const IdentityEra& e)
{
    int n = 0;
    for (const auto& s : w.history)
        if (s.complete && s.bracket.champion == team && s.season >= e.from && (e.to == 0 || s.season <= e.to)) ++n;
    return n;
}

// The satisfaction points each fan type gets at the unveiling (#23 section 3)
std::map<std::string, double> fan_effect(const World& w, const std::string& team, bool throwback)
{
    const Json& J = R(w);
    std::map<std::string, double> out;
    if (throwback) {
        for (const auto& [k, v] : J.at("throwback").items()) out[k] = v.get<double>();
        return out;
    }
    const TeamBrand& b = w.brand.teams.at(team);
    const IdentityEra& now = b.eras.back();
    const int years = std::max(0, w.year.season - now.from);
    const double extra = J.value("perYearInUse", 0.2) * std::min(years, J.value("yearsCap", 40)) +
                         J.value("perTitle", 1.5) * std::min(titles_in(w, team, now), J.value("titlesCap", 6));
    // again within 5 seasons: the last change (not the original identity) was recent
    bool again = false;
    for (std::size_t i = 1; i < b.eras.size(); ++i)
        again = again || (b.eras[i].how != "built" && w.year.season - b.eras[i].from < J.value("againWithin", 5));
    const double soften = std::clamp(1.0 - J.value("marketingSoften", 2.0) * business_role_term(w, team, "Marketing and sales director"), 0.6, 1.2);
    const double mult = (again ? J.value("againMult", 1.5) : 1.0) * soften;
    out["hardcore"] = -(J.at("dip").value("hardcore", 10.0) + extra) * mult;
    out["core"] = -(J.at("dip").value("core", 6.0) + 0.5 * extra) * mult;
    for (const auto& [k, v] : J.at("rise").items()) out[k] = v.get<double>();
    return out;
}

std::string word_for(double v)
{
    if (v <= -12) return "strong dislike";
    if (v <= -6) return "dislike";
    if (v < -1) return "mild dislike";
    if (v <= 1) return "indifferent";
    if (v < 4) return "mild approval";
    return "approval";
}

std::string validate_next(const World& w, const std::string& team, const IdentityEra& e)
{
    if (e.name.empty()) return "a name is needed";
    if (const std::string c = colour_problem(w.L, team, e.primary, e.secondary); !c.empty()) return c;
    if (!logo_known(w.dir.cached("league/logos.json"), e.logo)) return "unknown logo '" + e.logo + "'";
    return "";
}

std::string begin(World& w, const std::string& team, IdentityEra next, bool throwback)
{
    if (!w.brand.ready || !w.brand.teams.count(team)) return "unknown team " + team;
    if (!rebrand_window(w)) return "a rebrand starts between the season's end and the draft";
    TeamBrand& b = w.brand.teams.at(team);
    if (b.pending) return "a new identity is already waiting for draft day";
    const IdentityEra& now = b.eras.back();
    next.city = now.city;               // not the city (only a relocation moves it: brand_relocate, #104)
    next.stadiumName = now.stadiumName; // not the stadium's name (Rob 2026-11-27: only at creation or a relocation)
    next.fullName = next.city + " " + next.name;
    next.from = next.to = 0;
    if (const std::string why = validate_next(w, team, next); !why.empty()) return why;
    b.pending = true;
    b.next = next;
    b.nextThrowback = throwback;
    b.startedDay = w.today;
    return "";
}

// An AI club's next identity: a pool name for its city that it hasn't worn and no club wears now
bool pool_pick(World& w, const std::string& team, Rng& r, IdentityEra* out)
{
    const Json& pool = w.dir.cached("league/identity-pool.json").at("pool");
    if (!pool.contains(team)) return false;
    std::set<std::string> taken;
    for (const auto& t : w.L.teams) taken.insert(norm(t.name));
    for (const auto& e : w.brand.teams.at(team).eras) taken.insert(norm(e.name));
    std::vector<const Json*> options;
    for (const auto& o : pool.at(team))
        if (!taken.count(norm(o.value("name", "")))) options.push_back(&o);
    if (options.empty()) return false;
    const Json& o = *options[static_cast<std::size_t>(r.below(static_cast<int>(options.size())))];
    out->name = o.value("name", "");
    out->primary = o.value("primary", "");
    out->secondary = o.value("secondary", "");
    out->logo = o.value("logo", "");
    out->logoConcept = o.value("concept", "");
    out->how = "ai";
    return true;
}

double league_mean(const World& w, const std::string& but, const std::function<double(const BusinessState&)>& f)
{
    double s = 0;
    int n = 0;
    for (const auto& t : w.L.teams)
        if (t.id != but) {
            s += f(w.teams.at(t.id).business);
            ++n;
        }
    return n ? s / n : 0.0;
}

} // namespace

// ---- setup --------------------------------------------------------------------------------------------------------
std::string check_build(const DataDir& dir, const League& league, const Json& build)
{
    const std::string slot = build.value("slot", "");
    bool known = false;
    for (const auto& t : league.teams) known = known || t.id == slot;
    if (!known) return "unknown slot '" + slot + "'";
    if (build.value("name", "").empty()) return "a name is needed";
    if (const std::string c = colour_problem(league, slot, build.value("primary", ""), build.value("secondary", "")); !c.empty()) return c;
    const std::string logo = build.value("logo", "");
    if (!logo.empty() && !logo_known(dir.load("league/logos.json"), logo)) return "unknown logo '" + logo + "'";
    const std::string h = build.value("history", "continue");
    if (h != "continue" && h != "relaunch") return "history must be continue or relaunch";
    return "";
}

void apply_build(const DataDir& dir, LeagueState& st, const Json& build)
{
    if (build.is_null() || build.empty()) return;
    if (const std::string why = check_build(dir, st.league, build); !why.empty()) throw DataError("Build your own team: " + why);
    for (auto& t : st.league.teams) {
        if (t.id != build.value("slot", "")) continue;
        st.builtFrom = t;
        st.build = build;
        // the city is a label on the slot's place (its climate, market, tax and location stay the slot's)
        t.city = build.value("city", "").empty() ? t.city : build.value("city", "");
        t.name = build.value("name", "");
        t.fullName = t.city + " " + t.name;
        t.primary = build.value("primary", "");
        t.secondary = build.value("secondary", "");
        if (!build.value("logo", "").empty()) t.logo = build.value("logo", "");
        t.logoConcept = build.value("concept", "");
        if (!build.value("stadiumName", "").empty()) t.stadium.name = build.value("stadiumName", "");
    }
}

// ---- a save -------------------------------------------------------------------------------------------------------
void brand_init(World& w)
{
    w.brand = BrandState{};
    const std::string built = w.st.build.is_object() ? w.st.build.value("slot", "") : "";
    for (const auto& t : w.L.teams) {
        TeamBrand& b = w.brand.teams[t.id];
        if (t.id == built) {
            IdentityEra old = era_of(w.st.builtFrom, w.st.builtFrom.founded, "original");
            old.to = w.year.season - 1;
            b.eras.push_back(old);
            b.eras.push_back(era_of(t, w.year.season, "built"));
            b.history = w.st.build.value("history", "continue");
            if (b.history == "relaunch") b.relaunched = w.year.season;
        } else {
            b.eras.push_back(era_of(t, t.founded, "original"));
        }
    }
    w.brand.ready = true;
}

bool rebrand_window(const World& w) { return w.today >= w.year.day_of("season_end") || w.today < w.year.day_of("draft"); }

double rebrand_cost_m(const World& w, const std::string& team, bool throwback)
{
    (void)team;
    const Json& J = R(w);
    return J.value("costM", 8.0) * (throwback ? J.value("throwbackShare", 0.5) : 1.0) * price_index(w, w.year.season);
}

std::string start_rebrand(World& w, const std::string& team, IdentityEra next)
{
    next.how = next.how == "ai" ? "ai" : "rebrand";
    return begin(w, team, next, false);
}

std::string start_throwback(World& w, const std::string& team, int eraIndex)
{
    if (!w.brand.teams.count(team)) return "unknown team " + team;
    const auto& eras = w.brand.teams.at(team).eras;
    if (eraIndex < 0 || eraIndex + 1 >= static_cast<int>(eras.size())) return "pick one of the team's former identities";
    IdentityEra e = eras[static_cast<std::size_t>(eraIndex)];
    e.how = "throwback";
    return begin(w, team, e, true);
}

std::string cancel_rebrand(World& w, const std::string& team)
{
    if (!w.brand.teams.count(team) || !w.brand.teams.at(team).pending) return "no new identity is waiting";
    w.brand.teams.at(team).pending = false;
    return "";
}

std::vector<std::pair<std::string, std::string>> rebrand_forecast(const World& w, const std::string& team, bool throwback)
{
    std::vector<std::pair<std::string, std::string>> out;
    const auto fx = fan_effect(w, team, throwback);
    for (const char* k : kFanTypes) out.emplace_back(k, word_for(fx.count(k) ? fx.at(k) : 0.0));
    return out;
}

void brand_draft_day(World& w)
{
    if (!w.brand.ready) return;
    const Json& J = R(w);
    for (const auto& t : w.L.teams) {
        TeamBrand& b = w.brand.teams.at(t.id);
        if (!b.pending) continue;
        b.pending = false;
        const bool throwback = b.nextThrowback;
        const std::string oldName = t.fullName;
        // the soak's watch: the day before
        BusinessState& bs = w.teams.at(t.id).business;
        BrandWatch watch;
        watch.team = t.id;
        watch.season = w.year.season;
        watch.hardcoreGap0 = bs.sat["hardcore"] - league_mean(w, t.id, [](const BusinessState& x) { return x.sat.count("hardcore") ? x.sat.at("hardcore") : 0.0; });
        if (!bs.history.empty()) {
            const double mean = league_mean(w, t.id, [](const BusinessState& x) { return x.history.empty() ? 0.0 : x.history.back().merchM; });
            watch.merchRatio0 = mean > 0 ? bs.history.back().merchM / mean : 0.0;
        }
        // fans react, merchandise gets the new-jersey bump (a throwback: hardcore fans like it, a smaller bump)
        BrandEffect fx;
        fx.day = w.today;
        fx.season = w.year.season;
        fx.sat = fan_effect(w, t.id, throwback);
        for (const auto& m : J.at(throwback ? "throwbackMerch" : "merch")) fx.merch.push_back(m.get<double>());
        for (const auto& [k, v] : fx.sat) bs.sat[k] = std::clamp(bs.sat[k] + v, 0.0, 100.0);
        b.effects.push_back(fx);
        const double cost = rebrand_cost_m(w, t.id, throwback);
        b.paidM[w.year.season] += cost; // the owner pays, outside the budget areas (#49)
        // the new era; an identity never worn in a season (changed before its first) is replaced
        IdentityEra next = b.next;
        if (b.eras.back().from >= w.year.season) b.eras.pop_back();
        else b.eras.back().to = w.year.season - 1;
        next.from = w.year.season;
        next.to = 0;
        b.eras.push_back(next);
        wear(w, t.id, next);
        if (next.how == "ai") seat_count(w, "brand:aiUnveiled");
        else seat_count(w, "brand:unveiled");
        w.brand.watch.push_back(watch);
        char buf[256];
        std::snprintf(buf, sizeof buf, "New identity unveiled: the %s are now the %s (%s, $%.1fM paid by the owner)", oldName.c_str(), next.fullName.c_str(),
                      throwback ? "a throwback" : "a rebrand", cost);
        NewsItem n;
        n.day = w.today;
        n.team = t.id;
        n.kind = "brand";
        n.headline = buf;
        n.tier = "headline";
        w.news.push_back(n);
        league_event(w, "identity_unveiled", buf, {{"team", t.id}, {"from", oldName}, {"to", next.fullName}, {"throwback", throwback}, {"costM", cost}});
    }
}

void brand_relocate(World& w, const std::string& team, const std::string& city, const std::string& stadiumName, int season, bool rebrand)
{
    Team* t = team_mut(w, team);
    if (!t) return;
    if (!w.brand.ready || !w.brand.teams.count(team)) {
        t->city = city;
        t->fullName = city + " " + t->name;
        t->stadium.name = stadiumName;
        return;
    }
    TeamBrand& b = w.brand.teams.at(team);
    IdentityEra next = b.eras.back();
    next.city = city;
    next.fullName = city + " " + next.name;
    next.stadiumName = stadiumName; // the stadium name changes here (Rob 2026-11-27: at creation or a relocation)
    next.how = "relocation";
    if (b.eras.back().from >= season) b.eras.pop_back(); // worn no season yet: replaced
    else b.eras.back().to = season - 1;
    next.from = season;
    next.to = 0;
    b.eras.push_back(next);
    wear(w, team, next);
    if (b.pending) { // a new identity waiting for draft day moves with the club
        b.next.city = city;
        b.next.fullName = city + " " + b.next.name;
        b.next.stadiumName = stadiumName;
    } else if (rebrand && team != w.userTeam) {
        Rng r = w.rng("brand:relocate/" + team);
        IdentityEra pick;
        if (pool_pick(w, team, r, &pick)) {
            pick.city = city;
            pick.fullName = city + " " + pick.name;
            pick.stadiumName = stadiumName;
            b.pending = true;
            b.next = pick;
            b.nextThrowback = false;
            b.startedDay = w.today;
        }
    }
}

void brand_season_end(World& w)
{
    if (!w.brand.ready) return;
    const Json& J = R(w);
    const int season = w.year.season;
    // the soak's watch: each unveiling's next seasons, at their end (before the books close)
    for (auto& v : w.brand.watch) {
        if (season < v.season || season > v.season + 3) continue;
        const BusinessState& bs = w.teams.at(v.team).business;
        v.hardcoreGap[season] = (bs.sat.count("hardcore") ? bs.sat.at("hardcore") : 0.0) -
                                league_mean(w, v.team, [](const BusinessState& x) { return x.sat.count("hardcore") ? x.sat.at("hardcore") : 0.0; });
        const double mean = league_mean(w, v.team, [](const BusinessState& x) { return x.books.merchM; });
        v.merchRatio[season] = mean > 0 ? bs.books.merchM / mean : 0.0;
    }
    // the soak's forced rebrand (#20 register #23: a 20-season run with a rebrand in year 3), unveiled next draft
    if (w.brand.soakSeason == season + 1 && w.brand.teams.count(w.brand.soakTeam) && !w.brand.teams.at(w.brand.soakTeam).pending) {
        Rng r = w.rng("brand:soak");
        IdentityEra next;
        if (pool_pick(w, w.brand.soakTeam, r, &next)) {
            next.how = "rebrand";
            begin(w, w.brand.soakTeam, next, false);
        }
    }
    // AI rebrands: about one every 10-15 seasons league-wide, from the pool, by a club that hasn't changed in a while
    Rng r = w.rng("brand:ai");
    if (r.unit() >= J.value("aiPerSeason", 0.08)) return;
    std::vector<std::string> eligible;
    for (const auto& t : w.L.teams) {
        if (t.id == w.userTeam || t.id == w.brand.soakTeam) continue;
        const TeamBrand& b = w.brand.teams.at(t.id);
        if (b.pending || season + 1 - b.eras.back().from < J.value("aiMinSeasons", 15)) continue;
        eligible.push_back(t.id);
    }
    if (eligible.empty()) return;
    const std::string team = eligible[static_cast<std::size_t>(r.below(static_cast<int>(eligible.size())))];
    IdentityEra next;
    if (pool_pick(w, team, r, &next) && begin(w, team, next, false).empty()) seat_count(w, "brand:ai");
}

void brand_new_league_year(World& w)
{
    if (!w.brand.ready) return;
    // effects that have faded out are dropped (fans after recoverDays; merchandise after its seasons)
    const int recover = R(w).value("recoverDays", 900);
    for (auto& [id, b] : w.brand.teams)
        b.effects.erase(std::remove_if(b.effects.begin(), b.effects.end(),
                                       [&](const BrandEffect& e) {
                                           return w.today - e.day > recover && w.year.season - e.season >= static_cast<int>(e.merch.size());
                                       }),
                        b.effects.end());
}

double brand_fan_term(const World& w, const std::string& team, const std::string& type)
{
    const auto it = w.brand.teams.find(team);
    if (it == w.brand.teams.end()) return 0;
    const double recover = R(w).value("recoverDays", 900);
    double t = 0;
    for (const auto& e : it->second.effects)
        if (e.sat.count(type)) t += e.sat.at(type) * std::max(0.0, 1.0 - (w.today - e.day) / recover);
    return t;
}

double brand_merch_mult(const World& w, const std::string& team)
{
    const auto it = w.brand.teams.find(team);
    if (it == w.brand.teams.end()) return 1;
    double m = 1;
    for (const auto& e : it->second.effects) {
        const int i = w.year.season - e.season;
        if (i >= 0 && i < static_cast<int>(e.merch.size())) m += e.merch[static_cast<std::size_t>(i)];
    }
    return m;
}

const IdentityEra* identity_in(const World& w, const std::string& team, int season)
{
    const auto it = w.brand.teams.find(team);
    if (it == w.brand.teams.end()) return nullptr;
    for (const auto& e : it->second.eras)
        if (e.from <= season && (e.to == 0 || season <= e.to)) return &e;
    return nullptr;
}

Json brand_view(const World& w, const std::string& team)
{
    Json j = Json::object();
    const auto it = w.brand.teams.find(team);
    if (it == w.brand.teams.end()) return j;
    const TeamBrand& b = it->second;
    auto era_json = [](const IdentityEra& e) {
        return Json{{"from", e.from}, {"to", e.to}, {"name", e.name}, {"fullName", e.fullName}, {"city", e.city}, {"primary", e.primary},
                    {"secondary", e.secondary}, {"logo", e.logo}, {"concept", e.logoConcept}, {"stadiumName", e.stadiumName}, {"how", e.how}};
    };
    Json eras = Json::array();
    for (const auto& e : b.eras) eras.push_back(era_json(e));
    j["identities"] = eras;
    j["history"] = b.history;
    j["relaunched"] = b.relaunched;
    j["window"] = rebrand_window(w);
    j["pending"] = b.pending ? era_json(b.next) : Json();
    j["costM"] = rebrand_cost_m(w, team, false);
    j["throwbackCostM"] = rebrand_cost_m(w, team, true);
    Json fc = Json::object(), tb = Json::object();
    for (const auto& [k, v] : rebrand_forecast(w, team, false)) fc[k] = v;
    for (const auto& [k, v] : rebrand_forecast(w, team, true)) tb[k] = v;
    j["forecast"] = fc;
    j["throwbackForecast"] = tb;
    j["merchBump"] = brand_merch_mult(w, team) - 1.0;
    Json paid = Json::object();
    for (const auto& [s, m] : b.paidM) paid[std::to_string(s)] = m;
    j["paidM"] = paid;
    return j;
}

std::vector<std::string> name_check(const DataDir& dir)
{
    std::vector<std::string> out;
    std::map<std::string, std::string> blocked; // normalised nickname -> league
    for (const auto& [league, names] : dir.load("league/name-blocklist.json").at("leagues").items())
        for (const auto& n : names) blocked[norm(n.get<std::string>())] = league;
    std::map<std::string, std::string> seen; // normalised name -> where
    const Json logos = dir.load("league/logos.json");
    auto check = [&](const std::string& name, const std::string& where) {
        const std::string k = norm(name);
        if (k.empty()) out.push_back(where + ": empty name");
        else if (blocked.count(k)) out.push_back(where + ": \"" + name + "\" is a " + blocked.at(k) + " team's nickname");
        if (seen.count(k)) out.push_back(where + ": \"" + name + "\" is also " + seen.at(k));
        else seen[k] = where;
    };
    const Json teams = dir.load("league/teams.json");
    std::set<std::string> slots;
    for (const auto& s : teams.at("slots")) slots.insert(s.value("id", ""));
    for (const auto& i : teams.at("identities")) {
        check(i.value("name", ""), "FLA " + i.value("fullName", ""));
        if (!logo_known(logos, i.value("logo", ""))) out.push_back("FLA " + i.value("fullName", "") + ": unknown logo");
    }
    for (const auto& c : dir.load("league/spring.json").at("candidates")) check(c.value("name", ""), "spring " + c.value("city", "") + " " + c.value("name", ""));
    for (const auto& [slot, list] : dir.load("league/identity-pool.json").at("pool").items()) {
        if (!slots.count(slot)) out.push_back("pool: unknown slot " + slot);
        for (const auto& o : list) {
            check(o.value("name", ""), "pool " + slot + " " + o.value("name", ""));
            if (!is_hex(o.value("primary", "")) || !is_hex(o.value("secondary", ""))) out.push_back("pool " + slot + " " + o.value("name", "") + ": colours must be #RRGGBB");
            else if (colour_distance(o.value("primary", ""), o.value("secondary", "")) < 100) out.push_back("pool " + slot + " " + o.value("name", "") + ": colours too close");
            if (!logo_known(logos, o.value("logo", ""))) out.push_back("pool " + slot + " " + o.value("name", "") + ": unknown logo");
        }
    }
    return out;
}

} // namespace fmgmt
