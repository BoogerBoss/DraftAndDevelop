# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 161 | 149 | 144 | 147 | 144 | 146 | 160 | 163 | 131 | 133 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 176 | 185 | 158 | 186 | 236 | 263 | 175 | 163 | 203 | 239 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 683 | 921 | 1033 | 1012 | 979 | 993 | 1001 | 952 | 1022 | 905 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 111 | 126 | 133 | 121 | 109 | 123 | 119 | 134 | 134 | 138 |
| contract_expired | 0 | 353 | 343 | 328 | 374 | 386 | 379 | 348 | 350 | 354 |
| core_extension | 12 | 7 | 10 | 21 | 12 | 20 | 15 | 18 | 13 | 20 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 297 | 327 | 283 | 261 | 379 | 298 | 292 | 314 | 284 | 361 |
| escalator | 0 | 0 | 0 | 1 | 3 | 2 | 1 | 1 | 1 | 1 |
| exit_interview | 87 | 100 | 98 | 104 | 101 | 100 | 92 | 83 | 103 | 96 |
| extension | 15 | 188 | 138 | 123 | 146 | 147 | 139 | 144 | 143 | 301 |
| facility_order | 0 | 21 | 22 | 19 | 22 | 23 | 28 | 27 | 26 | 21 |
| facility_ready | 0 | 21 | 22 | 19 | 22 | 23 | 28 | 27 | 26 | 21 |
| flagrant_fine | 132 | 124 | 114 | 141 | 131 | 133 | 114 | 103 | 129 | 136 |
| front_load | 24 | 50 | 50 | 30 | 49 | 50 | 41 | 52 | 42 | 42 |
| futures | 320 | 318 | 319 | 316 | 320 | 320 | 314 | 319 | 318 | 314 |
| gm_fired | 3 | 3 | 4 | 5 | 5 | 4 | 6 | 4 | 3 | 5 |
| hc_fired | 0 | 1 | 2 | 3 | 1 | 3 | 4 | 1 | 3 | 2 |
| hold_in | 2 | 2 | 1 | 2 | 4 | 8 | 5 | 5 | 3 | 7 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 2 | 2 | 1 | 2 | 5 | 8 | 5 | 5 | 3 | 7 |
| identity | 27 | 24 | 27 | 23 | 26 | 28 | 29 | 30 | 29 | 29 |
| injury | 807 | 782 | 779 | 816 | 849 | 834 | 867 | 806 | 786 | 800 |
| injury_aggravated | 15 | 11 | 8 | 16 | 4 | 10 | 14 | 14 | 12 | 19 |
| league_incident | 29 | 32 | 31 | 25 | 24 | 24 | 30 | 25 | 23 | 40 |
| league_ruling | 29 | 32 | 31 | 25 | 24 | 24 | 30 | 25 | 23 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 67 | 78 | 83 | 82 | 68 | 69 | 88 | 100 | 171 |
| offer_sheet | 0 | 5 | 1 | 3 | 5 | 6 | 2 | 2 | 2 | 3 |
| offer_sheet_matched | 0 | 3 | 2 | 3 | 5 | 5 | 2 | 2 | 2 | 2 |
| owner_meeting | 14 | 15 | 23 | 16 | 17 | 21 | 24 | 14 | 18 | 24 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 28 | 26 | 32 | 29 | 33 | 33 | 25 | 29 | 23 |
| pick_traded | 263 | 261 | 230 | 205 | 222 | 220 | 202 | 230 | 217 | 244 |
| poach | 1 | 2 | 3 | 5 | 5 | 2 | 1 | 3 | 3 | 2 |
| position_change | 0 | 2 | 3 | 2 | 5 | 2 | 2 | 1 | 3 | 2 |
| practice_injury | 63 | 74 | 76 | 69 | 60 | 51 | 53 | 63 | 65 | 64 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 125 | 129 | 125 | 145 | 117 | 125 | 142 | 137 | 127 | 125 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 510 | 360 | 280 | 248 | 270 | 273 | 279 | 294 | 285 | 294 |
| release_ps | 73 | 78 | 87 | 73 | 101 | 97 | 87 | 85 | 96 | 103 |
| report_fine | 7 | 11 | 11 | 9 | 7 | 14 | 11 | 7 | 12 | 7 |
| report_reaction | 80 | 99 | 96 | 75 | 75 | 77 | 77 | 64 | 66 | 58 |
| reputation | 5 | 55 | 54 | 12 | 12 | 19 | 17 | 13 | 11 | 14 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 298 | 269 | 295 | 305 | 268 | 291 | 319 | 327 | 272 | 283 |
| restructure | 28 | 27 | 19 | 14 | 40 | 31 | 44 | 27 | 33 | 37 |
| retire | 5 | 137 | 122 | 121 | 117 | 107 | 119 | 118 | 149 | 136 |
| returns_to_school | 49 | 39 | 44 | 48 | 54 | 42 | 56 | 53 | 42 | 46 |
| sign | 116 | 731 | 736 | 620 | 620 | 741 | 690 | 643 | 675 | 564 |
| sign_ps | 519 | 527 | 534 | 539 | 543 | 544 | 544 | 544 | 544 | 544 |
| tag | 263 | 235 | 243 | 240 | 231 | 225 | 233 | 227 | 241 | 227 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| tag_franchise | 0 | 18 | 17 | 13 | 14 | 15 | 15 | 9 | 7 | 18 |
| team_bonding | 0 | 30 | 29 | 28 | 32 | 32 | 32 | 32 | 30 | 32 |
| tender | 0 | 93 | 117 | 202 | 294 | 211 | 226 | 229 | 257 | 468 |
| trade | 84 | 75 | 70 | 53 | 60 | 56 | 55 | 69 | 60 | 71 |
| trade_acquire | 136 | 133 | 117 | 83 | 93 | 78 | 84 | 112 | 97 | 116 |
| trade_request | 14 | 14 | 21 | 22 | 17 | 12 | 14 | 9 | 20 | 16 |
| trade_request_withdrawn | 9 | 9 | 13 | 18 | 17 | 14 | 15 | 5 | 13 | 10 |
| udfa | 320 | 271 | 330 | 315 | 316 | 314 | 332 | 306 | 323 | 331 |
| untag | 0 | 204 | 198 | 195 | 201 | 189 | 186 | 197 | 190 | 196 |
| verbal_agreement | 0 | 9 | 6 | 2 | 1 | 1 | 3 | 3 | 2 | 3 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| waive | 859 | 1106 | 1191 | 1198 | 1215 | 1256 | 1176 | 1115 | 1225 | 1144 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 9 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 3 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 8 | 0 | 2 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 4 |
| Miami Sol | 61 | 0 (0) | 6 | 0 | 6 |
| Atlanta Firebirds | 51 | 0 (0) | 5 | 0 | 1 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 5 | 0 | 2 |
| London Swans | 63 | 0 (0) | 8 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 3 | 0 | 3 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 2 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 6 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 2 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 1 | 0 | 6 |
| Kansas City Twisters | 63 | 0 (0) | 4 | 0 | 1 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 5 |
| Denver Prospectors | 63 | 0 (0) | 6 | 0 | 8 |
| Las Vegas Neon | 52 | 0 (0) | 7 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 7 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 8 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 5 |
| Los Angeles Comets | 59 | 0 (0) | 7 | 0 | 7 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | injury | Ravonte Melhurst | concussion, 7 game(s) (team sees 5-8) |
| Dec 28 2036 | injury | Ernest Knight | knee, 1 game(s) (team sees 0-3) |
| Dec 28 2036 | flagrant_fine | Quinrick Elmdale | league fine $15000 |
| Dec 28 2036 | reserve_injured_reserve | Ravonte Melhurst |  |
| Dec 28 2036 | sign | Oakley Russell | 1 yr, $1785K a year |
| Jan 4 2037 | league_ruling | Dre Bradman | conduct:  |
| Feb 9 2037 | exit_interview | Lewis Coleman | captain: no requests |
| Feb 9 2037 | exit_interview | Quinrick Elmdale | captain: no requests |
| Feb 9 2037 | exit_interview | Chase Holings | wants a new contract |
| Feb 9 2037 | identity |  | Defensive powerhouse (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; The owner's condition: win at least 9 games: met; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Ladarius Edmont |  |
| Feb 9 2037 | futures | Montez Sandsley |  |
| Feb 9 2037 | futures | Trejuan Birchard |  |
| Feb 9 2037 | futures | Tremond Darden |  |
| Feb 9 2037 | futures | Javion Belland |  |
| Feb 9 2037 | futures | DaRick Manssley |  |
| Feb 9 2037 | futures | Whit Dunbrook |  |
| Feb 9 2037 | futures | Tylen Fitzgerald |  |
| Feb 9 2037 | futures | Malcom Manssley |  |
| Feb 9 2037 | futures | Odell Drumell |  |
| Feb 9 2037 | release_ps | Daante Wesings | season over |
| Feb 9 2037 | release_ps | Tama Rutwood | season over |
| Feb 9 2037 | release_ps | Zion Crawell | season over |
| Feb 10 2037 | pro_bowl | Lewis Coleman | Edge |
| Feb 10 2037 | pro_bowl | Derwin Rutledge | RB |
| Feb 10 2037 | pro_bowl | Quinrick Elmdale | TE |
| Mar 3 2037 | tag_franchise | Jaysean Wilbrook | $97.1M for 2037 |
| Mar 9 2037 | extension | Derwin Rutledge | 2 more years at $33.9M a year |
| Mar 9 2037 | extension | Rex Lamcombe | 5 more years at $3.50M a year |
| Mar 9 2037 | negotiation | Chase Holings | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Hank Hollman | 5 more years at $3.60M a year |
| Mar 9 2037 | negotiation | Etienne Fraser | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | tender | Gary Stonebrook | original_round: $7166K |
| Mar 9 2037 | tender | Nelson Rountree | right_of_first_refusal: $6920K |
| Mar 9 2037 | tender | Etienne Fraser | erfa: $2025K |
| Mar 9 2037 | tender | Bennett Bursley | erfa: $2025K |
| Mar 9 2037 | tender | Rarick Cartsley | erfa: $2150K |
| Mar 9 2037 | tender | Stuart Shawden | erfa: $1900K |
| Mar 9 2037 | tender | Oakley Russell | erfa: $2025K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
