# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 110 | 133 | 104 | 127 | 112 | 130 | 130 | 136 | 120 | 146 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 30 | 35 | 38 | 36 | 25 | 32 | 32 | 37 | 30 | 46 |
| camp_injury_knock | 17 | 15 | 22 | 15 | 19 | 11 | 11 | 21 | 17 | 23 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 5 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 137 | 198 | 200 | 239 | 171 | 235 | 179 | 212 | 188 | 210 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 672 | 956 | 1065 | 1127 | 1068 | 1130 | 1117 | 1055 | 1103 | 1161 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 9 | 13 | 24 | 23 | 21 | 8 | 19 | 12 | 19 |
| conduct_fine | 103 | 114 | 138 | 131 | 119 | 128 | 125 | 136 | 137 | 135 |
| contract_expired | 0 | 350 | 317 | 322 | 292 | 313 | 302 | 285 | 290 | 307 |
| core_extension | 8 | 9 | 8 | 25 | 19 | 11 | 10 | 4 | 5 | 11 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 284 | 334 | 272 | 283 | 283 | 262 | 245 | 280 | 279 | 319 |
| escalator | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 0 | 1 |
| exit_interview | 94 | 93 | 91 | 95 | 97 | 103 | 103 | 95 | 97 | 93 |
| extension | 9 | 197 | 164 | 140 | 220 | 172 | 157 | 158 | 157 | 339 |
| facility_order | 0 | 20 | 22 | 20 | 20 | 24 | 26 | 28 | 26 | 23 |
| facility_ready | 0 | 20 | 22 | 20 | 20 | 24 | 26 | 28 | 26 | 23 |
| flagrant_fine | 132 | 117 | 112 | 141 | 128 | 131 | 110 | 101 | 134 | 136 |
| front_load | 27 | 60 | 51 | 77 | 99 | 95 | 106 | 127 | 126 | 126 |
| futures | 317 | 319 | 320 | 319 | 318 | 317 | 317 | 319 | 320 | 318 |
| gm_fired | 3 | 3 | 5 | 4 | 3 | 4 | 5 | 3 | 6 | 3 |
| hc_fired | 0 | 0 | 3 | 2 | 1 | 3 | 2 | 1 | 4 | 3 |
| hold_in | 1 | 2 | 1 | 2 | 2 | 5 | 8 | 8 | 7 | 3 |
| holdout | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| holdout_over | 1 | 2 | 1 | 2 | 2 | 5 | 8 | 9 | 7 | 3 |
| identity | 15 | 26 | 27 | 24 | 27 | 30 | 30 | 29 | 28 | 30 |
| injury | 818 | 836 | 775 | 811 | 793 | 797 | 821 | 829 | 754 | 786 |
| injury_aggravated | 25 | 12 | 22 | 21 | 18 | 12 | 21 | 21 | 23 | 26 |
| joint_practice | 12 | 12 | 12 | 8 | 9 | 5 | 10 | 7 | 9 | 12 |
| knock | 491 | 461 | 493 | 477 | 480 | 506 | 516 | 473 | 483 | 494 |
| league_incident | 24 | 30 | 31 | 23 | 28 | 24 | 33 | 24 | 22 | 38 |
| league_ruling | 24 | 30 | 31 | 23 | 28 | 24 | 33 | 24 | 22 | 38 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 83 | 76 | 91 | 75 | 73 | 64 | 76 | 99 | 179 |
| offer_sheet | 0 | 3 | 2 | 1 | 4 | 5 | 1 | 2 | 2 | 0 |
| offer_sheet_matched | 0 | 2 | 3 | 1 | 3 | 5 | 1 | 2 | 2 | 0 |
| out_of_shape | 90 | 81 | 74 | 82 | 91 | 82 | 103 | 113 | 127 | 92 |
| owner_meeting | 14 | 18 | 22 | 18 | 20 | 19 | 15 | 17 | 21 | 14 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 27 | 26 | 35 | 34 | 28 | 32 | 24 | 27 | 26 |
| pick_traded | 248 | 295 | 239 | 234 | 231 | 209 | 234 | 228 | 222 | 205 |
| poach | 4 | 2 | 4 | 4 | 4 | 3 | 7 | 4 | 5 | 4 |
| position_change | 0 | 7 | 3 | 3 | 6 | 2 | 2 | 3 | 3 | 6 |
| potential_loss | 42 | 51 | 68 | 41 | 53 | 56 | 49 | 56 | 55 | 47 |
| practice_injury | 75 | 96 | 87 | 89 | 78 | 88 | 74 | 100 | 90 | 74 |
| practice_injury_knock | 44 | 48 | 50 | 56 | 49 | 52 | 49 | 46 | 50 | 47 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 120 | 128 | 116 | 114 | 112 | 118 | 109 | 116 | 125 | 110 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 488 | 266 | 268 | 200 | 228 | 199 | 200 | 248 | 243 | 237 |
| release_ps | 73 | 72 | 85 | 89 | 97 | 96 | 103 | 102 | 92 | 110 |
| report_duty | 64 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| report_fine | 6 | 8 | 13 | 15 | 14 | 9 | 9 | 16 | 8 | 6 |
| report_reaction | 92 | 96 | 92 | 86 | 84 | 81 | 86 | 81 | 73 | 72 |
| reputation | 9 | 34 | 64 | 10 | 16 | 12 | 10 | 12 | 21 | 9 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| reserve_injured_reserve | 248 | 272 | 250 | 249 | 248 | 258 | 270 | 294 | 253 | 268 |
| restructure | 13 | 15 | 17 | 16 | 25 | 15 | 27 | 39 | 22 | 7 |
| retire | 6 | 151 | 129 | 123 | 131 | 123 | 141 | 164 | 189 | 183 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| scuffle | 0 | 2 | 0 | 0 | 1 | 2 | 4 | 4 | 0 | 0 |
| sign | 86 | 679 | 703 | 668 | 666 | 679 | 694 | 659 | 675 | 774 |
| sign_ps | 514 | 521 | 525 | 526 | 531 | 534 | 536 | 541 | 542 | 542 |
| tag | 257 | 234 | 223 | 224 | 230 | 236 | 229 | 220 | 231 | 226 |
| tag_broken | 1 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 2 | 2 |
| tag_franchise | 0 | 18 | 20 | 9 | 12 | 11 | 9 | 4 | 7 | 14 |
| team_bonding | 0 | 30 | 30 | 30 | 25 | 28 | 29 | 29 | 27 | 29 |
| tender | 0 | 125 | 191 | 197 | 263 | 242 | 253 | 265 | 287 | 490 |
| trade | 83 | 99 | 67 | 63 | 69 | 58 | 65 | 56 | 62 | 45 |
| trade_acquire | 132 | 151 | 116 | 104 | 118 | 96 | 112 | 94 | 107 | 80 |
| trade_request | 12 | 15 | 7 | 12 | 16 | 21 | 16 | 10 | 19 | 14 |
| trade_request_withdrawn | 4 | 11 | 10 | 11 | 14 | 10 | 18 | 11 | 10 | 18 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 211 | 195 | 180 | 182 | 179 | 187 | 190 | 185 | 192 |
| verbal_agreement | 0 | 8 | 10 | 2 | 2 | 3 | 4 | 5 | 6 | 9 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 809 | 1154 | 1265 | 1366 | 1239 | 1365 | 1296 | 1267 | 1291 | 1371 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 6 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 6 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 2 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 3 | 0 | 4 |
| London Swans | 63 | 0 (0) | 3 | 0 | 7 |
| Munich Monks | 61 | 0 (0) | 7 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 8 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 8 |
| Chicago Blizzard | 63 | 0 (0) | 3 | 0 | 7 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 4 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 3 |
| New Orleans Bayou | 63 | 0 (0) | 2 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 6 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 6 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 3 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | injury | Josh Ngata | Hamstring strain (Moderate), 3 game(s) (team sees 1-4) |
| Dec 28 2036 | flagrant_fine | Gavin Sandsley | league fine $30000 (repeat: doubled) |
| Feb 9 2037 | exit_interview | Gavin Sandsley | wants a new contract |
| Feb 9 2037 | exit_interview | Tremari Selard | captain: wants a new contract |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; The owner's condition: win at least 9 games: met; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | DeVonte Highbrook |  |
| Feb 9 2037 | futures | Gus Stoneton |  |
| Feb 9 2037 | futures | Dale Darard |  |
| Feb 9 2037 | futures | Grayson Hayman |  |
| Feb 9 2037 | futures | Chance Hayridge |  |
| Feb 9 2037 | futures | Felipe Rosales |  |
| Feb 9 2037 | futures | Gerald Standen |  |
| Feb 9 2037 | futures | Pete Kingser |  |
| Feb 9 2037 | futures | Melvin Granhurst |  |
| Feb 9 2037 | futures | Iosefa Edwell |  |
| Feb 9 2037 | release_ps | Marion Melland | season over |
| Feb 9 2037 | release_ps | Darnell Fenhurst | season over |
| Feb 9 2037 | release_ps | Rocco Ralings | season over |
| Mar 9 2037 | extension | Tremari Selard | 2 more years at $29.6M a year |
| Mar 9 2037 | extension | Camden Thacker | 5 more years at $12.3M a year |
| Mar 9 2037 | negotiation | Quinton Ridgestone | won't re-sign: cooling-off: signed on Sep 21 2036 |
| Mar 9 2037 | extension | Daonte Westley | 3 more years at $14.5M a year |
| Mar 9 2037 | extension | Kerius Greycott | 2 more years at $13.3M a year |
| Mar 9 2037 | extension | Leo Highdale | 5 more years at $9.70M a year |
| Mar 9 2037 | negotiation | Wilder Prescombe | won't re-sign: cooling-off: signed on Oct 5 2036 |
| Mar 9 2037 | extension | Laird Farnburn | 3 more years at $9.60M a year |
| Mar 9 2037 | negotiation | Marandre Woodby | won't re-sign: cooling-off: signed on Dec 14 2036 |
| Mar 9 2037 | tender | Wilder Prescombe | original_round: $7125K |
| Mar 9 2037 | tender | Liam Lapointe | first_round: $15721K |
| Mar 9 2037 | tender | DaJuan Thornberg | original_round: $7125K |
| Mar 9 2037 | tender | Lavonte Brookell | second_round: $11265K |
| Mar 9 2037 | tender | Daarius Bradard | original_round: $7125K |
| Mar 9 2037 | tender | Anson Saxard | erfa: $1885K |
| Mar 9 2037 | tender | Bear McDaniel | erfa: $2015K |
| Mar 9 2037 | tender | Marrick Stoneby | erfa: $1885K |
| Mar 9 2037 | tender | Edgar Chestermore | first_round: $15721K |
| Mar 9 2037 | tender | Marandre Woodby | erfa: $2015K |
| Mar 9 2037 | tender | Andrew Kirkwin | erfa: $2015K |
| Mar 9 2037 | tender | August Floyd | erfa: $2140K |
| Mar 9 2037 | tender | Matt Belton | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
