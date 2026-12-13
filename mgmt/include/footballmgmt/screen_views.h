#pragma once

// Screen views (docs/design/unreal-ui-plan.md, step 2): what each management screen shows, worked out once here and
// drawn by any UI (the ImGui prototype, Unreal's Common UI screens). A view is plain data: names, numbers, short
// texts already worded, and a Tone for each (what it means, never a colour). Nothing here draws or decides; a view is
// a read of the session as it stands. docs/design/ui-spec.md describes each screen.
//
// Content marked `sample` is the prototype's stand-in where management has no system behind the panel yet; a UI
// shows it as it is and the flag says it's placeholder.

#include <string>
#include <vector>

namespace fmgmt {

class GameSession;
class World;
struct Player;

namespace ui {

// What a value means; each UI maps it to its own colours (ui-spec.md, the look).
enum class Tone { Plain, Muted, Good, Warn, Bad, Accent };

// A player as a line in a panel: rating pill, name (opens his page), position, and text on the right.
struct PlayerLine {
    std::string id, name, last, group, position;
    int overall = 0, potential = 0, age = 0;
    std::string right; // the note on the right ("out", "age 31", "$11.58M · age 30")
    Tone tone = Tone::Muted;
};
// M1: overall and potential as the user's club reads them (knowledge.h shown_overall)
PlayerLine player_line(const World& w, const Player& p, std::string right = "", Tone tone = Tone::Muted);

struct Kpi {
    std::string label, value, note;
    Tone tone = Tone::Plain;
};

struct Todo {
    std::string text;
    bool decision = false; // a decision waits for you (else FYI)
    bool sample = false;
};

// A row that opens a screen: a section and a screen name as the prototype names them ("Team", "Depth chart").
struct Link {
    std::string section, screen; // empty screen: not built yet
};

// The top of each section overview: its line, five numbers, its own to-dos.
struct SectionTop {
    std::string section, blurb;
    std::vector<Kpi> kpis;
    std::vector<Todo> todos;
};

// The open to-dos that belong to a section (the session's, plus the prototype's samples).
std::vector<Todo> section_todos(const GameSession& s, const std::string& section);

// ---- The shell: the top bar on every screen (ui-spec.md section 2)

struct Shell {
    std::string teamId, teamName, primary; // the badge: "CLE", "Cleveland Iron", "#A23B2C"
    std::string logo;                      // M7: the badge's logo (logo.h's key)
    std::string standing;                  // "4-4  ·  1st in the Capital"
    std::string dateLine;                  // "Mon Nov 1 2027  ·  Regular"
    std::string nextLine;                  // "Sun Nov 7: game day vs Chicago Blizzard · 6 days"
    bool nextHard = false;                 // the next stop is a major event (warn)
    std::vector<std::string> nextDetail;   // what Continue will sim on the way
    int daysToNext = 0;                    // days from today to the next stop (Continue's pace: about 4 s in all)
    int openTodos = 0, openDecisions = 0;  // the bell
    std::string stopKind;                  // where you are: "Game day", "Trade deadline", ... ("None" between stops)
    Link stopScreen;                       // where that stop opens: Home's This week for the weekly ones, else its screen
};
Shell shell(const GameSession& s);

// ---- Home: This week

struct MatchSide {
    std::string id, name, record, divPlace; // "CLE", "Cleveland Iron", "4-4", "1st"
    std::string primary;                    // the team's colour, "#A23B2C"
    std::string logo;                       // M7: its logo (logo.h's key)
};
struct Matchup {
    bool hasGame = false;
    int week = 0, day = 0, daysToGo = 0;
    bool home = false, gameDay = false;
    std::string heading;  // "WEEK 9 · Sun Nov 7 · HOME"
    std::string lastWeek; // "last week: L 7-28 at BOS" (empty before the first game)
    MatchSide us, them;
};
struct CheckRow {
    std::string item, state;
    bool ok = false;
    bool sample = false;
    Link link;
};
struct NeedsRow {
    std::string section;
    int decisions = 0, items = 0;
    std::string chip; // "1 DECISION", "2 FYI", "CLEAR"
    Tone tone = Tone::Muted;
};
struct PracticeDay {
    int day = 0, dayOfMonth = 0;
    std::string weekday; // "today" for today, else "Tue"
    bool today = false, game = false, tradeDeadline = false;
    std::string kind;    // "Full pads", "Walk-through", "Off", "Recovery"; for the game "vs CHI" / "@ CHI"
    std::string focus;   // sample: "third down, red zone"
};
struct Starter {
    std::string group;     // the player's group ("" when the spot is open)
    std::string package;   // the chart package the spot is read from (the side's base, or special)
    std::string slot;      // the chart spot: QB, LT, WR1, DE1, MIKE, K
    std::string side;      // offence | defence | special
    PlayerLine plays;      // who starts Sunday: the first healthy player in the spot's chart order
    std::string forHurt;   // the hurt starter's last name when a backup starts for him
    bool open = false;     // nobody in the spot's order can play: the head coach picks on game day
};
struct LinkRow {
    std::string icon;      // "trades", "free_agents", "waivers", "hiring", "draft"
    std::string label, state;
    bool sample = false;
    Link link;
};
struct HomeWeek {
    Matchup game;
    std::vector<CheckRow> checklist;
    std::vector<NeedsRow> needs;
    std::vector<PracticeDay> practice; // seven days from today
    std::vector<Starter> starters;
    std::vector<PlayerLine> injuries;
    std::vector<LinkRow> add;
};
HomeWeek home_week(const GameSession& s);

// ---- Team

struct GroupRow {
    std::string group;
    int average = 0, count = 0;
};
struct SchemeLine {
    std::string side, scheme;
    int fit = 0;
};
struct TeamOverview {
    SectionTop top;
    std::vector<PlayerLine> starters;     // the best at each group (group set)
    std::vector<GroupRow> groups;
    std::vector<PlayerLine> injuries;     // "knee · 1-5 wks" / "playing through it"
    int happy = 0, settled = 0, unsettled = 0;
    std::vector<PlayerLine> mostUnsettled;
    std::vector<PlayerLine> development;  // young players with the most room (potential, age set)
    std::vector<SchemeLine> scheme;       // sample
    std::string selfScout;                // sample
};
TeamOverview team_overview(const GameSession& s);

// ---- Staff

struct StaffLine {
    std::string id, name, role;
    int fit = 0; // fit for the job, out of 99
};
struct DutyLine {
    std::string duty, holders; // holders "you" when nobody has it
    bool you = false;
};
struct DatedLine {
    std::string date, text;
};
struct StaffOverview {
    SectionTop top;
    std::vector<StaffLine> keyPeople;
    std::vector<DutyLine> duties;
    std::vector<std::string> hiring; // sample
    std::vector<DatedLine> log;      // newest first
};
StaffOverview staff_overview(const GameSession& s);

// ---- Scouting

struct PickLine {
    std::string round, pick, note; // "Round 1", "pick 12" / "order not set", "from BOS" / "compensatory"
    bool fromTrade = false;
};
struct ShareRow {
    std::string label, value;
    double share = 0;
    Tone tone = Tone::Plain;
};
struct ScoutingOverview {
    SectionTop top;
    std::vector<PlayerLine> board;      // right = college, potential set
    std::vector<PickLine> picks;
    std::vector<ShareRow> assignments;  // sample
    std::vector<PlayerLine> upcomingFreeAgents; // around the league, best first
};
ScoutingOverview scouting_overview(const GameSession& s);

// ---- Transactions

struct OfferLine {
    std::string team, text; // "Boston", "2 for 1 · answer by Nov 3"
};
struct CapStrip {
    double used = 0;   // 0..1
    std::string usedText, room, ending, nextRoom;
    Tone endingTone = Tone::Muted, barTone = Tone::Accent;
};
struct TransactionsOverview {
    SectionTop top;
    std::vector<OfferLine> offers;
    std::vector<PlayerLine> block;       // your costliest players 30 or older
    std::vector<PlayerLine> ideas;       // the finder's: a second good player where you have depth
    std::vector<PlayerLine> weakSpots;   // the best free agent at your three weakest spots
    std::vector<PlayerLine> bestUnsigned;
    CapStrip cap;
};
TransactionsOverview transactions_overview(const GameSession& s);

// ---- League

struct TeamRow {
    std::string id, name, record, note; // note: the seed ("3") or the point margin ("+41")
    int rank = 0;
    bool mine = false;
    bool inHunt = false; // below the playoff line
    std::string logo;    // M7: its logo (logo.h's key)
};
struct BarRow {
    std::string label, value;
    double share = 0;
    bool mine = false;
};
struct LeagueOverview {
    SectionTop top;
    std::string conference;
    std::vector<TeamRow> playoff;
    std::vector<TeamRow> power;
    std::vector<BarRow> offences; // points a game
    std::vector<DatedLine> news;
    std::vector<DatedLine> rumours; // date = the word ("rumour", "sources say")
};
LeagueOverview league_overview(const GameSession& s);

// ---- Business (sample throughout until management's business screens are wired)

struct GoalLine {
    std::string goal, state;
    double progress = 0;
    Tone tone = Tone::Plain;
};
struct BusinessOverview {
    SectionTop top;
    bool sample = true;
    std::string ownerLine, vision;
    std::vector<GoalLine> goals;
    std::vector<ShareRow> finances;
    std::string budget;
    std::vector<std::string> sponsor;
    int fanConfidence = 0;
    std::vector<std::string> fans;
    std::string fansQuote;
    std::vector<ShareRow> facilities;
    std::string building;
};
BusinessOverview business_overview(const GameSession& s);

} // namespace ui
} // namespace fmgmt
