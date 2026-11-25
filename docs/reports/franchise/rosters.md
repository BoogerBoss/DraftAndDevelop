# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 140 | 133 | 134 | 145 | 115 | 125 | 148 | 148 | 127 | 151 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 293 | 270 | 279 | 283 | 269 | 267 | 304 | 296 | 270 | 315 |
| blocking_claim | 3 | 2 | 3 | 1 | 7 | 0 | 0 | 1 | 8 | 0 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 2 | 0 | 0 | 0 |
| camp_injury | 30 | 35 | 38 | 35 | 27 | 33 | 29 | 32 | 30 | 45 |
| camp_injury_knock | 17 | 16 | 20 | 16 | 17 | 10 | 14 | 26 | 17 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 139 | 161 | 205 | 182 | 225 | 275 | 285 | 254 | 254 | 241 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 833 | 1034 | 1198 | 1220 | 1217 | 1146 | 1253 | 1222 | 1179 | 1263 |
| college_injury | 7 | 3 | 10 | 6 | 2 | 11 | 6 | 9 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 26 |
| concussion_effects | 9 | 8 | 16 | 18 | 19 | 14 | 14 | 11 | 14 | 16 |
| conduct_fine | 123 | 137 | 144 | 128 | 127 | 131 | 130 | 140 | 146 | 131 |
| contract_expired | 0 | 381 | 404 | 360 | 389 | 425 | 448 | 408 | 398 | 380 |
| core_extension | 7 | 8 | 5 | 19 | 16 | 4 | 8 | 1 | 5 | 8 |
| designated_to_return | 136 | 130 | 126 | 143 | 116 | 118 | 143 | 141 | 125 | 144 |
| direction | 56 | 15 | 17 | 12 | 16 | 10 | 16 | 10 | 15 | 17 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 26 | 31 | 44 | 30 | 41 | 34 | 26 | 35 | 23 |
| duty | 637 | 290 | 290 | 295 | 291 | 291 | 291 | 293 | 291 | 298 |
| elevate | 151 | 179 | 210 | 173 | 140 | 191 | 147 | 166 | 148 | 214 |
| escalator | 0 | 0 | 0 | 4 | 1 | 0 | 1 | 1 | 0 | 2 |
| escalator_earned | 0 | 0 | 3 | 3 | 7 | 16 | 17 | 16 | 10 | 8 |
| exit_interview | 78 | 86 | 89 | 94 | 92 | 86 | 86 | 98 | 83 | 89 |
| expiring_decision | 0 | 664 | 706 | 623 | 750 | 764 | 780 | 759 | 724 | 1414 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 47 | 190 | 212 | 221 | 218 | 211 | 250 | 262 | 239 | 323 |
| facility_order | 0 | 21 | 21 | 19 | 20 | 24 | 26 | 25 | 26 | 25 |
| facility_ready | 0 | 21 | 21 | 19 | 20 | 24 | 26 | 25 | 26 | 25 |
| fight_leak | 0 | 5 | 4 | 4 | 3 | 5 | 1 | 2 | 5 | 1 |
| flagrant_fine | 132 | 121 | 111 | 138 | 127 | 137 | 114 | 101 | 131 | 136 |
| front_load | 60 | 105 | 141 | 197 | 164 | 194 | 142 | 123 | 146 | 137 |
| futures | 174 | 165 | 167 | 180 | 192 | 181 | 168 | 180 | 185 | 172 |
| gm_fired | 2 | 6 | 10 | 5 | 6 | 5 | 6 | 4 | 7 | 6 |
| hc_fired | 0 | 1 | 7 | 2 | 4 | 3 | 2 | 2 | 7 | 5 |
| hold_in | 0 | 9 | 5 | 2 | 9 | 3 | 3 | 7 | 8 | 7 |
| holdout | 0 | 0 | 0 | 2 | 1 | 1 | 2 | 0 | 0 | 0 |
| holdout_over | 0 | 10 | 5 | 5 | 10 | 4 | 6 | 7 | 10 | 7 |
| hurt_sat | 4 | 2 | 2 | 3 | 5 | 8 | 3 | 2 | 3 | 2 |
| identity | 12 | 28 | 24 | 28 | 30 | 28 | 31 | 28 | 31 | 31 |
| injury | 842 | 811 | 792 | 816 | 776 | 804 | 841 | 820 | 752 | 783 |
| injury_aggravated | 29 | 16 | 17 | 24 | 27 | 13 | 28 | 25 | 20 | 21 |
| injury_nagging | 12 | 6 | 8 | 7 | 17 | 11 | 10 | 10 | 8 | 3 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| joint_practice | 11 | 12 | 12 | 10 | 8 | 6 | 10 | 7 | 8 | 11 |
| june1_tender | 0 | 0 | 0 | 3 | 4 | 0 | 2 | 0 | 1 | 1 |
| knock | 467 | 494 | 471 | 500 | 498 | 506 | 507 | 487 | 471 | 497 |
| league_incident | 32 | 32 | 34 | 31 | 24 | 21 | 31 | 20 | 25 | 41 |
| league_ruling | 32 | 32 | 34 | 31 | 24 | 21 | 31 | 20 | 25 | 41 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| mentor | 305 | 241 | 222 | 232 | 189 | 216 | 237 | 212 | 235 | 206 |
| mentor_flag | 5 | 6 | 8 | 5 | 5 | 2 | 5 | 8 | 9 | 7 |
| minicamp_absence | 0 | 0 | 0 | 3 | 3 | 1 | 2 | 0 | 0 | 0 |
| negotiation | 67 | 101 | 177 | 346 | 368 | 393 | 407 | 424 | 384 | 388 |
| offer_sheet | 0 | 1 | 0 | 1 | 1 | 3 | 1 | 0 | 1 | 1 |
| offer_sheet_matched | 0 | 1 | 0 | 1 | 1 | 3 | 1 | 0 | 1 | 0 |
| out_of_shape | 81 | 69 | 71 | 86 | 85 | 82 | 87 | 95 | 89 | 83 |
| owner_meeting | 12 | 21 | 24 | 22 | 19 | 21 | 25 | 19 | 16 | 16 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 31 | 26 | 34 | 30 | 27 | 32 | 31 | 29 | 25 |
| pick_traded | 230 | 202 | 204 | 262 | 200 | 226 | 228 | 197 | 245 | 176 |
| players_meeting | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 |
| poach | 36 | 25 | 16 | 23 | 20 | 15 | 20 | 17 | 17 | 18 |
| poach_offer | 77 | 48 | 31 | 41 | 41 | 38 | 40 | 40 | 40 | 42 |
| poach_refused | 38 | 19 | 15 | 18 | 21 | 23 | 20 | 23 | 23 | 24 |
| position_change | 0 | 4 | 2 | 2 | 2 | 0 | 1 | 2 | 3 | 5 |
| potential_loss | 45 | 43 | 60 | 43 | 54 | 55 | 59 | 52 | 47 | 52 |
| practice_fight | 24 | 88 | 108 | 117 | 111 | 92 | 140 | 86 | 94 | 108 |
| practice_injury | 70 | 86 | 85 | 84 | 93 | 90 | 78 | 80 | 83 | 97 |
| practice_injury_knock | 53 | 58 | 51 | 50 | 61 | 53 | 59 | 54 | 48 | 60 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promise | 117 | 182 | 297 | 515 | 581 | 602 | 618 | 619 | 571 | 588 |
| promise_broken | 0 | 2 | 2 | 2 | 1 | 4 | 1 | 3 | 4 | 3 |
| promise_broken_met | 0 | 1 | 1 | 1 | 0 | 3 | 1 | 2 | 1 | 0 |
| promise_kept | 76 | 110 | 198 | 375 | 407 | 432 | 439 | 458 | 419 | 420 |
| promise_met | 11 | 11 | 19 | 30 | 42 | 40 | 31 | 33 | 34 | 30 |
| promise_missed | 9 | 25 | 23 | 47 | 58 | 42 | 47 | 56 | 42 | 42 |
| promise_void | 32 | 41 | 73 | 90 | 109 | 118 | 132 | 99 | 108 | 120 |
| promote | 146 | 112 | 138 | 140 | 129 | 131 | 133 | 132 | 141 | 124 |
| protect | 156 | 132 | 154 | 162 | 95 | 122 | 233 | 119 | 90 | 107 |
| ps_promoted | 31 | 18 | 12 | 14 | 16 | 19 | 16 | 17 | 17 | 18 |
| ps_raise | 7 | 1 | 3 | 4 | 5 | 4 | 4 | 6 | 6 | 6 |
| release | 528 | 330 | 334 | 322 | 334 | 389 | 365 | 361 | 416 | 354 |
| release_ps | 184 | 249 | 252 | 238 | 240 | 242 | 245 | 258 | 251 | 276 |
| report_caught | 12 | 4 | 9 | 12 | 16 | 14 | 9 | 13 | 10 | 20 |
| report_reaction | 99 | 96 | 111 | 103 | 73 | 94 | 86 | 80 | 83 | 101 |
| reputation | 20 | 71 | 54 | 33 | 15 | 17 | 19 | 16 | 20 | 13 |
| reserve_did_not_report | 0 | 0 | 0 | 2 | 1 | 1 | 2 | 0 | 0 | 0 |
| reserve_injured_reserve | 272 | 268 | 266 | 270 | 264 | 249 | 288 | 279 | 251 | 276 |
| reserve_nfi | 7 | 3 | 10 | 6 | 2 | 11 | 6 | 9 | 8 | 13 |
| restructure | 16 | 15 | 6 | 9 | 7 | 31 | 24 | 76 | 40 | 33 |
| retire | 44 | 135 | 146 | 137 | 108 | 112 | 138 | 128 | 169 | 169 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 6 | 5 | 7 | 12 | 2 | 7 | 9 | 6 | 9 |
| role_voided | 0 | 1 | 0 | 3 | 4 | 4 | 4 | 2 | 3 | 1 |
| rookie_holdout | 0 | 1 | 0 | 1 | 0 | 0 | 1 | 0 | 2 | 0 |
| room_extension | 0 | 1 | 2 | 11 | 2 | 8 | 2 | 2 | 4 | 2 |
| schemes_set | 0 | 1 | 7 | 2 | 4 | 3 | 2 | 2 | 7 | 5 |
| scuffle | 0 | 3 | 2 | 3 | 1 | 2 | 0 | 8 | 0 | 5 |
| sign | 199 | 955 | 1075 | 1036 | 1090 | 1056 | 1209 | 1134 | 1105 | 1149 |
| sign_ps | 516 | 519 | 526 | 530 | 523 | 524 | 523 | 533 | 539 | 539 |
| stash_returned | 76 | 92 | 97 | 103 | 91 | 86 | 81 | 104 | 96 | 73 |
| tag | 256 | 225 | 221 | 212 | 225 | 216 | 213 | 217 | 219 | 212 |
| tag_exclusive | 0 | 2 | 1 | 2 | 2 | 3 | 3 | 3 | 1 | 3 |
| tag_extension | 0 | 15 | 12 | 7 | 9 | 4 | 1 | 6 | 2 | 7 |
| tag_franchise | 0 | 22 | 20 | 15 | 18 | 11 | 14 | 17 | 14 | 32 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| talk | 878 | 1052 | 940 | 1170 | 1205 | 1192 | 1212 | 1208 | 1145 | 1192 |
| talk_offered | 878 | 1052 | 940 | 1170 | 1205 | 1192 | 1212 | 1208 | 1145 | 1192 |
| talks_walked | 19 | 27 | 40 | 105 | 113 | 113 | 104 | 93 | 59 | 83 |
| team_bonding | 32 | 14 | 4 | 10 | 9 | 14 | 10 | 15 | 15 | 11 |
| team_meeting | 132 | 136 | 122 | 114 | 125 | 126 | 120 | 124 | 118 | 129 |
| tender | 0 | 184 | 197 | 197 | 303 | 283 | 268 | 298 | 285 | 536 |
| three_team_trade | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 1 |
| trade | 97 | 72 | 59 | 63 | 65 | 56 | 77 | 69 | 94 | 66 |
| trade_acquire | 173 | 122 | 111 | 114 | 121 | 105 | 140 | 110 | 155 | 120 |
| trade_request | 9 | 10 | 5 | 4 | 7 | 4 | 6 | 7 | 6 | 3 |
| trade_request_public | 2 | 2 | 2 | 0 | 1 | 0 | 2 | 4 | 0 | 2 |
| trade_request_withdrawn | 3 | 8 | 5 | 4 | 4 | 5 | 4 | 7 | 5 | 4 |
| tryout | 1279 | 1273 | 1305 | 1277 | 1242 | 1258 | 1306 | 1258 | 1236 | 1302 |
| tryouts | 449 | 448 | 453 | 450 | 444 | 440 | 454 | 452 | 447 | 454 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 201 | 185 | 188 | 177 | 181 | 167 | 171 | 182 | 170 |
| verbal_agreement | 0 | 7 | 12 | 6 | 4 | 8 | 10 | 4 | 1 | 16 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 124 | 119 | 101 | 125 | 101 | 90 | 75 | 58 | 91 |
| visit_declined | 9 | 38 | 31 | 35 | 32 | 27 | 18 | 9 | 11 | 11 |
| waive | 972 | 1195 | 1403 | 1402 | 1442 | 1421 | 1538 | 1476 | 1433 | 1504 |
| window_expired | 2 | 0 | 1 | 3 | 3 | 2 | 3 | 2 | 2 | 4 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 60 | 0 (0) | 4 | 0 | 6 |
| Boston Freedom | 62 | 0 (0) | 1 | 0 | 5 |
| Philadelphia Founders | 59 | 0 (0) | 6 | 0 | 5 |
| Toronto Voyageurs | 57 | 0 (0) | 4 | 0 | 7 |
| DC Statesmen | 60 | 0 (0) | 4 | 0 | 6 |
| Baltimore Harbormasters | 58 | 0 (0) | 3 | 0 | 6 |
| Pittsburgh Forge | 59 | 0 (0) | 5 | 0 | 4 |
| Cleveland Iron | 57 | 0 (0) | 3 | 0 | 2 |
| Miami Sol | 58 | 0 (0) | 6 | 0 | 5 |
| Atlanta Firebirds | 59 | 0 (0) | 7 | 0 | 2 |
| Carolina Charm | 60 | 0 (0) | 3 | 0 | 7 |
| Nashville Troubadours | 58 | 0 (0) | 1 | 0 | 2 |
| London Swans | 56 | 0 (0) | 5 | 0 | 4 |
| Munich Monks | 58 | 0 (0) | 6 | 0 | 8 |
| Paris Lumière | 56 | 0 (0) | 8 | 0 | 5 |
| Madrid Imperials | 57 | 0 (0) | 5 | 0 | 6 |
| Chicago Blizzard | 60 | 0 (0) | 1 | 1 | 6 |
| Detroit Chrome | 56 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 58 | 0 (0) | 6 | 0 | 7 |
| Cincinnati Monarchs | 59 | 0 (0) | 6 | 0 | 2 |
| Kansas City Twisters | 57 | 0 (0) | 4 | 0 | 4 |
| St. Louis Archers | 60 | 0 (0) | 2 | 0 | 3 |
| Denver Prospectors | 61 | 0 (0) | 5 | 0 | 5 |
| Las Vegas Neon | 58 | 0 (0) | 3 | 0 | 4 |
| Dallas Wranglers | 58 | 0 (0) | 5 | 0 | 5 |
| Houston Slicks | 60 | 0 (0) | 2 | 1 | 5 |
| New Orleans Bayou | 57 | 0 (0) | 4 | 0 | 4 |
| Mexico City Quetzales | 58 | 0 (0) | 4 | 0 | 3 |
| Los Angeles Comets | 59 | 0 (0) | 7 | 0 | 3 |
| Bay Area Fog | 58 | 0 (0) | 2 | 0 | 5 |
| Seattle Evergreens | 59 | 0 (0) | 4 | 0 | 5 |
| Vancouver Orcas | 55 | 0 (0) | 6 | 0 | 0 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Eli Chesterwell | re-sign: worth his ask ($29.5M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Hayden McLaughlin | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Lawrence Ruthurst | re-sign: worth his ask ($35.1M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Trelon Fairland | re-sign: worth his ask ($17.8M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmar Greenburn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Kenjuan Holworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Zavier Warridge | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Marvon Darstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mateo Goldberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Dale Darard | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Kamari Burridge | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayjuan Branfield | re-sign: worth his ask ($5.5M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | LaVin Foxley | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Cooper Warward | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shamar Barkstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Rex Rutings | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darmarcus Redcott | re-sign: worth his ask ($9.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tevita Dalbrook | re-sign: worth his ask ($7.2M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Nate Reynolds | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Quinton Ridgestone | re-sign: worth his ask ($19.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Treron Broussard | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Fletcher Greyer | re-sign: worth his ask ($21.3M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | LaRick Gladby | re-sign: worth his ask ($9.1M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Marmar Rockhurst | re-sign: worth his ask ($24.5M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Xavier Chesterard | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Vashon Caldcombe | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | Tremari Selard | Extension: adds 2 years; new money $71.3M ($23.9M signing bonus) ($35.6M a year) |
| Mar 9 2037 | extension | Eli Chesterwell | Extension: adds 3 years; new money $85.3M ($28.7M signing bonus) ($28.4M a year) |
| Mar 9 2037 | extension | Jayjuan Branfield | Extension: adds 3 years; new money $17.8M ($0.9M signing bonus) ($5.9M a year) |
| Mar 9 2037 | talks_walked | Tevita Dalbrook | 3 lowballs |
| Mar 9 2037 | extension | Marmar Rockhurst | Extension: adds 2 years; new money $49.0M ($11.8M signing bonus) ($24.5M a year) |
| Mar 9 2037 | tender | Nate Reynolds | right_of_first_refusal: $6897K |
| Mar 9 2037 | tender | Shamar Barkstone | original_round: $7143K |
| Mar 9 2037 | tender | Zavier Warridge | erfa: $2270K |
| Mar 9 2037 | tender | Kamari Burridge | erfa: $2145K |
| Mar 9 2037 | tender | Kenjuan Holworth | erfa: $2020K |
| Mar 9 2037 | tender | Dale Darard | erfa: $2020K |
| Mar 9 2037 | tender | Rex Rutings | erfa: $1890K |
| Mar 9 2037 | tender | Marvon Darstone | erfa: $2020K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $2020K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
