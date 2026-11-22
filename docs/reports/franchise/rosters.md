# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 137 | 127 | 129 | 131 | 116 | 116 | 130 | 134 | 116 | 156 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 286 | 271 | 297 | 287 | 277 | 267 | 304 | 298 | 270 | 304 |
| brawl | 0 | 0 | 1 | 4 | 1 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 30 | 33 | 38 | 34 | 27 | 29 | 33 | 33 | 30 | 47 |
| camp_injury_knock | 17 | 17 | 22 | 17 | 18 | 14 | 12 | 25 | 17 | 22 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 116 | 190 | 202 | 246 | 233 | 227 | 301 | 221 | 270 | 339 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 797 | 1068 | 1171 | 1185 | 1171 | 1240 | 1243 | 1274 | 1210 | 1282 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 11 | 7 | 11 | 7 | 12 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 10 | 17 | 20 | 19 | 17 | 12 | 21 | 17 | 17 |
| conduct_fine | 114 | 134 | 132 | 122 | 124 | 123 | 128 | 138 | 143 | 139 |
| contract_expired | 0 | 398 | 326 | 315 | 295 | 323 | 349 | 300 | 332 | 289 |
| core_extension | 7 | 9 | 8 | 19 | 16 | 10 | 12 | 6 | 6 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 292 | 291 | 291 | 291 | 289 | 289 | 289 | 293 |
| elevate | 173 | 238 | 195 | 157 | 171 | 185 | 184 | 186 | 183 | 198 |
| escalator | 0 | 0 | 0 | 2 | 0 | 1 | 1 | 0 | 0 | 2 |
| exit_interview | 86 | 90 | 96 | 100 | 90 | 92 | 110 | 94 | 94 | 96 |
| extension | 8 | 189 | 220 | 153 | 210 | 199 | 183 | 203 | 210 | 317 |
| facility_order | 0 | 21 | 19 | 21 | 20 | 23 | 27 | 26 | 25 | 22 |
| facility_ready | 0 | 21 | 19 | 21 | 20 | 23 | 27 | 26 | 25 | 22 |
| flagrant_fine | 132 | 118 | 112 | 137 | 129 | 132 | 113 | 102 | 128 | 136 |
| front_load | 41 | 67 | 57 | 105 | 84 | 94 | 97 | 117 | 169 | 141 |
| futures | 318 | 311 | 311 | 319 | 316 | 316 | 319 | 311 | 316 | 319 |
| gm_fired | 3 | 5 | 3 | 4 | 3 | 3 | 4 | 3 | 7 | 2 |
| hc_fired | 0 | 3 | 3 | 1 | 1 | 2 | 1 | 2 | 3 | 1 |
| hold_in | 0 | 4 | 1 | 3 | 5 | 2 | 4 | 3 | 0 | 3 |
| holdout | 1 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 4 | 1 | 3 | 6 | 3 | 4 | 3 | 0 | 3 |
| identity | 6 | 24 | 24 | 29 | 24 | 24 | 31 | 31 | 30 | 32 |
| injury | 808 | 825 | 784 | 811 | 781 | 801 | 829 | 850 | 747 | 791 |
| injury_aggravated | 21 | 17 | 17 | 19 | 13 | 13 | 29 | 23 | 11 | 20 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 1 |
| joint_practice | 11 | 12 | 13 | 10 | 10 | 5 | 8 | 7 | 9 | 9 |
| june1_tender | 0 | 0 | 2 | 7 | 4 | 3 | 6 | 5 | 6 | 4 |
| knock | 501 | 489 | 477 | 501 | 489 | 523 | 523 | 453 | 486 | 489 |
| league_incident | 29 | 33 | 32 | 26 | 29 | 29 | 40 | 23 | 30 | 46 |
| league_ruling | 29 | 33 | 32 | 26 | 29 | 29 | 40 | 23 | 30 | 46 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 129 | 111 | 112 | 100 | 103 | 114 | 109 | 122 | 203 |
| offer_sheet | 0 | 0 | 1 | 0 | 1 | 2 | 1 | 0 | 2 | 0 |
| offer_sheet_matched | 0 | 0 | 1 | 0 | 1 | 2 | 1 | 0 | 2 | 0 |
| out_of_shape | 88 | 89 | 74 | 77 | 89 | 77 | 100 | 95 | 102 | 84 |
| owner_meeting | 12 | 16 | 20 | 20 | 13 | 31 | 29 | 25 | 18 | 13 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 27 | 25 | 33 | 29 | 26 | 33 | 32 | 23 | 26 |
| pick_traded | 271 | 234 | 213 | 213 | 240 | 229 | 197 | 221 | 211 | 187 |
| poach | 8 | 5 | 4 | 0 | 4 | 6 | 2 | 4 | 1 | 1 |
| position_change | 0 | 5 | 3 | 3 | 1 | 2 | 2 | 4 | 3 | 4 |
| potential_loss | 44 | 47 | 60 | 52 | 61 | 59 | 56 | 51 | 46 | 49 |
| practice_injury | 80 | 81 | 99 | 77 | 103 | 80 | 78 | 81 | 76 | 82 |
| practice_injury_knock | 45 | 64 | 62 | 54 | 60 | 62 | 56 | 45 | 42 | 56 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 135 | 142 | 139 | 121 | 121 | 108 | 120 | 133 | 124 | 114 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 448 | 296 | 330 | 277 | 282 | 308 | 274 | 339 | 357 | 313 |
| release_ps | 57 | 63 | 70 | 84 | 81 | 99 | 87 | 88 | 94 | 101 |
| report_caught | 13 | 4 | 16 | 13 | 12 | 15 | 11 | 14 | 12 | 12 |
| report_reaction | 100 | 100 | 93 | 90 | 82 | 114 | 95 | 105 | 72 | 88 |
| reputation | 7 | 45 | 43 | 16 | 13 | 19 | 11 | 11 | 15 | 18 |
| reserve_did_not_report | 1 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 267 | 259 | 280 | 269 | 261 | 250 | 284 | 278 | 256 | 282 |
| restructure | 15 | 6 | 28 | 14 | 25 | 25 | 21 | 28 | 15 | 7 |
| retire | 33 | 155 | 152 | 131 | 120 | 118 | 139 | 139 | 191 | 165 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 10 | 4 | 3 | 0 | 4 | 3 | 6 |
| scuffle | 0 | 3 | 4 | 1 | 1 | 4 | 2 | 0 | 2 | 3 |
| sign | 145 | 844 | 877 | 810 | 802 | 903 | 941 | 934 | 951 | 942 |
| sign_ps | 518 | 521 | 524 | 524 | 522 | 529 | 528 | 536 | 535 | 535 |
| tag | 250 | 225 | 233 | 219 | 225 | 235 | 241 | 232 | 232 | 219 |
| tag_broken | 1 | 0 | 1 | 0 | 1 | 2 | 0 | 1 | 1 | 1 |
| tag_extension | 0 | 13 | 14 | 4 | 7 | 5 | 1 | 1 | 7 | 5 |
| tag_franchise | 0 | 22 | 21 | 11 | 15 | 10 | 8 | 9 | 8 | 19 |
| talks_walked | 0 | 0 | 0 | 1 | 0 | 1 | 2 | 0 | 2 | 0 |
| team_bonding | 0 | 29 | 32 | 29 | 29 | 30 | 30 | 32 | 32 | 28 |
| tender | 0 | 171 | 250 | 266 | 351 | 300 | 324 | 348 | 319 | 676 |
| trade | 98 | 77 | 56 | 52 | 78 | 68 | 53 | 64 | 57 | 40 |
| trade_acquire | 156 | 112 | 94 | 86 | 113 | 113 | 83 | 98 | 93 | 66 |
| trade_request | 6 | 8 | 17 | 10 | 15 | 18 | 33 | 18 | 15 | 6 |
| trade_request_withdrawn | 3 | 5 | 13 | 12 | 9 | 9 | 26 | 19 | 16 | 11 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 202 | 192 | 191 | 184 | 200 | 191 | 199 | 188 | 200 |
| verbal_agreement | 0 | 11 | 11 | 8 | 3 | 15 | 8 | 10 | 10 | 26 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 913 | 1258 | 1373 | 1431 | 1404 | 1467 | 1544 | 1495 | 1480 | 1621 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 62 | 0 (0) | 5 | 0 | 7 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 8 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 1 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 2 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 4 |
| London Swans | 63 | 0 (0) | 6 | 0 | 6 |
| Munich Monks | 63 | 0 (0) | 7 | 0 | 7 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 6 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 8 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 6 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 10 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 0 | 0 | 4 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 1 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 1 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 6 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 2 | 0 | 6 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 5 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | identity |  | Cutthroat (emerging) |
| Feb 9 2037 | owner_review |  | Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed; The owner's condition: win at least 9 games: met -> standing Neutral; pitch for facilities money accepted |
| Feb 9 2037 | futures | Danny Okafor |  |
| Feb 9 2037 | futures | Kenshawn Wardcombe |  |
| Feb 9 2037 | futures | Kenvin Fairlow |  |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Tresean Saxson |  |
| Feb 9 2037 | futures | Ignacio Sherward |  |
| Feb 9 2037 | futures | Quinrius Eastley |  |
| Feb 9 2037 | futures | Darmarcus Kingsard |  |
| Mar 3 2037 | tag_franchise | Benjamin Southcombe | $98.1M for 2037 |
| Mar 9 2037 | extension | Ryan Ellworth | 5 more years at $60.8M a year |
| Mar 9 2037 | extension | Alfred Pemden | 6 more years at $15.4M a year |
| Mar 9 2037 | extension | Greg Teague | 5 more years at $16.8M a year |
| Mar 9 2037 | extension | Cole Rutbrook | 5 more years at $28.2M a year |
| Mar 9 2037 | extension | Terry Lockbrook | 4 more years at $29.8M a year |
| Mar 9 2037 | extension | Lucas Fairer | 2 more years at $18.5M a year |
| Mar 9 2037 | extension | Dade Odom | 5 more years at $5.80M a year |
| Mar 9 2037 | negotiation | Quinarius Halburn | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | negotiation | Darshawn Belhurst | won't re-sign: cooling-off: signed on Oct 14 2036 |
| Mar 9 2037 | negotiation | Jarvis Sherbrook | won't re-sign: cooling-off: signed on Nov 2 2036 |
| Mar 9 2037 | extension | Bruno Fairstone | 4 more years at $3.60M a year |
| Mar 9 2037 | tender | Duke Ellhurst | erfa: $2265K |
| Mar 9 2037 | tender | Shanvin Hooper | second_round: $11262K |
| Mar 9 2037 | tender | LaRell Bridgewin | erfa: $2140K |
| Mar 9 2037 | tender | Chauncey Marby | second_round: $11262K |
| Mar 9 2037 | tender | Raul Sandhurst | second_round: $11262K |
| Mar 9 2037 | tender | Quinvon Fairberg | second_round: $11262K |
| Mar 9 2037 | tender | LaRon Hatherton | first_round: $15716K |
| Mar 9 2037 | tender | Jajuan Eastburn | erfa: $2140K |
| Mar 9 2037 | tender | Olu Hayson | erfa: $2140K |
| Mar 9 2037 | tender | Bruce Ralwin | second_round: $11262K |
| Mar 9 2037 | tender | Adam Blackland | first_round: $15716K |
| Mar 9 2037 | tender | Shanvaun Wilkins | first_round: $15716K |
| Mar 9 2037 | tender | Quinarius Halburn | erfa: $2010K |
| Mar 9 2037 | tender | Jarvis Sherbrook | erfa: $2010K |
| Mar 9 2037 | tender | Darshawn Belhurst | erfa: $2010K |
| Mar 9 2037 | tender | Steven Midbrook | erfa: $1885K |
| Mar 9 2037 | tender | Arthur Shawworth | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
