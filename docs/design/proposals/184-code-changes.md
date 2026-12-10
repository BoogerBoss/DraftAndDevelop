# #184 Code changes: the list for one big update

Rob 2026-12-06: every code change the Person Bible rulings need is added here as each entry is ruled. Nothing goes
to the code sessions until Rob says so; then the whole list is sent at once. Each item names the ruling it comes from
(person-bible.md). Grouped by the session that owns the code.

**Status: released 2026-12-09** (Rob): every item through this date is released. **Sim and Unreal** go to the
player capsules work (proposals/player-capsules.md; review 2, S3), rolled into its implementation; **Management**
goes to the management session. Rulings after 2026-12-09 keep collecting
here below a dated line and wait for Rob's word.

## Sim (3d session: sim/)
From **height** (Locked 2026-12-06):
1. Send each player's **height and arm length** to the sim (today neither is sent).
2. **Reach from the body:** shoulder height = 0.82 × height; standing reach = shoulder height + arm length; top reach
   = standing reach + his jump. Read in every air-ball contest: high throws, contested catches, breakups,
   interceptions, batted balls at the line, kick blocks. Replaces the same-for-everyone reach constants.
3. **QB release point** = shoulder height + 0.8 × arm length (replaces the fixed release height).
4. **Batted balls, in the lane:** a rusher on his feet, between QB and target, about 1–8 m out, the ball's path within
   his arm's reach to the side; his **arm length sets the lane's width** (replaces the fixed side reach).
5. **Batted balls, hands up:** each rusher keeps rushing until he gets his hands up. The situation sets the lean
   (stalled on his block or too far to get home: usually up; a clean path: usually keeps rushing); **anticipation**
   sets how early and reliably he reads the wind-up; a quicker QB release gives him less time; going up **costs him
   rush** for that moment (slower to the sack if the QB pumps, holds or steps up; the cost needs tuning). Tendencies,
   not rules. Replaces "every rusher on his feet in the lane gets his hands up".
6. **Batted balls, the chance:** an S-curve on the gap (top reach − the ball's height at his spot): near 0 well over
   his hands, 25% at a 12 cm gap, near 50% at most; cut down off to his side, with a blocker on him, with late hands.
   Tuned so a 6'3" QB against an average 6'4" line is batted about 1.5–2% of throws, with the steepness table in the
   height entry (short QB vs tall line about 2× the norm). Placeholder numbers.
7. **Rename** the rating key `jumping_reach` to `jumping` (data, card, every reader).

From **weight** (Locked 2026-12-06):
8. Weight stays **mass only**; push comes from strength (a lineman's push already does). A runner's drive keeps
   growing with his weight (weight × (6.5 + 3 × speed)), so weight doesn't slow him in the physics. No change today;
   each push and resist rating's size comes with its own ruling.

From **arm length** (Locked 2026-12-06):
9. **Reach outward from arm length:** each inch over the average adds about an inch to the catch radius (today
   1.15 m for everyone), the tackle attempt's reach (0.9 m) and the breakup reach at the
   catch point (with item 4's lane width). **Block engagements stay at one distance** (no "first hands").
   **The jam stays at one distance too** (Rob 2026-12-09: press dropped from arm length's reach).

From **speed** (Locked 2026-12-06):
10. **One top-speed scale for everyone:** top speed in m/s from his 40 time (scale: 0.0195 s a point, 99 = 4.22;
    placeholders 4.22 ≈ 10.0 m/s, 4.67 ≈ 9.1, 5.25 ≈ 7.8). Replaces the three formulas: skill players
    `7.8 + 2*unit(speed)` (passplay.cpp:214), QB `7.8 + 4*(unit(speed) − 0.70)` (passplay.cpp:255), linemen
    `4.5 + 2*unit(speed)` (drill.cpp:112). Fatigue and in-game injuries still lower it.
11. **One owner, take speed out of stand-ins:** the pass-rush edge `0.5*(speed + block_shedding) − …`
    (passplay.cpp:1284, 2959) → speed rush; the coverage quality read (qbread.cpp:93) → the coverage ratings; the
    runner's drive force `weight*(6.5 + 3*unit(speed))` (passplay.cpp:218) → acceleration. The AI's personnel picks
    (game.cpp gunner, kick coverage, depth) may keep reading speed.
12. **No line-play squeeze on speed:** `line_play_ratings` (drill.cpp:93) pulls every lineman rating above 75 toward
    75; take speed (and acceleration, item 13) out of it, so one speed scale holds for everyone.

From **acceleration** (Locked 2026-12-06):
13. **Absolute acceleration on the 10-yard split** (0.01 s a point, 99 = 1.40): his push the way he's going, running
    free, tuned so his 10 yards from a stand match his split. Replaces `movement_scale` against his position (1 ±
    0.57 around 75, rulebook 39) for acceleration, and **the push off the mark from speed**
    (`weight*(6.5 + 3*unit(speed))`, passplay.cpp:218; QB 650 fixed, passplay.cpp:257; linemen from strength,
    drill.cpp:108, for running free) so acceleration alone sets how fast he reaches top speed. In blocks strength
    still rules; the rusher's first step stays get-off. Take acceleration out of the line-play squeeze (item 12).
    Fatigue lowers it as it lowers speed.

From **quickness** (was agility; Locked 2026-12-07):
14. **Rename** the rating `agility` → `quickness` (card key, `agility_scale`, every reader; with management item 30).
15. **Absolute quickness on the short shuttle** (0.02 s a point, 99 = 3.81): his sideways and braking push running
    free up to 40% of top speed, blending into change of direction by 85% (as today), tuned to his shuttle. Replaces
    `movement_scale` against his position. Take it out of the line-play squeeze (item 12).
16. **Drop the jump-cut blend:** contact.h:41 adds (agility − 75) / 2 to the jump cut; remove it (counted twice; the
    jump cut rating owns the move, quickness already acts in the physics). Same in kickplay.cpp:510's carrier.

From **change of direction** (Locked 2026-12-07):
17. **Absolute change of direction on the 3-cone** (3 points per 0.1 s, 99 = 6.42): his sideways and braking push
    running free from 85% of top speed (blending with quickness from 40%, as today), tuned to his 3-cone. Replaces
    `movement_scale` against his position. Take it out of the line-play squeeze (item 12).


From **balance** (Locked 2026-12-07):
18. **Every body's base from balance:** `base_width = 0.8 + 0.5 x balance` today only for linemen (drill.cpp:111);
    set it for skill players and QBs too (skill_params, qb_params), so every shove, jam, bump and stiff arm reads it.
19. **Split the tackle rolls:** the held-wrap and arm-tackle knock-down rolls (contact.cpp:800, 814) add both break
    tackle and balance; read **balance only** there (staying up while held). Break tackle owns tearing free (the
    break at the attempt, ripping out of a grip).
20. **Falling forward stays a pair** (no change): leg drive scales his momentum into the pile (contact.cpp:586, 750),
    balance turns the pile's speed into the forward fall (contact.cpp:967).
21. **QB sneak:** use his own balance, not the fixed 80 (passplay.cpp:1185).

22. **Balance's swing, wider** (from the strength ruling, Rob 2026-12-07): the base is 0.8 + 0.5 x balance today
    (50 = 1.05, 99 = 1.30), smaller than a typical weight gap, so a 99-balance linebacker is easier to knock over than
    a 50-balance guard. Widen it (e.g. 0.6 + 0.9 x balance: 50 = 1.05, 99 = 1.49) so 99 against 50 out-stays a
    typical weight gap; at even balance the heavier man still stays up better. Tune to that target.

From **strength** (Locked 2026-12-07):
23. **Every body's contact push and grip from strength** (skill players and QBs too; today only linemen's
    `max_drive_force`, drill.cpp:108). Remove the stand-ins: linebackers and safeties taking on blocks at strength
    − 15 (passplay.cpp:2968-2972, 4621), the back's pickup `(strength + pass block power) / 2 + 5`
    (passplay.cpp:4636, 4641), a lineman tackling with strength as hit power (passplay.cpp:2483: use his hit power).
24. **Strength scales the moment's rating, never adds alone:** today the block rolls are half technique, half
    strength (drill.cpp:567, 573, 622; passplay.cpp:3999; gaprun.cpp:317; protect.cpp:324). Rebuild each as the
    moment's rating against the other's, each scaled by its man's strength; each moment's size comes with its
    rating's ruling. The hand-fight grip (drill.cpp:601) and a double's helper (drill.cpp:531) keep reading strength.
25. **Engagements are physics:** the collision first (mass x closing speed at contact; more momentum stuns the
    other, the shock draining balance by weight), then the push contest (ratings scaled by strength, against mass
    and grip). Replaces the engagement and run-fit rolls that ignore mass and speed. Checks: a strong 270 lb edge
    with a good anchor holds against a 310 lb tackle; a climbing guard beats a standing linebacker clean; a 250 lb
    linebacker filling downhill stops the guard in the hole, a 225 lb one less often.
26. **No line-play squeeze on strength** (item 12's list).


From **jumping** (Locked 2026-12-07):
27. **Jump in inches from the rating** (2 points per inch, 99 = 45 in: inches = (rating − 9) / 2), added to standing
    reach for top reach (item 2). Every air contest by geometry: replaces `kJumpEdge` / `kJumpSwat` on every
    contested throw (passplay.cpp:176-180, 2301-2332), the batted ball's fixed hand height (`kBatReach0 +
    kBatReachK x jump`, passplay.cpp:1887; items 4-6), and the kick block's line-average factor (game.cpp:885).
28. **Timing the jump is ball tracking's:** at the catch point, the receiver's and the defender's ball tracking set
    how close to his top reach he is when the ball arrives (a badly timed jump reaches part of it). Defenders' ball
    tracking gets its first read. Swats at the line keep anticipation (item 5).
29. **Jumping tires:** today `tire()` lowers the card copy but not the `jumping_reach` field the sim reads
    (energy.cpp:43, 59); include it with the physical ratings. Fatigue's size waits for the stamina review at the
    end of #184.

From **toughness** (Locked 2026-12-07):
30. **Take toughness out of the in-game injury chance** (injury.cpp:207, `tough_k`; the `toughness` arg in the
    rolls at injury.cpp:189, 247–267). Injury proneness (`injury_risk`) owns the chance; re-tune the base so the
    league still sees about 2.6 injuries a team-game. The playing-hurt dip (injury.cpp:128) stays as is.

From **recovery** (Cut 2026-12-07):
31. **The refill reads stamina:** `recovery_scale` (energy.cpp:31) becomes (0.8 + 0.4 × stamina / 99) × the workload
    factor: ×1.20 at 99, ×1.10 at 75, ×1.0 at 50 (was 0.6 + 0.8 × recovery). Tune in the game tests so stamina's
    cost and refill together keep about today's 99-against-50 gap.
32. **Drop the recovery rating** from the sim: `recovery` and `recovery_r()` (drill.h:49, passplay.h:84, 237),
    `Game::recovery_of` (game.cpp:424-444), the fills at game.cpp:180, 204, 211, and the card's slot (card.h:199,
    308-310).

From **anticipation** (Locked 2026-12-07; all marked for tuning):
33. **One reaction lag, steeper:** about 0.03 s at 99, 0.12 at 75, 0.25 at 50, 0.35 at 30, for every reaction read:
    defenders (passplay.cpp:886 `defender_lag`), pass blockers on a rusher's move (drill.cpp:323, 341;
    pressure.cpp:313), free blockers on a blitzer (passplay.cpp:3022, 3068), backs' pickup (protect.cpp:416, 443,
    552), receivers on the ball in the air and the hot read (passplay.cpp:1986; pressure.cpp:360), the centre
    (passplay.cpp:703, 736). Fixed delays stay on top. Re-tune.
34. **Read once at a man break:** drop the extra reaction term (coverage.cpp:958, 5.5 − 24 × (anticipation − 0.75));
    the plant and drive becomes coverage footwork against route running (with the bucket step). The read steps
    before the pedal (coverage.cpp:935, 18 + 12 × (1 − anticipation)) become a fixed time plus the lag. Re-tune the
    break.
35. **The QB's anticipation reads** (the lead, qbread.cpp:365; the look-off, passplay.cpp:720; placement,
    passplay.cpp:1747): keep, re-tune with the new scale.
36. **Cut `decisions`** (passplay.h:187 and the `_r()` fallbacks at 217–220, each_mental at 225); tidy the comments
    that still say decisions (pocket.cpp:166, game.cpp:2470, passplay.cpp:1428, protect.cpp:241, pressure.cpp:379,
    qbread.cpp:62, 387, 391).
37. **Drop the stand-ins:** a back's pass-block technique = anticipation − 20 (passplay.cpp:667, 4646 area; read
    his pass-block technique); the trap read (gaprun.cpp:148) reads play recognition; zone coverage's fallback
    (passplay.h:57) and pre-snap's (drill.h:37).
38. **Rename the rushers' `anticipation` field** to recognition (it carries play recognition, sim_team.h:299).
39. **The AI's judgments use role grades,** not rating averages with anticipation in them: the tackle's matchup
    (protect.cpp:324), the Cover 0 target (game.cpp:2454), the cover man's grade (qbread.cpp:93).

From **play recognition** (Locked 2026-12-07; all marked for tuning):
40. **Steep reads:** box defenders read run 0.25 / 0.35 / 0.50 / 0.65 s at 99 / 75 / 50 / 30 (passplay.cpp:745;
    other jobs keep their offsets); rushers read pass 0.40 / 0.55 / 0.70 / 0.85 s (passplay.cpp:799); fooled by a
    fake 0.1 / 0.25 / 0.5 / 0.7 s on top of the fake (passplay.cpp:816). Gap fits (gaprun.cpp:164) re-tuned so a 50
    misfits about 1 run in 3; the pump fake (passplay.cpp:4454) and eye-follow (coverage.cpp:1209) re-tuned.
41. **Recognises, then reacts** (blockers): the stunt pickup's chance stays play recognition, the handoff's timing
    is anticipation's lag (pressure.cpp:262); the slide pickup reads play recognition once (whether he sees the
    blitzer, protect.cpp:401) and the lag is anticipation's (`pickup_lag`, protect.cpp:378); the helper's timing is
    anticipation's (protect.cpp:296, 302), play recognition whether he reads the right threat; run plays' free
    blockers (passplay.cpp:3022, 3068) keep anticipation's lag and gain a play recognition chance to take the right
    man (a low one can pick up the wrong defender).
42. **The trap read** (gaprun.cpp:148) reads the trapped lineman's play recognition (with item 37).
43. **Reading the carrier moves to pursuit:** the hot cost (contact.cpp:36 `hot_cost`) and the dive (contact.cpp:696)
    read pursuit; size at pursuit's audit.
44. **The AI's cover grade** (game.cpp:2382: speed + man coverage + play recognition) uses the role grade (with item
    39).
45. **Concept recognition (new work):** send each play's concept (the Passing Scheme Bible's concepts) to the
    defence; a zone defender recognises it with chance about 0.2 + 0.5 × play recognition, plus a bonus when his
    team studied this opponent on film, and gets a head start on the concept's second route. Zone coverage still
    owns the handoff and the break. Tune.

From **trigger** (renamed 2026-12-07; was anticipation):
46. **Rename `anticipation` → `trigger`** in the sim (the fields, `anticipation_r`, card.h's slot and name, the
    comments). Items 33–41 read it as trigger.

From **scheme discipline** (Locked 2026-12-07; all marked for tuning):
47. **Precision every play:** a small error on each assignment from scheme discipline (99 / 75 / 50 / 30): route
    depth and spacing at the break ±0.2 / 0.5 / 1.0 / 1.5 yd; zone landmark ±0.5 / 1.0 / 2.0 / 3.0 yd; run fit off
    his gap ±0.2 / 0.5 / 1.0 / 1.5 yd; blocker's aiming point ±0.2 / 0.4 / 0.8 / 1.2 yd.
48. **Big busts on a continuous curve:** replace `bust_odds` (passplay.cpp:167, zero at 75+) with 0.1% / 0.2% / 1% /
    3% an assignment, at every bust site (passplay.cpp:4488-4507, coverage.cpp:1118).
49. **Freelancing from scheme discipline, minor:** replace the buy-in `freelance` field (passplay.h:70,
    passplay.cpp:4546) with odds 0.5% / 2% / 6% / 10% a play × his personality tilt (sent). Smaller effects: the
    underneath defender cheats a step toward the nearest route instead of jumping it (passplay.cpp:4569); the run
    freelancer cheats half a gap instead of shooting the next gap (passplay.cpp:831). New on offence: a receiver cuts
    his route short to find space; a blocker comes off a double early to climb.
50. **The contain choice:** a rusher with contain goes for the sack instead with chance from scheme discipline × his
    goes for sack tendency (drill.h:29): 2% / 6% / 15% / 25% at an average tendency, ×2 high, ×0.5 low.
51. **New precision and busts (new work):** zone drops and man matches in coverage, backs' pickups, tight ends'
    blocks, special teams fits.

From **play recognition** (added 2026-12-07):
52. **The heavy look's play-action sell scaled by play recognition:** today `kPaGunHeavy` / the under-centre factor
    multiplies everyone's bite alike (passplay.cpp:804-807); make the extra bite × (1 − play recognition). Tune.

From **pre-snap** (Locked 2026-12-07; all marked for tuning; drawn decisions only):
53. **Audibles to drawn checks only:** a run call may carry a drawn pass check (the playbook, Passing Scheme Bible);
    with a loaded box the QB recognises it 90 / 75 / 55 / 35% (99 / 75 / 50 / 30) and checks. Make the quick-game
    check pay (today "checking to a pass doesn't pay yet", game.cpp:2473).
54. **The run flip** (game.cpp:2477): 95 / 85 / 65 / 45%, runs with a mirror only (as today).
55. **The receiver's pre-snap coverage read (new):** man or zone, press or off, the shell, from the alignment
    (disguise quality makes it wrong more often); 90 / 70 / 45 / 25% right. Right: his drawn option branch chosen
    early, no hesitation at the break. Wrong: he commits the wrong branch; his coverage recognition can correct it
    after the snap at a cost. Drawn branches only.
56. **The back's pre-snap pickup (new):** 90 / 70 / 45 / 25% he IDs his blitzer; then part of his trigger lag is
    skipped (protect.cpp:416, 443, 552).
57. **The hot drawn per play:** each concept names its hot receiver and hot route (Passing Scheme Bible); the
    protection only says whether it's live (protect.cpp:241-289). Drop the undrawn quick-slant conversion
    (pressure.cpp:349-366). The QB and the hot receiver know it's live 95 / 85 / 65 / 45%. A play with no drawn hot has
    none.
58. **The disguise read** (qbread.cpp:498): 55 / 35 / 15 / 5% at an average disguise.
59. **The centre's call** (protect.cpp:112): wrong 1 / 8 / 15 / 22% against a hard look.
60. **The defensive call** (passplay.cpp:4516 `misalign`): continuous, 0.5 / 2 / 8 / 15% (was zero at 75 and up).

From **leadership** (Locked 2026-12-07; a 1–20 personality trait; marked for tuning):
61. **Momentum against, per player:** his dip ×(1 − lead × (leadership − 10) / 10); take resilience out of it
    (momentum.cpp:201-203, `resist`); lead about 0.5–0.6. Consistency stays.
62. **A leader's big play:** the boost continuous from 10, full at 20 (momentum.cpp:69, was from 12).
63. **Leadership leaves the rating card** (card.h:30, 118, 205); it comes as a trait (as resilience does).

From **motor** (Locked 2026-12-07; was the hustle rating; a 1–20 trait; marked for tuning):
64. **Rename `hustle` → `motor`**, read on 1–20 (h = motor / 20, so 20 / 15 / 10 / 6 read as the old 99 / 75 / 50 / 30): the chase (contact.cpp:461: sprint 0.2 + 2.5 h²
    s, then ease to 0.4 + 0.5 h), the lineman to the ball made continuous, 0.70 + 0.30 h (passplay.cpp:4136; was 0.55 + 0.6 h, flat from 75 up),
    blocks once the play has passed him (passplay.cpp:181 downfield finish). Off the rating card; a trait.
65. **The playside late shed is run blocking's:** drop hustle from the run-block finish (drill.cpp:177-182); the hold
    and the shed come from the run-block ratings against block shedding.
66. **Buy-in on the day:** his motor × 0.80 to × 1.10 by buy-in in games (from management, item 81). A loafed play
    still sets it to nothing for that snap (passplay.cpp:4547-4555).

From **man coverage** (Locked 2026-12-07; marked for tuning):
67. **The miss (new):** every man defender (and a matched zone defender) aims at the same ideal spot for the call;
    replace the trail depth by rating (coverage.cpp:1170, 1 + (0.75 − mc) yd) with a fixed ideal (about ¾ yd under,
    inside hip) and the cushion and shade targets (coverage.cpp:1151-1164) with the call's. Add a miss in a random
    direction, average 0.1 / 0.3 / 0.55 / 0.8 yd at 99 / 75 / 50 / 30, re-rolled at each change in the receiver's
    stem, speed or direction (the break detection at coverage.cpp:951 can share it); he eases to the new offset
    over about 0.3 s. A miss toward the receiver puts him level or past (an overrun), never tighter than the ideal;
    keep at least about 0.7 m between bodies.
68. **Rubs:** the read (coverage.cpp:1595, 0.35 + 0.5 × anticipation) reads **play recognition**; the pick chance
    (coverage.cpp:1616) steepens to 0.55 / 0.2 − 0.6 × (mc − 0.75) (was 0.3), 0.05 to 0.8.
69. **The catch window** (passplay.cpp:2276, kCoverWindow): the man part becomes ×e^(1.2 × (mc − 0.75)) (×1.33 /
    1.0 / 0.74 / 0.58), continuous, no 0.3 floor on it (the zone part waits for zone coverage's ruling).
70. **The QB's read of a corner** (qbread.cpp:93 `corner_quality`: man coverage, press, speed, anticipation, ball
    skills) uses his role grade (with items 39 and 44).

From **reading the defense** and **reading the offense** (Locked 2026-12-07; renamed; marked for tuning):
71. **Rename the keys:** `play_recognition` → `reading_offense`; `coverage_recognition` (and the card's
    `FindingSpace`, card.h:62) → `reading_defense`. The QB's `recognition` field reads reading the defense; the
    rushers' field (item 38) reads reading the offense. Earlier items that say play recognition or coverage
    recognition mean the new names.
72. **The blockers' reads move to reading the defense:** the stunt pickup's chance (pressure.cpp:262-313), the
    slide pickup's sight of the blitzer (protect.cpp:401), the helper's right threat (protect.cpp:296, 302), run
    plays' free blockers' right man (passplay.cpp:3022, 3068) (item 41's reads, now on the blocker's reading the
    defense; trigger's lags unchanged).
73. **Man or zone, one curve** for the QB (qbread.cpp, `man_read_`: wrong 0.20 − 0.15 r) and the catchers
    (routes.cpp:96): wrong 5 / 10 / 20 / 32% at 99 / 75 / 50 / 30, continuous. The QB's call at 0.5 + 0.6 × (1 − r) s
    (was 0.3).
74. **Missing the help** (qbread.cpp:396, kBlindRate 2.0 × (1 − r)²): 0.04 + 1.85 × (1 − r)², × (0.5 + throws
    deep), at most 1.
75. **The option read** (passplay.cpp:1436, 0.6 + 0.35 r): 0.36 + 0.545 r (90 / 77 / 63 / 52%).
76. **A wrong pre-snap branch** (with item 55): at the 0.7 s read (routes.cpp:93-97) a catcher who now reads it
    right switches to the right drawn branch after about 0.2 s.

From **pocket presence** (Locked 2026-12-07; every number marked for tuning; no perfect decisions at 99):
77. **The breaking point moves to pocket presence:** `heat_panic` (passplay.cpp:3847) drops the progressions term
    (fixed at 0.5); `felt_heat` (passplay.cpp:3841) becomes ×0.6 / 1.0 / 1.6 / 2.1 at 99 / 75 / 50 / 30,
    continuous (no 0.25–1.75 clamp), with a per-play swing of about ±0.15.
78. **Feeling the rush** (pocket.cpp:66): the 2 + 2 × (pocket − 0.75) yd stays, ± about 0.5 yd per rusher; new: he
    doesn't feel a rusher at all 8 / 15 / 25 / 40% (twice as likely for one behind him or on his blind side).
79. **No flat tops:** escaping the wrong way (pocket.cpp:73, none at 75+) 8 / 15 / 30 / 50%; bailing deeper
    (passplay.cpp:1522, none at 75+) 0.3 / 0.6 / 1.0 / 1.6 yd; the scramble lane (pocket.cpp:118, none at 75+)
    becomes a random error either way, ±10 / 20 / 35 / 50% of the room.
80. **The rated slide (new):** the slide (passplay.cpp:1518, the same for everyone today), the step up (pocket.cpp:155,
    0.25 − 0.15 × pocket s) and the escape become one choice: the smallest move that works, right 90 / 80 / 65 / 50%;
    wrong is too big (escape or bail early) or too small (hold, or climb into the interior rush).
81. **Eyes downfield while moving (new):** each slide, step up or escape, a chance 10 / 25 / 45 / 65% he drops his
    eyes: his current read is lost for 0.3–0.6 s, then he restarts it or goes to the checkdown or a scramble.
82. **Under fire** (qbread.cpp:724, passplay.cpp:1599: 0.9 + 0.6 × pocket m): 1.6 / 1.35 / 1.0 / 0.75 m, ± about
    0.3 m each time; the throw-away tendency's raise stays. The throw-away is one path: fold passplay.cpp:1601 into
    `maybe_throw_away` (pocket.cpp:171).
83. **Slipping a sack is break sack's:** drop the pocket presence term (pocket.cpp:198, 0.6 × (pocket − 0.75));
    re-tune with break sack's.

From **progressions** (Locked 2026-12-07; every number marked for tuning; a real miss at 99):
84. **The window miss both ways:** `step_noise_` (qbread.cpp:390, (normal() − 0.5) × sigma) becomes normal() ×
    sigma, centered on the true window (the classic QB's path too, passplay.cpp:1606); the spread stays (0.32 / 0.7
    / 1.1 / 1.42 m). Re-tune the league's interception and sack rates.
85. **Cut the eye lag** (qbread.cpp:368 and :629, 2 + 8 × (1 − progressions) ticks): trigger owns his reaction.
86. **Time on a read** (qbread.cpp:857, 0.55 − 0.25 × progressions) 0.30 / 0.40 / 0.55 / 0.70 s; **switching**
    (qbread.cpp:865, 0.30 − 0.15 × progressions) 0.15 / 0.22 / 0.32 / 0.42 s.
87. **Reaching his last drawn read** (qbread.cpp:642, max_steps 2 + round(2 × progressions)): a continuous chance,
    90 / 75 / 50 / 30%, spread over his steps; when he stops short, the checkdown.
88. **Locks on (new):** on his first read, 5 / 12 / 25 / 40% he stays 0.3–0.6 s past its time (covered or closed),
    then forces it or moves on late; while he stares, defenders' eye-follow (reading the offense) gets a bonus.
89. **Leaves a read early (new):** on a timing read, 5 / 10 / 20 / 30% he moves on just before it opens; the next
    read starts late by the switch time.

From **the QB under pressure** (Passing Scheme Bible Part 4, Locked 2026-12-07; every number marked for tuning):
90. **Rewrite the pressure branch** (qbread.cpp:705) and fold in the classic QB's copy (passplay.cpp:1599–1601).
91. **Ordered looks, not a perfect scan:** the current read (bar 0.3 m easier), the hot, the checkdown, his side
    nearest first, then the other side; each look costs the progressions switch time and carries the window miss.
92. **In and out:** in at the breaking point; out once heat stays below about 0.35 for 0.3 s. In the pocket he
    resumes only a read still live (else the next live look or the checkdown); once out of the pocket, never back
    to the drawn reads: the scramble drill (#173; until then, his rollout side nearest first), calm or under fire.
93. **Throw, else a weighted pick:** extend, throw it away or eat it (new, explicit), leaned by the lane, the
    tendencies, his speed and the situation; right 90 / 80 / 65 / 50% by pocket presence.
94. **Call intentional grounding** (rulebook.md:1448 logs it today): thrown in pressure mode, no eligible receiver
    within 10 yd of where it lands (no pressure, no grounding: a miscommunication is an incompletion); not when outside the tackle box with the ball reaching the line of scrimmage, hit once his arm moves
    forward, or a spike to stop the clock. Loss of down and 10 yd from the previous spot (at the spot if further
    back; a safety from his own end zone). The rulebook entry changes with it.
95. **The throw-away's legal spots:** outside the box it must reach the line of scrimmage; inside, near a receiver
    or it's grounding (the pick weighs that).

From **arm strength** (Locked 2026-12-07; every number marked for tuning):
96. **The radar scale:** top ball speed (passplay.cpp:1703, 16 + 10 × arm m/s, 58 mph at 99) becomes 0.25 mph a
    point, 99 = 62 mph (27.7 m/s), 75 = 56, 50 = 50, 30 = 45; the moving and heat terms stay.
97. **Air drag** (ball.h:28, ball.cpp:10, gravity only; solve_throw's flight solve with it): max-effort range about
    80 / 65 / 52 / 42 yd at 99 / 75 / 50 / 30, a game throw about 10 yd less.
98. **The ball picked from the moment** (today every computer throw is a bullet, touch only with a defender in the
    lane, qbread.cpp and passplay.cpp throw_to calls): the route's allowed balls (Passing Scheme Bible, Ball field);
    the pick from what he judges around the receiver (progressions' window miss), late on the read (bullet), early
    under a blitz or heat (lob or lead), heat (flatter), on the move; right 90 / 80 / 65 / 50% by the accuracy at
    that range.
99. **Bullet speed by distance:** about 80% of his top at 5 yd, full by 20 yd, for the computer QB and the user
    (passplay.cpp:998 keeps the user's ball buttons); to play-test.
100. **Knowing his arm (new):** a read past his game range is passed over; misjudged 5 / 10 / 20 / 30%, more with a
    risk-taking lean.
101. **The fastball catch penalty** (passplay.cpp:2379, −0.025 over 24 m/s): re-tune to bite only on really short
    throws once 99 is in.

From **short, medium and deep accuracy** (Locked 2026-12-07; every number marked for tuning):
102. **The miss size by on-target rate** (passplay.cpp:1776–1782, 0.37 × e^(−4.5(acc − 0.75)) × (0.4 + d/30) plus
    the deep term): re-fit so a clean, standing bullet is on target (in stride) short 92 / 86 / 78 / 66%, medium
    78 / 66 / 52 / 40%, deep 68 / 55 / 42 / 30% at 99 / 75 / 50 / 30; heat, moving and ball type multiply in as today.
    Then check league completion rates (deep about 40%).
103. **The miss in 3D** (passplay.cpp:1792, along σ and across 0.7σ on the ground): random every direction, no lean,
    high and low added (the target's height moves too); shares by ball: bullet 0.6 / 0.7 / 1.0, touch 0.9 / 0.7 /
    0.7, lob 1.0 / 0.7 / 0.4 (long-short / wide / high-low). The catch code reads a high or low ball (a leap, a
    tip, a low pick-up). Needs testing.
104. **Away from the defender** (passplay.cpp:1768, kPlaceAway × 2 × max(0, acc − 0.5)): continuous, 0.6 / 0.45 /
    0.25 / 0.1 m.
105. **Tight windows: accuracy alone** (passplay.cpp:1747, 0.7 × accuracy + 0.3 × trigger): drop trigger's share.

From **throw on the run** and **throwing hand** (Locked 2026-12-08; every number marked for tuning):
106. **No flat top** (passplay.cpp:1789, ×(1 + m × max(0, 0.25 − 1.0 × (r − 0.75)))): ×1.08 / 1.2 / 1.4 / 1.6 at
    full speed, continuous; ball speed (passplay.cpp:1703) unchanged.
107. **Direction (new):** the miss cost × 0.7 moving toward the target, 1.0 across it, 1.4 away from it (by the
    angle between his velocity and the throw); × 1.2 more moving toward his off-hand side (across his body).
108. **Throwing hand (new):** the QB's hand on the sim card (default right until supplied); the blind side
    (pocket.cpp's "doesn't feel him", twice as likely for one behind him or on his blind side) becomes his back
    side by hand.

From **throw under pressure** (Locked 2026-12-08; every number marked for tuning):
109. **The heat term** (passplay.cpp:1786, ×(1 + felt × 0.6 × max(0.2, 1 − 2 × (r − 0.75)))): stays on felt heat;
    ×1.2 / 1.45 / 1.75 / 2.0 at full felt heat, continuous.
110. **Hit as he throws (new, not built today):** a rusher reaching arm's length during the release (release_ticks_)
    hits the throw: miss ×2.0 / 2.4 / 2.8 / 3.2, ball speed −20 / 27 / 33 / 38%; never grounding (Part 4's rule);
    logged in the play report. Before the arm moves forward it stays a sack.

From **play fake** (Locked 2026-12-08; every number marked for tuning):
111. **The sell** (passplay.cpp:797, kPlayFake × (fake − 0.75)): +0.12 / 0 / −0.10 / −0.18 s at 99 / 75 / 50 / 30,
    a per-play swing of about ±0.05 s; the rush's half stays.
112. **The pump moves zone defenders** (passplay.cpp:4405–4480: today its victims are the nearest defender or the man
    on that route): every zone defender whose zone holds or borders the pump target, eyes on the QB, breaks toward
    it for his fooled time; man defenders don't move.
113. **When he pumps** (pump_fake, passplay.cpp:4415; today 50% at any covered read): drawn pumps from the concept's
    Pump field; his own once a play when (a) his read is covered by a zone sitter in the lane (zone jobs only; the
    lane check from release()), (b) another receiver's window_of (qbread.cpp:372) clears his bar with the sitter
    skipped (as unseen_for does) but not with him, step_noise_ included, (c) that man is deeper than the pump
    target, (d) felt heat under the breaking point and time for about 0.3 s plus the throw. Taken by a chance from
    progressions, scaled so pumps land on about 3–5% of dropbacks (report_.pumped measures it).

From **break sack** (Locked 2026-12-08; every number marked for tuning; with item 83):
114. **The slip contest** (pocket.cpp:198, 0.05 + 0.20 × 1.5 + 0.8 × (bs − 0.75), at least 0.03): base 50 / 35 / 20
    / 10% at 99 / 75 / 50 / 30, continuous, no floor; × the rusher's tackling, top-heavy: e^(−3.8 × (t − 0.75))
    above 75, e^(1.05 × (0.75 − t)) below (×0.40 / 1.0 / 1.3 / 1.6 at 99 / 75 / 50 / 30; likely to need tuning);
    ×0.6 for a rusher he didn't feel (item 78's roll). Re-tune to the league's pressure-to-sack rate.
115. **After the slip** (pocket.cpp:202–208, always escape_): free of that rusher 0.5 s (kept); pocket presence's
    move picks escape, step up or throw now.

From **ball security** (Locked 2026-12-08; every number marked for tuning):
116. **The curve:** the big-hit and reach rolls (contact.cpp:627, 0.003 + 0.02 × (1 − bs); contact.cpp:984, 0.004 +
    0.016 × (1 − bs)) re-fit so fumbles land about one per 400 / 130 / 70 / 40 touches at 99 / 75 / 50 / 30.
117. **The punch-out (new):** while the carrier is held, a second defender may go for the ball (one roll per attempt,
    his tackling against the carrier's ball security); the Tackling Bible (#179) refines who tries and how well.
118. **The strip sack against ball security** (passplay.cpp:3941, kSackFumble × (0.6 + 0.8 × held), no rating).

From **vision** (Locked 2026-12-08; every number marked for tuning):
119. **No flat tops or zero floor:** the zone key (passplay.cpp:733, 0.55 + 0.45v) 92 / 84 / 72 / 60%; the lane
    misjudgment (passplay.cpp:3233, 0.3 + 2.4(1 − v)) ±0.35 / 0.9 / 1.5 / 2.0 m; the juke chance seen (contact.cpp:272,
    0.4 + 0.6v) 92 / 82 / 68 / 55%; the right juke (contact.cpp:328, 0.45 + 0.5v) 90 / 80 / 68 / 58%; the false
    chance (contact.cpp:276, 1.6 × max(0, 0.75 − v)) 5 / 15 / 40 / 65%.
120. **The returner's seam** (kickplay.cpp:267, the widest seam picked exactly): each seam's width misjudged by his
    vision (the lane spread, once a play).
121. **After the catch** (open_field_run, tackledrill.cpp:34, shared with the drill): each defender's spot and
    closing speed misjudged by vision once a play; a poor carrier sometimes misses one from the side or behind.
    Re-tune yards after the catch (NFL about 5).

From **break tackle** (Locked 2026-12-08; every number marked for tuning; with item 19's split):
122. **Tearing out of an arm tackle** (contact.cpp:814, one roll down-or-free): a tear-free roll first, base 50 /
    30 / 18 / 10% at 99 / 75 / 50 / 30 break tackle × the tackler's top-heavy tackling (×0.40 / 1.0 / 1.3 / 1.6),
    ×0.5 with a second tackler; else balance's knock-down roll.
123. **Tearing out of a wrap (new):** at each wrap roll (contact.cpp:800), 6 / 3 / 1.5 / 0.5% on the same scale
    (today never).
124. **Momentum and time with the ball (new):** tear-free and the wrap-to-arm term (contact.cpp:553, −0.3 × (S −
    0.75)) × (0.25 + 0.75 × min(1, speed ÷ (0.55 × top))) × (0.4 + 0.6 × min(1, time with the ball ÷ 0.6 s)).
125. **Report split:** tackle attempts in space (one tackler, a run-up) and in traffic (two or more near, or the ball
    just caught), a report field only.

From **leg drive** (Locked 2026-12-08; every number marked for tuning):
126. **The pile push (new):** while held (contact.cpp:586 first grip, :750 live; today pile_p_ = mass × vc × (1 +
    0.6 × (pile_r − 0.75)), momentum only), he adds a forward push each tick of strength × leg drive, against the
    tacklers' strength × drive_of and their weight, so a stopped carrier can still move the pile.
127. **Steeper factor:** 0.6 → 1.2, ×1.29 / 1.0 / 0.70 / 0.46 at 99 / 75 / 50 / 30.
128. **The truck** (contact.cpp:357 drive and base; :559 wrap reduction): terms kept, re-tuned with the new pile.
    Calibrate yards after contact by position (backs about 2.8–3.0).
129. **Rename** `trucking` → `leg_drive` on the sim card and every read (with management's item 104).

From **stiff arm** (Locked 2026-12-08; every number marked for tuning):
130. **One factor and the shove** (contact.cpp:530 sa; :852 shove, 900 + 900 × stiff arm N): sa drives the miss,
    the wrap and the shove; the shove = a base × strength × sa (base set so a 75 / 75 carrier keeps today's ~1,575 N).
131. **Front and side** (contact.cpp:531, :533, :850, front > 0.2): up to level with him (front ≥ 0), not behind. The
    side branch (contact.cpp:286, juke 0.75 / spin 0.25) adds the stiff arm, leaned by item 134.
132. **Reach:** 1.6 m + arm length over his position's average (needs the body's arm length on the card).
133. **Closing momentum (new):** the miss and wrap help × clamp(1.4 − 0.4 × p ÷ 400, 0.6, 1.4), p = tackler mass ×
    his speed toward the carrier (kg·m/s).
134. **The move mix leans to his best moves** (contact.cpp:293–311): each share × (1 + 1.0 × (its rating − 0.75)),
    rescaled, seeks contact kept; the juke chance's take-on (contact.cpp:49, stiff arm 2/3, truck 1/3) leaned by stiff
    arm against leg drive.
135. **Ball hand (note):** the stiff arm may need the ball in the far arm; the switch and its cost come with #179.

From **catching** (Locked 2026-12-08; every number marked for tuning):
136. **The clean-ball drop** (passplay.cpp:2376, kCatchBase 0.94 + 0.05 × hands): a continuous drop rate by catching,
    2 / 5 / 9 / 14% at 99 / 75 / 50 / 30, the other costs on top; re-tune the base for completion rate (about 66%)
    and the drop rate on catchable targets.
137. **Rename** the sim's `hands` → `catching` (SkillRatings, passplay.h, every read: game.cpp:46 / 558 / 2359 /
    2378 / 2402, qbread.cpp:86, energy.cpp:44, injury.cpp:76, momentum.cpp:217; kickplay.cpp:489's fallback).

From **concentration** (Cut 2026-12-08):
138. **Remove the per-snap lapse** (game.cpp:69–88 lapse(), :339–366 the roll, Rules lapse_rate / lapse_read_drop /
    lapse_hands_drop / plan_lapse / momentum lapse_k, s.lapses and the stats' lapses). The game plan and momentum
    keep their other effects.
139. **The zone hand-off** (coverage.cpp:1124, kHandLate × conc_curve × zone term): drop conc_curve; re-tune kHandLate
    for the rate it gave at concentration 10.
140. **The coach's blunder** (game.cpp:1172–1176, coach_blunder by the head coach's concentration): leave as is until
    the Situational Football Bible (#177) rules it; then remove the read.
141. **Remove the key** from the sim card and every rating struct once 138–140 land.

From **catch in traffic** (Locked 2026-12-08; every number marked for tuning):
142. **The defender's three options** (passplay.cpp:2300–2335; today the pick roll, then a zone defender's hit by
    hit or wrap, else the swat): every defender picks play the ball / break it up / hit, weighted by phase, ball
    hawk, hit or wrap, his closing speed and the situation. Break it up's form blends by position: the swat
    (over_pbu's reach term, answered by acrobatic catch) in phase, through the hands (answered by catch in traffic)
    from behind. The user's buttons keep their timing.
143. **Failed attempts:** a missed pick, no tackle attempt from him (lunge: off balance 0.8 s; dive: on the ground
    1.5 s); a failed break-up, his next tackle wrap ×0.5 and miss +0.10 (into contact.cpp's attempt); the hit is the
    tackle.
144. **The jolt (new):** closing speed along the line between them × m_d ÷ (m_d + m_r); ×1.2 unseen (behind or blind
    side); the knock-loose chance a smooth function of the jolt against catch in traffic (replaces hit power alone).
145. **Catch in traffic's reads:** continuous curves (no clamps) on the pick, the through-the-hands break-up and the
    hold through the hit, fitted to 62 / 46 / 32 / 22% contested wins at 99 / 75 / 50 / 30 with everything even;
    drop traffic_r()'s ball-skills fallback (passplay.h:89). Calibrate contested catch rate, passes defensed and
    interceptions.

From **acrobatic catch** (Locked 2026-12-08, was spectacular catch; every number marked for tuning):
146. **The edge of reach** (passplay.cpp:2362 acro, :2378–2381 the off-target and adjust costs): a continuous catch
    chance by how far off his body, 92 / 84 / 72 / 60% at half reach and 70 / 45 / 25 / 12% at full extension.
147. **The high point** (kJumpEdge, kJumpSwat, passplay.cpp:2300–2330): top reach = 0.82 × height + arm length +
    vertical × timing (ball tracking, 95 / 85 / 70 / 55%); a ball above a man's top reach he can't touch; both
    reaching, the swat (pass breakups) against acrobatic catch, 62 / 46 / 32 / 22% vs a 75, about 2.5 points an
    inch of margin, tapering. Needs height, arm length and the vertical on the card (with jumping's items).
148. **Two or more defenders (new):** each defender within reach chooses and acts in arrival order (today one
    summed contest and the closest man's swipe, passplay.cpp:2235–2259); the one-ball-one-man lean; the second man's
    crowding at the high point (about −5 points); the tip pick (kTipInt 0.045) to about 0.10 with two there;
    failed-attempt costs for each. Calibrate double-coverage completion rates.
149. **The toe tap** (kToeTap, passplay.cpp:71, 2384): both feet in by acrobatic catch, 95 / 85 / 70 / 55%.
150. **Rename** the receiver's `ball_skills` → `acrobatic_catch`; drop the ball-skills stand-ins (pbu_r, int_r,
    traffic_r) once every person carries each rating.

From **short, medium and deep routes** (Locked 2026-12-08; every number tunable):
151. **Depth by the break's actual depth** on the play (passplay.h:280 route_depth by route type today): under 10 /
    10–19 / 20+ yd from the route's depth as drawn.
152. **Turn rate by the route's own depth** (passplay.cpp:220, routes_avg_r today).
153. **The defender's reaction dormant** (coverage.cpp:~950: the +16 × (route − 0.75) ticks and the bucket step's
    +0.6 × (route − 0.75) set to zero; keep the code, a constant to switch on).
154. **Catching in stride continuous** (passplay.cpp:2401, clamp 0–1.5: flat below about 55).
155. **The short-throw window** (passplay.cpp:2270, kRouteWindow): replaced by boxing out (see the collecting section, item 8).
156. **Route savvy (#175) when built:** chance 60 / 40 / 17 / 5% by the route's depth rating; every savvy version a
    path, footwork or speed change (Passing Scheme Bible), no fake terms.

From **release** (Locked 2026-12-08; every number marked for tuning):
157. **One five-outcome contest** (coverage.cpp:907–917, today a whiff roll clamped 2–50% and a jam delay): corner
    beaten / clean / solid / jammed / rerouted, 15 / 14 / 45 / 22 / 4% at a 99 release, 4 / 7 / 40 / 37 / 12 at 75,
    0.8 / 3 / 30 / 46 / 20 at 50, 0.3 / 1 / 22 / 48 / 29 at 30, against a 75 presser, shifted by the defender's
    press; delays about 0 / 0 / 0.1 / 0.3 / 0.4 s; the whiff's 2–4 yd head start kept.
158. **The release side (new):** the route's Release field (inside or outside); clean and solid put him on it,
    jammed a coin flip, rerouted leaves the defender there.
159. **Every jam in the first 5 yd (new):** the Cover 2 corner's re-route, linebacker and safety collisions on
    tight ends and releasing backs; when a zone defender jams and how long before he drops (new defensive behavior).

## Management (management session: mgmt/, data/players/)
From **height** (Locked 2026-12-06):
1. **Height roll:** per-group averages, spreads and limits from Part 12's table (limits set group by group, not
   ±2.5 sd); the tail roll as written there.
2. **Split OL** into two body groups: tackles and guard/centers (their weight and arm curves come with the weight and
   arm length rulings).
3. **Staff heights:** rolled on the staff curve (average 5'10", spread 2.8 in, 5'5"–6'8"); a former player keeps his
   playing height; shown on staff pages.
4. **Height's rating links:** change of direction −1 an inch only; drop jumping, press and catch in traffic.
5. **Tendency seeding:** height pushes no tendency (drop it from goes over the middle).
6. **Scouting:** the scouts' size bias reads height and weight together; workouts (combine, pro day, private) report
   height with a small wobble (about ±¼ in; check the scouting code first), your own players exact.
7. **Display:** heights in feet and inches next to inches, e.g. 6'3" (75 in).
8. **Rename** `jumping_reach` to `jumping` (with the sim's item 7).

From **weight** (Locked 2026-12-06):
9. **Weight roll:** per-group averages, spreads and limits from Part 12's weight table (new QB, RB, OL, DL, LB, CB, S
   numbers; limits set group by group around the group average); tackle and guard/center curves (with item 2).
10. **Staff weights:** rolled on the staff curve (average 200 lb, spread 28, 140–330); a former player keeps his last
    playing weight; shown on staff pages.
11. **Weight goals (#128), not built:** Put on / Cut weight as individual training options, ±3 / 6 / 9 lb; per 3 lb
    about +1.5 strength, +1 anchor (linemen) or leg drive (carriers), −1 speed, −1 agility (reverse for a loss); how
    much is met from adherence, S&C coach and body (settled weight eases its direction); weight fixed from camp to
    season end; never past the group limits; a badly missed Cut goal can mean out of shape (#32).
12. **Tendency seeding:** weight pushes **seeks contact** only, +1 per 10 lb over his group's average (drop
    willingness, hit or wrap, goes over the middle); use Part 12's group averages for height and weight (drop
    tendencies.json's own body tables).
13. **Scouting:** weigh-ins (combine, pro day, private) wobble about ±2 lb; your own players exact.
14. **Weight clauses** dropped from contract incentives (not built today; don't build).

From **arm length** (Locked 2026-12-06):
15. **Arm roll:** per-group averages, spreads and limits from Part 12's arm table (tackle and guard/center split);
    kept to the nearest ⅛ in.
16. **Staff arm lengths:** the staff curve (31½ in, spread 1.3, 28–35½); a former player keeps his; shown.
17. **Drop arm length's rating links** (press, pass breakups, block shedding, pass block technique).
18. **Scouting and display:** combine and pro day wobble about ±⅛ in, own players exact; shown to the nearest ⅛ in;
    the "Long and physical" line stays.

From **hand size** (Locked 2026-12-06):
19. **Hand roll:** Part 12's hand table (tackle and guard/center split; staff curve 9 in, spread 0.5, 7¾–10½; a former
    player keeps his); kept to the nearest ⅛ in; shown on staff pages.
20. **Hand size's rating links (new):** per inch over his group's average, ball security +2 and catching +1 (centre
    of the roll only).
21. **Scouting and display:** combine and pro day wobble about ±⅛ in, own players exact; shown to the nearest ⅛ in
    on the player page and in combine results. New scout lines: "Big hands" at ¾ in or more over his group's
    average, "Small hands" at ¾ in or more under. Nothing in the sim reads it.

From **speed** (Locked 2026-12-06):
22. **Speed roll (builds #57's unbuilt ranges):** per-position typical, elite and ceiling from Part 12's speed table
    (tackle and guard/center split, LB and Edge separate, K/P/LS 36–76); spread = (elite − typical) ÷ 1.96; weight
    −1.5 per 10 lb; talent lift as today. The generator's squeeze starts at the position's elite (replaces
    `highSqueeze.from` 90 in positions.json). Potentials follow the same ranges.
23. **The 40 time:** one scale (0.0195 s a point, 99 = 4.22); combine and pro day report it with ±0.03 s wobble; own
    players exact; shown next to the speed number.
24. **Scout lines:** replace "Pure speed" (fog.cpp:478–481) with "Plus speed" (6+ over his position's typical) and
    "Rare speed" (at or past his position's elite). The speed scout bias stays (fog.cpp:267).
25. **Tendency seeding:** speed pushes scramble and bounce only; drop its push on seeks contact and shoots gaps
    (tendencies.json).

From **acceleration** (Locked 2026-12-06):
26. **Send acceleration as is** (absolute), not against his position: drop `Reader::move("acceleration")`'s
    75 + (his − his group's league mean) (sim_team.h:125, used at 173, 269, 303, 335).
27. **Acceleration roll:** Part 12's table (tackle and guard/center split, LB and Edge separate, K/P/LS 48–86); spread
    = (elite − typical) ÷ 1.96; weight −1 per 10 lb (as today); light talent lift; squeeze from the position's elite.
    Replaces positions.json's physical acceleration centres. The 99-rookie guardrail stays.
28. **The 10-yard split:** combine and pro day report it with ±0.02 s wobble; own players exact; shown next to the
    rating.
29. **Scout lines:** "Plus burst" (6+ over his position's typical) and "Rare burst" (at or past his position's elite).

From **quickness** (was agility; Locked 2026-12-07):
30. **Rename** `agility` → `quickness` everywhere: ratings.json, positions.json (physical centres and role weights),
    progression.json (per10lb), health.json, practice.json, sim_team.h, saves (migrate the key), every label.
31. **Send quickness as is** (absolute), not against his position (`Reader::move`).
32. **Quickness roll:** Part 12's table (K/P/LS 52–90); weight −1.5 per 10 lb; light talent lift; squeeze from the
    position's elite.
33. **The drill swap:** the short shuttle reports quickness (±0.04 s wobble); the 3-cone goes to change of
    direction (its scale comes with that ruling). Own players exact; shown next to the rating.
34. **Scout lines (quickness):** see item 39.

From **change of direction** (Locked 2026-12-07):
35. **Send change of direction as is** (absolute), not against his position (`Reader::move`).
36. **Change of direction roll:** Part 12's table (K/P/LS 55–90); height −1 an inch, weight −1.5 per 10 lb; light
    talent lift; squeeze from the position's elite.
37. **The 3-cone** reports change of direction (±0.05 s wobble); own players exact; shown next to the rating.
38. (Rule) No tendency reads it.

From **balance** (Locked 2026-12-07):
40. **Balance roll:** Part 12's table (no drill: typical = today's centres, elite +10, ceiling about +16; OL split,
    LB and Edge separate, K/P/LS 65/75/81); light talent lift; squeeze from the position's elite. Sent as is (today).
41. **Scout lines** (from tape, no drill): "Stays up through glancing contact" (+3 to 5), "Keeps his feet through
    contact" (+6), "Almost never goes down on first contact" (elite), "Goes down a little easily" (−3 to 5), "Goes
    down on first contact" (−6).

From **strength** (Locked 2026-12-07):
42. **Strength roll:** Part 12's table (bench-based: rating = reps + 56; tackle and guard/center ceilings 99);
    weight +3 per 10 lb; light talent lift; squeeze from the position's elite. Replaces positions.json's strength
    centres.
43. **The bench press:** about strength − 56 reps, about a rep fewer per inch of arm over his group's average, ±1
    rep wobble; own players exact; shown next to the rating.
44. **Scout lines:** "Adequate strength" (+3 to 5), "Plays strong" (+6), "Rare raw power" (elite), "Could use more
    strength" (−3 to 5), "Lacks functional strength" (−6).

From **jumping** (Locked 2026-12-07):
45. **Send jumping as is** (absolute), not against his position (`Reader::move("jumping_reach")`, sim_team.h:309).
46. **Jumping roll:** Part 12's table (K/P/LS 55–90); light talent lift; squeeze from the position's elite; no height
    link (item 4).
47. **The vertical** (±1 in wobble) and **the broad jump** (from acceleration and jumping, tuned to the real data:
    corner about 124 in, lineman about 105; ±2 in wobble); own players exact; shown.
48. **Scout lines:** "Can jump a little" (+3 to 5), "Elevates well" (+6), "Rare leaping ability" (elite), "Limited
    leaper" (−3 to 5), "Plays below the rim" (−6).

From **stamina** (Locked 2026-12-07):
49. **Stamina roll:** Part 12's table (today's centres, every ceiling 99, spread = (99 − typical) ÷ 3.09); weight −1
    per 10 lb over his group's average (new link); light talent lift.
50. **Scout lines** (from tape): "Decent conditioning" (+3 to 5), "Holds up late in games" (+6), "Rare endurance"
    (elite), "Fades a little late" (−3 to 5), "Wears down quickly" (−6).
(Sim: no change; play cost, capacity and the back's share stay. Fatigue's size waits for the stamina review.)

From **toughness** (Locked 2026-12-07):
51. **Toughness roll:** Part 12's table (today's centres, every ceiling 99, spread = (99 − typical) ÷ 3.09); no body
    link; light talent lift.
52. **Buy-in stops moving toughness** (room.cpp:430 `buy_in_rating_delta`, room.h:10/48, room.json buyIn notes):
    scheme discipline and hustle only.
53. **Keep** wear (`toughness_mult`, health.cpp:720; ×0.80 at 99 to ×1.0 at 50), the dip (health.cpp:347) and the
    willingness to play hurt (health.cpp:331, a third toughness) as they are.
54. **Scout lines** (from tape and the training room): "Holds up to contact" (+3 to 5), "Takes a pounding well" (+6),
    "Shrugs off punishment" (elite), "Feels the hits a little" (−3 to 5), "Wears down under contact" (−6).
55. **Injury list update** (at the end of #184): health.json's injury types' primary and secondary ratings in line
    with every ruling (renames, moved ratings, types that dip nothing).

From **recovery** (Cut 2026-12-07):
56. **Remove the `recovery` rating:** ratings.json, positions.json's physical centres (and any role weights or
    archetype pushes), the roll, development, the card and display, and what's sent to the sim (sim_team.h:242, 282,
    321, 365).
57. **Healing clears fatigue and wear:** nightly fatigue (practice.cpp:390) and weekly wear (practice.cpp:749) read
    healing instead: × (0.7 + 0.6 × (healing − 1) / 19). Raise `fatigue.nightly` and `wear.weeklyClear` about ×1.19
    so the league's average clearing stays the same. Staff and facility multipliers stay.
58. **Rename healing to recovery** (`healing` → `recovery`) once item 56 has freed the key: data, code, display.
    Healing's own audit comes later; do the rename with it.

From **anticipation** (Locked 2026-12-07):
59. **Stop sending `decisions`** (sim_team.h:342), with sim item 36.
60. **Send role grades** the sim's AI judgments need (with sim item 39).
61. **Scout lines** (against his position group's league average): "Reacts in time" (+3 to 5), "Quick to react"
    (+6), "Reacts instantly" (the group's top 2.5%), "A beat late to react" (−3 to 5), "Always a step behind the
    play" (−6). Replace "Sees the game early" (fog.cpp:483); play recognition gets its own lines when ruled.
62. **The mental roll** stays as is (Part 12; talent link 0.55) until the role weight review replaces the link.

From **play recognition** (Locked 2026-12-07):
63. **Scout lines:** "Sorts out run and pass in time" (+3 to 5), "Reads his keys quickly" (+6), "Diagnoses plays
    instantly" (the group's top 2.5%), "A beat slow to read his keys" (−3 to 5), "Bites on everything" (−6), against
    his position group's league average (with item 61, splitting "Sees the game early").
64. **Opponent film study** feeds concept recognition's bonus (sim item 45): send whether the team studied this
    opponent (practice.json `opponent_film`).

From **trigger** (renamed 2026-12-07):
65. **Rename `anticipation` → `trigger`:** ratings.json (key and label "Trigger"), positions.json (role weights,
    archetypes), practice.json, fog.cpp, health.cpp's concussion list, room chemistry, sim_team.h's sends, display.
    Item 61's scout lines are trigger's.

From **scheme discipline** (Locked 2026-12-07):
66. **Buy-in moves each rating by its own range:** scheme discipline −8 to +2, hustle −4 to +2 (room.json
    buyIn.ratings is one range today; `buy_in_rating_delta`, room.cpp:430).
67. **Cut buy-in's freelancing odds** (room.cpp:458 `freelance_odds`, mood.cpp:129, room.json buyIn.freelance); send
    each player's freelancing tilt from ego (up) and coachability (down), about ×0.7 to ×1.5, with his scheme
    discipline (sim item 49).
68. **Scheme proficiency** lowers scheme discipline while he learns a new scheme (#89 Part D; check it's built).
69. **Scout lines:** "Mostly sound" (+3 to 5), "Detailed and disciplined" (+6), "Does every little thing right" (the
    group's top 2.5%), "Sloppy with the details" (−3 to 5), "Undisciplined" (−6).

From **pre-snap** (Locked 2026-12-07):
70. **Send pre-snap for receivers and backs** (sim items 55, 56; today only the QB, the line and defenders).
71. **Playbook:** run calls may carry a drawn pass check; each pass concept names its hot receiver and hot route
    (with the Passing Scheme Bible; sim items 53, 57).
72. **Scout lines:** "Gets everyone lined up" (+3 to 5), "Sharp with his pre-snap reads" (+6), "Has the answers before
    the snap" (the group's top 2.5%), "Sometimes fooled by the look" (−3 to 5), "Lost before the snap" (−6).

From **leadership** (Locked 2026-12-07):
73. **Leadership becomes a 1–20 personality trait:** out of ratings.json (mental) and every rating list; into
    personality.json; existing saves convert 1 + 19 × rating / 99. Out of role weights and archetypes (positions.json:
    QB 2, C 1, MIKE 1; the Field general and Technician pushes) and the overall.
74. **The roll:** centre 10, spread 3, tails; pulls per point from 10.5: professionalism +0.15, competitiveness
    +0.10, work ethic +0.10, resilience +0.10, ego −0.10 (above 10.5), coachability +0.05, loyalty +0.05; Captain ~16
    and Mentor ~15 in their profiles.
75. **Drift:** add `leadership` to mentoring.json drift.traits (the shared drift, age limits); remove its own formula
    (progression.cpp:359-371 `leadership_hustle_week`'s leadership half, progression.json leadership; generator.cpp:413);
    no age decline.
76. **#133's Leadership training option:** build it as a push inside the per-season drift limit (practice.json
    `neverTrained` no longer lists it as a rating).
77. **Convert the thresholds to 1–20:** voice ×0.6 at 5 or less to ×1.4 at 19+ (room.cpp:516); mentoring 5 to 19
    (mentoring.cpp:75); players-only meeting 14+ (talks.cpp:388); sim_team.h:142 sends the trait as is.
78. **A retired player's first coaching job:** leadership and seasons weight the chance of position coach (no gate at
    80 and 10 seasons; staff_life.cpp:837-850).
79. **Character notes:** "A natural leader others follow" (top 2.5%), "Leads by voice and example" (~14+), "Respected in
    the room" (~12–13), "Keeps to himself" (~8–9), "Not a leader" (~7 or less); estimated by character scouting.

From **motor** (Locked 2026-12-07):
80. **Hustle becomes Motor, a 1–20 personality trait:** out of ratings.json and every rating list; into the
    personality traits (Grinder and Competitor list it high); existing saves convert 1 + 19 × hustle / 99; out of role
    weights (the gunner's 3) and archetype pushes; add `motor` to mentoring.json drift.traits; remove its formula
    (progression.cpp `leadership_hustle_week`, progression.json hustle) and the mood term; practice.json
    `neverTrained` drops it.
81. **Buy-in:** sends his motor × 0.80 to × 1.10 on the day (replaces the −4 to +2 points).
82. **Scouting:** motor is read from tape, much more accurately than other personality (fog); notes "Relentless
    motor" (top 2.5%), "Plays hard every snap" (~15+), "Good effort" (~12–14), "Effort comes and goes" (~7–8), "Takes
    plays off" (~6 or less).

From **man coverage** (Locked 2026-12-07):
83. **Scout lines:** "Stays in phase" (+3 to 5), "Sticky in man" (+6), "Blankets his man" (elite), "Gives up
    leverage" (−3 to 5), "Gets lost in man" (−6 or more); no drill, read from tape.

From **reading the defense** and **reading the offense** (Locked 2026-12-07):
84. **Rename in data:** `finding_space` → `reading_defense`, filed under Mental (ratings.json:57);
    `play_recognition` → `reading_offense`; every data file, archetype and role weight follows; saves convert by key.
85. **Send reading the defense for everyone**, the QB included (sim_team.h:225, :341: today finding space for
    catchers, play recognition for the QB).
86. **The QB's role weight:** play recognition 5 → reading the defense 5 (positions.json:172).
87. **Scout lines:** "Reads the defense in time" (+3 to 5), "Quick to read the defense" (+6), "Sees the whole field"
    (elite), "Slow to read the defense" (−3 to 5), "Fooled by the defense" (−6 or more). Reading the offense keeps
    its lines.

From **pocket presence** (Locked 2026-12-07):
88. **Scout lines:** "Comfortable in the pocket" (+3 to 5), "Climbs the pocket under pressure" (+6), "Unflappable in
    the pocket" (elite), "Gets happy feet" (−3 to 5), "Sees ghosts" (−6 or more); no drill, read from tape.

From **progressions** (Locked 2026-12-07):
89. **Scout lines:** "Works through his reads" (+3 to 5), "Gets through progressions quickly" (+6), "Elite
    processor" (elite), "Slow through his reads" (−3 to 5), "Locks onto his first read" (−6 or more).

**Scout lines for the movement ratings** (Rob 2026-12-07: each worded differently; "plus" at 6+ over his position's
typical (below elite), "solid" at 3–5 over it and "a beat slow" at 3–5 under it (Rob 2026-12-07), "rare" at or past his position's elite, "minus" at 6+ under his position's typical). Supersedes items 24 and
29's wording:
39. | Rating | Solid | Plus | Rare | A beat slow | Minus |
    |---|---|---|---|---|---|
    | Speed | Solid speed | Runs well | Rare top-end speed | A step slow | Lacks long speed |
    | Acceleration | Decent burst | Gets up to speed in a hurry | Explosive burst | A beat slow to get going | Slow to build up speed |
    | Quickness | Decent feet in tight spaces | Sudden feet | Elite feet in tight spaces | Feet a beat slow in tight spaces | Heavy-footed |
    | Change of direction | Can redirect at speed | Changes direction well at speed | Stops and cuts at full speed without losing a step | Loses a step when he redirects | Struggles to redirect at speed |
    Replaces "Pure speed" (fog.cpp:478–481).

From **arm strength** (Locked 2026-12-07):
90. **The arm strength roll** (person-bible.md Part 12): a physical roll by position (QB typical 71, elite 90;
    others 38–55), replacing its technical roll; the physical column, peaking late.
91. **The radar gun** at the combine and pro day (±1 mph); the display shows mph beside the number.
92. **Scout lines:** "Good arm" (+3 to 5), "Live arm" (+6), "Cannon" (elite), "Limited arm" (−3 to 5), "Can't
    push it downfield" (−6 or more).

From **short, medium and deep accuracy** (Locked 2026-12-07):
93. **Scout lines** per band (person-bible.md: "Accurate underneath" … "Can't hit the deep ball"); no drill, read
    from tape.

From **throw on the run** and **throwing hand** (Locked 2026-12-08):
94. **Throwing hand (new body fact):** every person, right or left (about 1 in 10 left, placeholder), set at
    creation, never changes; passed to the sim; shown as "Throws: R / L".
95. **Scout lines:** "Accurate on the move" (+3 to 5), "Makes throws on the run" (+6), "Elite off-platform"
    (elite), "Needs his feet set" (−3 to 5), "Erratic on the move" (−6 or more).

From **throw under pressure** (Locked 2026-12-08):
96. **Scout lines:** "Stands in and delivers" (+3 to 5), "Throws well under duress" (+6), "Delivers in a phone
    booth" (elite), "Mechanics break down under pressure" (−3 to 5), "Falls apart when hit" (−6 or more).

From **play fake** (Locked 2026-12-08):
97. **Scout lines:** "Sells the fake" (+3 to 5), "Convincing play-action" (+6), "Play-fake magician" (elite), "Lazy
    fakes" (−3 to 5), "His fakes fool no one" (−6 or more).

From **break sack** (Locked 2026-12-08):
98. **Scout lines:** "Hard to bring down in the pocket" (+3 to 5), "Shrugs off rushers" (+6), "Escape artist"
    (elite), "Goes down easily" (−3 to 5), "Goes down at first contact" (−6 or more).

From **release speed** (Locked 2026-12-08; the sim's curve kept, passplay.cpp:1682):
99. **Scout lines:** "Good release" (+3 to 5), "Quick release" (+6), "Lightning release" (elite), "Slight windup"
    (−3 to 5), "Long, slow windup" (−6 or more).

From **ball security** (Locked 2026-12-08):
100. **Scout lines:** "Secure with the ball" (+3 to 5), "Rarely puts it on the ground" (+6), "Elite ball security"
    (elite), "Loose with the ball" (−3 to 5), "Fumble-prone" (−6 or more).

From **vision** (Locked 2026-12-08):
101. **Scout lines:** "Sees the hole" (+3 to 5), "Patient, finds the crease" (+6), "Elite vision" (elite), "Misses
    cutbacks" (−3 to 5), "Runs into his own blockers" (−6 or more).

From **break tackle** (Locked 2026-12-08):
102. **Scout lines:** "Breaks arm tackles" (+3 to 5), "Hard to bring down" (+6), "Runs through tacklers" (elite),
    "Goes down on first contact" (−3 to 5), "Arm-tackle magnet" (−6 or more).

From **leg drive** (Locked 2026-12-08):
103. **Scout lines:** "Falls forward" (+3 to 5), "Moves the pile" (+6), "Pile mover" (elite), "Stops on contact"
    (−3 to 5), "No push after contact" (−6 or more).
104. **Rename** `trucking` → `leg_drive` in ratings.json, player data and saves (a migration for old saves), with
    the sim's item 129.

From **stiff arm** (Locked 2026-12-08):
105. **Scout lines:** "Good stiff arm" (+3 to 5), "Keeps tacklers off him" (+6), "Vicious stiff arm" (elite), "Weak
    stiff arm" (−3 to 5), "Never uses his off hand" (−6 or more).

From **catching** (Locked 2026-12-08):
106. **Scout lines:** "Reliable hands" (+3 to 5), "Natural hands catcher" (+6), "Elite hands" (elite), "Body
    catcher" (−3 to 5), "Drops the easy ones" (−6 or more); the gauntlet drill shows it.

From **concentration** (Cut 2026-12-08):
107. **Remove the trait** from ratings.json, player and coach data, creation, development and saves (a migration),
    its scout notes, and any report of lapses. The coach's blunder stays open (#177).

From **catch in traffic** (Locked 2026-12-08):
108. **Scout lines:** "Strong hands in traffic" (+3 to 5), "Holds on through contact" (+6), "Catches through
    anything" (elite), "Loses it to the punch" (−3 to 5), "Drops it when hit" (−6 or more).

From **acrobatic catch** (Locked 2026-12-08):
109. **Rename** `spectacular_catch` → `acrobatic_catch` in ratings.json, player data, saves (a migration), the UI
    and the roles' weights.
110. **Scout lines:** "Adjusts to bad balls" (+3 to 5), "Makes the circus catch" (+6), "80-20 ball winner" (elite),
    "Loses 50-50 balls" (−3 to 5), "Only catches it in stride" (−6 or more).

From **short, medium and deep routes** (Locked 2026-12-08):
111. **Creation:** each depth its own random technical roll (no shared center, no body leans); **test** generated
    classes for outliers (extreme gaps between depths).
112. **Scout lines** per depth (person-bible.md, routes): short "Sharp underneath" … "Can't separate underneath";
    medium "Clean intermediate routes" … "Easy to sit on"; deep "Stacks defenders" … "Never gets on top".

From **release** (Locked 2026-12-08):
113. **Scout lines:** "Clean off the line" (+3 to 5), "Beats press" (+6), "Elite release package" (elite),
    "Struggles with press" (−3 to 5), "Gets jammed up at the line" (−6 or more).
114. **The AI's press or off by matchup** (game plan, #177): playing off more against an elite releaser.

From **arm length** (Rob 2026-12-09):
115. **Creation link:** press +2 per half inch of arm length over his group's average (+4 an inch; under: the reverse), moving only the center
    of the press roll; marked for tuning. No other arm length links: blocking, shedding and rushing come from their
    own ratings alone.

## Unreal (3d session: unreal/)
From **height** (Locked 2026-12-06):
1. **Scale each player's model by his height** (today every player is drawn ×1.1).

From **weight** (Locked 2026-12-06):
2. **Draw each player's build by his weight** (presentation; the hit animation by mass ratio stays as it is).

From **arm length** (Locked 2026-12-06):
3. **Draw each player's arms in proportion to his arm length.**

From **hand size** (Locked 2026-12-06):
4. **Draw each player's hands in proportion to his hand size.**

From **throwing hand** (Locked 2026-12-08):
5. **Mirror the throwing motion for a left-handed thrower.**

From **throw under pressure** (Locked 2026-12-08):
6. **A hit-as-he-throws animation** (the rusher's arm on the QB mid-release, a wobbly ball).

---

## After the 2026-12-09 release (collecting, not sent)

### Sim (3d session: sim/)

From **hand fighting** (Locked 2026-12-09, person-bible.md; every number a starting value, to tune at the end):
1. **One contest, five outcomes** (`coverage.cpp:1012`): replace the clamped win roll (5%–90%) with Breaks free /
   Clean / Hands on / Ridden / Smothered, continuous in hand fighting against route squeeze (the Person Bible table
   against a 75 squeezer). Hands on caps the receiver at 97% of the defender's speed, Ridden 93%, Smothered 88%.
2. **Breaks free:** the defender loses about 0.2 s; no contests until he's back within 1.6 m.
3. **Off his track:** Ridden about 0.3 yd, Smothered about 0.6 yd, toward the defender's leverage side (outside
   leverage pushes inside), not always the sideline; limited by the room to the sideline. Drop the separate sideline
   pin (Smothered covers it).
4. **Working back:** no recovery while capped; Clean about 0.3 yd, Breaks free about 0.6 yd, open running about 0.3 yd
   per 0.5 s toward his track. The break happens from where he is.
5. **Every route, not verticals only:** from the end of release (about 5 yd) to the break, within 1.6 m, the receiver
   at 70%+ of his top speed downfield. Man, match, and zone defenders carrying him; not a zone defender sitting.
6. **Unsent ratings:** an unsent route squeeze or hand fighting plays as 75 (the defender still contests).
7. **Route squeeze** (Locked 2026-12-09): the same contest from the defender's side. Any defender carrying a
   receiver contests (corners, safeties, nickels, linebackers). Fit the curve so a low squeezer is beaten clean more
   often (Breaks free about 10% / 20% at 50 / 30 against a 75 hand fighter) than the hand fighting table's mirror.
8. **Boxing out** (Locked 2026-12-09): a contest every 0.1 s from the trigger (within about 1 m of each other and
   1.5 m of the landing spot, 0.3–0.5 s left, neither over 0.5 m ahead on the ball's line) until the ball arrives:
   hand fighting against route squeeze about 50%, strength × weight about 30%, balance about 20%; no height or arm
   length. The last result (receiver in phase / even / defender in phase) sets the defender's options in catch in
   traffic. Remove kRouteWindow (passplay.cpp:2270) in the same change.
9. **No squeeze on line ratings** (Rob 2026-12-09): remove `line_play_ratings`' compression above 75
   (drill.cpp:89-97) for every line rating, both sides, everywhere it's called (the RushPair constructor and
   body_params_from). Ratings reach the line at face value. Fix the stale comments (kPunchPop's ×1.38) and
   tools/tune/impact.cpp:129's "anchor (pass_block_power)" label.
10. **Pass block power** (Locked 2026-12-09): the punch force continuous with a positive floor (about ×1.35 / 1.0 /
    0.7 / 0.5 at 99 / 75 / 50 / 30, no sign flip); its counter bonus moves from swim and long arm to **power moves
    (bull and long arm)**, about +20 / 0 / −18 / −30 points; the swim's counter moves to pass block technique when
    it's ruled. A back's pickup strength is his strength (drop the (strength + power) / 2 + 5 blend); power is his
    punch only.
11. **Every person plays on his own card** (Rule, 2026-12-09; proposals/rating-squeeze-sweep-2026-12-09.md B2):
    replace the flat stand-ins with the player's own ratings: a blitzer's 60s and a back's 55s in pickups
    (passplay.cpp:4616-4645), the seal defender's 60s (2966-2973), the full-slide back (665-667: his own blocking
    ratings), the kicker as a body and tackler (kickplay.cpp:96, 513), the QB's carrier defaults (passplay.cpp:
    1181-1187, 1467-1470, 3176-3179). The hurt tight end's slot went to Tweaks and fixes (F21).
12. **Timings carry the fraction** (Rule, 2026-12-09, B3): one helper that rounds a tick count at random from the
    play's seeded random numbers, one roll when the timing is set; swap it in at the about 40 tick-rounding sites
    (read ticks, windups and cooldowns, the man reaction coverage.cpp:961-968, the zone break 1543, the QB's read lag
    qbread.cpp:628, the pickup lag, the jam). Tick minimums become curves. Re-pin the state hashes once.
13. **There is always a chance** (Rule, 2026-12-09, B4): no rating-driven chance held between hard limits or
    reaching 0% or 100%; each clamp is converted when its entry is ruled (the list: the sweep, B4 and C). Already
    ruled entries' clamps convert with their items here.
14. **Pre-snap's alignment error** (passplay.cpp:4520, only below 75): continuous, per pre-snap's Locked ruling
    (2026-12-07); missing from the earlier list.
15. **Pass block technique** (Locked 2026-12-09): first contact (drill.cpp:594-611 `engage()`) a curve, about 85 /
    50 / 15 / 5% at 99 / 75 / 50 / 30 against a 75 technique rusher, no floor; drop the speed rush tilt from it
    (596). Its counter bonus applies to technique moves only (swim, spin; club, rip, chops, snatch when built).
    The random punch (657, 1.2% a tick) reads technique: more early punches, and hands-out windows, from poor
    technicians. Cut the blocker's `finesse_moves` average (sim_team.h:274).
16. **Pass block footwork** (Locked 2026-12-09): **the race to the corner** (new): when an edge rusher speed-rushes,
    one contest at the corner, footwork against speed rush, a continuous margin in five bands (cut off / wins the
    corner / even / on his hip / beaten clean; the Person Bible table), replacing speed rush's flat drive multiplier
    (drill.cpp:529). The rusher's next move follows from his rush plan; the tackle's position carries into it (wide
    and moving: speed to power stronger; turned: an inside counter easier). A cut-off rusher ends deep and turns back
    (change of direction, motor); blocks re-form. Beaten clean raises the holding chance. **The race to the gap**
    inside, narrower bands. Get-off's head start waits for the get-off entry (use today's start until then). Footwork's
    counter bonus against speed moves when they're built (+20 / 0 / −18 / −30). A back's or tight end's pass block
    footwork sets his traction and turn rate while he pass blocks (skill_params, passplay.cpp:209-225).
17. **Run block power** (Locked 2026-12-09): **the push** (new physics on runs): each tick run block power drives
    against the defender's anchor (strength and weight under it), replacing the held defender's flat 0.45 drive
    (drill.cpp:247) and the anchor's roll-only term; tune the result to the five bands (drives off / moves / stalemate
    / gives ground / knocked back; the Person Bible table). **Take power out of the run engage roll** (drill.cpp:567,
    575, 622-623: −kRunDrive × (power − 0.75)); the shed becomes technique against block shedding (with run block
    technique's entry). The strike at contact keeps reading power. **Kick-outs and traps** (gaprun.cpp:317): the
    puller's footwork (arrival), technique (landing), power (against the end's anchor). The double's push waits for
    the double teams entry.
18. **Lead block cut** (Rob 2026-12-09): remove `lead_block` from the card (card.h), the management mapping
    (sim_team.h:277), data, the UI and fill_unsent; the lead blocker's slip roll (passplay.cpp:2958-2960, 2979) reads
    run block footwork (arrival) and technique (landing) like any block, power for the push.
19. **Run block technique** (Locked 2026-12-09): **the sustain**: one contest, run block technique against block
    shedding, in five bands (finishes / sustains / late shed / sheds at the hole / quick shed; the Person Bible
    table), replacing the engage roll's shed (drill.cpp:566-587, 622-625; gap schemes' custom rolls) and the contact
    "hold" (passplay.cpp:3999-4000 feeding contact.cpp:873): the band sets when he's off and how free his arms are.
    First contact (drill.cpp:594) a curve, 85 / 50 / 15 / 5%, inside hands shifting the sustain. Climbing
    (passplay.cpp:1282-1285, the seal's 2958): footwork for arrival, technique for the sustain. Holding chance in the
    two shed bands from penalty proneness (today only on a run_beaten or a torn link). Penetration moves to run block
    footwork's entry. **Amended 2026-12-10 (item 28):** the five bands become a per-tick shed chance with a
    time-to-get-off calibration table; "finishes" becomes the seal (plus a designed-angle bonus); holding when he's
    losing the sustain.
20. **Run block footwork** (Locked 2026-12-09): **the position contest** (new): at the snap for every in-line run
    block, footwork against get-off (on the line) or reading the offense and trigger (off the ball), in five bands
    (wins clean / fit / even / late / beaten; the Person Bible table), each block type scaling its difficulty
    (Offense Bible, Blocks (TBD)); the band sets the blocker's landmark and leverage (replacing run_block_input's
    fixed offsets, drill.cpp:338-349, as the aim). **Penetration is the Beaten band: remove the engage roll**
    (drill.cpp:561-587, 622-625, the gap schemes' custom rolls, gaprun.cpp:317's contest) now that power (the push),
    technique (the sustain) and footwork (position) each own their part. **Pulls:** add about 0 / 0.05 / 0.12 / 0.2 s
    at 99 / 75 / 50 / 30 to the pull's start; body speed after. **Climbs and seals** (passplay.cpp:1282-1285, 2958):
    footwork for arrival against the linebacker's read and trigger, technique for the sustain.
21. **Double teams** (Locked 2026-12-09): **retention**: while two blockers' hands are on him, scale the defender's
    anchor, block shedding, power rush, technique rush and speed rush by about 90 / 75 / 58 / 45% at double teams
    99 / 75 / 50 / 30; restore full value when it's one on one. Remove the power rush `min` (drill.cpp:185-189) and the
    pass double's flat bonuses (drill.cpp:526-534: the +0.25 counter, the helper-strength drive); the helper gets a
    real hands link. **The offense's combined push** (the pair's average run or pass block power, both bodies pushing)
    and **combined technique** (the coordination, 60/40 toward the weaker), replacing the run double's one roll
    (drill.cpp:573-577, which reads technique rush, a bug) and giving the run helper physics (passplay.cpp:4049). Run
    tables in the Person Bible. Doubles beyond the inside zone come with each scheme's review (Offense Bible).
22. **Blocking contact** (Locked 2026-12-09, blocking-contact.md, Game Day Bodies): **the gate** (a block battle only
    with the defender in the blocker's front arc, about ±60°, and not past his hip; otherwise a shove, a grab or
    nothing), replacing distance-only engagement and the 2.3 m early run reach (drill.cpp:662-683); **the angle read
    every tick** (square / the ride / glancing, blended, no mode switch or re-roll); **the ride** (the pair moving
    with combined momentum, footwork, technique and power steering); **the collision** (momentum plus the pop);
    **side hits** testing balance (blind side ×1.2); **leaving is easy** (the hands break easily straight away from
    the blocker; a hold keeps him), replacing the direction-blind break force (drill.cpp:600-601, world.cpp:225).
    **Note for items 9-21's blocking contests:** the five-band tables are **calibration targets** for continuous
    contact, not single rolls at contact.
23. **Blocking in space** (Locked 2026-12-09): replace the wall roll (passplay.cpp:1260-1305) and the return blocks'
    roll (kickplay.cpp:438-461) with **the approach** (Square / Gets a piece / Whiffed against block shedding, a
    calibration target) and **the settle** into a regular block (about 0.5 s locked or both slowed: run block technique
    and power take over); space or in-line by block type (a flag per block in the play data, with the Blocks review).
    Linemen in space read their own blocking in space (not 0). The approach reads the blocker's footwork in space
    (stalk movement today reads no rating, passplay.cpp:1941-1966). Holding on a whiff and in the shed bands (walls
    and returns have none today). Stop the wall code overwriting a tight end seal (passplay.cpp:1219, 1304, 2947).
    Returns keep the coaching edge; motor stays as the finish.
24. **Speed rush** (Locked 2026-12-09): replace the edge drive multiplier (drill.cpp:529) with the rusher's side of
    **the race to the corner** (item 16) and **the race to the gap** inside (four bands: walled off / even / half a
    man / through clean); **finishing the corner** (speed kept through the turn to the QB, about 90 / 80 / 65 / 55%);
    speed moves (dip, dip and rip, ghost, stutter) when built, the mirror of footwork's counter, speed rush setting
    their development. Every rusher who rushes (blitzers on their own card; the rush plan picks when).
25. **Power rush** (Locked 2026-12-09): the counter (item 10's mirror); **the push and the shed** against anchor
    (Gets home / Walks him into the QB / Drives him back / Stalemate / Anchored, a calibration target), the shed off
    the push owned by power rush; a rusher held near the QB can affect the throw while engaged; long arm lock-out;
    push-pull, hump, speed to power when built; physical fatigue; pass only (runs: anchor and block shedding).
26. **Technique rush** (Locked 2026-12-09): first contact and the counter mirrored from pass block technique (item
    15); **the move's result** (Clean win / Half a man / Stalled / Stuffed); the hand moves (swim, spin, club, rip,
    chop family, snatch-trap) when built; shedding in the pass rush from hand moves (block shedding not read on a
    pass); combinations as a second move after Stalled (the rush plan).
27. **Get-off** (Locked 2026-12-09): **the snap lag** (0.15 / 0.25 / 0.35 / 0.45 s from the ball moving, for every
    defender attacking at the snap); **the offense moves on the count** with a fixed 0.05 s lag (today everyone starts
    together); the head start through the physics, no bonus; the stunt's looper starts on get-off (pressure.cpp:74
    read speed); take get-off out of the lineman footwork slot (traction and turn rate, drill.cpp:109-114,
    sim_team.h:296; the blitzer pickup, passplay.cpp:4625).
28. **Block shedding** (Locked 2026-12-10; amends item 19): replace the run engage roll's shed (drill.cpp:567-625,
    the 2%-50% clamp, the hold against strength) with **the sustain as a per-tick shed chance** (time to get off a
    calibration target; run block technique's table the mirror); **the seal** (20 / 8 / 3 / 1% on a straight drive
    block plus a designed-angle bonus from blocking contact's angle) and **driven off the ball** (run block power's
    push, about 2 yd); a run's hands stop reading shedding alone (drill.cpp:594). **The shed side:** his fit's
    shoulder before the read, toward the ball after it, across the blocker's face costing extra. **The switch from
    rushing:** a blocked rusher keeps his rush ratings until the QB tucks it to run or the ball is caught, handed
    off, fumbled or intercepted, seen after reading the offense's new row (0.20 / 0.30 / 0.45 / 0.60 s) and his
    trigger lag. **Avoiding in space** is the mirror of item 23's approach. Remove the blitzer stand-ins
    (passplay.cpp:2968-2969). Special teams scores (game.cpp:1244-1246) wait for the role weight review.
