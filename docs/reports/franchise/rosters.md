# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 129 | 131 | 114 | 129 | 120 | 132 | 124 | 128 | 123 | 152 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 266 | 286 | 294 | 273 | 271 | 284 | 306 | 302 | 263 | 311 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 2 | 0 | 0 | 0 |
| camp_injury | 29 | 33 | 38 | 34 | 25 | 31 | 30 | 36 | 31 | 43 |
| camp_injury_knock | 18 | 18 | 22 | 17 | 20 | 12 | 14 | 22 | 17 | 27 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 6 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 250 | 385 | 444 | 399 | 443 | 388 | 468 | 443 | 451 | 397 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 637 | 892 | 1009 | 1093 | 1085 | 1086 | 1050 | 990 | 1045 | 1060 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 13 | 11 | 20 | 20 | 21 | 10 | 13 | 13 | 20 |
| conduct_fine | 120 | 126 | 129 | 122 | 126 | 120 | 119 | 130 | 142 | 140 |
| contract_expired | 0 | 327 | 296 | 274 | 274 | 310 | 320 | 289 | 251 | 294 |
| core_extension | 6 | 9 | 6 | 29 | 15 | 9 | 12 | 5 | 7 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 620 | 283 | 285 | 282 | 284 | 282 | 284 | 286 | 283 | 283 |
| elevate | 279 | 268 | 280 | 292 | 301 | 260 | 299 | 253 | 217 | 260 |
| escalator | 0 | 0 | 0 | 3 | 5 | 1 | 0 | 0 | 0 | 1 |
| exit_interview | 89 | 97 | 92 | 99 | 92 | 105 | 98 | 85 | 99 | 98 |
| extension | 8 | 189 | 156 | 147 | 186 | 160 | 165 | 161 | 160 | 302 |
| facility_order | 0 | 21 | 19 | 19 | 20 | 25 | 28 | 26 | 25 | 21 |
| facility_ready | 0 | 21 | 19 | 19 | 20 | 25 | 28 | 26 | 25 | 21 |
| flagrant_fine | 132 | 119 | 116 | 140 | 127 | 132 | 113 | 100 | 131 | 137 |
| front_load | 21 | 71 | 87 | 107 | 96 | 89 | 99 | 87 | 118 | 126 |
| futures | 317 | 316 | 319 | 318 | 316 | 316 | 318 | 320 | 320 | 317 |
| gm_fired | 3 | 5 | 4 | 4 | 4 | 5 | 7 | 4 | 2 | 8 |
| hc_fired | 0 | 2 | 1 | 4 | 1 | 3 | 4 | 2 | 1 | 7 |
| hold_in | 2 | 0 | 1 | 2 | 4 | 4 | 7 | 11 | 7 | 3 |
| holdout_over | 2 | 0 | 1 | 2 | 4 | 4 | 7 | 11 | 7 | 3 |
| identity | 12 | 19 | 24 | 26 | 26 | 28 | 30 | 27 | 32 | 31 |
| injury | 830 | 822 | 800 | 817 | 778 | 825 | 849 | 841 | 743 | 794 |
| injury_aggravated | 16 | 8 | 13 | 24 | 15 | 13 | 29 | 25 | 17 | 26 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 11 | 11 | 10 | 5 | 11 | 7 | 9 | 10 |
| knock | 479 | 472 | 477 | 485 | 503 | 487 | 502 | 456 | 482 | 476 |
| league_incident | 31 | 36 | 29 | 28 | 23 | 19 | 31 | 23 | 27 | 39 |
| league_ruling | 31 | 36 | 29 | 28 | 23 | 19 | 31 | 23 | 27 | 39 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 81 | 84 | 85 | 88 | 103 | 89 | 111 | 86 | 174 |
| offer_sheet | 0 | 4 | 2 | 1 | 2 | 4 | 4 | 1 | 0 | 1 |
| offer_sheet_matched | 0 | 2 | 2 | 1 | 2 | 2 | 4 | 1 | 0 | 0 |
| offer_sheet_not_matched | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| out_of_shape | 88 | 85 | 84 | 92 | 101 | 80 | 89 | 98 | 106 | 88 |
| owner_meeting | 12 | 22 | 20 | 20 | 21 | 19 | 23 | 12 | 16 | 24 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 28 | 26 | 32 | 20 | 29 | 34 | 32 | 29 | 27 |
| pick_traded | 265 | 248 | 283 | 256 | 255 | 242 | 255 | 230 | 222 | 240 |
| poach | 6 | 4 | 3 | 4 | 6 | 4 | 7 | 5 | 0 | 1 |
| position_change | 0 | 5 | 4 | 3 | 4 | 2 | 2 | 6 | 3 | 7 |
| potential_loss | 43 | 45 | 63 | 47 | 57 | 58 | 57 | 49 | 54 | 47 |
| practice_injury | 80 | 77 | 85 | 86 | 75 | 84 | 91 | 80 | 76 | 90 |
| practice_injury_knock | 55 | 59 | 50 | 49 | 69 | 52 | 55 | 60 | 43 | 54 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 132 | 135 | 130 | 124 | 122 | 124 | 135 | 118 | 111 | 136 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 547 | 330 | 292 | 231 | 241 | 218 | 290 | 295 | 304 | 268 |
| release_ps | 58 | 62 | 68 | 78 | 83 | 86 | 73 | 94 | 107 | 81 |
| report_fine | 9 | 14 | 16 | 16 | 7 | 13 | 13 | 13 | 11 | 21 |
| report_reaction | 96 | 78 | 101 | 95 | 76 | 92 | 90 | 98 | 85 | 93 |
| reputation | 7 | 42 | 50 | 12 | 20 | 19 | 18 | 20 | 7 | 26 |
| reserve_injured_reserve | 251 | 272 | 274 | 254 | 259 | 271 | 286 | 284 | 249 | 290 |
| restructure | 6 | 14 | 9 | 8 | 23 | 21 | 8 | 15 | 14 | 24 |
| retire | 3 | 129 | 138 | 130 | 123 | 116 | 139 | 156 | 177 | 161 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| scuffle | 0 | 5 | 2 | 1 | 1 | 1 | 4 | 0 | 2 | 0 |
| sign | 80 | 653 | 652 | 604 | 664 | 652 | 721 | 617 | 643 | 678 |
| sign_ps | 513 | 517 | 520 | 524 | 527 | 530 | 533 | 537 | 538 | 535 |
| tag | 257 | 229 | 226 | 225 | 229 | 232 | 240 | 221 | 218 | 230 |
| tag_broken | 1 | 2 | 0 | 0 | 1 | 2 | 2 | 1 | 0 | 3 |
| tag_franchise | 0 | 18 | 17 | 11 | 10 | 10 | 9 | 7 | 6 | 11 |
| team_bonding | 0 | 31 | 32 | 32 | 30 | 32 | 30 | 32 | 32 | 31 |
| tender | 0 | 118 | 181 | 213 | 287 | 268 | 279 | 298 | 267 | 528 |
| trade | 96 | 69 | 86 | 63 | 68 | 70 | 78 | 65 | 51 | 64 |
| trade_acquire | 155 | 110 | 145 | 97 | 114 | 121 | 132 | 106 | 87 | 113 |
| trade_request | 8 | 11 | 10 | 17 | 16 | 22 | 42 | 11 | 14 | 20 |
| trade_request_withdrawn | 5 | 10 | 8 | 8 | 21 | 14 | 41 | 14 | 13 | 13 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 205 | 192 | 177 | 187 | 177 | 184 | 186 | 179 | 174 |
| verbal_agreement | 0 | 10 | 7 | 3 | 4 | 2 | 5 | 5 | 7 | 11 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 887 | 1277 | 1453 | 1492 | 1528 | 1474 | 1518 | 1433 | 1496 | 1457 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 5 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 9 | 0 | 3 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 6 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 4 |
| London Swans | 63 | 0 (0) | 6 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 6 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 1 | 0 | 8 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 7 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 4 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 3 |
| Denver Prospectors | 61 | 0 (0) | 5 | 0 | 8 |
| Las Vegas Neon | 63 | 0 (0) | 2 | 0 | 1 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 4 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 3 |
| Mexico City Quetzales | 62 | 0 (0) | 4 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 7 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 30 2036 | cleared_waivers | Benicio Talmore |  |
| Dec 30 2036 | waive | Kenmari Radell | made room for an IR return |
| Dec 30 2036 | activate | Wilder Prescombe |  |
| Dec 31 2036 | cleared_waivers | Kenmari Radell |  |
| Feb 9 2037 | exit_interview | Lincoln Gibbs | captain: wants a new contract |
| Feb 9 2037 | exit_interview | Wyatt Northfield | captain: no requests |
| Feb 9 2037 | exit_interview | Kai Yates | captain: no requests |
| Feb 9 2037 | identity |  | Win-now (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed -> standing Low; pitch for facilities money accepted |
| Feb 9 2037 | futures | Freddie Garrfield |  |
| Feb 9 2037 | futures | Art Colefield |  |
| Feb 9 2037 | futures | Darvin Barkford |  |
| Feb 9 2037 | futures | Eddie Harwin |  |
| Feb 9 2037 | futures | Thaddeus Ashhurst |  |
| Feb 9 2037 | futures | Raymond Ridgewell |  |
| Feb 9 2037 | futures | Sione Wadard |  |
| Feb 9 2037 | futures | Gilbert Wardton |  |
| Feb 9 2037 | futures | Kenvaun Hartbrook |  |
| Feb 9 2037 | futures | Olu Hayson |  |
| Feb 9 2037 | release_ps | Ben Edhurst | season over |
| Feb 9 2037 | release_ps | Gerard Carrfield | season over |
| Feb 9 2037 | release_ps | Kwame Ogunleye | season over |
| Feb 10 2037 | pro_bowl | Viliami Bridgeley | LB |
| Feb 10 2037 | pro_bowl | Wyatt Northfield | QB |
| Feb 10 2037 | all_league | Wyatt Northfield | QB |
| Mar 9 2037 | extension | Viliami Bridgeley | 3 more years at $13.6M a year |
| Mar 9 2037 | extension | Tersean Knightings | 2 more years at $23.7M a year |
| Mar 9 2037 | extension | Jake Knightings | 4 more years at $9.90M a year |
| Mar 9 2037 | extension | Corey Dunmont | 2 more years at $15.3M a year |
| Mar 9 2037 | negotiation | DaShawn Atkins | won't re-sign: cooling-off: signed on Dec 29 2036 |
| Mar 9 2037 | negotiation | Brandon Ellworth | won't re-sign: cooling-off: signed on Nov 16 2036 |
| Mar 9 2037 | tender | Zavier Warridge | erfa: $2140K |
| Mar 9 2037 | tender | Todd Turner | erfa: $2140K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15724K |
| Mar 9 2037 | tender | Quinron Hazelburn | erfa: $2015K |
| Mar 9 2037 | tender | Danny Okafor | erfa: $1885K |
| Mar 9 2037 | tender | Clark Ridgewood | erfa: $1885K |
| Mar 9 2037 | tender | Jimmy Crawmont | erfa: $2140K |
| Mar 9 2037 | tender | Darandre Mansmore | erfa: $1885K |
| Mar 9 2037 | tender | Brandon Ellworth | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
