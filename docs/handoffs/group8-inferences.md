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
