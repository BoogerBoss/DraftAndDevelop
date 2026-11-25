# Group 7, the locker room: review for Rob

_Branch `mgmt/group7` (from `mgmt/people-and-grades` after #62 and the London fix; main isn't merged here, see
below). One commit per milestone, each after the full suite, a 4-season quick soak and a 20-season soak plus the
10-season league. The choices the design left open are in `mgmt-group7-inferences.md`; this page is the short
version._

## What was built

| Milestone | What you'd notice | Commit |
|---|---|---|
| **G1 #5 Relationships** | Every pair of people has a tie (Hostile … Close) with dated reasons that fade. Players remember what you did to them, cuts while hurt above all; agents count it for all their clients. Ties form through college, country, groups, duos and titles. Practice fights happen and cool off. Free agents lean toward friends and away from enemies (odds, never walls). | 4c60920 |
| **G2 #87 The room's measures** | Chemistry is built from pairs of players who've played together, shown as words per group (Line: Good ↑). Buy-in reads the room's ties with the head coach and with you. Team leaders, Locker room voices, Core players and Low sway come from standing points × leadership. The Room (Electric … Toxic) needs weeks of build-up to reach an extreme. | 56af3fc |
| **G3 #7 Promises with conditions** | Promises have conditions, windows and deadlines. Start promises are judged over the season (85 % of available games), close enough counts, and breaking one after he met it costs most. No caps: belief falls as you promise more. Tags are messages only. | fb61cc2 |
| **G4 #88 Talks and meetings** | One-on-ones appear only when something changed, with six approaches shown as lines and likelihood words. Words wear thin. Team meetings come with leaders first and can backfire. AI head coaches use the same rules. | 2cf0fb4 |
| **G5 #8 Mentoring and drift limits** | Position-room mentoring with dilution. Mental growth up to ×1.1 when the mentor knows more than the mentee. Personality drift from mentor, room and team inside per-season limits by age. Staff flag a bad influence. | 81e6e2b |
| **G6 #6 Upside and escalation** | Happy players make good events. Pressure breaks in three tiers, with venting and a cool-off in odds. The four causes need a leader behind them to reach an ultimatum. Holdouts can turn into public trade demands. | 0cf0866 |
| **G7 #41 Approval groups** | Players = what the room thinks of you. Staff = your staff's ties with you. Media = fading event reasons. The Relationships screen's How you're seen tab gets a Why? for each group. | 309380d |
| **G8 Screens and the soak** | Exports for the Relationships screen (How you're seen · Locker room · Staff · Agents), the Mentoring, Promises, Pressure and Causes views. Every group's soak rows run together over 20 seasons. | this commit |

## Soak table (20 seasons, every group together)

_From G8's full check (tests 404/404; 20-season soak and 10-season league 0 FAIL). Last five seasons of the
20-season soak, every group running together; all rows in `docs/reports/franchise/soak.md`._

| Group | Row | Value | Target | |
|---|---|---|---|---|
| relations | Practice fights per team a season | 3.59 | 3–6 | ok |
| relations | Escalated fights per team a season | 0.45 | 0–1 | ok |
| relations | Notable good / bad ties per player | 1.70 / 0.40 | 1.5–3 / 0.3–1 | ok |
| relations | Hostile pairs per roster | 0.43 | 0–3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.31 | 0–0.3 | watch (just over) |
| room | Team leaders per team | 2.04 | 1.2–2.6 | ok |
| room | Teams with one leader or none | 30 % | 5–35 % | ok |
| room | Leaders aged 26–32 / stars, QBs or veterans | 83 % / 100 % | 55–100 / 70–100 | ok |
| room | Toxic / Electric rooms a season (league) | 0 / 0 | 1–2 each | watch (choice 2) |
| room | Chemistry share, high-continuity minus low | 0.20 | 0.08–0.5 | ok |
| room | Room measures' points a game, best minus worst | 2.27 | 2–7 | ok |
| room | Players Happy / Content / Unsettled / Unhappy / Checked out | 4.5 / 95.1 / 0.4 / 0 / 0 % | 15–35 / 35–55 / 10–26 / 4–14 / 1–6 | watch (choice 2) |
| promises | Promises made per team a season | 19.2 | 0.5–6 | watch (choice 3) |
| promises | Kept (% of judged) | 86 % | 55–95 % | ok |
| promises | Broken after he met it | 7.2 % | 0–5 % | watch |
| promises | Conditional promises met | 20 % | 40–60 % | watch |
| promises | Credibility, lowest / highest team | 100 / 100 | 15–70 / 50–99 | watch (choice 3) |
| talks | One-on-ones per team a week | 2.18 | 1–3 | ok |
| talks | Lands: reassure / explain / praise / challenge / promise | 62 / 76 / 63 / 94 / 83 % | 40–70 % | watch for explain, challenge, promise |
| talks | Team meetings per team a season | 4.06 | 1–6 | ok |
| mentoring | Young players with a mentor, AI teams | 14 % | 40–70 % | watch (choice 7) |
| mentoring | Work ethic / professionalism mean, change | +0.10 / +0.26 | ±0.5 | ok |
| mentoring | Trait drifts past their season limit | 0 | 0 | ok |
| escalation | Minor / Major / Extreme breaks per team a season | 4.74 / 1.59 / 0.17 | 4–8 / 1–3 / 0–0.5 | ok |
| escalation | Repeat breaks within 6 weeks | 10.8 % | 0–15 % | ok |
| escalation | Good events per team a season | 2.83 | 2–5 | ok |
| escalation | Ultimatums per team a season | 0.37 | 0–1 | ok |
| escalation | Holdouts turned public trade demands | 0 | 0–4 | ok |
| approval | Words in use: players / staff / media (of 5) | 3.6 / 3.0 / 3.6 | 3–5 | ok |
| approval | Teams whose Players word differs from buy-in's | 39 % | 15–60 % | ok |

The watch rows share two causes: morale sits at Content (choice 2), and head coaches promise and keep too easily
(choice 3), which also lifts talk landing rates. Both are tuning, not structure.

## Choices to confirm

1. **Branch base.** `mgmt/group7` starts from `mgmt/people-and-grades` (items 15–22 plus #62 and London), not main,
   because main doesn't have those yet and you asked to merge main only on your word.
2. **Morale reads 96 % Content.** It's as built (#87 F1 says morale needs its own pass). So the Room never reaches
   Electric or Toxic, and the F5 level-share rows are watch. The Room's machinery is tested. A morale pass would
   bring the extremes to life.
3. **Promises run hot once talks make them** (G4: about 19 a team a season over 20 seasons; target 0.5–6). Head
   coaches pick Promise when it reads best and keep nearly all of them, so credibility piles up near 100. Options:
   - make Promise a later resort (only when Explain or Reassure read poorly);
   - give kept promises less credibility.
4. **Placeholder game grades** for #7's conditions come from overall plus noise until the sim grades plays. That
   leaks a little of his overall through the grade.
5. **Relationships as a coaches' secondary rating** (#87 A5) isn't in `staff.json`. It would reshuffle every seeded
   league (the #89 problem); coaches' Relationships still speed chemistry.
6. **Not built, because their sources don't exist yet:**
   - form and recognition morale reasons (season grades, awards);
   - public words (#55);
   - leaders first before trades (needs the UI's decision flow);
   - coaches leaving and hiring interest from staff approval (#16);
   - "telling him first" before a rest (needs a talk the UI offers before a benching).
7. **Mentoring coverage:** about a fifth of young players get a mentor (target 40–70 %). Staff never pick a mentor
   they read as worse on work ethic or professionalism, and that read is fogged. Loosen it, or keep the strict rule?

## Where the design was hard to build as written

- **#87's pair counts "snaps together"** need the sim; starts together stand in. Practice time comes from when both
  joined, rather than a stored count for every pair (a stored count would be millions of pairs over 20 seasons).
- **#6's "skips voluntary work" and "sulks"** are visible only through the practice grade and the log, since
  attendance isn't modelled.
- **#41's Staff group** has little to read until #13 (staff mood) and #16 (the carousel) exist: results and firings
  move it for now.
