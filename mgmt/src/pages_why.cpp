// M7 the Why? panel (docs/design/09-ui-flow.md 6e; proposals/30-why-scope.md): one look for every explained number,
// "Why/<kind>" with the subject in the page's settings (id=). Top to bottom: the definition and a More info link into
// the Handbook, the number and how sure your staff are, who says so, how it's built (named factors with + / -, never
// the arithmetic, except your own cap), and what you can do. Fog: everything here is your club's read (shown_overall,
// the coaches' estimate of a mood reason); the truth never appears.

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/staff_career.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

std::string meter_text(int blocks)
{
    if (blocks <= 0) return "? (no read yet)";
    std::string m;
    for (int i = 0; i < 4; ++i) m += i < blocks ? "#" : "-";
    static const char* say[] = {"", "a rough idea", "a fair idea", "a good idea", "as sure as they can be"};
    return m + "  " + say[std::clamp(blocks, 1, 4)];
}

void header(Page& p, const std::string& title, const std::string& definition, const std::string& more)
{
    p.blocks.push_back(text_block(title, {span(definition)}));
    if (!more.empty()) p.blocks.push_back(buttons_block({{"More info (Handbook)", more}}));
}

void overall(const GameSession& s, Page& p, const std::string& id)
{
    const World& w = s.w();
    const Player* pl = w.player(id);
    if (!pl) {
        p.blocks.push_back(text_block("", {span("Pick a player to see why.", Tone::Muted)}));
        return;
    }
    const bool own = pl->teamId == s.team();
    header(p, "Overall: " + pl->name(), "One number for how well he plays his position now, built from the ratings his role uses, each weighted by how much the role needs it.",
           "go:Handbook/Ratings");
    // the number and its confidence
    int blocks = 0;
    std::string why;
    if (own) {
        const auto r = own_overall_range(w, s.team(), *pl);
        blocks = meter_current(w.fog, (r.second - r.first) / 2.0);
        why = r.first == r.second ? "Exact: your coaches see him every day." : "A band: your coaches narrow it as they watch him practice and play.";
    } else {
        const double pct = known_pct(w, s.team(), *pl, TrFootball);
        blocks = pct <= 0 ? 0 : meter_current(w.fog, others_half_width(w.fog, pct));
        why = fmt("Your staff have seen about %.0f %% of what there is to see on him.", pct);
    }
    Block n = table_block("The number", {col("", 200), col("")});
    n.rows.push_back({cell("Your staff's read"), cell(shown_overall_text(w, *pl), Tone::Accent, true)});
    n.rows.push_back({cell("How sure"), cell(meter_text(blocks))});
    n.rows.push_back({cell(""), cell(why, Tone::Muted)});
    p.blocks.push_back(n);
    // source
    std::string src = own ? "His position coach: practice and games, every week." : "League-wide reputation (the public floor).";
    if (!own)
        if (const Known* k = known_of(w, s.team(), id); k && !k->scout.empty()) {
            const Staff* sc = find_staff(w, k->scout);
            src = (sc ? sc->name() : std::string("your scout")) + fmt(", %d scout-week%s on him.", k->weeks, k->weeks == 1 ? "" : "s");
        }
    p.blocks.push_back(text_block("Source", {span(src)}));
    // how it's built: the named factors (no sizes, no arithmetic)
    p.blocks.push_back(text_block("How it's built", {span("+ the ratings his role leans on (the Ratings tab of his page)"), span("+ how well he knows his position"),
                                                     span("- injuries and rust, while they last", Tone::Muted)}));
    // what you can do
    std::vector<Button> todo;
    if (own) todo.push_back({"Practice reports", "go:Home/Practice"});
    else todo.push_back({"Assign a pro scout", "go:Scouting/Pro"});
    todo.push_back({"His page", "go:People/Person?id=" + id});
    p.blocks.push_back(buttons_block(todo, "What you can do"));
    p.blocks.push_back(text_block("", {span(own ? "Watching him more (practice reports) usually narrows his band." : "One more scouting look usually raises the meter.", Tone::Muted)}));
}

void morale(const GameSession& s, Page& p, const std::string& id)
{
    const World& w = s.w();
    const Player* pl = w.player(id);
    if (!pl || pl->teamId != s.team()) {
        p.blocks.push_back(text_block("", {span("Morale is read for your own players only.", Tone::Muted)}));
        return;
    }
    header(p, "Morale: " + pl->name(), "How he feels about his football life here: playing time, winning, his contract, how he's treated. It shows as a word, not a number.",
           "go:Handbook/Systems");
    p.blocks.push_back(text_block("The word", {span(morale_level(w, id).value("label", std::string("?")), Tone::Accent, true),
                                               span("Source: his coaches' read of him this week.", Tone::Muted)}));
    // the reasons his coaches can see, biggest first by their estimate, as + or - (6e: never a size; the person page's
    // cut-off; a ++ / -- step isn't ruled for morale yet)
    std::vector<std::pair<double, std::string>> rs;
    if (const auto f = w.files.find(id); f != w.files.end())
        for (const auto& r : f->second.mood) {
            const double v = coach_estimate(w, s.team(), *pl, r);
            if (std::fabs(v) >= 0.5) rs.push_back({v, r.cause.empty() ? r.kind : r.cause});
        }
    std::stable_sort(rs.begin(), rs.end(), [](const auto& a, const auto& b) { return std::fabs(a.first) > std::fabs(b.first); });
    Block b = text_block("How it's built", {});
    for (std::size_t i = 0; i < rs.size() && i < 5; ++i) {
        const double v = rs[i].first;
        const std::string sign = v > 0 ? "+" : "-";
        b.text.push_back(span(sign + " " + rs[i].second, v > 0 ? Tone::Good : Tone::Bad));
    }
    if (rs.size() > 5) b.text.push_back(span(fmt("and %d smaller reasons", static_cast<int>(rs.size() - 5)), Tone::Muted));
    if (rs.empty()) b.text.push_back(span("Nothing his coaches can see is moving him either way.", Tone::Muted));
    p.blocks.push_back(b);
    p.blocks.push_back(buttons_block({{"Locker room", "go:Team/Locker room"}, {"His page", "go:People/Person?id=" + id}}, "What you can do"));
}

void cap_space(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    header(p, "Cap space", "What your club can still add to this year's cap: the cap (with any rollover) less every cap number that counts now.", "go:Handbook/Rulebook?tab=Cap and contracts");
    const int season = cap_season(w);
    // your own cap rules are shown with their arithmetic (30-why-scope: the exception)
    const Money limit = cap_limit(w, me, season), used = team_cap_used(w, me, season), room = cap_room(w, me, season);
    Block t = table_block("The number", {col("", 260), col("", 140, true)});
    t.rows.push_back({cell("Cap, with rollover"), cell(money(limit))});
    t.rows.push_back({cell(top51_now(w) ? fmt("Counting now (the top %d and dead money)", w.rules.leagueAndCap.top51Count) : "Counting now (every contract and dead money)"), cell("- " + money(used))});
    t.rows.push_back({cell("Cap space", Tone::Plain, true), cell(money(room), room < 0 ? Tone::Bad : Tone::Good, true)});
    p.blocks.push_back(t);
    p.blocks.push_back(text_block("Source", {span("The league's cap books, today (exact: no fog on your own cap).", Tone::Muted)}));
    p.blocks.push_back(buttons_block({{"The cap, four seasons", "go:Transactions/Cap"}, {"Expiring contracts", "go:Transactions/Expiring contracts"}}, "What you can do"));
}

} // namespace

bool why_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section != "Why") return false;
    const std::string id = arg(a, "id");
    if (p.screen == "Overall") overall(s, p, id);
    else if (p.screen == "Morale") morale(s, p, id);
    else if (p.screen == "Cap space") cap_space(s, p);
    else return false;
    return true;
}

} // namespace fmgmt::ui::pg
