# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 127 | 125 | 123 | 132 | 117 | 125 | 123 | 113 | 120 | 143 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 273 | 275 | 294 | 280 | 264 | 276 | 279 | 259 | 262 | 313 |
| brawl | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| camp_injury | 29 | 31 | 38 | 35 | 25 | 32 | 30 | 35 | 30 | 45 |
| camp_injury_knock | 18 | 20 | 21 | 16 | 20 | 11 | 14 | 23 | 17 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 153 | 199 | 213 | 303 | 266 | 273 | 230 | 254 | 310 | 345 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 771 | 947 | 1158 | 1194 | 1157 | 1226 | 1226 | 1206 | 1208 | 1333 |
| college_injury | 7 | 3 | 11 | 6 | 2 | 12 | 6 | 11 | 6 | 11 |
| comp_pick | 0 | 0 | 32 | 31 | 32 | 32 | 30 | 32 | 32 | 32 |
| concussion_effects | 5 | 8 | 12 | 7 | 13 | 18 | 18 | 17 | 18 | 13 |
| conduct_fine | 113 | 130 | 140 | 119 | 119 | 122 | 120 | 144 | 129 | 135 |
| contract_expired | 0 | 410 | 445 | 447 | 444 | 461 | 523 | 502 | 444 | 426 |
| core_extension | 7 | 6 | 7 | 17 | 17 | 7 | 10 | 4 | 7 | 9 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 293 | 291 | 292 | 296 | 292 | 294 | 295 |
| elevate | 188 | 178 | 190 | 188 | 160 | 190 | 190 | 205 | 170 | 201 |
| escalator | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 0 | 2 |
| escalator_earned | 0 | 0 | 7 | 10 | 16 | 19 | 14 | 8 | 8 | 6 |
| exit_interview | 85 | 94 | 96 | 99 | 104 | 102 | 101 | 96 | 107 | 100 |
| expiring_decision | 0 | 676 | 762 | 744 | 855 | 802 | 890 | 888 | 832 | 1654 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 20 | 153 | 170 | 150 | 189 | 152 | 143 | 142 | 147 | 244 |
| facility_order | 0 | 21 | 21 | 22 | 18 | 23 | 28 | 28 | 22 | 24 |
| facility_ready | 0 | 21 | 21 | 22 | 18 | 23 | 28 | 28 | 22 | 24 |
| flagrant_fine | 132 | 119 | 111 | 138 | 132 | 135 | 114 | 101 | 132 | 134 |
| front_load | 58 | 109 | 148 | 204 | 140 | 169 | 166 | 135 | 153 | 126 |
| futures | 314 | 319 | 318 | 320 | 317 | 313 | 319 | 316 | 320 | 315 |
| gm_fired | 3 | 4 | 5 | 4 | 4 | 5 | 4 | 5 | 3 | 3 |
| hc_fired | 0 | 1 | 3 | 2 | 4 | 5 | 2 | 3 | 2 | 0 |
| hold_in | 0 | 4 | 2 | 3 | 4 | 3 | 5 | 9 | 3 | 3 |
| holdout | 0 | 0 | 0 | 0 | 2 | 1 | 1 | 1 | 1 | 0 |
| holdout_over | 0 | 5 | 3 | 4 | 6 | 4 | 7 | 12 | 5 | 3 |
| identity | 9 | 21 | 24 | 26 | 29 | 26 | 28 | 29 | 29 | 30 |
| injury | 823 | 815 | 794 | 829 | 786 | 799 | 846 | 827 | 755 | 794 |
| injury_aggravated | 16 | 18 | 20 | 22 | 16 | 12 | 19 | 18 | 23 | 25 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 11 | 9 | 10 | 5 | 10 | 7 | 9 | 8 |
| june1_tender | 0 | 0 | 2 | 4 | 4 | 9 | 4 | 6 | 5 | 3 |
| knock | 486 | 479 | 485 | 487 | 483 | 512 | 506 | 477 | 485 | 475 |
| league_incident | 30 | 28 | 23 | 26 | 29 | 23 | 33 | 27 | 27 | 39 |
| league_ruling | 30 | 28 | 23 | 26 | 29 | 23 | 33 | 27 | 27 | 39 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 0 | 3 | 1 | 1 | 1 | 1 | 0 |
| negotiation | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 1 | 1 |
| offer_sheet | 0 | 1 | 0 | 0 | 2 | 2 | 2 | 1 | 1 | 0 |
| offer_sheet_matched | 0 | 1 | 0 | 0 | 2 | 2 | 2 | 1 | 1 | 0 |
| out_of_shape | 74 | 73 | 77 | 87 | 90 | 71 | 85 | 90 | 104 | 80 |
| owner_meeting | 12 | 16 | 20 | 22 | 18 | 23 | 20 | 25 | 8 | 15 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 26 | 29 | 29 | 28 | 33 | 27 | 31 | 27 | 27 |
| pick_traded | 242 | 199 | 214 | 216 | 219 | 197 | 215 | 217 | 189 | 219 |
| poach | 9 | 2 | 6 | 4 | 5 | 4 | 5 | 1 | 4 | 1 |
| position_change | 0 | 4 | 3 | 1 | 1 | 0 | 1 | 4 | 3 | 4 |
| potential_loss | 42 | 51 | 61 | 48 | 43 | 61 | 57 | 38 | 45 | 55 |
| practice_injury | 77 | 68 | 85 | 94 | 78 | 68 | 76 | 77 | 90 | 106 |
| practice_injury_knock | 43 | 57 | 43 | 53 | 42 | 56 | 46 | 62 | 47 | 70 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 135 | 124 | 131 | 122 | 104 | 113 | 125 | 130 | 117 | 142 |
| protect | 163 | 134 | 125 | 165 | 105 | 135 | 151 | 185 | 120 | 181 |
| release | 510 | 326 | 359 | 291 | 338 | 256 | 280 | 261 | 284 | 334 |
| release_ps | 59 | 73 | 69 | 76 | 97 | 93 | 78 | 83 | 93 | 77 |
| report_caught | 10 | 13 | 9 | 13 | 10 | 15 | 13 | 13 | 11 | 22 |
| report_reaction | 91 | 102 | 94 | 113 | 75 | 98 | 98 | 77 | 93 | 104 |
| reputation | 9 | 39 | 38 | 16 | 9 | 15 | 13 | 17 | 21 | 15 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 2 | 1 | 1 | 1 | 1 | 0 |
| reserve_injured_reserve | 257 | 259 | 273 | 262 | 252 | 263 | 265 | 244 | 240 | 287 |
| restructure | 8 | 8 | 10 | 3 | 6 | 6 | 2 | 12 | 4 | 8 |
| retire | 30 | 166 | 144 | 121 | 110 | 110 | 118 | 130 | 177 | 138 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 3 | 2 | 8 | 10 | 6 | 8 | 8 | 8 | 6 |
| role_voided | 0 | 0 | 2 | 1 | 0 | 0 | 1 | 2 | 2 | 4 |
| rookie_holdout | 0 | 1 | 1 | 1 | 0 | 0 | 1 | 2 | 1 | 0 |
| room_extension | 0 | 1 | 6 | 6 | 6 | 12 | 13 | 7 | 6 | 6 |
| schemes_set | 0 | 1 | 3 | 2 | 4 | 5 | 2 | 3 | 2 | 0 |
| scuffle | 0 | 5 | 6 | 2 | 1 | 0 | 3 | 2 | 2 | 1 |
| sign | 179 | 799 | 1002 | 932 | 1002 | 986 | 1073 | 984 | 974 | 1147 |
| sign_ps | 517 | 518 | 524 | 522 | 523 | 523 | 527 | 530 | 534 | 535 |
| tag | 252 | 233 | 226 | 229 | 220 | 219 | 226 | 221 | 226 | 231 |
| tag_broken | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 2 | 1 | 1 |
| tag_exclusive | 0 | 2 | 2 | 1 | 0 | 2 | 3 | 3 | 1 | 6 |
| tag_extension | 0 | 14 | 16 | 9 | 11 | 6 | 5 | 8 | 4 | 9 |
| tag_franchise | 0 | 23 | 19 | 14 | 17 | 16 | 14 | 15 | 15 | 32 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 0 | 1 |
| talks_walked | 0 | 1 | 3 | 1 | 6 | 2 | 6 | 4 | 5 | 6 |
| team_bonding | 0 | 31 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| tender | 0 | 164 | 198 | 199 | 281 | 237 | 270 | 278 | 283 | 532 |
| trade | 85 | 47 | 57 | 62 | 61 | 52 | 50 | 65 | 48 | 60 |
| trade_acquire | 136 | 71 | 98 | 104 | 105 | 88 | 87 | 97 | 79 | 109 |
| trade_request | 5 | 13 | 10 | 16 | 11 | 18 | 11 | 11 | 14 | 22 |
| trade_request_public | 0 | 1 | 2 | 0 | 1 | 1 | 5 | 0 | 2 | 1 |
| trade_request_withdrawn | 3 | 7 | 11 | 13 | 11 | 10 | 16 | 10 | 8 | 17 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 204 | 196 | 187 | 183 | 172 | 185 | 171 | 181 | 192 |
| verbal_agreement | 0 | 10 | 6 | 6 | 9 | 4 | 8 | 7 | 9 | 19 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 100 | 104 | 91 | 110 | 85 | 92 | 101 | 81 | 86 |
| visit_declined | 9 | 46 | 19 | 34 | 36 | 16 | 27 | 23 | 21 | 24 |
| waive | 924 | 1146 | 1371 | 1497 | 1423 | 1499 | 1456 | 1460 | 1518 | 1678 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 62 | 0 (0) | 5 | 0 | 7 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 3 |
| Philadelphia Founders | 61 | 0 (0) | 6 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 6 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 8 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 5 | 0 | 2 |
| Miami Sol | 61 | 0 (0) | 8 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 6 |
| Carolina Charm | 63 | 0 (0) | 6 | 0 | 6 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 3 |
| London Swans | 63 | 0 (0) | 7 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 7 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 7 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 8 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 6 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 9 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 4 |
| Denver Prospectors | 63 | 0 (0) | 7 | 0 | 2 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 6 |
| Dallas Wranglers | 63 | 0 (0) | 1 | 0 | 7 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 3 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 5 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 3 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Desean Branby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Marrick Caldmont | re-sign: worth his ask ($1.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jordan Gill | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Rashawn Stockridge | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Duke Ellhurst | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Danny Hazelson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Nathanael Langbrook | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jaylin Hayman | re-sign: worth his ask ($10.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Timothy Garrden | re-sign: worth his ask ($27.7M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | DaVaun Athermont | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Trerell Lindden | re-sign: worth his ask ($30.4M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kenmari Whitham | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Corey Dunmont | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmari Drumby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Hakeem Birchley | re-sign: worth his ask ($1.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmarcus Redcott | re-sign: worth his ask ($10.6M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Rod Gaines | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Raphael Darden | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darvin Barkford | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Finn Lamell | re-sign: worth his ask ($13.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mateo McCray | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Mandla Boateng | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darvin Paul | re-sign: worth his ask ($5.2M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jose Norstone | re-sign: worth his ask ($3.5M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Treonte Dorford | re-sign: worth his ask ($26.9M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Moritz Vogel | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Tremayne Hartham | re-sign: worth his ask ($2.6M a year for 4) over the next four seasons |
| Mar 9 2037 | tender | Duke Ellhurst | erfa: $2140K |
| Mar 9 2037 | tender | Danny Hazelson | first_round: $15719K |
| Mar 9 2037 | tender | DaVaun Athermont | first_round: $15719K |
| Mar 9 2037 | tender | Rashawn Stockridge | first_round: $15719K |
| Mar 9 2037 | tender | Nathanael Langbrook | first_round: $15719K |
| Mar 9 2037 | tender | Desean Branby | erfa: $1885K |
| Mar 9 2037 | tender | Raphael Darden | erfa: $2010K |
| Mar 9 2037 | tender | Mandla Boateng | erfa: $1885K |
| Mar 9 2037 | tender | Darmari Drumby | erfa: $1885K |
| Mar 9 2037 | tender | Rod Gaines | erfa: $1885K |
| Mar 9 2037 | tender | Darvin Barkford | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
