# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 119 | 136 | 115 | 138 | 117 | 141 | 116 | 134 | 110 | 158 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 271 | 293 | 279 | 270 | 251 | 291 | 289 | 299 | 268 | 306 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 29 | 32 | 37 | 33 | 25 | 30 | 31 | 35 | 29 | 41 |
| camp_injury_knock | 18 | 19 | 23 | 18 | 19 | 13 | 13 | 23 | 18 | 28 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 6 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 232 | 375 | 468 | 466 | 424 | 416 | 387 | 436 | 445 | 454 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 638 | 920 | 998 | 1099 | 1053 | 1078 | 1058 | 1036 | 1039 | 1066 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 7 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 6 | 18 | 15 | 19 | 15 | 14 | 16 | 13 | 13 |
| conduct_fine | 113 | 116 | 146 | 108 | 121 | 113 | 126 | 134 | 134 | 143 |
| contract_expired | 0 | 341 | 299 | 298 | 272 | 307 | 315 | 287 | 258 | 272 |
| core_extension | 8 | 9 | 6 | 20 | 12 | 8 | 11 | 4 | 6 | 9 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 620 | 283 | 285 | 281 | 282 | 282 | 281 | 283 | 281 | 281 |
| elevate | 278 | 284 | 255 | 341 | 269 | 239 | 303 | 278 | 284 | 289 |
| escalator | 0 | 0 | 0 | 2 | 3 | 0 | 1 | 1 | 0 | 2 |
| exit_interview | 91 | 87 | 101 | 94 | 90 | 92 | 96 | 92 | 100 | 102 |
| extension | 9 | 182 | 156 | 125 | 182 | 160 | 145 | 166 | 177 | 320 |
| facility_order | 0 | 21 | 20 | 19 | 22 | 25 | 29 | 27 | 24 | 24 |
| facility_ready | 0 | 21 | 20 | 19 | 22 | 25 | 29 | 27 | 24 | 24 |
| flagrant_fine | 132 | 119 | 109 | 139 | 130 | 132 | 113 | 103 | 128 | 133 |
| front_load | 21 | 85 | 85 | 110 | 106 | 121 | 104 | 111 | 139 | 182 |
| futures | 319 | 315 | 318 | 318 | 317 | 319 | 320 | 319 | 319 | 319 |
| gm_fired | 3 | 5 | 4 | 5 | 7 | 2 | 4 | 4 | 1 | 4 |
| hc_fired | 0 | 2 | 1 | 2 | 3 | 1 | 4 | 1 | 0 | 1 |
| hold_in | 2 | 0 | 1 | 3 | 2 | 4 | 7 | 7 | 6 | 5 |
| holdout_over | 2 | 0 | 1 | 3 | 2 | 4 | 7 | 7 | 6 | 5 |
| identity | 13 | 24 | 24 | 26 | 30 | 31 | 30 | 30 | 27 | 30 |
| injury | 837 | 814 | 787 | 848 | 781 | 811 | 850 | 850 | 747 | 790 |
| injury_aggravated | 20 | 17 | 19 | 17 | 13 | 18 | 20 | 18 | 17 | 17 |
| joint_practice | 11 | 12 | 12 | 11 | 9 | 5 | 12 | 7 | 9 | 10 |
| knock | 472 | 480 | 460 | 476 | 486 | 502 | 509 | 455 | 485 | 489 |
| league_incident | 31 | 32 | 32 | 28 | 25 | 27 | 33 | 29 | 30 | 37 |
| league_ruling | 31 | 32 | 32 | 28 | 25 | 27 | 33 | 29 | 30 | 37 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 78 | 79 | 97 | 79 | 93 | 81 | 94 | 86 | 160 |
| offer_sheet | 0 | 3 | 1 | 1 | 4 | 4 | 4 | 0 | 1 | 0 |
| offer_sheet_matched | 0 | 2 | 1 | 1 | 2 | 2 | 2 | 0 | 1 | 0 |
| offer_sheet_not_matched | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| out_of_shape | 85 | 77 | 71 | 87 | 81 | 92 | 90 | 102 | 109 | 81 |
| owner_meeting | 12 | 16 | 20 | 26 | 21 | 13 | 18 | 19 | 28 | 17 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 27 | 27 | 27 | 30 | 28 | 35 | 27 | 25 | 25 |
| pick_traded | 266 | 260 | 243 | 234 | 243 | 259 | 258 | 229 | 238 | 255 |
| poach | 4 | 4 | 2 | 4 | 9 | 6 | 7 | 4 | 2 | 5 |
| position_change | 0 | 6 | 5 | 3 | 4 | 0 | 3 | 6 | 5 | 5 |
| potential_loss | 47 | 48 | 63 | 41 | 47 | 59 | 54 | 44 | 47 | 47 |
| practice_injury | 79 | 81 | 87 | 85 | 89 | 90 | 75 | 81 | 66 | 93 |
| practice_injury_knock | 41 | 54 | 44 | 54 | 46 | 47 | 48 | 51 | 57 | 55 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 127 | 134 | 118 | 120 | 121 | 120 | 124 | 122 | 134 | 120 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 535 | 326 | 320 | 233 | 267 | 244 | 244 | 272 | 287 | 276 |
| release_ps | 65 | 62 | 86 | 81 | 80 | 85 | 80 | 89 | 84 | 94 |
| report_fine | 12 | 12 | 17 | 9 | 13 | 12 | 14 | 13 | 9 | 18 |
| report_reaction | 93 | 85 | 105 | 94 | 83 | 84 | 98 | 95 | 99 | 92 |
| reputation | 3 | 52 | 41 | 14 | 13 | 12 | 12 | 9 | 16 | 21 |
| reserve_injured_reserve | 257 | 271 | 257 | 250 | 240 | 279 | 272 | 280 | 249 | 288 |
| restructure | 7 | 13 | 8 | 6 | 17 | 25 | 23 | 35 | 34 | 6 |
| retire | 4 | 139 | 131 | 117 | 125 | 107 | 142 | 142 | 204 | 160 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| scuffle | 0 | 3 | 3 | 0 | 0 | 2 | 2 | 1 | 4 | 0 |
| sign | 92 | 678 | 657 | 643 | 654 | 672 | 673 | 632 | 640 | 663 |
| sign_ps | 515 | 515 | 524 | 523 | 527 | 530 | 531 | 534 | 539 | 538 |
| tag | 260 | 227 | 238 | 219 | 236 | 226 | 235 | 231 | 235 | 231 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 0 | 2 |
| tag_franchise | 0 | 19 | 15 | 8 | 12 | 13 | 7 | 2 | 3 | 8 |
| team_bonding | 0 | 30 | 32 | 32 | 32 | 31 | 31 | 31 | 32 | 31 |
| tender | 0 | 115 | 192 | 223 | 289 | 261 | 292 | 313 | 265 | 537 |
| trade | 93 | 77 | 61 | 54 | 73 | 80 | 79 | 71 | 58 | 78 |
| trade_acquire | 150 | 107 | 96 | 81 | 113 | 128 | 127 | 116 | 99 | 130 |
| trade_request | 11 | 11 | 36 | 9 | 31 | 13 | 20 | 17 | 22 | 24 |
| trade_request_withdrawn | 3 | 12 | 31 | 11 | 25 | 12 | 20 | 15 | 11 | 24 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 204 | 194 | 184 | 183 | 188 | 180 | 176 | 186 | 190 |
| verbal_agreement | 0 | 12 | 10 | 4 | 6 | 6 | 4 | 5 | 5 | 12 |
| verbal_fell_through | 0 | 1 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 870 | 1295 | 1466 | 1565 | 1477 | 1494 | 1445 | 1472 | 1484 | 1520 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 5 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 3 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 4 | 0 | 8 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 8 |
| Cleveland Iron | 63 | 0 (0) | 5 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 4 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 6 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 4 |
| London Swans | 63 | 0 (0) | 7 | 0 | 6 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 7 |
| Paris Lumière | 62 | 0 (0) | 7 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 3 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 6 | 0 | 7 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 0 | 0 | 1 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 6 |
| Las Vegas Neon | 63 | 0 (0) | 1 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 8 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 21 2036 | activate | Brayan Deaner |  |
| Dec 22 2036 | cleared_waivers | Jalen Elmberg |  |
| Dec 28 2036 | injury | DaShawn Atkins | Groin / adductor strain (Moderate), 3 game(s) (team sees 1-4) |
| Dec 28 2036 | knock | Montez Harworth | Illness, no time lost |
| Dec 28 2036 | flagrant_fine | Ray Marton | league fine $60000 (repeat: doubled) |
| Feb 9 2037 | reputation |  | now known as: lets_stars_walk |
| Feb 9 2037 | exit_interview | Nalu Lamby | captain: wants a new contract |
| Feb 9 2037 | exit_interview | Jordan Halley | captain: no requests |
| Feb 9 2037 | exit_interview | Darrius Barkdale | captain: no requests |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Brandon Ellworth |  |
| Feb 9 2037 | futures | Freddie Garrfield |  |
| Feb 9 2037 | futures | Quinarius Halburn |  |
| Feb 9 2037 | futures | Art Colefield |  |
| Feb 9 2037 | futures | Jaron Ramcombe |  |
| Feb 9 2037 | futures | Raymond Ridgewell |  |
| Feb 9 2037 | futures | Tresean Saxson |  |
| Feb 9 2037 | futures | Carl Shawton |  |
| Feb 9 2037 | futures | Tristan Rice |  |
| Feb 9 2037 | futures | Sione Wadard |  |
| Feb 9 2037 | release_ps | Sawyer Penwick | season over |
| Feb 9 2037 | release_ps | Russell Stroud | season over |
| Feb 9 2037 | release_ps | Corey Dunmont | season over |
| Feb 9 2037 | release_ps | Gerard Carrfield | season over |
| Feb 10 2037 | pro_bowl | Nalu Lamby | QB |
| Feb 10 2037 | pro_bowl | Maddox Millward | WR |
| Feb 10 2037 | all_league | Maddox Millward | WR |
| Mar 9 2037 | extension | Greg Teague | 5 more years at $15.4M a year |
| Mar 9 2037 | extension | Rhys Dorby | 2 more years at $12.2M a year |
| Mar 9 2037 | extension | Monroe Knightland | 4 more years at $6.90M a year |
| Mar 9 2037 | extension | Moses West | 3 more years at $9.20M a year |
| Mar 9 2037 | extension | Lukas Vogel | 5 more years at $2.40M a year |
| Mar 9 2037 | tender | Jerrod Wadlow | erfa: $2140K |
| Mar 9 2037 | tender | Eduardo Hicks | original_round: $7130K |
| Mar 9 2037 | tender | Damarion Presell | first_round: $15732K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15732K |
| Mar 9 2037 | tender | Bud Calddale | erfa: $2015K |
| Mar 9 2037 | tender | Tyrius Johnston | erfa: $2140K |
| Mar 9 2037 | tender | Tristan Deanlow | erfa: $1890K |
| Mar 9 2037 | tender | Ulises Coleden | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
