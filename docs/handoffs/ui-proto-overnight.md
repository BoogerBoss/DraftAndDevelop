# UI prototype: overnight 2026-11-24 (morning summary for Rob)

Built and committed on `proto/ui` (committed on your word in the morning; the overnight commit was blocked because the go-ahead came through another session). Nothing is pushed or merged. The queue came from the design session, forwarding your "a long queue
for overnight". Each screen, with how to try it, is in `ui-prototype-review.md`; the reasoning is in
`ui-prototype-inferences.md` items 44-57.

## Update, 2026-11-25 (second queue)

- **Free-agent bidding** (Transactions → Free agency), built, tested and committed (d2f0863): your offer goes in against
  every AI team's, and the player picks the one that pulls hardest at the end of each day. Free agency now stops on
  opening day, day 1 and each day you have an offer out. Your staff stay off players you're bidding on; other teams
  still bid. How to try it is in `ui-prototype-review.md`; shot
  `ui-proto-shots/free-agency-bidding.png`.
- **main merged into proto/ui** on your word (merge commit 3ff79b7). Then, built, tested and committed (d2f0863):
  - Stats in the window: full box scores, a player's season lines and game log, and a new Data hub menu with League
    leaders and Team stats (the start of #14's Stats area). Each section adds up to the team line.
  - The bridge no longer settles playoff ties (the sim's overtime does); its coin flip stays only for a league with
    regular-season ties off.
  - How to try them is in `ui-prototype-review.md` (Stats); shots `stats-leaders.png`, `team-stats.png`,
    `box-score.png`, `player-stats.png`, `game-log.png`.
- Seen in passing: at free agency's opening the test league's teams had almost no cap room (Cleveland $2.95M, New
  York $0), so the market's best players get few bids. Management fixed it in group7 (rookie-scale pricing), below.

## Update, 2026-11-25 (group7 merged)

- **main merged into proto/ui** on your word, now with management's group7 (#94 the honest injury report, the
  rookie-scale cap fix, trades #61/#62). The two expected conflicts were resolved as planned: `world.h` keeps both
  sides; the trade gate sits in `execute_trade`, once per trade. **Three-team trades are gated too**: one with your
  team that you didn't make is noted as a staff idea and not made (no three-team screen yet).
- **Old saves don't load** after the merge, as expected: the window says "Load failed: the league came out
  differently from the save (the game has changed since <date> was saved)". Start a new franchise.
- **Free agency's opening has a real market now** (8-team league, seed 2027): teams average $59.2M of cap room on
  opening day, and of the ten best signings in the first five days seven drew offers from 2 to 5 teams. A test
  keeps it that way.
- **New: stand-ins in the box score.** When a team has no backup for a bench slot, the sim plays a stand-in there;
  his line now shows as a "Stand-ins (no backup on the roster)" row so the box score adds up (found by a test after
  the merge: 14 rushing yards credited to nobody).
- Checks: management tests, sim tests and the Unreal editor build.
- Per your note, no more 3D match work on this branch; games stay results-only.

## Done (overnight)

1. **Why London cut to 35** (the soak's one failed check). Nothing was wrong with the games; it was management's
   roster AI plus when the check looks:
   - London's 2044 league year opened with 26 contracts expiring at once, which left 33 players.
   - It signed nobody in free agency, only drafted 7 players and released 2 more for cap room. It went through camp
     with 38.
   - Only after the cut-down did it restructure five big contracts and sign veterans up to 53.
   - The soak's depth check reads the chart from the morning of week 1, before game day rebuilds it.
   The full write-up went to the Management build session to fix; I changed no management code for it.
2. **Save and load** (ImGui window: Save / Load in the top bar, and a list on the new-league screen).
   - Management can't write a league to disk yet, so a save is the seed plus every command you gave. Loading replays
     them, so it takes about as long as simming those days did.
   - Games you played in 3D come back with your score.
   - A save checks itself when it loads and says so if the game has changed since.
3. **Game plan** (Team → Game plan): your pass rate, play action, blitz and man rates, the four unit dials, rotation
   per group and featured players, each over your staff's, with what reads it. The sim's defence reads your blitz and
   man rates; the dials reach the sim through the players' tendencies.
4. **Draft room** (Scouting → Draft room): the draft is three stops (round 1, rounds 2-3, the rest).
   - Next pick makes one pick; To my pick runs up to yours.
   - Draft takes a player off your board; Finish today is the old Continue.
5. **Expiring contracts** (Transactions → Expiring contracts): a hard stop the day before the negotiating window.
   - Re-sign, tag, tender or walk per player, or take the staff's word on all of them.
   - "talk" opens the negotiation screen.
6. **Negotiation** (Transactions → Negotiation): extensions and re-signs with your own players. It shows his ask and
   why, his agent's comparables and your cap room. You set the money, years, shape, void years and promises, then
   Check (nothing happens) or Offer.

## Waiting

- **Player stats leaders**: the sim on main still reports yards only per team, not per player. This waits for the 3d
  session's per-player stats.
- **Free-agent bidding**: other teams' free agents still sign at the market price. Bidding needs management's
  free-agency engine (offers over days).
- **Unreal**: save / load, the game plan, the draft room and negotiation are in the ImGui window only. The session
  behind them is shared, so moving them over is UI work.

## Design calls noted (not decided)

- **Real saves** need management to write the World to disk. The command-replay save is a stand-in until then.
- **The game plan holds for every game** until you change it; playoff games have no plan in management yet.
- **In a live draft**, the fog report of the class on draft day (a soak measure) is taken at the end of the day.

## Checks

- Management tests: 347 / 347 (`test_save_load.cpp`, 7 new cases).
- Sim tests: 283 / 283 (the sim is unchanged).
- The Unreal editor builds. The game target was not rebuilt tonight.
- Screenshots: `ui-proto-shots/save-load.png`, `game-plan.png`, `draft-room.png`, `expiring.png`,
  `negotiation.png`.
