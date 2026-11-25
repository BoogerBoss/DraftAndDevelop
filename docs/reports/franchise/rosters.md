# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 146 | 133 | 134 | 132 | 119 | 139 | 146 | 143 | 128 | 147 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 290 | 273 | 287 | 273 | 264 | 301 | 312 | 287 | 264 | 312 |
| blocking_claim | 3 | 8 | 3 | 21 | 0 | 1 | 17 | 0 | 4 | 1 |
| brawl | 0 | 2 | 0 | 2 | 0 | 0 | 0 | 2 | 0 | 2 |
| break_extreme | 3 | 1 | 7 | 5 | 6 | 6 | 7 | 6 | 2 | 7 |
| break_major | 54 | 61 | 46 | 57 | 64 | 75 | 63 | 55 | 61 | 59 |
| break_minor | 140 | 183 | 168 | 156 | 171 | 176 | 168 | 169 | 182 | 180 |
| camp_injury | 30 | 36 | 38 | 34 | 25 | 31 | 32 | 35 | 30 | 45 |
| camp_injury_knock | 17 | 15 | 21 | 17 | 19 | 12 | 13 | 23 | 17 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| cause_answered | 13 | 2 | 1 | 7 | 6 | 13 | 15 | 19 | 11 | 10 |
| cause_rallying | 190 | 172 | 125 | 158 | 166 | 163 | 179 | 180 | 160 | 168 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 138 | 170 | 216 | 236 | 220 | 212 | 281 | 255 | 270 | 274 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 826 | 993 | 1247 | 1216 | 1205 | 1238 | 1277 | 1237 | 1211 | 1247 |
| college_injury | 7 | 3 | 11 | 5 | 3 | 12 | 5 | 10 | 7 | 10 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 14 | 19 | 20 | 18 | 22 | 19 | 18 | 17 | 17 |
| conduct_fine | 125 | 146 | 156 | 137 | 134 | 141 | 125 | 136 | 139 | 138 |
| contract_expired | 0 | 377 | 411 | 374 | 403 | 444 | 445 | 439 | 438 | 374 |
| core_extension | 7 | 10 | 6 | 18 | 15 | 7 | 7 | 1 | 3 | 9 |
| designated_to_return | 142 | 130 | 128 | 132 | 121 | 133 | 144 | 137 | 126 | 142 |
| direction | 56 | 14 | 19 | 18 | 14 | 12 | 18 | 17 | 13 | 14 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 26 | 29 | 37 | 29 | 38 | 35 | 30 | 32 | 30 |
| duty | 637 | 290 | 290 | 291 | 292 | 292 | 292 | 296 | 294 | 296 |
| elevate | 156 | 200 | 190 | 176 | 139 | 168 | 154 | 162 | 140 | 169 |
| escalator | 0 | 0 | 0 | 1 | 2 | 0 | 0 | 1 | 0 | 3 |
| escalator_earned | 0 | 0 | 4 | 6 | 11 | 13 | 14 | 14 | 10 | 11 |
| exit_interview | 76 | 89 | 97 | 94 | 97 | 98 | 98 | 93 | 88 | 95 |
| expiring_decision | 0 | 648 | 702 | 637 | 761 | 756 | 789 | 778 | 779 | 1411 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 47 | 200 | 224 | 211 | 215 | 231 | 241 | 228 | 263 | 314 |
| facility_order | 0 | 22 | 18 | 21 | 19 | 25 | 27 | 26 | 22 | 24 |
| facility_ready | 0 | 22 | 18 | 21 | 19 | 25 | 27 | 26 | 22 | 24 |
| fight_leak | 0 | 3 | 6 | 6 | 4 | 3 | 0 | 0 | 4 | 2 |
| flagrant_fine | 132 | 120 | 113 | 142 | 129 | 131 | 112 | 101 | 132 | 136 |
| front_load | 60 | 116 | 153 | 192 | 136 | 122 | 128 | 129 | 147 | 167 |
| futures | 143 | 178 | 192 | 201 | 174 | 199 | 167 | 148 | 178 | 177 |
| gm_fired | 2 | 7 | 3 | 6 | 7 | 7 | 4 | 6 | 6 | 3 |
| good_event | 64 | 70 | 100 | 95 | 86 | 89 | 118 | 96 | 93 | 103 |
| hc_fired | 0 | 1 | 3 | 2 | 5 | 2 | 3 | 4 | 5 | 2 |
| hold_in | 0 | 7 | 3 | 3 | 5 | 2 | 4 | 9 | 8 | 7 |
| holdout | 0 | 0 | 0 | 1 | 1 | 0 | 1 | 0 | 1 | 0 |
| holdout_over | 0 | 8 | 3 | 5 | 6 | 2 | 6 | 10 | 10 | 7 |
| hurt_sat | 4 | 3 | 2 | 4 | 1 | 4 | 2 | 1 | 2 | 1 |
| identity | 12 | 21 | 21 | 25 | 27 | 29 | 28 | 31 | 30 | 31 |
| injury | 844 | 804 | 798 | 828 | 777 | 802 | 860 | 825 | 740 | 791 |
| injury_aggravated | 20 | 20 | 18 | 20 | 24 | 17 | 27 | 17 | 20 | 26 |
| injury_nagging | 9 | 17 | 8 | 11 | 10 | 5 | 6 | 7 | 13 | 5 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 11 | 8 | 9 | 4 | 9 | 7 | 9 | 9 |
| june1_tender | 0 | 0 | 1 | 0 | 4 | 2 | 3 | 4 | 4 | 0 |
| knock | 465 | 507 | 479 | 492 | 502 | 500 | 491 | 473 | 486 | 489 |
| league_incident | 30 | 30 | 29 | 23 | 22 | 25 | 26 | 23 | 28 | 40 |
| league_ruling | 30 | 30 | 29 | 23 | 22 | 25 | 26 | 23 | 28 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| mentor | 317 | 247 | 226 | 244 | 198 | 246 | 242 | 223 | 231 | 258 |
| mentor_flag | 13 | 15 | 19 | 14 | 10 | 18 | 10 | 17 | 16 | 15 |
| minicamp_absence | 0 | 0 | 0 | 2 | 1 | 0 | 1 | 1 | 1 | 0 |
| negotiation | 68 | 110 | 186 | 332 | 327 | 386 | 391 | 411 | 397 | 389 |
| offer_sheet | 0 | 0 | 1 | 2 | 2 | 0 | 0 | 1 | 0 | 0 |
| offer_sheet_matched | 0 | 0 | 1 | 2 | 1 | 1 | 0 | 1 | 0 | 0 |
| out_of_shape | 81 | 79 | 77 | 79 | 101 | 77 | 76 | 92 | 100 | 76 |
| owner_meeting | 12 | 22 | 20 | 20 | 20 | 13 | 16 | 23 | 22 | 17 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 30 | 29 | 32 | 30 | 24 | 29 | 29 | 28 | 29 |
| pick_traded | 225 | 175 | 208 | 225 | 178 | 224 | 224 | 220 | 263 | 189 |
| players_meeting | 0 | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 |
| poach | 32 | 16 | 24 | 26 | 21 | 20 | 17 | 20 | 15 | 21 |
| poach_offer | 77 | 38 | 51 | 43 | 39 | 44 | 32 | 49 | 35 | 51 |
| poach_refused | 44 | 20 | 26 | 17 | 18 | 24 | 15 | 27 | 20 | 25 |
| position_change | 0 | 4 | 3 | 3 | 3 | 0 | 1 | 2 | 3 | 2 |
| potential_loss | 47 | 56 | 65 | 49 | 58 | 67 | 51 | 53 | 46 | 60 |
| practice_fight | 24 | 71 | 115 | 128 | 108 | 94 | 114 | 76 | 80 | 97 |
| practice_injury | 75 | 74 | 88 | 101 | 77 | 100 | 67 | 75 | 77 | 92 |
| practice_injury_knock | 51 | 45 | 45 | 54 | 49 | 68 | 59 | 55 | 49 | 55 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promise | 133 | 214 | 372 | 521 | 505 | 624 | 628 | 687 | 610 | 617 |
| promise_broken | 0 | 1 | 0 | 2 | 0 | 0 | 3 | 2 | 1 | 2 |
| promise_broken_met | 3 | 1 | 4 | 2 | 2 | 3 | 4 | 5 | 3 | 3 |
| promise_kept | 78 | 125 | 217 | 366 | 350 | 416 | 421 | 454 | 434 | 431 |
| promise_met | 13 | 17 | 35 | 34 | 20 | 29 | 33 | 43 | 35 | 38 |
| promise_missed | 18 | 32 | 42 | 48 | 45 | 75 | 60 | 76 | 58 | 71 |
| promise_partly_broken | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| promise_void | 34 | 52 | 105 | 102 | 107 | 133 | 135 | 153 | 107 | 121 |
| promote | 148 | 136 | 137 | 134 | 137 | 118 | 137 | 135 | 125 | 150 |
| protect | 203 | 199 | 90 | 214 | 129 | 112 | 152 | 96 | 101 | 167 |
| ps_promoted | 33 | 11 | 22 | 11 | 13 | 22 | 13 | 21 | 17 | 22 |
| ps_raise | 11 | 9 | 4 | 6 | 5 | 2 | 2 | 6 | 3 | 3 |
| public_statement | 12 | 1 | 0 | 1 | 2 | 3 | 1 | 6 | 4 | 6 |
| release | 531 | 344 | 384 | 363 | 403 | 335 | 344 | 391 | 360 | 367 |
| release_ps | 215 | 242 | 216 | 216 | 238 | 233 | 279 | 270 | 278 | 234 |
| report_caught | 10 | 10 | 18 | 11 | 17 | 9 | 12 | 11 | 12 | 16 |
| report_reaction | 103 | 88 | 106 | 107 | 86 | 89 | 91 | 86 | 82 | 98 |
| reputation | 18 | 69 | 56 | 17 | 24 | 23 | 21 | 24 | 16 | 22 |
| reserve_did_not_report | 0 | 0 | 0 | 1 | 1 | 0 | 1 | 0 | 1 | 0 |
| reserve_injured_reserve | 267 | 269 | 271 | 264 | 265 | 282 | 295 | 279 | 246 | 289 |
| reserve_nfi | 7 | 3 | 11 | 5 | 3 | 12 | 5 | 10 | 7 | 10 |
| restructure | 15 | 12 | 7 | 12 | 13 | 10 | 42 | 37 | 48 | 42 |
| retire | 39 | 136 | 151 | 138 | 103 | 134 | 141 | 147 | 163 | 170 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 4 | 6 | 7 | 9 | 10 | 11 | 13 | 11 | 11 |
| role_voided | 0 | 2 | 1 | 3 | 1 | 3 | 0 | 3 | 3 | 3 |
| rookie_holdout | 0 | 1 | 0 | 1 | 0 | 0 | 1 | 1 | 1 | 0 |
| room_extension | 0 | 0 | 5 | 12 | 1 | 3 | 4 | 8 | 3 | 4 |
| schemes_set | 0 | 1 | 3 | 2 | 5 | 2 | 3 | 4 | 5 | 2 |
| scuffle | 0 | 7 | 2 | 0 | 0 | 0 | 2 | 0 | 4 | 1 |
| sign | 184 | 950 | 1166 | 1063 | 1122 | 1175 | 1189 | 1204 | 1159 | 1143 |
| sign_ps | 516 | 520 | 526 | 528 | 524 | 528 | 530 | 532 | 537 | 534 |
| stash_returned | 76 | 92 | 76 | 93 | 91 | 101 | 86 | 104 | 80 | 89 |
| tag | 253 | 226 | 222 | 221 | 217 | 215 | 225 | 220 | 220 | 225 |
| tag_exclusive | 0 | 2 | 2 | 2 | 2 | 2 | 2 | 3 | 2 | 4 |
| tag_extension | 0 | 15 | 14 | 5 | 5 | 8 | 4 | 2 | 6 | 5 |
| tag_franchise | 0 | 21 | 19 | 11 | 16 | 12 | 9 | 14 | 16 | 29 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 |
| talk | 985 | 1154 | 1135 | 1341 | 1201 | 1284 | 1323 | 1382 | 1276 | 1336 |
| talk_offered | 901 | 1047 | 1027 | 1249 | 1107 | 1188 | 1228 | 1291 | 1174 | 1223 |
| talks_walked | 19 | 34 | 46 | 90 | 94 | 112 | 88 | 90 | 78 | 90 |
| team_bonding | 32 | 12 | 6 | 14 | 11 | 12 | 10 | 17 | 14 | 17 |
| team_meeting | 127 | 137 | 115 | 103 | 135 | 134 | 103 | 132 | 108 | 119 |
| tender | 0 | 161 | 187 | 216 | 284 | 251 | 279 | 298 | 287 | 539 |
| three_team_trade | 3 | 3 | 3 | 1 | 1 | 1 | 3 | 3 | 3 | 1 |
| trade | 95 | 58 | 62 | 54 | 61 | 64 | 76 | 82 | 103 | 67 |
| trade_acquire | 169 | 105 | 122 | 91 | 110 | 109 | 136 | 142 | 178 | 112 |
| trade_demand | 1 | 0 | 6 | 2 | 1 | 0 | 3 | 4 | 2 | 2 |
| trade_request | 20 | 24 | 18 | 19 | 21 | 34 | 25 | 21 | 28 | 28 |
| trade_request_public | 1 | 2 | 3 | 0 | 0 | 1 | 1 | 1 | 2 | 2 |
| trade_request_withdrawn | 15 | 22 | 17 | 19 | 23 | 30 | 27 | 25 | 27 | 27 |
| tryout | 1264 | 1265 | 1330 | 1291 | 1222 | 1275 | 1313 | 1246 | 1202 | 1255 |
| tryouts | 446 | 445 | 464 | 455 | 441 | 449 | 453 | 437 | 443 | 451 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 203 | 186 | 180 | 184 | 165 | 168 | 181 | 182 | 172 |
| verbal_agreement | 0 | 9 | 11 | 7 | 7 | 11 | 4 | 5 | 5 | 12 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| visit | 18 | 121 | 104 | 94 | 119 | 99 | 66 | 51 | 65 | 66 |
| visit_declined | 9 | 50 | 14 | 14 | 28 | 16 | 19 | 14 | 12 | 10 |
| waive | 964 | 1163 | 1463 | 1452 | 1425 | 1450 | 1558 | 1492 | 1481 | 1521 |
| window_expired | 2 | 0 | 3 | 3 | 5 | 2 | 3 | 3 | 2 | 3 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 57 | 0 (0) | 2 | 0 | 7 |
| Boston Freedom | 59 | 0 (0) | 2 | 1 | 4 |
| Philadelphia Founders | 59 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 55 | 0 (0) | 8 | 0 | 4 |
| DC Statesmen | 59 | 0 (0) | 4 | 0 | 0 |
| Baltimore Harbormasters | 60 | 0 (0) | 5 | 0 | 5 |
| Pittsburgh Forge | 60 | 0 (0) | 4 | 0 | 3 |
| Cleveland Iron | 60 | 0 (0) | 5 | 0 | 3 |
| Miami Sol | 58 | 0 (0) | 6 | 0 | 6 |
| Atlanta Firebirds | 59 | 0 (0) | 5 | 0 | 1 |
| Carolina Charm | 56 | 0 (0) | 6 | 0 | 8 |
| Nashville Troubadours | 58 | 0 (0) | 5 | 0 | 4 |
| London Swans | 58 | 0 (0) | 8 | 0 | 3 |
| Munich Monks | 62 | 0 (0) | 3 | 0 | 8 |
| Paris Lumière | 60 | 0 (0) | 9 | 0 | 6 |
| Madrid Imperials | 57 | 0 (0) | 5 | 0 | 8 |
| Chicago Blizzard | 60 | 0 (0) | 1 | 1 | 7 |
| Detroit Chrome | 59 | 0 (0) | 4 | 0 | 2 |
| Minneapolis Pines | 59 | 0 (0) | 5 | 0 | 5 |
| Cincinnati Monarchs | 57 | 0 (0) | 10 | 0 | 1 |
| Kansas City Twisters | 58 | 0 (0) | 4 | 0 | 6 |
| St. Louis Archers | 55 | 0 (0) | 3 | 0 | 5 |
| Denver Prospectors | 59 | 0 (0) | 2 | 0 | 3 |
| Las Vegas Neon | 58 | 0 (0) | 5 | 0 | 5 |
| Dallas Wranglers | 57 | 0 (0) | 6 | 0 | 4 |
| Houston Slicks | 60 | 0 (0) | 3 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 3 |
| Mexico City Quetzales | 57 | 0 (0) | 4 | 0 | 4 |
| Los Angeles Comets | 60 | 0 (0) | 5 | 0 | 4 |
| Bay Area Fog | 57 | 0 (0) | 5 | 0 | 6 |
| Seattle Evergreens | 60 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 57 | 0 (0) | 6 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 22 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 24 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 3 2037 | tag_franchise | DeVin Thornstone | $91.7M for 2037 |
| Mar 8 2037 | expiring_decision | Ryan Ellworth | re-sign: worth his ask ($46.2M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mack Eastburn | re-sign: worth his ask ($46.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jaron Ramcombe | re-sign: worth his ask ($3.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Damarion Presell | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Danny Norstone | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Rodrigo Quintanilla | re-sign: worth his ask ($16.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Donovan Benwick | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Daonte Stockburn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Derek Kennedy | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Raandre Southburn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | re-sign: worth his ask ($18.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kemarcus Barkworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Caleb Thornwin | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | LaVin Fenberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Marandre Saxridge | re-sign: worth his ask ($6.3M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mario Gladlow | re-sign: worth his ask ($14.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jahmal Boyer | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Fabian Birchworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Bruce Ralwin | re-sign: worth his ask ($10.4M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Bruno Fairstone | re-sign: worth his ask ($4.5M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Leonard Prescombe | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmarcus Baker | re-sign: worth his ask ($4.9M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | DaShawn Atkins | re-sign: worth his ask ($6.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Parker Harmore | re-sign: worth his ask ($15.4M a year for 2) over the next four seasons |
| Mar 9 2037 | extension | Ryan Ellworth | Extension: adds 5 years; new money $284.9M ($53.8M signing bonus) ($57.0M a year) |
| Mar 9 2037 | extension | Mack Eastburn | Extension: adds 3 years; new money $173.6M ($58.3M signing bonus) ($57.9M a year) |
| Mar 9 2037 | talks_walked | Jaron Ramcombe | 1 lowballs |
| Mar 9 2037 | extension | Rodrigo Quintanilla | Extension: adds 3 years; new money $47.5M ($9.0M signing bonus) ($15.8M a year) |
| Mar 9 2037 | extension | Shanvaun Wilkins | Extension: adds 4 years; new money $71.8M ($6.4M signing bonus) ($17.9M a year) |
| Mar 9 2037 | extension | Bruce Ralwin | Extension: adds 4 years; new money $40.0M ($3.6M signing bonus) ($10.0M a year) |
| Mar 9 2037 | extension | Darmarcus Baker | Extension: adds 4 years; new money $19.8M ($1.0M signing bonus) ($4.9M a year) |
| Mar 9 2037 | tender | Fabian Birchworth | first_round: $15719K |
| Mar 9 2037 | tender | Damarion Presell | first_round: $15719K |
| Mar 9 2037 | tender | Caleb Thornwin | erfa: $1885K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15719K |
| Mar 9 2037 | tender | LaVin Fenberg | erfa: $2010K |
| Mar 9 2037 | tender | Jahmal Boyer | erfa: $2010K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
