# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 133 | 122 | 109 | 142 | 125 | 124 | 122 | 125 | 94 | 157 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 278 | 280 | 268 | 306 | 282 | 257 | 298 | 302 | 249 | 318 |
| brawl | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 28 | 37 | 38 | 34 | 27 | 31 | 33 | 30 | 30 | 43 |
| camp_injury_knock | 19 | 14 | 22 | 17 | 17 | 12 | 10 | 28 | 17 | 26 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 187 | 217 | 229 | 323 | 288 | 224 | 211 | 283 | 297 | 330 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 763 | 1005 | 1178 | 1231 | 1185 | 1206 | 1163 | 1200 | 1160 | 1272 |
| college_injury | 7 | 3 | 11 | 6 | 2 | 12 | 6 | 12 | 6 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 13 | 15 | 20 | 23 | 20 | 14 | 14 | 16 | 14 |
| conduct_fine | 118 | 113 | 141 | 121 | 129 | 119 | 114 | 135 | 128 | 131 |
| contract_expired | 0 | 411 | 450 | 441 | 480 | 509 | 516 | 504 | 442 | 460 |
| core_extension | 3 | 11 | 5 | 20 | 13 | 7 | 14 | 7 | 7 | 8 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 292 | 292 | 290 | 292 | 290 | 290 | 290 | 293 |
| elevate | 205 | 193 | 196 | 148 | 187 | 189 | 193 | 200 | 208 | 177 |
| escalator | 0 | 0 | 0 | 1 | 4 | 0 | 1 | 0 | 1 | 1 |
| escalator_earned | 0 | 0 | 3 | 5 | 5 | 7 | 5 | 8 | 11 | 8 |
| exit_interview | 84 | 106 | 111 | 109 | 102 | 119 | 108 | 109 | 110 | 103 |
| expiring_decision | 0 | 687 | 767 | 770 | 917 | 880 | 888 | 920 | 866 | 1764 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 17 | 170 | 162 | 169 | 175 | 157 | 112 | 142 | 157 | 307 |
| facility_order | 0 | 21 | 20 | 22 | 19 | 26 | 29 | 26 | 23 | 22 |
| facility_ready | 0 | 21 | 20 | 22 | 19 | 26 | 29 | 26 | 23 | 22 |
| flagrant_fine | 132 | 119 | 111 | 139 | 129 | 133 | 109 | 99 | 132 | 135 |
| front_load | 47 | 70 | 88 | 163 | 124 | 143 | 140 | 102 | 127 | 121 |
| futures | 311 | 318 | 313 | 315 | 315 | 316 | 315 | 315 | 320 | 318 |
| gm_fired | 3 | 3 | 2 | 4 | 5 | 5 | 1 | 3 | 2 | 6 |
| hc_fired | 0 | 2 | 2 | 1 | 1 | 2 | 1 | 0 | 2 | 4 |
| hold_in | 0 | 1 | 5 | 1 | 3 | 4 | 5 | 6 | 5 | 3 |
| holdout | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 1 | 5 | 1 | 4 | 4 | 5 | 6 | 5 | 3 |
| identity | 8 | 20 | 17 | 20 | 23 | 26 | 23 | 27 | 27 | 26 |
| injury | 816 | 814 | 786 | 818 | 787 | 793 | 834 | 818 | 735 | 806 |
| injury_aggravated | 25 | 19 | 19 | 23 | 10 | 10 | 36 | 21 | 18 | 22 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 13 | 13 | 9 | 10 | 6 | 7 | 7 | 8 | 8 |
| june1_tender | 0 | 1 | 3 | 5 | 9 | 10 | 8 | 6 | 9 | 4 |
| knock | 493 | 489 | 474 | 493 | 488 | 522 | 531 | 478 | 491 | 476 |
| league_incident | 26 | 34 | 27 | 26 | 27 | 23 | 30 | 29 | 27 | 43 |
| league_ruling | 26 | 33 | 27 | 26 | 27 | 23 | 30 | 29 | 27 | 43 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 1 | 1 |
| offer_sheet | 0 | 2 | 0 | 0 | 2 | 2 | 1 | 0 | 0 | 0 |
| offer_sheet_matched | 0 | 2 | 0 | 0 | 2 | 1 | 1 | 0 | 0 | 0 |
| out_of_shape | 85 | 81 | 74 | 83 | 93 | 83 | 87 | 97 | 100 | 92 |
| owner_meeting | 14 | 17 | 16 | 20 | 16 | 20 | 16 | 30 | 18 | 25 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 26 | 28 | 27 | 28 | 33 | 30 | 29 | 27 | 27 |
| pick_traded | 265 | 230 | 232 | 227 | 227 | 243 | 219 | 234 | 217 | 277 |
| poach | 10 | 5 | 2 | 3 | 1 | 3 | 2 | 4 | 2 | 2 |
| position_change | 0 | 5 | 1 | 3 | 1 | 0 | 2 | 4 | 3 | 5 |
| potential_loss | 49 | 49 | 53 | 46 | 51 | 54 | 53 | 51 | 44 | 53 |
| practice_injury | 82 | 76 | 77 | 86 | 81 | 86 | 87 | 80 | 104 | 86 |
| practice_injury_knock | 49 | 57 | 51 | 50 | 52 | 52 | 48 | 44 | 48 | 52 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 136 | 119 | 134 | 123 | 131 | 132 | 129 | 127 | 120 | 131 |
| protect | 218 | 160 | 115 | 201 | 164 | 114 | 93 | 160 | 114 | 82 |
| release | 486 | 297 | 292 | 287 | 275 | 231 | 230 | 326 | 287 | 263 |
| release_ps | 61 | 77 | 76 | 85 | 76 | 75 | 84 | 85 | 93 | 88 |
| report_caught | 12 | 12 | 14 | 14 | 11 | 11 | 9 | 12 | 12 | 12 |
| report_reaction | 81 | 100 | 93 | 85 | 73 | 90 | 108 | 98 | 106 | 78 |
| reputation | 5 | 47 | 42 | 10 | 23 | 16 | 12 | 20 | 16 | 19 |
| reserve_did_not_report | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 264 | 262 | 248 | 279 | 266 | 253 | 276 | 267 | 231 | 299 |
| restructure | 8 | 18 | 7 | 6 | 4 | 3 | 17 | 5 | 7 | 8 |
| retire | 23 | 155 | 135 | 136 | 115 | 116 | 131 | 130 | 167 | 157 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 13 | 13 | 10 | 14 | 22 | 17 | 22 | 22 | 19 |
| role_voided | 1 | 1 | 3 | 1 | 6 | 5 | 5 | 5 | 2 | 8 |
| room_extension | 0 | 0 | 0 | 10 | 6 | 7 | 0 | 0 | 3 | 3 |
| scuffle | 0 | 2 | 2 | 3 | 0 | 2 | 0 | 0 | 0 | 1 |
| sign | 147 | 832 | 934 | 1000 | 981 | 960 | 972 | 1052 | 926 | 1037 |
| sign_ps | 518 | 519 | 525 | 526 | 523 | 526 | 530 | 531 | 535 | 539 |
| tag | 250 | 229 | 243 | 228 | 216 | 233 | 223 | 230 | 227 | 216 |
| tag_broken | 0 | 2 | 1 | 2 | 0 | 3 | 0 | 1 | 0 | 1 |
| tag_exclusive | 0 | 2 | 3 | 2 | 1 | 1 | 2 | 2 | 2 | 4 |
| tag_extension | 0 | 14 | 17 | 8 | 5 | 7 | 5 | 5 | 5 | 5 |
| tag_franchise | 0 | 23 | 20 | 12 | 15 | 16 | 15 | 19 | 19 | 29 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| talks_walked | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 3 |
| team_bonding | 0 | 31 | 32 | 32 | 32 | 32 | 32 | 32 | 31 | 32 |
| tender | 0 | 161 | 202 | 222 | 310 | 258 | 288 | 305 | 297 | 564 |
| trade | 96 | 66 | 71 | 65 | 68 | 62 | 63 | 63 | 56 | 96 |
| trade_acquire | 150 | 102 | 123 | 107 | 113 | 99 | 90 | 101 | 84 | 155 |
| trade_request | 5 | 10 | 25 | 29 | 15 | 26 | 16 | 22 | 17 | 8 |
| trade_request_withdrawn | 1 | 7 | 15 | 27 | 18 | 17 | 20 | 20 | 11 | 13 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 200 | 193 | 194 | 178 | 179 | 170 | 189 | 174 | 179 |
| verbal_agreement | 0 | 8 | 9 | 5 | 11 | 11 | 10 | 9 | 4 | 16 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 950 | 1222 | 1407 | 1554 | 1473 | 1430 | 1374 | 1483 | 1457 | 1602 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 62 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 7 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 4 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 3 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 8 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 6 |
| Carolina Charm | 63 | 0 (0) | 6 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 0 | 0 | 4 |
| London Swans | 63 | 0 (0) | 5 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 6 | 0 | 6 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 3 | 0 | 8 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 8 |
| Detroit Chrome | 62 | 0 (0) | 4 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 11 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 1 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 8 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 6 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 5 |
| Bay Area Fog | 63 | 0 (0) | 6 | 0 | 7 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 10 2037 | all_league | Gerardo Rosales | S |
| Feb 15 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 3 2037 | tag_franchise | Daonte Pencombe | $116.M for 2037 |
| Mar 8 2037 | expiring_decision | Jaandre Penley | re-sign: worth his ask ($32.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Aisea Hopkins | re-sign: worth his ask ($2.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jett Elmfield | re-sign: worth his ask ($38.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Armand Hazelby | re-sign: worth his ask ($11.4M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Blake Belcombe | re-sign: worth his ask ($11.5M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Marrick Caldmont | re-sign: worth his ask ($1.8M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Termarcus Clay | re-sign: worth his ask ($7.5M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Iosefa Highford | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Adonis Selstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jarvis Kelridge | re-sign: worth his ask ($8.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Nalu Fener | re-sign: worth his ask ($23.7M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Adam Ballard | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Billy Penwell | re-sign: worth his ask ($10.0M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kamari Burridge | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Najee Hollfield | re-sign: worth his ask ($1.7M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Isaac Clayfield | re-sign: worth his ask ($21.9M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | re-sign: worth his ask ($15.1M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Noel Shelwood | re-sign: worth his ask ($3.5M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Steven Midbrook | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Ravaun Baxter | re-sign: worth his ask ($12.6M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Vernon Crosscott | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Lachlan Camford | re-sign: worth his ask ($3.8M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kenron Brookton | re-sign: worth his ask ($2.5M a year for 2) over the next four seasons |
| Mar 9 2037 | extension | Armand Hazelby | Extension: adds 2 years; new money $24.5M ($3.3M signing bonus) ($12.3M a year) |
| Mar 9 2037 | extension | Blake Belcombe | Extension: adds 2 years; new money $22.5M ($0.8M signing bonus) ($11.2M a year) |
| Mar 9 2037 | extension | Marrick Caldmont | Extension: adds 2 years; new money $3.5M ($0.1M signing bonus) ($1.8M a year) |
| Mar 9 2037 | extension | Najee Hollfield | Extension: adds 2 years; new money $3.5M ($0.2M signing bonus) ($1.8M a year) |
| Mar 9 2037 | extension | Duke Fenlow | Extension: adds 3 years; new money $43.7M ($2.8M signing bonus) ($14.6M a year) |
| Mar 9 2037 | extension | Noel Shelwood | Extension: adds 4 years; new money $15.1M ($0.5M signing bonus) ($3.8M a year) |
| Mar 9 2037 | extension | Lachlan Camford | Extension: adds 6 years; new money $23.6M ($1.5M signing bonus) ($3.9M a year) |
| Mar 9 2037 | tender | Kamari Burridge | erfa: $2135K |
| Mar 9 2037 | tender | Adam Ballard | first_round: $15711K |
| Mar 9 2037 | tender | Iosefa Highford | first_round: $15711K |
| Mar 9 2037 | tender | Adonis Selstone | erfa: $1885K |
| Mar 9 2037 | tender | Steven Midbrook | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
