# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 132 | 133 | 110 | 124 | 107 | 118 | 138 | 131 | 127 | 134 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 271 | 287 | 288 | 274 | 277 | 267 | 301 | 296 | 284 | 285 |
| brawl | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| camp_injury | 27 | 34 | 40 | 34 | 25 | 31 | 31 | 35 | 29 | 44 |
| camp_injury_knock | 20 | 16 | 19 | 17 | 19 | 12 | 13 | 23 | 18 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 163 | 208 | 284 | 277 | 270 | 236 | 238 | 255 | 230 | 266 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 734 | 1032 | 1097 | 1137 | 1119 | 1171 | 1146 | 1093 | 1124 | 1124 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 10 | 18 | 11 | 28 | 17 | 17 | 15 | 12 | 11 |
| conduct_fine | 117 | 123 | 145 | 123 | 134 | 121 | 112 | 132 | 142 | 129 |
| contract_expired | 0 | 339 | 314 | 291 | 297 | 309 | 280 | 288 | 294 | 254 |
| core_extension | 9 | 6 | 7 | 18 | 16 | 7 | 12 | 7 | 5 | 8 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 293 | 293 | 294 | 293 | 294 | 292 | 293 |
| elevate | 200 | 254 | 256 | 224 | 209 | 202 | 240 | 235 | 216 | 215 |
| escalator | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| exit_interview | 97 | 97 | 95 | 98 | 95 | 101 | 99 | 100 | 87 | 95 |
| extension | 10 | 189 | 163 | 150 | 213 | 190 | 172 | 164 | 163 | 300 |
| facility_order | 0 | 21 | 20 | 19 | 20 | 23 | 28 | 26 | 24 | 23 |
| facility_ready | 0 | 21 | 20 | 19 | 20 | 23 | 28 | 26 | 24 | 23 |
| flagrant_fine | 132 | 117 | 111 | 135 | 130 | 133 | 112 | 99 | 130 | 135 |
| front_load | 55 | 106 | 102 | 156 | 120 | 63 | 74 | 87 | 137 | 203 |
| futures | 306 | 306 | 311 | 314 | 313 | 317 | 316 | 319 | 310 | 318 |
| gm_fired | 2 | 4 | 4 | 6 | 5 | 2 | 5 | 3 | 5 | 3 |
| hc_fired | 0 | 2 | 4 | 4 | 5 | 0 | 4 | 2 | 3 | 3 |
| hold_in | 1 | 1 | 1 | 3 | 4 | 5 | 8 | 8 | 5 | 4 |
| holdout | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 |
| holdout_over | 1 | 1 | 1 | 3 | 4 | 5 | 9 | 9 | 5 | 4 |
| identity | 12 | 19 | 22 | 25 | 28 | 29 | 28 | 30 | 30 | 30 |
| injury | 818 | 824 | 804 | 833 | 787 | 787 | 830 | 827 | 749 | 783 |
| injury_aggravated | 25 | 15 | 17 | 21 | 21 | 16 | 31 | 26 | 20 | 18 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 |
| joint_practice | 11 | 12 | 12 | 9 | 9 | 3 | 10 | 6 | 9 | 9 |
| june1_tender | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| knock | 491 | 473 | 477 | 494 | 498 | 524 | 520 | 473 | 480 | 492 |
| league_incident | 30 | 31 | 29 | 24 | 27 | 26 | 33 | 20 | 23 | 43 |
| league_ruling | 30 | 31 | 29 | 24 | 27 | 26 | 33 | 20 | 23 | 43 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 75 | 101 | 104 | 107 | 100 | 88 | 105 | 108 | 198 |
| offer_sheet | 0 | 4 | 1 | 0 | 4 | 1 | 3 | 0 | 1 | 0 |
| offer_sheet_matched | 0 | 2 | 1 | 0 | 4 | 1 | 3 | 0 | 1 | 0 |
| out_of_shape | 86 | 77 | 76 | 89 | 91 | 80 | 90 | 97 | 115 | 87 |
| owner_meeting | 14 | 16 | 16 | 18 | 16 | 22 | 19 | 21 | 10 | 12 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 26 | 29 | 30 | 32 | 29 | 33 | 33 | 32 | 24 |
| pick_traded | 269 | 226 | 186 | 216 | 185 | 196 | 185 | 175 | 175 | 186 |
| poach | 3 | 2 | 1 | 4 | 3 | 3 | 0 | 3 | 2 | 2 |
| position_change | 0 | 7 | 3 | 3 | 5 | 2 | 4 | 6 | 5 | 6 |
| potential_loss | 41 | 46 | 65 | 43 | 53 | 60 | 50 | 50 | 48 | 43 |
| practice_injury | 84 | 86 | 101 | 77 | 81 | 84 | 68 | 83 | 93 | 85 |
| practice_injury_knock | 42 | 56 | 50 | 49 | 60 | 55 | 50 | 49 | 52 | 39 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 157 | 165 | 167 | 145 | 138 | 137 | 155 | 148 | 158 | 153 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 534 | 317 | 265 | 234 | 226 | 211 | 236 | 284 | 260 | 236 |
| release_ps | 47 | 47 | 49 | 62 | 74 | 70 | 66 | 67 | 68 | 69 |
| report_fine | 10 | 14 | 13 | 8 | 14 | 13 | 9 | 7 | 11 | 4 |
| report_reaction | 97 | 98 | 87 | 101 | 66 | 101 | 63 | 77 | 81 | 64 |
| reputation | 4 | 43 | 44 | 14 | 19 | 13 | 14 | 12 | 12 | 12 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 |
| reserve_injured_reserve | 251 | 273 | 267 | 255 | 253 | 248 | 280 | 276 | 262 | 264 |
| restructure | 7 | 10 | 20 | 19 | 32 | 23 | 32 | 15 | 13 | 8 |
| retire | 6 | 148 | 123 | 135 | 119 | 123 | 145 | 136 | 191 | 171 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 3 | 0 | 5 | 2 | 4 | 0 | 0 | 0 | 2 |
| scuffle | 0 | 4 | 2 | 3 | 4 | 0 | 0 | 2 | 6 | 0 |
| sign | 139 | 785 | 686 | 666 | 694 | 700 | 702 | 688 | 687 | 665 |
| sign_ps | 513 | 520 | 528 | 525 | 528 | 527 | 537 | 537 | 538 | 542 |
| tag | 268 | 228 | 227 | 223 | 227 | 227 | 227 | 232 | 229 | 234 |
| tag_broken | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| tag_franchise | 0 | 19 | 21 | 8 | 12 | 9 | 5 | 3 | 2 | 10 |
| team_bonding | 0 | 32 | 32 | 31 | 30 | 29 | 29 | 31 | 32 | 30 |
| tender | 0 | 138 | 217 | 244 | 309 | 259 | 300 | 302 | 271 | 571 |
| trade | 79 | 57 | 35 | 49 | 45 | 46 | 37 | 33 | 30 | 32 |
| trade_acquire | 130 | 79 | 62 | 79 | 73 | 73 | 63 | 56 | 49 | 56 |
| trade_request | 20 | 9 | 12 | 11 | 18 | 12 | 11 | 30 | 14 | 19 |
| trade_request_withdrawn | 10 | 9 | 16 | 6 | 17 | 8 | 11 | 26 | 14 | 14 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 218 | 194 | 191 | 182 | 181 | 186 | 189 | 192 | 193 |
| verbal_agreement | 0 | 13 | 6 | 4 | 4 | 6 | 7 | 3 | 5 | 13 |
| verbal_fell_through | 0 | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 897 | 1240 | 1381 | 1414 | 1389 | 1407 | 1384 | 1348 | 1354 | 1390 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 0 |
| Baltimore Harbormasters | 63 | 0 (0) | 6 | 0 | 4 |
| Pittsburgh Forge | 63 | 0 (0) | 7 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 0 | 0 | 3 |
| London Swans | 62 | 0 (0) | 6 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 6 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 0 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 2 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 10 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 2 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 2 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 4 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 3 |
| Mexico City Quetzales | 63 | 0 (0) | 7 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 5 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 2 | 0 | 5 |
| Vancouver Orcas | 62 | 0 (0) | 6 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 14 2036 | flagrant_fine | Mark Martin | league fine $15000 |
| Dec 21 2036 | elevate | Gerard Carrfield |  |
| Dec 21 2036 | knock | Amos Sutham | Contusion / minor knock, no time lost |
| Dec 21 2036 | conduct_fine | DeRick Hammond | missed_meeting: fined $15000 |
| Dec 21 2036 | conduct_fine | Tremaine Sutworth | missed_meeting: fined $15000 |
| Dec 28 2036 | injury | Steven Midbrook | Groin / adductor strain (Moderate), 2 game(s) (team sees 0-3) |
| Dec 28 2036 | knock | Bud Calddale | Illness, no time lost |
| Dec 28 2036 | flagrant_fine | Jaylin Thorner | league fine $15000 |
| Feb 9 2037 | exit_interview | Jaylin Thorner | captain: no requests |
| Feb 9 2037 | exit_interview | Mateo McCray | captain: wants a new contract |
| Feb 9 2037 | identity |  | Big spenders (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed -> standing High; pitch for facilities money accepted |
| Feb 9 2037 | futures | Bear Atkinson |  |
| Feb 9 2037 | futures | Percy Bendale |  |
| Feb 9 2037 | futures | Darandre Mansmore |  |
| Feb 9 2037 | futures | Freddie Garrfield |  |
| Feb 9 2037 | futures | Quinarius Halburn |  |
| Feb 9 2037 | futures | Darvin Barkford |  |
| Feb 9 2037 | futures | Dakota McCall |  |
| Feb 9 2037 | futures | Oliver Sherard |  |
| Feb 9 2037 | futures | Grant Branstone |  |
| Feb 9 2037 | futures | Tristan Deanlow |  |
| Feb 9 2037 | release_ps | Kenmari Whitham | season over |
| Feb 9 2037 | release_ps | Sione Wadard | season over |
| Feb 9 2037 | release_ps | Ben Edhurst | season over |
| Feb 9 2037 | release_ps | Gerard Carrfield | season over |
| Feb 9 2037 | release_ps | Harry O'Sullivan | season over |
| Mar 9 2037 | extension | Viliami Bridgeley | 3 more years at $12.7M a year |
| Mar 9 2037 | extension | Sergio Aldton | 2 more years at $12.5M a year |
| Mar 9 2037 | extension | Ashton Claymont | 4 more years at $11.0M a year |
| Mar 9 2037 | negotiation | Steven Midbrook | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | extension | Bud Calddale | 3 more years at $2.90M a year |
| Mar 9 2037 | tender | Angelo McBride | first_round: $15740K |
| Mar 9 2037 | tender | Brayan Deanhurst | original_round: $7133K |
| Mar 9 2037 | tender | Greg Teague | first_round: $15740K |
| Mar 9 2037 | tender | Bakari Atherley | first_round: $15740K |
| Mar 9 2037 | tender | Gregory Pemings | erfa: $2015K |
| Mar 9 2037 | tender | Danny Okafor | erfa: $1890K |
| Mar 9 2037 | tender | Deonte Hazelwell | erfa: $2140K |
| Mar 9 2037 | tender | Steven Midbrook | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
