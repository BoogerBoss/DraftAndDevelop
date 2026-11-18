# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 155 | 147 | 149 | 157 | 146 | 144 | 156 | 163 | 129 | 144 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 215 | 140 | 170 | 238 | 157 | 224 | 215 | 159 | 210 | 224 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 626 | 925 | 933 | 967 | 984 | 1005 | 966 | 981 | 905 | 971 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 107 | 133 | 135 | 124 | 119 | 131 | 131 | 132 | 149 | 127 |
| contract_expired | 0 | 285 | 273 | 290 | 315 | 369 | 382 | 387 | 401 | 400 |
| core_extension | 14 | 16 | 23 | 38 | 16 | 24 | 16 | 16 | 20 | 17 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 252 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 287 | 300 | 280 | 299 | 297 | 304 | 327 | 318 | 376 | 259 |
| escalator | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 0 | 0 | 1 |
| exit_interview | 84 | 94 | 101 | 89 | 96 | 99 | 97 | 96 | 98 | 98 |
| extension | 15 | 220 | 168 | 175 | 211 | 146 | 128 | 143 | 139 | 282 |
| facility_decline | 0 | 0 | 0 | 6 | 4 | 1 | 0 | 3 | 0 | 1 |
| flagrant_fine | 132 | 119 | 110 | 136 | 132 | 132 | 111 | 100 | 125 | 135 |
| front_load | 18 | 114 | 104 | 56 | 13 | 10 | 11 | 12 | 16 | 21 |
| futures | 313 | 315 | 319 | 314 | 319 | 319 | 318 | 320 | 319 | 318 |
| gm_fired | 0 | 4 | 10 | 5 | 4 | 10 | 6 | 7 | 12 | 3 |
| hc_fired | 0 | 0 | 7 | 2 | 3 | 6 | 5 | 2 | 8 | 2 |
| hold_in | 3 | 2 | 2 | 6 | 7 | 4 | 10 | 11 | 7 | 10 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 3 | 2 | 2 | 6 | 8 | 4 | 10 | 11 | 7 | 10 |
| identity | 19 | 26 | 25 | 28 | 26 | 28 | 29 | 32 | 30 | 31 |
| injury | 807 | 771 | 789 | 831 | 850 | 841 | 841 | 817 | 782 | 787 |
| injury_aggravated | 12 | 15 | 9 | 9 | 7 | 8 | 14 | 7 | 15 | 13 |
| league_incident | 27 | 29 | 29 | 22 | 29 | 22 | 32 | 20 | 26 | 36 |
| league_ruling | 27 | 29 | 29 | 22 | 29 | 22 | 32 | 20 | 26 | 36 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 111 | 85 | 90 | 106 | 87 | 92 | 86 | 90 | 169 |
| offer_sheet | 0 | 2 | 1 | 5 | 3 | 2 | 5 | 1 | 2 | 2 |
| offer_sheet_matched | 0 | 2 | 1 | 3 | 3 | 2 | 4 | 1 | 1 | 1 |
| offer_sheet_not_matched | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| owner_meeting | 17 | 24 | 14 | 25 | 14 | 25 | 19 | 14 | 14 | 14 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 8 | 10 | 13 | 10 | 11 | 7 | 12 | 11 | 10 |
| pick_traded | 256 | 267 | 235 | 234 | 211 | 229 | 221 | 266 | 222 | 245 |
| poach | 4 | 3 | 2 | 5 | 1 | 5 | 3 | 8 | 1 | 1 |
| position_change | 0 | 1 | 1 | 2 | 1 | 2 | 2 | 1 | 0 | 2 |
| practice_injury | 64 | 74 | 76 | 65 | 59 | 47 | 50 | 67 | 62 | 63 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 135 | 126 | 128 | 142 | 129 | 130 | 133 | 131 | 114 | 127 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 558 | 394 | 304 | 277 | 282 | 282 | 302 | 291 | 326 | 319 |
| release_ps | 71 | 86 | 90 | 77 | 92 | 90 | 90 | 85 | 110 | 98 |
| report_fine | 7 | 12 | 7 | 12 | 7 | 11 | 8 | 5 | 11 | 7 |
| report_reaction | 95 | 93 | 88 | 96 | 81 | 102 | 88 | 62 | 77 | 77 |
| reputation | 5 | 35 | 58 | 12 | 21 | 20 | 15 | 17 | 13 | 11 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 298 | 268 | 298 | 314 | 279 | 287 | 306 | 332 | 256 | 287 |
| restructure | 8 | 12 | 21 | 24 | 45 | 40 | 29 | 42 | 36 | 53 |
| retire | 3 | 120 | 106 | 118 | 121 | 102 | 119 | 118 | 145 | 129 |
| returns_to_school | 49 | 39 | 43 | 48 | 54 | 41 | 56 | 53 | 42 | 45 |
| sign | 100 | 693 | 558 | 554 | 637 | 698 | 661 | 734 | 626 | 746 |
| sign_ps | 523 | 530 | 539 | 538 | 541 | 544 | 544 | 544 | 544 | 544 |
| tag | 253 | 227 | 231 | 231 | 229 | 235 | 225 | 236 | 229 | 231 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 1 | 2 |
| tag_franchise | 0 | 12 | 18 | 14 | 11 | 14 | 15 | 10 | 13 | 30 |
| team_bonding | 0 | 28 | 27 | 29 | 31 | 31 | 32 | 32 | 32 | 32 |
| tender | 0 | 94 | 107 | 184 | 248 | 188 | 224 | 241 | 259 | 466 |
| trade | 83 | 79 | 72 | 60 | 54 | 55 | 61 | 74 | 72 | 65 |
| trade_acquire | 139 | 137 | 119 | 108 | 87 | 79 | 103 | 122 | 116 | 105 |
| trade_request | 13 | 9 | 14 | 16 | 12 | 13 | 11 | 13 | 13 | 16 |
| trade_request_withdrawn | 4 | 11 | 6 | 17 | 10 | 13 | 8 | 9 | 11 | 12 |
| udfa | 320 | 271 | 330 | 316 | 315 | 314 | 333 | 305 | 327 | 331 |
| untag | 0 | 211 | 189 | 195 | 191 | 193 | 193 | 192 | 198 | 189 |
| verbal_agreement | 0 | 13 | 4 | 6 | 0 | 0 | 0 | 2 | 2 | 2 |
| verbal_fell_through | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| waive | 841 | 1065 | 1103 | 1205 | 1141 | 1229 | 1181 | 1140 | 1115 | 1195 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 9 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 5 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 4 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 5 | 0 | 4 |
| Pittsburgh Forge | 63 | 0 (0) | 2 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 5 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 5 | 0 | 2 |
| London Swans | 63 | 0 (0) | 7 | 0 | 1 |
| Munich Monks | 61 | 0 (0) | 5 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 4 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 6 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 7 | 0 | 1 |
| Detroit Chrome | 63 | 0 (0) | 6 | 0 | 5 |
| Minneapolis Pines | 63 | 0 (0) | 1 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 0 | 0 | 5 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 4 |
| Denver Prospectors | 63 | 0 (0) | 8 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 6 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 7 |
| Houston Slicks | 63 | 0 (0) | 5 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 6 |
| Vancouver Orcas | 63 | 0 (0) | 3 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | exit_interview | LaLen Westford | captain: no requests |
| Feb 9 2037 | identity |  | Defensive powerhouse (established) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Mararius Hayward |  |
| Feb 9 2037 | futures | Taulia Preser |  |
| Feb 9 2037 | futures | Sebastian Elmberg |  |
| Feb 9 2037 | futures | Devaughn Sandman |  |
| Feb 9 2037 | futures | Montez Sandsley |  |
| Feb 9 2037 | futures | Shanmarcus Weswood |  |
| Feb 9 2037 | futures | Carter Easley |  |
| Feb 9 2037 | futures | LaMarcus Pickmont |  |
| Feb 9 2037 | futures | Xavier Evermore |  |
| Feb 9 2037 | futures | Ira Penmore |  |
| Feb 10 2037 | pro_bowl | Sergio Belcombe | CB |
| Mar 9 2037 | extension | Sergio Belcombe | 2 more years at $24.8M a year |
| Mar 9 2037 | extension | Ulises Brockman | 4 more years at $6.90M a year |
| Mar 9 2037 | extension | Brodie Tauvaka | 5 more years at $13.6M a year |
| Mar 9 2037 | extension | Desean Stanland | 2 more years at $25.9M a year |
| Mar 9 2037 | extension | Shanion Melsley | 2 more years at $34.3M a year |
| Mar 9 2037 | extension | Ladarius Edmont | 3 more years at $15.0M a year |
| Mar 9 2037 | extension | Braxton Thackworth | 4 more years at $9.20M a year |
| Mar 9 2037 | negotiation | Brooks Downs | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | extension | Tremayne Wakefield | 2 more years at $12.4M a year |
| Mar 9 2037 | extension | Jerome Weathers | 1 more years at $18.3M a year |
| Mar 9 2037 | extension | Quinmar Cranworth | 5 more years at $1.70M a year |
| Mar 9 2037 | negotiation | Marquis Melwell | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | negotiation | Sergio Redmore | won't re-sign: cooling-off: signed on Nov 23 2036 |
| Mar 9 2037 | negotiation | Weston Kirkden | won't re-sign: cooling-off: signed on Dec 14 2036 |
| Mar 9 2037 | tender | Sergio Redmore | erfa: $2130K |
| Mar 9 2037 | tender | Marquis Melwell | erfa: $2005K |
| Mar 9 2037 | tender | Kendall Dunberg | erfa: $2005K |
| Mar 9 2037 | tender | Bailey Norland | original_round: $7100K |
| Mar 9 2037 | tender | Lance Gladward | erfa: $2130K |
| Mar 9 2037 | tender | Alessandro Sutbrook | erfa: $1880K |
| Mar 9 2037 | tender | Alijah Stockworth | erfa: $1880K |
| Mar 9 2037 | tender | Brooks Downs | erfa: $1880K |
| Mar 9 2037 | tender | Zach Carrby | erfa: $2130K |
| Mar 9 2037 | tender | Tershawn Ashfield | erfa: $2005K |
| Mar 9 2037 | tender | Frank Weber | erfa: $1880K |
| Mar 9 2037 | tender | Micah Crawham | erfa: $1880K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
