# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 107 | 110 | 134 | 129 | 129 | 147 | 115 | 123 | 102 | 134 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 225 | 196 | 176 | 159 | 152 | 213 | 203 | 181 | 237 | 150 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 588 | 866 | 993 | 998 | 967 | 999 | 967 | 981 | 957 | 978 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 26 | 32 | 32 |
| contract_expired | 0 | 269 | 284 | 288 | 301 | 368 | 389 | 420 | 445 | 454 |
| core_extension | 14 | 16 | 24 | 39 | 11 | 14 | 18 | 15 | 16 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 293 | 310 | 271 | 273 | 334 | 277 | 317 | 331 | 317 | 255 |
| escalator | 0 | 0 | 0 | 1 | 0 | 2 | 1 | 0 | 0 | 1 |
| extension | 15 | 222 | 152 | 188 | 182 | 141 | 132 | 144 | 147 | 280 |
| front_load | 18 | 116 | 106 | 89 | 41 | 11 | 6 | 17 | 18 | 28 |
| futures | 318 | 318 | 319 | 320 | 320 | 317 | 320 | 320 | 320 | 320 |
| hold_in | 3 | 1 | 3 | 2 | 7 | 7 | 8 | 11 | 10 | 11 |
| holdout | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 3 | 1 | 4 | 2 | 7 | 7 | 8 | 11 | 10 | 11 |
| injury | 807 | 796 | 790 | 825 | 851 | 823 | 849 | 827 | 783 | 795 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 82 | 95 | 68 | 66 | 81 | 74 | 93 | 72 | 154 |
| offer_sheet | 0 | 3 | 1 | 2 | 5 | 6 | 6 | 6 | 2 | 3 |
| offer_sheet_matched | 0 | 3 | 1 | 2 | 4 | 5 | 6 | 3 | 2 | 2 |
| offer_sheet_not_matched | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2 | 0 | 0 |
| pick_traded | 268 | 281 | 224 | 212 | 230 | 216 | 224 | 194 | 237 | 214 |
| poach | 3 | 4 | 5 | 1 | 6 | 1 | 3 | 5 | 3 | 5 |
| position_change | 0 | 1 | 0 | 2 | 1 | 2 | 2 | 1 | 3 | 4 |
| practice_injury | 64 | 74 | 78 | 60 | 60 | 50 | 52 | 63 | 66 | 61 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 109 | 129 | 107 | 117 | 118 | 115 | 113 | 98 | 108 | 105 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 562 | 385 | 284 | 268 | 278 | 276 | 295 | 270 | 282 | 287 |
| release_ps | 95 | 79 | 103 | 103 | 100 | 111 | 107 | 121 | 109 | 114 |
| reputation | 8 | 28 | 59 | 21 | 21 | 22 | 21 | 18 | 13 | 12 |
| reserve_did_not_report | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 228 | 244 | 249 | 245 | 251 | 276 | 241 | 244 | 228 | 257 |
| restructure | 8 | 21 | 12 | 20 | 55 | 38 | 41 | 50 | 45 | 29 |
| retire | 3 | 121 | 108 | 110 | 120 | 108 | 105 | 126 | 129 | 126 |
| returns_to_school | 49 | 39 | 44 | 48 | 54 | 42 | 56 | 53 | 42 | 45 |
| sign | 71 | 635 | 598 | 611 | 608 | 713 | 688 | 757 | 744 | 755 |
| sign_ps | 525 | 530 | 534 | 541 | 544 | 544 | 543 | 544 | 540 | 544 |
| tag | 240 | 216 | 216 | 220 | 220 | 213 | 219 | 223 | 222 | 220 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 1 | 0 |
| tag_franchise | 0 | 13 | 16 | 13 | 15 | 18 | 18 | 15 | 11 | 25 |
| tender | 0 | 74 | 126 | 150 | 241 | 201 | 214 | 220 | 212 | 448 |
| trade | 90 | 86 | 58 | 51 | 61 | 54 | 70 | 50 | 65 | 69 |
| trade_acquire | 153 | 143 | 97 | 80 | 105 | 80 | 109 | 73 | 89 | 110 |
| udfa | 320 | 271 | 330 | 315 | 316 | 314 | 332 | 306 | 323 | 331 |
| untag | 0 | 192 | 173 | 185 | 186 | 190 | 184 | 189 | 192 | 191 |
| verbal_agreement | 0 | 9 | 5 | 2 | 1 | 2 | 2 | 1 | 2 | 2 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| waive | 813 | 1062 | 1169 | 1157 | 1119 | 1212 | 1170 | 1162 | 1194 | 1128 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 6 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 1 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 9 | 0 | 2 |
| Pittsburgh Forge | 63 | 0 (0) | 3 | 0 | 1 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 5 |
| Miami Sol | 63 | 0 (0) | 4 | 0 | 6 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 2 |
| London Swans | 63 | 0 (0) | 6 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 3 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 6 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 5 |
| Minneapolis Pines | 63 | 0 (0) | 2 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 4 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 5 | 0 | 7 |
| St. Louis Archers | 63 | 0 (0) | 7 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 7 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 3 |
| Mexico City Quetzales | 63 | 0 (0) | 2 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 6 | 0 | 8 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | reserve_injured_reserve | Raquan Goldby |  |
| Dec 28 2036 | reserve_injured_reserve | Ernest Leawell |  |
| Dec 28 2036 | activate | Terarius Silverton |  |
| Dec 28 2036 | promote | Deante Birchford |  |
| Feb 9 2037 | futures | Trent Velez |  |
| Feb 9 2037 | futures | Trequan Hollard |  |
| Feb 9 2037 | futures | Shannon Garrdale |  |
| Feb 9 2037 | futures | Devaughn Presdale |  |
| Feb 9 2037 | futures | Wallace Farnwood |  |
| Feb 9 2037 | futures | Anfernee Halcott |  |
| Feb 9 2037 | futures | Keshawn Walwin |  |
| Feb 9 2037 | futures | Boyd Langell |  |
| Feb 9 2037 | futures | Sergio Redmore |  |
| Feb 9 2037 | futures | Fabian Pickley |  |
| Feb 10 2037 | pro_bowl | Darjuan Uche | DL |
| Feb 10 2037 | pro_bowl | Marandre Falell | Edge |
| Feb 10 2037 | pro_bowl | Thaddeus Garland | LB |
| Feb 10 2037 | pro_bowl | DaVaun McDaniel | WR |
| Feb 10 2037 | pro_bowl | Raymond Little | WR |
| Feb 10 2037 | all_league | Darjuan Uche | DL |
| Feb 10 2037 | all_league | DaVaun McDaniel | WR |
| Mar 3 2037 | tag_franchise | Josh Perkins | $66.4M for 2037 |
| Mar 9 2037 | extension | Raymond Little | 4 more years at $57.2M a year |
| Mar 9 2037 | negotiation | Chad Roman | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | extension | Calvin Hartmont | 5 more years at $3.40M a year |
| Mar 9 2037 | extension | Kenrell Jordan | 5 more years at $18.0M a year |
| Mar 9 2037 | negotiation | DeMond Sandfield | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Shanquan Sutland | 5 more years at $7.50M a year |
| Mar 9 2037 | extension | Termarcus Tuilagi | 6 more years at $5.80M a year |
| Mar 9 2037 | negotiation | Henry Ralfield | won't re-sign: cooling-off: signed on Sep 21 2036 |
| Mar 9 2037 | negotiation | Quinron Ellings | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | tender | Walker Eastland | original_round: $7100K |
| Mar 9 2037 | tender | DeMond Sandfield | second_round: $11227K |
| Mar 9 2037 | tender | Quinron Ellings | erfa: $2005K |
| Mar 9 2037 | tender | Carter Easley | erfa: $2005K |
| Mar 9 2037 | tender | Leonard Bridgewood | erfa: $1880K |
| Mar 9 2037 | tender | Odell Drumell | erfa: $1880K |
| Mar 9 2037 | tender | Rodney Elmlow | erfa: $1880K |
| Mar 9 2037 | tender | Deante Birchford | erfa: $1880K |
| Mar 9 2037 | tender | Henry Ralfield | erfa: $2005K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
