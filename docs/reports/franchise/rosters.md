# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 132 | 140 | 121 | 130 | 112 | 123 | 119 | 121 | 114 | 148 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 276 | 275 | 297 | 282 | 264 | 275 | 287 | 289 | 271 | 294 |
| brawl | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| camp_injury | 30 | 31 | 40 | 34 | 25 | 31 | 31 | 35 | 29 | 43 |
| camp_injury_knock | 17 | 19 | 19 | 17 | 19 | 12 | 13 | 23 | 18 | 27 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 2 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 148 | 223 | 278 | 296 | 307 | 330 | 338 | 322 | 319 | 370 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 774 | 985 | 1134 | 1183 | 1159 | 1188 | 1201 | 1244 | 1224 | 1297 |
| college_injury | 7 | 3 | 11 | 5 | 3 | 11 | 5 | 9 | 9 | 10 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 14 | 9 | 16 | 13 | 20 | 20 | 17 | 13 | 10 |
| conduct_fine | 115 | 132 | 145 | 122 | 108 | 112 | 114 | 126 | 123 | 134 |
| contract_expired | 0 | 414 | 353 | 326 | 290 | 326 | 328 | 317 | 302 | 305 |
| core_extension | 7 | 7 | 8 | 22 | 14 | 10 | 13 | 5 | 7 | 10 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 290 | 288 | 290 | 287 | 286 | 286 | 286 |
| elevate | 182 | 193 | 206 | 191 | 197 | 220 | 202 | 195 | 199 | 199 |
| escalator | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 0 | 0 | 1 |
| exit_interview | 86 | 86 | 94 | 87 | 89 | 89 | 100 | 90 | 97 | 95 |
| extension | 8 | 182 | 201 | 147 | 211 | 164 | 195 | 205 | 174 | 340 |
| facility_order | 0 | 21 | 19 | 20 | 21 | 25 | 27 | 27 | 26 | 25 |
| facility_ready | 0 | 21 | 19 | 20 | 21 | 25 | 27 | 27 | 26 | 25 |
| flagrant_fine | 132 | 119 | 112 | 140 | 132 | 132 | 114 | 103 | 130 | 134 |
| front_load | 41 | 64 | 77 | 147 | 102 | 110 | 113 | 135 | 114 | 183 |
| futures | 317 | 317 | 317 | 316 | 320 | 315 | 319 | 318 | 318 | 315 |
| gm_fired | 3 | 4 | 2 | 5 | 3 | 5 | 3 | 4 | 3 | 0 |
| hc_fired | 0 | 1 | 1 | 4 | 2 | 1 | 2 | 1 | 2 | 0 |
| hold_in | 0 | 1 | 1 | 1 | 4 | 3 | 7 | 3 | 4 | 3 |
| holdout | 1 | 2 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 3 | 1 | 1 | 4 | 4 | 7 | 3 | 4 | 3 |
| identity | 8 | 23 | 27 | 28 | 27 | 25 | 27 | 31 | 30 | 31 |
| injury | 816 | 806 | 793 | 830 | 783 | 790 | 844 | 843 | 744 | 783 |
| injury_aggravated | 24 | 15 | 17 | 20 | 14 | 15 | 19 | 19 | 20 | 19 |
| joint_injury_knock | 0 | 1 | 0 | 0 | 0 | 0 | 2 | 0 | 1 | 2 |
| joint_practice | 11 | 12 | 11 | 8 | 10 | 5 | 10 | 7 | 9 | 11 |
| june1_tender | 0 | 0 | 0 | 2 | 4 | 4 | 7 | 7 | 3 | 3 |
| knock | 493 | 488 | 480 | 492 | 493 | 532 | 514 | 473 | 478 | 491 |
| league_incident | 27 | 30 | 28 | 26 | 26 | 21 | 32 | 17 | 30 | 46 |
| league_ruling | 27 | 30 | 28 | 26 | 26 | 21 | 32 | 17 | 30 | 46 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 106 | 112 | 112 | 101 | 102 | 95 | 108 | 112 | 194 |
| offer_sheet | 0 | 1 | 1 | 1 | 1 | 3 | 1 | 0 | 0 | 1 |
| offer_sheet_matched | 0 | 0 | 1 | 1 | 1 | 3 | 1 | 0 | 0 | 1 |
| out_of_shape | 88 | 74 | 70 | 90 | 104 | 93 | 93 | 84 | 102 | 90 |
| owner_meeting | 12 | 14 | 20 | 24 | 13 | 27 | 19 | 30 | 18 | 12 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 28 | 30 | 33 | 30 | 32 | 31 | 30 | 29 | 23 |
| pick_traded | 259 | 245 | 206 | 235 | 216 | 219 | 223 | 247 | 220 | 244 |
| poach | 13 | 3 | 3 | 3 | 3 | 1 | 4 | 3 | 1 | 2 |
| position_change | 0 | 3 | 3 | 2 | 2 | 0 | 1 | 6 | 3 | 4 |
| potential_loss | 42 | 50 | 65 | 48 | 50 | 68 | 62 | 48 | 48 | 47 |
| practice_injury | 72 | 90 | 86 | 92 | 97 | 98 | 62 | 91 | 79 | 79 |
| practice_injury_knock | 49 | 62 | 50 | 53 | 66 | 61 | 56 | 55 | 64 | 49 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 123 | 121 | 119 | 133 | 103 | 127 | 124 | 126 | 132 | 138 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 474 | 315 | 347 | 278 | 307 | 228 | 236 | 312 | 344 | 323 |
| release_ps | 64 | 77 | 85 | 73 | 95 | 82 | 84 | 91 | 85 | 87 |
| report_caught | 13 | 13 | 13 | 14 | 14 | 13 | 11 | 10 | 7 | 12 |
| report_reaction | 76 | 83 | 96 | 92 | 93 | 97 | 93 | 85 | 80 | 84 |
| reputation | 9 | 50 | 42 | 15 | 14 | 10 | 12 | 12 | 16 | 13 |
| reserve_did_not_report | 1 | 2 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 258 | 262 | 273 | 263 | 249 | 262 | 272 | 268 | 252 | 272 |
| restructure | 15 | 6 | 11 | 9 | 14 | 6 | 21 | 9 | 12 | 7 |
| retire | 22 | 162 | 148 | 143 | 117 | 119 | 133 | 143 | 165 | 160 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 1 | 9 | 9 | 12 | 12 | 7 | 6 | 8 |
| scuffle | 0 | 5 | 4 | 3 | 2 | 0 | 4 | 2 | 1 | 7 |
| sign | 151 | 817 | 907 | 795 | 827 | 769 | 826 | 910 | 889 | 952 |
| sign_ps | 517 | 518 | 524 | 525 | 521 | 525 | 531 | 538 | 536 | 542 |
| tag | 253 | 229 | 233 | 228 | 226 | 226 | 224 | 225 | 227 | 231 |
| tag_broken | 1 | 1 | 0 | 0 | 2 | 1 | 2 | 3 | 2 | 2 |
| tag_franchise | 0 | 16 | 20 | 16 | 16 | 12 | 6 | 1 | 7 | 10 |
| talks_walked | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| team_bonding | 0 | 30 | 30 | 30 | 29 | 31 | 31 | 31 | 32 | 32 |
| tender | 0 | 149 | 237 | 261 | 324 | 313 | 324 | 341 | 334 | 619 |
| trade | 92 | 88 | 57 | 60 | 63 | 68 | 57 | 74 | 70 | 65 |
| trade_acquire | 144 | 128 | 92 | 99 | 100 | 113 | 99 | 117 | 113 | 110 |
| trade_request | 9 | 10 | 16 | 10 | 31 | 12 | 11 | 11 | 16 | 17 |
| trade_request_withdrawn | 2 | 11 | 12 | 9 | 29 | 14 | 9 | 12 | 8 | 14 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 206 | 191 | 192 | 176 | 173 | 178 | 179 | 182 | 189 |
| verbal_agreement | 0 | 12 | 12 | 15 | 9 | 9 | 11 | 12 | 10 | 28 |
| verbal_fell_through | 0 | 1 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 922 | 1208 | 1412 | 1479 | 1466 | 1518 | 1539 | 1566 | 1543 | 1667 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 8 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 8 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 10 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 59 | 0 (0) | 4 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 3 |
| London Swans | 63 | 0 (0) | 7 | 0 | 5 |
| Munich Monks | 62 | 0 (0) | 7 | 0 | 3 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 7 |
| Chicago Blizzard | 63 | 0 (0) | 4 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 2 | 0 | 2 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 7 | 0 | 4 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 4 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 4 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 7 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 2 | 0 | 5 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 8 |
| Seattle Evergreens | 63 | 0 (0) | 3 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | futures | Darvin Barkford |  |
| Feb 9 2037 | futures | Monroe Millham |  |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Jayrick Rockmore |  |
| Feb 9 2037 | futures | Arthur Shawworth |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Stefan Winberg |  |
| Feb 9 2037 | futures | Tristan Deanlow |  |
| Feb 9 2037 | release_ps | Deandre Stoneford | season over |
| Feb 9 2037 | release_ps | Javonte Silversley | season over |
| Feb 9 2037 | release_ps | Harry Gallagher | season over |
| Feb 10 2037 | pro_bowl | Bastian Lindhurst | Edge |
| Feb 10 2037 | pro_bowl | Tymarcus Falcombe | K |
| Feb 10 2037 | pro_bowl | Nate Halward | RB |
| Feb 10 2037 | pro_bowl | Daryl Gibson | S |
| Feb 10 2037 | pro_bowl | Otis Elmmont | WR |
| Mar 9 2037 | extension | Terry Lockbrook | 4 more years at $32.3M a year |
| Mar 9 2037 | extension | Tremari Selard | 2 more years at $34.2M a year |
| Mar 9 2037 | negotiation | Lachlan Silverlow | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | extension | Iosefa Deanstone | 5 more years at $6.90M a year |
| Mar 9 2037 | extension | Bastian Lindhurst | 2 more years at $29.9M a year |
| Mar 9 2037 | extension | Kenvaun Hartbrook | 4 more years at $4.00M a year |
| Mar 9 2037 | extension | Pete Kelland | 3 more years at $17.1M a year |
| Mar 9 2037 | extension | Alonzo Manssley | 3 more years at $2.50M a year |
| Mar 9 2037 | negotiation | Jalen Elmberg | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | negotiation | Jaylen Everden | won't re-sign: wants to test free agency |
| Mar 9 2037 | tender | Tristan Rice | erfa: $2140K |
| Mar 9 2037 | tender | Wyatt Underwood | second_round: $11273K |
| Mar 9 2037 | tender | Rasean Radson | erfa: $2140K |
| Mar 9 2037 | tender | Riley Lockland | original_round: $7130K |
| Mar 9 2037 | tender | Quinlen Belson | original_round: $7130K |
| Mar 9 2037 | tender | DeQuan Moody | erfa: $2015K |
| Mar 9 2037 | tender | Arthur Shields | first_round: $15732K |
| Mar 9 2037 | tender | Tymarcus Falcombe | original_round: $7130K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15732K |
| Mar 9 2037 | tender | Cyrus Keith | original_round: $7130K |
| Mar 9 2037 | tender | Tyonte Linder | erfa: $2015K |
| Mar 9 2037 | tender | Marquan Upshaw | erfa: $1890K |
| Mar 9 2037 | tender | Treonte Warham | erfa: $2015K |
| Mar 9 2037 | verbal_agreement | Jim Newworth | agreed terms: $4683K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
