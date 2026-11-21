# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 121 | 144 | 108 | 128 | 112 | 130 | 118 | 134 | 116 | 139 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 270 | 287 | 265 | 260 | 285 | 271 | 300 | 284 | 272 | 293 |
| brawl | 0 | 1 | 1 | 4 | 0 | 0 | 0 | 0 | 1 | 0 |
| camp_injury | 30 | 34 | 37 | 33 | 24 | 32 | 32 | 34 | 31 | 43 |
| camp_injury_knock | 17 | 16 | 22 | 18 | 20 | 11 | 13 | 24 | 17 | 26 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 143 | 243 | 282 | 263 | 281 | 337 | 314 | 345 | 309 | 440 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 765 | 1007 | 1096 | 1127 | 1138 | 1161 | 1186 | 1166 | 1170 | 1226 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 11 | 7 | 10 | 7 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 11 | 14 | 18 | 15 | 21 | 15 | 12 | 10 | 11 |
| conduct_fine | 111 | 130 | 128 | 122 | 107 | 111 | 122 | 135 | 125 | 133 |
| contract_expired | 0 | 421 | 361 | 298 | 277 | 306 | 320 | 318 | 289 | 304 |
| core_extension | 7 | 10 | 6 | 27 | 14 | 7 | 11 | 7 | 3 | 11 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 291 | 292 | 290 | 290 | 290 | 290 | 290 |
| elevate | 191 | 175 | 182 | 169 | 154 | 164 | 208 | 194 | 190 | 205 |
| escalator | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 1 | 2 |
| exit_interview | 83 | 93 | 92 | 91 | 97 | 109 | 99 | 100 | 93 | 93 |
| extension | 8 | 187 | 182 | 175 | 188 | 164 | 198 | 176 | 187 | 314 |
| facility_order | 0 | 21 | 22 | 23 | 19 | 25 | 28 | 24 | 26 | 21 |
| facility_ready | 0 | 21 | 22 | 23 | 19 | 25 | 28 | 24 | 26 | 21 |
| flagrant_fine | 132 | 122 | 114 | 137 | 130 | 133 | 112 | 100 | 131 | 137 |
| front_load | 41 | 103 | 93 | 137 | 123 | 100 | 127 | 129 | 127 | 171 |
| futures | 314 | 317 | 315 | 318 | 320 | 319 | 319 | 313 | 317 | 320 |
| gm_fired | 4 | 4 | 3 | 8 | 0 | 5 | 6 | 1 | 5 | 4 |
| hc_fired | 0 | 2 | 3 | 4 | 0 | 2 | 3 | 0 | 3 | 4 |
| hold_in | 0 | 2 | 3 | 3 | 4 | 2 | 7 | 6 | 2 | 4 |
| holdout | 1 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 3 | 3 | 3 | 4 | 3 | 7 | 6 | 2 | 4 |
| identity | 8 | 22 | 25 | 27 | 30 | 26 | 31 | 31 | 30 | 31 |
| injury | 808 | 830 | 785 | 844 | 780 | 806 | 835 | 836 | 736 | 786 |
| injury_aggravated | 26 | 15 | 26 | 21 | 17 | 20 | 24 | 12 | 19 | 19 |
| joint_injury_knock | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| joint_practice | 11 | 12 | 12 | 8 | 9 | 5 | 8 | 7 | 10 | 7 |
| june1_tender | 0 | 0 | 2 | 4 | 5 | 3 | 3 | 4 | 2 | 1 |
| knock | 501 | 475 | 486 | 484 | 495 | 501 | 526 | 461 | 489 | 492 |
| league_incident | 33 | 32 | 26 | 29 | 23 | 19 | 37 | 22 | 24 | 44 |
| league_ruling | 33 | 32 | 26 | 29 | 23 | 19 | 37 | 22 | 24 | 44 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 100 | 97 | 88 | 83 | 96 | 92 | 121 | 101 | 228 |
| offer_sheet | 0 | 1 | 1 | 0 | 0 | 3 | 1 | 0 | 0 | 0 |
| offer_sheet_matched | 0 | 1 | 1 | 0 | 0 | 3 | 1 | 0 | 0 | 0 |
| out_of_shape | 88 | 75 | 68 | 87 | 87 | 72 | 95 | 99 | 117 | 78 |
| owner_meeting | 14 | 18 | 21 | 20 | 6 | 24 | 20 | 9 | 19 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 29 | 23 | 34 | 29 | 32 | 31 | 29 | 27 | 28 |
| pick_traded | 262 | 229 | 208 | 189 | 192 | 234 | 196 | 190 | 221 | 218 |
| poach | 10 | 0 | 3 | 7 | 4 | 2 | 4 | 4 | 1 | 3 |
| position_change | 0 | 5 | 2 | 3 | 1 | 0 | 4 | 5 | 3 | 3 |
| potential_loss | 43 | 40 | 60 | 50 | 55 | 44 | 50 | 55 | 50 | 47 |
| practice_injury | 88 | 79 | 91 | 76 | 89 | 81 | 75 | 80 | 82 | 86 |
| practice_injury_knock | 56 | 50 | 59 | 50 | 49 | 53 | 47 | 49 | 46 | 47 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 124 | 139 | 114 | 104 | 105 | 112 | 135 | 128 | 124 | 116 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 474 | 321 | 356 | 313 | 297 | 307 | 298 | 358 | 343 | 349 |
| release_ps | 69 | 65 | 93 | 95 | 93 | 90 | 72 | 84 | 90 | 88 |
| report_fine | 10 | 14 | 20 | 13 | 14 | 14 | 14 | 11 | 13 | 9 |
| report_reaction | 100 | 107 | 94 | 100 | 87 | 98 | 81 | 75 | 77 | 62 |
| reputation | 7 | 45 | 35 | 15 | 12 | 13 | 12 | 17 | 12 | 12 |
| reserve_did_not_report | 1 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 250 | 275 | 247 | 242 | 262 | 257 | 281 | 272 | 251 | 267 |
| restructure | 13 | 11 | 14 | 6 | 15 | 11 | 7 | 11 | 2 | 5 |
| retire | 22 | 154 | 174 | 137 | 107 | 132 | 128 | 145 | 173 | 150 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 8 | 0 | 0 | 0 | 4 | 3 | 9 |
| scuffle | 0 | 9 | 1 | 1 | 0 | 1 | 2 | 2 | 4 | 5 |
| sign | 147 | 840 | 870 | 770 | 804 | 804 | 871 | 862 | 846 | 936 |
| sign_ps | 517 | 521 | 525 | 524 | 522 | 523 | 530 | 529 | 532 | 527 |
| tag | 250 | 229 | 229 | 223 | 239 | 233 | 223 | 233 | 229 | 226 |
| tag_broken | 1 | 1 | 2 | 1 | 0 | 1 | 0 | 0 | 2 | 1 |
| tag_franchise | 0 | 16 | 17 | 12 | 12 | 11 | 8 | 7 | 5 | 8 |
| talks_walked | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| team_bonding | 0 | 31 | 31 | 31 | 27 | 32 | 30 | 32 | 30 | 31 |
| tender | 0 | 146 | 221 | 245 | 309 | 322 | 304 | 336 | 319 | 618 |
| trade | 89 | 65 | 52 | 34 | 44 | 62 | 47 | 43 | 66 | 53 |
| trade_acquire | 138 | 100 | 78 | 49 | 70 | 98 | 73 | 73 | 107 | 91 |
| trade_request | 6 | 11 | 11 | 11 | 25 | 23 | 12 | 18 | 13 | 16 |
| trade_request_withdrawn | 4 | 8 | 5 | 12 | 16 | 21 | 15 | 11 | 12 | 16 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 202 | 182 | 183 | 178 | 193 | 183 | 185 | 194 | 202 |
| verbal_agreement | 0 | 11 | 15 | 14 | 8 | 10 | 10 | 11 | 11 | 22 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 908 | 1250 | 1378 | 1390 | 1419 | 1498 | 1500 | 1511 | 1479 | 1666 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 2 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 6 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 6 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 8 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 8 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 7 |
| Nashville Troubadours | 63 | 0 (0) | 3 | 0 | 3 |
| London Swans | 63 | 0 (0) | 4 | 0 | 6 |
| Munich Monks | 63 | 0 (0) | 6 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 3 |
| Madrid Imperials | 63 | 0 (0) | 3 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 3 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 7 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 4 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 4 | 0 | 6 |
| Dallas Wranglers | 63 | 0 (0) | 1 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 1 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 6 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 1 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 7 |
| Bay Area Fog | 63 | 0 (0) | 2 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 3 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | identity |  | Offensive juggernaut (emerging) |
| Feb 9 2037 | owner_review |  | Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed -> standing Very low; pitch for facilities money accepted |
| Feb 9 2037 | gm_fired |  | the season review (Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed) |
| Feb 9 2037 | hc_fired |  | the season review (Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed) |
| Feb 9 2037 | futures | Jaandre Penley |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Julius Wynhurst |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Ashanti Oakberg |  |
| Feb 9 2037 | futures | LaVon Sumburn |  |
| Feb 9 2037 | futures | Rod Gaines |  |
| Feb 9 2037 | futures | Sione Wadard |  |
| Feb 9 2037 | futures | Olu Hayson |  |
| Feb 9 2037 | futures | Danny Foxland |  |
| Feb 9 2037 | release_ps | Tymond Ralburn | season over |
| Feb 9 2037 | release_ps | Jayquan Bishop | season over |
| Feb 9 2037 | release_ps | Quentin Shermore | season over |
| Feb 10 2037 | pro_bowl | Ricardo Pitts | CB |
| Feb 10 2037 | pro_bowl | Tobias Silversley | DL |
| Feb 10 2037 | pro_bowl | Reid Greenson | LB |
| Feb 10 2037 | pro_bowl | Benjamin Southcombe | QB |
| Feb 10 2037 | pro_bowl | Gerardo Branland | WR |
| Feb 10 2037 | all_league | Reid Greenson | LB |
| Mar 9 2037 | extension | Benjamin Southcombe | 2 more years at $72.4M a year |
| Mar 9 2037 | extension | Daonte Stockburn | 3 more years at $54.8M a year |
| Mar 9 2037 | negotiation | Pace Cliffward | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Terandre Sumdale | 4 more years at $24.9M a year |
| Mar 9 2037 | extension | Daarius Bradard | 5 more years at $9.50M a year |
| Mar 9 2037 | extension | Tobias Silversley | 2 more years at $44.6M a year |
| Mar 9 2037 | negotiation | Tymari Sandburn | won't re-sign: cooling-off: signed on Sep 29 2036 |
| Mar 9 2037 | negotiation | Duke Fenlow | won't re-sign: cooling-off: signed on Sep 28 2036 |
| Mar 9 2037 | tender | Alan Highwood | erfa: $2140K |
| Mar 9 2037 | tender | Devonte Camer | first_round: $15719K |
| Mar 9 2037 | tender | Mike Rockfield | erfa: $2010K |
| Mar 9 2037 | tender | Kevon Bridgeham | first_round: $15719K |
| Mar 9 2037 | tender | Marrick Caldmont | erfa: $1885K |
| Mar 9 2037 | tender | Oliver Sherard | erfa: $2010K |
| Mar 9 2037 | tender | Pace Cliffward | erfa: $1885K |
| Mar 9 2037 | tender | Tymari Sandburn | erfa: $2140K |
| Mar 9 2037 | tender | Jahmal Claywood | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
