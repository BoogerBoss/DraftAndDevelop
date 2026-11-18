# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 155 | 145 | 141 | 145 | 143 | 135 | 158 | 144 | 139 | 143 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 178 | 213 | 199 | 204 | 225 | 206 | 182 | 186 | 154 | 241 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 682 | 968 | 1108 | 1097 | 1161 | 1093 | 1109 | 1078 | 1094 | 1090 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 113 | 112 | 137 | 120 | 116 | 117 | 116 | 137 | 133 | 137 |
| contract_expired | 0 | 357 | 331 | 344 | 376 | 401 | 366 | 366 | 364 | 342 |
| core_extension | 12 | 7 | 14 | 27 | 14 | 14 | 29 | 13 | 17 | 19 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 301 | 303 | 293 | 253 | 284 | 311 | 254 | 318 | 270 | 285 |
| escalator | 0 | 0 | 0 | 0 | 3 | 2 | 3 | 2 | 2 | 1 |
| exit_interview | 87 | 92 | 95 | 95 | 94 | 87 | 90 | 92 | 96 | 93 |
| extension | 15 | 184 | 145 | 139 | 147 | 144 | 149 | 118 | 149 | 282 |
| facility_order | 0 | 21 | 21 | 19 | 23 | 21 | 26 | 28 | 25 | 23 |
| facility_ready | 0 | 21 | 21 | 19 | 23 | 21 | 26 | 28 | 25 | 23 |
| flagrant_fine | 132 | 120 | 111 | 136 | 130 | 131 | 114 | 100 | 131 | 134 |
| front_load | 24 | 47 | 51 | 35 | 33 | 38 | 36 | 45 | 50 | 29 |
| futures | 320 | 320 | 316 | 320 | 311 | 319 | 315 | 318 | 320 | 319 |
| gm_fired | 3 | 6 | 4 | 4 | 3 | 4 | 4 | 4 | 7 | 4 |
| hc_fired | 0 | 3 | 3 | 1 | 2 | 1 | 3 | 2 | 4 | 2 |
| hold_in | 2 | 2 | 2 | 3 | 2 | 4 | 5 | 11 | 5 | 7 |
| holdout | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 2 | 2 | 3 | 3 | 2 | 5 | 5 | 11 | 5 | 7 |
| identity | 26 | 24 | 24 | 29 | 27 | 28 | 30 | 31 | 32 | 32 |
| injury | 807 | 777 | 785 | 819 | 838 | 834 | 852 | 827 | 782 | 799 |
| injury_aggravated | 14 | 13 | 12 | 7 | 13 | 12 | 10 | 10 | 5 | 17 |
| june1_tender | 0 | 0 | 2 | 3 | 4 | 3 | 1 | 7 | 3 | 0 |
| league_incident | 27 | 35 | 35 | 23 | 23 | 23 | 31 | 21 | 22 | 38 |
| league_ruling | 27 | 35 | 35 | 23 | 23 | 23 | 31 | 21 | 22 | 38 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 73 | 71 | 75 | 79 | 70 | 104 | 94 | 98 | 170 |
| offer_sheet | 0 | 3 | 1 | 4 | 4 | 6 | 3 | 2 | 3 | 1 |
| offer_sheet_matched | 0 | 1 | 1 | 4 | 3 | 5 | 2 | 2 | 3 | 1 |
| owner_meeting | 14 | 24 | 14 | 11 | 11 | 15 | 16 | 18 | 17 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 29 | 30 | 30 | 30 | 35 | 30 | 25 | 28 | 24 |
| pick_traded | 255 | 201 | 214 | 217 | 227 | 229 | 234 | 207 | 215 | 226 |
| poach | 1 | 2 | 3 | 2 | 1 | 4 | 5 | 7 | 0 | 4 |
| position_change | 0 | 2 | 4 | 1 | 1 | 1 | 1 | 1 | 3 | 3 |
| practice_injury | 63 | 71 | 81 | 67 | 60 | 46 | 54 | 65 | 65 | 64 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 125 | 119 | 132 | 129 | 128 | 113 | 137 | 143 | 118 | 136 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 511 | 254 | 234 | 193 | 206 | 202 | 212 | 221 | 206 | 208 |
| release_ps | 73 | 86 | 79 | 90 | 101 | 108 | 87 | 76 | 106 | 85 |
| report_fine | 8 | 17 | 13 | 13 | 15 | 5 | 7 | 5 | 10 | 12 |
| report_reaction | 89 | 94 | 111 | 68 | 80 | 85 | 69 | 67 | 71 | 71 |
| reputation | 6 | 48 | 56 | 10 | 10 | 15 | 18 | 17 | 16 | 13 |
| reserve_did_not_report | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 298 | 264 | 285 | 303 | 270 | 280 | 321 | 309 | 260 | 292 |
| restructure | 29 | 20 | 39 | 32 | 23 | 27 | 39 | 33 | 30 | 29 |
| retire | 5 | 136 | 121 | 126 | 120 | 118 | 116 | 121 | 163 | 128 |
| returns_to_school | 49 | 39 | 44 | 48 | 54 | 42 | 55 | 53 | 42 | 45 |
| sign | 122 | 684 | 729 | 698 | 762 | 791 | 721 | 705 | 686 | 674 |
| sign_ps | 519 | 527 | 530 | 541 | 541 | 544 | 544 | 544 | 544 | 544 |
| tag | 262 | 228 | 226 | 237 | 229 | 213 | 220 | 232 | 227 | 226 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 2 | 0 |
| tag_franchise | 0 | 18 | 18 | 14 | 16 | 18 | 15 | 14 | 7 | 14 |
| team_bonding | 0 | 29 | 30 | 28 | 32 | 31 | 31 | 31 | 32 | 29 |
| tender | 0 | 98 | 111 | 177 | 269 | 212 | 242 | 229 | 232 | 429 |
| trade | 78 | 52 | 54 | 61 | 63 | 69 | 71 | 57 | 63 | 62 |
| trade_acquire | 124 | 77 | 81 | 97 | 100 | 113 | 129 | 88 | 102 | 99 |
| trade_request | 13 | 8 | 10 | 19 | 16 | 8 | 8 | 10 | 9 | 10 |
| trade_request_withdrawn | 8 | 9 | 6 | 15 | 13 | 11 | 10 | 6 | 8 | 6 |
| udfa | 320 | 271 | 330 | 315 | 316 | 314 | 332 | 307 | 322 | 331 |
| untag | 0 | 204 | 196 | 183 | 187 | 181 | 175 | 169 | 191 | 185 |
| verbal_agreement | 0 | 10 | 7 | 0 | 3 | 2 | 3 | 9 | 2 | 7 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 860 | 1181 | 1307 | 1301 | 1386 | 1299 | 1291 | 1264 | 1248 | 1331 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 3 |
| Boston Freedom | 57 | 0 (0) | 4 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 4 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 7 | 0 | 3 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 7 |
| Cleveland Iron | 63 | 0 (0) | 2 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 5 | 0 | 6 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 2 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 2 |
| London Swans | 62 | 0 (0) | 8 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 5 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 6 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 7 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 6 |
| Minneapolis Pines | 63 | 0 (0) | 1 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 1 | 0 | 6 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 6 | 0 | 6 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 7 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 8 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 6 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 6 | 0 | 3 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 21 2036 | promote | Sergio Redmore |  |
| Dec 28 2036 | injury | Sergio Redmore | concussion, 3 game(s) (team sees 1-4) |
| Dec 28 2036 | injury | Ellery Millridge | knee, 5 game(s) (team sees 4-7) |
| Dec 28 2036 | conduct_fine | Walker Eastland | missed_practice: fined $40000 |
| Dec 28 2036 | flagrant_fine | Jerome Weathers | league fine $15000 |
| Dec 28 2036 | reserve_injured_reserve | Ellery Millridge |  |
| Dec 28 2036 | promote | Roman Greenley |  |
| Feb 9 2037 | reputation |  | now known as: trades_veterans |
| Feb 9 2037 | exit_interview | Quinrick Elmdale | captain: no requests |
| Feb 9 2037 | exit_interview | Jamel Greenden | captain: no requests |
| Feb 9 2037 | identity |  | Win-now (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: missed; Keep the fans with us: met; Win the division: missed -> standing Neutral; pitch for facilities money accepted |
| Feb 9 2037 | futures | Trent Velez |  |
| Feb 9 2037 | futures | Devaughn Sandman |  |
| Feb 9 2037 | futures | Rob Lindsley |  |
| Feb 9 2037 | futures | Tyandre Boone |  |
| Feb 9 2037 | futures | Nico Birchings |  |
| Feb 9 2037 | futures | Treandre Knightden |  |
| Feb 9 2037 | futures | Kenmari Marshberg |  |
| Feb 9 2037 | futures | Odell Drumell |  |
| Feb 9 2037 | futures | Damon Wenhurst |  |
| Feb 9 2037 | futures | Tunde Mbeki |  |
| Feb 10 2037 | pro_bowl | Kemond Darridge | CB |
| Mar 9 2037 | extension | Rob Warman | 3 more years at $13.2M a year |
| Mar 9 2037 | negotiation | Josiah Crane | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Jude Elmley | won't re-sign: cooling-off: signed on Nov 23 2036 |
| Mar 9 2037 | negotiation | Uriah Coleman | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | negotiation | Penei Chestercombe | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | negotiation | Roman Greenley | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | tender | Sergio Redmore | erfa: $2145K |
| Mar 9 2037 | tender | Walker Eastland | original_round: $7146K |
| Mar 9 2037 | tender | Quinlen Norer | first_round: $15767K |
| Mar 9 2037 | tender | Roman Greenley | erfa: $2270K |
| Mar 9 2037 | tender | Tremar Ridley | first_round: $15767K |
| Mar 9 2037 | tender | Blake Ralwick | first_round: $15767K |
| Mar 9 2037 | tender | Leonard Bridgewood | erfa: $1890K |
| Mar 9 2037 | tender | Diego Montoya | erfa: $2145K |
| Mar 9 2037 | tender | Mararius Saxland | erfa: $2145K |
| Mar 9 2037 | tender | LaQuan Cannon | erfa: $2020K |
| Mar 9 2037 | tender | Penei Chestercombe | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
