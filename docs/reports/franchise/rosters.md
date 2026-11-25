# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 148 | 136 | 135 | 137 | 116 | 117 | 152 | 145 | 129 | 140 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 306 | 281 | 279 | 281 | 279 | 278 | 320 | 300 | 255 | 304 |
| blocking_claim | 3 | 1 | 15 | 6 | 2 | 2 | 14 | 0 | 25 | 1 |
| brawl | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 1 |
| camp_injury | 30 | 33 | 38 | 35 | 28 | 33 | 33 | 34 | 32 | 43 |
| camp_injury_knock | 17 | 17 | 21 | 17 | 16 | 10 | 12 | 24 | 16 | 26 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 138 | 145 | 226 | 194 | 235 | 212 | 259 | 210 | 290 | 269 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 839 | 1032 | 1230 | 1248 | 1232 | 1187 | 1290 | 1187 | 1181 | 1317 |
| college_injury | 7 | 3 | 9 | 7 | 2 | 11 | 5 | 10 | 4 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 6 | 14 | 10 | 13 | 15 | 22 | 25 | 17 | 16 | 9 |
| conduct_fine | 128 | 150 | 151 | 133 | 129 | 145 | 129 | 142 | 147 | 142 |
| contract_expired | 0 | 404 | 433 | 438 | 455 | 539 | 572 | 544 | 519 | 488 |
| core_extension | 7 | 9 | 7 | 14 | 13 | 6 | 9 | 7 | 3 | 7 |
| designated_to_return | 144 | 137 | 130 | 134 | 116 | 111 | 150 | 136 | 126 | 132 |
| direction | 54 | 11 | 12 | 12 | 22 | 20 | 18 | 8 | 9 | 20 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 27 | 30 | 39 | 28 | 50 | 30 | 31 | 34 | 28 |
| duty | 637 | 290 | 291 | 291 | 292 | 291 | 291 | 292 | 292 | 293 |
| elevate | 154 | 179 | 169 | 153 | 142 | 215 | 168 | 167 | 149 | 183 |
| escalator | 0 | 0 | 0 | 1 | 3 | 0 | 1 | 4 | 0 | 1 |
| escalator_earned | 0 | 0 | 6 | 7 | 5 | 13 | 12 | 9 | 13 | 13 |
| exit_interview | 82 | 94 | 94 | 94 | 95 | 104 | 101 | 105 | 103 | 108 |
| expiring_decision | 0 | 698 | 762 | 723 | 879 | 898 | 960 | 969 | 942 | 1771 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 19 | 164 | 145 | 133 | 168 | 120 | 145 | 127 | 148 | 239 |
| facility_order | 0 | 21 | 21 | 20 | 18 | 26 | 30 | 26 | 25 | 23 |
| facility_ready | 0 | 21 | 21 | 20 | 18 | 26 | 30 | 26 | 25 | 23 |
| fight_leak | 0 | 4 | 5 | 8 | 3 | 5 | 2 | 2 | 6 | 3 |
| flagrant_fine | 132 | 119 | 110 | 139 | 131 | 129 | 113 | 100 | 128 | 133 |
| front_load | 60 | 112 | 152 | 165 | 145 | 137 | 142 | 132 | 123 | 146 |
| futures | 158 | 160 | 184 | 187 | 162 | 169 | 170 | 175 | 199 | 157 |
| gm_fired | 2 | 6 | 4 | 5 | 3 | 6 | 3 | 6 | 4 | 6 |
| hc_fired | 0 | 2 | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 3 |
| hold_in | 0 | 8 | 6 | 1 | 5 | 3 | 7 | 8 | 5 | 4 |
| holdout | 0 | 0 | 0 | 1 | 2 | 0 | 2 | 0 | 1 | 0 |
| holdout_over | 0 | 9 | 6 | 2 | 7 | 3 | 10 | 9 | 8 | 4 |
| hurt_sat | 2 | 1 | 3 | 2 | 5 | 1 | 3 | 5 | 5 | 0 |
| identity | 11 | 27 | 25 | 28 | 30 | 30 | 29 | 32 | 32 | 32 |
| injury | 832 | 801 | 779 | 817 | 783 | 798 | 889 | 819 | 729 | 793 |
| injury_aggravated | 24 | 9 | 22 | 27 | 13 | 16 | 23 | 20 | 14 | 30 |
| injury_nagging | 7 | 6 | 13 | 8 | 13 | 5 | 6 | 13 | 16 | 4 |
| joint_practice | 11 | 12 | 11 | 8 | 9 | 6 | 11 | 7 | 10 | 10 |
| june1_tender | 0 | 0 | 2 | 2 | 2 | 1 | 5 | 0 | 0 | 1 |
| knock | 477 | 499 | 489 | 510 | 498 | 514 | 469 | 486 | 492 | 487 |
| league_incident | 28 | 29 | 29 | 33 | 29 | 27 | 33 | 25 | 26 | 42 |
| league_ruling | 28 | 29 | 29 | 33 | 29 | 27 | 33 | 25 | 26 | 42 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 1 | 0 | 1 | 2 | 0 | 3 | 0 | 1 | 0 |
| negotiation | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 1 | 0 | 3 |
| offer_sheet | 0 | 2 | 1 | 1 | 3 | 4 | 4 | 0 | 2 | 2 |
| offer_sheet_matched | 0 | 2 | 1 | 1 | 2 | 4 | 3 | 1 | 2 | 2 |
| out_of_shape | 81 | 80 | 62 | 81 | 93 | 84 | 87 | 92 | 102 | 85 |
| owner_meeting | 14 | 13 | 21 | 22 | 17 | 23 | 19 | 21 | 26 | 31 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 30 | 29 | 30 | 28 | 32 | 29 | 30 | 27 | 25 |
| pick_traded | 228 | 178 | 207 | 247 | 224 | 276 | 212 | 198 | 223 | 208 |
| poach | 27 | 23 | 21 | 23 | 28 | 20 | 19 | 19 | 15 | 23 |
| poach_offer | 71 | 42 | 39 | 35 | 47 | 42 | 34 | 42 | 38 | 47 |
| poach_refused | 44 | 18 | 18 | 12 | 19 | 22 | 15 | 23 | 21 | 24 |
| position_change | 0 | 4 | 2 | 1 | 1 | 0 | 1 | 3 | 3 | 4 |
| potential_loss | 50 | 43 | 57 | 55 | 62 | 57 | 52 | 52 | 48 | 40 |
| practice_fight | 23 | 91 | 122 | 123 | 115 | 98 | 109 | 93 | 107 | 117 |
| practice_injury | 85 | 71 | 88 | 76 | 79 | 96 | 64 | 77 | 87 | 80 |
| practice_injury_knock | 56 | 60 | 46 | 48 | 64 | 62 | 62 | 56 | 48 | 66 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 149 | 154 | 117 | 138 | 127 | 131 | 162 | 139 | 127 | 126 |
| protect | 133 | 133 | 78 | 208 | 98 | 137 | 177 | 103 | 215 | 115 |
| ps_promoted | 30 | 12 | 14 | 11 | 15 | 16 | 12 | 16 | 18 | 24 |
| ps_raise | 14 | 6 | 4 | 1 | 4 | 6 | 3 | 7 | 3 | 0 |
| release | 528 | 337 | 365 | 310 | 315 | 352 | 346 | 381 | 403 | 348 |
| release_ps | 197 | 234 | 252 | 225 | 256 | 255 | 242 | 259 | 253 | 273 |
| report_caught | 11 | 16 | 17 | 7 | 15 | 15 | 12 | 14 | 12 | 18 |
| report_reaction | 99 | 89 | 112 | 81 | 77 | 101 | 96 | 87 | 71 | 85 |
| reputation | 13 | 60 | 32 | 11 | 25 | 19 | 17 | 16 | 16 | 18 |
| reserve_did_not_report | 0 | 0 | 0 | 1 | 2 | 0 | 2 | 0 | 1 | 0 |
| reserve_injured_reserve | 282 | 277 | 261 | 273 | 268 | 251 | 306 | 271 | 247 | 265 |
| reserve_nfi | 7 | 3 | 9 | 7 | 2 | 11 | 5 | 10 | 4 | 13 |
| restructure | 15 | 18 | 13 | 7 | 15 | 51 | 15 | 48 | 40 | 18 |
| retire | 42 | 136 | 121 | 129 | 102 | 113 | 119 | 145 | 165 | 145 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 4 | 4 | 8 | 6 | 8 | 5 | 7 | 8 | 6 |
| role_voided | 0 | 1 | 6 | 1 | 2 | 2 | 2 | 2 | 1 | 4 |
| rookie_holdout | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 1 | 2 | 0 |
| room_extension | 0 | 0 | 4 | 13 | 13 | 6 | 6 | 1 | 4 | 5 |
| schemes_set | 0 | 2 | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 3 |
| scuffle | 0 | 3 | 3 | 1 | 4 | 0 | 2 | 0 | 7 | 0 |
| sign | 214 | 955 | 1167 | 1122 | 1139 | 1212 | 1341 | 1231 | 1230 | 1281 |
| sign_ps | 516 | 520 | 523 | 523 | 523 | 527 | 532 | 535 | 534 | 535 |
| stash_returned | 76 | 98 | 82 | 102 | 99 | 107 | 85 | 100 | 99 | 83 |
| tag | 263 | 233 | 229 | 222 | 228 | 235 | 240 | 235 | 233 | 246 |
| tag_broken | 3 | 0 | 2 | 2 | 2 | 2 | 2 | 3 | 2 | 4 |
| tag_exclusive | 0 | 2 | 4 | 3 | 3 | 3 | 2 | 2 | 3 | 7 |
| tag_extension | 0 | 13 | 8 | 4 | 8 | 8 | 7 | 9 | 6 | 5 |
| tag_franchise | 0 | 20 | 13 | 12 | 17 | 15 | 16 | 17 | 18 | 31 |
| tag_transition | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 1 |
| talks_walked | 0 | 2 | 1 | 3 | 2 | 1 | 3 | 6 | 1 | 5 |
| team_bonding | 32 | 9 | 9 | 11 | 14 | 15 | 18 | 16 | 14 | 12 |
| tender | 0 | 181 | 218 | 204 | 310 | 280 | 283 | 329 | 302 | 562 |
| three_team_trade | 3 | 3 | 3 | 1 | 3 | 3 | 2 | 3 | 3 | 1 |
| trade | 95 | 63 | 62 | 75 | 85 | 72 | 72 | 65 | 78 | 68 |
| trade_acquire | 169 | 107 | 117 | 140 | 156 | 130 | 137 | 114 | 136 | 118 |
| trade_request | 16 | 17 | 20 | 12 | 16 | 34 | 26 | 20 | 21 | 48 |
| trade_request_public | 3 | 3 | 3 | 2 | 0 | 4 | 3 | 6 | 4 | 7 |
| trade_request_withdrawn | 3 | 16 | 12 | 14 | 11 | 16 | 34 | 19 | 16 | 18 |
| tryout | 1270 | 1238 | 1276 | 1237 | 1235 | 1284 | 1275 | 1293 | 1205 | 1284 |
| tryouts | 449 | 438 | 450 | 443 | 442 | 440 | 440 | 450 | 451 | 448 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 213 | 194 | 181 | 174 | 187 | 187 | 193 | 198 | 185 |
| verbal_agreement | 0 | 10 | 9 | 6 | 8 | 6 | 11 | 8 | 6 | 16 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 111 | 124 | 117 | 90 | 98 | 99 | 87 | 108 | 77 |
| visit_declined | 9 | 43 | 28 | 34 | 22 | 28 | 29 | 17 | 27 | 19 |
| waive | 977 | 1177 | 1456 | 1442 | 1467 | 1399 | 1549 | 1397 | 1471 | 1586 |
| window_expired | 2 | 4 | 3 | 2 | 3 | 1 | 3 | 1 | 0 | 2 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 59 | 0 (0) | 3 | 0 | 5 |
| Boston Freedom | 59 | 0 (0) | 1 | 0 | 4 |
| Philadelphia Founders | 56 | 0 (0) | 6 | 0 | 6 |
| Toronto Voyageurs | 58 | 0 (0) | 6 | 0 | 8 |
| DC Statesmen | 60 | 0 (0) | 5 | 0 | 3 |
| Baltimore Harbormasters | 57 | 0 (0) | 4 | 0 | 2 |
| Pittsburgh Forge | 59 | 0 (0) | 5 | 0 | 5 |
| Cleveland Iron | 60 | 0 (0) | 6 | 0 | 2 |
| Miami Sol | 57 | 0 (0) | 6 | 2 | 3 |
| Atlanta Firebirds | 58 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 58 | 0 (0) | 4 | 0 | 7 |
| Nashville Troubadours | 57 | 0 (0) | 1 | 0 | 3 |
| London Swans | 59 | 0 (0) | 4 | 0 | 3 |
| Munich Monks | 57 | 0 (0) | 7 | 0 | 8 |
| Paris Lumière | 59 | 0 (0) | 8 | 0 | 4 |
| Madrid Imperials | 58 | 0 (0) | 4 | 0 | 8 |
| Chicago Blizzard | 60 | 0 (0) | 1 | 0 | 4 |
| Detroit Chrome | 60 | 0 (0) | 3 | 0 | 3 |
| Minneapolis Pines | 57 | 0 (0) | 5 | 0 | 5 |
| Cincinnati Monarchs | 56 | 0 (0) | 6 | 0 | 2 |
| Kansas City Twisters | 56 | 0 (0) | 5 | 0 | 2 |
| St. Louis Archers | 56 | 0 (0) | 2 | 0 | 4 |
| Denver Prospectors | 58 | 0 (0) | 3 | 0 | 5 |
| Las Vegas Neon | 58 | 0 (0) | 3 | 0 | 5 |
| Dallas Wranglers | 58 | 0 (0) | 5 | 0 | 4 |
| Houston Slicks | 58 | 0 (0) | 1 | 1 | 5 |
| New Orleans Bayou | 59 | 0 (0) | 5 | 0 | 2 |
| Mexico City Quetzales | 58 | 0 (0) | 2 | 0 | 6 |
| Los Angeles Comets | 60 | 0 (0) | 5 | 0 | 0 |
| Bay Area Fog | 57 | 0 (0) | 5 | 0 | 4 |
| Seattle Evergreens | 56 | 0 (0) | 3 | 0 | 2 |
| Vancouver Orcas | 55 | 0 (0) | 7 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | release_ps | Deandre Stoneford | season over |
| Feb 9 2037 | release_ps | Dawson Deanson | season over |
| Feb 9 2037 | release_ps | Lachlan Ashley | season over |
| Feb 9 2037 | release_ps | Arthur Shawworth | season over |
| Feb 9 2037 | release_ps | LaMarcus Tuiasosopo | season over |
| Feb 9 2037 | release_ps | Michael Leahurst | season over |
| Feb 10 2037 | pro_bowl | Reid Greenson | LB |
| Feb 10 2037 | pro_bowl | Benjamin Southcombe | QB |
| Feb 10 2037 | all_league | Reid Greenson | LB |
| Feb 15 2037 | expiring_reminder |  | 21 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 21 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 21 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 8 2037 | expiring_decision | Greg Teague | re-sign: worth his ask ($20.6M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | DeRius Upshaw | re-sign: worth his ask ($25.4M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Clark Ridgewood | re-sign: worth his ask ($6.9M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinmari Northland | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shaquille Cartridge | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Marquan Upshaw | re-sign: worth his ask ($4.7M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Vincent Kingsberg | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Tylen Cartell | re-sign: worth his ask ($27.6M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Desean Farnmore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Kobe Kingsham | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Duke Fenlow | re-sign: worth his ask ($13.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Fabian Birchley | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | LaVon Saxwin | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Guy Wesden | re-sign: worth his ask ($16.1M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Daarius Bradard | re-sign: worth his ask ($11.1M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kenrick Ralell | re-sign: worth his ask ($8.9M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinvon Fairberg | re-sign: worth his ask ($14.3M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Trerell Greenwood | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Torrey Wenby | re-sign: worth his ask ($2.5M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Carlos Farnman | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | DeRius Upshaw | Extension: adds 4 years; new money $105.2M ($25.2M signing bonus) ($26.3M a year) |
| Mar 9 2037 | extension | Marquan Upshaw | Extension: adds 5 years; new money $23.2M ($2.1M signing bonus) ($4.6M a year) |
| Mar 9 2037 | tender | Shaquille Cartridge | first_round: $15727K |
| Mar 9 2037 | tender | Fabian Birchley | first_round: $15727K |
| Mar 9 2037 | tender | Trerell Greenwood | erfa: $2015K |
| Mar 9 2037 | tender | Kobe Kingsham | erfa: $2140K |
| Mar 9 2037 | tender | Desean Farnmore | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
