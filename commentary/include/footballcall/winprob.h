#pragma once

// Win probability, a stand-in (#110 C3; Rob 2026-11-29 answer 10) until #14's model is built: how big a moment is.
// The offense's expected points from field position plus the score margin, against the spread of points still to
// come (about 13 points over a full game, shrinking with the square root of the time left). Checked against AI-vs-AI
// games by `tune --booth N` (a team at 20% should win about 20% of the time).

namespace fcall {

// The chance the team with the ball wins: margin = its score less the other's; seconds_left in the game (regulation,
// or the overtime period); yardline from its own goal (1..99).
double win_prob(int margin, double seconds_left, int yardline);
// Seconds left in regulation from the quarter (1..4, 5+ overtime) and its clock.
double game_seconds_left(int quarter, double clock, int quarters = 4, double quarter_seconds = 900);

} // namespace fcall
