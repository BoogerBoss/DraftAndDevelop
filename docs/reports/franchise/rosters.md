# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 161 | 148 | 138 | 145 | 155 | 147 | 158 | 170 | 134 | 125 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 176 | 182 | 215 | 204 | 171 | 206 | 158 | 167 | 251 | 200 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 683 | 925 | 970 | 1016 | 1012 | 1032 | 986 | 990 | 933 | 930 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 111 | 125 | 135 | 114 | 115 | 134 | 117 | 148 | 136 | 147 |
| contract_expired | 0 | 353 | 347 | 360 | 372 | 391 | 383 | 362 | 369 | 360 |
| core_extension | 12 | 7 | 11 | 21 | 12 | 15 | 24 | 15 | 19 | 25 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 297 | 309 | 317 | 307 | 290 | 302 | 280 | 330 | 295 | 360 |
| escalator | 0 | 0 | 0 | 1 | 2 | 5 | 2 | 0 | 0 | 0 |
| exit_interview | 87 | 97 | 110 | 93 | 105 | 98 | 90 | 94 | 98 | 97 |
| extension | 15 | 188 | 137 | 109 | 178 | 143 | 155 | 125 | 144 | 290 |
| facility_order | 0 | 21 | 22 | 23 | 22 | 25 | 26 | 27 | 24 | 21 |
| facility_ready | 0 | 21 | 22 | 23 | 22 | 25 | 26 | 27 | 24 | 21 |
| flagrant_fine | 132 | 124 | 113 | 141 | 133 | 129 | 112 | 101 | 134 | 136 |
| front_load | 24 | 50 | 58 | 35 | 36 | 34 | 43 | 49 | 46 | 65 |
| futures | 320 | 318 | 319 | 311 | 320 | 315 | 317 | 319 | 319 | 319 |
| gm_fired | 3 | 3 | 5 | 5 | 6 | 2 | 2 | 3 | 5 | 6 |
| hc_fired | 0 | 1 | 1 | 3 | 2 | 2 | 1 | 2 | 5 | 4 |
| hold_in | 2 | 2 | 1 | 3 | 3 | 6 | 5 | 7 | 3 | 6 |
| holdout_over | 2 | 2 | 1 | 3 | 3 | 6 | 5 | 7 | 3 | 6 |
| identity | 27 | 25 | 25 | 28 | 28 | 28 | 27 | 29 | 32 | 30 |
| injury | 807 | 782 | 786 | 830 | 849 | 814 | 846 | 832 | 789 | 800 |
| injury_aggravated | 15 | 10 | 12 | 12 | 6 | 11 | 21 | 5 | 5 | 21 |
| league_incident | 29 | 31 | 30 | 31 | 27 | 25 | 32 | 27 | 30 | 41 |
| league_ruling | 29 | 31 | 30 | 31 | 27 | 25 | 32 | 27 | 30 | 41 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 67 | 79 | 95 | 78 | 71 | 76 | 95 | 99 | 149 |
| offer_sheet | 0 | 5 | 1 | 3 | 6 | 6 | 3 | 3 | 1 | 3 |
| offer_sheet_matched | 0 | 3 | 2 | 3 | 6 | 6 | 3 | 3 | 1 | 1 |
| offer_sheet_not_matched | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| owner_meeting | 14 | 14 | 23 | 20 | 15 | 12 | 18 | 19 | 18 | 16 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 28 | 30 | 31 | 29 | 32 | 29 | 27 | 28 | 27 |
| pick_traded | 263 | 261 | 219 | 241 | 245 | 215 | 216 | 231 | 208 | 240 |
| poach | 1 | 2 | 4 | 0 | 6 | 6 | 4 | 5 | 1 | 2 |
| position_change | 0 | 2 | 3 | 1 | 3 | 2 | 0 | 1 | 1 | 4 |
| practice_injury | 63 | 74 | 74 | 67 | 60 | 50 | 52 | 67 | 67 | 64 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 125 | 129 | 130 | 133 | 126 | 121 | 140 | 136 | 118 | 128 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 510 | 362 | 298 | 272 | 264 | 260 | 290 | 285 | 342 | 331 |
| release_ps | 73 | 78 | 79 | 97 | 90 | 100 | 83 | 84 | 106 | 95 |
| report_fine | 7 | 11 | 14 | 10 | 13 | 13 | 12 | 10 | 16 | 13 |
| report_reaction | 80 | 98 | 95 | 78 | 87 | 77 | 79 | 80 | 89 | 78 |
| reputation | 5 | 58 | 49 | 16 | 10 | 9 | 17 | 15 | 8 | 16 |
| reserve_injured_reserve | 298 | 274 | 289 | 305 | 292 | 275 | 312 | 327 | 273 | 272 |
| restructure | 28 | 28 | 23 | 24 | 32 | 33 | 32 | 36 | 31 | 37 |
| retire | 5 | 138 | 120 | 124 | 102 | 110 | 120 | 134 | 142 | 159 |
| returns_to_school | 49 | 39 | 44 | 48 | 54 | 42 | 56 | 54 | 42 | 45 |
| sign | 116 | 743 | 675 | 703 | 663 | 726 | 710 | 697 | 668 | 676 |
| sign_ps | 519 | 527 | 532 | 541 | 542 | 542 | 544 | 544 | 544 | 544 |
| tag | 263 | 233 | 241 | 232 | 244 | 234 | 235 | 235 | 236 | 235 |
| tag_franchise | 0 | 18 | 18 | 18 | 12 | 12 | 12 | 11 | 9 | 23 |
| team_bonding | 0 | 30 | 29 | 31 | 32 | 32 | 32 | 32 | 31 | 32 |
| tender | 0 | 93 | 118 | 205 | 270 | 221 | 204 | 224 | 237 | 463 |
| trade | 84 | 74 | 69 | 80 | 70 | 51 | 70 | 66 | 47 | 66 |
| trade_acquire | 136 | 131 | 108 | 127 | 115 | 78 | 114 | 104 | 76 | 112 |
| trade_request | 14 | 13 | 22 | 14 | 24 | 19 | 13 | 14 | 16 | 18 |
| trade_request_withdrawn | 9 | 8 | 14 | 16 | 16 | 18 | 15 | 12 | 11 | 15 |
| udfa | 320 | 271 | 330 | 315 | 316 | 314 | 332 | 306 | 322 | 332 |
| untag | 0 | 204 | 190 | 201 | 193 | 200 | 190 | 193 | 203 | 204 |
| verbal_agreement | 0 | 9 | 8 | 1 | 2 | 3 | 1 | 5 | 5 | 5 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 859 | 1107 | 1185 | 1220 | 1183 | 1238 | 1144 | 1157 | 1184 | 1130 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 7 | 0 | 3 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 1 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 8 | 0 | 1 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 5 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 2 |
| London Swans | 63 | 0 (0) | 7 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 3 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 3 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 5 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 2 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 2 | 0 | 7 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 8 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 6 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 8 |
| Mexico City Quetzales | 62 | 0 (0) | 6 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 7 | 0 | 6 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 7 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 21 2036 | reserve_injured_reserve | Remy Trammell |  |
| Dec 21 2036 | sign | Kody Chesterward | 1 yr, $2290K a year |
| Dec 28 2036 | injury | Jalin Pickell | hamstring, 5 game(s) (team sees 3-6) |
| Dec 28 2036 | injury | Darvon Hayley | knee, 2 game(s) (team sees 1-4) |
| Dec 28 2036 | flagrant_fine | Marquise Thackwell | league fine $15000 |
| Dec 28 2036 | reserve_injured_reserve | Jalin Pickell |  |
| Dec 28 2036 | promote | Devaughn Presdale |  |
| Jan 4 2037 | league_ruling | Emerson Thackland | conduct: 2-game suspension |
| Feb 9 2037 | exit_interview | Quinrick Elmdale | captain: no requests |
| Feb 9 2037 | exit_interview | Drake Higher | captain: wants a new contract |
| Feb 9 2037 | identity |  | Defensive powerhouse (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Trent Velez |  |
| Feb 9 2037 | futures | Braxton Hardaway |  |
| Feb 9 2037 | futures | Dorian Wardwell |  |
| Feb 9 2037 | futures | Lewis Coleman |  |
| Feb 9 2037 | futures | Wallace Farnwood |  |
| Feb 9 2037 | futures | Nick Wallace |  |
| Feb 9 2037 | futures | Carl Brookwell |  |
| Feb 9 2037 | futures | Herbert Carey |  |
| Feb 9 2037 | futures | Tylen Fitzgerald |  |
| Feb 9 2037 | futures | Laante Whithurst |  |
| Feb 9 2037 | release_ps | Ira Penmore | season over |
| Feb 9 2037 | release_ps | Olivier Tremblay | season over |
| Feb 10 2037 | pro_bowl | Jack Kavanagh | CB |
| Feb 10 2037 | pro_bowl | Darmari Wadberg | DL |
| Feb 10 2037 | pro_bowl | Tevin Barkland | RB |
| Feb 10 2037 | pro_bowl | Quinrick Elmdale | TE |
| Feb 10 2037 | all_league | Tevin Barkland | RB |
| Feb 10 2037 | all_league | Quinrick Elmdale | TE |
| Mar 9 2037 | extension | Marquise Thackwell | 3 more years at $33.9M a year |
| Mar 9 2037 | extension | Davion Weswood | 2 more years at $10.1M a year |
| Mar 9 2037 | tender | Lewis Saxford | erfa: $2020K |
| Mar 9 2037 | tender | Jamond Radcott | erfa: $2275K |
| Mar 9 2037 | tender | Etienne Bouchard | right_of_first_refusal: $6905K |
| Mar 9 2037 | tender | Devaughn Presdale | erfa: $2020K |
| Mar 9 2037 | tender | Rodney Elmlow | erfa: $2020K |
| Mar 9 2037 | tender | Marandre Howell | erfa: $2145K |
| Mar 9 2037 | tender | Lamarr Ralwood | erfa: $2145K |
| Mar 9 2037 | tender | LaQuan Cannon | erfa: $2020K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
