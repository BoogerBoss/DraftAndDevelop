# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 134 | 128 | 111 | 129 | 93 | 110 | 132 | 129 | 112 | 136 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 270 | 279 | 261 | 264 | 255 | 264 | 291 | 297 | 270 | 291 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| camp_injury | 30 | 33 | 40 | 33 | 25 | 30 | 33 | 32 | 29 | 43 |
| camp_injury_knock | 17 | 18 | 19 | 18 | 20 | 13 | 12 | 26 | 19 | 27 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 193 | 231 | 314 | 430 | 367 | 320 | 345 | 375 | 402 | 362 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 790 | 986 | 1171 | 1183 | 1139 | 1176 | 1192 | 1185 | 1191 | 1273 |
| college_injury | 7 | 3 | 10 | 5 | 3 | 12 | 6 | 11 | 8 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 4 | 13 | 13 | 18 | 18 | 20 | 14 | 21 | 16 | 17 |
| conduct_fine | 113 | 125 | 135 | 105 | 117 | 117 | 115 | 133 | 141 | 136 |
| contract_expired | 0 | 399 | 346 | 332 | 306 | 349 | 368 | 341 | 317 | 299 |
| core_extension | 9 | 11 | 6 | 21 | 12 | 10 | 13 | 4 | 6 | 10 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 291 | 292 | 293 | 294 | 294 | 294 | 294 |
| elevate | 231 | 184 | 204 | 144 | 171 | 180 | 173 | 196 | 203 | 186 |
| escalator | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 0 | 0 | 0 |
| exit_interview | 82 | 98 | 98 | 94 | 96 | 98 | 103 | 102 | 98 | 90 |
| extension | 10 | 179 | 191 | 128 | 202 | 156 | 189 | 189 | 197 | 314 |
| facility_order | 0 | 21 | 20 | 23 | 20 | 25 | 28 | 28 | 23 | 21 |
| facility_ready | 0 | 21 | 20 | 23 | 20 | 25 | 28 | 28 | 23 | 21 |
| flagrant_fine | 132 | 119 | 114 | 143 | 132 | 128 | 114 | 97 | 131 | 136 |
| front_load | 42 | 64 | 74 | 143 | 108 | 145 | 153 | 111 | 160 | 152 |
| futures | 319 | 318 | 318 | 318 | 314 | 320 | 318 | 319 | 316 | 319 |
| gm_fired | 2 | 3 | 5 | 5 | 1 | 6 | 2 | 5 | 2 | 1 |
| hc_fired | 0 | 1 | 2 | 4 | 1 | 3 | 1 | 2 | 2 | 0 |
| hold_in | 0 | 3 | 1 | 5 | 5 | 5 | 9 | 5 | 4 | 3 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 3 | 1 | 5 | 6 | 5 | 9 | 5 | 4 | 3 |
| identity | 6 | 24 | 27 | 30 | 30 | 31 | 30 | 30 | 32 | 31 |
| injury | 808 | 817 | 779 | 827 | 780 | 777 | 830 | 817 | 764 | 799 |
| injury_aggravated | 14 | 18 | 14 | 21 | 14 | 10 | 26 | 15 | 18 | 21 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 11 | 9 | 11 | 6 | 12 | 7 | 11 | 10 |
| june1_tender | 0 | 0 | 2 | 1 | 4 | 3 | 3 | 5 | 6 | 4 |
| knock | 501 | 477 | 490 | 476 | 487 | 537 | 542 | 477 | 479 | 487 |
| league_incident | 31 | 30 | 29 | 22 | 25 | 26 | 37 | 25 | 25 | 38 |
| league_ruling | 31 | 30 | 29 | 22 | 25 | 26 | 37 | 25 | 25 | 38 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 90 | 96 | 95 | 104 | 104 | 97 | 107 | 107 | 197 |
| offer_sheet | 0 | 3 | 1 | 1 | 1 | 2 | 0 | 0 | 0 | 0 |
| offer_sheet_matched | 0 | 2 | 1 | 1 | 0 | 2 | 0 | 0 | 0 | 0 |
| out_of_shape | 83 | 87 | 69 | 88 | 104 | 76 | 93 | 92 | 117 | 88 |
| owner_meeting | 16 | 19 | 19 | 20 | 19 | 28 | 17 | 26 | 17 | 14 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 28 | 29 | 25 | 26 | 32 | 30 | 29 | 24 | 27 |
| pick_traded | 210 | 263 | 204 | 255 | 270 | 268 | 235 | 252 | 265 | 218 |
| poach | 13 | 6 | 7 | 2 | 2 | 3 | 3 | 2 | 2 | 3 |
| position_change | 0 | 5 | 2 | 2 | 2 | 0 | 2 | 2 | 5 | 4 |
| potential_loss | 43 | 47 | 50 | 52 | 55 | 52 | 54 | 46 | 52 | 49 |
| practice_injury | 83 | 69 | 91 | 79 | 95 | 77 | 79 | 82 | 79 | 90 |
| practice_injury_knock | 52 | 58 | 56 | 46 | 47 | 57 | 61 | 41 | 50 | 53 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 127 | 119 | 125 | 103 | 102 | 99 | 126 | 126 | 138 | 118 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 482 | 314 | 352 | 336 | 285 | 290 | 277 | 321 | 340 | 316 |
| release_ps | 59 | 77 | 75 | 99 | 104 | 106 | 83 | 86 | 84 | 103 |
| report_fine | 11 | 17 | 18 | 15 | 14 | 21 | 16 | 17 | 12 | 12 |
| report_reaction | 80 | 89 | 106 | 101 | 92 | 105 | 109 | 93 | 84 | 93 |
| reputation | 3 | 56 | 43 | 13 | 19 | 14 | 21 | 7 | 17 | 12 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 256 | 265 | 245 | 246 | 240 | 252 | 280 | 281 | 245 | 273 |
| restructure | 18 | 9 | 22 | 10 | 11 | 11 | 11 | 6 | 20 | 6 |
| retire | 38 | 160 | 159 | 147 | 118 | 108 | 141 | 148 | 189 | 143 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 3 | 7 | 13 | 7 | 4 | 4 | 9 |
| scuffle | 0 | 5 | 4 | 2 | 1 | 0 | 1 | 0 | 4 | 0 |
| sign | 161 | 821 | 900 | 896 | 822 | 872 | 874 | 897 | 865 | 953 |
| sign_ps | 518 | 520 | 525 | 522 | 522 | 528 | 530 | 533 | 540 | 543 |
| tag | 252 | 231 | 231 | 222 | 221 | 228 | 226 | 253 | 228 | 221 |
| tag_broken | 0 | 1 | 0 | 0 | 1 | 2 | 0 | 1 | 0 | 2 |
| tag_franchise | 0 | 18 | 17 | 11 | 13 | 13 | 9 | 1 | 2 | 11 |
| talks_walked | 0 | 1 | 0 | 0 | 1 | 2 | 0 | 0 | 1 | 2 |
| team_bonding | 0 | 32 | 30 | 30 | 31 | 30 | 31 | 32 | 32 | 31 |
| tender | 0 | 153 | 232 | 247 | 304 | 294 | 312 | 333 | 316 | 635 |
| trade | 58 | 85 | 57 | 84 | 82 | 81 | 69 | 89 | 84 | 53 |
| trade_acquire | 96 | 111 | 80 | 132 | 119 | 128 | 105 | 135 | 126 | 88 |
| trade_request | 6 | 14 | 13 | 12 | 10 | 13 | 15 | 51 | 15 | 10 |
| trade_request_withdrawn | 3 | 6 | 11 | 13 | 7 | 13 | 7 | 35 | 22 | 16 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 206 | 195 | 185 | 171 | 179 | 184 | 181 | 201 | 189 |
| verbal_agreement | 0 | 12 | 14 | 8 | 8 | 7 | 13 | 9 | 16 | 31 |
| verbal_fell_through | 0 | 1 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 983 | 1217 | 1485 | 1613 | 1506 | 1496 | 1537 | 1560 | 1593 | 1635 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 4 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 5 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 2 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 0 |
| Baltimore Harbormasters | 63 | 0 (0) | 2 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 7 |
| Cleveland Iron | 63 | 0 (0) | 1 | 0 | 4 |
| Miami Sol | 62 | 0 (0) | 10 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 6 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 5 |
| London Swans | 63 | 0 (0) | 4 | 0 | 6 |
| Munich Monks | 63 | 0 (0) | 7 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 8 | 0 | 7 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 4 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 2 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 11 | 0 | 1 |
| Kansas City Twisters | 63 | 0 (0) | 0 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 2 | 0 | 4 |
| Denver Prospectors | 63 | 0 (0) | 2 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 2 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 6 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 2 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 3 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 11 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 8 2037 | waive | Marlon Coleings | made room for an IR return |
| Feb 8 2037 | sign | Darvin Lamsley | 1 yr, $2015K a year |
| Feb 9 2037 | reputation |  | now known as: cuts_injured |
| Feb 9 2037 | exit_interview | Rhett Warhurst | captain: no requests |
| Feb 9 2037 | exit_interview | Darandre Holfield | captain: no requests |
| Feb 9 2037 | exit_interview | Callum Ellwin | captain: no requests |
| Feb 9 2037 | identity |  | Win-now (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Devonte Wadhurst |  |
| Feb 9 2037 | futures | Monroe Millham |  |
| Feb 9 2037 | futures | Mateo Goldberg |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Benicio Whitwood |  |
| Feb 9 2037 | futures | Danny Foxland |  |
| Feb 9 2037 | futures | Gerardo Wardden |  |
| Feb 9 2037 | futures | Ted Birchstone |  |
| Feb 9 2037 | cleared_waivers | Marlon Coleings |  |
| Feb 10 2037 | pro_bowl | Keandre Jefferson | CB |
| Feb 10 2037 | pro_bowl | Reece Pineton | S |
| Mar 9 2037 | extension | Chase Foxfield | 2 more years at $26.2M a year |
| Mar 9 2037 | extension | Micah Garrcombe | 3 more years at $15.5M a year |
| Mar 9 2037 | negotiation | Marron Marstone | won't re-sign: cooling-off: signed on Oct 19 2036 |
| Mar 9 2037 | extension | Isiah Burings | 2 more years at $19.6M a year |
| Mar 9 2037 | negotiation | Felix Fraser | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | extension | Duke Fenlow | 3 more years at $13.4M a year |
| Mar 9 2037 | extension | DeMar Sherwood | 2 more years at $7.60M a year |
| Mar 9 2037 | negotiation | Feleti Macklin | won't re-sign: cooling-off: signed on Sep 21 2036 |
| Mar 9 2037 | tender | Darvin Lamsley | original_round: $7130K |
| Mar 9 2037 | tender | Felix Fraser | erfa: $2015K |
| Mar 9 2037 | tender | Darvin Paul | erfa: $1890K |
| Mar 9 2037 | tender | Kenvin Fairlow | erfa: $1890K |
| Mar 9 2037 | tender | Bruno Fairstone | erfa: $2015K |
| Mar 9 2037 | tender | Shanvaun Wilkins | first_round: $15732K |
| Mar 9 2037 | tender | Danny Okafor | erfa: $1890K |
| Mar 9 2037 | tender | Zach Wildale | erfa: $2015K |
| Mar 9 2037 | tender | Rasheed Ashstone | erfa: $1890K |
| Mar 9 2037 | tender | Darmarcus Redcott | erfa: $2140K |
| Mar 9 2037 | verbal_agreement | Vincent Kingsberg | agreed terms: $35602K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
