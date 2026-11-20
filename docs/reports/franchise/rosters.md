# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 123 | 158 | 110 | 122 | 104 | 132 | 121 | 126 | 115 | 141 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 275 | 311 | 282 | 274 | 261 | 294 | 289 | 284 | 276 | 294 |
| brawl | 0 | 2 | 1 | 4 | 0 | 0 | 2 | 0 | 0 | 0 |
| camp_injury | 29 | 34 | 37 | 35 | 25 | 30 | 33 | 36 | 29 | 44 |
| camp_injury_knock | 18 | 16 | 22 | 16 | 19 | 13 | 11 | 22 | 18 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 7 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 131 | 200 | 178 | 257 | 204 | 194 | 152 | 220 | 181 | 204 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 740 | 969 | 1073 | 1105 | 1073 | 1169 | 1101 | 1120 | 1085 | 1092 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 7 | 11 | 10 | 18 | 26 | 29 | 23 | 19 | 17 | 6 |
| conduct_fine | 115 | 119 | 138 | 117 | 123 | 118 | 123 | 128 | 129 | 137 |
| contract_expired | 0 | 347 | 327 | 308 | 315 | 323 | 324 | 287 | 269 | 282 |
| core_extension | 9 | 11 | 9 | 24 | 19 | 7 | 13 | 6 | 5 | 8 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 620 | 283 | 285 | 283 | 282 | 286 | 284 | 288 | 288 | 291 |
| elevate | 238 | 281 | 259 | 298 | 301 | 265 | 284 | 309 | 259 | 260 |
| escalator | 0 | 0 | 0 | 1 | 2 | 0 | 2 | 0 | 0 | 1 |
| exit_interview | 95 | 104 | 99 | 95 | 99 | 95 | 99 | 96 | 99 | 99 |
| extension | 10 | 187 | 162 | 134 | 197 | 171 | 187 | 165 | 166 | 332 |
| facility_order | 0 | 21 | 19 | 22 | 21 | 24 | 25 | 29 | 24 | 24 |
| facility_ready | 0 | 21 | 19 | 22 | 21 | 24 | 25 | 29 | 24 | 24 |
| flagrant_fine | 132 | 123 | 109 | 139 | 130 | 134 | 111 | 98 | 126 | 136 |
| front_load | 30 | 76 | 65 | 87 | 74 | 73 | 86 | 130 | 137 | 150 |
| futures | 316 | 317 | 318 | 319 | 320 | 320 | 319 | 319 | 320 | 318 |
| gm_fired | 4 | 4 | 3 | 4 | 5 | 4 | 3 | 3 | 3 | 3 |
| hc_fired | 0 | 2 | 1 | 0 | 4 | 2 | 3 | 3 | 3 | 3 |
| hold_in | 1 | 3 | 1 | 3 | 4 | 3 | 7 | 5 | 3 | 1 |
| holdout | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 3 | 1 | 3 | 4 | 4 | 7 | 5 | 3 | 1 |
| identity | 15 | 26 | 26 | 26 | 26 | 29 | 30 | 31 | 32 | 32 |
| injury | 821 | 831 | 775 | 843 | 788 | 803 | 815 | 830 | 747 | 786 |
| injury_aggravated | 24 | 16 | 15 | 28 | 16 | 23 | 27 | 16 | 18 | 22 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 12 | 8 | 10 | 5 | 10 | 7 | 9 | 10 |
| knock | 488 | 483 | 484 | 482 | 494 | 510 | 542 | 473 | 488 | 494 |
| league_incident | 29 | 30 | 28 | 25 | 26 | 26 | 26 | 20 | 28 | 39 |
| league_ruling | 29 | 30 | 28 | 25 | 26 | 26 | 26 | 20 | 28 | 39 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 83 | 84 | 93 | 82 | 84 | 80 | 76 | 98 | 167 |
| offer_sheet | 0 | 5 | 2 | 1 | 5 | 2 | 2 | 3 | 2 | 2 |
| offer_sheet_matched | 0 | 3 | 3 | 1 | 4 | 1 | 2 | 1 | 2 | 2 |
| offer_sheet_not_matched | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| out_of_shape | 90 | 88 | 81 | 79 | 92 | 84 | 102 | 106 | 107 | 92 |
| owner_meeting | 14 | 12 | 12 | 25 | 18 | 19 | 12 | 16 | 22 | 25 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 30 | 24 | 31 | 28 | 31 | 25 | 29 | 31 | 26 |
| pick_traded | 254 | 279 | 251 | 218 | 226 | 253 | 218 | 231 | 192 | 230 |
| poach | 3 | 3 | 3 | 3 | 5 | 4 | 5 | 4 | 3 | 3 |
| position_change | 0 | 6 | 3 | 4 | 7 | 2 | 4 | 4 | 3 | 9 |
| potential_loss | 42 | 46 | 65 | 54 | 53 | 65 | 51 | 45 | 43 | 55 |
| practice_injury | 79 | 68 | 95 | 74 | 89 | 81 | 88 | 79 | 85 | 74 |
| practice_injury_knock | 52 | 57 | 36 | 46 | 53 | 44 | 48 | 61 | 44 | 54 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 113 | 128 | 114 | 116 | 113 | 119 | 109 | 123 | 118 | 114 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 492 | 285 | 242 | 237 | 221 | 213 | 206 | 250 | 259 | 248 |
| release_ps | 83 | 72 | 90 | 88 | 87 | 85 | 98 | 97 | 101 | 105 |
| report_fine | 12 | 16 | 22 | 12 | 8 | 15 | 11 | 13 | 13 | 14 |
| report_reaction | 101 | 100 | 113 | 107 | 85 | 87 | 86 | 81 | 73 | 87 |
| reputation | 7 | 46 | 42 | 14 | 14 | 18 | 13 | 17 | 13 | 16 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 259 | 300 | 261 | 255 | 245 | 273 | 265 | 267 | 251 | 277 |
| restructure | 11 | 13 | 14 | 24 | 41 | 27 | 24 | 45 | 25 | 12 |
| retire | 4 | 140 | 148 | 141 | 116 | 117 | 149 | 165 | 190 | 170 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| scuffle | 0 | 3 | 1 | 3 | 1 | 2 | 0 | 0 | 4 | 0 |
| sign | 164 | 706 | 706 | 687 | 676 | 753 | 697 | 719 | 673 | 695 |
| sign_ps | 515 | 520 | 525 | 526 | 525 | 528 | 531 | 543 | 542 | 540 |
| tag | 258 | 232 | 234 | 222 | 222 | 230 | 228 | 231 | 234 | 227 |
| tag_broken | 1 | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 |
| tag_franchise | 0 | 18 | 17 | 9 | 14 | 10 | 4 | 2 | 3 | 13 |
| team_bonding | 0 | 31 | 29 | 29 | 28 | 29 | 31 | 28 | 29 | 28 |
| tender | 0 | 127 | 187 | 208 | 281 | 244 | 251 | 283 | 276 | 509 |
| trade | 90 | 92 | 78 | 53 | 64 | 81 | 65 | 62 | 51 | 64 |
| trade_acquire | 145 | 148 | 139 | 91 | 109 | 133 | 105 | 104 | 87 | 114 |
| trade_request | 11 | 17 | 18 | 13 | 14 | 17 | 15 | 18 | 20 | 14 |
| trade_request_withdrawn | 3 | 14 | 12 | 15 | 11 | 17 | 12 | 15 | 16 | 12 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 208 | 191 | 189 | 176 | 179 | 177 | 186 | 198 | 201 |
| verbal_agreement | 0 | 8 | 5 | 2 | 4 | 3 | 3 | 4 | 4 | 14 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 871 | 1169 | 1251 | 1362 | 1277 | 1363 | 1253 | 1340 | 1266 | 1296 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 4 | 0 | 7 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 4 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 4 | 0 | 6 |
| Pittsburgh Forge | 62 | 0 (0) | 7 | 0 | 3 |
| Cleveland Iron | 63 | 0 (0) | 2 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 8 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 7 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 4 |
| London Swans | 63 | 0 (0) | 5 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 7 | 0 | 6 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 7 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 7 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 7 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 5 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 2 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 7 |
| New Orleans Bayou | 63 | 0 (0) | 6 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 5 |
| Los Angeles Comets | 62 | 0 (0) | 7 | 0 | 6 |
| Bay Area Fog | 63 | 0 (0) | 2 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 29 2036 | cleared_waivers | Terrell Lamstone |  |
| Jan 4 2037 | league_ruling | Raron Kingsell | conduct: 1-game suspension |
| Feb 9 2037 | exit_interview | Termar Knighter | captain: no requests |
| Feb 9 2037 | exit_interview | Isaac Greymont | captain: no requests |
| Feb 9 2037 | exit_interview | Cody Northwell | captain: wants a new contract |
| Feb 9 2037 | identity |  | Offensive juggernaut (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Ricardo Bradham |  |
| Feb 9 2037 | futures | Kelvin Strickland |  |
| Feb 9 2037 | futures | Arthur Shawworth |  |
| Feb 9 2037 | futures | Jaxon Ralard |  |
| Feb 9 2037 | futures | Gus Stoneton |  |
| Feb 9 2037 | futures | Tylen Sandberg |  |
| Feb 9 2037 | futures | Iosefa Bradridge |  |
| Feb 9 2037 | futures | Sam Fairridge |  |
| Feb 9 2037 | futures | Jordan Stocksley |  |
| Feb 9 2037 | futures | Bryant Wiley |  |
| Feb 9 2037 | release_ps | Andre Stanward | season over |
| Feb 9 2037 | release_ps | Milo Pickhurst | season over |
| Feb 9 2037 | release_ps | Kwame Ogunleye | season over |
| Feb 10 2037 | pro_bowl | Baylor Talbrook | CB |
| Feb 10 2037 | pro_bowl | Dax Radson | DL |
| Feb 10 2037 | all_league | Dax Radson | DL |
| Mar 9 2037 | extension | Quinn Brookton | 5 more years at $18.9M a year |
| Mar 9 2037 | extension | Anthony Everfield | 2 more years at $16.3M a year |
| Mar 9 2037 | extension | Pablo Ibáñez | 5 more years at $16.9M a year |
| Mar 9 2037 | extension | Salvador Knightridge | 4 more years at $11.0M a year |
| Mar 9 2037 | extension | Cason Riley | 2 more years at $13.4M a year |
| Mar 9 2037 | extension | Monroe Knightland | 4 more years at $7.10M a year |
| Mar 9 2037 | extension | Clark Ridgewood | 5 more years at $6.20M a year |
| Mar 9 2037 | extension | Termar Jordan | 2 more years at $20.4M a year |
| Mar 9 2037 | negotiation | Julius Irwin | won't re-sign: cooling-off: signed on Sep 28 2036 |
| Mar 9 2037 | negotiation | Demetrius Greyfield | won't re-sign: cooling-off: signed on Dec 14 2036 |
| Mar 9 2037 | tender | Gordon Howard | erfa: $2270K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15748K |
| Mar 9 2037 | tender | Kenante Campbell | erfa: $2140K |
| Mar 9 2037 | tender | Raphael Darden | erfa: $1890K |
| Mar 9 2037 | tender | Kenvonte Hogan | erfa: $1890K |
| Mar 9 2037 | tender | Thaddeus Ashhurst | erfa: $1890K |
| Mar 9 2037 | tender | Demetrius Greyfield | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
