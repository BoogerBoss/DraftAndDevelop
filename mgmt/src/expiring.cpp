// #40 A2 expiring contracts and the deal price (A3 / A4). See expiring.h.
#include "footballmgmt/expiring.h"

#include <algorithm>
#include <cstdio>

#include "footballmgmt/cap_planner.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {
const Json& EX(const World& w) { return w.valuationData.at("expiring"); }

std::string money_m(Money m)
{
    char b[32];
    std::snprintf(b, sizeof b, "$%.1fM", static_cast<double>(m) / 1e6);
    return b;
}

bool tag_window_open(const World& w)
{
    return w.today >= w.year.day_of("tag_window") && w.today <= w.year.day_of("tag_window_close");
}

// The cheapest tender that keeps rights to him (an RFA's original-round or right-of-first-refusal tender, an ERFA's
// one-year tender).
std::string cheapest_tender(const World& w, const std::string& id, const std::string& cls)
{
    if (cls == "erfa") return "erfa";
    if (cls != "rfa") return "";
    return w.files.count(id) && w.files.at(id).draftRound > 0 ? "original_round" : "right_of_first_refusal";
}
} // namespace

double price_deal(const World& w, const std::string& team, const Player& p, Money apy, int years, int firstSeason)
{
    const CapPlan& plan = cap_plan(w, team);
    const double vor = std::max(0.0, w.value(p, team) - replacement_level(w, p.group));
    const std::array<double, 4> wt = horizon_weights(w, team);
    const double scale = w.valuationData.at("capPlanner").value("dealSeasonValue", 1.0);
    std::array<Money, 4> cap{};
    double value = 0;
    for (std::size_t y = 0; y < 4; ++y) {
        const int season = plan.seasons[y].season;
        if (season < firstSeason || season >= firstSeason + years) continue;
        value += vor * 4.0 * wt[y] * scale;
        cap[y] = apy - minimum_salary(w, 4, season); // a replacement costs about the minimum
    }
    return value - cap_cost(plan, cap);
}

std::vector<ExpiringChoice> expiring_contracts(const World& w, const std::string& team)
{
    std::vector<ExpiringChoice> out;
    const int s = cap_season(w);
    const bool tagOpen = tag_window_open(w);
    const double walkMargin = EX(w).value("letWalkMargin", 5.0);
    const TeamFile& tf = w.teams.at(team);
    for (const auto& [id, c] : w.contracts) {
        if (c.teamId != team || c.last_real_season() != s || c.kind == "practice_squad") continue;
        const Player* p = w.player(id);
        if (!p || p->teamId != team) continue;
        ExpiringChoice e;
        e.playerId = id;
        e.freeAgentClass = free_agent_class(w, id);
        if (auto d = tf.expiringDecisions.find(id); d != tf.expiringDecisions.end() && tf.expiringSeason == s) e.decided = d->second;
        if (c.kind == "franchise" || c.kind == "transition") {
            e.choice = "tag";
            e.decided = "tag";
            e.why = "tagged this season: a long-term deal by the July deadline, or he plays on the tag";
            out.push_back(e);
            continue;
        }
        const Ask a = player_ask(w, id, team);
        e.askApy = a.apy;
        e.askYears = a.years;
        e.priceResign = a.willing ? price_deal(w, team, *p, a.apy, a.years, s + 1) : -1e9;
        if (e.freeAgentClass == "ufa" && tagOpen) e.priceTag = price_deal(w, team, *p, tag_amount_for(w, id, "franchise"), 1, s + 1);
        else e.priceTag = -1e9;
        if (const std::string k = cheapest_tender(w, id, e.freeAgentClass); !k.empty()) e.priceTender = price_deal(w, team, *p, tender_amount(w, id, k), 1, s + 1);
        else e.priceTender = -1e9;
        // the staff's pick: the best-priced way to keep him, else let him walk; a premium star is always kept if he'll talk
        const bool premium = premium_star(w, team, *p);
        // #40 A7: letting a free agent walk can bring a comp pick (his likely new deal at about his ask)
        const double comp = e.freeAgentClass == "ufa" ? comp_pick_points(w, comp_round_for(w, id, a.apy, s)) : 0.0;
        double best = -walkMargin + comp;
        e.choice = "let walk";
        e.why = "worth less to us than his price over the next four seasons";
        if (e.priceTender > best) { best = e.priceTender; e.choice = "tender"; e.why = "a one-year tender keeps his rights cheaply"; }
        if (e.priceResign > best || (premium && a.willing)) {
            best = std::max(best, e.priceResign);
            e.choice = "re-sign";
            e.why = "worth his ask (" + money_m(a.apy) + " a year for " + std::to_string(a.years) + ") over the next four seasons";
        }
        if (e.priceTag > best && !(premium && a.willing && e.priceResign > 0)) {
            best = e.priceTag;
            e.choice = "tag";
            e.why = a.willing ? "the tag prices better than his ask" : "he won't talk now: the tag keeps him a season";
        }
        if (!a.willing && e.choice == "re-sign") { e.choice = "let walk"; e.why = "he won't talk: " + a.why; }
        out.push_back(e);
    }
    std::stable_sort(out.begin(), out.end(), [&](const ExpiringChoice& a, const ExpiringChoice& b) {
        return w.value(*w.player(a.playerId), team) > w.value(*w.player(b.playerId), team);
    });
    return out;
}

std::string decide_expiring(World& w, const std::string& team, const std::string& id, const std::string& choice)
{
    if (choice != "re-sign" && choice != "tag" && choice != "tender" && choice != "let walk") return "unknown choice: " + choice;
    auto c = w.contracts.find(id);
    const int s = cap_season(w);
    if (c == w.contracts.end() || c->second.teamId != team || c->second.last_real_season() != s) return id + " has no expiring contract with " + team;
    if (choice == "tag" && !tag_window_open(w) && c->second.kind != "franchise" && c->second.kind != "transition") return "the tag window is closed";
    if (choice == "tender" && cheapest_tender(w, id, free_agent_class(w, id)).empty()) return "only restricted and exclusive-rights free agents can be tendered";
    TeamFile& tf = w.teams.at(team);
    if (tf.expiringSeason != s) {
        tf.expiringDecisions.clear();
        tf.expiringSeason = s;
    }
    tf.expiringDecisions[id] = choice;
    return "";
}

std::string expiring_decision(const World& w, const std::string& team, const std::string& id)
{
    auto t = w.teams.find(team);
    if (t == w.teams.end() || t->second.expiringSeason != cap_season(w)) return "";
    auto d = t->second.expiringDecisions.find(id);
    return d == t->second.expiringDecisions.end() ? "" : d->second;
}

int expiring_stop_day(const World& w) { return w.year.day_of("expiring_contracts"); }

std::vector<int> expiring_reminder_days(const World& w)
{
    std::vector<int> days;
    if (w.year.weekGames.empty()) return days;
    const int lastGame = w.year.weekGames.back(), stop = expiring_stop_day(w);
    const int every = EX(w).value("reminderEveryDays", 14), weekly = EX(w).value("reminderWeeklyDays", 7);
    int d = w.year.tradeDeadline;
    for (; d <= lastGame; d += every) days.push_back(d);
    for (d = lastGame + weekly; d < stop; d += weekly) days.push_back(d);
    return days;
}

void expiring_reminders(World& w)
{
    const std::vector<int> days = expiring_reminder_days(w);
    if (std::find(days.begin(), days.end(), w.today) == days.end()) return;
    const int s = cap_season(w);
    for (const auto& t : w.L.teams) {
        // M6 speed: only the count of undecided deals is needed, so the deals aren't priced (expiring_contracts' rows,
        // its tag and decision rules)
        int undecided = 0;
        const TeamFile& tf = w.teams.at(t.id);
        for (const auto& [id, c] : w.contracts) {
            if (c.teamId != t.id || c.last_real_season() != s || c.kind == "practice_squad" || c.kind == "franchise" || c.kind == "transition") continue;
            const Player* p = w.player(id);
            if (!p || p->teamId != t.id) continue;
            const auto d = tf.expiringDecisions.find(id);
            undecided += !(tf.expiringSeason == s && d != tf.expiringDecisions.end() && !d->second.empty());
        }
        if (undecided > 0)
            w.log_tx(t.id, "expiring_reminder", "", std::to_string(undecided) + " expiring contract" + (undecided == 1 ? "" : "s") + " to decide before " +
                                                       date_label(expiring_stop_day(w)) + ": re-sign, tag, tender or let walk");
    }
}

void expiring_stop(World& w)
{
    for (const auto& t : w.L.teams) expiring_stop_team(w, t.id);
}

void expiring_stop_team(World& w, const std::string& team)
{
    const bool held = staff_hold(w, team, "expiring"); // the staff pop-up (Rob 2026-12-12): left alone, the undecided walk
    for (const auto& e : expiring_contracts(w, team)) {
        if (!e.decided.empty()) continue;
        if (held) {
            if (decide_expiring(w, team, e.playerId, "let walk").empty()) w.log_tx(team, "expiring_decision", e.playerId, "let walk: not decided by the stop");
            continue;
        }
        std::string choice = e.choice;
        if (choice == "tag") choice = e.priceResign > e.priceTender ? "re-sign" : "tender"; // the window has closed
        if (choice == "tender" && cheapest_tender(w, e.playerId, e.freeAgentClass).empty()) choice = "let walk";
        if (decide_expiring(w, team, e.playerId, choice).empty())
            w.log_tx(team, "expiring_decision", e.playerId, choice + ": " + e.why);
    }
}

} // namespace fmgmt
