# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 157 | 162 | 158 | 151 | 142 | 138 | 167 | 155 | 151 | 140 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 227 | 181 | 146 | 170 | 207 | 247 | 223 | 182 | 200 | 178 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 597 | 905 | 960 | 997 | 956 | 969 | 958 | 922 | 964 | 953 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 29 | 32 | 32 |
| conduct_fine | 123 | 135 | 125 | 111 | 110 | 122 | 110 | 134 | 135 | 131 |
| contract_expired | 0 | 271 | 286 | 316 | 328 | 385 | 399 | 432 | 417 | 402 |
| core_extension | 14 | 15 | 21 | 40 | 23 | 20 | 17 | 13 | 17 | 15 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 229 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 303 | 303 | 316 | 319 | 351 | 333 | 286 | 357 | 321 | 319 |
| escalator | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 |
| exit_interview | 82 | 91 | 91 | 93 | 96 | 103 | 107 | 102 | 94 | 89 |
| extension | 15 | 227 | 147 | 164 | 177 | 143 | 141 | 135 | 171 | 282 |
| facility_order | 0 | 20 | 21 | 19 | 24 | 26 | 27 | 26 | 27 | 22 |
| facility_ready | 0 | 20 | 21 | 19 | 24 | 26 | 27 | 26 | 27 | 22 |
| flagrant_fine | 132 | 126 | 109 | 141 | 131 | 133 | 113 | 98 | 132 | 136 |
| front_load | 19 | 107 | 113 | 102 | 42 | 15 | 17 | 19 | 17 | 24 |
| futures | 316 | 316 | 311 | 317 | 319 | 318 | 316 | 320 | 317 | 317 |
| gm_fired | 0 | 3 | 10 | 4 | 4 | 7 | 4 | 2 | 7 | 2 |
| hc_fired | 0 | 0 | 9 | 3 | 3 | 4 | 2 | 1 | 5 | 1 |
| hold_in | 3 | 1 | 1 | 2 | 8 | 10 | 10 | 9 | 10 | 11 |
| holdout_over | 3 | 1 | 1 | 2 | 8 | 10 | 10 | 9 | 10 | 11 |
| identity | 15 | 19 | 21 | 23 | 28 | 28 | 32 | 31 | 32 | 31 |
| injury | 807 | 779 | 789 | 821 | 842 | 822 | 851 | 813 | 785 | 800 |
| injury_aggravated | 10 | 11 | 9 | 14 | 10 | 12 | 17 | 6 | 13 | 14 |
| league_incident | 23 | 29 | 29 | 28 | 22 | 25 | 33 | 25 | 25 | 41 |
| league_ruling | 23 | 29 | 29 | 28 | 22 | 25 | 33 | 25 | 25 | 41 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 102 | 86 | 89 | 86 | 83 | 88 | 117 | 89 | 172 |
| offer_sheet | 0 | 5 | 0 | 1 | 5 | 4 | 6 | 3 | 4 | 1 |
| offer_sheet_matched | 0 | 3 | 0 | 1 | 4 | 4 | 5 | 3 | 4 | 0 |
| owner_meeting | 12 | 23 | 21 | 16 | 22 | 14 | 23 | 23 | 19 | 21 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 28 | 32 | 31 | 28 | 28 | 32 | 28 | 28 | 22 |
| pick_traded | 254 | 242 | 251 | 232 | 241 | 222 | 222 | 254 | 248 | 237 |
| poach | 3 | 3 | 2 | 1 | 5 | 7 | 7 | 2 | 2 | 3 |
| position_change | 0 | 1 | 0 | 2 | 1 | 0 | 0 | 1 | 3 | 3 |
| practice_injury | 63 | 75 | 75 | 62 | 57 | 48 | 53 | 65 | 64 | 63 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 126 | 136 | 151 | 137 | 131 | 118 | 138 | 140 | 126 | 135 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 563 | 405 | 319 | 256 | 308 | 313 | 320 | 307 | 306 | 301 |
| release_ps | 77 | 77 | 72 | 89 | 89 | 101 | 83 | 82 | 99 | 89 |
| report_fine | 5 | 15 | 11 | 16 | 15 | 11 | 14 | 9 | 16 | 16 |
| report_reaction | 93 | 101 | 88 | 86 | 89 | 86 | 76 | 78 | 79 | 81 |
| reputation | 6 | 39 | 60 | 17 | 15 | 21 | 17 | 20 | 14 | 14 |
| reserve_injured_reserve | 296 | 279 | 304 | 301 | 279 | 283 | 323 | 320 | 276 | 290 |
| restructure | 9 | 7 | 14 | 34 | 57 | 41 | 41 | 46 | 47 | 37 |
| retire | 2 | 111 | 108 | 115 | 116 | 116 | 101 | 118 | 150 | 139 |
| returns_to_school | 49 | 38 | 44 | 48 | 54 | 41 | 56 | 54 | 42 | 47 |
| sign | 82 | 646 | 601 | 622 | 623 | 723 | 690 | 684 | 715 | 692 |
| sign_ps | 522 | 532 | 536 | 544 | 544 | 544 | 544 | 544 | 544 | 544 |
| tag | 251 | 223 | 226 | 233 | 232 | 238 | 236 | 240 | 234 | 232 |
| tag_broken | 0 | 0 | 1 | 2 | 1 | 1 | 2 | 2 | 1 | 0 |
| tag_franchise | 0 | 13 | 17 | 16 | 16 | 16 | 13 | 13 | 10 | 20 |
| team_bonding | 0 | 26 | 28 | 29 | 31 | 32 | 30 | 32 | 32 | 31 |
| tender | 0 | 95 | 124 | 189 | 266 | 193 | 222 | 218 | 235 | 462 |
| trade | 82 | 71 | 77 | 67 | 79 | 62 | 64 | 87 | 76 | 72 |
| trade_acquire | 135 | 122 | 129 | 110 | 133 | 98 | 104 | 138 | 126 | 111 |
| trade_request | 12 | 5 | 7 | 14 | 11 | 20 | 20 | 19 | 14 | 13 |
| trade_request_withdrawn | 4 | 8 | 5 | 9 | 9 | 13 | 21 | 15 | 16 | 13 |
| udfa | 320 | 271 | 331 | 314 | 316 | 314 | 333 | 305 | 322 | 359 |
| untag | 0 | 202 | 183 | 188 | 193 | 199 | 205 | 201 | 203 | 194 |
| verbal_agreement | 0 | 10 | 10 | 3 | 0 | 3 | 1 | 4 | 1 | 7 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| waive | 824 | 1086 | 1106 | 1167 | 1163 | 1216 | 1181 | 1104 | 1164 | 1131 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 4 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 5 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 7 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 2 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 3 |
| Nashville Troubadours | 53 | 0 (0) | 4 | 0 | 1 |
| London Swans | 63 | 0 (0) | 6 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 2 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 3 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 5 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 5 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 1 | 0 | 7 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 9 | 0 | 6 |
| Las Vegas Neon | 63 | 0 (0) | 6 | 0 | 6 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 3 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 7 |
| Mexico City Quetzales | 63 | 0 (0) | 6 | 0 | 3 |
| Los Angeles Comets | 60 | 0 (0) | 7 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 5 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | exit_interview | Damarion Foxcott | captain: no requests |
| Feb 9 2037 | exit_interview | Shaun Hollberg | wants a new contract |
| Feb 9 2037 | owner_review |  | Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed -> standing Low; pitch for facilities money accepted |
| Feb 9 2037 | futures | Nick Wallace |  |
| Feb 9 2037 | futures | Preston Dalward |  |
| Feb 9 2037 | futures | Raul Millward |  |
| Feb 9 2037 | futures | Devaughn Presdale |  |
| Feb 9 2037 | futures | Treshawn Harlan |  |
| Feb 9 2037 | futures | Kenmond Dorsey |  |
| Feb 9 2037 | futures | Shanante Highwin |  |
| Feb 9 2037 | futures | Leon Hartmann |  |
| Feb 9 2037 | futures | Tershawn Ashfield |  |
| Feb 9 2037 | futures | Franklin Darberg |  |
| Feb 9 2037 | release_ps | Álvaro Morel | season over |
| Feb 10 2037 | pro_bowl | Cornelius Hollsley | DL |
| Feb 10 2037 | pro_bowl | Deacon Eastby | Edge |
| Feb 10 2037 | pro_bowl | Tevin Barkland | RB |
| Feb 10 2037 | pro_bowl | Damarion Foxcott | WR |
| Feb 10 2037 | all_league | Tevin Barkland | RB |
| Mar 9 2037 | negotiation | DeJuan Bellamy | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | negotiation | Marquise Dunwick | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | DeRon Cartdale | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Willis Darwick | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Ernest Leawell | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | negotiation | Shaun Hollberg | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Craig Chestermore | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | extension | Willis Brookman | 2 more years at $4.20M a year |
| Mar 9 2037 | negotiation | Kesean Redsley | won't re-sign: cooling-off: signed on Nov 30 2036 |
| Mar 9 2037 | negotiation | Henry Ralfield | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | negotiation | Treandre Knightden | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | tender | Lewis Saxford | erfa: $2045K |
| Mar 9 2037 | tender | Shaun Hollberg | erfa: $2170K |
| Mar 9 2037 | tender | Nelson Rountree | right_of_first_refusal: $6989K |
| Mar 9 2037 | tender | Termarcus Tuilagi | erfa: $2170K |
| Mar 9 2037 | tender | Quinrick Warmore | erfa: $2170K |
| Mar 9 2037 | tender | Jamal Hill | erfa: $2170K |
| Mar 9 2037 | tender | Treandre Knightden | erfa: $1915K |
| Mar 9 2037 | tender | Henry Ralfield | erfa: $2045K |
| Mar 9 2037 | tender | Craig Chestermore | erfa: $2045K |
| Mar 9 2037 | tender | Kesean Redsley | erfa: $1915K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
