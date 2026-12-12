// The booth over whole AI games (#110 C checks): the line files load cleanly; every scrimmage snap gets its set-up and
// live call; every spotted number brackets the truth; the same seed says the same thing; the analyst speaks on some
// snaps, not all; the crowd gets room.
#include <doctest/doctest.h>

#include <algorithm>
#include <cctype>
#include <map>
#include <regex>
#include <set>
#include <sstream>

#include "footballcall/broadcast.h"
#include "footballcall/words.h"
#include "footballsim/passplay.h"

using namespace fcall;

namespace {
BoothInfo info(std::uint64_t seed)
{
    BoothInfo b;
    b.team = {"Freedom", "Founders"};
    b.city = {"Boston", "Philadelphia"};
    b.seed = seed;
    b.full_name = [](int t, int p) { return std::string(t == 0 ? "Home" : "Away") + " Player" + std::to_string(p + 3); };
    b.last_name = [](int t, int p) { return std::string(t == 0 ? "H" : "A") + std::to_string(p + 3); };
    return b;
}
fsim::GameSetup setup(std::uint64_t seed)
{
    fsim::GameSetup s;
    s.seed = seed;
    s.teams[0].name = "Home";
    s.teams[1].name = "Away";
    return s;
}
} // namespace

TEST_CASE("the line files load with no problems")
{
    const RuleSet rs = load_rules();
    for (const std::string& e : rs.errors()) MESSAGE(e);
    CHECK(rs.errors().empty());
    CHECK(rs.rules().size() > 100);
}

TEST_CASE("a called game: every snap gets its set-up and its live call, the numbers are true, the analyst picks his spots")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int snaps = 0, analyst = 0, angle = 0, lines = 0;
    double silent = 0, gaps = 0;
    for (std::uint64_t seed : {41ull, 42ull, 43ull}) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        std::map<int, std::set<std::string>> by_snap;
        std::map<int, double> spoken;
        for (const Line& l : b.booth->lines()) {
            by_snap[l.snap].insert(l.slot);
            spoken[l.snap] += l.seconds;
            ++lines;
            CHECK(!l.text.empty());
            CHECK(l.text.find('{') == std::string::npos);
            // Rob 2026-12-01: surnames only in the game action (full names off the field: stories, segments, injuries,
            // interviews; 2026-12-03), and a gain is said with its unit, never a bare "Nearly thirty."
            if (l.slot != "story" && l.slot != "segment" && l.slot != "note" && l.slot != "angle" && l.slot != "injury" &&
                l.slot != "interview" && l.rule.rfind("seg.", 0) != 0 && l.rule.rfind("story.", 0) != 0 && l.rule.rfind("injuf.", 0) != 0)
                CHECK_MESSAGE(l.text.find(" Player") == std::string::npos, l.text);
            // the crew by full name, no resume (Rob 2026-12-01; voice bible 2026-12-04: a name, not a resume)
            if (l.rule.rfind("seg.open", 0) == 0 && l.rule.find("analyst") == std::string::npos) {
                const bool who = l.text.find("Quinn Marlow") != std::string::npos && l.text.find("Dale Harmon") != std::string::npos &&
                                 l.text.find("linebacker") == std::string::npos;
                CHECK_MESSAGE(who, l.text);
            }
            // a false start: the flag before the snap, and where it looks to be
            if (l.rule == "pen.false_start") CHECK_MESSAGE(l.text.find("before the") != std::string::npos, l.text);
            static const std::regex bare(R"((^|[.!] )(About|Nearly|Just over) [a-z-]+[.!])");
            if (l.slot == "live") CHECK_MESSAGE(!std::regex_search(l.text, bare), l.text);
        }
        for (std::size_t i = 0; i < plays.size(); ++i) {
            const fsim::PlayKind k = plays[i].kind;
            if (k != fsim::PlayKind::Pass && k != fsim::PlayKind::Run && k != fsim::PlayKind::Scramble && k != fsim::PlayKind::Sack) continue;
            ++snaps;
            const auto& s = by_snap[int(i)];
            CHECK_MESSAGE(s.count("set-up") == 1, "snap " << i);
            CHECK_MESSAGE(s.count("live") == 1, "snap " << i);
            analyst += s.count("analyst") > 0;
            angle += s.count("angle") > 0;
            gaps += 38;
            silent += std::max(0.0, 38 - spoken[int(i)]);
        }
        for (const Booth::Said& sd : b.booth->spotted()) CHECK_MESSAGE(sd.spoken.contains(sd.truth), sd.truth << " said as " << sd.spoken.text);
        // The spot (Rob 2026-12-01: "spot as fact"): the result's yard line is where the play ended.
        for (const Line& l : b.booth->lines()) {
            if (l.slot != "result" || l.snap < 0 || l.snap >= int(plays.size())) continue;
            if (l.rule != "res.next" && l.rule != "res.first.spot" && l.rule != "res.second.short") continue;
            const fsim::PlayRecord& p = plays[std::size_t(l.snap)];
            const int end = std::clamp(int(p.yardline) + int(p.yards), 1, 99);
            const std::string want = end == 50 ? "midfield" : number_words(end < 50 ? end : 100 - end);
            CHECK_MESSAGE(l.text.find(want) != std::string::npos, l.text << " (ended at " << end << ")");
        }
        // ...and the next set-up doesn't say that spot again (the down, yes; the yard line, no)
        std::string spot_words_said, spot_rule;
        int spot_snap = -1;
        for (const Line& l : b.booth->lines()) {
            if (l.slot == "result") {
                spot_rule = l.rule + " snap " + std::to_string(l.snap);
                spot_snap = l.snap;
                const std::size_t at = l.text.rfind(" the "); // (the spot is last: "That moves the chains, to the forty.")
                spot_words_said = (l.rule == "res.next" || l.rule == "res.first.spot" || l.rule == "res.second.short") && at != std::string::npos
                                      ? l.text.substr(at + 5, l.text.find_first_of(".,", at + 5) - at - 5)
                                      : std::string();
            } else if (l.slot == "set-up" && !spot_words_said.empty() && l.snap == spot_snap + 1) {
                // (a yard line, not a distance: "second and ten" is the down; not a margin: "up six"; not points: "want seven"; the very next
                // snap only: a flag or a timeout between may say the spot again)
                bool again = false;
                for (const char* end : {".", ","})
                    for (std::size_t at = l.text.find(" " + spot_words_said + end); at != std::string::npos;
                         at = l.text.find(" " + spot_words_said + end, at + 1))
                        again = again || !((at >= 4 && l.text.compare(at - 4, 4, " and") == 0) || (at >= 3 && l.text.compare(at - 3, 3, " up") == 0) ||
                                           (at >= 5 && l.text.compare(at - 5, 5, " down") == 0) || (at >= 3 && l.text.compare(at - 3, 3, " by") == 0) ||
                                           (at >= 5 && l.text.compare(at - 5, 5, " want") == 0)); // ("they want seven": points)
                CHECK_MESSAGE(!again, l.text << " (the result just said " << spot_words_said << ", " << spot_rule << "; " << l.rule << " snap " << l.snap << ")");
                spot_words_said.clear();
            }
        }
    }
    MESSAGE("snaps " << snaps << ", lines " << lines << ", analyst on " << 100.0 * analyst / snaps << "% of snaps, angles " << angle
                     << ", quiet " << 100.0 * silent / gaps << "% of the time between snaps");
    CHECK(analyst > snaps / 10);
    CHECK(analyst < snaps * 3 / 4);
    CHECK(silent / gaps > 0.4);
}

TEST_CASE("the same seed calls the same game")
{
    const RuleSet rs = load_rules();
    const Broadcast a = broadcast_game(setup(7), rs, info(7)), b = broadcast_game(setup(7), rs, info(7));
    REQUIRE(a.booth->lines().size() == b.booth->lines().size());
    for (std::size_t i = 0; i < a.booth->lines().size(); ++i) CHECK(a.booth->lines()[i].text == b.booth->lines()[i].text);
}

TEST_CASE("live set-up: the set-up line comes before the snap, once, and the rest of the snap follows")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    const Broadcast b = broadcast_game(setup(19), rs, info(19), true);
    const auto& plays = b.game->plays();
    std::map<int, std::vector<std::string>> slots;
    for (const Line& l : b.booth->lines()) slots[l.snap].push_back(l.slot);
    int snaps = 0;
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const fsim::PlayKind k = plays[i].kind;
        if (k != fsim::PlayKind::Pass && k != fsim::PlayKind::Run && k != fsim::PlayKind::Scramble && k != fsim::PlayKind::Sack) continue;
        ++snaps;
        const auto& s = slots[int(i)];
        CHECK_MESSAGE(std::count(s.begin(), s.end(), std::string("set-up")) == 1, "snap " << i);
        // The set-up before the live call.
        const auto su = std::find(s.begin(), s.end(), std::string("set-up")), lv = std::find(s.begin(), s.end(), std::string("live"));
        CHECK(su < lv);
    }
    CHECK(snaps > 100);
    // the analyst reads the look on the field before the snap in a live game too
    int reads = 0;
    for (std::uint64_t seed = 51; seed <= 54; ++seed) {
        const Broadcast g = broadcast_game(setup(seed), rs, info(seed), true); // (kept alive: its booth owns the lines)
        for (const Line& l : g.booth->lines())
            if (l.rule.rfind("read.", 0) == 0) {
                ++reads;
                CHECK(l.at < 0.3);
            }
    }
    MESSAGE("live reads: " << reads);
    CHECK(reads > 0);
}

// #110 C3 stories: the stories away from the field - the matchup before kickoff, each quarterback's season before his first
// snap, a team's season, its last game, the last meeting and what's at stake late.
TEST_CASE("stories: the matchup, the quarterbacks' seasons, the teams' seasons, told once each and before a snap")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    BoothInfo b = info(23);
    b.season[0].facts = {{"wins", 6}, {"losses", 2}, {"games", 8}, {"streak", 3}, {"last_result", 1}, {"last_pf", 31}, {"last_pa", 10},
                         {"div_rank", 1}, {"week", 9}};
    b.season[0].tokens = {{"last_opponent", "Comets"}};
    b.season[1].facts = {{"wins", 2}, {"losses", 6}, {"games", 8}, {"streak", -4}, {"last_result", -1}, {"last_pf", 17}, {"last_pa", 20},
                         {"div_rank", 3}, {"week", 9}};
    b.season[1].tokens = {{"last_opponent", "Pilots"}};
    b.matchup.facts = {{"division", 1}, {"rival", 1}, {"meetings", 3}, {"home_wins", 2}, {"away_wins", 1}, {"last", 1},
                       {"last_home_won", 0}, {"last_home_score", 20}, {"last_away_score", 27}, {"last_ago", 0}};
    b.background = [](int t, int p, Facts& f, Tokens&) {
        if (p != fsim::kPersonQB) return;
        f["season_games"] = 8;
        f["season_pass_yds"] = t == 0 ? 2140 : 1530;
        f["season_pass_td"] = t == 0 ? 15 : 7;
        f["season_int"] = t == 0 ? 3 : 9;
    };
    const Broadcast g = broadcast_game(setup(23), rs, b);
    std::map<std::string, int> said;
    std::vector<const Line*> stories;
    for (const Line& l : g.booth->lines()) {
        if (l.slot != "story" && l.rule.rfind("story.", 0) != 0) continue;
        stories.push_back(&l);
        ++said[l.rule];
        CHECK(l.text.find('{') == std::string::npos);
        MESSAGE(l.rule << ": " << l.text);
    }
    REQUIRE(!stories.empty());
    // The line link (voice bible 2026-12-04: a line answers the line before): a line that picks up a subject comes
    // straight after a line on the same snap that said it; and the open has at least one.
    {
        const std::vector<Line>& all = g.booth->lines();
        int links = 0;
        for (std::size_t i = 0; i < all.size(); ++i) {
            if (all[i].link.empty()) continue;
            ++links;
            REQUIRE(i > 0);
            const Line& before = all[i - 1];
            CHECK(before.snap == all[i].snap);
            CHECK_MESSAGE(std::find(before.says.begin(), before.says.end(), all[i].link) != before.says.end(),
                          before.text << " -> " << all[i].text);
            MESSAGE("link " << all[i].link << ": " << before.text << " -> " << all[i].text);
        }
        CHECK(links >= 1);
    }
    // Before kickoff: the matchup (a rivalry, the rematch).
    CHECK(stories.front()->snap == -1);
    bool rematch = false;
    for (const Line* l : stories) rematch = rematch || (l->snap == -1 && l->text.find("twenty-seven to twenty") != std::string::npos);
    CHECK(rematch);
    // Each quarterback's season before his first snap, with his line.
    bool qb_home = false, qb_away = false;
    for (const Line* l : stories) {
        // (the whole line, or its parts: two quarterbacks' stories needn't share one sentence, Rob 2026-12-04)
        if (l->rule.rfind("story.qb", 0) != 0) continue;
        qb_home = qb_home || l->text.find("twenty-one hundred yards") != std::string::npos || l->text.find("fifteen touchdowns") != std::string::npos ||
                  l->text.find("three interceptions") != std::string::npos;
        qb_away = qb_away || l->text.find("fifteen hundred yards") != std::string::npos || l->text.find("seven touchdowns") != std::string::npos ||
                  l->text.find("nine interceptions") != std::string::npos;
    }
    CHECK(qb_home);
    CHECK(qb_away);
    // The teams' seasons: the home side's streak, the visitors' slide; the last game.
    bool home_streak = false, away_slide = false;
    for (const Line* l : stories) {
        home_streak = home_streak || l->rule.rfind("story.season.won_streak", 0) == 0; // (after the open's records: .after_preview)
        away_slide = away_slide || l->rule.rfind("story.season.lost_streak", 0) == 0;
    }
    // (a streak is told once a half: the open's take may have told the slide already)
    for (const Line& l : g.booth->lines()) away_slide = away_slide || l.rule == "seg.open.analyst.streaks"; // (its topic is the losing streak)
    CHECK(home_streak);
    CHECK(away_slide);
    // The record comes with its story (Rob 2026-12-01): the streak and who they beat, and the analyst's first word is
    // the reason to watch - the visiting quarterback's nine interceptions against the home side's three.
    bool record_why = false, open_why = false;
    for (const Line& l : g.booth->lines()) {
        record_why = record_why || (l.rule.rfind("story.season.won_streak", 0) == 0 && l.text.find("Comets") != std::string::npos &&
                                    (l.text.find("three straight") != std::string::npos || l.text.find("Three wins in a row") != std::string::npos));
        if (l.rule.rfind("seg.open.analyst", 0) == 0) {
            MESSAGE(l.rule << ": " << l.text);
            open_why = l.rule == "seg.open.analyst.qbs" && l.text.find("nine") != std::string::npos && l.text.find("three") != std::string::npos;
        }
    }
    CHECK(record_why);
    CHECK(open_why);
    // Each story once; all before the snap they belong to.
    for (const auto& [rule, n] : said)
        if (rule.find(".why") == std::string::npos && rule.find("probowl") == std::string::npos) CHECK_MESSAGE(n <= 2, rule);
    for (const Line* l : stories)
        if (l->rule.rfind("final.", 0) != 0) CHECK_MESSAGE(l->at < 0, l->rule); // (the final word comes after the last play)
}

// #110 group 2: who's missing (the injury report) before kickoff and later, the backup quarterback's introduction, and
// the roster firsts on a player's first touch (a debut, a new team, playing hurt, the draft).
TEST_CASE("injuries and roster firsts: who's out before kickoff, the backup's start, firsts on first touch")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    BoothInfo b = info(23);
    auto out = [](int group, int rank, const char* name, const char* role, const char* inj, int timeline, int weeks) {
        BoothInfo::Story s;
        s.facts = {{"out_group", group}, {"out_rank", rank}, {"out_leader", rank == 2}, {"out_timeline", timeline}, {"out_weeks", weeks}};
        s.tokens = {{"out_name", name}, {"out_last", name}, {"out_pos", "x"}, {"out_role", role}, {"out_injury", inj},
                    {"out_timeline_words", "x"}};
        return s;
    };
    b.missing[0] = {out(1, 2, "Ray Okafor", "their starting quarterback", "an ankle injury", 1, 0),
                    out(3, 2, "Lee Banks", "their leading receiver", "a hamstring injury", 2, 0)};
    b.missing[1] = {out(8, 1, "Tom Vance", "their starting cornerback", "a knee injury", 3, 0)};
    // Every skill player at home has a first to tell; the away side's are veterans with nothing new.
    b.background = [](int t, int p, Facts& f, Tokens& k) {
        if (t != 0) return;
        if (p == fsim::kPersonQB) f["first_start"] = 1;
        else if (p == fsim::kPersonReceiver) f["debut"] = 1;
        else if (p == fsim::kPersonReceiver + 1) f["new_team"] = 1, k["old_team"] = "Pilots";
        else if (p == fsim::kPersonReceiver + 2) f["inj_status"] = 1, k["inj_injury"] = "a groin injury";
        else if (p == fsim::kPersonReceiver + 3) f["draft_pick"] = 3, k["pick_words"] = "the third overall pick in this year's draft";
    };
    const Broadcast g = broadcast_game(setup(23), rs, b);
    std::map<std::string, int> said;
    bool qb_out = false, receiver_out = false, corner_out = false, backup = false;
    for (const Line& l : g.booth->lines()) {
        if (l.rule.rfind("missing", 0) == 0 || l.rule.rfind("ang.roster", 0) == 0 || l.rule.rfind("story.qb.", 0) == 0) {
            ++said[l.rule];
            MESSAGE(l.rule << ": " << l.text);
            CHECK(l.text.find('{') == std::string::npos);
        }
        if (l.rule.rfind("missing", 0) == 0 && l.rule.find(".why") == std::string::npos) {
            qb_out = qb_out || (l.snap == -1 && l.text.find("Ray Okafor") != std::string::npos && l.text.find("ankle") != std::string::npos);
            receiver_out = receiver_out || l.text.find("Lee Banks") != std::string::npos;
            corner_out = corner_out || (l.snap == -1 && l.text.find("Tom Vance") != std::string::npos);
            CHECK(l.at < 0);
        }
        if (l.rule.rfind("story.qb.backup", 0) == 0) backup = l.text.find("Ray Okafor") != std::string::npos;
    }
    CHECK(qb_out);       // the most notable one before kickoff
    CHECK(corner_out);   // the other team's too
    CHECK(said["missing.season"] == 1); // the corner is out for the season
    CHECK(receiver_out); // the second key player at a later drive start
    CHECK(said["missing.also"] == 1);
    CHECK(backup);       // the backup's introduction names the starter he replaces
    // Roster firsts: each player's once, on his first touch; nothing about the away side's veterans.
    int firsts = 0;
    for (const auto& [rule, n] : said)
        if (rule.rfind("ang.roster", 0) == 0) {
            CHECK_MESSAGE(n == 1, rule);
            firsts += n;
        }
    CHECK(firsts >= 2); // (the draft pick's angle is a 70% chance)
}

// #110 groups 3-5: the league's ranks, the coach, the place and the trip, the analyst's key (told and checked), the
// day's other scores at the breaks, the final word on the race, a milestone reached live and ties across the field.
TEST_CASE("the league around the game: ranks, coach, place, the key, scores elsewhere, the final word, milestones, ties")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    BoothInfo b = info(29);
    for (int t : {0, 1}) {
        Facts& f = b.season[std::size_t(t)].facts;
        f = {{"wins", 9}, {"losses", 3}, {"games", 12}, {"week", 13}, {"team_count", 32}, {"rank_rush", t == 0 ? 1 : 20},
             {"rank_rush_def", t == 0 ? 10 : 30}, {"low_rush_def", t == 0 ? 23 : 3}, {"rank_scoring", 12}, {"rank_scoring_def", 15},
             {"rank_pass", 14}, {"rank_pass_def", 16}, {"rank_sacks", 18}, {"rank_takeaways", 19}, {"coach_known", 1}, {"coach_new", t},
             {"coach_side", 2}, {"clinch_div_if_win", 1}, {"power_rank", t == 0 ? 2 : 9}};
        Tokens& k = b.season[std::size_t(t)].tokens;
        k = {{"rank_rush_nth", t == 0 ? "first" : "twentieth"}, {"rush_pg_words", "about a hundred and fifty yards a game"},
             {"rush_def_pg_words", "about a hundred and forty yards a game"}, {"coach", t == 0 ? "Dale Marlow" : "Ike Brandt"},
             {"coach_last", t == 0 ? "Marlow" : "Brandt"}, {"power_nth", t == 0 ? "second" : "ninth"}, {"last_opponent", "Comets"}};
    }
    b.place.facts = {{"roof", 2}, {"named", 1}, {"capacity", 70000}, {"tz_diff", 3}};
    b.place.tokens = {{"stadium", "Harbor Dome"}, {"surface_words", "artificial turf"}};
    // The day's other games: a division rival of the home team lost; one more from the conference.
    int asked = 0;
    b.elsewhere = [&asked]() {
        ++asked;
        BoothInfo::Story a, c;
        a.facts = {{"rival_side", 0}, {"rival_lost", 1}, {"margin", 7}, {"tie", 0}, {"same_conf", 1}};
        a.tokens = {{"game_id", "G7"}, {"winner", "Pilots"}, {"loser", "Monarchs"}, {"final_score", "twenty-four to seventeen"}, {"rival_team", "Freedom"}};
        c.facts = {{"rival_side", -1}, {"rival_lost", 0}, {"margin", 3}, {"tie", 0}, {"same_conf", 1}};
        c.tokens = {{"game_id", "G8"}, {"winner", "Comets"}, {"loser", "Larks"}, {"final_score", "twenty to seventeen"}};
        return std::vector<BoothInfo::Story>{a, c};
    };
    // The home quarterback is ten yards from three thousand; a home receiver played with an away player elsewhere.
    b.background = [](int t, int p, Facts& f, Tokens& k) {
        if (t == 0 && p == fsim::kPersonQB) {
            f["season_games"] = 12;
            f["season_pass_yds"] = 2990;
            f["season_pass_td"] = 18;
            f["season_int"] = 6;
        }
        if (t == 0 && p >= fsim::kPersonReceiver && p < fsim::kPersonReceiver + 5) {
            f["tie_kind"] = 1;
            f["tie_ago"] = 1;
            k["tie_name"] = "Tom Vance";
            k["tie_team"] = "Pilots";
        }
    };
    const Broadcast g = broadcast_game(setup(29), rs, b);
    std::map<std::string, int> said;
    std::vector<const Line*> keychecks, elsewhere;
    bool place = false, key = false, ranks = false, coach = false, milestone = false, ties = false, near = false;
    std::string final_line;
    for (const Line& l : g.booth->lines()) {
        ++said[l.rule];
        CHECK(l.text.find('{') == std::string::npos);
        if ((l.rule.rfind("place", 0) == 0 || l.rule.rfind("seg.open", 0) == 0) && l.snap == -1 && l.text.find("Harbor Dome") != std::string::npos) place = true; // the open names it now (review 2026-12-08)
        if (l.rule.rfind("key.", 0) == 0) key = l.snap == -1 && l.text.find("Freedom") != std::string::npos;
        if (l.rule.rfind("keycheck", 0) == 0) keychecks.push_back(&l);
        if (l.rule.rfind("elsewhere", 0) == 0) elsewhere.push_back(&l);
        if (l.rule.rfind("ranks.", 0) == 0) ranks = true;
        if (l.rule.rfind("coach", 0) == 0) coach = true;
        if (l.rule.rfind("final.", 0) == 0 && final_line.empty()) final_line = l.text;
        if (l.rule == "ang.milestone" || l.rule == "ang.milestone.career") milestone = milestone || l.text.find("three thousand passing yards") != std::string::npos;
        if (l.rule.rfind("ang.ties", 0) == 0) ties = l.text.find("Tom Vance") != std::string::npos && l.text.find("Pilots") != std::string::npos;
        if (l.rule == "story.qb.near") near = l.text.find("ten yards from three thousand") != std::string::npos;
        if (l.rule.rfind("place", 0) == 0 || l.rule.rfind("key.", 0) == 0 || l.rule.rfind("keycheck", 0) == 0 || l.rule.rfind("elsewhere", 0) == 0 ||
            l.rule.rfind("ranks.", 0) == 0 || l.rule.rfind("coach", 0) == 0 || l.rule.rfind("final.", 0) == 0 || l.rule.rfind("ang.milestone", 0) == 0 ||
            l.rule.rfind("ang.ties", 0) == 0 || l.rule.rfind("story.qb.near", 0) == 0 || l.rule.rfind("travel", 0) == 0)
            MESSAGE(l.rule << ": " << l.text);
    }
    CHECK(place);          // the stadium before kickoff
    CHECK(said["travel.tz"] == 1); // the visitors' trip across three time zones
    CHECK(key);            // the key: the home side, the league's best run game, against a bottom-three run defence
    CHECK(keychecks.size() == 2); // checked at the half and after the third
    CHECK(near);           // the quarterback comes in ten yards from three thousand
    CHECK(milestone);      // and gets there
    CHECK(ranks);
    CHECK(coach);
    // A tie is an angle: said only when there's room after the play it belongs to, so look over a few games for it.
    for (std::uint64_t seed = 30; !ties && seed < 36; ++seed) {
        const Broadcast more = broadcast_game(setup(seed), rs, b);
        for (const Line& l : more.booth->lines())
            if (l.rule.rfind("ang.ties", 0) == 0) ties = ties || (l.text.find("Tom Vance") != std::string::npos && l.text.find("Pilots") != std::string::npos);
    }
    CHECK(ties);
    // Scores from elsewhere at the breaks: the division rival's loss first, each game once.
    REQUIRE(elsewhere.size() == 2);
    CHECK(elsewhere[0]->rule == "elsewhere.rival_lost");
    CHECK(elsewhere[0]->text.find("Monarchs") != std::string::npos);
    CHECK(asked >= 2);
    // The final word: the winner clinches the division.
    CHECK(final_line.find("division") != std::string::npos);
}

TEST_CASE("stories: a game with no management behind it tells none")
{
    const RuleSet rs = load_rules();
    const Broadcast g = broadcast_game(setup(23), rs, info(23));
    for (const Line& l : g.booth->lines()) {
        CHECK_MESSAGE(l.rule.rfind("story.", 0) != 0, l.rule);
        // Rob 2026-12-01 "more why": the analyst's first word needs a reason; with nothing known, it isn't said.
        CHECK_MESSAGE(l.rule.rfind("seg.open.analyst", 0) != 0, l.rule << ": " << l.text);
    }
}

// #110 group 1: the game's own numbers - notes at quiet drive starts (third downs, the red zone, turnovers, a scoring
// run, possession, rushing, flags), timeouts in the two-minute drill, the teams' numbers at the quarter breaks.
TEST_CASE("the game's numbers: notes before a snap, each once; timeouts only late; team numbers at the breaks")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int notes = 0, clocks = 0, stats = 0;
    // (eight games: the team numbers at the breaks are chance-gated, so four games' count swung with any new rule)
    for (std::uint64_t seed : {41ull, 42ull, 43ull, 44ull, 45ull, 46ull, 47ull, 48ull}) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        std::set<std::string> said;
        for (const Line& l : b.booth->lines()) {
            if (l.slot == "note") {
                ++notes;
                CHECK(l.at < 0);
                CHECK_MESSAGE(said.insert(l.text).second, l.text); // never the same note twice in a game
            }
            if (l.slot == "clock") {
                ++clocks;
                CHECK(((l.quarter == 2 || l.quarter >= 4) && l.clock <= 300));
            }
            if (l.rule.rfind("seg.stats", 0) == 0) ++stats;
        }
    }
    MESSAGE("notes " << notes << ", timeout lines " << clocks << ", team numbers at breaks " << stats);
    CHECK(notes >= 16);
    CHECK(stats >= 8);
}

TEST_CASE("the game's numbers are true: third downs at the breaks match the plays")
{
    const RuleSet rs = load_rules();
    int checked = 0;
    for (std::uint64_t seed = 41; seed < 61; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        for (const Line& l : b.booth->lines()) {
            if (l.rule != "seg.stats.third") continue;
            std::array<int, 2> att{}, conv{};
            for (int i = 0; i < l.snap && i < int(plays.size()); ++i) {
                const fsim::PlayRecord& r = plays[std::size_t(i)];
                const bool scrim = r.kind == fsim::PlayKind::Pass || r.kind == fsim::PlayKind::Run || r.kind == fsim::PlayKind::Scramble ||
                                   r.kind == fsim::PlayKind::Sack;
                if (!scrim || !r.counted || r.down != 3) continue;
                ++att[r.offense];
                conv[r.offense] += (r.first_down || r.touchdown) && !r.turnover;
            }
            for (int t = 0; t < 2; ++t) {
                const std::string want = number_words(conv[std::size_t(t)]) + " of " + number_words(att[std::size_t(t)]);
                CHECK_MESSAGE(l.text.find(want) != std::string::npos, l.text << " / want " << want);
            }
            ++checked;
        }
    }
    MESSAGE("third-down lines checked: " << checked);
    CHECK(checked > 0);
}

// The line writer's facts (#110): where a run went, a flag's yards, the score before the snap and the drive so far are
// true to the plays.
TEST_CASE("the line writer's facts are true: run gaps, flag yards, the score before the snap, the drive so far")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    std::map<std::string, int> checked;
    using fsim::PlayKind;
    auto scrimmage = [](PlayKind k) { return k == PlayKind::Pass || k == PlayKind::Run || k == PlayKind::Scramble || k == PlayKind::Sack; };
    for (std::uint64_t seed = 41; seed <= 48; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        for (const Line& l : b.booth->lines()) {
            if (l.snap < 0 || std::size_t(l.snap) >= plays.size()) continue;
            const fsim::PlayRecord& r = plays[std::size_t(l.snap)];
            std::string low = l.text;
            for (char& c : low) c = char(std::tolower(static_cast<unsigned char>(c)));
            const auto has = [&](const std::string& w) { return low.find(w) != std::string::npos; };
            if (l.rule.rfind("call.run.gap", 0) == 0) {
                const double y = r.cross_y / 10.0;
                REQUIRE(r.crossed);
                if (has("up the middle")) CHECK_MESSAGE(std::abs(y) <= 1.2, l.text);
                else if (has("left")) CHECK_MESSAGE(y > 1.2, l.text);
                else CHECK_MESSAGE((has("right") && y < -1.2), l.text);
                ++checked["gap"];
            }
            if (l.rule == "call.run.cutback") {
                const double hole = double(fsim::run_book()[std::size_t(r.run_id)].hole_y), y = r.cross_y / 10.0;
                CHECK_MESSAGE(hole * y < 0, l.text);
                ++checked["cutback"];
            }
            if (l.rule == "ref.call" || l.rule == "ref.presnap") {
                // The next record starts from the enforced spot.
                // (the next snap's: a half's end leaves a kickoff next, nothing to check against)
                if (std::size_t(l.snap) + 1 >= plays.size()) continue;
                const fsim::PlayRecord& n = plays[std::size_t(l.snap) + 1];
                if (n.offense != r.offense || !scrimmage(n.kind)) continue;
                const int yards = std::abs(int(n.yardline) - int(r.yardline));
                // the referee's yards are the enforced distance (half the distance and a spot foul say no number)
                if (!r.foul_accepted || r.foul_team < 0 || !has("-yard penalty")) continue;
                CHECK_MESSAGE(has(number_words(yards) + "-yard penalty"), l.text << " (" << yards << ")");
                ++checked["flag"];
            }
            if (l.rule.rfind("pre.score", 0) == 0) {
                // The score itself, or the offense's margin ("up four").
                const int m = int(r.score_off) - int(r.score_def);
                const std::string score = score_words(std::max(r.score_off, r.score_def), std::min(r.score_off, r.score_def));
                const std::string margin = m == 0 ? "level" : (m > 0 ? "up " : "down ") + number_words(std::abs(m));
                const bool says_it = has(score) || has(margin + ",") || has(margin + ".") || has(margin + " with") || has(margin + " in");
                CHECK_MESSAGE(says_it, l.text);
                ++checked["score"];
            }
            if (l.rule.rfind("pre.drive", 0) == 0 && l.rule != "pre.drive.stalled" && has(" plays")) {
                // The drive's counted snaps so far: back to the possession's start (another offense, or a kickoff).
                int n = 0;
                for (int j = l.snap - 1; j >= 0; --j) {
                    const fsim::PlayRecord& p = plays[std::size_t(j)];
                    if (p.offense != r.offense || p.kind == PlayKind::Kickoff || p.kind == PlayKind::Onside) break;
                    n += scrimmage(p.kind) && p.counted; // (a play a flag wiped out isn't one: review 2026-12-08)
                }
                CHECK_MESSAGE(has(number_words(n) + " plays"), l.text << " (" << n << ")");
                ++checked["drive"];
            }
        }
    }
    for (const auto& [k, n] : checked) MESSAGE(k << ": " << n);
    CHECK(checked["gap"] > 10);
    CHECK(checked["flag"] > 0);
    CHECK(checked["score"] > 5);
    CHECK(checked["drive"] > 0);
}

// Broadcast research (docs/research/broadcast-transcripts.md): today's numbers on the result line are true to the
// plays so far; the analyst's breakdowns speak, name the lane a sack came from truly, and name a position only when
// the man's is known.
TEST_CASE("today's numbers are true; the analyst's breakdowns")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    using fsim::PlayKind;
    std::map<std::string, int> checked;
    int breakdowns = 0, analyst_words = 0, analyst_lines = 0;
    for (std::uint64_t seed = 41; seed <= 48; ++seed) {
        BoothInfo bi = info(seed);
        // A management-like background: every defender's position group (by slot), receivers with a season behind them.
        bi.background = [](int, int p, Facts& f, Tokens& k) {
            f["known"] = 1;
            f["season_rec"] = 20;
            if (p >= fsim::kPersonDefender && p < fsim::kPersonDefender + 7) {
                static const char* const words[] = {"cornerback", "safety", "linebacker"};
                const int g = (p - fsim::kPersonDefender) % 3;
                f["pos_group"] = g + 1;
                k["pos_words"] = words[g];
            }
        };
        const Broadcast b = broadcast_game(setup(seed), rs, bi);
        const auto& plays = b.game->plays();
        for (const Line& l : b.booth->lines()) {
            if (l.speaker == Speaker::Analyst) {
                ++analyst_lines;
                analyst_words += int(std::count(l.text.begin(), l.text.end(), ' ')) + 1;
            }
            CHECK(l.text.find('{') == std::string::npos);
            if (l.snap < 0 || std::size_t(l.snap) >= plays.size()) continue;
            const fsim::PlayRecord& r = plays[std::size_t(l.snap)];
            std::string low = l.text;
            for (char& c : low) c = char(std::tolower(static_cast<unsigned char>(c)));
            const auto has = [&](const std::string& w) { return low.find(w) != std::string::npos; };
            // Today so far, recounted from the plays (a flagged-off play doesn't count).
            int catches = 0, rec_yds = 0, carries = 0, rush_yds = 0, tackles = 0;
            std::set<int> hit;
            for (int j = 0; j <= l.snap; ++j) {
                const fsim::PlayRecord& p = plays[std::size_t(j)];
                if (!p.counted || p.offense != r.offense) continue;
                if (p.kind == PlayKind::Pass && p.completed) {
                    hit.insert(p.target);
                    if (p.target == r.target) ++catches, rec_yds += p.yards;
                }
                const int carrier = p.carrier >= 0 ? p.carrier : fsim::kPersonQB;
                if ((p.kind == PlayKind::Run || p.kind == PlayKind::Scramble) && r.carrier >= 0 && carrier == r.carrier) ++carries, rush_yds += p.yards;
                if (r.tackler >= 0 && (p.tackler == r.tackler || p.assist == r.tackler)) ++tackles;
            }
            if (l.rule == "res.today.rec.cross" || (l.rule == "res.today.catches" && has(" on the day"))) {
                CHECK_MESSAGE(has(number_words(rec_yds) + (rec_yds == 1 ? " yard" : " yards")), l.text << " (" << rec_yds << ")");
                ++checked["rec_yds"];
            } else if (l.rule == "res.today.catches") {
                CHECK_MESSAGE(has(ordinal_words(catches) + " catch"), l.text << " (" << catches << ")");
                ++checked["catches"];
            }
            if (l.rule == "res.today.first_catch") {
                CHECK(catches == 1);
                ++checked["first_catch"];
            }
            if (l.rule == "res.today.qb.receivers") {
                CHECK_MESSAGE(has(number_words(int(hit.size())) + " different"), l.text << " (" << hit.size() << ")");
                ++checked["receivers"];
            }
            if (l.rule.rfind("res.today.rush", 0) == 0) {
                CHECK_MESSAGE(has(number_words(rush_yds) + " yards"), l.text << " (" << rush_yds << ")");
                if (has("carries")) CHECK_MESSAGE(has(number_words(carries) + " carries"), l.text << " (" << carries << ")");
                ++checked["rush"];
            }
            if (l.rule == "res.today.tackles") {
                CHECK_MESSAGE(has(number_words(tackles) + " tackles"), l.text << " (" << tackles << ")");
                ++checked["tackles"];
            }
            if (l.rule.rfind("bd.", 0) == 0) {
                ++breakdowns;
                ++checked[l.rule.substr(0, l.rule.find('.', 3))];
                if (has("off the edge")) CHECK((r.sacker == fsim::kPersonRush || r.sacker == fsim::kPersonDefender - 1));
                if (has("up the middle") && l.rule.rfind("bd.sack", 0) == 0)
                    CHECK((r.sacker > fsim::kPersonRush && r.sacker < fsim::kPersonDefender - 1));
                // A position named is the named defender's (the man in coverage, or the breakup man).
                if (l.rule == "bd.breakup" || l.rule == "bd.cov.soft" || l.rule == "bd.man.lb" || l.rule == "bd.man.safety.deep") {
                    const int who = l.rule == "bd.breakup" ? r.breakup : r.covered_by;
                    const int g = who >= fsim::kPersonDefender ? (who - fsim::kPersonDefender) % 3 : -1;
                    static const char* const words[] = {"cornerback", "safety", "linebacker"};
                    for (int k = 0; k < 3; ++k)
                        if ((has(std::string("the ") + words[k]) || has(std::string("a ") + words[k])) && !(l.rule == "bd.man.lb" && k == 2))
                            CHECK_MESSAGE(g == k, l.text); // ("man with a single safety" is the coverage, not him)
                    if (l.rule == "bd.man.lb") CHECK(g == 2);
                    ++checked["positions"];
                }
            }
        }
    }
    for (const auto& [k, n] : checked) MESSAGE(k << ": " << n);
    MESSAGE("breakdowns " << breakdowns << ", analyst words per line " << (analyst_lines ? analyst_words / analyst_lines : 0));
    CHECK(checked["rec_yds"] + checked["catches"] > 5);
    CHECK(checked["rush"] > 3);
    CHECK(breakdowns > 40);
    CHECK(checked["bd.sack"] > 0);
    CHECK(checked["bd.run"] > 0);
}

// #110 game logs: a season high told before the next snap, once a stat; back from an injury on his first touch.
TEST_CASE("game logs: season highs once each, back from an injury")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int highs = 0, backs = 0;
    for (std::uint64_t seed = 31; seed <= 34; ++seed) {
        BoothInfo b = info(seed);
        b.background = [](int t, int p, Facts& f, Tokens& k) {
            f["known"] = 1;
            f["games_logged"] = 4;
            f["best_rush_yds"] = 60;
            f["best_rec_yds"] = 60;
            f["best_pass_yds"] = 200;
            f["best_sacks"] = 2;
            if (t == 0 && p == fsim::kPersonReceiver + 1) f["back_games"] = 3, k["back_words"] = "after missing three games with a knee injury";
        };
        const Broadcast g = broadcast_game(setup(seed), rs, b);
        std::map<std::string, int> told;
        for (const Line& l : g.booth->lines()) {
            if (l.rule.rfind("ang.season_high", 0) == 0) {
                CHECK(l.at < 0); // before the next snap
                CHECK_MESSAGE(++told[l.text] == 1, l.text);
                ++highs;
            }
            if (l.rule.rfind("ang.roster.back", 0) == 0) {
                CHECK(l.text.find("after missing three games with a knee injury") != std::string::npos);
                ++backs;
            }
            CHECK(l.text.find('{') == std::string::npos);
        }
    }
    MESSAGE("season highs " << highs << ", back from injury " << backs);
    CHECK(highs > 0);
    CHECK(backs > 0);
}

TEST_CASE("Tier 3: the referee on every flag, plays a flag took away, timeouts on air, the kneel, reads before the snap")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    using fsim::PlayKind;
    std::map<std::string, int> seen;
    for (std::uint64_t seed = 51; seed <= 60; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        const auto& lines = b.booth->lines();
        std::map<int, std::vector<const Line*>> by_snap;
        for (const Line& l : lines)
            if (l.snap >= 0) by_snap[l.snap].push_back(&l);
        int prev_half = -1;
        std::array<int, 2> prev_to{-1, -1};
        for (std::size_t i = 0; i < plays.size(); ++i) {
            const fsim::PlayRecord& r = plays[i];
            const auto& ls = by_snap[int(i)];
            auto said = [&](const std::string& prefix) {
                for (const Line* l : ls)
                    if (l->rule.rfind(prefix, 0) == 0) return l;
                return static_cast<const Line*>(nullptr);
            };
            // a timeout taken since the last snap (a team's count dropped within the half) is called on air
            const int half = r.quarter <= 2 ? 1 : r.quarter <= 4 ? 2 : r.quarter;
            std::array<int, 2> to{};
            to[r.offense] = r.timeouts_off;
            to[1 - r.offense] = r.timeouts_def;
            if (half == prev_half)
                for (int t : {0, 1})
                    if (to[std::size_t(t)] < prev_to[std::size_t(t)]) {
                        bool called = false;
                        for (const Line* l : ls) called = called || l->slot == "timeout";
                        CHECK_MESSAGE(called, "a timeout before snap " << i << " went unsaid");
                        ++seen["timeout"];
                    }
            prev_half = half;
            prev_to = to;
            const bool scrim = r.kind == PlayKind::Pass || r.kind == PlayKind::Run || r.kind == PlayKind::Scramble || r.kind == PlayKind::Sack;
            if (r.foul && (scrim || r.kind == PlayKind::NoPlay)) {
                // every flag gets the referee, after the play-by-play saw it
                const Line* ref = said("ref.");
                CHECK_MESSAGE(ref != nullptr, "flag at snap " << i << " with no referee");
                if (ref) {
                    CHECK(ref->speaker == Speaker::Referee);
                    if (r.foul_accepted && r.foul_team >= 0) CHECK(ref->text.find("declined") == std::string::npos);
                    if (!r.foul_accepted && r.foul_team >= 0) CHECK(ref->text.find("declined") != std::string::npos);
                    ++seen["referee"];
                }
            }
            if (scrim && r.foul && r.foul_accepted) {
                // a play the flag took away: no result line from the play, no ordinary analyst take on it
                for (const Line* l : ls) {
                    CHECK_MESSAGE(l->rule.rfind("res.", 0) != 0, l->text);
                    if (l->speaker == Speaker::Analyst && l->at > 0)
                        CHECK_MESSAGE((l->rule.rfind("verdict.", 0) == 0 || l->rule.rfind("flag.", 0) == 0), l->rule << ": " << l->text);
                }
                if (said("verdict.")) ++seen["verdict"];
                // the man named is the man the sim flagged (names: H/A + person + 3)
                if (r.foul_team >= 0 && r.foul_by >= 0) {
                    const std::string who = std::string(r.foul_team == 0 ? "H" : "A") + std::to_string(r.foul_by + 3);
                    for (const Line* l : ls)
                        if (l->rule.size() > 4 && l->rule.compare(l->rule.size() - 4, 4, ".who") == 0) {
                            CHECK_MESSAGE(l->text.find(who) != std::string::npos, l->text << " (" << who << ")");
                            ++seen["named"];
                        }
                    if (r.foul_by >= fsim::kPersonLine && r.foul_by < fsim::kPersonRush) {
                        const Line* ref = said("ref.");
                        if (ref) CHECK_MESSAGE((ref->text.find("tackle") != std::string::npos || ref->text.find("guard") != std::string::npos ||
                                                ref->text.find("center") != std::string::npos), ref->text);
                    }
                    ++seen["fouler_known"];
                }
                if (said("flagres.")) ++seen["flag_result"];
            }
            if (r.kind == PlayKind::NoPlay && r.foul_team >= 0 && r.foul_by >= 0) { // who jumped
                const std::string who = std::string(r.foul_team == 0 ? "H" : "A") + std::to_string(r.foul_by + 3);
                for (const Line* l : ls)
                    if (l->rule.rfind("pen.", 0) == 0 && l->rule.find(".who") != std::string::npos) {
                        CHECK_MESSAGE(l->text.find(who) != std::string::npos, l->text << " (" << who << ")");
                        ++seen["named_presnap"];
                    }
            }
            // a read is said before the snap, and only when it's not fourth down
            if (const Line* rd = said("read.")) {
                CHECK(rd->at < 0.3);
                CHECK(r.down != 4);
                ++seen["read"];
            }
            if (const Line* d = said("dec.")) {
                CHECK(r.down == 4);
                CHECK(d->at < 0.3);
                ++seen["decision"];
            }
            if (r.kind == PlayKind::Kneel && said("kneel.final")) {
                const Line* k = said("kneel.final");
                const int winner = b.game->state().score[0] > b.game->state().score[1] ? 0 : 1;
                CHECK_MESSAGE(k->text.find(winner == 0 ? "Freedom" : "Founders") != std::string::npos, k->text);
                ++seen["kneel_final"];
            }
        }
    }
    for (const auto& [k, n] : seen) MESSAGE(k << ": " << n);
    CHECK(seen["referee"] > 50);
    CHECK(seen["verdict"] > 5);
    CHECK(seen["flag_result"] > 10);
    CHECK(seen["timeout"] > 0);
    CHECK(seen["read"] > 0);
    CHECK(seen["named"] > 5);
}

TEST_CASE("in-game injuries (P21): the man down on his snap, then back or out before a later snap, never before")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int down = 0, back = 0, out = 0, injuries = 0;
    for (std::uint64_t seed = 61; seed <= 72; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        const auto notes = injuries_of(*b.game);
        injuries += int(notes.size());
        std::map<std::string, int> told_at; // player name -> the snap he went down
        for (const Line& l : b.booth->lines()) {
            if (l.rule.rfind("inj.", 0) == 0) {
                ++down;
                REQUIRE(l.snap >= 0);
                const fsim::PlayRecord& r = plays[std::size_t(l.snap)];
                bool match = false; // an injury happened on that snap
                for (const InjuryNote& n : notes) match = match || (n.quarter == r.quarter && std::abs(n.clock - r.clock / 10.0) <= 0.06);
                CHECK_MESSAGE(match, l.text);
                told_at[l.text.substr(0, 3)] = l.snap;
            }
            if (l.rule.rfind("injup.", 0) == 0) {
                (l.rule == "injup.back" ? back : out) += 1;
                // news comes after the man went down (a later snap)
                bool after_down = false;
                for (const Line& d : b.booth->lines())
                    if (d.rule.rfind("inj.", 0) == 0 && d.snap < l.snap) after_down = true;
                CHECK_MESSAGE(after_down, l.text);
            }
        }
    }
    MESSAGE("injuries " << injuries << ", down " << down << ", back " << back << ", out " << out);
    CHECK(down > 0);
    CHECK(down <= injuries);
    CHECK(back + out > 0);
}

// Review 2026-12-02: the personnel named before the snap when it changes; the man who replaces one ruled out named; the
// timeouts a team took into the locker room (or home) noted by the analyst.
TEST_CASE("personnel on a change, the replacement named, timeouts left unused")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int personnel = 0, subs = 0, left = 0;
    for (std::uint64_t seed = 61; seed <= 72; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        auto scrim = [](const fsim::PlayRecord& r) {
            return r.kind == fsim::PlayKind::Pass || r.kind == fsim::PlayKind::Run || r.kind == fsim::PlayKind::Scramble ||
                   r.kind == fsim::PlayKind::Sack;
        };
        for (const Line& l : b.booth->lines()) {
            if (l.rule.rfind("pers.", 0) == 0) {
                ++personnel;
                CHECK(l.at < 0); // before the snap
                REQUIRE(l.snap >= 0);
                const fsim::PlayRecord& r = plays[std::size_t(l.snap)];
                int before = -1; // the offense's personnel on its last scrimmage snap
                for (int k = l.snap - 1; k >= 0 && before < 0; --k)
                    if (scrim(plays[std::size_t(k)]) && plays[std::size_t(k)].offense == r.offense && plays[std::size_t(k)].personnel > 0)
                        before = plays[std::size_t(k)].personnel;
                CHECK_MESSAGE(before != r.personnel, l.text);
            }
            if (l.rule.rfind("injup.", 0) == 0 && l.rule.find(".sub") != std::string::npos) {
                ++subs;
                const bool names_him = l.text.find(" in") != std::string::npos || l.text.find("over") != std::string::npos ||
                                       l.text.find("next man") != std::string::npos || l.text.find("snaps for") != std::string::npos ||
                                       l.text.find("comes on") != std::string::npos;
                CHECK_MESSAGE(names_him, l.text);
            }
            if (l.rule.rfind("tl.", 0) == 0) {
                ++left;
                CHECK(l.speaker == Speaker::Analyst);
                const bool at_half_or_end = l.quarter == 2 || l.quarter == 4;
                CHECK(at_half_or_end);
            }
        }
    }
    MESSAGE("personnel calls " << personnel << ", replacements named " << subs << ", timeouts left " << left);
    CHECK(personnel > 0);
    CHECK(subs > 0);
}

// Review 2026-12-03 (week 13): a declined flag on a touchdown said "Second down."; a man's numbers took the result's
// place and the first down went unsaid; the third-down record four times in six snaps; long touchdown runs with no word.
TEST_CASE("a touchdown stands, the first down said with the numbers, the third-down record once in a stretch")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    const std::set<std::string> third = {"pre.third.record", "pre.third.record.after_spot", "pre.third.record.bad", "pre.third.record.bad.after_spot",
                                         "pre.third.record.good", "pre.third.record.good.after_spot", "more.third.struggle", "more.third.good",
                                         "note.third.low", "note.third.high", "pre.third.qb.good", "pre.third.qb.bad"};
    int stats_first = 0, long_td = 0, long_td_said = 0;
    for (std::uint64_t seed = 61; seed <= 76; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        int last_third = -100;
        std::set<int> analyst_snaps;
        for (const Line& l : b.booth->lines())
            if (l.slot == "analyst") analyst_snaps.insert(l.snap);
        for (const Line& l : b.booth->lines()) {
            CHECK_MESSAGE(l.text.find("Every the ") == std::string::npos, l.text);
            if (l.snap < 0 || l.snap >= static_cast<int>(plays.size())) continue;
            const fsim::PlayRecord& r = plays[std::size_t(l.snap)];
            if (l.speaker == Speaker::Referee && r.touchdown && l.text.find("declined") != std::string::npos)
                CHECK_MESSAGE(l.text.find("touchdown stands") != std::string::npos, l.text);
            const bool stat = l.rule.rfind("res.today.", 0) == 0 && l.rule != "res.today.tackles" && l.rule != "res.today.sacks";
            if (stat && r.first_down && !r.touchdown && !r.foul) {
                ++stats_first;
                CHECK_MESSAGE(l.rule.size() > 6, l.rule);
                CHECK_MESSAGE(l.rule.compare(l.rule.size() - 6, 6, ".first") == 0, l.rule << ": " << l.text);
            }
            if (third.count(l.rule)) {
                CHECK_MESSAGE(l.snap - last_third >= 8, l.rule << ": " << l.text);
                last_third = l.snap;
            }
        }
        for (std::size_t i = 0; i < plays.size(); ++i)
            if (plays[i].kind == fsim::PlayKind::Run && plays[i].touchdown && plays[i].yards >= 20 && !plays[i].foul) {
                ++long_td;
                long_td_said += analyst_snaps.count(int(i)) > 0;
            }
    }
    MESSAGE("stat results on a first down " << stats_first << "; touchdown runs of 20+ yards " << long_td << ", the analyst on " << long_td_said);
    CHECK(long_td_said * 2 >= long_td);
}

TEST_CASE("the week's interviews (P20): a player on his first touch, once a season; the coach's plan at the first drive")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    BoothInfo bi = info(81);
    // every home receiver and back is new here (traded from the visitors); the coach's team runs it well
    bi.background = [](int team, int p, Facts& f, Tokens& t) {
        if (team == 0 && p >= fsim::kPersonReceiver && p < fsim::kPersonLine) {
            f["new_team"] = 1;
            t["old_team"] = "Founders";
        }
    };
    std::set<std::pair<int, int>> said;
    bi.said_this_season = [&](int t, int p, const std::string& topic) { return topic == "interview" && said.count({t, p}) > 0; };
    bi.mark_said = [&](int t, int p, const std::string& topic) {
        if (topic == "interview") said.insert({t, p});
    };
    bi.season[0].facts = {{"coach_known", 1}, {"team_count", 32}, {"rank_rush", 3}, {"wins", 5}, {"losses", 2}, {"games", 7}};
    bi.season[0].tokens = {{"coach", "Pat Okafor"}, {"coach_last", "Okafor"}, {"rank_rush_nth", "third"}};
    bi.season[1].facts = {{"wins", 2}, {"losses", 5}, {"games", 7}};
    const Broadcast b = broadcast_game(setup(81), rs, bi);
    int player = 0, coach = 0;
    for (const Line& l : b.booth->lines()) {
        if (l.rule.rfind("iv.", 0) == 0) {
            ++player;
            CHECK(l.rule == "iv.new_team");
            CHECK(l.text.find("told us") != std::string::npos);
        }
        if (l.rule.rfind("civ.", 0) == 0) {
            ++coach;
            CHECK(l.text.find("third") != std::string::npos);
        }
    }
    MESSAGE("player interviews " << player << ", coach " << coach);
    CHECK(player >= 1);
    CHECK(player <= 3);
    CHECK(int(said.size()) == player);
    CHECK(coach == 1);
    // next week: the same men aren't interviewed again
    const Broadcast b2 = broadcast_game(setup(82), rs, bi);
    int player2 = 0;
    for (const Line& l : b2.booth->lines()) player2 += l.rule.rfind("iv.", 0) == 0;
    CHECK(int(said.size()) == player + player2); // every interview a new man (none told twice)
}

// Rob 2026-12-03: "if it is part of the game, a player on the field, it's just the last name. If it's an introduction,
// an off field mention like an injury, and coaches it's about 50/50."
TEST_CASE("names: the surname in the game action; off the field the full name about half the time")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    const std::regex full("(Home|Away) Player[0-9]+"), last("(^|[^A-Za-z0-9])[HA][0-9]+([^A-Za-z0-9]|$)");
    int off_full = 0, off_last = 0;
    for (std::uint64_t seed = 91; seed <= 102; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        for (const Line& l : b.booth->lines()) {
            const bool on_field = l.slot == "live" || l.slot == "result" || l.slot == "set-up" || l.slot == "analyst" ||
                                  l.slot == "tally" || l.slot == "flag";
            if (on_field) CHECK_MESSAGE(!std::regex_search(l.text, full), l.slot << ": " << l.text);
            if (l.slot == "injury") {
                off_full += std::regex_search(l.text, full);
                off_last += !std::regex_search(l.text, full) && std::regex_search(l.text, last);
            }
        }
    }
    MESSAGE("injury lines: full name " << off_full << ", surname only " << off_last);
    CHECK(off_full > 0);
    CHECK(off_last > 0);
}

// Rob's note 2026-12-03: "no comments on age, size, career, tendencies or personality". Age and career are public (the
// media guide); style only as the film shows it; personality only as what a man says in his interview, never the label.
TEST_CASE("player colour: age and career on a big play, the QB's age in his story, his voice in the interview")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int career = 0, story = 0, voice = 0, old_iv = 0, size = 0, tall = 0;
    for (std::uint64_t seed = 111; seed <= 122; ++seed) {
        BoothInfo bi = info(seed);
        // the home side: a 34-year-old quarterback in his 13th season; every other man 28, his 6th season, all with this
        // team; the visitors 25 in their fourth season (no career line: their size instead). Voices by slot (1-6).
        bi.background = [](int team, int p, Facts& f, Tokens& t) {
            const bool qb = team == 0 && p == fsim::kPersonQB;
            const bool back = team == 0 && p == fsim::kPersonReceiver + 4; // a 33-year-old back (his interview)
            const int age = qb ? 34 : back ? 33 : team == 0 ? 28 : 25, nth = qb ? 13 : back ? 11 : team == 0 ? 6 : 4;
            f["age"] = age;
            t["age_words"] = number_words(age);
            f["season_nth"] = nth;
            t["season_words"] = ordinal_words(nth);
            f["years_team"] = nth;
            t["team_years_words"] = ordinal_words(nth);
            f["one_team"] = team == 0;
            f["years_pro"] = nth - 1;
            f["voice"] = 1 + (p % 6);
            // sizes: the home quarterback 6-5, 250 (tall); the visitors' men big for their positions
            f["height_in"] = qb ? 77 : 74;
            f["weight_lb"] = qb ? 250 : 260;
            t["height_words"] = qb ? "six-five" : "six-two";
            t["size_words"] = qb ? "six-five, two-fifty" : "six-two, two-sixty";
            if (team == 1) f["size_kind"] = 1;
            if (qb) { // a season so far, for his story at the first drive
                f["season_games"] = 5;
                f["season_att"] = 160;
                f["season_comp"] = 104;
                f["season_pass_yds"] = 1240;
                f["season_pass_td"] = 9;
                f["season_int"] = 3;
            }
        };
        const Broadcast b = broadcast_game(setup(seed), rs, bi);
        for (const Line& l : b.booth->lines()) {
            if (l.rule.rfind("ang.career.", 0) == 0) {
                ++career;
                std::string low = l.text;  // a line may open with the number ("Sixth season for...")
                for (char& c : low) c = char(std::tolower(static_cast<unsigned char>(c)));
                CHECK_MESSAGE((low.find("thirty-four") != std::string::npos || low.find("sixth") != std::string::npos ||
                               low.find("twenty-two") != std::string::npos || low.find("thirteenth") != std::string::npos ||
                               low.find("lifer") != std::string::npos || low.find("thirty-three") != std::string::npos || low.find("eleventh") != std::string::npos),
                              l.text);
            }
            if (l.rule == "story.qb.old") {
                ++story;
                CHECK(l.text.find("thirty-four") != std::string::npos);
            }
            if (l.rule.rfind("iv.voice.", 0) == 0) {
                ++voice;
                CHECK(l.slot == "interview");
                CHECK((l.text.find("told us") != std::string::npos || l.text.find("this week") != std::string::npos));
            }
            old_iv += l.rule == "iv.old";
            if (l.rule.rfind("ang.size.", 0) == 0) {
                ++size;
                CHECK(l.text.find("six-two") != std::string::npos);
            }
            tall += l.rule == "story.qb.tall";
            // never the personality label, never a number for it
            for (const char* w : {"Captain", "Diva", "Hothead", "Mercenary", "Coaster", "cancer", "Free spirit", "personality"})
                CHECK_MESSAGE(l.text.find(w) == std::string::npos, l.rule << ": " << l.text);
        }
    }
    MESSAGE("career angles " << career << ", QB age stories " << story << ", interview voices " << voice << ", veteran interviews " << old_iv);
    CHECK(career > 0);
    CHECK(story > 0);
    CHECK(voice > 0);
    CHECK(old_iv > 0);
    MESSAGE("size angles " << size << ", tall QB follow-ups " << tall);
    CHECK(size > 0);
    CHECK(tall > 0);
}

// Rob 2026-12-03: the open says who kicks off; the second half's kickoff too.
TEST_CASE("the half's first kickoff is set up before the kick: who kicks, who receives")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    for (std::uint64_t seed = 131; seed <= 136; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        int open = 0, half = 0;
        bool kick_before = false;
        for (const Line& l : b.booth->lines()) {
            if (l.rule.rfind("koset.", 0) == 0) {
                CHECK(l.slot == "segment");
                (l.rule.rfind("koset.open", 0) == 0 ? open : half) += l.rule.rfind("koset.ot", 0) == 0 ? 0 : 1;
                if (l.quarter == 1) CHECK_FALSE(kick_before); // before the opening kick's call
            }
            if (l.slot == "kick" && l.quarter == 1) kick_before = true;
        }
        CHECK(open == 1);
        CHECK(half == 1);
    }
}

// #90 momentum as the crew feels it: a team getting rolling, a swing, the run over, a timeout to stop it.
TEST_CASE("momentum: said before a snap, never the same line twice, at most a handful a game")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int notes = 0, games_with = 0;
    for (std::uint64_t seed = 141; seed <= 152; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        std::set<std::string> said;
        int here = 0;
        for (const Line& l : b.booth->lines()) {
            if (l.rule.rfind("mom.", 0) != 0) continue;
            ++here;
            if (l.slot == "note") CHECK(l.at < 0);
            CHECK_MESSAGE(said.insert(l.text).second, l.text);
        }
        CHECK(here <= 8);
        notes += here;
        games_with += here > 0;
    }
    MESSAGE("momentum lines " << notes << " in " << games_with << " of 12 games");
    CHECK(games_with >= 4);
}

// Around the league in progress (#110 group 4): the other games' scores at our breaks (their points by quarter), the
// finals after our game; each game at most twice (once in progress, once final).
TEST_CASE("around the league: in progress at the breaks, finals after the game")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    BoothInfo b = info(161);
    b.elsewhere = []() {
        BoothInfo::Story a, c;
        // the Monarchs (a division rival of the home team) trail 0-7 after one, 3-14 at the half, lose 10-24
        a.facts = {{"rival_side", 0}, {"rival_home", 1}, {"rival_away", 0}, {"same_conf", 1}, {"margin", 14}, {"tie", 0}, {"rival_lost", 1},
                   {"hq1", 0}, {"hq2", 3}, {"hq3", 7}, {"hq4", 0}, {"hq5", 0}, {"aq1", 7}, {"aq2", 7}, {"aq3", 3}, {"aq4", 7}, {"aq5", 0}};
        a.tokens = {{"game_id", "G7"}, {"home_team", "Monarchs"}, {"away_team", "Pilots"}, {"winner", "Pilots"}, {"loser", "Monarchs"},
                    {"final_score", "twenty-four to ten"}, {"rival_team", "Freedom"}};
        c.facts = {{"rival_side", -1}, {"same_conf", 0}, {"margin", 3}, {"tie", 0}, {"rival_lost", 0},
                   {"hq1", 3}, {"hq2", 7}, {"hq3", 0}, {"hq4", 10}, {"hq5", 0}, {"aq1", 0}, {"aq2", 0}, {"aq3", 7}, {"aq4", 10}, {"aq5", 0}};
        c.tokens = {{"game_id", "G8"}, {"home_team", "Comets"}, {"away_team", "Larks"}, {"winner", "Comets"}, {"loser", "Larks"}, {"final_score", "twenty to seventeen"}};
        return std::vector<BoothInfo::Story>{a, c};
    };
    const Broadcast g = broadcast_game(setup(161), rs, b);
    std::vector<const Line*> now, fin;
    std::map<std::string, int> told;
    for (const Line& l : g.booth->lines()) {
        if (l.rule.rfind("elsewhere", 0) != 0) continue;
        (l.rule.rfind("elsewhere.now", 0) == 0 ? now : fin).push_back(&l);
        for (const char* t : {"Monarchs", "Comets"})
            if (l.text.find(t) != std::string::npos) ++told[t];
    }
    for (const Line* l : now) MESSAGE(l->rule << ": " << l->text);
    for (const Line* l : fin) MESSAGE(l->rule << ": " << l->text);
    REQUIRE(now.size() >= 1);
    // the rival's game first, at the end of the first: seven to nothing, the Monarchs behind
    CHECK(now[0]->rule == "elsewhere.now.rival_lost");
    CHECK(now[0]->text.find("seven to nothing") != std::string::npos);
    CHECK(now[0]->text.find("end of the first") != std::string::npos);
    // both finals after the game, the rival's first
    REQUIRE(fin.size() == 2);
    CHECK(fin[0]->text.find("twenty-four to ten") != std::string::npos);
    CHECK(fin[1]->text.find("twenty to seventeen") != std::string::npos);
    for (const auto& [t, n] : told) CHECK_MESSAGE(n <= 2, t);
}

// Week 14 replay (2026-12-04): no tie "broken" at nothing-nothing; the set-up doesn't repeat the down and distance the
// result just gave; a second flag before the snap in a row is "another one"; after a lost fumble the analyst talks
// about the fumble.
TEST_CASE("the next line starts where the last ended: first points, down and distance, flags in a row, fumbles")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    auto lower = [](std::string s) {
        for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    };
    int dd_checked = 0, more_checked = 0, again = 0, fumbles = 0, fumble_said = 0, presnap_flags = 0, box_called = 0;
    for (std::uint64_t seed = 61; seed <= 80; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        std::map<int, std::vector<const Line*>> by_snap;
        for (const Line& l : b.booth->lines())
            if (l.snap >= 0) by_snap[l.snap].push_back(&l);
        for (std::size_t i = 0; i < plays.size(); ++i) {
            const fsim::PlayRecord& r = plays[i];
            const auto& ls = by_snap[int(i)];
            for (const Line* l : ls)
                if (l->rule == "ang.lead_taken")
                    CHECK_MESSAGE(r.score_off + r.score_def > 0, "a tie broken at nothing-nothing, snap " << i << ": " << l->text);
            // the result before this snap said its down and distance, or a line after it did (Harmon's "Third and seven
            // is the down they wanted", week 14 v7): nothing before the snap says them again
            if (i > 0 && r.down >= 3) {
                const Line* result = nullptr;
                const std::string dd = lower(down_distance_words(r.down, r.distance, r.yardline));
                bool live = false;
                for (const Line* l : by_snap[int(i) - 1]) {
                    live = live || l->slot == "live" || l->slot == "result";
                    if (live && lower(l->text).find(dd) != std::string::npos) result = l;
                }
                // ...when nothing came between (review 2026-12-08: after other lines the set-up says the down itself,
                // "Third and one...", rather than leaning on a line three back)
                if (result && result == by_snap[int(i) - 1].back())
                    for (const Line* l : ls) {
                        if (l->slot != "set-up" && l->slot != "personnel" && l->rule.rfind("read.", 0) != 0) break; // (another line came first)
                        ++dd_checked;
                        CHECK_MESSAGE(lower(l->text).find(dd) == std::string::npos, "\"" << result->text << "\" then \"" << l->text << "\"");
                    }
            }
            // the result gave the next down and distance: Harmon's next beat on the snap doesn't open with it again
            // ("Third and eight for the Forge." then "Third and eight after the stop.": week 14 v8)
            if (i + 1 < plays.size()) {
                const fsim::PlayRecord& n = plays[i + 1];
                const std::string next = lower(down_distance_words(n.down, n.distance, n.yardline));
                bool said = false;
                for (const Line* l : ls) {
                    if (said && l->rule.rfind("more.", 0) == 0) {
                        ++more_checked;
                        CHECK_MESSAGE(lower(l->text).find(next) == std::string::npos, l->rule << ": " << l->text);
                    }
                    said = said || (l->slot == "result" && lower(l->text).find(next) != std::string::npos);
                }
            }
            // a flag before the snap right after another on the same team
            presnap_flags += r.foul == 1 || r.foul == 2;
            if (i > 0 && (r.foul == 1 || r.foul == 2) && r.foul_team >= 0) {
                const fsim::PlayRecord& p = plays[i - 1];
                if ((p.foul == 1 || p.foul == 2) && p.foul_team == r.foul_team)
                    for (const Line* l : ls)
                        if (l->slot == "flag") {
                            ++again;
                            CHECK_MESSAGE((l->rule.rfind("pen.again", 0) == 0 || l->rule == "pen.who.again"), l->rule << ": " << l->text);
                        }
            }
            // Harmon read the box before the snap: after the play he calls back to it, not the same advice as new
            bool box_read = false;
            for (const Line* l : ls) {
                if (l->rule == "read.box8" || l->rule == "read.third.short") box_read = true;
                if (box_read && l->slot == "analyst" && l->rule.rfind("read.", 0) != 0) {
                    CHECK_MESSAGE(l->rule != "bd.run.box", "the box read said twice: " << l->text);
                    box_called += l->rule.rfind("cb.read.box", 0) == 0;
                }
            }
            // a lost fumble: the analyst, if he speaks, is on the fumble
            if (r.turnover && r.forced_fumble >= 0 && r.interceptor < 0) {
                ++fumbles;
                for (const Line* l : ls)
                    if (l->slot == "analyst" && l->rule.rfind("read.", 0) != 0) { // (his read before the snap aside)
                        CHECK_MESSAGE(l->rule.rfind("an.fumble", 0) == 0, l->rule << ": " << l->text);
                        fumble_said += l->rule.rfind("an.fumble", 0) == 0;
                    }
            }
        }
    }
    MESSAGE("set-ups after a line that gave the down: " << dd_checked << ", Harmon after a result that gave it: " << more_checked << "; flags before the snap " << presnap_flags << ", in a row: " << again << "; lost fumbles " << fumbles
                                                          << ", the analyst on " << fumble_said << "; box reads called back " << box_called);
    CHECK(dd_checked > 0);
    CHECK(fumble_said > 0); // (flags in a row are rare in these games: the next test makes two)
}

// Two false starts in a row on one team (week 14 replay, 2026-12-04): the second is "another one", by name.
TEST_CASE("flags in a row: the second flag before the snap is another one")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    Booth b(rs, info(7));
    b.open();
    After a;
    a.quarter = 1;
    a.clock = 800;
    a.offense = 0;
    a.down = 2;
    a.distance = 10;
    a.yardline = 30;
    auto flag = [&](int by) {
        fsim::PlayRecord r;
        r.kind = fsim::PlayKind::NoPlay;
        r.quarter = 1;
        r.clock = 8000;
        r.offense = 0;
        r.down = 2;
        r.distance = std::uint8_t(a.distance);
        r.yardline = std::uint8_t(a.yardline);
        r.foul = 1;
        r.foul_team = 0;
        r.foul_by = std::int8_t(by);
        r.foul_accepted = true;
        a.distance += 5;
        a.yardline -= 5;
        r.next_offense = 0;
        r.next_down = 2;
        r.next_distance = std::uint8_t(a.distance);
        r.next_yardline = std::uint8_t(a.yardline);
        b.record(r, a);
    };
    flag(fsim::kPersonLine + 1);
    flag(fsim::kPersonLine + 3);
    std::vector<const Line*> flags;
    for (const Line& l : b.lines())
        if (l.slot == "flag") flags.push_back(&l);
    REQUIRE(flags.size() == 2);
    CHECK(flags[0]->rule.rfind("pen.again", 0) != 0);
    CHECK(flags[1]->rule == "pen.again.who");
    MESSAGE(flags[0]->text << " / " << flags[1]->text);
}

// The quarter's first play is a field goal try (week 14 v7, 2026-12-07): the break first, then the try, which says the
// new quarter has started, under the new quarter.
TEST_CASE("a field goal that opens a quarter: after the break, and it says so")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    Booth b(rs, info(7));
    b.open();
    fsim::PlayRecord r;
    r.kind = fsim::PlayKind::Pass;
    r.quarter = 1;
    r.clock = 20;
    r.offense = 1;
    r.down = 3;
    r.distance = 8;
    r.yardline = 61;
    r.counted = true;
    r.target = fsim::kPersonReceiver;
    r.next_offense = 1;
    r.next_down = 4;
    r.next_distance = 8;
    r.next_yardline = 61;
    After a;
    a.quarter = 2;
    a.clock = 900;
    a.offense = 1;
    a.down = 4;
    a.distance = 8;
    a.yardline = 61;
    b.record(r, a);
    fsim::PlayRecord k;
    k.kind = fsim::PlayKind::FieldGoal;
    k.quarter = 2;
    k.clock = 9000;
    k.offense = 1;
    k.down = 4;
    k.distance = 8;
    k.yardline = 61;
    k.kick_distance = 56;
    k.made = false;
    k.counted = true;
    k.next_offense = 0;
    k.next_down = 1;
    k.next_distance = 10;
    k.next_yardline = 39;
    After a2 = a;
    a2.offense = 0;
    a2.down = 1;
    a2.distance = 10;
    a2.yardline = 39;
    b.record(k, a2);
    int brk = -1, open = -1, i = 0;
    for (const Line& l : b.lines()) {
        if (l.rule.rfind("seg.quarter", 0) == 0 && brk < 0) brk = i;
        if (l.rule == "kset.quarter_open") {
            open = i;
            CHECK(l.quarter == 2);
            CHECK(l.text.find("second quarter") != std::string::npos);
            MESSAGE(l.text);
        }
        ++i;
    }
    CHECK(brk >= 0);
    CHECK(open > brk);
}

// A man who has already been in on plays (a pass broken up) isn't "cold off the bench" when he takes over for an
// injured starter (week 14 v7, 2026-12-07).
TEST_CASE("the injured starter's replacement: cold only if he hasn't been in on a play")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int cold = 0, checked = 0;
    for (std::uint64_t seed = 61; seed <= 90; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& lines = b.booth->lines();
        for (std::size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].rule != "injuf.sub") continue;
            ++cold;
            const std::string& t = lines[i].text;
            std::size_t end = t.find(" hasn't");
            if (end == std::string::npos) end = t.find(" coming in cold");
            REQUIRE(end != std::string::npos);
            const std::string name = t.substr(0, end);
            const std::string surname = name.substr(name.rfind(' ') + 1);
            for (std::size_t j = 0; j < i; ++j)
                if (lines[j].slot == "live" || lines[j].slot == "result") {
                    ++checked;
                    CHECK_MESSAGE(lines[j].text.find(surname) == std::string::npos, "\"" << lines[j].text << "\" then \"" << t << "\"");
                }
        }
    }
    MESSAGE("cold replacements " << cold << ", earlier calls checked " << checked);
}

TEST_CASE("fourth down: 'a decision' only when there is one (short, in field-goal range, or late and a score behind)")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int decision = 0, plain = 0;
    for (std::uint64_t seed = 31; seed <= 60; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        for (const Line& l : b.booth->lines()) {
            if (l.rule != "res.fourth" && l.rule != "res.fourth.decision") continue;
            // the fourth-down snap that follows
            const fsim::PlayRecord* p = nullptr;
            for (std::size_t j = std::size_t(l.snap) + 1; j < plays.size() && !p; ++j)
                if (plays[j].down == 4) p = &plays[j];
            REQUIRE(p != nullptr);
            const int margin = int(p->score_off) - int(p->score_def);
            // "late" by the quarter of the play just run, as the booth judges it (a third-down play that ends the third
            // quarter isn't late though its fourth down opens the fourth - an edge reported to Rob 2026-12-09, unchanged)
            const bool late = plays[std::size_t(l.snap)].quarter >= 4;
            const bool real = p->distance <= 3 || p->yardline >= 60 || (late && margin < 0 && margin >= -8);
            if (l.rule == "res.fourth.decision") {
                ++decision;
                CHECK_MESSAGE(real, l.text << " (fourth and " << int(p->distance) << " at " << int(p->yardline) << ")");
            } else {
                ++plain;
                CHECK_MESSAGE(!real, l.text);
            }
        }
    }
    MESSAGE("fourth-down results: decision " << decision << ", plain " << plain);
    CHECK(decision > 0);
    CHECK(plain > 0);
}

TEST_CASE("a man's numbers once in a while: QB lines, carries tallies and score recaps don't come back to back")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    auto group = [](const std::string& r) -> int {
        if (r.rfind("res.today.qb.line", 0) == 0 || r.rfind("res.today.qb.cross", 0) == 0 || r == "tally.qb" || r == "ang.big_day" || r == "more.qb.day") return 0;
        if (r.rfind("tally.rush", 0) == 0 || r == "res.today.rush" || r == "seg.half.rush" || r == "seg.half.rush2" || r == "seg.q1.follow.rush" || r == "seg.q3.follow.rush") return 1;
        return -1;
    };
    int said[2] = {0, 0}, recaps = 0, runs = 0;
    for (std::uint64_t seed = 31; seed <= 60; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        int last[2] = {-1000, -1000}, last_recap = -1;
        for (const Line& l : b.booth->lines()) {
            const int g = group(l.rule);
            if (g >= 0) {
                ++said[g];
                CHECK_MESSAGE(l.snap - last[g] >= 10, "snap " << l.snap << " after " << last[g] << ": " << l.text);
                last[g] = l.snap;
            }
            if (l.rule == "tally.score") {
                ++recaps;
                if (last_recap >= 0) {
                    bool scored = false; // any points between the two recaps
                    for (int j = last_recap; j < l.snap && !scored; ++j)
                        scored = plays[std::size_t(j + 1)].score_off + plays[std::size_t(j + 1)].score_def !=
                                 plays[std::size_t(j)].score_off + plays[std::size_t(j)].score_def ||
                                 plays[std::size_t(j + 1)].offense != plays[std::size_t(j)].offense;
                    CHECK_MESSAGE((scored || l.snap - last_recap >= 24), "snap " << l.snap << " after " << last_recap << ": " << l.text);
                }
                last_recap = l.snap;
            }
            if (l.rule == "note.run.why") {
                ++runs;
                CHECK_MESSAGE(l.text.find("straight") == std::string::npos, l.text); // (Quinn just gave the run)
            }
        }
    }
    MESSAGE("QB lines " << said[0] << ", carries " << said[1] << ", score recaps " << recaps << ", run follows " << runs);
    CHECK(said[0] > 0);
    CHECK(said[1] > 0);
}

// Review 2026-12-08 (week 14 Q1 v6, L100): the Forge drive from their 29 - Pele -2, two false starts, a 7-yard catch
// wiped out by defensive holding (5 yards from the previous spot, first down), then Pele +4, +1, Hughes +38, Jimenez +9,
// Pele +9 to the Skyline 17. The booth said "about forty-five yards in six plays": it stopped at the spot before the
// last snap. A drive is net yards to the spot after the play (penalties in) over the counted snaps, said exactly.
TEST_CASE("the drive tally: net yards after the play, penalties in, counted snaps, exact")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    Booth b(rs, info(7));
    b.open();
    int clock = 9000, yl = 29, down = 1, dist = 10;
    auto snap = [&](fsim::PlayKind kind, int yards, bool counted, int foul, int foul_team, int ndown, int ndist) {
        fsim::PlayRecord r;
        r.kind = kind;
        r.quarter = 1;
        r.clock = std::int16_t(clock);
        r.offense = 1;
        r.down = std::uint8_t(down);
        r.distance = std::uint8_t(dist);
        r.yardline = std::uint8_t(yl);
        r.yards = std::int16_t(yards);
        r.counted = counted;
        r.foul = std::uint8_t(foul);
        r.foul_team = std::int8_t(foul_team);
        r.foul_accepted = foul != 0;
        if (kind == fsim::PlayKind::Run) r.carrier = fsim::kPersonReceiver + 4;
        if (kind == fsim::PlayKind::Pass) r.passer = fsim::kPersonQB, r.target = r.carrier = fsim::kPersonReceiver;
        r.first_down = ndown == 1;
        r.next_offense = 1;
        r.next_down = std::uint8_t(ndown);
        r.next_distance = std::uint8_t(ndist);
        r.next_yardline = std::uint8_t(yl + yards);
        After a;
        a.quarter = 1;
        a.clock = (clock - 400) / 10.0;
        a.offense = 1;
        a.down = ndown;
        a.distance = ndist;
        a.yardline = yl + yards;
        b.record(r, a);
        clock -= 400;
        yl += yards;
        down = ndown;
        dist = ndist;
    };
    using K = fsim::PlayKind;
    const int fs = int(fsim::Foul::FalseStart), dh = int(fsim::Foul::DefensiveHolding);
    snap(K::Run, -2, true, 0, -1, 2, 12);
    snap(K::NoPlay, -5, false, fs, 1, 2, 17);
    snap(K::NoPlay, -5, false, fs, 1, 2, 22);
    snap(K::Pass, 5, false, dh, 0, 1, 10); // the catch wiped out: 5 yards from the previous spot, first down
    snap(K::Run, 4, true, 0, -1, 2, 6);
    snap(K::Run, 1, true, 0, -1, 3, 5);
    snap(K::Pass, 38, true, 0, -1, 1, 10);
    snap(K::Pass, 9, true, 0, -1, 2, 1);
    snap(K::Run, 9, true, 0, -1, 1, 10);
    CHECK(yl == 83); // the Skyline 17
    CHECK(b.result_facts().at("drive_count") == 6);
    CHECK(b.result_facts().at("drive_gained") == 54);
    CHECK(b.result_token("drive_gained") == "fifty-four yards");
    CHECK(b.result_token("drive_count") == "six plays");
    for (const Line& l : b.lines())
        if (l.rule == "tally.drive" || l.rule.rfind("pre.drive", 0) == 0) CHECK_MESSAGE(l.text.find("about") == std::string::npos, l.text);
}

// A drive that opens with a flag before its first snap (week 14 regenerated, 2026-12-08): the punt was downed at the
// Forge 12, a false start moved it to the 7, and the tally counted from the 7. The drive starts where the ball was.
TEST_CASE("the drive tally: a flag before the first snap counts against the drive")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    Booth b(rs, info(7));
    b.open();
    int clock = 9000, yl = 12, down = 1, dist = 10;
    auto snap = [&](fsim::PlayKind kind, int yards, bool counted, int foul, int ndown, int ndist) {
        fsim::PlayRecord r;
        r.kind = kind;
        r.quarter = 1;
        r.clock = std::int16_t(clock);
        r.offense = 1;
        r.down = std::uint8_t(down);
        r.distance = std::uint8_t(dist);
        r.yardline = std::uint8_t(yl);
        r.yards = std::int16_t(yards);
        r.counted = counted;
        r.foul = std::uint8_t(foul);
        r.foul_team = std::int8_t(foul ? 1 : -1);
        r.foul_accepted = foul != 0;
        if (kind == fsim::PlayKind::Run) r.carrier = fsim::kPersonReceiver + 4;
        r.first_down = ndown == 1 && kind != fsim::PlayKind::NoPlay;
        r.next_offense = 1;
        r.next_down = std::uint8_t(ndown);
        r.next_distance = std::uint8_t(ndist);
        r.next_yardline = std::uint8_t(yl + yards);
        After a;
        a.quarter = 1;
        a.clock = (clock - 400) / 10.0;
        a.offense = 1;
        a.down = ndown;
        a.distance = ndist;
        a.yardline = yl + yards;
        b.record(r, a);
        clock -= 400;
        yl += yards;
        down = ndown;
        dist = ndist;
    };
    using K = fsim::PlayKind;
    snap(K::NoPlay, -5, false, int(fsim::Foul::FalseStart), 1, 15);
    snap(K::Run, 20, true, 0, 1, 10);
    snap(K::Run, 10, true, 0, 1, 10);
    CHECK(yl == 37);
    CHECK(b.result_facts().at("drive_count") == 2);
    CHECK(b.result_facts().at("drive_gained") == 25); // from the 12, not the 7
}

// Review 2026-12-08 (1, 2, 4, 5, 6) over 30 games: verbs that agree with the gain, results that know an incompletion,
// the phrase families' rests, a stopped fourth down called as a stop, a turnover's result, and payoffs that fire
// only when the prediction is settled.
TEST_CASE("the week 14 review: wording that agrees with the play, rests, and payoffs")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    std::map<std::string, int> n;
    for (std::uint64_t seed = 31; seed <= 60; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        std::map<std::string, int> last; // family -> snap last said
        std::set<std::string> follows; // an answer to a hand-off still speaks from a resting family
        for (const Rule& r : rs.rules())
            if (r.event.size() > 6 && r.event.compare(r.event.size() - 6, 6, "Follow") == 0) follows.insert(r.id);
        auto family = [&](const Line& l, const char* id, const std::regex& re, int rest) {
            if (!std::regex_search(l.text, re)) return;
            if (follows.count(l.rule)) return;
            ++n[id];
            const auto it = last.find(id);
            if (it != last.end()) CHECK_MESSAGE(l.snap - it->second >= rest, std::string(id) << " at snap " << l.snap << " after " << it->second << ": " << l.text);
            last[id] = l.snap;
        };
        static const std::regex if_im("If I'm (the|calling|[A-Z])"), watch("(^|[.!?] )Watch "), draft("overall pick");
        bool kick_seen = false;
        for (const Line& l : b.booth->lines()) {
            if (l.snap < 0) continue;
            const fsim::PlayRecord& r = plays[std::size_t(l.snap)];
            const bool scrimmage = r.kind == fsim::PlayKind::Pass || r.kind == fsim::PlayKind::Run || r.kind == fsim::PlayKind::Scramble || r.kind == fsim::PlayKind::Sack;
            family(l, "if_im", if_im, 15);
            family(l, "watch", watch, 12);
            if (std::regex_search(l.text, draft)) {
                ++n["draft"];
                CHECK_MESSAGE(n["draft_game"]++ == 0, "a second draft angle: " << l.text);
            }
            // gain or loss: no "up to" / "gets the" after a loss; an incompletion isn't "short of the sticks"
            if (scrimmage && r.yards < 0 && (l.slot == "result" || l.slot == "tally")) {
                ++n["loss_lines"];
                for (const char* w : {" is up to ", "That gets the", "That takes the"}) CHECK_MESSAGE(l.text.find(w) == std::string::npos, l.text);
            }
            if (r.kind == fsim::PlayKind::Pass && !r.completed && l.slot == "result") {
                ++n["incomplete_results"];
                CHECK_MESSAGE(l.text.find("hort of the sticks") == std::string::npos, l.text);
            }
            // a fourth down that came up short: called as a stop, not a highlight
            if (scrimmage && l.slot == "live" && r.down == 4 && !r.first_down && !r.touchdown && !r.turnover && r.counted &&
                (r.completed || r.kind == fsim::PlayKind::Run) && r.distance - r.yards >= 1) {
                ++n["fourth_short"];
                CHECK_MESSAGE((l.rule.rfind("call.fourth.short", 0) == 0 || l.rule.find(".short") != std::string::npos), l.rule << ": " << l.text);
            }
            // a sack that lost nothing isn't called as one that did
            if (r.kind == fsim::PlayKind::Sack && l.slot == "live" && r.yards >= 0 && l.rule.find("fumble") == std::string::npos) {
                ++n["noloss_sacks"];
                CHECK_MESSAGE(l.rule == "call.sack.noloss", l.rule << ": " << l.text);
            }
            // Harmon's open-receiver read only on a catch that wasn't contested
            if (l.rule == "bd.third.conv.route") CHECK(!r.contested);
            // the referee's yards, then a set-up that says the penalty cost them: never back to back
            if (l.rule == "pre.first.long.cost") ++n["cost"];
            if (l.rule.rfind("res.turnover", 0) == 0) ++n["turnover_results"];
            // payoffs: only when settled
            if (l.rule.rfind("payoff.pa", 0) == 0) { ++n["pa"]; CHECK(r.play_action); }
            if (l.rule == "payoff.went") { ++n["went"]; CHECK(r.down == 4); CHECK(scrimmage); }
            if (l.rule == "payoff.stop") { ++n["stop"]; CHECK(r.down == 4); CHECK(!r.first_down); }
            if (l.rule.rfind("payoff.plan", 0) == 0) ++n["plan"];
            if (l.rule == "payoff.tested.quiet") ++n["quiet"];
            kick_seen = kick_seen || r.kind == fsim::PlayKind::Punt;
        }
        n["draft_game"] = 0;
        const auto& ls = b.booth->lines();
        for (std::size_t i = 1; i < ls.size(); ++i)
            if (ls[i].rule == "pre.first.long.cost") CHECK_MESSAGE(ls[i - 1].speaker != Speaker::Referee, ls[i].text);
        // every turnover snap has a result line
        for (std::size_t i = 0; i < plays.size(); ++i) {
            const fsim::PlayRecord& r = plays[i];
            if (!r.turnover || r.touchdown || !(r.kind == fsim::PlayKind::Pass || r.kind == fsim::PlayKind::Run || r.kind == fsim::PlayKind::Scramble || r.kind == fsim::PlayKind::Sack)) continue;
            bool result = false;
            for (const Line& l : ls) result = result || (l.snap == int(i) && l.slot == "result");
            ++n["turnovers"];
            CHECK_MESSAGE(result, "turnover at snap " << i << " with no result line");
        }
        (void)kick_seen;
    }
    std::ostringstream out;
    for (const auto& [k, v] : n)
        if (k != "draft_game") out << k << " " << v << ", ";
    MESSAGE(out.str());
    CHECK(n["if_im"] > 0);
    CHECK(n["loss_lines"] > 0);
    CHECK(n["incomplete_results"] > 0);
}

// Team names by their place in the sentence (review 2026-12-08, 4a, phase 2): the nickname, the city and "they" in
// turn; the city never as the subject of a plural verb; "they" only right after the same team was the subject, with
// no other team named in between; a call's tag ("Touchdown!") sometimes leaves the team out.
TEST_CASE("team names: nickname, city and they in turn, each where the sentence allows it")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    std::map<char, int> kinds;
    std::map<std::string, int> per; // "team kind" -> count
    // (the word before is kept: after make / let / help / watch / see the verb is a bare infinitive, "make Boston stop it")
    static const std::regex plural_city(R"((\w*)\W*\b(Boston|Philadelphia) (are|have|were|aren't|haven't|weren't|don't|do|need|want|go|get|keep|take|come|start|win|lose|lead|trail|hold|stop|give|know|run|throw)\b)");
    static const std::regex lower_they(R"((^|[^.][.!?] )(they|them|their) )"); // an ellipsis ("...they hold!") isn't a sentence end
    for (std::uint64_t seed = 31; seed <= 50; ++seed) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& names = b.booth->team_names();
        for (std::size_t i = 0; i < names.size(); ++i) {
            const Booth::TeamName& n = names[i];
            ++kinds[n.kind];
            ++per[std::string(n.team == 0 ? "Freedom " : "Founders ") + n.kind];
            if (n.kind == 'c') CHECK(n.form != 's');
            if (n.kind == 'p') {
                CHECK((n.form == 's' || n.form == 'v' || n.form == 'o' || n.form == 'p'));
                // the name just before it, any team, any form token: this team, on this line or the one before
                REQUIRE(i > 0);
                CHECK(names[i - 1].team == n.team);
                CHECK(names[i - 1].line + 1 >= n.line);
            }
            if (n.kind == 'd') CHECK(n.form == 'd');
        }
        for (const Line& l : b.booth->lines()) {
            for (auto m = std::sregex_iterator(l.text.begin(), l.text.end(), plural_city); m != std::sregex_iterator(); ++m) {
                static const std::set<std::string> bare = {"make", "makes", "let", "lets", "help", "helps", "watch", "see"};
                CHECK_MESSAGE(bare.count((*m)[1].str()) == 1, l.text);
            }
            CHECK_MESSAGE(!std::regex_search(l.text, lower_they), l.text);
            CHECK_MESSAGE(l.text.find(" !") == std::string::npos, l.text);
            CHECK_MESSAGE(l.text.find(" .") == std::string::npos, l.text);
        }
    }
    for (const auto& [k, c] : per) MESSAGE(k << ": " << c);
    CHECK(kinds['n'] > 0);
    CHECK(kinds['c'] > 0);
    CHECK(kinds['p'] > 0);
    CHECK(kinds['d'] > 0);
    CHECK(kinds['n'] > kinds['c']); // the nickname is still the usual name
}

// Review 2026-12-09 (week 14, A2): the three-and-out count is of drives in a row, not punts in a row. The Skyline's
// drives that day: a touchdown between two short punts used to leave the count standing, so "two three-and-outs in a
// row" came at Q4 4:30 after a touchdown drive. A score, a turnover, downs or the half resets it; a muff the kickers
// recover is not a three-and-out.
TEST_CASE("the three-and-out count: drives in a row, reset by any other drive end")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    BoothInfo bi = info(11);
    std::vector<std::pair<int, double>> punts; // (the punt's quarter clock in seconds, angle_three_out)
    double now = 900;
    bi.query_log = [&](const std::string& event, const Facts& f) {
        if (event != "Punt") return;
        const auto it = f.find("angle_three_out");
        punts.push_back({int(now), it == f.end() ? 0.0 : it->second});
    };
    Booth b(rs, bi);
    b.open();
    using K = fsim::PlayKind;
    int q = 1, clock = 9000;
    std::array<int, 2> score{};
    auto rec = [&](K kind, int off, int next_off, int yl, int yards, bool td, int kres) {
        fsim::PlayRecord r;
        r.kind = kind;
        r.quarter = std::uint8_t(q);
        r.clock = std::int16_t(clock);
        r.offense = std::int8_t(off);
        r.down = 1;
        r.distance = 10;
        r.yardline = std::uint8_t(yl);
        r.yards = std::int16_t(yards);
        r.score_off = std::uint8_t(score[std::size_t(off)]);
        r.score_def = std::uint8_t(score[std::size_t(1 - off)]);
        if (kind == K::Run) r.carrier = fsim::kPersonReceiver + 4;
        r.touchdown = td;
        r.kick_result = std::uint8_t(kres);
        r.kick_distance = kind == K::Punt ? 45 : 30;
        r.made = kind == K::FieldGoal || kind == K::ExtraPoint;
        if (kind == K::Punt) r.kicker = std::int8_t(fsim::kPunterPerson);
        if (kind == K::FieldGoal || kind == K::ExtraPoint || kind == K::Kickoff) r.kicker = std::int8_t(fsim::kKickerPerson);
        if (td) score[std::size_t(off)] += 6;
        if (kind == K::FieldGoal) score[std::size_t(off)] += 3;
        if (kind == K::ExtraPoint) score[std::size_t(off)] += 1;
        r.next_offense = std::uint8_t(next_off);
        r.next_down = 1;
        r.next_distance = 10;
        r.next_yardline = 30;
        now = clock / 10.0;
        clock = std::max(0, clock - 300);
        After a;
        a.quarter = q;
        a.clock = clock / 10.0;
        a.offense = next_off;
        a.yardline = 30;
        a.score = score;
        b.record(r, a);
    };
    const int returned = int(fsim::KickResult::Returned), muff = int(fsim::KickResult::MuffLost);
    // one drive by team t: n runs of three yards, then how it ended
    enum End { Punt, TD, FG, Half, Muff };
    auto drive = [&](int t, int n, End end) {
        for (int i = 0; i < n; ++i) rec(K::Run, t, (i + 1 == n && end == Half) ? 1 - t : t, 30 + 3 * i, 3, false, 0);
        switch (end) {
        case Punt: rec(K::Punt, t, 1 - t, 30 + 3 * n, 0, false, returned); break;
        case Muff: rec(K::Punt, t, t, 30 + 3 * n, 0, false, muff); break;
        case TD:
            rec(K::Run, t, t, 95, 5, true, 0);
            rec(K::ExtraPoint, t, t, 85, 0, false, 0);
            rec(K::Kickoff, t, 1 - t, 35, 0, false, int(fsim::KickResult::Touchback));
            break;
        case FG:
            rec(K::FieldGoal, t, t, 70, 0, false, 0);
            rec(K::Kickoff, t, 1 - t, 35, 0, false, int(fsim::KickResult::Touchback));
            break;
        case Half: break;
        }
    };
    const int sky = 1, forge = 0;
    auto forge_drive = [&]() { drive(forge, 5, Punt); }; // never a three-and-out
    drive(sky, 5, Punt);  // Q1 15:00
    forge_drive();
    drive(sky, 3, Punt);  // Q1 10:30: one
    forge_drive();
    drive(sky, 2, TD);    // Q1 7:03: three snaps with the scoring run
    forge_drive();
    drive(sky, 4, FG);    // Q1 3:20
    forge_drive();
    drive(sky, 9, FG);    // Q2 14:55
    forge_drive();
    drive(sky, 6, Punt);  // Q2 6:06
    forge_drive();
    drive(sky, 1, Half);  // Q2 0:07
    q = 3;
    clock = 9000;
    rec(K::Kickoff, forge, sky, 35, 0, false, int(fsim::KickResult::Touchback));
    forge_drive();        // (the second half opens; the Forge's drive in the replay's order)
    drive(sky, 3, Punt);  // Q3 11:30: one
    forge_drive();
    drive(sky, 3, Punt);  // Q3 6:20: two in a row - said
    const std::size_t at_q3 = punts.size() - 1;
    forge_drive();
    drive(sky, 6, TD);    // Q3 0:59: seven snaps, a touchdown
    forge_drive();
    drive(sky, 3, Punt);  // Q4 4:30: one again - not said
    const std::size_t at_q4 = punts.size() - 1;
    // the Forge: a three-and-out, then a short punt they muff back (not a three-and-out, and the drive after it
    // counts its own snaps), then a three-and-out: never two in a row
    drive(forge, 3, Punt);
    drive(sky, 5, Punt);
    drive(forge, 3, Muff);
    const std::size_t the_muff = punts.size() - 1;
    drive(forge, 3, Punt);
    const std::size_t after_muff = punts.size() - 1;
    CHECK(punts[at_q3].second > 0);
    CHECK(punts[at_q4].second == 0);
    CHECK(punts[the_muff].second == 0);
    CHECK(punts[after_muff].second == 0);
    int said = 0;
    for (const auto& p : punts) said += p.second > 0;
    CHECK(said == 1);
}

// Booth plan 1e (commit only what plays): a line chosen and then let go by the angle-repeat check leaves no trace. Two
// angle rules name the quarterback: the first, then a once-a-game line that waits for it. Chosen a snap or two after the
// first (the same man), the second is let go; if the drop had recorded it, once-a-game would keep it silent for good.
TEST_CASE("commit only what plays: an angle let go by the repeat check records nothing")
{
    RuleSet rs;
    Booth::declare(rs);
    rs.load_json(R"({"rules": [
        {"id": "t.first", "event": "Angle", "speaker": "analyst", "slot": "angle", "when": {"said_t_first": 0}, "set": {"said_t_first": [1, 0]}, "lines": ["{qb} first."]},
        {"id": "t.once", "event": "Angle", "speaker": "analyst", "slot": "angle", "when": {"said_t_first": 1}, "once_per_game": true, "lines": ["{qb} once."]}
    ]})", "t.json");
    rs.validate();
    REQUIRE(rs.errors().empty());
    int dropped_games = 0;
    for (std::uint64_t seed = 31; seed <= 40; ++seed) {
        BoothInfo bi = info(seed);
        int asked = 0; // angle queries once the first line is said: the second rule holds on each
        bi.query_log = [&](const std::string& event, const Facts& f) {
            const auto it = f.find("said_t_first");
            if (event == "Angle" && it != f.end() && it->second == 1) ++asked;
        };
        const Broadcast b = broadcast_game(setup(seed), rs, bi);
        int first = 0, once = 0, first_snap = -1, once_snap = -1;
        for (const Line& l : b.booth->lines()) {
            if (l.rule == "t.first") ++first, first_snap = l.snap;
            if (l.rule == "t.once") ++once, once_snap = l.snap;
        }
        if (first == 0 || asked == 0) continue;
        CHECK(once == 1); // every query found it; a drop recorded nothing, so it is said at the next one that plays
        if (asked > 1) { // it was let go at least once before it was said
            ++dropped_games;
            CHECK(once_snap - first_snap > 2);
        }
    }
    MESSAGE("games with a let-go angle: " << dropped_games);
    CHECK(dropped_games > 0);
}

TEST_CASE("booth plan 7: a story the ticker cuts at the snap comes back at a later set-up, or lapses; uncut, none does")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int resumed = 0, cut = 0;
    for (std::uint64_t seed : {23ULL, 24ULL, 25ULL, 26ULL}) {
        BoothInfo b = info(seed);
        b.season[0].facts = {{"wins", 6}, {"losses", 2}, {"games", 8}, {"streak", 3}, {"last_result", 1}, {"last_pf", 31}, {"last_pa", 10},
                             {"div_rank", 1}, {"week", 9}};
        b.season[0].tokens = {{"last_opponent", "Comets"}};
        b.season[1].facts = {{"wins", 2}, {"losses", 6}, {"games", 8}, {"streak", -4}, {"last_result", -1}, {"last_pf", 17}, {"last_pa", 20},
                             {"div_rank", 3}, {"week", 9}};
        b.season[1].tokens = {{"last_opponent", "Pilots"}};
        std::size_t seen = 0;
        std::vector<std::string> cut_texts;
        // the 3D ticker: every story still "waiting" from before this snap is dropped
        auto ticker = [&](Booth& booth) {
            const std::vector<Line>& all = booth.lines();
            for (; seen < all.size(); ++seen)
                if (all[seen].event == "Story" && all[seen].snap >= 0 && all[seen].optional && !all[seen].survives_snap) { // (cut keeps only those naming a team)
                    booth.cut(seen);
                    cut_texts.push_back(all[seen].text);
                }
        };
        const Broadcast g = broadcast_game(setup(seed), rs, b, true, {}, ticker);
        cut += static_cast<int>(cut_texts.size());
        for (const Line& l : g.booth->lines()) {
            if (l.event != "Resume") continue;
            ++resumed;
            bool names_one = false;
            for (const std::string& t : cut_texts) names_one = names_one || l.text.find(t) != std::string::npos;
            CHECK_MESSAGE(names_one, l.text);
            MESSAGE(l.text);
        }
        const Broadcast plain = broadcast_game(setup(seed), rs, b, true);
        for (const Line& l : plain.booth->lines()) CHECK(l.event != "Resume");
    }
    MESSAGE("stories cut " << cut << ", resumed " << resumed);
    REQUIRE(cut > 0);
    CHECK(resumed > 0);
    CHECK(resumed <= cut);
}
