#include "footballmgmt/mood.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/room.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/health.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/negotiation.h"

namespace fmgmt {

namespace {

const Json& M(const World& w) { return w.moodData; }

double trait_of(const World& w, const Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }

const Staff* staff_of(const World& w, const std::string& team, const std::string& role, int index = 0)
{
    int k = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role && k++ == index) return &s;
    return nullptr;
}

double srating(const World& w, const Staff* s, const char* key) { return s ? s->ratings[static_cast<std::size_t>(w.sd.rating(key))] : 10.0; }

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL"; }

// The coaches' Influence over a player's reactions (head coach + his position coach at half weight + Motivators).
double influence(const World& w, const std::string& team, const Player& p)
{
    const Json& C = M(w).at("coachInfluence");
    double inf = srating(w, staff_of(w, team, "Head coach"), "influence") - 10.0;
    inf += C.value("positionCoachWeight", 0.5) * (srating(w, staff_of(w, team, "Position coach", offence_group(p.group) ? 0 : 1), "influence") - 10.0);
    inf += trait_add(w, team, "morale") > 0 ? C.value("motivator", 2.0) : 0.0;
    inf += coach_effect(w, "morale", coach_tendency(w, staff_of(w, team, "Head coach"), "coaching_style")); // #95: a Player's coach
    return inf;
}

} // namespace

double reason_now(const World& w, const MoodReason& r)
{
    const double left = 1.0 - static_cast<double>(w.today - r.day) / std::max(1, r.fadeDays);
    return left <= 0 ? 0.0 : r.size * left;
}

void add_mood_reason(World& w, const std::string& id, const std::string& kind, const std::string& cause, double scale)
{
    Player* p = w.player(id);
    if (!p || !M(w).at("reasons").contains(kind)) return;
    const Json& R = M(w).at("reasons").at(kind);
    double size = R.value("size", 0.0) * scale;
    if (R.contains("pref")) size *= 0.5 + preference_importance(*p, R.at("pref").get<std::string>()) / 20.0;
    const Json& P = M(w).at("personality");
    const Json& C = M(w).at("coachInfluence");
    const double inf = p->teamId.empty() ? 0.0 : influence(w, p->teamId, *p);
    if (size < 0) {
        size *= std::max(0.2, 1.0 + P.value("badEgo", 0.04) * (trait_of(w, *p, "ego") - 10) - P.value("badResilience", 0.04) * (trait_of(w, *p, "resilience") - 10) -
                                  P.value("badProfessionalism", 0.03) * (trait_of(w, *p, "professionalism") - 10));
        size *= std::max(0.3, 1.0 - C.value("bad", 0.025) * inf);
        size *= room_reason_scale(w, p->teamId, size); // #87 D: inside Toxic bad news counts double, inside Electric half
    } else {
        size *= std::max(0.3, 1.0 + P.value("goodEgo", 0.02) * (trait_of(w, *p, "ego") - 10));
        size *= std::max(0.3, 1.0 + C.value("good", 0.02) * inf);
    }
    PlayerFile& f = w.file(id);
    double vented = 0; // #6: a standing grievance he already aired stays vented while it lasts
    if (R.value("standing", false)) {
        for (const auto& m : f.mood)
            if (m.kind == kind) vented = std::max(vented, m.vented);
        f.mood.erase(std::remove_if(f.mood.begin(), f.mood.end(), [&](const MoodReason& m) { return m.kind == kind; }), f.mood.end());
    }
    if (size < 0 && (kind == "benched" || kind == "position_change" || kind == "demoted") && morale_level(w, id).value("id", std::string("")) == "happy")
        size *= w.dir.cached("locker/escalation.json").at("good").value("roleChange", 0.7); // #6 goodwill
    MoodReason m;
    m.day = w.today;
    m.fadeDays = 7 * R.value("fadeWeeks", 4);
    m.kind = kind;
    m.vented = vented;
    m.cause = cause;
    m.team = p->teamId;
    m.size = std::round(size * 100) / 100.0;
    f.mood.push_back(m);
}

double mood_score(const World& w, const std::string& id)
{
    auto f = w.files.find(id);
    if (f == w.files.end()) return 0;
    double s = 0;
    for (const auto& r : f->second.mood) s += reason_now(w, r);
    if (const Player* p = w.player(id); p && !p->teamId.empty()) s += facility_value(w, p->teamId, "morale"); // #78: the player lounge
    return s;
}

const Json& morale_level(const World& w, const std::string& id)
{
    const double s = mood_score(w, id);
    const Json& L = M(w).at("levels");
    for (const auto& l : L)
        if (s >= l.at("min").get<double>()) return l;
    return L.back();
}

double morale_rating_delta(const World& w, const Player& p)
{
    const double r = morale_level(w, p.id).value("rating", 0.0);
    if (r >= 0) return r;
    const Json& D = M(w).at("dampening");
    const double prof = trait_of(w, p, "professionalism"), res = trait_of(w, p, "resilience");
    double damp = 1.0 - D.value("professionalism", 0.03) * (prof - 10);
    if (prof < 8 && res < 8) damp += D.value("lowBoth", 0.3);
    return r * std::clamp(damp, 0.4, 1.6);
}

double loaf_chance(const World& w, const Player& p)
{
    if (trait_of(w, p, "professionalism") >= M(w).value("noLoafProfessionalism", 14)) return 0;
    return morale_level(w, p.id).value("loaf", 0.0);
}

double freelance_chance(const World& w, const Player& p) { return freelance_odds(w, p) / 100.0; } // #87: from buy-in now

double coach_estimate(const World& w, const std::string& team, const Player& p, const MoodReason& r)
{
    const Json& E = M(w).at("estimate");
    const double now = reason_now(w, r);
    const bool guarded = trait_of(w, p, "professionalism") >= E.value("guardedProfessionalism", 15) || trait_of(w, p, "media") <= E.value("guardedMedia", 6);
    if (guarded && now < 0 && -now < E.value("hideBelow", 3.0)) return 0.0;
    const bool off = offence_group(p.group);
    double acc = (srating(w, staff_of(w, team, "Position coach", off ? 0 : 1), "influence") + srating(w, staff_of(w, team, "Head coach"), "relationships")) / 40.0;
    // a captain in his group gives the coaches a clearer read (MG28)
    if (w.teams.count(team))
        for (const auto& c : w.teams.at(team).locker.captains)
            if (c != p.id && group_of(w, team, c) >= 0 && group_of(w, team, c) == group_of(w, team, p.id)) { acc += w.roomData.at("captains").value("read", 0.15); break; }
    acc = std::clamp(acc, 0.0, 1.0);
    const KeyedNoise kn{w.seed ^ Rng::hash("mood-estimate/" + team)};
    const double est = now * (1.0 + kn.gauss(p.id + "/" + r.kind + "/" + std::to_string(r.day)) * E.value("noise", 0.6) * (1.0 - acc));
    return now > 0 ? std::max(0.0, est) : std::min(0.0, est); // the sign is always right
}

double morale_strength(const World& w, const std::string& team)
{
    const auto& chart = w.teams.at(team).depth.chart;
    double sum = 0;
    int n = 0;
    for (const char* pk : {"base_off", "base_def"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty())
                    if (const Player* p = w.player(ids.front())) { sum += morale_rating_delta(w, *p); ++n; }
    return n ? M(w).value("strengthShare", 0.5) * sum / n : 0.0;
}

void mood_refresh_fit(World& w, const std::string& id)
{
    Player* p = w.player(id);
    if (!p || p->teamId.empty()) return;
    double fit = 0;
    for (const auto& pr : w.pd.preferences) {
        if (pr.onlyInternational && !p->international) continue;
        int dir = 1;
        const int imp = preference_importance(*p, pr.key, &dir);
        if (pr.key == "money" || pr.key == "contract_length" || pr.key == "playing_time" || pr.key == "winning") continue; // their own reasons
        if (pr.key == "coaching_style" || pr.key == "friends") continue; // #87 F2: coach fit is on his tie with the coach; friends are #5's
        fit += preference_fit(w, p->teamId, *p, pr.key, dir) * imp / 20.0;
    }
    const double scale = fit * M(w).value("fitPerPreference", 1.2) / std::max(0.01, M(w).at("reasons").at("fit").value("size", 1.0));
    if (std::abs(scale) > 0.05) add_mood_reason(w, id, "fit", "his preferences against this team", scale);
}

void mood_new_league_year(World& w)
{
    for (const auto& p : w.st.players)
        if (!p.teamId.empty() && p.status != Status::DraftProspect) mood_refresh_fit(w, p.id);
}

void mood_scan_log(World& w)
{
    for (; w.moodLogCursor < w.log.size(); ++w.moodLogCursor) {
        const Transaction& t = w.log[w.moodLogCursor];
        if (t.playerId.empty()) continue;
        const std::string& k = t.kind;
        if (k == "extension" || k == "core_extension" || k == "sign" || k == "offer_sheet_matched") { add_mood_reason(w, t.playerId, "new_contract", k); mood_refresh_fit(w, t.playerId); }
        else if (k == "promise_kept" || k == "promise_broken" || k == "promise_broken_met") add_mood_reason(w, t.playerId, k, t.detail);
        else if (k == "tag") {
            const bool shopped = t.detail == "For sale" || t.detail == "Listening";
            add_mood_reason(w, t.playerId, shopped ? "shopped" : "valued", t.detail);
        } else if (k == "trade_acquire") {
            PlayerFile& f = w.file(t.playerId);
            f.mood.erase(std::remove_if(f.mood.begin(), f.mood.end(), [](const MoodReason& m) { return m.kind == "shopped" || m.kind == "valued" || m.kind == "fit"; }), f.mood.end());
            add_mood_reason(w, t.playerId, "traded", "traded from " + t.otherTeamId);
            mood_refresh_fit(w, t.playerId);
        } else if (k == "position_change") add_mood_reason(w, t.playerId, "position_change", t.detail);
        else if (k == "hurt_sat" || k == "hurt_played") add_mood_reason(w, t.playerId, k, t.detail); // #33 7c
        else if (k == "scuffle" || k == "brawl") add_mood_reason(w, t.playerId, k, t.detail);         // #19
    }
}

void mood_week(World& w, const std::string& team)
{
    const auto shares = snap_shares(w, team);
    // the result
    const GameResult* last = nullptr;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) last = &g;
    bool won = false;
    if (last) won = (last->home == team ? last->homeScore : last->awayScore) > (last->home == team ? last->awayScore : last->homeScore);
    const int s = cap_season(w);
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        f.mood.erase(std::remove_if(f.mood.begin(), f.mood.end(), [&](const MoodReason& m) { return reason_now(w, m) == 0.0 && w.today - m.day > m.fadeDays; }), f.mood.end());
        if (w.injured(*p)) continue;
        auto it = shares.find(p->id);
        const double share = it == shares.end() ? 0.0 : it->second;
        // playing time against what he thinks he's worth (would he start here?)
        int better = 0;
        for (const Player* q : w.on_team(team, Status::Roster))
            if (q->group == p->group && q->overall > p->overall) ++better;
        const int starters = w.gen.starters.count(p->group) ? w.gen.starters.at(p->group) : 1;
        if (share >= 0.5) add_mood_reason(w, p->id, "starting", "starting");
        else if (better < starters && share < 0.2) add_mood_reason(w, p->id, "benched", "sitting behind lesser players");
        if (last) add_mood_reason(w, p->id, won ? "win" : "loss", won ? "a win" : "a loss", tone_mult(w, team, won)); // MG29: the camp tone
        // pay against his market value (veterans only: rookies know the scale)
        if (auto c = w.contracts.find(p->id); c != w.contracts.end() && c->second.kind != "rookie") {
            const Money m = market_apy(w, *p, s);
            if (m > 0 && static_cast<double>(c->second.apy()) < 0.6 * static_cast<double>(m)) add_mood_reason(w, p->id, "underpaid", "paid well under his value");
        }
    }
}

} // namespace fmgmt
