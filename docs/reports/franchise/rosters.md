# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 154 | 143 | 150 | 125 | 127 | 130 | 148 | 134 | 136 | 156 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 301 | 275 | 284 | 277 | 275 | 282 | 331 | 295 | 269 | 298 |
| blocking_claim | 1 | 1 | 2 | 0 | 1 | 0 | 1 | 1 | 4 | 21 |
| brawl | 0 | 0 | 1 | 5 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 28 | 32 | 39 | 33 | 27 | 30 | 32 | 35 | 28 | 45 |
| camp_injury_knock | 19 | 18 | 20 | 18 | 17 | 13 | 13 | 23 | 19 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 136 | 149 | 187 | 170 | 176 | 218 | 282 | 229 | 254 | 318 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 847 | 1012 | 1217 | 1267 | 1256 | 1237 | 1239 | 1307 | 1279 | 1318 |
| college_injury | 7 | 3 | 11 | 5 | 2 | 12 | 6 | 10 | 6 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 30 | 32 | 32 | 32 |
| concussion_effects | 3 | 6 | 16 | 16 | 25 | 16 | 21 | 16 | 18 | 18 |
| conduct_fine | 122 | 119 | 139 | 127 | 112 | 126 | 118 | 134 | 127 | 132 |
| contract_expired | 0 | 406 | 451 | 441 | 467 | 500 | 542 | 548 | 533 | 525 |
| core_extension | 6 | 9 | 6 | 20 | 12 | 9 | 14 | 4 | 4 | 4 |
| designated_to_return | 151 | 140 | 142 | 125 | 126 | 122 | 143 | 126 | 135 | 147 |
| direction | 56 | 19 | 15 | 13 | 11 | 22 | 16 | 15 | 11 | 14 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 23 | 28 | 28 | 36 | 27 | 37 | 36 | 32 | 34 | 25 |
| duty | 637 | 290 | 290 | 290 | 289 | 289 | 292 | 290 | 291 | 291 |
| elevate | 157 | 183 | 207 | 148 | 164 | 189 | 192 | 199 | 156 | 174 |
| escalator | 0 | 1 | 0 | 1 | 3 | 0 | 1 | 1 | 0 | 0 |
| escalator_earned | 0 | 0 | 2 | 8 | 9 | 7 | 9 | 12 | 10 | 9 |
| exit_interview | 76 | 87 | 104 | 95 | 99 | 105 | 108 | 104 | 97 | 88 |
| expiring_decision | 0 | 681 | 766 | 736 | 888 | 885 | 918 | 970 | 966 | 1765 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 15 | 158 | 147 | 141 | 144 | 167 | 138 | 142 | 137 | 240 |
| facility_order | 0 | 21 | 25 | 20 | 22 | 25 | 26 | 25 | 23 | 24 |
| facility_ready | 0 | 21 | 25 | 20 | 22 | 25 | 26 | 25 | 23 | 24 |
| flagrant_fine | 132 | 121 | 113 | 139 | 131 | 129 | 107 | 99 | 130 | 133 |
| front_load | 59 | 132 | 141 | 185 | 129 | 145 | 137 | 148 | 142 | 149 |
| futures | 159 | 156 | 171 | 194 | 163 | 179 | 178 | 183 | 174 | 151 |
| gm_fired | 2 | 4 | 2 | 8 | 3 | 7 | 5 | 5 | 6 | 1 |
| hc_fired | 0 | 1 | 1 | 5 | 0 | 3 | 2 | 2 | 2 | 1 |
| hold_in | 0 | 9 | 6 | 3 | 10 | 3 | 4 | 4 | 10 | 5 |
| holdout | 0 | 0 | 1 | 0 | 1 | 1 | 0 | 0 | 1 | 0 |
| holdout_over | 1 | 10 | 7 | 5 | 11 | 4 | 5 | 4 | 12 | 5 |
| hurt_sat | 3 | 2 | 2 | 1 | 4 | 2 | 5 | 4 | 4 | 3 |
| identity | 10 | 21 | 27 | 28 | 28 | 29 | 32 | 30 | 31 | 30 |
| injury | 830 | 808 | 777 | 837 | 763 | 817 | 861 | 823 | 745 | 778 |
| injury_aggravated | 26 | 17 | 19 | 19 | 18 | 15 | 25 | 22 | 17 | 26 |
| injury_nagging | 13 | 11 | 9 | 6 | 20 | 6 | 8 | 8 | 13 | 13 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 12 | 10 | 9 | 6 | 12 | 6 | 9 | 8 |
| june1_tender | 0 | 0 | 0 | 5 | 2 | 2 | 0 | 1 | 2 | 0 |
| knock | 479 | 499 | 492 | 493 | 513 | 504 | 490 | 477 | 490 | 486 |
| league_incident | 26 | 35 | 31 | 25 | 24 | 27 | 35 | 29 | 26 | 37 |
| league_ruling | 26 | 35 | 31 | 25 | 24 | 27 | 35 | 29 | 26 | 37 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 1 | 1 | 1 | 0 | 1 | 1 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 1 |
| offer_sheet | 0 | 1 | 0 | 0 | 1 | 2 | 2 | 1 | 0 | 0 |
| offer_sheet_matched | 0 | 0 | 0 | 0 | 1 | 2 | 2 | 1 | 0 | 0 |
| out_of_shape | 82 | 88 | 74 | 85 | 97 | 75 | 83 | 84 | 109 | 92 |
| owner_meeting | 12 | 18 | 15 | 23 | 18 | 15 | 20 | 24 | 18 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 30 | 28 | 35 | 32 | 29 | 33 | 28 | 28 | 27 |
| pick_traded | 199 | 178 | 219 | 222 | 176 | 216 | 236 | 256 | 212 | 191 |
| poach | 29 | 20 | 20 | 19 | 13 | 20 | 18 | 22 | 19 | 13 |
| poach_offer | 75 | 45 | 47 | 48 | 37 | 42 | 33 | 41 | 42 | 37 |
| poach_refused | 44 | 24 | 26 | 28 | 24 | 22 | 15 | 19 | 21 | 24 |
| position_change | 0 | 4 | 2 | 2 | 1 | 0 | 2 | 7 | 3 | 4 |
| potential_loss | 54 | 49 | 59 | 53 | 63 | 53 | 62 | 52 | 40 | 56 |
| practice_injury | 96 | 83 | 101 | 72 | 76 | 88 | 73 | 78 | 81 | 80 |
| practice_injury_knock | 52 | 46 | 51 | 69 | 53 | 43 | 50 | 37 | 46 | 34 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 145 | 147 | 144 | 133 | 127 | 127 | 155 | 152 | 153 | 132 |
| protect | 120 | 115 | 113 | 112 | 189 | 126 | 114 | 129 | 128 | 186 |
| ps_promoted | 36 | 15 | 19 | 21 | 20 | 16 | 11 | 16 | 18 | 18 |
| ps_raise | 8 | 9 | 7 | 7 | 4 | 6 | 4 | 3 | 3 | 6 |
| release | 530 | 328 | 356 | 300 | 360 | 349 | 341 | 347 | 371 | 346 |
| release_ps | 201 | 239 | 228 | 225 | 252 | 250 | 239 | 242 | 251 | 278 |
| report_caught | 13 | 11 | 14 | 11 | 14 | 16 | 11 | 8 | 7 | 17 |
| report_reaction | 87 | 100 | 93 | 104 | 86 | 104 | 86 | 105 | 103 | 87 |
| reputation | 9 | 50 | 39 | 10 | 18 | 24 | 19 | 26 | 19 | 12 |
| reserve_did_not_report | 0 | 0 | 1 | 0 | 1 | 1 | 0 | 0 | 1 | 0 |
| reserve_injured_reserve | 282 | 274 | 280 | 273 | 263 | 248 | 308 | 267 | 255 | 270 |
| reserve_nfi | 7 | 3 | 11 | 5 | 2 | 12 | 6 | 10 | 6 | 13 |
| restructure | 9 | 21 | 21 | 5 | 3 | 10 | 29 | 21 | 18 | 30 |
| retire | 43 | 143 | 130 | 106 | 115 | 114 | 123 | 135 | 164 | 152 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 3 | 4 | 9 | 7 | 10 | 11 | 8 | 7 | 5 |
| role_voided | 0 | 1 | 2 | 1 | 3 | 0 | 4 | 3 | 2 | 0 |
| rookie_holdout | 1 | 1 | 0 | 2 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 3 | 6 | 15 | 4 | 14 | 4 | 4 | 9 | 10 |
| schemes_set | 0 | 1 | 1 | 5 | 0 | 3 | 2 | 2 | 2 | 1 |
| scuffle | 0 | 3 | 1 | 3 | 1 | 2 | 5 | 1 | 2 | 0 |
| sign | 214 | 947 | 1167 | 1140 | 1196 | 1220 | 1282 | 1290 | 1267 | 1344 |
| sign_ps | 515 | 518 | 523 | 525 | 524 | 528 | 529 | 538 | 535 | 534 |
| stash_returned | 84 | 102 | 98 | 110 | 102 | 97 | 90 | 109 | 87 | 88 |
| tag | 256 | 233 | 240 | 219 | 224 | 231 | 236 | 229 | 222 | 230 |
| tag_broken | 1 | 1 | 0 | 0 | 0 | 2 | 1 | 3 | 1 | 1 |
| tag_exclusive | 0 | 2 | 3 | 1 | 2 | 3 | 4 | 4 | 3 | 3 |
| tag_extension | 0 | 17 | 13 | 8 | 6 | 8 | 3 | 6 | 3 | 7 |
| tag_franchise | 0 | 23 | 17 | 11 | 15 | 13 | 15 | 15 | 13 | 40 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| talks_walked | 0 | 2 | 3 | 1 | 2 | 2 | 1 | 4 | 3 | 5 |
| team_bonding | 0 | 29 | 32 | 31 | 31 | 32 | 31 | 32 | 32 | 32 |
| tender | 0 | 170 | 207 | 216 | 317 | 279 | 276 | 312 | 329 | 557 |
| three_team_trade | 3 | 3 | 3 | 2 | 0 | 2 | 3 | 3 | 1 | 3 |
| trade | 77 | 59 | 78 | 63 | 59 | 53 | 78 | 101 | 77 | 74 |
| trade_acquire | 130 | 112 | 138 | 110 | 103 | 90 | 136 | 179 | 135 | 134 |
| trade_request | 10 | 14 | 47 | 7 | 12 | 18 | 25 | 17 | 12 | 18 |
| trade_request_public | 2 | 1 | 4 | 1 | 2 | 1 | 5 | 3 | 0 | 3 |
| trade_request_withdrawn | 3 | 11 | 35 | 14 | 8 | 7 | 18 | 18 | 12 | 14 |
| tryout | 1279 | 1266 | 1293 | 1267 | 1253 | 1308 | 1327 | 1252 | 1195 | 1292 |
| tryouts | 450 | 437 | 453 | 453 | 446 | 457 | 457 | 441 | 443 | 458 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 205 | 191 | 197 | 185 | 178 | 191 | 200 | 178 | 175 |
| verbal_agreement | 0 | 10 | 10 | 5 | 4 | 7 | 10 | 6 | 8 | 24 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 109 | 99 | 99 | 136 | 97 | 93 | 77 | 69 | 81 |
| visit_declined | 9 | 38 | 24 | 40 | 34 | 13 | 26 | 22 | 17 | 14 |
| waive | 983 | 1161 | 1404 | 1437 | 1432 | 1455 | 1521 | 1536 | 1533 | 1636 |
| window_expired | 3 | 0 | 3 | 3 | 2 | 0 | 1 | 2 | 3 | 2 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 56 | 0 (0) | 5 | 0 | 7 |
| Boston Freedom | 57 | 0 (0) | 2 | 0 | 3 |
| Philadelphia Founders | 57 | 0 (0) | 2 | 0 | 4 |
| Toronto Voyageurs | 59 | 0 (0) | 5 | 0 | 8 |
| DC Statesmen | 59 | 0 (0) | 5 | 0 | 3 |
| Baltimore Harbormasters | 59 | 0 (0) | 5 | 0 | 6 |
| Pittsburgh Forge | 59 | 0 (0) | 4 | 0 | 7 |
| Cleveland Iron | 62 | 0 (0) | 5 | 0 | 3 |
| Miami Sol | 60 | 0 (0) | 5 | 0 | 6 |
| Atlanta Firebirds | 58 | 0 (0) | 3 | 0 | 5 |
| Carolina Charm | 58 | 0 (0) | 3 | 0 | 4 |
| Nashville Troubadours | 56 | 0 (0) | 1 | 0 | 3 |
| London Swans | 56 | 0 (0) | 6 | 0 | 2 |
| Munich Monks | 56 | 0 (0) | 6 | 0 | 5 |
| Paris Lumière | 58 | 0 (0) | 7 | 0 | 6 |
| Madrid Imperials | 57 | 0 (0) | 2 | 0 | 6 |
| Chicago Blizzard | 58 | 0 (0) | 1 | 0 | 6 |
| Detroit Chrome | 57 | 0 (0) | 3 | 0 | 2 |
| Minneapolis Pines | 59 | 0 (0) | 5 | 0 | 5 |
| Cincinnati Monarchs | 57 | 0 (0) | 3 | 0 | 1 |
| Kansas City Twisters | 59 | 0 (0) | 4 | 1 | 6 |
| St. Louis Archers | 58 | 0 (0) | 3 | 0 | 4 |
| Denver Prospectors | 57 | 0 (0) | 3 | 0 | 5 |
| Las Vegas Neon | 57 | 0 (0) | 1 | 0 | 4 |
| Dallas Wranglers | 57 | 0 (0) | 4 | 0 | 5 |
| Houston Slicks | 57 | 0 (0) | 2 | 0 | 8 |
| New Orleans Bayou | 59 | 0 (0) | 2 | 0 | 2 |
| Mexico City Quetzales | 57 | 0 (0) | 4 | 1 | 4 |
| Los Angeles Comets | 56 | 0 (0) | 6 | 0 | 3 |
| Bay Area Fog | 57 | 0 (0) | 5 | 0 | 7 |
| Seattle Evergreens | 60 | 0 (0) | 7 | 0 | 4 |
| Vancouver Orcas | 55 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 10 2037 | all_league | Maddox Millward | WR |
| Feb 15 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 3 2037 | tag_franchise | Reece Sutton | $59.3M for 2037 |
| Mar 8 2037 | expiring_decision | Mack Eastburn | re-sign: worth his ask ($46.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Clark Keane | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Kelon Barkcombe | re-sign: worth his ask ($27.1M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Marquan Upshaw | re-sign: worth his ask ($4.9M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Lawrence Ruthurst | re-sign: worth his ask ($36.5M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kemarcus Barkworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Desean Branby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | re-sign: worth his ask ($19.9M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Harold Cochran | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jahmal Claywood | re-sign: worth his ask ($2.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jevon Drumland | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Shanmond Dorley | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Delvin Harford | re-sign: worth his ask ($9.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Aaron Epps | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Judd Hayton | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Wyatt Underwood | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | DaLon Kingswood | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jordan Gill | re-sign: worth his ask ($30.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Joe Falton | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Rajuan Ridgeland | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Abel Lawrence | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Harrison Falson | re-sign: worth his ask ($4.3M a year for 1) over the next four seasons |
| Mar 9 2037 | extension | Mack Eastburn | Extension: adds 3 years; new money $173.5M ($41.6M signing bonus) ($57.8M a year) |
| Mar 9 2037 | extension | Kelon Barkcombe | Extension: adds 4 years; new money $107.6M ($14.5M signing bonus) ($26.9M a year) |
| Mar 9 2037 | extension | Marquan Upshaw | Extension: adds 5 years; new money $24.3M ($1.6M signing bonus) ($4.9M a year) |
| Mar 9 2037 | talks_walked | Maddox Millward | 2 lowballs |
| Mar 9 2037 | tender | Wyatt Underwood | first_round: $15732K |
| Mar 9 2037 | tender | Jevon Drumland | first_round: $15732K |
| Mar 9 2037 | tender | Clark Keane | first_round: $15732K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15732K |
| Mar 9 2037 | tender | Desean Branby | erfa: $1890K |
| Mar 9 2037 | tender | Joe Falton | erfa: $1890K |
| Mar 9 2037 | tender | Shanmond Dorley | erfa: $1890K |
| Mar 9 2037 | verbal_agreement | Jim Newworth | agreed terms: $4754K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
