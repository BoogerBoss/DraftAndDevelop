# #98 In-game player intelligence, the line of scrimmage, fakes and disguise — proposal

_Status: **approved 2026-11-29** (Rob: "Approved"). Group 11b. Every number is a placeholder to tune. Mostly the sim;
no new ratings. Step 0 research: `docs/research/fakes-disguise-coverage-actions.md` (55 situations, 10 offensive
answers)._

## What exists today
- **Built in the sim** (rulebook): the play-action **bite** (backfield-keyed defenders fooled for 0.1 + 0.6 ×
  (1 − play recognition) s, stretched by the QB's play fake; linemen read it by anticipation); the QB's **look-off**
  on his drop (20 % + 60 % × decisions); disguised shells and the QB fooled before the snap (by his reads and the
  defence's game plan); rotations; stunts and creepers; zone read and the RPO bubble tag; counters, boots; Mike ID and
  protection slide errors; the presnap hot; run checks.
- **Not built:** pump fakes; double moves; screens beyond the bubble and slip (about 11 % of real dropbacks); RPOs
  beyond the bubble tag (8–10 % of real plays); simulated pressures and fake-blitz bail-outs; sight adjustments beyond
  the hot throw; pre-snap alerts (zero check, press alert); hard-count tricks; option routes; a scramble drill;
  players noticing an opponent's tells during a game.
- **#97 (approved):** play-callers keep an in-game read. This is the same idea for players.
- **#112:** special coverage jobs (banjo, collisions, Cover 1 hand-offs) have their own item.

## The idea
**One fooling model for every deception.** Each trick shows a defender (or a blocker, or the QB) a false look for a
short time. How long he's fooled comes from his reading ratings against the trickster's skill, leaned by his
tendencies. Play-action's bite already works this way; every other fake, misdirection and disguise uses the same
rule, so a player who bites on play-action also bites on the pump and the double move, and his scouting report can
say so.

## The design
1. **The fooling model** (data: one row per deception):
   | Field | Meaning |
   |---|---|
   | The look | what the victim sees (run fake, pump, the break of a double move, a two-high shell, a blitz look) |
   | Victims | which roles read it (e.g. the pump: the defender on that route and the deep safety) |
   | Reading rating | what lets him see through it: play recognition (most), anticipation, coverage recognition (the QB vs disguise), pre-snap (line calls) |
   | Trickster's rating | play fake (QB fakes), route running (double moves), the defence's disguise (its game plan, #28's edge) |
   | Fooled time | base × (1 − reading) × the trickster, as play-action's bite |
   | Tendency lean | **Aggression is when he commits** (02 P2), not how much he bites: an early committer is hurt by a fake that shows before his read is done, and wins against a slow real play. **Ball hawk** (goes for the pick) exposes him to the fakes that look like a throw he could jump (a pump, a double move). **Scheme discipline** keeps a run defender home on a boot or counter. |
   **Anticipation cuts both ways** (research note): it helps a defender on most routes, but a double move or pump
   exploits a defender who drives early, so high anticipation with low play recognition is the easiest victim.
1b. **Setups, repetition and belief** (Rob 2026-11-29, revised after the evidence:
   `docs/research/play-action-and-fakes-evidence.md`).
   - **Play-action** follows the evidence: runs don't set it up and repeating it doesn't wear it out (tracking data:
     linebackers lose as much ground on the 11th play-action of a game as the 1st), because a good fake starts exactly
     like the run. Its bite comes from:
     - **the situation:** early downs and short yardage full; **3rd and long, none**;
     - **the fake on this snap:** the QB's **play fake** rating, the back's mesh, the run it fakes (outside zone draws
       the most sideways bite; a pulling guard draws the guard-keying linebacker), **the alignment** and **the
       line's sell** (point 1c);
     - **the alignment** (Rob 2026-11-30, re-checked research): **under centre is a major factor.** The QB turns his
       back and the mesh looks like the real run, so the fake adds far more than from the shotgun (about +2.5 yards
       an attempt under centre vs +0.5 from the gun in normal personnel). In normal and light personnel a shotgun
       fake bites about **a quarter** as much as one under centre; in **heavy personnel** (two tight ends or two
       backs) the gap closes, since the heavy look already sells the run and shotgun play-action gains there too;
     - **the defender:** his commit timing (aggression) and play recognition; run-first linebackers bite most;
     - **the coverage:** zone underneath defenders and the run-fitting safety bite; **man defenders never bite**
       (Rob: a corner in man has his eyes on his man), nor deep players (as the sim does now).
     - Runs and repetition: a very small effect only (about 10 % at most).
   - **Ten runs still help play-action, through the defence's call** (Rob): the defensive play-caller reads the run
     tendency (#97) and answers with heavier personnel, an eighth man in the box and run-first calls; those put more
     run-fitting, zone-keying defenders where play-action fools them, and fewer behind them. The setup is real; it
     works on the play-caller, not on each player's memory.
   - **Belief (the tally) stays for rare deceptions and disguise:** trick plays, fake punts and field goals, reverses,
     simulated pressures, disguised shells and blitz looks. There, surprise, film and repetition do matter: belief
     starts from the **situation**, then this team's tally **in that situation** (film, then today, recent snaps
     counting most); play recognition sets how fast a player wises up; **a trick already on film this season starts
     much weaker** (a flea flicker is worth about +0.30 expected points, overused special-teams tricks fall below
     average). Ten real blitzes from one look still make a simulated pressure from that look work best, and the
     reverse.
1c. **The line's sell on play-action** (Rob asked what keeps the line from showing pass):
   - **The play design sets the sell:** **hard run-action** (the line fires out low as on the run, a guard may pull)
     sells the most but gives the weakest protection (the line can't reset into pass sets, more pressure on longer
     drops); **soft play-action** (the line pass-sets with a show of run) sells less and protects better.
   - **How it's chosen** (Rob asked): **it's part of each play**, as in real playbooks (a boot or a hard-action shot
     is hard; a quick shotgun play-action is soft), so there's no separate switch. When you call plays, you pick the
     play. When your coordinator calls them, a **game-plan lean** (more hard ↔ more soft) sets which of his
     play-action plays he favours, alongside the situation and the protection he needs (e.g. soft against a heavy
     rush).
   - **The linemen's execution** (Rob 2026-11-29: he's pass blocking while faking a run block): his **pass block
     technique** (setting low and keeping the run look while he protects) and **scheme discipline** (a mental rating:
     not popping up early) set how well they sell it; a lineman who pops up (a "high hat") is
     what a linebacker keying the guard sees, and his bite ends at once.
   - No new ratings.
1d. **Smaller additions from the research:** motion shows the QB man or zone before the snap (worth more against man),
   and the defence can answer with a disguise; a hurry-up limits the defence's substitutions and disguise; road noise
   raises protection errors (with #90's crowd).
2. **New offence fakes and misdirection** (in priority by how often they happen):
   - **Screens beyond the bubble** (tunnel, jailbreak, tight-end and running-back screens): the pass rush and
     underneath coverage fooled by a dropback look; best against the blitz.
   - **RPOs beyond the bubble** (glance, stick, the QB run threat): the conflict defender reads run or pass.
   - **Pump fakes:** the defender on the faked route and the deep safety; the play-action bite's rule.
   - **Look-offs join the model** (Rob 2026-11-30): the QB's decisions still set how often he looks off (20 % +
     60 % × decisions, as now), but how far a defender follows his eyes now drops with the defender's **play
     recognition** (today it's a fixed 35 % for everyone: the deep safety up to 4 yd, a free underneath defender up
     to 3 yd), so a sharp safety stays home and a raw one drifts. Anticipation still sets how fast he sees the eyes.
   - **Double moves** (stop-and-go, out-and-up, sluggo, post-corner, whip): the defender sitting on the first break.
   - **Hard counts:** a defensive lineman jumping offside (already about 1 a game; the count raises it by penalty
     proneness and the snap's tempo).
   - **More from the research:** fake spike, delay routes, scramble-drill fakes, others (the research file's A6).
3. **Defensive disguise and pressure** (the offence is the victim):
   - **Disguised coverage and rotation:** two-high to one-high after the snap, cloud and sky rolls, the robber; the QB
     reads it by coverage recognition, against the defence's disguise.
   - **Disguised blitzes, creepers and simulated pressures:** a blitz look that drops, or a four-man rush from a
     surprising spot (15–20 % of real early downs); the line's protection calls (pre-snap) and the QB's hot read.
   - **Fake blitz bail-outs and mug looks:** linebackers in the A gaps who drop.
   - **Stunts** (built): their read by the line stays as now.
4. **The offence's answers:** hot routes and sight adjustments (receiver and QB on the same read), protection slides
   and Mike ID (built), checks and audibles at the line (the QB's pre-snap rating: out of a run into a loaded box,
   into a quick game against a blitz look), pre-snap alerts (zero check, press alert). **No limit on checks** (Rob
   2026-11-29): each check by either side costs play clock; a late defensive change simply leaves players moving at
   the snap, out of position, with no extra bust or penalty rule (the physics does it); the offence can snap fast to
   catch a shift, and a late offensive check risks the play clock running out.
5. **Players noticing tells during a game:** a player with high play recognition who has seen the same tell a few
   times (a formation tip, a lineman's stance, a receiver's split) reads it a little faster for the rest of the game
   (a small bonus to his fooled-time and pre-snap reads). Same notebook idea as #97, player-sized.
6. **What you see:**
   - commentary and replays name it ("He bit on the pump", "they showed blitz and dropped eight", #110);
   - the game report: who was fooled most, which disguises worked;
   - **scouting** (fogged, #36): a defender's note "bites on play action and double moves" or "disciplined", read from
     the same model, so it's real and worth knowing.
7. **#112** covers the special coverage jobs (banjo, collisions, hand-offs) with the same research file's Part B.

## AI teams
The same model and the same plays; their game plans choose them by scheme and coordinator.

## Soak checks
- _Rates superseded by #141/#143/#147 (2026-12-03): use the league calibration card in 20-soak-register.md for screen,
  RPO and play-action rates._ Was: rates near the research: screens about 11 % of dropbacks; RPOs 8–10 % of plays; play-action 20–25 % of dropbacks;
  simulated pressures 15–20 % of early downs; offside about 1 a game.
- Every deception helps the trickster on average and helps more against a low-reading victim; none dominates.
- Play-action on 3rd and long gains little; play-action is worth about +1 yard an attempt overall, mostly on 8+ air
  yards; its bite doesn't fade with repetition; a trick play repeated or on film loses most of its effect; a simulated
  pressure after real blitzes from the same look works best.
- A defender's "bites" rate in scouting matches his fooled rate in games.

## Interactions
The sim's play-action bite, look-off, disguise, stunts, RPO and slides (rulebook) · #97 play-calling reads · #112
coverage actions · #47 jet and orbit fakes and trick plays · #48 special-teams fakes · #36 scouting notes · #110
commentary · #28 the game plan's edge.

## Not in scope
The special coverage jobs (#112). New ratings. Trick plays (#47) and special-teams fakes (#48), which use this model.

## Rob's answers (2026-11-29)
- **Approved:** Q1, Q1b, Q1c, Q1d, Q2, Q3, Q5.
- **Q4** yes, revised: no limit on checks; each costs play clock; a late change leaves players out of position at the
  snap, with nothing extra built for busts or penalties.
- **Q6** yes: scouting notes on biting or discipline come from how the player is actually fooled in games, fogged by
  your scouts.
- **Later (2026-11-30):** look-offs read the defender's play recognition (from #112 Q6); **under centre is a major
  play-action factor** (a shotgun fake about a quarter the bite in normal personnel, the gap closing in heavy
  personnel), after the research re-check.

## Questions for Rob
- **Q1.** One fooling model for every deception, extending play-action's bite (reading rating vs the trickster's;
  aggression as when he commits, ball hawk and scheme discipline as leans)? _Recommend yes._
- **Q1b.** Play-action by the evidence (situation, the fake, the defender, the coverage; man defenders never bite),
  with ten runs working through the defence's call; belief tallies only for trick plays, kick fakes and disguise?
  _Recommend yes._
- **Q1c.** The line's sell: hard vs soft play-action as a design choice (sell vs protection), executed by pass block
  technique and scheme discipline? _Recommend yes._
- **Q1d.** Motion revealing coverage, tempo limiting disguise, road noise raising protection errors? _Recommend
  yes._
- **Q2.** The new offence fakes in this order: screens, RPOs, pump fakes, double moves, hard counts, then the rest?
  _Recommend yes._
- **Q3.** Defensive disguise: post-snap rotation, disguised blitzes, simulated pressures, fake-blitz bail-outs, read by
  the QB and the line? _Recommend yes._
- **Q4.** The offence's answers: hot routes, sight adjustments, checks and audibles, pre-snap alerts, with one
  check-back for the defence? _Recommend yes._
- **Q5.** Players notice repeated tells during a game (a small read bonus by play recognition)? _Recommend yes._
- **Q6.** Scouting notes ("bites on play action", "disciplined") read from the same model? _Recommend yes._
