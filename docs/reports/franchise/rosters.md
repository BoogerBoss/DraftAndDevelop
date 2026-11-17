# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 156 | 154 | 146 | 155 | 160 | 154 | 152 | 158 | 128 | 124 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 215 | 150 | 180 | 214 | 167 | 269 | 179 | 196 | 200 | 269 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 628 | 906 | 976 | 1001 | 988 | 948 | 1009 | 947 | 923 | 932 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 29 | 26 | 32 |
| contract_expired | 0 | 281 | 279 | 293 | 328 | 352 | 361 | 423 | 412 | 415 |
| core_extension | 14 | 15 | 23 | 39 | 9 | 16 | 25 | 16 | 24 | 15 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 282 | 253 | 275 | 257 | 283 | 325 | 324 | 288 | 281 | 358 |
| escalator | 0 | 0 | 1 | 0 | 1 | 0 | 1 | 1 | 0 | 1 |
| extension | 15 | 215 | 153 | 164 | 175 | 156 | 145 | 143 | 145 | 272 |
| facility_decline | 0 | 0 | 0 | 26 | 16 | 0 | 19 | 11 | 0 | 2 |
| front_load | 18 | 95 | 103 | 97 | 29 | 16 | 30 | 21 | 35 | 32 |
| futures | 316 | 318 | 315 | 310 | 318 | 319 | 317 | 318 | 320 | 320 |
| hold_in | 3 | 2 | 3 | 3 | 9 | 4 | 11 | 13 | 9 | 11 |
| holdout | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 3 | 2 | 3 | 3 | 10 | 5 | 11 | 13 | 9 | 11 |
| injury | 807 | 785 | 789 | 832 | 853 | 832 | 850 | 808 | 783 | 800 |
| injury_aggravated | 12 | 14 | 7 | 12 | 8 | 8 | 19 | 8 | 18 | 14 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 102 | 88 | 103 | 88 | 80 | 80 | 96 | 76 | 171 |
| offer_sheet | 0 | 2 | 1 | 4 | 5 | 4 | 3 | 3 | 4 | 0 |
| offer_sheet_matched | 0 | 2 | 1 | 4 | 4 | 3 | 3 | 3 | 4 | 0 |
| pick_traded | 255 | 236 | 253 | 271 | 212 | 213 | 208 | 213 | 241 | 250 |
| poach | 3 | 3 | 2 | 7 | 1 | 3 | 1 | 1 | 2 | 0 |
| position_change | 0 | 1 | 2 | 2 | 2 | 1 | 1 | 2 | 3 | 3 |
| practice_injury | 64 | 74 | 76 | 66 | 57 | 50 | 49 | 66 | 62 | 63 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 130 | 132 | 139 | 156 | 142 | 113 | 139 | 149 | 109 | 124 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 558 | 391 | 298 | 273 | 289 | 279 | 295 | 313 | 305 | 304 |
| release_ps | 74 | 80 | 79 | 67 | 83 | 109 | 87 | 76 | 113 | 100 |
| report_fine | 7 | 11 | 10 | 13 | 13 | 19 | 13 | 15 | 20 | 8 |
| report_reaction | 98 | 93 | 91 | 94 | 88 | 100 | 92 | 84 | 100 | 88 |
| reputation | 5 | 35 | 59 | 18 | 12 | 20 | 17 | 22 | 9 | 16 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 297 | 274 | 291 | 315 | 293 | 287 | 313 | 322 | 254 | 280 |
| restructure | 9 | 5 | 10 | 33 | 33 | 53 | 31 | 43 | 43 | 39 |
| retire | 1 | 113 | 116 | 100 | 115 | 105 | 110 | 126 | 159 | 145 |
| returns_to_school | 49 | 38 | 44 | 49 | 54 | 43 | 55 | 52 | 42 | 46 |
| sign | 106 | 649 | 604 | 590 | 622 | 628 | 714 | 699 | 669 | 722 |
| sign_ps | 523 | 533 | 535 | 540 | 544 | 544 | 544 | 544 | 544 | 544 |
| tag | 249 | 225 | 226 | 230 | 232 | 225 | 228 | 239 | 231 | 232 |
| tag_broken | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |
| tag_franchise | 0 | 14 | 20 | 15 | 15 | 17 | 14 | 11 | 10 | 19 |
| team_bonding | 0 | 28 | 24 | 29 | 32 | 31 | 30 | 31 | 32 | 32 |
| tender | 0 | 95 | 119 | 205 | 277 | 206 | 222 | 240 | 248 | 491 |
| trade | 82 | 71 | 68 | 76 | 53 | 57 | 63 | 64 | 77 | 71 |
| trade_acquire | 137 | 126 | 111 | 125 | 83 | 93 | 106 | 98 | 117 | 123 |
| trade_request | 9 | 6 | 11 | 8 | 13 | 11 | 11 | 18 | 11 | 12 |
| trade_request_withdrawn | 1 | 8 | 9 | 8 | 7 | 9 | 12 | 10 | 12 | 10 |
| udfa | 320 | 271 | 331 | 314 | 315 | 315 | 331 | 308 | 323 | 330 |
| untag | 0 | 208 | 183 | 193 | 197 | 192 | 193 | 198 | 204 | 199 |
| verbal_agreement | 0 | 11 | 7 | 3 | 0 | 3 | 2 | 2 | 0 | 1 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| waive | 843 | 1056 | 1156 | 1215 | 1155 | 1217 | 1188 | 1143 | 1123 | 1201 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 7 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 5 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 7 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 2 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 8 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 2 |
| Carolina Charm | 58 | 0 (0) | 3 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 2 |
| London Swans | 63 | 0 (0) | 7 | 0 | 5 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 3 |
| Madrid Imperials | 63 | 0 (0) | 7 | 0 | 2 |
| Chicago Blizzard | 63 | 0 (0) | 5 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 0 | 0 | 6 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 9 | 0 | 5 |
| Las Vegas Neon | 59 | 0 (0) | 7 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 8 |
| Houston Slicks | 63 | 0 (0) | 8 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 7 |
| Mexico City Quetzales | 63 | 0 (0) | 6 | 0 | 7 |
| Los Angeles Comets | 63 | 0 (0) | 7 | 0 | 5 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 2 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | injury | Stefan Chesterden | concussion, 6 game(s) (team sees 4-7) |
| Dec 28 2036 | injury | Kody Goldsley | hamstring, 1 game(s) (team sees 0-3) |
| Dec 28 2036 | reserve_injured_reserve | Stefan Chesterden |  |
| Dec 28 2036 | activate | Chad Cranwin |  |
| Dec 28 2036 | waive | LaMarcus Bramham | made room for an IR return |
| Dec 28 2036 | activate | Neal Key |  |
| Dec 29 2036 | cleared_waivers | LaMarcus Bramham |  |
| Feb 9 2037 | futures | Ronald Lara |  |
| Feb 9 2037 | futures | Henry Ralfield |  |
| Feb 9 2037 | futures | Bryant Roach |  |
| Feb 9 2037 | futures | Dayvon Kirker |  |
| Feb 9 2037 | futures | Bastian Dorhurst |  |
| Feb 9 2037 | futures | Alan Sandwick |  |
| Feb 9 2037 | futures | Colby Fairbrook |  |
| Feb 9 2037 | futures | Frank Weber |  |
| Feb 9 2037 | futures | Carter Easley |  |
| Feb 9 2037 | futures | Knox Preshurst |  |
| Feb 9 2037 | release_ps | Ernie Stallworth | season over |
| Feb 10 2037 | pro_bowl | Stetson Wardburn | QB |
| Mar 9 2037 | extension | Rob Warman | 3 more years at $13.4M a year |
| Mar 9 2037 | extension | Davis Watts | 6 more years at $5.20M a year |
| Mar 9 2037 | extension | Tremaine Pemton | 4 more years at $23.3M a year |
| Mar 9 2037 | extension | Felix Knightfield | 3 more years at $18.3M a year |
| Mar 9 2037 | negotiation | Termar Granlow | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Willis Darwick | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Bobby Foxings | 5 more years at $3.60M a year |
| Mar 9 2037 | extension | Devon Stonecott | 2 more years at $3.40M a year |
| Mar 9 2037 | extension | Gary Stonebrook | 4 more years at $8.50M a year |
| Mar 9 2037 | negotiation | Gil Gladland | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | tender | Shanquan Sutland | second_round: $11227K |
| Mar 9 2037 | tender | Jaylin Dorwell | erfa: $2005K |
| Mar 9 2037 | tender | Jamie Dobbins | original_round: $7100K |
| Mar 9 2037 | tender | Tremar Ridley | first_round: $15667K |
| Mar 9 2037 | tender | Raul Millward | erfa: $2005K |
| Mar 9 2037 | tender | Tervonte Camcott | second_round: $11227K |
| Mar 9 2037 | tender | LaMarcus Pineden | erfa: $2130K |
| Mar 9 2037 | tender | Termar Langward | erfa: $2130K |
| Mar 9 2037 | tender | LaRick Clayberg | erfa: $2005K |
| Mar 9 2037 | tender | DeVin Atherwick | erfa: $2005K |
| Mar 9 2037 | tender | Keoni Wadden | erfa: $1880K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
