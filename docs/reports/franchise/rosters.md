# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 141 | 144 | 131 | 136 | 117 | 130 | 155 | 129 | 119 | 141 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 293 | 285 | 278 | 275 | 260 | 288 | 311 | 283 | 250 | 300 |
| blocking_claim | 3 | 10 | 2 | 0 | 8 | 0 | 7 | 0 | 0 | 0 |
| brawl | 0 | 2 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 1 |
| break_extreme | 4 | 6 | 5 | 4 | 4 | 9 | 5 | 4 | 4 | 1 |
| break_major | 49 | 64 | 56 | 54 | 63 | 67 | 63 | 42 | 51 | 38 |
| break_minor | 143 | 177 | 170 | 191 | 191 | 188 | 159 | 154 | 163 | 156 |
| camp_injury | 30 | 33 | 41 | 34 | 27 | 32 | 37 | 34 | 30 | 44 |
| camp_injury_knock | 17 | 18 | 18 | 17 | 17 | 11 | 9 | 24 | 17 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| cause_answered | 11 | 6 | 0 | 1 | 2 | 19 | 11 | 10 | 11 | 13 |
| cause_rallying | 182 | 165 | 126 | 144 | 168 | 171 | 212 | 152 | 164 | 193 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 144 | 187 | 190 | 215 | 210 | 256 | 231 | 273 | 255 | 360 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 830 | 1017 | 1197 | 1234 | 1204 | 1201 | 1225 | 1136 | 1200 | 1272 |
| college_injury | 7 | 3 | 10 | 6 | 2 | 11 | 5 | 11 | 9 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 30 |
| concussion_effects | 6 | 8 | 11 | 14 | 15 | 18 | 17 | 18 | 12 | 12 |
| conduct_fine | 123 | 133 | 144 | 136 | 132 | 143 | 140 | 144 | 142 | 134 |
| contract_expired | 0 | 380 | 410 | 377 | 374 | 433 | 430 | 422 | 409 | 381 |
| core_extension | 7 | 9 | 8 | 23 | 11 | 3 | 10 | 5 | 2 | 5 |
| designated_to_return | 137 | 145 | 123 | 134 | 120 | 123 | 152 | 124 | 118 | 130 |
| direction | 55 | 16 | 14 | 16 | 21 | 6 | 18 | 13 | 14 | 14 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 24 | 29 | 43 | 28 | 41 | 32 | 28 | 30 | 30 |
| duty | 637 | 290 | 290 | 291 | 290 | 289 | 289 | 289 | 290 | 289 |
| elevate | 155 | 153 | 194 | 155 | 143 | 172 | 180 | 180 | 147 | 227 |
| escalator | 0 | 0 | 0 | 2 | 3 | 2 | 0 | 0 | 0 | 3 |
| escalator_earned | 0 | 0 | 3 | 6 | 6 | 18 | 14 | 18 | 15 | 12 |
| exit_interview | 77 | 101 | 97 | 86 | 97 | 91 | 88 | 100 | 86 | 87 |
| expiring_decision | 0 | 657 | 694 | 639 | 723 | 751 | 793 | 785 | 728 | 1396 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 48 | 206 | 216 | 224 | 202 | 219 | 234 | 228 | 208 | 303 |
| facility_order | 0 | 21 | 19 | 22 | 20 | 26 | 29 | 28 | 24 | 22 |
| facility_ready | 0 | 21 | 19 | 22 | 20 | 26 | 29 | 28 | 24 | 22 |
| fight_leak | 0 | 3 | 1 | 6 | 4 | 6 | 1 | 3 | 6 | 3 |
| flagrant_fine | 132 | 120 | 108 | 135 | 129 | 132 | 112 | 96 | 126 | 137 |
| front_load | 60 | 88 | 163 | 181 | 164 | 138 | 149 | 104 | 145 | 121 |
| futures | 170 | 180 | 190 | 178 | 178 | 188 | 208 | 200 | 204 | 154 |
| gm_fired | 3 | 7 | 4 | 6 | 3 | 7 | 3 | 4 | 3 | 4 |
| good_event | 73 | 73 | 81 | 104 | 77 | 90 | 100 | 105 | 97 | 110 |
| hc_fired | 0 | 1 | 3 | 1 | 0 | 3 | 2 | 3 | 2 | 2 |
| hold_in | 0 | 7 | 5 | 3 | 7 | 3 | 6 | 9 | 11 | 5 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 8 | 5 | 5 | 8 | 3 | 7 | 10 | 12 | 5 |
| hurt_not_ready | 20 | 32 | 21 | 23 | 31 | 24 | 28 | 23 | 22 | 30 |
| hurt_sat | 2 | 2 | 4 | 3 | 3 | 4 | 1 | 2 | 5 | 6 |
| identity | 10 | 22 | 26 | 24 | 25 | 29 | 27 | 31 | 32 | 31 |
| injury | 845 | 819 | 788 | 812 | 758 | 818 | 847 | 806 | 742 | 789 |
| injury_aggravated | 21 | 17 | 18 | 13 | 16 | 15 | 20 | 21 | 16 | 16 |
| injury_nagging | 7 | 13 | 8 | 4 | 9 | 6 | 6 | 7 | 9 | 10 |
| joint_injury_knock | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 11 | 9 | 9 | 5 | 12 | 7 | 10 | 10 |
| june1_tender | 0 | 0 | 0 | 0 | 1 | 1 | 3 | 0 | 1 | 4 |
| knock | 464 | 492 | 468 | 496 | 507 | 491 | 504 | 497 | 487 | 493 |
| league_incident | 29 | 30 | 27 | 24 | 26 | 23 | 35 | 25 | 24 | 43 |
| league_ruling | 29 | 30 | 27 | 24 | 26 | 23 | 35 | 25 | 24 | 43 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| mentor | 320 | 258 | 215 | 230 | 194 | 208 | 213 | 246 | 233 | 229 |
| mentor_flag | 13 | 23 | 11 | 14 | 16 | 9 | 13 | 24 | 13 | 15 |
| minicamp_absence | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| negotiation | 69 | 131 | 215 | 330 | 318 | 383 | 404 | 399 | 384 | 390 |
| offer_sheet | 0 | 2 | 0 | 1 | 1 | 3 | 3 | 1 | 1 | 1 |
| offer_sheet_matched | 0 | 2 | 0 | 1 | 1 | 2 | 2 | 2 | 1 | 1 |
| out_of_shape | 81 | 77 | 64 | 96 | 85 | 81 | 100 | 97 | 91 | 67 |
| owner_meeting | 11 | 19 | 17 | 20 | 22 | 27 | 23 | 27 | 22 | 25 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 29 | 25 | 32 | 27 | 33 | 32 | 29 | 27 | 28 |
| pick_traded | 222 | 163 | 203 | 250 | 174 | 254 | 214 | 181 | 192 | 191 |
| players_meeting | 0 | 0 | 0 | 0 | 0 | 2 | 0 | 1 | 1 | 0 |
| poach | 31 | 14 | 18 | 20 | 20 | 20 | 22 | 17 | 18 | 17 |
| poach_offer | 69 | 35 | 34 | 43 | 44 | 40 | 45 | 46 | 39 | 37 |
| poach_refused | 37 | 21 | 16 | 23 | 23 | 20 | 22 | 28 | 20 | 19 |
| position_change | 0 | 3 | 2 | 3 | 1 | 0 | 2 | 3 | 3 | 4 |
| potential_loss | 42 | 60 | 59 | 51 | 54 | 59 | 44 | 52 | 46 | 52 |
| practice_fight | 21 | 78 | 114 | 127 | 126 | 100 | 119 | 96 | 96 | 85 |
| practice_injury | 95 | 77 | 85 | 95 | 86 | 74 | 75 | 80 | 83 | 83 |
| practice_injury_knock | 46 | 56 | 42 | 53 | 50 | 52 | 47 | 51 | 71 | 57 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promise | 132 | 232 | 376 | 560 | 535 | 620 | 654 | 621 | 617 | 612 |
| promise_broken | 0 | 0 | 2 | 2 | 1 | 3 | 1 | 2 | 2 | 3 |
| promise_broken_met | 2 | 2 | 1 | 4 | 3 | 1 | 5 | 3 | 1 | 2 |
| promise_kept | 82 | 151 | 245 | 357 | 353 | 421 | 435 | 426 | 425 | 428 |
| promise_met | 16 | 23 | 30 | 40 | 39 | 36 | 34 | 28 | 45 | 37 |
| promise_missed | 16 | 31 | 50 | 69 | 62 | 67 | 80 | 57 | 51 | 63 |
| promise_partly_broken | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |
| promise_void | 31 | 45 | 78 | 126 | 114 | 129 | 128 | 135 | 138 | 116 |
| promote | 140 | 127 | 141 | 145 | 136 | 117 | 141 | 128 | 113 | 134 |
| protect | 210 | 210 | 172 | 149 | 166 | 186 | 198 | 155 | 76 | 146 |
| ps_promoted | 30 | 16 | 11 | 15 | 20 | 16 | 17 | 20 | 15 | 15 |
| ps_raise | 7 | 5 | 5 | 8 | 3 | 4 | 5 | 8 | 5 | 4 |
| public_statement | 10 | 2 | 0 | 1 | 1 | 9 | 8 | 2 | 3 | 3 |
| release | 530 | 332 | 395 | 333 | 362 | 332 | 370 | 403 | 395 | 368 |
| release_ps | 193 | 238 | 225 | 224 | 235 | 234 | 213 | 259 | 263 | 281 |
| reputation | 22 | 74 | 56 | 16 | 20 | 25 | 20 | 16 | 12 | 20 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 268 | 278 | 270 | 259 | 265 | 266 | 294 | 255 | 245 | 264 |
| reserve_nfi | 7 | 3 | 10 | 6 | 2 | 11 | 5 | 11 | 9 | 11 |
| restructure | 14 | 27 | 24 | 2 | 15 | 35 | 36 | 52 | 23 | 37 |
| retire | 45 | 143 | 148 | 127 | 102 | 114 | 139 | 149 | 192 | 153 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 2 | 9 | 4 | 5 | 9 | 8 | 6 | 9 | 7 | 8 |
| role_voided | 0 | 0 | 0 | 4 | 3 | 3 | 4 | 3 | 3 | 3 |
| rookie_holdout | 0 | 1 | 0 | 2 | 0 | 0 | 1 | 1 | 1 | 0 |
| room_extension | 0 | 1 | 1 | 13 | 4 | 7 | 0 | 3 | 4 | 0 |
| schemes_set | 0 | 1 | 3 | 1 | 0 | 3 | 2 | 3 | 2 | 2 |
| scuffle | 0 | 7 | 8 | 0 | 0 | 0 | 1 | 0 | 3 | 3 |
| sign | 205 | 947 | 1137 | 1023 | 1090 | 1108 | 1139 | 1076 | 1148 | 1147 |
| sign_ps | 516 | 516 | 523 | 523 | 528 | 526 | 528 | 534 | 540 | 541 |
| stash_returned | 76 | 88 | 84 | 92 | 89 | 103 | 92 | 96 | 86 | 77 |
| tag | 256 | 227 | 227 | 217 | 222 | 220 | 220 | 222 | 221 | 215 |
| tag_exclusive | 0 | 2 | 1 | 1 | 1 | 2 | 3 | 3 | 2 | 4 |
| tag_extension | 0 | 18 | 11 | 4 | 8 | 7 | 5 | 2 | 4 | 4 |
| tag_franchise | 0 | 22 | 15 | 8 | 15 | 15 | 12 | 14 | 16 | 26 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 1 |
| talk | 990 | 1157 | 1117 | 1315 | 1288 | 1369 | 1375 | 1298 | 1290 | 1295 |
| talk_offered | 910 | 1050 | 1023 | 1185 | 1173 | 1248 | 1272 | 1214 | 1191 | 1194 |
| talks_walked | 18 | 34 | 54 | 82 | 90 | 104 | 108 | 98 | 97 | 83 |
| team_bonding | 32 | 8 | 7 | 7 | 12 | 11 | 13 | 15 | 13 | 12 |
| team_meeting | 133 | 134 | 127 | 108 | 123 | 120 | 122 | 119 | 109 | 129 |
| tender | 0 | 177 | 190 | 198 | 278 | 267 | 295 | 305 | 281 | 522 |
| three_team_trade | 3 | 3 | 3 | 2 | 3 | 3 | 3 | 3 | 3 | 3 |
| trade | 90 | 52 | 73 | 73 | 55 | 68 | 69 | 65 | 64 | 63 |
| trade_acquire | 159 | 96 | 135 | 135 | 104 | 121 | 129 | 111 | 118 | 115 |
| trade_demand | 1 | 3 | 4 | 2 | 2 | 2 | 4 | 3 | 1 | 0 |
| trade_request | 24 | 22 | 23 | 23 | 27 | 27 | 26 | 23 | 25 | 21 |
| trade_request_public | 0 | 1 | 1 | 1 | 0 | 1 | 0 | 1 | 0 | 0 |
| trade_request_withdrawn | 18 | 21 | 23 | 28 | 23 | 26 | 24 | 23 | 29 | 20 |
| tryout | 1287 | 1251 | 1284 | 1251 | 1222 | 1271 | 1316 | 1283 | 1225 | 1303 |
| tryouts | 451 | 445 | 449 | 451 | 440 | 444 | 449 | 457 | 436 | 456 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 204 | 184 | 185 | 174 | 187 | 173 | 175 | 179 | 178 |
| verbal_agreement | 0 | 8 | 10 | 9 | 5 | 7 | 8 | 7 | 6 | 17 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| visit | 18 | 143 | 110 | 94 | 86 | 77 | 96 | 73 | 96 | 69 |
| visit_declined | 9 | 42 | 18 | 22 | 16 | 27 | 16 | 17 | 18 | 7 |
| waive | 974 | 1204 | 1387 | 1449 | 1414 | 1457 | 1456 | 1409 | 1455 | 1632 |
| window_expired | 2 | 4 | 1 | 2 | 6 | 1 | 2 | 5 | 3 | 0 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 60 | 0 (0) | 7 | 0 | 4 |
| Boston Freedom | 59 | 0 (0) | 2 | 0 | 2 |
| Philadelphia Founders | 59 | 0 (0) | 5 | 0 | 4 |
| Toronto Voyageurs | 58 | 0 (0) | 4 | 0 | 5 |
| DC Statesmen | 61 | 0 (0) | 4 | 0 | 2 |
| Baltimore Harbormasters | 57 | 0 (0) | 4 | 0 | 7 |
| Pittsburgh Forge | 59 | 0 (0) | 3 | 0 | 4 |
| Cleveland Iron | 59 | 0 (0) | 5 | 0 | 1 |
| Miami Sol | 56 | 0 (0) | 7 | 0 | 3 |
| Atlanta Firebirds | 58 | 0 (0) | 2 | 0 | 2 |
| Carolina Charm | 58 | 0 (0) | 4 | 0 | 7 |
| Nashville Troubadours | 57 | 0 (0) | 2 | 0 | 2 |
| London Swans | 58 | 0 (0) | 5 | 0 | 5 |
| Munich Monks | 59 | 0 (0) | 7 | 0 | 5 |
| Paris Lumière | 58 | 0 (0) | 8 | 0 | 5 |
| Madrid Imperials | 57 | 0 (0) | 5 | 0 | 8 |
| Chicago Blizzard | 57 | 0 (0) | 3 | 0 | 6 |
| Detroit Chrome | 59 | 0 (0) | 3 | 0 | 3 |
| Minneapolis Pines | 57 | 0 (0) | 5 | 0 | 4 |
| Cincinnati Monarchs | 54 | 0 (0) | 6 | 0 | 2 |
| Kansas City Twisters | 57 | 0 (0) | 4 | 0 | 4 |
| St. Louis Archers | 59 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 56 | 0 (0) | 2 | 0 | 4 |
| Las Vegas Neon | 55 | 0 (0) | 3 | 0 | 3 |
| Dallas Wranglers | 59 | 0 (0) | 3 | 0 | 4 |
| Houston Slicks | 58 | 0 (0) | 1 | 0 | 8 |
| New Orleans Bayou | 59 | 0 (0) | 3 | 0 | 3 |
| Mexico City Quetzales | 59 | 0 (0) | 4 | 0 | 2 |
| Los Angeles Comets | 56 | 0 (0) | 4 | 0 | 6 |
| Bay Area Fog | 59 | 0 (0) | 3 | 0 | 4 |
| Seattle Evergreens | 55 | 0 (0) | 4 | 0 | 6 |
| Vancouver Orcas | 58 | 0 (0) | 9 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Desean Branby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Tremond Gladham | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Tucker Marquez | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Marvon Darstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Quinlen Belson | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Rex Marworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Marandre Ragland | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darmar Peterson | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Corey Dunmont | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Whit Langson | re-sign: worth his ask ($1.9M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Carter Holdale | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Cooper Chestersley | re-sign: worth his ask ($1.9M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Olu Hayson | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mandla Boateng | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Davey Knightmont | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Marquez Jefferson | re-sign: worth his ask ($4.5M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tobias Nyström | re-sign: worth his ask ($37.6M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jajuan Yarborough | re-sign: worth his ask ($42.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Isaac Bradwell | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | DaMond Jacobs | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jaylen Everden | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Deonte Holhurst | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | negotiation | Ryan Thacksley | won't re-sign: wants to test free agency |
| Mar 9 2037 | tender | Peyton Stockbrook | first_round: $15727K |
| Mar 9 2037 | tender | Duke Ellhurst | first_round: $15727K |
| Mar 9 2037 | tender | Armand Cranman | erfa: $2140K |
| Mar 9 2037 | tender | Jaylen Everden | erfa: $2140K |
| Mar 9 2037 | tender | Carter Holdale | erfa: $2140K |
| Mar 9 2037 | tender | Olu Hayson | erfa: $2265K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15727K |
| Mar 9 2037 | tender | Rex Marworth | erfa: $2015K |
| Mar 9 2037 | tender | Percy Bendale | erfa: $2015K |
| Mar 9 2037 | tender | Zach Wildale | erfa: $2140K |
| Mar 9 2037 | tender | Isaac Bradwell | first_round: $15727K |
| Mar 9 2037 | tender | Desean Branby | erfa: $2140K |
| Mar 9 2037 | tender | Marvon Darstone | erfa: $2015K |
| Mar 9 2037 | tender | Jaandre Bridgeberg | erfa: $2140K |
| Mar 9 2037 | tender | Mandla Boateng | erfa: $1885K |
| Mar 9 2037 | tender | Tremond Gladham | erfa: $1885K |
| Mar 9 2037 | tender | Marandre Ragland | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
