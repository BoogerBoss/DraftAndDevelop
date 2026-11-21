# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 127 | 139 | 126 | 122 | 105 | 118 | 137 | 123 | 102 | 138 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 272 | 295 | 296 | 274 | 269 | 277 | 297 | 294 | 255 | 300 |
| brawl | 0 | 3 | 1 | 2 | 1 | 0 | 0 | 3 | 0 | 0 |
| camp_injury | 31 | 32 | 41 | 33 | 27 | 32 | 32 | 35 | 30 | 46 |
| camp_injury_knock | 16 | 19 | 17 | 18 | 17 | 11 | 11 | 23 | 17 | 23 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 212 | 225 | 359 | 318 | 325 | 328 | 327 | 364 | 368 | 406 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 760 | 999 | 1189 | 1153 | 1127 | 1142 | 1181 | 1219 | 1177 | 1292 |
| college_injury | 7 | 3 | 10 | 6 | 3 | 12 | 6 | 10 | 6 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 3 | 16 | 17 | 19 | 14 | 17 | 10 | 17 | 8 | 13 |
| conduct_fine | 119 | 115 | 141 | 109 | 118 | 113 | 125 | 130 | 133 | 137 |
| contract_expired | 0 | 412 | 349 | 341 | 325 | 340 | 346 | 318 | 308 | 277 |
| core_extension | 7 | 12 | 6 | 20 | 11 | 9 | 9 | 6 | 7 | 13 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 289 | 290 | 294 | 290 | 291 | 290 | 289 |
| elevate | 203 | 196 | 194 | 169 | 172 | 212 | 189 | 204 | 201 | 217 |
| escalator | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 1 |
| exit_interview | 85 | 104 | 92 | 87 | 98 | 105 | 98 | 94 | 92 | 96 |
| extension | 8 | 181 | 177 | 147 | 201 | 168 | 186 | 209 | 207 | 362 |
| facility_order | 0 | 21 | 19 | 22 | 21 | 24 | 29 | 25 | 21 | 22 |
| facility_ready | 0 | 21 | 19 | 22 | 21 | 24 | 29 | 25 | 21 | 22 |
| flagrant_fine | 132 | 121 | 113 | 141 | 129 | 129 | 112 | 98 | 130 | 136 |
| front_load | 50 | 80 | 88 | 180 | 118 | 133 | 132 | 113 | 181 | 233 |
| futures | 318 | 311 | 314 | 319 | 320 | 316 | 318 | 320 | 315 | 318 |
| gm_fired | 3 | 2 | 5 | 2 | 6 | 2 | 7 | 4 | 7 | 3 |
| hc_fired | 0 | 1 | 3 | 2 | 5 | 1 | 4 | 2 | 4 | 3 |
| hold_in | 1 | 3 | 5 | 4 | 3 | 4 | 5 | 5 | 3 | 3 |
| holdout | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 4 | 5 | 4 | 3 | 4 | 5 | 5 | 3 | 3 |
| identity | 9 | 26 | 24 | 29 | 29 | 27 | 30 | 29 | 30 | 32 |
| injury | 812 | 813 | 773 | 817 | 790 | 805 | 843 | 830 | 763 | 793 |
| injury_aggravated | 23 | 14 | 14 | 20 | 13 | 13 | 41 | 21 | 19 | 26 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 13 | 11 | 11 | 11 | 5 | 7 | 7 | 8 | 9 |
| june1_tender | 0 | 0 | 1 | 4 | 6 | 6 | 3 | 4 | 4 | 0 |
| knock | 497 | 492 | 489 | 483 | 500 | 504 | 510 | 466 | 471 | 492 |
| league_incident | 28 | 29 | 34 | 23 | 29 | 20 | 32 | 26 | 26 | 43 |
| league_ruling | 28 | 29 | 34 | 23 | 29 | 20 | 32 | 26 | 26 | 43 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 100 | 101 | 109 | 101 | 104 | 95 | 101 | 94 | 193 |
| offer_sheet | 0 | 1 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| offer_sheet_matched | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| out_of_shape | 86 | 78 | 78 | 86 | 91 | 74 | 105 | 103 | 106 | 92 |
| owner_meeting | 16 | 13 | 25 | 20 | 29 | 17 | 20 | 11 | 18 | 14 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 27 | 29 | 27 | 30 | 25 | 33 | 27 | 29 | 30 |
| pick_traded | 228 | 259 | 210 | 241 | 237 | 208 | 225 | 231 | 234 | 200 |
| poach | 10 | 6 | 5 | 3 | 8 | 6 | 3 | 5 | 4 | 2 |
| position_change | 0 | 5 | 2 | 1 | 2 | 0 | 1 | 2 | 3 | 4 |
| potential_loss | 46 | 54 | 62 | 54 | 56 | 63 | 58 | 59 | 46 | 52 |
| practice_injury | 87 | 64 | 81 | 86 | 69 | 93 | 77 | 89 | 76 | 79 |
| practice_injury_knock | 40 | 54 | 50 | 51 | 64 | 56 | 50 | 56 | 45 | 56 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 120 | 143 | 145 | 113 | 106 | 107 | 115 | 118 | 139 | 122 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 491 | 300 | 343 | 317 | 278 | 242 | 281 | 337 | 375 | 351 |
| release_ps | 70 | 60 | 60 | 90 | 90 | 96 | 92 | 91 | 75 | 94 |
| report_fine | 14 | 19 | 13 | 14 | 14 | 11 | 10 | 6 | 11 | 10 |
| report_reaction | 104 | 102 | 84 | 92 | 83 | 82 | 93 | 81 | 86 | 75 |
| reputation | 5 | 49 | 44 | 17 | 13 | 15 | 9 | 14 | 12 | 13 |
| reserve_did_not_report | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 259 | 282 | 279 | 256 | 254 | 261 | 270 | 267 | 235 | 273 |
| restructure | 12 | 8 | 16 | 12 | 20 | 19 | 7 | 5 | 4 | 4 |
| retire | 25 | 178 | 136 | 137 | 116 | 126 | 129 | 142 | 195 | 166 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 5 | 10 | 4 | 5 | 14 | 10 | 21 |
| scuffle | 0 | 4 | 3 | 1 | 1 | 2 | 5 | 2 | 0 | 1 |
| sign | 165 | 807 | 917 | 839 | 792 | 770 | 845 | 942 | 885 | 985 |
| sign_ps | 518 | 520 | 524 | 525 | 524 | 525 | 528 | 534 | 533 | 536 |
| tag | 254 | 237 | 234 | 223 | 227 | 223 | 232 | 226 | 225 | 235 |
| tag_broken | 0 | 1 | 0 | 1 | 0 | 1 | 1 | 1 | 0 | 1 |
| tag_franchise | 0 | 17 | 23 | 12 | 9 | 10 | 7 | 5 | 5 | 4 |
| team_bonding | 0 | 32 | 32 | 32 | 31 | 32 | 31 | 32 | 32 | 32 |
| tender | 0 | 145 | 231 | 251 | 307 | 313 | 303 | 329 | 300 | 636 |
| trade | 74 | 87 | 54 | 69 | 70 | 46 | 64 | 54 | 62 | 46 |
| trade_acquire | 118 | 122 | 82 | 99 | 106 | 69 | 97 | 84 | 104 | 71 |
| trade_request | 8 | 19 | 17 | 9 | 12 | 16 | 19 | 10 | 14 | 18 |
| trade_request_withdrawn | 4 | 14 | 16 | 8 | 11 | 13 | 16 | 14 | 10 | 20 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 197 | 194 | 189 | 173 | 176 | 184 | 192 | 187 | 181 |
| verbal_agreement | 0 | 11 | 14 | 13 | 7 | 15 | 12 | 14 | 13 | 33 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 972 | 1224 | 1548 | 1471 | 1452 | 1470 | 1508 | 1583 | 1545 | 1698 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 9 | 0 | 7 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 6 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 0 |
| Baltimore Harbormasters | 63 | 0 (0) | 5 | 0 | 8 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 3 | 0 | 3 |
| London Swans | 61 | 0 (0) | 5 | 0 | 5 |
| Munich Monks | 63 | 0 (0) | 6 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 7 |
| Chicago Blizzard | 63 | 0 (0) | 3 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 1 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 3 |
| New Orleans Bayou | 63 | 0 (0) | 2 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 7 |
| Seattle Evergreens | 63 | 0 (0) | 1 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 8 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | exit_interview | Kyle Morley | captain: wants a new contract |
| Feb 9 2037 | exit_interview | Tremari Selard | captain: wants a new contract |
| Feb 9 2037 | identity |  | QB factory (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Neutral; pitch for facilities money accepted |
| Feb 9 2037 | futures | Jaandre Penley |  |
| Feb 9 2037 | futures | Jaxon Ralard |  |
| Feb 9 2037 | futures | Lachlan Ashley |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Stefan Winberg |  |
| Feb 9 2037 | futures | Raphael Darden |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Sione Wadard |  |
| Feb 9 2037 | futures | Darmond Weber |  |
| Feb 9 2037 | release_ps | Quinrius Eastley | season over |
| Feb 9 2037 | release_ps | Quentin Shermore | season over |
| Feb 10 2037 | pro_bowl | Kyle Morley | DL |
| Feb 10 2037 | pro_bowl | Moses Winmont | LB |
| Mar 9 2037 | extension | Tremari Selard | 2 more years at $35.4M a year |
| Mar 9 2037 | extension | Bowen Ridgeworth | 4 more years at $9.90M a year |
| Mar 9 2037 | negotiation | Hudson Lockwood | won't re-sign: cooling-off: signed on Oct 19 2036 |
| Mar 9 2037 | negotiation | Monroe Millham | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | negotiation | Mosese Garrford | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | extension | Shamar Curry | 4 more years at $13.9M a year |
| Mar 9 2037 | extension | Kenmari Whitham | 2 more years at $12.5M a year |
| Mar 9 2037 | extension | Darius Cliffdale | 2 more years at $8.70M a year |
| Mar 9 2037 | negotiation | Brooks Carroll | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | tender | Richard Crawcott | erfa: $2140K |
| Mar 9 2037 | tender | Bowen Simmons | original_round: $7422K |
| Mar 9 2037 | tender | Francis Whitby | second_round: $11279K |
| Mar 9 2037 | tender | Daonte Westley | erfa: $2140K |
| Mar 9 2037 | tender | Jaylin Hayman | erfa: $2015K |
| Mar 9 2037 | tender | Jake Knightings | original_round: $7133K |
| Mar 9 2037 | tender | Nico Sharp | first_round: $15740K |
| Mar 9 2037 | tender | Marquan Upshaw | erfa: $1890K |
| Mar 9 2037 | tender | Tristan Deanlow | erfa: $2015K |
| Mar 9 2037 | tender | Oliver Sherard | erfa: $1890K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $2015K |
| Mar 9 2037 | tender | Mosese Garrford | erfa: $1890K |
| Mar 9 2037 | verbal_agreement | Jim Newworth | agreed terms: $4825K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
