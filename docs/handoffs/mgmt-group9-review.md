# Group 9 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group9-10-build-brief.md`. Choices: `mgmt-group9-inferences.md`.
Branch `mgmt/group9-10` (from `mgmt/group8`, main eb22c71 merged)._

| Step | State |
|---|---|
| M1 #15 owner model | Built; tests green; full check 0 FAIL (20-season soak, 10-season league, 8-season analytics soak); five owner rows on watch |
| M2 #49 budget | Next |
| M3 #49 B7 sponsors | - |
| M4 #78 facilities | - |

## M1: #15 the owner model

**What changed for you**
- The owner's standing is now **five areas**, each with its own word and arrow: **Winning, Development, Culture,
  Goals, Money**. Overall standing is their weighted mean, and only overall standing can get you fired.
  - Winning counts most (about two-thirds); the owner's personality shifts the rest (a long-term owner cares more
    about Development, a proud or meddling one about Culture, a profit-minded or frugal one about Money).
  - With the business layer Off, Money drops out and the other four share its weight.
- **What moves each area:**
  - **Winning:** your record against his expectation. A game or two under it costs little; a collapse costs a lot.
  - **Development:** how many starts your young players (25 or under) get against the league.
  - **Culture:** player, staff and media approval; unhappy players, holdouts, league incidents; broken promises;
    interest in other jobs.
  - **Goals:** the season's goals, judged at the review.
  - **Money:** fans against the league's average, and at the review the owner's share of revenue.
- **The yearly expectation:** before camp the owner says what he expects ("8-9 wins"), with a Why? (roster rank,
  last season, his personality). It's fixed at camp. In your first season it reads only the roster you inherited,
  minus one win of grace.
- **Goals are scored in steps, not met or missed:** just short costs a little, well short costs more, beating the
  band earns a bit extra (tapering off), playoff wins add. In your first two seasons, missed goals count less
  (by how patient the owner is). Met goals always count in full.
- **Culture goals:** 0-2 a season by how involved the owner is (a hands-off owner rarely sets one, a meddling one
  usually two), drawn from the club's situation (develop the young QB, settle the unhappy players, keep the star).
- **The camp swap:** once a season, between camp and the first game, you can ask to swap a goal. He offers
  one-for-one or one-for-two replacements; whether he says yes depends on how much he cares about the new goals'
  areas. A refusal costs a little in Goals. AI GMs ask too.
- **Emergency meetings:** when overall standing falls to Low (that's the warning before any firing), or one area
  falls to Very low. He sets a condition to meet over the next few games, from the worst area.
- **Firing** keeps group 8's rules: never in your first season (a bad first review gives a final warning instead),
  only at the season review in your second, and from your third also after a spell at Very low. Always after a
  warning.
- **Hot seat:** at Low or below the rumour mill can say you're on the hot seat.

**How it was checked**
- New tests (`test_owner15.cpp`, 6 cases): the areas and their weights, the expectation, scaled goals with grace
  (your 8-9 example: 8 or 9 met, 10 above, 11 well above, 12 the same as 11), culture goals and the swap, meetings,
  talks and the Owner view.
- All 489 management tests pass (the known #62 probe 4 may-fail aside).
- 20-season soak and 10-season league: 0 FAIL. Analytics 8-season soak: 0 FAIL.

**The owner rows (20-season soak)**

| Check | Result | Target | |
|---|---|---|---|
| Overall at season's end: Very high / High / Neutral / Low / Very low | 12 / 34 / 26 / 22 / 5 % | 5-15 / 20-35 / 30-45 / 10-20 / 3-10 | Neutral and Low a little off |
| Expectation accuracy (wins from the band's middle) | 2.05 | 2.5 or less | ok |
| Teams above / in / below their band | 34 / 31 / 35 % | about 35 / 25 / 40 | ok |
| Swaps accepted | 55 % | 35-60 | ok |
| Culture goals met | 52 % | 40-65 | ok |
| Warnings before every firing | 100 % | 100 | ok |
| GMs fired in their first season | 0 % | under 5 | ok |
| Mean tenure at firing | 5.5 seasons | 3-6 | ok |
| Fired GMs rehired within two cycles | 47 % | 25-50 | ok |
| GMs fired a year | 1.4 | 2-7 | watch |
| Emergency meetings a season | 13 | 4-10 | watch |
| Firings where the worst area was not Winning | 0 % | 10-35 | watch |

**On watch, and why**
- **Firings are low (1.4 a year) and meetings high (13 a season).** Many owners drop to Low and warn, but few fall
  all the way to Very low for long enough. Pushing firings up mostly pushes the labels out of their bands; I left
  it here rather than over-tune before M2 adds the Money area's books. Seats still open about 7 a year counting
  retirements and departures.
- **No firing yet has had a worst area other than Winning.** Winning carries two-thirds of the weight, so a GM who
  wins is rarely fired for the rest. That may be right; the target came from the proposal's guess.
- **The rehire guarantee needs an open seat.** In a 32-club league that's about 7 a year; in a small test league
  it can go two cycles without one (the test now opens one).

**Not built in M1:** the screens (Part U), the vision adding a culture goal, the interview-panel input to Culture
(waits for 09 5h).
