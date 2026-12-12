#include "footballmgmt/story.h"
#include "footballmgmt/room.h"
#include "footballmgmt/escalation.h"
#include "footballmgmt/news.h"
#include "footballmgmt/av_soak.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mood.h"

namespace fmgmt {

namespace {

const Json& S(const World& w) { return w.storyData; }

double trait_of(const World& w, const Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }

std::string tname(const World& w, const std::string& id) { return id.empty() ? std::string("The league") : w.L.team(id).fullName; }
std::string pname(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    return p ? p->name() + " (" + p->position + ")" : id;
}

bool in_cast(const World& w, const std::string& id) { return std::find(w.cast.begin(), w.cast.end(), id) != w.cast.end(); }

void approval_add(World& w, const std::string& team, const std::string& group, double by)
{
    if (by == 0 || !w.teams.count(team)) return;
    if (group == "media") { media_reason(w, team, by, "A story in the news"); return; } // #41: media is fading reasons
    auto& a = w.teams.at(team).approval;
    a[group] = std::clamp((a.count(group) ? a[group] : 50.0) + by, 0.0, 100.0);
}

// a team's streak: + wins, - losses, over its latest results
int streak(const World& w, const std::string& team)
{
    int s = 0;
    for (auto it = w.season.results.rbegin(); it != w.season.results.rend(); ++it) {
        if (it->home != team && it->away != team) continue;
        const int m = it->home == team ? it->homeScore : it->awayScore, o = it->home == team ? it->awayScore : it->homeScore;
        const int r = m > o ? 1 : m < o ? -1 : 0;
        if (r == 0 || (s != 0 && (r > 0) != (s > 0))) break;
        s += r;
    }
    return s;
}

const Staff* head_coach(const World& w, const std::string& team)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Head coach") return &s;
    return nullptr;
}

// Records an event; a major one respects the pacing and may come with a decision card (the AI answers).
bool fire(World& w, const std::string& team, const std::string& kind, const std::string& cause, const std::vector<std::string>& people)
{
    const Json& E = S(w).at("events").at(kind);
    const bool major = E.value("major", false);
    if (major) {
        const Json& set = S(w).at("settings");
        const int pacing = std::clamp(set.value("pacing", 3), 1, 5);
        const int cooldown = 7 * set.at("cooldownWeeks")[static_cast<std::size_t>(pacing - 1)].get<int>();
        auto it = w.lastMajorDay.find(team);
        if (it != w.lastMajorDay.end() && w.today - it->second < cooldown) return false;
        w.lastMajorDay[team] = w.today;
    }
    StoryEvent ev;
    ev.day = w.today;
    ev.team = team;
    ev.kind = kind;
    ev.cause = cause;
    ev.people = people;
    ev.major = major;
    approval_add(w, team, "media", E.value("media", 0.0));
    approval_add(w, team, "fans", E.value("fans", 0.0));
    approval_add(w, team, "owner", E.value("owner", 0.0));
    if (E.contains("buyIn")) buy_in_event(w, team, E.value("buyIn", 0.0), cause); // #87: on every player's tie with you
    // a decision card: the AI picks the response that best protects buy-in, then media
    if (S(w).at("cards").contains(kind)) {
        const Json* best = nullptr;
        for (const auto& c : S(w).at("cards").at(kind))
            if (!best || c.value("buyIn", 0.0) + 0.5 * c.value("media", 0.0) > best->value("buyIn", 0.0) + 0.5 * best->value("media", 0.0)) best = &c;
        ev.card = kind;
        ev.choice = best->at("id").get<std::string>();
        if (!people.empty() && best->value("mood", 0.0) != 0) add_mood_reason(w, people.front(), best->value("mood", 0.0) > 0 ? "meeting" : "called_out", best->value("label", std::string("")), std::abs(best->value("mood", 0.0)));
        buy_in_event(w, team, best->value("buyIn", 0.0), best->value("label", std::string(""))); // #87
        approval_add(w, team, "media", best->value("media", 0.0));
    }
    w.stories.push_back(ev);
    w.news.push_back({w.today, team, "story", people.empty() ? "" : people.front(),
                      (people.empty() ? tname(w, team) : pname(w, people.front()) + ", " + tname(w, team)) + ": " + E.value("label", kind) + " (" + cause + ")"});
    return true;
}

} // namespace

double boiling_point(const World& w, const Player& p)
{
    const Json& B = S(w).at("boiling");
    double bad = 0;
    auto f = w.files.find(p.id);
    if (f != w.files.end())
        for (const auto& r : f->second.mood) bad += std::min(0.0, reason_now(w, r)) * (1.0 - r.vented); // #6: vented grievances count less
    const double low = std::max(0.0, 10 - trait_of(w, p, "resilience")) + std::max(0.0, 10 - trait_of(w, p, "professionalism"));
    return -bad * (1.0 + B.value("lowTraits", 0.06) * low);
}

void story_cast_refresh(World& w)
{
    std::vector<std::pair<double, std::string>> s;
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || p.status != Status::Roster) continue;
        const auto f = w.files.find(p.id);
        // AV8 (#10 section 4): the core cast on public profile, never true ratings
        double score = public_profile(w, p) + (f != w.files.end() ? (f->second.tradeRequested ? 15 : 0) + (f->second.holdoutUntil >= 0 ? 10 : 0) : 0.0);
        s.push_back({score, p.id});
    }
    std::sort(s.rbegin(), s.rend());
    w.cast.clear();
    for (std::size_t i = 0; i < s.size() && static_cast<int>(i) < S(w).at("cast").value("size", 10); ++i) w.cast.push_back(s[i].second);
}

void press_conference(World& w, const std::string& team, const std::string& moment, const std::string& playerId, const std::string& opponent)
{
    const Json& P = S(w).at("press");
    Rng r = w.rng("press/" + team + "/" + moment);
    const Staff* hc = head_coach(w, team);
    std::string tone = "humble";
    if (hc && hc->personality.size() >= 9) {
        const double ego = hc->personality[static_cast<std::size_t>(w.pd.trait("ego"))], prof = hc->personality[static_cast<std::size_t>(w.pd.trait("professionalism"))],
                     media = hc->personality[static_cast<std::size_t>(w.pd.trait("media"))];
        tone = ego >= 14 ? (r.chance(0.5) ? "fiery" : "confident") : media <= 7 ? "deflecting" : prof >= 13 ? "humble" : "confident";
    }
    PressConference pc;
    pc.day = w.today;
    pc.team = team;
    pc.moment = moment;
    pc.tone = tone;
    pc.playerId = playerId;
    pc.opponent = opponent;
    const int nq = r.range(P.at("questions")[0].get<int>(), P.at("questions")[1].get<int>());
    const std::vector<std::string> pool = {"What happened out there?", "Where does this leave the season?", "Is the locker room behind you?",
                                           "What did you see from " + (playerId.empty() ? std::string("your quarterback") : pname(w, playerId)) + "?",
                                           opponent.empty() ? std::string("What's next?") : "What do you make of " + tname(w, opponent) + "?"};
    for (int i = 0; i < nq; ++i) pc.questions.push_back(pool[static_cast<std::size_t>((r.below(static_cast<int>(pool.size())) + i) % static_cast<int>(pool.size()))]);
    const Json& T = P.at("tones").at(tone);
    approval_add(w, team, "media", T.value("media", 0.0));
    if (!playerId.empty() && T.value("mood", 0.0) != 0) add_mood_reason(w, playerId, "meeting", "named at the press conference", T.value("mood", 0.0));
    if (!opponent.empty() && T.value("rivalry", 0.0) > 0) {
        const std::string k = team < opponent ? team + "|" + opponent : opponent + "|" + team;
        w.rivalries[k] = std::min(100.0, w.rivalries[k] + T.value("rivalry", 0.0));
    }
    w.pressers.push_back(pc);
}

bool story_fire(World& w, const std::string& team, const std::string& kind, const std::string& cause, const std::vector<std::string>& people) { return fire(w, team, kind, cause, people); }

void story_week(World& w, int week)
{
    const Json& E = S(w).at("events");
    const Json& set = S(w).at("settings");
    const double pm = set.at("personalityMult").value(set.value("personality", std::string("steady")), 1.0);
    const double castW = S(w).at("cast").value("castWeight", 2.0);
    // new transactions that are stories in themselves (trade requests, holdouts, star extensions)
    for (; w.storyLogCursor < w.log.size(); ++w.storyLogCursor) {
        const Transaction& t = w.log[w.storyLogCursor];
        if (t.kind == "trade_request") fire(w, t.teamId, "trade_request", "unhappy for weeks: " + t.detail, {t.playerId});
        else if (t.kind == "holdout" || t.kind == "hold_in") fire(w, t.teamId, "holdout", t.detail, {t.playerId});
        else if ((t.kind == "extension" || t.kind == "core_extension") && w.player(t.playerId) && w.player(t.playerId)->overall >= E.at("star_extension").value("minOverall", 85)) {
            fire(w, t.teamId, "star_extension", t.detail, {t.playerId});
            press_conference(w, t.teamId, "a star's new contract", t.playerId, "");
        }
    }
    for (const auto& tm : w.L.teams) {
        const std::string team = tm.id;
        Rng r = w.rng("story/" + team + "/" + std::to_string(week));
        // #6: good events, breaks in three tiers (venting, a cool-off in odds), causes, the holdout ladder
        escalation_week(w, team, pm);
        // streaks and the hot seat
        const int st = streak(w, team);
        if (st <= -E.at("hot_seat").value("streak", 3) && r.chance(E.at("hot_seat").value("chance", 0.5) * pm)) {
            const Staff* hc = head_coach(w, team);
            // the story names the head coach, so his page can show "On the hot seat" (audit F9: it named nobody)
            fire(w, team, "hot_seat", std::to_string(-st) + " losses in a row", hc ? std::vector<std::string>{hc->id} : std::vector<std::string>{});
        }
        if (st >= E.at("streak").value("streak", 4) && r.chance(E.at("streak").value("chance", 0.6) * pm)) fire(w, team, "streak", std::to_string(st) + " wins in a row", {});
        // contract years: a cast-weighted star playing for his next deal
        for (const Player* p : w.on_team(team, Status::Roster)) {
            auto c = w.contracts.find(p->id);
            if (c == w.contracts.end() || c->second.last_real_season() != cap_season(w) || p->overall < 85) continue;
            if (r.chance(E.at("contract_year").value("chance", 0.15) * pm * (in_cast(w, p->id) ? castW : 1.0) / 17.0)) fire(w, team, "contract_year", "the final year of his deal", {p->id});
        }
    }
    // this week's games: blowouts make stories and press conferences; the recap
    WeekRecap rec;
    rec.season = w.year.season;
    rec.week = week;
    std::vector<const GameResult*> games;
    for (const auto& g : w.season.results)
        if (g.week == week) games.push_back(&g);
    std::sort(games.begin(), games.end(), [](const GameResult* a, const GameResult* b) { return std::abs(a->homeScore - a->awayScore) > std::abs(b->homeScore - b->awayScore); });
    for (const GameResult* g : games) {
        const int margin = std::abs(g->homeScore - g->awayScore);
        const std::string loser = g->homeScore < g->awayScore ? g->home : g->away, winner = loser == g->home ? g->away : g->home;
        if (margin >= E.at("blowout_loss").value("margin", 28)) {
            fire(w, loser, "blowout_loss", "lost by " + std::to_string(margin) + " to " + tname(w, winner), {});
            press_conference(w, loser, "a blowout loss", "", winner);
        }
    }
    for (std::size_t i = 0; i < games.size() && static_cast<int>(i) < S(w).at("news").value("recapGames", 3); ++i) {
        const GameResult* g = games[i];
        rec.lines.push_back(tname(w, g->away) + " " + std::to_string(g->awayScore) + " at " + tname(w, g->home) + " " + std::to_string(g->homeScore));
    }
    // the closest game
    if (!games.empty()) {
        const GameResult* close = *std::min_element(games.begin(), games.end(), [](const GameResult* a, const GameResult* b) { return std::abs(a->homeScore - a->awayScore) < std::abs(b->homeScore - b->awayScore); });
        rec.lines.push_back("Closest: " + tname(w, close->away) + " " + std::to_string(close->awayScore) + " at " + tname(w, close->home) + " " + std::to_string(close->homeScore));
    }
    w.recaps.push_back(rec);
}

void story_playoffs(World& w)
{
    const auto& b = w.season.bracket;
    for (const auto& round : b.rounds)
        for (const auto& g : round.games) {
            const std::string loser = g.homeScore < g.awayScore ? g.home : g.away, winner = loser == g.home ? g.away : g.home;
            press_conference(w, loser, "a playoff exit", "", winner);
            press_conference(w, winner, "a playoff win", "", loser);
        }
}

void news_scan(World& w)
{
    // AV8 (#10 section 4): newsworthiness = public profile x move size (never true ratings); headline / feed / log;
    // small log-only moves of a day roll up into one feed line
    const Json& N = S(w).at("news");
    const Json& K = N.at("kinds");
    std::map<int, std::map<std::string, int>> rolled; // day -> kind -> count
    for (; w.newsLogCursor < w.log.size(); ++w.newsLogCursor) {
        const Transaction& t = w.log[w.newsLogCursor];
        if (!K.contains(t.kind)) continue;
        const Player* p = t.playerId.empty() ? nullptr : w.player(t.playerId);
        const double size = K.at(t.kind).get<double>();
        // size 0 = always in the feed (rulings, identities, requests); below 0 = always a headline (a title)
        const double score = (p ? public_profile(w, *p) : 0.0) * size;
        std::string tier = size < 0 ? "headline" : size == 0 ? "feed" : score >= N.value("headlineFrom", 12.0) ? "headline" : score >= N.value("feedFrom", 5.0) ? "feed" : "";
        if (tier.empty()) {
            if (N.contains("rollup") && N.at("rollup").contains(t.kind)) rolled[t.day][t.kind]++;
            continue;
        }
        std::string h;
        const std::string who = p ? pname(w, t.playerId) : "";
        if (t.kind == "sign") h = who + " signs with " + tname(w, t.teamId) + (t.detail.empty() ? "" : " (" + t.detail + ")");
        else if (t.kind == "trade_acquire") h = tname(w, t.teamId) + " acquire " + who + " from " + tname(w, t.otherTeamId);
        else if (t.kind == "extension" || t.kind == "core_extension" || t.kind == "room_extension") h = tname(w, t.teamId) + " extend " + who;
        else if (t.kind == "injury") {
            // as the team published it: the body part, never the true length (#10 section 2)
            const auto f = w.files.find(t.playerId);
            h = who + " hurt" + (f != w.files.end() && !f->second.injuryPart.empty() ? " (" + f->second.injuryPart + ")" : "");
        } else if (t.kind == "release" || t.kind == "waive") h = tname(w, t.teamId) + " release " + who;
        else if (t.kind == "retire") h = who + " retires";
        else if (t.kind == "champion") h = tname(w, t.teamId) + " are champions";
        else if (t.kind == "identity") h = tname(w, t.teamId) + ": " + t.detail;
        else if (t.kind == "agent_switch") h = who + " " + t.detail; // #65: "X switches agents before a big contract: A to B"
        else if (t.kind == "agency_move") h = t.detail;              // #65: an agency hires, loses, starts, folds or merges
        else h = (p ? who + ", " : "") + tname(w, t.teamId) + ": " + (t.detail.empty() ? t.kind : t.detail);
        NewsItem n{t.day, t.teamId, t.kind, t.playerId, h};
        n.tier = tier;
        n.why = t.line;
        w.news.push_back(n);
        if (tier == "headline") av_headline(w, p); // AV9 soak
        if (t.kind == "trade_acquire" && p && public_profile(w, *p) >= S(w).at("press").value("bigTradeProfile", 14.0)) press_conference(w, t.teamId, "a big trade", t.playerId, t.otherTeamId);
    }
    const std::vector<std::string> days = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    for (const auto& [day, kinds] : rolled) {
        std::string line;
        int total = 0;
        for (const auto& [k, c] : kinds) {
            total += c;
            const std::string label = N.at("rollup").at(k).get<std::string>();
            line += (line.empty() ? "" : ", ") + std::to_string(c) + " " + label;
        }
        if (total < N.value("rollupMin", 3)) continue;
        NewsItem n{day, "", "rollup", "", date_label(day) + ": " + line + " around the league"};
        n.tier = "feed";
        w.news.push_back(n);
    }
    const int maxItems = N.value("maxItems", 400);
    if (static_cast<int>(w.news.size()) > maxItems * 2) w.news.erase(w.news.begin(), w.news.end() - maxItems);
}

} // namespace fmgmt
