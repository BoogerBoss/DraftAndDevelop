# 01 · Offensive philosophies and systems (modern pro game, 2015+)

Researcher slice 1 of 9 (2026-11-17). Read with `BRIEF.md`. Real coaches/teams are examples only.

## Summary

The modern NFL does not run "systems" in the old pure sense: almost every offence is a hybrid of a
**language** (West Coast, Erhardt-Perkins, Coryell digits) and a **style** (wide-zone/play-action,
spread/RPO, gap/power, QB-run, vertical, quick-game). For the game, separate the two: the language is a
coordinator trait (install speed, how many tags/adjustments players can carry, how well it survives
personnel change); the style is the scheme entry (personnel mix, run families, concept weights,
tendencies). League-wide in 2024-26 the big measurable trends are: motion on ~62-65% of snaps (38% in
2015); under-center snaps back up from 29% (2023) to ~35% (2025) and 42.5% in Week 1 2026, because
play action works far better from under center (>75% of under-center dropbacks are PA vs ~10% from
the gun); early-down play action ~32%; RPOs peaked at 10.5% (2023) and fell to ~8% (2025); outside
zone up (31% of runs) and inside zone down (20%); 12/13 personnel up (2+ TE ~30% in 2024); designed
QB runs falling in efficiency; 4th-down attempts almost doubled in a decade (30.75 per team in 2025,
4th-and-1 go rate 71% in 2024). Defences answered with two-high, zone-heavy coverage (zone 75%,
man 25%), which is exactly why offences went back to heavy personnel, under-center PA and the run.
A scheme library entry therefore needs ~15 tendency numbers, a personnel mix, a run-family mix, a
concept menu with weights, "answers" per coverage family, and role/rating demands. The sim today
supports one 2x2 shotgun formation, six pass concepts and four zone-ish runs; the biggest gaps are
formations/personnel, under-center play action and boot, motion, gap runs with pullers, RPO/read
option, screens and tempo/4th-down aggression as data.

---

## 0. League baselines (use these as the "average coordinator")

| Metric | Value | Year / source |
|---|---|---|
| Called pass rate | 59.9% | 2026 YTD, NGS trends |
| Early-down play action | 32.0% | 2026 YTD, NGS |
| PA rate (all dropbacks) | ~25-26% (Lions led 38.4%) | 2024, nflverse/FTN via press |
| Pre-snap motion/shift | 38.0% (2015) → 50.0 (2020) → 56.4 (2023) → 61.5 (2024) → 63.9-64.0 (2025); 64.9 (2026 YTD) | PFF; NGS |
| Motion *at the snap* | 4% (2017) → 22% (2023) | ESPN |
| Under center (all snaps) | 29% (2023), 30.5% (2024), ~35% (2025), 42.5% (Wk1 2026) | ESPN/TruMedia |
| PA share of dropbacks | under center >75%; shotgun/pistol 9.5% | Wk1 2026, ESPN |
| EPA/dropback | under center 0.11 vs gun 0.04 (since 2021); equal without PA | ESPN |
| Personnel | 11: 55% · 12: 22% · 13: 9.5% · 21: 6% (rest 10/22/other) | 2026 YTD, NGS |
| 2+ TE personnel | 26% (2023) → 30% (2024) | Sharp |
| Run blocking families | outside zone 31%, inside zone 20%, man/duo 23%, gap (pull) 19% | 2026 YTD, NGS (since 2018: OZ +8, IZ -11) |
| Quick passing | 41.6% | 2026 NGS |
| 10+ air-yard throws | 32% | 2026 NGS |
| Tempo (hurry/no-huddle) | 8.8% (top team 2024: Colts 19.2%; 2025 top 16.1%) | NGS; FantasyFootballers; ETR |
| RPO share of plays | 9.86 (2021), 9.97, 10.52 (2023), 8.96 (2024), 7.95 (2025); ~3/4 are handoffs; 9% early down, 5% 3rd, 3% 4th | PFF |
| Screens | 2,469 in 2024 (most of 17-game era); Lions 44% success | PFF |
| Deep (20+) passes | 2,359 in 2024, fewest since 2009; go-route target rate 12.6% (lowest tracked) | PFF |
| 4th down | 766 attempts, 56-57% conv (2024); 4th-and-1 go 71% (2024) vs 42% (2014); 30.75 att/team (2025) vs 16.72 a decade earlier | Fox, PFF, AP |
| Defence faced | zone 75% / man 25%; single-high 50%, split-safety 44%, Cover 0 6%; blitz 32% | 2026 YTD NGS |

These replace/inform the sim's flat call sheet (§13: 52% run on 1st down etc.).

---

## 1. Languages vs styles (how to model "system")

| Language | How a play is called | Example call | Strength | Cost |
|---|---|---|---|---|
| **West Coast** (Walsh/Holmgren lineage; Reid, Shanahan, McVay, LaFleur all speak a WCO dialect) | Formation + motion + protection + concept named for one receiver's route + tags | "Green Right Strong Slot, Spider 2 Y Banana"; 49ers: "Wide Right Clamp F Short P14 Jab Z Rider F Shallow" (~7 parts) | Infinitely tweakable, precise; every player gets exact instruction | Long calls, heavy memorisation, slow install; tempo harder |
| **Erhardt-Perkins** (Patriots; many Belichick-tree staffs) | Formation + one word per concept, often one word per *side* ("Ghost/Tare"); protection built into formation | "Deuce Left, Mesh" | Same concept from any personnel/formation; fast no-huddle; easy to swap personnel weekly | Less individual precision; players must learn concept rules for every spot |
| **Coryell digit system** (Gibbs, Turner, Martz, Arians) | Formation + protection + digits = routes for X/Y/Z by number (route tree 1-9, odds out, evens in, 9 = go) + back's route | "Twin Right Fly, Scat Right, 25 F Post Swing"; "896 H-Option" | Built for vertical stems and timing; easy to invent combos | Calls grow long; digit trees differ team to team |
| **Air Raid / spread "one-word"** (Leach/Mumme → Kingsbury, college staffs) | Formation word + concept word; signals; tempo | "Trips Right, Y-Cross" | Tiny playbook, massive reps, tempo | Thin menu, predictable; little under-center/PA |

**Game recommendation:** make `language` a coordinator attribute, not a scheme. Effects (estimates):
install cost per new play (WCO 1.3x, Coryell 1.1x, EP 0.8x, one-word 0.6x), tempo ceiling (EP/one-word
high, WCO low), "tag capacity" (how many adjustments per play the AI uses; needs player `pre_snap` /
`scheme_discipline`), and scheme-change friction when a new coordinator arrives.

---

## 2. Modern West Coast (Reid-style, and the broader WCO base)

**Identity / beliefs.** The short pass is an extension of the run: high-percentage, rhythm, timing
throws (3- and 5-step tied to the drop) to playmakers in space, YAC over air yards. Ball control,
first downs, keep the QB clean. Modern form (Reid, Sirianni-era Eagles 2x2 horizontal game,
Payton) adds shotgun spread sets, RPOs, screens, heavy motion and shot plays.
**Example data.** Chiefs: Mahomes in shotgun 80.6% of snaps (2024, 3rd most); WR screens 15.6% of
his throws (2024, NFL high, NGS); Chiefs ran 199 RPOs in 2025 (49ers 11). Eagles 2024: most 2x2
formations in the league, run rate 58.1%, PROE last (32nd) — WCO language, run-first identity.
**QB.** "Field general"/"Pocket passer": short/medium accuracy, release speed, anticipation,
progressions, pre_snap. Arm strength is a bonus not a requirement.
**Personnel.** 11 base (60-75%), some 12. Slot + flex TE matter; RB must catch (Third-down back /
Receiving back). WRs: Route runner, YAC threat. OL: Pass protector/Technician (quick sets).
**Concept menu (weights, estimate).** Quick game 30% (slant-flat, stick, spacing, hitch-seam), drive /
shallow cross / mesh 20%, curl-flat / spot (snag) 10%, flood / sail 8%, screens 10% (RB, WR bubble,
tunnel), RPO 8%, dagger / levels 7%, shots (post-wheel, deep cross) 7%.
**Run game.** Zone (inside zone, outside zone) plus counter, draw; run ~42-45%.
**Vs coverage.** Cover 3: curl-flat, stick, flood/sail, seam-flat; Cover 2: smash, hole shots,
levels; Cover 4: drive/shallow under the quarters safeties, flat-curl; Man: mesh, rubs, stack/bunch
releases, option routes for the slot/TE (Y-option), RB angle; Pressure: hot slants, screens.
**Counters.** Rally-and-tackle zone that caps YAC; bracket the TE/slot "first read"; disguise
rotations to break timing; pattern-match the crossers; force long fields (it is less efficient on
3rd and long).

---

## 3. Erhardt-Perkins / concept-based

**Identity.** The *concept*, not the formation, is the unit: the same "Ghost" (3-man vertical-
out-flat) or "Tare" pairs can be run from 2x2, 3x1, empty, 12 or 21 personnel. Weekly game-plan
offence: change personnel and formation to create the matchup the plan wants, then call a known
concept. Pairs perfectly with no-huddle and with a QB who changes plays at the line.
**Example.** 2007-2019 Patriots (Brady): huge weekly variation in personnel (one week 21/22 power,
next week empty spread), "two-word" side-by-side concepts, heavy line-of-scrimmage audibles.
**QB.** "Field general": pre_snap 3+, progressions, anticipation, leadership; quick release.
**Personnel.** Anything; values versatile TEs (Inline *and* Flex) and receiving backs.
**Concept menu.** Two-man side concepts combined: hitch-flat ("Ghost"-type), out-up, stick,
spacing, mesh, levels, double-china, slant-wheel; heavy option routes (slot/TE read leverage).
**Tendencies.** Pass 58-62%, PA moderate (18-22%), tempo/no-huddle above average (10-20%).
**Vs coverage.** Pre-snap read picks the side; answers are pairs (one beats man, one beats zone).
**Counters.** Disguise and post-snap rotation (QB "solved" the wrong look); deny the line-check time
(late shifts); physical man to break option routes.
**Data.** Treat EP mainly as a **language** (§1) plus a "game-plan variance" tendency: personnel and
formation mix shifts week to week by opponent (a `weeklyVariance` field, 0-1).

---

## 4. Shanahan / McVay wide-zone + play-action + motion family

**Identity / beliefs.** Everything looks the same until it isn't. Wide (outside) zone stretches the
whole front horizontally; the back reads the first down-lineman outside the tackle and bends,
bounces or cuts back. Boots, nakeds, keepers and deep crossers come off the identical action, so
linebackers who flow to the run vacate the area the throw goes to. Motion (jet, orbit, short,
"fly") and condensed/tight splits create run angles and stretch defenders horizontally. Under center
is back because PA from under center is the best dropback type in football (EPA 0.11 vs 0.04).
**Team data.**
- 49ers: 73% of RB carries zone in 2024 (54% outside, 19% inside); 21 personnel ~36% (2023),
  ~35% (2024) — top two in NFL (FB Juszczyk as move piece); motion 79.2% (2022); led NFL in
  under-center non-PA dropbacks (2.6 per game on early downs, 2024); RPOs nearly zero (11 in 2025).
- Rams (McVay): 11 personnel 80% (2017), 89-92% (2018, NFL high), ~90% (2022); then in 2025 shifted
  to heavy 13 personnel; motion 74-77% (2024, NFL #1/#2); PA 30.7% (2024); ~60% under center;
  but also led NFL in man/gap run share (43%, 2024) — the "zone family" now mixes in pin-pull and
  counter. Success vs zone coverage #1, vs man #28 (SIS 2024).
- Dolphins (McDaniel): motion 83.5% over his tenure, 80.3% in 2023 (NFL #1), elite speed WRs.
- Lions (Ben Johnson): PA 38.4% (2024, #1); counter + duo + zone almost 50/50 gap/zone; screens 44%
  success; most aggressive 4th-down team 2021-23 (118 attempts).
- Vikings, Packers, Falcons, Texans, Commanders 2026: same family. Vikings lowest shotgun rate
  2024; Texans most condensed formations (~27 plays/game).
**QB.** Pocket passer/field general who throws on the move: play_fake, throw_on_run, anticipation,
medium accuracy, timing; mobility "enough" to boot. Under-center footwork (a ratings gap today).
**Personnel / roles.**
- OL: **Zone mover** archetype (run_block_footwork, agility, blocking_in_space); smaller, athletic;
  C critical (reach the 1-tech).
- RB: one-cut back — vision, acceleration, patience (rulebook §20 notes backs always sprint).
- FB (21 pers.): lead_block + catching (Receiving fullback).
- TE: Inline who can reach-block the edge and leak on boots (run_block_technique, release).
- WR: YAC threat / Route runner; *blocking* (crack, stalk) is a real rating here.
- "Gadget"/wide back (Deebo Samuel: ~11% of snaps at RB in 2021, 4.5 carries/game).
**Structure.** 11/12/21 mix (≈50/25/20), under center 40-60%, motion 70-85%, condensed splits,
nub/tight bunch. Runs: outside zone 35-45%, inside zone 10-20%, duo/split zone, toss/crack,
counter/pin-pull 15-25%, jet sweep 3-5%.
**Pass menu (weights, estimate).** PA/boot (naked, flood off boot, keeper) 25%; PA deep over /
yankee (two deep crossers vs MOFC) 8%; drive / dagger / dig-post ("Z Rider") 15%; quick game 15%;
screens (RB, tunnel, jet) 10%; dropback dagger/levels 12%; shots (post, go) 5%; misc 10%.
**Vs coverage.** Single-high (Cover 1/3): PA deep cross, yankee, post-dig, boots to the flat;
two-high: run it (light boxes), keepers, dig/curl under the safeties; man: crossers, motion rubs,
bunch; pressure: screens, quick, "can-can" check to a run.
**Counters.** Fangio/Staley two-high, light-box (6-1, 5 down) shells with wide edge players that
force wide zone back inside and keep the safeties over the crossers; squeeze-and-spill on the edge;
"mush" containment on boots (edge player stays home vs naked); disguise middle-of-field; spin-to-man
vs motion (Spagnuolo, MacDonald: man-match and simulated pressure after motion). Shanahan vs Fangio
history: Shanahan's teams were held to almost nothing in four meetings (Press Democrat).
**Data.** `zone_run` entry exists (passRate 0.52, PA 0.32) — keep, rename `wide_zone_pa`; add
underCenter 0.5, motion 0.78, motionAtSnap 0.35, personnel 11/12/21/13 ≈ .50/.22/.20/.08, run
families OZ .40 IZ .15 duo .10 gap .20 toss .10 jet .05.

---

## 5. Vertical / Coryell-derived

**Identity.** Win with timing throws at depth: 7-step and 5-step hitch drops, two or three vertical
stems on every pass, "no-risk-it no biscuit" (Arians). Max protection (7-8 men) to buy time; deep
ball as the main explosive source; outside-breaking intermediate routes (comeback, dig, deep out,
seam). Power run supports PA shots. In 2024-25 it is the least fashionable style: 20+ yd attempts
fewest since 2009, go-route target rate 12.6% (lowest tracked) — two-high zone took it away.
**Examples.** Arians/Leftwich Buccaneers 2019-21 (Brady: deep shots, 12 personnel); 2024 Steelers
with Wilson (2nd-highest vertical rate; ~50% of non-screen attempts vertical or short out);
Darnold 2024 Vikings (54% of throws 5-20 yds, ADOT 8.7); Herbert 2024 (ADOT 8.7).
**QB.** Gunslinger: arm_strength, deep_accuracy, throws_deep, pocket_presence, toughness (takes
hits holding the ball). Tolerates lower short accuracy.
**Personnel.** Two Deep threat / Big body boundary WRs; Inline TE who blocks plus seam threat;
Pass protector OL with anchor (long drops = long rush); Power back or one-cut back for PA.
**Menu (estimate).** Dropback verticals (4 verts, Y-seam, post-wheel, dagger, "585 H-option",
comeback-dig) 35%; PA shots 15%; intermediate outs/comebacks 15%; screens 8%; quick 12%; draws 5%.
**Tendencies.** Pass 58-63%, PA 25-30%, ADOT 9-10 (league ~8), max-protect share high (25%+),
sack rate high, INT rate high, explosive rate high.
**Vs coverage.** Single-high: four verts/seams (two-on-one the FS), post-dig vs Cover 3,
go/fade vs Cover 1; two-high: hole shots (Cover 2 honey hole, smash corner), dagger/seams vs Cover
4 conflict; man: go/back-shoulder, double moves.
**Counters.** Two-high/quarters with cap, rush 4 drop 7, bail corners; quick pressure (long drops).
**Data.** Add `deepShare` 0.20-0.25, `maxProtect` 0.25, `adot` 9.5.

---

## 6. Air Raid influence in the NFL

**Identity.** Few plays, endless reps; spread the field horizontally with 2x2/3x1 shotgun and wide
splits; QB reads half the field; mesh, Y-cross, shallow, four verts, stick, snag, "Y-sail";
screens as the run game; tempo. In the NFL it shows up as **concepts and tempo, not a whole
offence** (Kingsbury 2019-22 Cardinals, 2024 Commanders; McVay/Johnson/LaFleur all run mesh and
Y-cross; college QBs arrive fluent in it).
**Data.** 2024 Commanders: Mesh called 28 times; RPO rate 4th, PA rate 4th (SIS); 4th down 20/23
(87%). Drop to mid-pack EPA in the second half; critics: little route variation. Kingsbury 2019
Cardinals: league-high tempo, 10 personnel usage. Colts (Steichen, not Air Raid but spread tempo):
no-huddle 19.2% (2024, #1).
**QB.** Field general / quick processor: short_accuracy, release_speed, progressions (half-field),
decisions; mobility a plus (scramble); Dual threat common in the NFL version.
**Personnel.** 10/11 (4-WR sets), Slot WRs, Receiving back (Third-down back role, as the existing
`air_raid` override does), Pass protector OL with quick sets; TE optional.
**Menu (estimate).** Mesh 12%, Y-cross 10%, shallow/drive 10%, four verts 10%, stick/snag/spacing
15%, screens (bubble, tunnel, RB) 15%, RPO (glance, bubble) 8%, draw/inside zone (read) 15%,
smash/levels 5%.
**Tendencies.** Pass 62-68%, PA 10-15% (shotgun), shotgun 85-95%, motion low (40-55%), tempo
15-25%, 4th-down aggressive.
**Vs coverage.** Mesh/shallow beat man; four verts beats Cover 3 (seams) and Cover 1 (outside
leverage); Y-cross beats Cover 3 and quarters (cross the field behind LBs); stick/snag beat zone
flats; screens beat pressure and soft corners.
**Counters.** Rush 4 drop 7 with LBs who "wall" crossers; trap corners vs the flat; match-quarters;
hit receivers on mesh (legal contact); disguise; heavy fronts to force the run to carry them; tempo
punishes substitution, so play a dime that can stop the run.

---

## 7. Spread / RPO offences

**Identity.** Make one defender wrong every play. The RPO pairs a called run (inside zone, power,
counter, duo) with a quick throw (glance, bubble, hitch, slant, stick, now screen) read off one
"conflict" defender (overhang/apex LB, nickel, or safety). If he plays run, throw; if he plays
pass, hand off with numbers. Variants: pre-snap RPO (box count / leverage), post-snap read of the
conflict defender, "pop pass" to TE. Run-first numbers-game; also protects young QBs.
**Data.** RPO share 10.5% (2023 peak) → 7.95% (2025); FBS 23%. ~75% of RPOs end as handoffs (2025:
Jaguars 93% run, Browns 91, Jets 90, Ravens 89, Lions 88; only Rams and Texans ~50/50). RPOs 4.53
yds/play, 52.3% "successful play" vs 5.43 / 48.1% for non-RPO (PFF 2021-25) — safer, lower ceiling.
2024: 3,377 RPOs (3,957 in 2023), explosive plays per team lowest in 5 years. Packers 2024 RPO #2,
screens #2, led NFL in run rate from 11 personnel (41%); Bills RPO #6; Commanders #4; Chiefs 199
RPOs (2025). Use drops sharply on 3rd/4th down (5% / 3%).
**QB.** Quick decision + accurate short throws; release_speed, decisions, short_accuracy;
mobility helps (zone read tag), size not required.
**Personnel.** 11 (3 WR) to create a light box; slot WR who wins quick (slant/glance), TE who can
block and run a seam/pop. OL: run blockers who stay at the line (illegal man downfield rule:
linemen can't be >1 yd downfield on a pass), so pass/run blocking must look the same.
**Menu.** Zone-glance RPO, power-bubble, counter-stick, duo-slant, now-screens tags; plus normal
spread dropback (smash, snag, curl-flat) and zone read.
**Vs coverage.** Single-high + 7/8-man box: throw (glance/slant behind the robber, bubble vs
apex); two-high + light box: hand off; man: slant/now RPO vs press, bubble vs off.
**Counters.** "Fit by alignment" defence that doesn't put one man in conflict (two-high plus a
plus-one box with a nickel who can play both), "cloud" corners vs bubble, LBs with eyes on the
OL (high-hat / illegal man downfield), disguise the conflict defender's job (exchange), pressure
the mesh. The 2023-25 decline is mostly defence learning this (PFF).

---

## 8. Gap / power-run identities

**Identity.** Win with angles and double teams: down blocks on the play side, pullers (guard,
tackle, TE, FB) kick out and lead through the hole. Power (kick-out + guard wrap), counter (GT or
GH pull), trap, duo (gap-ish, doubles without pullers), iso, pin-pull outside. Heavy personnel,
under center or pistol, "bully ball"; PA off it for shots. Pairs with defences that lean nickel.
**Data.** League: gap (pull) 19%, man/duo 23% of runs (2026 NGS). Rams led man/gap share 43% (2024),
Bills 38%; Buccaneers most efficient gap team 2024 (27th the year before); Chargers 2024 (Roman):
gap rate #5, PA rate #1, PA EPA #3 vs non-PA #16 (SIS); Lions counter-heavy; Ravens heavy personnel
~2/3 of snaps 2024, 11 personnel usage last, 3,189 rush yds at 5.8 ypc.
**QB.** Any, but PA quality (play_fake), deep accuracy for shots; Pocket passer or Dual threat.
**Personnel / roles.**
- OL: **Road grader** (run_block_power, strength) at guards; guards and tackles must pull
  (speed, run_block_footwork for pulling); C who can block back.
- TE: Inline x2 (12/13), sometimes a sixth OL as TE; FB: Lead blocker.
- RB: Power back / Workhorse back (trucking, break_tackle, vision, ball_security).
- WR: Big body / blocker; "possession" plus one deep threat for PA.
**Structure.** 12/13/21/22 ≈ 50-65% of snaps; under center 45-60%; motion moderate (55-65%, mainly TE
/ FB motion to set the strength); run share 48-55%.
**Run family mix (estimate).** Power 20%, counter 20%, duo 20%, inside zone 15%, iso/lead 10%,
trap/pin-pull 10%, sneak 5%.
**Pass menu.** PA deep over, PA flood/boot, TE leak, max-protect shots; dropback flood and curl.
**Vs coverage.** Two-high/light box: run; single-high/8-man: PA deep shots, boot; man: TE/FB
leaks, flood.
**Counters.** Spill pullers (force the ball wide to pursuit), wrong-arm the kick-out, penetrating
DTs who cross the face of down-blockers (blow up pullers' path), heavy base defence (Lions 2025 base
on 82% of 1st downs; league base 23.5% → 29.6%, 2025), 8-man fronts on early downs, and making them
pass on 3rd and long.

---

## 9. QB-run and option-based offences (Ravens-style, read option, designed QB runs)

**Identity.** The QB is a runner, so the offence gets the 11th blocker / "plus-one" in the box.
Read option (zone read: read the backside end; give or keep), RPO-option, QB power/counter (QB is
the ball carrier, back leads), QB draw, speed option (pitch), designed QB sneaks/push, inverted
veer, plus scrambles off boots. Formations: pistol (back behind QB, threatens both sides), heavy
personnel, unbalanced lines, jumbo/"full house" backfields.
**Data.**
- Ravens 2019 (Roman): 569 pistol plays (more than all other teams combined); 170 read-option
  runs at 6.9 yds/play; personnel 11 47% / 12 18% / 21 10% / 22 15%; NFL rushing record 3,296 yds.
- Ravens 2023-24 (Monken): fewer designed QB runs, more spread and dropback (80.1% early-down
  dropback rate through Week 8 2024, NFL high), yet still 4th-most designed runs; 2024: 3,189 rush
  yds, 5.8 ypc, Jackson 915 yds; heavy personnel 2/3 of snaps.
- League designed QB runs: ~31 a week at 6.0 ypc / 54% success / +0.2 EPA (2022) → 4.3 ypc /
  48.4% / +0.1 (2025); 11 in Week 1 2026 (under-center trend pushes them out).
- Allen designed-rush share of his runs 19.2% (2021) → 14.0% (2024); Hurts 90 designed runs (2024,
  most) but no meaningfully positive EPA on non-sneak designed runs since 2022 (SIS); Eagles 145
  sneaks since 2021 (next: Bills 77), tush push ~81% conversion.
**QB.** Dual threat / Scrambler: speed, acceleration, agility, ball_security, toughness (injury
exposure), decisions on the read (play_recognition); throw_on_run.
**Personnel.** Inline TEs and a FB (lead/insert), Power back + speed back; OL that can down block
and pull (gap) and reach (zone); WRs who block.
**Run mix (estimate, Ravens 2019 style).** Zone read 20%, inside/outside zone (RB) 25%, power /
counter (RB) 20%, QB power/counter/draw 15%, option (speed, veer) 5%, sneak 5%, misc 10%; run share
50-55% (Ravens 2019 ran on ~55-57%, estimate from team totals).
**Vs coverage.** Single-high + 8 in box: still numbers with QB as runner; deep PA shots vs safeties
who fill. Two-high: run. Man: QB scrambles kill man (defenders' backs turned) — Ravens' main pass
answer is time-to-scramble plus seams/crossers.
**Counters.** Scrape exchange (end squeezes, LB scrapes to QB), "mesh charge"/hitting the QB on every
read (risk/injury tax), quarters with safeties as force players, spy/rush lanes, mush-rush with
contain, playing man with eyes (spy) only if rushers don't open lanes. Make them throw from behind
(2-score games end the option).

---

## 10. "Positionless" / matchup-heavy approaches

**Identity.** Not a scheme so much as a deployment philosophy: move the best players to the
matchup the defence can't handle (TE split wide vs a nickel, RB in the slot vs a LB, WR at running
back — "wide back", FB as move TE), using motion/shifts to see who travels and to change
personnel *in effect* without substituting.
**Examples.** Deebo Samuel (WR) at RB on ~11% of snaps (2021); McCaffrey as RB and slot; Kelce
(Reid) in the slot and as X-iso; Juszczyk in 21 making defences guess base vs nickel; Lions with
St. Brown motion; Ravens with TEs everywhere; Rams 13 personnel with TEs flexed out.
**Why it works.** Defences match personnel at the sideline (offence 21 → defence base); then the
offence spreads out and has a base LB on a WR, or stays heavy vs nickel and runs. Two-way threat
players (Flex TE, Receiving fullback, Gadget WR, receiving back) are the multiplier.
**Counters.** Big nickel / "positionless" defenders (safety-LB hybrids), match-zone over man, keep
the same defensive personnel and play disguised zone, check-with-me calls when alignment shows the
mismatch.
**Data.** Model as a scheme-agnostic tendency `matchupHunting` (0-1): probability per play the AI
aligns a "versatile" player out of his base spot when a mismatch rating gap exceeds a threshold;
plus a `versatility` value per player (proficiency in a second role). Uses roles Flex, Gadget,
Receiving fullback, Receiving back.

---

## 11. Coordinator philosophy beyond the system

The same system called by two coordinators looks different. Make these coordinator traits that
modify the scheme's base tendencies (all are measurable, so they can be tuned):

| Trait | What it changes | Real range (data) | Suggested field |
|---|---|---|---|
| **Run-pass balance** | Pass rate over expected | Eagles 2024 PROE last (58% run); Ravens 2024 80% early-down dropback through Week 8 | `proe` -0.10..+0.10 |
| **Tempo** | No-huddle share, seconds per snap | league 8.8%; Colts 2024 19.2%; slow teams ~0-2% and drain clock | `tempo` 0-0.25, `secsPerSnap` |
| **4th-down aggression** | Go rate vs a model | 4th-and-1 go 71% (2024); Lions most attempts 2021-23 (118); Commanders 2024 20/23; teams agreed with PFF's model only 74.5% of the time (2024) | `fourthDownAggression` multiplier on a win-prob go threshold |
| **2-point aggression** | Go for two | tied to the above (estimate) | `twoPointAggression` |
| **Shot appetite** | Deep share / ADOT / max-protect | 20+ throws fewest since 2009 (2024) | `deepShare`, `adot` |
| **Scripting & self-scouting** | Opening-script tendencies | PA on 46.4% of opening-play dropbacks (2021-25); Ravens 46.6% PA on scripted plays | `scriptPA` boost first 15 plays |
| **Motion appetite** | Motion and at-snap motion | 41% (Broncos 2024) to 80-84% (Dolphins, Bills) | `motion`, `motionAtSnap` |
| **Personnel creativity** | Weekly variance in personnel | EP coaches high | `weeklyVariance` |
| **Risk with the ball** | QB "aggressiveness" & sticks bias | 3rd-and-11+ converted 16.4% (2024); checkdown culture vs push | `sticksBias` (throws past the sticks on 3rd) |
| **Game-state discipline** | How fast they abandon the run when behind | estimate | `trailingPassBoost` |
| **QB-run use** | Designed QB run share | Allen 19% → 14%; league QB runs declining | `designedQbRun` |
| **Adaptation** | In-game adjustment speed to defence's tendencies | needs §20 "opponent tendencies" | `adaptRate` |

---

## Data suggestions (scheme library entry)

Proposed shape (extends `schemes.json` `offence[]`; numbers are first-pass estimates calibrated to the
real ranges above; "lg" = league baseline from §0).

```jsonc
{ "id": "wide_zone_pa", "label": "Wide zone / play action", "weight": 1.2,
  "language": "west_coast",                    // or: erhardt_perkins | coryell | one_word (coordinator trait default)
  "packages": { "base_off": 0.48, "twelve": 0.22, "twentyone": 0.18, "thirteen": 0.06, "third_down": 0.04, ... },
  "roleOverrides": { "twentyone/FB": "Fullback", "base_off/RB": "HB" },
  "roleDemands": {                              // extra rating weights on top of role weights
    "OL": { "run_block_footwork": 2, "agility": 1, "blocking_in_space": 2 },
    "QB": { "play_fake": 2, "throw_on_run": 2 },
    "WR": { "blocking_in_space": 1 },
    "RB": { "vision": 2, "acceleration": 1 } },
  "tendencies": {
    "passRate": 0.55, "proe": -0.02,
    "playAction": 0.32, "underCenter": 0.50, "shotgun": 0.45, "pistol": 0.05,
    "motion": 0.78, "motionAtSnap": 0.35,
    "rpo": 0.02, "screen": 0.08, "designedQbRun": 0.01, "boot": 0.08,
    "quickGame": 0.35, "deepShare": 0.16, "adot": 8.0, "maxProtect": 0.12,
    "tempo": 0.04, "fourthDownAggression": 1.0 },
  "runFamilies": { "outside_zone": 0.40, "inside_zone": 0.15, "duo": 0.08, "counter": 0.12,
                   "pin_pull": 0.08, "toss_crack": 0.10, "jet_sweep": 0.05, "sneak": 0.02 },
  "conceptWeights": { "pa_boot": 0.20, "pa_deep_cross": 0.10, "drive": 0.10, "dagger": 0.08,
                      "z_rider_dig_post": 0.07, "quick": 0.15, "screen_rb": 0.05, "screen_wr_jet": 0.05,
                      "levels": 0.05, "mesh": 0.05, "shot": 0.05, "other": 0.05 },
  "coverageAnswers": {                         // multipliers on conceptWeights when the defence shows/has shown X
    "single_high": { "pa_deep_cross": 1.5, "dagger": 1.3, "quick": 0.8 },
    "two_high":    { "run": 1.25, "drive": 1.3, "pa_deep_cross": 0.7 },
    "man":         { "mesh": 1.6, "drive": 1.4, "screen_wr_jet": 1.2 },
    "pressure":    { "screen_rb": 1.6, "quick": 1.4 } },
  "situations": { "third_short": {...}, "third_long": {...}, "red_zone": {...}, "two_minute": {...} } }
```

Suggested starting values for each style (estimates; real anchors in brackets):

| Field | West Coast (modern) | Wide zone PA | Vertical | Air Raid | Spread RPO | Gap power | QB option | lg |
|---|---|---|---|---|---|---|---|---|
| passRate (neutral) | .60 | .55 | .60 | .66 | .55 | .48 [Eagles .42] | .46 [Ravens '19 .45] | .60 |
| playAction | .20 | .32 [Lions .38] | .27 | .12 | .18 (excl. RPO) | .30 [Chargers #1] | .28 | .26-.32 |
| underCenter | .20 [KC .21] | .50 [Rams ~.60] | .45 | .05 | .10 | .55 | .20 (+pistol .40) | .35 |
| motion | .65 | .78 [MIA .83] | .50 | .45 | .60 | .60 | .60 | .64 |
| rpo | .10 [KC] | .02 [SF] | .03 | .08 | .18 [GB/WAS top-5] | .04 | .12 | .08 |
| screen | .12 [KC WR scr .16 of att] | .08 | .06 | .14 | .12 | .07 | .06 | ~.08 |
| designedQbRun (of runs) | .04 | .02 | .02 | .06 | .08 | .03 | .25 | ~.06 (est) |
| deepShare (20+) | .12 | .16 | .23 | .16 | .14 | .18 | .16 | ~.12 |
| tempo | .08 | .04 | .05 | .20 | .12 | .02 | .05 | .09 |
| 11 / 12 / 13 / 21 / 22 / 10 | .70/.18/.02/.05/.02/.03 | .48/.22/.06/.18/.04/0 | .55/.30/.05/.05/.05/0 | .75/.05/0/0/0/.20 | .72/.18/.02/.05/.01/.02 | .35/.30/.10/.12/.13/0 | .45/.20/.05/.12/.15/0 | .55/.22/.10/.06/.03/.02 |
| Run families (main) | IZ .35 OZ .25 counter .15 draw .10 | §4 | power .25 counter .20 IZ .20 draw .15 | IZ (read) .50 draw .25 | IZ .40 power .20 counter .20 duo .10 | §8 | §9 | OZ .31 IZ .20 man/duo .23 gap .19 |

Roles each style leans on (use `roleOverrides` / `roleDemands`; role names from `positions.json`):
- **West Coast:** QB Field general; RB Third-down back; TE Flex; WR Route runner + YAC threat; OL Pass protector/Technician.
- **Wide zone PA:** OL Zone mover; FB Fullback (Lead blocker/Receiving); TE Inline (reach + release); WR YAC/blocker; RB one-cut (vision); QB play_fake/throw_on_run.
- **Vertical:** QB Gunslinger; WR Deep threat x2 / Big body; TE Inline; OL Pass protector (anchor, pass_block_power).
- **Air Raid:** QB Field general/Dual threat; WR Slot x2; RB Third-down back; OL Pass protector; no FB.
- **Spread RPO:** QB quick release + decisions; Slot WR; TE Flex/"pop"; OL balanced.
- **Gap power:** OL Road grader (+ pulling speed); TE Inline x2; FB Lead blocker; RB Power/Workhorse.
- **QB option:** QB Dual threat/Scrambler; RB Power + Speed; TE Inline; FB; OL down-block + pull.
- **Matchup / positionless (modifier):** Flex TE, Gadget WR, Receiving fullback, Receiving back; per-player `versatility`.

Other data notes:
- Package ids needed: `twentyone` (21), `thirteen` (13), `twentytwo`/jumbo, `empty`/`ten` (10/00) — current
  packages (base_off=11, twelve, third_down, short_yardage, goal_line_off) can't express 21 or 13,
  which are the two biggest 2023-26 shifts.
- Keep `language` and the "philosophy" traits of §11 on the **coordinator**, scheme only carries defaults.
- Tendencies should be **by situation** (down × distance × field zone × score/time), at least
  1st-10, 2nd-long, 2nd-short, 3rd-short/med/long, red zone, goal line, two-minute, four-minute.
- Opponent self-scout: store each team's realised rates (PA, motion, personnel, run family) so the
  defensive AI and the weekly scouting report can read them (rulebook §20 "opponent tendencies").

---

## Rulebook gaps (priority order)

1. **Formations and personnel** (§1 is one 2x2 shotgun, no TE/FB). Needed: under center, pistol,
   shotgun; 11/12/13/21/22/10 personnel; 2x2, 3x1, trips/bunch/stack, condensed splits, nub, empty;
   TE inline and flexed, FB offset/I. Every system above depends on this.
2. **Play action and boot/naked** (§20 lists PA as not built). Needs a fake (QB-RB mesh with no
   handoff, `play_fake` vs defender recognition delaying LB/safety drops by a rated amount, LB
   triggers forward), under-center drop types (3/5/7-step, boot), PA protection (6-7 man,
   max-protect), QB throwing on the move (`throw_on_run`). Real anchor: PA EPA ≈ +0.08 per play over
   non-PA; under-center PA 8.0-8.5 Y/A vs 7.0 gun (2024).
3. **Gap runs with pullers** (§17 has only zone/dive aiming points). Power, counter, duo, trap,
   iso/lead, pin-pull, toss; blocking rules (down, double, kick-out, wrap, reach/scoop for zone);
   defensive answers (spill vs squeeze, wrong-arm). Also helps the §20 "too few stuffs" problem.
4. **Motion** (jet, orbit, short, fly, shift; at-snap motion). Effects: defence reveals man/zone
   (man defender travels), leverage changes, jet sweep/fake holds edge defenders; penalties
   (motion plays = 54% of offensive penalties, 2025). Anchor: completion 59.7% → 64.9% with motion.
5. **QB run game, read option and RPO**: a "read defender" decision at the mesh (give/keep, hand off/
   throw) using QB `play_recognition`/`decisions`, keep chance by the read defender's action; QB as
   ball carrier; sneak/push. RPO needs the conflict-defender read and an illegal-man-downfield rule.
6. **Screens** (RB, WR bubble/tunnel/now, jet): delayed release, linemen releasing to block in space.
7. **More pass concepts** (§13 has 6): drive, shallow cross, Y-cross, stick, spacing, snag, flood/
   sail, levels, glance, yankee/deep over, dig-post, post-wheel, hitch-seam, comeback, option routes
   (receiver reads leverage — man vs zone) and sight adjustments; half-field vs full-field reads
   (Air Raid half-field, WCO full-field) as a concept attribute.
8. **Call sheet as scheme data** (§13 call sheet is one table for everyone): drive run share,
   concept choice and formation from the scheme + coordinator tendencies by situation (fix for the
   §20 3rd-down over-conversion is partly here: realistic 3rd-and-long concept/sticks behaviour).
9. **Tempo / no-huddle** in the clock model (§19 has 14 s hurry-up only in obvious spots): a
   tendency-driven tempo rate, and defensive substitution lock under tempo.
10. **4th-down and 2-point decisions** from an aggression trait over a win-probability/go-for-it
    model (current §19: only 4th-and-1 in opponent half or trailing late). 2024: 4th-and-1 go 71%;
    2025: 30.75 attempts per team.
11. **Defensive recognition of offence**: tendency-based guessing (run/pass, PA bite chance),
    box-count rules vs personnel (base vs nickel matching), so heavy-personnel and matchup ideas
    have the defensive half to work against.
12. **Under-center QB ratings and RB patience** (QB drop footwork; RB throttling on wide zone —
    already flagged in §20).

---

## Sources

- https://www.pff.com/news/nfl-pre-snap-motion-usage-reaches-new-highs-across-the-nfl — PFF motion rates 2014-2025, team leaders, completion with/without motion.
- https://www.pff.com/news/nfl-is-evolving-five-schematic-trends-that-have-shaped-the-2025-season — 2025 trends: base D up, quarters up, man 22.6%, RPO 8.1%, motion 64%, Chiefs 199 vs 49ers 11 RPOs.
- https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons — RPO rate 2021-25, run share of RPOs, efficiency, by down.
- https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season — 2024: run game, RPO decline, screens, go-ball decline, 4th down, Cover 3/Cover 1.
- https://abc7news.com/post/nfl-offenses-are-going-center-more-often-2026/19843021/ — ESPN: under-center rates 2007-2026, PA by alignment, EPA, designed QB run decline, zone run shares.
- https://www.nfl.com/stats/ngs/trends — NGS league trends (2026 YTD): motion, run blocking families, personnel, PA, tempo, coverage, blitz.
- https://www.sportsinfosolutions.com/2025/01/10/chalk-talk-nfl-playoff-team-offensive-schemes/ — SIS 2024 playoff-team identities (Bills, Ravens, Chargers, Rams, Commanders, Packers, Eagles...).
- https://www.therams.com/news/5-interesting-stats-from-2024-offense-elite-play-action-passing-puka-nacua-eclectic-success — Rams 2024 motion 74.4% / PA 30.7% (nflverse).
- https://www.actionnewsjax.com/sports/action-sports-jax/how-have-motion-play-action-revolutionized-nfl-offenses/ITXO2PQ56VBEFKAYEJXR7Z42Q4/ — 2024 averages motion 53% / PA 26% (another definition), Rams motion #1, Lions PA 38.4%.
- https://www.theringer.com/nfl/2024/1/25/24050457/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion — Dolphins >80% motion (2023), defences vs motion.
- https://africa.espn.com/nfl/story/_/id/40271635/what-nfl-teams-learn-chiefs-49ers — 49ers motion 79.2% (2022), motion at the snap 4% → 22%.
- https://www.sharpfootballanalysis.com/analysis/nfl-preseason-personnel-grouping/amp/ — personnel trends; 2+ TE 30% in 2024.
- https://www.cbssports.com/fantasy/football/news/the-key-to-unlocking-fantasy-football-running-back-breakouts-rookie-rb-fits-with-nfl-rush-schemes/ — 49ers 73% zone (54 OZ/19 IZ), Rams 43% man/gap (2024).
- https://www.theringer.com/nfl/2019/1/10/18177030/rams-sean-mcvay-jared-goff-todd-gurley-11-personnel — Rams 11 personnel 80-89%.
- https://www.si.com/nfl/rams/onsi/rams-offense-needs-more-than-13-personnel-2026 — Rams shift to 13 personnel (2025).
- https://sumersports.com/teams/offensive/personnel-tendency/?season=2024 — team personnel tables (49ers 21 personnel ~35-36%).
- https://www.pff.com/news/nfl-schematic-oddities-2019-nfl-season — Ravens 2019 pistol 569 plays, read option 170 at 6.9.
- https://www.sharpfootballanalysis.com/?p=43995 — Ravens 2019-21 personnel rates.
- https://www.thebanner.com/sports/ravens-nfl/ravens-seahawks-film-study-rushing-offense-keaton-mitchell-TDES5PKGQFAUBBSURTECJ27UJE/ — Ravens 2024 early-down dropback 80.1%, designed runs 4th.
- https://www.foxsports.com/stories/nfl/how-ravens-revamped-offense-to-keep-lamar-jackson-healthy-win-in-playoffs — Monken's spread shift for Jackson.
- https://www.statscrew.com/football/stats/t-BAL/y-2024 — Ravens 2024 3,189 rush yds.
- https://www.inquirer.com/eagles/jalen-hurts-running-career-impact-super-bowl-hopes-injury-risk-20251205.html — designed runs per game (Hurts, Allen).
- https://www.fantasypoints.com/nfl/articles/2025/statistically-significant-scrambles-and-qb-runs — Allen designed rush rate 2021-24.
- https://www.pff.com/news/is-the-tush-push-losing-its-edge-analyzing-nfl-sneak-success-since-2022 — sneak counts/success.
- https://www.foxsports.com/stories/nfl/why-nfl-offenses-going-fourth-down-more-than-ever — 2024 4th down volume, 4th-and-1 go 71%.
- https://www.castanetkamloops.net/news/NFL/591808/NFLs-fourth-down-revolution-and-new-rules-lead-to-record-low-punts-in-2025 — 2025 30.75 attempts/team, record-low punts.
- https://www.sharpfootballanalysis.com/analysis/commanders-fourth-down-2024-jayden-daniels/amp/ — Commanders 20/23 on 4th (2024).
- https://www.thefantasyfootballers.com/analysis/pace-of-play-why-it-matters-for-start-sit-decisions/ — Colts no-huddle 19.2% (2024).
- https://establishtherun.com/thorman-pace-preview/ — no-huddle trends, neutral-pace definition.
- https://www.fanduel.com/research/adjusted-nfl-pace-and-pass-rate-report-ranking-week-1-s-fastest-games-2025 — Eagles 2024 PROE 32nd.
- https://www.espn.com/nfl/story/_/id/49736574 — Chiefs shotgun 80.6%.
- https://www.americanfootballinternational.com/how-the-kansas-city-chiefs-use-rpos-in-their-top-ranked-offense/ — Chiefs RPO usage concept.
- https://49ershub.substack.com/p/anatomy-of-a-play-terminology — Shanahan call structure, example call, run hole numbering, "can" checks.
- https://www.viqtorysports.com/play-call/ — side-by-side WCO / Coryell / EP call examples.
- https://en.wikipedia.org/wiki/New_England_Patriots_strategy — Erhardt-Perkins concept system basics.
- https://wikiwand.com/en/articles/Play_calling_system — Coryell digit tree, WCO memory system, EP concepts.
- https://africa.espn.com/nfl/story/_/id/40251911/what-new-oc-kliff-kingsbury-brings-commanders — Kingsbury Air Raid in the NFL.
- https://www.sportsinfosolutions.com/?p=7144 — Kingsbury pattern (strong start, fade).
- https://theringer.com/2023/06/05/nfl/five-games-2022-season-nfl-scheme-wars — Fangio blueprint vs McVay, two-high origin.
- https://www.pressdemocrat.com/sports/9103442-181/barber-vic-fangio-gets-the — Shanahan vs Fangio record.
- https://in-thinair.com/?p=10822 — Shanahan/McVay answers to light-box fronts (jet sweep, condensed).
- https://www.rotowire.com/football/article/nfl-state-of-the-union-2024-season-preview-84647 — single-high 53.4% / two-high 42.1% (2023), QB results by shell.
- https://www.pff.com/news/what-the-nfls-opening-play-from-scrimmage-reveals-about-offensive-philosophy — opening-play PA 46.4%, under-center by team 2021-25.
- https://www.pff.com/news/nfl-top-10-teams-epa-scripted-plays — Ravens PA 46.6% on scripted plays.
- https://sports.yahoo.com/lions-others-using-gap-run-130258239.html — Lions gap/zone split, counter usage.
- https://theanalyst.com/articles/deebo-samuel-nfl-teams-using-wide-recievers-as-running-backs-wide-back — wide-back usage.
- https://www.nbcsports.com/bayarea/49ers/can-49ers-deebo-samuel-keep-being-used-receiver-running-back — Samuel ~11% of snaps at RB (2021).
