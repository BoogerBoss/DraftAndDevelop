#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

#include "footballmgmt/analytics_types.h"
#include "footballmgmt/contract_types.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/depth_types.h"
#include "footballmgmt/draft_types.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/development.h"
#include "footballmgmt/discipline_types.h"
#include "footballmgmt/leaguegen.h"
#include "footballmgmt/odds_types.h"
#include "footballmgmt/preseason.h"
#include "footballmgmt/season.h"
#include "footballmgmt/staff.h"
#include "footballmgmt/scheme_types.h"

namespace fmgmt {

// The franchise world (Topics 3-6): the generated league plus everything that happens to it day by day
// — roster lists, transactions, waivers, and (in later milestones) contracts, the draft, free agency,
// trades, health, the locker room and the business. One World per save; one seed -> one history.
//
// Rule of the house: AI teams act only through the same operations a user would (roster.h, and the
// contract / draft / FA / trade modules), and every operation checks legality first.

// Reserve lists (pro rules review 04): none of them count against the 53.
enum class Reserve { None, IR, PUP, NFI, Suspended, Exempt, DidNotReport, Retired };
const char* to_string(Reserve r);

struct SeasonLine {
    int season = 0;
    std::string teamId;
    int gamesActive = 0, gamesStarted = 0, gamesOnPay = 0;
    double snaps = 0;       // sum of per-game snap shares (a full-time starter ~ games played)
    double production = 0; // placeholder performance until the 11v11 sim: snap share x quality, per game
    int proBowl = 0, allPro = 0;
};

// Franchise-side facts about a player (the model itself stays in Player).
// #22: one block of a practice day: a level and a focus ("off", "extra", "game", "post_game" and "travel" are
// fixed blocks with no focus).
struct PracticeSession {
    std::string level, focus, intensity = "normal";
};
// A day has three blocks; block 3 is extra work on practice days.
struct PracticeDay {
    std::array<PracticeSession, 3> blocks;
};
// A week of practice: 7 days, Monday to the game day (#22 section 9).
struct PracticeWeek {
    std::string preset, repPlan;
    std::vector<PracticeDay> days;
};
struct PracticeWeekLog {
    int season = 0, week = 0;
    std::string kind;               // the preset (standard | no_pads | recovery | development | bye | camp_*)
    std::string repPlan;
    std::vector<PracticeDay> days;
    double install = 0, meanFatigue = 0, meanRust = 0, meanWear = 0, meanGrade = 0;
    int injuries = 0, fullPads = 0, maxFieldMinutes = 0;
    int full = 0, limited = 0, dnp = 0, rested = 0; // participation (player-days on practice days)
    int extraDays = 0, extraStayed = 0;            // block 3: player-days with a focus, and those who stayed
};

// #28: a weekly practice note (the Friday stop) for a player who practised: what the reader reports.
struct PracticeNote {
    int season = 0, week = 0;          // week 0 = camp
    std::string playerId, readerId;    // the reader (practice-reports duty holder, or the practice runner covering)
    double shownGrade = -1;            // the grade as the reader sees it (true + reading error)
    int meter = 0;                     // 1-4 blocks: how sure the read is (#25 section 4)
    std::string participation;         // Full | Limited | DNP days, e.g. "Full" / "Limited" / "2 Full, 1 Limited"
    std::string note;                  // one line in football terms
    std::vector<std::string> news;     // anything new: a rating seen moving, a development note, effort, readiness
    bool notable = false;              // flagged at the Friday stop
};
// #28: a full evaluation (end of camp, the bye, season end, on request): the Profile tab's content.
struct PracticeEvaluation {
    int season = 0, day = 0;
    std::string kind;                  // camp | bye | season_end | request
    std::string readerId, verdict, roleFit, bestPosition, outlook, comparison;
    std::map<std::string, std::string> letters; // athleticism | technique | mental | potential -> letter grade
    std::vector<std::string> strengths, weaknesses;
};
// #127: a camp position battle (two or three players for one depth-chart spot; camp_theme.h). Open from its naming
// to the cut-down; the position coach's weekly read (fogged) names who's ahead; the cut-down names the winner.
struct PositionBattle {
    std::string package, slot, role;
    std::vector<std::string> players;
    int season = 0, namedDay = 0;
    std::string by = "you";            // you | staff
    bool open = true;
    std::string leader, read;          // the latest weekly read: who's ahead and the word (too close to call | slightly ahead | clearly ahead)
    int reads = 0;
    std::string winner;                // at the cut-down ("" while open)
};
// #19: a joint-practice booking (camp only).
struct JointBooking {
    std::string partner;
    bool host = false;                 // this team hosts (each team hosts at most one a camp)
    std::vector<int> days;             // camp day indexes (0 = camp opening) with a joint session
    int scuffles = 0, brawls = 0, injuries = 0;
    int scouted = 0;                   // partner players this team scouted better
    std::vector<int> brawlDays;        // days a brawl ended the session early
};

// MoodReason (MG27): person.h, shared with staff morale (#13).
// #6: a cause players rally behind (Pay him, Keep him, Keep the coach, Treat us right).
struct CauseState {
    std::string kind, subject, answer;
    int started = 0, lastSeen = 0, fyiDay = -1, ultimatumDay = -1, answeredDay = -1;
    double clout = 0;
    std::vector<std::string> joiners;
};

// MG28: a team's locker room (Topic 5 B, S4, F1-F4).
// #88: a one-on-one (open: offered, not yet held) and a team meeting.
struct TalkRecord {
    int day = 0;
    std::string team, playerId, situation, approach, speaker, outcome; // outcome: land | nothing | backfire
    bool open = false;
};
struct MeetingRecord {
    int day = 0;
    std::string team, tone, why, stance;
    int well = 0, badly = 0;
};
// #87 A1: one pair's starts together (both starting in one unit), kept when players move; "a|b" with a < b.
struct PairGames {
    double starts = 0;
    int lastDay = 0;
};
struct LockerRoom {
    std::map<std::string, std::string> tier;  // player -> leader | voice | core | low (#87 C2)
    std::map<std::string, int> group;         // player -> group index (-1 = loner)
    std::vector<std::string> groupSeeds;      // group index -> its leader
    std::vector<std::string> captains;
    double buyIn = 50;                        // #87 B: 50 + the voice-weighted buy-in / 2 (0-100, the players' approval)
    std::string atmosphere = "Calm";          // #87 D: the Room (Electric, Positive, Calm, Tense, Toxic)
    std::vector<std::string> lastRoster;      // the 53 at the last turnover check
    bool bonded = false;                      // team bonding this year (extra camp time for every pair)
    std::map<std::string, int> since;         // #87 A1: player -> the day he joined (practice time together)
    std::map<std::string, std::vector<double>> groupHist; // #87 A3: each group's chemistry, the last five weeks
    std::map<std::string, double> standing;   // #87 C1: this week's standing points
    double expected = 0.5;                    // #87 B: the win share the roster projected at the season's first game
    int expectedSeason = 0;
    std::string coachId;                      // the head coach the room knows (a new one: a honeymoon)
    int extremeWeeks = 0, leaveWeeks = 0;     // #87 D: weeks past an extreme line (- toward Toxic), weeks leaving one
    std::vector<std::string> roomHist;        // the Room, the last five weeks
    std::set<std::string> lastStarters;       // #88: last week's base starters (a benching is a situation)
    std::map<std::string, std::string> mentorOf; // #8: mentee -> mentor
    std::map<std::string, int> mentorSince;      // #8: mentee -> the day it began
    std::map<std::string, int> flagWeeks;        // #8: mentee -> weeks the staff have seen a bad influence
    int lastGoodDay = -1000;                     // #6: the team's last good event (odds recover after it)
    std::map<std::string, CauseState> causes;    // #6: "kind|subject"
};

// MG31: the owner (Topic 6 A).
struct OwnerGoal {
    std::string tier, kind, label; // tier: primary | secondary | stretch | condition
    int target = 0;
    int met = -1;                  // -1 open, 0 missed, 1 met
    // a vision (owner.json `visions`): its id, how seasons count (any | count | every | average | end), the
    // threshold a season's metric must reach, seasons needed (count), the window, progress so far, and the
    // metric's value when the vision was set (growth / improvement kinds)
    std::string id, mode;
    double threshold = 0, base = 0, sum = 0;
    int need = 0, years = 0, progress = 0, startSeason = 0;
    bool below = false; // the metric must stay at or under the threshold (dead money, rank, incidents)
    // #15: the area its stakes land in (goals; a culture goal's own area), the band's top (the win goal: wins up to
    // it are "met", above it taper), the review's result word and its points
    std::string area = "goals";
    int top = 0;
    std::string result;
    double points = 0;
    bool swapped = false; // #15 Q5: it came in a swap at camp
};
// #15 section 3: the owner's yearly expectation (first read at the review, fixed at camp)
struct OwnerExpectation {
    int season = 0;
    double share = 0.5;
    int low = 0, high = 0;
    std::string headline;
    bool fixed = false;
    std::vector<std::pair<std::string, int>> why; // factor, +1 / -1
};
// #15 section 6: a meeting's (or the final warning's) condition about one area, judged after `untilGames`
struct OwnerCondition {
    std::string area, text;
    int season = -1, untilGames = -1, need = 0;
    double base = 0, base2 = 0;
    bool warning = false; // it is the pre-firing warning (overall Low or Very low)
};
struct OwnerState {
    std::map<std::string, int> scales; // patience, spending, horizon, involvement, motive (1-20)
    int seasonsKnown = 0;
    double standing = 55, standingWeekAgo = 55;
    std::vector<OwnerGoal> goals;
    OwnerGoal vision;
    int visionDeadline = 0;
    bool meetingThisSeason = false;
    int meetingUntilGames = -1, meetingWinsAtStart = 0;
    int veryLowWeeks = 0, talksThisSeason = 0;
    int gmSeasons = 0; // full seasons the current GM has had
    bool pitchAccepted = false;
    double extraBudgetM = 0; // from an accepted pitch (MG32 reads it)
    // #16 section 2: the warning rule (a warning in this spell at Low or Very low before any firing), the final
    // warning (win `finalWins` of the first `finalGames` next season), the per-club review (the season it ran)
    bool inSpell = false, spellWarned = false;
    int finalSeason = -1, finalWins = 0, finalGames = 0;
    int reviewedSeason = -1;
    std::string nextVision; // #16 section 4: your plan answer becomes the first vision (owner.json id; drawn at the league year)
    int nextVisionYears = 0;
    // the standing's Why? lines this proposal adds (Culture: interest elsewhere; a condition broken), newest last
    struct Line { int day = 0; std::string area, text; double size = 0; };
    std::vector<Line> lines;
    // #15: standing by five areas (winning, development, culture, goals, money; 0-100 each); `standing` is their
    // weighted mean (derived, kept for saves and the approval group)
    std::map<std::string, double> areas, areasWeekAgo;
    OwnerExpectation expectation;
    OwnerCondition meeting, finalCondition;
    int swapSeason = -1;      // the season the camp swap was used
    bool swapOpen = false;    // camp opening until the first game
    int reopenedSeason = -1;  // the owner eased a goal himself
    int meetingsThisSeason = 0;
    // the goals the last review judged (results kept: the review now draws next season's goals at once)
    std::vector<OwnerGoal> lastGoals;
    int lastGoalsSeason = -1;
};
// MG32 business (Topic 6): one home game's gate, a season's books, the team's business state.
struct GateRecord {
    int day = 0;
    std::string opponent;
    bool playoff = false;
    bool preseason = false; // Rob 2026-12-07: a preseason gate (its revenue counts; it isn't a regular-season crowd)
    double price = 1, attendance = 0, capacity = 0, ticketsM = 0, suitesM = 0, concessionsM = 0, atmosphere = 0;
};
struct BusinessBooks {
    int season = 0;
    double ticketsM = 0, suitesM = 0, concessionsM = 0, merchM = 0, tvM = 0, playoffsM = 0; // revenue
    double playerCashM = 0, operationsM = 0;                                                // spending
    double attendance = 0, capacity = 0;                                                     // regular-season home games
    int homeGames = 0;
    double confidence = 0, atmosphere = 0;
    std::map<std::string, double> mix;
    double revenue() const { return ticketsM + suitesM + concessionsM + merchM + tvM + playoffsM; }
    double result() const { return revenue() - playerCashM - operationsM; }
};
// #49 B7 (group 9 M3): one sponsor offer (the director's three a season) and what the club took
struct SponsorOffer {
    std::string id, name, label, kind;   // pool id (S1-S3, C1-C18), the generated firm, what it is, safe | cost
    std::map<std::string, double> upM;    // area (or "any" / "each") -> $M as offered (the director's quality in it)
    std::string word;                     // the director's risk word ("" for none); never a number
    double chance = 0, size = 0;          // the truth under the word (hidden): odds and size of the downside
    std::string fanType;                  // where a fan hit would land
};
struct SponsorState {
    int season = -1, offerDay = -1;
    std::vector<SponsorOffer> offers;
    int taken = -2;                       // -2 open, -1 turned down, else the offer's index
    bool delegated = false;               // the marketing director chooses (you: off by default)
    std::string by, area;                 // you | director | ai; the area an "any" offer paid into
    // this league year's terms
    bool lockFacilities = false, campAway = false, media = false;
    int slots = 0;
    double coachLoad = 0, discountM = 0, discountMinM = 0, atmosphereDown = 0, perWinM = 0, betWinM = 0, betLoseM = 0;
    std::map<std::string, double> streamUp, satDown;
    double nextYearM = 0;                 // next year's letter: + or - (C6, C13, C14)
    // fan revenue lost to a fan hit, coming back (each: this year's cut, then less each season)
    struct FanCut { std::string type; double cut = 0; int left = 0, of = 0; };
    std::vector<FanCut> fanCuts;
    std::vector<std::string> past;        // "2028: Summit Motors (C2), you"
};
// #105 season tickets (season_tickets.h): holders by fan type, the waiting list, the spring's renewal, prices by tier
struct SeasonTicketState {
    int season = -1;                                      // the league year of the last spring renewal (-1: not started)
    double seats = 0;                                     // seats sold as season tickets (general seats x seatShare)
    std::map<std::string, double> holders, waiting;       // fan type -> people holding / on the waiting list
    std::map<std::string, double> renewRate;              // fan type -> share renewed last spring
    double before = 0, renewed = 0, lapsed = 0, fromList = 0, newSales = 0, unsold = 0, demand = 0; // last spring
    double lastPrice = 0;                                 // the standard tier's price at the last renewal (a rise costs renewals)
    bool userPrices = false;                              // you took the prices over from the business staff
    std::map<std::string, double> tierPrice;              // standard | club | loge | luxury -> price index (1 = reference)
};
struct BusinessState {
    std::string priority = "balanced";                    // fill_seats | balanced | profit (the delegate layer)
    double ticketPrice = 1, concessionPrice = 1, merchPrice = 1, suiteShare = 0.04; // levers (ticketPrice: the last regular-season game's)
    // M8: what you set yourself (business_set_priority / business_set_lever; the new league year keeps them): the
    // priority, the concession and merchandise levers, and the single-game ticket price as a shift off the season
    // price (inside tickets.inSeasonBand)
    bool priorityByUser = false, concessionsByUser = false, merchByUser = false, gamePriceByUser = false;
    double gamePriceShift = 0;
    double seasonPrice = 1;                               // the ticket price set before the season (season tickets); games move within a band of it
    double totalBudgetM = 0, ownerShare = 0.25;
    std::map<int, double> floorPaidM;                     // #17: a missed cash floor, paid by the owner (outside the budget), by league year
    std::map<std::string, double> budget;                 // area -> $M this league year
    double fanBaseK = 0;                                  // thousands
    std::map<std::string, double> mix, sat;               // fan type -> share / satisfaction 0-100
    std::map<std::string, double> baseMix;                // the club's own mix (market, history, region): shifts drift back to it
    double confidence = 55, confidenceWeekAgo = 55, atmosphere = 60;
    BusinessBooks books;                                  // this season so far
    std::vector<BusinessBooks> history;
    std::vector<GateRecord> gates;                        // this season's home games
    // #49 (group 9 M2): the owner's letter - three areas (players, staff, facilities; `budget` holds each area's
    // money now), each with a floor and a ceiling; goodwill from his standing, last year's carry-over and what an
    // advance must repay; his running costs (out of sight); the unspent money he kept; the Off layer's scale
    std::map<std::string, double> floor, ceiling, letterSplit;
    double goodwill = 1.0, carryM = 0, paybackM = 0, nextPaybackM = 0, keptM = 0, runningM = 0, offScale = 1.0;
    double lastTotalM = 0, lastCarryM = 0, prevTotalM = 0;
    int letterSeason = -1;
    std::string letterWhy;
    // B3 asking the owner over a ceiling: the open ask (a counter waits for your answer), his last no by player, and
    // B6 his OK over his comfort line ("player|season" -> 1 yes / 0 no)
    struct Ask { int day = -1; std::string area, playerId, answer; double amountM = 0, share = 0, counterShare = -1; };
    Ask ask;
    std::map<std::string, int> lastNo;
    std::map<std::string, int> dealOk;
    SponsorState sponsor;                                 // #49 B7
    SeasonTicketState tickets;                            // #105
    double letterRevenueM = 0, prevLetterRevenueM = 0;    // #103: the revenue this letter and the last were built on
};
struct FiringRecord {
    int season = 0, day = 0;
    std::string team, role, reason;
};

// MG30: the storyteller's records (Topic 5 D-E).
struct StoryEvent {
    int day = 0;
    std::string team, kind, cause; // cause: what in the league state made it happen (traceable)
    std::vector<std::string> people;
    bool major = false;
    std::string card, choice;      // a decision card's id and the response picked
};
struct NewsItem {
    int day = 0;
    std::string team, kind, playerId, headline;
    std::string tier = "feed"; // AV8 (#10 section 4): headline | feed (log-only moves never reach the feed)
    std::string why;           // the transaction's public line
};
// AV8 (#10 section 6): a rumour from real activity, with the likelihood word (#24 ladder E).
struct Rumour {
    int day = 0;
    std::string team, otherTeam, playerId, kind, text, word;
    double chance = 0;
    std::string source;   // #42: "agent" for an agent's leak ("" = from the activity itself)
    bool accurate = true; // #42: an agent's leak may be inflated
};
// #56 / #121 / #122 the public voices (posts.h, fan_voice.h): players' posts, the fans' lines, Monday talk radio and
// community work. Each is the public face of something that already happened (its `cause`).
struct Post {
    int day = 0;
    std::string team, playerId, trigger, tone, text; // tone: positive | neutral | cryptic | negative
    std::string cause;                               // what happened (a transaction kind, a result, a break's form)
    std::string about;                               // a teammate, coach or friend the post names ("" = none)
    bool major = false;                              // a #6 break or a big-name move: it also reaches the headlines
};
struct FanLine {
    int day = 0;
    std::string team, type, cause, text; // type: a fan type (business.json); cause: what moved their mood
    double moved = 0;                    // satisfaction points since the type's last line
};
struct RadioShow {
    int day = 0;
    std::string team;
    std::vector<std::pair<std::string, std::string>> calls; // fan type, the call
};
struct CommunityEvent {
    int day = 0, season = 0;
    std::string team, playerId, kind, text; // playerId "" = the club's programme
};
struct SocialState {
    std::vector<Post> posts;
    std::vector<FanLine> fanLines;
    std::vector<RadioShow> radio;
    std::vector<CommunityEvent> community;
    std::size_t logCursor = 0;                                   // transactions already read for posts
    std::map<std::string, std::string> line;                     // team -> the social media line: open | careful | locked (absent: careful)
    std::map<std::string, std::string> programme;                // team -> the community programme: run | skip | staff (absent: staff)
    std::map<std::string, std::map<std::string, double>> fanBase; // team -> fan type -> satisfaction at its last line
    std::map<std::string, std::string> role;                     // player -> starter | benched, as last seen after a game
    std::map<std::string, int> goodwillSeason;                   // player -> the last season he did community work
    std::set<std::string> friendCalls;                           // "poster|free agent|season": one "come home" each
    std::map<std::string, double> soak;                          // running counters (franchise_soak.cpp)
};
// #72 one grader's grade of a deal at signing (staff | media | fans).
struct DealGrade {
    std::string grader, letter, reason;
    double score = 0;   // log value-to-cost ratio
    Money surplus = 0;  // staff: the surplus a season, in dollars
};
// #72 a deal and its grades: at signing (three graders), each season, and the whole deal (running, then final).
struct DealRecord {
    int id = 0, day = 0, season = 0;
    std::string team, gm, kind, playerId, contractId, otherTeam; // kind: the contract's or "trade"
    std::vector<std::string> playersIn, playersOut;              // trades
    std::vector<std::string> picksIn, picksOut;                  // trades: pick ids; the player each is used on counts (fix 2026-12-12)
    int firstSeason = 0, lastSeason = 0;
    Money apy = 0;
    int apyRank = 0;                 // his deal's rank at his position when signed
    std::vector<DealGrade> atSigning;
    std::map<int, std::pair<std::string, double>> seasons; // season -> letter, log ratio
    double valueSum = 0, costSum = 0;
    std::string running, final_, note;
    bool locked = false, turned = false;
};

// #42 an agent: a person (the shared traits and mind traits, two job ratings), at an agency or independent.
struct Agent {
    std::string id, first, last, agency; // agency "" = independent
    int age = 45, career = 10;           // career: seasons as an agent
    std::vector<int> personality;        // the 9 player traits, 1-20
    std::map<std::string, int> mind;     // consistency, clutch, learning (1-20)
    int negotiation = 10, relationships = 10;
    std::string style;                   // quick | fair | tough (from personality)
    double bandPoint = 0.5;              // his own point inside the style's band
    bool hardliner = false, retired = false, formerPlayer = false;
    // #65: his ties for recruiting (a school, a home region: a US state or a country) and, for a former player, who he
    // was; his agency moves (hired, left, started, folded, merged)
    std::string college, region, exPlayerId;
    struct Move { int day = 0, season = 0; std::string kind, from, to; };
    std::vector<Move> moves;
    int trait(const PlayerDefs& d, const char* k) const { const int i = d.trait(k); return i >= 0 && static_cast<std::size_t>(i) < personality.size() ? personality[static_cast<std::size_t>(i)] : 10; }
    int mind_of(const char* k) const { auto it = mind.find(k); return it == mind.end() ? 10 : it->second; }
    std::string name() const { return first + " " + last; }
};
// #65 agency business (proposals/65-agency-business.md; agency.h): an agency (the five at league start and any an agent
// starts), its strength and size by season, and its history.
struct AgencyNote { int day = 0, season = 0; std::string kind, agentId, text; }; // founded | hired | left | joined | folded | merged
struct Agency {
    std::string name;
    int founded = 0, folded = 0;        // seasons (founded 0 = before the league began; folded 0 = still going)
    std::string founder;                // agent id ("" = before the league began)
    double strength = 0;                // A4: clients' contract value share + early-pick share (last season end)
    std::map<int, int> clientsBySeason; // season -> clients at its end (the trend)
    std::map<int, int> agentsBySeason;
    std::vector<AgencyNote> history;
};
// #65 a client's move between agents: recruited (A1), switched (A2), poached (A3), followed / handed_on / chose_again (A4)
struct ClientMove { int day = 0, season = 0; std::string playerId, from, to, kind, reason; bool beforeBig = false; };
// #65 A2 a switch waiting out its notice: he can't sign a contract until `until`.
struct AgentNotice { std::string from, to, kind, reason; int day = 0, until = 0; bool beforeBig = false; };
// #65 A5 a package offer from an agent to a team: two of his clients as one offer.
struct BundleOffer {
    int id = 0, day = 0, until = 0, season = 0;
    std::string agentId, team, star, other, kind; // kind: discount | leverage (star: the client the package hangs on)
    double share = 0;                             // discount: what he takes off the pair; leverage: the push on the star if refused
    Money combined = 0;                           // the pair's combined value a year (asks)
    std::string status = "open";                  // open | accepted | declined | done | broken | expired
    bool followedThrough = false;                 // leverage refused: he pushed harder on the star
};
// #65 A3 / A6 a rival agent's pitch to a team's player, as the team heard it (through its business side)
struct PoachPitch { int day = 0; std::string team, playerId, agentId; bool took = false; };
// #5 (group 7 G1): one lasting reason on a relationship: a dated change with its fade (a year-by-year schedule for the
// heaviest, else linear over `seasons`; neither: a formation reason that fades only while the two are apart).
struct TieReason {
    int day = 0;
    std::string kind, cause;
    double size = 0;
    std::vector<double> schedule;
    double seasons = 0;
};
// #5: one relationship, one way (relations.h): #42's agent <-> GM relations are pairs in the same store.
struct Tie {
    double score = 0;   // #42's running score (agents' events, faded a third a season)
    bool seeded = false;
    std::vector<std::pair<int, std::string>> reasons; // #42's log: day, "lowball (-8)"
    std::vector<TieReason> lasting;                   // #5's dated reasons
};
using AgentRelation = Tie;
// #42 the Shopping to-do: a player offered to a team (an agent shopping a free agent or a client with permission to
// seek a trade, or a team shopping a player on its block); flagged when the team's scouts like him.
struct ShoppingRow {
    int day = 0;
    std::string team, playerId, from, kind; // from: an agent id or a team id; kind: free_agent | permission | block
    bool flagged = false;
    std::string scoutLine;
};
// AV8 (#10 section 7): the media's power rankings for one week.
struct PowerRow { std::string team; int rank = 0, prev = 0; double score = 0; std::string blurb; };
struct PowerWeek { int season = 0, week = 0; std::vector<PowerRow> rows; };
struct PressConference {
    int day = 0;
    std::string team, moment, tone, playerId, opponent;
    std::vector<std::string> questions;
};
struct WeekRecap {
    int season = 0, week = 0;
    std::vector<std::string> lines;
};

// #94 (Rob 2026-11-24, "there are no injury report lies"): the doctor's Injuries section of the practice report, one
// line per hurt player, every team honest and published league-wide.
struct InjuryReportLine {
    std::string playerId, bodyPart;
    std::string type, tier;           // #33: the injury type and its tier (Minor | Moderate | Serious | Severe | Major)
    std::string call;                 // #33 7c: play | limited | sit (playing hurt), "" when not eligible
    std::string designation;          // the Friday (final) designation: Out | Doubtful | Questionable
    std::array<std::string, 3> days{}; // the designation after each practice (Wed / Thu / Fri)
    std::string timeline;             // the public word for a longer injury ("Week to week", "Out 4-6 weeks", "Season-ending")
    std::string trueDesignation;      // what his real chance says (soak only: the doctor's read can be a step off)
    double chance = 0.0;              // his real chance to play Sunday (hidden; the game-day roll uses it)
    int diagnosis = 10;               // the doctor's Diagnosis when he read it (soak only)
    bool played = false;              // the game-day readiness roll came up ready and he was available
    bool wasRushed = false;           // his rushed flag before this week's call (restored if he isn't ready)
    std::array<std::string, 3> practice{}; // #22: Wed / Thu / Fri participation (Full | Limited | DNP)
    bool nagging = false;                  // queue 20: the "Nagging" tag (no odds shown)
    std::string note;                      // the doctor's note ("may keep nagging until you rest him"; "Moving better today")
};
struct InjuryReportWeek {
    int season = 0, week = 0;
    std::vector<InjuryReportLine> lines;
};
// MG26: a facility (Topic 4 C); #78 (group 9 M4): one part of a group (facilities.h), keyed by its part id.
struct Facility {
    int level = 3;
    double condition = 1.0; // before #78 (condition decline); unused since ageing replaced it
    int target = 0;         // the level an upgrade builds (0 = none)
    int readyDay = -1;
    double spentM = 0;      // this league year: upkeep + project payments so far
    int clockDay = 0;       // #78 F5: the ageing clock (the last upgrade or renovation)
    std::string project;    // "" | upgrade | renovate
    int startDay = -1;
    double costM = 0, paidM = 0; // the project's price and what's paid of it
};

// M6 (almanac.h): one of the league's best single games, kept after the game logs are pruned (the record book).
struct GameMark {
    std::string stat, playerId, team, opp; // stat: an AlmanacStat name
    int season = 0, week = 0;
    double value = 0;
};

// MG23: a retirement, for the soak's career and retirement-age figures.
struct RetirementRecord {
    int season = 0, age = 0, careerSeasons = 0, peakAge = 0, peakOverall = 0, overall = 0;
    std::string playerId, group, position;
    std::string status;     // his status as he retired (Free agent = out of the league)
    int injuryGames = 0;    // games he was due to miss
};

// #74 style stats from games the sim played (sums for a season; StyleLine's fields).
struct StyleStats {
    int games = 0, dropbacks = 0, throws = 0, scrambles = 0, throwaways = 0;
    double throwDepth = 0, timeToThrow = 0;
    int missedTackles = 0, forcedFumbles = 0, interceptions = 0, bigPlaysAllowed = 0, targetsAllowed = 0;
    int carries = 0, outsideRuns = 0;
    double beforeContact = 0;
    int puntsFielded = 0, fairCatches = 0;
};

struct PlayerFile {
    std::string id;
    std::map<int, StyleStats> style;   // #74: season -> style stats (games played through the sim)
    double speedAtSeasonStart = -1;    // #74 A4: his speed rating a year ago (the body push)
    std::vector<std::pair<std::string, int>> seasonInjuries; // #74 A4: "part/type" and games out, this season
    Reserve reserve = Reserve::None;
    int accrued = 0, credited = 0;     // career seasons (accrued: 6 games on pay; credited: 3)
    int elevations = 0;                // game-day elevations this season
    bool elevated = false;             // elevated for the current game
    int irDesignations = 0;            // returns from IR used this season (max per player)
    int irPlacedDay = -1, irEarliestReturnDay = -1;
    bool irDesignatedForReturn = false, irSeasonOver = false;
    int practiceWindowOpenedDay = -1;
    bool psProtected = false;
    int psProtectThroughWeek = -1;     // queue 7 (weekly rule): the last week he's protected (kProtectIndefinitely: no end)
    int poachedLockUntil = -1;         // poached PS player: kept / paid on the active roster until this day
    int tradedInDay = -1;              // the day a trade brought him to his team (the recently acquired premium, Rob 2026-12-07)
    int preSeason = -1, preGames = 0;  // his preseason line (Rob 2026-12-07): the season it's for, games played
    double preSnaps = 0, preProduction = 0; // preseason snaps (game-equivalents) and production
    std::string waivedBy;              // team that put him on waivers
    std::string lastTeam;              // the last team that released him
    bool junior = false;               // draft prospects: an underclassman who may return to school
    std::string expiredFrom;           // the team whose contract with him just expired (comp picks)
    int expiredSeason = 0;
    int waiverDay = -1;
    bool ipp = false;                  // International pathway player (practice-squad exemption)
    bool ippSlot = false;
    Money lastApy = 0;                 // MG24M: APY of his previous contract (veteran ask anchoring)
    // MG25 practice and training
    double rust = 0, fatigue = 0;      // 0-1 levels
    double practiceUnits = 0;          // this season's practice training units, all ratings (display)
    bool contactThisWeek = false;      // practised in shells or full pads this week (rust)
    int weeksUnsigned = 0;             // #81 A1: in-season weeks in the pool (display)
    std::vector<double> practiceRatingUnits; // #22: this season's training units per rating (development reads them)
    std::vector<double> devUnits;      // progression: the practice units the weekly step has already used
    std::map<std::string, double> devGame; // progression 5c / #26 5: this week's game snaps by the role he filled
    std::map<std::string, double> devSources; // #30: this season's growth (+) and decline (-) by source, overall points
    double bigSnaps = 0;               // #27: this season's playoff and late-and-close snaps (game equivalents)
    int bigSeasons = 0, clutchGained = 0; // #27: seasons of big-game experience toward the next clutch point; points gained
    double gradeFactorSum = 0;         // #22 / progression 5d: the season's weekly practice grades (factor sum, count)
    int gradeWeeks = 0;
    double lastGrade = -1;             // last week's practice grade (-1 = DNP / none): the truth, growth reads it
    double shownGrade = -1;            // #28: last week's grade as his team's reader reports it (decisions read it)
    std::vector<double> recentShown;   // #28: the last 4 shown grades (the trend)
    // #28 own-player band: the half-width the team's reader has narrowed his overall to (-1 = not opened);
    // opened at the league year (and when he joins), narrowed weekly by the reader (practice + games)
    double bandWidth = -1, bandOpen = 0;
    std::map<int, double> ratingBand;  // #25 section 2: ratings a serious injury reopened (rating -> half-width, wider than bandWidth)
    std::string bandTeam;              // the team whose read this is
    std::string knownTeam;             // FS2: the team whose knowledge last recorded him joining (knowledge_daily)
    double exposureThisWeek = 0;       // #28: exposure for this week's read (full week 1, practice only 0.6, Limited 0.3)
    double lastGameShare = 0;          // his snap share in his team's latest game (#28 exposure)
    int noteOverall = 0;               // #28: his overall at his last weekly note (the reader's "saw it move")
    std::vector<PracticeEvaluation> evaluations; // #28: this team's full evaluations of him (latest last; this season)
    int partFull = 0, partLimited = 0, partDnp = 0; // practice days this season by participation
    std::array<std::string, 3> lastParticipation{}; // Wed / Thu / Fri of the latest week (Full | Limited | DNP)
    int extraDays = 0, extraStayed = 0; // block 3 extra work this season
    double retrainProgress = 0;        // fractional proficiency points toward the retraining role
    double seasonPeakWear = 0;         // #32: the season's highest wear (physical growth reads it)
    double careerLoad = 0;             // #32 section 8 hook: the sum of each season's peak wear
    std::string outOfShape;            // #32 5b: "" | little | out (this camp)
    std::string trainFocus;            // individual training (#133): an option id (practice.json "training"), an old rating group id, or ""
    bool trainByUser = false;          // #133: you set it (the AI's camp and monthly picks leave it alone)
    double trainExtraPending = 0;      // #133: block 3 units on his option since the last development step
    double trainSeasonGain = 0;        // #133: this season's change on his option's ratings (mean points a rating)
    double trainFromTraining = 0;      // #133: the part of it from training (the shift and extra work)
    double trainMonthGain = 0;         // #133: change on his option's ratings since the last monthly line
    double leadCarry = 0;              // #133: leadership training toward the next point
    int leadStart = -1;                // #133: his leadership when he first trained it (the soft potential's base)
    std::string retrainRole;           // position retraining toward this role, or ""
    std::string offseasonFocus;        // the offseason programme's focus this year
    // #128 offseason plan (offseason_plan.h): one #133 option or a weight goal, from season end to the end of OTAs
    std::string planOption;            // option id ("" = none; "weight" = a weight goal)
    int planGoalLb = 0;                // weight goal: +-3 / 6 / 9 lb (0 = none)
    bool planByUser = false;           // you set it (else his coaches' suggestion)
    int planYear = 0;                  // the season the plan leads into (0 = never had one)
    double planOwnSum = 0, planTeamSum = 0; // the plan's weekly work, on his own and with the coaches
    int planOwnWeeks = 0, planTeamWeeks = 0;
    double planTalk = 0;               // a phase-1 word (#6): + landed / - backfired, on his programme work
    std::string planCheckin;           // phase 1's read (fogged): on track | behind | ahead
    std::string planResult;            // Met | Partly | Missed ("" until the plan ends)
    double planScore = 0;              // the result's score (the truth; never shown)
    int planWeightChange = 0;          // lb the plan moved
    bool planBadCut = false;           // a badly missed Cut weight goal (#32 out of shape)
    std::map<std::string, double> planMoved; // rating key -> points the weight change moved
    // MG26 health; #33 injury types
    std::string injuryPart;            // current injury's body part ("" = none)
    std::string injuryType, injuryTier; // #33: the type id and tier (by true games out at the injury)
    bool injuryRushed = false;          // #33: played through this injury (back before the trainer cleared him)
    bool hurtLimited = false;           // #33 7c: playing through on limited snaps this week
    std::string hurtWish;               // #33 7c: wants_to_play | would_rather_sit (this week)
    std::string reinjuryType;           // #33: the type that recurs in the window (x its reinjury, x rushed)
    bool reinjuryRushed = false;
    int cliffForwards = 0;              // #33 7: cliff age brought forward (at most twice a career)
    int pronenessFromInjuries = 0;      // #33 7b: proneness added by Severe / Major injuries (capped)
    std::vector<int> concussions;       // #33 5: seasons of each concussion (a rolling 3-season window)
    std::string collegeInjury;          // #33 9: a prospect's current injury (type), applied when he joins at camp
    int collegeInjuryGames = 0;
    bool medicalFlag = false;           // #33 9: an injured prospect or one with a history (lowest certainty)
    int injurySeverity = 0;            // 1-99
    double injuryLo = 0, injuryHi = 0; // the recovery range the team sees (games)
    int injuryDay = -1;                // #82: the day of his current injury (camp lists: hurt since before camp)
    bool injuryCollege = false;        // #82: his current injury came from college (NFI, not PUP)
    bool injuryNagging = false;        // queue 20: rolled nagging when it happened (each game played on it may add one)
    int injuryNagExt = 0;              // games it has added so far (the doctor's note after the first)
    int injuryStartGames = 0;          // games out when it happened (soak: spell length, the Minor / Moderate loop check)
    bool injuryPlayedOn = false;       // he played at least one game on it
    int injurySpellGames = 0;          // games his team has played since it happened (the spell, soak)
    std::string reinjuryPart;          // re-injury risk window for this body part
    int reinjuryUntil = -1;
    bool playingThrough = false;       // playing through a minor injury this week
    double wear = 0;                   // season wear 0-1
    std::vector<MoodReason> mood;      // MG27: dated reasons (the truth)
    int unhappyWeeks = 0;              // MG28: game weeks in a row unhappy or worse
    bool tradeRequested = false;       // MG28
    // MG29 discipline
    int suspendedGames = 0, pedOffences = 0, flagrants = 0;
    int leagueIncidents = 0;           // #83: league incidents ruled on (repeat offenders get more)
    std::string pendingIncident;       // under investigation: conduct | recreational | ped
    int rulingDay = -1;
    double offseasonAdherence = 0, offseasonGain = 0;              // signed into the practice squad's international slot (MG24T: explicit, not first-found)
    std::string draftedBy;
    int draftYear = 0, draftRound = 0, draftPick = 0;
    int peakOverall = 0, peakAge = 0, firstSeenAge = 0; // MG23: tracked at each season snapshot
    int priorSeasons = 0; // seasons before the simulation (generated veterans): counted in career length (#181)
    int injuryGames = 0;               // placeholder injury: games still to miss (MG26 replaces)
    std::string tag;                   // public tag (depth.h), "" = none
    int tagDay = -1;
    bool june1Designated = false;      // released with a post-June-1 designation (contracts.h)
    std::string offsetTeam;            // #45 A5: released from a deal with offsets: his old team (cleared when he signs)
    bool tradePermission = false;      // #40 A10: allowed to seek a trade (his agent shops him)
    Money forfeited = 0;               // #40 A9: bonus forfeited holding out (career)
    Money psRaise = 0;                 // #45 A9: a practice-squad raise over the weekly minimum (to keep him)
    std::string franchiseTag;          // franchise | exclusive | transition, the season it applies to
    int franchiseTagSeason = 0;
    int proBowls = 0, allPros = 0;     // career honours (original ballot)
    int holdoutUntil = -1;             // holding out (or in) until this day
    bool holdIn = false;               // reports but won't practise
    int heldOut = 0;                   // holdouts in his career
    std::vector<SeasonLine> seasons;
    std::vector<std::pair<int, double>> gameGrades; // #7: his game grades (day, 0-100), the last 40 games
    std::string revealedPref;                       // #88: what he told you matters most ("Ask what he wants")
    std::vector<double> traitCarry, traitSeason;    // #8 M11: personality drift not yet a whole point; this season's drift (the limit)
    int happyWeeks = 0;                             // #6: weeks in a row Happy (good events)
    int lastBreakDay = -1, lastBreakTier = -1, prevBreakDay = -1; // #6: his last break (the cool-off in odds)
    bool tradeDemand = false;                       // #6: a public trade demand
    int breakthroughUntil = -1, sulkUntil = -1;     // #6: this week's practice grade +10 / -8

    SeasonLine& line(int season, const std::string& teamId);
    const SeasonLine* line_of(int season) const;
};

// #101 follow anyone (follow.h): the people and teams you follow and the alerts they raised. Yours only: nothing in the
// league reads it. Alerts come only from public records (the transaction log's public kinds, the news feed, rumours,
// the media's read of a club's direction, head-of-football interview lists), never from private ones.
struct FollowEntry {
    std::string id;          // a player or staff id, or a team id
    std::string kind;        // player | staff | team
    int since = 0;           // the day you followed
    int remindDay = -1;      // "remind me about him in X days" (-1 none)
};
struct FollowAlert {
    int day = 0;
    std::string subject;     // whom it is about (a person or team id)
    std::string kind;        // the alert's kind (follow.json `alerts`)
    std::string text;        // the line on the FYI
    std::string playerId;    // a person the alert links to ("" = the team)
    bool shortlist = false;  // raised through "everyone on my shortlists", not a follow
};
struct FollowState {
    std::vector<FollowEntry> entries;
    bool shortlists = false;                          // "tell me about everyone on my shortlists" (coaches' too, when built)
    std::vector<FollowAlert> alerts;
    int shortlistsSince = -1;                         // the day the shortlist setting went on
    std::size_t logCursor = 0;                        // transactions already read (the log is never trimmed)
    int scanDay = -1;                                 // the day of the last scan (news and rumours are trimmed: read by day)
    std::map<std::string, int> told;                  // de-duplication key -> day (news, rumours, interviews; old ones pruned)
    std::map<std::string, std::string> directionRead; // followed team -> the media's read last seen
};
// #86 trade history (tx_history.h): trades judged once settled, and the GMs they burned (point 3).
struct TradeBurn {
    int season = 0;                // the season the trade settled
    std::string loser, winner;     // decision makers ("you" or a GM's staff id) on the trade's day
    std::string loserTeam, winnerTeam;
};
struct TradeHistoryState {
    std::set<int> judged;          // deal ids (the first side's DealRecord) already judged
    std::vector<TradeBurn> burns;
    int lopsided = 0, settled = 0, tieDrops = 0, tieNudges = 0; // soak counts
};
// #118 your news view (news_filters.h): remembered between visits; nothing in the league reads it.
struct NewsPrefs {
    std::set<std::string> groups;  // ticked groups (empty = every group)
    std::set<std::string> kinds;   // kinds ticked inside an opened group (empty = the whole group)
    std::string team;              // one team ("" = all)
    bool myDivision = false, shortlists = false, following = false;
    std::set<std::string> muted;   // "Keep out of my headlines": groups kept off the Home card, recap and tickers
};

struct Transaction {
    int day = 0;
    std::string teamId, kind, playerId, detail, otherTeamId;
    // AV8 (#10 section 3): the real reason (data/ai/reasons.json code), who decided (the GM's staff id), the philosophy
    // lean that tipped it (a #24 label, or #125's hot-seat response; "" if none) and the public line in words; old
    // entries read "unknown". The fog (Rob 2026-12-06): only `line` (the facts) is public; reason, decider, lean and
    // `why` (the reason and lean in words) are debug, for tracking why the AI decided, and never on a player screen.
    std::string reason, decider, lean, line, why;
};

// #36 section 3b: a scouting job (scoutjobs.h). Types: players | list | roster | search | region | draft_part | gems.
struct ScoutJob {
    int id = 0;
    std::string type, focus = "full", scoutId, label;
    std::vector<std::string> players; // players / list, and a search's or sweep's finds
    std::string team;                 // roster: the team scouted
    std::string region;               // region: a conference
    int rankFrom = 0, rankTo = 0;     // draft_part: consensus ranks
    Json filters;                     // search: group, role, maxAge, minHeight, minWeight, prospects, contractYearsLeft, schoolLevel, team
    bool prospects = true;            // prospects or pros (never both from one scout)
    bool automatic = false;           // made by the AI (or the staff's standing orders)
    int created = 0, done = 0, total = 0;
    bool finished = false;
};
// Answers 3 (Rob 2026-11-20): the director's standing scouting plan. Tiers down the team's board, each to a football %
// with a focus; each scout's weekly slots mix the tiers (`mix`, default 2 : 2 : 1); a sweep one week in `sweepEvery`.
// AI teams run the default; a user can edit the tiers and the plan, and Auto-assign fills the scouts' queues from it
// after the jobs you make yourself (those always go first).
struct ScoutPlanTier {
    std::string name;
    int size = 0;        // board places in the tier
    double to = 0;       // the football % it aims for
    std::string focus = "tape";
    int mix = 1;         // slots a week in each round of the mix
};
struct ScoutPlan {
    bool on = true;      // Auto-assign fills the queues from the plan
    bool edited = false; // changed from the director's default
    std::vector<ScoutPlanTier> tiers;
    int sweepEvery = 3, sweepFrom = 60, sweepTo = 384; // 0 = no sweeps
    std::string sweepFocus = "tape";
};
struct ScoutQueueItem {
    int job = 0;
    std::string playerId; // "" = a week of the scout's time on the job itself (a roster, search or sweep)
};
struct ScoutWeekLine {
    std::string scoutId, playerId, jobLabel;
    std::array<double, 3> gain{0, 0, 0};
    std::vector<std::string> unlocked; // notes found this week
};

// #80: one change of a team's direction
struct DirectionChange {
    int day = 0;
    std::string id, by; // by: you | ai | ai-deadline
};
// #125 an AI GM on the hot seat (hot_seat.h): his response ("" none | all_in | hold_steady | play_safe | reset), how
// strongly his make-up points to it (0.5-1), when it was rolled, and the GM it belongs to (a new GM starts clean)
struct HotSeatState {
    std::string gm, response;
    double lean = 0, pressure = 0; // pressure: today's (hot_seat_daily), read by the levers
    int since = -1, rolledSeason = -1;
};
struct HotSeatRecord { // #125 soak: one hot GM's season
    int season = 0;
    std::string team, response;
    double win = 0, winNext = -1;
    int deadlineBuys = 0, topPicks = 0;
};
struct TeamFile {
    std::string id;
    // #41: media approval as fading event reasons (results, incidents, press, stories, the PR director); the incidents
    // and firings already turned into reasons
    std::vector<MoodReason> mediaReasons;
    int mediaIncidentsSeen = 0;
    std::size_t firingsSeen = 0;
    // #80 team direction (direction.h): win_now | contending | retool | rebuild | blow_it_up ("" = none: the GM's lean)
    std::string direction, directionRead;        // the real one, the media's read of it
    int directionSince = 0;                      // the season a Rebuild / Blow it up was declared (the owner's patience)
    double directionPatience = 1.0;              // #125 Q6: the share of that patience that counts (declared at Low 0.5, Very low 0.25)
    HotSeatState hotSeat;                        // #125
    int directionChanges = 0, directionChangeSeason = 0;
    std::vector<DirectionChange> directionHistory;
    int irReturnsUsed = 0, irPlayoffReturnsUsed = 0;
    int cutdownDesignationsUsed = 0;
    int elevatedThisGame = 0;
    std::map<std::string, int> coverStreak; // games running a group has been short and covered by elevations (Rob 2026-12-08)
    // Your game-day actives (Rob 2026-12-08): the 48 you set at the game-day check-in (activesDay = the game's day), or
    // the head coach's every week when activesOwned is false. Elevated practice-squad players are part of it.
    bool activesOwned = false;
    int activesDay = -1;
    std::vector<std::string> actives;
    int lastPoachDay = -100;
    // #40 A2 the expiring-contracts stop: the team's decision for each expiring player this league year
    // (player -> re-sign | tag | tender | let walk), cleared at the new league year
    std::map<std::string, std::string> expiringDecisions;
    int expiringSeason = 0;
    double valueNoise = 0; // the team's read of value (staff noise placeholder)
    TeamDepth depth;
    TeamCap cap;
    Philosophy philosophy; // the GM's (B9): AV6 keeps it on the GM (World::gmPhilosophy) and mirrors it here
    // #74 A5: the game plan's unit dials (-3..+3) for the next game, and the season's sums (the drift's habit push)
    struct PlanDials { int qb = 0, defence = 0, carriers = 0, returners = 0; } planDials;
    std::map<std::string, double> dialSum;
    int dialGames = 0;
    Reputation reputation; // behavioural reputation and credibility (R4, #26)
    int brokenPromises = 0; // credibility cost of broken tag promises (reputation, MG20)
    // schemes and game plans (Topic 4 A, MG24)
    std::string offScheme, defScheme, coverage;
    std::string defFamily;                       // #3: the defensive family (its front and coverage bases); proficiency is per family
    std::vector<DepthPackage> packages;          // the depth packages its schemes use (shares and roles applied)
    std::map<std::string, double> roleSnaps;     // role -> share of its side's snaps (scheme fit)
    std::vector<GamePlan> plans;                 // every game's plan, oldest first (tendencies, P7)
    bool selling = false;                        // MG24M: a deadline seller this week
    // MG25 practice
    int fullPadsUsed = 0, fullPadsEarly = 0;     // this season, against the rules' limits (early = weeks 1-earlyWeeks)
    int doubleWeeksUsed = 0;                     // weeks with two padded practices
    double padCredit = 0;                        // the AI's even spread of padded practices
    std::string campProgramme = "balanced";
    // M4 (roadmap 2026-12-12): your practice. A standing week (a preset; "" = the staff plan every week), a week's own
    // preset (week -> preset), and a rep plan ("" = the preset's). A bye week runs the bye unless that week has its own.
    // A week that breaks the practice rules runs the staff plan (logged).
    std::string practicePlan, practiceRepPlan;
    std::map<int, std::string> practiceWeeks;
    std::map<int, std::string> gamePlanWeeks;   // week -> "staff": the staff's game plan taken for that week (the week's pop-up)
    bool campProgrammeSet = false;               // M4: you picked the camp programme (else the staff's default)
    std::map<std::string, std::string> practiceGroup; // #22: player -> first | second | scout (overrides the depth chart)
    std::map<std::string, std::string> repTag;        // #22: player -> more | fewer | rest (normal when absent)
    int outOfShapeCamp = 0;                      // #32 5b: players who reported to this camp out of shape
    int planYear = 0;                            // #128: the plan year whose plan step this team has had
    // #127 camp theme (camp_theme.h): this season's theme (named at camp opening), who picked it, the head coach's
    // suggestion and reason (before camp), your pick for the coming camp, The You You Could Be's rolls, the position
    // battles, and the day the theme's weeks 1-4 ended (Business as usual's morale lifted)
    std::string campTheme, campThemeBy;
    int campThemeSeason = 0;
    std::string campThemeSuggest, campThemeReason;
    int campThemeSuggestSeason = 0;
    std::string campThemePick;
    int campThemePickSeason = 0;
    int campThemeRolls = 0, campThemeHits = 0;
    int campThemeEnded = 0;                      // the season whose theme has ended (after week 4's game)
    std::vector<PositionBattle> battles;
    // 04 A4 coaching duties (duties.h): duty id -> holders (up to 3 where shareable; empty = uncovered; a missing
    // duty = not set yet, its default role holds it). #28's practice reports are reports_offence / reports_defence.
    // Then this season's weekly practice notes (#28).
    std::map<std::string, std::vector<std::string>> duties;
    std::vector<PracticeNote> practiceNotes;
    // #36 scouting jobs: the jobs, each scout's queue, this week's results, overload, team knowledge, the class's caps
    std::vector<ScoutJob> scoutJobs;
    int nextScoutJob = 1;
    ScoutPlan scoutPlan;                        // Answers 3: empty tiers = the director's default (fog.json tracks.plan)
    std::set<std::string> userDuties;           // Answers 4: duties you set yourself (the AI layout leaves them)
    std::map<std::string, std::vector<ScoutQueueItem>> scoutQueue;
    std::map<std::string, int> scoutOverloadWeeks;
    std::vector<ScoutWeekLine> scoutReport;
    int scoutReportDay = -1;
    std::map<std::string, int> teamIntel;       // team -> the day its roster job finished (scheme, depth chart, needs)
    int interviewsUsed = 0, visitsUsed = 0, proDaysAttended = 0;
    // #33 7c playing hurt: the head coach's policy (default | never_moderate | must_win | always_sit) and this
    // week's calls (player -> play | limited | sit; the user's Friday call, cleared after the game)
    std::string hurtPolicy = "default";
    std::map<std::string, std::string> hurtCalls;
    // #19 joint practices (this camp): booked partners; the booking is delegated to the head coach by default
    std::vector<JointBooking> joint;
    bool jointDelegated = true;        // the head coach books the joint practices (you, from the Preseason plan: false once you book or cancel one)
    int preseasonPlanSeason = -1;      // the season you made picks in the Preseason plan (Rob 2026-12-07)
    std::map<std::string, double> jointScouted;  // #19: other teams' players -> % scouted added in joint practices (this camp)
    std::vector<PracticeWeekLog> practiceLog;   // this season's weeks
    // MG26
    std::vector<InjuryReportWeek> injuryReports; // this season's Wednesday reports
    std::map<std::string, Facility> facilities;  // type -> facility
    double clinicSpendM = 0;                     // #13 section 3: clinics booked this league year, $M
    LockerRoom locker;                           // MG28
    OwnerState owner;                            // MG31
    BusinessState business;                      // MG32
    // MG29
    std::string campTone;                         // the head coach's camp-opening message
    std::map<std::string, double> approval, approvalWeekAgo; // owner | staff | players | fans | media -> 0-100
    std::map<std::string, double> identity;       // identity id -> intensity 0-100
    int incidentsThisSeason = 0;
};

struct RosterPolicy {
    double headroom = 0.5, agePenalty = 1.1, ageFrom = 28, valueNoiseSd = 1.5;
    // Answers (#9 section 3): the band quantile a team reads players at, by its GM's aggressive scale (1 / 10 / 20)
    double riskCautious = 0.25, riskBalanced = 0.32, riskAggressive = 0.40;
    std::map<std::string, double> ageFromByGroup;  // MG23: QBs and specialists age later
    std::vector<double> rookieKeepByRound;          // MG23: a team keeps its new draft picks (by round, first season)
    double udfaKeep = 0;
    double costPerMillion = 0, costRuthless = 0, costWinNow = 0; // MG24T: value for money
    double costFreeRoomShare = 0.1, costMinTight = 0.1;
    std::map<std::string, int> minimumByGroup;
    std::map<std::string, int> specialists;
    double claimMargin = 2.0, psVeteranMargin = 3.0, poachMargin = 4.0, poachChancePerWeek = 0.35;
    bool elevateWhenShort = true;
    int irWhenOutGames = 4, futuresPerTeam = 10, offseasonFillTo = 90;
    int udfaPoolPerTeam = 0;
    double udfaPoolMean = 52, udfaPoolSd = 4;
    double inSeasonSignMinimumValue = 52;
    int offseasonFloor = 70; // London fix: from the draft to the cut-down an AI team keeps at least this many (and every group's minimum)
    double injuriesPerTeamPerGame = 1.6;
    std::vector<std::pair<int, double>> injuryGamesOut;
    Json cover; // the roster-cover methodology (Rob 2026-12-08; docs/design/roster-injury-methodology.md): policy.json "cover"
};
RosterPolicy load_roster_policy(const DataDir& dir);

struct TradeProposal; // trades.h
// Roster cover (Rob 2026-12-09, methodology section 9): a move the staff would make for a team, which a game session
// can hold for the user. ir: put the hurt player (playerId) on IR. sign: fill a lasting hole at `group`; playerId is the
// staff's pick, options every choice offered (his practice squad first, then free agents).
struct CoverMove {
    std::string kind, team, playerId, group;
    std::vector<std::string> options;
};
// #81 A3 (fa_pool.h): a shortlist; the defaults are free_agents, prospects and emergency, plus lists you make (custom)
struct Shortlist {
    struct Entry {
        std::string playerId;
        bool pinned = false;     // stays on a Staff list while he's available
        bool staffAdded = false; // the staff put him there (they may take him off again)
    };
    int id = 0;
    std::string team, name, kind; // kind: free_agents | prospects | emergency | custom
    std::string managedBy;        // me | staff
    std::vector<Entry> entries;
};
struct TryoutRecord {
    int day = 0;
    std::string team, playerId;
    double pctBefore = 0, pctAfter = 0, rust = 0; // the football % before and after; his rust, exact on the day
};
struct RustWatch {
    std::string id, team;
    int day = 0;
    double atSign = 0;
};
struct FuturesTodo {
    std::string team;
    std::vector<std::string> staffPicks;
    int decideDay = 0;
};

// Group 10 M1: one dated league event (league_timeline.h)
struct LeagueEvent {
    int season = 0, day = 0;
    std::string kind, text;
    Json data;
};
// Group 10 M2 (#17): how the cap grows. One season's draw: the year type and its growth parts (drawn in December,
// hidden until cap day), the December public range, and the cap once announced.
struct CapSeason {
    std::string type;                 // flat | normal | big ("" before December)
    double base = 0, local = 0, tv = 0, growth = 0; // growth = max(0, base + local + tv)
    Money lo = 0, hi = 0;             // the December public range (0 before it)
    bool announced = false;           // cap day has set it
    std::string tvCategory;           // the new TV deal's category when its jump lands this season
};
// The league's one national TV deal (#17 section 5).
struct TvDeal {
    int start = 0, end = 0;           // seasons the running deal covers
    std::string status = "running";   // running | talks | signed (the next deal agreed, not started)
    int talksDay = -1, signDay = -1;  // when talks opened; the (drawn) signing day, then the day it was signed
    std::string category;             // the next deal: modest | solid | blockbuster | disappointing
    double jump = 0;                  // extra cap growth in the next deal's first season
    int nextLength = 0;               // the next deal's seasons
};
struct CapEconomy {
    bool ready = false;
    std::string model = "revenue";    // revenue | fixed (locked at save start)
    std::map<int, CapSeason> seasons;
    std::map<int, double> index;      // the league price index (1 at the figures' base season): every money figure
    std::map<int, double> tvFactor;   // TV money's multiplier from the deals' jumps (1 before the first new deal)
    TvDeal tv;
    std::vector<Json> deals;          // past and running deals (start, end, category, jump)
    std::map<std::string, std::map<int, std::pair<Money, Money>>> staffRange; // team -> season -> its staff's read
};
// Group 10 M3 (#83): the league office - one person, the commissioner (league_office.h).
struct Commissioner {
    std::string id, first, last;
    int age = 60, since = 0, retireAge = 72; // since: the season he took office
    std::vector<int> personality;            // the 9 player traits, 1-20 (the one person model, #27)
    std::map<std::string, int> mind;         // consistency, clutch, learning (1-20): his Consistency is mind consistency
    int strictness = 10;                     // lenient 1 <-> strict 20
    std::string name() const { return first + " " + last; }
};
// One ruling (news; yours are to-dos).
struct OfficeRuling {
    int day = 0, season = 0;
    std::string playerId, team, kind, detail, quote, commissioner;
    int games = 0;
    Money fine = 0;
    double point = 0;        // where in the offence's range it landed (0 = its low end, 1 = its top)
    double expected = 0;     // where the owners expected it (no noise)
};
// One commissioner's time in office (the almanac's eras).
struct CommissionerEra {
    std::string commissioner, name, ended; // ended: retired | voted_out | "" (in office)
    int from = 0, to = 0, strictness = 10, consistency = 10;
    int rulings = 0, conductRulings = 0, conductGames = 0;
};
struct LeagueOffice {
    bool ready = false;
    Commissioner current;
    std::vector<CommissionerEra> eras;
    std::vector<OfficeRuling> rulings;   // every ruling (the export shows the recent ones)
    double approval = 60;                // the owners' approval of him, 0-100
    int lastVoteSeason = -100, nextId = 1;
};
// Group 10 M4 (#18): the competition committee (committee.h). A proposal moves one catalogue entry a step.
struct CommitteeProposal {
    std::string id, entry;               // "P2031-1"; the catalogue entry
    int published = 0, voteSeason = 0;   // the day it was published; the league year of its vote (the annual meeting)
    Json from, to;                       // the values (one per key) before and after
    int direction = 0;                   // +1 more scoring, -1 less, 0 neither
    std::string kind, trigger, stance;   // rule | revenue; why it was raised; the commissioner's stance
    double strength = 0;
    bool repeal = false;                 // a step back toward an earlier value
    bool voted = false, passed = false, overridden = false;
    int yes = 0, need = 0;
    std::map<std::string, bool> votes;   // team -> yes
};
// A passed change and how the league read it.
struct CommitteeChange {
    std::string proposal, entry;
    int announced = 0, effective = 0;    // league year of the vote; the season it takes effect
    int direction = 0;
    double expectPoints = 0;             // the catalogue's estimate (points a team-game)
    double measured = 0, scale = 1;      // after its first season: points change measured, and the nudges' rescale
    bool measuredDone = false;
    std::map<std::string, double> nudges; // position key -> % of AI value
};
struct LeagueCommittee {
    bool ready = false;
    std::vector<CommitteeProposal> proposals;
    std::vector<CommitteeChange> changes;
    std::map<std::string, int> waitUntil, lockedUntil; // entry -> first league year it may be proposed again
    std::map<std::string, double> carry;               // entry -> extra strength next year (a narrow fail)
    std::map<std::string, bool> userVotes;             // proposal id -> your vote (unset: your staff vote)
    bool commissionerMode = false;                     // the save's permanent badge (an overridden vote)
    double basePoints = 22, drift = 0;                 // the placeholder engine's league scoring: base and era drift
    std::map<std::string, std::map<std::string, double>> roleFactor; // team -> position key -> AI value factor
    std::map<std::string, double> hot;                 // scheme family -> trend (success over two seasons; + champion)
    std::map<std::string, double> counter;             // defensive family -> counter pull (an offensive family past 35 %)
    std::map<std::string, double> fashion;             // coach profile -> share of recent successful head-coach hires
    std::map<int, Json> schemeSeasons;                 // season -> shares and wins per family, the champion's
    std::map<int, Json> reports;                       // season -> the State of the League report
    std::map<std::string, int> hosted, refused;        // team -> last season it hosted an international game / refused
    double baseTie = 0.12;                             // the placeholder engine's overtime tie chance at the league's start
    int baseByes = -1, baseWindowLast = 0;             // the league's own byes a team and bye window (a second bye at 18+ games)
    int nextId = 1;
};

// Group 10 M5 (#84): the spring league (spring_league.h). Results only; its players stay free agents (an FLA team can
// sign one any time through normal free agency).
struct SpringStatLine {
    int season = 0;
    std::string team;
    int gp = 0, gs = 0;
    int passAtt = 0, passComp = 0, passYds = 0, passTd = 0, passInt = 0;
    int rushAtt = 0, rushYds = 0, rushTd = 0, rec = 0, recYds = 0, recTd = 0;
    int tackles = 0, ints = 0, fgm = 0, fga = 0;
    double sacks = 0;
};
struct SpringGame {
    int day = 0, week = 0;           // week 1..; playoffs after the regular weeks
    std::string home, away;
    int homeScore = -1, awayScore = -1;
    bool playoff = false;
};
// A player's spring league record for the soak (#20 #84): returns to the FLA, starters within 3 seasons, late bloomers.
// #23 (group 10 M6): a slot's identities by season (brand.h). The slot is the franchise; an identity is its costume.
struct IdentityEra {
    int from = 0, to = 0; // seasons it was worn (to 0 = still worn)
    std::string name, fullName, city, primary, secondary, logo, logoConcept, stadiumName;
    std::string how = "original"; // original | built | rebrand | throwback | ai
};
struct BrandEffect {      // a rebrand's pull on fans and merchandise, fading out (brand.cpp)
    int day = 0, season = 0;
    std::map<std::string, double> sat; // fan type -> satisfaction points at the unveiling
    std::vector<double> merch;         // merchandise bump by season after (0 = the first season)
};
struct BrandWatch {       // the soak's watch of one unveiling (#20 register #23)
    std::string team;
    int season = 0;
    double hardcoreGap0 = 0;           // the team's hardcore satisfaction minus the league's mean, the day before
    double merchRatio0 = 0;            // its merchandise over the league mean, the season before
    std::map<int, double> hardcoreGap, merchRatio; // season -> at that season's end
};
struct TeamBrand {
    std::vector<IdentityEra> eras;     // oldest first; the last is worn now
    std::string history = "continue";  // a built team's history choice (display only): continue | relaunch
    int relaunched = 0;                // the season a relaunched team counts from
    bool pending = false;              // a rebrand waiting for draft day
    IdentityEra next;
    bool nextThrowback = false;
    int startedDay = 0;
    std::vector<BrandEffect> effects;
    std::map<int, double> paidM;       // league year -> what the owner paid (outside the budget areas)
};
struct BrandState {
    bool ready = false;
    std::map<std::string, TeamBrand> teams;
    std::vector<BrandWatch> watch;
    int soakSeason = 0;                // the soak's forced rebrand: unveiled in this season (0 = none)
    std::string soakTeam;
};
// #104 (stadium.h): a club's stadium - its age, a build the owner dictated, and an opening's fading fan bump
struct TeamStadium {
    int opened = 0;                        // the season the stadium opened
    int buildFrom = -1, buildOpens = -1;   // a new stadium: the league year announced, the league year it opens (-1 none)
    bool publicMoney = false;              // the city deal (flavour)
    double ownerPays = 0;                  // his share of the build (budget ceilings cut by it)
    bool moneyGoal = false;                // he adds a profit goal each build year
    int bumpSeason = -1;                   // the season a new stadium opened (the fans' bump fades from it)
    std::vector<std::string> history;      // "2031: Harbor Field opened (public money)" lines, oldest first
};
// #104 relocation: an AI owner's filing, voted at the annual meeting, moving at the next new league year
struct Relocation {
    std::string team, fromCity, toCity;    // city ids
    int filed = 0, season = 0;             // the day filed; the league year of the vote
    bool voted = false, passed = false, done = false, commissioner = false;
    int yes = 0, need = 0;
};
struct StadiumLeague {
    bool ready = false;
    std::map<std::string, TeamStadium> teams;
    std::vector<Relocation> relocations;
    std::map<int, int> ribbons, budgetNews; // #106 / #103: news told by season (the caps)
};
struct SpringAlum {
    int firstSeason = 0, lastSeason = 0, overallAtSpring = 0, ageAtSpring = 0;
    bool returned = false, starter = false, bloomer = false;
};
struct SpringLeague {
    bool ready = false;
    int season = 0;                                          // the league year of the spring in the save
    std::map<std::string, std::vector<std::string>> rosters; // spring team -> player ids (in signing order)
    std::vector<SpringGame> games;                           // this spring's games, in date order
    std::map<std::string, int> freeSince;                    // free agent -> the day he became one (or was first seen)
    std::set<std::string> declined;                          // players who chose not to go this spring
    std::map<std::string, std::vector<SpringStatLine>> stats; // player -> a line a spring
    std::map<int, std::string> champions;                    // season -> spring team
    std::map<std::string, SpringAlum> alumni;
    // the late-bloomer row's yardstick (rulebook 50): each new league year, every player's (age, overall), kept
    // `bloomWindow` + 1 seasons, so a typical player's gain at an age over the same seasons can be read
    std::map<int, std::map<std::string, std::pair<int, int>>> ageSnaps;
    std::set<std::string> newsDone;                          // "season|player": a first-rounder's story once a spring
};

class World {
public:
    World(const DataDir& dir, LeagueState state, const PlayerDefs& defs, const GeneratorData& gen);
    // A number unique to this World in the process: caches key on it, never on the address (a new World can take a
    // destroyed one's address).
    std::uint64_t serial = 0;
    // #62 trade review (trade_review.h), analysis only: every team reads true ratings; the clean room (fog off, every GM
    // neutral, Retool, no drift); executed trades recorded with the referee's three views while set
    bool fogOff = false, cleanRoom = false;
    std::vector<struct TradeReviewRow>* tradeReview = nullptr;
    std::map<std::string, std::string>* tradeTraces = nullptr; // #62 Part A: the first trade of each kind, step by step
    void new_serial(); // a copy takes a fresh serial (plan_copy)

    // --- data and state
    const DataDir& dir;
    LeagueState st;
    const PlayerDefs& pd;
    const GeneratorData& gen;
    const League& L;
    const Rules& rules;
    RosterPolicy policy;
    StaffDefs sd;
    std::map<std::string, double> staffDemand; // #13 section 4: a role's demand on the coach market (1 = none set)
    // #13: what a club still owes a man it let go with years left (fully guaranteed; offsets: his new pay reduces it)
    struct StaffOwed { std::string team, staffId; long long perYear = 0; int lastSeason = 0; };
    std::vector<StaffOwed> staffOwed;
    // Group 10 M1 (league_timeline.h): the league timeline and rules by season
    std::vector<LeagueEvent> timeline;
    Json rulesBase;                                  // the league's rules as it began (resolved)
    std::map<int, Json> rulesPatches;                // effective season -> the change (a preset's shape; merged)
    std::map<int, std::vector<std::string>> rulesChanged; // season -> what changed ("group.setting: a -> b")
    CapEconomy capEco;                                     // group 10 M2 (#17): year types, the price index, TV deals
    LeagueOffice office;                                   // group 10 M3 (#83): the commissioner and his rulings
    LeagueCommittee committee;                             // group 10 M4 (#18): proposals, votes, trends
    std::map<std::string, int> erasKnown;                  // #123 (eras.h): "key@from" -> its end season (0 running), as the timeline has told it
    std::map<int, OJson> seasonReviews;                    // #124 (season_review.h): season -> its review, built the day after the awards (the almanac keeps it)
    std::vector<GameMark> gameMarks;                       // M6 (almanac.h): the best single games of finished seasons (game logs are pruned)
    int gameMarksThrough = -1;                             // M6: the last season folded into gameMarks
    SpringLeague spring;                                   // group 10 M5 (#84): the spring league
    BrandState brand;                                      // group 10 M6 (#23): identities by season, rebrands
    StadiumLeague stadiums;                                // #104-#106: new stadiums, relocations, the news caps
    // #13 soak: counts by season ("hcChanges", "coordChanges", "inflow:college", "topUps", "retiredPlayers", ...)
    std::map<int, std::map<std::string, double>> staffSoak;
    std::set<std::string> staffTried; // "team|role|staff" offers turned down this cycle (cleared each Black Monday)
    // #13 sections 2 and 6 (S6): raise and release requests, the shared cards; yours wait until the deadline
    struct StaffRequest {
        int id = 0, day = 0, deadline = 0;
        std::string team, staffId, kind, trigger; // kind: raise | release
        long long ask = 0;
        std::string answer;                       // "" while open
    };
    std::vector<StaffRequest> staffRequests;
    int nextStaffRequestId = 0;
    // #16 your career (group 8 M3; seat.h): you, every seat holder's resume rows, the searches, your interviews,
    // offers and approaches, your coaches' offers (keep him), Executive of the Year by season, soak counts by season
    You you;
    std::vector<SeatTerm> seatTerms;
    std::deque<SeatSearch> seatSearches; // a deque: a hire can open another club's search while one is being read
    std::vector<YouInterview> youInterviews;
    std::vector<SeatOffer> seatOffers;
    std::vector<YouApproach> youApproaches;
    std::vector<KeepHim> keepHim;
    int nextJobId = 0;
    std::map<int, std::string> execOfYear;
    std::map<int, std::map<std::string, double>> seatSoak;
    AnalyticsStore analytics;                  // #14 Part B (analytics.h): counts, percentiles, WAR, tidbits
    std::vector<RetiredPerson> retiredPeople;  // #71: everyone who retired, so his page lives on (person_page.h)
    HallOfFame hall;                           // #119: the committee, the members and every year's vote (hall_of_fame.h)
    std::map<std::string, std::vector<std::string>> staffInterviews; // R9: "team|role" -> coaches it interviewed this cycle
    std::set<std::string> interviewsRefused;                         // R9: "staff|season" you refused sideways interviews for
    DepthData depthData;
    SchemeData schemes;
    ContractFigures figures;
    MarketData market;
    std::map<std::string, Contract> contracts;        // player id -> his current contract
    std::map<std::string, Contract> waivedContracts;  // contracts of players on waivers (a claim takes them)
    std::map<int, Money> capBySeason;                 // the cap each season (MG32: grows with league revenue)
    std::map<int, std::map<std::string, std::pair<double, double>>> topCapShare; // season -> position -> (top-5, top-10) cap-hit share
    // A contract the caller wants the next signing to use (roster.h takes it; default contracts otherwise).
    std::optional<Contract> pendingContract;
    int nextContractId = 1;
    // draft (MG19)
    DraftData draftData;
    FogSettings fog;
    std::vector<DraftPick> picks;
    std::vector<DraftRecord> draftHistory;
    std::vector<PickTrade> pickTrades;
    std::vector<CfaRecord> cfa;
    std::map<int, ClassStrength> classStrength; // draft year -> the class's measured strength (hidden truth)
    std::map<std::string, double> positionTrend; // #2 section 2: each group's slow class-volume trend (-0.25..0.25)
    std::map<int, std::map<std::string, std::string>> classPundits;
    // negotiation (MG20)
    Json negotiationData, reputationData;
    std::vector<Promise> promises;
    // AV6 (#9 section 9): each GM's philosophy, on the person (staff id -> philosophy); a team's `philosophy` is a copy of
    // its current GM's, so a new GM brings his own and one who changes teams takes his with him
    std::map<std::string, Philosophy> gmPhilosophy;
    std::map<std::string, double> gmBets;     // #44 A7 / #72: a GM's bets push (his deals' hindsight vs his view), -1..+1
    std::map<int, int> gmLabelChanges;        // #44 soak: GMs whose labels changed at a season's drift
    std::map<int, int> hcSchemeHires;         // #44 soak: head coaches hired a season / of them matching a strong GM preference
    std::map<int, int> hcSchemeMatches;
    // AV7 (#10 section 1): a need filled this week ("team|group" -> the day it signed, claimed, traded for or promoted a
    // player there); channels leave a filled need alone (no double-filling)
    std::map<std::string, int> needFilled;
    // AV5 (#9 section 8): talks per player-team pair for the league year ("team|player"), and each agent's relationship
    // with each front office ("agent|team", -2 very low .. +2 very high)
    struct TalkState {
        int season = 0, base = 3, roundsUsed = 0, lowballs = 0, coolUntil = -1, returns = 0, interestDrop = 0;
        // #42 fixes (Rob 2026-11-21): the cooling-off end in hours (day x 24 + hour; opening day is 6 hours) and the
        // extra rounds a close offer earned (rounds left = base + bonus - used)
        int coolUntilHour = -1, bonus = 0;
        Money best = 0, askNow = 0, opening = 0;
        std::vector<Money> sent;
        bool walked = false, closeUsed = false;
    };
    std::map<std::string, TalkState> talks;
    // #42 fix (Rob 2026-11-21): the hour of the day, for live events that step by the hour (free agency's opening day,
    // 09 5f). The day loop leaves it at 0 (the start of the day) until a live event steps it; talks measure cooling-off
    // from day x 24 + hour.
    int hour = 0;
    // #40 A5: free-agent visits (player -> teams he visited) and each team's visits today (day, count)
    std::map<std::string, std::set<std::string>> faVisits;
    // #40 A6 incoming AI trade offers to the user's team (to-do items with a deadline); the user's team ("" none: every
    // team is AI, as in the soaks)
    struct IncomingOffer {
        int id = 0;
        std::string from, to, kind;
        std::vector<std::string> fromPlayers, toPlayers, fromPicks, toPicks;
        int day = 0, deadline = 0;
    };
    std::vector<IncomingOffer> incomingOffers;
    // #61: three-team deals made, and AI-built ones waiting for your answer (one to-do item each)
    std::vector<ThreeTeamDeal> threeTeamDeals;
    struct ThreeTeamOffer {
        int id = 0;
        ThreeTeamDeal deal;
        int day = 0, deadline = 0;
    };
    std::vector<ThreeTeamOffer> threeTeamOffers;
    // #81 in-season free agents and tryouts (fa_pool.h)
    std::vector<Shortlist> shortlists;
    int nextShortlistId = 0;
    std::vector<TryoutRecord> tryouts;
    std::map<std::string, int> tryoutsThisWeek; // this week's tryouts a team (from tryoutWeekStart)
    int tryoutWeekStart = -100;
    std::vector<std::string> userTryoutChoice;   // your picks for the next recap
    bool userTryoutChosen = false;
    std::set<std::string> poolLastWeek;          // the pool at the last recap (who signed since)
    std::map<std::string, double> poolRust;      // his rust at the last recap while unsigned
    std::vector<RustWatch> rustWatch;
    std::optional<FuturesTodo> futuresTodo;
    bool lastFaFromList = false;                 // the last best_free_agent pick came off the emergency list
    // soak counters
    int inSeasonSignings = 0, tryoutsRun = 0, tryoutsHurt = 0, tryoutsCalm = 0, tryoutTeamWeeksHurt = 0, tryoutTeamWeeksCalm = 0;
    int rustAtSignN = 0, rustAfterN = 0;
    double rustAtSignSum = 0, rustAfterSum = 0;
    int shortSigned = 0, shortPromoted = 0, shortFromList = 0;
    int unsignedRetired = 0, unsignedRetired31 = 0;
    int futuresSigned = 0, futuresFromPool = 0, futuresTeams = 0;
    int offseasonFloorSignings = 0; // London fix (soak)
    // roster cover (Rob 2026-12-08; soak counters, running totals; dressed: actives a regular-season team-game -> count)
    int coverTeamGames = 0, coverElevations = 0, coverPromoted = 0, coverSigned = 0, coverReleased = 0, coverStashed = 0;
    int psRestocked = 0, campBodies = 0, campSwaps = 0, irPlacedInSeason = 0, heldWeeks = 0, heldPlayers = 0;
    std::map<int, int> dressed;
    // queue 20 nagging injuries, soak counters (games are spell lengths, injury day to healthy)
    int minorModInjuries = 0, nagRolled = 0, nagExtensions = 0, nagAggravated = 0, nagSpellsPlayed = 0, nagSpellsRested = 0, minorModSpells = 0;
    double nagGamesPlayed = 0, nagGamesRested = 0, nagStartPlayed = 0, nagStartRested = 0, longestMinorModSpell = 0;
    // #62 Part D (soak): teams under 10 % playoff odds on deadline day, and how many of them sold
    int deadlineLongShots = 0, deadlineLongShotSellers = 0;
    // #80 team direction (soak)
    int directionChangesMade = 0, directionFlipFlops = 0;
    // #82 injured-list choices (injured_list.h), soak counters
    int irPlacements = 0, irPlacementsTrueShort = 0, irBlockedShort = 0, irDesignationsMade = 0, irWindowsExpired = 0, irActivations = 0, campListPlacements = 0;
    int threeTeamSearchSalary = 0, threeTeamSearchAsset = 0; // soak: AI searches that found a deal, by reason
    int nextOfferId = 0;
    std::string userTeam;
    bool depthGameDay = false;
    int morningDay = -1; // the game-day morning (the doctor's report, the practice week, elevations) ran today (Rob 2026-12-08) // a game day's charts are up (depth.h GameDayCharts): your chart's holes are covered for the game
    // #40 A11 the delegated GM's limits per team (deals beyond come to you)
    struct DelegationLimits {
        bool on = true;
        Money maxGuarantee = 0;      // a deal guaranteeing more needs your approval (0 = no limit)
        bool firstRoundPicks = true; // trading away a first-round pick needs your approval
    };
    std::map<std::string, DelegationLimits> delegationLimits;
    // #40 A8 the share of each team's undrafted bonus budget used, by season
    std::map<int, std::map<std::string, double>> udfaBudgetUsed;
    std::map<std::string, std::pair<int, int>> faVisitCount;
    std::map<std::string, int> agentRelation;   // pre-#42 (agent|team -2..+2); read only to migrate
    // #42 agents as people
    std::vector<Agent> agents;
    std::map<std::string, std::string> agentOf;            // player id -> agent id
    std::map<std::string, Tie> ties;                       // #5: every relationship, "from|to" (agent|GM is one, P19)
    std::map<std::string, PairGames> pairGames;            // #87 A1: starts together, "a|b" (a < b)
    std::vector<TalkRecord> oneOnOnes;                      // #88: one-on-ones (two seasons)
    std::vector<MeetingRecord> meetings;                    // #88: team meetings
    std::map<std::string, double> soakTalks;                // #88 soak: talks by approach and outcome (running)
    std::map<std::string, double> soakEsc;                  // #6 soak: good events, breaks, ultimatums, answers (running)
    int soakTalkCursor = 0;
    std::size_t relationsLogCursor = 0;                     // #5: the transaction log read for relationship reasons
    std::map<std::string, int> fightCoolOff;                // #5 A5: "a|b" -> the day of their last fight
    std::map<std::string, int> settlementUntil;             // #5 A4: "team|player" -> no re-signing before this day
    int practiceFights = 0, fightEscalations = 0;           // #5 soak (running totals)
    std::map<std::string, int> agentDealings;              // "agent|team" -> talks and deals done (A7 fog)
    // #65 agency business (agency.h)
    std::vector<Agency> agencies;                          // every agency, folded ones kept (their history)
    std::vector<ClientMove> clientMoves;                   // every client gained or lost, with the reason
    std::map<std::string, AgentNotice> agentNotice;        // player -> his switch in its notice period
    std::map<std::string, int> agentSince;                 // player -> the day he joined his agent (absent: before the league began)
    std::map<std::string, std::string> statementDue;       // player -> the new agent whose first deal for him is still to come (A2)
    std::map<std::string, double> agentGrudges;            // "agent|rival" -> a grudge from a poached client (A3; fades)
    std::vector<BundleOffer> bundles;                      // A5 package offers (this league year and last)
    int nextBundleId = 1;
    std::map<std::string, double> bundleFactor;            // "team|player" -> his offers from the team valued x this while a package stands
    std::set<std::string> bundleTried;                     // "agent|team|star|other|season": a pair rolled once a window
    std::vector<PoachPitch> poachPitches;                  // A6: rival pitches a team heard of (two seasons)
    std::map<int, std::string> dealAgent;                  // #72 deal id -> the agent who did it (track records)
    std::size_t agencyDealCursor = 0;
    std::map<int, std::map<std::string, double>> agencySoak; // season -> counter (switches, bundles, recruits ...)
    std::map<std::string, std::vector<double>> agencyStatementInfl; // soak: statement-deal opening inflation by style
    std::vector<ShoppingRow> shopping;                     // the Shopping to-do rows (kept 30 days)
    std::vector<DealRecord> deals;                         // #72 every graded deal
    int nextDealId = 1;
    // #12 roster management
    struct DepthTodo { int day = 0; std::string team, chart, text; };
    std::vector<DepthTodo> depthTodos;                     // a trigger waiting for you (it would bench a promised starter)
    std::map<int, std::map<std::string, int>> depthAutoChanges; // season -> team -> Auto starter changes with the incumbent available
    std::set<std::string> clinched;                        // teams whose seed can't change (the clinched trigger)
    struct WaiverFlag { int day = 0; std::string team, playerId, why; };
    std::vector<WaiverFlag> waiverFlags;                   // #12 daily waivers: scout flags (a stop for the user's team)
    std::map<std::string, int> waiverMuteUntil;            // team -> don't stop for waiver players until this day
    // #54 Plan mode (plan_mode.h)
    struct PlanMove {
        std::string kind;              // keep | extend | rework | restructure | cut | june1_cut | trade_away | let_walk | tag |
                                       // sign | trade_for | claim | draft
        std::string playerId;
        std::string otherTeam;         // trades: the partner
        std::vector<std::string> givePlayers, getPlayers, givePicks, getPicks; // trades: the whole deal (the line's player included)
        int years = 0;                 // extend / sign
        Money apy = 0, bonus = 0;      // extend / sign; rework: apy = the raise, bonus = added guarantee
        Money amount = 0;              // restructure: the base converted; rework: a pay cut a year (#40, needs his yes)
        int voidYears = 0;
        std::string tagKind = "franchise";
        std::string who = "me";        // me | delegate
        int day = -1;                  // the day it happens (-1: as soon as it's made real)
        bool staffTerms = false;       // the terms are the staff's estimate (not set by you)
    };
    struct Plan { std::string team, name; std::vector<PlanMove> moves; int savedDay = 0; };
    struct PlanTodo { int day = 0, due = 0; std::string team; PlanMove move; std::string text; bool isDue = false; };
    struct PlanReport { int day = 0; std::string team, playerId, kind, who, result, why; };
    std::map<std::string, Plan> plans;                     // team -> the current plan
    std::map<std::string, std::vector<Plan>> savedPlans;   // team -> named alternatives
    std::set<std::string> planMode;                        // teams with Plan mode on
    std::vector<PlanTodo> planTodos;                       // Me lines queued as deals; dated Delegate lines waiting
    std::vector<PlanReport> planReports;                   // the delegated GM's reports (kept 60 days)
    // soak (#54 checks): plan vs reality, comp-pick forecast, delegated lines
    int planChecks = 0, planCapMismatch = 0;
    Money planCapDiffMax = 0;
    int planDelegated = 0, planDelegatedOverLimit = 0, planDelegatedNoReason = 0;
    std::map<int, std::map<std::string, std::vector<std::string>>> compForecast; // season -> team -> forecast rounds "id|round"
    int compForecastPicks = 0, compForecastHits = 0, compAwarded = 0;
    // soak diagnostic (#44 character risk, Rob 2026-11-23): risk picks (professionalism 7 or less) by round band
    // (early = rounds 1-2), with the drafting staff's character read and the penalty it gave
    std::map<std::string, double> charDiag;
    // #58 poaching and roster games (roster_games.h)
    struct PoachOffer {
        int id = 0, day = 0, decideDay = 0;
        std::string team, from, playerId; // the poaching team, his team
        std::string answer;               // promote | raise | let_go ("" while your window is open)
        std::string staffPick, staffWhy;
        bool userTodo = false;            // your team's to-do item
    };
    std::vector<PoachOffer> poachOffers;
    int nextPoachId = 0;
    std::map<std::string, std::string> stashes; // A2: player cut to stash -> the team hoping to bring him back
    // soak (#58 checks), running totals
    int poachOffersMade = 0, poachKept = 0, poachKeptPromoted = 0, poachKeptRaised = 0, poachTaken = 0;
    int stashCount = 0, stashReturned = 0, stashLost = 0, stashClaimed = 0, blockClaims = 0, blockClaimsWasted = 0;
    // #125 soak: responses rolled, hot GMs a regular-season day (sum, days, most at once), team-seasons and those with
    // no first- or second-round pick, and each hot GM's season
    std::map<std::string, int> hotSeatRolls;
    long long hotSeatTeamDays = 0;
    int hotSeatDays = 0, hotSeatMax = 0, hotSeatTeamSeasons = 0, hotSeatStripped = 0;
    std::vector<HotSeatRecord> hotSeatLog;
    int cutdownClaims = 0, cutdownClaimsTopNeed = 0;
    std::map<std::string, std::vector<double>> agentInflation; // soak: opening inflation by style
    int agentLeaks = 0, agentLeaksAccurate = 0, agentLeaksHonest = 0, agentLeaksHonestAccurate = 0; // soak
    int nextAgentId = 1;
    // free agency (MG21)
    Json faData;
    std::vector<FaOffer> faOffers;
    std::vector<OfferSheet> offerSheets;
    std::vector<FaSigning> faLog;
    // AV4 (#9 section 7): this league year's market factors (position|tier -> M from the pre-pass), each free agent's
    // moving ask (x his opening ask), each AI team's free-agency budget and spend (cap dollars), for the season set
    int faMarketSeason = 0;
    std::map<std::string, double> faMarket;
    std::map<std::string, double> faAsk;
    std::map<std::string, Money> faBudget, faSpent;
    std::map<std::string, int> faAskTrend; // -1 falling (no serious offer), 0 holding, +1 rising (several teams)
    // MG24M: veterans 30+ in free agency at its opening (anchor as a share of market value) and the stars who
    // reached it (season -> reached / tagged / extended, overall 85+)
    struct VetFa { int season = 0; std::string playerId; int age = 0; double anchorShare = 0; };
    std::vector<VetFa> vetFa;
    std::map<int, std::array<int, 3>> starFa;
    struct StarFa { std::string id; int age = 0, day = 0; };
    std::map<int, std::vector<StarFa>> starFaIds; // #185: the 85+ free agents at the opening, to split where they went
    std::map<int, Json> tierHistory; // MG24M: draft year -> tier -> {truth, public, teams{}} as seen on draft day
    // #38 the public board: each class's refreshes (draft year -> monthly and event snapshots), real shocks (player ->
    // shock), each team's marks on its director's board, the soak's draft-day gap check (draft year -> json)
    std::map<int, std::vector<ConsensusSnap>> consensusSnaps;
    std::map<std::string, ConsensusShock> consensusShocks;
    std::map<std::string, BoardMarks> boardMarks;
    std::map<int, Json> consensusChecks;
    // #109: mock drafts (draft year -> every outlet's mocks, oldest first), each team's needs and settled positions
    // before the draft (draft year -> json), the draft report (draft year -> json)
    std::map<int, std::vector<MockDraft>> mocks;
    std::map<int, Json> draftPre, draftReports;
    // #76 draft grades and hindsight; #111 the scouts' reads and the season-end reviews
    std::vector<PickGrade> pickGrades;
    std::vector<ClassGrade> classGrades;
    std::map<int, std::vector<std::string>> redrafts; // draft year -> player ids by 3-year value (after the lock)
    std::vector<ScoutRead> scoutReads;
    std::vector<ScoutReview> scoutReviews;
    std::map<int, Json> scoutReviewStats;               // season -> soak counters (#111)
    // long-run health (MG23): one snapshot per season at week 1, every retirement, daily invariant results
    Json seasonSnapshots = Json::array();
    Json lastPracticeSummary;          // #22 / #32: the last finished season's practice and health summary (soak)
    std::vector<RetirementRecord> retirements;
    int lastSnapshotDay = -1;
    long long invariantDays = 0, invariantViolations = 0;
    std::vector<std::string> invariantSamples; // the first few violations, dated
    // talent flow (MG24T): each rostered player's development parts since the last snapshot
    // (natural, invested, soft-ceiling, decline, cliff) and the rosters at the last snapshot (id -> overall)
    std::map<std::string, std::array<double, 5>> devParts;
    std::map<std::string, int> lastSnapRoster;
    // Answers (Rob's soak check): every waiver claim and every player traded for: the acquiring team's read (at its
    // quantile) and the truth that day, by the GM's aggressive scale
    struct Acquisition {
        int season = 0;
        std::string team, playerId, kind; // kind: claim | trade
        int aggressive = 10;
        double read = 0, centre = 0, truth = 0;
    };
    std::vector<Acquisition> acquisitions;
    std::vector<PreseasonGame> preseason; // this season's preseason games (Rob 2026-12-07; preseason.h)
    int preseasonBookedSeason = -1;       // the season the head coaches booked (the Preseason plan closed)
    int preseasonSeason = -1;
    std::map<int, Json> fogReports;                         // FS10 (#25, #36): draft-day coverage, bands at weeks 4 / 9 / season end, the reopen
    std::map<int, Json> classReports;                       // progression soak (#2 section 8): each class at its draft
    std::map<std::string, std::set<std::string>> outliers;  // progression soak (#2 section 5): kind -> players seen
    std::map<std::string, std::string> windowTeam; // pending free agent -> his team during the negotiating window
    std::map<std::string, std::string> june1Rights; // unsigned tendered UFA -> the team holding his rights
    // trades (MG22)
    Json tradeData;
    Json positionMoves; // MG22A: data/ai/position_moves.json
    Json valuationData; // #9 / #11 section 1 (AV1): data/ai/valuation.json
    Json structureData; // #45: data/contracts/structure.json
    Json practiceData;  // MG25: data/practice/practice.json
    Json healthData, traitData, facilityData; // MG26
    Json moodData;                    // MG27
    Json roomData;                    // MG28
    Json cultureData;                 // MG29
    DisciplineState discipline;       // #107 the code of conduct, its cases, benchings and history
    std::map<std::string, double> rivalries; // MG29: "A|B" (sorted) -> intensity 0-100
    std::size_t rivalryLogCursor = 0;
    // MG31
    Json ownerData;
    Json ladders;      // #24 the word ladders (data/display/ladders.json; ladders.h)
    Json businessData; // MG32
    std::vector<FiringRecord> firings;
    // MG30 storyteller and news
    Json storyData;
    std::vector<StoryEvent> stories;
    std::vector<NewsItem> news;
    std::vector<PressConference> pressers;
    std::vector<WeekRecap> recaps;
    std::vector<std::string> cast;
    std::vector<Rumour> rumours;         // AV8
    SocialState social;                  // #56 posts, #121 fans' voice, #122 community work
    FollowState follow;                  // #101 your follows and their alerts (follow.h)
    TradeHistoryState tradeHistory;      // #86 trades judged in hindsight, burned GMs (tx_history.h)
    NewsPrefs newsPrefs;                 // #118 your news filters and headline muting (news_filters.h)
    std::vector<PowerWeek> powerRankings; // AV8
    OddsState odds;                       // #126 the book's lines, futures and rating (odds.h); nothing reads it back
    Json reasonData;                      // AV8: data/ai/reasons.json
    Json avStats = Json::object();        // AV9: the #9 / #10 soak records, per season (av_soak.h)
    std::map<std::string, int> boothSaid; // #110 C8: the commentary booth's season memory, "player|topic" -> the season it was said
    std::map<std::string, int> lastMajorDay;
    std::size_t storyLogCursor = 0, newsLogCursor = 0;
    std::size_t moodLogCursor = 0;    // MG27: transactions already read for mood
    std::vector<TradeRecord> trades; // draft year -> what media / scouts said before the draft
    // AV3 (#9 section 10.3): proposals already answered (key -> first day, times sent, the answer) and calls a GM
    // won't take ("team|caller" -> until day)
    struct TradeMemory { int day = 0, count = 0; bool accept = false; double give = 0, get = 0; std::string why, reason; };
    std::map<std::string, TradeMemory> tradeMemory;
    std::map<std::string, int> callsBlockedUntil;
    std::map<std::string, std::vector<BoardEntry>> boardCache; // team ("" = consensus) -> board, for boardCacheYear
    // FS2 knowledge layer (#25, #36; knowledge.h): team -> player -> what that team knows (three track %s, notes found)
    std::map<std::string, std::map<std::string, Known>> know;
    std::set<std::string> allStars;   // #36: this class's all-star week attendees (their scout weeks x 1 + allStarBoost)
    int allStarUntil = -1;
    int boardCacheYear = 0;
    int upcoming_draft_year() const;
    DevSettings dev;
    YearData yearData;
    LeagueYearDates year;   // the current league year
    int today = 0;
    std::map<std::string, PlayerFile> files;
    std::map<std::string, TeamFile> teams;
    std::vector<Transaction> log;
    SeasonResult season;    // this league year's season (schedule, results, standings, bracket)
    std::vector<SeasonResult> history;
    std::map<std::string, int> lastFinish;
    std::vector<std::string> lastDraftOrder; // worst first: the draft order from last season (waivers early on)
    PlaceholderModel placeholder;
    Tiebreakers tiebreakers;
    std::uint64_t seed;
    bool afterTradeDeadline = false;
    std::map<std::string, std::set<std::string>> waiverInterest; // waived player -> teams that want to claim him
    // Called when a team is awarded a claim (or must make room) at the roster limit: frees one spot for
    // `incoming` and returns true, or false to pass. Set by the roster AI.
    std::function<bool(World&, const std::string& team, const Player& incoming)> makeRoom;
    // ui-prototype hooks (empty = the plain AI league): an outside engine plays the league's games instead of the
    // placeholder results (the sim bridge, sim_bridge.h), and a gate sees every trade before it executes (a game
    // session holds offers to the user's team for him; false = not executed).
    std::function<std::vector<ScoreLine>(World&, const std::vector<GameRequest>&)> gameEngine;
    std::function<bool(World&, const TradeProposal&)> tradeGate;
    // ui-prototype: the same gate for a three-team deal (checked once, before its legs run; false = not executed)
    std::function<bool(World&, const ThreeTeamDeal&)> threeTeamGate;
    // ui-prototype: a human's game plan over the staff's, once every team's plan and dials are set for the week
    std::function<void(World&, int week)> planHook;
    // ui-prototype: the live draft - asked before each pick run_draft_rounds would make; true stops the run there
    // (the rest of the range waits for the next call, or the day's own run)
    std::function<bool(World&, const DraftPick&)> draftStop;
    // ui-prototype: free-agent bidding - true = `team`'s own staff don't make or raise its offer to this player (the
    // human has taken that bid over). Only that team: other teams still bid.
    std::function<bool(const World&, const std::string& team, const std::string& playerId)> faOfferHold;
    // ui-prototype: roster cover (Rob 2026-12-09) - true = the move waits for the human (a to-do); false = the staff make it
    std::function<bool(World&, const CoverMove&)> coverGate;
    // #107 team discipline: a case on the human's team - "hold" = a decision card waits for him, "code" = apply the code
    // without asking, "" = the head coach decides (as for an AI club)
    std::function<std::string(World&, const DisciplineCase&)> disciplineGate;
    // M3 (Rob 2026-12-12, "every roster move yours"): true = `team`'s staff leave this area's roster moves to the human.
    // Areas: "contracts" (tags, extensions, front-loads, dead-weight cuts, options), "tags" (the public player tags),
    // "waivers", "practice_squad", "udfa", "cutdown" (the reserve lists at the cut-down; the cuts only past the limit),
    // "cover" (in-season fills of the 53 and short groups; the session's roster-cover delegation). Read through staff_hold().
    std::function<bool(const World&, const std::string& team, const std::string& area)> rosterHold;
    // staff_ask(): `fix` is the move as data (run_staff_op), for a move the engine won't make again on its own the same day
    std::function<void(const World&, const std::string& team, const std::string& area, const std::string& line, const std::string& fix)> staffAsk;
    // the staff pop-up: true = `team` took its staff's one-time fix for this area today (a weekly or one-off move runs again for it)
    std::function<bool(const World&, const std::string& team, const std::string& area)> staffFixed;
    // M3: the human's undrafted bids (prospect id -> signing bonus), entered into the scramble for his club
    std::map<std::string, Money> userUdfaBids;

    // --- lookups (the index is rebuilt whenever players are added or removed)
    Player* player(const std::string& id);
    const Player* player(const std::string& id) const;
    PlayerFile& file(const std::string& id);
    void reindex();
    std::vector<Player*> on_team(const std::string& teamId, Status s);
    std::vector<const Player*> on_team(const std::string& teamId, Status s) const;
    int count(const std::string& teamId, Status s) const;
    bool injured(const Player& p) const;
    double value(const Player& p, const std::string& byTeam) const; // roster value as a team reads it
    double cap_tightness(const std::string& team) const; // MG24T: 1 = no room .. minTight = plenty (cached per day)
    mutable std::map<std::string, std::pair<int, double>> roomCache;
    struct Top51Cache { int day = -1; std::size_t contracts = 0; std::vector<Money> hits; };
    mutable std::map<std::string, Top51Cache> top51Cache; // MG24M: release savings under the top-51 rule
    // MG24M class tiers: the generator reference (tier -> mean, sd) and the truth per class (cached per day)
    mutable std::map<std::string, std::pair<double, double>> tierRef;
    mutable std::map<int, std::pair<int, std::map<std::string, std::string>>> tierTruthCache;
    Rng rng(const std::string& purpose) const;                      // deterministic: seed + day + purpose

    // --- time
    std::string part() const { return year.part(today); }
    bool regular_or_playoffs() const;
    int current_week() const; // 1-based regular-season week of today's (or the next) game, 0 outside
    bool offseason_roster() const; // the 90-man phase (league year start to the cut-down)

    // Hooks later milestones plug in; each runs on its date. Kept in a list so order is fixed.
    std::vector<std::pair<std::string, std::function<void(World&)>>> dailyHooks;

    void log_tx(const std::string& team, const std::string& kind, const std::string& playerId, const std::string& detail = "", const std::string& other = "");

private:
    std::unordered_map<std::string, std::size_t> idx_;
};

// While one is alive on this thread, World::on_team (const) and World::count for that World answer from a list made once
// a team and status. Only for a stretch that reads the world and changes nothing it reads: the answers are the same.
struct RosterHold {
    explicit RosterHold(const World& w);
    ~RosterHold();
    RosterHold(const RosterHold&) = delete;
    RosterHold& operator=(const RosterHold&) = delete;
    bool owner;
};

// M3: true when the human runs this area of `team`'s roster moves (his staff leave it alone)
inline bool staff_hold(const World& w, const std::string& team, const char* area) { return w.rosterHold && w.rosterHold(w, team, area); }
// The staff pop-up (Rob 2026-12-12): a move the staff would make for a held club, described ("sign WR J. Smith"); the
// session raises a pop-up (fix once, delegate, or leave it to you). Call it where the move is skipped.
inline void staff_ask(const World& w, const std::string& team, const char* area, const std::string& line, const std::string& fix = "") { if (w.staffAsk) w.staffAsk(w, team, area, line, fix); }
// The staff pop-up: `team` took the one-time fix for `area` today (only the user's club can)
inline bool staff_fixed(const World& w, const std::string& team, const char* area) { return w.staffFixed && w.staffFixed(w, team, area); }

} // namespace fmgmt
