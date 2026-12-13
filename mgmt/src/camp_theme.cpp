// #127 Camp theme: the ten themes, the head coach's suggestion and the AI pick, the naming at camp opening, the hooks
// the other systems read (the bridge's game-day deltas, penalties, injuries, scheme learning, the #28 read, chemistry),
// the position battles and the views. See camp_theme.h; numbers in data/practice/practice.json "campTheme".
#include "footballmgmt/camp_theme.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/player.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/tendencies.h"

namespace fmgmt {

namespace {

const Json& D(const World& w) { return w.practiceData.at("campTheme"); }
bool has_data(const World& w) { return w.practiceData.contains("campTheme"); }

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL"; }
bool defence_group(const std::string& g) { return g == "DL" || g == "Edge" || g == "LB" || g == "CB" || g == "S" || g == "DB"; }

const TeamFile* team_file(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    return it == w.teams.end() ? nullptr : &it->second;
}

// The theme a team named this season (nullptr = none).
const CampThemeDef* named(const World& w, const std::string& team)
{
    const TeamFile* tf = team_file(w, team);
    if (!tf || tf->campTheme.empty() || tf->campThemeSeason != w.year.season) return nullptr;
    return camp_theme_def(w, tf->campTheme);
}

const std::vector<int>* side_table(const CampThemeDef& d, const Player& p)
{
    if (offence_group(p.group)) return &d.offence;
    if (defence_group(p.group)) return &d.defence;
    return &d.other;
}

std::string team_name(const World& w, const std::string& team)
{
    for (const auto& t : w.L.teams)
        if (t.id == team) return t.fullName;
    return team;
}

// Before his peak: his age under his role's weighted peak start (progression's development label reads the same).
bool before_peak(const World& w, const Player& p)
{
    const RoleDef& role = w.pd.role(p.bestRole.empty() ? p.position : p.bestRole);
    double peak = 0, wt = 0;
    for (const auto& [i, x] : role.weights) {
        const int c = w.pd.ratings[static_cast<std::size_t>(i)].column;
        if (c == ColOutside) continue;
        peak += x * p.colAges[static_cast<std::size_t>(c)].peak;
        wt += x;
    }
    return wt > 0 && p.age < peak / wt;
}

std::vector<Player*> squad(World& w, const std::string& team)
{
    std::vector<Player*> v = w.on_team(team, Status::Roster);
    for (Player* p : w.on_team(team, Status::PracticeSquad)) v.push_back(p);
    return v;
}

const DepthPackage* package_of(const World& w, const std::string& team, const std::string& package)
{
    for (const auto& pk : team_packages(w, team))
        if (pk.id == package) return &pk;
    return nullptr;
}

std::string slot_label(const PositionBattle& b) { return b.slot; }

std::string names(const World& w, const std::vector<std::string>& ids, const std::string& skip = "")
{
    std::string s;
    for (const auto& id : ids) {
        if (id == skip) continue;
        const Player* p = w.player(id);
        if (!s.empty()) s += " and ";
        s += p ? p->name() : id;
    }
    return s;
}

// The position coach's weekly read of a battle (fogged): the staff's grade at the spot + the week's noise.
void battle_read(World& w, const std::string& team, PositionBattle& b)
{
    const Json& B = D(w).at("battles");
    const DepthPackage* pk = package_of(w, team, b.package);
    const std::string side = pk ? pk->side : "offence";
    double sd = B.value("readSd", 3.0);
    if (camp_theme_running(w, team, "one_on_ones")) sd *= camp_theme_def(w, "one_on_ones")->raw.value("battleReadSharpen", 0.5);
    Rng r = w.rng("battle-read/" + team + "/" + b.package + "/" + b.slot);
    std::vector<std::pair<double, std::string>> seen;
    for (const auto& id : b.players) {
        const Player* p = w.player(id);
        if (!p || p->teamId != team) continue;
        seen.push_back({staff_grade(w, team, *p, b.role, side) + r.gauss(0, sd), id});
    }
    if (seen.size() < 2) return;
    std::sort(seen.begin(), seen.end(), [](const auto& a, const auto& c) { return a.first != c.first ? a.first > c.first : a.second < c.second; });
    const double margin = seen[0].first - seen[1].first;
    b.leader = seen[0].second;
    b.read = margin < B.value("closeBelow", 1.0) ? "too close to call" : margin < B.value("clearAt", 3.0) ? "slightly ahead" : "clearly ahead";
    ++b.reads;
    const Player* lp = w.player(b.leader);
    const std::string line = b.read == "too close to call" ? "Position battle at " + slot_label(b) + ": " + names(w, b.players) + ", too close to call"
                                                            : "Position battle at " + slot_label(b) + ": " + (lp ? lp->name() : b.leader) + " " + b.read + " of " +
                                                                  names(w, b.players, b.leader);
    w.log_tx(team, "battle_read", b.leader, line);
    w.log.back().line = line;
}

} // namespace

// ------------------------------------------------------------------ the themes

const std::vector<CampThemeDef>& camp_themes(const World& w)
{
    thread_local std::uint64_t key = 0;
    thread_local const Json* keyJ = nullptr;
    thread_local std::vector<CampThemeDef> cache;
    if (key == w.serial && keyJ == &w.practiceData) return cache;
    std::vector<CampThemeDef> v;
    if (has_data(w)) {
        const std::size_t n = w.pd.ratings.size();
        for (const auto& j : D(w).at("themes")) {
            CampThemeDef d;
            d.id = j.at("id").get<std::string>();
            d.label = j.value("label", d.id);
            d.kind = j.value("kind", "weeks");
            d.text = j.value("text", "");
            d.raw = j;
            d.offence.assign(n, 0);
            d.defence.assign(n, 0);
            d.other.assign(n, 0);
            auto add = [&](const char* part, std::initializer_list<std::vector<int>*> into) {
                if (!j.contains(part)) return;
                for (auto it = j.at(part).begin(); it != j.at(part).end(); ++it) {
                    const int i = w.pd.rating(it.key()); // throws: not a rating
                    for (auto* t : into) (*t)[static_cast<std::size_t>(i)] += it.value().get<int>();
                    d.ratings = true;
                }
            };
            add("offence", {&d.offence});
            add("defence", {&d.defence});
            add("all", {&d.offence, &d.defence, &d.other});
            v.push_back(std::move(d));
        }
    }
    cache = std::move(v);
    key = w.serial;
    keyJ = &w.practiceData;
    return cache;
}

const CampThemeDef* camp_theme_def(const World& w, const std::string& id)
{
    for (const auto& d : camp_themes(w))
        if (d.id == id) return &d;
    return nullptr;
}

// ------------------------------------------------------------------ the calendar

int camp_theme_suggest_day(const World& w) { return w.year.day_of("camp") - (has_data(w) ? D(w).value("suggestDays", 7) : 7); }

int camp_theme_end_day(const World& w)
{
    const int weeks = has_data(w) ? D(w).value("weeks", 4) : 4;
    if (w.year.weekGames.empty()) return w.year.opener + 7 * (weeks - 1);
    return w.year.weekGames[static_cast<std::size_t>(std::clamp(weeks, 1, static_cast<int>(w.year.weekGames.size())) - 1)];
}

const std::string& camp_theme_of(const World& w, const std::string& team)
{
    static const std::string none;
    const TeamFile* tf = team_file(w, team);
    return tf && tf->campThemeSeason == w.year.season ? tf->campTheme : none;
}

bool camp_theme_running(const World& w, const std::string& team, const std::string& id)
{
    const CampThemeDef* d = named(w, team);
    return d && d->id == id && w.today <= camp_theme_end_day(w);
}

bool camp_theme_game_weeks(const World& w)
{
    const int wk = w.year.week_of(w.today);
    return wk >= 1 && wk <= (has_data(w) ? D(w).value("weeks", 4) : 4) && w.today <= camp_theme_end_day(w);
}

// ------------------------------------------------------------------ the head coach's pick

CampThemeSuggestion camp_theme_suggestion(const World& w, const std::string& team)
{
    CampThemeSuggestion s;
    if (!has_data(w) || !w.teams.count(team)) return s;
    const Json& A = D(w).at("ai");
    const TeamFile& tf = w.teams.at(team);
    const Staff* hc = team_coach(w, team, "Head coach");
    if (hc) s.coach = hc->first + " " + hc->last;
    const double below = A.value("newSchemeBelow", 11.0);
    const bool newScheme = std::min(team_scheme_proficiency(w, team, true), team_scheme_proficiency(w, team, false)) < below;
    const int style = coach_tendency(w, hc, "coaching_style"), runPass = coach_tendency(w, hc, "run_pass");
    const Json& St = A.at("style");
    const Json& RP = A.at("runPass");
    auto listed = [](const Json& a, const std::string& id) {
        for (const auto& x : a)
            if (x.get<std::string>() == id) return true;
        return false;
    };
    double best = -1;
    std::string bestReason;
    for (const auto& d : camp_themes(w)) {
        double wt = A.value("base", 1.0);
        std::vector<std::pair<double, std::string>> why; // multiplier, reason key
        const Json& sch = A.at(newScheme ? "newScheme" : "settledScheme");
        if (sch.contains(d.id)) { wt *= sch.at(d.id).get<double>(); if (newScheme) why.push_back({sch.at(d.id).get<double>(), "newScheme"}); }
        if (!tf.direction.empty() && A.at("direction").contains(tf.direction) && A.at("direction").at(tf.direction).contains(d.id)) {
            const double m = A.at("direction").at(tf.direction).at(d.id).get<double>();
            wt *= m;
            why.push_back({m, tf.direction});
        }
        if (listed(St.at("taskmaster"), d.id)) { const double m = std::max(0.2, 1.0 + St.value("perPoint", 0.06) * (style - 10)); wt *= m; why.push_back({m, "taskmaster"}); }
        if (listed(St.at("playersCoach"), d.id)) { const double m = std::max(0.2, 1.0 + St.value("perPoint", 0.06) * (10 - style)); wt *= m; why.push_back({m, "playersCoach"}); }
        if (listed(RP.at("run"), d.id)) { const double m = std::max(0.2, 1.0 + RP.value("perPoint", 0.06) * (10 - runPass)); wt *= m; why.push_back({m, "run"}); }
        if (listed(RP.at("pass"), d.id)) { const double m = std::max(0.2, 1.0 + RP.value("perPoint", 0.06) * (runPass - 10)); wt *= m; why.push_back({m, "pass"}); }
        s.weights.push_back({d.id, wt});
        if (wt > best) {
            best = wt;
            s.id = d.id;
            std::sort(why.begin(), why.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            bestReason = !why.empty() && why.front().first > 1.0 ? why.front().second : "default";
        }
    }
    s.reason = A.at("reasons").value(bestReason, bestReason);
    return s;
}

std::string camp_theme_ai_pick(const World& w, const std::string& team, Rng& r)
{
    const CampThemeSuggestion s = camp_theme_suggestion(w, team);
    if (s.weights.empty()) return "";
    std::vector<double> wt;
    for (const auto& [id, x] : s.weights) wt.push_back(std::max(0.0, x));
    return s.weights[static_cast<std::size_t>(r.weighted(wt))].first;
}

bool camp_theme_pick_open(const World& w)
{
    return has_data(w) && w.today >= camp_theme_suggest_day(w) && w.today <= w.year.day_of("camp");
}

std::string set_camp_theme(World& w, const std::string& team, const std::string& id)
{
    if (!w.teams.count(team)) return "no such team";
    if (!camp_theme_pick_open(w)) return "the camp theme is picked in the week before camp opens";
    TeamFile& tf = w.teams.at(team);
    if (tf.campThemeSeason == w.year.season) return "this camp's theme is already named";
    if (id.empty() || id == "staff") {
        tf.campThemePick.clear();
        tf.campThemePickSeason = 0;
        return "";
    }
    if (!camp_theme_def(w, id)) return "no such camp theme";
    tf.campThemePick = id;
    tf.campThemePickSeason = w.year.season;
    return "";
}

void name_camp_theme(World& w, const std::string& team, const std::string& id, const std::string& by)
{
    const CampThemeDef* d = camp_theme_def(w, id);
    if (!d || !w.teams.count(team)) return;
    TeamFile& tf = w.teams.at(team);
    tf.campTheme = id;
    tf.campThemeSeason = w.year.season;
    tf.campThemeBy = by;
    tf.campThemeRolls = tf.campThemeHits = 0;
    const int end = camp_theme_end_day(w);
    const Json& R = d->raw;
    // the morale themes: Marathon fades to nothing at week 4's game; Business as usual holds until then (lifted after)
    if (R.contains("mood")) {
        const double mood = R.at("mood").get<double>();
        const char* kind = mood >= 0 ? "camp_marathon" : "camp_business";
        const double size = w.moodData.at("reasons").contains(kind) ? w.moodData.at("reasons").at(kind).value("size", mood) : mood;
        for (Player* p : squad(w, team)) {
            add_mood_reason(w, p->id, kind, "the camp theme: " + d->label, size != 0 ? mood / size : 1.0);
            PlayerFile& f = w.file(p->id);
            if (!f.mood.empty() && f.mood.back().kind == kind) f.mood.back().fadeDays = mood >= 0 ? std::max(1, end - w.today) : 3650;
        }
    }
    // The You You Could Be: every player rolls once; a hit before his peak lifts every rating's potential
    if (R.contains("chance")) {
        Rng r = w.rng("camp-theme-yycb/" + team);
        const double chance = R.value("chance", 0.75), add = R.value("potential", 1.0);
        for (Player* p : squad(w, team)) {
            const bool hit = r.chance(chance);
            if (!before_peak(w, *p)) continue;
            ++tf.campThemeRolls;
            if (!hit) continue;
            ++tf.campThemeHits;
            for (auto& x : p->pot) x = std::min(99.0, x + add);
            refresh(w.pd, *p);
        }
    }
    const std::string line = team_name(w, team) + "' camp theme: " + d->label;
    w.log_tx(team, "camp_theme", "", line);
    w.log.back().line = line;
}

// ------------------------------------------------------------------ hooks

const std::vector<int>* camp_theme_game_deltas(const World& w, const Player& p)
{
    if (p.teamId.empty() || !camp_theme_game_weeks(w)) return nullptr;
    const CampThemeDef* d = named(w, p.teamId);
    if (!d || !d->ratings) return nullptr;
    return side_table(*d, p);
}

int camp_theme_boost(const World& w, const Player& p, int idx)
{
    if (p.teamId.empty() || idx < 0 || w.today > camp_theme_end_day(w)) return 0;
    const CampThemeDef* d = named(w, p.teamId);
    if (!d || !d->ratings) return 0;
    const auto* t = side_table(*d, p);
    return static_cast<std::size_t>(idx) < t->size() ? (*t)[static_cast<std::size_t>(idx)] : 0;
}

int camp_theme_penalties(const World& w, const Player& p, int discipline)
{
    if (p.teamId.empty() || !camp_theme_game_weeks(w)) return discipline;
    const CampThemeDef* d = named(w, p.teamId);
    if (!d || !d->raw.contains("penaltyMult")) return discipline;
    // the sim's foul chance runs as (100 - discipline)^curve: a share m of the fouls is a looseness of m^(1/curve)
    const double loose = (100.0 - discipline) * std::pow(d->raw.value("penaltyMult", 0.9), 1.0 / d->raw.value("foulCurve", 1.3));
    return std::clamp(static_cast<int>(std::lround(100.0 - loose)), 0, 100);
}

int camp_theme_proneness(const World& w, const Player& p, int proneness)
{
    if (p.teamId.empty() || !camp_theme_game_weeks(w)) return proneness;
    const CampThemeDef* d = named(w, p.teamId);
    if (!d || !d->raw.contains("proneness")) return proneness;
    return std::clamp(proneness + d->raw.value("proneness", -3), 1, 20);
}

double camp_theme_injury_mult(const World& w, const Player& p)
{
    if (p.teamId.empty() || !camp_theme_game_weeks(w)) return 1.0;
    const CampThemeDef* d = named(w, p.teamId);
    return d && d->raw.contains("injuryRiskMult") ? d->raw.value("injuryRiskMult", 1.0) : 1.0;
}

double camp_theme_learning_mult(const World& w, const Player& p)
{
    if (p.teamId.empty() || !camp_theme_running(w, p.teamId, "install")) return 1.0;
    const Json& R = camp_theme_def(w, "install")->raw;
    const double period = 1.0 / std::max(0.05, 1.0 - R.value("learningPeriodCut", 0.4));
    return p.yearsWithTeam == 0 ? std::max(period, R.value("newPlayerMult", 2.0)) : period;
}

double camp_theme_exposure_mult(const World& w, const std::string& team)
{
    return camp_theme_running(w, team, "one_on_ones") ? camp_theme_def(w, "one_on_ones")->raw.value("exposureMult", 2.0) : 1.0;
}

double camp_theme_chemistry_mult(const World& w, const std::string& team)
{
    return camp_theme_running(w, team, "marathon") ? camp_theme_def(w, "marathon")->raw.value("chemistryMult", 1.5) : 1.0;
}

bool camp_theme_marathon_season(const World& w, const std::string& team)
{
    const CampThemeDef* d = named(w, team);
    return d && d->id == "marathon";
}

// ------------------------------------------------------------------ position battles

bool battles_open(const World& w) { return has_data(w) && w.today >= camp_theme_suggest_day(w) && w.today < w.year.day_of("cutdown"); }

const PositionBattle* battle_of(const World& w, const std::string& team, const std::string& playerId)
{
    const TeamFile* tf = team_file(w, team);
    if (!tf) return nullptr;
    for (const auto& b : tf->battles)
        if (b.open && b.season == w.year.season && std::find(b.players.begin(), b.players.end(), playerId) != b.players.end()) return &b;
    return nullptr;
}

std::string name_battle(World& w, const std::string& team, const std::string& package, const std::string& slot, const std::vector<std::string>& players,
                        const std::string& by)
{
    if (!w.teams.count(team)) return "no such team";
    if (!battles_open(w)) return "position battles are named from the week before camp to the cut-down";
    const Json& B = D(w).at("battles");
    TeamFile& tf = w.teams.at(team);
    const DepthPackage* pk = package_of(w, team, package);
    if (!pk) return "no such package";
    std::string role;
    for (const auto& s : pk->slots)
        if (s.id == slot) role = s.role;
    if (role.empty()) return "no such spot";
    const int n = static_cast<int>(players.size());
    if (n < B.value("minPlayers", 2) || n > B.value("maxPlayers", 3)) return "a battle is two or three players";
    std::set<std::string> seen;
    for (const auto& id : players) {
        const Player* p = w.player(id);
        if (!p || p->teamId != team || (p->status != Status::Roster && p->status != Status::PracticeSquad)) return "not one of your players";
        if (!seen.insert(id).second) return "a player named twice";
        if (battle_of(w, team, id)) return p->name() + " is already in a battle";
    }
    int open = 0;
    for (const auto& b : tf.battles) {
        if (!b.open || b.season != w.year.season) continue;
        ++open;
        if (b.package == package && b.slot == slot) return "that spot already has a battle";
    }
    if (open >= B.value("max", 6)) return "up to " + std::to_string(B.value("max", 6)) + " battles a camp";
    PositionBattle b;
    b.package = package;
    b.slot = slot;
    b.role = role;
    b.players = players;
    b.season = w.year.season;
    b.namedDay = w.today;
    b.by = by;
    tf.battles.push_back(b);
    w.log_tx(team, "battle_named", players.front(), "Position battle named at " + slot + ": " + names(w, players));
    return "";
}

std::string drop_battle(World& w, const std::string& team, const std::string& package, const std::string& slot)
{
    if (!w.teams.count(team)) return "no such team";
    if (!battles_open(w)) return "the battles are closed";
    auto& v = w.teams.at(team).battles;
    for (auto it = v.begin(); it != v.end(); ++it)
        if (it->open && it->season == w.year.season && it->package == package && it->slot == slot) {
            v.erase(it);
            return "";
        }
    return "no open battle there";
}

double battle_rep_factor(const World& w, const std::string& team, const std::string& playerId, double firstValue, double secondValue)
{
    const PositionBattle* b = battle_of(w, team, playerId);
    if (!b || b->players.size() < 2 || firstValue <= 0) return 1.0;
    const double n = static_cast<double>(b->players.size());
    return 1.0 / n + (n - 1.0) / n * secondValue / firstValue;
}

double battle_snap_share(const World& w, const std::string& team, const std::string& playerId, double first, double second)
{
    const PositionBattle* b = battle_of(w, team, playerId);
    if (!b || b->players.size() < 2) return -1.0;
    const double n = static_cast<double>(b->players.size());
    return (first + (n - 1.0) * second) / n;
}

// ------------------------------------------------------------------ the day loop

void camp_theme_daily(World& w)
{
    if (!has_data(w)) return;
    const int season = w.year.season;
    // the head coach's suggestion, a week before camp
    if (w.today == camp_theme_suggest_day(w))
        for (const auto& t : w.L.teams) {
            TeamFile& tf = w.teams.at(t.id);
            if (tf.campThemeSuggestSeason == season) continue;
            const CampThemeSuggestion s = camp_theme_suggestion(w, t.id);
            tf.campThemeSuggest = s.id;
            tf.campThemeReason = s.reason;
            tf.campThemeSuggestSeason = season;
            const CampThemeDef* d = camp_theme_def(w, s.id);
            const std::string line = "Camp theme: " + (s.coach.empty() ? std::string("the head coach") : s.coach) + " suggests " + (d ? d->label : s.id) + " (" +
                                     s.reason + "); pick one before camp opens";
            w.log_tx(t.id, "camp_theme_suggest", "", line);
            w.log.back().line = line;
        }
    // the position coach's read of each battle, every camp week
    const int camp = w.year.day_of("camp"), cut = w.year.day_of("cutdown");
    if (w.today > camp && w.today < cut && (w.today - camp) % 7 == 6)
        for (const auto& t : w.L.teams)
            for (auto& b : w.teams.at(t.id).battles)
                if (b.open && b.season == season) battle_read(w, t.id, b);
    // Conditioning: out-of-shape players fixed by the first preseason game (at the cut-down without one)
    const int fixDay = w.year.preseasonGames.empty() ? cut : w.year.preseasonGames.front();
    if (w.today == fixDay)
        for (const auto& t : w.L.teams) {
            const CampThemeDef* d = named(w, t.id);
            if (!d || !d->raw.value("fixOutOfShape", false)) continue;
            int n = 0;
            for (Player* p : w.on_team(t.id, Status::Roster)) {
                PlayerFile& f = w.file(p->id);
                if (f.outOfShape.empty()) continue;
                f.outOfShape.clear();
                ++n;
            }
            if (n > 0) w.log_tx(t.id, "camp_theme_fit", "", "Conditioning: " + std::to_string(n) + " player(s) back in shape by the first preseason game");
        }
    // the theme's weeks are over after week 4's game: every buff stops; Business as usual's morale is lifted
    if (w.today > camp_theme_end_day(w) && w.today >= camp)
        for (const auto& t : w.L.teams) {
            TeamFile& tf = w.teams.at(t.id);
            if (tf.campThemeSeason != season || tf.campTheme.empty() || tf.campThemeEnded == season) continue;
            tf.campThemeEnded = season;
            for (auto& [id, f] : w.files)
                f.mood.erase(std::remove_if(f.mood.begin(), f.mood.end(),
                                            [&](const MoodReason& m) { return (m.kind == "camp_business" || m.kind == "camp_marathon") && m.team == t.id; }),
                             f.mood.end());
            const CampThemeDef* d = camp_theme_def(w, tf.campTheme);
            w.log_tx(t.id, "camp_theme_end", "", "The camp theme (" + (d ? d->label : tf.campTheme) + ") has run its course after week " +
                                                     std::to_string(D(w).value("weeks", 4)));
        }
}

void camp_theme_camp_open(World& w)
{
    if (!has_data(w)) return;
    const int season = w.year.season;
    const Json& B = D(w).at("battles");
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        // last camp's battles go
        tf.battles.erase(std::remove_if(tf.battles.begin(), tf.battles.end(), [&](const PositionBattle& b) { return b.season != season; }), tf.battles.end());
        if (tf.campThemeSeason == season) continue;
        if (tf.campThemeSuggestSeason != season) { // a league begun after the suggestion day
            const CampThemeSuggestion s = camp_theme_suggestion(w, t.id);
            tf.campThemeSuggest = s.id;
            tf.campThemeReason = s.reason;
            tf.campThemeSuggestSeason = season;
        }
        std::string id, by = "staff";
        if (tf.campThemePickSeason == season && camp_theme_def(w, tf.campThemePick)) { id = tf.campThemePick; by = "you"; }
        else if (t.id == w.userTeam && staff_hold(w, t.id, "camp_theme")) { // the staff pop-up (Rob 2026-12-12): left alone, no theme this camp
            tf.campTheme.clear();
            tf.campThemeSeason = season;
            tf.campThemeBy = "you";
            w.log_tx(t.id, "camp_theme", "", "camp opened with no theme named");
            continue;
        }
        else if (t.id == w.userTeam) id = tf.campThemeSuggest;
        else {
            Rng r = w.rng("camp-theme/" + t.id);
            id = camp_theme_ai_pick(w, t.id, r);
        }
        name_camp_theme(w, t.id, id, by);
        // AI battles: a base starter whose backup is within aiGap on the staff's grade
        if (t.id == w.userTeam) continue;
        int named = 0;
        for (const auto& pkj : B.at("aiPackages")) {
            const std::string pkg = pkj.get<std::string>();
            const DepthPackage* pk = package_of(w, t.id, pkg);
            const auto ch = tf.depth.chart.find(pkg);
            if (!pk || ch == tf.depth.chart.end()) continue;
            for (const auto& s : pk->slots) {
                if (named >= B.value("aiMax", 3)) break;
                const auto sl = ch->second.find(s.id);
                if (sl == ch->second.end() || sl->second.size() < 2) continue;
                const Player* a = w.player(sl->second[0]);
                const Player* b = w.player(sl->second[1]);
                if (!a || !b || a->teamId != t.id || b->teamId != t.id) continue;
                const double ga = staff_grade(w, t.id, *a, s.role, pk->side), gb = staff_grade(w, t.id, *b, s.role, pk->side);
                if (ga - gb > B.value("aiGap", 2.0)) continue;
                if (name_battle(w, t.id, pkg, s.id, {a->id, b->id}, "staff").empty()) ++named;
            }
        }
    }
}

void camp_theme_cutdown(World& w)
{
    if (!has_data(w)) return;
    const int season = w.year.season;
    const Json& B = D(w).at("battles");
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        std::vector<std::string> results;
        for (auto& b : tf.battles) {
            if (!b.open || b.season != season) continue;
            b.open = false;
            double best = -1e9;
            for (const auto& id : b.players) {
                const Player* p = w.player(id);
                if (!p || p->teamId != t.id) continue;
                const PlayerFile& f = w.file(id);
                const double grade = f.lastGrade >= 0 ? B.value("gradeWeight", 0.1) * (f.lastGrade - B.value("gradeBase", 60.0)) : 0.0;
                const double v = role_overall(w.pd, *p, b.role) + grade;
                if (v > best) { best = v; b.winner = id; }
            }
            if (b.winner.empty()) continue;
            const Player* wp = w.player(b.winner);
            for (const auto& id : b.players)
                if (id != b.winner && w.player(id) && w.player(id)->teamId == t.id)
                    add_mood_reason(w, id, "lost_battle", "lost the battle at " + b.slot + " to " + (wp ? wp->name() : b.winner)); // sized by his ego (mood.cpp)
            const std::string line = (wp ? wp->name() : b.winner) + " won the battle at " + b.slot + " over " + names(w, b.players, b.winner);
            w.log_tx(t.id, "battle_result", b.winner, line);
            w.log.back().line = line;
            results.push_back(line);
        }
        // the end-of-camp report line
        const CampThemeDef* d = named(w, t.id);
        if (!d) continue;
        std::string line = "End of camp: the camp theme was " + d->label;
        if (d->ratings) line += " (its buffs run on game days of weeks 1-" + std::to_string(D(w).value("weeks", 4)) + ")";
        if (d->id == "you_you_could_be")
            line += "; " + std::to_string(tf.campThemeHits) + " of " + std::to_string(tf.campThemeRolls) + " young players hit (+" +
                    std::to_string(static_cast<int>(d->raw.value("potential", 1.0))) + " potential)";
        if (d->id == "install") line += "; the scheme installed at the quick pace through week 4";
        if (d->id == "one_on_ones") line += "; the reads on the roster sharpened twice as fast";
        if (d->id == "marathon") line += "; the room's morale lift fades through week 4, the pairs gel faster";
        if (d->id == "conditioning") line += "; injury proneness down in weeks 1-4";
        if (d->id == "business_as_usual") line += "; a joyless camp: morale stays down until week 4";
        if (!results.empty()) {
            line += ". Battles: ";
            for (std::size_t i = 0; i < results.size(); ++i) line += (i ? "; " : "") + results[i];
        }
        w.log_tx(t.id, "camp_theme_report", "", line);
        w.log.back().line = line;
    }
}

// ------------------------------------------------------------------ views

Json camp_theme_view(const World& w, const std::string& team)
{
    Json v = Json::object();
    if (!has_data(w) || !w.teams.count(team)) return v;
    const TeamFile& tf = w.teams.at(team);
    const int season = w.year.season;
    v["pickOpen"] = camp_theme_pick_open(w) && tf.campThemeSeason != season;
    v["battlesOpen"] = battles_open(w);
    v["suggestDay"] = camp_theme_suggest_day(w);
    v["endDay"] = camp_theme_end_day(w);
    v["weeks"] = D(w).value("weeks", 4);
    const CampThemeDef* d = named(w, team);
    v["named"] = d != nullptr;
    v["theme"] = d ? d->id : "";
    v["label"] = d ? d->label : "";
    v["kind"] = d ? d->kind : "";
    v["text"] = d ? d->text : "";
    v["by"] = d ? tf.campThemeBy : "";
    v["buffsOn"] = d && d->ratings && camp_theme_game_weeks(w);
    v["running"] = d && w.today <= camp_theme_end_day(w);
    v["pick"] = tf.campThemePickSeason == season ? tf.campThemePick : "";
    Json sg = Json::object();
    if (tf.campThemeSuggestSeason == season) {
        const CampThemeDef* sd = camp_theme_def(w, tf.campThemeSuggest);
        sg = {{"theme", tf.campThemeSuggest}, {"label", sd ? sd->label : ""}, {"reason", tf.campThemeReason}};
    }
    v["suggestion"] = sg;
    Json themes = Json::array();
    for (const auto& t : camp_themes(w)) themes.push_back({{"id", t.id}, {"label", t.label}, {"kind", t.kind}, {"text", t.text}});
    v["themes"] = themes;
    if (d && d->id == "you_you_could_be") v["rolls"] = {{"young", tf.campThemeRolls}, {"hits", tf.campThemeHits}};
    // the boosted players: every rating carrying the "Camp theme" marker (the +5 shown) through week 4
    Json boosts = Json::array();
    if (d && d->ratings && w.today <= camp_theme_end_day(w))
        for (const Status st : {Status::Roster, Status::PracticeSquad})
            for (const Player* p : w.on_team(team, st)) {
                Json rs = Json::array();
                for (std::size_t i = 0; i < w.pd.ratings.size(); ++i)
                    if (const int x = camp_theme_boost(w, *p, static_cast<int>(i)); x != 0)
                        rs.push_back({{"key", w.pd.ratings[i].key}, {"label", w.pd.ratings[i].label}, {"delta", x}, {"marker", "Camp theme"}});
                if (!rs.empty()) boosts.push_back({{"player", p->id}, {"name", p->name()}, {"position", p->position}, {"ratings", rs}});
            }
    v["boosts"] = boosts;
    Json bs = Json::array();
    for (const auto& b : tf.battles) {
        if (b.season != season) continue;
        Json ps = Json::array();
        for (const auto& id : b.players) {
            const Player* p = w.player(id);
            ps.push_back({{"player", id}, {"name", p ? p->name() : id}, {"position", p ? p->position : ""}});
        }
        bs.push_back({{"package", b.package}, {"slot", b.slot}, {"role", b.role}, {"players", ps}, {"by", b.by}, {"open", b.open}, {"leader", b.leader},
                      {"read", b.read}, {"reads", b.reads}, {"winner", b.winner}});
    }
    v["battles"] = bs;
    v["maxBattles"] = D(w).at("battles").value("max", 6);
    std::string report;
    for (std::size_t i = w.log.size(); i > 0; --i) {
        const Transaction& t = w.log[i - 1];
        if (t.teamId == team && t.kind == "camp_theme_report" && t.day >= w.year.day_of("camp")) { report = t.line.empty() ? t.detail : t.line; break; }
        if (t.day < w.year.start) break;
    }
    v["report"] = report;
    return v;
}

Json camp_theme_summary(const World& w)
{
    Json s = Json::object();
    std::map<std::string, int> n;
    int teams = 0;
    for (const auto& t : w.L.teams) {
        const std::string& id = camp_theme_of(w, t.id);
        if (id.empty()) continue;
        ++n[id];
        ++teams;
    }
    Json by = Json::object();
    double top = 0;
    for (const auto& d : camp_themes(w)) {
        by[d.id] = n.count(d.id) ? n.at(d.id) : 0;
        if (teams > 0) top = std::max(top, 100.0 * by[d.id].get<int>() / teams);
    }
    s["teams"] = teams;
    s["picks"] = by;
    s["topPct"] = std::round(top * 10) / 10.0;
    return s;
}

} // namespace fmgmt
