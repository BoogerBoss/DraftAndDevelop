#pragma once

// The knowledge layer (#25, #36; FS2-FS8): what each team knows about each player, stored and updated week by week.
// Three tracks per team per player (football, character, medical: World::know), each the higher of the public floor
// (what every team gets free from TV, stats, the combine and the media) and that team's own work; own players start at
// what you had on them when they joined and reach 100 after a year with you. Your own players' current ratings carry a
// seasonal band (#25 section 2, reports.h / health.h). Nothing here ever changes a true rating; AI decisions read these
// beliefs, never the truth. Settings: fog.json `tracks` and `seasonalBands`.

#include <array>
#include <map>
#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

// The public floor of a track for this player (#25 section 4, #36 section 4).
double public_floor(const World& w, const Player& p, int track);
// Is he on this team (roster, practice squad or a reserve list)?
bool on_team(const Player& p, const std::string& team);
// A team's % on a track: own players their own work; everyone else the higher of the floor and the team's work;
// medical stops at the cap without the team's own physical or a visit's exam.
double known_pct(const World& w, const std::string& team, const Player& p, int track);
const Known* known_of(const World& w, const std::string& team, const std::string& playerId);
Known& known(World& w, const std::string& team, const std::string& playerId);
// Adds % on each track on top of what the team has (at least the floor); never past 100.
void knowledge_gain(World& w, const std::string& team, const Player& p, const std::array<double, 3>& gain, const std::string& scoutId = "");
// He joined a team (signed, drafted, traded, claimed): its % start at the higher of the floor and its own work, the
// physical gives medical 100, and the band its scouts had on him is kept for his first opening (#25 section 2).
void knowledge_join(World& w, const std::string& team, const Player& p);
// Daily: catches every join since yesterday (whatever moved him).
void knowledge_daily(World& w);
// The start of a franchise: own players a year or more with their team are fully known (100 / 100 / 100).
void knowledge_init(World& w);
// The new league year (#36 section 4): players who aren't yours fall back (football -25, character -10, medical -25;
// more if he changed teams), never below the floor; retired players' files go.
void knowledge_new_league_year(World& w);
// Saves from before the three tracks: the old single % becomes the football %; character and medical start at their
// floors (own players' medical 100).
void migrate_knowledge(World& w, const std::map<std::string, std::map<std::string, int>>& oldPct);

// The weekly step (the development day): own players' football and character % rise (offseason programme, camp, the
// season by exposure; #36 section 3) and, in offseason programme weeks, their bands narrow at offseasonExposure (#25).
void knowledge_week(World& w);
// The camp-opening meeting and the exit interview: character + own.meeting for every own player (#36 section 3).
void knowledge_meeting(World& w);
// Which part of the league year today is: "programme" (offseason programme), "camp", "season" or "" (#36 own gains).
std::string knowledge_phase(const World& w);

// FS8: what a team believes a player's overall and overall potential are (#25, #36; AI decisions read this, never the
// truth). Own players: inside his seasonal band; everyone else: the truth plus an error that shrinks with the team's
// football % and its director's judging (the same error model as the scouting report), fixed for the league year.
// An empty team = the league's view (the truth).
struct Belief {
    double overall = 0, potential = 0;
    double overallSd = 0, potentialSd = 0; // how unsure the team is (0 = exact; its own players are read undiscounted)
};
Belief believed(const World& w, const std::string& team, const Player& p);
// M1 (fog on every screen): the overall and potential a screen shows the user (World::userTeam): his own club's
// players by their #25 season band (Rob 2026-12-12: the band's centre where one number is needed), the club's read of
// anyone else (believed, rounded); the truth with no user club.
int shown_overall(const World& w, const Player& p);
int shown_potential(const World& w, const Player& p);
// #25 "on screen": your own players' overall and overall potential as bands ("72-78"; one number once exact). The
// overall from his season band; the potential's width from #25's own-player widths around your read of it.
std::pair<int, int> own_overall_range(const World& w, const std::string& team, const Player& p);
std::pair<int, int> own_potential_range(const World& w, const std::string& team, const Player& p);
std::string range_text(std::pair<int, int> r);
// The text a screen shows the user: the band for his own players, shown_overall / shown_potential for others.
std::string shown_overall_text(const World& w, const Player& p);
std::string shown_potential_text(const World& w, const Player& p);
// M8 (fog): his development label as `team`'s staff read him: the room is their read of his potential less their read
// of his overall (shown_potential - shown_overall for the user's club), never the true gap. Empty team = the truth.
std::string read_development_label(const World& w, const std::string& team, const Player& p);
// The public's read of a player's overall (fans, the press: Rob 2026-12-12, fans and owners react to a read, never the
// truth): the truth plus an error at the public floor's football % read by an average judge, fixed for the league year.
// A club's owner reads through his own staff instead: believed(w, team, p).
double public_overall(const World& w, const Player& p);
// A star as the reader sees him (85+): the public's read (team empty) or that club's read.
bool seen_as_star(const World& w, const std::string& team, const Player& p);

// Answers (#9 section 3, Rob 2026-11-20): the quantile of its band a team reads a player at, set by its GM's
// aggressive <-> cautious scale (policy.json value.riskQuantile; cautious 1 .. balanced 10 .. aggressive 20). This is
// the AI's only discount for not knowing a player: a wide band is read lower; an exact read (own players) loses nothing.
double risk_quantile(const World& w, const std::string& team);
// The standard normal's inverse at q (0 < q < 1).
double normal_quantile(double q);
// The belief read at the team's quantile (overall and potential each at the quantile of its own spread).
Belief risk_read(const World& w, const std::string& team, const Player& p);

// Logs a waiver claim or a player traded for (before he moves): the team's read and the truth (Answers soak check).
void record_acquisition(World& w, const std::string& team, const Player& p, const std::string& kind);

// The consensus board rank of a prospect in the upcoming class (0 = not in it); cached per week.
int consensus_rank(const World& w, const std::string& playerId);

} // namespace fmgmt
