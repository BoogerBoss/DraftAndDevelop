# Group 8: choices made while building (management session)

_Where the brief and proposals left room, what I chose and why. Brief: `docs/handoffs/group8-staff-career-brief.md`._

## M0 (approved 2026-11-26)

- Rob approved the plan in `group8-m0-person-plan.md`: one id, the person layer copied once at retirement, a shared
  block for group 8's new fields. He didn't answer the optional agent path (item 6), so **it stays out** until he
  says.
- Rob's note: not every retiree goes into coaching, only the few #13's odds pick (about 10–20 a season). The plan
  says so.

## M1: #95 coach tendencies

**Where the tendencies live: the one list.** The four coach-only tendencies (Run or pass, Tempo, Trick plays, Coaching
style) are added to the players' tendency list (`data/players/ratings.json`), flagged `coach`, and appended last.
Everyone carries the whole list: players (the four asleep: hidden from exports and scouting notes, read by nothing)
and staff (`Staff::tendencies`, the same vector). A coach's Aggression and Patience are therefore literally the players'
tendencies. This vector is the M0 "shared block" for tendencies.
- Appending last, and skipping the generator's dropped rolls for the four, keeps every player's other tendencies
  and the whole generator stream as before: the same players come out of the same seed.

**Seeding (T2).** Coaches have their own source table (`coaches.sources`). The personality leans follow the
proposal. Run or pass and Tempo lean on his best-known scheme (air raid and spread pass and hurry; power and zone
run), since staff have no preferred-scheme field. Tempo also leans against his own Patience, and Trick plays a
little with his Aggression. A coach's player-only tendencies (Throws deep and so on) seed from the players'
personality sources and stay frozen.

Tuned to about 1 in 6 at each end, on the 32-team league:
- The roll is wider than players' (4.6; 5.2 for Run or pass, 5.0 for Tempo, which have less personality in them).
- The base is 10.5, not 10: the ends (5 or less, 16 or more) are five values each, centred on 10.5. At 10 the low end
  always had more coaches.
- Patience and Coaching style are re-centred by one point each (`baseBy`): coaches' personalities run competitive and
  professional, which had pushed Patience low and Coaching style high.

Seeded, every end is 12–21 %, and the same after 4 seasons of drift.

**No saves to migrate.** T2's "existing saves" mapping (Taskmaster to style 15–18, and the rest) has nothing to act
on: main has no stored saves (a World is built from its seed), and proto/ui's saves replay from seed and commands,
so they rebuild with the new rolls (the load check will say the game changed, as after #94). **Not built.**

**The old traits' other effects, and whose value counts.** The traits were summed over every coach who had one. A
tendency is on every coach, so summing would multiply the effect, and each effect now reads one coach:
- **The head coach's coaching style:**
  - practice fatigue (×0.92 to ×1.12);
  - the growth lean (+0.06 coaching input at Taskmaster, the old trait's);
  - a strict room for conduct (style 13+, "Demanding");
  - the morale lean (+2 influence on reactions at Player's coach, the old trait's);
  - coach fit;
  - team talks.
- **The defence's play-caller's aggression:** the game plan's blitz lean (±0.05, the old traits' size).
- **The offence's play-caller's run or pass:** the plan's pass lean (±0.03, the old Aggressive / Conservative pass
  size; the brief moves the pass lean off aggression).
- **Each coordinator's aggression:** his unit's default dial: OC for the QB dial, DC for the defence's, the special
  teams coordinator for the returners'. Carriers have no coordinator named in T5 and stay as before.
- **The head coach's patience:** the depth chart's keep-the-starter margin (×0.4 to ×2 of today's 2 points) and how
  long a rookie waits for a starting job (from 1 point sooner to 2 points later). The chart has no "bad games before
  benching" rule to scale (it grades by ratings), so patience works through the margin and the rookie wait.

**The straight line is zero at 10** (the tendency's "neither end"), the same size at the ends as the old traits.

**Coach traits now 0–2.** With 4 of 12 traits gone, rolling 1–2 from the remaining 8 would make each of them (Teacher,
QB whisperer, Motivator...) about 1.5 times as common, and development would rise league-wide. `traitChance` 0.67
keeps each remaining trait about as common as before; a coach may now have none.

**Team talks.** The old rule: a Taskmaster always turned a rally into a demand. Now the chance of a demand over a rally
rises from 0 at style 10 to certain at 20, and an easygoing coach (below 10) may rally after a heavy loss instead of
demanding, with the same odds the other way.

**GMs (T1, open point settled by Rob).** A GM's Aggression is read from his philosophy's `aggressive` scale (the store
it always had); nothing it does changes. On screen it uses the tendency's words; the key in the philosophy data stays
`aggressive`.

**Drift (T3).** Coaches drift every off-season (the same ±1 cap and roll as players), on the six read tendencies only:
- a little toward the middle with experience;
- toward his personality's lean, but weakly (0.01 of the gap). At players' 0.1 the pull erased each coach's own roll
  and halved the ends within 4 seasons. Coaches seldom leave the league until M2's market, so there's nobody new
  to refill them, and a coach's roll is part of who he is. The pull now follows his personality's slow change;
- a young assistant (under 40, not the head coach) toward his head coach's value (a position coach toward his side's
  coordinator), times his coachability.

"Results" (a gamble that cost or won a game) **isn't built**: management has no 4th-down or 2-point record per game
until the sim plays the league (the bridge); noted in the data.

**Players' pull toward their coaches (T4, T7).** The push is `playerPull` (0.4) × the gap to the coaches' blended
value / 9.5 × his coachability share, on top of #74's pushes. The blend by tendency:
- **Aggression and Patience (shared):** head coach 40 %, his side's coordinator 40 %, his position coach 20 % (#74's
  influence blend).
- **Asleep:**
  - Run or pass and Tempo: his side's coordinator;
  - Trick plays: the play-caller and the head coach, half each;
  - Coaching style: the head coach 60 % and the position coach 40 %.

**To the sim.** The coaching record carries the head coach's aggression and patience, and the callers' run or pass,
tempo and trick plays.
- The head coach's aggression now reaches the sim as `HeadCoach::aggression` (×5, as the ratings: 10 is the sim's
  50). Before this it stayed at the sim's default 50 for every team.
- The rest wait for Part S's fields (the sim accepts them when they exist).
- **For Part S:** management's game plan already carries the play-caller's run or pass as ±3 points of pass rate,
  the size the old trait had. If Part S adds its own ±8 % run share in the sim from the same value, the two would
  stack. One of them should own it; say which.

**The soak checks (brief):**
- coaches at each end of each tendency (ok 11–22 %);
- players' mean aggression, last season minus first (ok ±0.5);
- practice fatigue from coaching, league mean, within 1 % of the old traits' mean. That mean was measured on main
  before #95 (1.01 over three 32-team leagues) and is kept in the data as `oldFatigue`.
- The 4th-down go rate needs the sim, so it was measured with a probe: every pairing of an 8-team league, 6 games
  each, through the bridge, with the seeded head coaches against every head coach at 10 (today's 50). The go rate
  moved −4 % (18.8 % vs 19.6 %) and −1 % (18.9 % vs 19.0 %) in two leagues, inside the 5 %; the pass share didn't move.

## M2: #13 staff loop

**M0's one person, built.** A retiring player the odds pick (#13 section 7: base 4 %, ×2 leadership 75+, ×1.5 mental 75+,
×1.5 eight seasons, ×1.3 competitiveness 15+, ×0.5 professionalism 8 or less) becomes a staff record **with his player
id** at the retirement step, straight into the pool. Kept: name, age, personality, mind traits, schemes, the shared
preferences, and the whole tendency list (the four asleep wake up). His ties need nothing: they're stored by id. New:
job ratings from the generator, then teaching 5–10, his side's knowledge 7–11, influence +2 for a fine career; his
group's slider 14–18 by seasons played and his side's other groups 8–12 (#95 T8); his career history gets his playing
years club by club. Everyone else retires as before. The agent path stays out.

**Group sliders: stored beside the 24 ratings, not added to them.** The design counts 33 ratings; the code keeps the
9 sliders in their own map so nothing that reads ratings by index moves. Rolled on their own stream, keyed by his id.
The design's rule (`teaching × (1 − (20 − slider) ÷ 30)`) would cut every coach's teaching by about a sixth and with it
league-wide development. So it's measured from a **neutral of 15** (a typical position coach's own groups): a coach at
15 or more teaches as before, below it less (×0.8 at 10, ×0.6 at 5). Never on game day. Read where teaching is read:
the weekly practice grade, individual training, scheme learning.

**QC coaches added:** one per side on every club, at league start on their own stream (the first rung, where most
retired players start). Section 7's other new roles (8 position coaches, AGM, analytics) aren't added: more coaches
change every club's workload and development, and that's a balance change for Rob to ask for.

**Reputation and the market** as section 4. Reputation seeds from his perceived fit + 0.06 a year over 45 + a roll;
each season it moves a third of the way to his record (head coaches and GMs: win share and playoff wins; coordinators:
their unit's rank by points; the others hold until their records exist). The head coach's honeymoon with new players
(#87) now reads his reputation. Pay: the role curve, money lean ±10 %, 62+ ×0.9, the carousel's demand ×0.85–1.2.
Not built: the tax adjustment (clubs have no tax data) and "interest in you" (an offer is at his ask).
Tuned: the head coach's top $16M and the GM's $8M (the table's $20M / $10M put the mean 25 % over the "typical").

**League-start histories (#68):** 1–3 past jobs from the rung below his, oldest first, at other clubs (more often for a
better man) or colleges; coordinators' jobs carry a unit rank from his reputation. A share of coaches played in the
league first (head coaches 30 %, position coaches 45 %), their group's slider 14–18. A GM's past follows his #44
background (scouting, coaching, cap, analytics) with the same effect as before. A **starting pool** of about 80 men out
of work (their last job ended last season) so the first carousel isn't filled by generated people.

**The carousel: no seat is ever empty.** A fired or leaving man stays in his seat until his replacement joins, then goes
to the pool (paid what's left; offsets on). A man who leaves for another club is replaced the same day **from the pool
only**, so one move can't set off a chain. Black Monday (the day after the last regular-season game): AI clubs fire
(a head coach in his second season or later by results; a bottom-six unit's coordinator), decide expiring deals,
the inflow arrives, the pool is topped up to the floor. Then one or two offers a club a day, the head coach first
(a new head coach brings his own coordinators: each goes unless their tie is Good), until camp, when anything open is
filled from the pool. A playoff club's man agrees and joins when its season is over. Your club: the AI never fires
your staff; it fills your openings unless you hire first.
- Readiness (section 5) reads his career history; a man who held the job before needs 1.5 less fit.
- Lateral moves: permission with a 50 % chance (a refusal is a morale reason, once a season). Coach trades and
  "ask for compensation" aren't built.
- Staff-hire picks: three continuous seasons on a club, then a head coach or GM elsewhere: two 3rd-rounders to that
  club (Rob 2026-11-24). `fire_gm` now hires from the pool.

**The yearly life** (at the league year): age; his job's ratings grow toward his potential (0.2 a year by learning,
age and room); decline from 60; play-calling and game preparation fall behind from 50 unless learning keeps him
current; sliders grow by coaching a group and drift up toward the head coach's; clinics land. Retirement from 58;
the pool thins after two seasons unhired.

**Staff morale** (S1, S2, S11): dated reasons (results weekly, control, career, respect, pride, promises) plus standing
ones read live (pay, last year of his deal, the hot seat, not running his scheme, overloaded or given too little, a
Hostile colleague), each scaled by his matching preference. Control, respect and career reasons also land on his tie
with you, three times the morale size, lasting a season or two. The chain's morale step (×0.88 to ×1.03, halved at
professionalism 16+) multiplies every effective duty rating, so it reaches the sim's coaching record too. Location
isn't a reason yet (clubs have no market or climate data a coach's preference can read). Staff approval: half the ties
with you (3/2/1), half morale (3/2/1).

**Requests, promises, clinics** (S5–S7, S10): raise requests on a trigger (outgrown pay at Black Monday, more
responsibility, rival interest, a breakout) with odds that drop after any request and recover over half a year;
release requests from the Checked out at Black Monday and after the draft. AI clubs answer by the GM's spending and
ruthless scales (key men and a win-now club's coordinators more often paid). Yours stay open 14 days (7 in season),
then your staff decide. Coach promises (play-calling, first in line, hiring control, a facility) are judged a season
later, as #7. Talk (#88) for staff: lands by his tie with you. Clinics: from the day after the draft until camp; +0.6
to the targets at the next league year by learning and age, a second in a year half; AI clubs book about 2–3.

**Player ↔ coach ties** (S3 + scheme fit): played for him, developed him, fairness, a liked coach fired (on his tie with
you), scheme fit (his coordinator). Position coach and coordinator ties feed his morale (a small standing reason) and
his re-signing interest.
