# Inferences: queue items 10–14 (#44, #42, #12, #74, #72)

_Management session, branch `mgmt/people-and-grades`. Every choice the brief and the proposals didn't settle, made
without stopping (brief: `mgmt-6b-followups.md`). Numbers are placeholders to tune. Gap check:
`mgmt-people-grades-gap-check.md`._

## #44 GM philosophy (milestone 2)
- **P1 Seeding weights.** Each scale = 10.5 + 3 × lean (capped at ±1.6) + N(0, 3), so the man and the noise carry
  about half each. Lean sources per scale are data (`philosophies.json` `seed.scales`), following A1's table: age,
  competitiveness, first-time GM and the owner's horizon for win now; background, age and coachability for analytics;
  loyalty and ego for ruthless; competitiveness, resilience and financial ambition for aggressive; background,
  resilience and win now for trades picks; background and the owner's spending for FA; aggressive and analytics for
  the draft lean.
- **P2 First-time GM.** No career record exists yet (#16), so "first-time" means younger than 46 (stand-in).
- **P3 The owner at league start.** Philosophies are seeded before the owners are (the owner needs the schedule), so
  the owner terms are neutral for the first GMs; they act for every later hire and through drift every season.
- **P4 Mentors.** 40 % of GMs came from another GM's front office (a stand-in for #67): at league start a GM seeded
  earlier in league order; at a hire, any GM in the league. Each scale, slider and scheme lean moves 40 % of the way
  to the mentor's. The mentor is exported.
- **P5 Sliders are centred.** After seeding, each GM's sliders are shifted so they average 0: they say what he values
  more or less than the rest. This keeps league-wide pay at #34's baseline by construction (the soak's "sliders cancel
  out" check) and makes the themes relative, as A2 reads them. Kept to ±2, as before; FB and ST have no slider.
- **P6 Money.** ±4 % a slider point (±8 % at the ends) on: the AI's price limit in every talk (`ai_extend`, so
  re-signing, core and room extensions, tag extensions and holdouts), its free-agent offers (the opening bid and the
  late market). The cap planner's own "dearer season" pricing is unchanged; the slider acts on what he agrees to pay.
- **P7 Scheme leans.** One lean per family (5 offence, 6 defence), N(0, 0.7); a strong lean (+2.5) toward one family on
  each side for 45 % of GMs (80 % for an ex-coach of that side), picked by the families' league weights; kept to ±3.
  Strongest lean ≥ 2 = his preference. The setup's first schemes and every new head coach's are picked with weight ×
  exp(0.8 × lean); scheme fit in #11's projection is weighted × (1 + 0.1 × his strongest lean).
- **P8 Head coach hires.** The only AI head-coach hire in the code is the one that comes with a GM firing (half the
  time); that hire re-picks the team's schemes toward the new GM's leans (#16's hiring formula isn't built). The soak
  counts hires where the GM has a strong preference and how many match it.
- **P9 Draft method.** The need bonus is the audit's need (AV7) × 2.2 × (0.5 + the GM's Y1 horizon weight), replacing
  need × 2.5 × win_now/10. Character risk: a prospect his character work reads at professionalism under 8 costs up to
  about 3.6 board points × the GM's intolerance (his professionalism, less half his ego, plus caution); unread
  prospects read as neutral (no cost from what he doesn't know). Small schools: old-school GMs mark small-school
  prospects down up to 0.6 points (analytics GMs trust the numbers). Production weight was already the analytics
  scale's (#9).
- **P10 Labels.** Eight scale labels (the six, plus Draft trader at draft lean ≤ 6 and Aggressive mover at ≥ 15) and
  five theme labels read from the sliders (a group set's mean at least 0.7–1.5 over the rest). A label's strength is
  how far past its thresholds he sits; the strongest two show. Thresholds were loosened a step from the old ones so
  "Balanced" lands near 20 % (old rules: about 40 % with seeded GMs).
- **P11 News.** A line per label rides on the move codes it fits (`reasons.json` `labelPhrases`): Patient builder at the
  deadline, Draft trader / Aggressive mover on pick swaps, Gambler and trenches builders on trade adds, All in and
  Moneyball on signings, Old guard and Quarterback first on extensions. A scale-end lean phrase wins when both apply.
- **P12 Drift.** Once a season after the owner's review, each push is a chance of one step (|push| × coachability
  share), so most GMs move by 0 and nobody moves more than 1 on a scale: results against expectation (expected = the
  season's roster strength rank, final = win share rank), a missed primary owner goal, the owner's pull on FA spending
  and win now, his bets (#72's hindsight, wired when #72 is built), age over 58. High ego halves the chance after a
  season worse than expected. Scheme leans move half a point toward the families his team runs (30 % × coachability a
  season). Sliders move half a point by his last three classes' top-three-round picks that became starters or busted.
  The analytics department push waits for #14 (no department exists).
- **P13 Your own GM (A6).** There is no user team headless (as #40's C53); the delegated GM already reads the team's
  GM philosophy, so nothing to build until the user team exists.
- **P14 Export.** The dev export's `philosophies` (league overview JSON) now carries the Philosophy tab: scales and
  their two-ended words, labels and summary, theme, sliders and price factors, scheme leans and preferences,
  background, mentor, drift history.

## #42 agents as people (milestone 3)
- **P15 Agents and agencies.** 120 agents: five big agencies (9, 8, 8, 7 and 6 agents) and 82 independents. Big-agency
  agents rate higher on average (Negotiation and Relationships mean 13 against 10). Names come from the player name
  lists; agency names are placeholders (#70).
- **P16 Clients.** At league start every player picks an agent, best players first: 80 % of stars (82+), 50 % of
  starters (70+) and 30 % of the rest go to a big agency, where better agents land more clients. **No cap (Rob
  2026-11-23):** an agent's chance of taking a new client is × 1 / (1 + clients / 15), so it falls smoothly as his list
  grows. New prospects pick at the combine (by their potential). Players never change agents (#65). (Superseded
  2026-12-11 by #65, rulebook 64: prospects are recruited by odds when they declare; players switch agents.)
- **P17 Style from personality.** A score from financial ambition (0.6), ego (0.3) and resilience (0.3); the bottom
  quarter of agents is quick, the top quarter tough; his place inside the band is his own point in the style's
  inflation band (±10 % of the band's width by talk). Hardliner: financial ambition and competitiveness 14+, media 13+.
- **P18 Pricing accuracy.** His read of his client's price is off by up to ±12 % × (20 − Negotiation)/19, fixed per
  client and season, plus a 12 % misread with chance (20 − consistency) × 0.6 %. It acts on the opening ask in talks and
  on the free agent's ask (so a weak agent's client can sit unsigned and fall into the late market, or come cheap).
  The player's own price and hidden floor are unchanged.
- **P19 Relationships.** Per agent and GM (person), −100..+100, seeded from both Relationships ratings ((GM − 10) × 3 +
  (agent − 10) × 2, tuned to 3.5 and 3); words Hostile (under −60), Wary, Neutral (−20..20), Good, Close (45+, tuned from 60). Events (data): fair offer
  +3, deal done +6, lowball −8, insult −18, promise kept +8 / broken −20, verbal honoured +4 / broken −25, role given +5
  / broken −12, trade granted +8, traded within 180 days of signing −10. Negative events × (1 + (agent ego − 10)/20);
  positive × (1 + (agent Relationships − 10)/20). A third fades each season. His clients on the team add 0.15 × their
  mood (scaled) to the read. A new GM starts fresh. "Cut just before a guarantee" and "leaking a negotiation" have no
  event yet (no code path to hang them on).
- **P20 Old −2..+2 reads.** Everything that read the old team-keyed −2..+2 (rounds, the considering list, visits, the
  interest word, the undrafted scramble) now reads the word's step (Hostile −2 … Close +2) of the new relationship.
  The old `agentRelation` map stays only as a pre-#42 field (nothing writes it).
- **P21 Opening ask.** Style band at his point + leverage, then × (1 + relationship term: Close −4 %, Good −2 %, Wary
  +3 %, Hostile +6 %) × (1 − 3 % × his mood on his own team (−1..+1) × loyalty/10 when happy) × his agent's price read.
  Patience: +1 round at resilience 15+, −1 at 5 or less.
- **P22 Free agency.** Shopping: each free-agent client is offered every few days (work ethic) to the teams with a need
  at his group and room for his price (2 + work ethic/4 teams, +2 for a big agency; the most need first, a Close
  agent's teams nudged up); a shopped player gets a 15 % boost on that team's target list for a week. Shopping rows
  are flagged when the team's scouts read him at or over its weakest player there. Considering list: an honest agent
  (professionalism 14+) shows one more team; a loose one (7 or less) adds a team with a need that hasn't bid, "in the
  mix". Verbals: −4 % fall-through per honesty step above the middle. Steering: ±2 % pull per relationship step (half
  for agents with loyalty under 12). Leaks: an agent with offers on the table leaks with chance media × 0.4 % a day;
  accurate with his honesty's chance, else the figure is inflated 20 %; a rumour with the source "agent".
- **P23 Holdouts and trade requests.** A tough agent lowers the financial-ambition bar for a holdout by a point, a
  hardliner by two; the player's own traits still decide. A hardliner's client asks for a trade two trait points
  sooner, and the agent goes public with chance 0.1 + 0.03 × (media − 10) (+0.3 hardliner): a log line and a rumour.
- **P24 Rookies.** A tough agent with a top-10 pick holds out 15 % of the time for 3–21 days (the contract is still
  signed at the slot; the delay is a camp holdout and a log line).
- **P25 Fog.** A team knows an agent's style, hardline reputation and honesty after three dealings with him, or at once
  when its GM's relationships rating is 15+. Public: name, agency, clients, notable deals.
- **P26 Careers.** Each season agents age; under 10 seasons in, Negotiation grows a point with chance learning/40;
  2 % retire a year (30 % from 66). A big agency's retiring agent hands his clients to his replacement there; an
  independent's clients pick again. 15 % of new agents are recently retired players (their name and personality).
- **P27 Export.** `franchise-agents.json`: every agent (agency, clients, our clients, notable deals, style / hardline /
  honesty once known, the relationship with the sample team's GM with reasons, dealings), the sample team's Shopping
  rows and every agent leak.

## #12 roster management (milestone 4)
- **P28 Pins replace overrides.** A pin is package, slot, rank (any of the three), player, Locked or Set, a length
  (until further notice, this game, a date, until a player returns) and "across packages" (the same role in every
  package). Old starter overrides migrate to rank-0 Set pins at the first rebuild.
- **P29 Waiting pins.** The chart the sim and snap shares read holds only available players (as before), so everyone
  below an unavailable pinned player moves up a number; his pin stays and puts him back when he's available. The
  roster export shows the chart in your order with the waiting player greyed in his spot and no number.
- **P30 Removal.** A pin ends (an FYI note on the chart and a log line) when he leaves the team, can't play the role,
  the package is no longer in the playbook, or its length runs out ("this game" after the next game day).
- **P31 Delegation.** "Delegated staff may overwrite Set pins" is one call (`delegated_overwrite`) for when the user
  team's delegation runs; AI teams have no pins.
- **P32 Saved charts and triggers.** Up to 12 a team, scopes team / offence / defence / special; triggers player out,
  game type and clinched, checked before each game; the first that fires (list order) applies; a player-out chart ends
  when he's back and the previous pins return. A trigger whose chart would bench a promised starter waits as a to-do.
  "Clinched" has no clinch detection yet (the trigger is stored; nothing sets it). "Up by 21+ in the 4th" is accepted
  and exported for the sim; the sim doesn't take a second chart yet (integration note).
- **P33 Hysteresis.** An Auto starter keeps the job unless a challenger's staff grade beats his by 2+ (ties to him), or
  he's unavailable; counted as an Auto change only when the incumbent was available, in each side's base package.
- **P34 Snap limits.** Full / 75 % / half / situational (25 %) per player: in snap shares the backup takes at least the
  rest. The sim doesn't read a per-player snap limit yet; management's snap shares (playing time, wear, development)
  do. AI teams set "75 %" for two games for a player back from three or more weeks out.
- **P35 Cut-down table.** The staff's keep ranking is the team's own value (as its AI cut-down); suggested cuts are the
  ranks past 53; bubble 46–60; claim chance = 3 × the share of other teams that value him over their weakest at his
  group (capped 95 %), as a likelihood word; dead money and saving of a release now. Staff minimums per group are data.
- **P36 Waivers.** Each day each team's scouts flag up to three new waiver players their read puts at or over the
  team's weakest at his group; for the user's team (none headless) a flag is a stop unless muted. Delegated claims
  are the AI's existing claim logic.
- **P37 Export.** `franchise-roster.json` for the sample team: tabs, the counter strip, the chart with pins and waiting
  pins, pins, saved charts, snap limits, notes, to-dos, the cut-down table and counts, and the waiver flags.

## #74 tendencies, management side (milestone 5)
- **P38 Scale.** Tendencies are 1–20 everywhere in management; the adapter converts with `fsim::tendency_100`. The fog
  reads 1–20 (its noise a fifth of the old); strong-tendency notes fire at 16+ or 5 and under.
- **P39 Seeding.** 10 + lean (capped ±5) + N(0, 3), with sources in data (traits, speed rating against his group,
  height and weight against his group, college scheme). Speed is his speed rating (the body measurable the model has;
  no 40 time exists). His college scheme is a stand-in for #68, rolled per player (pro 35 %, spread 20 %, air raid
  18 %, gap 15 %, zone 12 %). The archetype nudge (02 P8) is left out: the prospect type isn't a style. The generator
  still draws the old rolls (and drops them) so every other generated number stays the same.
- **P40 Against type.** A relevant tendency (per group, data) at least 6 from 10 + his lean.
- **P41 Drift.** Each off-season, per tendency: experience toward the disciplined end (0.3 to 26, 0.15 to 30, then
  0.03), his speed rating's change × 0.15 on scramble and bounce, coaching toward his schemes' wanted styles (up to
  0.5 × the blended Influence share × his coachability share × his buy-in; **Rob 2026-11-23:** Influence is a blend of
  head coach 40 %, his side's coordinator 40 % and his position coach 20 % (the holder of his group's coaching duty),
  a vacant role's share going to the others in proportion; buy-in is #87's, 1.0 until built (`player_buy_in`, the
  hook)), habit (the unit's mean dial × 0.15, up to 0.3),
  his personality (10 % of the gap to his current lean), injuries (a leg injury of 6+ games: scramble and bounce −1
  half the time; two head or rib injuries: seeks contact and over the middle −1 half the time), plus N(0, 0.15);
  capped ±1 and moved a whole step with that chance.
- **P42 Dials.** Each team's four unit dials are set before each game by its coordinators from the matchup: an
  underdog by 3+ strength points takes shots and gambles (+1, +2 past 8), a favourite plays it safe (−1) and protects
  the ball. Each player's effective tendency = own + dial × direction × coachability share × the game-plan duty
  holder's game-preparation share (0.4 at 1 to 1.0 at 20). Ego 15+ with coachability 7 or less **ignores the game
  plan** (plays his own way) a quarter of games (Rob 2026-11-23: "freelancing" is reserved for #87's buy-in effect,
  ignoring the play call). The sim's own `Team::plan` stays at 0.
- **P43 Style labels.** Read from the relevant tendencies only: per group a list of patterns (weights on tendency −
  10); the best above a threshold, else the group's default (QB "Pocket passer"). Names are placeholders (#70).
- **P44 Scout notes.** The fogged tendencies give a "Style: leans X" note once the football track reaches the mild
  tendency threshold; it can be wrong.
- **P45 Scheme fit.** Each scheme lists wanted directions; fit = mean of want × (his tendency as the team reads it −
  10)/10 over the wants relevant to his group, × 1.5 role-overall points in #11's projection. Other teams read his
  tendencies toward 10 by how little they've scouted him.
- **P46 Style stats and scoring.** League games still use placeholder results in management. A new tool,
  `tools/leaguesim`, plays a seeded league's first weeks through the adapter in fast mode, twice (tendencies at 10 and
  seeded) and writes `docs/tuning-tendencies-mgmt.txt`: scoring both ways, the against-type share and style stats by
  style. `record_style_lines` stores a played game's lines in each player's season style stats for when league games
  run through the sim.

## #72 contract grades (milestone 6)
- **P47 The grade.** log(value / cost) over the deal's seasons from now: value = market price at the grader's read of
  him, projected by an age curve (+1.5 a season to 24 … −3 after 31); cost = the cap hits. Letters by thresholds (A+
  at +0.30 … F under −0.50). Context: +0.06 for a contender (win share 60 %+) filling a need, +0.06 for a team with
  15 %+ room front-loading.
- **P48 Graders.** Staff: the team's own read (seen overall); its GM grades his own deals up 0.008 × (ego − 10). Media:
  public value (his overall blurred 30 % toward his position's rostered average), × 1.3 (the hot take), +0.06 for an
  85+ name. Fans: public value, +0.12 for an 85+ star, +0.04 for a contender. One media voice and one fan voice until
  #55 and fan types per deal exist.
- **P49 Hindsight.** Each season end: value = market price at his overall × games active share × role (snaps a game
  over 0.6, capped at 1), only while he's on the signing team; cost = his cap hit there plus any dead money he left it.
  Season grade from that season; the whole-deal grade from the sums; final when the deal's last season is played, or
  he's gone and his dead money is paid. An injury note when he missed a third of the season. An extension or rework
  locks the deal it replaces; a restructure is graded on its own and the deal goes on.
- **P50 Trades.** Graded for both sides: staff by the trade's own valuation (value in against out), media and fans by
  public value (fans add stars coming in); hindsight follows the players in and out for three seasons (picks count at
  the trade only).
- **P51 Feeds.** GM bets (#44 drift): each GM's final grades on big deals (top 20 at the position) and trades over the
  last three seasons against his staff's signing grades. News: the media's grade on a top-5 signing; "a bargain" or
  "turned sour" when a top-10 deal's running grade moves four steps from the staff's. Fans: a top-5 signing's fan
  grade moves confidence up to a point. Mood: a season worth 1.6× his cost adds "Underpaid". GM reputation and the job
  market (#16) read the record when built.
- **P52 Export.** `franchise-grades.json`: the sample team's deals, top-3 deals and all trades with their grades, the
  lists, records (biggest surplus, worst dead money, best undrafted), each GM's record, and the staff's grade of market
  offers to free agents.

## Tuning pass (milestone 7)
- **P53 Grades at signing** expect the usual missed games and role: value × 0.72 (expectedPlay), and a star's market
  price is the larger of his position's market and his comparables' anchor (#45 A11), at signing and in hindsight.
  Media hot take 1.15 (was 1.3), big name +0.04.
- **P54 Hysteresis** 2.5 points (was 2): Auto starter changes were 3.1 a team a season against ≤ 3.
- **P55 Agents:** relationship seeds (GM − 10) × 3.5 + (agent − 10) × 3, a deal without drama +8, Close from 45;
  hardliner at financial ambition and competitiveness 13+, media 12+; a hardliner lowers the holdout bar 3 points.
- **P56 GMs:** lean 3.5 and noise 3.2 points (was 3 and 3); a head coach's schemes pick with exp(1.2 × lean); results
  push 1.8; character risk from professionalism under 9, up to 3 × 3 points × intolerance; labels: Gambler at
  trades picks 11+, Ruthless 14+, Aggressive mover 16+. The soak's label-change row now reads the latest drift (it ran
  after the snapshot and always read 0).
- **P57 Tendencies:** the roll is N(0, 3.5) (was 3) for about one player in four against type.

## Rob's calls on the watch rows (2026-11-23)
- **Big deals ending C+ or worse** (about 85-90 %): fine for now. The grading stays as built and the row stays on watch;
  the placeholder target (20-60 %) is the likely problem.
- **Free-agent signings at or near the minimum** (17-19 % vs 25-35 %): open item, not a failure of this work. No more
  agent tuning for it; it goes to the free-agent market fix as its own look at the bottom of the market (who is
  available, how roster-fill signings price).
- **Strict GMs and character-risk picks** (0.78 at 20 seasons, 1.03 at 10): to review later. What a GM sees is his
  staff's character read, pulled to neutral by how little they know. At the draft that is about 55 % for round 1 and
  7 % for day 3, so a day-3 prospect at professionalism 3 reads about 9.5 and the penalty (from below 9) never applies;
  in round 1 a prospect at 7 costs a strict GM about 1 point and a loose GM about half that, small next to talent.
  Fog is the main limit, the penalty size second; the risk flag (professionalism 7 or less) is set often enough.
  Options when it comes back: deeper character scouting for teams that want it, or a penalty that also counts how
  little is known.
- **Hardline agents' holdouts** (4.6 x their share at 10 seasons, 0 at 20 where holdouts are rare): to review later in
  play. No change now.
