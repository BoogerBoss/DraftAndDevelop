# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 139 | 127 | 120 | 131 | 124 | 124 | 127 | 138 | 111 | 149 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 280 | 280 | 304 | 285 | 269 | 260 | 285 | 296 | 248 | 313 |
| brawl | 0 | 2 | 1 | 2 | 1 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 28 | 36 | 38 | 35 | 24 | 33 | 35 | 36 | 29 | 46 |
| camp_injury_knock | 19 | 14 | 21 | 16 | 20 | 10 | 9 | 22 | 18 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 2 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 182 | 205 | 230 | 284 | 299 | 341 | 308 | 284 | 319 | 302 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 798 | 1005 | 1165 | 1217 | 1244 | 1201 | 1143 | 1181 | 1151 | 1233 |
| college_injury | 7 | 3 | 11 | 5 | 2 | 12 | 7 | 13 | 7 | 12 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 10 | 10 | 9 | 16 | 17 | 17 | 18 | 13 | 15 |
| conduct_fine | 111 | 127 | 133 | 115 | 127 | 125 | 120 | 141 | 144 | 138 |
| contract_expired | 0 | 408 | 474 | 457 | 477 | 491 | 551 | 507 | 504 | 461 |
| core_extension | 3 | 7 | 3 | 17 | 16 | 6 | 11 | 7 | 5 | 7 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 291 | 290 | 292 | 291 | 296 | 293 | 292 |
| elevate | 181 | 216 | 209 | 164 | 193 | 175 | 182 | 180 | 181 | 200 |
| escalator | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 0 | 0 | 1 |
| exit_interview | 79 | 89 | 95 | 93 | 92 | 95 | 92 | 99 | 94 | 96 |
| expiring_decision | 0 | 681 | 785 | 813 | 903 | 883 | 915 | 933 | 928 | 1714 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 19 | 167 | 143 | 169 | 180 | 166 | 136 | 164 | 156 | 284 |
| facility_order | 0 | 21 | 22 | 21 | 22 | 25 | 27 | 26 | 21 | 23 |
| facility_ready | 0 | 21 | 22 | 21 | 22 | 25 | 27 | 26 | 21 | 23 |
| flagrant_fine | 132 | 117 | 109 | 137 | 128 | 133 | 110 | 101 | 131 | 136 |
| front_load | 40 | 67 | 121 | 141 | 105 | 113 | 148 | 145 | 109 | 161 |
| futures | 318 | 317 | 308 | 318 | 319 | 318 | 320 | 315 | 319 | 317 |
| gm_fired | 3 | 3 | 4 | 3 | 2 | 2 | 5 | 6 | 6 | 4 |
| hc_fired | 0 | 2 | 3 | 1 | 2 | 2 | 3 | 5 | 3 | 2 |
| hold_in | 0 | 4 | 1 | 2 | 5 | 7 | 3 | 2 | 5 | 3 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 2 | 0 | 0 | 0 |
| holdout_over | 0 | 4 | 1 | 2 | 6 | 7 | 5 | 2 | 5 | 3 |
| identity | 11 | 23 | 20 | 22 | 26 | 26 | 29 | 25 | 27 | 30 |
| injury | 810 | 830 | 788 | 834 | 788 | 802 | 821 | 829 | 740 | 796 |
| injury_aggravated | 20 | 16 | 18 | 25 | 14 | 13 | 24 | 18 | 14 | 17 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 11 | 10 | 10 | 5 | 6 | 6 | 11 | 11 |
| june1_tender | 0 | 0 | 2 | 9 | 8 | 2 | 10 | 11 | 9 | 2 |
| knock | 499 | 477 | 479 | 491 | 479 | 516 | 519 | 478 | 489 | 484 |
| league_incident | 29 | 31 | 28 | 26 | 28 | 28 | 34 | 27 | 24 | 42 |
| league_ruling | 29 | 31 | 28 | 26 | 28 | 28 | 34 | 27 | 24 | 42 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 0 | 0 | 0 | 2 | 1 | 1 | 1 | 0 | 0 |
| offer_sheet | 0 | 1 | 0 | 1 | 2 | 1 | 0 | 1 | 0 | 1 |
| offer_sheet_matched | 0 | 1 | 0 | 1 | 2 | 1 | 0 | 1 | 0 | 0 |
| out_of_shape | 85 | 87 | 73 | 79 | 94 | 64 | 79 | 94 | 101 | 82 |
| owner_meeting | 12 | 20 | 20 | 13 | 7 | 25 | 28 | 21 | 15 | 22 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 31 | 27 | 29 | 32 | 29 | 30 | 29 | 30 | 24 |
| pick_traded | 270 | 221 | 214 | 238 | 229 | 223 | 221 | 251 | 219 | 240 |
| poach | 10 | 2 | 2 | 2 | 6 | 3 | 4 | 2 | 3 | 7 |
| position_change | 0 | 4 | 1 | 3 | 4 | 1 | 2 | 6 | 3 | 4 |
| potential_loss | 38 | 51 | 68 | 54 | 47 | 55 | 48 | 52 | 40 | 55 |
| practice_injury | 80 | 87 | 83 | 96 | 85 | 86 | 86 | 92 | 83 | 90 |
| practice_injury_knock | 53 | 43 | 50 | 51 | 47 | 58 | 49 | 40 | 57 | 61 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 121 | 139 | 142 | 127 | 110 | 114 | 107 | 128 | 111 | 123 |
| protect | 183 | 174 | 220 | 110 | 207 | 81 | 151 | 122 | 124 | 123 |
| release | 495 | 326 | 300 | 241 | 262 | 285 | 234 | 234 | 269 | 304 |
| release_ps | 68 | 64 | 72 | 78 | 88 | 90 | 95 | 84 | 102 | 88 |
| report_caught | 12 | 20 | 10 | 17 | 15 | 10 | 11 | 13 | 14 | 14 |
| report_reaction | 88 | 100 | 84 | 91 | 83 | 89 | 99 | 79 | 85 | 80 |
| reputation | 6 | 49 | 40 | 10 | 19 | 17 | 20 | 26 | 19 | 17 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 2 | 0 | 0 | 0 |
| reserve_injured_reserve | 263 | 263 | 282 | 264 | 260 | 250 | 263 | 285 | 227 | 290 |
| restructure | 21 | 10 | 8 | 12 | 22 | 4 | 21 | 12 | 15 | 17 |
| retire | 27 | 153 | 175 | 128 | 101 | 110 | 139 | 136 | 190 | 139 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 4 | 7 | 3 | 8 | 11 | 5 | 3 | 10 |
| scuffle | 0 | 4 | 2 | 0 | 1 | 0 | 0 | 0 | 2 | 4 |
| sign | 198 | 841 | 990 | 926 | 1033 | 1004 | 992 | 970 | 945 | 1067 |
| sign_ps | 517 | 522 | 524 | 525 | 523 | 525 | 526 | 529 | 535 | 535 |
| tag | 249 | 226 | 224 | 219 | 223 | 221 | 211 | 221 | 228 | 230 |
| tag_broken | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 2 | 2 | 0 |
| tag_exclusive | 0 | 1 | 2 | 3 | 2 | 0 | 4 | 3 | 2 | 6 |
| tag_extension | 0 | 14 | 17 | 8 | 10 | 7 | 4 | 3 | 9 | 5 |
| tag_franchise | 0 | 24 | 20 | 13 | 17 | 20 | 15 | 13 | 16 | 21 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 |
| talks_walked | 1 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| team_bonding | 0 | 31 | 32 | 32 | 31 | 32 | 31 | 32 | 32 | 32 |
| tender | 0 | 159 | 218 | 246 | 303 | 281 | 276 | 307 | 310 | 540 |
| trade | 98 | 63 | 59 | 76 | 68 | 61 | 74 | 82 | 63 | 65 |
| trade_acquire | 154 | 99 | 99 | 129 | 109 | 90 | 122 | 139 | 97 | 109 |
| trade_request | 4 | 10 | 11 | 8 | 12 | 12 | 8 | 17 | 18 | 19 |
| trade_request_withdrawn | 0 | 5 | 9 | 9 | 8 | 10 | 12 | 9 | 10 | 25 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 203 | 189 | 172 | 177 | 183 | 168 | 169 | 168 | 189 |
| verbal_agreement | 0 | 8 | 8 | 7 | 10 | 9 | 3 | 8 | 8 | 17 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 980 | 1210 | 1395 | 1501 | 1543 | 1542 | 1451 | 1465 | 1470 | 1535 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 1 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 5 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 4 | 0 | 8 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 6 | 0 | 8 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 7 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 1 |
| Miami Sol | 61 | 0 (0) | 5 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 4 |
| London Swans | 63 | 0 (0) | 6 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 8 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 4 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 7 |
| Chicago Blizzard | 63 | 0 (0) | 3 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 6 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 10 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 5 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 6 |
| Las Vegas Neon | 63 | 0 (0) | 1 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 7 | 0 | 3 |
| Houston Slicks | 62 | 0 (0) | 5 | 0 | 7 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 2 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 5 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 3 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | re-sign: worth his ask ($19.6M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jermaine Dunton | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Danny Okafor | re-sign: worth his ask ($4.7M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jacquez Crawmore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Carson Radwin | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Raul Sandhurst | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | re-sign: worth his ask ($24.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Roosevelt Nolan | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Wyatt Underwood | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Gerard Redlow | re-sign: worth his ask ($23.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Marvon Darstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | DeQuan Moody | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darmar Peterson | re-sign: worth his ask ($14.3M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinlen Belson | re-sign: worth his ask ($7.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayvaun Wilcox | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Tevita Dalbrook | re-sign: worth his ask ($7.0M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Abel Lawrence | re-sign: worth his ask ($14.8M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Maurice Bradburn | re-sign: worth his ask ($20.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mateo Goldberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayeon Pinemont | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Bruce Ralwin | re-sign: worth his ask ($10.7M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Cooper Warward | re-sign: worth his ask ($8.6M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Malakai Hamer | re-sign: worth his ask ($3.7M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Khalil Hollman | re-sign: worth his ask ($6.7M a year for 5) over the next four seasons |
| Mar 9 2037 | extension | Laarius Highings | Extension: adds 3 years; new money $61.4M ($3.9M signing bonus) ($20.5M a year) |
| Mar 9 2037 | extension | Mauricio Rutby | Extension: adds 2 years; new money $47.2M ($3.0M signing bonus) ($23.6M a year) |
| Mar 9 2037 | extension | Gerard Redlow | Extension: adds 3 years; new money $70.2M ($16.8M signing bonus) ($23.4M a year) |
| Mar 9 2037 | extension | Quinlen Belson | Extension: adds 3 years; new money $22.7M ($1.4M signing bonus) ($7.6M a year) |
| Mar 9 2037 | extension | Bruce Ralwin | Extension: adds 4 years; new money $41.2M ($2.6M signing bonus) ($10.3M a year) |
| Mar 9 2037 | extension | Cooper Warward | Extension: adds 3 years; new money $25.1M ($1.6M signing bonus) ($8.4M a year) |
| Mar 9 2037 | tender | Wyatt Underwood | first_round: $15681K |
| Mar 9 2037 | tender | Marquise Mansland | erfa: $2135K |
| Mar 9 2037 | tender | DeQuan Moody | erfa: $2005K |
| Mar 9 2037 | tender | Raul Sandhurst | first_round: $15681K |
| Mar 9 2037 | tender | Jacquez Crawmore | first_round: $15681K |
| Mar 9 2037 | tender | Jermaine Dunton | erfa: $2005K |
| Mar 9 2037 | tender | Marvon Darstone | erfa: $2005K |
| Mar 9 2037 | tender | Roosevelt Nolan | erfa: $2005K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $2005K |
| Mar 9 2037 | tender | Carson Radwin | erfa: $1880K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
