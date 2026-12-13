// M7 the Front Office Handbook (docs/design/09-ui-flow.md 6f): the game's one reference, as pages "Handbook/<section>"
// with the section's subtabs as pills and one search box over every entry. Each entry is built from what the game
// runs: the rulebook from the active rules (World::rules), the key dates from this league year's calendar, the
// ratings' definitions from the Person Bible (data/handbook/definitions.json), the concepts from the scheme data.
// Systems show which way each factor pushes, never a formula (6f), and only for systems whose factors are ruled.

#include <algorithm>
#include <cctype>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/rules.h"
#include "footballmgmt/settings.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

struct Entry {
    std::string section, tab, title;
    std::vector<Span> lines;
    std::string link; // a "go:" to where it's worked on ("" none)
    bool mark = false; // the current phase / today
    int day = 0;       // Key dates: the day it falls on (they're listed in date order)
};

std::string yes(bool b) { return b ? "Yes" : "No"; }
std::string lower(std::string s)
{
    for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

const char* ot_words(OvertimeFormat f)
{
    switch (f) {
    case OvertimeFormat::SuddenDeath: return "sudden death: the first score wins";
    case OvertimeFormat::ModifiedFirstPossession: return "modified sudden death: a first-possession field goal gives the other team a possession";
    case OvertimeFormat::BothPossess: return "both teams get the ball at least once";
    case OvertimeFormat::Alternating: return "alternating possessions from a set yard line";
    }
    return "";
}

std::string penalty_name(std::string k)
{
    for (auto& c : k)
        if (c == '_') c = ' ';
    if (!k.empty()) k[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(k[0])));
    return k;
}

void key_dates(const GameSession& s, std::vector<Entry>& out)
{
    const World& w = s.w();
    const LeagueYearDates& y = w.year;
    const int today = w.today;
    // intro cards seen (6f: the card is kept here once you've seen it)
    auto card = [&](Entry& e, const std::string& hint) {
        if (!s.options().hintsSeen.count(hint)) return;
        if (const Hint* h = hint_for(hint))
            for (const auto& l : h->lines) e.lines.push_back(span(l, Tone::Muted));
    };
    for (std::size_t i = 0; i < y.preseasonGames.size(); ++i)
        out.push_back({"Key dates", "Offseason", date_label(y.preseasonGames[i]) + ": preseason game " + std::to_string(i + 1), {span("A preseason game: starters usually play little.")}, "go:Home/Preseason plan", today == y.preseasonGames[i], y.preseasonGames[i]});
    for (const auto& e : y.events) {
        Entry x{"Key dates", e.day >= y.opener ? "Regular season" : "Offseason", date_label(e.day) + ": " + e.name, {}, "", today == e.day, e.day};
        const std::string id = lower(e.id + " " + e.name);
        if (id.find("draft") != std::string::npos) card(x, "draft"), x.link = "go:Scouting/Draft room";
        else if (id.find("free") != std::string::npos && id.find("agency") != std::string::npos) card(x, "free_agency"), x.link = "go:Transactions/Free agency";
        else if (id.find("cut") != std::string::npos) card(x, "cutdown"), x.link = "go:Team/Roster";
        else if (id.find("tag") != std::string::npos || id.find("expir") != std::string::npos) card(x, "expiring"), x.link = "go:Transactions/Expiring contracts";
        if (x.lines.empty()) x.lines.push_back(span("A league date this year.", Tone::Muted));
        out.push_back(std::move(x));
    }
    if (y.tradeDeadline > 0) {
        Entry x{"Key dates", "Regular season", date_label(y.tradeDeadline) + ": trade deadline", {span("The last day for trades this season.")}, "go:Transactions/Trades", today == y.tradeDeadline, y.tradeDeadline};
        card(x, "trade_deadline");
        out.push_back(std::move(x));
    }
    for (std::size_t i = 0; i < y.weekGames.size(); ++i) {
        Entry x{"Key dates", "Regular season", date_label(y.weekGames[i]) + fmt(": week %d", static_cast<int>(i + 1)), {span("Game day for every club not on a bye.")}, "", today == y.weekGames[i], y.weekGames[i]};
        if (i == 0) card(x, "game_day");
        out.push_back(std::move(x));
    }
    const auto& names = w.L.playoffRoundNames;
    for (std::size_t i = 0; i < y.playoffRounds.size(); ++i) {
        const std::string n = i < names.size() ? names[i] : fmt("Round %d", static_cast<int>(i + 1));
        out.push_back({"Key dates", "Playoffs", date_label(y.playoffRounds[i]) + ": " + n,
                       {span(i + 1 == y.playoffRounds.size() ? "The championship game." : "Win and advance; lose and the season is over.")}, "", today == y.playoffRounds[i], y.playoffRounds[i]});
    }
}

void rulebook(const GameSession& s, std::vector<Entry>& out)
{
    const World& w = s.w();
    const Rules& r = w.rules;
    const std::string R = "Rulebook";
    // Changes: only the rule changes voted in by the league, newest first
    std::vector<const Transaction*> ch;
    for (const auto& t : w.log)
        if (t.kind == "rules") ch.push_back(&t);
    for (auto it = ch.rbegin(); it != ch.rend(); ++it)
        out.push_back({R, "Changes", date_label((*it)->day), {span((*it)->detail)}, "go:League/News"});
    if (ch.empty()) out.push_back({R, "Changes", "No changes yet", {span("The competition committee votes each offseason; what passes is listed here, newest first.", Tone::Muted)}});

    const auto& T = r.timing;
    out.push_back({R, "On-field", "Scoring", {span(fmt("Touchdown %d, field goal %d, safety %d, extra point %d, two-point try %d (from the %d).", r.scoring.touchdown, r.scoring.fieldGoal, r.scoring.safety, r.scoring.pointAfter, r.scoring.twoPoint, r.scoring.twoPointYardLine)),
                                                   span("Why it matters to you: the try decision and late-game math follow these values.", Tone::Muted)}});
    out.push_back({R, "On-field", "Clock", {span(fmt("%d-minute quarters, a %d-second play clock (%d after a stoppage), %d timeouts a half%s.", T.quarterMinutes, T.playClockSeconds, T.playClockAfterStoppageSeconds, T.timeoutsPerHalf, T.twoMinuteWarning ? ", a two-minute warning" : "")),
                                             span(T.tenSecondRunoff ? "A 10-second runoff applies to some late fouls and stoppages." : "No 10-second runoff.", Tone::Muted)}});
    out.push_back({R, "On-field", "Overtime", {span(fmt("Regular season: %s, %d minutes%s.", ot_words(r.overtime.regularSeasonFormat), r.overtime.lengthMinutes, r.overtime.tiesAllowedRegularSeason ? "; ties stand" : "")),
                                                span(fmt("Playoffs: %s, %d-minute periods until there's a winner.", ot_words(r.overtime.playoffFormat), r.overtime.playoffLengthMinutes))}});
    out.push_back({R, "On-field", "Kickoffs", {span(fmt("From the %d; a touchback comes out to the %d. %s kickoffs.", r.kicking.kickoffYardLine, r.kicking.kickoffTouchbackYardLine, r.kicking.kickoffStyle == KickoffStyle::Modern ? "Set-up (modern)" : "Classic")),
                                                span(r.kicking.onsideKick ? (r.kicking.onsideOnlyWhenTrailingInFourthQuarter ? "Onside kicks only when trailing in the fourth quarter." : "Onside kicks allowed.") : "No onside kicks.", Tone::Muted)}});
    out.push_back({R, "On-field", "Downs and the field", {span(fmt("%d downs to gain %d yards. Punt touchbacks to the %d.", r.downsAndField.downs, r.downsAndField.yardsToGain, r.downsAndField.puntTouchbackYardLine))}});
    out.push_back({R, "On-field", "Replay", {span(fmt("%d coach's challenges a game (one more after %d successes, up to %d).", r.replay.coachChallengesPerGame, r.replay.extraChallengeAfterSuccesses, r.replay.maxChallenges)),
                                              span(r.replay.boothReviewScoringPlays ? "Every scoring play and turnover is reviewed from the booth." : "", Tone::Muted)}});
    for (const auto& pen : r.penalties) {
        if (!pen.enabled) continue;
        std::string what = pen.yards > 0 ? fmt("%d yards", pen.yards) : "spot of the foul";
        if (pen.autoFirstDown) what += ", automatic first down on the defense";
        if (pen.lossOfDown) what += ", loss of down on the offense";
        if (pen.personalFoul) what += " (a personal foul)";
        if (pen.ejection != "never") what += pen.ejection == "always" ? "; the player is ejected" : "; a flagrant one ejects";
        out.push_back({R, "Penalties", penalty_name(pen.key), {span(what)}});
    }
    const auto& ro = r.roster;
    out.push_back({R, "Roster", "Roster sizes", {span(fmt("%d in season (%d dress on game day; %d without 8 offensive linemen). %d in the offseason.", ro.rosterSize, ro.gameDayActives, ro.gameDayActivesWithoutEightOffensiveLinemen, ro.offseasonRosterSize)),
                                                   span("Why it matters to you: the cut-down to the in-season size comes before week 1.", Tone::Muted)},
                   "go:Team/Roster"});
    out.push_back({R, "Roster", "Practice squad", {span(fmt("%d players (up to %d veterans). %d may be elevated for a game, each player up to %d times a season.", ro.practiceSquadSize, ro.practiceSquadVeterans, ro.elevationsPerGame, ro.elevationsPerPlayerPerSeason))},
                   "go:Transactions/Practice squad"});
    out.push_back({R, "Roster", "Injured reserve", {span(fmt("Out at least %d games; %d players a season may return (each player up to %d times).", ro.injuredReserveMinGames, ro.injuredReserveReturns, ro.injuredReserveReturnsPerPlayer))}, "go:Team/Injuries"});
    out.push_back({R, "Roster", "Waivers", {span(fmt("Claims in reverse standings order (draft order through week %d); a claim period of %d hours.", r.waivers.draftOrderThroughWeek, r.waivers.claimPeriodHours))}, "go:Transactions/Waivers"});
    const auto& lc = r.leagueAndCap;
    out.push_back({R, "Cap and contracts", "The salary cap", {span(lc.capEnabled ? "A cap of " + money(lc.capAmount) + fmt(" this year, with a floor at %.0f %% of it.", lc.capFloorPercent) : "No salary cap."),
                                                              span(lc.capRollover ? "Unused cap room rolls over to next year." : "Unused room doesn't roll over.", Tone::Muted),
                                                              span(lc.offseasonCapRule == OffseasonCapRule::Top51 ? fmt("In the offseason only the top %d cap numbers count.", lc.top51Count) : "", Tone::Muted)},
                   "go:Transactions/Cap"});
    out.push_back({R, "Cap and contracts", "Tags and rookie deals", {span("Franchise tag: " + yes(lc.franchiseTag) + ". Transition tag: " + yes(lc.transitionTag) + ". Rookie wage scale: " + yes(lc.rookieScale) + "."),
                                                                    span(fmt("Rookies may extend after %d seasons.", lc.rookieExtensionAfterYears), Tone::Muted)},
                   "go:Transactions/Expiring contracts"});
    out.push_back({R, "Cap and contracts", "Trades", {span(fmt("The deadline falls after week %d. Picks up to %d drafts ahead may be traded.", lc.tradeDeadlineWeek, lc.tradeFutureDrafts))}, "go:Transactions/Trades"});
    out.push_back({R, "Cap and contracts", "The season", {span(fmt("%d regular-season games, %d preseason. %d teams make the playoffs (%d byes)%s.", lc.seasonGames, lc.preseasonGames, lc.playoffTeams, lc.playoffByes, lc.playoffReseed ? ", reseeded each round" : ""))}});
    out.push_back({R, "Draft", "The draft", {span("Seven rounds, in reverse order of the standings (the playoffs by the round you went out)."),
                                              span(lc.rookieScale ? "Every pick signs a scale contract set by his slot." : "Picks negotiate their own deals.", Tone::Muted)},
                   "go:Scouting/Draft room"});
    out.push_back({R, "Discipline", "Your club's code", {span("Your code of conduct sets fines and benches for missed practices, lateness and other breaks; you set it before camp and it is announced there.")}, "go:Team/Locker room"});
    out.push_back({R, "Discipline", "The league office", {span("The commissioner rules on conduct off the field: fines and suspensions show in the news.")}, "go:League/News"});
}

void ratings(const GameSession& s, std::vector<Entry>& out)
{
    const World& w = s.w();
    std::map<std::string, std::string> defs;
    try {
        for (const auto& d : w.dir.cached("handbook/definitions.json").at("definitions")) defs[d.value("key", "")] = d.value("definition", "");
    } catch (...) {
    }
    try {
        for (const auto& g : w.dir.cached("players/ratings.json").at("groups")) {
            const std::string group = g.value("label", "");
            for (const auto& rt : g.at("ratings")) {
                const std::string key = rt.value("key", "");
                auto it = defs.find(key);
                Entry e{"Ratings", "Player ratings", rt.value("label", key), {}};
                e.lines.push_back(span(it != defs.end() ? it->second : "Definition still to come (the Person Bible hasn't ruled it).", it != defs.end() ? Tone::Plain : Tone::Muted));
                e.lines.push_back(span(group + " · 0-99, read through your scouts' and coaches' eyes (the meter says how sure they are).", Tone::Muted));
                out.push_back(std::move(e));
            }
        }
    } catch (...) {
    }
    if (auto it = defs.find("leadership"); it != defs.end()) out.push_back({"Ratings", "Traits", "Leadership", {span(it->second)}});
    if (auto it = defs.find("motor"); it != defs.end()) out.push_back({"Ratings", "Traits", "Motor", {span(it->second), span("A 1-20 trait: not in role grades or overalls.", Tone::Muted)}});
}

void concepts(const GameSession& s, std::vector<Entry>& out)
{
    const World& w = s.w();
    try {
        const Json& sc = w.dir.cached("schemes/schemes.json");
        for (const auto& [side, tab] : {std::pair<const char*, const char*>{"offence", "Offense"}, {"defence", "Defense"}, {"coverage", "Defense"}}) {
            for (const auto& f : sc.value(side, Json::array())) {
                Entry e{"Concepts", tab, f.value("label", f.value("id", "")), {}};
                std::vector<std::string> runs, passes;
                for (const auto& pl : f.value("playbook", Json::array())) (pl.value("kind", "") == "run" ? runs : passes).push_back(pl.value("name", "") + " (" + pl.value("concept", "") + ")");
                auto join = [](const std::vector<std::string>& v) {
                    std::string o;
                    for (const auto& x : v) o += (o.empty() ? "" : ", ") + x;
                    return o;
                };
                if (!passes.empty()) e.lines.push_back(span("Passes: " + join(passes)));
                if (!runs.empty()) e.lines.push_back(span("Runs: " + join(runs)));
                if (e.lines.empty()) e.lines.push_back(span(std::string(side) == "coverage" ? "A coverage family your defensive coordinator may bring." : "A front your defensive coordinator may bring.", Tone::Muted));
                out.push_back(std::move(e));
            }
        }
    } catch (...) {
    }
    out.push_back({"Concepts", "Special teams", "Kickoffs, punts and kicks", {span("The rules for each are in the Rulebook's On-field tab; diagrams come later.", Tone::Muted)}, "go:Handbook/Rulebook?tab=On-field"});
}

void contract_helper(const GameSession& s, std::vector<Entry>& out)
{
    const auto& lc = s.w().rules.leagueAndCap;
    const std::string C = "Contract helper", T = "Terms explained";
    out.push_back({C, T, "Signing bonus and proration", {span("A signing bonus is paid now but counts against the cap spread evenly over the contract's years.")}});
    out.push_back({C, T, "Guarantees", {span("Guaranteed money is owed even if the player is cut; the rest of a deal goes away when he's released.")}});
    out.push_back({C, T, "Dead money", {span("Cap charges left behind by a player no longer on the team (his unpaid proration and guarantees).")}, "go:Transactions/Cap"});
    out.push_back({C, T, "Void years", {span("Extra years added only to spread a bonus; they void before they're played, and what's left of the bonus counts then.")}});
    out.push_back({C, T, "Restructure", {span("Turning salary into bonus lowers this year's cap number and pushes cap charges into later years.")}});
    out.push_back({C, T, "Front-loading and back-loading", {span("More money early uses this year's room and frees later years; back-loading does the opposite.")}});
    out.push_back({C, "Tags and tenders", "Franchise and transition tags", {span(lc.franchiseTag ? "A one-year tag keeps a player whose contract ends: the franchise tag stops other offers; the transition tag lets you match them." : "This league has no franchise tag.")}, "go:Transactions/Expiring contracts"});
    out.push_back({C, "Tags and tenders", "Rookie contracts", {span(lc.rookieScale ? "Drafted rookies sign set contracts by draft slot." : "Rookies negotiate their own contracts."),
                                                               span(fmt("Extensions open after %d seasons.", lc.rookieExtensionAfterYears), Tone::Muted)}});
}

void systems(std::vector<Entry>& out)
{
    const std::string S = "Systems";
    out.push_back({S, "Systems", "Fog of war", {span("You see other people through your staff: a rating is an estimate, and the four-block meter beside it shows how sure they are."),
                                                 span("More looks (practice reports, scouting assignments, visits) usually make an estimate surer. Your own players are read best.", Tone::Muted)}});
    out.push_back({S, "Systems", "The staff pop-up", {span("Your staff act for your club only in the areas you hand them. Anywhere else, a pop-up says what they'd do: their fix this once, hand them the area, or leave it to you."),
                                                       span("Some decisions can't wait (a roster over the limit): then Continue holds until it's settled.", Tone::Muted)},
                   "go:Staff/Duties"});
    out.push_back({S, "Systems", "Saves", {span("The game saves at every stop; there's no rewinding a week. You can rename and delete saves from Save and load.")}, "go:Home/Saves"});
    out.push_back({S, "Systems", "First-season guidance", {span("A short hint the first time you reach each major stop. Turn it off in Settings > Game.")}, "go:Settings/Game"});
}

} // namespace

bool handbook_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section != "Handbook") return false;
    static const std::vector<std::pair<std::string, std::vector<std::string>>> layout = {
        {"Key dates", {"Regular season", "Playoffs", "Offseason"}},
        {"Rulebook", {"Changes", "On-field", "Penalties", "Roster", "Cap and contracts", "Draft", "Discipline"}},
        {"Concepts", {"Offense", "Defense", "Special teams"}},
        {"Ratings", {"Player ratings", "Traits"}},
        {"Contract helper", {"Terms explained", "Tags and tenders"}},
        {"Systems", {"Systems"}},
    };
    std::vector<std::string> tabsOf;
    for (const auto& [sec, ts] : layout)
        if (sec == p.screen) tabsOf = ts;
    if (tabsOf.empty()) return false;

    std::vector<Entry> all;
    key_dates(s, all);
    rulebook(s, all);
    concepts(s, all);
    ratings(s, all);
    contract_helper(s, all);
    systems(all);

    std::vector<Button> secs;
    for (const auto& [sec, ts] : layout) secs.push_back({sec, "go:Handbook/" + sec, sec == p.screen});
    p.blocks.push_back(buttons_block(secs));

    const std::string q = lower(arg(a, "q"));
    Block search;
    search.kind = Block::Kind::Input;
    search.input = arg(a, "q");
    search.buttons.push_back({"Search the Handbook", "arg:q="});
    if (!q.empty()) search.buttons.push_back({"Clear", "arg:q=;cleared=1"}); // not ending in '=': the typed text isn't added
    p.blocks.push_back(search);

    auto entry_block = [&](const Entry& e, bool where) {
        Block b = text_block(e.title, e.lines);
        if (where) b.text.insert(b.text.begin(), span(e.section + " > " + e.tab, Tone::Accent));
        if (e.mark) b.text.insert(b.text.begin(), span("Now", Tone::Good, true));
        p.blocks.push_back(b);
        if (!e.link.empty()) p.blocks.push_back(buttons_block({{"Go there", e.link}}));
    };

    if (!q.empty()) {
        int n = 0;
        for (const auto& e : all) {
            std::string hay = lower(e.title + " " + e.section + " " + e.tab);
            for (const auto& l : e.lines) hay += " " + lower(l.text);
            if (hay.find(q) == std::string::npos) continue;
            if (++n > 40) break;
            entry_block(e, true);
        }
        if (!n) p.blocks.push_back(text_block("", {span("Nothing in the Handbook matches \"" + arg(a, "q") + "\".", Tone::Muted)}));
        return true;
    }

    // the rulebook opens on its changes only once there are some (a first season opens on the field's rules)
    bool changed = false;
    for (const auto& e : all) changed = changed || (e.section == "Rulebook" && e.tab == "Changes" && e.title != "No changes yet");
    std::string tab = arg(a, "tab", p.screen == "Rulebook" && !changed ? "On-field" : tabsOf.front());
    if (std::find(tabsOf.begin(), tabsOf.end(), tab) == tabsOf.end()) tab = tabsOf.front();
    if (tabsOf.size() > 1) p.blocks.push_back(tabs("tab", tabsOf, tab));
    if (p.screen == "Key dates") p.blocks.push_back(text_block("", {span("This league year, in date order. A stop's intro card is kept here once you've seen it.", Tone::Muted)}));
    if (p.screen == "Rulebook") p.blocks.push_back(text_block("", {span("Written from this league's rules as they stand (" + s.w().rules.name + "); they change only by the committee's votes.", Tone::Muted)}));
    if (p.screen == "Systems") p.blocks.push_back(text_block("", {span("Which way things push, not the formulas: the numbers stay free to tune.", Tone::Muted)}));
    std::vector<const Entry*> shown;
    for (const auto& e : all)
        if (e.section == p.screen && e.tab == tab) shown.push_back(&e);
    if (p.screen == "Key dates") // date order (titles start with the date; the day is what sorts)
        std::stable_sort(shown.begin(), shown.end(), [](const Entry* x, const Entry* y) { return x->day < y->day; });
    for (const Entry* e : shown) entry_block(*e, false);
    if (shown.empty()) p.blocks.push_back(text_block("", {span("Nothing here yet.", Tone::Muted)}));
    return true;
}

} // namespace fmgmt::ui::pg
