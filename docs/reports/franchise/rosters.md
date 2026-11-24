# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 121 | 125 | 111 | 130 | 115 | 119 | 130 | 140 | 98 | 152 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 285 | 284 | 283 | 264 | 270 | 276 | 296 | 316 | 256 | 302 |
| blocking_claim | 3 | 0 | 0 | 1 | 2 | 0 | 2 | 20 | 0 | 5 |
| brawl | 0 | 0 | 0 | 4 | 1 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 29 | 34 | 39 | 34 | 27 | 32 | 32 | 33 | 32 | 43 |
| camp_injury_knock | 18 | 17 | 20 | 17 | 18 | 11 | 14 | 25 | 15 | 26 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 114 | 151 | 194 | 175 | 175 | 241 | 240 | 253 | 313 | 251 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 799 | 983 | 1162 | 1179 | 1165 | 1185 | 1235 | 1282 | 1109 | 1254 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 10 | 9 | 12 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 4 | 14 | 12 | 19 | 19 | 25 | 21 | 13 | 17 | 21 |
| conduct_fine | 118 | 130 | 141 | 111 | 127 | 117 | 117 | 133 | 143 | 145 |
| contract_expired | 0 | 411 | 432 | 430 | 450 | 474 | 544 | 517 | 523 | 473 |
| core_extension | 7 | 8 | 6 | 17 | 13 | 8 | 7 | 5 | 4 | 9 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 293 | 294 | 294 | 294 | 294 | 296 | 295 |
| elevate | 172 | 213 | 214 | 187 | 173 | 168 | 198 | 195 | 183 | 181 |
| escalator | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 1 | 2 |
| escalator_earned | 0 | 0 | 6 | 7 | 6 | 13 | 18 | 17 | 16 | 14 |
| exit_interview | 88 | 102 | 96 | 97 | 99 | 105 | 93 | 100 | 94 | 97 |
| expiring_decision | 0 | 689 | 743 | 717 | 826 | 852 | 905 | 912 | 924 | 1678 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 20 | 153 | 166 | 134 | 143 | 151 | 170 | 140 | 144 | 231 |
| facility_order | 0 | 21 | 19 | 21 | 21 | 25 | 25 | 26 | 26 | 21 |
| facility_ready | 0 | 21 | 19 | 21 | 21 | 25 | 25 | 26 | 26 | 21 |
| flagrant_fine | 132 | 115 | 111 | 139 | 129 | 132 | 113 | 100 | 124 | 135 |
| front_load | 56 | 101 | 120 | 186 | 166 | 173 | 154 | 90 | 146 | 137 |
| futures | 188 | 164 | 184 | 155 | 152 | 188 | 161 | 189 | 159 | 159 |
| gm_fired | 2 | 2 | 6 | 4 | 4 | 5 | 2 | 4 | 8 | 4 |
| hc_fired | 0 | 1 | 4 | 1 | 2 | 1 | 0 | 1 | 4 | 3 |
| hold_in | 0 | 3 | 3 | 2 | 3 | 8 | 5 | 6 | 2 | 6 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 4 | 4 | 3 | 4 | 8 | 6 | 5 | 3 | 6 |
| identity | 9 | 24 | 25 | 26 | 29 | 27 | 30 | 29 | 30 | 32 |
| injury | 826 | 814 | 779 | 833 | 795 | 788 | 844 | 843 | 753 | 788 |
| injury_aggravated | 16 | 17 | 21 | 25 | 10 | 12 | 36 | 22 | 16 | 26 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 2 | 0 | 0 | 0 | 2 | 0 | 0 | 1 |
| joint_practice | 11 | 12 | 11 | 10 | 10 | 4 | 12 | 6 | 9 | 11 |
| june1_tender | 0 | 0 | 2 | 4 | 10 | 8 | 4 | 6 | 7 | 2 |
| knock | 483 | 472 | 487 | 495 | 482 | 513 | 512 | 462 | 473 | 495 |
| league_incident | 30 | 35 | 27 | 28 | 27 | 25 | 32 | 24 | 31 | 36 |
| league_ruling | 30 | 35 | 27 | 28 | 27 | 25 | 32 | 24 | 31 | 36 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 0 | 1 |
| offer_sheet | 0 | 0 | 0 | 1 | 3 | 3 | 0 | 0 | 2 | 0 |
| offer_sheet_matched | 0 | 0 | 0 | 1 | 3 | 3 | 0 | 0 | 1 | 0 |
| out_of_shape | 79 | 86 | 61 | 80 | 90 | 84 | 81 | 99 | 96 | 84 |
| owner_meeting | 11 | 19 | 24 | 16 | 21 | 24 | 17 | 16 | 21 | 13 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 29 | 30 | 25 | 30 | 32 | 25 | 28 | 28 | 26 |
| pick_traded | 230 | 210 | 224 | 199 | 211 | 211 | 226 | 243 | 254 | 225 |
| poach | 34 | 23 | 25 | 18 | 14 | 17 | 11 | 15 | 16 | 16 |
| poach_offer | 76 | 42 | 46 | 27 | 37 | 46 | 34 | 39 | 41 | 32 |
| poach_refused | 42 | 18 | 21 | 9 | 23 | 29 | 23 | 23 | 24 | 14 |
| position_change | 0 | 3 | 3 | 2 | 0 | 0 | 1 | 6 | 2 | 4 |
| potential_loss | 45 | 54 | 58 | 40 | 50 | 62 | 57 | 49 | 55 | 42 |
| practice_injury | 68 | 86 | 91 | 77 | 75 | 102 | 84 | 93 | 70 | 88 |
| practice_injury_knock | 48 | 54 | 54 | 45 | 68 | 72 | 47 | 53 | 58 | 58 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 130 | 120 | 119 | 111 | 122 | 105 | 125 | 122 | 120 | 127 |
| protect | 198 | 138 | 152 | 135 | 110 | 159 | 135 | 115 | 134 | 115 |
| ps_promoted | 33 | 12 | 15 | 6 | 23 | 25 | 17 | 20 | 16 | 6 |
| ps_raise | 9 | 6 | 6 | 3 | 0 | 4 | 6 | 3 | 8 | 8 |
| release | 528 | 331 | 303 | 267 | 286 | 367 | 324 | 358 | 263 | 279 |
| release_ps | 192 | 255 | 237 | 286 | 264 | 246 | 278 | 266 | 285 | 292 |
| report_caught | 10 | 9 | 10 | 14 | 12 | 12 | 15 | 10 | 15 | 9 |
| report_reaction | 97 | 95 | 109 | 98 | 84 | 99 | 100 | 80 | 79 | 91 |
| reputation | 8 | 45 | 41 | 19 | 22 | 16 | 16 | 15 | 30 | 13 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 262 | 265 | 259 | 246 | 251 | 260 | 274 | 291 | 239 | 270 |
| restructure | 9 | 18 | 12 | 10 | 8 | 19 | 7 | 15 | 34 | 26 |
| retire | 38 | 151 | 137 | 124 | 100 | 104 | 125 | 123 | 186 | 136 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 3 | 2 | 4 | 4 | 5 | 7 | 10 | 8 | 8 |
| role_voided | 0 | 0 | 2 | 1 | 0 | 2 | 0 | 0 | 2 | 2 |
| rookie_holdout | 0 | 1 | 1 | 1 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 0 | 2 | 14 | 9 | 14 | 12 | 7 | 5 | 12 |
| schemes_set | 0 | 1 | 4 | 1 | 2 | 1 | 0 | 1 | 4 | 3 |
| scuffle | 0 | 5 | 8 | 2 | 1 | 0 | 5 | 5 | 1 | 3 |
| sign | 183 | 907 | 1040 | 999 | 1078 | 1196 | 1239 | 1319 | 1029 | 1157 |
| sign_ps | 517 | 519 | 522 | 521 | 523 | 525 | 529 | 536 | 535 | 535 |
| stash_returned | 90 | 89 | 99 | 95 | 110 | 92 | 89 | 99 | 77 | 79 |
| tag | 252 | 227 | 230 | 219 | 228 | 240 | 217 | 231 | 218 | 221 |
| tag_broken | 0 | 0 | 1 | 0 | 2 | 0 | 2 | 1 | 1 | 0 |
| tag_exclusive | 0 | 2 | 1 | 1 | 0 | 1 | 3 | 4 | 3 | 7 |
| tag_extension | 0 | 18 | 17 | 8 | 10 | 12 | 6 | 4 | 7 | 5 |
| tag_franchise | 0 | 25 | 20 | 13 | 18 | 22 | 18 | 18 | 16 | 28 |
| tag_transition | 0 | 0 | 0 | 0 | 1 | 0 | 2 | 1 | 0 | 0 |
| talks_walked | 0 | 2 | 3 | 3 | 0 | 4 | 4 | 9 | 4 | 7 |
| team_bonding | 0 | 31 | 31 | 31 | 31 | 29 | 32 | 32 | 32 | 32 |
| tender | 0 | 180 | 185 | 215 | 286 | 281 | 243 | 284 | 298 | 544 |
| three_team_trade | 1 | 3 | 3 | 1 | 1 | 3 | 3 | 3 | 0 | 2 |
| trade | 75 | 66 | 59 | 48 | 54 | 50 | 63 | 72 | 90 | 57 |
| trade_acquire | 124 | 109 | 116 | 83 | 98 | 96 | 114 | 121 | 141 | 97 |
| trade_request | 6 | 8 | 16 | 14 | 21 | 28 | 8 | 35 | 14 | 9 |
| trade_request_public | 0 | 0 | 2 | 2 | 0 | 5 | 0 | 2 | 1 | 3 |
| trade_request_withdrawn | 2 | 7 | 8 | 13 | 10 | 30 | 15 | 30 | 9 | 11 |
| tryout | 1280 | 1280 | 1292 | 1314 | 1278 | 1279 | 1318 | 1301 | 1239 | 1281 |
| tryouts | 448 | 446 | 451 | 460 | 454 | 450 | 453 | 449 | 453 | 452 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 200 | 185 | 181 | 177 | 197 | 194 | 176 | 159 | 172 |
| verbal_agreement | 0 | 12 | 10 | 7 | 5 | 7 | 10 | 7 | 8 | 17 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 121 | 112 | 108 | 108 | 86 | 102 | 83 | 79 | 93 |
| visit_declined | 9 | 32 | 15 | 32 | 25 | 19 | 24 | 12 | 21 | 20 |
| waive | 913 | 1134 | 1356 | 1354 | 1340 | 1426 | 1475 | 1535 | 1422 | 1505 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 57 | 0 (0) | 1 | 0 | 6 |
| Boston Freedom | 57 | 0 (0) | 3 | 0 | 6 |
| Philadelphia Founders | 57 | 0 (0) | 5 | 0 | 7 |
| Toronto Voyageurs | 60 | 0 (0) | 3 | 0 | 6 |
| DC Statesmen | 59 | 0 (0) | 4 | 0 | 3 |
| Baltimore Harbormasters | 58 | 0 (0) | 6 | 0 | 4 |
| Pittsburgh Forge | 59 | 0 (0) | 6 | 0 | 3 |
| Cleveland Iron | 56 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 57 | 0 (0) | 4 | 0 | 2 |
| Atlanta Firebirds | 60 | 0 (0) | 5 | 0 | 6 |
| Carolina Charm | 57 | 0 (0) | 3 | 0 | 8 |
| Nashville Troubadours | 57 | 0 (0) | 0 | 0 | 6 |
| London Swans | 56 | 0 (0) | 9 | 0 | 4 |
| Munich Monks | 62 | 0 (0) | 5 | 0 | 8 |
| Paris Lumière | 60 | 0 (0) | 6 | 0 | 3 |
| Madrid Imperials | 56 | 0 (0) | 3 | 0 | 7 |
| Chicago Blizzard | 59 | 0 (0) | 0 | 0 | 8 |
| Detroit Chrome | 60 | 0 (0) | 4 | 0 | 5 |
| Minneapolis Pines | 60 | 0 (0) | 2 | 0 | 4 |
| Cincinnati Monarchs | 58 | 0 (0) | 7 | 0 | 4 |
| Kansas City Twisters | 55 | 0 (0) | 2 | 0 | 4 |
| St. Louis Archers | 59 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 58 | 0 (0) | 4 | 0 | 3 |
| Las Vegas Neon | 57 | 0 (0) | 6 | 0 | 4 |
| Dallas Wranglers | 57 | 0 (0) | 3 | 0 | 6 |
| Houston Slicks | 59 | 0 (0) | 2 | 0 | 5 |
| New Orleans Bayou | 57 | 0 (0) | 4 | 0 | 6 |
| Mexico City Quetzales | 57 | 0 (0) | 2 | 0 | 4 |
| Los Angeles Comets | 61 | 0 (0) | 2 | 0 | 3 |
| Bay Area Fog | 57 | 0 (0) | 2 | 0 | 3 |
| Seattle Evergreens | 56 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 57 | 0 (0) | 4 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Jaandre Penley | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Marquise Mansland | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Hayden McLaughlin | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Forrest Medworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Maronte Falcott | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Myles Belell | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Chase Dunn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinmari Northland | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Kemarcus Barkworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Kenshawn Wardcombe | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | re-sign: worth his ask ($19.8M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kurt Stockwood | re-sign: worth his ask ($7.5M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Brad Shermore | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jimmy Crawmont | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Moses West | re-sign: worth his ask ($10.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayrick Rockmore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Rex Rutings | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Frankie Hatherwood | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Shanonte Ellfield | re-sign: worth his ask ($20.0M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mareon Midard | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Nathanael Bramcott | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinvon Fairberg | re-sign: worth his ask ($15.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Malakai Hamer | re-sign: worth his ask ($3.9M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinquan Atherward | re-sign: worth his ask ($4.8M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Devonte Shelard | re-sign: worth his ask ($49.2M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Franklin Sullivan | re-sign: worth his ask ($10.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tremayne Hartham | re-sign: worth his ask ($2.5M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Nico Sharp | tender: a one-year tender keeps his rights cheaply |
| Mar 9 2037 | tender | Myles Belell | first_round: $15702K |
| Mar 9 2037 | tender | Frankie Hatherwood | first_round: $15702K |
| Mar 9 2037 | tender | Marquise Mansland | erfa: $2135K |
| Mar 9 2037 | tender | Forrest Medworth | erfa: $1885K |
| Mar 9 2037 | tender | Nico Sharp | first_round: $15702K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15702K |
| Mar 9 2037 | tender | Rex Rutings | erfa: $1885K |
| Mar 9 2037 | tender | Kenshawn Wardcombe | erfa: $1885K |
| Mar 9 2037 | tender | Jimmy Crawmont | erfa: $2135K |
| Mar 9 2037 | tender | Jayrick Rockmore | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
