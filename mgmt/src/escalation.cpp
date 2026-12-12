// #6 Locker-room upside and escalation (escalation.h).
#include "footballmgmt/discipline.h"
#include "footballmgmt/escalation.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"
#include "footballmgmt/story.h"
#include "footballmgmt/talks.h"

namespace fmgmt {

namespace {

void approval_add(World& w, const std::string& team, const std::string& group, double by) // (as story.cpp's)
{
    if (by == 0 || !w.teams.count(team)) return;
    if (group == "media") { media_reason(w, team, by, "A locker-room story"); return; } // #41
    auto& a = w.teams.at(team).approval;
    a[group] = std::clamp((a.count(group) ? a[group] : 50.0) + by, 0.0, 100.0);
}

const Json& X(const World& w) { return w.dir.cached("locker/escalation.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
int trait(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}
std::string level(const World& w, const std::string& id) { return morale_level(w, id).at("id").get<std::string>(); }
bool captain(const World& w, const std::string& team, const std::string& id)
{
    const auto& c = w.teams.at(team).locker.captains;
    return std::find(c.begin(), c.end(), id) != c.end();
}
bool in_offseason(const World& w) { return w.offseason_roster(); }

// ---------------------------------------------------------------- good events
void good_events(World& w, const std::string& team, double style, Rng& r)
{
    const Json& G = X(w).at("good");
    LockerRoom& L = w.teams.at(team).locker;
    const double since = (w.today - L.lastGoodDay) / 7.0;
    const double recent = since >= num(G, "recoverWeeks", 2) ? 1.0 : num(G, "recent", 0.2) + (1 - num(G, "recent", 0.2)) * since / num(G, "recoverWeeks", 2);
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        f.happyWeeks = level(w, p->id) == "happy" ? f.happyWeeks + 1 : 0;
        if (f.happyWeeks < num(G, "happyWeeks", 2)) continue;
        const std::string tier = tier_of(w, team, p->id);
        double odds = num(G, "chance", 0.015) * style * recent * (tier == "leader" || captain(w, team, p->id) ? num(G, "leaderMult", 1.5) : 1.0);
        if (!r.chance(odds)) continue;
        // which kind: the ones he qualifies for, in a fixed order of how much they matter
        const Json& K = G.at("kinds");
        std::vector<std::string> can;
        if (p->age <= K.at("breakthrough").value("maxAge", 26)) can.push_back("breakthrough");
        if (tier == "leader" || captain(w, team, p->id)) can.push_back("leader_moment");
        if (p->yearsPro >= K.at("under_wing").value("minSeasons", 5)) can.push_back("under_wing");
        if (trait(w, *p, "loyalty") >= K.at("team_first").value("minLoyalty", 12) && w.contracts.count(p->id) && w.contracts.at(p->id).last_real_season() <= w.year.season + 1) can.push_back("team_first");
        if (trait(w, *p, "media") >= K.at("community").value("minMedia", 12)) can.push_back("community");
        for (const auto& n : notable_ties(w, p->id))
            if (n.score >= 15)
                if (const Player* o = w.player(n.other); o && o->status == Status::FreeAgent) { can.push_back("recruiter"); break; }
        if (can.empty()) continue;
        const std::string kind = can[static_cast<std::size_t>(r.below(static_cast<int>(can.size())))];
        std::string line = K.at(kind).value("label", kind);
        if (kind == "breakthrough") {
            add_mood_reason(w, p->id, "meeting", "a film-room breakthrough", 0.5);
            f.breakthroughUntil = w.today + 7; // practice grade +10 this week (practice.cpp)
        } else if (kind == "leader_moment") {
            const int g = group_of(w, team, p->id);
            for (const Player* q : w.on_team(team, Status::Roster))
                if (group_of(w, team, q->id) == g) {
                    auto& m = w.file(q->id).mood;
                    m.erase(std::remove_if(m.begin(), m.end(), [](const MoodReason& x) { return x.kind == "room_unrest" || x.kind == "troublemaker"; }), m.end());
                }
            buy_in_event(w, team, K.at(kind).value("buyIn", 2.0), p->name() + " steadied the room");
        } else if (kind == "under_wing") {
            for (const Player* e : w.on_team(team, Status::Roster))
                if (e != p && can_mentee(w, *e) && mentoring_room(w, *e) == mentoring_room(w, *p) && !w.teams.at(team).locker.mentorOf.count(e->id) && can_mentor(w, *p, *e)) {
                    if (team == w.userTeam) w.log_tx(team, "mentor_suggestion", e->id, p->name() + " has taken him under his wing");
                    else set_mentor(w, team, e->id, p->id);
                    line += " (" + e->name() + ")";
                    break;
                }
        } else if (kind == "recruiter") {
            for (const auto& n : notable_ties(w, p->id))
                if (const Player* o = w.player(n.other); o && o->status == Status::FreeAgent && n.score >= 15) {
                    tie_reason(w, o->id, person_team(team), "recruited", K.at(kind).value("tie", 12.0), p->name() + " has been calling him", {}, 0.5);
                    line += " (" + o->name() + ")";
                    break;
                }
        } else if (kind == "team_first") {
            tie_reason(w, p->id, person_team(team), "team_first", K.at(kind).value("tie", 10.0), "he wants to stay", {}, 0.5);
        } else if (kind == "community") {
            approval_add(w, team, "fans", K.at(kind).value("fans", 2.0));
            approval_add(w, team, "media", K.at(kind).value("media", 2.0));
            community_event(w, team, p->id); // #122: one of the players' community events (news, his post, goodwill)
        }
        L.lastGoodDay = w.today;
        w.soakEsc["good"] += 1;
        w.soakEsc["good_" + kind] += 1;
        w.log_tx(team, "good_event", p->id, line);
    }
}

// ---------------------------------------------------------------- breaks
void vent(World& w, const std::string& id, double share)
{
    for (auto& m : w.file(id).mood)
        if (reason_now(w, m) < 0) m.vented = std::max(m.vented, share);
}

void do_break(World& w, const std::string& team, Player& p, int tierIdx, double style, Rng& r)
{
    const Json& B = X(w).at("breaks");
    const Json& T = B.at("tiers")[static_cast<std::size_t>(tierIdx)];
    const std::string tier = T.value("id", "minor");
    PlayerFile& f = w.file(p.id);
    const bool pub = trait(w, p, "media") >= 13, priv = trait(w, p, "media") <= 6 || trait(w, p, "professionalism") >= 15;
    std::string form;
    std::string rival;
    for (const auto& n : notable_ties(w, p.id))
        if (n.score <= -15)
            if (const Player* o = w.player(n.other); o && o->teamId == team) { rival = o->id; break; }
    if (tier == "minor") {
        form = priv ? "complains to his position coach" : in_offseason(w) ? "skips voluntary work" : r.chance(0.5) ? "sulks at practice" : "asks for a meeting";
        if (form == "sulks at practice") f.sulkUntil = w.today + 7;
        if (form == "asks for a meeting" || form == "complains to his position coach") {
            w.oneOnOnes.push_back({w.today, team, p.id, "unhappy", "", "", "", true}); // a one-on-one offered (#88)
        }
    } else if (tier == "major") {
        if (!rival.empty() && !priv) {
            form = "criticises a teammate";
            tie_reason(w, rival, p.id, "criticised", B.value("criticise", -25.0), p.name() + " criticised him publicly", {}, 3);
        } else if (trait(w, p, "ego") >= 15) form = "demands a role";
        else if (!f.tradeRequested && std::max(trait(w, p, "ego"), trait(w, p, "financial_ambition")) >= 12) {
            form = "asks for a trade";
            f.tradeRequested = true;
            w.log_tx(team, "trade_request", p.id, "asks to be traded (a break)");
        } else form = pub || !priv ? "speaks out" : "demands a role";
        if (form == "speaks out" || form == "demands a role" || form == "criticises a teammate") story_fire(w, team, "speaks_out", form, {p.id});
    } else {
        if (!rival.empty() && r.chance(0.4)) {
            form = "starts a fight at practice";
            w.practiceFights++;
            tie_reason(w, rival, p.id, "fight", -20, "a fight at practice", {}, 2);
            tie_reason(w, p.id, rival, "fight", -20, "a fight at practice", {}, 2);
        } else if (pub && std::max(trait(w, p, "ego"), trait(w, p, "financial_ambition")) >= 12) {
            form = "demands a trade publicly";
            f.tradeRequested = true;
            f.tradeDemand = true;
            add_mood_reason(w, p.id, "wants_out", "wants out");
            w.log_tx(team, "trade_demand", p.id, "demands a trade publicly");
        } else {
            form = "walks out of practice";
            discipline_infraction(w, team, p.id, "conduct", "walked out of practice (insubordination)"); // #107: the code's line
            w.teams[team].cap.cash[w.year.season] += static_cast<Money>(B.value("walkoutFine", 50000.0));
        }
        story_fire(w, team, "break_extreme", form, {p.id});
    }
    vent(w, p.id, T.value("vent", 0.5));
    f.lastBreakDay = w.today;
    f.lastBreakTier = tierIdx;
    w.soakEsc["break_" + tier] += 1;
    if (f.prevBreakDay >= 0 && w.today - f.prevBreakDay <= 42) w.soakEsc["break_repeat"] += 1;
    f.prevBreakDay = w.today;
    w.log_tx(team, "break_" + tier, p.id, form);
    (void)style;
}

void breaks(World& w, const std::string& team, double style, Rng& r)
{
    const Json& B = X(w).at("breaks");
    for (Player* p : w.on_team(team, Status::Roster)) {
        const double pressure = boiling_point(w, *p);
        const double mult = std::clamp(1.0 - num(B, "egoShift", 0.03) * (trait(w, *p, "ego") - 10), 0.75, 1.25);
        PlayerFile& f = w.file(p->id);
        // the highest tier his pressure reaches
        int tier = -1;
        for (std::size_t i = 0; i < B.at("tiers").size(); ++i)
            if (pressure >= B.at("tiers")[i].value("pressure", 9.0) * mult) tier = static_cast<int>(i);
        if (tier < 0) continue;
        const Json& T = B.at("tiers")[static_cast<std::size_t>(tier)];
        double odds = T.value("odds", 0.4) * style;
        // the cool-off in odds: after a break at this tier or above, recovering over its weeks
        if (f.lastBreakDay >= 0 && f.lastBreakTier >= tier) {
            const double weeks = (w.today - f.lastBreakDay) / 7.0;
            odds *= std::pow(std::clamp(weeks / T.value("coolWeeks", 3.0), 0.0, 1.0), 2.0);
        }
        if (r.chance(odds)) do_break(w, team, *p, tier, style, r);
    }
}

// ---------------------------------------------------------------- causes
struct Candidate {
    std::string kind, subject;
};

std::vector<Candidate> cause_candidates(const World& w, const std::string& team)
{
    std::vector<Candidate> out;
    const Json& C = X(w).at("causes");
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const std::string t = tier_of(w, team, p->id);
        if (t != "leader" && t != "voice") continue;
        bool underpaid = false;
        for (const auto& m : w.files.at(p->id).mood) underpaid = underpaid || (m.kind == "underpaid" && reason_now(w, m) < 0);
        const bool holding = w.files.at(p->id).holdoutUntil >= 0;
        const bool lastYear = w.contracts.count(p->id) && w.contracts.at(p->id).last_real_season() <= w.year.season;
        if (underpaid || holding || lastYear) out.push_back({"pay_him", p->id});
        if (t == "leader") {
            const std::string tg = tag_of(w, p->id);
            if (tg == "for_sale" || tg == "listening") out.push_back({"keep_him", p->id});
        }
    }
    // keep the coach: on the hot seat (this season) while the room's buy-in is high
    for (auto it = w.stories.rbegin(); it != w.stories.rend() && it->day >= w.today - 28; ++it)
        if (it->team == team && it->kind == "hot_seat" && team_buy_in(w, team) >= num(C, "highBuyIn", 30)) { out.push_back({"keep_coach", "coach"}); break; }
    // treat us right: a heavy reason against you lately (a cut while seriously hurt, a promise broken after he met it)
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= w.today - 56; ++it)
        if (it->teamId == team && (it->kind == "promise_broken_met" || it->kind == "cut_hurt_serious" || (it->kind == "release" && it->detail.find("hurt") != std::string::npos))) {
            out.push_back({"treat_us_right", it->playerId});
            break;
        }
    return out;
}

double stake(const World& w, const std::string& team, const Player& p, const Candidate& c)
{
    const Json& S = X(w).at("causes").at("stake");
    double s = 0;
    if (c.subject != "coach" && w.player(c.subject)) {
        s += num(S, "tiePer", 0.01) * tie_score(w, p.id, c.subject);
        if (group_of(w, team, p.id) >= 0 && group_of(w, team, p.id) == group_of(w, team, c.subject)) s += num(S, "sameGroup", 0.3);
        if (p.id == c.subject) s += 1.0;
        if (const Player* sub = w.player(c.subject); sub && sub->position == p.position && p.id != c.subject) s -= 0.5; // his job rival opposes
    } else {
        const Staff* hc = nullptr;
        for (const auto& st : w.st.staff)
            if (st.teamId == team && st.role == "Head coach") hc = &st;
        if (hc) s += num(S, "tiePer", 0.01) * tie_score(w, p.id, hc->id);
    }
    // his own matching grievances
    for (const auto& m : w.files.at(p.id).mood)
        if (reason_now(w, m) < 0 && ((c.kind == "pay_him" && m.kind == "underpaid") || (c.kind == "treat_us_right" && (m.kind == "lost_friend" || m.kind == "promise_broken" || m.kind == "promise_broken_met"))))
            { s += num(S, "matching", 0.3); break; }
    s += num(S, "traits", 0.025) * ((trait(w, p, "loyalty") - 10) + (trait(w, p, "competitiveness") - 10)) / 2.0;
    return s;
}

std::string ai_answer(const World& w, const std::string& team, const CauseState& c)
{
    const Philosophy& ph = w.teams.at(team).philosophy;
    const double ruthless = ph.get("ruthless"), loyal = 21 - ruthless;
    if (c.kind == "keep_coach") return "accept";
    if (c.kind == "treat_us_right") return "accept"; // a gesture costs little
    if (loyal >= 13) return "accept";
    if (ruthless >= 13) return "refuse";
    return "promise";
}

void causes(World& w, const std::string& team, Rng& r)
{
    const Json& C = X(w).at("causes");
    LockerRoom& L = w.teams.at(team).locker;
    double total = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) total += voice_weight(w, team, p->id);
    if (total <= 0) return;
    for (const auto& cand : cause_candidates(w, team)) {
        const std::string key = cand.kind + "|" + cand.subject;
        CauseState& c = L.causes[key];
        if (c.kind.empty()) { c.kind = cand.kind; c.subject = cand.subject; c.started = w.today; }
        if (c.answeredDay >= 0 && w.today - c.answeredDay < 7 * num(C, "coolWeeks", 8)) continue; // answered: it rests
        c.joiners.clear();
        double clout = 0;
        int leaders = 0, voices = 0;
        for (const Player* p : w.on_team(team, Status::Roster))
            if (stake(w, team, *p, cand) >= num(C, "joinStake", 0.4)) {
                c.joiners.push_back(p->id);
                clout += voice_weight(w, team, p->id);
                const std::string t = tier_of(w, team, p->id);
                leaders += t == "leader";
                voices += t == "voice";
            }
        c.clout = clout / total;
        c.lastSeen = w.today;
        if (c.clout >= num(C, "fyiClout", 0.15) && c.fyiDay < 0) {
            c.fyiDay = w.today;
            w.log_tx(team, "cause_rallying", cand.subject == "coach" ? "" : cand.subject, C.at("kinds").at(cand.kind).value("label", cand.kind) + ": players are rallying");
        }
        const bool backed = leaders >= 1 || voices >= 2;
        if (c.ultimatumDay < 0 && backed && c.clout >= num(C, "ultimatumClout", 0.35) && r.chance(num(C, "ultimatumPer", 0.5) * c.clout)) {
            if (!story_fire(w, team, "ultimatum", C.at("kinds").at(cand.kind).value("label", cand.kind) + ": " + C.at("kinds").at(cand.kind).value("demand", ""), c.joiners)) continue; // pacing
            c.ultimatumDay = w.today;
            w.soakEsc["ultimatum"] += 1;
            // the head coach / GM answers (yours too in headless runs: the UI makes it a decision with 7 days)
            answer_cause(w, team, key, ai_answer(w, team, c));
        }
    }
    // causes no longer live drop out
    for (auto it = L.causes.begin(); it != L.causes.end();)
        it = (it->second.lastSeen < w.today - 28 && it->second.answeredDay < w.today - 7 * static_cast<int>(num(C, "coolWeeks", 8))) ? L.causes.erase(it) : std::next(it);
}

// ---------------------------------------------------------------- holdouts
void holdout_ladder(World& w, const std::string& team)
{
    const Json& H = X(w).at("holdout");
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        if (f.holdoutUntil < 0 || f.holdIn || f.tradeDemand) continue;
        if (std::max(trait(w, *p, "ego"), trait(w, *p, "financial_ambition")) < num(H, "demandTrait", 14)) continue;
        int started = w.today;
        for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= w.today - 120; ++it)
            if (it->playerId == p->id && it->kind == "holdout") { started = it->day; break; }
        const bool long_ = w.today - started >= num(H, "demandDays", 14);
        const bool bad = tie_score(w, p->id, decision_maker(w, team)) <= num(H, "badTie", -30);
        if (!long_ && !bad) continue;
        f.tradeDemand = true;
        f.tradeRequested = true;
        add_mood_reason(w, p->id, "wants_out", "wants out");
        w.log_tx(team, "trade_demand", p->id, "his agent demands a trade (holdout)");
        story_fire(w, team, "trade_demand", "a holdout turned into a trade demand", {p->id});
        w.soakEsc["trade_demand"] += 1;
    }
}

} // namespace

std::string break_tier(const World& w, const Player& p, double pressure)
{
    const Json& B = X(w).at("breaks");
    const double mult = std::clamp(1.0 - num(B, "egoShift", 0.03) * (trait(w, p, "ego") - 10), 0.75, 1.25);
    std::string t;
    for (const auto& x : B.at("tiers"))
        if (pressure >= x.value("pressure", 9.0) * mult) t = x.value("id", "");
    return t;
}

std::string pressure_word(const World& w, const std::string& team, const Player& p)
{
    (void)team;
    const std::string t = break_tier(w, p, boiling_point(w, p));
    return t.empty() ? "Settled" : t == "minor" ? "Frustrated" : "Close to speaking out";
}

void answer_cause(World& w, const std::string& team, const std::string& key, const std::string& answer)
{
    LockerRoom& L = w.teams.at(team).locker;
    auto it = L.causes.find(key);
    if (it == L.causes.end()) return;
    CauseState& c = it->second;
    const Json& C = X(w).at("causes");
    const std::string dm = decision_maker(w, team);
    const std::string label = C.at("kinds").at(c.kind).value("label", c.kind);
    if (answer == "accept") {
        if (c.kind == "pay_him")
            if (const Player* p = w.player(c.subject)) ai_extend(w, team, p->id, 3, static_cast<Money>(static_cast<double>(market_apy(w, *p, w.year.season + 1)) * 1.1));
        if (c.kind == "keep_him") set_tag(w, team, c.subject, "");
        if (c.kind == "treat_us_right") team_meeting(w, team, "explain", "the room asked for it");
        for (const auto& id : c.joiners) {
            add_mood_reason(w, id, "team_meeting", "the room was heard", num(C, "heard", 2.0) / 1.0);
            tie_reason(w, id, dm, "cause_heard", num(C, "tieHeard", 4.0) * c.clout * 2, label + ": you listened", {}, 1);
        }
    } else if (answer == "promise") {
        PromiseSpec s;
        s.commitment = c.kind == "pay_him" ? "extension_talks" : c.kind == "keep_him" ? "no_trade" : "keep_teammate";
        if (c.kind == "keep_him" || c.kind == "pay_him") make_promise(w, team, c.subject, s);
        else if (!c.joiners.empty() && w.player(c.subject)) { s.param = c.subject; make_promise(w, team, c.joiners.front(), s); }
    } else {
        for (const auto& id : c.joiners) {
            add_mood_reason(w, id, "room_unrest", label + ": refused", std::abs(num(C, "refused", -2.0)));
            tie_reason(w, id, dm, "cause_refused", num(C, "tieRefused", -6.0) * std::max(0.5, c.clout * 2), label + ": you refused", {}, 1);
        }
        // one escalation: offseason, skipped voluntary work; in season, a public statement
        w.log_tx(team, w.offseason_roster() ? "voluntary_skipped" : "public_statement", c.subject == "coach" ? "" : c.subject, label + ": the players went " + (w.offseason_roster() ? "quiet at voluntary work" : "public"));
        if (!w.offseason_roster()) approval_add(w, team, "media", -2);
    }
    c.answer = answer;
    c.answeredDay = w.today;
    w.soakEsc["answer_" + answer] += 1;
    w.log_tx(team, "cause_answered", c.subject == "coach" ? "" : c.subject, label + ": " + answer);
}

void escalation_week(World& w, const std::string& team, double style)
{
    Rng r = w.rng("escalation/" + team + "/" + std::to_string(w.today));
    good_events(w, team, style, r);
    breaks(w, team, style, r);
    causes(w, team, r);
    holdout_ladder(w, team);
}

} // namespace fmgmt
