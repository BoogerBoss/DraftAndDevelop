# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 121 | 146 | 120 | 130 | 114 | 118 | 114 | 131 | 110 | 138 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 269 | 278 | 277 | 292 | 265 | 274 | 280 | 307 | 249 | 285 |
| brawl | 0 | 2 | 1 | 6 | 0 | 1 | 0 | 0 | 0 | 0 |
| camp_injury | 32 | 33 | 38 | 35 | 26 | 30 | 33 | 34 | 29 | 44 |
| camp_injury_knock | 15 | 17 | 22 | 17 | 18 | 13 | 12 | 24 | 18 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 183 | 243 | 224 | 325 | 432 | 248 | 281 | 277 | 374 | 298 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 749 | 997 | 1175 | 1262 | 1196 | 1188 | 1161 | 1232 | 1231 | 1392 |
| college_injury | 7 | 3 | 10 | 7 | 2 | 12 | 6 | 13 | 8 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 31 | 27 | 32 | 32 |
| concussion_effects | 7 | 13 | 10 | 14 | 13 | 13 | 12 | 18 | 7 | 20 |
| conduct_fine | 116 | 136 | 141 | 118 | 121 | 119 | 120 | 134 | 133 | 134 |
| contract_expired | 0 | 410 | 422 | 462 | 500 | 497 | 506 | 502 | 501 | 484 |
| core_extension | 5 | 8 | 6 | 21 | 16 | 7 | 6 | 9 | 6 | 9 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 292 | 294 | 292 | 295 | 298 | 295 | 295 | 294 |
| elevate | 190 | 193 | 201 | 170 | 168 | 184 | 197 | 198 | 221 | 230 |
| escalator | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 1 | 0 | 1 |
| escalator_earned | 0 | 0 | 3 | 8 | 10 | 9 | 10 | 10 | 8 | 5 |
| exit_interview | 78 | 111 | 107 | 104 | 112 | 111 | 125 | 102 | 102 | 112 |
| expiring_decision | 0 | 673 | 761 | 766 | 900 | 835 | 894 | 937 | 910 | 1750 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 19 | 153 | 169 | 154 | 177 | 135 | 133 | 173 | 139 | 273 |
| facility_order | 0 | 21 | 18 | 24 | 21 | 25 | 30 | 28 | 23 | 23 |
| facility_ready | 0 | 21 | 18 | 24 | 21 | 25 | 30 | 28 | 23 | 23 |
| flagrant_fine | 132 | 125 | 112 | 140 | 130 | 132 | 113 | 99 | 127 | 133 |
| front_load | 45 | 79 | 123 | 178 | 155 | 139 | 140 | 150 | 110 | 110 |
| futures | 315 | 317 | 316 | 315 | 311 | 316 | 318 | 318 | 318 | 312 |
| gm_fired | 4 | 4 | 4 | 3 | 3 | 3 | 7 | 6 | 3 | 4 |
| hc_fired | 0 | 3 | 2 | 1 | 1 | 3 | 3 | 4 | 2 | 2 |
| hold_in | 0 | 3 | 2 | 2 | 8 | 2 | 4 | 7 | 1 | 1 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 3 | 2 | 2 | 9 | 2 | 4 | 7 | 1 | 1 |
| identity | 12 | 22 | 21 | 26 | 31 | 29 | 26 | 28 | 25 | 28 |
| injury | 810 | 830 | 778 | 831 | 791 | 791 | 830 | 836 | 750 | 803 |
| injury_aggravated | 15 | 21 | 18 | 21 | 17 | 17 | 24 | 19 | 13 | 25 |
| joint_injury_knock | 0 | 1 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 13 | 12 | 9 | 6 | 8 | 7 | 12 | 8 |
| june1_tender | 0 | 0 | 1 | 4 | 7 | 9 | 9 | 3 | 4 | 3 |
| knock | 499 | 481 | 489 | 474 | 494 | 505 | 526 | 470 | 476 | 476 |
| league_incident | 30 | 30 | 31 | 28 | 30 | 24 | 28 | 24 | 25 | 39 |
| league_ruling | 30 | 30 | 31 | 28 | 30 | 24 | 28 | 24 | 25 | 39 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 1 | 0 | 0 | 2 | 2 | 1 | 0 | 0 | 0 |
| negotiation | 0 | 0 | 1 | 0 | 1 | 2 | 0 | 0 | 0 | 2 |
| offer_sheet | 0 | 0 | 1 | 1 | 0 | 2 | 2 | 1 | 2 | 0 |
| offer_sheet_matched | 0 | 0 | 1 | 1 | 0 | 2 | 2 | 1 | 2 | 0 |
| out_of_shape | 81 | 70 | 67 | 87 | 91 | 86 | 87 | 97 | 99 | 86 |
| owner_meeting | 14 | 18 | 19 | 13 | 21 | 26 | 33 | 18 | 15 | 30 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 29 | 27 | 33 | 29 | 35 | 30 | 29 | 34 | 26 |
| pick_traded | 291 | 242 | 213 | 218 | 189 | 223 | 251 | 207 | 224 | 189 |
| poach | 9 | 0 | 2 | 1 | 2 | 4 | 2 | 2 | 2 | 1 |
| position_change | 0 | 4 | 3 | 3 | 0 | 0 | 2 | 5 | 2 | 4 |
| potential_loss | 41 | 49 | 56 | 48 | 45 | 60 | 50 | 50 | 45 | 51 |
| practice_injury | 90 | 82 | 81 | 81 | 63 | 103 | 83 | 88 | 67 | 94 |
| practice_injury_knock | 50 | 54 | 68 | 40 | 49 | 61 | 59 | 55 | 48 | 65 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 128 | 142 | 129 | 123 | 157 | 116 | 129 | 123 | 121 | 149 |
| protect | 121 | 88 | 77 | 118 | 205 | 118 | 105 | 172 | 140 | 121 |
| release | 486 | 322 | 333 | 366 | 279 | 224 | 225 | 229 | 275 | 297 |
| release_ps | 66 | 61 | 76 | 82 | 53 | 90 | 77 | 88 | 91 | 79 |
| report_caught | 13 | 9 | 10 | 10 | 13 | 15 | 8 | 14 | 11 | 18 |
| report_reaction | 104 | 95 | 86 | 88 | 84 | 81 | 84 | 85 | 82 | 93 |
| reputation | 8 | 40 | 45 | 14 | 19 | 22 | 16 | 20 | 17 | 12 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 256 | 265 | 259 | 275 | 250 | 257 | 257 | 284 | 236 | 263 |
| restructure | 6 | 8 | 3 | 7 | 9 | 23 | 17 | 14 | 19 | 3 |
| retire | 18 | 150 | 156 | 128 | 131 | 109 | 142 | 131 | 182 | 140 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 12 | 14 | 13 | 14 | 22 | 18 | 20 | 18 | 16 |
| role_voided | 0 | 2 | 6 | 4 | 4 | 4 | 4 | 3 | 2 | 0 |
| room_extension | 0 | 0 | 5 | 12 | 7 | 7 | 8 | 11 | 6 | 2 |
| scuffle | 0 | 5 | 2 | 3 | 0 | 6 | 3 | 0 | 1 | 1 |
| sign | 145 | 804 | 982 | 1123 | 984 | 954 | 936 | 1009 | 1024 | 1203 |
| sign_ps | 518 | 520 | 523 | 521 | 523 | 526 | 526 | 531 | 532 | 541 |
| tag | 252 | 240 | 222 | 224 | 218 | 215 | 237 | 227 | 232 | 232 |
| tag_broken | 0 | 0 | 0 | 1 | 0 | 2 | 2 | 0 | 1 | 1 |
| tag_exclusive | 0 | 2 | 3 | 3 | 2 | 3 | 2 | 2 | 2 | 5 |
| tag_extension | 0 | 15 | 10 | 6 | 9 | 8 | 5 | 7 | 6 | 5 |
| tag_franchise | 0 | 22 | 17 | 14 | 17 | 20 | 18 | 19 | 19 | 34 |
| tag_transition | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| talks_walked | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 1 | 1 |
| team_bonding | 0 | 31 | 31 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| tender | 0 | 161 | 215 | 203 | 280 | 249 | 290 | 314 | 308 | 524 |
| trade | 114 | 68 | 58 | 54 | 44 | 59 | 84 | 62 | 74 | 41 |
| trade_acquire | 182 | 103 | 94 | 89 | 65 | 104 | 148 | 103 | 114 | 73 |
| trade_request | 7 | 22 | 10 | 17 | 13 | 16 | 39 | 15 | 21 | 18 |
| trade_request_withdrawn | 3 | 10 | 16 | 12 | 12 | 17 | 20 | 24 | 16 | 15 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 195 | 200 | 187 | 168 | 176 | 162 | 187 | 189 | 192 |
| verbal_agreement | 0 | 7 | 8 | 3 | 11 | 9 | 5 | 4 | 6 | 16 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 16 | 100 | 77 | 91 | 109 | 89 | 74 | 87 | 58 | 74 |
| visit_declined | 10 | 45 | 19 | 36 | 26 | 23 | 23 | 28 | 9 | 14 |
| waive | 932 | 1240 | 1399 | 1587 | 1628 | 1436 | 1442 | 1509 | 1605 | 1690 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 3 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 3 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 8 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 5 |
| Carolina Charm | 55 | 0 (0) | 5 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 3 |
| London Swans | 63 | 0 (0) | 3 | 0 | 6 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 7 |
| Paris Lumière | 63 | 0 (0) | 10 | 0 | 7 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 8 |
| Chicago Blizzard | 63 | 0 (0) | 0 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 2 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 4 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 2 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 0 |
| Dallas Wranglers | 63 | 0 (0) | 4 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 2 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 5 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 3 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Fabian Birchworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Trerell Lindden | re-sign: worth his ask ($25.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Hayden Norings | re-sign: worth his ask ($10.8M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Reece Bridgestone | re-sign: worth his ask ($52.8M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kemond Wynberg | re-sign: worth his ask ($42.5M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | re-sign: worth his ask ($14.8M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jamie Foxland | re-sign: worth his ask ($11.5M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Wade Edson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jamarcus Atherham | re-sign: worth his ask ($12.5M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Bryant Sherden | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Lincoln Gibbs | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Marmari Presard | re-sign: worth his ask ($2.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Omar Crancott | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinlen Belson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | DaVaun Athermont | re-sign: worth his ask ($4.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Julius Irwin | re-sign: worth his ask ($11.0M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Ben Edhurst | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Dararius Belworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayjuan Branfield | re-sign: worth his ask ($5.9M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Olu Hayson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Arthur Shawworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Drake Stockson | re-sign: worth his ask ($3.5M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tremayne Hartham | re-sign: worth his ask ($2.4M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Sione Norland | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Randall Elmwick | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | Raron Saxland | Extension: adds 4 years; new money $217.0M ($72.9M signing bonus) ($54.3M a year) |
| Mar 9 2037 | extension | Alfred Redbrook | Extension: adds 3 years; new money $77.7M ($18.7M signing bonus) ($25.9M a year) |
| Mar 9 2037 | extension | Danny Okafor | Extension: adds 6 years; new money $20.9M ($1.9M signing bonus) ($3.5M a year) |
| Mar 9 2037 | extension | Trerell Lindden | Extension: adds 2 years; new money $48.2M ($16.2M signing bonus) ($24.1M a year) |
| Mar 9 2037 | extension | Hayden Norings | Extension: adds 3 years; new money $31.2M ($1.6M signing bonus) ($10.4M a year) |
| Mar 9 2037 | extension | Duke Fenlow | Extension: adds 3 years; new money $43.5M ($3.9M signing bonus) ($14.5M a year) |
| Mar 9 2037 | extension | Jamie Foxland | Extension: adds 2 years; new money $23.0M ($1.2M signing bonus) ($11.5M a year) |
| Mar 9 2037 | extension | DaVaun Athermont | Extension: adds 3 years; new money $12.4M ($0.4M signing bonus) ($4.1M a year) |
| Mar 9 2037 | tender | Wade Edson | right_of_first_refusal: $6887K |
| Mar 9 2037 | tender | Dararius Belworth | erfa: $2140K |
| Mar 9 2037 | tender | Fabian Birchworth | original_round: $7132K |
| Mar 9 2037 | tender | Quinlen Belson | erfa: $2140K |
| Mar 9 2037 | tender | Ben Edhurst | right_of_first_refusal: $6887K |
| Mar 9 2037 | tender | Olu Hayson | erfa: $2140K |
| Mar 9 2037 | tender | Arthur Shawworth | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
