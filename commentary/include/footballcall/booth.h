#pragma once

// The booth (#110 C1-C8): a play-by-play voice and an analyst calling a game from the sim's records, as text.
// Fed one play record at a time, in order (with the snap's report and events when there are any), it keeps the
// game's memory and storylines (angles: lead changes, a big day, a hot or cold quarterback, a long drive ...) and
// lays each snap out the way a broadcast does: the set-up, the live call, the result, then maybe the analyst, then
// room for the crowd. It never changes the game: it only reads.

#include <array>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "footballcall/rules.h"
#include "footballsim/events.h"
#include "footballsim/game.h"

namespace fcall {

struct BoothInfo {
    std::array<std::string, 2> team;   // nicknames as said: "Freedom", "Founders" (0 home, 1 away)
    std::array<std::string, 2> city;   // "Boston", "Philadelphia"
    std::string pbp_name = "Quinn", analyst_name = "Harmon";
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
};

// Made-up names for games with no roster behind them (tuning, the 3D game before management feeds it): each
// (team, person) its own surname. Fills info.full_name / last_name.
void placeholder_names(BoothInfo& info);

// The situation after a record (from the next record, or the game's final state).
struct After {
    int quarter = 1;
    double clock = 900;
    int offense = 0, down = 1, distance = 10, yardline = 25;
    std::array<int, 2> score{};
    bool over = false;
};

// What only a live snap has: its report, its events and its call's name.
struct SnapDetail {
    const fsim::PassReport* report = nullptr;
    const std::vector<fsim::PlayEvent>* events = nullptr;
    std::string play_name;
};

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
    int score = 0;               // ... its score
    std::string why;             // the facts its conditions matched (tools: --booth-why)
};

class Booth {
public:
    Booth(const RuleSet& rules, BoothInfo info);
    // The rules' events, facts and tokens (call before RuleSet::validate).
    static void declare(RuleSet& rules);

    void open();                                                        // the game's opening
    // A live game's set-up line, before the snap (the 3D game): the situation as the snap is about to happen. The
    // record() that follows for this snap then skips its own set-up. (Headless runs don't call it: record() says it.)
    void presnap(const fsim::GameState& s);
    void record(const fsim::PlayRecord& rec, const After& after, const SnapDetail* detail = nullptr);
    void close(const After& final_state);                               // the final whistle

    const std::vector<Line>& lines() const { return lines_; }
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

private:
    struct Tally {
        int comp = 0, att = 0, pass_yds = 0, pass_td = 0, ints = 0;
        int rush = 0, rush_yds = 0, rush_td = 0, catches = 0, rec_yds = 0, rec_td = 0, sacks = 0, picks = 0, drops = 0, stuffed = 0;
    };
    struct Drive {
        int team = -1, plays = 0, start_yl = 0, start_q = 1;
        double start_clock = 0;
        bool after_turnover = false;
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
    void say(const std::string& event, const std::string& slot, Facts facts, double at, int quarter, double clock, bool follow = true);
    std::string token(const std::string& name);
    std::string person(int team, int p, bool full);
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
    void add_angles(Facts& f) const;
    Tally& tally(int team, int p) { return tally_[std::size_t(team)][p]; }

    const RuleSet& rules_;
    BoothInfo info_;
    Memory mem_;
    fsim::Pcg32 rng_;
    std::vector<Line> lines_;
    int snaps_ = 0;          // records seen
    int index_ = 0;          // the current record's index
    // The current query's tokens: words, or a person (team, Person) named on first mention in full.
    Tokens tok_;
    std::map<std::string, std::pair<int, int>> tok_person_;
    std::set<std::pair<int, int>> mentioned_;
    std::vector<Said> spotted_;
    std::vector<WpSample> wp_samples_;
    // The game so far.
    std::array<std::map<int, Tally>, 2> tally_;
    std::array<int, 2> score_{};
    int last_quarter_ = 1;
    double last_clock_ = 900;
    bool warned_[2] = {false, false};
    int qb_streak_ = 0, qb_cold_ = 0, qb_team_ = -1;
    std::array<int, 2> sacks_allowed_{}, three_outs_{};
    std::array<double, 2> min_wp_{1, 1};
    Drive drive_;
    double last_wp_ = 0.5;
    bool turnover_pending_ = false;  // the next drive starts from a turnover
    std::array<bool, 2> comeback_{}; // a comeback angle already raised for this team
    std::vector<Angle> angles_;
    std::vector<std::pair<double, std::string>> swings_; // (|swing|, a short description) for the close
    // Timing within the current snap.
    double cursor_ = 0, gap_ = 38;
    bool presnap_said_ = false; // presnap() spoke for the snap whose record is next
};

} // namespace fcall
