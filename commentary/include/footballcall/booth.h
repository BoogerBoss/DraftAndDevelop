#pragma once

// The booth (#110 C1-C8): a play-by-play voice and an analyst calling a game from the sim's records, as text.
// Fed one play record at a time, in order (with the snap's report and events when there are any), it keeps the
// game's memory and storylines (angles: lead changes, a big day, a hot or cold quarterback, a long drive ...) and
// lays each snap out the way a broadcast does: the set-up, the live call, the result, then maybe the analyst, then
// room for the crowd. It never changes the game: it only reads.

#include <array>
#include <functional>
#include <map>
#include <tuple>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "footballcall/rules.h"
#include "footballcall/sifter.h"
#include "footballsim/events.h"
#include "footballsim/game.h"

namespace fcall {

struct Decision; // booth plan 2a, below

struct BoothInfo {
    std::array<std::string, 2> team;   // nicknames as said: "Freedom", "Founders" (0 home, 1 away)
    std::array<std::string, 2> city;   // "Boston", "Philadelphia"
    std::string pbp_name = "Quinn", analyst_name = "Harmon";
    std::string pbp_full = "Quinn Marlow", analyst_full = "Dale Harmon"; // as they introduce themselves at the open
    // Who they are (Rob 2026-12-01: "who are these people and why are they here?"), said at the open.
    std::string pbp_bio = "calling the play-by-play", analyst_bio = "who played eleven seasons at linebacker in the Football League of America";
    std::string league = "Football League of America"; // {league}, every event (Rob 2026-12-03: "the league is called the Football League of America")
    bool playoff = false;
    std::uint64_t seed = 1;
    // A person's name (team, fsim Person): full and last. Empty: the booth uses his position ("the back").
    std::function<std::string(int team, int person)> full_name, last_name;
    int quarters = 4;
    double quarter_seconds = 900;
    // Who a person is (#110 C3/C8; management fills these, all optional). Background facts the booth may use:
    // rookie, years_pro, draft_round (0 undrafted), pro_bowls, contract_year, revenge (he played for the other team in
    // the last three seasons), career_td / career_pass_td (before this game, -1 unknown), and reputation from his
    // visible play (#74 style stats): rep_deep_thrower, rep_scrambler, rep_ball_hawk. Tokens: college, hometown,
    // draft_words ("a third-round pick", "undrafted"). Never ratings, potential or hidden traits.
    std::function<void(int team, int person, Facts& facts, Tokens& tokens)> background;
    // Season memory (#110 C8): has the booth told this story (topic) about him this season? / it just did.
    std::function<bool(int team, int person, const std::string& topic)> said_this_season;
    std::function<void(int team, int person, const std::string& topic)> mark_said;
    // A rule's own last airing (booth plan 4b): the weeks since the booth said this rule (by heard_key: its topic, or its
    // id) this season (none: -1), and "it just did". Asked only for the keys of rules that test self.games_since_heard.
    std::function<int(const std::string& rule)> rule_heard_ago;
    std::function<void(const std::string& rule)> mark_rule_heard;
    // Tools: the sifter's news as it happens (booth plan 5f, --booth-sift): the record index and "complete <id> ?v=x".
    std::function<void(int index, const std::string& what)> sift_log;
    // The game's stories (#110 C3 stories; management fills these, all optional): what the booth knows away from the field.
    // A team's season so far (facts, per team: wins, losses, ties, games, streak (+ won N straight, - lost N),
    // last_result (1 won, -1 lost, 0.5 tied, 0 no game yet), last_pf / last_pa / last_home (its last game), div_rank,
    // games_back, seed (the seed if the season ended today, 0 out), week, last_season_wins, last_season_playoff,
    // champion (won it all last season); token last_opponent). The matchup, from the home team's side (facts
    // division, rival (each other's named rival), rivalry (0-100, how heated), meetings, home_wins, away_wins (the
    // last three seasons and this one), last (they have met), last_home_won (1, 0, 0.5 a tie), last_home_score,
    // last_away_score, last_ago (seasons ago, 0 this one), last_playoff, streak (+ home won the last N, - away)).
    // Plain data: safe to hand to another thread.
    struct Story {
        Facts facts;
        Tokens tokens;
    };
    std::array<Story, 2> season;
    Story matchup;
    // Who's missing (#110 group 2, the week's public injury report): each team's notable players not playing today,
    // most notable first. Facts: out_rank (2 a team leader or a Pro Bowler, 1 a regular starter), out_group (1 QB, 2 RB,
    // 3 WR, 4 TE, 5 OL, 6 DL, 7 LB, 8 CB, 9 S, 10 K/P), out_leader, out_pro_bowl, out_timeline (0 none given, 1 week to
    // week, 2 out some weeks, 3 season-ending). Tokens: out_name, out_last, out_pos ("receiver"), out_role ("their
    // leading receiver"), out_injury ("hamstring"), out_timeline_words ("for the season").
    std::array<std::vector<Story>, 2> missing;
    // Each team's season facts also carry (#110 groups 3-5, when management has them): the league's ranks from the
    // box scores (3+ games): rank_scoring, rank_scoring_def, rank_rush, rank_rush_def, rank_pass, rank_pass_def,
    // rank_sacks, rank_takeaways (1 the best), team_count, with ppg, papg, rush_pg, rush_def_pg, pass_pg, pass_def_pg,
    // sacks, takeaways and tokens <stat>_words ("about a hundred and forty yards a game") and <rank>_nth ("third");
    // power_rank / power_prev (the media's power rankings, token power_nth); the head coach (token coach, coach_last;
    // facts coach_new (in his first full season), coach_side (1 offence, 2 defence)); off_bye (no game last week);
    // the race (regular season): div_clinched, berth_clinched, div_out (can't win the division), clinch_div_if_win,
    // clinch_berth_if_win, elim_div_if_loss (each certain whatever else happens; ties left out).
    // The place (#110 group 5): facts roof (1 open, 2 dome, 3 retractable, 4 canopy), surface (1 grass, 2 turf, 3
    // hybrid), capacity, sellout (the home games so far were full), altitude (m), high_altitude, neutral, travel_km
    // (the visitors' trip), tz_diff (time zones crossed), transatlantic; tokens stadium, surface_words.
    Story place;
    // Scores from elsewhere (#110 group 4): the day's other games that have finished, read at the quarter breaks
    // (thread-safe; empty when nothing is known). Facts: rival_side (0 the home team's division, 1 the visitors',
    // -1 neither), rival_lost (that division team lost), margin, tie, same_conf; tokens game_id, winner, loser,
    // final_score, rival_team (our team it matters to). With its points by quarter (hq1..hq5, aq1..aq5; tokens
    // home_team, away_team; rival_home / rival_away: which side is the division team) the booth tells it in progress
    // at our breaks (the day's games kick off together) and final after our game.
    std::function<std::vector<Story>()> elsewhere;
    // Tools and tests only (the fog test, fact observation): every query the booth makes - the event and its whole
    // fact bag, just before a line is chosen for it. Reads only; empty in a game.
    std::function<void(const std::string& event, const Facts& facts)> query_log;
    // Tools only (booth plan 2a, the decision log): every decision the booth makes, said or silent, right after it.
    std::function<void(const Decision&)> decision_log;
};

// One booth decision (booth plan 2a): the event raised, where, what select() saw, and the outcome - the rule said and
// its variant, or why it stayed silent (select's reason, or "angle_repeat": the pick let go by the repeat check).
struct Decision {
    const std::string* event = nullptr;
    const std::string* slot = nullptr;
    int snap = 0, quarter = 1, depth = 0;
    double clock = 0;
    const Facts* facts = nullptr;
    const SelectTrace* trace = nullptr;
    const Rule* said = nullptr;
    int variant = -1;
    std::string silent;
};

// The facts' types (fact_types.cpp, booth plan 1a): enums with their labels, bools, the ranges the README states and
// the person families' template. Booth::declare calls it.
void declare_fact_types(RuleSet& rules);

// Who said a line, as the ticker labels it ("Quinn", "Harmon", "Referee").
inline const std::string& speaker_name(const BoothInfo& info, Speaker s)
{
    static const std::string ref = "Referee";
    return s == Speaker::PlayByPlay ? info.pbp_name : s == Speaker::Analyst ? info.analyst_name : ref;
}

// Made-up names for games with no roster behind them (tuning, the 3D game before management feeds it): each
// (team, person) its own surname. Fills info.full_name / last_name.
void placeholder_names(BoothInfo& info);

// An injury in the game (#93), as the booth hears it (P21): who, when (the snap's quarter and clock), what (BodyArea,
// InjuryClass: 0 minor, 1 moderate, 2 serious, 3 concussion), contact or not, and where it stands now: 0 being looked
// at (in the tent), 1 back in (playing hurt), 2 out for the game, 3 out after aggravating it.
struct InjuryNote {
    int team = 0, person = 0, quarter = 1;
    double clock = 0;
    int area = 0, severity = 0, status = 0;
    bool contact = true;
};
// The game's injuries so far, as the booth wants them.
std::vector<InjuryNote> injuries_of(const fsim::Game& g);

// The situation after a record (from the next record, or the game's final state).
struct After {
    int quarter = 1;
    double clock = 900;
    int offense = 0, down = 1, distance = 10, yardline = 25;
    std::array<int, 2> score{};
    bool over = false;
    std::vector<InjuryNote> injuries; // the game's injuries as they stand now (optional: none, no injury talk)
    // #90 momentum after the play (-5 away rolling .. +5 home rolling; the next record's level, or the game's). Without
    // it the booth reads each record's level before its snap (a play later).
    int momentum = 0;
    bool has_momentum = false;
};

// What only a live snap has: its report, its events and its call's name.
struct SnapDetail {
    const fsim::PassReport* report = nullptr;
    const std::vector<fsim::PlayEvent>* events = nullptr;
    std::string play_name;
};

// What the defense shows before the snap, for the analyst's read in a live game (the 3D game knows it once the
// formation is on the field): defenders in the box, the offense's personnel (10, 11, 12 ...), the shell shown (0 nobody
// deep, 1 single-high, 2 two-high, -1 disguised or unknown), a mug look (1 single, 2 double). -1: not known.
struct PreSnapLook {
    int box = -1, personnel = -1, shell = -1, mugged = 0;
};

// The look of a play just set up (its formation on the field, before the snap).
PreSnapLook look_of(const fsim::PassSetup& setup, const fsim::PassReport& at_setup);

struct Line {
    int snap = 0;                // the record's index
    int quarter = 1;
    double clock = 0;            // the game clock at the snap (s left in the quarter)
    Speaker speaker = Speaker::PlayByPlay;
    std::string slot;            // set-up, live, result, analyst, angle, kick, flag, segment
    std::string text;
    double at = 0;               // s from the snap (negative: before it)
    double seconds = 0;          // how long it takes to say (words / 2.7)
    std::string rule;            // the winning rule
    std::string event;           // its event (tools: the golden set)
    int variant = -1;            // the variant dealt (tools: the golden set)
    int score = 0;               // ... its score
    std::string why;             // the facts its conditions matched (tools: --booth-why)
    std::vector<std::string> says; // the subjects it left on the table (the next line may pick one up)
    std::string link;            // the subject it picked up from the line before ("" none)
    std::string restates;        // its rule's restates tag (the next line may not restate it)
    bool optional = false;       // booth plan 7: silence would do (optional_line); the 3D ticker may drop it
    bool survives_snap = false;  // ... unless its rule says it still stands after the next snap
};

class Booth {
public:
    Booth(const RuleSet& rules, BoothInfo info);
    // The rules' events, facts and tokens (call before RuleSet::validate).
    static void declare(RuleSet& rules);

    void open();                                                        // the game's opening
    // A live game's set-up line, before the snap (the 3D game): the situation as the snap is about to happen. The
    // record() that follows for this snap then skips its own set-up. (Headless runs don't call it: record() says it.)
    void presnap(const fsim::GameState& s, const PreSnapLook* look = nullptr);
    void record(const fsim::PlayRecord& rec, const After& after, const SnapDetail* detail = nullptr);
    void close(const After& final_state);                               // the final whistle

    const std::vector<Line>& lines() const { return lines_; }
    // Team names (review 2026-12-08, 4a): each use of a game team's name through a form token, the line it went to
    // (lines() index), its place (form: s v o t a p d) and what was said (kind: 'n' nickname, 'c' city, 'p' they /
    // them / their, 'd' left out). set_team_rotation(false): always the nickname.
    struct TeamName {
        std::size_t line;
        int team;
        char form, kind;
    };
    const std::vector<TeamName>& team_names() const { return team_names_; }
    void set_team_rotation(bool on) { team_rotation_ = on; }
    int snaps() const { return snaps_; }
    // Truth checks (tests): every spotted number the booth said, against the truth.
    struct Said {
        double truth = 0;
        Spotted spoken;
    };
    const std::vector<Said>& spotted() const { return spotted_; }
    // The win probability before each scrimmage snap (offense), and who won: calibration (tools).
    struct WpSample {
        double wp = 0;
        int team = 0;
    };
    const std::vector<WpSample>& wp_samples() const { return wp_samples_; }
    // The last scrimmage result's facts and tokens (tests: the numbers a line would say, whether or not one did).
    const Facts& result_facts() const { return result_facts_; }
    std::string result_token(const std::string& key) const
    {
        const auto it = result_tok_.find(key);
        return it == result_tok_.end() ? std::string() : it->second;
    }

private:
    struct Tally {
        int comp = 0, att = 0, pass_yds = 0, pass_td = 0, ints = 0;
        int rush = 0, rush_yds = 0, rush_td = 0, catches = 0, rec_yds = 0, rec_td = 0, sacks = 0, picks = 0, drops = 0, stuffed = 0;
        int tackles = 0;       // a tackle or an assist
        int other_plays = 0;   // in on a play the tallies above miss: a pass broken up, the man in coverage, a throw his way that fell incomplete
        int said_rush_yds = -1000, said_rec_yds = -1000; // his yards when a line last gave them (review 2026-12-08, 4c)
        std::uint64_t hit = 0; // a quarterback's: the receivers (bit = Person) he has completed a pass to today
    };
    struct Drive {
        int team = -1, plays = 0, start_yl = 0, start_q = 1;
        double start_clock = 0;
        bool after_turnover = false;
        bool red = false; // it has reached the red zone (the 20)
        int snaps = 0; // the counted snaps (plays: every record, a flag before the snap too)
        int counted_at = -1; // the snap index last counted in snaps (drive_facts may come before or after)
        bool punted = false; // it ended in a punt (the three-and-out count is kept by the punt itself)
        bool td = false;     // it scored a touchdown (the red-zone trip's result, booth plan 5)
    };
    // A team's game in numbers (#110 group 1, the broadcast's graphics): third downs, red-zone trips, giveaways and
    // the points scored off the other side's, accepted flags against it, yards, time of possession, field goals.
    struct TeamGame {
        int third_att = 0, third_conv = 0, red_trips = 0, red_td = 0, red_fg = 0, giveaways = 0, pts_off_to = 0, flags = 0;
        int rush_yds = 0, pass_yds = 0, fg_att = 0, fg_made = 0, sacks = 0; // sacks: made by its defence
        int blitzes = 0;                                                    // its defence's: five or more sent
        int fg50_att = 0, fg50_made = 0, fg_long = 0;                         // today's kicks, added to his season
        std::array<int, 8> fouls{}; // flags thrown on it today by foul (fsim::Foul), accepted or declined
        double top = 0; // seconds
    };
    struct Angle {
        std::string name;
        int priority = 0;
        int team = 0, person = -1;
        Tokens tokens;
        Facts facts;
    };

    void scrimmage(const fsim::PlayRecord& rec, const After& after, const SnapDetail* d);
    void kick_play(const fsim::PlayRecord& rec, const After& after);
    void segments_before(const fsim::PlayRecord& rec);
    void update_angles(const fsim::PlayRecord& rec, const After& after, const Facts& f);
    // A drive is over (the offense changes or a kickoff comes): one that didn't end in a punt (a score, a turnover,
    // downs, the half) resets its team's three-and-out count (review 2026-12-09, A2).
    void end_drive();
    // Stories (#110 C3 stories): the matchup before kickoff, a quarterback's season before his first snap, a team's season,
    // its last game and the last meeting at quiet drive starts, what's at stake late.
    enum StoryKind { kSeason = 1, kMatchup = 2, kQbIntro = 3, kStakes = 4, kLastWeek = 5, kMeeting = 6, kPreview = 7, kMissing = 8,
                     kRanks = 9, kFinal = 10, kCoach = 11, kPlace = 12, kTravel = 13, kKey = 14 };
    // #110 groups 3-5: the league's ranks and the coach at drive starts, the place and the trip before kickoff, the
    // analyst's key to the game (told before kickoff, checked at the half and after the third), the final word on the
    // standings, the day's other scores at the breaks, milestones and ties to the other side.
    std::array<bool, 2> ranks_told_{}, coach_told_{};
    int key_kind_ = 0, key_team_ = -1; // the key: 1 run the ball, 2 stop the run, 3 get after the quarterback, 4 take it away
    std::map<std::string, int> elsewhere_told_; // a game from elsewhere: 1 told in progress, 2 told final
    std::map<std::tuple<int, int, int>, int> ms_prev_; // (team, person, milestone stat) -> the total last seen
    std::set<std::tuple<int, int, int>> season_high_; // (team, person, kind) season highs told
    std::set<std::pair<int, int>> ties_said_;
    std::set<std::string> ties_names_; // the players a tie has been told about (one story per pair)
    struct Milestone {
        int team, person, kind;
        std::string words;
    };
    std::vector<Milestone> milestones_; // reached on a play, told before the next snap
    void choose_key();
    void key_check(int quarter);
    void elsewhere(int quarter);
    void final_stories(int quarter);
    std::array<int, 2> missing_told_{}; // how many of each team's missing players the booth has told
    int missing_pick_ = 0;              // the one story(kMissing) tells
    void before_snap(const fsim::PlayRecord& rec);
    bool drive_story(const fsim::PlayRecord& rec, double at);
    bool story(int kind, int team, const fsim::PlayRecord* rec, double at, int quarter, double clock);
    bool has_season(int team) const { return !info_.season[std::size_t(team)].facts.empty(); }
    // The game's numbers at a quiet drive start (a note: third downs, the red zone, turnovers, a scoring run ...).
    enum NoteKind { kThird = 1, kRedZone = 2, kTurnovers = 3, kFlags = 4, kPossession = 5, kRun = 6, kRushing = 7 };
    bool note(const fsim::PlayRecord& rec, double at);
    void game_stats(Facts& f, const char* prefix, int team);
    std::array<TeamGame, 2> game_{};
    int run_team_ = -1, run_pts_ = 0, run_id_ = 0; // the current scoring run: who, how many unanswered points
    std::set<std::string> notes_said_;
    std::array<int, 2> drives_{};
    std::array<bool, 2> qb_intro_{}, season_told_{}, last_week_told_{};
    bool meeting_told_ = false, stakes_told_ = false;
    int story_drive_team_ = -1; // the offense whose drive start the stories last looked at
    std::set<std::pair<int, int>> form_said_; // players whose season form the booth has told this game
    std::set<std::pair<int, int>> roster_said_; // players whose roster first (debut, new team, playing hurt ...) was looked at
    void say(const std::string& event, const std::string& slot, Facts facts, double at, int quarter, double clock, bool follow = true);
    void dd_check(const std::string& text); // a line said the next down and distance: the set-up needn't
    std::string token(const std::string& name);
    // A team name by its place in the sentence (review 2026-12-08, 4a): {off.s} a subject whose verb agrees with a
    // plural, .v a subject whose verb is the same either way, .o an object, .t a tag, .a attributive ("the Forge
    // quarterback"), .p possessive; a capital base ({Off.s}) starts the sentence. Says "the " + the nickname.
    std::string team_form(std::string base, char form);
    std::string person(int team, int p, bool full);
    bool coin(int who);
    struct Background {
        Facts facts;
        Tokens tokens;
    };
    const Background& background(int team, int p);
    void role_background(Facts& f, const char* role, int team, int p);
    std::map<std::pair<int, int>, Background> backgrounds_;
    std::set<std::pair<int, int>> introduced_; // players the background angle has introduced this game
    std::set<std::pair<int, int>> revenge_said_, rep_said_;
    std::map<std::pair<int, int>, int> game_td_; // touchdowns this game, by (team, person)
    std::string position_name(int p) const;
    void base_situation(Facts& f, const fsim::PlayRecord& rec) const;
    // The line writer's facts (#110): the score before the snap (tied_before; tokens margin_words from the offense's
    // side, score_before, leader_before, trailer_before) and an accepted flag's yards (foul_yards, foul_first_down)
    // when after is given; drive_facts: the drive before this snap (drive_count plays, drive_gained yards, drive_secs;
    // tokens drive_count, drive_gained, drive_clock), all 0 on its first snap.
    void before_facts(Facts& f, const fsim::PlayRecord& rec, const After* after);
    void drive_facts(Facts& f, const fsim::PlayRecord& rec, const After* after = nullptr);
    void today_facts(Facts& f, const fsim::PlayRecord& rec);
    void add_angles(Facts& f) const;
    Tally& tally(int team, int p) { return tally_[std::size_t(team)][p]; }

    const RuleSet& rules_;
    BoothInfo info_;
    Memory mem_;
    std::string draw_event_;    // the event being said (a draw key)
    int team_names_in_line_ = 0; // fresh team mentions drawn for on this line (a draw key)
    int person_names_in_line_ = 0;
    std::map<std::string, double> heard_ago_; // booth plan 4b: weeks since each self-referencing key aired // full-name coins drawn on this line (a draw key)
    static constexpr int kCityShare = 24; // percent of fresh mentions that take the city
    bool city_turn(int team);
    std::set<std::pair<int, int>> men_in(const std::string& raw) const;
    int depth_ = 0; // how deep in follow-ups ("then") the current choice is: part of its draw key (booth plan 1d)
    std::vector<Line> lines_;
    int snaps_ = 0;          // records seen
    int index_ = 0;          // the current record's index
    // The current query's tokens: words, or a person (team, Person) named on first mention in full.
    Tokens tok_;
    std::map<std::string, std::pair<int, int>> tok_person_;
    std::set<std::pair<int, int>> mentioned_;
    // Setups said and watched for their payoff (voice bible: pay off what was set up).
    struct Setup {
        std::string kind, name; // name: the man's full name, or the team's name
        int plays = 0;          // the times it came true (a tested man's plays)
        int paid = 0;           // payoff lines said
        int snap = 0;           // the snap it was said on
        int runs = 0, passes = 0; // a coach's plan: his team's first snaps
        bool done = false;      // checked once and closed (a prediction, a quiet thread)
    };
    std::vector<Setup> setups_;
    int hedges_ = 0;                  // Harmon's "I think" / "I'd expect" so far
    static constexpr int kHedges = 3; // ... said as is; after that, straight
    void payoffs(Facts& f, const fsim::PlayRecord& rec, int o, int df);
    std::set<std::string> named_full_;  // coaches and missing men already named in full (the first mention is full)
    std::set<std::pair<int, int>> line_named_; // the men already named in the line being filled
    std::set<std::pair<int, int>> angle_named_; // the men the last angle line was about, and its snap (review 2026-12-08:
    int angle_snap_ = -100;                      // two angles in a row on one man)
    void open_context(Facts& f);
    // Tier 3 (reviews 2026-12-01): the referee and the verdict on a flag; timeouts called on air; the analyst on the
    // big decisions (fourth down, a punt or a kick in going-for-it country) and before the snap on what the defense
    // shows; callbacks to the pre-game threads (the analyst's first word, the key to the game, a note on giveaways).
    void flag_facts(Facts& f, const fsim::PlayRecord& rec, const After& after);
    void timeouts_before(const fsim::PlayRecord& rec);
    void before_the_snap();
    // In-game injuries (P21): the man down on the play, then before a later snap whether he's back or out and what it
    // means (the backup quarterback, the next man up).
    void injury_on_play(const fsim::PlayRecord& rec, double at);
    void injury_updates(const fsim::PlayRecord& rec, double at);
    void injury_facts(Facts& f, const InjuryNote& n, const fsim::PlayRecord& rec);
    std::vector<InjuryNote> injuries_;
    std::vector<int> injury_told_; // per injury: -1 not yet, else the status last told
    // The week's interviews (P20): what a player told the crew this week, said on his first touch (from what
    // management knows of him: back from an injury, new here, his old team, a contract year, a first start, a star);
    // the head coach's plan at his team's first drive (from the public ranks). Each man once a season.
    void interview(int team, int person, const fsim::PlayRecord& rec, double at);
    void coach_interview(int team, const fsim::PlayRecord& rec, double at);
    std::set<std::pair<int, int>> touched_;
    std::map<std::pair<int, int>, int> fouls_by_; // flags on each man today (team, person)
    int interviews_ = 0;
    std::array<bool, 2> coach_told_iv_{};
    std::array<int, 2> to_seen_{-1, -1}, to_used_{};
    int to_half_ = -1;
    // Timeouts left unused (review 2026-12-02: "the timeouts Freedom never used"): who had the ball in a half's last two
    // minutes and the score when they began; said at the half and at the end.
    void timeouts_left(bool game_end);
    bool late_seen_ = false;
    std::array<bool, 2> late_ball_{};
    std::array<int, 2> late_score_{};
    int late_last_ = -1;       // the offense on the last snap of that stretch
    int late_yl_ = 0;          // where that last snap left the ball (own yardline)
    std::string open_take_;                       // the analyst's first word: qbs, streaks, gap, shootout, defences ...
    int careless_team_ = -1, dog_team_ = -1, cold_team_ = -1;
    std::array<bool, 2> giveaway_told_{};          // a note told this team's giveaways
    int last_kind_ = -1;                           // the last record's PlayKind
    std::pair<int, int> last_down_{-1, -1};        // the last record's (offense, down)
    int mom_rolling_ = -1;                         // #90: the team the booth said has the momentum (-1 none)
    int mom_ended_ = -1, mom_ended_at_ = 0;         // the team whose run last ended, and the record it ended on
    static constexpr int kSwingSnaps = 15;         // a run that ended this many records ago or fewer still swings
    // A5: what moved the meter each side's way since the last momentum note (mom_cause): 1 a score, 2 a takeaway, 3 a
    // stop (a punt, downs or a missed field goal forced), 4 a big play (20+ yards); the latest (on one play, the
    // strongest in that order); mom_cause_ago: records since it
    std::array<int, 2> mom_cause_{}, mom_cause_at_{}; // the latest cause each side's way, and the record it came on
    void momentum_cause(const fsim::PlayRecord& rec, const After& after);
    std::array<int, 2> visible_run_{};             // good snaps in a row the viewer saw (first downs, big plays, takeaways, sacks, stops)
    void momentum_note(int level, const fsim::PlayRecord& rec, const std::array<int, 2>& score, bool now);
    void momentum_flush(const fsim::PlayRecord& rec); // the note held from the last play, before this snap
    bool mom_pending_ = false;
    Facts mom_facts_;
    Facts result_facts_;
    std::map<std::string, std::string> result_tok_;
    Tokens mom_tokens_;
    int kick_set_half_ = 0;                        // the last half whose first kickoff was set up (KickoffSet)
    // Team names by their place in the sentence (team_form): what each team was last called and on which line, the
    // last team named and the last one named as a subject (a pronoun needs both to be this team, on this line or the
    // one before).
    struct TeamVoice {
        std::size_t line = std::size_t(-1);
        char kind = 0;
        char last_tag = 0; // what the last droppable tag said ('d' left out)
    };
    bool team_rotation_ = true;
    std::array<TeamVoice, 2> voice_{};
    int last_team_ = -1, subject_team_ = -1;
    std::size_t subject_line_ = std::size_t(-1);
    bool omitted_ = false; // a team name was left out of the line being filled (tidy the space before the stop)
    std::vector<TeamName> team_names_;
    void team_named(int team, char kind); // any token that said a game team's nickname or city
    // Everything a said line records (booth plan 1e), kept so a line that is said and then taken back (the open's
    // hand-off when nobody answers) leaves no trace.
    struct Committed {
        Memory mem;
        std::array<TeamVoice, 2> voice{};
        int last_team = -1, subject_team = -1;
        std::size_t subject_line = 0, team_names = 0, spotted = 0;
        std::set<std::pair<int, int>> mentioned, angle_named;
        std::set<std::string> named_full;
        std::vector<Setup> setups;
        int hedges = 0, angle_snap = 0;
        std::array<int, 3> dd_said{};
        std::size_t dd_said_at = 0;
        std::vector<Angle> angles;
        std::array<std::map<int, Tally>, 2> tally;
    };
    Committed committed() const;
    void restore(const Committed& c);
    bool full_names_ = false; // the line being chosen may introduce a man by his full name (stories, segments)
    std::pair<int, int> spot_said_{-1, -1}; // (offense, yard line) the last result line gave
    std::array<int, 3> dd_said_{-1, -1, -1};
    std::size_t dd_said_at_ = 0; // lines_.size() just after the line that said it (a set-up leans on it only right after)
    // the next down and distance (lowercase words) and its (offense, down, distance), from the result until the next
    // set-up: any line that says it (the result, or Harmon's "Third and seven is the down they wanted") sets dd_said_
    bool quarter_open_ = false; // the quarter break was just said; this record is the new quarter's first play
    std::string dd_next_text_;
    std::array<int, 3> dd_next_{-1, -1, -1};
    std::pair<int, int> last_presnap_flag_{-1, -2}; // (team, record) of the last flag before the snap // (offense, down, distance) the last result line said out loud
    std::vector<Said> spotted_;
    std::vector<WpSample> wp_samples_;
    // The game so far.
    std::array<std::map<int, Tally>, 2> tally_;
    std::array<int, 2> score_{};
    int last_quarter_ = 1;
    double last_clock_ = 900;
    bool warned_[2] = {false, false};
    std::array<int, 2> sacks_allowed_{};
    // Story sifting (booth plan 5): the chronicle's matches. A pattern handed to the booth's code (hand_off "angle":
    // the QB streaks, three-and-outs) comes back from chron(); the rest raise Sifted with facts story.<id> (two
    // records), brewing.<id> (while it brews) and called_wrong.<id> (the rest of the game).
    Sifter sifter_;
    struct SiftNote {
        std::string fact;
        int until = 0; // the last record index it holds on
    };
    std::vector<SiftNote> sift_notes_;
    std::vector<SiftResult> sifted_; // completions waiting for this record's Sifted event
    int drive_no_ = 0;
    std::vector<SiftResult> chron(const std::string& type, const Facts& at);
    std::string cut_line_;  // booth plan 7c: a story the ticker dropped, and the snap it lapses at
    int cut_until_ = -1;
    bool cut_pbp_ = false;
public:
    const Sifter& sifter() const { return sifter_; } // tools (--booth-sift)
    // Booth plan 7c: the 3D ticker dropped line `index` (lines()) unsaid when the next snap started. A story remembers
    // it: at the next set-up with time to talk (event Resume, token cut_line) the analyst can come back to it, or it
    // lapses after kResumeSnaps snaps.
    void cut(std::size_t index);
    static constexpr int kResumeSnaps = 6;
private:
    void raise_sifted(const fsim::PlayRecord& rec, double clock);
    std::array<double, 2> min_wp_{1, 1};
    Drive drive_;
    double last_wp_ = 0.5;
    bool turnover_pending_ = false;  // the next drive starts from a turnover
    int gave_away_ = -1;             // the team whose possession just ended in a giveaway (until the next drive starts)
    std::array<bool, 2> comeback_{}; // a comeback angle already raised for this team
    std::vector<Angle> angles_;
    std::vector<std::pair<double, std::string>> swings_; // (|swing|, a short description) for the close
    // Timing within the current snap.
    double cursor_ = 0, gap_ = 38;
    bool presnap_said_ = false; // presnap() spoke for the snap whose record is next
    // The offense's personnel before the snap (review 2026-12-02): its words, and whether it changed from the team's
    // last snap (personnel_new); the call is said only for a change.
    void personnel_facts(Facts& f, int team, int personnel);
    std::array<int, 2> last_personnel_{-1, -1};
};

} // namespace fcall
