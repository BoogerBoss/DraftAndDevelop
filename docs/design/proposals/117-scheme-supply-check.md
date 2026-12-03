# #117 Scheme supply check — proposal

_Status: **approved 2026-12-01** (Rob: Q1–Q5 yes). Group 13b (from #113). A check, run beside #113 on the same generated pools once #108
is built. Every number is a placeholder to tune._

## What exists today
- **Schemes ask for roles** (data/schemes/schemes.json): each offensive scheme and defensive front sets its
  package shares (how often base, nickel, 12 personnel and so on are on the field) and **role overrides** per slot.
  For example:
  - the 3-4 asks for a NT, two OLBs and LDE/RDE;
  - Air Raid asks for a Third-down back in its base package;
  - Spread asks for a Gadget in the slot;
  - Nickel base asks for a Big nickel.
- **Coverage styles** set how often man is played (Press man 60 %, Tampa 2 18 %).
- **Six defensive families** pair a front with a coverage. Coordinators bring their schemes by a weight
  (`weight`), so the league's mix comes from who's hired.
- **Scheme fit** adds value for a player's grade at the roles his team's schemes use (fit weight 0.6); a fullback is
  worth little to an Air Raid team.
- **#113** checks each role has 1.3–1.6× the starters the league needs, but as if every team wanted the same roles.

## The idea
#113 asks "are there enough NTs for the league?" #117 asks **"are there enough NTs if a third of the league runs the
3-4?"** For every scheme, a team that runs it must be able to field credible starters in the roles it asks for, at a
believable price, in every generated league and after seasons of drift.

## The check
1. **Demand per scheme:** from schemes.json, the starter slots per role each scheme asks for, weighted by package
   share (a role on the field 10 % of snaps counts less than an every-down role).
2. **Three league mixes:**
   - **as generated:** the mix from coordinators' scheme weights;
   - **a popular scheme:** each scheme in turn run by about **a third of the league** (placeholder 11 teams), the
     most a real trend reaches;
   - **after drift:** the mix after 10 played seasons (coordinators hired and fired, #13).
3. **Supply:** players grading at a starter's level (75+) and a solid backup's (68+) in each role, from #113's pools
   (20 leagues, 20 draft classes, the 10-season soaks), including free agents.
4. **The measures, per scheme and mix:**
   - **cover ratio:** starter-level supply ÷ demand for each role it asks for (target: at least 1.2× under "popular",
     so the last team in the trend still finds one);
   - **fit cost:** how far below an average team's grades a team running the scheme sits in its special roles after
     a normal off-season (target: no more than about 2 grade points);
   - **price:** how much more those roles cost in free agency and trades than the same overall elsewhere (a premium
     is fine and real; target: under about 25 %);
   - **draft flow:** how many starter-level players of each role a class brings (never zero two years running for a
     role any scheme needs).
5. **Coverage too:** man-heavy styles (Press man) need corners with good man coverage; the same cover ratio for
   "man corners" under a popular Press man.

## Fixing what fails (as #113)
1. **The generator first:** role profiles and how often prospects fit them.
2. **College trends** (Q3): draft classes drift slowly toward the roles the league is asking for (colleges follow
   the pros over about 5 seasons; placeholder: up to +30 % of a role's usual share), so a trend creates its own
   supply with a lag, as in real football.
3. **Scheme data last, only as suggestions to Rob:** a scheme's package shares or role overrides, or coordinators'
   scheme weights, when a scheme still can't be fed.

## What you see
Nothing new for the check itself. If Q4 is yes, your staff's scheme advice says when a scheme you're considering is
expensive to feed ("3-4 nose tackles are scarce this year: 9 teams want one").

## AI teams
Nothing new: they value fit as today. The check makes sure their schemes, and yours, can be fed.

## Soak checks
The targets above over 20 leagues × every scheme × three mixes.

## Interactions
#113 style and role spread · #108 roles · data/schemes/schemes.json · #3 scheme knowledge · #13 coordinators and the
carousel · #2 and #30 generation · #109 draft · #9 valuation (the price) · #92 role weights.

## Not in scope
New schemes or roles; role weights (#92); scheme knowledge (#3).

## Rob's answers (2026-12-01)
- **Q1–Q5** yes. Scheme eras added to the backlog as #123.

## Questions for Rob
- **Q1.** The check as listed: demand per scheme, three mixes (as generated, a third of the league, after 10
  seasons), cover ratio, fit cost, price premium, draft flow, coverage styles? _Recommend yes._
- **Q2.** The targets: 1.2× starters under a popular scheme, at most about 2 grade points of fit cost, a price
  premium under about 25 %, no needed role empty in two draft classes running? _Recommend yes; edit any._
- **Q3.** College trends: draft classes drift slowly toward the roles the league wants (about 5 seasons, up to +30 %
  of a role's share)? _Recommend yes._
- **Q4.** Your staff's scheme advice mentions scarce roles when you consider a scheme or hire a coordinator?
  _Recommend yes; small._
- **Q5.** Run it with #113, on the same pools, once #108 is built? _Recommend yes._

## Backlog suggestions
- **Scheme eras** (backlog #123): the league's scheme mix drifting over decades (a run-heavy era, a spread era) from coordinators'
  success and college trends, visible in the almanac.
