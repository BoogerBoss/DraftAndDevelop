# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 125 | 130 | 118 | 135 | 112 | 126 | 134 | 127 | 122 | 131 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 266 | 304 | 275 | 278 | 277 | 276 | 301 | 281 | 278 | 283 |
| brawl | 0 | 3 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| camp_injury | 29 | 35 | 37 | 33 | 27 | 31 | 30 | 37 | 30 | 44 |
| camp_injury_knock | 18 | 15 | 23 | 18 | 17 | 12 | 14 | 21 | 17 | 26 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 165 | 202 | 239 | 331 | 281 | 255 | 212 | 226 | 341 | 285 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 755 | 938 | 1159 | 1199 | 1196 | 1169 | 1248 | 1141 | 1232 | 1282 |
| college_injury | 7 | 3 | 9 | 6 | 4 | 12 | 5 | 12 | 8 | 12 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 10 | 18 | 21 | 23 | 24 | 18 | 14 | 12 | 14 |
| conduct_fine | 111 | 115 | 129 | 118 | 124 | 115 | 124 | 136 | 144 | 146 |
| contract_expired | 0 | 416 | 439 | 451 | 484 | 525 | 538 | 523 | 514 | 476 |
| core_extension | 6 | 8 | 7 | 20 | 10 | 6 | 8 | 6 | 5 | 8 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 292 | 292 | 296 | 294 | 295 | 295 | 296 |
| elevate | 216 | 178 | 204 | 166 | 165 | 210 | 179 | 223 | 183 | 213 |
| escalator | 0 | 0 | 0 | 1 | 2 | 0 | 1 | 0 | 0 | 0 |
| escalator_earned | 0 | 0 | 5 | 11 | 8 | 16 | 11 | 15 | 14 | 16 |
| exit_interview | 85 | 100 | 94 | 101 | 98 | 113 | 108 | 97 | 109 | 101 |
| expiring_decision | 0 | 681 | 765 | 729 | 860 | 865 | 888 | 925 | 891 | 1723 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 18 | 155 | 167 | 152 | 161 | 146 | 123 | 150 | 142 | 255 |
| facility_order | 0 | 21 | 22 | 24 | 23 | 23 | 29 | 25 | 24 | 22 |
| facility_ready | 0 | 21 | 22 | 24 | 23 | 23 | 29 | 25 | 24 | 22 |
| flagrant_fine | 132 | 120 | 112 | 134 | 129 | 132 | 113 | 100 | 122 | 135 |
| front_load | 55 | 97 | 136 | 189 | 152 | 144 | 179 | 170 | 165 | 150 |
| futures | 319 | 319 | 317 | 318 | 320 | 320 | 310 | 317 | 320 | 320 |
| gm_fired | 2 | 4 | 5 | 5 | 6 | 4 | 6 | 4 | 5 | 7 |
| hc_fired | 0 | 2 | 3 | 2 | 4 | 1 | 4 | 2 | 3 | 3 |
| hold_in | 0 | 6 | 6 | 4 | 3 | 6 | 5 | 8 | 2 | 5 |
| holdout | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 8 | 7 | 5 | 4 | 8 | 6 | 8 | 3 | 5 |
| identity | 10 | 25 | 23 | 27 | 28 | 27 | 29 | 27 | 30 | 31 |
| injury | 813 | 834 | 783 | 850 | 792 | 803 | 841 | 814 | 767 | 792 |
| injury_aggravated | 25 | 22 | 17 | 17 | 16 | 13 | 32 | 18 | 17 | 18 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 13 | 11 | 9 | 10 | 6 | 10 | 7 | 10 | 7 |
| june1_tender | 0 | 0 | 2 | 4 | 6 | 6 | 8 | 5 | 5 | 3 |
| knock | 496 | 476 | 481 | 474 | 478 | 508 | 506 | 488 | 465 | 480 |
| league_incident | 29 | 31 | 29 | 30 | 27 | 28 | 28 | 21 | 20 | 40 |
| league_ruling | 29 | 31 | 29 | 30 | 27 | 28 | 28 | 21 | 20 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 0 | 2 | 3 | 1 | 0 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 1 | 0 | 1 |
| offer_sheet | 0 | 0 | 1 | 0 | 1 | 1 | 2 | 0 | 2 | 0 |
| offer_sheet_matched | 0 | 0 | 1 | 0 | 1 | 0 | 2 | 0 | 2 | 0 |
| out_of_shape | 83 | 78 | 68 | 79 | 97 | 81 | 90 | 92 | 90 | 85 |
| owner_meeting | 12 | 19 | 19 | 25 | 24 | 20 | 24 | 14 | 20 | 21 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 28 | 29 | 30 | 29 | 32 | 32 | 33 | 32 | 25 |
| pick_traded | 238 | 225 | 222 | 209 | 228 | 213 | 212 | 217 | 194 | 208 |
| poach | 10 | 4 | 2 | 3 | 3 | 3 | 5 | 3 | 2 | 0 |
| position_change | 0 | 4 | 3 | 2 | 1 | 0 | 1 | 1 | 3 | 2 |
| potential_loss | 41 | 60 | 52 | 49 | 57 | 67 | 52 | 43 | 51 | 52 |
| practice_injury | 76 | 82 | 80 | 66 | 73 | 95 | 80 | 74 | 106 | 87 |
| practice_injury_knock | 50 | 51 | 40 | 49 | 47 | 56 | 47 | 42 | 45 | 52 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 123 | 130 | 120 | 133 | 139 | 126 | 137 | 125 | 118 | 133 |
| protect | 178 | 97 | 180 | 234 | 90 | 126 | 93 | 176 | 149 | 86 |
| release | 503 | 387 | 319 | 324 | 296 | 242 | 231 | 298 | 325 | 348 |
| release_ps | 66 | 65 | 87 | 73 | 66 | 76 | 78 | 84 | 97 | 86 |
| report_caught | 6 | 13 | 11 | 12 | 16 | 15 | 13 | 12 | 17 | 18 |
| report_reaction | 106 | 99 | 114 | 94 | 74 | 94 | 84 | 86 | 96 | 88 |
| reputation | 6 | 42 | 44 | 14 | 19 | 14 | 15 | 27 | 10 | 20 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 251 | 291 | 261 | 266 | 264 | 260 | 286 | 270 | 258 | 267 |
| restructure | 12 | 7 | 12 | 1 | 4 | 8 | 6 | 24 | 3 | 5 |
| retire | 27 | 172 | 143 | 120 | 108 | 127 | 119 | 123 | 171 | 158 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 5 | 3 | 5 | 8 | 13 | 7 | 8 | 10 | 7 |
| role_voided | 0 | 0 | 3 | 2 | 3 | 3 | 0 | 3 | 3 | 0 |
| rookie_holdout | 0 | 2 | 1 | 1 | 0 | 1 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 1 | 7 | 15 | 10 | 6 | 12 | 7 | 12 | 8 |
| schemes_set | 0 | 2 | 3 | 2 | 4 | 1 | 4 | 2 | 3 | 3 |
| scuffle | 0 | 4 | 4 | 2 | 0 | 2 | 0 | 2 | 1 | 1 |
| sign | 163 | 864 | 935 | 982 | 1017 | 947 | 1049 | 993 | 1104 | 1152 |
| sign_ps | 518 | 518 | 526 | 527 | 528 | 525 | 530 | 529 | 537 | 539 |
| tag | 254 | 227 | 224 | 219 | 220 | 224 | 225 | 218 | 231 | 225 |
| tag_broken | 1 | 1 | 2 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| tag_exclusive | 0 | 2 | 2 | 1 | 1 | 2 | 3 | 2 | 2 | 3 |
| tag_extension | 0 | 15 | 12 | 7 | 8 | 10 | 6 | 7 | 4 | 8 |
| tag_franchise | 0 | 24 | 20 | 15 | 16 | 18 | 15 | 17 | 18 | 37 |
| talks_walked | 0 | 1 | 5 | 4 | 1 | 2 | 1 | 4 | 0 | 10 |
| team_bonding | 0 | 32 | 32 | 31 | 32 | 32 | 32 | 32 | 32 | 32 |
| tender | 0 | 162 | 205 | 189 | 268 | 242 | 276 | 299 | 276 | 543 |
| trade | 76 | 66 | 59 | 49 | 63 | 58 | 49 | 63 | 43 | 50 |
| trade_acquire | 116 | 97 | 91 | 84 | 107 | 103 | 83 | 101 | 70 | 74 |
| trade_request | 8 | 12 | 10 | 10 | 9 | 22 | 33 | 8 | 25 | 10 |
| trade_request_public | 2 | 2 | 1 | 3 | 1 | 3 | 3 | 1 | 4 | 2 |
| trade_request_withdrawn | 3 | 5 | 14 | 10 | 4 | 17 | 26 | 16 | 13 | 14 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 205 | 182 | 188 | 181 | 165 | 171 | 191 | 179 | 196 |
| verbal_agreement | 0 | 11 | 8 | 8 | 8 | 8 | 10 | 6 | 7 | 16 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 127 | 94 | 106 | 96 | 92 | 92 | 77 | 85 | 73 |
| visit_declined | 9 | 40 | 21 | 44 | 28 | 18 | 30 | 29 | 9 | 12 |
| waive | 920 | 1140 | 1398 | 1530 | 1477 | 1424 | 1460 | 1367 | 1573 | 1567 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 6 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 0 |
| Baltimore Harbormasters | 63 | 0 (0) | 2 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 7 |
| Cleveland Iron | 63 | 0 (0) | 6 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 9 | 0 | 1 |
| Atlanta Firebirds | 63 | 0 (0) | 6 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 5 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 3 |
| London Swans | 63 | 0 (0) | 7 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 7 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 2 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 1 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 2 |
| Las Vegas Neon | 63 | 0 (0) | 3 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 2 |
| Los Angeles Comets | 63 | 0 (0) | 7 | 0 | 7 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 3 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Quincy Serrano | re-sign: worth his ask ($29.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tommy Simpson | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayandre Hatherden | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Marquan Upshaw | re-sign: worth his ask ($4.9M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jahmal Claywood | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mark Kelly | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Bastian Lindhurst | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jajuan Eastburn | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Tristan Edmore | re-sign: worth his ask ($7.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmari Knightley | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Gregory Pemings | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Isaac Clayfield | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jeff Linder | re-sign: worth his ask ($7.5M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tylon Hazelard | re-sign: worth his ask ($9.3M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Gerard Carrfield | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Duke Fenlow | re-sign: worth his ask ($10.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jahmal Boyer | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Richard Crawcott | re-sign: worth his ask ($8.7M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jamar Coker | re-sign: worth his ask ($5.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mario Gladlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Darvin Paul | re-sign: worth his ask ($9.2M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Malakai Hamer | re-sign: worth his ask ($3.6M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Montrell Radsley | re-sign: worth his ask ($12.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Monroe Knightland | re-sign: worth his ask ($8.4M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Danny Lamfield | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jarick Whitmore | re-sign: worth his ask ($2.5M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Bryant Barnett | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Joseph Hartridge | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | Jaron Ramcombe | Extension: adds 5 years; new money $17.1M ($1.5M signing bonus) ($3.4M a year) |
| Mar 9 2037 | extension | Marquan Upshaw | Extension: adds 5 years; new money $24.2M ($1.5M signing bonus) ($4.8M a year) |
| Mar 9 2037 | extension | Montrell Radsley | Extension: adds 3 years; new money $38.2M ($7.2M signing bonus) ($12.7M a year) |
| Mar 9 2037 | tender | Gerard Carrfield | erfa: $2270K |
| Mar 9 2037 | tender | DaVonte Coleridge | erfa: $1890K |
| Mar 9 2037 | tender | Jajuan Eastburn | erfa: $2140K |
| Mar 9 2037 | tender | Darmari Knightley | erfa: $2140K |
| Mar 9 2037 | tender | Gregory Pemings | erfa: $2015K |
| Mar 9 2037 | tender | Jahmal Boyer | erfa: $2015K |
| Mar 9 2037 | tender | Jahmal Claywood | erfa: $1890K |
| Mar 9 2037 | tender | Nick Presmore | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
