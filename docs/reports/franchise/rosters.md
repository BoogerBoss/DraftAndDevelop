# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 132 | 135 | 109 | 132 | 119 | 130 | 120 | 119 | 109 | 144 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 272 | 289 | 284 | 278 | 273 | 294 | 292 | 282 | 265 | 296 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 2 | 0 | 0 | 0 |
| camp_injury | 31 | 34 | 39 | 35 | 25 | 32 | 33 | 37 | 32 | 45 |
| camp_injury_knock | 16 | 16 | 20 | 16 | 19 | 11 | 12 | 21 | 15 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 211 | 211 | 312 | 345 | 310 | 293 | 392 | 329 | 312 | 374 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 772 | 970 | 1109 | 1174 | 1149 | 1151 | 1149 | 1186 | 1189 | 1246 |
| college_injury | 7 | 3 | 11 | 6 | 2 | 11 | 7 | 11 | 7 | 10 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 3 | 10 | 13 | 13 | 21 | 16 | 13 | 13 | 16 | 22 |
| conduct_fine | 117 | 123 | 123 | 119 | 119 | 142 | 126 | 132 | 143 | 120 |
| contract_expired | 0 | 391 | 337 | 301 | 311 | 314 | 352 | 306 | 327 | 324 |
| core_extension | 7 | 11 | 8 | 23 | 13 | 8 | 12 | 6 | 5 | 11 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 290 | 290 | 289 | 290 | 293 | 292 | 292 |
| elevate | 217 | 187 | 234 | 181 | 214 | 176 | 178 | 228 | 177 | 178 |
| escalator | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 0 | 1 |
| exit_interview | 75 | 88 | 94 | 90 | 97 | 89 | 98 | 101 | 94 | 103 |
| extension | 8 | 186 | 185 | 170 | 197 | 175 | 190 | 201 | 196 | 346 |
| facility_order | 0 | 21 | 21 | 19 | 21 | 26 | 29 | 26 | 27 | 23 |
| facility_ready | 0 | 21 | 21 | 19 | 21 | 26 | 29 | 26 | 27 | 23 |
| flagrant_fine | 132 | 120 | 109 | 138 | 129 | 133 | 112 | 102 | 130 | 132 |
| front_load | 50 | 83 | 84 | 138 | 108 | 108 | 120 | 140 | 140 | 175 |
| futures | 316 | 315 | 317 | 320 | 319 | 318 | 318 | 317 | 320 | 319 |
| gm_fired | 3 | 3 | 3 | 4 | 3 | 2 | 5 | 4 | 2 | 5 |
| hc_fired | 0 | 1 | 2 | 2 | 1 | 1 | 4 | 1 | 1 | 3 |
| hold_in | 1 | 1 | 3 | 5 | 4 | 4 | 5 | 2 | 4 | 7 |
| holdout | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 |
| holdout_over | 1 | 1 | 3 | 6 | 4 | 4 | 5 | 3 | 4 | 7 |
| identity | 8 | 21 | 25 | 28 | 29 | 29 | 30 | 29 | 31 | 30 |
| injury | 810 | 832 | 778 | 831 | 775 | 806 | 838 | 844 | 752 | 808 |
| injury_aggravated | 22 | 19 | 19 | 17 | 15 | 16 | 29 | 11 | 10 | 15 |
| joint_injury_knock | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| joint_practice | 11 | 13 | 12 | 10 | 9 | 5 | 12 | 6 | 8 | 9 |
| june1_tender | 0 | 0 | 1 | 5 | 3 | 3 | 6 | 7 | 3 | 2 |
| knock | 499 | 482 | 490 | 492 | 502 | 512 | 506 | 462 | 475 | 471 |
| league_incident | 31 | 37 | 32 | 25 | 30 | 23 | 33 | 25 | 27 | 36 |
| league_ruling | 31 | 37 | 32 | 25 | 30 | 23 | 33 | 25 | 27 | 36 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 96 | 108 | 98 | 100 | 100 | 102 | 111 | 98 | 206 |
| offer_sheet | 0 | 2 | 0 | 0 | 2 | 0 | 0 | 2 | 1 | 0 |
| offer_sheet_matched | 0 | 2 | 0 | 0 | 1 | 1 | 0 | 2 | 1 | 0 |
| out_of_shape | 86 | 72 | 81 | 85 | 92 | 83 | 102 | 113 | 106 | 94 |
| owner_meeting | 16 | 15 | 20 | 20 | 21 | 12 | 21 | 22 | 21 | 24 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 28 | 28 | 32 | 29 | 31 | 29 | 26 | 29 | 29 |
| pick_traded | 227 | 251 | 204 | 237 | 200 | 281 | 235 | 195 | 264 | 198 |
| poach | 9 | 7 | 3 | 5 | 2 | 2 | 5 | 1 | 2 | 2 |
| position_change | 0 | 4 | 2 | 2 | 0 | 0 | 2 | 5 | 3 | 4 |
| potential_loss | 42 | 56 | 67 | 47 | 58 | 66 | 51 | 51 | 46 | 46 |
| practice_injury | 80 | 72 | 92 | 85 | 84 | 103 | 80 | 90 | 81 | 91 |
| practice_injury_knock | 41 | 49 | 71 | 42 | 45 | 52 | 54 | 48 | 57 | 45 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 124 | 127 | 129 | 120 | 126 | 121 | 134 | 116 | 115 | 119 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 486 | 321 | 334 | 334 | 300 | 282 | 301 | 311 | 332 | 350 |
| release_ps | 69 | 73 | 75 | 81 | 79 | 87 | 75 | 101 | 100 | 99 |
| report_fine | 13 | 13 | 15 | 12 | 14 | 16 | 18 | 13 | 8 | 13 |
| report_reaction | 91 | 98 | 108 | 100 | 97 | 112 | 89 | 82 | 76 | 89 |
| reputation | 6 | 49 | 40 | 16 | 14 | 15 | 15 | 16 | 11 | 9 |
| reserve_did_not_report | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 |
| reserve_injured_reserve | 251 | 278 | 262 | 265 | 256 | 282 | 277 | 268 | 248 | 274 |
| restructure | 13 | 18 | 6 | 9 | 13 | 17 | 11 | 13 | 16 | 2 |
| retire | 26 | 162 | 154 | 142 | 122 | 112 | 131 | 154 | 175 | 157 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 6 | 2 | 3 | 1 | 1 | 3 | 8 |
| scuffle | 0 | 6 | 2 | 1 | 1 | 1 | 2 | 4 | 3 | 3 |
| sign | 156 | 798 | 821 | 841 | 800 | 797 | 829 | 862 | 888 | 963 |
| sign_ps | 518 | 522 | 524 | 526 | 526 | 528 | 532 | 535 | 537 | 539 |
| tag | 252 | 233 | 231 | 218 | 228 | 226 | 225 | 245 | 239 | 237 |
| tag_broken | 0 | 1 | 0 | 1 | 1 | 0 | 1 | 0 | 1 | 1 |
| tag_franchise | 0 | 18 | 23 | 13 | 12 | 15 | 10 | 6 | 5 | 7 |
| talks_walked | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| team_bonding | 0 | 31 | 31 | 31 | 32 | 32 | 31 | 32 | 32 | 31 |
| tender | 0 | 146 | 231 | 247 | 323 | 285 | 310 | 344 | 304 | 595 |
| trade | 72 | 79 | 55 | 69 | 42 | 95 | 71 | 44 | 81 | 47 |
| trade_acquire | 114 | 112 | 87 | 111 | 66 | 150 | 105 | 65 | 118 | 70 |
| trade_request | 6 | 14 | 13 | 9 | 19 | 13 | 13 | 29 | 21 | 33 |
| trade_request_withdrawn | 3 | 7 | 11 | 8 | 16 | 13 | 12 | 23 | 17 | 32 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 195 | 194 | 188 | 188 | 182 | 181 | 177 | 202 | 200 |
| verbal_agreement | 0 | 14 | 13 | 12 | 10 | 10 | 14 | 10 | 7 | 28 |
| verbal_fell_through | 0 | 1 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 983 | 1181 | 1421 | 1519 | 1459 | 1444 | 1541 | 1515 | 1501 | 1620 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 1 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 2 | 0 | 7 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 0 |
| London Swans | 63 | 0 (0) | 6 | 0 | 6 |
| Munich Monks | 62 | 0 (0) | 6 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 5 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 6 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 7 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 1 |
| Las Vegas Neon | 63 | 0 (0) | 4 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 1 | 0 | 7 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 6 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 30 2036 | cleared_waivers | Rarius Dallow |  |
| Dec 30 2036 | cleared_waivers | Jalen Elmberg |  |
| Dec 30 2036 | waive | Brett Drumward | made room for an IR return |
| Dec 30 2036 | activate | Tymari Tanner |  |
| Dec 31 2036 | cleared_waivers | Brett Drumward |  |
| Jan 4 2037 | league_ruling | DeAndre Morales | conduct: 2-game suspension |
| Feb 9 2037 | exit_interview | Alijah Norard | captain: no requests |
| Feb 9 2037 | exit_interview | Augustus Lozano | captain: no requests |
| Feb 9 2037 | identity |  | Big spenders (established) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Alejandro Salazar |  |
| Feb 9 2037 | futures | Desean Branby |  |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Darvin Barkford |  |
| Feb 9 2037 | futures | Cory Langham |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Tristan Deanlow |  |
| Feb 9 2037 | futures | Daniel Lockett |  |
| Feb 9 2037 | futures | Segun Selwood |  |
| Feb 9 2037 | release_ps | DaRick Woodstone | season over |
| Feb 10 2037 | pro_bowl | Marvon Fenmont | CB |
| Mar 9 2037 | extension | Steve Lindfield | 3 more years at $31.4M a year |
| Mar 9 2037 | extension | Darshawn Birchmont | 5 more years at $3.00M a year |
| Mar 9 2037 | extension | Bakari Atherley | 5 more years at $18.6M a year |
| Mar 9 2037 | extension | Jahmal Claywood | 2 more years at $1.90M a year |
| Mar 9 2037 | negotiation | Boyd Drumden | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | extension | Tucker Marquez | 4 more years at $20.8M a year |
| Mar 9 2037 | extension | Percy Marcombe | 5 more years at $6.20M a year |
| Mar 9 2037 | extension | Gerard Redlow | 3 more years at $16.5M a year |
| Mar 9 2037 | tender | Kelechi Knightbrook | first_round: $15735K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15735K |
| Mar 9 2037 | tender | Rex Marworth | erfa: $2015K |
| Mar 9 2037 | tender | Jeffrey Holford | erfa: $2015K |
| Mar 9 2037 | tender | Damari Eastland | erfa: $2015K |
| Mar 9 2037 | tender | Freddie Garrfield | erfa: $1890K |
| Mar 9 2037 | tender | Clark Ridgewood | erfa: $1890K |
| Mar 9 2037 | tender | Hakeem Birchley | erfa: $1890K |
| Mar 9 2037 | tender | Boyd Drumden | erfa: $1890K |
| Mar 9 2037 | tender | Keion Halden | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
