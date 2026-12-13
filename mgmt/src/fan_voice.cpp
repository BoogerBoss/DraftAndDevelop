// #121 the fans' voice and #122 community work (fan_voice.h).
#include "footballmgmt/fan_voice.h"

#include <algorithm>
#include <cctype>
#include <cmath>

#include "footballmgmt/business.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/news.h"
#include "footballmgmt/posts.h"

namespace fmgmt {

namespace {

const Json& F(const World& w) { return w.dir.cached("story/fans.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
int trait(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}
void replace_all(std::string& s, const std::string& from, const std::string& to)
{
    for (std::size_t at = s.find(from); at != std::string::npos; at = s.find(from, at + to.size())) s.replace(at, from.size(), to);
}
std::string pick(const Json& arr, Rng& r)
{
    if (!arr.is_array() || arr.empty()) return "";
    return arr[static_cast<std::size_t>(r.below(static_cast<int>(arr.size())))].get<std::string>();
}

// What was going on around a team this week: the causes a fan line can name (cause -> the name it carries).
struct Context {
    std::map<std::string, std::string> causes;
    int streak = 0;
};

Context context(const World& w, const std::string& team)
{
    const Json& V = F(w).at("voice");
    Context c;
    const double fav = num(V, "favouriteProfile", 6);
    const int since = w.today - static_cast<int>(num(V, "recentDays", 7));
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= since; ++it) {
        const Transaction& t = *it;
        const Player* p = t.playerId.empty() ? nullptr : w.player(t.playerId);
        const bool favourite = p && public_profile(w, *p) >= fav;
        if (t.kind == "trade_acquire" && t.otherTeamId == team && favourite && !c.causes.count("favourite_traded")) c.causes["favourite_traded"] = p->name();
        if ((t.kind == "release" || t.kind == "waive") && t.teamId == team && favourite && !c.causes.count("favourite_cut")) c.causes["favourite_cut"] = p->name();
        if ((t.kind == "sign" || t.kind == "trade_acquire") && t.teamId == team && favourite && !c.causes.count("big_signing")) c.causes["big_signing"] = p->name();
        if (t.kind == "facility_ready" && t.teamId == team) c.causes["new_facility"] = "";
    }
    // the streak: the latest results, all one way
    int run = 0, sign = 0;
    for (auto it = w.season.results.rbegin(); it != w.season.results.rend(); ++it) {
        if (it->home != team && it->away != team) continue;
        const int us = it->home == team ? it->homeScore : it->awayScore, them = it->home == team ? it->awayScore : it->homeScore;
        const int s = us > them ? 1 : us < them ? -1 : 0;
        if (s == 0 || (sign != 0 && s != sign)) break;
        sign = s;
        ++run;
    }
    if (run >= num(V, "streak", 3)) {
        c.causes[sign > 0 ? "winning_streak" : "losing_streak"] = "";
        c.streak = run;
    }
    const BusinessState& b = w.teams.at(team).business;
    if (b.ticketPrice >= num(V, "priceRise", 1.05) || b.concessionPrice >= num(V, "priceRise", 1.05)) c.causes["prices"] = "";
    return c;
}

std::string decision_line(const World& w, const std::string& team)
{
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= w.today - 7; ++it) {
        if (it->teamId != team || it->playerId.empty()) continue;
        const Player* p = w.player(it->playerId);
        if (!p) continue;
        if (it->kind == "sign") return "Signing " + p->name();
        if (it->kind == "trade_acquire") return "Trading for " + p->name();
        if (it->kind == "release" || it->kind == "waive") return "Cutting " + p->name();
        if (it->kind == "extension" || it->kind == "core_extension") return "Extending " + p->name();
    }
    return "";
}

void trim_lines(World& w)
{
    const std::size_t keep = static_cast<std::size_t>(num(F(w).at("voice"), "keep", 2000));
    if (w.social.fanLines.size() > keep * 2) w.social.fanLines.erase(w.social.fanLines.begin(), w.social.fanLines.end() - static_cast<std::ptrdiff_t>(keep));
}

} // namespace

// ---------------------------------------------------------------- the franchise's hooks

void voices_daily(World& w) { posts_daily(w); }

void voices_week(World& w, const std::string& team)
{
    posts_week(w, team);
    fans_voice_week(w, team);
    community_week(w, team);
}

void voices_programme(World& w)
{
    const Json& P = F(w).at("community").at("programme");
    const Json& K = F(w).at("community").at("kinds");
    for (const auto& t : w.L.teams) {
        const std::string c = community_programme_choice(w, t.id);
        // the staff pop-up (Rob 2026-12-12): your club left to the staff's call runs it only when you let them; left
        // alone, no programme
        const bool run = c == "run" || (c == "staff" && staff_would_run_programme(w, t.id) && !staff_hold(w, t.id, "community"));
        if (!run) continue;
        if (t.id == w.userTeam) w.log_tx(t.id, "community_programme", "", "the community programme runs this offseason"); // (the pop-up's preview reads it)
        Rng r = w.rng("community-programme/" + t.id);
        std::vector<std::string> kinds;
        for (auto it = K.begin(); it != K.end(); ++it) kinds.push_back(it.key());
        const int events = static_cast<int>(num(P, "events", 2));
        for (int i = 0; i < events && !kinds.empty(); ++i) {
            const std::string kind = kinds[static_cast<std::size_t>(r.below(static_cast<int>(kinds.size())))];
            const std::string text = w.L.team(t.id).fullName + " community programme: " + K.at(kind).get<std::string>();
            w.social.community.push_back({w.today, w.year.season, t.id, "", kind, text});
            NewsItem n{w.today, t.id, "community", "", text};
            n.tier = "feed";
            w.news.push_back(n);
            w.social.soak["community_programme_events"] += 1;
        }
        // a small lift for Family and Core fans (fading through the weeks as fan moods do)
        TeamFile& tf = w.teams.at(t.id);
        if (business_layer(w) != "off") {
            for (const char* k : {"family", "core"}) tf.business.sat[k] = std::clamp(tf.business.sat[k] + num(P, "fansLift", 3.0), 0.0, 100.0);
        }
        // players with high loyalty or media who take part are pleased; others shrug
        for (Player* p : w.on_team(t.id, Status::Roster))
            if (std::max(trait(w, *p, "loyalty"), trait(w, *p, "media")) >= num(P, "moraleTrait", 13)) add_mood_reason(w, p->id, "community_work", "the club's community programme");
        w.social.soak["programme_runs"] += 1;
    }
}

void voices_season_end(World& w) { posts_season_end(w); }

// ---------------------------------------------------------------- #121

void fans_voice_week(World& w, const std::string& team)
{
    if (business_layer(w) == "off") return;
    const Json& J = F(w);
    const Json& V = J.at("voice");
    const BusinessState& b = w.teams.at(team).business;
    auto& k = w.social.soak;
    // the soak: all fan-confidence movement this week, and the drops (posts' and goodwill's shares are read against them)
    const double move = b.confidence - b.confidenceWeekAgo;
    k["fan_move_abs"] += std::abs(move);
    if (move < 0) k["fan_drop"] += -move;
    auto& base = w.social.fanBase[team];
    for (const auto& [type, v] : b.sat)
        if (!base.count(type)) base[type] = v;
    // the notable moves, biggest first
    std::vector<std::pair<std::string, double>> moved;
    for (const auto& [type, v] : b.sat)
        if (std::abs(v - base[type]) >= num(V, "notable", 4.0)) moved.push_back({type, v - base[type]});
    std::stable_sort(moved.begin(), moved.end(), [](const auto& a, const auto& c) { return std::abs(a.second) > std::abs(c.second); });
    if (moved.size() > static_cast<std::size_t>(num(V, "maxPerWeek", 3))) moved.resize(static_cast<std::size_t>(num(V, "maxPerWeek", 3)));
    if (!moved.empty()) {
        const Context c = context(w, team);
        Rng r = w.rng("fan-lines/" + team);
        for (const auto& [type, by] : moved) {
            const int sign = by > 0 ? 1 : -1;
            std::string cause, text, name;
            if (J.at("cares").contains(type))
                for (const auto& x : J.at("cares").at(type)) {
                    const std::string cs = x.get<std::string>();
                    auto it = c.causes.find(cs);
                    if (it == c.causes.end() || J.at("causeSign").value(cs, 0) != sign) continue;
                    if (!J.at("lines").contains(cs) || !J.at("lines").at(cs).contains(type)) continue;
                    cause = cs;
                    name = it->second;
                    break;
                }
            if (cause.empty()) cause = sign > 0 ? "results_up" : "results_down";
            if (J.at("lines").at(cause).contains(type)) text = pick(J.at("lines").at(cause).at(type), r);
            if (text.empty()) continue;
            replace_all(text, "{player}", name);
            replace_all(text, "{team}", w.L.team(team).name);
            replace_all(text, "{city}", w.L.team(team).city);
            replace_all(text, "{streak}", std::to_string(c.streak));
            w.social.fanLines.push_back({w.today, team, type, cause, text, by});
            base[type] = b.sat.at(type);
            k["fan_lines"] += 1;
            if (std::abs(by) < num(V, "notable", 4.0)) k["fan_lines_untraced"] += 1; // (never: a line needs a notable move)
            if (std::abs(by) >= num(V, "headline", 8.0)) {
                NewsItem n{w.today, team, "fans", "", w.L.team(team).name + " fans: \"" + text + "\""};
                n.tier = "feed";
                n.why = type + " fans' mood: " + cause;
                w.news.push_back(n);
            }
        }
        trim_lines(w);
    }
    // Monday talk radio for your market
    if (!w.userTeam.empty() && team == w.userTeam) {
        w.social.radio.push_back(talk_radio(w, team));
        const std::size_t keep = static_cast<std::size_t>(num(J.at("radio"), "keep", 40));
        if (w.social.radio.size() > keep) w.social.radio.erase(w.social.radio.begin(), w.social.radio.end() - static_cast<std::ptrdiff_t>(keep));
    }
}

RadioShow talk_radio(const World& w, const std::string& team)
{
    const Json& R = F(w).at("radio");
    RadioShow show;
    show.day = w.today + 1;
    show.team = team;
    const BusinessState& b = w.teams.at(team).business;
    if (b.sat.empty()) return show;
    // the loudest fan types first
    std::vector<std::pair<std::string, double>> loud;
    int past = 0;
    for (const auto& [type, v] : b.sat) {
        const double share = b.mix.count(type) ? b.mix.at(type) : 0.0;
        loud.push_back({type, std::abs(v - 50.0) * (0.5 + share)});
        past += std::abs(v - 50.0) >= num(R, "loudFrom", 15);
    }
    std::stable_sort(loud.begin(), loud.end(), [](const auto& a, const auto& c) { return a.second > c.second; });
    const int calls = std::clamp(static_cast<int>(num(R, "minCalls", 3)) + past, static_cast<int>(num(R, "minCalls", 3)), static_cast<int>(num(R, "maxCalls", 5)));
    // what they talk about: the game, the team's best-known player, the latest decision
    const GameResult* last = nullptr;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) last = &g;
    std::string result = "No game yet";
    if (last) {
        const bool home = last->home == team;
        const int us = home ? last->homeScore : last->awayScore, them = home ? last->awayScore : last->homeScore;
        result = std::string(us > them ? "Won " : us < them ? "Lost " : "Tied ") + std::to_string(us) + "-" + std::to_string(them) + (home ? " against " : " at ") + w.L.team(home ? last->away : last->home).name;
    }
    std::string star;
    double best = -1;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (const double pp = public_profile(w, *p); pp > best) { best = pp; star = p->name(); }
    std::string decision = decision_line(w, team);
    if (decision.empty()) decision = R.value("noDecision", std::string("standing pat"));
    Rng r = w.rng("talk-radio/" + team);
    const char* topics[] = {"game", "player", "decision"};
    for (int i = 0; i < calls && !loud.empty(); ++i) {
        const std::string type = loud[static_cast<std::size_t>(i) % loud.size()].first;
        const double sat = b.sat.at(type);
        const std::string mood = sat >= num(R, "happy", 60) ? "happy" : sat <= num(R, "angry", 40) ? "angry" : "mixed";
        std::string text = pick(R.at(topics[i % 3]).at(mood), r);
        replace_all(text, "{result}", result);
        replace_all(text, "{player}", star);
        replace_all(text, "{decision}", decision);
        std::string who = R.at("callers").value(type, std::string("a caller"));
        if (!who.empty()) who[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(who[0])));
        show.calls.push_back({type, who + ": \"" + text + "\""});
    }
    return show;
}

std::vector<const FanLine*> fan_lines(const World& w, const std::string& team, std::size_t max)
{
    std::vector<const FanLine*> out;
    for (auto it = w.social.fanLines.rbegin(); it != w.social.fanLines.rend() && out.size() < max; ++it)
        if (team.empty() || it->team == team) out.push_back(&*it);
    return out;
}

const RadioShow* latest_radio(const World& w, const std::string& team)
{
    for (auto it = w.social.radio.rbegin(); it != w.social.radio.rend(); ++it)
        if (it->team == team) return &*it;
    return nullptr;
}

// ---------------------------------------------------------------- #122

void community_week(World& w, const std::string& team)
{
    const Json& C = F(w).at("community");
    Rng r = w.rng("community/" + team);
    for (Player* p : w.on_team(team, Status::Roster)) {
        const std::string lv = morale_level(w, p->id).value("id", std::string(""));
        if (lv != "happy" && lv != "content") continue;
        const double mult = std::clamp(1.0 + num(C, "traitPer", 0.12) * (std::max(trait(w, *p, "loyalty"), trait(w, *p, "media")) - 10), num(C, "traitMin", 0.3), num(C, "traitMax", 2.2));
        if (r.chance(num(C, "chance", 0.005) * mult)) community_event(w, team, p->id);
    }
}

void community_event(World& w, const std::string& team, const std::string& playerId, const std::string& kind)
{
    const Player* p = w.player(playerId);
    if (!p || !w.teams.count(team)) return;
    const Json& C = F(w).at("community");
    const Json& K = C.at("kinds");
    std::string k = kind;
    if (k.empty() || !K.contains(k)) {
        std::vector<std::string> kinds;
        for (auto it = K.begin(); it != K.end(); ++it) kinds.push_back(it.key());
        Rng r = w.rng("community-kind/" + playerId + "/" + std::to_string(w.social.community.size()));
        k = kinds[static_cast<std::size_t>(r.below(static_cast<int>(kinds.size())))];
    }
    const std::string text = p->name() + " held " + K.at(k).get<std::string>();
    w.social.community.push_back({w.today, w.year.season, team, playerId, k, text});
    const std::size_t keep = static_cast<std::size_t>(num(C, "keep", 1000));
    if (w.social.community.size() > keep * 2) w.social.community.erase(w.social.community.begin(), w.social.community.end() - static_cast<std::ptrdiff_t>(keep));
    NewsItem n{w.today, team, "community", playerId, text + " (" + w.L.team(team).name + ")"};
    n.tier = "feed";
    w.news.push_back(n);
    w.social.goodwillSeason[playerId] = w.year.season;
    w.social.soak["community_player"] += 1;
    // the #56 post carries it (a star's lifts fan confidence through #56's rule)
    PostSpec s{playerId, team, "community", k};
    s.force = true;
    s.tone = "positive";
    make_post(w, s);
}

std::string community_programme_choice(const World& w, const std::string& team)
{
    auto it = w.social.programme.find(team);
    return it == w.social.programme.end() ? "staff" : it->second;
}

std::string set_community_programme(World& w, const std::string& team, const std::string& choice)
{
    if (!w.teams.count(team)) return "unknown team " + team;
    if (choice != "run" && choice != "skip" && choice != "staff") return "the community programme is run, skip or staff";
    w.social.programme[team] = choice;
    return "";
}

bool staff_would_run_programme(const World& w, const std::string& team)
{
    const Json& P = F(w).at("community").at("programme");
    const TeamFile& tf = w.teams.at(team);
    const auto& mix = tf.business.mix;
    const double share = (mix.count("family") ? mix.at("family") : 0.0) + (mix.count("core") ? mix.at("core") : 0.0);
    const auto motive = tf.owner.scales.find("motive");
    const int m = motive == tf.owner.scales.end() ? 10 : motive->second;
    return share >= num(P, "aiFanShare", 0.48) || m <= num(P, "aiPrideMotive", 6);
}

std::vector<const CommunityEvent*> community_events(const World& w, const std::string& team, int season)
{
    std::vector<const CommunityEvent*> out;
    for (const auto& e : w.social.community)
        if (e.season == season && (team.empty() || e.team == team)) out.push_back(&e);
    return out;
}

double goodwill(const World& w, const std::string& playerId)
{
    const Json& C = F(w).at("community");
    auto it = w.social.goodwillSeason.find(playerId);
    if (it == w.social.goodwillSeason.end()) return 0.0;
    return w.year.season - it->second < num(C, "goodwillSeasons", 2) ? num(C, "goodwill", 0.3) : 0.0;
}

double community_identity_fit(const World& w, const std::string& team)
{
    const Json& I = F(w).at("community").at("identity");
    bool programme = false;
    int players = 0;
    for (const auto* e : community_events(w, team, w.year.season)) {
        if (e->playerId.empty()) programme = true;
        else ++players;
    }
    return std::min(1.0, num(I, "base", 0.2) + (programme ? num(I, "programme", 0.2) : 0.0) + num(I, "perEvent", 0.05) * players);
}

} // namespace fmgmt
