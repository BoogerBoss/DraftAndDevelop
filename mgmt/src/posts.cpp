// #56 Players' posts (posts.h).
#include "footballmgmt/posts.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/business.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/discipline.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/news.h"
#include "footballmgmt/relations.h"

namespace fmgmt {

namespace {

const Json& P(const World& w) { return w.dir.cached("story/posts.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
int trait(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}
std::string level(const World& w, const std::string& id) { return morale_level(w, id).value("id", std::string("content")); }
bool unhappy(const std::string& lv) { return lv == "unhappy" || lv == "checked_out"; }
bool against(const std::string& tone) { return tone == "cryptic" || tone == "negative"; }

std::string nick(const World& w, const std::string& team) { return team.empty() ? "" : w.L.team(team).name; }
std::string city(const World& w, const std::string& team) { return team.empty() ? "" : w.L.team(team).city; }
std::string person_name(const World& w, const std::string& id)
{
    if (const Player* p = w.player(id)) return p->name();
    for (const auto& st : w.st.staff)
        if (st.id == id) return st.name();
    return "";
}

void replace_all(std::string& s, const std::string& from, const std::string& to)
{
    for (std::size_t at = s.find(from); at != std::string::npos; at = s.find(from, at + to.size())) s.replace(at, from.size(), to);
}

// The words for a trigger and tone: one of its templates (seeded), skipping those whose tokens have nothing to name.
std::string words(const World& w, const PostSpec& s, const std::string& tone, Rng& r)
{
    const Json& T = P(w).at("text");
    if (!T.contains(s.trigger) || !T.at(s.trigger).contains(tone)) return "";
    std::vector<std::string> can;
    for (const auto& x : T.at(s.trigger).at(tone)) {
        const std::string t = x.get<std::string>();
        if (s.about.empty() && (t.find("{friend}") != std::string::npos || t.find("{new}") != std::string::npos)) continue;
        if (s.old.empty() && t.find("{old}") != std::string::npos) continue;
        can.push_back(t);
    }
    if (can.empty()) return "";
    std::string t = can[static_cast<std::size_t>(r.below(static_cast<int>(can.size())))];
    const std::string who = person_name(w, s.about);
    replace_all(t, "{friend}", who);
    replace_all(t, "{new}", who);
    replace_all(t, "{old}", city(w, s.old));
    replace_all(t, "{team}", nick(w, s.team));
    replace_all(t, "{city}", city(w, s.team));
    return t;
}

// The tone from his morale, ego and ties (Q2); "" = he stays quiet.
std::string tone_for(const World& w, const Player& p, const PostSpec& s)
{
    const Json& J = P(w);
    const std::string lv = level(w, p.id);
    std::string tone = lv == "happy" || lv == "content" ? "positive" : lv == "unsettled" ? "neutral" : "";
    if (unhappy(lv) && trait(w, p, "media") >= num(J, "crypticMedia", 12)) tone = "cryptic";
    if ((s.trigger == "traded" || s.trigger == "cut") && unhappy(lv) && trait(w, p, "ego") >= num(J, "negativeEgo", 14)) tone = "negative";
    if (s.trigger == "friend_moved" && !s.old.empty() && tie_score(w, p.id, decision_maker(w, s.old)) <= num(J, "badTie", -15)) tone = "cryptic";
    if (s.trigger == "benched") tone = lv == "happy" ? "" : lv == "content" || lv == "unsettled" ? "neutral" : tone;
    if (s.trigger == "fine_complaint") tone = "negative";
    return tone;
}

void hint(World& w, const Player& p, const std::string& team, const Post& post)
{
    // #63: a cryptic or negative post is a public hint, "the player's camp" as the source
    const std::size_t before = w.rumours.size();
    add_rumour(w, team, p.id, "cryptic_post", num(P(w), "hintChance", 0.35), p.name() + ": a " + post.tone + " post after " + post.cause);
    if (w.rumours.size() > before) w.rumours.back().source = "player";
    w.social.soak["hints"] += 1;
}

void infraction(World& w, const Player& p, const std::string& team)
{
    // Q6 Locked down: a post against the team is an infraction on #107's code, its "social_post" row: a case like any
    // other (the code's fine and benching by offence number, your decision card, the "fined" mood reason). The fine is
    // logged with the "social_media" tag and stays internal (no incident for the media, no complaint post).
    discipline_infraction(w, team, p.id, "social_post", "a post against the team");
    w.social.soak["infractions"] += 1;
}

void trim(World& w)
{
    const std::size_t keep = static_cast<std::size_t>(num(P(w), "keep", 3000));
    if (w.social.posts.size() > keep * 2) w.social.posts.erase(w.social.posts.begin(), w.social.posts.end() - static_cast<std::ptrdiff_t>(keep));
}

const Json& line_json(const World& w, const std::string& team)
{
    const Json& L = P(w).at("lines");
    const std::string id = social_line(w, team);
    return L.contains(id) ? L.at(id) : L.at("careful");
}

std::string best_friend_on(const World& w, const std::string& id, const std::string& team)
{
    for (const auto& n : notable_ties(w, id)) // strongest first
        if (n.score >= num(P(w), "friendTie", 15))
            if (const Player* o = w.player(n.other); o && o->teamId == team && o->status == Status::Roster) return o->id;
    return "";
}

// A moved player's friends on his old team say goodbye (at most friendsMax).
void farewells(World& w, const std::string& movedId, const std::string& oldTeam, const std::string& cause)
{
    int n = 0;
    for (const auto& t : notable_ties(w, movedId)) {
        if (n >= static_cast<int>(num(P(w), "friendsMax", 2))) break;
        const Player* o = w.player(t.other);
        if (!o || o->teamId != oldTeam || o->status != Status::Roster) continue;
        if (tie_score(w, o->id, movedId) < num(P(w), "friendTie", 15)) continue;
        PostSpec s{o->id, oldTeam, "friend_moved", cause, movedId, oldTeam};
        if (make_post(w, s)) ++n;
    }
}

// A big newcomer: a friend already there (or a captain) welcomes him.
void welcome(World& w, const std::string& newId, const std::string& team, const std::string& cause)
{
    const Player* p = w.player(newId);
    if (!p || public_profile(w, *p) < num(P(w), "starProfile", 8)) return;
    std::string by;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->id != newId && tie_score(w, q->id, newId) >= num(P(w), "friendTie", 15)) { by = q->id; break; }
    if (by.empty())
        for (const auto& c : w.teams.at(team).locker.captains)
            if (c != newId) { by = c; break; }
    if (by.empty()) return;
    PostSpec s{by, team, "welcome", cause, newId};
    make_post(w, s);
}

} // namespace

std::string social_line(const World& w, const std::string& team)
{
    auto it = w.social.line.find(team);
    return it == w.social.line.end() ? "careful" : it->second;
}

std::string social_line_label(const World& w, const std::string& line)
{
    const Json& L = P(w).at("lines");
    return L.contains(line) ? L.at(line).value("label", line) : line;
}

std::string set_social_line(World& w, const std::string& team, const std::string& line)
{
    if (!w.teams.count(team)) return "unknown team " + team;
    if (!P(w).at("lines").contains(line)) return "the social media line is open, careful or locked";
    if (w.regular_or_playoffs()) return "the code of conduct is set before the season (it is announced at camp)";
    // #107: the line is part of the team's code of conduct, fixed once the code is announced at camp
    if (auto it = w.discipline.codes.find(team); it != w.discipline.codes.end() && it->second.announced && it->second.season == w.year.season)
        return "the code was announced at camp: it stays fixed for the season";
    w.social.line[team] = line;
    return "";
}

void fan_nudge(World& w, const std::string& team, double by)
{
    if (by == 0 || !w.teams.count(team)) return;
    TeamFile& tf = w.teams.at(team);
    if (business_layer(w) == "off") {
        auto& a = tf.approval;
        a["fans"] = std::clamp((a.count("fans") ? a["fans"] : 50.0) + by, 0.0, 100.0);
    } else {
        for (auto& [k, v] : tf.business.sat) v = std::clamp(v + by, 0.0, 100.0);
        tf.business.confidence = std::clamp(tf.business.confidence + by, 0.0, 100.0);
    }
    w.social.soak["post_fan_abs"] += std::abs(by);
}

const Post* make_post(World& w, const PostSpec& s)
{
    Player* p = w.player(s.playerId);
    if (!p || s.team.empty() || !w.teams.count(s.team)) return nullptr;
    const Json& J = P(w);
    Rng r = w.rng("post/" + s.playerId + "/" + s.trigger + "/" + s.cause + "/" + s.about + "/" + std::to_string(w.social.posts.size()));
    std::string tone = s.tone.empty() ? tone_for(w, *p, s) : s.tone;
    if (tone.empty()) return nullptr;
    // a trigger without words for his tone: a cryptic one tries negative; otherwise he stays quiet
    std::string text = words(w, s, tone, r);
    if (text.empty() && tone == "cryptic") { tone = "negative"; text = words(w, s, tone, r); }
    if (text.empty()) return nullptr;
    if (!s.force) {
        const Json& C = J.at("chance");
        const double media = std::clamp(1.0 + num(J, "mediaPer", 0.12) * (trait(w, *p, "media") - 10), num(J, "mediaMin", 0.15), num(J, "mediaMax", 2.2));
        double odds = num(C, s.trigger.c_str(), 0.2) * media;
        if (tone == "cryptic") odds *= num(line_json(w, s.team), "crypticMult", 1.0);
        if (!r.chance(odds)) return nullptr;
    }
    const bool onTeam = p->teamId == s.team;
    const bool star = public_profile(w, *p) >= num(J, "starProfile", 8);
    Post post;
    post.day = w.today;
    post.team = s.team;
    post.playerId = p->id;
    post.trigger = s.trigger;
    post.tone = tone;
    post.text = text;
    post.cause = s.cause.empty() ? s.trigger : s.cause;
    post.about = s.about;
    post.major = s.trigger == "break" || (star && (s.trigger == "signed" || s.trigger == "traded" || s.trigger == "cut" || s.trigger == "extended" || s.trigger == "drafted"));
    w.social.posts.push_back(post);
    // the soak (#56 checks): rate in season, the negative share, every negative post traced to its reason
    auto& k = w.social.soak;
    k["posts"] += 1;
    k["post_" + s.trigger] += 1;
    if (w.regular_or_playoffs()) {
        k["posts_in_season"] += 1;
        if (against(tone)) k["neg_in_season"] += 1;
    }
    if (against(tone) && s.cause.empty()) k["neg_untraced"] += 1;
    // the headlines: #6 breaks and big-name moves (#55's reporters pick them up when they are built)
    if (post.major) {
        NewsItem n{w.today, s.team, "post", p->id, p->name() + ": \"" + text + "\""};
        n.tier = "headline";
        n.why = "a post after " + post.cause;
        w.news.push_back(n);
    }
    // Part B: small effects through existing channels (a #6 break carries only #6's effects)
    const Json& line = line_json(w, s.team);
    if (against(tone) && onTeam) {
        if (s.trigger != "break") hint(w, *p, s.team, post);
        if (social_line(w, s.team) == "locked") infraction(w, *p, s.team);
        if (star && s.trigger != "break") {
            const double gw = goodwill(w, p->id); // #122: fans remember his community work
            fan_nudge(w, s.team, -num(J, "starFans", 0.3) * (1.0 - gw));
            k["goodwill_saved"] += num(J, "starFans", 0.3) * gw;
        }
    }
    if (tone == "positive") {
        if (!s.about.empty() && s.about != p->id && s.trigger != "friend_fa") tie_reason(w, s.about, p->id, "praised", num(J, "praiseTie", 4), p->name() + " praised him publicly", {}, 1);
        if (star && onTeam) fan_nudge(w, s.team, num(J, "starFans", 0.3) * num(line, "buzz", 1.0));
    }
    trim(w);
    return &w.social.posts.back();
}

void posts_daily(World& w)
{
    const Json& J = P(w);
    std::vector<std::string> forms;
    for (const auto& f : J.at("breakForms")) forms.push_back(f.get<std::string>());
    // read the day's transactions (a copy of each: posts can log an infraction, which grows the log)
    for (; w.social.logCursor < w.log.size(); ++w.social.logCursor) {
        const Transaction t = w.log[w.social.logCursor];
        if (t.day < w.today - 1 || t.playerId.empty() || t.teamId.empty()) continue; // only fresh news (not a new league's history)
        const std::string& k = t.kind;
        const std::string id = t.playerId;
        if (k == "sign" || k == "claim") {
            make_post(w, {id, t.teamId, "signed", k});
            welcome(w, id, t.teamId, k);
        } else if (k == "draft") make_post(w, {id, t.teamId, "drafted", k});
        else if (k == "trade_acquire") {
            make_post(w, {id, t.teamId, "traded", k, "", t.otherTeamId});
            if (!t.otherTeamId.empty()) farewells(w, id, t.otherTeamId, "a friend traded");
            welcome(w, id, t.teamId, k);
        } else if (k == "release" || k == "waive") {
            make_post(w, {id, t.teamId, "cut", k, "", t.teamId});
            farewells(w, id, t.teamId, "a friend cut");
        } else if (k == "extension" || k == "core_extension" || k == "room_extension" || k == "tag_extension") make_post(w, {id, t.teamId, "extended", k});
        else if (k == "pro_bowl" || k == "all_league") make_post(w, {id, t.teamId, "award", k});
        else if (k == "activate") make_post(w, {id, t.teamId, "returned", k});
        else if (k == "break_major" || k == "break_extreme") {
            // Q3: a #6 public break is the post (one public face, no second system)
            if (std::find(forms.begin(), forms.end(), t.detail) != forms.end()) {
                PostSpec s{id, t.teamId, "break", t.detail};
                s.force = true;
                s.tone = "negative";
                make_post(w, s);
            }
        } else if (k == "conduct_fine" && t.detail.rfind("social_media", 0) != 0) {
            // #107: fines stay internal unless a high-ego player complains publicly
            if (const Player* p = w.player(id); p && trait(w, *p, "ego") >= num(J, "complainEgo", 15)) make_post(w, {id, t.teamId, "fine_complaint", "a team fine"});
        }
    }
    // each Monday: a free agent's friends call him home (one each a season; the tie already raises his interest, #5)
    if (weekday(w.today) != 1) return;
    for (const Player& fa : w.st.players) {
        if (fa.status != Status::FreeAgent || fa.yearsPro < 1) continue;
        for (const auto& t : notable_ties(w, fa.id)) {
            const Player* o = w.player(t.other);
            if (!o || o->teamId.empty() || o->status != Status::Roster) continue;
            if (tie_score(w, o->id, fa.id) < num(J, "friendTie", 15)) continue;
            const std::string key = o->id + "|" + fa.id + "|" + std::to_string(w.year.season);
            if (w.social.friendCalls.count(key)) continue;
            if (make_post(w, {o->id, o->teamId, "friend_fa", "a friend in free agency", fa.id})) w.social.friendCalls.insert(key);
        }
    }
}

void posts_week(World& w, const std::string& team)
{
    const Json& J = P(w);
    w.social.soak["team_weeks"] += 1;
    // a big win: up to two players celebrate (naming a friend on the team when he has one)
    const GameResult* last = nullptr;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) last = &g;
    if (last) {
        const int us = last->home == team ? last->homeScore : last->awayScore, them = last->home == team ? last->awayScore : last->homeScore;
        if (us - them >= num(J, "bigWinMargin", 14)) {
            int n = 0;
            for (Player* p : w.on_team(team, Status::Roster)) {
                if (n >= 2) break;
                if (make_post(w, {p->id, team, "big_win", "a " + std::to_string(us) + "-" + std::to_string(them) + " win", best_friend_on(w, p->id, team)})) ++n;
            }
        }
    }
    // role changes, as the week's playing time left them (mood_week ran before)
    for (Player* p : w.on_team(team, Status::Roster)) {
        std::string now;
        for (const auto& m : w.files.at(p->id).mood)
            if (m.day == w.today && (m.kind == "starting" || m.kind == "benched")) now = m.kind == "starting" ? "starter" : "benched";
        auto it = w.social.role.find(p->id);
        const bool seen = it != w.social.role.end();
        const std::string before = seen ? it->second : "";
        if (seen && now == "starter" && before != "starter") make_post(w, {p->id, team, "promoted", "a new starting job"});
        if (seen && now == "benched" && before != "benched") make_post(w, {p->id, team, "benched", "a benching"});
        w.social.role[p->id] = now;
    }
    // Q6: the line's standing reasons (#107 point 5): Locked down chafes high-media and high-ego players; Open pleases
    // high-media ones
    const std::string line = social_line(w, team);
    const int chafe = static_cast<int>(num(J, "chafeTrait", 14));
    for (Player* p : w.on_team(team, Status::Roster)) {
        if (line == "locked" && (trait(w, *p, "media") >= chafe || trait(w, *p, "ego") >= chafe)) add_mood_reason(w, p->id, "social_line_locked", "the social media line");
        if (line == "open" && trait(w, *p, "media") >= chafe) add_mood_reason(w, p->id, "social_line_open", "the social media line");
    }
}

void posts_season_end(World& w)
{
    const Bracket& b = w.season.bracket;
    std::set<std::string> inPlayoffs;
    for (const auto& r : b.rounds)
        for (const auto& g : r.games) { inPlayoffs.insert(g.home); inPlayoffs.insert(g.away); }
    for (const auto& team : inPlayoffs) {
        if (team.empty() || !w.teams.count(team)) continue;
        const bool champ = team == b.champion;
        for (Player* p : w.on_team(team, Status::Roster)) make_post(w, {p->id, team, champ ? "champion" : "playoff_exit", champ ? "the title" : "a playoff exit"});
    }
}

std::vector<const Post*> posts_feed(const World& w, const std::string& team, std::size_t max)
{
    std::vector<const Post*> out;
    for (auto it = w.social.posts.rbegin(); it != w.social.posts.rend() && out.size() < max; ++it)
        if (team.empty() || it->team == team) out.push_back(&*it);
    return out;
}

std::vector<const Post*> player_posts(const World& w, const std::string& playerId, std::size_t max)
{
    std::vector<const Post*> out;
    for (auto it = w.social.posts.rbegin(); it != w.social.posts.rend() && out.size() < max; ++it)
        if (it->playerId == playerId) out.push_back(&*it);
    return out;
}

} // namespace fmgmt
