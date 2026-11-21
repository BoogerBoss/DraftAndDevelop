# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 130 | 134 | 120 | 139 | 118 | 120 | 134 | 136 | 108 | 134 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 271 | 289 | 278 | 283 | 282 | 268 | 307 | 298 | 264 | 279 |
| brawl | 0 | 0 | 2 | 4 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 31 | 31 | 38 | 36 | 25 | 31 | 33 | 34 | 29 | 42 |
| camp_injury_knock | 16 | 19 | 22 | 15 | 19 | 12 | 12 | 24 | 18 | 27 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 220 | 219 | 298 | 368 | 360 | 302 | 333 | 368 | 338 | 418 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 813 | 1008 | 1095 | 1149 | 1132 | 1095 | 1136 | 1106 | 1095 | 1111 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 3 | 8 | 11 | 9 | 25 | 15 | 9 | 17 | 7 | 14 |
| conduct_fine | 113 | 128 | 134 | 127 | 110 | 122 | 121 | 135 | 145 | 126 |
| contract_expired | 0 | 407 | 333 | 295 | 290 | 292 | 293 | 279 | 275 | 276 |
| core_extension | 7 | 11 | 5 | 22 | 18 | 7 | 12 | 5 | 9 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 292 | 293 | 292 | 290 | 294 | 291 | 290 | 289 |
| elevate | 202 | 200 | 186 | 187 | 170 | 166 | 186 | 251 | 194 | 222 |
| escalator | 0 | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 0 |
| exit_interview | 81 | 101 | 99 | 94 | 97 | 97 | 96 | 97 | 92 | 98 |
| extension | 8 | 185 | 189 | 169 | 216 | 163 | 181 | 154 | 173 | 349 |
| facility_order | 0 | 21 | 22 | 22 | 21 | 24 | 28 | 29 | 24 | 25 |
| facility_ready | 0 | 21 | 22 | 22 | 21 | 24 | 28 | 29 | 24 | 25 |
| flagrant_fine | 132 | 118 | 113 | 138 | 130 | 133 | 114 | 102 | 131 | 135 |
| front_load | 50 | 86 | 100 | 186 | 160 | 128 | 121 | 119 | 205 | 207 |
| futures | 316 | 318 | 320 | 320 | 312 | 319 | 320 | 318 | 320 | 320 |
| gm_fired | 3 | 5 | 4 | 9 | 1 | 6 | 0 | 5 | 5 | 1 |
| hc_fired | 0 | 3 | 3 | 7 | 1 | 2 | 0 | 3 | 4 | 0 |
| hold_in | 1 | 2 | 3 | 2 | 3 | 3 | 6 | 4 | 2 | 3 |
| holdout | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 3 | 3 | 2 | 4 | 3 | 6 | 4 | 2 | 3 |
| identity | 10 | 26 | 26 | 25 | 28 | 29 | 30 | 31 | 31 | 31 |
| injury | 814 | 794 | 772 | 824 | 788 | 821 | 815 | 855 | 740 | 782 |
| injury_aggravated | 27 | 16 | 19 | 17 | 15 | 9 | 24 | 19 | 14 | 16 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_practice | 11 | 13 | 12 | 7 | 7 | 4 | 11 | 7 | 9 | 10 |
| june1_tender | 0 | 0 | 3 | 9 | 9 | 6 | 4 | 9 | 7 | 3 |
| knock | 495 | 502 | 477 | 482 | 479 | 493 | 508 | 455 | 479 | 496 |
| league_incident | 26 | 32 | 34 | 28 | 22 | 24 | 29 | 26 | 26 | 37 |
| league_ruling | 26 | 32 | 34 | 28 | 22 | 24 | 29 | 26 | 26 | 37 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 96 | 101 | 97 | 79 | 108 | 94 | 99 | 101 | 196 |
| offer_sheet | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 |
| offer_sheet_matched | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 |
| out_of_shape | 86 | 76 | 77 | 85 | 90 | 72 | 92 | 102 | 102 | 85 |
| owner_meeting | 16 | 16 | 21 | 17 | 9 | 18 | 19 | 32 | 16 | 16 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 30 | 26 | 30 | 26 | 33 | 29 | 29 | 29 | 27 |
| pick_traded | 232 | 231 | 225 | 223 | 241 | 239 | 222 | 244 | 241 | 215 |
| poach | 10 | 4 | 2 | 5 | 2 | 3 | 3 | 0 | 1 | 0 |
| position_change | 0 | 5 | 3 | 1 | 3 | 0 | 2 | 6 | 3 | 5 |
| potential_loss | 44 | 52 | 54 | 45 | 55 | 71 | 49 | 54 | 45 | 47 |
| practice_injury | 75 | 93 | 83 | 72 | 93 | 80 | 77 | 90 | 91 | 87 |
| practice_injury_knock | 34 | 54 | 46 | 38 | 51 | 65 | 52 | 44 | 47 | 39 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 113 | 133 | 120 | 120 | 133 | 104 | 119 | 125 | 125 | 107 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 524 | 333 | 309 | 294 | 292 | 302 | 307 | 307 | 315 | 297 |
| release_ps | 79 | 66 | 82 | 75 | 72 | 97 | 82 | 86 | 85 | 107 |
| report_fine | 12 | 11 | 12 | 8 | 27 | 19 | 10 | 9 | 18 | 12 |
| report_reaction | 96 | 101 | 100 | 89 | 98 | 111 | 94 | 93 | 94 | 108 |
| reputation | 6 | 48 | 34 | 23 | 16 | 20 | 19 | 20 | 15 | 9 |
| reserve_did_not_report | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 251 | 269 | 266 | 275 | 266 | 251 | 285 | 280 | 241 | 261 |
| restructure | 12 | 17 | 19 | 10 | 31 | 14 | 18 | 14 | 19 | 4 |
| retire | 21 | 158 | 152 | 143 | 136 | 148 | 134 | 158 | 186 | 173 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 1 | 8 | 5 | 3 | 11 | 1 | 6 | 4 |
| scuffle | 0 | 5 | 3 | 0 | 0 | 2 | 4 | 3 | 2 | 1 |
| sign | 247 | 847 | 797 | 772 | 768 | 747 | 812 | 742 | 726 | 758 |
| sign_ps | 518 | 521 | 524 | 520 | 519 | 523 | 524 | 529 | 531 | 534 |
| tag | 253 | 232 | 230 | 223 | 225 | 226 | 229 | 219 | 223 | 225 |
| tag_broken | 0 | 1 | 0 | 0 | 0 | 1 | 2 | 0 | 1 | 1 |
| tag_franchise | 0 | 17 | 19 | 13 | 13 | 10 | 4 | 6 | 8 | 11 |
| team_bonding | 0 | 32 | 29 | 32 | 30 | 31 | 30 | 32 | 31 | 30 |
| tender | 0 | 139 | 220 | 241 | 296 | 309 | 287 | 303 | 324 | 564 |
| trade | 70 | 68 | 59 | 63 | 78 | 78 | 66 | 80 | 70 | 55 |
| trade_acquire | 110 | 94 | 94 | 103 | 123 | 119 | 105 | 129 | 113 | 93 |
| trade_request | 7 | 16 | 18 | 9 | 20 | 18 | 21 | 10 | 15 | 11 |
| trade_request_withdrawn | 3 | 10 | 15 | 13 | 10 | 16 | 17 | 18 | 11 | 8 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 193 | 190 | 184 | 176 | 183 | 176 | 173 | 176 | 190 |
| verbal_agreement | 0 | 13 | 11 | 6 | 5 | 7 | 9 | 6 | 6 | 26 |
| verbal_fell_through | 0 | 1 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 1033 | 1227 | 1393 | 1517 | 1492 | 1397 | 1469 | 1474 | 1433 | 1529 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 5 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 5 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 2 | 0 | 7 |
| Pittsburgh Forge | 63 | 0 (0) | 9 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 1 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 5 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 4 |
| London Swans | 63 | 0 (0) | 8 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 8 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 3 | 0 | 8 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 1 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 2 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 3 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 5 |
| Bay Area Fog | 63 | 0 (0) | 2 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 3 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | flagrant_fine | Jake Rockburn | league fine $30000 (repeat: doubled) |
| Dec 28 2036 | waive | Darvon Bridgeby | made room for an IR return |
| Dec 28 2036 | activate | Tremari Selard |  |
| Dec 29 2036 | cleared_waivers | Darvon Bridgeby |  |
| Feb 9 2037 | exit_interview | Emerson Stoneley | captain: no requests |
| Feb 9 2037 | exit_interview | Calvin Clayworth | captain: no requests |
| Feb 9 2037 | exit_interview | Tremari Selard | captain: no requests |
| Feb 9 2037 | identity |  | Big spenders (established) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing High; pitch for facilities money accepted |
| Feb 9 2037 | futures | Jahmal Claywood |  |
| Feb 9 2037 | futures | Wade Edson |  |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Mateo Goldberg |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Desean Branby |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Tristan Deanlow |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Darmond Weber |  |
| Feb 9 2037 | release_ps | Hudson Westwick | season over |
| Feb 9 2037 | release_ps | Jayquan Bishop | season over |
| Feb 9 2037 | release_ps | Carlos Hammont | season over |
| Feb 10 2037 | pro_bowl | Ezekiel Crossard | S |
| Mar 9 2037 | extension | Vincent Everman | 6 more years at $1.70M a year |
| Mar 9 2037 | extension | Tremari Selard | 2 more years at $33.5M a year |
| Mar 9 2037 | extension | Dade Odom | 5 more years at $9.10M a year |
| Mar 9 2037 | extension | Shanvaun Wilkins | 4 more years at $15.5M a year |
| Mar 9 2037 | extension | Danny Okafor | 6 more years at $4.00M a year |
| Mar 9 2037 | extension | Rhett Warhurst | 4 more years at $22.7M a year |
| Mar 9 2037 | negotiation | Desean Farnmore | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | negotiation | Terandre Whitton | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | extension | Alonzo Summers | 3 more years at $15.0M a year |
| Mar 9 2037 | negotiation | Norman Rallow | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | negotiation | Kerius Greycott | won't re-sign: cooling-off: signed on Sep 28 2036 |
| Mar 9 2037 | tender | Kamari Burridge | erfa: $2145K |
| Mar 9 2037 | tender | Forrest Medworth | erfa: $1890K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15767K |
| Mar 9 2037 | tender | Norman Rallow | erfa: $2270K |
| Mar 9 2037 | tender | Darmarcus Redcott | erfa: $2145K |
| Mar 9 2037 | tender | Desean Farnmore | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
