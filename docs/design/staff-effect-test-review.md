# The staff-effect test: for Rob's review (2026-12-09)

Source: `docs/design/proposals/20-enhanced-soak.md` (R3, Rob 2026-11-29) and its rows in `20-soak-register.md`
("#20 Staff-effect test"). Nothing is built yet. This note says what it would do and asks the 4 questions I need answered first.

## What it answers

Does a better coach actually make a team better, by about as much as in real football? Today the soak counts coaches
(how many, how they're hired and fired) but nothing measures what a good one *does*. A coach whose ratings change
nothing is a bug; a coach worth more than a star player is also a bug.

## How it works

The same league is played twice from the same seed. The only difference is one coach's key ratings: poor (5 of 20) in
one copy and elite (15) in the other. Everything else is equal, so any difference comes from the coach. The test repeats
this over several seeds and seasons and reports the gap with its error bar.

## What it measures (targets are placeholders, from the design)

| Coach | His key ratings | Measure | Elite vs poor target |
|---|---|---|---|
| Head coach | game management, influence | wins a season | +1 to +2 wins (real, not dominant) |
| Offensive / defensive coordinator | play-calling, game preparation | points scored / allowed a game | +1.5 to +3 points |
| Position coaches | teaching, his group's sliders | young players' growth over 3 seasons | +2 to +4 overall for his group |
| Strength and medical staff | conditioning, medical | days lost to injury | 10-20 % fewer |
| Special teams coordinator | special teams | special-teams points a game | about +0.5 |
| Scouts and scouting director | the 5 scouting ratings | draft value against the consensus, 5 drafts | a clear edge |

A row **fails** if the coach moves nothing (the gap is inside the noise). It's a **watch** item if he dominates: worth
more than a star player. For that check, the test also swaps one star player (a 90+ quarterback, say) for an average one
in the same way, as the yardstick.

## The 4 questions

1. **Half the league at once, or one team? (recommended: half the league.)** The design says "one team's coach". One team
   gives one data point a season, so pinning down a 1-win effect would take hundreds of seasons (days of running). Setting
   16 random teams' coach to elite and the other 16 to poor, then swapping them on the paired run, gives 32 data points a
   season. The same answer comes from about 1/30th of the running, roughly 2-4 hours for all six rows.
2. **Sim-played games, or the quick placeholder games?** The head coach, coordinators and special teams only matter in
   played games, so those rows need the sim (slower). Growth, injuries and drafts don't, so those can use the quick path.
   Recommended: the sim only where it's needed.
3. **The star-player yardstick:** a quarterback (the biggest single player in football), or the top player of any
   position? Recommended: a quarterback, about 3 to 4 wins a season in real football.
4. **When it runs:** a batch-end check (like the 4 seeds × 5 seasons), or only on demand (a `--staffeffect` mode,
   like the tuner's rating-effect test)? Recommended: on demand, plus once at each merge.

## What it isn't

It doesn't tune anything. If a row fails, the fix is a separate decision: which coach rating should matter more, and
where in the sim or management it should act.
