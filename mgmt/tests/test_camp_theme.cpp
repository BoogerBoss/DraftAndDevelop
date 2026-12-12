// #127 Camp theme: every theme picked by some AI teams (none above about 30 %, WARN); the head coach's suggestion and
// reason; the pick window; the rating buffs on game days of weeks 1-4 only, two-sided; Business as usual's penalties
// and its end at week 4 (the morale lifted); The You You Could Be's roll and cost; Install, 1 on 1s, Marathon and
// Conditioning's hooks; position battles named, split, read weekly and closed at the cut-down.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/camp_theme.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 1290}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
    Lab() { build_all_depth_charts(w); }
};

Player* first_of(World& w, const std::string& team, const char* group)
{
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == group) return p;
    return nullptr;
}

int delta(const World& w, const Player& p, const char* key)
{
    const std::vector<int>* d = camp_theme_game_deltas(w, p);
    return d ? (*d)[static_cast<std::size_t>(w.pd.rating(key))] : 0;
}

int mood_of(const World& w, const std::string& id, const char* kind)
{
    int n = 0;
    for (const auto& m : w.files.at(id).mood) n += m.kind == kind;
    return n;
}

// A base slot on the team's chart with two healthy roster players at the top (package, slot, the two).
bool two_deep(const World& w, const std::string& team, std::string& pkg, std::string& slot, std::vector<std::string>& ids)
{
    for (const auto& [pk, slots] : w.teams.at(team).depth.chart) {
        if (pk != "base_off" && pk != "base_def") continue;
        for (const auto& [sl, list] : slots) {
            std::vector<std::string> v;
            for (const auto& id : list) {
                const Player* p = w.player(id);
                if (p && p->teamId == team && p->status == Status::Roster && std::find(v.begin(), v.end(), id) == v.end()) v.push_back(id);
            }
            if (v.size() < 2) continue;
            pkg = pk;
            slot = sl;
            ids = {v[0], v[1]};
            return true;
        }
    }
    return false;
}

} // namespace

TEST_CASE("camp theme (#127): the ten themes from the data, every rating key a rating (old names: reading_offense / reading_defense)")
{
    Lab L;
    const auto& t = camp_themes(L.w);
    REQUIRE(t.size() == 10);
    for (const char* id : {"install", "conditioning", "one_on_ones", "marathon", "ground_and_pound", "red_zone", "drop_back_pass", "turnover_battle",
                           "you_you_could_be", "business_as_usual"})
        CHECK_MESSAGE(camp_theme_def(L.w, id) != nullptr, id);
    // every key in the themes is a rating on the cards (data/players/ratings.json)
    for (const auto& d : t)
        for (const char* part : {"offence", "defence", "all"})
            if (d.raw.contains(part))
                for (auto it = d.raw.at(part).begin(); it != d.raw.at(part).end(); ++it) CHECK_MESSAGE(L.w.pd.rating(it.key()) >= 0, d.id << ": " << it.key());
}

TEST_CASE("camp theme (#127): every theme is picked by some AI teams; none above about 30 % (WARN); the head coach gives a reason")
{
    Lab L;
    std::map<std::string, int> n;
    int picks = 0;
    for (int seed = 0; seed < 8; ++seed)
        for (const auto& t : L.w.L.teams) {
            Rng r(0x127u + static_cast<std::uint64_t>(seed) * 7919u, Rng::hash(t.id) | 1u);
            ++n[camp_theme_ai_pick(L.w, t.id, r)];
            ++picks;
        }
    double top = 0;
    for (const auto& d : camp_themes(L.w)) {
        CHECK_MESSAGE(n[d.id] > 0, d.id << " never picked");
        top = std::max(top, 100.0 * n[d.id] / picks);
        MESSAGE(d.id << " " << n[d.id]);
    }
    WARN_MESSAGE(top <= 30.0, "top theme share " << top << " % (soak target: none above about 30 %)");
    for (const auto& t : L.w.L.teams) {
        const CampThemeSuggestion s = camp_theme_suggestion(L.w, t.id);
        CHECK(camp_theme_def(L.w, s.id) != nullptr);
        CHECK_FALSE(s.reason.empty());
    }
}

TEST_CASE("camp theme (#127): you pick from a week before camp until it opens; the suggestion stands otherwise; named at camp, AI too")
{
    Lab L;
    World& w = L.w;
    const int camp = w.year.day_of("camp"), sug = camp_theme_suggest_day(w);
    w.userTeam = L.A;
    w.today = sug - 1;
    CHECK_FALSE(set_camp_theme(w, L.A, "red_zone").empty()); // not yet
    w.today = sug;
    camp_theme_daily(w);
    CHECK(w.teams.at(L.A).campThemeSuggestSeason == w.year.season);
    CHECK_FALSE(w.teams.at(L.A).campThemeReason.empty());
    int suggestLines = 0;
    for (const auto& t : w.log) suggestLines += t.kind == "camp_theme_suggest" && t.day == sug;
    CHECK(suggestLines == static_cast<int>(w.L.teams.size()));
    CHECK_FALSE(set_camp_theme(w, L.A, "no_such_theme").empty());
    CHECK(set_camp_theme(w, L.A, "red_zone").empty());
    w.today = camp;
    camp_theme_camp_open(w);
    CHECK(camp_theme_of(w, L.A) == "red_zone");
    CHECK(w.teams.at(L.A).campThemeBy == "you");
    for (const auto& t : w.L.teams) CHECK_FALSE(camp_theme_of(w, t.id).empty()); // every team named one
    CHECK(camp_theme_summary(w).at("teams").get<int>() == static_cast<int>(w.L.teams.size()));
    // announced in the news
    int news = 0;
    for (const auto& t : w.log) news += t.kind == "camp_theme" && t.teamId == L.A && t.line.find("Red zone") != std::string::npos;
    CHECK(news == 1);
    CHECK_FALSE(set_camp_theme(w, L.A, "install").empty()); // named: no change
    // AI battles stay within the cap
    for (const auto& t : w.L.teams) {
        int open = 0;
        for (const auto& b : w.teams.at(t.id).battles) open += b.open;
        CHECK(open <= w.practiceData.at("campTheme").at("battles").value("aiMax", 3));
    }
}

TEST_CASE("camp theme (#127): rating buffs on game days of weeks 1-4 only, two-sided; the marker shows from naming through week 4")
{
    Lab L;
    World& w = L.w;
    w.today = w.year.day_of("camp");
    name_camp_theme(w, L.A, "ground_and_pound", "you");
    Player* rb = first_of(w, L.A, "RB");
    Player* ol = first_of(w, L.A, "OL");
    Player* dl = first_of(w, L.A, "DL");
    REQUIRE(rb);
    REQUIRE(ol);
    REQUIRE(dl);
    REQUIRE(w.year.weekGames.size() >= 5);
    // camp and preseason: nothing on the field, the marker already shown
    CHECK(camp_theme_game_deltas(w, *rb) == nullptr);
    CHECK(camp_theme_boost(w, *rb, w.pd.rating("vision")) == 5);
    if (!w.year.preseasonGames.empty()) {
        w.today = w.year.preseasonGames.front();
        CHECK(camp_theme_game_deltas(w, *rb) == nullptr);
    }
    for (int wk = 1; wk <= 4; ++wk) {
        w.today = w.year.weekGames[static_cast<std::size_t>(wk - 1)];
        CHECK(delta(w, *rb, "vision") == 5);
        CHECK(delta(w, *ol, "run_block_power") == 5);
        CHECK(delta(w, *ol, "run_block_technique") == 5);
        CHECK(delta(w, *ol, "run_block_footwork") == 5);
        CHECK(delta(w, *ol, "anchor") == 0); // the defence's anchor, not the line's
        CHECK(delta(w, *dl, "block_shedding") == 5);
        CHECK(delta(w, *dl, "anchor") == 5);
        CHECK(delta(w, *dl, "vision") == 0);
    }
    w.today = w.year.weekGames[4];
    CHECK(camp_theme_game_deltas(w, *rb) == nullptr);
    CHECK(camp_theme_boost(w, *rb, w.pd.rating("vision")) == 0);
    // Drop back pass: +3 / +3 on the defence
    Lab M;
    M.w.today = M.w.year.weekGames[0];
    name_camp_theme(M.w, M.A, "drop_back_pass", "staff");
    Player* cb = first_of(M.w, M.A, "CB");
    Player* qb = first_of(M.w, M.A, "QB");
    REQUIRE(cb);
    REQUIRE(qb);
    CHECK(delta(M.w, *cb, "man_coverage") == 3);
    CHECK(delta(M.w, *cb, "zone_coverage") == 3);
    CHECK(delta(M.w, *qb, "progressions") == 5);
    CHECK(delta(M.w, *qb, "man_coverage") == 0);
}

TEST_CASE("camp theme (#127): Business as usual - three reads and discipline, ~10 % fewer fouls, morale -5; all of it ends at week 4")
{
    Lab L;
    World& w = L.w;
    w.today = w.year.day_of("camp");
    name_camp_theme(w, L.A, "business_as_usual", "you");
    Player* lb = first_of(w, L.A, "LB");
    REQUIRE(lb);
    CHECK(mood_of(w, lb->id, "camp_business") == 1);
    w.today = w.year.weekGames[0];
    CHECK(delta(w, *lb, "scheme_discipline") == 5);
    CHECK(delta(w, *lb, "reading_offense") == 5);
    CHECK(delta(w, *lb, "reading_defense") == 5);
    // 10 % fewer fouls through the sim's curve: (100 - d)^1.3 x 0.9
    const int d50 = camp_theme_penalties(w, *lb, 50);
    CHECK(std::pow(100.0 - d50, 1.3) == doctest::Approx(0.9 * std::pow(50.0, 1.3)).epsilon(0.03));
    w.today = w.year.weekGames[3];
    camp_theme_daily(w);
    CHECK(mood_of(w, lb->id, "camp_business") == 1); // still held through week 4's game
    CHECK(w.teams.at(L.A).campThemeEnded != w.year.season);
    w.today = w.year.weekGames[3] + 1;
    camp_theme_daily(w);
    CHECK(w.teams.at(L.A).campThemeEnded == w.year.season);
    CHECK(mood_of(w, lb->id, "camp_business") == 0); // the morale cost lifted
    CHECK(camp_theme_game_deltas(w, *lb) == nullptr);
    CHECK(camp_theme_penalties(w, *lb, 50) == 50);
}

TEST_CASE("camp theme (#127): The You You Could Be - a 75 % roll a player, +1 potential before his peak; the team reads -5 in weeks 1-4")
{
    Lab L;
    World& w = L.w;
    w.today = w.year.day_of("camp");
    std::map<std::string, std::vector<double>> before;
    for (const Status st : {Status::Roster, Status::PracticeSquad})
        for (const Player* p : w.on_team(L.A, st)) before[p->id] = p->pot;
    name_camp_theme(w, L.A, "you_you_could_be", "you");
    const TeamFile& tf = w.teams.at(L.A);
    CHECK(tf.campThemeRolls > 0);
    CHECK(tf.campThemeHits <= tf.campThemeRolls);
    int changed = 0;
    for (const auto& [id, pot] : before) {
        const Player* p = w.player(id);
        bool any = false;
        for (std::size_t i = 0; i < pot.size(); ++i) {
            const double d = p->pot[i] - pot[i];
            CHECK((d == doctest::Approx(0.0) || d == doctest::Approx(1.0) || (pot[i] > 98.0 && p->pot[i] == doctest::Approx(99.0))));
            any = any || d > 0.5;
        }
        changed += any;
    }
    CHECK(changed == tf.campThemeHits);
    WARN_MESSAGE(std::abs(static_cast<double>(tf.campThemeHits) / std::max(1, tf.campThemeRolls) - 0.75) < 0.2, tf.campThemeHits << " of " << tf.campThemeRolls);
    // the cost: the whole team's reads -5 in weeks 1-4, nothing after
    Player* qb = first_of(w, L.A, "QB");
    Player* s = first_of(w, L.A, "S");
    REQUIRE(qb);
    REQUIRE(s);
    w.today = w.year.weekGames[1];
    CHECK(delta(w, *qb, "reading_defense") == -5);
    CHECK(delta(w, *s, "reading_offense") == -5);
    w.today = w.year.weekGames[4];
    CHECK(delta(w, *qb, "reading_defense") == 0);
}

TEST_CASE("camp theme (#127): Install, 1 on 1s, Marathon and Conditioning - their hooks run from camp to week 4")
{
    Lab L;
    World& w = L.w;
    w.today = w.year.day_of("camp");
    const std::string B = w.L.teams[1].id, C = w.L.teams[2].id, D = w.L.teams[3].id;
    name_camp_theme(w, L.A, "install", "you");
    name_camp_theme(w, B, "one_on_ones", "staff");
    name_camp_theme(w, C, "marathon", "staff");
    name_camp_theme(w, D, "conditioning", "staff");
    // Install: the learning period about 40 % shorter; new players twice as fast
    for (const Player* p : w.on_team(L.A, Status::Roster)) CHECK(camp_theme_learning_mult(w, *p) == doctest::Approx(p->yearsWithTeam == 0 ? 2.0 : 1.0 / 0.6));
    for (const Player* p : w.on_team(B, Status::Roster)) CHECK(camp_theme_learning_mult(w, *p) == doctest::Approx(1.0));
    // 1 on 1s: the read x2; Marathon: chemistry x1.5 and a +5 mood that fades to nothing at week 4's game
    CHECK(camp_theme_exposure_mult(w, B) == doctest::Approx(2.0));
    CHECK(camp_theme_exposure_mult(w, L.A) == doctest::Approx(1.0));
    CHECK(camp_theme_chemistry_mult(w, C) == doctest::Approx(1.5));
    const Player* cp = w.on_team(C, Status::Roster).front();
    double m0 = 0;
    for (const auto& m : w.files.at(cp->id).mood)
        if (m.kind == "camp_marathon") m0 = reason_now(w, m);
    CHECK(m0 > 0);
    // Conditioning: proneness -3 and the in-game risk in weeks 1-4; out of shape fixed by the first preseason game
    Player* dp = w.on_team(D, Status::Roster).front();
    w.file(dp->id).outOfShape = "out";
    w.today = w.year.preseasonGames.empty() ? w.year.day_of("cutdown") : w.year.preseasonGames.front();
    camp_theme_daily(w);
    CHECK(w.files.at(dp->id).outOfShape.empty());
    w.today = w.year.weekGames[2];
    CHECK(camp_theme_proneness(w, *dp, 10) == 7);
    CHECK(camp_theme_proneness(w, *dp, 2) == 1);
    CHECK(camp_theme_injury_mult(w, *dp) == doctest::Approx(0.85));
    w.today = camp_theme_end_day(w);
    double m4 = 1;
    for (const auto& m : w.files.at(cp->id).mood)
        if (m.kind == "camp_marathon") m4 = reason_now(w, m);
    CHECK(m4 == doctest::Approx(0.0));
    w.today = w.year.weekGames[4];
    CHECK(camp_theme_learning_mult(w, *w.on_team(L.A, Status::Roster).front()) == doctest::Approx(1.0));
    CHECK(camp_theme_exposure_mult(w, B) == doctest::Approx(1.0));
    CHECK(camp_theme_chemistry_mult(w, C) == doctest::Approx(1.0));
    CHECK(camp_theme_proneness(w, *dp, 10) == 10);
    CHECK(camp_theme_injury_mult(w, *dp) == doctest::Approx(1.0));
}

TEST_CASE("camp theme (#127): position battles - named, split reps and snaps, a weekly read, closed at the cut-down with the loser's mood")
{
    Lab L;
    World& w = L.w;
    const int camp = w.year.day_of("camp"), cut = w.year.day_of("cutdown");
    std::string pkg, slot;
    std::vector<std::string> ids;
    REQUIRE(two_deep(w, L.A, pkg, slot, ids));
    w.today = camp_theme_suggest_day(w) - 1;
    CHECK_FALSE(name_battle(w, L.A, pkg, slot, ids).empty()); // not open yet
    w.today = camp;
    name_camp_theme(w, L.A, "one_on_ones", "you");
    CHECK_FALSE(name_battle(w, L.A, pkg, slot, {ids[0]}).empty());        // one man is no battle
    CHECK_FALSE(name_battle(w, L.A, pkg, slot, {ids[0], ids[0]}).empty()); // twice
    CHECK_FALSE(name_battle(w, L.A, pkg, "no_such_slot", ids).empty());
    CHECK(name_battle(w, L.A, pkg, slot, ids).empty());
    CHECK_FALSE(name_battle(w, L.A, pkg, slot, ids).empty()); // that spot has one
    REQUIRE(battle_of(w, L.A, ids[0]) != nullptr);
    REQUIRE(battle_of(w, L.A, ids[1]) != nullptr);
    // the split: half the first-team reps (the rest at second-team value), the starter's and the backup's snaps shared
    CHECK(battle_rep_factor(w, L.A, ids[0], 1.0, 0.6) == doctest::Approx(0.8));
    CHECK(battle_snap_share(w, L.A, ids[1], 0.5, 0.3) == doctest::Approx(0.4));
    CHECK(battle_rep_factor(w, L.A, "nobody", 1.0, 0.6) == doctest::Approx(1.0));
    // drop and name again
    CHECK(drop_battle(w, L.A, pkg, slot).empty());
    CHECK(battle_of(w, L.A, ids[0]) == nullptr);
    CHECK(name_battle(w, L.A, pkg, slot, ids).empty());
    // the position coach's weekly read in camp
    w.today = camp + 6;
    camp_theme_daily(w);
    const PositionBattle* b = battle_of(w, L.A, ids[0]);
    REQUIRE(b);
    CHECK(b->reads == 1);
    CHECK_FALSE(b->read.empty());
    CHECK((b->leader == ids[0] || b->leader == ids[1]));
    // closed at the cut-down: a winner, the loser's mood, the end-of-camp line
    w.today = cut;
    camp_theme_cutdown(w);
    CHECK(battle_of(w, L.A, ids[0]) == nullptr);
    const PositionBattle& done = w.teams.at(L.A).battles.back();
    CHECK_FALSE(done.open);
    REQUIRE((done.winner == ids[0] || done.winner == ids[1]));
    const std::string loser = done.winner == ids[0] ? ids[1] : ids[0];
    CHECK(mood_of(w, loser, "lost_battle") == 1);
    CHECK(mood_of(w, done.winner, "lost_battle") == 0);
    int report = 0;
    for (const auto& t : w.log) report += t.kind == "camp_theme_report" && t.teamId == L.A && t.line.find("Battles:") != std::string::npos;
    CHECK(report == 1);
    CHECK_FALSE(name_battle(w, L.A, pkg, slot, ids).empty()); // closed after the cut-down
    const Json v = camp_theme_view(w, L.A);
    CHECK(v.at("battles").size() == 1);
    CHECK_FALSE(v.at("report").get<std::string>().empty());
}
