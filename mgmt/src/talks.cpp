// #88 Talking to players and team meetings (talks.h).
#include "footballmgmt/talks.h"
#include "footballmgmt/tendencies.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/locker.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"

namespace fmgmt {

namespace {

const Json& T(const World& w) { return w.dir.cached("locker/talks.json"); }
double uhash(const std::string& k) { return static_cast<double>(Rng::hash(k) % 100000) / 100000.0; }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
int trait(const World& w, const Player& p, const std::string& k)
{
    const int i = w.pd.trait(k.c_str());
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}
const Staff* staff_in(const World& w, const std::string& team, const char* role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}
int srating(const World& w, const Staff* s, const char* k)
{
    if (!s) return 10;
    const int i = w.sd.rating(k);
    return i >= 0 && static_cast<std::size_t>(i) < s->ratings.size() ? s->ratings[static_cast<std::size_t>(i)] : 10;
}

// did you act against your words lately: shopped him, benched him, broke a promise to him?
bool mismatch(const World& w, const std::string& team, const std::string& id)
{
    const int from = w.today - static_cast<int>(num(T(w), "mismatchDays", 21));
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= from; ++it)
        if (it->playerId == id && it->teamId == team &&
            ((it->kind == "tag" && (it->detail == "For sale" || it->detail == "Listening")) || it->kind == "promise_benched" || it->kind == "promise_broken" ||
             it->kind == "promise_broken_met"))
            return true;
    return false;
}

// did you act for him since `day`: a promise, a new deal, a start he didn't have?
bool acted_since(const World& w, const std::string& team, const std::string& id, int day)
{
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= day; ++it)
        if (it->playerId == id && it->teamId == team && (it->kind == "promise" || it->kind == "extension" || it->kind == "sign" || it->kind == "promise_kept")) return true;
    return false;
}

// earlier talks with the same approach inside the wear window, without action since
int repeats(const World& w, const std::string& team, const std::string& id, const std::string& approach)
{
    int n = 0;
    const int from = w.today - static_cast<int>(num(T(w), "wearDays", 120));
    for (const auto& t : w.oneOnOnes)
        if (!t.open && t.team == team && t.playerId == id && t.approach == approach && t.day >= from && !acted_since(w, team, id, t.day + 1)) ++n;
    return n;
}

std::string first_name(const Player& p) { return p.first; }

std::string fill(std::string s, const Player& p, const std::string& why)
{
    auto sub = [&](const std::string& k, const std::string& v) {
        for (std::size_t i = s.find(k); i != std::string::npos; i = s.find(k, i + v.size())) s.replace(i, k.size(), v);
    };
    sub("{name}", first_name(p));
    sub("{pos}", p.position);
    sub("{why}", why);
    return s;
}

std::string word_for(const World& w, double odds)
{
    for (const auto& b : T(w).at("ladder"))
        if (odds >= b[0].get<double>()) return b[1].get<std::string>();
    return "Likely to backfire";
}

// the staff's read of the odds: good staff at most one ladder step off, poor at most two; never across the middle
double staff_read(const World& w, const std::string& team, const std::string& id, const std::string& approach, double truth)
{
    const int skill = (srating(w, staff_in(w, team, "Head coach"), "relationships") + srating(w, staff_in(w, team, "Position coach"), "influence")) / 2;
    const double maxErr = skill >= 14 ? 0.12 : skill >= 8 ? 0.2 : 0.3;
    const double u = uhash("talkread/" + team + "/" + id + "/" + approach + "/" + std::to_string(w.year.season)) * 2.0 - 1.0;
    double read = truth + u * maxErr;
    if ((truth >= 0.4) != (read >= 0.4)) read = truth >= 0.4 ? 0.41 : 0.39; // never flips across the middle
    return std::clamp(read, 0.0, 1.0);
}

std::string why_line(const World& w, const std::string& situation)
{
    if (situation == "benched") return "the matchup this week, and how the other man has practised";
    if (situation == "contract_year") return "we want to get your deal right, not rushed";
    if (situation == "trade_request") return "where the team is and what we'd need back";
    if (situation == "friend_left") return "the cap made the call for us";
    if (situation == "promise_at_risk") return "the snaps haven't been there, and that's on us to fix";
    if (situation == "plan_behind") return "the winter work your plan asked for isn't there yet"; // #128 phase-1 check-in
    (void)w;
    return "where you fit in the plan this season";
}

} // namespace

// ------------------------------------------------------------------ one-on-ones
std::pair<double, double> talk_odds(const World& w, const std::string& team, const std::string& id, const std::string& approach, const std::string& situation,
                                    const std::string& speaker)
{
    const Json& A = T(w).at("approaches").at(approach);
    const Player* p = w.player(id);
    if (!p) return {0, 0};
    double land = num(A, "base", 0.5), back = num(A, "backfire", 0.1);
    static const Json none = Json::object();
    const Json& tr = A.contains("traits") ? A.at("traits") : none;
    for (auto it = tr.begin(); it != tr.end(); ++it) land += it.value().get<double>() * (trait(w, *p, it.key()) - 10);
    const std::string lvl = morale_level(w, id).at("id").get<std::string>();
    if (A.contains("morale") && A.at("morale").contains(lvl)) {
        const double m = A.at("morale").at(lvl).get<double>();
        land += m;
        if (m < 0) back -= m * 0.5;
    }
    if (const Json& S = T(w).at("situations"); S.contains(situation) && S.at(situation).at("lean").contains(approach)) land += S.at(situation).at("lean").at(approach).get<double>();
    // his tie with the speaker
    const Staff* hc = staff_in(w, team, "Head coach");
    const std::string who = speaker == "coach" && hc ? hc->id : decision_maker(w, team);
    land += num(T(w), "tiePer", 0.15) * tie_score(w, id, who) / 100.0;
    if (speaker == "coach") land += num(T(w), "influencePer", 0.015) * (srating(w, hc, "influence") - 10.5);
    if (approach == "promise") land += num(A, "credibility", 0.006) * (credibility(w, team) - 60);
    if (approach != "ask" && mismatch(w, team, id)) { land += num(T(w), "mismatch", -0.25); back += 0.1; }
    // words wear thin
    const int n = approach == "ask" ? 0 : repeats(w, team, id, approach);
    if (n > 0) {
        const double wear = std::pow(num(T(w), "wear", 0.5), n * num(A, "wearFaster", 1.0));
        land *= wear;
        back += 0.05 * n;
    }
    land = std::clamp(land, 0.02, 0.98);
    back = std::clamp(back, 0.0, 1.0 - land);
    return {land, back};
}

std::vector<TalkOption> talk_options(const World& w, const std::string& team, const std::string& id, const std::string& situation)
{
    std::vector<TalkOption> out;
    const Player* p = w.player(id);
    if (!p) return out;
    const std::string rec = T(w).at("situations").contains(situation) ? T(w).at("situations").at(situation).value("recommend", "explain") : "explain";
    for (auto it = T(w).at("approaches").begin(); it != T(w).at("approaches").end(); ++it) {
        TalkOption o;
        o.approach = it.key();
        o.label = it.value().value("label", it.key());
        const auto& lines = T(w).at("lines").at(o.approach);
        const std::size_t v = static_cast<std::size_t>(uhash("line/" + id + "/" + o.approach + "/" + std::to_string(w.today)) * lines.size()) % lines.size();
        o.line = fill(lines[v].get<std::string>(), *p, why_line(w, situation));
        const auto [land, back] = talk_odds(w, team, id, o.approach, situation, "you");
        o.believed = staff_read(w, team, id, o.approach, back > land ? 0.1 : land);
        o.likelihood = back > land ? "Likely to backfire" : word_for(w, o.believed);
        out.push_back(o);
    }
    std::stable_sort(out.begin(), out.end(), [&](const TalkOption& a, const TalkOption& b) { return (a.approach == rec) > (b.approach == rec); });
    return out;
}

std::string talk(World& w, const std::string& team, const std::string& id, const std::string& approach, const std::string& speaker, std::string* reply)
{
    Player* p = w.player(id);
    if (!p || !T(w).at("approaches").contains(approach)) return "";
    // the open talk this answers (or a new one)
    TalkRecord* rec = nullptr;
    for (auto& t : w.oneOnOnes)
        if (t.open && t.team == team && t.playerId == id) rec = &t;
    if (!rec) {
        w.oneOnOnes.push_back({w.today, team, id, "asked", "", speaker, "", false});
        rec = &w.oneOnOnes.back();
    }
    const std::string situation = rec->situation;
    const auto [land, back] = talk_odds(w, team, id, approach, situation, speaker);
    const int wornBefore = repeats(w, team, id, approach);
    Rng r = w.rng("talk/" + team + "/" + id + "/" + std::to_string(w.today) + "/" + approach);
    const double u = r.uniform(0.0, 1.0);
    const std::string outcome = approach == "ask" ? "land" : u < land ? "land" : u < land + back ? "backfire" : "nothing";
    const Json& A = T(w).at("approaches").at(approach);
    const std::string cause = A.value("label", approach) + (situation.empty() ? "" : " (" + situation + ")");
    if (approach == "ask") {
        // reveals his top preference (clears the fog on what matters to him)
        int best = -1;
        for (const auto& pr : w.pd.preferences) {
            const int imp = preference_importance(*p, pr.key);
            if (imp > best) { best = imp; w.file(id).revealedPref = pr.key; }
        }
    } else if (outcome == "land") {
        add_mood_reason(w, id, T(w).at("reasons").value("land", "talk_landed"), cause, num(A, "size", 1.0));
        if (approach == "promise") {
            // the head coach / GM's promise: a start if he starts on a grade, else extension talks (#7)
            PromiseSpec s;
            s.commitment = situation == "contract_year" ? "extension_talks" : "start";
            if (s.commitment == "start") { s.measure = "grade"; s.target = std::round(promise_form(w, id) + num(T(w), "promiseAboveForm", 1.0)); s.windowGames = 4; } // a real target, just above his form
            make_promise(w, team, id, s);
        }
        if (approach == "reassure" || approach == "explain") tie_reason(w, id, speaker == "coach" && staff_in(w, team, "Head coach") ? staff_in(w, team, "Head coach")->id : decision_maker(w, team), "talk", 3, cause, {}, 0.5);
    } else if (outcome == "backfire") {
        add_mood_reason(w, id, T(w).at("reasons").value("backfire", "talk_backfired"), cause, num(A, "size", 1.0));
        tie_reason(w, id, decision_maker(w, team), "talk", -4, cause + " backfired", {}, 0.5);
    }
    // empty reassurance wears your word
    if (approach == "reassure" && wornBefore > 0) w.teams[team].reputation.credibility = std::max(0, w.teams[team].reputation.credibility - static_cast<int>(num(T(w), "emptyCredibility", 1)));
    rec->open = false;
    rec->approach = approach;
    rec->speaker = speaker;
    rec->outcome = outcome;
    rec->day = w.today;
    const auto& rl = T(w).at("replies").at(outcome);
    const std::string line = rl[static_cast<std::size_t>(r.uniform(0.0, 1.0) * rl.size()) % rl.size()].get<std::string>();
    if (reply) *reply = line;
    w.log_tx(team, "talk", id, A.value("label", approach) + ": " + outcome + " (\"" + line + "\")");
    return outcome;
}

bool told_first(const World& w, const std::string& team, const std::string& id)
{
    for (auto it = w.oneOnOnes.rbegin(); it != w.oneOnOnes.rend() && it->day >= w.today - 21; ++it)
        if (it->team == team && it->playerId == id && it->outcome == "land" && (it->approach == "explain" || it->approach == "reassure")) return true;
    return false;
}

void talks_week(World& w, const std::string& team)
{
    const Json& S = T(w).at("situations");
    LockerRoom& L = w.teams.at(team).locker;
    const int dedup = static_cast<int>(num(T(w), "dedupDays", 28));
    auto recent = [&](const std::string& id, const std::string& sit) {
        for (auto it = w.oneOnOnes.rbegin(); it != w.oneOnOnes.rend() && it->day >= w.today - dedup; ++it)
            if (it->team == team && it->playerId == id && it->situation == sit) return true;
        return false;
    };
    auto logged = [&](const std::string& id, const char* kind) {
        for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= w.today - 7; ++it)
            if (it->playerId == id && it->kind == kind) return true;
        return false;
    };
    std::set<std::string> startersNow;
    const auto& chart = w.teams.at(team).depth.chart;
    for (const char* pk : {"base_off", "base_def"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty()) startersNow.insert(ids.front());
    const bool firstWeek = !w.year.weekGames.empty() && w.today <= w.year.weekGames.front() + 7;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        std::string sit;
        const PlayerFile& f = w.files.at(p->id);
        if (logged(p->id, "trade_request")) sit = "trade_request";
        else if (f.unhappyWeeks == 1) sit = "unhappy";
        else if (logged(p->id, "promise_met")) sit = "promise_met";
        else if (logged(p->id, "promise_benched")) sit = "promise_at_risk";
        else if (L.lastStarters.count(p->id) && !startersNow.count(p->id) && !w.injured(*p)) sit = "benched";
        else if (firstWeek && w.contracts.count(p->id) && !w.contracts.at(p->id).years.empty() && w.contracts.at(p->id).years.back().season == w.year.season) sit = "contract_year";
        else {
            for (const auto& m : f.mood)
                if (m.kind == "lost_friend" && m.day >= w.today - 7) sit = "friend_left";
        }
        if (sit.empty() || !S.contains(sit) || recent(p->id, sit)) continue;
        w.oneOnOnes.push_back({w.today, team, p->id, sit, "", "", "", true});
        w.log_tx(team, "talk_offered", p->id, S.at(sit).value("label", sit));
    }
    L.lastStarters = startersNow;
    // the head coach handles AI teams' talks at once, and yours left open past openDays
    const int open = static_cast<int>(num(T(w), "openDays", 7));
    std::vector<std::pair<std::string, std::string>> todo;
    for (const auto& t : w.oneOnOnes)
        if (t.open && t.team == team && (team != w.userTeam || w.today - t.day >= open)) todo.push_back({t.playerId, t.situation});
    for (const auto& [id, sit] : todo) {
        // he picks the approach his read says lands best (a better communicator reads better: staff_read)
        std::string best = S.contains(sit) ? S.at(sit).value("recommend", "explain") : "explain";
        double bestV = -1;
        for (auto it = T(w).at("approaches").begin(); it != T(w).at("approaches").end(); ++it) {
            if (it.key() == "ask") continue;
            const auto [land, back] = talk_odds(w, team, id, it.key(), sit, "coach");
            const double v = staff_read(w, team, id, it.key(), land) - 1.5 * back;
            if (v > bestV) { bestV = v; best = it.key(); }
        }
        if (team == w.userTeam && staff_hold(w, team, "talks")) { // the staff pop-up (Rob 2026-12-12): left alone, the talk isn't held
            for (auto& t : w.oneOnOnes)
                if (t.open && t.team == team && t.playerId == id) { t.open = false; t.outcome = "not held"; }
            const Player* p = w.player(id);
            staff_ask(w, team, "talks", "the head coach talks to " + (p ? p->position + " " + p->name() : id) + " (" + sit + "): " + best, "talk|" + id + "|" + best + "|" + sit);
            continue;
        }
        talk(w, team, id, best, "coach");
    }
    // the talk log keeps two seasons
    const int keep = w.today - 730;
    w.oneOnOnes.erase(std::remove_if(w.oneOnOnes.begin(), w.oneOnOnes.end(), [&](const TalkRecord& t) { return !t.open && t.day < keep; }), w.oneOnOnes.end());
}

// ------------------------------------------------------------------ meetings
std::string leaders_stance(const World& w, const std::string& team)
{
    const Json& M = T(w).at("meetings");
    double s = 0, n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const std::string t = tier_of(w, team, p->id);
        if (t != "leader" && t != "voice") continue;
        const double v = voice_weight(w, team, p->id);
        s += v * player_buy_in_score(w, *p);
        n += v;
    }
    const double m = n > 0 ? s / n : 0.0;
    return m >= num(M, "onBoard", 15) ? "on board" : m <= num(M, "against", -15) ? "against" : "mixed";
}

std::pair<int, int> team_meeting(World& w, const std::string& team, const std::string& tone, const std::string& why)
{
    const Json& M = T(w).at("meetings");
    if (!M.at("tones").contains(tone)) return {0, 0};
    const Json& K = M.at("tones").at(tone);
    const LockerRoom& L = w.teams.at(team).locker;
    const std::string stance = leaders_stance(w, team); // leaders first (B3): the head coach talks to them before
    double wear = 1.0;
    for (const auto& m : w.meetings)
        if (m.team == team && m.day >= w.today - static_cast<int>(num(M, "wearDays", 21))) wear *= num(M, "wear", 0.5);
    const double roomAdj = M.at("room").contains(L.atmosphere) ? M.at("room").at(L.atmosphere).get<double>() : 0.0;
    const double buy = team_buy_in(w, team);
    double backfire = num(K, "backfire", 0.05);
    if (tone == "demand" && L.atmosphere == "Toxic") backfire += num(K, "toxicBackfire", 0.3);
    if (tone == "rally" && buy < -15) backfire += num(K, "lowBuyInBackfire", 0.15);
    const double mult = stance == "on board" ? num(M, "onBoardMult", 1.3) : stance == "against" ? num(M, "againstMult", 0.7) : 1.0;
    if (stance == "against") backfire += 0.05;
    int well = 0, badly = 0;
    Rng r = w.rng("meeting/" + team + "/" + std::to_string(w.today));
    for (const Player* p : w.on_team(team, Status::Roster)) {
        double land = (num(K, "base", 0.5) + roomAdj + num(M, "buyInPer", 0.3) * player_buy_in_score(w, *p) / 100.0) * mult * wear;
        static const Json none = Json::object();
        const Json& tr = K.contains("traits") ? K.at("traits") : none;
        for (auto it = tr.begin(); it != tr.end(); ++it) land += it.value().get<double>() * (trait(w, *p, it.key()) - 10);
        land = std::clamp(land, 0.02, 0.95);
        const double u = r.uniform(0.0, 1.0);
        if (u < land) { add_mood_reason(w, p->id, "team_meeting", K.value("label", tone), num(K, "size", 1.0)); ++well; }
        else if (u < land + backfire) { add_mood_reason(w, p->id, "meeting_backfired", K.value("label", tone), num(K, "size", 1.0)); ++badly; }
    }
    w.meetings.push_back({w.today, team, tone, why, stance, well, badly});
    w.log_tx(team, "team_meeting", "", K.value("label", tone) + " (" + why + "; leaders " + stance + "): " + std::to_string(well) + " took it well, " + std::to_string(badly) + " badly");
    return {well, badly};
}

void meetings_week(World& w, const std::string& team)
{
    const Json& M = T(w).at("meetings");
    LockerRoom& L = w.teams.at(team).locker;
    // what changed: a losing streak, a big result, a Team leader gone, a Tense room
    int streak = 0, margin = 0;
    bool any = false;
    for (auto it = w.season.results.rbegin(); it != w.season.results.rend(); ++it) {
        if (it->home != team && it->away != team) continue;
        const int m = (it->home == team ? it->homeScore - it->awayScore : it->awayScore - it->homeScore);
        if (!any) { margin = m; any = true; }
        if (m < 0) ++streak;
        else break;
    }
    bool leaderGone = false;
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= w.today - 7; ++it)
        if (it->teamId == team && (it->kind == "trade" || it->kind == "release") && L.standing.count(it->playerId) && L.standing.at(it->playerId) >= w.roomData.at("tiers").value("leader", 36.0)) leaderGone = true;
    std::string tone, why;
    if (streak == static_cast<int>(num(M, "streak", 3))) { tone = "rally"; why = std::to_string(streak) + " losses in a row"; }
    else if (leaderGone) { tone = "explain"; why = "a Team leader gone"; }
    else if (any && margin <= -num(M, "bigMargin", 21)) { tone = "demand"; why = "a heavy loss"; }
    else if (any && margin >= num(M, "bigMargin", 21)) { tone = "praise"; why = "a big win"; }
    else if (L.atmosphere == "Tense" && L.roomHist.size() >= 2 && L.roomHist[L.roomHist.size() - 2] != "Tense") { tone = "calm"; why = "a Tense room"; }
    if (!tone.empty()) {
        // the head coach's choice (#95 T5, odds by his coaching style): a demanding coach may demand where another would
        // rally, an easygoing one rally after a heavy loss; nobody demands from a Toxic room
        const Staff* hc = staff_in(w, team, "Head coach");
        const int style = coach_tendency(w, hc, "coaching_style");
        Rng tr = w.rng("talk-style/" + team);
        const double sw = hc ? coach_effect(w, "talkSwitch", style) : 0.0;
        if (tone == "rally" && style > 10 && L.atmosphere != "Toxic" && tr.chance(sw)) tone = "demand";
        else if (tone == "demand" && style < 10 && tr.chance(sw)) tone = "rally";
        if (tone == "demand" && L.atmosphere == "Toxic") tone = "calm";
        if (staff_hold(w, team, "meetings")) // the staff pop-up (Rob 2026-12-12): left alone, no meeting
            staff_ask(w, team, "meetings", "a team meeting: " + tone + " (" + why + ")", "meeting|" + tone + "|" + why);
        else {
            if (team == w.userTeam) w.log_tx(team, "meeting_offered", "", why + ": the head coach held it (" + tone + ")");
            team_meeting(w, team, tone, why);
        }
    }
    // players-only meetings: a Tense or Toxic room's leader calls one now and then
    if (L.atmosphere == "Tense" || L.atmosphere == "Toxic") {
        const Json& P = M.at("playersOnly");
        for (const Player* p : w.on_team(team, Status::Roster)) {
            if (tier_of(w, team, p->id) != "leader" || p->personality[static_cast<std::size_t>(w.pd.trait("leadership"))] < num(P, "minLeadership", 14)) continue;
            if (!w.rng("playersonly/" + team + "/" + std::to_string(w.today)).chance(num(P, "chance", 0.12))) break;
            for (const Player* q : w.on_team(team, Status::Roster)) add_mood_reason(w, q->id, "players_meeting", p->name() + " called a players-only meeting", num(P, "size", 0.8));
            w.log_tx(team, "players_meeting", p->id, "a players-only meeting");
            break;
        }
    }
}

} // namespace fmgmt
