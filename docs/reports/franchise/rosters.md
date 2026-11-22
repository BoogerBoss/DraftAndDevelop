# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 122 | 128 | 111 | 128 | 127 | 125 | 144 | 138 | 111 | 132 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 269 | 280 | 274 | 274 | 284 | 278 | 294 | 315 | 264 | 300 |
| brawl | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 | 2 |
| camp_injury | 31 | 32 | 39 | 35 | 26 | 32 | 32 | 34 | 31 | 46 |
| camp_injury_knock | 16 | 18 | 20 | 16 | 18 | 11 | 13 | 24 | 16 | 23 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 169 | 172 | 216 | 256 | 256 | 277 | 313 | 247 | 289 | 287 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 764 | 1031 | 1145 | 1188 | 1172 | 1185 | 1304 | 1205 | 1212 | 1278 |
| college_injury | 7 | 3 | 11 | 5 | 2 | 12 | 5 | 11 | 7 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 3 | 7 | 10 | 13 | 15 | 20 | 21 | 16 | 15 | 11 |
| conduct_fine | 113 | 117 | 128 | 125 | 122 | 133 | 118 | 134 | 136 | 126 |
| contract_expired | 0 | 391 | 367 | 311 | 281 | 299 | 317 | 302 | 287 | 291 |
| core_extension | 4 | 7 | 4 | 25 | 13 | 9 | 10 | 6 | 6 | 9 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 290 | 292 | 292 | 292 | 292 | 293 | 292 |
| elevate | 231 | 232 | 242 | 188 | 214 | 178 | 203 | 232 | 201 | 249 |
| escalator | 0 | 0 | 0 | 0 | 1 | 2 | 1 | 0 | 0 | 0 |
| exit_interview | 82 | 101 | 106 | 95 | 95 | 104 | 103 | 105 | 95 | 88 |
| extension | 5 | 204 | 205 | 180 | 222 | 192 | 199 | 180 | 218 | 402 |
| facility_order | 0 | 21 | 21 | 18 | 22 | 26 | 25 | 26 | 25 | 22 |
| facility_ready | 0 | 21 | 21 | 18 | 22 | 26 | 25 | 26 | 25 | 22 |
| flagrant_fine | 132 | 118 | 113 | 133 | 129 | 130 | 113 | 100 | 130 | 132 |
| front_load | 47 | 60 | 50 | 120 | 99 | 78 | 92 | 106 | 110 | 127 |
| futures | 313 | 320 | 317 | 316 | 318 | 316 | 317 | 316 | 317 | 313 |
| gm_fired | 3 | 3 | 4 | 3 | 5 | 5 | 7 | 3 | 3 | 3 |
| hc_fired | 0 | 1 | 1 | 1 | 2 | 2 | 3 | 3 | 2 | 2 |
| hold_in | 0 | 2 | 1 | 3 | 5 | 4 | 3 | 4 | 2 | 3 |
| holdout | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 3 | 1 | 4 | 5 | 4 | 3 | 4 | 2 | 3 |
| identity | 11 | 20 | 21 | 28 | 28 | 28 | 30 | 29 | 32 | 32 |
| injury | 815 | 819 | 784 | 819 | 765 | 801 | 824 | 831 | 738 | 783 |
| injury_aggravated | 22 | 15 | 18 | 19 | 16 | 8 | 20 | 25 | 13 | 28 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 12 | 10 | 10 | 6 | 9 | 6 | 11 | 8 |
| june1_tender | 0 | 0 | 1 | 5 | 4 | 3 | 1 | 7 | 3 | 1 |
| knock | 494 | 478 | 479 | 489 | 495 | 504 | 521 | 474 | 485 | 490 |
| league_incident | 23 | 34 | 31 | 26 | 26 | 21 | 33 | 28 | 29 | 41 |
| league_ruling | 23 | 34 | 31 | 26 | 26 | 21 | 33 | 28 | 29 | 41 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 145 | 145 | 144 | 136 | 134 | 131 | 144 | 137 | 287 |
| offer_sheet | 0 | 0 | 0 | 0 | 1 | 3 | 0 | 1 | 1 | 1 |
| offer_sheet_matched | 0 | 0 | 0 | 0 | 1 | 3 | 0 | 1 | 1 | 0 |
| out_of_shape | 81 | 89 | 79 | 90 | 96 | 78 | 99 | 95 | 109 | 87 |
| owner_meeting | 12 | 17 | 21 | 26 | 21 | 10 | 23 | 8 | 12 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 25 | 28 | 32 | 34 | 29 | 31 | 25 | 26 | 26 |
| pick_traded | 268 | 222 | 201 | 219 | 202 | 235 | 199 | 222 | 240 | 211 |
| poach | 7 | 3 | 4 | 3 | 1 | 5 | 4 | 4 | 3 | 4 |
| position_change | 0 | 2 | 3 | 1 | 2 | 0 | 2 | 4 | 3 | 4 |
| potential_loss | 49 | 46 | 56 | 43 | 61 | 47 | 46 | 54 | 48 | 54 |
| practice_injury | 78 | 82 | 89 | 78 | 76 | 92 | 96 | 97 | 80 | 94 |
| practice_injury_knock | 46 | 47 | 53 | 46 | 57 | 58 | 52 | 52 | 47 | 54 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 136 | 130 | 122 | 119 | 137 | 113 | 133 | 136 | 120 | 135 |
| protect | 127 | 137 | 182 | 156 | 98 | 92 | 132 | 119 | 94 | 131 |
| release | 462 | 307 | 333 | 313 | 306 | 303 | 289 | 321 | 342 | 314 |
| release_ps | 61 | 67 | 81 | 86 | 70 | 95 | 76 | 82 | 97 | 87 |
| report_caught | 10 | 11 | 16 | 10 | 10 | 13 | 13 | 10 | 8 | 7 |
| report_reaction | 93 | 93 | 103 | 99 | 74 | 88 | 95 | 99 | 87 | 92 |
| reputation | 3 | 46 | 38 | 14 | 14 | 11 | 16 | 12 | 9 | 17 |
| reserve_did_not_report | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 254 | 267 | 252 | 258 | 266 | 257 | 284 | 286 | 246 | 268 |
| restructure | 17 | 27 | 17 | 8 | 15 | 11 | 37 | 15 | 14 | 8 |
| retire | 26 | 156 | 146 | 155 | 113 | 118 | 129 | 144 | 175 | 150 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 4 | 4 | 4 | 0 | 2 | 0 | 0 |
| scuffle | 0 | 5 | 4 | 3 | 3 | 0 | 2 | 1 | 2 | 2 |
| sign | 127 | 831 | 881 | 852 | 796 | 824 | 956 | 872 | 881 | 930 |
| sign_ps | 517 | 520 | 524 | 524 | 526 | 529 | 530 | 538 | 537 | 539 |
| tag | 255 | 237 | 235 | 225 | 225 | 230 | 234 | 232 | 236 | 226 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 1 | 0 |
| tag_extension | 0 | 11 | 10 | 6 | 5 | 6 | 2 | 2 | 3 | 5 |
| tag_franchise | 0 | 23 | 15 | 13 | 12 | 13 | 7 | 9 | 10 | 15 |
| talks_walked | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 1 | 1 |
| team_bonding | 0 | 30 | 30 | 32 | 29 | 30 | 32 | 31 | 31 | 30 |
| tender | 0 | 157 | 235 | 238 | 336 | 309 | 318 | 347 | 348 | 579 |
| trade | 88 | 65 | 56 | 55 | 56 | 77 | 48 | 65 | 70 | 50 |
| trade_acquire | 133 | 95 | 87 | 88 | 85 | 123 | 77 | 102 | 118 | 78 |
| trade_request | 6 | 16 | 17 | 14 | 13 | 17 | 20 | 18 | 16 | 13 |
| trade_request_withdrawn | 2 | 10 | 12 | 11 | 11 | 14 | 17 | 16 | 13 | 18 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 208 | 200 | 194 | 188 | 180 | 180 | 188 | 187 | 192 |
| verbal_agreement | 0 | 14 | 11 | 14 | 12 | 11 | 12 | 9 | 6 | 30 |
| verbal_fell_through | 0 | 1 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 933 | 1203 | 1361 | 1444 | 1428 | 1462 | 1617 | 1452 | 1501 | 1565 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 59 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 3 |
| Toronto Voyageurs | 62 | 0 (0) | 4 | 0 | 6 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 0 |
| Baltimore Harbormasters | 63 | 0 (0) | 6 | 0 | 4 |
| Pittsburgh Forge | 63 | 0 (0) | 7 | 0 | 3 |
| Cleveland Iron | 63 | 0 (0) | 8 | 0 | 1 |
| Miami Sol | 62 | 0 (0) | 5 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 2 |
| London Swans | 63 | 0 (0) | 5 | 0 | 5 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 7 |
| Paris Lumière | 63 | 0 (0) | 8 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 8 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 2 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 3 |
| Cincinnati Monarchs | 63 | 0 (0) | 9 | 0 | 1 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 2 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 1 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 6 |
| Houston Slicks | 62 | 0 (0) | 4 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 3 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 2 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 7 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 2 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | exit_interview | Cody Northwell | captain: wants a new contract |
| Feb 9 2037 | exit_interview | Marvin Anderson | no requests |
| Feb 9 2037 | exit_interview | Darrius Barkdale | captain: no requests |
| Feb 9 2037 | identity |  | Defensive powerhouse (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed; vision (No losing seasons: at least .500 every year for 3 seasons): missed -> standing Very low; pitch for facilities money accepted |
| Feb 9 2037 | gm_fired |  | the season review (Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed; vision (No losing seasons: at least .500 every year for 3 seasons): missed) |
| Feb 9 2037 | hc_fired |  | the season review (Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed; vision (No losing seasons: at least .500 every year for 3 seasons): missed) |
| Feb 9 2037 | futures | Nick Presmore |  |
| Feb 9 2037 | futures | Carson Radwin |  |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Tristan Deanlow |  |
| Feb 10 2037 | pro_bowl | DaMond Jacobs | DL |
| Feb 10 2037 | pro_bowl | Cody Northwell | DL |
| Feb 10 2037 | all_league | DaMond Jacobs | DL |
| Mar 9 2037 | extension | Jaxon Ralard | 5 more years at $3.10M a year |
| Mar 9 2037 | negotiation | Vincent Everman | won't re-sign: cooling-off: signed on Dec 21 2036 |
| Mar 9 2037 | extension | DaMond Jacobs | 4 more years at $45.5M a year |
| Mar 9 2037 | negotiation | Jauan Wallow | won't re-sign: cooling-off: signed on Oct 19 2036 |
| Mar 9 2037 | extension | Bruce Pickmore | 4 more years at $21.1M a year |
| Mar 9 2037 | negotiation | Mauricio Rutby | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | negotiation | Jaron Ramcombe | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | extension | Joe Falton | 5 more years at $3.60M a year |
| Mar 9 2037 | extension | Tobias Nyström | 5 more years at $32.6M a year |
| Mar 9 2037 | tender | Dennis Stokes | erfa: $1885K |
| Mar 9 2037 | tender | Anson Wadsley | erfa: $2260K |
| Mar 9 2037 | tender | Dararius Belworth | second_round: $11254K |
| Mar 9 2037 | tender | Marquise Mansland | erfa: $2135K |
| Mar 9 2037 | tender | Xavier Lamden | erfa: $1885K |
| Mar 9 2037 | tender | Daarius Bradard | original_round: $7117K |
| Mar 9 2037 | tender | Troy Darhurst | first_round: $15705K |
| Mar 9 2037 | tender | Shanvaun Wilkins | first_round: $15705K |
| Mar 9 2037 | tender | Nathan Claywick | first_round: $15705K |
| Mar 9 2037 | tender | Bailey McKee | erfa: $2135K |
| Mar 9 2037 | tender | Raphael Darden | erfa: $1885K |
| Mar 9 2037 | tender | Vincent Everman | erfa: $1885K |
| Mar 9 2037 | tender | Jaron Ramcombe | erfa: $2010K |
| Mar 9 2037 | tender | Jimmy Crawmont | erfa: $1885K |
| Mar 9 2037 | tender | Jahmal Claywood | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
