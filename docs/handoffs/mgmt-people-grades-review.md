# Review: management people and grades (queue items 10–14)

Branch `mgmt/people-and-grades`. The first commit, `0084cba`, built the five items. Uncommitted on top of it: your three
decisions (P16, P41, P42) and two tuning rounds (P53–P57). The brief is `mgmt-6b-followups.md`. Every assumption I
made is in `mgmt-people-grades-inferences.md` (P1–P57).

## Checks (uncommitted state)

| Check | Result |
|---|---|
| Management tests | 325 of 325 pass |
| Sim tests | 275 of 275 pass (the sim is untouched) |
| 10-season league run (`docs/reports`) | 3,653 days, 0 with a violation; 207 sanity checks, 0 FAIL |
| 20-season soak | 7,305 days, 0 with a violation; 207 sanity checks, 0 FAIL |
| Median career | 4 seasons (target 3–5). It read 8 in a 5-season check, which was too short a run to count. |

## What each item does now

- **#44 GM philosophy.** Each GM has leanings: how they price players, schemes, draft need, character, small
  schools, trades and spending. The leanings drift with results, and each GM gets a label. Over 20 seasons:
  - 23% of GMs are Balanced (target 10–30%), and no other label covers more than 23%.
  - About 2.4 GMs change label a season.
  - Where a GM's group slider is high, that group gets about 1.5× the cap share it gets where the slider is low.
  - 88% of head-coach hires match a strong scheme preference.
  - GMs who care about character now draft fewer character risks (0.78× as many; target 0.95× or less).
- **#42 Agents as people.** Agents are generated in agencies and independents, and every player has one. Agents shape
  opening asks, patience, holdouts, rookie signing delays, steering a client to a team, and leaks to the press. Each
  GM–agent pair has a relationship that moves with their dealings. Your rule (P16) applies: there's no client cap,
  and an agent's pull for new clients shrinks as their list grows.
  - Opening asks run about 5% over value for quick agents, 10% for fair ones and 22% for tough ones (all in range).
  - Honest agents' leaks are right 90–95% of the time.
- **#12 Roster management.** The depth chart now has:
  - pins at any rank;
  - saved charts;
  - a head coach who can set the chart;
  - snap-limit tags;
  - waiver flags each day, a cut-down table and a position-count strip.

  An auto starter keeps the job unless a challenger is clearly better. A healthy incumbent loses it about 3 times a
  team a season (target 3 or fewer). No starting slot is empty at season's end.
- **#74 Tendencies (management side).** Tendencies are 1–20 and seeded from each player's college scheme and
  personality. They give style labels ("leans ball hawk"), fog guesses and scheme fit. A player can ignore the game
  plan, and how much coaching pulls him uses your blend (P41): head coach 40%, coordinator 40%, position coach 20%.
  The "buy-in" factor is fixed at 1.0 until #87.
- **#72 Contract grades.** Every deal, extension, rework, restructure, tag and trade gets graded A+ to F by the staff,
  the media and the fans at signing, then graded again each season in hindsight. Grades feed:
  - the GM's drift;
  - news stories when a deal "turns";
  - fan confidence after big signings;
  - players feeling underpaid;
  - best- and worst-deal lists and GM records.

## The two numbers the brief asked for

- **Minimum deals:** 17–19% of free-agent signings, against 25–35%. It hasn't moved: it was 17.6% before #42 and
  18.8% after. Agents change what players ask for, not who ends up on a minimum deal. What decides that is how teams
  fill the bottom of the roster in free agency, so it needs its own look. It is still on watch.
- **Scoring after seeding tendencies:** 21.3 points a team a game, against 21.1 with every tendency at 10 (64 games
  each). The sim's own reference was 21.3 with random tendencies against 22.1 at 10. So seeding costs nothing, and
  seeded leagues score like the sim's random ones. About 29% of rostered players play against type (target about
  25%). Detail: `docs/tuning-tendencies-mgmt.txt`.

## Rows still on watch (20 seasons unless noted)

| Row | Value | Target | Read |
|---|---|---|---|
| Signing grades A / B–C / D–F | 32% / 32% / 36% | 3–25 / 50–85 / 2–25 | **Too spread out; see below.** |
| Big deals ending C+ or worse | 85% | 20–60% | Top-of-market deals pay more than one season is worth on the market. The target is still a placeholder. |
| Staff right at signing: strong cap managers over weak | −1.6 points | 0–40 | Cap skill barely changes how well a staff grades deals. |
| Most clients for one agent | 66 (59 at 10 seasons) | 15–60 | With no cap (P16), the biggest agent edges past 60 late in long runs. |
| Close agents per team | 0.16 (0.26 at 10) | 0.2–6 | On the line. |
| Hardline holdouts over their share | 0 (4.6 at 10) | 1.2–10 | Holdouts are rare, so this swings run to run. |
| Balanced GMs (10 seasons) | 36% | 10–30% | In range at 20 seasons (23%). |
| Scripted hauls: gap between win-now and picks-lean GMs | 2 points | 10–70 | It was 3 before these items, so it's an older watch row. |
| Top-10 QB / WR / Edge reaching free agency (20 seasons only) | 7–10% | 0–5% | Fine at 10 seasons (2.6% overall). |

**The one that needs fixing: signing grades.** My second tuning round fixed too many A's by assuming players miss
some games (P53). That cut A's from 51% to 32%, but it also pushed many deals down to D or F (from 4% to 36%). The
middle got thinner, not fuller. The letters are too narrow for how widely value and cost differ at signing:
- cheap depth deals grade A;
- big deals for good players grade D.

The fix is a grades-only change, not another blind round:
- widen the letter bands;
- check them against how far signing grades actually spread over a 5-season run;
- then confirm with the 10- and 20-season runs.

It touches nothing else.

## Your calls on the watch rows (2026-11-23)

- **Big deals ending C+ or worse:** keep the grading, keep the row on watch; the target is the likely problem.
- **Minimum deals:** an open item for the free-agent market fix (the bottom of the market), not a failure here.
- **Strict GMs and character risks:** to review later. Scouting fog hides most risks (teams know about 7 % of a day-3
  prospect's character), so the penalty only bites on early picks, and lightly. Detail in the inferences file.
- **Hardline holdouts:** to review later in play.

## Your three decisions, as built

- **P16:** there's no client cap. An agent's chance of signing a new client is multiplied by 1/(1 + clients/15).
- **P41:** coaching pull = the blended Influence share (head coach 40%, side coordinator 40%, position coach 20%;
  a vacant role's share goes to the others) × coachability share × buy-in. Buy-in is 1.0 until #87.
- **P42:** the trait is called "ignores the game plan". "Freelancing" is kept for #87.

## Not built (left for later items)

- Clinch detection (the depth chart's "clinched, rest starters" hook reads a field nothing fills yet).
- The sim playing snap limits and a second chart. Management stores and shows them; the sim doesn't play them, and the
  sim is out of bounds here.
- #16 hiring by philosophy beyond the head coach's scheme.
- A user-controlled team (to-dos, waiver stops and the GM's own grades all target `userTeam`, which nothing sets yet).
- #87 buy-in (the hook returns 1.0).
