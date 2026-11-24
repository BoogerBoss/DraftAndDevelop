# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 126 | 131 | 111 | 123 | 114 | 124 | 136 | 139 | 117 | 142 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 290 | 285 | 290 | 270 | 294 | 270 | 289 | 292 | 267 | 295 |
| blocking_claim | 3 | 10 | 7 | 0 | 3 | 0 | 5 | 9 | 0 | 5 |
| brawl | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 29 | 30 | 36 | 35 | 25 | 30 | 30 | 36 | 31 | 43 |
| camp_injury_knock | 18 | 20 | 23 | 16 | 19 | 13 | 14 | 22 | 17 | 26 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 117 | 167 | 213 | 220 | 194 | 223 | 227 | 268 | 285 | 247 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 810 | 996 | 1167 | 1246 | 1199 | 1302 | 1252 | 1245 | 1268 | 1298 |
| college_injury | 7 | 3 | 11 | 5 | 3 | 11 | 7 | 13 | 5 | 15 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 10 | 21 | 15 | 18 | 20 | 19 | 15 | 14 | 15 |
| conduct_fine | 118 | 129 | 134 | 112 | 131 | 114 | 115 | 135 | 144 | 134 |
| contract_expired | 0 | 405 | 440 | 439 | 469 | 510 | 548 | 509 | 452 | 462 |
| core_extension | 7 | 8 | 7 | 21 | 12 | 7 | 6 | 7 | 3 | 5 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 292 | 291 | 296 | 293 | 296 | 296 | 294 |
| elevate | 173 | 180 | 197 | 152 | 157 | 145 | 163 | 189 | 151 | 182 |
| escalator | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 |
| escalator_earned | 0 | 0 | 4 | 6 | 10 | 11 | 13 | 18 | 11 | 7 |
| exit_interview | 81 | 98 | 96 | 92 | 92 | 96 | 108 | 102 | 91 | 103 |
| expiring_decision | 0 | 694 | 756 | 725 | 846 | 875 | 909 | 901 | 874 | 1656 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 20 | 169 | 170 | 152 | 158 | 142 | 146 | 143 | 132 | 246 |
| facility_order | 0 | 21 | 21 | 21 | 21 | 24 | 30 | 27 | 25 | 20 |
| facility_ready | 0 | 21 | 21 | 21 | 21 | 24 | 30 | 27 | 25 | 20 |
| flagrant_fine | 132 | 121 | 112 | 131 | 131 | 131 | 113 | 102 | 129 | 135 |
| front_load | 56 | 107 | 135 | 209 | 159 | 113 | 164 | 129 | 97 | 137 |
| futures | 285 | 305 | 309 | 309 | 306 | 308 | 307 | 305 | 307 | 316 |
| gm_fired | 2 | 5 | 7 | 2 | 5 | 4 | 4 | 6 | 1 | 6 |
| hc_fired | 0 | 0 | 5 | 1 | 3 | 1 | 4 | 3 | 0 | 4 |
| hold_in | 0 | 4 | 2 | 3 | 9 | 3 | 4 | 7 | 6 | 5 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 |
| holdout_over | 0 | 5 | 2 | 5 | 10 | 3 | 6 | 8 | 7 | 5 |
| identity | 7 | 23 | 23 | 22 | 26 | 28 | 28 | 27 | 30 | 31 |
| injury | 822 | 827 | 779 | 841 | 779 | 797 | 825 | 813 | 753 | 786 |
| injury_aggravated | 16 | 23 | 23 | 17 | 17 | 14 | 23 | 15 | 19 | 20 |
| joint_injury_knock | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 11 | 9 | 10 | 6 | 10 | 7 | 9 | 11 |
| june1_tender | 0 | 0 | 1 | 5 | 7 | 4 | 6 | 7 | 5 | 4 |
| knock | 487 | 485 | 494 | 473 | 493 | 516 | 502 | 492 | 477 | 480 |
| league_incident | 30 | 30 | 30 | 28 | 24 | 21 | 29 | 25 | 26 | 41 |
| league_ruling | 30 | 30 | 30 | 28 | 24 | 21 | 29 | 25 | 25 | 41 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 0 | 2 | 0 | 2 | 0 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 1 | 1 | 0 |
| offer_sheet | 0 | 0 | 0 | 1 | 0 | 3 | 3 | 0 | 2 | 0 |
| offer_sheet_matched | 0 | 0 | 0 | 1 | 0 | 3 | 3 | 0 | 2 | 0 |
| out_of_shape | 79 | 75 | 71 | 86 | 94 | 81 | 100 | 100 | 94 | 85 |
| owner_meeting | 11 | 15 | 13 | 16 | 19 | 17 | 14 | 22 | 10 | 22 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 28 | 27 | 28 | 30 | 28 | 32 | 31 | 26 | 33 |
| pick_traded | 217 | 221 | 205 | 228 | 204 | 206 | 190 | 224 | 223 | 219 |
| poach | 41 | 19 | 15 | 25 | 19 | 11 | 18 | 18 | 20 | 21 |
| poach_offer | 74 | 42 | 42 | 45 | 49 | 21 | 37 | 34 | 37 | 40 |
| poach_refused | 33 | 23 | 27 | 20 | 30 | 10 | 17 | 15 | 17 | 19 |
| position_change | 0 | 2 | 3 | 2 | 0 | 0 | 2 | 3 | 3 | 4 |
| potential_loss | 46 | 47 | 54 | 57 | 62 | 54 | 55 | 43 | 47 | 40 |
| practice_injury | 89 | 80 | 96 | 84 | 101 | 95 | 76 | 83 | 81 | 77 |
| practice_injury_knock | 54 | 56 | 44 | 48 | 62 | 47 | 51 | 57 | 44 | 50 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 141 | 130 | 122 | 119 | 110 | 114 | 127 | 142 | 124 | 123 |
| protect | 203 | 125 | 80 | 129 | 109 | 130 | 129 | 131 | 112 | 117 |
| ps_promoted | 31 | 18 | 15 | 16 | 28 | 9 | 16 | 10 | 15 | 13 |
| ps_raise | 2 | 5 | 12 | 4 | 2 | 1 | 1 | 5 | 2 | 6 |
| release | 528 | 322 | 330 | 307 | 309 | 317 | 283 | 243 | 341 | 282 |
| release_ps | 19 | 48 | 62 | 56 | 63 | 85 | 60 | 60 | 64 | 60 |
| report_caught | 11 | 11 | 11 | 15 | 15 | 11 | 16 | 11 | 14 | 11 |
| report_reaction | 86 | 95 | 106 | 93 | 88 | 104 | 83 | 80 | 89 | 89 |
| reputation | 7 | 37 | 47 | 12 | 15 | 13 | 14 | 13 | 16 | 17 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 |
| reserve_injured_reserve | 267 | 267 | 265 | 252 | 263 | 250 | 274 | 284 | 243 | 275 |
| restructure | 4 | 4 | 12 | 0 | 4 | 4 | 11 | 13 | 9 | 2 |
| retire | 37 | 148 | 132 | 116 | 113 | 104 | 138 | 146 | 164 | 140 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 4 | 7 | 5 | 6 | 8 | 7 | 7 | 5 | 7 |
| role_voided | 0 | 1 | 0 | 0 | 1 | 0 | 1 | 1 | 4 | 1 |
| rookie_holdout | 0 | 1 | 0 | 2 | 0 | 0 | 1 | 1 | 1 | 0 |
| room_extension | 0 | 1 | 2 | 16 | 15 | 9 | 5 | 9 | 1 | 7 |
| schemes_set | 0 | 0 | 5 | 1 | 3 | 1 | 4 | 3 | 0 | 4 |
| scuffle | 0 | 7 | 9 | 4 | 0 | 2 | 2 | 0 | 3 | 1 |
| sign | 178 | 800 | 967 | 964 | 1014 | 1136 | 1107 | 1014 | 1057 | 1068 |
| sign_ps | 517 | 520 | 523 | 525 | 526 | 527 | 528 | 535 | 530 | 533 |
| stash_returned | 90 | 80 | 82 | 92 | 85 | 113 | 91 | 89 | 82 | 90 |
| tag | 252 | 229 | 219 | 219 | 220 | 227 | 232 | 222 | 220 | 229 |
| tag_broken | 0 | 0 | 2 | 2 | 2 | 0 | 0 | 1 | 0 | 1 |
| tag_exclusive | 0 | 2 | 3 | 1 | 1 | 2 | 3 | 3 | 3 | 5 |
| tag_extension | 0 | 20 | 16 | 6 | 12 | 7 | 7 | 9 | 6 | 10 |
| tag_franchise | 0 | 25 | 17 | 12 | 18 | 15 | 18 | 18 | 18 | 33 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 2 | 1 | 0 | 1 |
| talks_walked | 0 | 2 | 3 | 3 | 2 | 3 | 3 | 7 | 2 | 6 |
| team_bonding | 0 | 32 | 32 | 32 | 32 | 32 | 31 | 32 | 31 | 32 |
| tender | 0 | 177 | 195 | 199 | 277 | 272 | 251 | 297 | 313 | 524 |
| trade | 69 | 61 | 51 | 59 | 56 | 49 | 45 | 63 | 69 | 63 |
| trade_acquire | 108 | 92 | 92 | 106 | 98 | 80 | 78 | 106 | 110 | 114 |
| trade_request | 5 | 10 | 6 | 14 | 10 | 11 | 21 | 31 | 12 | 14 |
| trade_request_public | 0 | 1 | 0 | 0 | 1 | 0 | 1 | 5 | 1 | 2 |
| trade_request_withdrawn | 2 | 6 | 8 | 5 | 11 | 8 | 17 | 22 | 20 | 11 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 206 | 187 | 176 | 176 | 185 | 177 | 171 | 190 | 182 |
| verbal_agreement | 0 | 11 | 10 | 5 | 7 | 9 | 8 | 10 | 8 | 26 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| visit | 18 | 120 | 99 | 121 | 87 | 83 | 71 | 80 | 110 | 93 |
| visit_declined | 9 | 27 | 21 | 29 | 30 | 18 | 18 | 21 | 19 | 16 |
| waive | 927 | 1163 | 1380 | 1466 | 1393 | 1525 | 1479 | 1513 | 1553 | 1545 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 62 | 0 (0) | 5 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 2 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 7 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 7 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 3 | 0 | 1 |
| London Swans | 63 | 0 (0) | 5 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 6 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 7 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 7 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 6 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 6 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 5 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 6 |
| Las Vegas Neon | 61 | 0 (0) | 4 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 6 |
| Houston Slicks | 62 | 0 (0) | 5 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 5 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | flagrant_fine | Jarvis Kelridge | league fine $15000 |
| Jan 4 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Jan 11 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Jan 18 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Jan 25 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 1 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 8 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 9 2037 | exit_interview | Reece Pineton | captain: wants a new contract |
| Feb 9 2037 | exit_interview | DeRius Holler | captain: no requests |
| Feb 9 2037 | exit_interview | Terry Dunland | captain: no requests |
| Feb 9 2037 | identity |  | Built through the draft (established) |
| Feb 9 2037 | owner_review |  | Make the playoffs: met; Keep the fans with us: met; Win the championship: missed -> standing Neutral; pitch for facilities money accepted |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Malachi Paepule |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Kyle Meler |  |
| Feb 9 2037 | futures | Brooks Knightmore |  |
| Feb 9 2037 | futures | Deandre Gladcombe |  |
| Feb 9 2037 | futures | Quentin Shermore |  |
| Feb 9 2037 | futures | Tremarcus Walfield |  |
| Feb 10 2037 | pro_bowl | Alonzo Holland | LB |
| Feb 10 2037 | pro_bowl | Reece Pineton | S |
| Feb 10 2037 | all_league | Alonzo Holland | LB |
| Feb 15 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 9 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 8 2037 | expiring_decision | Jayion Howell | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Vincent Kingsberg | re-sign: worth his ask ($26.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jarvis Kelridge | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Boyd Stonewin | re-sign: worth his ask ($10.9M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Keon Pratt | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Treonte Dorford | re-sign: worth his ask ($26.4M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | DeRius Stanland | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Rory Gross | tender: a one-year tender keeps his rights cheaply |
| Mar 9 2037 | extension | Vincent Kingsberg | Extension: adds 2 years; new money $52.0M ($7.0M signing bonus) ($26.0M a year) |
| Mar 9 2037 | extension | Boyd Stonewin | Extension: adds 3 years; new money $33.2M ($2.1M signing bonus) ($11.1M a year) |
| Mar 9 2037 | tender | Rory Gross | first_round: $15694K |
| Mar 9 2037 | tender | DeRius Stanland | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
