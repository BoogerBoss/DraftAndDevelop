# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 133 | 151 | 124 | 123 | 118 | 126 | 136 | 131 | 118 | 137 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 278 | 303 | 283 | 260 | 273 | 266 | 294 | 282 | 271 | 303 |
| brawl | 0 | 0 | 1 | 2 | 0 | 1 | 0 | 0 | 0 | 0 |
| camp_injury | 30 | 33 | 39 | 37 | 25 | 29 | 34 | 38 | 29 | 45 |
| camp_injury_knock | 17 | 17 | 19 | 15 | 19 | 14 | 11 | 20 | 18 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 148 | 204 | 290 | 292 | 259 | 320 | 388 | 325 | 350 | 315 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 777 | 1037 | 1153 | 1193 | 1248 | 1224 | 1206 | 1230 | 1159 | 1257 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 5 | 11 | 6 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 9 | 10 | 19 | 17 | 19 | 17 | 13 | 16 | 12 |
| conduct_fine | 113 | 129 | 128 | 110 | 132 | 117 | 124 | 136 | 133 | 126 |
| contract_expired | 0 | 416 | 344 | 318 | 290 | 335 | 313 | 319 | 316 | 278 |
| core_extension | 7 | 8 | 9 | 20 | 19 | 7 | 11 | 6 | 7 | 8 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 289 | 292 | 288 | 288 | 288 | 288 | 287 |
| elevate | 179 | 206 | 194 | 179 | 180 | 196 | 185 | 204 | 188 | 191 |
| escalator | 0 | 0 | 0 | 1 | 0 | 0 | 3 | 0 | 0 | 0 |
| exit_interview | 82 | 89 | 93 | 98 | 92 | 106 | 83 | 88 | 91 | 97 |
| extension | 8 | 188 | 203 | 138 | 189 | 150 | 171 | 161 | 191 | 338 |
| facility_order | 0 | 21 | 19 | 21 | 24 | 25 | 25 | 24 | 23 | 24 |
| facility_ready | 0 | 21 | 19 | 21 | 24 | 25 | 25 | 24 | 23 | 24 |
| flagrant_fine | 132 | 119 | 111 | 140 | 131 | 126 | 112 | 100 | 126 | 135 |
| front_load | 41 | 65 | 73 | 139 | 132 | 86 | 119 | 136 | 121 | 150 |
| futures | 315 | 317 | 317 | 313 | 312 | 318 | 317 | 314 | 316 | 319 |
| gm_fired | 3 | 3 | 3 | 6 | 6 | 4 | 3 | 4 | 4 | 8 |
| hc_fired | 0 | 1 | 1 | 3 | 4 | 0 | 2 | 2 | 4 | 4 |
| hold_in | 0 | 2 | 3 | 3 | 5 | 4 | 7 | 5 | 2 | 3 |
| holdout | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 3 | 3 | 4 | 5 | 4 | 7 | 5 | 2 | 3 |
| identity | 7 | 23 | 24 | 27 | 29 | 31 | 29 | 29 | 27 | 31 |
| injury | 818 | 807 | 779 | 820 | 785 | 801 | 841 | 830 | 760 | 793 |
| injury_aggravated | 23 | 14 | 24 | 14 | 25 | 16 | 28 | 19 | 20 | 26 |
| joint_injury_knock | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 12 | 11 | 9 | 7 | 8 | 7 | 10 | 9 |
| june1_tender | 0 | 0 | 0 | 6 | 5 | 3 | 5 | 5 | 4 | 5 |
| knock | 491 | 487 | 487 | 494 | 500 | 502 | 518 | 460 | 463 | 483 |
| league_incident | 27 | 33 | 30 | 23 | 27 | 26 | 34 | 27 | 26 | 42 |
| league_ruling | 27 | 33 | 30 | 23 | 27 | 26 | 34 | 27 | 26 | 42 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 111 | 106 | 104 | 94 | 90 | 100 | 101 | 110 | 189 |
| offer_sheet | 0 | 0 | 1 | 1 | 3 | 0 | 1 | 0 | 0 | 0 |
| offer_sheet_matched | 0 | 0 | 1 | 1 | 3 | 0 | 1 | 0 | 0 | 0 |
| out_of_shape | 88 | 80 | 76 | 79 | 78 | 76 | 100 | 103 | 113 | 90 |
| owner_meeting | 12 | 12 | 23 | 17 | 21 | 18 | 26 | 18 | 18 | 20 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 28 | 31 | 31 | 33 | 28 | 33 | 27 | 29 | 30 |
| pick_traded | 259 | 222 | 213 | 216 | 203 | 195 | 207 | 224 | 232 | 215 |
| poach | 14 | 3 | 4 | 4 | 3 | 3 | 1 | 4 | 3 | 2 |
| position_change | 0 | 5 | 3 | 3 | 0 | 1 | 2 | 5 | 3 | 4 |
| potential_loss | 44 | 46 | 61 | 44 | 53 | 53 | 51 | 53 | 45 | 50 |
| practice_injury | 75 | 81 | 102 | 79 | 83 | 73 | 73 | 81 | 87 | 83 |
| practice_injury_knock | 46 | 56 | 45 | 42 | 46 | 52 | 45 | 48 | 52 | 64 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 128 | 145 | 131 | 132 | 122 | 111 | 126 | 135 | 134 | 120 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 474 | 299 | 329 | 302 | 272 | 269 | 291 | 324 | 344 | 325 |
| release_ps | 60 | 55 | 73 | 79 | 84 | 94 | 86 | 82 | 83 | 99 |
| report_caught | 14 | 11 | 8 | 8 | 15 | 11 | 10 | 16 | 14 | 14 |
| report_reaction | 78 | 81 | 94 | 84 | 90 | 99 | 96 | 85 | 79 | 90 |
| reputation | 8 | 45 | 39 | 12 | 18 | 8 | 15 | 12 | 13 | 13 |
| reserve_did_not_report | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 261 | 289 | 263 | 239 | 259 | 251 | 274 | 264 | 247 | 277 |
| restructure | 14 | 9 | 17 | 9 | 34 | 9 | 12 | 10 | 3 | 7 |
| retire | 20 | 153 | 142 | 140 | 127 | 126 | 137 | 137 | 187 | 158 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 1 | 8 | 4 | 0 | 0 | 0 | 2 | 7 |
| scuffle | 0 | 5 | 1 | 1 | 0 | 2 | 2 | 0 | 3 | 4 |
| sign | 150 | 841 | 852 | 818 | 891 | 869 | 868 | 905 | 854 | 938 |
| sign_ps | 517 | 520 | 525 | 528 | 521 | 526 | 530 | 535 | 536 | 540 |
| tag | 250 | 231 | 228 | 219 | 225 | 223 | 221 | 224 | 229 | 229 |
| tag_broken | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| tag_franchise | 0 | 16 | 18 | 11 | 12 | 14 | 7 | 7 | 7 | 8 |
| talks_walked | 0 | 2 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 0 |
| team_bonding | 0 | 30 | 31 | 31 | 29 | 31 | 31 | 31 | 31 | 31 |
| tender | 0 | 147 | 250 | 254 | 345 | 309 | 327 | 341 | 316 | 655 |
| trade | 89 | 70 | 62 | 48 | 51 | 52 | 52 | 64 | 69 | 59 |
| trade_acquire | 138 | 100 | 101 | 73 | 76 | 79 | 84 | 102 | 108 | 87 |
| trade_request | 6 | 10 | 10 | 7 | 12 | 12 | 14 | 7 | 13 | 14 |
| trade_request_withdrawn | 2 | 6 | 8 | 8 | 6 | 11 | 9 | 11 | 7 | 12 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 202 | 195 | 189 | 186 | 184 | 181 | 175 | 194 | 184 |
| verbal_agreement | 0 | 12 | 13 | 12 | 7 | 14 | 10 | 10 | 11 | 34 |
| verbal_fell_through | 0 | 1 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 925 | 1241 | 1443 | 1485 | 1507 | 1544 | 1594 | 1555 | 1509 | 1572 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 7 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 6 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 6 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 8 |
| Cleveland Iron | 63 | 0 (0) | 5 | 0 | 1 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 2 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 5 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 3 |
| London Swans | 63 | 0 (0) | 4 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 7 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 9 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 1 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 3 |
| Cincinnati Monarchs | 62 | 0 (0) | 10 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 7 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 1 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 4 | 0 | 8 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 5 |
| Vancouver Orcas | 63 | 0 (0) | 9 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | identity |  | Big spenders (established) |
| Feb 9 2037 | owner_review |  | Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed -> standing Very low; pitch for facilities money accepted |
| Feb 9 2037 | gm_fired |  | the season review (Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed) |
| Feb 9 2037 | hc_fired |  | the season review (Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed) |
| Feb 9 2037 | futures | Adonis Selstone |  |
| Feb 9 2037 | futures | Darvin Barkford |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Arthur Shawworth |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Monroe Millham |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Stefan Winberg |  |
| Feb 9 2037 | futures | DeRius Stanland |  |
| Feb 9 2037 | futures | Emmanuel Wynham |  |
| Feb 9 2037 | release_ps | Olu Hayson | season over |
| Feb 9 2037 | release_ps | Dontae Presmore | season over |
| Feb 9 2037 | release_ps | Ted Birchstone | season over |
| Feb 9 2037 | release_ps | Kenante Warmont | season over |
| Feb 9 2037 | release_ps | DaRick Woodstone | season over |
| Feb 10 2037 | pro_bowl | Rafe Gladwick | DL |
| Feb 10 2037 | pro_bowl | Vance Sumberg | LB |
| Feb 10 2037 | pro_bowl | Ira Marcott | RB |
| Feb 10 2037 | all_league | Rafe Gladwick | DL |
| Feb 10 2037 | all_league | Vance Sumberg | LB |
| Mar 9 2037 | extension | Shamar Newham | 6 more years at $4.00M a year |
| Mar 9 2037 | extension | Marrick Caldmont | 5 more years at $1.70M a year |
| Mar 9 2037 | extension | Darvon Bridgeby | 2 more years at $22.2M a year |
| Mar 9 2037 | extension | Nathan Claywick | 4 more years at $17.9M a year |
| Mar 9 2037 | extension | Bryant Sherden | 2 more years at $12.0M a year |
| Mar 9 2037 | negotiation | Kenarius Camford | won't re-sign: wants to test free agency |
| Mar 9 2037 | tender | Treonte Dorford | first_round: $15748K |
| Mar 9 2037 | tender | Liam Lapointe | first_round: $15748K |
| Mar 9 2037 | tender | Jaymar Graner | erfa: $2270K |
| Mar 9 2037 | tender | Bakari Atherley | second_round: $11285K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15748K |
| Mar 9 2037 | tender | Bowen Ridgeworth | erfa: $2140K |
| Mar 9 2037 | tender | Gregory Pemings | erfa: $2015K |
| Mar 9 2037 | tender | Percy Foxberg | erfa: $2015K |
| Mar 9 2037 | tender | Edgar Chestermore | erfa: $2140K |
| Mar 9 2037 | tender | Lorenzo Hamcombe | erfa: $2140K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
