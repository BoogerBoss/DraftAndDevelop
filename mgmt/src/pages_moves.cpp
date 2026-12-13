// The Moves batch's pages (plan step 6, batch 3): Transactions' Free agency, Trades, Expiring contracts, Negotiation
// and Transaction log. Moved from the UI prototype's screens (tools/proto: free_agency, trades, expiring_screen,
// negotiation, transaction_log), the same content and wording. An offer being built (money, years, shape, void
// years, promises) and a trade's picks are the page's own settings (PageArgs) until you make it.

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/analytics.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/trade3.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

std::vector<std::string> split(const std::string& s, char sep = ',')
{
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == sep) {
            if (!cur.empty()) out.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}
std::string join(const std::vector<std::string>& v, char sep = ',')
{
    std::string s;
    for (const auto& x : v) s += (s.empty() ? "" : std::string(1, sep)) + x;
    return s;
}

const char* const kShapes[] = {"cap_friendly", "even", "team_friendly", "max_guarantees"};
const char* const kShapeNames[] = {"Cap-friendly (back-loaded)", "Even", "Team-friendly", "Max guarantees"};

// ---- an offer being built: its settings in the page's args ("apy" in thousands, "years", "shape", "void", "prom")

Offer offer_from(const PageArgs& a, const Offer& start)
{
    Offer o = start;
    if (!arg(a, "apy").empty()) o.apy = static_cast<Money>(arg_int(a, "apy")) * 1000;
    if (!arg(a, "years").empty()) o.years = std::clamp(arg_int(a, "years"), 1, 6);
    if (!arg(a, "shape").empty()) o.shape = arg(a, "shape");
    if (!arg(a, "void").empty()) o.voidYears = std::clamp(arg_int(a, "void"), 0, 4);
    if (!arg(a, "prom").empty() || a.count("prom")) o.promises = split(arg(a, "prom"));
    return o;
}
std::string offer_fields(const Offer& o) // the command's fields: apy (thousands), years, shape, void years, promises
{
    return act({std::to_string(o.apy / 1000), std::to_string(o.years), o.shape, std::to_string(o.voidYears), join(o.promises)});
}
Offer offer_parse(const std::vector<std::string>& f, std::size_t at)
{
    Offer o;
    if (f.size() > at) o.apy = static_cast<Money>(std::stoll(f[at])) * 1000;
    if (f.size() > at + 1) o.years = std::stoi(f[at + 1]);
    if (f.size() > at + 2) o.shape = f[at + 2];
    if (f.size() > at + 3) o.voidYears = std::stoi(f[at + 3]);
    if (f.size() > at + 4) o.promises = split(f[at + 4]);
    return o;
}

// The offer's controls: per year (-1M, -0.25M, +0.25M, +1M), years, shape, void years (and promises when asked).
Block offer_controls(const Offer& o, bool promises)
{
    Block t = table_block("", {col("", 150), col("")});
    t.header = false;
    const long long k = o.apy / 1000;
    auto setApy = [&](long long dk) { return fmt("arg:apy=%lld", std::max(0LL, k + dk)); };
    Cell apy;
    apy.buttons = {{"-1M", setApy(-1000)}, {"-0.25M", setApy(-250)}, {money(o.apy), "", true}, {"+0.25M", setApy(250)}, {"+1M", setApy(1000)}};
    t.rows.push_back({cell("Per year", Tone::Muted), apy});
    Cell yrs;
    yrs.buttons = {{"-", fmt("arg:years=%d", std::max(1, o.years - 1))}, {fmt("%d year%s", o.years, o.years == 1 ? "" : "s"), "", true}, {"+", fmt("arg:years=%d", std::min(6, o.years + 1))}};
    t.rows.push_back({cell("Years", Tone::Muted), yrs});
    Cell sh;
    for (int i = 0; i < 4; ++i) sh.buttons.push_back({kShapeNames[i], std::string("arg:shape=") + kShapes[i], o.shape == kShapes[i]});
    t.rows.push_back({cell("Shape", Tone::Muted), sh});
    Cell vd;
    vd.buttons = {{"-", fmt("arg:void=%d", std::max(0, o.voidYears - 1))}, {fmt("%d", o.voidYears), "", true}, {"+", fmt("arg:void=%d", std::min(4, o.voidYears + 1))}};
    t.rows.push_back({cell("Void years", Tone::Muted), vd});
    if (promises) {
        Cell pr;
        for (const char* x : {"start", "no_trade", "extension"}) {
            std::vector<std::string> v = o.promises;
            const bool on = std::find(v.begin(), v.end(), x) != v.end();
            if (on) v.erase(std::remove(v.begin(), v.end(), std::string(x)), v.end());
            else v.push_back(x);
            pr.buttons.push_back({std::string(x) == "start" ? "he starts" : std::string(x) == "no_trade" ? "no trade" : "a later extension", "arg:prom=" + join(v), on});
        }
        t.rows.push_back({cell("Promises", Tone::Muted), pr});
    }
    return t;
}

// ---- the stat filter (#14 C7): a stat or metric, the test, the bar; args "fkey" (index), "fmode", "fval"

HubFilter filter_from(const World& w, const PageArgs& a)
{
    HubFilter f;
    const auto& stats = hub_stats(w);
    const int i = arg_int(a, "fkey", -1);
    if (i < 0 || i >= static_cast<int>(stats.size())) return f;
    const HubStat& st = stats[static_cast<std::size_t>(i)];
    f.key = st.key;
    const std::string mode = arg(a, "fmode", st.metric ? "pct" : "min");
    if (mode == "pct" && st.metric) f.minPct = static_cast<float>(arg_int(a, "fval", 75));
    else {
        f.atMost = mode == "max";
        f.min = arg_int(a, "fval", 0);
    }
    return f;
}

Block filter_controls(const World& w, const PageArgs& a, int season)
{
    const auto& stats = hub_stats(w);
    const int n = static_cast<int>(stats.size());
    const int i = arg_int(a, "fkey", -1);
    Block b = table_block("", {col("", 150), col("")});
    b.header = false;
    Cell which;
    const std::string name = i >= 0 && i < n ? stats[static_cast<std::size_t>(i)].group + ": " + stats[static_cast<std::size_t>(i)].name : "No filter";
    which.buttons = {{"<", fmt("arg:fkey=%d;fmode=;fval=", i <= -1 ? n - 1 : i - 1)}, {name, "", true}, {">", fmt("arg:fkey=%d;fmode=;fval=", i + 1 >= n ? -1 : i + 1)}};
    if (i >= 0) which.buttons.push_back({"Clear", "arg:fkey=-1;fmode=;fval="});
    b.rows.push_back({cell("Filter by", Tone::Muted), which});
    if (i >= 0 && i < n) {
        const HubStat& st = stats[static_cast<std::size_t>(i)];
        const std::string mode = arg(a, "fmode", st.metric ? "pct" : "min");
        Cell test;
        test.buttons = {{"at least", "arg:fmode=min;fval=", mode == "min"}, {"at most", "arg:fmode=max;fval=", mode == "max"}};
        if (st.metric) test.buttons.push_back({"percentile at least", "arg:fmode=pct;fval=", mode == "pct"});
        const int v = arg_int(a, "fval", mode == "pct" ? 75 : 0);
        const int step = mode == "pct" ? 5 : std::max(1, std::abs(v) / 10);
        test.buttons.push_back({"-", fmt("arg:fval=%d", mode == "pct" ? std::max(0, v - step) : v - step)});
        test.buttons.push_back({std::to_string(v), "", true});
        test.buttons.push_back({"+", fmt("arg:fval=%d", mode == "pct" ? std::min(99, v + step) : v + step)});
        b.rows.push_back({cell("Test", Tone::Muted), test});
        b.rows.push_back({cell(""), cell(fmt("on %d's numbers (a player with none - a rookie, no snaps - is left out)", season), Tone::Muted)});
    }
    return b;
}

Cell stat_cell(const World& w, const HubFilter& f, int season, const AnPercentiles& P, const std::string& playerId)
{
    double v = 0;
    float pct = -1;
    if (!f.on() || !hub_stat_value(w, P, season, playerId, f.key, v, pct)) return cell("-", Tone::Muted);
    if (f.key.rfind("m:", 0) == 0) {
        const int mi = an_metric_index(w, f.key.substr(2));
        if (mi < 0) return cell(fmt("%.1f", v));
        const MetricDef& m = an_metrics(w)[static_cast<std::size_t>(mi)];
        Cell c = cell(an_format(m, v));
        if (pct >= 0) {
            c.bar = pct / 100.0;
            c.barTone = m.better == "style" ? Tone::Muted : pct >= 67 ? Tone::Good : pct <= 33 ? Tone::Bad : Tone::Warn;
        }
        return c;
    }
    return cell(fmt("%.0f", v));
}

std::vector<std::string> groups_with_all(const World& w)
{
    std::vector<std::string> g{""};
    for (const auto& x : w.pd.groupOrder) g.push_back(x);
    return g;
}
Block group_pills(const World& w, const std::string& key, const std::string& cur)
{
    std::vector<Button> bs;
    for (const auto& g : groups_with_all(w)) bs.push_back({g.empty() ? "All" : g, "arg:" + key + "=" + g, g == cur});
    return buttons_block(bs);
}

// ---- Free agency

void free_agency(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const int day = s.fa_bidding_day();
    const double within = w.faData.at("ask").value("acceptWithin", 0.03);
    Block intro = text_block("", {});
    if (day >= 0)
        intro.text.push_back(span(fmt("Free agency, day %d of %d. Make an offer: at the end of each day he signs with the best offer within reach of his ask "
                                      "(money and structure, then what he wants: role, coaching, contention, your reputation). Rivals raise when they see a "
                                      "contest.",
                                      day, w.faData.value("activeDays", 40)),
                                  Tone::Muted));
    else
        intro.text.push_back(span(fmt("The main market is closed (it runs %d days from the league year's first day). Sign gives a player the contract the "
                                      "market sets for him now.",
                                      w.faData.value("activeDays", 40)),
                                  Tone::Muted));
    const auto& outcomes = s.fa_outcomes();
    for (std::size_t i = outcomes.size() > 3 ? outcomes.size() - 3 : 0; i < outcomes.size(); ++i)
        intro.text.push_back(span(outcomes[i], outcomes[i].find("Signed") != std::string::npos ? Tone::Good : Tone::Accent));
    p.blocks.push_back(intro);
    // who bids for your club (M8): you, unless free agency is handed to your staff (then they bid for anyone you leave)
    p.blocks.push_back(text_block("", {span(s.fa_delegated() ? "Your staff bid for your club: a player you bid on or withdraw from is yours, they bid for the rest."
                                                             : "You make every offer: your staff bid for no one unless you hand free agency to them.",
                                            s.fa_delegated() ? Tone::Muted : Tone::Good)}));
    p.blocks.push_back(buttons_block({{s.fa_delegated() ? "Take free agency back" : "Hand free agency to your staff", act({"fa", "delegate", s.fa_delegated() ? "0" : "1"})}}));

    const std::string group = arg(a, "group");
    p.blocks.push_back(group_pills(w, "group", group));
    const int fSeason = hub_default_season(w);
    const HubFilter filter = filter_from(w, a);
    const AnPercentiles fP = hub_percentiles(w, fSeason);
    std::vector<const Player*> fas;
    for (const auto& pl : w.st.players)
        if (pl.status == Status::FreeAgent && (group.empty() || pl.group == group) && (!filter.on() || hub_passes(w, fP, fSeason, pl.id, filter))) fas.push_back(&pl);
    std::stable_sort(fas.begin(), fas.end(), [](const Player* x, const Player* y) { return x->overall > y->overall; });
    Money out = 0;
    int nOut = 0;
    for (const auto& o : w.faOffers)
        if (o.team == me) {
            out += o.apy;
            ++nOut;
        }
    Block fb = filter_controls(w, a, fSeason);
    fb.title = fmt("%zu free agents   ·   cap room %s   ·   %d offer%s out (%s)", fas.size(), money(cap_room(w, me, cap_season(w))).c_str(), nOut, nOut == 1 ? "" : "s", money(out).c_str());
    p.blocks.push_back(fb);

    // the offer panel (the side column) for the player picked
    const std::string pick = arg(a, "player");
    const Player* cur = w.player(pick);
    if (cur && cur->status != Status::FreeAgent) cur = nullptr;
    if (day >= 0) {
        p.side = 0.36f;
        if (!cur) {
            p.blocks.push_back(text_block("Make an offer", {span("Pick a player (Offer) to see his ask and who he's considering, and to make an offer.", Tone::Muted)}, 1));
        } else {
            const Ask ak = s.ask(cur->id);
            const FaOffer* mine = s.fa_my_offer(cur->id);
            Offer start;
            start.years = mine ? mine->years : std::max(1, ak.years);
            start.apy = mine ? mine->apy : ak.apy;
            start.shape = mine ? mine->shape : "even";
            start.voidYears = mine ? mine->voidYears : 0;
            const Offer o = offer_from(a, start);
            Block info = text_block(fmt("%s %s, %d, overall %d", cur->position.c_str(), cur->name().c_str(), cur->age, cur->overall), {}, 1);
            if (ak.apy > 0) info.text.push_back(span(fmt("His ask from you: %s a year for %d year%s", money(ak.apy).c_str(), std::max(1, ak.years), ak.years == 1 ? "" : "s"), Tone::Plain, true));
            if (!ak.why.empty()) info.text.push_back(span(ak.why, Tone::Muted));
            info.text.push_back(span("Fit with you: " + overall_fit(w, me, cur->id) + "   Interest: " + interest_word(w, me, cur->id)));
            if (director_quality(w, me) >= 0) {
                const auto tb = player_tidbits(w, me, cur->id);
                for (std::size_t i = 0; i < tb.size() && i < 2; ++i) info.text.push_back(span(tb[i].tag + ": " + tb[i].text, Tone::Accent));
            }
            const auto teams = teams_considering(w, me, cur->id);
            if (teams.empty()) info.text.push_back(span("No offers in for him that you know of.", Tone::Muted));
            else {
                info.text.push_back(span("Teams he's considering (what your staff know):"));
                for (const auto& c : teams) info.text.push_back(span("   " + (c.team == me ? std::string("You") : team_name(w, c.team)) + ": " + c.word, Tone::Muted));
            }
            if (mine) {
                const double pull = offer_pull(w, *mine);
                if (pull >= 1.0 - within) info.text.push_back(span("Your offer is within his reach: he signs tonight unless a rival's pulls harder.", Tone::Good));
                else info.text.push_back(span(fmt("Your offer is short of his reach (%.0f%%): his ask falls each day, but rivals may get there first.", pull * 100.0), Tone::Bad));
            }
            p.blocks.push_back(info);
            Block ctl = offer_controls(o, false);
            ctl.lane = 1;
            p.blocks.push_back(ctl);
            const bool been = visited(w, me, cur->id);
            Block bs = buttons_block({{mine ? "Change offer" : "Make offer", act({"fa", "offer", cur->id}) + "\t" + offer_fields(o), false, true, true},
                                      {"Withdraw", act({"fa", "withdraw", cur->id}), false, mine != nullptr},
                                      {been ? "Visited" : "Visit", act({"fa", "visit", cur->id}), false, !been}});
            bs.lane = 1;
            p.blocks.push_back(bs);
            p.face = {{mine ? "Change offer" : "Make offer", act({"fa", "offer", cur->id}) + "\t" + offer_fields(o)}, {"Visit", act({"fa", "visit", cur->id}), false, !been}};
        }
    }

    const std::size_t limit = static_cast<std::size_t>(std::max(60, arg_int(a, "limit", 60)));
    Block t = table_block("Free agents", {col("Name"), col("Pos", 80), col("Age", 46, true), col("Last team", 80), col(filter.on() ? fmt("Filter (%d)", fSeason) : "Filter", 130),
                                          col("His ask (from you)", 150), col("Your offer", 130), col("", 90)});
    for (std::size_t i = 0; i < fas.size() && i < limit; ++i) {
        const Player* pl = fas[i];
        const Ask ak = s.ask(pl->id);
        Cell yours;
        if (const FaOffer* o = s.fa_my_offer(pl->id)) yours = cell(fmt("%s x %d", money(o->apy).c_str(), o->years), Tone::Accent);
        else if (s.fa_held(pl->id)) yours = cell("withdrawn", Tone::Muted);
        Cell btn;
        if (day >= 0) btn.buttons = {{pl->id == pick ? "> open" : "Offer", "arg:player=" + pl->id + ";apy=;years=;shape=;void=", pl->id == pick}};
        else btn.buttons = {{"Sign", act({"fa", "sign", pl->id})}};
        Cell nm = player_cell(w, pl->id);
        nm.mark = pl->id == pick;
        t.rows.push_back({nm, cell(pl->position), cell(std::to_string(pl->age)), cell(w.files.at(pl->id).lastTeam, Tone::Muted), stat_cell(w, filter, fSeason, fP, pl->id),
                          ak.apy > 0 ? cell(fmt("%s x %d", money(ak.apy).c_str(), std::max(1, ak.years))) : cell("-", Tone::Muted), yours, btn});
    }
    t.empty = "No free agents.";
    p.blocks.push_back(t);
    if (fas.size() > limit) p.blocks.push_back(buttons_block({{fmt("Show more (%zu of %zu)", limit, fas.size()), fmt("arg:limit=%zu", limit + 60)}}));
}

// ---- Trades

std::string list_of(const World& w, const std::vector<std::string>& ids, const std::vector<std::string>& picks)
{
    std::string s;
    for (const auto& id : ids)
        if (const Player* pl = w.player(id)) s += (s.empty() ? "" : ", ") + pl->position + " " + pl->name() + fmt(" (%d)", pl->overall);
    for (const auto& pk : picks) s += (s.empty() ? "" : ", ") + std::string("pick ") + pk;
    return s.empty() ? "nothing" : s;
}

void trades(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    if (w.afterTradeDeadline && w.part() == "regular") p.blocks.push_back(text_block("", {span("The trade deadline has passed.", Tone::Bad, true)}));

    Block offers = table_block("Offers to you", {col("From", 200), col("The deal"), col("Staff", 260), col("", 180)});
    for (const auto& o : s.offers()) {
        if (!o.open && o.day < w.today - 30) continue;
        Cell deal;
        deal.lines = {{"You get " + list_of(w, o.proposal.fromPlayers, o.proposal.fromPicks), o.open ? Tone::Plain : Tone::Muted},
                      {"You give " + list_of(w, o.proposal.toPlayers, o.proposal.toPicks), Tone::Muted}};
        Cell staff = cell(std::string(o.staffAccept ? "accept" : "reject") + (o.staffWhy.empty() ? "" : " (" + o.staffWhy + ")"), o.staffAccept ? Tone::Good : Tone::Warn);
        if (!o.status.empty()) staff.lines.push_back({o.status, Tone::Muted});
        Cell bs;
        if (o.open) bs.buttons = {{"Accept", act({"trade", "accept", std::to_string(o.id)})}, {"Reject", act({"trade", "reject", std::to_string(o.id)})}};
        offers.rows.push_back({cell(team_name(w, o.proposal.from), o.open ? Tone::Accent : Tone::Muted, o.open), deal, staff, bs});
    }
    offers.empty = "No offers.";
    p.blocks.push_back(offers);

    std::vector<std::string> others;
    for (const auto& t : w.L.teams)
        if (t.id != me) others.push_back(t.id);
    const int nt = static_cast<int>(others.size());
    const int ti = ((arg_int(a, "team") % nt) + nt) % nt;
    const std::string them = others[static_cast<std::size_t>(ti)];

    // the trade finder: every other club's players by any stat or metric
    const bool finder = arg(a, "finder") == "1";
    p.blocks.push_back(buttons_block({{finder ? "Trade finder: hide" : "Trade finder: search the league by any stat or metric", finder ? "arg:finder=0" : "arg:finder=1", finder}}));
    if (finder) {
        const std::string fg = arg(a, "fgroup");
        Block pills = group_pills(w, "fgroup", fg);
        pills.title = "Trade finder";
        p.blocks.push_back(pills);
        const int fSeason = hub_default_season(w);
        p.blocks.push_back(filter_controls(w, a, fSeason));
        const HubFilter filter = filter_from(w, a);
        if (!filter.on()) p.blocks.push_back(text_block("", {span("Pick a stat or metric to search every other club's roster.", Tone::Muted)}));
        else {
            const AnPercentiles fP = hub_percentiles(w, fSeason);
            bool low = false;
            for (const auto& st : hub_stats(w))
                if (st.key == filter.key) low = st.lowBetter;
            struct Hit { const Player* pl; double v; float pct; };
            std::vector<Hit> hits;
            for (const auto& pl : w.st.players) {
                if (pl.status != Status::Roster || pl.teamId.empty() || pl.teamId == me) continue;
                if (!fg.empty() && pl.group != fg) continue;
                if (!hub_passes(w, fP, fSeason, pl.id, filter)) continue;
                Hit h{&pl, 0, -1};
                hub_stat_value(w, fP, fSeason, pl.id, filter.key, h.v, h.pct);
                hits.push_back(h);
            }
            std::stable_sort(hits.begin(), hits.end(), [&](const Hit& x, const Hit& y) {
                if (x.pct != y.pct) return x.pct > y.pct;
                return low ? x.v < y.v : x.v > y.v;
            });
            const bool director = director_quality(w, me) >= 0;
            Block ht = table_block(fmt("%zu player%s (%d's numbers)", hits.size(), hits.size() == 1 ? "" : "s", fSeason),
                                   {col("Name"), col("Pos", 80), col("Age", 46, true), col("Team", 80), col("Filter", 140), col("Your director", 360)});
            ht.title = "";
            for (std::size_t i = 0; i < hits.size() && i < 40; ++i) {
                const Player* pl = hits[i].pl;
                int k = 0;
                for (int j = 0; j < nt; ++j)
                    if (others[static_cast<std::size_t>(j)] == pl->teamId) k = j;
                Cell team;
                team.buttons = {{pl->teamId, fmt("arg:team=%d;get=", k) + pl->id}};
                Cell dir;
                if (!director) dir = cell("no director", Tone::Muted);
                else {
                    const auto tb = player_tidbits(w, me, pl->id);
                    dir = tb.empty() ? cell("-", Tone::Muted) : cell(tb.front().tag + ": " + tb.front().text);
                }
                ht.rows.push_back({player_cell(w, pl->id), cell(pl->position), cell(std::to_string(pl->age)), team, stat_cell(w, filter, fSeason, fP, pl->id), dir});
            }
            p.blocks.push_back(ht);
        }
    }

    // propose a trade: the club, then each side's players
    std::set<std::string> give, get;
    for (const auto& id : split(arg(a, "give")))
        if (const Player* pl = w.player(id); pl && pl->teamId == me) give.insert(id);
    for (const auto& id : split(arg(a, "get")))
        if (const Player* pl = w.player(id); pl && pl->teamId == them) get.insert(id);
    Block prop = buttons_block({{"<", fmt("arg:team=%d;get=", ti - 1)}, {"With " + team_name(w, them), "", true}, {">", fmt("arg:team=%d;get=", ti + 1)},
                                {"Propose", act({"trade", "propose", them, join({give.begin(), give.end()}), join({get.begin(), get.end()})}), false, !give.empty() || !get.empty(), true}},
                               "Propose a trade");
    p.blocks.push_back(prop);
    p.blocks.push_back(text_block("", {span("You give " + list_of(w, {give.begin(), give.end()}, {}) + ";  you get " + list_of(w, {get.begin(), get.end()}, {}), Tone::Muted)}));
    // M3: "What would make this work?" (the other GM's counter) and a third team for a blocked deal
    {
        const bool some = !give.empty() || !get.empty();
        const bool third = arg(a, "third") == "1";
        p.blocks.push_back(buttons_block({{"What would make this work?", act({"trade", "counter", them, join({give.begin(), give.end()}), join({get.begin(), get.end()})}), false, some},
                                          {third ? "Third team: hide" : "Find a third team", third ? "arg:third=0" : "arg:third=1", third, some}}));
        if (third && some) {
            TradeProposal t;
            t.to = them;
            t.fromPlayers = {give.begin(), give.end()};
            t.toPlayers = {get.begin(), get.end()};
            const auto ideas = s.third_team_ideas(t);
            Block it = table_block("Three-team ideas (each club likes its part)", {col("With", 200), col("The deal"), col("", 120)});
            for (const auto& d : ideas) {
                std::string legs, teams, text;
                for (const auto& x : d.teams) teams += (teams.empty() ? "" : ",") + x;
                for (const auto& l : d.legs) {
                    legs += (legs.empty() ? "" : ";") + l.asset + ":" + l.from + ":" + l.to + ":" + (l.pick ? "1" : "0");
                    const Player* pl = l.pick ? nullptr : w.player(l.asset);
                    text += (text.empty() ? "" : ";  ") + (pl ? pl->name() : l.asset) + " " + l.from + " -> " + l.to;
                }
                std::string with;
                for (const auto& x : d.teams)
                    if (x != me && x != them) with = team_name(w, x);
                Cell b;
                b.buttons = {{"Propose", act({"trade", "three", teams, legs})}};
                it.rows.push_back({cell(with), cell(text), b});
            }
            it.empty = "No third team would make it work.";
            p.blocks.push_back(it);
        }
        Block th = table_block("Three-team offers to you", {col("The deal"), col("Answer by", 110), col("", 160)});
        for (const auto& o : w.threeTeamOffers) {
            if (std::find(o.deal.teams.begin(), o.deal.teams.end(), me) == o.deal.teams.end()) continue;
            std::string text;
            for (const auto& l : o.deal.legs) {
                const Player* pl = l.pick ? nullptr : w.player(l.asset);
                text += (text.empty() ? "" : ";  ") + (pl ? pl->name() : l.asset) + " " + l.from + " -> " + l.to;
            }
            Cell b;
            b.buttons = {{"Accept", act({"trade", "three_answer", std::to_string(o.id), "1"})}, {"Decline", act({"trade", "three_answer", std::to_string(o.id), "0"})}};
            th.rows.push_back({cell(text), cell(date_label(o.deadline), Tone::Muted), b});
        }
        th.empty = "None.";
        p.blocks.push_back(th);
    }
    p.face = {{"Propose", act({"trade", "propose", them, join({give.begin(), give.end()}), join({get.begin(), get.end()})}), false, !give.empty() || !get.empty()},
              {"Next club", fmt("arg:team=%d;get=", ti + 1)}};
    auto side = [&](const std::string& team, const std::set<std::string>& sel, const char* key, int lane) {
        Block t = table_block(team == me ? "You give" : "You get from " + team, {col("", 46), col("Player"), col("Age", 46, true)}, lane);
        auto ps = w.on_team(team, Status::Roster);
        std::stable_sort(ps.begin(), ps.end(), [](const Player* x, const Player* y) { return x->overall > y->overall; });
        for (const Player* pl : ps) {
            const bool on = sel.count(pl->id) > 0;
            std::set<std::string> next = sel;
            if (on) next.erase(pl->id);
            else next.insert(pl->id);
            Cell tick;
            tick.buttons = {{on ? "x" : "+", std::string("arg:") + key + "=" + join({next.begin(), next.end()}), on}};
            Cell nm = player_cell(w, pl->id, true);
            nm.mark = on;
            t.rows.push_back({tick, nm, cell(std::to_string(pl->age))});
        }
        p.blocks.push_back(t);
    };
    p.side = std::max(p.side, 0.5f);
    side(me, give, "give", 0);
    side(them, get, "get", 1);
}

// ---- Expiring contracts

void expiring(const GameSession& s, Page& p)
{
    const World& w = s.w();
    stop_banner(s, p);
    const auto list = s.expiring();
    p.blocks.push_back(text_block("", {span("Players whose contracts end this league year. Decide each (re-sign, tag, tender, let walk) by the Expiring contracts stop (" +
                                                date_label(expiring_stop_day(w)) +
                                                "); then your staff take their own word for the rest. Re-sign: your staff negotiate at the negotiating window (his "
                                                "ask is below). Tag / tender: one year at the set price. Let walk: he leaves in free agency.",
                                            Tone::Muted)}));
    if (list.empty()) {
        p.blocks.push_back(text_block("", {span("No expiring contracts.", Tone::Muted)}));
        return;
    }
    int open = 0;
    for (const auto& e : list) open += e.decided.empty();
    p.blocks.push_back(buttons_block({{fmt("Take the staff's word on the %d open", open), act({"expiring", "staff"}), false, open > 0}}));
    p.face = {{"Staff's word on the open", act({"expiring", "staff"}), false, open > 0}};
    Block t = table_block("Expiring contracts", {col("Player"), col("Pos", 80), col("Age", 46, true), col("Class", 60), col("His ask", 150), col("Staff say", 200), col("Decided", 100),
                                                  col("", 330)});
    for (const auto& e : list) {
        const Player* pl = w.player(e.playerId);
        if (!pl) continue;
        Cell say = cell(e.choice);
        if (!e.why.empty()) say.lines.push_back({e.why, Tone::Muted});
        Cell bs;
        bs.buttons.push_back({"talk", "go:Transactions/Negotiation?player=" + pl->id});
        for (const char* c : {"re-sign", "tag", "tender", "let walk"})
            bs.buttons.push_back({std::string(c) == "let walk" ? "walk" : c, act({"expiring", "decide", pl->id, c}), e.decided == c});
        t.rows.push_back({player_cell(w, pl->id), cell(pl->position), cell(std::to_string(pl->age)),
                          cell(e.freeAgentClass == "ufa" ? "UFA" : e.freeAgentClass == "rfa" ? "RFA" : e.freeAgentClass == "erfa" ? "ERFA" : e.freeAgentClass),
                          e.askApy > 0 ? cell(fmt("%s x %d", money(e.askApy).c_str(), e.askYears)) : cell("-", Tone::Muted), say,
                          e.decided.empty() ? cell("open", Tone::Bad) : cell(e.decided, Tone::Good), bs});
    }
    p.blocks.push_back(t);
}

// ---- Negotiation

void negotiation(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    p.blocks.push_back(text_block("", {span("Extend or re-sign one of your players: his agent's ask (and why), then your offer. Check asks whether he'd sign "
                                            "(nothing happens); Offer makes it - he signs if he accepts. A lowball costs you reputation (hard ball).",
                                            Tone::Muted)}));
    // the players: expiring first, then by contract end
    std::vector<std::pair<int, const Player*>> mine;
    for (const Player* pl : w.on_team(me, Status::Roster)) {
        auto c = w.contracts.find(pl->id);
        mine.push_back({c == w.contracts.end() ? 0 : c->second.last_real_season(), pl});
    }
    std::stable_sort(mine.begin(), mine.end(), [](const auto& x, const auto& y) { return x.first != y.first ? x.first < y.first : x.second->overall > y.second->overall; });
    const Player* cur = w.player(arg(a, "player"));
    if (cur && cur->teamId != me) cur = nullptr;
    p.side = 0.4f;
    Block pick = table_block("Your players (contracts ending first)", {col("Player"), col("Through", 80, true), col("", 90)}, 1);
    for (const auto& [last, pl] : mine) {
        Cell nm = player_cell(w, pl->id, true);
        nm.mark = pl == cur;
        Cell b;
        b.buttons = {{pl == cur ? "open" : "Talk", "arg:player=" + pl->id + ";apy=;years=;shape=;void=;prom=", pl == cur}};
        pick.rows.push_back({nm, cell(std::to_string(last), last <= w.year.season ? Tone::Warn : Tone::Muted), b});
    }
    p.blocks.push_back(pick);
    if (!cur) {
        p.blocks.push_back(text_block("", {span("Pick a player.", Tone::Muted)}));
        return;
    }
    Block now = text_block(fmt("%s %s (%d)", cur->position.c_str(), cur->name().c_str(), cur->overall), {});
    if (auto c = w.contracts.find(cur->id); c != w.contracts.end()) now.text.push_back(span(fmt("Now: %s a year through %d", money(c->second.apy()).c_str(), c->second.last_real_season())));
    now.text.push_back(span("Your cap room this season: " + money(cap_room(w, me, cap_season(w))) + " (a deal has to fit it)", Tone::Muted));
    p.blocks.push_back(now);
    const std::vector<std::string> prom = split(arg(a, "prom"));
    const Ask ak = s.ask(cur->id, prom);
    Block ask = text_block("His ask", {});
    if (!ak.willing) ask.text.push_back(span("He won't talk now: " + ak.why, Tone::Bad));
    else {
        ask.text.push_back(span(fmt("%s a year for %d year%s", money(ak.apy).c_str(), ak.years, ak.years == 1 ? "" : "s"), Tone::Plain, true));
        if (ak.guaranteed > 0) ask.text.push_back(span("Guaranteed: " + money(ak.guaranteed) + " (" + ak.band + ")"));
        if (!ak.why.empty()) ask.text.push_back(span(ak.why, Tone::Muted));
        for (const auto& r : ak.reasons)
            if (std::abs(r.share) >= 0.005) ask.text.push_back(span(fmt("   %s: %+.0f%%", r.key.c_str(), r.share * 100.0)));
        if (!ak.comparables.empty()) {
            std::string comp;
            for (const auto& x : ak.comparables) {
                const Player* q = w.player(x); // a player id, or already words
                std::string t = x;
                if (q) {
                    auto qc = w.contracts.find(q->id);
                    t = q->position + " " + q->name() + (qc != w.contracts.end() ? " (" + money(qc->second.apy()) + " a year)" : "");
                }
                comp += (comp.empty() ? "" : "; ") + t;
            }
            ask.text.push_back(span("His agent points to: " + comp, Tone::Muted));
        }
    }
    p.blocks.push_back(ask);
    Offer start;
    start.years = std::max(1, ak.years);
    start.apy = ak.apy;
    const Offer o = offer_from(a, start);
    Block ctl = offer_controls(o, true);
    ctl.title = "Your offer";
    p.blocks.push_back(ctl);
    const std::string fields = offer_fields(o);
    p.blocks.push_back(buttons_block({{"Check", act({"neg", "check", cur->id}) + "\t" + fields}, {"Offer", act({"neg", "offer", cur->id}) + "\t" + fields, false, true, true}}));
    p.face = {{"Check", act({"neg", "check", cur->id}) + "\t" + fields}, {"Offer", act({"neg", "offer", cur->id}) + "\t" + fields}};
}

// ---- Transaction log

void transaction_log(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    std::vector<const Transaction*> list;
    for (const auto& t : w.log)
        if (t.teamId == me && t.kind != "event") list.push_back(&t);
    const std::size_t shown = static_cast<std::size_t>(std::max(100, arg_int(a, "more", 100)));
    Block t = table_block("Transaction log", {col("Date", 130), col("Kind", 110), col("Player", 300), col("Detail")});
    for (std::size_t i = 0; i < list.size() && i < shown; ++i) {
        const Transaction& x = *list[list.size() - 1 - i];
        t.rows.push_back({cell(date_label(x.day), Tone::Muted), cell(x.kind), x.playerId.empty() ? cell("") : player_cell(w, x.playerId, true), cell(x.line.empty() ? x.detail : x.line)});
    }
    t.empty = "Nothing yet.";
    p.blocks.push_back(t);
    if (list.size() > shown) {
        p.blocks.push_back(buttons_block({{fmt("Show more (%zu of %zu)", shown, list.size()), fmt("arg:more=%zu", shown + 100)}}));
        p.face = {{"Show more", fmt("arg:more=%zu", shown + 100)}};
    }
}

} // namespace

bool moves_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section != "Transactions") return false;
    if (p.screen == "Free agency") free_agency(s, p, a);
    else if (p.screen == "Trades") trades(s, p, a);
    else if (p.screen == "Expiring contracts") expiring(s, p);
    else if (p.screen == "Negotiation") negotiation(s, p, a);
    else if (p.screen == "Transaction log") transaction_log(s, p, a);
    else return false;
    return true;
}

bool moves_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    const World& w = s.w();
    auto name = [&](const std::string& id) {
        const Player* pl = w.player(id);
        return pl ? pl->name() : id;
    };
    if (f[0] == "fa" && f.size() >= 3) {
        const std::string id = f[2], nm = name(id);
        if (f[1] == "delegate") { // M8: "fa	delegate	1|0"
            msg = s.delegate_free_agency(f[2] == "1");
            if (msg.empty()) msg = f[2] == "1" ? "Handed to your staff: they bid for anyone you leave to them" : "Yours again: your staff bid for no one";
        } else if (f[1] == "sign") {
            msg = s.sign_free_agent(id);
            if (msg.empty()) msg = "Signed " + nm + ": " + money(w.contracts.at(id).apy()) + " a year";
        } else if (f[1] == "offer") {
            const Offer o = offer_parse(f, 3);
            msg = s.fa_offer(id, o);
            if (msg.empty()) msg = fmt("Offer out to %s: %d year%s at %s a year", nm.c_str(), o.years, o.years == 1 ? "" : "s", money(o.apy).c_str());
        } else if (f[1] == "withdraw") {
            msg = s.fa_withdraw(id);
            if (msg.empty()) msg = "Offer withdrawn (your staff stay off him this league year; other teams still bid)";
        } else if (f[1] == "visit") {
            msg = s.fa_visit(id);
            msg = msg.empty() ? "He accepted the visit: his interest in you rises" : "Visit: " + msg;
        }
        return true;
    }
    if (f[0] == "trade" && f.size() >= 3) {
        if (f[1] == "accept") {
            msg = s.accept_offer(std::stoi(f[2]));
            if (msg.empty()) msg = "Trade done.";
        } else if (f[1] == "reject") {
            msg = s.reject_offer(std::stoi(f[2]));
            if (msg.empty()) msg = "Offer rejected.";
        } else if (f[1] == "propose") {
            TradeProposal t;
            t.to = f[2];
            if (f.size() > 3) t.fromPlayers = split(f[3]);
            if (f.size() > 4) t.toPlayers = split(f[4]);
            std::string res;
            const TradeValuation v = s.propose_trade(t, res);
            msg = res.empty() ? "Accepted: trade done." : res + fmt("  (they value it: give %.1f, get %.1f)", v.give, v.get);
        } else if (f[1] == "counter") {
            TradeProposal t;
            t.to = f[2];
            if (f.size() > 3) t.fromPlayers = split(f[3]);
            if (f.size() > 4) t.toPlayers = split(f[4]);
            if (!s.counter_proposal(t)) msg = "Nothing he'd take for that.";
            else msg = "He'd do it as: you give " + list_of(w, t.fromPlayers, t.fromPicks) + ";  you get " + list_of(w, t.toPlayers, t.toPicks);
        } else if (f[1] == "three" && f.size() >= 4) {
            ThreeTeamDeal d;
            d.teams = split(f[2]);
            for (const auto& leg : split(f[3], ';')) {
                const auto x = split(leg, ':');
                if (x.size() >= 4) d.legs.push_back({x[0], x[3] == "1", x[1], x[2]});
            }
            msg = s.propose_three(d);
            if (msg.empty()) msg = "Three-team trade done.";
        } else if (f[1] == "three_answer" && f.size() >= 4) {
            msg = s.three_team_answer(std::stoi(f[2]), f[3] == "1");
            if (msg.empty()) msg = f[3] == "1" ? "Accepted." : "Declined.";
        }
        return true;
    }
    if (f[0] == "expiring") {
        if (f[1] == "staff") msg = fmt("%d decided by your staff's recommendation", s.expiring_use_staff());
        else if (f[1] == "decide" && f.size() >= 4) {
            const std::string err = s.decide_expiring_contract(f[2], f[3]);
            msg = name(f[2]) + ": " + (err.empty() ? f[3] : err);
        }
        return true;
    }
    if (f[0] == "neg" && f.size() >= 3) {
        const Offer o = offer_parse(f, 3);
        if (f[1] == "check") {
            const NegotiationResult r = s.check_offer(f[2], o);
            msg = (r.accepted ? "He'd sign: " : "He wouldn't: ") + r.message;
        } else if (f[1] == "offer") {
            const std::string nm = name(f[2]);
            const NegotiationResult r = s.offer_extension(f[2], o);
            msg = r.accepted ? "Signed: " + nm + fmt(", %d year%s at %s a year", o.years, o.years == 1 ? "" : "s", money(o.apy).c_str()) : "No deal: " + r.message;
        }
        return true;
    }
    return false;
}

} // namespace fmgmt::ui::pg
