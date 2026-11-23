# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 128 | 142 | 110 | 137 | 105 | 129 | 134 | 131 | 132 | 132 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 273 | 295 | 273 | 271 | 258 | 278 | 289 | 300 | 273 | 286 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 1 |
| camp_injury | 30 | 34 | 37 | 36 | 25 | 30 | 31 | 34 | 30 | 42 |
| camp_injury_knock | 17 | 16 | 23 | 15 | 20 | 13 | 12 | 24 | 17 | 28 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 169 | 171 | 215 | 233 | 237 | 260 | 236 | 258 | 273 | 255 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 797 | 1030 | 1171 | 1182 | 1160 | 1279 | 1302 | 1189 | 1239 | 1264 |
| college_injury | 7 | 3 | 11 | 6 | 2 | 11 | 6 | 10 | 7 | 12 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 14 | 14 | 13 | 14 | 12 | 20 | 24 | 13 | 16 |
| conduct_fine | 125 | 125 | 127 | 125 | 105 | 112 | 110 | 131 | 147 | 134 |
| contract_expired | 0 | 403 | 393 | 358 | 385 | 400 | 406 | 372 | 354 | 325 |
| core_extension | 5 | 6 | 4 | 20 | 14 | 5 | 8 | 5 | 4 | 9 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 293 | 293 | 293 | 292 | 298 | 294 | 297 | 295 |
| elevate | 196 | 199 | 235 | 172 | 186 | 214 | 204 | 207 | 185 | 213 |
| escalator | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 1 | 2 |
| exit_interview | 87 | 96 | 98 | 87 | 91 | 99 | 104 | 94 | 91 | 95 |
| expiring_decision | 0 | 707 | 743 | 647 | 759 | 744 | 793 | 783 | 795 | 1486 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 17 | 205 | 212 | 159 | 201 | 169 | 175 | 181 | 183 | 360 |
| facility_order | 0 | 21 | 20 | 20 | 20 | 26 | 27 | 27 | 25 | 24 |
| facility_ready | 0 | 21 | 20 | 20 | 20 | 26 | 27 | 27 | 25 | 24 |
| flagrant_fine | 132 | 119 | 116 | 137 | 126 | 133 | 113 | 102 | 132 | 131 |
| front_load | 43 | 39 | 67 | 135 | 70 | 61 | 79 | 62 | 80 | 82 |
| futures | 318 | 316 | 316 | 318 | 320 | 313 | 315 | 320 | 311 | 320 |
| gm_fired | 2 | 4 | 2 | 3 | 5 | 7 | 4 | 4 | 3 | 4 |
| hc_fired | 0 | 3 | 2 | 1 | 3 | 3 | 1 | 3 | 3 | 2 |
| hold_in | 0 | 3 | 1 | 1 | 5 | 0 | 3 | 7 | 3 | 2 |
| holdout_over | 0 | 3 | 1 | 1 | 5 | 0 | 3 | 7 | 3 | 2 |
| identity | 7 | 17 | 21 | 24 | 25 | 31 | 30 | 30 | 31 | 29 |
| injury | 830 | 822 | 779 | 830 | 775 | 785 | 824 | 837 | 752 | 774 |
| injury_aggravated | 20 | 19 | 20 | 26 | 18 | 14 | 21 | 23 | 14 | 26 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_injury_knock | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 13 | 11 | 10 | 6 | 6 | 7 | 11 | 10 |
| june1_tender | 0 | 0 | 1 | 4 | 5 | 3 | 5 | 4 | 7 | 4 |
| knock | 479 | 472 | 488 | 490 | 494 | 524 | 526 | 465 | 481 | 492 |
| league_incident | 27 | 31 | 32 | 27 | 26 | 18 | 36 | 27 | 24 | 41 |
| league_ruling | 27 | 31 | 32 | 27 | 26 | 18 | 36 | 27 | 24 | 41 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 1 |
| offer_sheet | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 1 | 2 | 0 |
| offer_sheet_matched | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 1 | 2 | 0 |
| out_of_shape | 87 | 90 | 72 | 93 | 86 | 86 | 91 | 98 | 99 | 85 |
| owner_meeting | 12 | 21 | 17 | 17 | 20 | 26 | 16 | 19 | 21 | 25 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 26 | 29 | 33 | 30 | 34 | 29 | 30 | 25 | 23 |
| pick_traded | 265 | 246 | 199 | 194 | 215 | 226 | 201 | 215 | 205 | 207 |
| poach | 7 | 3 | 5 | 5 | 2 | 4 | 3 | 4 | 2 | 1 |
| position_change | 0 | 4 | 3 | 4 | 2 | 0 | 3 | 4 | 3 | 6 |
| potential_loss | 46 | 49 | 64 | 42 | 47 | 56 | 55 | 54 | 49 | 50 |
| practice_injury | 83 | 77 | 87 | 71 | 75 | 87 | 80 | 101 | 72 | 84 |
| practice_injury_knock | 57 | 57 | 50 | 50 | 50 | 57 | 64 | 42 | 66 | 51 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 126 | 128 | 132 | 127 | 104 | 124 | 130 | 126 | 139 | 119 |
| protect | 196 | 190 | 170 | 176 | 179 | 229 | 161 | 168 | 107 | 141 |
| release | 479 | 324 | 284 | 317 | 318 | 272 | 271 | 340 | 335 | 371 |
| release_ps | 66 | 70 | 73 | 72 | 101 | 87 | 82 | 84 | 85 | 98 |
| report_caught | 15 | 8 | 13 | 12 | 13 | 11 | 11 | 9 | 8 | 17 |
| report_reaction | 93 | 70 | 102 | 85 | 79 | 97 | 93 | 80 | 88 | 81 |
| reputation | 7 | 43 | 34 | 15 | 11 | 20 | 15 | 9 | 15 | 12 |
| reserve_injured_reserve | 259 | 280 | 251 | 253 | 244 | 263 | 276 | 282 | 260 | 259 |
| restructure | 19 | 23 | 20 | 7 | 11 | 14 | 12 | 15 | 4 | 14 |
| retire | 20 | 154 | 155 | 132 | 121 | 98 | 137 | 138 | 166 | 169 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 0 | 0 |
| scuffle | 0 | 5 | 2 | 2 | 1 | 0 | 0 | 4 | 1 | 2 |
| sign | 186 | 855 | 884 | 861 | 957 | 964 | 1035 | 947 | 926 | 1032 |
| sign_ps | 517 | 517 | 526 | 522 | 527 | 528 | 530 | 534 | 537 | 538 |
| tag | 254 | 229 | 229 | 216 | 217 | 229 | 235 | 226 | 222 | 227 |
| tag_broken | 0 | 1 | 0 | 1 | 0 | 1 | 1 | 0 | 0 | 0 |
| tag_exclusive | 0 | 2 | 1 | 2 | 2 | 1 | 2 | 0 | 2 | 1 |
| tag_extension | 0 | 16 | 15 | 8 | 10 | 7 | 8 | 7 | 9 | 7 |
| tag_franchise | 0 | 25 | 21 | 13 | 18 | 17 | 17 | 17 | 16 | 36 |
| talks_walked | 1 | 1 | 1 | 2 | 1 | 0 | 0 | 0 | 2 | 1 |
| team_bonding | 0 | 32 | 31 | 31 | 30 | 32 | 31 | 32 | 31 | 31 |
| tender | 0 | 145 | 182 | 174 | 209 | 204 | 247 | 259 | 286 | 469 |
| trade | 93 | 81 | 39 | 45 | 57 | 66 | 55 | 55 | 53 | 65 |
| trade_acquire | 142 | 124 | 62 | 71 | 93 | 104 | 94 | 90 | 83 | 99 |
| trade_request | 8 | 12 | 10 | 7 | 5 | 17 | 18 | 12 | 9 | 16 |
| trade_request_withdrawn | 6 | 6 | 8 | 8 | 3 | 10 | 14 | 13 | 6 | 18 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 207 | 184 | 194 | 183 | 179 | 185 | 194 | 190 | 185 |
| verbal_agreement | 0 | 10 | 9 | 17 | 9 | 13 | 12 | 12 | 9 | 25 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 966 | 1201 | 1386 | 1415 | 1397 | 1539 | 1538 | 1447 | 1512 | 1519 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 6 | 0 | 2 |
| Toronto Voyageurs | 63 | 0 (0) | 0 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 4 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 6 |
| Atlanta Firebirds | 63 | 0 (0) | 6 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 7 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 2 |
| London Swans | 63 | 0 (0) | 3 | 0 | 5 |
| Munich Monks | 63 | 0 (0) | 8 | 0 | 7 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 3 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 1 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 4 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 1 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 1 | 0 | 5 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 8 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 1 2037 | expiring_reminder |  | 29 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 3 2037 | tag_franchise | Ira Crane | $131.M for 2037 |
| Mar 8 2037 | expiring_decision | Benjamin Southcombe | re-sign: worth his ask ($72.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Danny Okafor | re-sign: worth his ask ($3.6M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Stephen Clayman | re-sign: worth his ask ($6.8M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tristan Deanlow | re-sign: worth his ask ($2.6M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Lamarr Wenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Zavier Ibarra | re-sign: worth his ask ($6.0M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Delvin Harford | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Gilbert Everby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinmari Northland | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Marandre Saxridge | re-sign: worth his ask ($6.3M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Davante Silverbrook | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Keron Holden | re-sign: worth his ask ($12.6M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Corey Dunmont | re-sign: worth his ask ($15.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jauan Wallow | re-sign: worth his ask ($13.0M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Monroe Millham | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Termond Silverwell | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Desean Branby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Dale Darard | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Quinlen Belson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Solomon Gladland | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darmarcus Redcott | re-sign: worth his ask ($7.2M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Rex Rutings | re-sign: worth his ask ($2.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayjuan Branfield | re-sign: worth his ask ($5.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Maurice Bradburn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Chandler Shawward | re-sign: worth his ask ($4.3M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Bodie Crossham | re-sign: worth his ask ($8.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Marsean Dalbrook | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Wesley Cliffman | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Dashawn Bridgeard | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | Stephen Clayman | Extension: adds 6 years; new money $42.0M ($3.4M signing bonus) ($7.0M a year) |
| Mar 9 2037 | extension | Jayjuan Branfield | Extension: adds 3 years; new money $14.3M ($1.1M signing bonus) ($4.8M a year) |
| Mar 9 2037 | tender | Monroe Millham | original_round: $7146K |
| Mar 9 2037 | tender | Quinlen Belson | erfa: $2270K |
| Mar 9 2037 | tender | Davante Silverbrook | erfa: $2270K |
| Mar 9 2037 | tender | Solomon Gladland | erfa: $2145K |
| Mar 9 2037 | tender | Dale Darard | erfa: $1890K |
| Mar 9 2037 | tender | Desean Branby | erfa: $2020K |
| Mar 9 2037 | tender | Termond Silverwell | erfa: $2020K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
