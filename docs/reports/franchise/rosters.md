# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 150 | 147 | 136 | 122 | 117 | 119 | 149 | 139 | 138 | 149 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 307 | 299 | 289 | 271 | 278 | 252 | 298 | 319 | 283 | 315 |
| blocking_claim | 3 | 0 | 0 | 2 | 0 | 9 | 1 | 7 | 1 | 0 |
| brawl | 0 | 0 | 0 | 4 | 1 | 0 | 0 | 0 | 0 | 3 |
| camp_injury | 30 | 34 | 40 | 33 | 26 | 32 | 33 | 34 | 31 | 46 |
| camp_injury_knock | 17 | 16 | 20 | 18 | 18 | 11 | 11 | 24 | 16 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 139 | 143 | 180 | 228 | 245 | 287 | 206 | 226 | 263 | 252 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 844 | 1033 | 1237 | 1253 | 1234 | 1223 | 1270 | 1250 | 1301 | 1361 |
| college_injury | 7 | 3 | 11 | 5 | 3 | 11 | 5 | 10 | 6 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 7 | 12 | 22 | 15 | 21 | 24 | 16 | 16 | 18 | 9 |
| conduct_fine | 111 | 136 | 155 | 151 | 144 | 156 | 151 | 166 | 163 | 152 |
| contract_expired | 0 | 412 | 430 | 431 | 462 | 518 | 536 | 556 | 532 | 517 |
| core_extension | 7 | 7 | 7 | 21 | 11 | 6 | 9 | 8 | 6 | 2 |
| designated_to_return | 147 | 144 | 127 | 118 | 116 | 112 | 145 | 131 | 139 | 141 |
| direction | 56 | 21 | 16 | 14 | 11 | 17 | 13 | 11 | 13 | 17 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 24 | 33 | 39 | 31 | 43 | 34 | 32 | 33 | 25 |
| duty | 637 | 290 | 291 | 292 | 292 | 292 | 292 | 295 | 294 | 291 |
| elevate | 145 | 173 | 196 | 190 | 143 | 204 | 162 | 202 | 166 | 186 |
| escalator | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 0 | 0 | 5 |
| escalator_earned | 0 | 0 | 0 | 5 | 10 | 12 | 11 | 9 | 6 | 3 |
| exit_interview | 72 | 87 | 89 | 95 | 102 | 91 | 97 | 93 | 94 | 92 |
| expiring_decision | 0 | 699 | 767 | 720 | 884 | 883 | 913 | 958 | 948 | 1826 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 19 | 167 | 161 | 144 | 166 | 125 | 147 | 146 | 139 | 268 |
| facility_order | 0 | 21 | 19 | 24 | 20 | 25 | 29 | 24 | 25 | 23 |
| facility_ready | 0 | 21 | 19 | 24 | 20 | 25 | 29 | 24 | 25 | 23 |
| fight_leak | 1 | 4 | 7 | 7 | 7 | 9 | 2 | 8 | 11 | 6 |
| flagrant_fine | 132 | 117 | 109 | 139 | 130 | 133 | 113 | 102 | 129 | 134 |
| front_load | 60 | 94 | 133 | 219 | 124 | 114 | 143 | 169 | 108 | 146 |
| futures | 181 | 171 | 193 | 193 | 170 | 183 | 168 | 172 | 142 | 169 |
| gm_fired | 2 | 6 | 3 | 6 | 3 | 8 | 5 | 5 | 4 | 8 |
| hc_fired | 0 | 2 | 2 | 4 | 1 | 2 | 3 | 2 | 3 | 6 |
| hold_in | 0 | 8 | 4 | 4 | 11 | 4 | 6 | 3 | 5 | 9 |
| holdout | 0 | 0 | 0 | 1 | 2 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 9 | 4 | 6 | 13 | 5 | 8 | 3 | 6 | 9 |
| hurt_sat | 2 | 1 | 1 | 1 | 8 | 4 | 5 | 4 | 4 | 3 |
| identity | 13 | 23 | 23 | 25 | 28 | 29 | 30 | 32 | 31 | 32 |
| injury | 833 | 818 | 794 | 822 | 783 | 789 | 843 | 836 | 764 | 786 |
| injury_aggravated | 28 | 12 | 24 | 22 | 22 | 15 | 26 | 23 | 21 | 21 |
| injury_nagging | 8 | 8 | 10 | 10 | 18 | 12 | 11 | 9 | 16 | 16 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 12 | 10 | 9 | 5 | 13 | 7 | 10 | 8 |
| june1_tender | 0 | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 3 | 0 |
| knock | 476 | 479 | 467 | 493 | 499 | 522 | 503 | 478 | 471 | 489 |
| league_incident | 30 | 29 | 32 | 25 | 24 | 19 | 39 | 22 | 24 | 38 |
| league_ruling | 30 | 29 | 32 | 25 | 24 | 19 | 39 | 22 | 24 | 38 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 1 | 0 | 1 | 2 | 1 | 0 | 0 | 1 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 1 |
| offer_sheet | 0 | 3 | 0 | 2 | 3 | 2 | 3 | 0 | 0 | 1 |
| offer_sheet_matched | 0 | 2 | 0 | 2 | 3 | 2 | 3 | 0 | 0 | 1 |
| out_of_shape | 81 | 86 | 70 | 98 | 88 | 82 | 82 | 95 | 100 | 78 |
| owner_meeting | 11 | 13 | 16 | 25 | 23 | 27 | 20 | 20 | 23 | 16 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 28 | 25 | 32 | 26 | 27 | 33 | 29 | 34 | 28 |
| pick_traded | 225 | 163 | 214 | 237 | 246 | 254 | 191 | 212 | 201 | 184 |
| poach | 26 | 26 | 23 | 22 | 15 | 9 | 19 | 14 | 21 | 20 |
| poach_offer | 65 | 52 | 45 | 42 | 39 | 20 | 43 | 35 | 44 | 36 |
| poach_refused | 39 | 25 | 21 | 19 | 23 | 11 | 24 | 20 | 22 | 16 |
| position_change | 0 | 4 | 3 | 2 | 2 | 0 | 2 | 5 | 3 | 4 |
| potential_loss | 48 | 49 | 71 | 53 | 61 | 47 | 54 | 54 | 41 | 63 |
| practice_fight | 27 | 86 | 136 | 187 | 150 | 121 | 171 | 150 | 144 | 159 |
| practice_injury | 84 | 78 | 90 | 84 | 98 | 82 | 74 | 76 | 87 | 83 |
| practice_injury_knock | 55 | 54 | 61 | 45 | 54 | 52 | 50 | 62 | 51 | 48 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 152 | 161 | 128 | 125 | 123 | 101 | 140 | 126 | 143 | 141 |
| protect | 136 | 256 | 181 | 179 | 127 | 114 | 132 | 78 | 111 | 84 |
| ps_promoted | 26 | 19 | 17 | 12 | 19 | 8 | 21 | 16 | 17 | 12 |
| ps_raise | 13 | 6 | 4 | 7 | 4 | 3 | 3 | 4 | 5 | 4 |
| release | 525 | 351 | 355 | 312 | 342 | 353 | 355 | 369 | 355 | 355 |
| release_ps | 185 | 206 | 224 | 225 | 257 | 290 | 250 | 271 | 257 | 260 |
| report_caught | 9 | 10 | 9 | 16 | 14 | 17 | 7 | 10 | 17 | 14 |
| report_reaction | 102 | 85 | 100 | 97 | 77 | 98 | 79 | 95 | 98 | 90 |
| reputation | 11 | 51 | 41 | 14 | 20 | 19 | 11 | 18 | 18 | 22 |
| reserve_did_not_report | 0 | 0 | 0 | 1 | 2 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 286 | 284 | 272 | 259 | 264 | 237 | 291 | 281 | 265 | 293 |
| reserve_nfi | 7 | 3 | 11 | 5 | 3 | 11 | 5 | 10 | 6 | 11 |
| restructure | 13 | 1 | 3 | 12 | 20 | 20 | 34 | 24 | 14 | 23 |
| retire | 36 | 156 | 124 | 142 | 108 | 109 | 127 | 128 | 172 | 130 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 2 | 5 | 7 | 8 | 7 | 4 | 5 | 3 | 7 |
| role_voided | 0 | 1 | 1 | 1 | 2 | 2 | 1 | 1 | 2 | 1 |
| rookie_holdout | 0 | 1 | 0 | 1 | 0 | 0 | 2 | 0 | 1 | 0 |
| room_extension | 0 | 1 | 3 | 13 | 9 | 8 | 7 | 3 | 1 | 2 |
| schemes_set | 0 | 2 | 2 | 4 | 1 | 2 | 3 | 2 | 3 | 6 |
| scuffle | 0 | 6 | 6 | 3 | 1 | 0 | 0 | 0 | 2 | 1 |
| sign | 220 | 946 | 1156 | 1121 | 1182 | 1259 | 1295 | 1331 | 1286 | 1420 |
| sign_ps | 516 | 523 | 523 | 522 | 523 | 528 | 530 | 536 | 530 | 534 |
| stash_returned | 76 | 100 | 79 | 105 | 98 | 80 | 95 | 88 | 101 | 91 |
| tag | 254 | 223 | 228 | 225 | 231 | 216 | 223 | 230 | 223 | 223 |
| tag_broken | 3 | 2 | 0 | 3 | 0 | 1 | 2 | 0 | 4 | 3 |
| tag_exclusive | 0 | 2 | 2 | 2 | 2 | 2 | 4 | 4 | 2 | 6 |
| tag_extension | 0 | 18 | 11 | 7 | 10 | 7 | 6 | 5 | 4 | 7 |
| tag_franchise | 0 | 21 | 19 | 14 | 19 | 17 | 16 | 15 | 17 | 33 |
| tag_transition | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 2 |
| talks_walked | 0 | 2 | 2 | 4 | 4 | 4 | 2 | 2 | 2 | 1 |
| team_bonding | 0 | 31 | 32 | 31 | 32 | 32 | 32 | 32 | 30 | 32 |
| tender | 0 | 170 | 217 | 205 | 308 | 287 | 268 | 298 | 307 | 556 |
| three_team_trade | 3 | 3 | 1 | 3 | 3 | 3 | 0 | 2 | 3 | 1 |
| trade | 96 | 55 | 62 | 65 | 87 | 65 | 66 | 73 | 63 | 66 |
| trade_acquire | 171 | 99 | 107 | 129 | 157 | 122 | 122 | 123 | 113 | 115 |
| trade_request | 7 | 12 | 11 | 14 | 18 | 5 | 14 | 13 | 13 | 10 |
| trade_request_public | 1 | 1 | 0 | 3 | 2 | 1 | 3 | 0 | 1 | 2 |
| trade_request_withdrawn | 2 | 10 | 10 | 9 | 15 | 13 | 7 | 13 | 10 | 8 |
| tryout | 1276 | 1242 | 1297 | 1243 | 1279 | 1281 | 1277 | 1298 | 1250 | 1273 |
| tryouts | 451 | 443 | 456 | 444 | 448 | 459 | 450 | 452 | 452 | 451 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 208 | 181 | 192 | 176 | 179 | 181 | 176 | 200 | 181 |
| verbal_agreement | 0 | 11 | 11 | 9 | 6 | 9 | 6 | 7 | 6 | 24 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 110 | 110 | 100 | 106 | 81 | 78 | 91 | 75 | 95 |
| visit_declined | 9 | 40 | 35 | 37 | 32 | 18 | 25 | 16 | 12 | 12 |
| waive | 983 | 1176 | 1417 | 1481 | 1479 | 1510 | 1476 | 1476 | 1564 | 1613 |
| window_expired | 3 | 0 | 1 | 0 | 2 | 2 | 1 | 1 | 3 | 2 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 59 | 0 (0) | 5 | 0 | 8 |
| Boston Freedom | 59 | 0 (0) | 3 | 0 | 3 |
| Philadelphia Founders | 59 | 0 (0) | 4 | 0 | 5 |
| Toronto Voyageurs | 60 | 0 (0) | 7 | 0 | 6 |
| DC Statesmen | 60 | 0 (0) | 4 | 0 | 4 |
| Baltimore Harbormasters | 60 | 0 (0) | 5 | 0 | 6 |
| Pittsburgh Forge | 61 | 0 (0) | 5 | 0 | 5 |
| Cleveland Iron | 56 | 0 (0) | 4 | 0 | 2 |
| Miami Sol | 57 | 0 (0) | 5 | 0 | 4 |
| Atlanta Firebirds | 61 | 0 (0) | 5 | 0 | 4 |
| Carolina Charm | 56 | 0 (0) | 4 | 0 | 4 |
| Nashville Troubadours | 59 | 0 (0) | 0 | 0 | 3 |
| London Swans | 59 | 0 (0) | 8 | 0 | 6 |
| Munich Monks | 59 | 0 (0) | 9 | 0 | 5 |
| Paris Lumière | 58 | 0 (0) | 10 | 0 | 3 |
| Madrid Imperials | 58 | 0 (0) | 5 | 0 | 8 |
| Chicago Blizzard | 58 | 0 (0) | 3 | 0 | 4 |
| Detroit Chrome | 58 | 0 (0) | 6 | 0 | 1 |
| Minneapolis Pines | 59 | 0 (0) | 7 | 0 | 3 |
| Cincinnati Monarchs | 55 | 0 (0) | 8 | 0 | 2 |
| Kansas City Twisters | 58 | 0 (0) | 5 | 0 | 6 |
| St. Louis Archers | 60 | 0 (0) | 2 | 0 | 6 |
| Denver Prospectors | 57 | 0 (0) | 3 | 0 | 5 |
| Las Vegas Neon | 58 | 0 (0) | 3 | 0 | 4 |
| Dallas Wranglers | 59 | 0 (0) | 4 | 0 | 5 |
| Houston Slicks | 59 | 0 (0) | 1 | 0 | 6 |
| New Orleans Bayou | 57 | 0 (0) | 4 | 0 | 2 |
| Mexico City Quetzales | 59 | 0 (0) | 3 | 0 | 4 |
| Los Angeles Comets | 56 | 0 (0) | 5 | 0 | 7 |
| Bay Area Fog | 55 | 0 (0) | 5 | 0 | 5 |
| Seattle Evergreens | 55 | 0 (0) | 5 | 1 | 5 |
| Vancouver Orcas | 61 | 0 (0) | 7 | 0 | 0 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Quinron Hazelburn | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Corey Sherburn | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Kemarcus Barkworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jauan Wallow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Dion Silverton | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | DaQuan Medman | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Wyatt Underwood | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Blake Cartdale | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jaron Ramcombe | re-sign: worth his ask ($3.5M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Mateo Goldberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | re-sign: worth his ask ($15.1M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jon McClure | re-sign: worth his ask ($25.3M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayvin Stevenson | re-sign: worth his ask ($1.8M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Dean Ashdale | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinlen Belson | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Dararius Belworth | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Sione Wadard | re-sign: worth his ask ($2.8M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Duncan Pencott | re-sign: worth his ask ($10.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | DaVin Greymore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Freddie Garrfield | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Tristan Deanlow | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darmarcus Baker | re-sign: worth his ask ($4.9M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Edgar Moore | re-sign: worth his ask ($1.8M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Carlos Farnman | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Sione Norland | let walk: worth less to us than his price over the next four seasons |
| Mar 9 2037 | extension | Duke Fenlow | Extension: adds 3 years; new money $43.8M ($3.9M signing bonus) ($14.6M a year) |
| Mar 9 2037 | extension | Duncan Pencott | Extension: adds 3 years; new money $30.8M ($1.1M signing bonus) ($10.3M a year) |
| Mar 9 2037 | extension | Darmarcus Baker | Extension: adds 4 years; new money $19.6M ($1.0M signing bonus) ($4.9M a year) |
| Mar 9 2037 | tender | DaQuan Medman | erfa: $2015K |
| Mar 9 2037 | tender | Grayson Temard | first_round: $15721K |
| Mar 9 2037 | tender | Blake Cartdale | erfa: $2140K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15721K |
| Mar 9 2037 | tender | Quinron Hazelburn | erfa: $2140K |
| Mar 9 2037 | tender | Corey Sherburn | erfa: $2015K |
| Mar 9 2037 | tender | Freddie Garrfield | erfa: $2015K |
| Mar 9 2037 | tender | Tristan Deanlow | erfa: $2015K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $1885K |
| Mar 9 2037 | tender | Dion Silverton | erfa: $1885K |
| Mar 9 2037 | tender | DaVin Greymore | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
