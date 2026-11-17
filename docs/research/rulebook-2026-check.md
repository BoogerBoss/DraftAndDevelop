# 2026 official rulebook check

_2026-11-17. Read the full 2026 Official Playing Rules (PDF kept locally in `docs/reference/official-rules-2026/`,
git-ignored, not committed — it's copyrighted) and compared every rule with `research/pro-rules/01–05`,
`pro-rules-review.md` and `design/01-league-and-world.md` (#20 Rule settings). Rules are paraphrased, never copied.
Refs are Rule-Section-Article. Parts 1–4 below are the detailed tables; this top section is the summary._

## Spot-checked against the text
Four surprising findings were re-read in the rulebook before writing this up:
- **10-second runoff** applies from the **two-minute warning**, not the last minute (4-7-1) — our docs are wrong.
- **Tripping is 15 yards** (12-2-14, personal foul) — our 01 doc says 10.
- **Replay-ordered ejection of an unflagged act still carries 15 yards** (19-2) — our 02 doc says no yardage.
- **Fair catch on kickoffs:** the definition (3-9) and Rule 6 fouls allow a fair catch on a free kick that hasn't
  hit the ground; our 01 doc said "not allowed on dynamic kickoffs". **Rob confirmed 2026-11-17: allowed; 01 and #20 updated.**

## Wrong in our docs (fix)
1. 10-second runoff window (above); also add runoffs after a replay reversal / picked-up flag (4-7-4) and illegal
   substitution (4-7-2), and "defensive time-saving foul in the last 40 s ends the half unless they have timeouts" (4-7-3).
2. Injury after the two-minute warning charges the injured team's own timeout first; excess timeout only if none (4-5-4).
3. Tripping 15 (12-2-14). DPI in the end zone: to the 1 only if the previous spot was outside the 2; otherwise half the distance.
4. Replay-ordered ejection = 15 yards (19-2). Replay-assist list wrongly includes illegal contact / ineligible downfield (15-9).
5. Regular-season OT: hard 10:00 cap, can end tied; "second team keeps the ball if time expires" is postseason only (16-1).
6. Kickoff out-of-bounds / short: 25 yards from the kick spot (30 on a safety kick), not a fixed 40 (6-2-4); kick-from-50 → 20
   rule covers touchbacks only (6-1-5).
7. Two-minute fumble rule: from the two-minute warning, on every try, fumbles by either team (8-7-6). 4th-down version offence only (8-7-5).
8. Enforcement method name: "three-and-one" (14-3-6). Automatic first down is default **on** for defensive fouls, with a fixed
   exception list (14-1-2); loss of down applies to 7 fouls, we list 2.
9. Ineligible downfield: our "pass must cross the line" condition isn't in the 2026 text (8-3-1).

## Missing, high priority (change sim outcomes often)
- **Penalty enforcement model:** basic spots per play type (run three-and-one, pass from previous spot, punt return
  post-possession fouls, fouls in end zone → safety/goal line), double and multiple fouls (one per team, 15 beats 5, clean hands
  on turnovers), dead-ball / between-downs fouls, fouls carried to the try or next kickoff, refusing points.
  Suggest the rulebook's ~60 foul codes as our penalty IDs.
- **Clock triggers:** restart on snap after fouls in protected windows and after offensive pre-snap fouls in Q4/OT;
  stop after every free kick and change-of-possession down; kickoff clock starts on legal touch; two-minute warning at the end of
  the down snapped before 2:00; play-clock reset table (40 / 25 / 30 / 10).
- **Catch / passer definitions:** catch sequence (control → feet → football act), throwing-motion rule for passer hits,
  simultaneous possession, impetus for safety vs touchback.
- **OT detail:** "chance to possess" counts only on kicks (onside recovery spends it), down plays out after a turnover,
  postseason toss / choice after period 2, end swaps.
- **Replay outcomes:** who gets the ball after a reversal, "clear and obvious", clock reset, runoff after reversal,
  time can be added never taken; challenge edge cases (no timeouts = 15 yards, timeout + lost challenge = 2 timeouts).
- **Punt return fouls:** receivers' fouls enforced from the end of the kick or the spot, whichever is worse (9-5-1).

## Missing, medium / low
Defensive matchup substitution hold (5-2-10); 2026 jersey-number ranges (5-1-2); reporting eligible / ineligible (5-3);
switching ends after Q1 and Q3 for wind (4-2-3); skipping a meaningless final-play try (4-8-2); onside alignment and
setup-zone counts (6-1-3/6); kickoff wedge and double-team ban (6-2-1); holding in your own end zone = safety, momentum
exception (11-5-1); FG takes ≤ 5 s on the clock; peel-back / crackback / blindside / below-waist blocks; full defenseless-player
list; roughing the holder; icing with an illegal timeout; clock-manipulation fouls; palpably unfair acts / awarded scores;
non-player conduct (Rule 13); emergencies (Rule 17). Details in the parts below.

## Sim side notes (for the sim session)
Today the sim has no penalty enforcement (only a holding flag), one 40 s play clock, a fixed 2:00 warning, kickoffs as an average
start spot, one 10-minute OT that always ends tied, and no challenge, replay, DQ, onside, fair catch or fumble-rule code.

---

## Rulebook gaps, part 1: 2026 rulebook Rules 1–5 vs our rules design

Source: `docs/reference/official-rules-2026/rulebook.txt`, lines 205–1802 (Rule 1 Field, 2 Ball, 3 Definitions,
4 Game Timing, 5 Players/Subs/Equipment). Compared with `docs/research/pro-rules/01–05`, `pro-rules-review.md` and
`design/01-league-and-world.md` (Rule settings #20). Rules are paraphrased. Refs are Rule-Section-Article.
"Sim:" notes are side notes from a grep of `E:/football/sim` (read only).

| Rule ref | What the rule says (own words, 1 line) | Our docs say | Gap type | Priority |
|---|---|---|---|---|
| **Clock: runoffs and conserving time** | | | | |
| 4-7-1 | Time-saving illegal acts (fouls that stop the clock in a dead-ball period, grounding, illegal forward pass, backward pass thrown OOB, spiking/throwing ball after the down, batting/kicking ball OOB) are banned **after the two-minute warning**, not just in the last minute. | 01 and 02 say the 10-s runoff applies "inside the last minute" / "final minute". | wrong | high |
| 4-7-1 Item 1 | Offence commits one of those acts with time in: 5 yards + 10 s off the clock, play clock set to **30**, game clock starts on the ready signal. Offence may spend a timeout instead (clock then starts on the snap). The defence may decline the yards, and that also declines the runoff (play clock 25, start on snap). | "10-second runoff rule"; 02 mentions timeout to avoid it. | vague | high |
| 4-7-1 Item 2 | Same acts by the **defence**: no runoff; play clock reset to 40, clock starts on the ready signal unless the offence chooses to start it on the snap. Defence can use a timeout instead of letting the clock start. | 02: "only the offence is ever charged a runoff". Rest not stated. | vague | med |
| 4-7-3 | In the last 40 s of a half, a defensive time-saving foul (or a defensive injury excess timeout) while time is in **ends the half**, unless the defence has timeouts left or the offence chooses to restart on the snap / keep playing. | Not in docs. | missing | med |
| 4-7-4 | After the two-minute warning, a replay reversal or a picked-up flag, where the correct call would have kept the clock running, means a mandatory 10-s runoff (play clock 30). Neither team can decline; either can use a timeout to stop it. | Not in docs. | missing | med |
| 4-7-2 | Illegal substitution while the ball is dead and time is in, after the two-minute warning: 5 yards **plus** a 10-s runoff. | Not in docs. | missing | low |
| 4-5-4 Notes 3, 4, 9 | Excess-timeout runoff applies only to the team in possession; a half can end on a runoff; never a runoff against the defence. | Partly (02). Half-ending-on-runoff not stated. | vague | med |
| **Clock: when it starts after a stoppage** | | | | |
| 4-3-2(a)(1) | Runner OOB: clock restarts on the ready signal, **except** after a change of possession (always on the snap), after the 1st-half two-minute warning, and in the last 5:00 of the 2nd half. | 01/review add the 2:00/5:00 windows; the change-of-possession exception is not mentioned. Sim: has `oob_stops_clock_q2/q4` windows only. | vague | high |
| 4-3-2(e) | After a foul stops the clock, the clock restarts as if no foul happened, **except** it starts on the snap after the 1st-half 2MW, inside the last 5:00 of the game, or for an **offensive pre-snap foul in the 4th quarter or regular-season OT** (stops offences milking the clock with false starts), or two delay-of-game fouls on one down. | Not in docs. | missing | high |
| 4-3-2(f) | A fumble or backward pass going OOB: clock restarts on the ready signal (no late-game exception). | Not in docs. | missing | low |
| 4-3-1 | On a free kick the clock starts only when the ball is legally touched in the field of play; not if the receivers down it in the end zone, the kickers recover first, or there is a fair catch. | Not in docs. | missing | med |
| 4-4(a), (i) | Clock stops at the end of every free-kick down and at the end of any down with a change of possession (plus incomplete pass, OOB, dead in end zone, foul). | Not explicit (only "accelerated clock" and OOB rule). | missing | high |
| 4-4(b) | Clock also stops when the kicking team recovers its punt beyond the line. | Not in docs. | missing | low |
| 4-3-2(b), 4-5-3 | Injury timeout before the 2MW: clock restarts as if the injury never happened (unless a team timeout is taken, then on the snap). | Not stated. | missing | low |
| **Two-minute warning and timeouts** | | | | |
| 3-41 | The two-minute warning happens at the **end of the last down snapped before 2:00** in Q2 and Q4, so the clock can run under 2:00 during that play. | 01/02: "automatic stoppage at 2:00". Sim: stops "at this time left". | wrong (detail) | med |
| 4-5-1 Item 1 | 3 timeouts per half; **2 per regular-season OT period**. A timeout may only be granted when the ball is dead. | Covered (02 has OT timeouts). | — | — |
| 4-5-1 Item 3 | Only one timeout per team per dead-ball period. A second one (or one after running out) that is granted = 5-yard delay of game and is charged; if by the offence with time in after the 2MW, the defence may add a 10-s runoff. Normally extra requests are just ignored. | 01: "extra timeouts after the third are charged as delay of game". | vague | med |
| 4-5-1 Item 4 | Defence calling a second or excess timeout to "ice" a kicker before a FG/try = 15-yard unsportsmanlike, timeout charged if granted. | Not in docs. | missing | med |
| 4-5-1 Item 2 | Team timeouts last 2 min (TV) or 30 s (second timeout in the same dead ball, or no TV break). | Not in docs. | missing | low (presentation) |
| **Injuries and the clock** | | | | |
| 4-5-4(a)(b) | After the 2MW, the injured player's team is **charged a team timeout** if it has any left; if it has none, it gets an excess timeout (first one: no yards, possible runoff; 2nd and later: 5 yards). Exempt if the injury came from an opponent's foul or happened on a down with a change of possession, TD, safety, made FG, free kick or try. | 02: "offensive injury with no timeouts → 10-s runoff". The timeout charge and the exemptions are missing. | wrong | high |
| 4-5-3, 4-5-4(c) | Injured player sits out one down unless either team calls a timeout, the injury came from an opponent's foul, or (before the 2MW) the period ends or the 2MW hits before the next snap. | 02: "sit out one down, unless a charged timeout keeps him in". | vague | med |
| 4-5-4 Note 5 | If both teams have an injury on the same down, timeouts are charged as normal but there's no yardage or runoff. | Covered (02). | — | — |
| **Play clock** | | | | |
| 4-6-1, 4-6-2 | 40 s from the end of the play; **25 s** after change of possession, team timeout, 2MW, end of period, penalty enforcement, free kicks, replay with <25 s left. | Covered (40/25) but "which one applies" is flagged as a TODO. Sim: one `play_clock = 40`. | vague | high |
| 4-6-3 | Reset matrix: an interrupted play clock resumes where it stopped, except: 25 after the list above; **40** after a reversal with no runoff, a picked-up flag, a defensive excess timeout or a defensive time-saving foul; **30** after any 10-s runoff; and a clock below 10 resets to 10. | Not in docs. | missing | med |
| 4-6-5 | Other delay of game: staying on a downed runner, slow unpile, defensive quick abrupt moves to draw a false start, spiking/throwing the ball after the down (except after a score), touching the ball to slow the spot. 5 yards. | Not in docs (only clock-based delay). | missing | low |
| **End of a period / untimed downs** | | | | |
| 4-8-2(a) | Accepted live-ball defensive foul on the last play: the **offence may choose** an untimed down. For Q1/Q3 the penalty just carries to the next period. | Review: "half can't end on an accepted defensive foul". Option and Q1/Q3 handling missing. | vague | med |
| 4-8-2(b) | Offensive foul on the last play: no extension and an offensive score doesn't count. The defence can still request an untimed down for some offensive fouls (kick touching, kick-catch interference, unfair act, some personal fouls before a turnover, kicking-team fouls before the receivers gain possession). | 02 covers "offensive foul cancels score". Exception list missing. | vague | low |
| 4-8-2(h) | A double foul on the last down of a half extends it by an untimed down, with exceptions (both dead-ball, 5-vs-15 with offence's major, "clean hands"). Never at the end of Q1/Q3. | Not in docs. | missing | low |
| 4-8-2(c) | A TD on the last play still gets its try, **except** in sudden-death OT or when the TD comes as Q4 time expires and the try can't change the result. | Not in docs. | missing | med (stats / presentation) |
| 4-8-2(d)(e)(f), (g) | A fair catch (or kick-catch interference) on the last play lets the receivers take an untimed fair-catch kick or scrimmage down. A safety from a foul on the last play counts; the safety kick happens only if the receivers want it. | Fair-catch kick is "Later" in 01. Not tied to the end of a period. | missing | low |
| 4-8-2 end | There can be more than one untimed down in a row. | Not stated. Sim: "untimed" only in a test file. | missing | med |
| **Start of game / halves** | | | | |
| 4-2-2 | Visitor calls the toss. Winner: receive/kick, choose goal, or **defer**. Loser picks first in the 2nd half (unless the winner deferred). Choices are final. | Covered as Missing in 02 (coin toss with defer). | — | — |
| 4-2-3 | Teams switch ends after Q1 and Q3, keeping down, distance and ball position. | Not stated. Matters for wind (design #13 weather). | missing | med |
| 4-1-2, 4-1-3 | 2-minute breaks between quarters; 13-minute halftime. | Not in docs. | missing | low (presentation, fatigue) |
| **Definitions that change outcomes** | | | | |
| 3-2-7 | Catch/possession: control, then both feet (or any body part except hands) down inbounds, then a football act **or enough time to do one**. "Surviving the ground" applies only if the player went down before he had that time. A player who would have landed inbounds but is carried out still gets the catch. Heel-toe in one step counts as one foot. | 01: "control + two feet + football move; must keep control going to the ground". Order, time option and carried-out rule missing. | vague | high |
| 3-2-7 (catch Notes) | Once a catch is complete in the field of play and the ball comes out before the player is down by contact = fumble (live). In the opponent's end zone it's a TD instead. | Not stated (the catch-or-incomplete boundary). | missing | high |
| 3-2-7 (simultaneous) | Simultaneous possession by two opponents goes to the team last in possession (on kicks: the receiving team). Control first + later joint control is not simultaneous. | Not in docs. | missing | med |
| 3-21-3 Item 1 | If a defender materially hits the passer after his throwing motion starts, it's a forward pass wherever it lands, and grounding doesn't apply. Hit before the motion starts = passer owns the direction (grounding can apply). | Not in docs. | missing | high |
| 3-21-3 Items 2–4 | Losing the ball while tucking it back or re-cocking = fumble. A fumble or muff that goes forward by accident stays a fumble; on purpose = forward pass / bat. | Not in docs (strip-sack vs incompletion). | missing | high |
| 3-21-4 | Backward pass = first touch at or behind the release yard line; a pass parallel to the line is backward (so a dropped "flat" lateral is a live ball). The snap counts as a backward pass. | 01: laterals live (behaviour). Parallel = backward not stated. | vague | med |
| 3-12-1 | Forward progress: the spot where the runner's (or an airborne receiver's) advance ended, even if he's pushed back. | 01 Missing (behaviour). | — (matches) | — |
| 3-16, 3-28, 3-37 | Safety vs touchback is decided by **impetus** (who sent the ball over the goal line). Defence creates new impetus only by muffing a ball at rest, batting a loose kick/fumble, or kicking it. An offensive foul in its own end zone, if enforced there, is a safety. | Not in docs. | missing | med |
| 3-20-1 to 3-20-5 | Touching a pylon doesn't put a player OOB, but a loose ball touching a pylon is OOB. A runner's OOB spot = forward point of the ball when it crosses the sideline. Re-entering inbounds needs both feet (or a body part, not hands) down. Inbounds spot = the hash on that yard line. | Not in docs. Sim reads hash. | missing | med |
| 3-8-3 | Line to gain is 10 yards from the series start, or the goal line if closer (goal-to-go). | Implicit in "yards to gain". | vague | low |
| 3-8-4 | A charged down is one not nullified by a penalty and without a change of possession. | Not stated; needed for down counting with penalties. | missing | low |
| 3-36-3 / 4-4(i) | Change of possession includes 4th-down failure and a missed FG (both stop the clock, 25-s play clock). | Not stated. | missing | med |
| **Formation and line of scrimmage** | | | | |
| 3-18-3 | Offensive linemen must face the defence's goal; non-snappers must have their helmet break the snapper's beltline plane. A defender within 1 yard of the neutral zone counts as on the line. | Not in docs (illegal formation covered as a penalty only). | missing | low |
| 3-42 | T-formation QB = player 1 yard or less behind the snapper; must wear an eligible number. | Not in docs. | missing | low |
| 3-17-7 Item 1 | Scrimmage-kick formation = a player 10+ yards deep (punt) or holder + kicker 7+ yards deep, with a kick obviously possible. Other rules (snapper protection, numbering exceptions) key off it. | Not in docs. | missing | low |
| 3-33, 3-25, 3-6 | Tight-end box (2 yds outside tackles, 5 yds each side, persists after the ball leaves); pocket area (tackle to tackle); close-line area (pocket + 3 yds downfield, ends when the ball leaves). These bound blocking and grounding rules. | 01: tackle-box exception for grounding only. | vague | low |
| **Players and substitution** | | | | |
| 5-1-1 | 12+ in the offensive formation for more than 3 s, or 12+ on defence when the snap is imminent: whistle, dead ball, 5 yards from the succeeding spot. 12 on the field at the snap: live ball, 5 yards from the previous spot. | 01: "too many men 5 yards". Live vs dead distinction missing. | vague | low |
| 5-1-2 (2026 numbers) | QB 0–19; K/P 0–49, 90–99; DB 0–49; RB/WR/TE 0–49, 80–89; OL 50–79; DL 50–79, 90–99; LB 0–59, 90–99. Eligible receivers and the T-QB must wear 0–49 or 80–89. Must be followed in the regular season and playoffs (duplicates allowed in preseason). | 02: "number ranges loosened; Later". | missing | med (roster gen, presentation, trick plays) |
| 5-3-1, 5-3-2 | Number-ineligible player may line up eligible (or eligible number as ineligible, inside the 5-man core) only by reporting each play to the referee. He may switch back after a timeout, end of quarter, 2MW, foul, review, TD, kick, change of possession or one snap out. Fail = 5 yards. | Not in docs. | missing | med (jumbo packages) |
| 5-2-10 | If the offence substitutes **before the 2MW**, the defence must be allowed to match; snapping to catch 12 men = replay down + warning, then 15-yard unsportsmanlike. After the 2MW no hold is given. On 4th-down punts the hold applies all game. | Not in docs. | missing | med (hurry-up AI) |
| 5-2-5, 5-2-8 | An offensive sub must reach inside the numbers (5 yds); a player who reaches the huddle must play a down; 12 in the huddle = 5 yards; leaving on the wrong side = 5 yards. | Not in docs. | missing | low |
| 5-2-11 | Fake substitutions to confuse the defence = 15-yard unsportsmanlike. | Not in docs. | missing | low |
| 5-2-7, 5-2-8(g) | Disqualified player leaves the field enclosure. If he returns: 15 yards. | 02 covers ejection = unavailable. | — | — |
| 5-3-3 | One radio-helmet player per side, cut at 15 s on the play clock or the snap; up to 3 radio helmets per unit; QB must report on entry. | 02 "green dot: Later". | — (matches) | low |
| **Field and ball (gameplay only)** | | | | |
| 1-1-1, 1-2-2 | Field 120 × 53⅓ yds; hashes **70 ft 9 in** from each sideline (18 ft 6 in apart = goalpost width). | 01: "narrow hashes in line with the goalposts". Exact value not stored. | vague | low |
| 1-3-1, 3-11-5 | Crossbar sits in the plane of the end line (10 ft high, 18 ft 6 in wide), so FG distance = line of scrimmage + 10 (end zone) + hold depth. | Not stated. | missing | low |
| 2-2 | On a wet field the offence's center may ask for a dry ball; the game clock doesn't stop for it. | Not in docs. | missing | low (weather flavour) |

### Confirmed correct (already in our docs)
- 4 × 15-minute quarters (4-1-1); 3 timeouts per half and **2 per regular-season OT period** (4-5-1 Item 1).
- 40-second play clock from the end of a play, 25 after administrative stoppages (4-6-1, 4-6-2) as base values.
- OOB clock restart with the 2:00 (1st half) and 5:00 (2nd half) protected windows (4-3-2(a)), also already in the sim.
- No runoff when both teams have an injury on the same play (4-5-4 Note 5); only the offence ever takes a runoff (Note 9).
- Coin toss: visitor calls; receive/kick, goal, or defer; loser chooses first in the 2nd half (4-2-2), as proposed in 02.
- Injured player sits out a down unless a team timeout is used (4-5-3), in outline.
- Forward progress spotting (3-12-1) and down by contact (3-2-7 Note 2) as sim behaviour.
- Defensive foul at 0:00 gives an untimed down; an offensive foul on the last play wipes out a score (4-8-2(a)(b)), in outline.
- Radio helmet: one per side, cut at 15 s (5-3-3); ejected = out of the game (5-2-7).
- Narrow pro hashes as a rule setting (1-2-2).

## Rulebook gaps, part 2: Rules 6–11 (2026 official rulebook vs our design)

Compared against `docs/research/pro-rules/01-on-field.md`, `02-game-operations.md`, `pro-rules-review.md` and
`design/01-league-and-world.md` (Rule settings #20). Rulebook source: `docs/reference/official-rules-2026/rulebook.txt`
lines 1803–3594. All rules paraphrased. "Ours" = what our docs say now.

| Rule ref | What the rule says (own words, 1 line) | Our docs say | Gap type | Priority |
|---|---|---|---|---|
| **Free kicks (Rule 6)** | | | | |
| 10-2-1; 6-3-1 Exc (b),(d); 10-2-2 Item 2 | A fair catch is defined for a free kick that hasn't hit the ground, and fair-catch fouls on free kicks are listed. So the 2026 book **allows fair catches on kickoffs**: dead at the spot, no return | "Not allowed on dynamic kickoffs"; Modern pro = fair catch off on kickoffs | **wrong** (verify against the casebook; the rule text clearly includes free kicks) | high |
| 6-2-4 Penalty | A kick out of bounds or short of the landing zone: receivers take it **25 yds from the spot of the kick** (30 yds on a safety kick), or at the out-of-bounds / landing spot if that's shorter | Fixed "short or OOB → 40" | **wrong/vague**: 40 is correct only for an unmoved kickoff from the 35. A safety kick OOB → kicking team's 50. A penalty-moved kick shifts it | high |
| 6-1-5 (last para) | A kickoff from the 50 that ends in a **touchback** → 20. Out of bounds is **not** covered here (still 25 yds from the kick spot) | "touchback or out-of-bounds from the 50 → 20" | **wrong** (OOB half) | low |
| 6-1-5 (a)–(d) | Touchback at **20** if the ball hit the ground/a player in the landing zone and is then downed in the end zone *or goes out the back*. Touchback at **35** if it reaches the end zone in the air and goes out the back, hits the goalpost, or lands there and is downed | 35 (in the air) / 20 (lands, rolls in, downed) | **vague**: add "out the back after a bounce → 20" and "hits the goalpost → 35" | med |
| 6-1-4 (d)(3); 7-2-1 (k) | A kick that first touches ground/player **short of the landing zone is dead at once** (no return) | Short → 40 | covered, but add the "dead at once" behaviour | low |
| 6-1-4 (a),(c),(d)(1),(e); 6-1-5 | A ball landing in the zone or end zone stays live and **must be returned or downed**. Kickers may recover only after it lands/is touched in the zone. **Kickers' recovery = dead, kickers' ball at that spot, no advance**. A ball at rest with nobody trying to get it → receivers at that spot. Simultaneous possession → receivers | "must be played (returned or downed)" | **missing**: the kicker-recovery and at-rest rules | med |
| 6-1-2; 6-1-3 (a) | Kicker at own 35 (20 on a safety kick). The other 10 stand at the **receivers' 40** on kickoffs **and** safety kicks, with ≥2 between the sideline and the numbers, ≥2 between the numbers and the hash, ≥2 inside the hashes. Feet planted. Kicker can't pass about the 50 until the ball lands | Spot and lines stored as data, no counts | **vague**: add the coverage-lane minimums, and note the safety-kick cover line is still the receivers' 40 | med |
| 6-1-3 (b) | Receivers: **≥9 in the 30–35 setup zone**. ≥5 on the 35 line (≥6 if 10+ in the zone), with ≥1 inside the hashes, ≥1 hash-to-numbers and ≥1 numbers-to-sideline per side. ≤4 off the line, ≤2 in each of the three lanes. ≥3 outside the hash on each side. Players outside the zone (≤2 returners) stay behind the 20 until the kick and behind the 30 until it lands | 5 on the line, ≤4 floaters, no overload | **vague**: add the ≥9 count, the 6-on-line case, the lane caps, and the returner 20/30 limits | med |
| 6-2-1 Item 2 (a),(c),(d) | Receivers may not start blocks until the ball lands/is touched in the zone. **Double-teams only by setup-zone players. Wedge (2+ shoulder to shoulder within 2 yds moving forward) is always illegal**: 15 yds | Not listed | **missing** (blocking-AI constraints + penalties) | med |
| 6-1-6 (a)–(k) | **Onside**: declared any time, before the play clock starts. Kickers on their 35 (20 on a safety kick), ≤5 on each side of the ball, ≥2+2 lane minimums per side, a holder is allowed. Receivers' line is 10 yds ahead, with **8–9 receivers in a 15-yd onside setup zone**. Kickers may touch it once it goes 10 yds or a receiver touches it. A recovery by kickers is dead (no advance) | "declared, traditional alignment, allowed when = any/trailing/…" | **vague**: alignment numbers and "kicker recovery is dead" | med |
| 6-1-6 (k) + Penalty; 7-2-1 (l) | An onside kick that goes **untouched past the onside setup zone** (25 yds past the kicker's line) is dead. **15-yd unsportsmanlike from the kickers' restraining line**, and the receivers get the ball | Not listed | **missing** | med |
| 6-2-5 Item 1 | Kickers touching an onside kick before 10 yds: 5 yds, or the receivers take it at that spot | Not listed | missing | low |
| 6-1-1 Note | Free-kick tee max 1 inch. A designated holder may be a 12th man on kickoff/safety kick. If the ball falls off the tee twice, they must use a holder | "tee allowed" flag proposed | covered (detail) | low |
| 6-3-1 | A kicking-team foul on a free kick when receivers keep the ball: receivers pick **replay from the previous spot, or add the yards to the end of the return**. A touchback counts its end spot as 20/35 | Generic enforcement gap | **missing** (free-kick enforcement option) | med |
| **Ball in play / dead ball (Rule 7)** | | | | |
| 7-2-1 (a),(d),(f),(s) | Dead when a contacted runner touches down with anything but hands/feet. Also dead on a slide/dive the instant he touches down, when a defender touches a downed runner, or when the **runner's helmet comes off** | Down by contact (covered) | **missing**: slide rule (QB scrambles) and helmet-off | low |
| 7-2-1 (c) | A QB kneel (or fake kneel) is dead at once | Kneel ends the play (02 doc) | covered | — |
| 7-2-1 (i) | A loose ball at rest, untouched: a kick goes to the receivers, anything else to the last team in possession. Behind a goal line it is placed at the 1 | Not listed | missing | low |
| 7-3-3 | An airborne catcher driven back by an opponent gets forward progress at the point of first contact after control | "forward progress" behaviour | vague | low |
| 7-4-2 Item 6; 7-4-6 | After the two-minute warning with the clock running, not being set for 1 sec counts as a **false start** (dead ball, so it triggers the 10-sec runoff) rather than an illegal shift | Not listed | **missing** (end-game clock) | med |
| 7-4-4 (c) | In the last 2:00 of a half, snapping while defenders are still in the neutral zone = **neutral zone infraction** (counters quick-snap tricks) | Not listed | missing | low |
| 7-5-1; 8-1-5 | ≥7 on the line, eligible ends. Eligible numbers 0–49 and 80–89, unless the player reports. All 11 become eligible after a defender or eligible receiver touches the ball | Not listed | missing (formation validation data) | low |
| **Passing (Rule 8)** | | | | |
| 8-1-3 (a)–(c), Notes 2,4,5,6 | Catch = control + both feet/body part in bounds + then an act common to the game **or control long enough to do one**. Must survive the ground if no such act. **Simultaneous catch → offense**. Held up and carried out before landing = catch. A toe-heel step counts as one foot | Catch strictness (football move / going to ground) | **vague**: add simultaneous-catch → offense and the force-out rule | med |
| 8-1-1 Item 1 (a)–(d) | If contact during the throwing motion affects the pass → still a pass, no grounding. Losing the ball while tucking or re-cocking = fumble ("tuck rule" is gone) | Not listed | **missing** (strip-sack resolution) | med |
| 8-1-2 Penalties | Illegal pass from beyond the line: LOD + 5 **from the spot of the pass**. A 2nd pass, or a pass after the ball returned behind the line: LOD + 5 **from the previous spot**. A pass after a change of possession: 5 yds, **no LOD** | Single "illegal pass: 5 + LOD from spot" | **vague** (3 variants) | low |
| 8-1-4 (c); 8-1-6 (c); 8-1-8 (b) | A receiver who went out of bounds (even if forced out legally) and comes back is **ineligible**. If he touches the pass first: illegal touching, **loss of down** (pass incomplete if he's still out). Forced out by a foul → still eligible | Not listed | missing | low |
| 8-2-1 Items 1–4 + Penalty | Grounding: the pass need not be incomplete. The outside-pocket exception needs the ball to land **at or beyond the line extended (OOB counts)**. Contact during the motion = no foul. A spike right after the snap is legal; a **delayed spike is illegal**. LOD + 10 from the previous spot, or the spot of the pass if worse; **safety if thrown from the end zone** | Strictness + tackle-box exception flag | covered; add the "delayed spike" and "contact" exceptions | low |
| 8-3-1 | Ineligible linemen may not be fully **>1 yd past the line before a legal forward pass is thrown**. The text does **not** require the pass to cross the line. Exceptions for blockers engaged within 1 yd. 5 yds from the previous spot | "on a forward pass that crosses the line" | **wrong** (crossing condition not in the 2026 text; verify) | med (RPO/screens) |
| 8-3-2; 8-5-4 | Offensive blocking >1 yd downfield **before** the pass (or near the target while it's in the air) = **OPI** (10 yds), separate from ineligible-downfield | Not listed | missing (screen-pass logic) | med |
| 8-4-2, 8-4-3, 8-4-7 | Illegal-contact and illegal-cut-block limits apply **only while the QB is in the pocket with the ball**, and end when he leaves it (holding still applies). Lifted vs punt formation. Illegal cut block on a receiver: 15 yds + auto 1st down | Illegal contact 5 + auto 1st | **vague**: pocket condition missing | med |
| 8-5-1, 8-5-3 (c),(f) | PI only applies >1 yd past the line and from the throw (DPI) or the snap (OPI) until the ball is touched. No PI on an **uncatchable** pass. Relaxed vs punt formation | PI spot foul | vague (uncatchable exemption) | med |
| 8-6-1 Exc (d),(e) | Defensive personal foul during a pass → from the previous spot or the dead-ball spot (better for the offence). **Carries to the try if the offence scores**. Offensive personal foul → from the dead-ball spot | Enforcement gap noted generally | vague | low |
| 8-7-2 + Penalty | **Backward pass out of bounds after the two-minute warning** (before a change of possession) = **loss of down + 5 yds** and counts as a time-saving act | Not listed | **missing** (end-game) | med |
| **Fumbles (Rule 8-7)** | | | | |
| 8-7-6 | **After the two-minute warning (either half) or on any try**, a fumble by **either team** may be advanced by opponents. Only the fumbler may recover and advance for his team. A teammate's recovery is dead at the **fumble spot, or the recovery spot if that is behind it** | "offensive fumble, last 2:00, back to the fumble spot" | **vague/wrong**: it covers defensive (return) fumbles, starts at the 2-min warning, applies on tries, and the recovery-spot-behind case is missing | high |
| 8-7-5 | 4th-down rule: same restriction, but for **Team A only** and only on a scrimmage play | Merged with the 2-min rule | vague | med |
| 8-7-3 Item 3 (b),(c),(d) | A forward fumble out of bounds → the spot of the fumble. On **4th down short of the line to gain, a fumble OOB gives Team B the ball** at the dead spot. A fumble from your own end zone forward and out of bounds in the field = **safety** | OOB spot logic only | **missing** (the 4th-down case and the end-zone safety case) | med |
| 8-7-3 Item 4 | A forward fumble out of the opponent's end zone → touchback. A fumble out of your **own** end zone (your impetus) → safety | Touchback part only | vague | low |
| 8-7-4 | Forward handoffs only to an eligible player behind the line. Other forward handoffs are fouls like illegal passes. A muffed handoff = a live fumble | Not listed | missing | low |
| **Scrimmage kicks (Rule 9)** | | | | |
| 9-1-2 | On punts and FGs, only the **end men (gunners) or eligible players >1 yd outside the end man** may go >1 yd downfield before the kick. Illegal: 5 yds | Not listed | **missing** (gunner logic, punt-coverage timing) | med |
| 9-1-3 Items 1–2 | Standard punt/FG formation: no defender within 1 yd of the line may be over the snapper's pads. On FG/try, ≤6 rushers on the line each side of the snapper. No pushing teammates into the line (15) | Long-snapper protection "Later" | vague | low |
| 9-1-4 (a),(e) | No blocks below the waist by the receivers on a kick down. Holding/illegal hands by either side on a punt that crosses the line = **10 yds** (not 5 for the defence) | Penalty table generic | missing | low |
| 9-2-2 + Notes 3,4 | First touching: the kickers' touch beyond the line is a **violation** (not a foul). The receivers may take the ball at that spot or at the dead spot, unless they foul. A kicker touching the goal line while touching the ball = touchback. A touch in the air beyond the goal line is spotted where the player left the field, never inside the 1 | "kicker touches first → receivers may take spot" | **vague**: no in-air downing rule (affects coffin-corner punt outcomes) | med |
| 9-3-1, 9-3-2 | Kickers may recover and **advance** a kick behind the line (blocked punt; series continues unless they reach the line to gain). Beyond the line, a kickers' recovery is dead. If the receivers touched it first → **kickers' 1st & 10 (TD if in the end zone)**; if not → receivers' ball at that spot | "muffed punt recovered by kickers is theirs" | **vague**: no blocked-punt advance, no end-zone TD | med |
| 9-4-1 (a),(e) | An untouched punt is **dead the moment it hits the end zone** (touchback). A punt touched by the receivers and then out of bounds → receivers' ball at the OOB spot | Punt TB at 20 | covered | — |
| 9-4-2, 9-4-3 | A kick hitting the receivers' goalpost → dead (touchback). A scrimmage kick hitting the **kickers'** goalpost → safety | Not listed | missing | low |
| 9-5-1 Exc (2),(4) | **Post-possession fouls**: a receiver foul on a punt that crosses the line (e.g. holding on the return) is enforced from the end of the kick or the spot of the foul, **whichever is worse for the receivers**. An end-zone foul counts as at the 20. A kicking-team foul with the receivers keeping the ball → replay, or add the yards to the end of the run | Enforcement gap noted generally | **missing** (very common on punt returns) | high |
| **Fair catch (Rule 10)** | | | | |
| 10-1-1 + Penalties | **Kick-catch interference** applies on punts and free kicks **with or without a signal** (the receiver has right of way): 15 yds from the spot. With a signal, a fair catch is awarded even if he doesn't catch it | KCI 15 covered | covered; add the "no signal needed" right of way | low |
| 10-2-2, 10-2-3 | A valid signal (one arm fully above the helmet, waved) while the ball is in the air. An **invalid signal**: ball dead when caught, 5 yds. A signaller muffs → he keeps protection until the ball lands. A ball caught after it bounced, or by a teammate who didn't signal → dead, not a fair catch. A signaller may not block. If the kickers touch it first, the receivers may advance | Fair catch → dead at the spot | **vague** (invalid signal, muff protection, kicker-touch exception) | low |
| 10-2-4; 11-4-3; 10-2-5 | **Fair-catch kick**: drop or place kick, **no tee**, from the catch spot (nearest hash if outside). Defence 10 yds away, onside-formation rules. Scores 3. If time expires on the fair-catch play, the half can be extended only by a fair-catch kick (or kick or snap if there was interference) | "Later" | vague (fine as Later; note the untimed-extension rule) | low |
| **Scoring (Rule 11)** | | | | |
| 11-3-1 | Try: one down, **no game clock**. Kick from the 15 or run/pass from the 2, **anywhere between the hashes**. The choice can be changed after a penalty or timeout | 15 / 2 covered | covered; add "spot anywhere between the hashes" | low |
| 11-3-2 (c),(d) | A safety-type result on a try = **1 point to the other team** (either side). A touchback = the try fails. No tee on try kicks | One-point safety "Later" | vague (needed by the try-resolution code anyway) | low |
| 11-3-3 Items 2–4, 7 | Try fouls: a defensive foul that prevents the try → yardage on the re-try **or the kickoff**. Defensive fouls (not DPI) on a successful try → enforced on the kickoff; on a failed try the offence may replay. Offensive personal fouls → on the kickoff. A defensive end-zone DPI → the 1, or half the distance, or half the distance from the other try spot | Not listed | **missing** (try-foul routing; affects 2-pt decisions) | med |
| 11-4-2 (a),(b), Notes 1,5 | Missed FG not touched beyond the line → receivers at the **spot of the kick** (or the 20 if the kick was inside the 20). Dead the moment it lands in the end zone. **Max 5 sec off the clock** on a made FG or a miss that doesn't land in the field of play | Missed-FG spot covered | **missing**: the 5-sec runoff cap (end-of-half clock) | med |
| 11-4-2 Exc (1),(2) | A short FG touched by the receivers beyond the line, or a blocked FG, is a normal live scrimmage kick (it can be returned or recovered by the kickers) | Not listed | missing (blocked FG "Later") | low |
| 11-5-1 (a); 8-6-1 Exc (c) | An **offensive foul in its own end zone** (e.g. holding), if accepted at that spot, = **safety** | Not listed | **missing** | med |
| 11-5-1 Exc 2 | **Momentum exception**: a defender who intercepts or recovers in the field and is carried into his own end zone by momentum gets the ball **at the spot of possession** (a touchback if that was in the end zone), not a safety | Not listed | **missing** (common on goal-line interceptions) | med |
| 11-5-1 Note 2 | Impetus is always the offence's, unless the defence adds new force (a muff of a ball at rest, a bat or a kick) | Not listed | missing (needed to decide safety vs touchback) | low |
| 11-5-2 | Safety kick from the 20 (punt, drop or place). **A tee is allowed** | Proposed in 01 doc | covered | — |
| 11-6-3 | Touchback spots: scrimmage → 20. Free kick → 35 or 20 per 6-1-5 | Punt / turnover touchback spots | covered | — |
| 11-1-1 | Forfeit = 2–0, not counted in tiebreakers | Not listed | missing | low |

### Confirmed correct
- Kickoff from the 35 and safety kick from the 20 (6-1-2a). The kickers' line is at the receivers' 40, and the 30–35 setup zone (6-1-2b–d).
- Landing zone = goal line to the 20 (6-1-2e). The 35 touchback for an in-the-air end-zone ball, and the 20 for a bounce-in that is downed (6-1-5).
- 2026: a touchback on a kickoff from the 50 → 20 (6-1-5, last paragraph; the touchback half only).
- 2026: an onside kick can be declared **at any time**, before the play clock starts (6-1-6).
- A kickoff landing in the end zone stays live and must be returned or downed (6-1-5).
- One forward pass per down, from behind the line (8-1-2). A lateral can be thrown any time and either team may recover it (8-7-1).
- Grounding: LOD plus 10 or the spot of the pass, a safety from the end zone, and the outside-pocket exception (8-2-1). A spike is legal (8-2-1 Item 3).
- Ineligible downfield: 1 yd, 5 yds from the previous spot (8-3-1). Illegal contact beyond 5 yds: 5 + auto 1st down (8-4). Defensive holding: 5 + auto 1st down (8-4-6).
- DPI is a spot foul plus 1st down, and an end-zone DPI → the 1 (8-5). OPI: 10 from the previous spot.
- A forward fumble out of the opponent's end zone → touchback (8-7-3 Item 4a).
- An untouched punt into the end zone → touchback at the 20 (9-4-1, 9-5-1 Note a). KCI and fair-catch interference: 15 from the spot (10-1-1).
- Points: TD 6, FG 3, safety 2, try 1 or 2 (11-1-2). A defensive TD on a try = 2 (11-3-2b). Try spots at the 15 and the 2 (11-3-1).
- Missed FG → the spot of the kick, or the 20 (11-4-2). The scored-upon team receives after a FG, and the try's defending team receives after a try (11-3-4, 11-4-6).

Side note (sim, read-only grep): `sim/include/footballsim/game.h` handles kickoffs as an averaged start spot
(`kickoff_start = 30 ± 6`) and uses `safety_free_kick_start = 35`. It has no landing-zone, onside, fair-catch,
first-touching, grounding or two-minute-fumble logic yet. Kicks are resolved by dice rolls against `Rules`, so most of
the rows above become rules data and kick-resolution branches when special teams are modelled.

## Rulebook gaps, part 3: Rules 12–14 (player conduct, non-player conduct, penalty enforcement)

_Source: 2026 official rulebook, rulebook.txt lines 3595–4816. All rule text is paraphrased. Compared against
research/pro-rules/01–05, pro-rules-review.md, design/01-league-and-world.md (Rule settings #20) and
handoffs/sim-note-downfield-contact.md._

**Sim side note:** `E:/football/sim` has no penalty or enforcement code yet. `passplay.cpp` sets a `holding` flag
when a beaten OL grabs a rusher, and `drill.cpp` records a "holding" outcome. Nothing in the sim does yardage,
spots, offsetting or accept/decline, so everything below is still open for the rules-data layer.

### 1. Gap table

| Rule ref | What the rule says (own words) | Our docs say | Gap | Pri |
|---|---|---|---|---|
| 14-1-2 Item 5 | **Defensive fouls give a first down by default.** Only a short exception list keeps the down and distance unless the yardage reaches the line to gain: offside, encroachment, neutral zone infraction, delay, illegal substitution, excess timeout, running into the kicker, 12+ at the snap or in the formation, and defensive illegal formation on a kick. | A per-penalty "automatic first down" toggle | Vague (wrong model) | High |
| 14-1-2 Item 2 | Loss of down applies to 7 fouls only: illegal forward pass, intentional grounding, a backward pass thrown out of bounds to save time, handing the ball forward illegally, an illegal kick, an illegal bat and illegally kicking the ball. On 4th down the ball goes over, and the yardage is still applied. | Loss of down mentioned only for an illegal forward pass and grounding | Missing (list) | High |
| 14-1-2 Items 1, 4, 6, 7 | Offensive foul: the down stays the same unless the ball still ends up past the line to gain, which makes it 1st-and-10. Foul after a change of possession: 1st-and-10 for the team that had the ball. Foul between downs: the down stays the same. | Not specified | Missing | High |
| 14-4-9 Item 1 | Dead-ball foul by the offense after it has made a first down: 1st-and-10 after enforcement. A **between-downs** foul in the same spot gives **1st-and-25**. | Not covered | Missing | Med |
| 14-3-5/6, 14-4-2/3/6 | **"Three-and-one" enforcement** for runs, fumbles and backward passes. The basic spot is the dead-ball spot, or the spot where possession was lost, or the spot of the fumble/lateral. Every foul is enforced from the basic spot except an offensive foul behind it, which is enforced from the spot of the foul. Offensive fouls behind the line go back to the previous spot. A defensive foul when the basic spot is behind the line also goes to the previous spot. | 01-on-field calls it the "all-but-one" principle | Wrong name / vague | High |
| 14-4-5 | Fouls on a pass play, from the snap until the pass ends, go from the **previous spot**. Exceptions: DPI (spot of the foul), grounding, an offensive foul in its own end zone (safety), and personal/unsportsmanlike fouls (see the next two rows). A run starts the moment a pass is caught. | Only DPI listed as a spot foul | Vague | High |
| 14-4-5(d), 14-2-4 | A defensive personal foul or unsportsmanlike foul during a pass: the offense picks the previous spot or the dead-ball spot, whichever is better (yards after the catch plus 15). Generally, a personal or unsportsmanlike foul by a team whose opponent ends the down with the ball can be added on at the dead-ball spot. | Not covered | Missing | High |
| 14-4-3(b), 14-4-5(e), 14-4-6(c) | Personal or unsportsmanlike foul by the offense before a turnover: the defence **keeps the ball** and the 15 yards come off the end of its return. Any other offensive foul: the defence must decline it to keep the ball. | Not covered | Missing | High |
| 14-4-5(b), 8-5 | DPI in the end zone: 1st down at the 1 only if the previous spot was at or outside the 2. Inside the 2 it is half the distance to the goal, and still a first down. | "In the end zone it goes to the 1" | Vague (edge case) | Med |
| 14-2-1 | Half-the-distance limit beats every other enforcement rule except grounding and palpably unfair acts. | Listed as needed | Confirmed; make it a global rule | Med |
| 14-2-2 | Defensive foul with the enforcement spot behind the offence's goal line: enforce from the goal line (from the touchback spot if the play ended in a touchback). An offensive foul in its own end zone = safety if the defence chooses that spot. An offensive foul behind the defence's goal line is enforced from the goal line. | Not covered | Missing | High |
| 14-2-3, 14-4-9 Exc. 2 | **Foul during a score.** A personal/unsportsmanlike foul by the team scored on during an FG or safety carries to the next free kick. On a TD, any such foul (live, dead-ball or between downs) carries to the try. A defensive foul on a successful kick try can carry to the kickoff. The offended team may instead take normal enforcement and refuse the points. | "Carry-over on scores" named only | Vague | High |
| 14-4-9 Exc., Item 3 Exc. 1/3 | A personal, unsportsmanlike or taunting foul after the end of Q2 or Q4 is enforced on the 2nd-half kickoff or the OT kickoff. "Clean hands end of half": a dead-ball foul by the defence on the last play doesn't extend the half; it carries to the kickoff instead. | Untimed-down flag only | Missing | Med |
| 14-1-3 | **Multiple fouls by one team:** only one penalty is enforced, chosen by the offended team. Exceptions that stack: a foul against an official, a challenge made with no timeouts left, the 5th+ excess injury timeout, and **DPI plus a personal foul** (both enforced). | Not covered | Missing | High |
| 14-5-1 | **Double foul, no change of possession:** the fouls offset and the down is replayed; neither team may decline. **15 vs 5:** if one side has a 15-yarder and the other a plain 5-yarder (no first down, no loss of down, no runoff, not a spot foul), the 15 is enforced from the previous spot and the 5 is ignored. Spike-delay special case. | "Offsetting fouls" named only | Vague | High |
| 14-5-2/3 | **Double foul with a change of possession:** the team that last gained the ball keeps it if it had **clean hands** (no foul before it got the ball); otherwise the fouls offset and the down is replayed. A kicking-team foul lets the receivers choose a replay. Both teams fouling after the change: the fouls offset and the team in possession keeps the ball at its own enforcement spot (touchback spot → 20/35; safety → 1). | Not covered | Missing | High |
| 14-4-9 Item 2/3 | Dead-ball fouls by both teams offset at the succeeding spot and the down counts. Live-ball and dead-ball fouls combine into double or multiple fouls. A foul between downs is always enforced on its own. A foul against an official always counts as a foul between downs. | Not covered | Missing | Med |
| 14-4-1 | A foul before the snap goes from the succeeding spot. A foul at the snap goes from the previous spot and the down is replayed. | "Pre-snap fouls 5 yds" | Vague | Med |
| 14-4-7 | **Free-kick fouls:** re-kick from the previous spot. For a kicking-team foul (or a receiving-team foul at the kickoff) where the receivers keep the ball all the way, the offended side may instead add the yards at the dead-ball spot (a touchback counts as the 20 or 35). Kick-catch interference and invalid fair-catch signals are spot fouls. | Not covered (kickoff touchback spots are in 01) | Missing | Med |
| 14-4-8 | **Scrimmage-kick fouls** go from the previous spot. A kicking-team foul with the receivers keeping the ball: replay, or add the yards to the end of the return. **Post-possession foul** by the receivers (e.g. a block in the back on a punt return) is enforced from the end of the kick or the spot of the foul, whichever hurts them more, and they keep the ball. A foul in the end zone counts as at the 20. Fouls made trying to block the kick are excluded. | Not covered | Missing | High (punt returns) |
| 14-4-4 | End-zone enforcement after a change of possession (e.g. an INT or punt return starting in the end zone): goal line vs 20/35 depending on who supplied the impetus. A Team B foul in its own end zone while advancing = safety. | Not covered | Missing | Low |
| 14-1-1 | The offended team may decline the whole penalty, or accept it and decline just the yardage. A decision can't change once the ball is ready. A DQ'd player leaves even if the penalty is declined. | "Accept/decline AI" | Vague (yardage-only decline missing) | Low |
| 12-2-14 | Striking, kicking, kneeing, **tripping**, clubbing the head, forearm/elbow strikes: 15 yards, plus a first down if by the defence, and DQ if flagrant. | 01-on-field: "Tripping 10" | **Wrong** | Med |
| 12-1-3(a), 12-1-7 | Hands to the head/neck: by the offence **10**; by the defence 5 + first down. | Defence only (as "illegal use of hands") | Missing (offence) | Med |
| 12-1-4 | Assisting the runner (pulling him), interlocking interference, or pushing a teammate: 10. **Pushing from behind is a foul; pulling is a foul.** | 01: "Tush push legal (ban vote failed)" | Confirmed push OK; pull = 10 missing | Low |
| 12-1-3 Notes | No offensive holding when the runner is being tackled at the same moment, steps out, is fair-caught, the hold is away from the point of attack, after a pass is thrown, on a touchback, on a double team, or on a defender's "rip" move. | Not covered | Missing (foul-rate logic) | Med |
| 12-1-6(b) | Defensive "pull-and-shoot" on kicks counts as defensive holding: 5 yards + first down. | Not covered | Missing | Low |
| 12-2-2/4/6/7 | Peel-back, **block below the waist** (outside the tight-end box, after a change of possession, and on any kick), **crackback** and **blindside block**: all 15. | "Low block on kicks 15", "illegal block" split pending | Missing (4 fouls) | Med |
| 12-2-8 | Unnecessary roughness covers leg whips, hitting a runner out of bounds, late hits on a stopped or sliding runner, piling on, throwing the runner down after the whistle, blind hits on a player out of the play, ripping players off piles, and hits on a kicker who is out of the play. 15, plus a first down if by the defence. | One "unnecessary roughness" entry | Vague (subtypes drive the sim triggers) | Med |
| 12-2-9 | 11 defenseless categories, including a receiver on his route hit from the side or behind, an intended receiver during an INT, a QB any time after a change of possession, the long snapper on kicks, and a player hit by a blindside/crackback block. **Strict liability.** Banned: forcible head/neck hit, lowering the helmet, launching. 15 + first down; DQ if flagrant. A foul during an INT is enforced after the pick, and the defence keeps the ball. | "Defenseless-player rule" (missing in 01) | Missing (detail) | High |
| 12-2-11 | Roughing the passer: the rusher may contact the passer only through his first step after the release; no body-weight landing; no forcible hit at or below the knee when the passer has a foot down. **Outside the pocket**, the passer loses the one-step and low-hit protection. A QB in the grasp behind the line → whistle. 15 + first down. | "RTP strictness" | Vague (adds data knobs) | Med |
| 12-2-12/13 | Roughing the kicker or holder: 15 + first down from the previous spot. Running into the kicker: 5 from the previous spot, no first down, not a personal foul. Not a foul if the kick is touched, a teammate blocks it at the same instant, he is blocked into the kicker, or the kicker has run out of the pocket. | Both listed in 01; holder absent | Missing (holder + exemptions) | Med |
| 12-2-15 | Facemask grab and twist/pull/control: 15, plus a first down if by the defence. There is no 5-yard incidental version. | "Facemask 15" | Confirmed | — |
| 12-2-16 | Horse collar: 15 + first down. **Not a foul on a runner still in the pocket or the close-line area**; also a foul if the knees buckle. | 15 + first down | Missing (exemption) | Low |
| 12-2-17 | Using a loose helmet as a weapon: 15 + **automatic DQ** (+ first down if by the defence). | Not covered | Missing | Low |
| 12-2-18 | Hip-drop tackle (grab or wrap + swivel and drop onto the legs at or below the knee): **15 + first down**. | 01: Missing, to add | Confirmed values | High (Modern pro) |
| 12-2-19 | Any other 15-yard foul counts as a personal foul for enforcement. | — | Data rule | Low |
| 12-3-1(a–h) | Unsportsmanlike (punch thrown, abuse, **taunting**, violent gestures, contact with an official = DQ, excessive or prop celebration, **helmet removed** on the field): 15 from the succeeding spot (or wherever is fair), plus a first down if by the defence. | "Unsportsmanlike 15" | Vague (spot = succeeding) | Med |
| 12-3-1(i–v) | Kick and gamesmanship fouls, 15 from the previous spot (ball live) or the succeeding spot (ball dead): disconcerting signals, hiding the ball, sub tricks, lining up within 5 yards of the sideline in front of your own bench, repeated sub fouls to save time, **two delays on the same down**, **leaping, leverage, being lifted**, **goaltending** (FG can be awarded), the kicker faking a rough, a kicking player out of bounds, **icing with an illegal or excess timeout** (enforced after the down). | Leaping noted as "Later" | Missing (several) | Low–Med |
| 12-3-2/3/4 | Repeated fouls to stop a score → the score is awarded after a warning. Multiple fouls to run time off → 15 + **clock reset to its time at the snap**. Palpably unfair act → any yardage or score. | Not covered | Missing | Med (clock-abuse AI) |
| 12-4-1 | Auto-DQ after 2 of: punch/kick thrown, abusive language, taunting, in any mix. Counts even if the penalty is declined. Pregame fouls carry over. Also applies to non-player staff. | "2 unsportsmanlike = ejection" | Vague (which fouls) | Med |
| 12-5-1/2 | Illegal bat (a loose ball toward the opponent's goal; any bat in an end zone; an offensive bat of a lateral forward) or deliberately kicking the ball: 10. By A before a change of possession = **also loss of down** (except beyond the line on a punt). A forward pass in flight may always be batted. | Not covered | Missing | Low |
| 13-1 | Non-player fouls (staff on the field, sideline zone, coach outside the box, coaching by loudspeaker): 15 from the succeeding spot, or a fair spot if the ball was live. Flagrant → exclusion. | Not covered | Missing | Low |
| 13-1-8 | Staff abuse or contact with officials: 15 and possible DQ. | Not covered | Missing | Low (Topic 5 tie-in) |

### 2. Penalty table: fouls we lack or have wrong

Yds = yards. AFD = automatic first down (defence). LOD = loss of down. PS = previous spot. SoF = spot of the foul.
SS = succeeding spot. 3&1 = three-and-one method. "Def → AFD" follows 14-1-2-5 (every defensive foul unless it is
on the exception list).

| Foul | Rule | Yds | AFD | LOD | Spot | Our docs |
|---|---|---|---|---|---|---|
| Illegal use of hands, offence | 12-1-3a | 10 | — | No | PS (pass) / 3&1 (run) | missing |
| Assisting runner / interlocking | 12-1-4 | 10 | — | No | 3&1 | missing |
| Defensive pull-and-shoot hold | 12-1-6b | 5 | Yes | — | PS | missing |
| Tripping | 12-2-14c | **15** | Def | No | PS / 3&1 | **wrong (10)** |
| Striking / kicking / kneeing / club to head / elbow | 12-2-14 | 15 (+DQ if flagrant) | Def | No | per play | missing |
| Peel-back block | 12-2-2 | 15 | Def | No | 3&1 | missing |
| Illegal block below the waist (all cases) | 12-2-4 | 15 | Def | No | per play (kick: post-possession) | partial (kicks only) |
| Crackback block | 12-2-6 | 15 | Def | No | 3&1 | missing |
| Blindside block | 12-2-7 | 15 | Def | No | 3&1 / post-possession | missing |
| Unnecessary roughness (subtypes) | 12-2-8 | 15 (+DQ) | Def | No | dead-ball → SS | vague |
| Hit on a defenseless player | 12-2-9 | 15 (+DQ) | Yes | No | after an INT: Def keeps the ball | missing |
| Use of the helmet | 12-2-10 | 15 (+DQ) | Def | No | per play | ok |
| Roughing the holder | 12-2-13 | 15 (+DQ) | Yes | — | PS | missing |
| Helmet as a weapon | 12-2-17 | 15 + **auto DQ** | Def | No | per play | missing |
| Hip-drop tackle | 12-2-18 | 15 | Yes | — | 3&1 | missing (planned) |
| Unsportsmanlike: taunting / celebration / helmet removal | 12-3-1 a–h | 15 | Def | No | **SS** (taunting is always a dead-ball foul, 14-4-9) | vague |
| Disconcerting signals | 12-3-1i | 15 | Yes | — | PS / SS | missing |
| Two delays on the same down | 12-3-1n | 15 | — | No | PS / SS | missing |
| Leaping / leverage / being lifted (kicks) | 12-3-1 o–r | 15 | Yes | — | PS | missing |
| Goaltending a kick | 12-3-1s | 15 (score may be awarded) | Yes | — | PS | missing |
| Illegal or excess timeout to ice the kicker | 12-3-1v | 15 | Yes | — | after the down | missing |
| Fouls to manipulate the clock | 12-3-3 | 15 + clock reset | Def | No | PS | missing |
| Repeated fouls to prevent a score | 12-3-2 | score awarded | — | — | — | missing |
| Illegal bat / illegally kicking the ball | 12-5-1/2 | 10 | Def | **Yes (A, before a change of possession)** | 3&1 / PS | missing |
| Non-player unsportsmanlike | 13-1 | 15 | Def | No | SS / fair spot | missing |
| DPI in the end zone, previous spot inside the 2 | 14-4-5b | half the distance | Yes | — | — | wrong (always the 1) |
| Foul between downs after the offence made a first down | 14-4-9-1 | as foul | — | — | SS → **1st-and-25** | missing |

### 3. Confirmed correct

- Defensive holding 5 + AFD; defensive illegal use of hands 5 + AFD (12-1-6, 12-1-7).
- Offensive holding 10; illegal block in the back 10; clipping and chop block 15 (12-1-3, 12-2-1, 12-2-5).
- Facemask 15 + AFD by the defence; horse collar 15 + AFD (12-2-15/16).
- Roughing the passer 15 + AFD, DQ if flagrant; landing with body weight and low hits banned (12-2-11).
- Roughing the kicker 15 + AFD vs running into the kicker 5, no AFD (12-2-12).
- Lowering the helmet 15 + AFD by the defence, DQ possible but not automatic. The "pro has no automatic ejection, unlike college targeting" note is right (12-2-10).
- Hip-drop: 15 + AFD (12-2-18) matches 01's planned values.
- Two unsportsmanlike fouls = ejection (12-4-1). Add which fouls count.
- Half-the-distance limit, accept/decline, loss of down for an illegal forward pass and grounding (14-1, 14-2-1).
- DPI as a spot foul + AFD (14-4-5b). The downfield-contact handoff is consistent: illegal contact / holding before
  the throw and DPI with the ball in the air map onto previous-spot 5 + AFD and spot-of-foul enforcement.
- Kickers and holders are defenseless during the return, which supports kick-play logic (12-2-9a8).

## Rulebook gaps, part 4: Rules 15–19 + penalty summary / foul codes / index

Source: 2026 official rulebook text (rulebook.txt lines 4817–6281). Compared with `research/pro-rules/01–05`,
`pro-rules-review.md` and `design/01-league-and-world.md` (#20 Rule settings). Rulebook paraphrased; refs are
Rule-Section-Article. "Docs" = our research docs, "Design" = the #20 settings table.

### Gaps

| Rule ref | What the rule says (own words, 1 line) | Our docs say | Gap type | Priority |
|---|---|---|---|---|
| **Rule 19 / disqualification (2026)** | | | | |
| 19-2 | League officiating staff can order a DQ for a flagrant act that was flagged; for an act not flagged they can step in before the next snap. **A DQ for an unflagged act still costs 15 yards.** | 01 + 02: "replay may eject … if no foul was called, there's no yardage" | **wrong** | high |
| 19-2 | Players who weren't flagged but were directly involved in a flagrant act tied to a called foul can also be DQ'd. The decision must be based on video and made before the ball is next put in play. | Not covered | missing | low |
| 15-1-2(e)(5), 15-3-10 | Booth reviews every on-field DQ. A DQ review covers only the DQ unless the play could already be reviewed (booth or challenge). | 02: "disqualifications" on the booth list | vague (scope limit missing) | low |
| 16-1-5(e) | A DQ'd player can't come back in OT. | Implied by "unavailable for rest of game" | covered | — |
| **Rule 15 / challenges** | | | | |
| 15-1-1(d) | Throwing a challenge flag with **no timeouts left = 15-yard penalty** (enforced between downs). Other not-allowed challenges (no challenges left, a booth-only play) are charged a timeout instead. | 02: "can't challenge without a timeout" | missing (penalty + charged timeout) | med |
| 15-6-1 | A team that calls a timeout and then loses a challenge is charged **two** timeouts. A challenge counts as won if **any** reviewable part of the play changes. | 02: "a lost one costs a timeout" | vague | med |
| 15-3-7 n.2–3 | A line-to-gain challenge counts as won only if the first-down ruling flips. The ball is re-spotted either way. | Not covered | missing | low |
| 15-1-1(b) | A team whose foul stops the next snap loses the right to challenge the previous play. The other team still can, and both benefit. | Not covered | missing | low |
| 15-1-1(a) | The challenge flag comes from the head coach or a pregame designee. | 02: staff member may throw the flag (2026) | covered | — |
| 15-6-2 | A team timeout taken after the 2:00 warning is **given back** if replay changes the ruling. | Not covered | missing | med |
| **Rule 15 / booth (Replay Official) scope** | | | | |
| 15-1-2(e)(4) | The booth also covers **kicking-team possession at the end of any kick** (onside recoveries, muffed punts) and fumbles out through the opponent's end zone. | 02 list: after 2:00, OT, scores, tries, turnovers, failed 4th down, DQs | missing (kick recoveries) | med |
| 15-1-2 | Booth-only plays can be reviewed even if an accepted foul would wipe out the ruling. The booth has until the next snap or kick. | Not covered | missing | low |
| 15-3-11 It.5 | Booth may review **at any time** whether the ball hit a scoreboard, guide wire or other object; if so, the down is replayed with the clock reset. | Not covered | missing | low (needs stadium objects) |
| **Rule 15 / review outcome mechanics** | | | | |
| 15-2-1 | A ruling is changed only on **clear and obvious** video evidence. Otherwise it stands. | 02: review returns "stands / confirmed / reversed" | vague (no evidence threshold) | med |
| 15-2-2, 15-2-4 | Once a review starts, every reviewable part of the play may change, not just the one challenged. Parts that aren't changed are treated as correct. | Not covered | missing | low |
| 15-2-3 + 15-3-2 notes | When a dead-ball ruling is reversed to a fumble or loose ball, the ball goes to a **clear recovery in the immediate continuing action**. With none, it goes to the team that last had it, at the spot of the fumble (own end zone → 1-yard line). Ball out of bounds = last possessor. | Not covered | **missing** | high (needed so a reversal has an outcome) |
| 15-3-2 It.1 n.1 | Incomplete reversed to a catch: ball spotted where the catch completed, with no advance. | Not covered | missing | med |
| 15-3-2 It.3 n.2; 15-3-3 It.2; 15-3-5 It.4 | Fumble/sack/out-of-bounds reversed to "he threw it": ball at the spot of the completion or interception with no advance; incomplete = the down counts. | Not covered | missing | low |
| 15-3-4 It.1 n.2 | The dead-ball spot can't be reviewed just to move it closer to the goal line. | Not covered | missing | low |
| 15-4 | **Not reviewable:** erroneous whistle, illegal bat/kick, intentional grounding, ineligible downfield, illegal contact, illegal blocks, anything not listed in 15-3. | 02 lists challengeable categories only | missing (negative list) | med |
| 15-9(j) | **Replay assist** can only remove these flags, on clear objective video: RTP (head/neck only), intentional grounding (passer outside the pocket), UNR (runner wasn't out of bounds / no head-neck contact), facemask, horse collar, tripping, roughing/running into the kicker (kick was touched). | 02: list includes **illegal contact and ineligible downfield**, "may drop an extra flag" | **wrong** | high |
| 15-7-2 | A foul can be **added** in replay only if the reviewed fact creates it, or if the referee announced before the review that there was no foul because of that fact (e.g. grounding, roughing the kicker). | 02: replay "may drop an extra flag" (2026) | wrong / vague | med |
| 15-7-3 | After a reversal: fouls after the corrected dead-ball moment are ignored (except PF/UNS); pre-snap fouls before the review are ignored (except PF/UNS); the coach may redo his accept/decline choice. | Not covered | missing | low |
| 15-5-1 | After a reversal, the game clock goes back to when the ball should have been dead. With no reversal, the clock isn't reset. | Not covered | missing | med |
| 15-5-2 | **Replay 10-second runoff**: after the 2:00 warning, a reversal that leaves a running clock = clock reset + 10 s runoff (play clock 30). It can't be declined, but a timeout avoids it. Under 10 s left = the half ends. | 01/02 runoff rows cover fouls and injuries only | **missing** | high (end-game) |
| 15-3-9 | Replay can **add time back but never take it off**. End-of-half time is restored only if ≥2 s should have stayed on the clock and the next play is a snap (2nd half: only if the snapping team trails by ≤8 or the game is tied). Also checks whether time expired or the 2:00 warning hit before a snap. | Not covered | missing | med |
| 15-8 | If the link to the league office drops for a minute, the referee does the review with the booth. | 02: central replay not modelled | covered (by design) | — |
| **Rule 16 / overtime** | | | | |
| 16-1-5(c) | The "chance to possess" counts **only on kicking plays**. The OT kickoff is the receiving team's chance, so **an onside recovery by the kicking team uses it up**. A muffed punt or FG past the line also counts. | Not covered | **missing** | high |
| 16-1-5(a) + notes | If team 1 scored and team 2 turns the ball over, the down plays out and **points by either team count** (pick-six). Only fouls that replay the down, wipe out a score or are palpably unfair are enforced. The game ends when the recoverer goes down without trying to advance. | Not covered | **missing** | high |
| 16-1-5(a) n.2–3 | A foul by the opponent before the turnover means team 2's possession hasn't legally ended. A team can't accept a result that gives itself a second possession. | Not covered | missing | low |
| 16-1-3(d) vs 16-1-4(d) | **Regular season:** hard 10:00 cap, so the game ends tied even mid-drive. **Postseason:** if team 2's first drive is still going at 15:00, play goes on into the next period. | 02: "second team keeps the ball if the clock runs out mid-drive" (no season split) | **wrong for regular season** | high |
| 16-1-3(e) | Regular-season OT uses 4th-quarter timing (2:00 warning, protected out-of-bounds window) and 2 timeouts; normal excess-timeout rules apply. | 02 marks OT timeouts Missing; design #20 Overtime group still lacks OT timeouts / 2:00 warning | vague (design not updated) | med |
| 16-1-4(e) | Postseason: a 2-minute break between **every** OT period, with no halftime after the 2nd. At the 3rd period, the team that lost the first OT toss chooses, **unless the toss winner deferred**. | 02: "new toss/choice" after period 2 | wrong (no new toss) / missing defer exception | med |
| 16-1-4(f),(h) | Teams swap ends after OT periods 1 and 3. Periods 2 and 4 end with end-of-half / end-of-game timing rules. | 02: 2:00 warning in 2nd/4th OT only | missing (end swap) | low |
| 16-1-4(i) | After the 4th postseason OT period: a new coin toss, and play goes on with no limit. | 02: fresh toss after 4 | covered | — |
| 16-1-2, 16-1-3 | The OT toss takes place at the end of regulation (visiting captain calls). There's a break of up to 3 minutes before OT. | 02: OT toss covered | covered (break missing, low) | low |
| 16-1-4(e) | The rulebook expects a defer option in the OT toss (it refers to the winner deferring). | 02: "whether defer is allowed in OT should be a setting" | vague; pro value = defer allowed (confirm with Rule 4-2) | low |
| **Rule 17 / emergencies, unfair acts** | | | | |
| 17-1-4,8,11 | Games must be finished if possible. An interrupted game **resumes from its exact recorded state** (possession, direction, spot, down, distance, period, time). The commissioner may end it early only if the result can't change. | 02: postponed/moved games "Later" | missing (needs a game-state snapshot) | low |
| 17-1-6,9,10 | Game not started: play it on a later date. Regular season: within 2 days, original site, else the nearest stadium. Postseason: as soon as possible, any suitable site. | 02 "Later" | vague | low |
| 17-1-1,2 | A non-player who interferes with a play: the referee awards whatever penalty or score is fair. If the field can't be controlled, there's a timeout until it's cleared. | Not covered | missing | low |
| 17-2-1..3 | **Clubs can't protest results.** Only the commissioner can act on extraordinarily unfair acts (fines, lost picks, suspensions, result reversed or game replayed from that point). Officials' judgment errors stand. | Not covered | missing (useful as commissioner-mode rule + "no protests" design note) | low |
| **Rule 18 / captains, Rule 19 / officials** | | | | |
| 18-1-1,2 | Up to 6 captains per team, named 90 minutes before kickoff. One visiting captain calls the toss; one captain per team states its option. | 02 coin toss row (visiting captain calls) | missing (captain count / designation) | low |
| 18-1-3 | Only one captain gives the team's accept/decline choice on a penalty. | Not covered | missing | low |
| 19-1-1..3 | 7 officials (crew re-arranged if fewer). Jurisdiction runs from 100 minutes before kickoff to the final score. The referee has the final say. | 02: crew of 7 | covered | — |
| **Penalty summary (p.71–72) and foul-code table (p.79): cross-check** | | | | |
| Foul-code table | The rulebook has a **canonical list of ~60 foul codes** (e.g. DPI, OH, RPS, HDT, LZ, KOB, DOK, IDT, WED). | Design #20: "each penalty on/off … etc." | vague | med (suggest using these codes as penalty IDs) |
| 12-3-1(v); 4-5-4 | Trying to freeze the kicker with an excess or illegal timeout = 15 yards. A second excess timeout after 2:00 = 5 yards. | 01: excess timeout = delay of game | missing | med (AI clock use) |
| 12-3-3 | **Fouls meant to manipulate the clock**: time is put back and 15 yards. | Not covered | missing | med |
| 12-3-2, 12-3-4, 13-1-7 | Repeated defensive fouls to stop a score, or a palpably unfair act: the **score can be awarded**. | Not covered | missing | low |
| 4-7-1, 8-7-2 | Time-conserving acts (e.g. a backward pass thrown out of bounds to stop the clock): the ball is dead and the clock gets a time penalty. | Not covered | missing | med |
| 6-1-6 | 2026: an onside kick left untouched past the setup zone = 15 yards from the kicking team's restraining line. | 01 onside rules (structure) | missing (this penalty) | low |
| Kickoff-specific fouls | Illegal double-team block, illegal wedge, landing-zone, kickoff out of bounds, delay of kickoff. | 01: landing zone only | missing (wedge/double-team) | low |
| Other 15-yard fouls | Crackback, blindside block, peel-back, leverage, leaping, goaltending, kicker simulating being roughed, helmet removal, prolonged celebration, prop, abusive language, bench-area motion. | 01: "split illegal block into its separate fouls" | missing (several) | low |
| 11-3-3 | Defensive foul on a failed try = try is replayed. A defensive foul that would be a safety on a try = 1 point. | 01: 1-pt safety "Later" | missing (replay-try) | low |
| 8-1-8(b) | Illegal touching by an eligible receiver who went out of bounds and came back = loss of down, no yardage. | Not covered | missing | low |

### Confirmed correct (vs 2026 text)

- **Challenges:** 2 per game; a 3rd after **at least one** win; never a 4th; each needs a timeout; a lost one costs a timeout (15-1-1).
- **Booth-only reviews:** after the 2:00 warning, all of OT, scoring plays, all tries, interceptions, fumbles recovered by the opponent, failed 4th downs, DQs (15-1-2). Only the kick-recovery item is missing (above).
- **Challengeable categories** in 02 match 15-3-1 (possession, touching, goal line, boundary, line of scrimmage, line to gain, players on the field, game administration, pass direction, FG/try with limits).
- **Regular-season OT:** one 10-minute period, both teams get a chance, a safety on the opening possession ends it, then next score wins, ties allowed, 2 timeouts, no coach challenges (16-1-3, 16-1-5(d)).
- **Postseason OT:** 15-minute periods, both teams get a chance, 3 timeouts per OT "half", fresh toss after the 4th period, never tied (16-1-4).
- **OT coin toss:** at the end of regulation, the visiting captain calls it (16-1-2).
- **Officials:** crew of 7; central replay makes the final call (15-2, 19-1-1).
- The 01 penalty yardages that are listed (pre-snap 5, offensive holding 10, OPI 10, illegal contact 5, defensive holding 5, PF 15, DPI end zone → 1) match the summary.

### Side note: sim (E:/football/sim, read only)

- `game.h` has `overtime_seconds = 600` and 2 OT timeouts. `advance_quarter()` always ends a tie after one OT period, so **no postseason OT loop** yet.
- OT possession is counted on `turnover()`, so the onside-kick rule (16-1-5(c)) and the "both teams had the ball" timing aren't modelled. The OT kickoff receiver is random, with no toss choice.
- No challenge, replay or DQ code in the sim.
