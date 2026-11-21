# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 140 | 129 | 112 | 131 | 111 | 131 | 144 | 145 | 107 | 148 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 291 | 285 | 286 | 277 | 266 | 281 | 304 | 302 | 259 | 304 |
| brawl | 0 | 2 | 0 | 4 | 0 | 0 | 0 | 0 | 0 | 2 |
| camp_injury | 29 | 32 | 39 | 35 | 27 | 32 | 33 | 35 | 29 | 44 |
| camp_injury_knock | 18 | 18 | 22 | 17 | 17 | 11 | 11 | 23 | 18 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 233 | 250 | 249 | 367 | 376 | 292 | 313 | 330 | 352 | 392 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 772 | 997 | 1085 | 1137 | 1109 | 1194 | 1171 | 1086 | 1082 | 1160 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 4 | 16 | 12 | 14 | 16 | 21 | 12 | 17 | 14 | 20 |
| conduct_fine | 117 | 138 | 131 | 134 | 123 | 120 | 124 | 147 | 139 | 129 |
| contract_expired | 0 | 422 | 353 | 301 | 265 | 298 | 292 | 276 | 270 | 291 |
| core_extension | 9 | 9 | 10 | 27 | 17 | 8 | 12 | 11 | 5 | 13 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 292 | 290 | 290 | 291 | 290 | 291 | 292 | 295 |
| elevate | 182 | 220 | 218 | 185 | 192 | 200 | 157 | 216 | 214 | 201 |
| escalator | 0 | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 |
| exit_interview | 86 | 102 | 85 | 93 | 92 | 99 | 96 | 105 | 94 | 92 |
| extension | 10 | 174 | 185 | 142 | 202 | 175 | 176 | 177 | 178 | 339 |
| facility_order | 0 | 21 | 21 | 23 | 19 | 26 | 29 | 25 | 25 | 22 |
| facility_ready | 0 | 21 | 21 | 23 | 19 | 26 | 29 | 25 | 25 | 22 |
| flagrant_fine | 132 | 123 | 112 | 142 | 128 | 130 | 112 | 102 | 133 | 135 |
| front_load | 41 | 106 | 104 | 146 | 150 | 162 | 127 | 145 | 140 | 185 |
| futures | 313 | 313 | 314 | 320 | 317 | 319 | 318 | 320 | 315 | 318 |
| gm_fired | 3 | 3 | 1 | 3 | 6 | 8 | 6 | 4 | 2 | 3 |
| hc_fired | 0 | 2 | 1 | 1 | 2 | 3 | 3 | 1 | 2 | 0 |
| hold_in | 0 | 3 | 3 | 4 | 7 | 4 | 7 | 6 | 4 | 3 |
| holdout | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| holdout_over | 0 | 3 | 3 | 4 | 7 | 4 | 8 | 6 | 4 | 3 |
| identity | 11 | 24 | 26 | 30 | 29 | 31 | 31 | 29 | 30 | 32 |
| injury | 815 | 826 | 787 | 838 | 783 | 804 | 831 | 849 | 761 | 780 |
| injury_aggravated | 25 | 18 | 21 | 17 | 19 | 17 | 19 | 19 | 17 | 19 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 11 | 11 | 8 | 4 | 9 | 7 | 9 | 11 |
| june1_tender | 0 | 0 | 5 | 13 | 3 | 10 | 9 | 12 | 5 | 3 |
| knock | 494 | 488 | 482 | 493 | 490 | 508 | 517 | 471 | 478 | 499 |
| league_incident | 27 | 23 | 29 | 29 | 32 | 22 | 32 | 23 | 24 | 38 |
| league_ruling | 27 | 23 | 29 | 29 | 32 | 22 | 32 | 23 | 24 | 38 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 107 | 96 | 110 | 100 | 94 | 104 | 109 | 107 | 230 |
| offer_sheet | 0 | 2 | 0 | 0 | 2 | 0 | 1 | 0 | 2 | 0 |
| offer_sheet_matched | 0 | 2 | 0 | 0 | 1 | 0 | 1 | 0 | 2 | 0 |
| out_of_shape | 86 | 72 | 88 | 75 | 90 | 89 | 106 | 93 | 104 | 87 |
| owner_meeting | 16 | 9 | 14 | 17 | 22 | 19 | 9 | 18 | 16 | 21 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 29 | 25 | 30 | 29 | 29 | 34 | 36 | 27 | 25 |
| pick_traded | 226 | 252 | 211 | 232 | 223 | 192 | 221 | 230 | 200 | 207 |
| poach | 11 | 10 | 5 | 3 | 4 | 4 | 4 | 1 | 1 | 2 |
| position_change | 0 | 5 | 3 | 2 | 2 | 1 | 2 | 1 | 3 | 5 |
| potential_loss | 46 | 44 | 65 | 56 | 53 | 49 | 53 | 50 | 48 | 46 |
| practice_injury | 92 | 92 | 95 | 83 | 75 | 77 | 86 | 86 | 82 | 95 |
| practice_injury_knock | 62 | 60 | 50 | 59 | 46 | 37 | 62 | 61 | 51 | 50 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 138 | 129 | 115 | 129 | 119 | 120 | 133 | 127 | 136 | 131 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 514 | 348 | 323 | 284 | 254 | 277 | 253 | 328 | 344 | 303 |
| release_ps | 54 | 68 | 90 | 72 | 86 | 87 | 81 | 84 | 84 | 87 |
| report_fine | 11 | 14 | 11 | 12 | 18 | 15 | 16 | 15 | 16 | 16 |
| report_reaction | 94 | 106 | 97 | 95 | 85 | 106 | 82 | 97 | 94 | 88 |
| reputation | 5 | 53 | 44 | 7 | 13 | 12 | 14 | 15 | 12 | 19 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| reserve_injured_reserve | 272 | 269 | 262 | 260 | 251 | 264 | 286 | 287 | 244 | 287 |
| restructure | 11 | 21 | 17 | 22 | 37 | 23 | 28 | 28 | 13 | 13 |
| retire | 22 | 150 | 144 | 137 | 127 | 128 | 128 | 141 | 180 | 173 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 1 | 1 | 6 | 5 | 6 | 5 | 10 | 0 | 7 |
| scuffle | 0 | 3 | 5 | 1 | 2 | 1 | 0 | 2 | 4 | 0 |
| sign | 181 | 861 | 817 | 735 | 695 | 806 | 762 | 730 | 724 | 815 |
| sign_ps | 516 | 520 | 524 | 524 | 526 | 530 | 536 | 532 | 536 | 538 |
| tag | 255 | 232 | 219 | 221 | 222 | 230 | 224 | 241 | 232 | 224 |
| tag_broken | 1 | 1 | 4 | 2 | 1 | 2 | 0 | 2 | 1 | 2 |
| tag_franchise | 0 | 19 | 22 | 12 | 10 | 5 | 4 | 3 | 7 | 16 |
| team_bonding | 0 | 31 | 32 | 31 | 31 | 29 | 30 | 29 | 32 | 31 |
| tender | 0 | 150 | 215 | 254 | 310 | 259 | 287 | 317 | 297 | 593 |
| trade | 69 | 77 | 56 | 67 | 67 | 48 | 60 | 61 | 41 | 44 |
| trade_acquire | 107 | 109 | 97 | 114 | 104 | 77 | 95 | 98 | 71 | 70 |
| trade_request | 8 | 22 | 5 | 12 | 14 | 38 | 19 | 41 | 18 | 13 |
| trade_request_withdrawn | 4 | 19 | 8 | 8 | 11 | 33 | 20 | 35 | 21 | 13 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 206 | 187 | 169 | 168 | 176 | 175 | 189 | 198 | 194 |
| verbal_agreement | 0 | 16 | 9 | 5 | 5 | 6 | 5 | 8 | 15 | 22 |
| verbal_fell_through | 0 | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 1005 | 1247 | 1334 | 1504 | 1485 | 1486 | 1484 | 1416 | 1434 | 1552 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 5 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 5 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 2 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 6 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 5 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 1 |
| Miami Sol | 63 | 0 (0) | 8 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 7 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 4 |
| London Swans | 63 | 0 (0) | 6 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 6 | 0 | 3 |
| Paris Lumière | 63 | 0 (0) | 9 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 0 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 6 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 6 | 0 | 7 |
| Houston Slicks | 62 | 0 (0) | 2 | 0 | 7 |
| New Orleans Bayou | 63 | 0 (0) | 6 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 6 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 4 |
| Seattle Evergreens | 62 | 0 (0) | 4 | 0 | 6 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 14 2036 | flagrant_fine | Ira Marcott | league fine $15000 |
| Dec 14 2036 | reserve_injured_reserve | Jayandre Silverridge |  |
| Dec 14 2036 | activate | Kequan Ridgeburn |  |
| Dec 21 2036 | elevate | Bernard Stoneard |  |
| Dec 21 2036 | knock | Penei Bellamy | Contusion / minor knock, no time lost |
| Dec 28 2036 | injury | Damian Midham | Groin / adductor strain (Moderate), 3 game(s) (team sees 1-4) |
| Dec 28 2036 | knock | Tevita Dalbrook | Hip flexor / hip pointer, no time lost |
| Dec 28 2036 | flagrant_fine | DaRon Picklow | league fine $60000 (repeat: doubled) |
| Dec 28 2036 | owner_meeting |  | emergency meeting: win 2 of the next 4 |
| Feb 9 2037 | exit_interview | Braxton Craig | captain: no requests |
| Feb 9 2037 | exit_interview | Callum Ellwin | captain: no requests |
| Feb 9 2037 | exit_interview | Jaden Pemcombe | captain: wants a new contract |
| Feb 9 2037 | identity |  | Big spenders (defining) |
| Feb 9 2037 | owner_review |  | Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed -> standing Low; pitch for facilities money accepted |
| Feb 9 2037 | futures | Adonis Selstone |  |
| Feb 9 2037 | futures | Jaron Ramcombe |  |
| Feb 9 2037 | futures | Delvin Harford |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Arthur Shawworth |  |
| Feb 9 2037 | futures | Bernard Stoneard |  |
| Feb 9 2037 | futures | Stefan Winberg |  |
| Feb 9 2037 | futures | Sione Wadard |  |
| Feb 9 2037 | futures | Gerardo Wardden |  |
| Feb 9 2037 | futures | Dominic Drumford |  |
| Feb 9 2037 | release_ps | Nico Mills | season over |
| Feb 9 2037 | release_ps | Cameron Halby | season over |
| Feb 10 2037 | pro_bowl | Devaughn Lamcott | LB |
| Mar 9 2037 | extension | Shanvaun Wilkins | 4 more years at $15.3M a year |
| Mar 9 2037 | extension | Rarius Dallow | 2 more years at $18.3M a year |
| Mar 9 2037 | negotiation | DaRon Picklow | won't re-sign: cooling-off: signed on Nov 16 2036 |
| Mar 9 2037 | extension | Monroe Goldfield | 2 more years at $8.20M a year |
| Mar 9 2037 | extension | Maurice Bradburn | 2 more years at $17.7M a year |
| Mar 9 2037 | negotiation | Monroe Knightland | won't re-sign: wants to test free agency |
| Mar 9 2037 | tender | Percy Hazelham | erfa: $2145K |
| Mar 9 2037 | tender | Monroe Knightland | original_round: $7149K |
| Mar 9 2037 | tender | Benicio Whitwood | erfa: $2145K |
| Mar 9 2037 | tender | Jesse Burnett | erfa: $1895K |
| Mar 9 2037 | tender | Dale Darard | erfa: $2020K |
| Mar 9 2037 | tender | Danny Okafor | erfa: $2020K |
| Mar 9 2037 | tender | Damian Midham | erfa: $2145K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
