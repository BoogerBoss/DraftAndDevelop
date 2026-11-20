# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 110 | 133 | 104 | 127 | 100 | 127 | 135 | 129 | 124 | 123 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 30 | 35 | 38 | 36 | 25 | 30 | 35 | 35 | 31 | 46 |
| camp_injury_knock | 17 | 15 | 22 | 15 | 19 | 13 | 10 | 23 | 16 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 5 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 137 | 198 | 200 | 239 | 165 | 235 | 173 | 212 | 217 | 194 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 672 | 956 | 1065 | 1127 | 1068 | 1120 | 1125 | 1060 | 1105 | 1076 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 12 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 9 | 13 | 24 | 26 | 25 | 19 | 19 | 17 | 18 |
| conduct_fine | 103 | 114 | 138 | 131 | 116 | 117 | 121 | 128 | 134 | 130 |
| contract_expired | 0 | 350 | 317 | 322 | 292 | 317 | 315 | 307 | 286 | 297 |
| core_extension | 8 | 9 | 8 | 25 | 19 | 11 | 10 | 5 | 8 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 620 | 283 | 283 | 283 | 282 | 283 | 286 | 283 | 282 | 283 |
| elevate | 284 | 334 | 272 | 283 | 293 | 292 | 305 | 251 | 246 | 250 |
| escalator | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 0 | 3 |
| exit_interview | 94 | 93 | 91 | 95 | 96 | 91 | 98 | 94 | 91 | 100 |
| extension | 9 | 197 | 164 | 140 | 220 | 170 | 157 | 163 | 177 | 333 |
| facility_order | 0 | 20 | 22 | 20 | 20 | 24 | 27 | 25 | 24 | 23 |
| facility_ready | 0 | 20 | 22 | 20 | 20 | 24 | 27 | 25 | 24 | 23 |
| flagrant_fine | 132 | 117 | 112 | 141 | 128 | 132 | 115 | 100 | 129 | 133 |
| front_load | 27 | 60 | 51 | 77 | 99 | 62 | 106 | 112 | 145 | 151 |
| futures | 317 | 319 | 320 | 319 | 317 | 320 | 317 | 318 | 320 | 320 |
| gm_fired | 3 | 3 | 5 | 4 | 3 | 7 | 2 | 5 | 2 | 3 |
| hc_fired | 0 | 0 | 3 | 2 | 1 | 3 | 1 | 2 | 2 | 2 |
| hold_in | 1 | 2 | 1 | 2 | 2 | 4 | 8 | 8 | 6 | 2 |
| holdout | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 2 | 1 | 2 | 2 | 5 | 8 | 8 | 6 | 2 |
| identity | 15 | 26 | 27 | 24 | 28 | 28 | 30 | 31 | 31 | 30 |
| injury | 818 | 836 | 775 | 811 | 777 | 794 | 838 | 845 | 741 | 774 |
| injury_aggravated | 25 | 12 | 22 | 21 | 21 | 14 | 24 | 23 | 19 | 17 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| joint_practice | 12 | 12 | 12 | 8 | 9 | 5 | 9 | 7 | 8 | 10 |
| knock | 491 | 461 | 493 | 477 | 496 | 510 | 506 | 457 | 483 | 492 |
| league_incident | 24 | 30 | 31 | 23 | 26 | 22 | 36 | 21 | 27 | 40 |
| league_ruling | 24 | 30 | 31 | 23 | 26 | 22 | 36 | 21 | 27 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 83 | 76 | 91 | 75 | 75 | 83 | 87 | 75 | 158 |
| offer_sheet | 0 | 3 | 2 | 1 | 4 | 2 | 6 | 3 | 2 | 0 |
| offer_sheet_matched | 0 | 2 | 3 | 1 | 3 | 1 | 5 | 3 | 2 | 0 |
| out_of_shape | 90 | 81 | 74 | 82 | 91 | 82 | 100 | 83 | 116 | 83 |
| owner_meeting | 14 | 18 | 22 | 18 | 20 | 15 | 18 | 19 | 16 | 25 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 27 | 26 | 35 | 33 | 30 | 33 | 28 | 26 | 27 |
| pick_traded | 248 | 295 | 239 | 234 | 213 | 229 | 256 | 251 | 210 | 231 |
| poach | 4 | 2 | 4 | 4 | 4 | 4 | 4 | 4 | 2 | 2 |
| position_change | 0 | 7 | 3 | 3 | 6 | 3 | 2 | 7 | 3 | 5 |
| potential_loss | 42 | 51 | 68 | 41 | 51 | 63 | 57 | 51 | 48 | 48 |
| practice_injury | 75 | 96 | 87 | 89 | 78 | 85 | 94 | 73 | 83 | 85 |
| practice_injury_knock | 44 | 48 | 50 | 56 | 55 | 64 | 47 | 45 | 60 | 47 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 120 | 128 | 116 | 114 | 121 | 105 | 119 | 115 | 111 | 106 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 488 | 266 | 268 | 200 | 220 | 200 | 226 | 268 | 249 | 208 |
| release_ps | 73 | 72 | 85 | 89 | 89 | 105 | 93 | 103 | 108 | 111 |
| report_fine | 6 | 8 | 13 | 15 | 11 | 18 | 13 | 7 | 9 | 6 |
| report_reaction | 92 | 96 | 92 | 86 | 91 | 85 | 96 | 89 | 69 | 73 |
| reputation | 9 | 34 | 64 | 10 | 20 | 11 | 11 | 19 | 10 | 16 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 248 | 272 | 250 | 249 | 245 | 270 | 277 | 274 | 254 | 267 |
| restructure | 13 | 15 | 17 | 16 | 26 | 23 | 32 | 32 | 5 | 15 |
| retire | 6 | 151 | 129 | 123 | 124 | 142 | 135 | 159 | 184 | 174 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| scuffle | 0 | 2 | 0 | 0 | 1 | 0 | 0 | 0 | 2 | 2 |
| sign | 86 | 679 | 703 | 668 | 658 | 705 | 712 | 706 | 682 | 674 |
| sign_ps | 514 | 521 | 525 | 526 | 531 | 534 | 533 | 540 | 541 | 539 |
| tag | 257 | 234 | 223 | 224 | 224 | 224 | 233 | 230 | 220 | 227 |
| tag_broken | 1 | 1 | 0 | 0 | 0 | 1 | 2 | 1 | 1 | 0 |
| tag_franchise | 0 | 18 | 20 | 9 | 12 | 11 | 10 | 6 | 7 | 12 |
| team_bonding | 0 | 30 | 30 | 30 | 25 | 30 | 28 | 28 | 28 | 30 |
| tender | 0 | 125 | 191 | 197 | 263 | 244 | 264 | 268 | 278 | 491 |
| trade | 83 | 99 | 67 | 63 | 61 | 62 | 89 | 73 | 56 | 63 |
| trade_acquire | 132 | 151 | 116 | 104 | 101 | 99 | 138 | 122 | 93 | 105 |
| trade_request | 12 | 15 | 7 | 12 | 9 | 9 | 14 | 13 | 10 | 19 |
| trade_request_withdrawn | 4 | 11 | 10 | 11 | 8 | 6 | 10 | 13 | 7 | 19 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 211 | 195 | 180 | 181 | 182 | 171 | 197 | 187 | 185 |
| verbal_agreement | 0 | 8 | 10 | 2 | 2 | 2 | 5 | 5 | 3 | 13 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 809 | 1154 | 1265 | 1366 | 1233 | 1355 | 1298 | 1272 | 1322 | 1270 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 4 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 6 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 6 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 11 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 6 | 0 | 2 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 2 |
| London Swans | 63 | 0 (0) | 6 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 6 | 0 | 5 |
| Paris Lumière | 63 | 0 (0) | 10 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 7 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 7 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 1 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 1 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 2 | 0 | 8 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 2 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 9 | 0 | 6 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 3 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | waive | Jaante Olaniyan | made room for an IR return |
| Dec 28 2036 | activate | Steven Bramley |  |
| Dec 29 2036 | cleared_waivers | Jaante Olaniyan |  |
| Feb 9 2037 | reputation |  | now known as: cuts_injured |
| Feb 9 2037 | exit_interview | Bastian Lindhurst | captain: wants a new contract |
| Feb 9 2037 | exit_interview | Tremari Selard | captain: wants a new contract |
| Feb 9 2037 | exit_interview | Marvin Anderson | captain: no requests |
| Feb 9 2037 | identity |  | Big spenders (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; The owner's condition: win at least 9 games: missed -> standing High; pitch for facilities money accepted |
| Feb 9 2037 | futures | Avery Ochoa |  |
| Feb 9 2037 | futures | Felipe Rosales |  |
| Feb 9 2037 | futures | Dale Darard |  |
| Feb 9 2037 | futures | Devon Shelmore |  |
| Feb 9 2037 | futures | Gus Stoneton |  |
| Feb 9 2037 | futures | Jarell Talden |  |
| Feb 9 2037 | futures | Quinmond Foxwood |  |
| Feb 9 2037 | futures | Pete Kingser |  |
| Feb 9 2037 | futures | Keshawn Claywick |  |
| Feb 9 2037 | futures | Danny Hazelson |  |
| Feb 9 2037 | release_ps | Gerard Carrfield | season over |
| Feb 9 2037 | release_ps | Taulia Ridgeland | season over |
| Feb 10 2037 | pro_bowl | Ira Marcott | RB |
| Feb 10 2037 | pro_bowl | Greg Teague | TE |
| Mar 9 2037 | extension | Greg Teague | 5 more years at $15.2M a year |
| Mar 9 2037 | extension | Jaandre Temson | 2 more years at $26.1M a year |
| Mar 9 2037 | negotiation | Bert Mack | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Bastian Lindhurst | 2 more years at $21.6M a year |
| Mar 9 2037 | extension | Jacquez Crawmore | 4 more years at $6.30M a year |
| Mar 9 2037 | extension | Monroe Goldfield | 2 more years at $8.30M a year |
| Mar 9 2037 | negotiation | Najee Hollfield | won't re-sign: cooling-off: signed on Sep 21 2036 |
| Mar 9 2037 | tender | Bodie Crossham | erfa: $2135K |
| Mar 9 2037 | tender | Bert Mack | original_round: $7119K |
| Mar 9 2037 | tender | Dontae Thornmore | original_round: $7119K |
| Mar 9 2037 | tender | Anson Saxard | erfa: $1885K |
| Mar 9 2037 | tender | Jaylen Falbrook | erfa: $2010K |
| Mar 9 2037 | tender | Maurion Wilstone | erfa: $2135K |
| Mar 9 2037 | tender | Ethan Stafford | erfa: $2135K |
| Mar 9 2037 | tender | Jayshawn Hazelwell | erfa: $1885K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $1885K |
| Mar 9 2037 | tender | Najee Hollfield | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
