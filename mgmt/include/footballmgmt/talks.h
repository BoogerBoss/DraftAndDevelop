#pragma once

// #88 Talking to players and team meetings (group 7 G4; docs/design/proposals/88-talks-and-meetings.md; data
// locker/talks.json).
//
// One-on-ones are offered only when something changed (unhappy, a trade request, a promise met or at risk, benched,
// his contract year, a close friend gone). Six approaches (Reassure, Explain, Praise, Challenge, Promise, Ask what he
// wants), each shown as a line with a likelihood word from your staff's read (fogged, never across the middle). The
// outcome is odds: his personality and morale, his tie with the speaker, the speaker's Influence, whether your
// actions match. Words wear thin. Team meetings you call when something changed: five tones, leaders first, able to
// backfire. AI teams: the head coach does the same. Everything lands as morale reasons and #5 tie reasons.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct TalkOption {
    std::string approach, label, line, likelihood; // the line written for him; the staff's likelihood word
    double believed = 0;                            // the staff's read of the odds it lands (fogged)
};
// The options for an open talk (the talk screen), the staff's recommendation first.
std::vector<TalkOption> talk_options(const World& w, const std::string& team, const std::string& playerId, const std::string& situation);
// The true odds an approach lands / backfires (speaker: "you" or "coach").
std::pair<double, double> talk_odds(const World& w, const std::string& team, const std::string& playerId, const std::string& approach, const std::string& situation,
                                    const std::string& speaker);
// Talk to him: resolves the odds, applies the reasons, logs it; returns "land" | "nothing" | "backfire" (reply in *reply).
std::string talk(World& w, const std::string& team, const std::string& playerId, const std::string& approach, const std::string& speaker = "you",
                 std::string* reply = nullptr);
// After a game week: new situations become open talks; your team's old ones and every AI team's go to the head coach.
void talks_week(World& w, const std::string& team);

// B2 / B3 meetings
std::string leaders_stance(const World& w, const std::string& team); // on board | mixed | against
// Hold a team meeting (tone: rally | demand | calm | explain | praise); returns how many took it well / badly.
std::pair<int, int> team_meeting(World& w, const std::string& team, const std::string& tone, const std::string& why);
void meetings_week(World& w, const std::string& team); // when something changed: the head coach calls one (yours: offered)

// #7: did you tell him first (an Explain or Reassure that landed in the last 21 days)?
bool told_first(const World& w, const std::string& team, const std::string& playerId);

} // namespace fmgmt
