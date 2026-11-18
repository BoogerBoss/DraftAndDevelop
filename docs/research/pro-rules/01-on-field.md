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
| Play clock | 40 s from the end of a play. 25 s after a change of possession, team timeout, two-minute warning, end of period, penalty enforcement, free kicks. Resets: **30 after any 10-s runoff**; **40** after a reversal with no runoff, a picked-up flag, or a defensive time-saving foul / excess timeout; below 10 → 10; otherwise an interrupted play clock resumes. | Play clock (40/25) | Covered (detail added 2026-11-17) | Store the reset table as data. | RB26 4-6-1 to 4-6-3 |
| Two-minute warning | Stoppage at the **end of the last down snapped before 2:00** of the 2nd and 4th quarters (the clock can run under 2:00 during that play). Many clock rules switch on from this moment. | Two-minute warning on/off | Covered (fixed 2026-11-17) | Trigger at the end of the down, not at exactly 2:00. | RB26 3-41, 4-3 |
| Timeouts | 3 per half. Extra timeouts after the third are charged as delay of game. | Timeouts per half | Covered | Add the excess-timeout penalty to the penalty table. | RB26 4-5 |
| Out-of-bounds clock restart | A runner going out of bounds stops the clock. The clock restarts on the ready signal **except** in the last 2:00 of the 1st half and the last 5:00 of the 2nd half. | Not explicit ("accelerated clock" is a different thing) | Missing | Add **OOB clock restart on/off + the protected windows (2:00 / 5:00)**. This is the biggest clock-management rule. | RB26 4-3 |
| Clock on first downs | Pro: the clock does **not** stop for a first down. College: it stops briefly on first downs in the last 2 minutes of each half. | Clock stops on first down (on/off); College preset | Covered | Make it a window (always / last 2:00 / never), not just on/off. | RB26 4-3 |
| 10-second runoff | **From the two-minute warning** (not the last minute), the offence may not save time with a foul that stops the clock, grounding, an illegal pass, a backward pass thrown out of bounds, spiking/throwing the ball after the down, or batting/kicking it out: 5 yards + 10 s off, play clock 30, clock starts on the ready signal. The offence may use a timeout instead. The defence may decline the yards, which also cancels the runoff. Same acts by the defence: no runoff, play clock 40. Also: a mandatory runoff after a replay reversal or picked-up flag that should have left the clock running (can't be declined; a timeout stops it); illegal substitution with time in = 5 + runoff; a defensive time-saving foul in the last 40 s ends the half unless the defence has timeouts. A half can end on a runoff. | 10-second runoff rule | **Fixed 2026-11-17** (said "last minute") | Rules data: window starts at the two-minute warning; list of time-saving acts; runoff seconds; play-clock reset. | RB26 4-7-1 to 4-7-4 |
| Untimed down | A half can't end on an accepted live-ball defensive foul: the **offence may choose** an untimed down (in Q1/Q3 the penalty just carries over). Some offensive fouls let the defence ask for one; double fouls extend the half with exceptions. Several untimed downs in a row are possible. A TD on the last play still gets its try unless it's sudden death or the try can't change the result. | Not listed | Missing | Add an **untimed-down rule** flag plus the exceptions as data. | RB26 4-8-2 |
| Spike and kneel-down | A spike to stop the clock is legal and is not grounding (it's an exception). A kneel-down ends the play. | Not listed | Missing (behaviour) | Clock-management AI behaviour. No rule setting is needed except the grounding exception. | RB26 8-2 |
| Overtime | Regular season (since 2025): one 10-minute period with a **hard cap** (the game ends tied even mid-drive), both teams get a chance, then sudden death. Playoffs: 15-minute periods until someone scores, no ties. The "chance to possess" counts **only on kicking plays**, so an onside recovery by the kicking team uses up the receivers' chance. If team 1 scored and team 2 turns it over, the down plays out and a return score counts. Details in [02](02-game-operations.md). | OT format, length, ties, separate playoff format | Covered (detail added 2026-11-17) | Modern pro: both-teams-possess in both the regular season and the playoffs, 10/15 minutes. | OT25; RB26 16-1 |
| **Kickoffs (dynamic kickoff, 2024–26)** | | | | | |
| Kickoff spot and alignment | The kicker kicks from his own 35. The other 10 kickers line up at the opponent's 40. The receivers set up in a 30–35 "setup zone", with up to two returners deep. Nobody but the returners may move until the ball hits the ground or a player in the landing zone. | Kickoff spot; kickoff style (classic / modern set-up alignment) | Covered | Store the alignment numbers (kicker line, cover line, setup zone, number of returners) as data inside the "modern" style. | DK24 |
| Setup-zone rules (2026) | Now 5 receivers must have a foot on the restraining line (was 6), up to 4 "floaters" may line up off it, and they may not all overload one side. | Part of kickoff style | Covered | Make these counts data so committee votes can change them. | RC26; FZ26 |
| Landing zone | The ball must land between the receiving goal line and the 20. A kick that lands there must be played (returned or downed). | Not explicit | Missing | Add **landing-zone depth**. | DK24; DK25 |
| Touchback spots (multiple) | In the air into the end zone and downed or out the back, or hits the goalpost → **35**. Lands in the landing zone, then is downed in the end zone **or goes out the back** → **20**. Short of the landing zone (dead at once, no return) or out of bounds → receivers' ball **25 yards from the kick spot** (30 on a safety kick): the 40 only for a normal kickoff from the 35; a safety kick out of bounds goes to the kickers' 50. | Single "touchback spot" | Missing (corrected 2026-11-17) | Store as offsets from the kick spot, not fixed yard lines: **in-air touchback / bounce-in touchback / short-or-OOB offset (25; 30 on a safety kick)**. | RB26 6-1-5, 6-2-4; DK25 |
| Kickoff from the 50 after a penalty | Since 2026, a **touchback** on a kick from the 50 is spotted at the 20. Out of bounds isn't covered by this rule (still 25 yards from the kick spot). | Not explicit | Missing (corrected 2026-11-17) | Add a **touchback override when the kick spot is the 50**. Small. | RB26 6-1-5; RC26 |
| Fair catch on kickoffs | **Allowed** (Rob confirmed, 2026-11-17; matches the 2026 rulebook). A receiver may fair-catch a kickoff that hasn't hit the ground: dead at the spot, receivers' ball there, no return. The usual fair-catch rules apply: invalid signal = dead when caught + 5 yards; a signaller may not block (15); kick-catch interference = 15. Under the old (2023) kickoff, a fair catch inside the 25 counted as a touchback at the 25. | Fair catch on kickoffs on/off; fair-catch-for-touchback on/off | Covered (decided 2026-11-17) | **Modern pro = fair catch on, ball at the spot of the catch.** Classic pro = fair catch inside the 25 → 25. Returner AI decides fair catch vs return. | RB26 10-2-1, 6-3-1 |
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
| Ineligible man downfield | An ineligible player may not be fully more than 1 yard past the line **before a legal forward pass is thrown** (college allows 3). The 2026 text has **no "pass crosses the line" condition**; blockers engaged within 1 yard may be pushed past it. 5 yards from the previous spot. Blocking downfield before the pass is OPI (10). | Not listed | Missing (corrected 2026-11-17) | Add **ineligible-downfield distance** (pro 1 yard, college 3) for RPO and screen play. | RB26 8-3-1, 8-3-2 |
| Intentional grounding | Throwing to no eligible receiver to avoid a sack = loss of down + 10 yards or the spot of the foul. In the end zone it's a safety. There's an exception outside the tackle box if the pass reaches the line. | Intentional-grounding strictness | Covered | Make the tackle-box exception a flag. | RB26 8-2 |
| **Catch rules** | | | | | |
| Catch definition | In order: control, then both feet (or another body part, not hands) down in bounds, then a football act **or enough time to make one**. He must survive the ground only if he went down before that. A receiver held up and carried out before landing still gets the catch. Simultaneous catch → offence. A completed catch that comes loose before he's down is a **fumble**. | Feet in bounds (1 or 2) | Covered (partly) | Add a **catch-strictness** value. The sim must resolve catch vs fumble in this order. | RB26 3-2-7, 8-1-3; CATCH |
| **Fumbles and recoveries** | | | | | |
| Fumble advance | Either team may recover and advance a fumble. | Not listed | Covered (default behaviour) | — | RB26 8-7 |
| 4th-down / two-minute fumble rule | **From the two-minute warning** of either half **and on every try**, a fumble by **either team** (including on a return) may be advanced by opponents, but only the fumbler may recover and advance for his own team. A teammate's recovery is dead at the fumble spot, or at the recovery spot if that's behind it. The 4th-down version applies to the offence only, on scrimmage plays. A 4th-down fumble out of bounds short of the line to gain gives the defence the ball. | Not listed | Missing (corrected 2026-11-17) | Add a **"fumble-advance restriction"** with: window (from the two-minute warning), tries on/off, both teams, 4th-down offence-only. | RB26 8-7-3, 8-7-5, 8-7-6 |
| Fumble through the end zone | An offensive fumble forward out of the opponent's end zone = touchback, defence's ball. | Not listed | Missing | Add an **end-zone fumble result** setting (touchback vs return to spot). The committee often discusses it. | RB26 8-7 |
| Fumble out of bounds | Goes back to the fumbling team at the spot where it went out (a forward fumble goes back to the spot of the fumble). | Not listed | Missing (behaviour) | Sim spotting logic. | RB26 8-7 |
| **Pass interference and contact** | | | | | |
| Defensive pass interference | Spot foul + automatic first down. In the end zone: the 1, **unless the previous spot was inside the 2, then half the distance** (still a first down). No PI on an uncatchable pass. A defensive personal foul during a pass may be added after the catch. | PI as spot foul or fixed yardage | Covered (detail added 2026-11-17) | College preset = 15-yard cap. | RB26 8-5, 14-4-5 |
| Offensive pass interference | 10 yards from the previous spot. No loss of down. | Penalty table | Covered | — | DIG |
| Illegal contact | Defenders may not contact receivers beyond 5 yards before the ball is thrown. 5 yards + automatic first down. | Illegal contact distance | Covered | — | DIG |
| Defensive holding / illegal use of hands | 5 yards + automatic first down. | Penalty table | Covered | — | DIG |
| **Common penalties (yardage / auto 1st down)** | | | | | |
| Pre-snap fouls | False start, offside, encroachment, neutral-zone infraction, delay of game, illegal formation / shift / motion, too many men: 5 yards each. | Penalty table | Covered | — | DIG |
| Blocking fouls | Offensive holding 10. Offensive illegal use of hands (to the head/neck) 10. Block in the back 10. Clipping, chop block, block below the waist, peel-back, crackback and blindside block 15. **Tripping 15** (a personal foul). Holding by either side on a punt that crosses the line = 10. | Penalty table ("illegal block") | Covered (tripping was wrong at 10; fixed 2026-11-17) | Split "illegal block" into its separate fouls. | RB26 12-1, 12-2 |
| Personal fouls | Face mask, unnecessary roughness, unsportsmanlike (incl. taunting): 15. Fouls by the defence also give an automatic first down. Two of these by one player = ejection: **punch/kick thrown, abusive language, taunting** (any mix, even if declined). Unsportsmanlike fouls go from the succeeding spot. | Penalty table | Covered | Add an **ejection-after-N-unsportsmanlike** value with the counting fouls listed. | RB26 12-3, 12-4-1 |
| Enforcement mechanics | Half-the-distance-to-the-goal limit. Fouls are enforced from the previous spot, the spot of the foul or the end of the run (the **"three-and-one"** principle; full model in the 2026 additions below). Offsetting fouls. The other team may accept or decline. Some fouls add loss of down. Some fouls on scoring plays can be carried over to the try or the kickoff. | "spot of foul rules"; per-penalty yards / auto 1st | Missing (partly) | Add per-penalty **enforcement spot, loss-of-down flag, half-distance rule, carry-over-on-score**, plus accept/decline AI. This is the backbone of any penalty system. | RB26 Rule 14 |
| **Player safety** | | | | | |
| Roughing the passer | A passer in passing posture is defenceless. No hits to the head or neck, no low hits, and no landing on him with most of your body weight. 15 yards + automatic first down. Flagrant hits = ejection. | RTP strictness | Covered | — | VR (Roughing the Passer) |
| Defenseless-player protection | Protected groups include passers, receivers making a catch, kick returners catching the ball, players on the ground, and others. Forcible blows to the head or neck are banned. 15 yards (+ automatic first down if by the defence). | Not explicit | Missing | Add a **defenseless-player rule** (on/off + strictness). It's the umbrella for many safety fouls. | RB26 12-2-9; HS |
| Use of the helmet | Lowering the head to start contact with the helmet against an opponent = 15 yards + automatic first down if by the defence. May lead to ejection. | Helmet-contact / targeting with ejections | Covered | Pro has no automatic ejection (unlike college targeting). Keep the ejection rule per preset. | VR (Use of Helmet) |
| Horse collar | Grabbing inside the collar, or the jersey at the nameplate or above, and pulling the runner down = 15 yards + automatic first down. | Penalty table | Covered | — | VR (Horse Collar) |
| Hip-drop tackle (2024) | Banned since 2024: grabbing the runner, swivelling and dropping your weight onto his legs. 15 yards + automatic first down. Mostly handled by fines, and the definition was widened in 2025. | Not listed | Missing | Add a **hip-drop ban** (on in Modern, off in Classic). The tackle animation choice and the foul rate both read it. | HD |
| League-office ejections (2026) | League officiating staff can order an ejection for a flagrant act, even one that wasn't flagged, before the next snap. **It still costs 15 yards.** | Ejections on/off | Later | Corrected 2026-11-17 (we said no yardage). Ties to the replay group. | RB26 19-2; RC26 |

## 2026 rulebook additions (checked 2026-11-17)
Missing rules found in the full 2026 rulebook. Details and every article reference are in
[rulebook-2026-check.md](../rulebook-2026-check.md), parts 1–3. All become rules data with the pro value as default.

**Clock**
- **Restart after a foul:** the clock restarts as if no foul happened, except on the snap after the 1st-half two-minute
  warning, in the last 5:00 of the game, and after any **offensive pre-snap foul in Q4 or regular-season OT** (4-3-2e).
- **Out of bounds after a change of possession:** clock always restarts on the snap (4-3-2a).
- **Clock stops** after every free-kick down and every down with a change of possession, incl. a failed 4th down and a
  missed FG (4-4). On a kickoff it starts only when the ball is legally touched in the field of play (4-3-1).
- **Injury after the two-minute warning:** the injured team is charged its own timeout if it has one; only with none
  left is it an excess timeout (first free, possible runoff; later ones 5 yards). Exempt if the injury came from an
  opponent's foul or on a down with a change of possession, score, free kick or try (4-5-4).
- **Excess / illegal timeouts:** one timeout per team per dead ball. Icing the kicker with an illegal timeout = 15 (12-3-1v).
- **Field goal** takes at most 5 seconds off the clock (11-4-2). Teams switch ends after Q1 and Q3 (wind) (4-2-3).
- **Not being set after the two-minute warning** with the clock running = false start (dead ball → runoff) (7-4-2).
- **Backward pass out of bounds after the two-minute warning** = loss of down + 5, a time-saving act (8-7-2).
- **Fouls to manipulate the clock** = 15 + clock reset to the snap (12-3-3).

**Definitions the sim must resolve**
- **Passer hit during the throwing motion:** still a forward pass, no grounding. Losing the ball while tucking it or
  re-cocking = fumble (3-21-3, 8-1-1).
- **Simultaneous possession** → team last in possession (receivers on kicks). **Parallel lateral = backward** (3-21-4).
- **Safety vs touchback** decided by **impetus**. Holding in your own end zone, if enforced there = **safety**.
  **Momentum exception:** a defender carried into his own end zone after an interception gets the ball at the spot (11-5-1).
- **Out-of-bounds spot** = where the ball crossed the sideline; a loose ball touching the pylon is out (3-20).
- **Tipped / touched pass ends interference (Rob asked, 2026-11-17):** defensive pass interference applies from the
  throw **until the ball is touched**; offensive PI from the snap until the ball is touched (8-5-1). Once any player
  tips or touches it, both sides may contact for the ball (holding and personal fouls still apply). Any eligible
  player may tip, bat or deflect a pass in flight in any direction (8-1). Ineligibles downfield / blocking rules also
  end once the ball is touched (8-3). **Receiver contact limits (8-4):** jam within 5 yards while he's in front,
  continuous only; beyond 5 yards no initiated contact while the QB is in the pocket with the ball; restrictions end
  on a handoff / pitch / throw / fumble / tackle, and illegal contact ends (holding doesn't) when the QB leaves the pocket.

**Penalty enforcement model** (Rule 14)
- **Automatic first down is the default for every defensive foul**, except: offside, encroachment, neutral zone
  infraction, delay, illegal substitution, excess timeout, running into the kicker, 12+ men, defensive illegal
  formation on a kick (14-1-2).
- **Loss of down: exactly 7 fouls**: illegal forward pass, intentional grounding, backward pass out to save time,
  illegal forward handoff, illegal kick, illegal bat, illegally kicking the ball (14-1-2).
- **Basic spots:** runs use three-and-one; pass-play fouls go from the previous spot (except DPI and personal fouls);
  a defensive personal foul during a pass may be added after the catch; an offensive personal foul before a turnover →
  the defence keeps the ball and the 15 comes off its return; fouls in the end zone → safety or goal-line enforcement
  (14-2 to 14-4).
- **Kick fouls:** receivers' foul on a punt return = from the end of the kick or the foul spot, whichever is worse for
  them (post-possession); kicking-team foul when the receivers keep the ball → replay or add the yards to the return
  (14-4-7/8).
- **Multiple / double fouls:** one penalty per team (DPI + personal foul both count); 15 vs plain 5 → only the 15;
  double foul with a turnover → "clean hands" decides who keeps the ball; dead-ball fouls offset (14-1-3, 14-5).
- **Dead-ball and between-downs fouls:** between downs after the offence made a first down → 1st-and-25 (14-4-9).
- **Fouls on scores** carry to the try or next kickoff, including the 2nd-half / OT kickoff; the offended team may refuse
  the points. A defensive dead-ball foul on the last play doesn't extend the half (14-2-3, 14-4-9).
- **Penalty IDs:** use a list modelled on the rulebook's ~60 foul codes as our penalty catalogue (our own names).

**Fouls to add:** offensive illegal use of hands (10); assisting the runner / pulling (10); peel-back, crackback,
blindside, below-the-waist blocks (15); full defenseless-player list (11 groups, strict liability, defence keeps an
interception); roughing the holder (15 + 1st); helmet used as a weapon (15 + auto ejection); leaping / leverage /
goaltending (15); kickoff wedge and illegal double-team (15); onside kick untouched past the setup zone (15); illegal bat
/ kicking the ball (10 + loss of down); disconcerting signals; two delays on one down; non-player fouls (Rule 13).
Horse collar is not a foul on a runner still in the pocket.

**Kicks**
- Kickoff coverage lanes and receiver setup-zone counts (≥ 9 receivers in the setup zone, ≥ 5 on the line, ≤ 2 returners
  behind the 20) as data (6-1-3). Kickers' recovery of a kickoff = dead, kickers' ball, no advance (6-1-4).
- Onside alignment (≤ 5 each side, receivers 10 yards ahead, 8–9 in a 15-yard onside zone); kickers' recovery is dead (6-1-6).
- Punt gunners: only end men may go downfield before the kick (9-1-2). First touching in the air beyond the goal line is
  spotted where the player left the field, never inside the 1 (9-2-2). A blocked punt behind the line can be advanced
  by the kickers (9-3-1). A kick hitting the kickers' own goalpost = safety.
- Try fouls: defensive foul on a successful try → the kickoff; on a failed try → replay (11-3-3). Safety on a try = 1 point.

**Players**
- **2026 jersey ranges:** QB 0–19; K/P 0–49, 90–99; DB 0–49; RB/WR/TE 0–49, 80–89; OL 50–79; DL 50–79, 90–99; LB 0–59,
  90–99. Eligible receivers wear 0–49 or 80–89, or report each play (5-1-2, 5-3).
- **Defensive substitution hold:** before the two-minute warning, the defence must be allowed to match offensive subs
  (all game on 4th-down punts); abuse = warning then 15 (5-2-10). Matters for hurry-up AI.

## Top gaps

1. **Out-of-bounds clock restart + 2:00 / 5:00 protected windows**: add it to Game timing. End-game clock management doesn't work without it.
2. **Penalty enforcement engine** (enforcement spot, half-distance, loss of down, accept/decline, carry-over on scores): add per-penalty data fields.
3. **Untimed down after an accepted defensive foul at 0:00**: add a flag. It's needed for correct end-of-half results.
4. **Dynamic-kickoff touchback spots**: split the single touchback spot into end-zone (35) / bounce-in downed (20) / short-kick and out-of-bounds (25 yards from the kick spot, 30 on a safety kick), plus landing-zone depth.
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

*Note:* checked against the full 2026 rulebook text on 2026-11-17 ([rulebook-2026-check.md](../rulebook-2026-check.md)).
Rows marked "fixed" or "corrected" were changed then.
