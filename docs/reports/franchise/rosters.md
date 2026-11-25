# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 140 | 133 | 132 | 128 | 126 | 132 | 148 | 144 | 133 | 148 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 293 | 270 | 287 | 273 | 285 | 277 | 302 | 315 | 255 | 297 |
| blocking_claim | 3 | 2 | 15 | 2 | 0 | 18 | 0 | 7 | 2 | 4 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 30 | 35 | 38 | 34 | 26 | 29 | 29 | 34 | 31 | 44 |
| camp_injury_knock | 17 | 16 | 20 | 17 | 18 | 14 | 14 | 24 | 16 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 139 | 161 | 198 | 259 | 223 | 231 | 264 | 255 | 261 | 288 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 833 | 1034 | 1187 | 1218 | 1223 | 1225 | 1216 | 1257 | 1280 | 1264 |
| college_injury | 7 | 3 | 11 | 5 | 3 | 11 | 6 | 11 | 8 | 12 |
| comp_pick | 0 | 0 | 32 | 32 | 29 | 32 | 32 | 32 | 32 | 31 |
| concussion_effects | 9 | 8 | 16 | 19 | 16 | 22 | 17 | 17 | 12 | 11 |
| conduct_fine | 123 | 137 | 150 | 140 | 145 | 140 | 137 | 155 | 152 | 141 |
| contract_expired | 0 | 381 | 405 | 358 | 388 | 436 | 434 | 440 | 372 | 390 |
| core_extension | 7 | 8 | 5 | 18 | 13 | 8 | 7 | 5 | 3 | 6 |
| designated_to_return | 136 | 130 | 124 | 129 | 126 | 124 | 144 | 135 | 133 | 139 |
| direction | 56 | 15 | 16 | 19 | 19 | 14 | 17 | 18 | 12 | 11 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 26 | 32 | 40 | 25 | 45 | 31 | 32 | 27 | 28 |
| duty | 637 | 290 | 290 | 295 | 291 | 292 | 293 | 293 | 295 | 294 |
| elevate | 151 | 179 | 164 | 157 | 150 | 170 | 176 | 162 | 142 | 199 |
| escalator | 0 | 0 | 0 | 1 | 4 | 1 | 1 | 0 | 1 | 2 |
| escalator_earned | 0 | 0 | 3 | 3 | 6 | 10 | 14 | 15 | 15 | 16 |
| exit_interview | 78 | 87 | 95 | 92 | 91 | 92 | 90 | 96 | 105 | 90 |
| expiring_decision | 0 | 664 | 707 | 615 | 736 | 753 | 746 | 778 | 735 | 1426 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 47 | 189 | 217 | 243 | 217 | 216 | 244 | 260 | 222 | 302 |
| facility_order | 0 | 21 | 21 | 18 | 20 | 24 | 25 | 25 | 25 | 25 |
| facility_ready | 0 | 21 | 21 | 18 | 20 | 24 | 25 | 25 | 25 | 25 |
| fight_leak | 0 | 5 | 2 | 5 | 4 | 8 | 1 | 2 | 6 | 5 |
| flagrant_fine | 132 | 121 | 111 | 138 | 126 | 133 | 111 | 100 | 129 | 134 |
| front_load | 60 | 105 | 156 | 209 | 135 | 137 | 170 | 116 | 114 | 150 |
| futures | 174 | 165 | 198 | 191 | 180 | 233 | 188 | 193 | 193 | 167 |
| gm_fired | 2 | 6 | 10 | 6 | 3 | 5 | 10 | 5 | 5 | 6 |
| hc_fired | 0 | 1 | 6 | 1 | 2 | 3 | 6 | 2 | 3 | 4 |
| hold_in | 0 | 9 | 4 | 2 | 5 | 5 | 5 | 4 | 6 | 6 |
| holdout | 0 | 0 | 1 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 10 | 6 | 4 | 6 | 5 | 6 | 4 | 7 | 6 |
| hurt_sat | 4 | 2 | 3 | 4 | 4 | 3 | 1 | 2 | 5 | 2 |
| identity | 12 | 28 | 25 | 29 | 28 | 27 | 31 | 31 | 32 | 30 |
| injury | 842 | 811 | 799 | 805 | 784 | 799 | 857 | 824 | 739 | 782 |
| injury_aggravated | 29 | 16 | 21 | 17 | 24 | 16 | 31 | 25 | 17 | 19 |
| injury_nagging | 12 | 6 | 9 | 6 | 16 | 5 | 4 | 11 | 14 | 7 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 1 |
| joint_practice | 11 | 12 | 12 | 10 | 9 | 5 | 13 | 7 | 9 | 9 |
| june1_tender | 0 | 0 | 1 | 0 | 2 | 2 | 0 | 0 | 0 | 1 |
| knock | 467 | 494 | 464 | 511 | 503 | 508 | 503 | 489 | 488 | 491 |
| league_incident | 32 | 32 | 31 | 22 | 30 | 25 | 36 | 25 | 24 | 40 |
| league_ruling | 32 | 32 | 31 | 22 | 30 | 25 | 36 | 25 | 24 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 1 | 1 | 2 | 1 | 0 | 0 | 0 | 0 |
| negotiation | 67 | 100 | 182 | 323 | 347 | 398 | 413 | 397 | 383 | 398 |
| offer_sheet | 0 | 1 | 0 | 1 | 1 | 5 | 1 | 1 | 0 | 1 |
| offer_sheet_matched | 0 | 1 | 0 | 0 | 0 | 4 | 1 | 2 | 0 | 1 |
| out_of_shape | 81 | 70 | 74 | 77 | 90 | 73 | 102 | 91 | 97 | 75 |
| owner_meeting | 12 | 21 | 26 | 11 | 15 | 27 | 28 | 13 | 14 | 19 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 31 | 27 | 34 | 31 | 33 | 33 | 27 | 28 | 27 |
| pick_traded | 230 | 202 | 195 | 247 | 195 | 264 | 222 | 234 | 239 | 208 |
| players_meeting | 0 | 1 | 0 | 0 | 0 | 2 | 0 | 0 | 1 | 0 |
| poach | 36 | 25 | 20 | 23 | 23 | 16 | 15 | 12 | 14 | 24 |
| poach_offer | 77 | 48 | 37 | 42 | 41 | 37 | 40 | 48 | 27 | 47 |
| poach_refused | 38 | 19 | 16 | 19 | 18 | 20 | 24 | 36 | 13 | 22 |
| position_change | 0 | 4 | 2 | 1 | 0 | 0 | 2 | 5 | 5 | 4 |
| potential_loss | 45 | 43 | 65 | 49 | 57 | 50 | 47 | 56 | 43 | 46 |
| practice_fight | 24 | 89 | 108 | 125 | 117 | 105 | 136 | 98 | 101 | 116 |
| practice_injury | 70 | 87 | 98 | 78 | 107 | 79 | 82 | 76 | 69 | 99 |
| practice_injury_knock | 53 | 58 | 43 | 49 | 57 | 58 | 57 | 50 | 43 | 53 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promise | 117 | 181 | 302 | 505 | 559 | 574 | 637 | 634 | 609 | 618 |
| promise_broken | 0 | 2 | 2 | 0 | 1 | 3 | 2 | 1 | 0 | 2 |
| promise_broken_met | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 1 | 2 | 2 |
| promise_kept | 76 | 109 | 199 | 346 | 377 | 423 | 453 | 426 | 412 | 429 |
| promise_met | 11 | 11 | 19 | 28 | 31 | 28 | 35 | 29 | 26 | 35 |
| promise_missed | 9 | 25 | 35 | 43 | 59 | 45 | 51 | 59 | 66 | 52 |
| promise_void | 32 | 41 | 64 | 112 | 121 | 99 | 133 | 149 | 130 | 122 |
| promote | 146 | 112 | 122 | 115 | 131 | 112 | 150 | 147 | 135 | 125 |
| protect | 156 | 132 | 153 | 140 | 126 | 144 | 154 | 166 | 82 | 149 |
| ps_promoted | 31 | 18 | 16 | 14 | 15 | 16 | 18 | 31 | 13 | 17 |
| ps_raise | 7 | 1 | 0 | 5 | 3 | 4 | 6 | 5 | 0 | 5 |
| release | 528 | 330 | 388 | 345 | 341 | 354 | 376 | 343 | 390 | 353 |
| release_ps | 184 | 249 | 238 | 247 | 244 | 225 | 235 | 231 | 253 | 282 |
| report_caught | 12 | 4 | 12 | 14 | 11 | 16 | 12 | 13 | 10 | 12 |
| report_reaction | 99 | 96 | 95 | 91 | 103 | 107 | 104 | 86 | 74 | 98 |
| reputation | 20 | 71 | 49 | 37 | 16 | 9 | 14 | 19 | 22 | 20 |
| reserve_did_not_report | 0 | 0 | 1 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 272 | 268 | 265 | 263 | 277 | 249 | 287 | 279 | 250 | 263 |
| reserve_nfi | 7 | 3 | 11 | 5 | 3 | 11 | 6 | 10 | 8 | 12 |
| restructure | 16 | 15 | 12 | 5 | 7 | 3 | 53 | 29 | 15 | 32 |
| retire | 44 | 135 | 142 | 134 | 120 | 125 | 127 | 140 | 185 | 163 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 6 | 6 | 4 | 10 | 7 | 10 | 14 | 15 | 6 |
| role_voided | 0 | 1 | 1 | 4 | 2 | 4 | 1 | 3 | 2 | 1 |
| rookie_holdout | 0 | 1 | 1 | 1 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 1 | 3 | 19 | 5 | 9 | 5 | 2 | 0 | 7 |
| schemes_set | 0 | 1 | 6 | 1 | 2 | 3 | 6 | 2 | 3 | 4 |
| scuffle | 0 | 3 | 2 | 2 | 1 | 1 | 3 | 4 | 0 | 2 |
| sign | 199 | 955 | 1131 | 1044 | 1093 | 1142 | 1115 | 1158 | 1163 | 1149 |
| sign_ps | 516 | 519 | 524 | 525 | 528 | 528 | 534 | 534 | 531 | 538 |
| stash_returned | 76 | 92 | 92 | 91 | 88 | 98 | 85 | 106 | 86 | 84 |
| tag | 256 | 226 | 226 | 219 | 216 | 223 | 208 | 227 | 227 | 218 |
| tag_exclusive | 0 | 2 | 1 | 1 | 0 | 1 | 1 | 3 | 2 | 4 |
| tag_extension | 0 | 15 | 11 | 9 | 9 | 10 | 3 | 5 | 5 | 1 |
| tag_franchise | 0 | 22 | 20 | 14 | 18 | 17 | 12 | 17 | 18 | 35 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| talk | 878 | 1052 | 990 | 1145 | 1140 | 1123 | 1250 | 1274 | 1216 | 1213 |
| talk_offered | 878 | 1052 | 990 | 1145 | 1140 | 1123 | 1250 | 1274 | 1216 | 1213 |
| talks_walked | 19 | 27 | 38 | 88 | 93 | 118 | 96 | 75 | 81 | 92 |
| team_bonding | 32 | 14 | 7 | 12 | 10 | 12 | 12 | 19 | 12 | 15 |
| team_meeting | 133 | 135 | 123 | 105 | 141 | 125 | 115 | 116 | 109 | 116 |
| tender | 0 | 184 | 197 | 192 | 281 | 264 | 259 | 284 | 307 | 526 |
| three_team_trade | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| trade | 97 | 72 | 51 | 71 | 71 | 63 | 77 | 89 | 106 | 78 |
| trade_acquire | 173 | 122 | 102 | 130 | 135 | 121 | 136 | 158 | 179 | 143 |
| trade_request | 9 | 11 | 10 | 5 | 8 | 8 | 4 | 18 | 15 | 6 |
| trade_request_public | 2 | 2 | 5 | 1 | 1 | 2 | 1 | 2 | 3 | 2 |
| trade_request_withdrawn | 3 | 8 | 6 | 9 | 6 | 8 | 5 | 7 | 14 | 7 |
| tryout | 1279 | 1273 | 1305 | 1249 | 1252 | 1263 | 1286 | 1263 | 1190 | 1287 |
| tryouts | 449 | 448 | 457 | 454 | 440 | 444 | 447 | 455 | 446 | 452 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 201 | 188 | 192 | 173 | 167 | 175 | 161 | 186 | 195 |
| verbal_agreement | 0 | 7 | 12 | 8 | 8 | 6 | 9 | 8 | 4 | 9 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 2 | 0 | 0 | 0 | 0 | 1 |
| visit | 18 | 124 | 128 | 82 | 85 | 71 | 95 | 77 | 61 | 53 |
| visit_declined | 9 | 38 | 32 | 39 | 24 | 23 | 17 | 14 | 10 | 10 |
| waive | 972 | 1195 | 1385 | 1477 | 1446 | 1456 | 1480 | 1512 | 1541 | 1552 |
| window_expired | 2 | 0 | 1 | 4 | 3 | 0 | 2 | 0 | 3 | 3 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 56 | 0 (0) | 3 | 0 | 6 |
| Boston Freedom | 59 | 0 (0) | 2 | 0 | 3 |
| Philadelphia Founders | 60 | 0 (0) | 4 | 0 | 5 |
| Toronto Voyageurs | 59 | 0 (0) | 6 | 0 | 2 |
| DC Statesmen | 60 | 0 (0) | 5 | 0 | 3 |
| Baltimore Harbormasters | 58 | 0 (0) | 7 | 0 | 8 |
| Pittsburgh Forge | 56 | 0 (0) | 3 | 0 | 3 |
| Cleveland Iron | 57 | 0 (0) | 4 | 0 | 0 |
| Miami Sol | 57 | 0 (0) | 6 | 0 | 5 |
| Atlanta Firebirds | 57 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 58 | 0 (0) | 1 | 0 | 6 |
| Nashville Troubadours | 58 | 0 (0) | 1 | 0 | 3 |
| London Swans | 58 | 0 (0) | 4 | 0 | 5 |
| Munich Monks | 60 | 0 (0) | 5 | 0 | 7 |
| Paris Lumière | 58 | 0 (0) | 8 | 0 | 5 |
| Madrid Imperials | 60 | 0 (0) | 3 | 0 | 8 |
| Chicago Blizzard | 57 | 0 (0) | 1 | 0 | 6 |
| Detroit Chrome | 59 | 0 (0) | 3 | 0 | 3 |
| Minneapolis Pines | 59 | 0 (0) | 4 | 0 | 3 |
| Cincinnati Monarchs | 55 | 0 (0) | 8 | 0 | 2 |
| Kansas City Twisters | 60 | 0 (0) | 5 | 0 | 7 |
| St. Louis Archers | 58 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 56 | 0 (0) | 2 | 0 | 5 |
| Las Vegas Neon | 60 | 0 (0) | 2 | 0 | 3 |
| Dallas Wranglers | 59 | 0 (0) | 2 | 0 | 6 |
| Houston Slicks | 60 | 0 (0) | 3 | 0 | 4 |
| New Orleans Bayou | 60 | 0 (0) | 4 | 0 | 3 |
| Mexico City Quetzales | 56 | 0 (0) | 4 | 0 | 2 |
| Los Angeles Comets | 59 | 0 (0) | 8 | 0 | 5 |
| Bay Area Fog | 56 | 0 (0) | 5 | 0 | 7 |
| Seattle Evergreens | 59 | 0 (0) | 3 | 0 | 7 |
| Vancouver Orcas | 59 | 0 (0) | 4 | 0 | 0 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Tristan Deanlow | re-sign: worth his ask ($2.5M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Terarius Wesstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Ulises Coleden | re-sign: worth his ask ($2.9M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Trelon Fairland | re-sign: worth his ask ($14.7M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Adam Millcombe | re-sign: worth his ask ($7.5M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Trerell Greenwood | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Quincy Stroud | re-sign: worth his ask ($23.8M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Wade Edson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Odell Benmore | re-sign: worth his ask ($18.2M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jajuan Eastburn | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayjuan Branfield | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Malakai Hamer | re-sign: worth his ask ($3.6M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Brett Drumward | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Ben Edhurst | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Cooper Warward | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Leonard Prescombe | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Alofa Lindsley | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jajuan Yarborough | re-sign: worth his ask ($40.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jamel Gladbrook | re-sign: worth his ask ($7.5M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jamar Coker | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jahmal Claywood | re-sign: worth his ask ($1.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jaymarcus Jameson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | LaRick Gladby | re-sign: worth his ask ($9.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Archer Barrett | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jaylon Woodberg | re-sign: worth his ask ($19.8M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Brooks Carroll | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | Kwame Silverwick | Extension: adds 2 years; new money $78.6M ($20.8M signing bonus) ($39.3M a year) |
| Mar 9 2037 | talks_walked | Maddox Millward | 2 lowballs |
| Mar 9 2037 | extension | Chukwuma Parker | Extension: adds 2 years; new money $45.4M ($6.1M signing bonus) ($22.7M a year) |
| Mar 9 2037 | tender | Wade Edson | erfa: $2140K |
| Mar 9 2037 | tender | Jayjuan Branfield | first_round: $15737K |
| Mar 9 2037 | tender | Archer Barrett | first_round: $15737K |
| Mar 9 2037 | tender | Jamar Coker | first_round: $15737K |
| Mar 9 2037 | tender | Ben Edhurst | first_round: $15737K |
| Mar 9 2037 | tender | Terarius Wesstone | first_round: $15737K |
| Mar 9 2037 | tender | Trerell Greenwood | erfa: $1890K |
| Mar 9 2037 | tender | Jajuan Eastburn | erfa: $2015K |
| Mar 9 2037 | tender | Jaymarcus Jameson | erfa: $2140K |
| Mar 9 2037 | tender | Alofa Lindsley | erfa: $2140K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
