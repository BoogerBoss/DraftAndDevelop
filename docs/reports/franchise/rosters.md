# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 125 | 113 | 117 | 126 | 120 | 114 | 128 | 127 | 106 | 130 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| brawl | 0 | 0 | 0 | 2 | 2 | 0 | 1 | 0 | 0 | 2 |
| camp_injury | 30 | 33 | 38 | 36 | 27 | 31 | 32 | 37 | 30 | 46 |
| camp_injury_knock | 19 | 15 | 21 | 16 | 19 | 12 | 12 | 21 | 18 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 182 | 194 | 200 | 229 | 208 | 216 | 188 | 213 | 203 | 188 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 661 | 937 | 1058 | 1112 | 1079 | 1144 | 1126 | 1082 | 1092 | 1085 |
| college_injury | 7 | 4 | 8 | 6 | 6 | 8 | 8 | 10 | 10 | 14 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 111 | 119 | 137 | 113 | 132 | 120 | 113 | 149 | 136 | 136 |
| contract_expired | 0 | 352 | 356 | 320 | 352 | 388 | 396 | 340 | 369 | 356 |
| core_extension | 12 | 7 | 5 | 29 | 7 | 21 | 25 | 15 | 22 | 17 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 316 | 335 | 318 | 309 | 279 | 340 | 291 | 306 | 293 | 363 |
| escalator | 0 | 0 | 0 | 0 | 1 | 4 | 2 | 1 | 3 | 0 |
| exit_interview | 91 | 100 | 94 | 97 | 106 | 98 | 94 | 99 | 99 | 92 |
| extension | 15 | 203 | 127 | 155 | 156 | 162 | 137 | 107 | 148 | 280 |
| facility_order | 0 | 21 | 23 | 19 | 22 | 22 | 25 | 27 | 25 | 21 |
| facility_ready | 0 | 21 | 23 | 19 | 22 | 22 | 25 | 27 | 25 | 21 |
| flagrant_fine | 132 | 123 | 114 | 137 | 131 | 132 | 115 | 99 | 132 | 136 |
| front_load | 24 | 54 | 29 | 39 | 32 | 46 | 33 | 31 | 37 | 52 |
| futures | 318 | 320 | 319 | 319 | 320 | 319 | 319 | 319 | 320 | 319 |
| gm_fired | 4 | 4 | 3 | 3 | 7 | 5 | 6 | 4 | 4 | 5 |
| hc_fired | 0 | 1 | 2 | 2 | 6 | 3 | 5 | 1 | 4 | 4 |
| hold_in | 2 | 2 | 3 | 3 | 3 | 4 | 5 | 7 | 6 | 6 |
| holdout | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 2 | 2 | 4 | 3 | 3 | 4 | 5 | 7 | 6 | 6 |
| identity | 23 | 22 | 26 | 27 | 29 | 30 | 31 | 32 | 32 | 31 |
| injury | 808 | 813 | 796 | 824 | 786 | 828 | 861 | 822 | 753 | 787 |
| injury_aggravated | 27 | 18 | 16 | 27 | 24 | 17 | 32 | 18 | 22 | 23 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 12 | 11 | 11 | 11 | 11 | 5 | 11 | 7 | 8 | 10 |
| june1_tender | 0 | 0 | 0 | 4 | 2 | 3 | 1 | 3 | 1 | 0 |
| knock | 494 | 496 | 475 | 473 | 488 | 495 | 490 | 482 | 468 | 488 |
| league_incident | 28 | 28 | 33 | 26 | 27 | 23 | 26 | 21 | 27 | 38 |
| league_ruling | 28 | 28 | 33 | 26 | 27 | 23 | 26 | 21 | 27 | 38 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 79 | 75 | 81 | 90 | 81 | 85 | 93 | 93 | 153 |
| offer_sheet | 0 | 6 | 1 | 3 | 3 | 5 | 2 | 1 | 0 | 2 |
| offer_sheet_matched | 0 | 5 | 1 | 3 | 3 | 4 | 2 | 1 | 0 | 1 |
| out_of_shape | 76 | 78 | 80 | 76 | 94 | 81 | 93 | 101 | 106 | 82 |
| owner_meeting | 12 | 14 | 22 | 16 | 22 | 17 | 14 | 20 | 13 | 16 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 26 | 25 | 24 | 31 | 27 | 30 | 24 | 30 | 24 |
| pick_traded | 232 | 211 | 171 | 209 | 224 | 226 | 230 | 223 | 213 | 240 |
| poach | 1 | 0 | 2 | 2 | 1 | 1 | 1 | 5 | 5 | 0 |
| position_change | 0 | 2 | 4 | 2 | 4 | 1 | 0 | 1 | 3 | 3 |
| practice_injury | 85 | 79 | 83 | 84 | 93 | 76 | 73 | 92 | 85 | 93 |
| practice_injury_knock | 58 | 62 | 51 | 51 | 33 | 39 | 42 | 50 | 46 | 49 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 126 | 114 | 116 | 118 | 113 | 104 | 116 | 122 | 112 | 121 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 514 | 259 | 216 | 176 | 211 | 221 | 226 | 238 | 228 | 228 |
| release_ps | 79 | 93 | 100 | 100 | 108 | 120 | 108 | 98 | 107 | 104 |
| report_duty | 64 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| report_fine | 11 | 15 | 11 | 14 | 8 | 14 | 8 | 11 | 4 | 13 |
| report_reaction | 96 | 93 | 90 | 83 | 60 | 92 | 89 | 81 | 67 | 79 |
| reputation | 2 | 46 | 53 | 17 | 12 | 15 | 18 | 10 | 7 | 17 |
| reserve_did_not_report | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 263 | 249 | 269 | 261 | 260 | 250 | 279 | 279 | 240 | 250 |
| restructure | 27 | 30 | 32 | 29 | 39 | 40 | 28 | 35 | 36 | 32 |
| retire | 2 | 123 | 115 | 123 | 127 | 100 | 125 | 113 | 143 | 140 |
| returns_to_school | 49 | 38 | 43 | 48 | 55 | 42 | 56 | 55 | 42 | 46 |
| scuffle | 0 | 2 | 3 | 1 | 5 | 0 | 3 | 2 | 4 | 4 |
| sign | 98 | 674 | 672 | 655 | 718 | 813 | 806 | 710 | 726 | 693 |
| sign_ps | 524 | 527 | 537 | 539 | 542 | 544 | 544 | 544 | 544 | 544 |
| tag | 266 | 239 | 224 | 228 | 235 | 222 | 224 | 219 | 229 | 223 |
| tag_franchise | 0 | 17 | 19 | 19 | 14 | 16 | 15 | 13 | 11 | 19 |
| team_bonding | 0 | 28 | 30 | 29 | 32 | 31 | 30 | 31 | 31 | 32 |
| tender | 0 | 96 | 111 | 180 | 253 | 214 | 199 | 218 | 229 | 391 |
| trade | 73 | 57 | 40 | 58 | 67 | 54 | 74 | 67 | 53 | 62 |
| trade_acquire | 116 | 90 | 61 | 95 | 106 | 86 | 120 | 105 | 83 | 99 |
| trade_request | 17 | 17 | 10 | 12 | 27 | 11 | 12 | 7 | 12 | 9 |
| trade_request_withdrawn | 9 | 12 | 11 | 5 | 14 | 18 | 7 | 10 | 5 | 9 |
| udfa | 320 | 271 | 331 | 315 | 315 | 313 | 333 | 306 | 321 | 333 |
| untag | 0 | 203 | 190 | 179 | 183 | 186 | 171 | 179 | 183 | 184 |
| verbal_agreement | 0 | 12 | 6 | 2 | 4 | 5 | 4 | 2 | 5 | 5 |
| verbal_fell_through | 0 | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| waive | 843 | 1131 | 1258 | 1341 | 1287 | 1360 | 1314 | 1295 | 1295 | 1273 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 6 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 2 | 0 | 7 |
| Pittsburgh Forge | 63 | 0 (0) | 7 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 5 | 0 | 0 |
| Miami Sol | 63 | 0 (0) | 4 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 5 |
| Nashville Troubadours | 63 | 0 (0) | 3 | 0 | 4 |
| London Swans | 62 | 0 (0) | 6 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 5 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 3 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 7 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 2 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 4 | 0 | 1 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 0 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 8 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 3 |
| Seattle Evergreens | 63 | 0 (0) | 2 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 6 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 14 2036 | injury | Kody Ridgewick | Groin / adductor strain (Minor), 1 game(s) (team sees 0-3) |
| Dec 14 2036 | flagrant_fine | Ben Sutard | league fine $15000 |
| Dec 14 2036 | reserve_injured_reserve | Zane Whithurst |  |
| Dec 14 2036 | activate | Dejuan Edwards |  |
| Dec 21 2036 | knock | Tavon Dawson | Contusion / minor knock, no time lost |
| Dec 21 2036 | conduct_fine | Devin Holwick | missed_meeting: fined $15000 |
| Dec 21 2036 | conduct_fine | Elias Wiśniewski | missed_meeting: fined $15000 |
| Dec 28 2036 | injury | Kody Ridgewick | Groin / adductor strain (Moderate), 3 game(s) (team sees 1-4) |
| Dec 28 2036 | knock | Raul Lamard | Illness, no time lost |
| Dec 28 2036 | flagrant_fine | Israel Rockbrook | league fine $60000 (repeat: doubled) |
| Feb 9 2037 | reputation |  | now known as: plays_rookies |
| Feb 9 2037 | exit_interview | Nathan Gladhurst | captain: no requests |
| Feb 9 2037 | exit_interview | Kody Ridgewick | captain: no requests |
| Feb 9 2037 | exit_interview | Raul Lamard | captain: no requests |
| Feb 9 2037 | identity |  | Big spenders (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: met; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Braxton Hardaway |  |
| Feb 9 2037 | futures | Nick Wallace |  |
| Feb 9 2037 | futures | Trejuan Birchard |  |
| Feb 9 2037 | futures | Stacy Newwood |  |
| Feb 9 2037 | futures | Malcom Manssley |  |
| Feb 9 2037 | futures | Whit Dunbrook |  |
| Feb 9 2037 | futures | Jamarcus Hayhurst |  |
| Feb 9 2037 | futures | Micah Crawham |  |
| Feb 9 2037 | futures | Roosevelt Lockdale |  |
| Feb 9 2037 | futures | Roman Greenley |  |
| Feb 9 2037 | release_ps | Laante Whithurst | season over |
| Feb 9 2037 | release_ps | Ollie Fairclough | season over |
| Feb 10 2037 | pro_bowl | Raul Lamard | TE |
| Feb 10 2037 | all_league | Raul Lamard | TE |
| Mar 9 2037 | extension | Jaymarcus Ralell | 2 more years at $2.00M a year |
| Mar 9 2037 | extension | DeVaun Westings | 2 more years at $21.0M a year |
| Mar 9 2037 | negotiation | Shaun Hollberg | won't re-sign: cooling-off: signed on Nov 2 2036 |
| Mar 9 2037 | negotiation | Oakley Russell | won't re-sign: cooling-off: signed on Sep 21 2036 |
| Mar 9 2037 | tender | Keshawn Highmont | first_round: $15762K |
| Mar 9 2037 | tender | Shaun Hollberg | erfa: $2145K |
| Mar 9 2037 | tender | Tervonte Camcott | first_round: $15762K |
| Mar 9 2037 | tender | Rarick Braner | erfa: $2145K |
| Mar 9 2037 | tender | Jermaine Falley | erfa: $2145K |
| Mar 9 2037 | tender | Oakley Russell | erfa: $2020K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
