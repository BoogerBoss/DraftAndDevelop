# AI roster cuts: how pro teams cut to 53, fill practice squads and use waivers

Research for the AI roster-cut logic in the management game. Real-league (NFL) behaviour, 2020 to 2026 seasons.
Tags: **[D]** data-backed (counts from rosters or transactions), **[C]** a claim by an exec, coach, analyst or reporter, or a rule as reported by press, **[I]** my inference.
Researched 2026-11-30. Sources are listed at the end, numbered [n].

---

## 0. Rules as they stand (what the logic must respect)

| Rule | Current value | Tag/src |
|---|---|---|
| Active roster | 53 max. 2025 deadline: Tue 26 Aug, 4pm ET. 2026 deadline: Sun 30 Aug, 6pm ET | [C] [3][17] |
| Gameday elevations | Up to 2 practice squad (PS) players per week. Each player can be elevated at most 3 times a season, then must be signed to the 53 | [C] [3][16] |
| PS size | 16, plus 1 slot for an International Player Pathway (IPP) player. 2024-25 coverage calls this "17 with one IPP". It was 16 in 2020 and 10 in 2014-19 | [C] [2][3][16] |
| PS eligibility | Up to 6 players with unlimited experience (the veteran slots). The rest must have at most 2 accrued seasons (ESPN: rookies or second-year players) | [C] [2][3] |
| PS pay | 2025: $13k/week for players with 2 or fewer years of service; $17.5k to $22k/week for veterans. No cap hit, no guarantees | [C] [3] |
| PS protection | Protect 4 PS players each week (from Tuesday until kickoff). Others can be poached, but only onto the poaching team's active roster | [C] [3][19] |
| Waivers | Players with fewer than 4 accrued seasons who are cut go through waivers. Vested veterans (4+ seasons) become free agents at once. Waiver priority at cutdown = upcoming draft order (worst team first) | [C] [6][8] |
| Vested veteran termination pay | A vested veteran on the Week 1 roster gets his full base salary as termination pay if released later (only once per career). Signed after Week 1, he is owed only about 25% | [C] [20] |
| IR return | 8 regular-season return designations, plus 2 more in the playoffs. Minimum 4 games out. 21-day practice window. Teams can place 2 players on IR on cutdown day itself and still designate them to return (2024 change, Detroit proposal) | [C] [18] |

---

## 1. 53-man composition

Initial 53-man rosters, league-wide [4][5]:

| Pos | 2025 avg | 2025 range (count of teams at the extreme) | 2024 avg | 2024 range |
|---|---|---|---|---|
| QB | 2.4 | 2 (19 teams) to 4 (PIT) | 2.4 | 2 (19) to 4 (CLE) |
| RB | 3.6 | 2 (CLE) to 5 (2) | 3.6 | 2 to 5 (4) |
| WR | 5.9 | 5 (10) to 8 (2) | 5.9 | 4 (2) to 7 (7) |
| TE (incl. FB) | 3.7 | 2 (HOU) to 6 (SEA) | 3.3 | 2 (4) to 5 (2) |
| OL | 9.2 | 8 (5) to 11 (2) | 9.4 | 8 (2) to 11 (SEA) |
| DL (interior) | 5.5 | 4 to 7 | (DL+EDGE 7.9) | |
| EDGE | 4.9 | 3 to 6 (5) | (LB+EDGE 7.3) | |
| ILB | 4.8 | 3 (SEA) to 7 (WAS) | | |
| CB | 5.7 | 4 to 8 (LAC) | (DB 10.3) | 9 (7) to 12 (NE) |
| S | 4.3 | 3 (5) to 6 (2) | | |
| K / P / LS | 1 / 1 / 1 | in 2025, 5 teams were missing one specialist | 1/1/1 | MIA had no LS |
| Offense / Defense | 24.8 / 25.2 | Off 23 to 27, Def 23 to 27 | 24.6 / 25.4 | PHI: 22 Off / 28 Def |

All [D] from [4][5]. Points that matter for the logic:
- **QB:** 2 is the mode. In both 2023 and 2024, 13 of 32 teams carried 3 or more [D][5]. No team opened with 1 [D].
- **OL:** 9 is the centre of the distribution and 8 to 10 is normal [D]. Teams favour 10 OL because linemen are "so hard to find on the street" [C][4b].
- **Specialists:** A missing specialist on cut day is almost always temporary. The team uses the open spot for an IR maneuver and re-signs the specialist, usually a vested veteran, a day later [C][15].
- **Not filling all 53:** DET kept 50 and ATL 52 in 2025; DET and TEN kept 52 in 2024. Teams hold spots open for waiver claims [D][4][5].
- **Scheme:** Seattle's 6-TE / 27-offense build versus Philadelphia's 28-defense build shows the range scheme can push [D]. Front style decides whether a hybrid rusher counts as EDGE or ILB. Keep that flexible and constrain the DL + EDGE + LB total, about 15 to 16 [I].
- **FB:** not counted separately (grouped with TE). [I] Treat FB as optional and fill it from the TE/RB budget.

## 2. Who gets cut

**Draft picks at final cuts, 2025 class (257 picks)** [D][7]:
- 18 released in total, about 7% of the class.
- By round: Rounds 1-4: 0. Round 5: 2. Round 6: 6, about 15% of the round. Round 7: 10, about 25% of the round.
- 25 picks went to IR, NFI or PUP instead, more than were released. The article calls this probably a first.
- 19 of 32 teams cut none of their picks. Five teams (LV, NE, SEA, PHI, LAC) made over half of all the pick cuts.
- Trend: 17 picks released in 2022, 16 in 2023, 24 in 2024. The mid-2010s ran 30 to 40 a year [D][7]. Teams are more and more reluctant to cut draftees at all.

**Undrafted rookies (UDFAs)** [D]:
- About 52 to 57 made initial 53s in 2025, roughly 1.7 per team [10][11].
- 26 of 32 teams kept at least one. MIN kept 7 and CLE 6; no other team kept more than 3 [D][11].
- OTC count for 2025: 522 UDFAs signed. About 44% are still rostered by their original team when practice squads are included, but only about 17% on the active roster or IR [D][12].
- The size of the UDFA signing guarantee predicts survival [D][12]:
  - $200k+: 24% made the 53, 23% out of the league.
  - $0: 6% made the 53, 70% out of the league.

**Sunk cost:** Keefer [13] used a regression discontinuity at the round 1/2 boundary. A 10% increase in cap value yields about +2.7 games started for equally productive players [D]. The 2021 follow-up found the effect survived the 2011 rookie wage scale at similar size [D]. So teams do over-protect expensive picks. This matches the near-zero cut rate for rounds 1 to 4.

**Veterans cut for money:** Cuts cluster before Week 1 because of termination pay [C][20]. In 2025, Texans LB Nick Niemann was cut despite $3M guaranteed for the season; WR Marquez Valdes-Scantling ($4M, 1 year) and K Dustin Hopkins were also cut [C][9]. [I] Veterans whose salary is high relative to their depth role are the main cap cuts. Guaranteed money rarely saves a player who has slipped in ability.

**The last spots:** Special-teams value is the stated tiebreaker. A Lions special-teams coordinator says special-teams experience is "just as valuable" as defensive play for the final spots; Steelers, Ravens and Bucs coverage says the same [C][14]. [I] The last 4 to 6 spots go to core special-teams players at LB, S, CB, WR and RB. That is why DB and LB dominate both the bottom of rosters and the waiver claims.

## 3. Practice squad

- **Size:** 16 + 1 IPP [C].
- **Who fills it:** mostly the team's own cuts. Arizona's first 13 PS signings in 2025 were all re-signings of its own players [D][15]. Vested veterans can go straight back to the PS because they skip waivers [C][21]. [I] Roughly 70 to 85% of day-one PS spots go to the team's own camp players, and the rest go to other teams' cuts who cleared waivers.
- **Veteran slots:** up to 6 [C]. Teams use them for gameday depth: a backup QB, OL, a specialist who might be needed [I].
- **Elevations:** In 2020 through Week 11 there were 385 elevations of 280 players, about 12 per team, ranging from 4 (LAR) to 19 (SF) [D][16]. That was COVID-era volume. [I] Expect about 15 to 25 elevations per team over 17 weeks.
- **Poaching:** I found no published count; my reading of the transaction logs is that it is rare, a handful per team per season [I]. The 4 weekly protections cover the players who matter.

## 4. Waivers at final cuts

| Year | Players claimed league-wide | Most claims by one team |
|---|---|---|
| 2017 | 44 | not found |
| 2020 | 17 | CAR 3, NYG 3 |
| 2023 | 24 | ARI 6 |
| 2024 | total not found | CAR 6 (No. 1 priority), NE 4 |
| 2025 | 27 | TEN 4 (No. 1 priority) |
| 2026 | 33 (single source) | not found |

All [D] [6][8][22][23][24][17], except 2026, which comes from one secondary source and is unconfirmed.

- **Size of the pool:** 1,184 players were released or placed on IR on 2025 cutdown day [D][17]. Claims are about 2 to 3% of the non-vested players waived [I].
- **Who claims:** the top-priority teams claim the most (CAR 2024, TEN 2025) [D]. Ties always go to the higher-priority team [D][25]. Contenders claim 0 or 1 [I].
- **What gets claimed (2025, all 27 claims)** [D][8]:
  - CB/S/DB: 11 (41%). LB: 5. DL/EDGE: 3. OL: 3. WR: 2. RB, TE, QB: 1 each.
  - 19 of 27 (70%) were defenders.
  - They were young (under 4 accrued seasons by rule) and often former mid-round picks. Examples: Chad Muma (3rd round), Jalyn Armour-Davis (4th), JuJu Brents (2nd).
- **Multiple claimants:** at least 5 players drew 2 claims each in 2025 [D][25].
- **Losing a player you meant to stash:** In 2025 the Giants lost QB Tommy DeVito to the Patriots instead of putting him on their PS [C][25]. The Jets had 7 of their cuts claimed in 2026 [C][17]. Averaged out, a team loses about 1 claimed player per cutdown. The losses are concentrated on deep, well-coached rosters [I].

## 5. Timing patterns

1. **Before the deadline:** trades instead of cuts. 2026 cutdown day had 15 trades, almost all swaps of 6th- and 7th-round picks for depth players; the biggest returned a 3rd [D][26]. 2025 examples: Tim Patrick for a 6th; the Adam Thielen pick swap [D][27]. [I] Target about 5 to 15 cutdown-window trades league-wide.
2. **Deadline day:** cut to 53. Vested veterans the team still wants are cut on purpose, along with players headed for the PS [C].
3. **Day +1 (noon or 1pm ET):**
   - Waiver claims are awarded.
   - Teams that claim someone cut a player to make room, a second wave of cuts [C][8].
   - PS signings open the same day [C][3][17].
   - Teams place injured players on IR, using up to 2 cutdown designations to return. The freed spots go to re-signing the vested veterans cut the day before, often specialists [C][15][18][21].
4. **After Week 1:** some vested veterans are re-signed only after Week 1, to avoid the full-season termination-pay guarantee [C][20].

## 6. In-season churn

- **Players used:** 2,142 different players appeared in a 2023 game, about 67 per team [D][28]. The record is 91 (TEN 2021); TEN used 83 in 2023. The teams that use the most players tend to finish with losing records [D][28].
- **Year-to-year retention:** the league average is 71.4% of the end-of-season roster, ranging from 58% (NYJ) to 86% (DEN) [D][29].
- **Replacement sources:** in-season replacements come first from PS elevations, then PS-to-53 signings, then street free agents (mostly vested veterans) [C]. IR return slots (8) get used heavily by contenders [C][18].
- [I] Per team per season, target about 25 to 40 transactions involving the 53 (signings, waivers, IR placements and activations), and about 10 to 18 IR placements.

## 7. "Odd" moves fans read as illogical

| Move | How often | Example | Tag |
|---|---|---|---|
| Cutting a recent round 1-3 pick | about 3 to 6 a year, mostly players 2 to 4 years in | 2025: Cole Strange (1st round 2022), Isaiah Foskey (2nd 2023), Malachi Corley (3rd 2024), Greg Dulcich and Chad Muma (3rd 2022), Isaiah Simmons (top-10) | [D][9] count [I] |
| No long snapper or kicker on cut day | 1 to 5 teams a year | 2025: MIA had no K, SF no P, ARI/LAC/PHI no LS. 2024: MIA had no LS | [D][4][5] |
| 4 QBs | about 1 team a year | PIT 2025, CLE 2024 | [D] |
| 1 QB on the 53 | effectively never at cutdown | 0 teams in 2024-25 | [D] |
| 3 kickers | effectively never; K/P counts are exactly 1 | none found | [D] |
| Leaving spots open | 1 to 2 teams a year | DET 50 (2025), ATL 52 | [D] |
| A first-year rookie cut from rounds 1-4 | about 0 a year | none in 2025 | [D][7] |

---

## What the AI roster cuts logic should do

1. **Use position budgets, not one ranked list.** Keep a soft minimum and maximum per position:
   - QB 2-3, RB 3-4, WR 5-7, TE (incl. FB) 3-4, OL 8-10.
   - DL 4-7, EDGE 3-6, ILB 3-6 (DL + EDGE + LB about 14-16).
   - CB 5-7, S 3-5, K/P/LS 1/1/1 (hard).
   - Scheme can shift a team about ±2 on offense versus defense.
   - Soak targets (league averages): QB 2.4, OL 9.2, WR 5.9, Off/Def about 25/25. 10-15 of 32 teams carry 3 QBs. 0 teams carry 1 QB.
2. **Protect draft capital by round.** Cut probability at final cuts:
   - First-year rookies: rounds 1-4 about 0%, round 5 about 5%, round 6 about 15%, round 7 about 25%.
   - Soak: 15-25 picks cut league-wide, and about 50-60% of teams cut 0 picks.
   - Model the sunk-cost bias: give expensive or high picks a playing-time and retention bonus that fades by year 3 or 4. After that, high picks become cuttable, about 3-6 recent round 1-3 picks a year.
3. **Let UDFAs win spots, but rarely.** About 1.5-2 UDFAs per team on the 53 (about 50-60 league-wide). Most teams have 0-3; let a "development" team trait allow 5-7. Weight by camp performance and by the signing guarantee (the guarantee is the team's revealed prior belief about the player).
4. **Settle the last 4-6 spots on special-teams value.** Players of nearly equal position-ability should be split by ST grade. Expect the bottom of rosters to be DB/LB-heavy.
5. **Make veteran cuts about value per dollar, before Week 1.** Cut a vested veteran when his cap cost is well above his depth value and a cheaper player of similar ability exists. Do it before Week 1, because of termination pay. Allow "cut and re-sign after Week 1" for useful but expensive veterans.
6. **Check whether a player is waiver-exempt and whether he will be claimed.** Before waiving a non-vested player the AI wants to stash, estimate his claim risk from age, draft round and position (DBs and LBs are claimed most). Only waive if the risk is acceptable; otherwise keep him or trade him. Soak: a team loses about 1 player to claims per cutdown; about 25-35 claims league-wide.
7. **Claim waivers in priority order, weighted toward bad teams.** Teams with the top 5 priority make about 3-6 claims each, and contenders 0-1. Every claim must trigger a matching cut (the day +1 second wave). Claim targets: young (under 4 seasons) ex-day-2 or ex-day-3 picks who beat the team's current #53 player.
8. **Prefer a trade to a cut where possible.** A surplus player above replacement level at a deep position gets shopped first for a 6th or 7th-round pick or a pick swap. Soak: about 5-15 cutdown trades league-wide.
9. **Fill the practice squad mostly from the team's own cuts.** About 70-85% of PS spots should be the team's own players who clear waivers. Use the 6 veteran slots for emergency depth (QB, OL, a specialist). Fill the IPP slot only if a player is available. Soak: every team has 15-16 PS players plus 0-1 IPP within 2 days of cuts.
10. **Run the day +1 shuffle.** Put players expected to miss 4+ games on IR, with return designations: up to 2 on cutdown day, 8 a season. Re-sign the vested veterans released the day before into the freed spots. Leave 0-2 spots open for claims (1-2 teams a year).
11. **Pace in-season churn.** Replacements come in this order: PS elevation (max 3 per player), then PS to the 53, then a street veteran. Soak per team per season: 15-25 elevations, about 60-75 players used (outliers 80+), 10-18 IR placements, about 70% roster retention into the next year.
12. **Rate-limit the weird moves.** Allow 1 team a year with 4 QBs and 1-5 teams with a temporarily empty specialist slot. Never 1 QB at cutdown. Never 2 kickers unless one is injured. Expose a reason string (for example "special teams", "cap savings", "lost on waivers") so odd-looking moves read as deliberate.

---

## Sources
1. NFL Ops, IPP practice squad expansion (2024): https://operations.nfl.com/updates/football-ops/nfl-to-expand-practice-squad-to-include-one-international-player-for-all-32-clubs-in-2024
2. SI, practice squad rules: https://www.si.com/nfl/what-are-the-nfl-practice-squad-rules
3. ESPN, practice squad eligibility, salary, rules (2025): https://www.espn.ph/nfl/story/_/id/46078884/what-nfl-practice-squads-eligibility-salary-rules-know
4. Falcons.com, 2025 initial roster numbers, all-NFL comparison: https://www.atlantafalcons.com/news/initial-roster-numbers-analysis-all-nfl-comparison ; 4b. B/R, anatomy of a 53: https://bleacherreport.com/articles/1640782-the-anatomy-of-a-53-man-roster-in-the-nfl
5. Falcons.com, 2024 53-man numbers, all 32 teams: https://www.atlantafalcons.com/news/numbers-analysis-53-man-roster-all-32-nfl-teams
6. CBS, 2020 post-cut claims (17): https://www.cbssports.com/nfl/news/post-nfl-roster-cut-deadline-waiver-claims-heres-a-look-at-all-17-as-panthers-giants-make-three-each
7. GBN Report, cut-down day by the numbers (2025 draftees): https://gbnreport.com/?p=77640
8. CBS, 2025 waiver claims tracker (27): https://www.cbssports.com/nfl/news/2025-nfl-waiver-claims-tracker-titans-claim-four-players-including-jalyn-armour-davis-from-ravens
9. CBS, 2025 surprising cuts: https://www.cbssports.com/nfl/news/2025-nfl-roster-cuts-these-are-the-most-surprising-players-who-failed-to-make-their-respective-teams
10. Spotrac, initial 53 notables (52 UDFAs; paywalled, via search snippet): https://www.spotrac.com/news/_/id/2944/initial-53-man-nfl-roster-notables
11. GBN Report, UDFAs on 2025 rosters: https://gbnreport.com/?p=77679 ; Vikings: https://www.vikings.com/news/undrafted-free-agents-udfas-roster-initial-53-man-2025
12. Over The Cap, 2025 UDFA class: https://overthecap.com/looking-at-the-2025-udfa-class
13. Keefer (2017) JSE 18(3): https://ideas.repec.org/a/sae/jospec/v18y2017i3p282-297.html ; (2021) JSE 22(4): https://ideas.repec.org/a/sae/jospec/v22y2021i4p387-411.html
14. Heavy, Lions ST coordinator Fipp on final spots: https://heavy.com/sports/nfl/detroit-lions/dave-fipp-roster-spots/ ; SI Packers: https://www.si.com/nfl/packers/news/special-teams-will-decide-roster-battles
15. SI Cardinals, first moves after cuts (2025): https://www.si.com/nfl/cardinals/news/arizona-cardinals-make-first-moves-after-roster-cuts
16. OTC, elevation tracker, Week 11 2020: https://overthecap.com/practice-squad-elevation-tracker-week-11 ; FantasyNerds, 2026 PS: https://fantasynerds.com/news/story/2026/08/31/nfl-practice-squads-expand-to-16-players-offering-new-depth-1611861
17. NBC/PFT 2025 cuts tracker: https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/2025-nfl-roster-cuts-tracker-live-updates-from-all-32-teams-for-tuesday-cutdown-deadline ; FantasyNerds, 2026 waiver rules: https://fantasynerds.com/news/story/2026/08/29/nfl-roster-cutdown-and-waiver-wire-rules-explained-1609759 ; PFN, 2026 waiver roundup (33 claims): https://www.profootballnetwork.com/?p=273213
18. PFR, 2025 IR return tracker: https://www.profootballrumors.com/2025/10/2025-injured-reserve-return-tracker ; B/R, 2024 IR rule change: https://bleacherreport.com/articles/10125544-nfl-announces-rule-change-for-players-returning-from-injured-reserve-in-2024-season
19. PFR, practice squads: https://www.profootballrumors.com/practice-squads
20. PFT, vested veteran guarantee refresher: https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/refresher-on-the-vested-veteran-guarantee ; NFLPA FAQ: https://nflpa.com/faq/what-is-termination-pay
21. PFR player transaction notes (vested veterans re-signed to the PS without waivers; Broncos short-term IR to re-sign veterans): https://www.profootballrumors.com/players/sincere-haynesworth
22. CBS, 2023 waiver claims (24, ARI 6): https://www.cbssports.com/nfl/news/2023-nfl-waiver-wire-claims-team-by-team-list-of-moves-as-cardinals-add-six-players-texans-land-two-ex-bills
23. Fox/AP, Panthers claim 6 with the No. 1 slot (2024): https://www.foxsports.com/articles/nfl/panthers-use-no-1-slot-on-waiver-wire-to-acquire-6-players-one-day-after-nfl-roster-cuts
24. SI, 2017 claims (44): https://www.si.com/nfl/2017/09/03/nfl-waiver-claims-list-brad-kaaya-will-tye
25. PFR, failed waiver claims, 2025: https://www.profootballrumors.com/2025/08/failed-waiver-claims-following-roster-cut-deadline
26. SI, 15 cutdown-day trades (2026): https://www.si.com/nfl/who-won-15-nfl-cutdown-day-trades
27. B/R, grading 2025 post-cut trades and claims: https://bleacherreport.com/articles/25242163-grading-biggest-nfl-trades-claims-and-moves-after-2025-roster-cuts
28. PFR FAQ (2,142 players in 2023): https://aws.pro-football-reference.com/about/nfl-football-faqs.html ; Titans record of 91 (2021): https://www.axios.com/local/nashville/2021/11/30/titans-among-most-injured-nfl-teams-of-all-time ; TEN 83 in 2023: https://www.inkl.com/news/titans-led-nfl-in-players-used-once-again
29. OTC, 2025 roster turnover: https://overthecap.com/2025-nfl-roster-turnover

**Gaps:**
- No league-wide 2024 claim total.
- No published count of PS poaching or of the share of PS spots that go to a team's own cuts.
- No per-team counts of transactions or IR placements.
- The 2026 total of 33 claims comes from one secondary source.
- Those targets are marked [I] above.
