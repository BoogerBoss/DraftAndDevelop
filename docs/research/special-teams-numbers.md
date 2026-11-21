# Special teams: real NFL numbers for tuning

Researched 2026-11-20. Regular season unless stated. "Sum of NFL.com team table" means we added up
the 32 team rows on that NFL.com page ourselves (checks: the sums reproduce the league's published
32.8% / 64.3% / 74.5% kickoff rates, 59 big returns in 2024 and the 50 / 52 onside tries).
Pro Football Reference blocks automated reads, so none of this comes from it.

Rule context: 2024 brought in the dynamic kickoff (touchback to the 30, onside only when trailing in
the 4th quarter and declared). 2025: touchback moved to the 35; onside may be declared at any time
when trailing; kicking team lines up a yard closer.

## 1. Kickoffs

| Number | 2023 | 2024 | 2025 | Source |
|---|---|---|---|---|
| Kickoffs (league) | - | 2,803 | 2,785 | [A], [B] |
| Return rate | 21.8% | 32.8% | 74.5% | [A], [B], [PFT] |
| Touchback rate | not found | 64.3% | 20.7% | [A], [B], [SI] |
| Kicks out of bounds | - | 39 | 82 | [A], [B] |
| Returns per team game | 1.1 | 1.7 | 3.8 (4.0 in weeks 1-2) | [B] sum / 544 team games; [Tanier] |
| Avg kick return (NFL.com yds/ret) | 23.0 | 27.6 | 25.9 | [C], [D]; 2023 from [Tanier] |
| Avg kick return (PFF) | - | 26.55 | 25.39 | [PFF1] |
| Avg start after a kickoff (all kicks) | below 26 (2025 is "5+ yards better") | 30.24 (PFF2 gives 30.0 after returns) | 30.99 (record) | [PFF1], [PFF2], [Fox] |
| Avg start after a *returned* kick | - | 28.0 (wk 1) | 28.7 (wks 1-4) | [NFL-wk1], [Ops-wk4] |
| Returns of 20+ yards (share of returns) | - | 808 (87.8%) | 1,792 (86.3%) | [C], [D] |
| Returns of 40+ yards (share of returns) | - | 59 (6.4%) | 87 (4.2%) | [C], [D]; 59 also NFL Research via [BR] |
| Kick return TDs (league) | 4 | 7 (one on an onside kick) | 6 | [C], [D]; 2023 from [FI] |

Notes: 2025 drives after a return scored a TD 23.4% of the time vs 25.5% after a touchback; kicks
short of the landing zone led to TD drives 34.0% of the time [PFF1]. Missed tackles on kick returns
rose 90% in 2025 vs 2024; returns using double-teams 42.8% (2024) to 56.4% (2025) [PFF2].
Hang time on kicks landing between the 10 and the goal line: 3.98 s (2023), 3.48 s (2025) [PFF2].

## 2. Punts

| Number | 2024 | 2025 | Source |
|---|---|---|---|
| Punts (league) / per team game | 2,034 / 3.74 | 1,924 / 3.54 (record low) | [E], [F]; [Fox] |
| Gross average | 47.6 | 47.4 | [E], [F] |
| Net average | 41.8 | 41.4 | [E], [F] |
| Returned (share of punts) | 873 (42.9%) | 827 (43.0%) | [E], [F] |
| Fair caught | 562 (27.6%) | 522 (27.1%) | [E], [F] |
| Downed | 244 (12.0%) | 221 (11.5%) | [E], [F] |
| Out of bounds | 201 (9.9%) | 205 (10.7%) | [E], [F] |
| Touchbacks | 154 (7.6%) | 149 (7.7%) | [E], [F] |
| Inside the 20 | 846 (41.6%) | 757 (39.3%) | [E], [F] |
| Average punt return | 9.85 | 10.22 | [G], [H] |
| Returns of 20+ yards (share) | 75 (8.6%) | 78 (9.4%) | [G], [H] |
| Returns of 40+ yards (share) | 17 (1.9%) | 30 (3.6%) | [G], [H] |
| Return share 0-4 / 5-9 / 10-19 yards | not found | not found | - |
| Punt return TDs (league) | 6 | 15 | [G], [H] |

The shares above add up to ~100% (returned + fair catch + downed + out of bounds + touchback;
blocked punts are the rest). Fourth downs: 766 tries, 57% converted (2024); 837 tries, 462
converted (55.2%), both records (2025) [Fox], [Fox4th].

## 3. Blocked kicks

| Number | 2024 | 2025 | Source |
|---|---|---|---|
| Blocked punts (league) | 12 | 9 | [E], [F] ("P Blk" column) |
| Blocked field goals (league) | 18 | not found for the full season; 16 through week 11 | [ESPN-blk] via search snippet |
| All blocked kicks (FG + XP + punt), weeks 1-11 | 27 (2023: 18) | 31 (16 FG, 7 XP, 8 punts), most since 2014 | [ESPN-blk] |

## 4. Special-teams penalties

| Number | Season | Value | Source |
|---|---|---|---|
| Accepted penalties, all phases | 2024 | 3,648 (12.8 per game, ~6.4 per team game; includes playoffs) | [Pen] |
| Illegal block above the waist (main return-blocking foul; not all on special teams) | 2024 | 54 league-wide, 1.7 per team per season, ~1.5% of all penalties | [IBW] |
| Special-teams penalties per team per game | - | not found | - |
| Special-teams share of all penalties | - | not found | - |

## 5. Onside kicks

| Season | Attempts | Recovered | Rate | Source |
|---|---|---|---|---|
| 2000-2017 | - | - | 19.5% | [CBS-on] |
| 2018-2023 | 335 | 29 | 8.7% | [CBS-on], [AP-on] |
| 2023 | 41 | 3 | 7.3% (a second source says 4.9%) | [CBS-dead], [UW] |
| 2024 (4th quarter, trailing, declared) | 50 | 3 | 6.0% | [B] sum; [CBS-on] |
| 2025 (any time when trailing, declared) | 52 | 5 | 9.6% | [B] sum; [AP-on] |

The 2025 change barely moved attempts (50 to 52); recovery rose 6.0% to 9.6% (mostly the lined-up-a-yard-closer
change, per the league). Number of 2025 onside kicks tried before the 4th quarter: not found. The league
has said it wants about 12% [CBS-on].

## 6. Fake punts and fake field goals

| Number | Value | Source |
|---|---|---|
| Fake punts per season, league | not found (one study: 177 fakes in ~22,000 punt plays, <1%, seasons unstated) | [TDS] |
| Fake punt success rate | not found league-wide; Detroit 9 of 11 first downs 2021-2024 | [ESPN-DET] |
| Fake field goals per season / success | not found | - |

## 7. Special-teams snaps and personnel

| Number | Value | Season | Source |
|---|---|---|---|
| Team special-teams snaps per season | 453-475 (~28-30 per game, 16 games) | 2013 Titans, a Bucs season | [Titans], [ESPN-TB] |
| Team special-teams plays per game | "12 or so" (counting only the play types a coach plans for) | - | [Steelers] |
| Top core special teamer | 349-355 snaps a season (~22 per game, ~75% of ST snaps) | 2013 Titans, 2017 Washington | [Titans], [WAS] |
| Punter / long snapper / kicker | ~150-155 snaps each (punt + FG/XP units only) | 2013 Titans | [Titans] |
| Core special teamers kept on a roster | 4-5 | Steelers | [Steelers] |
| Which positions fill coverage units (gunner, personal protector, kick return front line) | not found | - | - |

## 8. Value of special teams

| Number | Value | Season | Source |
|---|---|---|---|
| Best special-teams DVOA | Jets +10.3% (5th best since 1978) | 2025 | [Jets1] |
| Best ever / historical top | 2002 Saints +11.8%, 1985 Rams +11.5%, 2007 Bears +11.2% | - | [Jets2] |
| Worst special-teams DVOA | 2024 Titans -15.3% through 7 games (final not found; 2nd-lowest ever after 10 games) | 2024 | [FTN-TEN], [ESPN-TEN] |
| Spread in special-teams EPA per play | +0.15 (best) to -0.11 (worst) | 2026 in-season snapshot | [PFSN] |
| Spread in points per game, best to worst unit | not found (rough own estimate from the line above: 0.26 EPA x ~25 ST plays a game is ~6 points a game; treat as unverified) | - | - |
| Top units regress | ~7 DVOA points the next season (one analysis) | 2025-26 | [Jets3] |

## Sources

- [A] NFL.com 2024 kickoffs by team: https://www.nfl.com/stats/team-stats/special-teams/kickoffs/2024/reg/all
- [B] NFL.com 2025 kickoffs by team: https://www.nfl.com/stats/team-stats/special-teams/kickoffs/2025/reg/all
- [C] NFL.com 2024 kickoff returns: https://www.nfl.com/stats/team-stats/special-teams/kickoff-returns/2024/reg/all
- [D] NFL.com 2025 kickoff returns: https://www.nfl.com/stats/team-stats/special-teams/kickoff-returns/2025/reg/all
- [E] NFL.com 2024 punts: https://www.nfl.com/stats/team-stats/special-teams/punts/2024/reg/all
- [F] NFL.com 2025 punts: https://www.nfl.com/stats/team-stats/special-teams/punts/2025/reg/all
- [G] NFL.com 2024 punt returns: https://www.nfl.com/stats/team-stats/special-teams/punt-returns/2024/reg/all
- [H] NFL.com 2025 punt returns: https://www.nfl.com/stats/team-stats/special-teams/punt-returns/2025/reg/all
- [PFT] https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/nfl-had-74-5-percent-of-kickoffs-returned-in-2025-after-only-32-8-percent-in-2024
- [SI] https://www.si.com/nfl/final-data-2024-season-impact-nfl-new-kickoff-rules
- [PFF1] https://www.pff.com/news/the-data-behind-the-nfls-kick-return-revolution
- [PFF2] https://www.pff.com/news/nfl-kickoffs-are-evolving-as-returns-surged-in-2025
- [Tanier] https://miketanier.substack.com/p/the-return-of-the-returns-slight
- [Fox] https://www.foxsports.com/articles/nfl/nfls-fourthdown-revolution-and-new-rules-lead-to-recordlow-punts-in-2025
- [Fox4th] https://www.foxsports.com/stories/nfl/why-nfl-offenses-going-fourth-down-more-than-ever
- [NFL-wk1] https://nfl.com/news/a-look-at-dynamic-kickoff-after-week-1-33-percent-of-kickoffs-returned
- [Ops-wk4] https://operations.nfl.com/updates/the-game/dynamic-kickoff-making-leaguewide-impact-on-offense-through-week-4
- [BR] https://bleacherreport.com/articles/10150308-nfl-says-kickoff-return-rate-spiked-11-in-2024-after-rule-change-to-new-format
- [FI] https://fantasyindex.com/2025/11/02/factoid/the-great-kickoff-experiment
- [ESPN-blk] https://africa.espn.com/nfl/story/_/id/47026887/inside-art-blocked-kick-nfl-strategy-technique
- [Pen] https://www.nflpenalties.com/?year=2024
- [IBW] https://www.nflpenalties.com/penalty/illegal-block-above-the-waist?year=2024
- [CBS-on] https://www.cbssports.com/nfl/news/nfl-plans-to-boost-onside-kick-success-rate-after-all-time-low-excitement
- [CBS-dead] https://www.cbssports.com/nfl/news/thats-a-dead-play-onside-kicks-need-to-be-revitalized-and-the-nfl-plans-to-discuss-changes-this-offseason
- [UW] https://bracketology.engr.wisc.edu/nfl-analytics-recap-of-the-2024-regular-season/
- [AP-on] https://www.news4jax.com/sports/2025/10/21/nfl-sees-a-surge-in-returns-with-the-new-dynamic-kickoff-onside-kicks-remain-a-concern/
- [TDS] https://towardsdatascience.com/run-more-trick-plays-d7c4ff0cd813
- [ESPN-DET] https://africa.espn.com/nfl/story/_/id/41274395/detroit-lions-fake-punt-their-own-20-yard-line-vs-bucs
- [Titans] https://www.tennesseetitans.com/news/season-rewind-snap-counts-for-titans-special-teamers-in-2013-12600835
- [ESPN-TB] https://africa.espn.com/blog/tampa-bay-buccaneers/post/_/id/3010/playing-time-for-special-teams
- [WAS] https://www.commanders.com/news/2017-regular-season-snap-counts-special-teams-20217030
- [Steelers] https://www.steelers.com/news/steelers-special-teams-danny-smith-miles-killebrew-jamir-jones-connor-heyward
- [Jets1] https://www.yardbarker.com/nfl/articles/ny_jets_are_proving_they_can_replicate_rare_strength/s1_17640_44209226
- [Jets2] https://jetsxfactor.com/2025/12/05/jets-special-teams-close-in-on-all-time-nfl-recor/
- [Jets3] https://jetsxfactor.com/2026/01/05/jets-special-teams-dominance-alarming-future/
- [FTN-TEN] https://ftnfantasy.com/?p=133783
- [ESPN-TEN] https://africa.espn.com/nfl/story/_/id/42796069/tennessee-titans-special-teams-struggles-continue
- [PFSN] https://www.profootballnetwork.com/nfl-hq/rankings/special-teams
