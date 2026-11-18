# Contract figures check

_2026-11-16. Checks every dollar figure and "(verify)" item behind Topic 3 pass 3 (B1–B8) against the CBA
text as reproduced by Over The Cap, NFL Football Operations, NFL.com, ESPN, Spotrac and team sites.
Our game copies how the rules work, never their wording or names._

## Result
Most figures were right. Fixed in [03-building-the-roster.md](../design/03-building-the-roster.md):

| Item | Was | Now |
|---|---|---|
| 2027 cap | ~$320M | ~$325M placeholder (not announced; projections $320–330M; Over The Cap ~$327M) |
| Cash floor blocks | "fixed multi-year blocks" | 2024–26, then 2027–30; team shortfall paid to its players at block end |
| Minimum salary basis | "by service" | **credited** seasons (3 games); accrued seasons (6) govern FA |
| Last pick, rookie deal | ~$4.3M | ~$4.5M (2026) |
| Rookie bonus proration | not stated | max 4 years; drafted deals 4 yrs, undrafted 3; 25 % raise cap |
| 5th-year option, playing-time tier | "high snap share" | ≥ 75 % in 2 of 3 seasons, or ≥ 75 % average, or ≥ 50 % in each; option also guarantees unguaranteed year-4 salary |
| Exclusive tag | top-5 current salaries | greater of non-exclusive amount and current top-5 average; July 15 deal deadline (Monday if weekend) |
| RFA tenders | ~$8.1M / ~$5.8M / ~$3.7M, 110 % on all | $8.107M / $5.811M / $3.674M with the 110 % option; ROFR flat $3.547M, no 110 %, no pick |
| UFA June 1 tender | missing | added (July 22 / first camp day; rights to the Tuesday after week 10) |
| Comp picks | "signed before a deadline", ~32 | spring deadline after the draft; 32 formula picks (top-up unconfirmed); staff-hire picks = two 3rds over two drafts |
| Proven performance escalator | round-based levels, +$250K | three snap / Pro Bowl levels raising the 4th-year salary; highest level applies |

## Confirmed as written
2026 cap $301.2M · 90 % team / 95 % league-wide cash floors · full rollover · 2027 minimum table
($930K / $1.05M / $1.12M / $1.19M / $1.26M / $1.345M, +$45K a year) · 5-year proration, no maximum length
· #1 pick ~$57M / 4 yrs (2026) · tag formulas, one tag per year, two 1sts as compensation · ERFA · comp
picks rounds 3–7, max 4, tradable · escalator for rounds 2–7 · picks tradable 3 drafts out · two post-June 1
designations a year · veterans report 47 days before the opener.

## Still open (check at build)
Exact escalator dollar amounts; Level 2 escalator threshold (sources differ); comp-pick top-up rule; exact
comp-pick signing deadline. RFA figures differ slightly between NFL pages (NFL Ops values used).

## Sources
- https://www.espn.com/nfl/story/_/id/48055711/nfl-salary-cap-hits-new-milestone-3012-million-2026
- https://overthecap.com/collective-bargaining-agreement/article/12/section/9
- https://overthecap.com/collective-bargaining-agreement/article/26/section/1/(a)/
- https://overthecap.com/collective-bargaining-agreement/article/7/section/7
- https://overthecap.com/collective-bargaining-agreement/article/7/section/3
- https://overthecap.com/collective-bargaining-agreement/article/10/section/2
- https://operations.nfl.com/inside-football-ops/nfl-operations/nfl-free-agency/types-of-free-agents
- https://www.nfl.com/news/2026-nfl-draft-nfl-awards-33-compensatory-picks-to-15-teams
- https://overthecap.com/collective-bargaining-agreement/article/7/section/4
- https://www.cbssports.com/nfl/news/browns-nfl-rule-change-proposal-draft-pick-trades
- https://overthecap.com/explaining-the-post-june-1-designation
- https://www.denverbroncos.com/news/broncos-lb-red-murdock-signs-rookie-contract
- https://bleacherreport.com/articles/25422713-fernando-mendoza-raiders-agree-57m-rookie-contract-no-1-overall-pick-2026-nfl-draft

## Build check (2026-11-17)
Checked the Topics 3–6 build's data against this file and the 2026 rulebook:
- **Fouls:** disconcerting acts / signals = 15 yards (12-3-1(i); previous spot if the ball was live, succeeding
  spot if dead; defensive foul = automatic first down) and the kickoff set-up formation foul = 5 yards
  (6-1-3 penalty) — both of the build's guesses are correct.
- **Comp picks:** matches (expired UFAs only, signed by an early-May deadline, APY rank + snaps + honours → rounds
  3–7, gains cancel losses, max 4 a team, 32 a year topped up at the end of round 7, tradable; staff-hire picks
  two 3rds outside the 32). The 2026 total of 33 = 32 formula picks + 1 staff-hire pick, consistent with the top-up.
- **Proven performance escalator:** matches (rounds 2–7; level 1 = original-round tender, level 2 = that +
  $250K, level 3 = 2nd-round tender after a Pro Bowl). The level-2 snap threshold is still ambiguous between
  sources; the build's data value stands.
No changes needed.
