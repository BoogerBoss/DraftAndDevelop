# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 132 | 125 | 113 | 135 | 120 | 123 | 141 | 131 | 100 | 145 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 271 | 274 | 275 | 277 | 266 | 268 | 304 | 300 | 246 | 319 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 27 | 34 | 37 | 36 | 25 | 31 | 33 | 34 | 32 | 41 |
| camp_injury_knock | 20 | 16 | 23 | 16 | 19 | 12 | 13 | 24 | 15 | 29 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 163 | 203 | 259 | 298 | 230 | 283 | 234 | 262 | 257 | 246 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 734 | 977 | 1081 | 1159 | 1139 | 1157 | 1122 | 1092 | 1104 | 1106 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 10 | 18 | 14 | 20 | 24 | 18 | 13 | 14 | 15 |
| conduct_fine | 117 | 125 | 132 | 126 | 111 | 121 | 125 | 135 | 141 | 135 |
| contract_expired | 0 | 339 | 308 | 297 | 279 | 293 | 306 | 275 | 281 | 284 |
| core_extension | 9 | 6 | 10 | 19 | 12 | 5 | 10 | 6 | 4 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 292 | 290 | 290 | 294 | 291 | 293 | 293 |
| elevate | 200 | 238 | 237 | 213 | 231 | 200 | 204 | 245 | 212 | 224 |
| escalator | 0 | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 |
| exit_interview | 97 | 95 | 101 | 100 | 97 | 103 | 100 | 101 | 103 | 90 |
| extension | 10 | 186 | 171 | 138 | 198 | 163 | 162 | 164 | 166 | 308 |
| facility_order | 0 | 21 | 20 | 19 | 20 | 25 | 28 | 26 | 26 | 21 |
| facility_ready | 0 | 21 | 20 | 19 | 20 | 25 | 28 | 26 | 26 | 21 |
| flagrant_fine | 132 | 117 | 106 | 140 | 131 | 133 | 111 | 100 | 123 | 137 |
| front_load | 55 | 103 | 122 | 152 | 96 | 118 | 149 | 126 | 159 | 176 |
| futures | 306 | 305 | 316 | 314 | 313 | 314 | 314 | 306 | 317 | 315 |
| gm_fired | 2 | 4 | 3 | 8 | 2 | 5 | 6 | 4 | 5 | 3 |
| hc_fired | 0 | 2 | 2 | 3 | 1 | 4 | 2 | 2 | 4 | 3 |
| hold_in | 1 | 1 | 1 | 1 | 4 | 5 | 7 | 6 | 5 | 2 |
| holdout | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 1 | 1 | 2 | 4 | 5 | 7 | 6 | 5 | 2 |
| identity | 12 | 23 | 26 | 27 | 28 | 29 | 28 | 28 | 28 | 29 |
| injury | 818 | 823 | 790 | 832 | 781 | 803 | 834 | 846 | 730 | 816 |
| injury_aggravated | 25 | 18 | 18 | 23 | 19 | 17 | 23 | 16 | 14 | 23 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 |
| joint_practice | 11 | 12 | 12 | 10 | 10 | 6 | 9 | 8 | 9 | 10 |
| knock | 491 | 474 | 473 | 489 | 488 | 509 | 523 | 466 | 492 | 463 |
| league_incident | 30 | 27 | 35 | 28 | 26 | 25 | 36 | 29 | 29 | 36 |
| league_ruling | 30 | 27 | 35 | 28 | 26 | 25 | 36 | 29 | 29 | 36 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 75 | 104 | 94 | 92 | 92 | 80 | 104 | 100 | 190 |
| offer_sheet | 0 | 4 | 0 | 1 | 5 | 2 | 2 | 1 | 3 | 3 |
| offer_sheet_matched | 0 | 2 | 0 | 1 | 5 | 2 | 2 | 1 | 3 | 2 |
| out_of_shape | 86 | 77 | 66 | 86 | 81 | 70 | 81 | 82 | 96 | 84 |
| owner_meeting | 14 | 16 | 27 | 22 | 13 | 21 | 21 | 19 | 22 | 20 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 27 | 28 | 31 | 31 | 34 | 31 | 27 | 33 | 27 |
| pick_traded | 269 | 226 | 235 | 241 | 215 | 208 | 207 | 229 | 195 | 195 |
| poach | 3 | 1 | 2 | 3 | 2 | 1 | 2 | 3 | 4 | 5 |
| position_change | 0 | 7 | 3 | 5 | 3 | 1 | 4 | 5 | 4 | 4 |
| potential_loss | 41 | 49 | 66 | 44 | 49 | 62 | 55 | 51 | 43 | 57 |
| practice_injury | 84 | 81 | 88 | 101 | 69 | 91 | 102 | 73 | 77 | 102 |
| practice_injury_knock | 42 | 50 | 63 | 40 | 59 | 46 | 47 | 43 | 53 | 55 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 157 | 171 | 138 | 153 | 161 | 130 | 167 | 152 | 143 | 156 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 534 | 314 | 269 | 245 | 223 | 227 | 233 | 257 | 280 | 261 |
| release_ps | 47 | 43 | 69 | 54 | 55 | 83 | 49 | 72 | 71 | 65 |
| report_fine | 10 | 16 | 22 | 11 | 16 | 14 | 11 | 11 | 9 | 18 |
| report_reaction | 97 | 85 | 103 | 93 | 84 | 93 | 90 | 83 | 74 | 65 |
| reputation | 4 | 44 | 38 | 20 | 15 | 14 | 14 | 14 | 13 | 15 |
| reserve_did_not_report | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 251 | 264 | 254 | 256 | 250 | 258 | 288 | 279 | 234 | 292 |
| restructure | 7 | 11 | 21 | 7 | 13 | 23 | 18 | 28 | 24 | 8 |
| retire | 6 | 144 | 122 | 131 | 121 | 109 | 152 | 150 | 189 | 177 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| scuffle | 0 | 4 | 2 | 1 | 1 | 0 | 3 | 0 | 3 | 2 |
| sign | 139 | 721 | 692 | 695 | 669 | 722 | 681 | 658 | 700 | 702 |
| sign_ps | 513 | 520 | 525 | 524 | 531 | 528 | 532 | 533 | 535 | 541 |
| tag | 268 | 230 | 230 | 228 | 225 | 236 | 233 | 236 | 237 | 221 |
| tag_broken | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 1 |
| tag_franchise | 0 | 19 | 21 | 9 | 11 | 11 | 8 | 6 | 4 | 12 |
| team_bonding | 0 | 32 | 32 | 32 | 32 | 29 | 31 | 30 | 32 | 29 |
| tender | 0 | 138 | 214 | 227 | 319 | 274 | 290 | 319 | 308 | 603 |
| trade | 79 | 58 | 54 | 64 | 57 | 50 | 50 | 60 | 37 | 42 |
| trade_acquire | 130 | 80 | 91 | 105 | 82 | 76 | 79 | 93 | 66 | 68 |
| trade_request | 20 | 11 | 15 | 19 | 11 | 39 | 31 | 27 | 40 | 9 |
| trade_request_withdrawn | 10 | 9 | 14 | 14 | 15 | 35 | 23 | 33 | 37 | 15 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 218 | 193 | 185 | 176 | 184 | 186 | 190 | 192 | 196 |
| verbal_agreement | 0 | 13 | 7 | 6 | 3 | 3 | 4 | 6 | 7 | 12 |
| verbal_fell_through | 0 | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 897 | 1180 | 1340 | 1457 | 1369 | 1440 | 1356 | 1354 | 1361 | 1352 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 4 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 5 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 7 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 4 | 0 | 4 |
| Pittsburgh Forge | 63 | 0 (0) | 7 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 2 | 0 | 3 |
| Miami Sol | 61 | 0 (0) | 11 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 7 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 6 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 3 |
| London Swans | 62 | 0 (0) | 7 | 0 | 5 |
| Munich Monks | 63 | 0 (0) | 6 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 2 |
| Chicago Blizzard | 63 | 0 (0) | 0 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 2 | 0 | 5 |
| Minneapolis Pines | 63 | 0 (0) | 6 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 4 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 0 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 6 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 6 |
| New Orleans Bayou | 62 | 0 (0) | 6 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 8 | 0 | 6 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 62 | 0 (0) | 6 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | flagrant_fine | Devonte Shelard | league fine $15000 |
| Feb 9 2037 | reputation |  | now known as: lets_stars_walk |
| Feb 9 2037 | exit_interview | Ira Crane | captain: no requests |
| Feb 9 2037 | exit_interview | Wesley Cliffman | captain: wants a new contract |
| Feb 9 2037 | exit_interview | Devonte Shelard | captain: no requests |
| Feb 9 2037 | identity |  | Offensive juggernaut (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Steven Midbrook |  |
| Feb 9 2037 | futures | Brandon Ellworth |  |
| Feb 9 2037 | futures | Chris Valencia |  |
| Feb 9 2037 | futures | Percy Bendale |  |
| Feb 9 2037 | futures | Freddie Garrfield |  |
| Feb 9 2037 | futures | Darvin Barkford |  |
| Feb 9 2037 | futures | Tucker Marquez |  |
| Feb 9 2037 | futures | Grant Branstone |  |
| Feb 9 2037 | futures | Tristan Deanlow |  |
| Feb 9 2037 | futures | Kenmari Whitham |  |
| Feb 9 2037 | release_ps | Santiago Montoya | season over |
| Feb 10 2037 | pro_bowl | Tyvon Mansby | CB |
| Feb 10 2037 | pro_bowl | Devonte Shelard | DL |
| Feb 10 2037 | pro_bowl | Gerardo Rosales | S |
| Feb 10 2037 | pro_bowl | Kerry Garrwell | WR |
| Feb 10 2037 | all_league | Gerardo Rosales | S |
| Mar 9 2037 | extension | Alfred Pemden | 6 more years at $12.8M a year |
| Mar 9 2037 | negotiation | Freddie Sutman | won't re-sign: cooling-off: signed on Nov 2 2036 |
| Mar 9 2037 | negotiation | Jesse Lamwell | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Armand Hazelby | 2 more years at $10.1M a year |
| Mar 9 2037 | negotiation | Herman Hartbrook | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | extension | LaVin Fenberg | 4 more years at $4.50M a year |
| Mar 9 2037 | negotiation | Herman Preswell | won't re-sign: cooling-off: signed on Dec 14 2036 |
| Mar 9 2037 | tender | Demario Nesbitt | erfa: $2140K |
| Mar 9 2037 | tender | Darvin Paul | erfa: $2140K |
| Mar 9 2037 | tender | Bakari Atherley | first_round: $15748K |
| Mar 9 2037 | tender | Adam Blackland | second_round: $11285K |
| Mar 9 2037 | tender | Jesse Lamwell | erfa: $2140K |
| Mar 9 2037 | tender | Duane Halward | erfa: $2140K |
| Mar 9 2037 | tender | Kerell Saxman | erfa: $1890K |
| Mar 9 2037 | tender | Stephen Clayman | erfa: $1890K |
| Mar 9 2037 | tender | Freddie Sutman | erfa: $1890K |
| Mar 9 2037 | tender | Darandre Mansmore | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
