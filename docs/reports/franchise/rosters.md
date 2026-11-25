# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 146 | 128 | 150 | 137 | 108 | 139 | 154 | 155 | 134 | 131 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 290 | 284 | 286 | 265 | 263 | 302 | 317 | 308 | 272 | 296 |
| blocking_claim | 3 | 0 | 11 | 2 | 3 | 12 | 2 | 0 | 1 | 1 |
| brawl | 0 | 2 | 0 | 4 | 0 | 0 | 2 | 0 | 0 | 0 |
| break_extreme | 3 | 5 | 3 | 5 | 9 | 4 | 8 | 7 | 6 | 8 |
| break_major | 54 | 66 | 43 | 76 | 63 | 63 | 54 | 71 | 66 | 66 |
| break_minor | 140 | 168 | 177 | 192 | 167 | 177 | 198 | 200 | 193 | 169 |
| camp_injury | 30 | 34 | 37 | 35 | 25 | 32 | 29 | 35 | 30 | 47 |
| camp_injury_knock | 17 | 17 | 22 | 16 | 19 | 11 | 16 | 23 | 17 | 22 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 |
| cause_answered | 13 | 3 | 3 | 2 | 4 | 10 | 19 | 12 | 16 | 15 |
| cause_rallying | 190 | 171 | 130 | 159 | 175 | 194 | 180 | 174 | 182 | 184 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 138 | 158 | 201 | 216 | 235 | 282 | 223 | 247 | 230 | 273 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 826 | 1014 | 1231 | 1241 | 1182 | 1275 | 1248 | 1217 | 1243 | 1295 |
| college_injury | 7 | 3 | 10 | 7 | 2 | 11 | 7 | 12 | 8 | 10 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 5 | 12 | 17 | 24 | 22 | 18 | 12 | 21 | 13 | 19 |
| conduct_fine | 125 | 138 | 161 | 135 | 123 | 137 | 141 | 156 | 148 | 147 |
| contract_expired | 0 | 377 | 410 | 360 | 383 | 407 | 451 | 422 | 427 | 409 |
| core_extension | 7 | 8 | 8 | 16 | 15 | 5 | 7 | 4 | 6 | 8 |
| designated_to_return | 142 | 126 | 141 | 136 | 108 | 134 | 152 | 145 | 130 | 124 |
| direction | 56 | 18 | 12 | 11 | 10 | 15 | 9 | 10 | 12 | 16 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 25 | 32 | 36 | 24 | 43 | 28 | 32 | 30 | 30 |
| duty | 637 | 290 | 290 | 295 | 291 | 292 | 290 | 290 | 292 | 292 |
| elevate | 156 | 198 | 171 | 173 | 206 | 165 | 168 | 161 | 141 | 183 |
| escalator | 0 | 0 | 0 | 4 | 3 | 0 | 0 | 0 | 0 | 0 |
| escalator_earned | 0 | 0 | 4 | 7 | 15 | 18 | 13 | 17 | 11 | 9 |
| exit_interview | 76 | 94 | 98 | 95 | 89 | 104 | 98 | 99 | 91 | 102 |
| expiring_decision | 0 | 648 | 704 | 614 | 743 | 730 | 778 | 765 | 766 | 1466 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 47 | 198 | 233 | 202 | 214 | 213 | 236 | 224 | 236 | 321 |
| facility_order | 0 | 22 | 18 | 23 | 23 | 26 | 27 | 26 | 23 | 23 |
| facility_ready | 0 | 22 | 18 | 23 | 23 | 26 | 27 | 26 | 23 | 23 |
| fight_leak | 0 | 2 | 5 | 7 | 2 | 4 | 2 | 3 | 6 | 3 |
| flagrant_fine | 132 | 120 | 110 | 141 | 133 | 128 | 108 | 100 | 130 | 135 |
| front_load | 60 | 130 | 160 | 199 | 169 | 107 | 118 | 144 | 145 | 147 |
| futures | 143 | 158 | 169 | 185 | 218 | 195 | 170 | 178 | 212 | 146 |
| gm_fired | 3 | 5 | 5 | 8 | 6 | 4 | 6 | 5 | 7 | 5 |
| good_event | 64 | 68 | 102 | 89 | 89 | 86 | 100 | 98 | 102 | 86 |
| hc_fired | 0 | 1 | 3 | 5 | 4 | 1 | 3 | 2 | 3 | 3 |
| hold_in | 0 | 9 | 9 | 3 | 4 | 5 | 7 | 4 | 5 | 7 |
| holdout | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 10 | 10 | 5 | 4 | 5 | 8 | 4 | 6 | 7 |
| hurt_sat | 4 | 3 | 3 | 3 | 1 | 5 | 2 | 3 | 2 | 3 |
| identity | 12 | 22 | 25 | 26 | 24 | 28 | 24 | 31 | 32 | 31 |
| injury | 844 | 809 | 794 | 822 | 774 | 805 | 857 | 814 | 744 | 772 |
| injury_aggravated | 20 | 25 | 24 | 24 | 16 | 11 | 21 | 22 | 14 | 23 |
| injury_nagging | 9 | 15 | 13 | 16 | 7 | 7 | 6 | 13 | 7 | 4 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 11 | 10 | 7 | 3 | 10 | 7 | 10 | 7 |
| june1_tender | 0 | 0 | 0 | 3 | 2 | 1 | 6 | 0 | 1 | 0 |
| knock | 465 | 502 | 464 | 503 | 505 | 514 | 499 | 490 | 478 | 505 |
| league_incident | 30 | 28 | 26 | 32 | 25 | 23 | 34 | 18 | 23 | 40 |
| league_ruling | 30 | 28 | 26 | 32 | 25 | 23 | 34 | 18 | 23 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| mentor | 317 | 255 | 234 | 254 | 241 | 233 | 243 | 244 | 229 | 237 |
| mentor_flag | 13 | 19 | 16 | 7 | 14 | 19 | 18 | 13 | 11 | 14 |
| minicamp_absence | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 |
| negotiation | 68 | 118 | 215 | 321 | 285 | 384 | 390 | 379 | 361 | 406 |
| offer_sheet | 0 | 2 | 0 | 1 | 0 | 2 | 1 | 2 | 0 | 0 |
| offer_sheet_matched | 0 | 2 | 0 | 1 | 0 | 1 | 1 | 2 | 0 | 0 |
| out_of_shape | 81 | 80 | 80 | 76 | 92 | 77 | 91 | 101 | 104 | 83 |
| owner_meeting | 13 | 21 | 15 | 16 | 24 | 21 | 20 | 18 | 18 | 16 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 28 | 27 | 27 | 32 | 32 | 29 | 31 | 32 | 32 |
| pick_traded | 225 | 167 | 199 | 228 | 221 | 243 | 173 | 194 | 231 | 199 |
| players_meeting | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 |
| poach | 32 | 23 | 22 | 23 | 17 | 17 | 19 | 24 | 16 | 19 |
| poach_offer | 77 | 43 | 39 | 45 | 45 | 31 | 37 | 40 | 40 | 43 |
| poach_refused | 44 | 20 | 17 | 21 | 28 | 14 | 17 | 16 | 24 | 24 |
| position_change | 0 | 4 | 3 | 2 | 0 | 0 | 2 | 2 | 3 | 4 |
| potential_loss | 47 | 55 | 63 | 50 | 63 | 66 | 53 | 50 | 51 | 50 |
| practice_fight | 24 | 82 | 106 | 133 | 117 | 89 | 109 | 105 | 80 | 107 |
| practice_injury | 75 | 75 | 97 | 96 | 95 | 74 | 93 | 75 | 71 | 79 |
| practice_injury_knock | 51 | 56 | 49 | 43 | 41 | 48 | 60 | 60 | 58 | 48 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promise | 133 | 220 | 369 | 523 | 480 | 621 | 628 | 580 | 594 | 642 |
| promise_broken | 0 | 0 | 0 | 4 | 1 | 2 | 2 | 0 | 1 | 3 |
| promise_broken_met | 3 | 2 | 3 | 4 | 3 | 5 | 9 | 5 | 5 | 4 |
| promise_kept | 78 | 128 | 235 | 354 | 315 | 416 | 425 | 410 | 396 | 452 |
| promise_met | 13 | 16 | 21 | 39 | 35 | 36 | 41 | 35 | 44 | 49 |
| promise_missed | 18 | 35 | 51 | 64 | 54 | 55 | 62 | 54 | 47 | 53 |
| promise_void | 34 | 49 | 79 | 99 | 104 | 141 | 134 | 112 | 138 | 137 |
| promote | 148 | 145 | 144 | 130 | 120 | 143 | 142 | 143 | 132 | 114 |
| protect | 203 | 155 | 122 | 213 | 106 | 149 | 123 | 95 | 107 | 141 |
| ps_promoted | 33 | 15 | 14 | 14 | 23 | 13 | 14 | 15 | 23 | 19 |
| ps_raise | 11 | 5 | 3 | 7 | 5 | 1 | 3 | 1 | 1 | 5 |
| public_statement | 12 | 1 | 1 | 0 | 1 | 4 | 5 | 3 | 5 | 7 |
| release | 531 | 329 | 385 | 308 | 370 | 358 | 331 | 373 | 396 | 389 |
| release_ps | 215 | 232 | 244 | 250 | 217 | 237 | 261 | 237 | 230 | 299 |
| report_caught | 10 | 12 | 13 | 12 | 12 | 12 | 12 | 10 | 14 | 17 |
| report_reaction | 103 | 104 | 101 | 92 | 83 | 90 | 85 | 87 | 98 | 82 |
| reputation | 18 | 64 | 54 | 19 | 22 | 14 | 22 | 18 | 13 | 18 |
| reserve_did_not_report | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 267 | 271 | 275 | 258 | 242 | 276 | 295 | 292 | 254 | 254 |
| reserve_nfi | 7 | 3 | 10 | 7 | 2 | 11 | 7 | 12 | 7 | 10 |
| restructure | 15 | 17 | 13 | 9 | 6 | 17 | 14 | 34 | 7 | 13 |
| retire | 39 | 143 | 131 | 111 | 126 | 114 | 144 | 142 | 172 | 170 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 4 | 6 | 6 | 6 | 11 | 13 | 11 | 6 | 16 |
| role_voided | 0 | 0 | 4 | 3 | 1 | 3 | 0 | 4 | 3 | 2 |
| rookie_holdout | 0 | 1 | 0 | 1 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 2 | 5 | 8 | 5 | 2 | 2 | 5 | 1 | 6 |
| schemes_set | 0 | 1 | 3 | 5 | 4 | 1 | 3 | 2 | 3 | 3 |
| scuffle | 0 | 7 | 4 | 0 | 1 | 0 | 0 | 0 | 3 | 1 |
| sign | 184 | 943 | 1143 | 1035 | 1082 | 1138 | 1143 | 1157 | 1167 | 1232 |
| sign_ps | 516 | 522 | 526 | 525 | 525 | 531 | 529 | 539 | 541 | 541 |
| stash_returned | 76 | 87 | 78 | 98 | 89 | 90 | 91 | 100 | 94 | 86 |
| tag | 253 | 225 | 224 | 212 | 216 | 223 | 229 | 227 | 220 | 228 |
| tag_exclusive | 0 | 2 | 2 | 3 | 1 | 2 | 1 | 3 | 3 | 2 |
| tag_extension | 0 | 15 | 12 | 6 | 10 | 10 | 4 | 6 | 4 | 6 |
| tag_franchise | 0 | 21 | 20 | 12 | 18 | 16 | 17 | 15 | 14 | 36 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 |
| talk | 985 | 1161 | 1118 | 1333 | 1254 | 1316 | 1340 | 1351 | 1339 | 1347 |
| talk_offered | 901 | 1068 | 1020 | 1210 | 1153 | 1215 | 1211 | 1229 | 1234 | 1242 |
| talks_walked | 19 | 36 | 56 | 84 | 80 | 95 | 98 | 83 | 68 | 106 |
| team_bonding | 32 | 15 | 7 | 11 | 9 | 12 | 13 | 14 | 15 | 16 |
| team_meeting | 127 | 136 | 111 | 111 | 127 | 123 | 116 | 127 | 107 | 125 |
| tender | 0 | 161 | 189 | 201 | 288 | 272 | 262 | 298 | 290 | 526 |
| three_team_trade | 3 | 3 | 2 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| trade | 95 | 50 | 52 | 63 | 86 | 71 | 58 | 59 | 89 | 63 |
| trade_acquire | 169 | 89 | 94 | 108 | 161 | 130 | 108 | 104 | 163 | 115 |
| trade_demand | 1 | 2 | 2 | 1 | 3 | 0 | 2 | 2 | 2 | 2 |
| trade_request | 20 | 27 | 22 | 27 | 29 | 21 | 30 | 40 | 26 | 42 |
| trade_request_public | 1 | 1 | 1 | 0 | 2 | 1 | 0 | 5 | 1 | 3 |
| trade_request_withdrawn | 15 | 25 | 25 | 25 | 28 | 20 | 29 | 32 | 32 | 37 |
| tryout | 1264 | 1224 | 1295 | 1296 | 1287 | 1267 | 1306 | 1257 | 1222 | 1288 |
| tryouts | 446 | 431 | 456 | 454 | 454 | 443 | 452 | 444 | 451 | 451 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 206 | 181 | 175 | 176 | 179 | 185 | 175 | 186 | 179 |
| verbal_agreement | 0 | 9 | 8 | 8 | 7 | 8 | 8 | 4 | 5 | 18 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 2 |
| visit | 18 | 122 | 103 | 82 | 115 | 101 | 78 | 92 | 72 | 65 |
| visit_declined | 9 | 49 | 29 | 28 | 21 | 16 | 22 | 16 | 13 | 14 |
| waive | 964 | 1172 | 1432 | 1457 | 1417 | 1557 | 1471 | 1464 | 1473 | 1568 |
| window_expired | 2 | 1 | 0 | 3 | 2 | 3 | 4 | 1 | 0 | 3 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 57 | 0 (0) | 5 | 0 | 6 |
| Boston Freedom | 57 | 0 (0) | 3 | 0 | 2 |
| Philadelphia Founders | 57 | 0 (0) | 3 | 0 | 4 |
| Toronto Voyageurs | 59 | 0 (0) | 7 | 0 | 6 |
| DC Statesmen | 60 | 0 (0) | 4 | 0 | 2 |
| Baltimore Harbormasters | 59 | 0 (0) | 5 | 0 | 5 |
| Pittsburgh Forge | 56 | 0 (0) | 5 | 0 | 7 |
| Cleveland Iron | 59 | 0 (0) | 4 | 0 | 0 |
| Miami Sol | 57 | 0 (0) | 8 | 0 | 3 |
| Atlanta Firebirds | 60 | 0 (0) | 4 | 0 | 1 |
| Carolina Charm | 57 | 0 (0) | 3 | 0 | 5 |
| Nashville Troubadours | 58 | 0 (0) | 2 | 0 | 4 |
| London Swans | 60 | 0 (0) | 3 | 0 | 2 |
| Munich Monks | 57 | 0 (0) | 6 | 0 | 7 |
| Paris Lumière | 56 | 0 (0) | 7 | 0 | 2 |
| Madrid Imperials | 57 | 0 (0) | 4 | 0 | 6 |
| Chicago Blizzard | 58 | 0 (0) | 3 | 0 | 4 |
| Detroit Chrome | 55 | 0 (0) | 4 | 0 | 4 |
| Minneapolis Pines | 57 | 0 (0) | 6 | 0 | 7 |
| Cincinnati Monarchs | 55 | 0 (0) | 6 | 0 | 2 |
| Kansas City Twisters | 58 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 57 | 0 (0) | 2 | 0 | 0 |
| Denver Prospectors | 58 | 0 (0) | 3 | 0 | 6 |
| Las Vegas Neon | 57 | 0 (0) | 2 | 0 | 3 |
| Dallas Wranglers | 59 | 0 (0) | 5 | 0 | 7 |
| Houston Slicks | 58 | 0 (0) | 1 | 0 | 2 |
| New Orleans Bayou | 59 | 0 (0) | 3 | 0 | 4 |
| Mexico City Quetzales | 58 | 0 (0) | 3 | 0 | 4 |
| Los Angeles Comets | 56 | 0 (0) | 4 | 0 | 1 |
| Bay Area Fog | 56 | 0 (0) | 5 | 0 | 7 |
| Seattle Evergreens | 58 | 0 (0) | 4 | 0 | 5 |
| Vancouver Orcas | 57 | 0 (0) | 7 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | futures | Termarcus Ashfield |  |
| Feb 9 2037 | futures | Tershawn Blackby |  |
| Feb 9 2037 | futures | Ulises Coleden |  |
| Feb 9 2037 | release_ps | Jaarius Saxlow | season over |
| Feb 9 2037 | release_ps | Marlon Shawby | season over |
| Feb 9 2037 | release_ps | Raphael Darden | season over |
| Feb 9 2037 | release_ps | Tristan Deanlow | season over |
| Feb 9 2037 | release_ps | Javonte Garrwick | season over |
| Feb 9 2037 | release_ps | Mosese Garrford | season over |
| Feb 9 2037 | release_ps | Deandre Stoneford | season over |
| Feb 9 2037 | release_ps | Gerardo Wardden | season over |
| Feb 9 2037 | release_ps | Marrick Belby | season over |
| Feb 9 2037 | release_ps | Devonte Wadhurst | season over |
| Feb 10 2037 | pro_bowl | Addison Warrick | DL |
| Feb 10 2037 | pro_bowl | Dexter Shawmore | Edge |
| Feb 10 2037 | all_league | Addison Warrick | DL |
| Feb 15 2037 | expiring_reminder |  | 14 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 14 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 14 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 8 2037 | expiring_decision | Troy Darhurst | re-sign: worth his ask ($20.4M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Lee Waller | re-sign: worth his ask ($37.8M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Laarius Highings | re-sign: worth his ask ($18.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Armand Hazelby | re-sign: worth his ask ($11.6M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | DeVonte Silverman | re-sign: worth his ask ($16.4M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Nathan Claywick | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | re-sign: worth his ask ($18.1M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Francis Whitby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Brett Drumward | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Mateo Goldberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayquan Bishop | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jeffrey Mansridge | re-sign: worth his ask ($5.3M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Brooks Carroll | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | Laarius Highings | Extension: adds 3 years; new money $61.9M ($5.5M signing bonus) ($20.6M a year) |
| Mar 9 2037 | extension | Armand Hazelby | Extension: adds 2 years; new money $21.7M ($4.1M signing bonus) ($10.9M a year) |
| Mar 9 2037 | extension | DeVonte Silverman | Extension: adds 3 years; new money $47.7M ($4.3M signing bonus) ($15.9M a year) |
| Mar 9 2037 | tender | Jayquan Bishop | erfa: $2020K |
| Mar 9 2037 | tender | Francis Whitby | first_round: $15778K |
| Mar 9 2037 | tender | Nathan Claywick | first_round: $15778K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $2020K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
