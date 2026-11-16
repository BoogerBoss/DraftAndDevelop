# Pro rules review 01 — On-field playing rules

Compares current real pro (NFL) on-field rules (2024–2026 seasons) with our design in
[`01-league-and-world.md` → Rule settings (#20)](../../design/01-league-and-world.md#rule-settings-20).
Everything is paraphrased. Exact values are given as a guide for the *Modern pro* preset. *Classic pro* can keep
pre-2024 values.

Status key: **Covered** = our rule settings already include it · **Missing** = should be added as a setting or
behaviour · **Different on purpose** = our design intentionally differs · **Later** = not needed for v1.

Source keys (full links at the bottom): **RB26** = official 2026 NFL rulebook · **RC26** = 2026 rule-change list ·
**FZ26** = Football Zebras 2026 summary · **DK24** = NFL.com dynamic-kickoff explainer (2024) · **DK25** = 2025 kickoff
reports (Falcons / Deseret / PFN) · **OT25** = 2025 overtime / tush-push reports · **HD** = hip-drop ban reports ·
**HS** = NFL health & safety rule history · **VR** = NFL video rulebook pages · **CATCH** = catch-rule explainers
(PFT 2025, PFN) · **DIG** = NFL.com 2025 rulebook part 2 / distance penalties.

| Rule / topic | How the pro rule works (1–2 lines) | Our design | Status | Notes / suggestion | Source |
|---|---|---|---|---|---|
| **Scoring** | | | | | |
| Point values | TD 6, FG 3, safety 2, PAT kick 1, 2-pt try 2. | Points for TD / FG / safety / PAT / 2-pt | Covered | — | RB26 Rule 11 |
| PAT distance | The kick try is snapped from the 15 (about a 33-yard kick) since 2015. | PAT distance | Covered | Classic pro = 2-yard line, Modern pro = 15. | RB26 11-3; HS |
| 2-pt try spot | Snapped from the 2-yard line. | 2-pt spot | Covered | — | RB26 11-3 |
| Defence scores on a try | If the defence gets the ball on a try and returns it to the other end zone, it scores 2. | Defensive return of PAT / 2-pt on/off | Covered | — | RB26 11-3 |
| One-point safety on a try | Rare case: a safety during a try scores 1 point. | Not listed | Later | Edge case. Put it in the try-scoring table when the scoring code is written. | RB26 11-3 |
| Free kick after a safety | The team that gave up the safety kicks off from its own 20 (punt, drop-kick or place kick). Under the dynamic kickoff a tee is allowed, and the same zones apply. | Not listed | Missing | Add a **safety-kick spot** and a "tee allowed" flag to Kickoffs. | DK24; RB26 Rule 6 |
| **Game timing and clock** | | | | | |
| Quarter length | Four 15-minute quarters. | Quarter length | Covered | — | RB26 Rule 4 |
| Play clock | 40 seconds from the end of a play. 25 seconds after administrative stoppages (timeouts, penalties, change of possession, etc.). | Play clock (40/25) | Covered | The sim must know *which* clock applies after each kind of stoppage. | RB26 4-6 |
| Two-minute warning | An automatic stoppage at 2:00 of the 2nd and 4th quarters. | Two-minute warning on/off | Covered | — | RB26 4-3 |
| Timeouts | 3 per half. Extra timeouts after the third are charged as delay of game. | Timeouts per half | Covered | Add the excess-timeout penalty to the penalty table. | RB26 4-5 |
| Out-of-bounds clock restart | A runner going out of bounds stops the clock. The clock restarts on the ready signal **except** in the last 2:00 of the 1st half and the last 5:00 of the 2nd half. | Not explicit ("accelerated clock" is a different thing) | Missing | Add **OOB clock restart on/off + the protected windows (2:00 / 5:00)**. This is the biggest clock-management rule. | RB26 4-3 |
| Clock on first downs | Pro: the clock does **not** stop for a first down. College: it stops briefly on first downs in the last 2 minutes of each half. | Clock stops on first down (on/off); College preset | Covered | Make it a window (always / last 2:00 / never), not just on/off. | RB26 4-3 |
| 10-second runoff | Inside the last minute of a half, a foul that stops the clock, or an injury when the team has no timeouts left, means 10 seconds are taken off. The team can use a timeout to avoid it. | 10-second runoff rule | Covered | Also covers the injury case and the "use a timeout to avoid it" option. | RB26 4-7 |
| Untimed down | A half cannot end on an accepted defensive foul. The offence gets one more untimed down. (Some offensive fouls also qualify.) | Not listed | Missing | Add an **untimed-down rule** flag. It's needed for correct end-of-half results. | RB26 4-8 |
| Spike and kneel-down | A spike to stop the clock is legal and is not grounding (it's an exception). A kneel-down ends the play. | Not listed | Missing (behaviour) | Clock-management AI behaviour. No rule setting is needed except the grounding exception. | RB26 8-2 |
| Overtime | Regular season (since 2025): 10 minutes, both teams get a possession, then sudden death, and ties are allowed. Playoffs: 15-minute periods, both teams possess, no ties. | OT format, length, ties, separate playoff format | Covered | Modern pro: both-teams-possess in both the regular season and the playoffs, 10/15 minutes. | OT25; RB26 16 |
| **Kickoffs (dynamic kickoff, 2024–26)** | | | | | |
| Kickoff spot and alignment | The kicker kicks from his own 35. The other 10 kickers line up at the opponent's 40. The receivers set up in a 30–35 "setup zone", with up to two returners deep. Nobody but the returners may move until the ball hits the ground or a player in the landing zone. | Kickoff spot; kickoff style (classic / modern set-up alignment) | Covered | Store the alignment numbers (kicker line, cover line, setup zone, number of returners) as data inside the "modern" style. | DK24 |
| Setup-zone rules (2026) | Now 5 receivers must have a foot on the restraining line (was 6), up to 4 "floaters" may line up off it, and they may not all overload one side. | Part of kickoff style | Covered | Make these counts data so committee votes can change them. | RC26; FZ26 |
| Landing zone | The ball must land between the receiving goal line and the 20. A kick that lands there must be played (returned or downed). | Not explicit | Missing | Add **landing-zone depth**. | DK24; DK25 |
| Touchback spots (multiple) | In the air into the end zone or out the back → 35 (was 30 in 2024). Lands in the zone, rolls in and is downed → 20. Short of the landing zone, or out of bounds → 40. | Single "touchback spot" | Missing | Split into **end-zone touchback spot / bounce-in downed spot / short-kick spot / out-of-bounds spot**. | DK25; DK24 |
| Kickoff from the 50 after a penalty | Since 2026, a touchback or out-of-bounds kick from the 50 is spotted at the 20 (was 25), which removes the reason to kick it out on purpose. | Not explicit | Missing | Add a **penalty-moved kick spot override**. Small. | RC26; FZ26 |
| Fair catch on kickoffs | Not allowed on dynamic kickoffs. Under the old (2023) kickoff, a fair catch inside the 25 counted as a touchback at the 25. | Fair-catch-for-touchback on/off | Covered | Classic pro = on (25). Modern pro = fair catch off on kickoffs. | DK25 |
| Onside kick | It must be declared in advance and uses the traditional alignment. 2024: only allowed in the 4th quarter when trailing. 2025: any time when trailing. **2026: may be declared at any time.** | Onside kick rules | Covered | The data needs: declaration required; allowed when (any / trailing / 4th quarter trailing). | DK24; RC26 |
| 4th-and-long alternative to onside | Proposed in the NFL (a 4th-and-20 scrimmage play) but **not adopted**. Used in some spring leagues. | Alternative 4th-and-long option | Different on purpose | Fine as a Custom option, and a natural committee-vote topic. Keep it off in pro presets. | OT25 (proposal coverage) |
| **Punts and fair catches** | | | | | |
| Punt fair catch | The receiver signals and catches → dead ball at the spot, with no contact allowed. Interfering with the catch (kick-catch interference) = 15 yards. | Kick catch interference in penalties | Covered | — | RB26 10-1; DIG |
| Punt touchback | A punt into the end zone → touchback at the 20. | Touchback spots (punt) | Covered | — | RB26 |
| Muffs and first touching | Kickers may down a punt but can't advance it. If a kicker touches the ball first beyond the line, the receivers can take the ball at that spot. A muffed punt recovered by the kickers is their ball. | Not listed | Missing (behaviour) | Kick-recovery logic. Not a setting, but the sim needs it. | RB26 9-1 |
| Fair-catch kick | After a fair catch, a team may try a free-kick field goal (untimed if the clock ran out). | Not listed | Later | Rare. A fun option for Custom. | RB26 11-4 |
| Roughing vs running into the kicker | Roughing = 15 yards + automatic first down. Running into the kicker = 5 yards. | "etc." in penalties | Covered | List both explicitly as separate penalties. | DIG; RB26 12-2 |
| **Field goals** | | | | | |
| Missed-FG spot | The defence gets the ball at the spot of the kick (or the 20 if that's closer to the goal line). | Missed-FG spot | Covered | — | RB26 11-4 |
| Blocked kick / long-snapper protection | A blocked kick behind the line can be advanced by anyone. The snapper is protected from direct contact on kicks. Leaping over the line is a foul. | Not listed | Later | Add as penalties (leaping, snapper contact) when special teams are built. | RB26 12-2 |
| **Downs, spots and possession** | | | | | |
| Downs and distance | 4 downs to gain 10 yards. | Number of downs; yards to gain | Covered | — | RB26 Rule 5 |
| Hash marks | Pro hashes are narrow (in line with the goalposts). College hashes are wide. | Hash-mark width | Covered | — | RB26 Rule 1 |
| Down by contact | Pro: the runner is down only when contacted by an opponent (or when his own progress is stopped). Untouched, he may get up and keep running. | Down by contact required | Covered | — | RB26 7-2 |
| Forward progress | The ball is spotted where forward progress stopped, not where it ended up after being pushed back. | Not explicit | Missing (behaviour) | Core spotting rule for the sim. Not a setting. | RB26 7-2 |
| Tush push / push-the-runner | Pushing or pulling the runner is legal (the 2025 ban vote failed 22–10). | Not listed | Later | Good committee-vote candidate. Add a "push runner allowed" flag when the committee is built. | OT25 |
| **Passing** | | | | | |
| Legal forward pass | One forward pass per down, thrown from behind the line. Breaking either rule = illegal forward pass (5 yards + loss of down, from the spot). | Not explicit | Missing | Add the **illegal forward pass** penalty and a "passes per down" value (default 1). | RB26 8-1 |
| Backward pass | A lateral can be thrown any time. A dropped lateral is live and can be recovered by either team. | Not listed | Missing (behaviour) | Sim behaviour. No setting needed. | RB26 8-4 |
| Ineligible man downfield | Linemen may not be more than 1 yard past the line on a forward pass that crosses the line (college allows 3). 5 yards. | Not listed | Missing | Add **ineligible-downfield distance** (pro 1 yard, college 3) for RPO play. | RB26 8-2; DIG |
| Intentional grounding | Throwing to no eligible receiver to avoid a sack = loss of down + 10 yards or the spot of the foul. In the end zone it's a safety. There's an exception outside the tackle box if the pass reaches the line. | Intentional-grounding strictness | Covered | Make the tackle-box exception a flag. | RB26 8-2 |
| **Catch rules** | | | | | |
| Catch definition | Control + two feet (or another body part) down in bounds + time for a football move. In 2025 the football-move wording was tightened. Going to the ground, he must keep control through the landing. | Feet in bounds (1 or 2) | Covered (partly) | Add a **catch-strictness** value (going-to-ground / football move). It drives the incompletion rate on contested catches. | CATCH |
| **Fumbles and recoveries** | | | | | |
| Fumble advance | Either team may recover and advance a fumble. | Not listed | Covered (default behaviour) | — | RB26 8-7 |
| 4th-down / two-minute fumble rule | On 4th down, or in the last 2:00 of either half, only the fumbling player may recover and advance an offensive fumble. If a teammate recovers, the ball goes back to the spot of the fumble. | Not listed | Missing | Add a **"fumble-advance restriction"** flag. It stops the "Holy Roller" style play. | RB26 8-7 |
| Fumble through the end zone | An offensive fumble forward out of the opponent's end zone = touchback, defence's ball. | Not listed | Missing | Add an **end-zone fumble result** setting (touchback vs return to spot). The committee often discusses it. | RB26 8-7 |
| Fumble out of bounds | Goes back to the fumbling team at the spot where it went out (a forward fumble goes back to the spot of the fumble). | Not listed | Missing (behaviour) | Sim spotting logic. | RB26 8-7 |
| **Pass interference and contact** | | | | | |
| Defensive pass interference | Spot foul + automatic first down. If the foul is in the end zone, the ball goes to the 1. | PI as spot foul or fixed yardage | Covered | College preset = 15-yard cap. | DIG; RB26 8-5 |
| Offensive pass interference | 10 yards from the previous spot. No loss of down. | Penalty table | Covered | — | DIG |
| Illegal contact | Defenders may not contact receivers beyond 5 yards before the ball is thrown. 5 yards + automatic first down. | Illegal contact distance | Covered | — | DIG |
| Defensive holding / illegal use of hands | 5 yards + automatic first down. | Penalty table | Covered | — | DIG |
| **Common penalties (yardage / auto 1st down)** | | | | | |
| Pre-snap fouls | False start, offside, encroachment, neutral-zone infraction, delay of game, illegal formation / shift / motion, too many men: 5 yards each. | Penalty table | Covered | — | DIG |
| Blocking fouls | Offensive holding 10. Block in the back 10. Clipping, chop block and low block on kicks 15. Tripping 10. | Penalty table ("illegal block") | Covered | Split "illegal block" into its separate fouls. | DIG |
| Personal fouls | Face mask, unnecessary roughness, unsportsmanlike (incl. taunting): 15. Fouls by the defence also give an automatic first down. Two unsportsmanlike fouls by one player = ejection. | Penalty table | Covered | Add an **ejection-after-N-unsportsmanlike** value. | DIG; RB26 12-3 |
| Enforcement mechanics | Half-the-distance-to-the-goal limit. Fouls are enforced from the previous spot, the spot of the foul or the end of the run (the "all-but-one" principle). Offsetting fouls. The other team may accept or decline. Some fouls add loss of down. Some fouls on scoring plays can be carried over to the try or the kickoff. | "spot of foul rules"; per-penalty yards / auto 1st | Missing (partly) | Add per-penalty **enforcement spot, loss-of-down flag, half-distance rule, carry-over-on-score**, plus accept/decline AI. This is the backbone of any penalty system. | RB26 Rule 14 |
| **Player safety** | | | | | |
| Roughing the passer | A passer in passing posture is defenceless. No hits to the head or neck, no low hits, and no landing on him with most of your body weight. 15 yards + automatic first down. Flagrant hits = ejection. | RTP strictness | Covered | — | VR (Roughing the Passer) |
| Defenseless-player protection | Protected groups include passers, receivers making a catch, kick returners catching the ball, players on the ground, and others. Forcible blows to the head or neck are banned. 15 yards (+ automatic first down if by the defence). | Not explicit | Missing | Add a **defenseless-player rule** (on/off + strictness). It's the umbrella for many safety fouls. | RB26 12-2-9; HS |
| Use of the helmet | Lowering the head to start contact with the helmet against an opponent = 15 yards + automatic first down if by the defence. May lead to ejection. | Helmet-contact / targeting with ejections | Covered | Pro has no automatic ejection (unlike college targeting). Keep the ejection rule per preset. | VR (Use of Helmet) |
| Horse collar | Grabbing inside the collar, or the jersey at the nameplate or above, and pulling the runner down = 15 yards + automatic first down. | Penalty table | Covered | — | VR (Horse Collar) |
| Hip-drop tackle (2024) | Banned since 2024: grabbing the runner, swivelling and dropping your weight onto his legs. 15 yards + automatic first down. Mostly handled by fines, and the definition was widened in 2025. | Not listed | Missing | Add a **hip-drop ban** (on in Modern, off in Classic). The tackle animation choice and the foul rate both read it. | HD |
| League-office ejections (2026) | The replay centre can now advise ejections for flagrant acts even without a flag. If no foul was called, there's no yardage. | Ejections on/off | Later | Ties to the replay group, not core v1. | RC26; FZ26 |

## Top gaps

1. **Out-of-bounds clock restart + 2:00 / 5:00 protected windows**: add it to Game timing. End-game clock management doesn't work without it.
2. **Penalty enforcement engine** (enforcement spot, half-distance, loss of down, accept/decline, carry-over on scores): add per-penalty data fields.
3. **Untimed down after an accepted defensive foul at 0:00**: add a flag. It's needed for correct end-of-half results.
4. **Dynamic-kickoff touchback spots**: split the single touchback spot into end-zone (35) / bounce-in downed (20) / short-kick and out-of-bounds (40), plus landing-zone depth.
5. **Hip-drop tackle ban**: add it as a player-safety rule (Modern on, Classic off).
6. **Defenseless-player rule**: add an umbrella safety setting that groups passer, receiver and returner protections.
7. **4th-down / two-minute fumble rule and end-zone fumble result**: add both as Downs/Fumble settings.
8. **Ineligible man downfield distance** (1 yard pro / 3 yards college): add it to Passing, and to the College preset.
9. **Safety-kick spot and penalty-moved kick spot** (from the 50 → 20 in 2026): add them to Kickoffs.
10. **Onside rule as structured data** (declaration required; allowed when = any / trailing / 4th quarter trailing): update the setting to match the 2024 → 2026 changes.

## Sources

- RB26 — Official 2026 NFL Rulebook: https://operations.nfl.com/the-rules/nfl-rulebook/index.html
- RC26 — NFL Operations, 2026 rule changes: https://operations.nfl.com/rules-officiating/2025-nfl-rulebook
- FZ26 — Football Zebras, 2026 approved rule changes: https://www.footballzebras.com/2026/04/nfl-owners-approve-rule-changes-for-the-2026-season/
- CBS Sports, 2026 rule changes: https://www.cbssports.com/nfl/news/nfl-rule-changes-2026
- DK24 — NFL.com, explaining the dynamic kickoff (2024): https://www.nfl.com/news/2024-nfl-season-explaining-rules-for-new-dynamic-kickoff
- DK25 — Falcons, 2025 touchback change: https://www.atlantafalcons.com/news/dynamic-kickoff-touchback-rule-change-2025 ; Deseret News: https://www.deseret.com/sports/2025/08/08/understanding-new-nfl-kickoff-rules-2025-season/ ; Pro Football Network: https://www.profootballnetwork.com/nfl-dynamic-kickoff-permanent-2025-rule-changes/ ; NFL Ops: https://edge-operations.nfl.com/updates/the-game/dynamic-kickoff-back-and-better-in-second-season
- OT25 — Shaw Local (2025 OT change, tush-push postponement): https://www.shawlocal.com/bears/2025/04/01/nfl-approves-overtime-rule-change-at-league-meetings-postpones-tush-push-vote ; CBS Pittsburgh (tush-push vote): https://www.cbsnews.com/pittsburgh/news/nfl-tush-push-vote-ban-philadelphia-eagles
- HD — NBC News, hip-drop ban approved: https://www.nbcnews.com/news/sports/nfl-owners-unanimously-approve-rule-banning-hip-drop-tackle-rcna145042 ; PFT, 2025 definition tweak: https://nbcsports.com/nfl/profootballtalk/rumor-mill/news/nfl-tweaks-definition-of-hip-drop-tackle-allowing-for-more-fines-in-2025
- HS — NFL health & safety rule changes since 2002: https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002
- VR — NFL video rulebook: https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/roughing-the-passer ; https://operations.nfl.com/the-rules/nfl-video-rulebook/horse-collar ; https://operations.nfl.com/the-rules/nfl-video-rulebook/use-of-helmet
- CATCH — PFT, 2025 football-move wording: https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/2025-nfl-rules-contain-subtle-change-to-football-move-definition ; PFN explainer: https://www.profootballnetwork.com/what-is-a-catch-in-the-nfl-a-look-at-the-leagues-rule-and-why-its-so-controversial/
- DIG — NFL.com 2025 rulebook part 2 (distance penalties): https://www.nfl.com/news/2025-rulebook-part-2

*Note:* rows citing RB26 with an article number point to the rulebook section from general knowledge of its
structure. The specific article pages weren't all fetched, so check the exact numbers before quoting them in design docs.
