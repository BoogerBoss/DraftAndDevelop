# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 131 | 142 | 139 | 131 | 147 | 133 | 149 | 125 | 121 | 139 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 27 | 28 | 40 | 29 | 29 | 26 | 32 | 42 | 29 | 37 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 176 | 212 | 180 | 295 | 257 | 232 | 210 | 154 | 203 | 197 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 664 | 984 | 1110 | 1127 | 1119 | 1161 | 1107 | 1077 | 1134 | 1076 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 110 | 123 | 137 | 118 | 123 | 109 | 130 | 148 | 126 | 134 |
| contract_expired | 0 | 355 | 329 | 335 | 330 | 410 | 342 | 319 | 363 | 329 |
| core_extension | 12 | 10 | 10 | 29 | 21 | 17 | 22 | 17 | 14 | 15 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 271 | 266 | 304 | 305 | 323 | 327 | 253 | 309 | 267 | 285 |
| escalator | 0 | 0 | 0 | 1 | 0 | 1 | 2 | 2 | 2 | 1 |
| exit_interview | 91 | 97 | 96 | 99 | 107 | 94 | 89 | 89 | 101 | 96 |
| extension | 15 | 193 | 147 | 162 | 169 | 142 | 152 | 137 | 139 | 291 |
| facility_order | 0 | 22 | 21 | 23 | 22 | 23 | 27 | 25 | 27 | 22 |
| facility_ready | 0 | 22 | 21 | 23 | 22 | 23 | 27 | 25 | 27 | 22 |
| flagrant_fine | 132 | 121 | 108 | 140 | 131 | 135 | 109 | 102 | 126 | 135 |
| front_load | 24 | 68 | 46 | 35 | 51 | 36 | 48 | 76 | 75 | 112 |
| futures | 317 | 320 | 317 | 319 | 317 | 318 | 318 | 320 | 317 | 319 |
| gm_fired | 4 | 5 | 4 | 6 | 3 | 8 | 1 | 6 | 2 | 2 |
| hc_fired | 0 | 1 | 2 | 4 | 2 | 4 | 0 | 0 | 2 | 1 |
| hold_in | 2 | 2 | 1 | 2 | 1 | 3 | 1 | 7 | 6 | 3 |
| holdout_over | 2 | 2 | 1 | 2 | 1 | 3 | 1 | 7 | 6 | 3 |
| identity | 22 | 27 | 28 | 27 | 27 | 29 | 28 | 28 | 31 | 30 |
| injury | 795 | 768 | 787 | 808 | 820 | 812 | 843 | 811 | 761 | 788 |
| injury_aggravated | 8 | 9 | 12 | 19 | 7 | 7 | 15 | 7 | 11 | 15 |
| june1_tender | 0 | 0 | 0 | 0 | 4 | 4 | 3 | 0 | 1 | 1 |
| league_incident | 28 | 28 | 30 | 25 | 30 | 30 | 31 | 26 | 28 | 40 |
| league_ruling | 28 | 28 | 30 | 25 | 30 | 30 | 31 | 26 | 28 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 73 | 83 | 94 | 91 | 79 | 77 | 88 | 89 | 157 |
| offer_sheet | 0 | 4 | 1 | 3 | 4 | 5 | 2 | 1 | 2 | 1 |
| offer_sheet_matched | 0 | 3 | 1 | 3 | 4 | 5 | 2 | 1 | 2 | 1 |
| out_of_shape | 85 | 80 | 78 | 81 | 95 | 75 | 100 | 92 | 107 | 88 |
| owner_meeting | 16 | 19 | 24 | 16 | 20 | 24 | 10 | 26 | 14 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 27 | 25 | 30 | 30 | 31 | 27 | 27 | 29 | 24 |
| pick_traded | 250 | 221 | 231 | 242 | 230 | 227 | 205 | 262 | 231 | 234 |
| poach | 2 | 2 | 1 | 4 | 2 | 5 | 2 | 4 | 2 | 2 |
| position_change | 0 | 3 | 3 | 0 | 5 | 1 | 2 | 2 | 3 | 2 |
| practice_injury | 79 | 72 | 71 | 88 | 94 | 80 | 87 | 76 | 75 | 83 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 127 | 123 | 136 | 124 | 128 | 113 | 147 | 120 | 126 | 113 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 514 | 249 | 227 | 197 | 218 | 218 | 231 | 245 | 237 | 220 |
| release_ps | 75 | 79 | 82 | 91 | 90 | 108 | 77 | 100 | 99 | 110 |
| report_fine | 7 | 12 | 11 | 13 | 10 | 14 | 12 | 10 | 16 | 10 |
| report_reaction | 90 | 89 | 107 | 93 | 76 | 85 | 74 | 67 | 67 | 63 |
| reputation | 5 | 45 | 55 | 16 | 14 | 14 | 6 | 12 | 12 | 14 |
| reserve_injured_reserve | 263 | 260 | 273 | 255 | 272 | 252 | 293 | 272 | 250 | 271 |
| restructure | 24 | 24 | 23 | 45 | 40 | 27 | 38 | 28 | 19 | 23 |
| retire | 2 | 118 | 117 | 125 | 110 | 123 | 132 | 117 | 140 | 132 |
| returns_to_school | 49 | 38 | 44 | 48 | 54 | 42 | 56 | 53 | 42 | 46 |
| sign | 93 | 684 | 712 | 685 | 715 | 860 | 729 | 710 | 754 | 678 |
| sign_ps | 521 | 524 | 536 | 538 | 537 | 544 | 544 | 544 | 544 | 544 |
| tag | 265 | 236 | 228 | 229 | 235 | 221 | 223 | 228 | 233 | 227 |
| tag_broken | 0 | 1 | 1 | 1 | 0 | 1 | 1 | 0 | 1 | 2 |
| tag_franchise | 0 | 17 | 19 | 16 | 11 | 13 | 12 | 8 | 5 | 23 |
| team_bonding | 0 | 29 | 30 | 27 | 31 | 31 | 30 | 29 | 32 | 32 |
| tender | 0 | 96 | 115 | 175 | 262 | 191 | 201 | 212 | 197 | 417 |
| trade | 81 | 63 | 63 | 77 | 67 | 64 | 57 | 84 | 64 | 68 |
| trade_acquire | 130 | 101 | 98 | 119 | 102 | 107 | 96 | 143 | 104 | 115 |
| trade_request | 15 | 14 | 16 | 17 | 20 | 13 | 9 | 11 | 15 | 13 |
| trade_request_withdrawn | 8 | 14 | 9 | 14 | 16 | 16 | 13 | 10 | 12 | 10 |
| udfa | 320 | 271 | 331 | 314 | 316 | 314 | 332 | 306 | 323 | 331 |
| untag | 0 | 203 | 189 | 172 | 190 | 185 | 173 | 183 | 167 | 188 |
| verbal_agreement | 0 | 10 | 5 | 1 | 2 | 2 | 6 | 4 | 6 | 10 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 840 | 1196 | 1290 | 1422 | 1376 | 1393 | 1317 | 1231 | 1337 | 1273 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 7 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 3 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 4 |
| Baltimore Harbormasters | 63 | 0 (0) | 7 | 0 | 3 |
| Pittsburgh Forge | 63 | 0 (0) | 3 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 2 | 0 | 6 |
| Miami Sol | 63 | 0 (0) | 3 | 0 | 2 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 1 |
| London Swans | 63 | 0 (0) | 5 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 3 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 2 |
| Chicago Blizzard | 63 | 0 (0) | 6 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 1 |
| Minneapolis Pines | 63 | 0 (0) | 2 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 0 | 0 | 5 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 4 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 5 |
| Denver Prospectors | 63 | 0 (0) | 6 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 7 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 6 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 7 |
| Mexico City Quetzales | 62 | 0 (0) | 6 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 7 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 29 2036 | cleared_waivers | Niklas Kraus |  |
| Dec 29 2036 | restructure | Carlton Shawer | converted $29572K into a bonus over 3 years |
| Dec 29 2036 | sign | Tyrick Morcott | 1 yr, $2145K a year |
| Dec 29 2036 | promote | Andre Wesden |  |
| Dec 29 2036 | sign | Avery Kinney | 1 yr, $2290K a year |
| Feb 9 2037 | exit_interview | Lewis Coleman | captain: no requests |
| Feb 9 2037 | exit_interview | Darvon Hayley | captain: no requests |
| Feb 9 2037 | identity |  | Offensive juggernaut (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; The owner's condition: win at least 9 games: missed -> standing High; pitch for facilities money accepted |
| Feb 9 2037 | futures | DeVon Bircher |  |
| Feb 9 2037 | futures | Walter Lockworth |  |
| Feb 9 2037 | futures | Trejuan Birchard |  |
| Feb 9 2037 | futures | Lewis Saxford |  |
| Feb 9 2037 | futures | Whit Dunbrook |  |
| Feb 9 2037 | futures | Carl Brookwell |  |
| Feb 9 2037 | futures | Harris Eastman |  |
| Feb 9 2037 | futures | Ahmad Saxbrook |  |
| Feb 9 2037 | futures | Micah Crawham |  |
| Feb 9 2037 | futures | Roman Greenley |  |
| Feb 9 2037 | release_ps | Boyd Langell | season over |
| Feb 9 2037 | release_ps | Laante Whithurst | season over |
| Feb 9 2037 | release_ps | Jordan Gauthier | season over |
| Mar 9 2037 | negotiation | Matt Saxburn | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Walker Eastland | 6 more years at $6.90M a year |
| Mar 9 2037 | extension | Gage Wesell | 4 more years at $11.1M a year |
| Mar 9 2037 | extension | Noah Hartworth | 2 more years at $30.9M a year |
| Mar 9 2037 | extension | Lewis Coleman | 2 more years at $30.7M a year |
| Mar 9 2037 | extension | Travis Hatherstone | 4 more years at $23.2M a year |
| Mar 9 2037 | extension | Leonard Bridgewood | 5 more years at $1.90M a year |
| Mar 9 2037 | extension | Spencer Falburn | 1 more years at $27.4M a year |
| Mar 9 2037 | extension | Shanquan Sutland | 5 more years at $7.50M a year |
| Mar 9 2037 | extension | Tresean Huxcott | 2 more years at $10.8M a year |
| Mar 9 2037 | extension | Termarcus Tuilagi | 6 more years at $6.80M a year |
| Mar 9 2037 | negotiation | Penei Chestercombe | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | negotiation | Avery Kinney | won't re-sign: cooling-off: signed on Dec 29 2036 |
| Mar 9 2037 | tender | Keshawn Walwin | erfa: $1890K |
| Mar 9 2037 | tender | Torrey Esposito | erfa: $1890K |
| Mar 9 2037 | tender | Jamal Hill | erfa: $2145K |
| Mar 9 2037 | tender | Andre Wesden | erfa: $2015K |
| Mar 9 2037 | tender | Penei Chestercombe | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
