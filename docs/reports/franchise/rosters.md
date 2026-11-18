# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 157 | 159 | 147 | 162 | 160 | 140 | 156 | 164 | 126 | 134 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 227 | 178 | 194 | 191 | 163 | 191 | 142 | 163 | 209 | 267 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 597 | 900 | 961 | 1018 | 970 | 974 | 977 | 972 | 966 | 941 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 123 | 121 | 133 | 116 | 130 | 127 | 113 | 148 | 129 | 127 |
| contract_expired | 0 | 271 | 276 | 322 | 330 | 360 | 365 | 401 | 445 | 407 |
| core_extension | 14 | 15 | 21 | 49 | 19 | 17 | 15 | 16 | 18 | 14 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 303 | 303 | 295 | 305 | 299 | 311 | 307 | 295 | 323 | 307 |
| escalator | 0 | 0 | 1 | 3 | 1 | 1 | 0 | 0 | 0 | 2 |
| exit_interview | 82 | 90 | 93 | 95 | 101 | 97 | 107 | 91 | 100 | 102 |
| extension | 15 | 226 | 158 | 163 | 164 | 149 | 118 | 146 | 167 | 297 |
| facility_order | 0 | 20 | 21 | 23 | 24 | 25 | 27 | 26 | 24 | 23 |
| facility_ready | 0 | 20 | 21 | 23 | 24 | 25 | 27 | 26 | 24 | 23 |
| flagrant_fine | 132 | 126 | 112 | 140 | 132 | 134 | 115 | 99 | 128 | 130 |
| front_load | 19 | 107 | 107 | 89 | 35 | 7 | 4 | 9 | 10 | 17 |
| futures | 316 | 316 | 319 | 317 | 320 | 314 | 314 | 319 | 320 | 317 |
| gm_fired | 0 | 3 | 11 | 3 | 4 | 8 | 2 | 2 | 11 | 4 |
| hc_fired | 0 | 1 | 7 | 1 | 3 | 3 | 2 | 1 | 7 | 2 |
| hold_in | 3 | 1 | 2 | 2 | 7 | 5 | 6 | 12 | 15 | 5 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 3 | 1 | 2 | 2 | 8 | 5 | 6 | 12 | 15 | 5 |
| identity | 15 | 24 | 24 | 26 | 26 | 26 | 26 | 30 | 29 | 29 |
| injury | 807 | 779 | 779 | 839 | 843 | 832 | 859 | 816 | 783 | 800 |
| injury_aggravated | 10 | 16 | 15 | 13 | 13 | 7 | 12 | 8 | 12 | 13 |
| league_incident | 23 | 28 | 28 | 31 | 30 | 21 | 32 | 22 | 25 | 36 |
| league_ruling | 23 | 28 | 28 | 31 | 30 | 21 | 32 | 22 | 25 | 36 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 102 | 91 | 91 | 89 | 64 | 80 | 94 | 104 | 152 |
| offer_sheet | 0 | 5 | 1 | 4 | 1 | 3 | 4 | 3 | 3 | 1 |
| offer_sheet_matched | 0 | 3 | 1 | 4 | 1 | 3 | 4 | 3 | 3 | 1 |
| owner_meeting | 12 | 22 | 20 | 20 | 22 | 21 | 19 | 19 | 29 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 30 | 31 | 30 | 30 | 28 | 28 | 27 | 31 | 26 |
| pick_traded | 254 | 240 | 229 | 231 | 184 | 243 | 205 | 243 | 235 | 265 |
| poach | 3 | 4 | 2 | 4 | 4 | 2 | 2 | 5 | 5 | 3 |
| position_change | 0 | 1 | 2 | 3 | 2 | 3 | 1 | 2 | 3 | 4 |
| practice_injury | 63 | 75 | 78 | 65 | 57 | 50 | 51 | 65 | 64 | 61 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 126 | 138 | 132 | 135 | 121 | 135 | 153 | 133 | 112 | 120 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 563 | 396 | 305 | 272 | 312 | 294 | 305 | 301 | 316 | 316 |
| release_ps | 77 | 71 | 81 | 81 | 98 | 93 | 75 | 87 | 107 | 104 |
| report_fine | 5 | 13 | 9 | 10 | 21 | 23 | 13 | 7 | 15 | 11 |
| report_reaction | 93 | 107 | 88 | 75 | 79 | 89 | 68 | 69 | 86 | 79 |
| reputation | 6 | 37 | 56 | 17 | 15 | 20 | 17 | 22 | 14 | 15 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 296 | 287 | 295 | 319 | 290 | 287 | 303 | 324 | 256 | 278 |
| restructure | 9 | 6 | 9 | 11 | 61 | 58 | 49 | 49 | 34 | 32 |
| retire | 2 | 113 | 106 | 107 | 122 | 131 | 109 | 127 | 170 | 135 |
| returns_to_school | 49 | 38 | 44 | 48 | 54 | 41 | 56 | 53 | 42 | 47 |
| sign | 82 | 640 | 586 | 654 | 643 | 690 | 640 | 746 | 750 | 718 |
| sign_ps | 522 | 529 | 534 | 537 | 543 | 544 | 544 | 544 | 544 | 544 |
| tag | 251 | 223 | 229 | 232 | 230 | 244 | 241 | 234 | 243 | 241 |
| tag_broken | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 1 |
| tag_franchise | 0 | 13 | 18 | 15 | 15 | 14 | 14 | 11 | 9 | 20 |
| team_bonding | 0 | 26 | 26 | 29 | 30 | 30 | 30 | 32 | 32 | 32 |
| tender | 0 | 95 | 133 | 178 | 277 | 196 | 236 | 247 | 243 | 483 |
| trade | 82 | 67 | 69 | 64 | 45 | 64 | 50 | 76 | 67 | 76 |
| trade_acquire | 135 | 113 | 121 | 107 | 72 | 104 | 75 | 120 | 104 | 120 |
| trade_request | 12 | 7 | 11 | 13 | 11 | 25 | 22 | 12 | 22 | 19 |
| trade_request_withdrawn | 4 | 7 | 6 | 13 | 8 | 17 | 18 | 16 | 14 | 13 |
| udfa | 320 | 271 | 331 | 314 | 316 | 314 | 333 | 305 | 323 | 331 |
| untag | 0 | 201 | 186 | 199 | 194 | 197 | 201 | 201 | 194 | 200 |
| verbal_agreement | 0 | 10 | 7 | 4 | 3 | 3 | 4 | 2 | 1 | 3 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| waive | 824 | 1078 | 1155 | 1209 | 1133 | 1165 | 1119 | 1135 | 1175 | 1208 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 62 | 0 (0) | 8 | 0 | 4 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 4 |
| Baltimore Harbormasters | 63 | 0 (0) | 7 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 2 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 5 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 2 |
| London Swans | 63 | 0 (0) | 5 | 0 | 1 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 4 |
| Paris Lumière | 62 | 0 (0) | 7 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 7 | 0 | 2 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 0 | 0 | 4 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 8 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 8 | 0 | 8 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 7 |
| New Orleans Bayou | 62 | 0 (0) | 3 | 0 | 7 |
| Mexico City Quetzales | 57 | 0 (0) | 5 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 7 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 21 2036 | injury | DeVaun Westings | back, 5 game(s) (team sees 3-6) |
| Dec 21 2036 | reserve_injured_reserve | DeVaun Westings |  |
| Dec 21 2036 | promote | Franklin Darberg |  |
| Dec 28 2036 | injury | Hakeem Ellstone | concussion, 5 game(s) (team sees 3-6) |
| Dec 28 2036 | injury | Feleti Southford | knee, 2 game(s) (team sees 1-4) |
| Dec 28 2036 | flagrant_fine | Rory Wardward | league fine $30000 (repeat: doubled) |
| Dec 28 2036 | reserve_injured_reserve | Hakeem Ellstone |  |
| Dec 28 2036 | activate | Shamar Midburn |  |
| Feb 9 2037 | reputation |  | now known as: trades_veterans |
| Feb 9 2037 | exit_interview | Benjamin Bramcott | captain: no requests |
| Feb 9 2037 | exit_interview | Marante Ramworth | captain: no requests |
| Feb 9 2037 | exit_interview | Lorenzo Garrwood | captain: no requests |
| Feb 9 2037 | identity |  | Big spenders (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: met -> standing High; pitch for facilities money accepted |
| Feb 9 2037 | futures | DeVon Bircher |  |
| Feb 9 2037 | futures | Wallace Farnwood |  |
| Feb 9 2037 | futures | Devaughn Presdale |  |
| Feb 9 2037 | futures | Devin Holwick |  |
| Feb 9 2037 | futures | Whit Dunbrook |  |
| Feb 9 2037 | futures | Jayrick Ashlow |  |
| Feb 9 2037 | futures | Kenmari Marshberg |  |
| Feb 9 2037 | futures | Lincoln Marings |  |
| Feb 9 2037 | futures | Ollie Whitmore |  |
| Feb 10 2037 | pro_bowl | Hernan Granell | CB |
| Mar 9 2037 | negotiation | Jaarius Medard | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Tremayne Wakefield | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | negotiation | Tuli Stanridge | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | negotiation | Floyd Bransley | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | tender | Anders Lindlow | second_round: $11404K |
| Mar 9 2037 | tender | Lewis Saxford | erfa: $2035K |
| Mar 9 2037 | tender | Jaarius Medard | erfa: $2165K |
| Mar 9 2037 | tender | Franklin Darberg | erfa: $1910K |
| Mar 9 2037 | tender | Ashton Rutsley | erfa: $2035K |
| Mar 9 2037 | tender | Tervonte Camcott | right_of_first_refusal: $6964K |
| Mar 9 2037 | tender | Fabian Granstone | erfa: $1910K |
| Mar 9 2037 | tender | Kameron Dorcott | erfa: $2165K |
| Mar 9 2037 | tender | Carl Brookwell | erfa: $2035K |
| Mar 9 2037 | tender | Shanrell Drumby | erfa: $1910K |
| Mar 9 2037 | tender | Tuli Stanridge | erfa: $2035K |
| Mar 9 2037 | tender | Floyd Bransley | erfa: $1910K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
