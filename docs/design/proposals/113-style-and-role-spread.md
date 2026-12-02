# #113 Play style and role fit spread check — proposal

_Status: **approved 2026-12-01** (Rob: yes to all; the scheme supply check added as #117). Group 13b (from #108). Every number is a placeholder to tune.
Runs once #108's roles and play styles are built (not yet in data/players/positions.json on either branch)._

## The idea
Generate large player pools and check that #108's play styles and roles come out the way a fan expects: every style
seen, none taking over its group, every role with enough good players for 32 teams. **Rob's #108 style and role
weights are his:** the check fixes the generator first and only brings weight changes to Rob as suggestions.

## What gets generated
- **20 fresh leagues** (the full 53-man rosters, practice squads and free agents) plus **20 draft classes**, so both
  the league at start and what the draft feeds in are checked.
- **10 seasons played on** in 3 of them (the soak), so the spread is checked after aging, growth and decline too.

## The report, per group
1. **Style spread:** each style's share of the group (all players, and starters only).
   - Target: every style at least about 8 % of the group, none above about 50 % (#108's rule).
   - Also among starters, so a style isn't only ever a backup's label.
2. **Clear labels:** how often the winning style only just beats the second (within a small margin). Too many
   near-ties means the styles overlap and the label reads as random; a few are fine (#108: overlap is expected).
3. **Role depth:** for each role, how many players grade at a starter's level (75+) and at a solid backup's (68+),
   against the league's need: 32 times the starting spots (2 Outside corners, 1 Nickel, 2 Guards, and so on). Target:
   about 1.3–1.6 times the need at starter level, so starters are scarce but every team can field one.
4. **Two-role players:** how many grade within a few points in two roles (a Guard who can play Centre, a Nickel who
   can play Outside). Real rosters rely on them; target about 15–30 % of a group, fewer at QB and specialists.
5. **Style and role match:** the share of each style that grades best in each role (a Pocket passer style mostly in
   the Pocket passer role, #108's expected overlap), shown as a small table so odd pairs stand out.
6. **Draft class spread:** the same shares in each class, and how much they swing class to class (some years deep at
   a style, some thin, like real classes, but never empty three years running).
7. **Over a career:** how often a player's style changes in a season (target: a few per cent; most at the age turns,
   a Speed rusher becoming a Power rusher after 30), and that the league's spread holds after 10 seasons.

## Fixing what fails, in this order
1. **The generator first:** each prospect type's rating profile and how ratings move together (a fast receiver is
   usually lighter and less strong). Most spread problems come from the profiles, not the weights.
2. **Aging and growth second** (#2, #30), if the spread drifts over seasons.
3. **Style weights last and only through Rob:** where a style is empty or swamps its group after the generator is
   fixed, the report names the weight that causes it and a suggested change; Rob decides. Role weights go through
   #92, never here.

## A label that doesn't flicker
A player's style is the closest match and changes as he changes. To stop it swapping back and forth on small rating
moves, a new style takes over only when it beats the current one by a small margin (and is re-checked once a season,
not every week). The report's career numbers (point 7) tune that margin.

## Known flag
#108 left no CB style for a ball hawk since Playmaker went. The report counts corners whose ball skills stand out
but who match no style well, so Rob can see if it matters; no sixth style unless he asks.

## AI teams
Nothing new. They read roles and grades as today; the check only makes sure the players exist to fill them.

## Soak checks
The report's targets over 20 leagues and 20 classes, and the career numbers over 3 seeds × 10 seasons.

## Interactions
#108 roles and play styles (Rob's weights) · #92 role weights · #37 styles · #2 and #30 generation and growth ·
#26 depth roles · #109 draft (class spread) · #114 cuts (two-role players) · #70 labels.

## Not in scope
Role weights (#92). New styles or roles. The look of the card (#108).

## Rob's answers (2026-12-01)
- **Q1–Q5** yes. Backlog: scheme supply check is #117.

## Questions for Rob
- **Q1.** The report as listed (style spread, clear labels, role depth, two-role players, style and role match,
  draft classes, careers)? _Recommend yes._
- **Q2.** The targets: every style ~8 %+ and under ~50 %; 1.3–1.6× the starters needed per role; 15–30 % two-role
  players? _Recommend yes; edit any._
- **Q3.** Fix order: generator, then aging, then style weights only as suggestions to you? _Recommend yes._
- **Q4.** A style changes only when the new one wins by a small margin, checked once a season? _Recommend yes._
- **Q5.** Run it as soon as #108 is built, before #92's weight changes? _Recommend yes._

## Backlog suggestions
- **Scheme supply check:** every scheme (#4) can find enough players of the styles and roles it wants across the
  league, so no scheme is unplayable in some leagues.
