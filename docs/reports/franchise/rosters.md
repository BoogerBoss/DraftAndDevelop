# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 135 | 147 | 110 | 125 | 118 | 135 | 115 | 131 | 118 | 146 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 288 | 301 | 271 | 271 | 273 | 281 | 306 | 317 | 271 | 296 |
| camp_injury | 30 | 35 | 37 | 34 | 25 | 31 | 31 | 35 | 30 | 45 |
| camp_injury_knock | 17 | 16 | 23 | 17 | 19 | 12 | 12 | 23 | 18 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 2 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 178 | 196 | 237 | 314 | 222 | 269 | 295 | 327 | 305 | 321 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 779 | 998 | 1171 | 1197 | 1174 | 1200 | 1188 | 1226 | 1240 | 1327 |
| college_injury | 7 | 3 | 11 | 5 | 2 | 12 | 6 | 10 | 7 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 31 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 7 | 12 | 19 | 12 | 20 | 16 | 17 | 23 | 18 | 21 |
| conduct_fine | 108 | 123 | 139 | 118 | 132 | 125 | 134 | 132 | 140 | 139 |
| contract_expired | 0 | 413 | 450 | 435 | 493 | 490 | 554 | 528 | 543 | 493 |
| core_extension | 5 | 7 | 5 | 19 | 16 | 10 | 8 | 5 | 5 | 5 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 295 | 294 | 293 | 294 | 293 | 293 | 291 |
| elevate | 171 | 218 | 201 | 204 | 193 | 203 | 223 | 223 | 166 | 196 |
| escalator | 0 | 0 | 0 | 2 | 1 | 1 | 0 | 0 | 0 | 2 |
| escalator_earned | 0 | 0 | 5 | 3 | 10 | 15 | 17 | 18 | 14 | 10 |
| exit_interview | 81 | 105 | 111 | 113 | 108 | 108 | 116 | 113 | 107 | 110 |
| expiring_decision | 0 | 685 | 759 | 740 | 874 | 826 | 915 | 958 | 933 | 1730 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 19 | 155 | 153 | 142 | 151 | 130 | 107 | 151 | 130 | 234 |
| facility_order | 0 | 21 | 20 | 23 | 22 | 24 | 29 | 27 | 26 | 22 |
| facility_ready | 0 | 21 | 20 | 23 | 22 | 24 | 29 | 27 | 26 | 22 |
| flagrant_fine | 132 | 116 | 112 | 139 | 130 | 132 | 113 | 100 | 134 | 137 |
| front_load | 44 | 56 | 130 | 160 | 109 | 112 | 126 | 123 | 100 | 147 |
| futures | 316 | 311 | 310 | 317 | 317 | 318 | 319 | 318 | 317 | 310 |
| gm_fired | 3 | 2 | 6 | 3 | 5 | 3 | 2 | 5 | 2 | 5 |
| hc_fired | 0 | 1 | 4 | 0 | 4 | 1 | 1 | 3 | 1 | 4 |
| hold_in | 0 | 3 | 2 | 2 | 8 | 1 | 4 | 4 | 2 | 4 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 |
| holdout_over | 0 | 3 | 2 | 2 | 9 | 1 | 4 | 5 | 2 | 4 |
| identity | 9 | 24 | 23 | 22 | 27 | 28 | 27 | 31 | 32 | 31 |
| injury | 816 | 827 | 784 | 825 | 787 | 786 | 844 | 849 | 757 | 785 |
| injury_aggravated | 17 | 19 | 20 | 28 | 13 | 14 | 31 | 23 | 17 | 23 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 11 | 10 | 9 | 6 | 8 | 7 | 11 | 8 |
| june1_tender | 0 | 0 | 3 | 6 | 9 | 4 | 8 | 4 | 4 | 2 |
| knock | 493 | 486 | 472 | 497 | 491 | 530 | 513 | 467 | 489 | 485 |
| league_incident | 28 | 38 | 32 | 28 | 24 | 26 | 31 | 23 | 27 | 43 |
| league_ruling | 28 | 38 | 32 | 28 | 24 | 26 | 31 | 23 | 27 | 43 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 1 | 0 | 2 | 2 | 0 | 0 | 1 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| offer_sheet | 0 | 1 | 0 | 4 | 1 | 2 | 2 | 1 | 2 | 0 |
| offer_sheet_matched | 0 | 1 | 0 | 4 | 1 | 2 | 1 | 1 | 2 | 0 |
| out_of_shape | 80 | 84 | 75 | 86 | 89 | 81 | 106 | 91 | 110 | 76 |
| owner_meeting | 14 | 16 | 23 | 20 | 22 | 16 | 16 | 18 | 10 | 25 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 31 | 28 | 30 | 28 | 33 | 29 | 32 | 29 | 25 |
| pick_traded | 273 | 236 | 226 | 211 | 241 | 232 | 237 | 234 | 248 | 213 |
| poach | 7 | 3 | 3 | 5 | 2 | 3 | 3 | 3 | 1 | 4 |
| position_change | 0 | 5 | 3 | 2 | 0 | 0 | 3 | 4 | 3 | 4 |
| potential_loss | 47 | 42 | 57 | 51 | 49 | 62 | 59 | 56 | 41 | 45 |
| practice_injury | 95 | 86 | 76 | 68 | 80 | 99 | 113 | 94 | 82 | 99 |
| practice_injury_knock | 55 | 49 | 46 | 61 | 39 | 46 | 53 | 53 | 49 | 56 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 134 | 136 | 141 | 136 | 124 | 111 | 134 | 135 | 116 | 129 |
| protect | 213 | 165 | 170 | 210 | 155 | 93 | 146 | 165 | 93 | 175 |
| release | 499 | 308 | 363 | 287 | 253 | 279 | 253 | 285 | 309 | 324 |
| release_ps | 60 | 71 | 70 | 69 | 84 | 100 | 75 | 78 | 102 | 96 |
| report_caught | 8 | 11 | 16 | 10 | 12 | 14 | 14 | 13 | 9 | 11 |
| report_reaction | 91 | 89 | 108 | 77 | 89 | 95 | 106 | 84 | 80 | 80 |
| reputation | 5 | 42 | 50 | 14 | 17 | 9 | 17 | 16 | 14 | 14 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 |
| reserve_injured_reserve | 271 | 283 | 253 | 260 | 258 | 263 | 276 | 294 | 253 | 272 |
| restructure | 10 | 4 | 13 | 10 | 7 | 16 | 19 | 9 | 14 | 16 |
| retire | 26 | 162 | 152 | 117 | 125 | 107 | 133 | 129 | 181 | 141 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 14 | 17 | 17 | 22 | 13 | 20 | 15 | 14 | 19 |
| role_voided | 0 | 5 | 4 | 2 | 2 | 3 | 4 | 4 | 2 | 4 |
| room_extension | 0 | 0 | 4 | 13 | 3 | 9 | 4 | 9 | 5 | 2 |
| scuffle | 0 | 4 | 3 | 0 | 2 | 1 | 0 | 2 | 1 | 0 |
| sign | 185 | 809 | 1015 | 930 | 966 | 1003 | 1054 | 1068 | 1108 | 1174 |
| sign_ps | 517 | 521 | 524 | 527 | 527 | 532 | 531 | 534 | 536 | 539 |
| tag | 251 | 225 | 235 | 237 | 216 | 232 | 213 | 231 | 223 | 227 |
| tag_broken | 0 | 0 | 1 | 0 | 1 | 0 | 2 | 0 | 1 | 0 |
| tag_exclusive | 0 | 2 | 1 | 1 | 3 | 1 | 2 | 3 | 1 | 6 |
| tag_extension | 0 | 18 | 15 | 9 | 10 | 4 | 5 | 4 | 4 | 3 |
| tag_franchise | 0 | 24 | 18 | 13 | 17 | 19 | 17 | 18 | 15 | 28 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| talks_walked | 1 | 0 | 0 | 0 | 3 | 1 | 0 | 0 | 1 | 2 |
| team_bonding | 0 | 31 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 31 |
| tender | 0 | 171 | 203 | 225 | 282 | 254 | 287 | 318 | 296 | 544 |
| trade | 107 | 69 | 58 | 55 | 75 | 64 | 71 | 59 | 81 | 55 |
| trade_acquire | 173 | 106 | 101 | 86 | 122 | 108 | 116 | 100 | 132 | 89 |
| trade_request | 8 | 8 | 18 | 21 | 11 | 18 | 16 | 18 | 11 | 26 |
| trade_request_withdrawn | 4 | 6 | 9 | 18 | 18 | 12 | 20 | 9 | 12 | 23 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 199 | 187 | 183 | 176 | 184 | 181 | 177 | 183 | 184 |
| verbal_agreement | 0 | 9 | 9 | 6 | 9 | 9 | 9 | 10 | 7 | 17 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| visit | 16 | 97 | 83 | 90 | 107 | 77 | 99 | 71 | 74 | 90 |
| visit_declined | 10 | 43 | 33 | 37 | 30 | 23 | 26 | 29 | 18 | 15 |
| waive | 957 | 1194 | 1408 | 1511 | 1396 | 1469 | 1483 | 1553 | 1545 | 1648 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 3 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 8 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 0 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 2 |
| Miami Sol | 62 | 0 (0) | 7 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 62 | 0 (0) | 7 | 0 | 5 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 1 |
| London Swans | 63 | 0 (0) | 3 | 0 | 6 |
| Munich Monks | 62 | 0 (0) | 6 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 3 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 3 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 1 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 7 |
| Cincinnati Monarchs | 63 | 0 (0) | 5 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 1 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 7 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 2 | 0 | 1 |
| Los Angeles Comets | 63 | 0 (0) | 7 | 0 | 6 |
| Bay Area Fog | 56 | 0 (0) | 5 | 0 | 8 |
| Seattle Evergreens | 63 | 0 (0) | 3 | 0 | 6 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | release_ps | DeRius Stanland | season over |
| Feb 9 2037 | release_ps | Segun Selwood | season over |
| Feb 9 2037 | release_ps | Tremarcus Walfield | season over |
| Feb 10 2037 | pro_bowl | Wyatt Northfield | QB |
| Feb 10 2037 | pro_bowl | Barry Blackworth | WR |
| Feb 10 2037 | all_league | Wyatt Northfield | QB |
| Feb 10 2037 | all_league | Barry Blackworth | WR |
| Feb 15 2037 | expiring_reminder |  | 19 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 19 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 19 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 3 2037 | tag_exclusive | Wyatt Northfield | $104.M for 2037 |
| Mar 8 2037 | expiring_decision | Maddox Millward | re-sign: worth his ask ($51.4M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayandre Hatherden | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Duane Branberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Kemond Granwick | re-sign: worth his ask ($13.7M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Desean Farnmore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayrius Gladden | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Tobias Silversley | re-sign: worth his ask ($51.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jett Elmfield | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jaron Ramcombe | re-sign: worth his ask ($2.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanmond Dorley | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jaandre Hazellow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayjuan Branfield | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Forrest Medworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Carl Shawton | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Barrett Carrman | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Clint Finley | re-sign: worth his ask ($1.9M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mateo Goldberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Terandre Carr | tender: a one-year tender keeps his rights cheaply |
| Mar 9 2037 | extension | Maddox Millward | Extension: adds 2 years; new money $112.3M ($52.8M signing bonus) ($56.2M a year) |
| Mar 9 2037 | extension | Jaron Ramcombe | Extension: adds 5 years; new money $14.3M ($1.3M signing bonus) ($2.9M a year) |
| Mar 9 2037 | extension | Clint Finley | Extension: adds 5 years; new money $9.1M ($0.8M signing bonus) ($1.8M a year) |
| Mar 9 2037 | tender | Barrett Carrman | erfa: $1890K |
| Mar 9 2037 | tender | Terandre Carr | erfa: $2145K |
| Mar 9 2037 | tender | Forrest Medworth | erfa: $1890K |
| Mar 9 2037 | tender | Duane Branberg | erfa: $2015K |
| Mar 9 2037 | tender | Shanmond Dorley | erfa: $1890K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $1890K |
| Mar 9 2037 | tender | Desean Farnmore | erfa: $1890K |
| Mar 9 2037 | verbal_agreement | Jim Newworth | agreed terms: $5184K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
