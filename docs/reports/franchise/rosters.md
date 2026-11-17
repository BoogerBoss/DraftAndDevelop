# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 155 | 147 | 148 | 155 | 155 | 145 | 158 | 144 | 137 | 132 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 215 | 140 | 180 | 281 | 161 | 175 | 153 | 145 | 228 | 242 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 626 | 925 | 968 | 966 | 970 | 963 | 1055 | 960 | 1022 | 958 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 29 | 32 | 32 |
| conduct_fine | 107 | 133 | 132 | 114 | 118 | 123 | 113 | 133 | 134 | 129 |
| contract_expired | 0 | 285 | 277 | 304 | 310 | 363 | 408 | 437 | 454 | 422 |
| core_extension | 14 | 16 | 20 | 33 | 17 | 15 | 17 | 12 | 20 | 18 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 237 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 287 | 300 | 269 | 307 | 298 | 292 | 281 | 280 | 324 | 310 |
| escalator | 0 | 0 | 0 | 2 | 1 | 2 | 0 | 0 | 0 | 1 |
| exit_interview | 84 | 96 | 101 | 98 | 109 | 101 | 106 | 92 | 114 | 107 |
| extension | 15 | 220 | 155 | 160 | 177 | 150 | 123 | 135 | 141 | 283 |
| facility_decline | 0 | 0 | 0 | 26 | 16 | 0 | 19 | 11 | 0 | 2 |
| flagrant_fine | 132 | 119 | 110 | 140 | 128 | 130 | 112 | 100 | 132 | 131 |
| front_load | 18 | 114 | 97 | 67 | 17 | 7 | 16 | 14 | 14 | 19 |
| futures | 313 | 315 | 318 | 318 | 317 | 320 | 319 | 320 | 313 | 319 |
| hold_in | 3 | 2 | 4 | 3 | 4 | 6 | 8 | 10 | 8 | 11 |
| holdout | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 3 | 2 | 4 | 3 | 5 | 7 | 8 | 10 | 8 | 11 |
| identity | 19 | 26 | 25 | 25 | 29 | 28 | 30 | 30 | 32 | 30 |
| injury | 807 | 771 | 789 | 830 | 842 | 841 | 863 | 810 | 792 | 798 |
| injury_aggravated | 12 | 15 | 5 | 14 | 7 | 9 | 23 | 12 | 10 | 10 |
| league_incident | 27 | 29 | 32 | 23 | 22 | 27 | 34 | 22 | 27 | 35 |
| league_ruling | 27 | 29 | 32 | 23 | 22 | 27 | 34 | 22 | 27 | 35 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 111 | 85 | 87 | 93 | 88 | 78 | 103 | 109 | 172 |
| offer_sheet | 0 | 2 | 1 | 4 | 4 | 5 | 3 | 4 | 4 | 2 |
| offer_sheet_matched | 0 | 2 | 1 | 2 | 3 | 4 | 1 | 4 | 4 | 1 |
| offer_sheet_not_matched | 0 | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 |
| pick_traded | 256 | 267 | 219 | 228 | 208 | 213 | 239 | 236 | 236 | 233 |
| poach | 4 | 3 | 3 | 3 | 3 | 2 | 2 | 4 | 3 | 6 |
| position_change | 0 | 1 | 1 | 1 | 1 | 3 | 1 | 1 | 3 | 4 |
| practice_injury | 64 | 74 | 76 | 70 | 53 | 49 | 49 | 65 | 66 | 64 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 135 | 126 | 130 | 144 | 130 | 129 | 141 | 125 | 118 | 127 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 558 | 394 | 316 | 292 | 297 | 285 | 283 | 296 | 309 | 299 |
| release_ps | 71 | 86 | 87 | 79 | 94 | 93 | 82 | 95 | 109 | 92 |
| report_fine | 7 | 12 | 8 | 15 | 15 | 19 | 17 | 9 | 14 | 11 |
| report_reaction | 95 | 93 | 96 | 115 | 89 | 112 | 97 | 79 | 92 | 100 |
| reputation | 5 | 35 | 56 | 20 | 12 | 19 | 14 | 15 | 11 | 12 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 298 | 268 | 298 | 311 | 290 | 301 | 321 | 317 | 267 | 280 |
| restructure | 8 | 12 | 22 | 16 | 49 | 39 | 32 | 48 | 45 | 36 |
| retire | 3 | 120 | 105 | 117 | 103 | 107 | 127 | 127 | 133 | 134 |
| returns_to_school | 49 | 39 | 43 | 48 | 54 | 42 | 56 | 54 | 42 | 45 |
| sign | 100 | 693 | 612 | 585 | 598 | 686 | 770 | 763 | 778 | 719 |
| sign_ps | 523 | 530 | 538 | 544 | 544 | 544 | 544 | 544 | 543 | 544 |
| tag | 253 | 229 | 230 | 237 | 243 | 243 | 249 | 234 | 251 | 243 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |
| tag_franchise | 0 | 12 | 18 | 14 | 14 | 14 | 17 | 17 | 15 | 26 |
| team_bonding | 0 | 28 | 24 | 30 | 30 | 31 | 31 | 32 | 32 | 32 |
| tender | 0 | 94 | 107 | 186 | 292 | 208 | 228 | 232 | 238 | 470 |
| trade | 83 | 79 | 60 | 63 | 49 | 61 | 75 | 75 | 67 | 67 |
| trade_acquire | 139 | 137 | 105 | 107 | 74 | 100 | 116 | 118 | 112 | 109 |
| trade_request | 14 | 11 | 17 | 21 | 23 | 23 | 47 | 13 | 34 | 30 |
| trade_request_withdrawn | 5 | 11 | 12 | 15 | 19 | 22 | 40 | 19 | 20 | 29 |
| udfa | 320 | 271 | 330 | 316 | 315 | 314 | 332 | 306 | 322 | 351 |
| untag | 0 | 211 | 192 | 188 | 197 | 196 | 196 | 204 | 204 | 206 |
| verbal_agreement | 0 | 13 | 4 | 3 | 2 | 3 | 2 | 0 | 1 | 6 |
| verbal_fell_through | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 841 | 1065 | 1148 | 1247 | 1131 | 1138 | 1208 | 1105 | 1250 | 1200 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 3 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 6 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 5 |
| Baltimore Harbormasters | 62 | 0 (0) | 7 | 0 | 3 |
| Pittsburgh Forge | 62 | 0 (0) | 6 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 5 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 1 |
| London Swans | 63 | 0 (0) | 5 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 6 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 5 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 2 |
| Minneapolis Pines | 63 | 0 (0) | 2 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 1 | 0 | 6 |
| Kansas City Twisters | 63 | 0 (0) | 4 | 0 | 1 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 7 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 7 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 4 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 3 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 7 |
| Mexico City Quetzales | 58 | 0 (0) | 6 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 7 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 7 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 21 2036 | reserve_injured_reserve | Ernesto Stout |  |
| Dec 21 2036 | sign | DeRon Knighter | 1 yr, $2010K a year |
| Dec 28 2036 | injury | Irvin Marstone | concussion, 5 game(s) (team sees 3-6) |
| Dec 28 2036 | injury | Maurion Falham | hamstring, 2 game(s) (team sees 1-4) |
| Dec 28 2036 | flagrant_fine | Matt Ralman | league fine $30000 (repeat: doubled) |
| Dec 28 2036 | reserve_injured_reserve | Irvin Marstone |  |
| Dec 28 2036 | activate | Julian Temlow |  |
| Feb 9 2037 | reputation |  | now known as: cuts_injured |
| Feb 9 2037 | exit_interview | Quinrick Elmdale | captain: no requests |
| Feb 9 2037 | exit_interview | Percy Blackcott | captain: no requests |
| Feb 9 2037 | identity |  | Offensive juggernaut (emerging) |
| Feb 9 2037 | futures | Kesean Redsley |  |
| Feb 9 2037 | futures | Keoni Wadden |  |
| Feb 9 2037 | futures | Jaysean Ridgeden |  |
| Feb 9 2037 | futures | Braxton Hardaway |  |
| Feb 9 2037 | futures | Edward Loftus |  |
| Feb 9 2037 | futures | Tyron Rutridge |  |
| Feb 9 2037 | futures | Trejuan Birchard |  |
| Feb 9 2037 | futures | Valentin Moses |  |
| Feb 9 2037 | futures | Malcom Manssley |  |
| Feb 9 2037 | futures | Lance Gladward |  |
| Feb 9 2037 | release_ps | Tylen Fitzgerald | season over |
| Feb 9 2037 | release_ps | LaMarcus Pickmont | season over |
| Feb 9 2037 | release_ps | Jordan Dorsley | season over |
| Feb 9 2037 | release_ps | Alijah Leota | season over |
| Feb 10 2037 | pro_bowl | Quinrick Elmdale | TE |
| Feb 10 2037 | all_league | Quinrick Elmdale | TE |
| Mar 3 2037 | tag_franchise | Gil Hull | $33.1M for 2037 |
| Mar 9 2037 | extension | Sergio Belcombe | 2 more years at $25.3M a year |
| Mar 9 2037 | extension | Davion Kirk | 5 more years at $17.8M a year |
| Mar 9 2037 | extension | Joshua Morby | 5 more years at $6.00M a year |
| Mar 9 2037 | extension | DeRon Cartdale | 3 more years at $21.5M a year |
| Mar 9 2037 | extension | Kameron Dorcott | 5 more years at $16.2M a year |
| Mar 9 2037 | extension | Jerome Leamore | 3 more years at $10.8M a year |
| Mar 9 2037 | negotiation | Gil Gladland | won't re-sign: cooling-off: signed on Nov 23 2036 |
| Mar 9 2037 | tender | DeRon Knighter | erfa: $2255K |
| Mar 9 2037 | tender | Hank Hollman | erfa: $2130K |
| Mar 9 2037 | tender | Devaughn Presdale | erfa: $1880K |
| Mar 9 2037 | tender | Bennett Bursley | erfa: $2005K |
| Mar 9 2037 | tender | Ty Perry | erfa: $2130K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
