# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 155 | 147 | 148 | 153 | 156 | 150 | 160 | 157 | 133 | 138 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 215 | 140 | 180 | 266 | 163 | 194 | 231 | 138 | 224 | 184 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 626 | 925 | 968 | 969 | 1002 | 973 | 986 | 976 | 1027 | 963 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 107 | 133 | 132 | 116 | 110 | 117 | 132 | 133 | 144 | 133 |
| contract_expired | 0 | 285 | 277 | 304 | 314 | 390 | 388 | 391 | 413 | 401 |
| core_extension | 14 | 16 | 20 | 33 | 17 | 16 | 20 | 17 | 17 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 287 | 300 | 269 | 299 | 294 | 281 | 322 | 321 | 276 | 265 |
| escalator | 0 | 0 | 0 | 2 | 1 | 2 | 0 | 0 | 0 | 0 |
| exit_interview | 84 | 94 | 99 | 98 | 102 | 109 | 104 | 103 | 95 | 97 |
| extension | 15 | 220 | 155 | 160 | 185 | 142 | 144 | 125 | 143 | 292 |
| facility_decline | 0 | 0 | 0 | 26 | 16 | 0 | 19 | 11 | 0 | 2 |
| flagrant_fine | 132 | 119 | 110 | 140 | 131 | 129 | 109 | 95 | 131 | 135 |
| front_load | 18 | 114 | 97 | 67 | 23 | 10 | 7 | 11 | 14 | 22 |
| futures | 313 | 315 | 318 | 319 | 317 | 316 | 317 | 315 | 318 | 317 |
| hold_in | 3 | 2 | 4 | 3 | 4 | 6 | 8 | 14 | 13 | 11 |
| holdout_over | 3 | 2 | 4 | 3 | 4 | 6 | 8 | 14 | 13 | 11 |
| identity | 19 | 26 | 25 | 23 | 29 | 29 | 29 | 28 | 29 | 31 |
| injury | 807 | 771 | 789 | 830 | 856 | 836 | 854 | 821 | 779 | 801 |
| injury_aggravated | 12 | 15 | 5 | 10 | 8 | 6 | 16 | 16 | 12 | 16 |
| league_incident | 27 | 29 | 32 | 24 | 23 | 26 | 34 | 24 | 26 | 44 |
| league_ruling | 27 | 29 | 32 | 24 | 23 | 26 | 34 | 24 | 26 | 44 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 111 | 85 | 87 | 77 | 73 | 62 | 88 | 89 | 182 |
| offer_sheet | 0 | 2 | 1 | 4 | 5 | 7 | 4 | 3 | 3 | 4 |
| offer_sheet_matched | 0 | 2 | 1 | 2 | 4 | 6 | 4 | 1 | 3 | 4 |
| offer_sheet_not_matched | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 |
| pick_traded | 256 | 267 | 219 | 217 | 264 | 210 | 210 | 255 | 258 | 220 |
| poach | 4 | 3 | 3 | 7 | 6 | 4 | 0 | 6 | 2 | 1 |
| position_change | 0 | 1 | 1 | 1 | 0 | 2 | 1 | 1 | 2 | 2 |
| practice_injury | 64 | 74 | 76 | 70 | 59 | 48 | 51 | 66 | 63 | 64 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 135 | 126 | 130 | 122 | 124 | 111 | 140 | 127 | 125 | 133 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 558 | 394 | 316 | 292 | 289 | 311 | 284 | 295 | 312 | 314 |
| release_ps | 71 | 86 | 87 | 96 | 97 | 113 | 87 | 96 | 99 | 93 |
| report_fine | 7 | 12 | 8 | 17 | 17 | 22 | 11 | 10 | 16 | 15 |
| report_reaction | 95 | 93 | 96 | 101 | 98 | 111 | 87 | 87 | 92 | 84 |
| reputation | 5 | 35 | 56 | 18 | 26 | 11 | 20 | 15 | 16 | 13 |
| reserve_injured_reserve | 298 | 268 | 298 | 302 | 297 | 291 | 309 | 327 | 258 | 294 |
| restructure | 8 | 12 | 22 | 15 | 38 | 29 | 48 | 63 | 41 | 30 |
| retire | 3 | 120 | 105 | 114 | 115 | 127 | 117 | 131 | 141 | 158 |
| returns_to_school | 49 | 39 | 43 | 48 | 54 | 42 | 56 | 54 | 42 | 46 |
| sign | 100 | 693 | 612 | 598 | 662 | 749 | 683 | 749 | 743 | 746 |
| sign_ps | 523 | 530 | 538 | 544 | 544 | 544 | 544 | 544 | 544 | 544 |
| tag | 253 | 227 | 228 | 232 | 238 | 243 | 236 | 243 | 238 | 235 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2 | 0 | 0 |
| tag_franchise | 0 | 12 | 18 | 14 | 15 | 16 | 13 | 18 | 16 | 30 |
| team_bonding | 0 | 28 | 24 | 30 | 30 | 32 | 32 | 31 | 32 | 31 |
| tender | 0 | 94 | 107 | 186 | 272 | 195 | 227 | 249 | 259 | 509 |
| trade | 83 | 79 | 60 | 55 | 76 | 62 | 68 | 72 | 75 | 66 |
| trade_acquire | 139 | 137 | 105 | 90 | 127 | 102 | 102 | 113 | 116 | 110 |
| trade_request | 13 | 9 | 15 | 16 | 33 | 22 | 18 | 36 | 19 | 20 |
| trade_request_withdrawn | 4 | 11 | 11 | 10 | 32 | 22 | 11 | 34 | 19 | 15 |
| udfa | 320 | 271 | 330 | 316 | 315 | 314 | 332 | 306 | 322 | 332 |
| untag | 0 | 211 | 190 | 187 | 195 | 188 | 202 | 200 | 195 | 190 |
| verbal_agreement | 0 | 13 | 4 | 3 | 3 | 2 | 0 | 2 | 2 | 4 |
| verbal_fell_through | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| waive | 841 | 1065 | 1148 | 1235 | 1165 | 1167 | 1217 | 1114 | 1251 | 1147 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 3 |
| Boston Freedom | 63 | 0 (0) | 5 | 0 | 4 |
| Philadelphia Founders | 62 | 0 (0) | 2 | 0 | 7 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 1 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 4 |
| Baltimore Harbormasters | 63 | 0 (0) | 8 | 0 | 4 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 1 |
| Miami Sol | 63 | 0 (0) | 8 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 5 | 0 | 2 |
| London Swans | 63 | 0 (0) | 7 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 3 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 1 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 3 |
| Chicago Blizzard | 63 | 0 (0) | 6 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 5 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 1 | 0 | 8 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 4 |
| Denver Prospectors | 63 | 0 (0) | 6 | 0 | 8 |
| Las Vegas Neon | 63 | 0 (0) | 8 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 6 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 6 |
| Seattle Evergreens | 61 | 0 (0) | 8 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | reserve_injured_reserve | Jaylon Blackwell |  |
| Dec 28 2036 | sign | Jayvonte Penden | 1 yr, $1890K a year |
| Jan 4 2037 | champion |  | Won the World Championship |
| Feb 9 2037 | exit_interview | Darmari Wadberg | captain: no requests |
| Feb 9 2037 | identity |  | Offensive juggernaut (emerging) |
| Feb 9 2037 | futures | DaMar Southford |  |
| Feb 9 2037 | futures | Brayan Barber |  |
| Feb 9 2037 | futures | Taulia Preser |  |
| Feb 9 2037 | futures | Kordell Sandlow |  |
| Feb 9 2037 | futures | Zach Bradmont |  |
| Feb 9 2037 | futures | Ike Darwin |  |
| Feb 9 2037 | futures | Odell Drumell |  |
| Feb 9 2037 | futures | Ahmad Saxbrook |  |
| Feb 9 2037 | futures | Shanante Highwin |  |
| Feb 9 2037 | futures | LaMarcus Pickmont |  |
| Feb 9 2037 | release_ps | Darion Hamridge | season over |
| Feb 9 2037 | release_ps | Ollie Fairclough | season over |
| Feb 10 2037 | pro_bowl | Terante Murdock | TE |
| Mar 9 2037 | extension | Mack Camard | 5 more years at $5.90M a year |
| Mar 9 2037 | extension | Ignacio Pratt | 4 more years at $20.9M a year |
| Mar 9 2037 | extension | Shanquan Sutland | 5 more years at $11.3M a year |
| Mar 9 2037 | extension | Kasey Wenhurst | 5 more years at $12.4M a year |
| Mar 9 2037 | extension | Ladarius Edmont | 3 more years at $14.6M a year |
| Mar 9 2037 | extension | DeRon Cartdale | 3 more years at $18.3M a year |
| Mar 9 2037 | extension | Jude Elmley | 2 more years at $12.8M a year |
| Mar 9 2037 | negotiation | Mararius Saxland | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | extension | Edwin Granmont | 2 more years at $14.8M a year |
| Mar 9 2037 | extension | Gary Stonebrook | 4 more years at $8.60M a year |
| Mar 9 2037 | negotiation | Lefiti Fields | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | extension | Avery Kinney | 2 more years at $7.90M a year |
| Mar 9 2037 | negotiation | LaMarcus Bramham | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | tender | Quinvin Elmwell | erfa: $2130K |
| Mar 9 2037 | tender | Walker Eastland | original_round: $7100K |
| Mar 9 2037 | tender | Jayvonte Penden | erfa: $2130K |
| Mar 9 2037 | tender | Tervonte Camcott | second_round: $11227K |
| Mar 9 2037 | tender | Leon Hartmann | erfa: $1880K |
| Mar 9 2037 | tender | Rodney Elmlow | erfa: $1880K |
| Mar 9 2037 | tender | Termar Langward | erfa: $2130K |
| Mar 9 2037 | tender | Mararius Saxland | erfa: $2130K |
| Mar 9 2037 | tender | LaMarcus Bramham | erfa: $1880K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
