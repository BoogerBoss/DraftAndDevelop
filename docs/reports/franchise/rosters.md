# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 143 | 147 | 140 | 137 | 101 | 140 | 143 | 142 | 140 | 146 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 300 | 290 | 294 | 272 | 255 | 286 | 308 | 292 | 254 | 310 |
| blocking_claim | 3 | 3 | 1 | 1 | 1 | 1 | 0 | 7 | 6 | 0 |
| brawl | 0 | 0 | 0 | 2 | 0 | 0 | 2 | 0 | 0 | 0 |
| camp_injury | 30 | 32 | 38 | 34 | 26 | 32 | 35 | 34 | 31 | 42 |
| camp_injury_knock | 17 | 19 | 21 | 17 | 18 | 11 | 10 | 24 | 16 | 27 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 139 | 171 | 177 | 199 | 209 | 243 | 249 | 259 | 278 | 297 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 841 | 1035 | 1243 | 1269 | 1214 | 1269 | 1317 | 1296 | 1303 | 1380 |
| college_injury | 7 | 3 | 10 | 5 | 4 | 11 | 6 | 11 | 6 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 8 | 9 | 11 | 19 | 15 | 14 | 20 | 14 | 19 | 19 |
| conduct_fine | 126 | 131 | 155 | 138 | 137 | 142 | 142 | 144 | 140 | 135 |
| contract_expired | 0 | 396 | 439 | 455 | 439 | 490 | 506 | 539 | 517 | 512 |
| core_extension | 7 | 12 | 8 | 21 | 14 | 8 | 9 | 6 | 2 | 5 |
| designated_to_return | 139 | 146 | 137 | 134 | 101 | 132 | 137 | 135 | 137 | 142 |
| direction | 56 | 15 | 22 | 18 | 13 | 12 | 20 | 13 | 16 | 24 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 24 | 27 | 33 | 31 | 28 | 40 | 31 | 32 | 35 | 26 |
| duty | 637 | 290 | 290 | 292 | 293 | 292 | 296 | 294 | 298 | 295 |
| elevate | 146 | 212 | 168 | 156 | 182 | 148 | 151 | 167 | 152 | 189 |
| escalator | 0 | 0 | 0 | 2 | 1 | 0 | 2 | 0 | 1 | 2 |
| escalator_earned | 0 | 0 | 3 | 4 | 9 | 13 | 13 | 13 | 11 | 11 |
| exit_interview | 76 | 96 | 105 | 86 | 103 | 102 | 106 | 94 | 92 | 94 |
| expiring_decision | 0 | 697 | 753 | 746 | 856 | 843 | 912 | 968 | 949 | 1868 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 19 | 167 | 173 | 159 | 146 | 108 | 148 | 144 | 136 | 263 |
| facility_order | 0 | 21 | 21 | 20 | 19 | 25 | 28 | 27 | 24 | 23 |
| facility_ready | 0 | 21 | 21 | 20 | 19 | 25 | 28 | 27 | 24 | 23 |
| fight_leak | 0 | 6 | 4 | 5 | 4 | 6 | 4 | 2 | 3 | 2 |
| flagrant_fine | 132 | 121 | 111 | 140 | 130 | 134 | 112 | 101 | 124 | 136 |
| front_load | 60 | 111 | 152 | 209 | 132 | 141 | 138 | 147 | 149 | 133 |
| futures | 157 | 172 | 181 | 183 | 163 | 201 | 213 | 198 | 190 | 164 |
| gm_fired | 2 | 4 | 4 | 7 | 4 | 5 | 6 | 7 | 3 | 2 |
| hc_fired | 0 | 1 | 1 | 3 | 2 | 2 | 3 | 5 | 1 | 1 |
| hold_in | 0 | 9 | 4 | 5 | 3 | 5 | 7 | 4 | 5 | 3 |
| holdout | 0 | 0 | 0 | 1 | 2 | 0 | 0 | 1 | 0 | 0 |
| holdout_over | 0 | 10 | 4 | 7 | 5 | 5 | 8 | 5 | 6 | 3 |
| hurt_sat | 3 | 2 | 4 | 4 | 2 | 4 | 4 | 3 | 4 | 3 |
| identity | 12 | 23 | 24 | 29 | 30 | 28 | 31 | 30 | 29 | 30 |
| injury | 847 | 821 | 797 | 812 | 742 | 803 | 858 | 813 | 728 | 786 |
| injury_aggravated | 26 | 18 | 19 | 20 | 20 | 14 | 23 | 24 | 25 | 28 |
| injury_nagging | 12 | 14 | 10 | 9 | 12 | 12 | 8 | 16 | 16 | 7 |
| joint_practice | 11 | 12 | 12 | 8 | 10 | 5 | 12 | 7 | 8 | 10 |
| june1_tender | 0 | 0 | 0 | 0 | 4 | 3 | 3 | 3 | 3 | 0 |
| knock | 462 | 484 | 459 | 517 | 526 | 516 | 498 | 488 | 486 | 493 |
| league_incident | 29 | 30 | 29 | 26 | 26 | 20 | 32 | 17 | 27 | 42 |
| league_ruling | 29 | 30 | 29 | 26 | 26 | 20 | 32 | 17 | 27 | 42 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 1 | 2 | 0 | 1 | 1 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 3 |
| offer_sheet | 0 | 1 | 0 | 1 | 0 | 0 | 2 | 0 | 0 | 1 |
| offer_sheet_matched | 0 | 0 | 0 | 1 | 0 | 0 | 2 | 0 | 0 | 1 |
| out_of_shape | 81 | 79 | 70 | 90 | 102 | 82 | 93 | 96 | 105 | 89 |
| owner_meeting | 12 | 19 | 25 | 23 | 30 | 23 | 22 | 15 | 18 | 19 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 32 | 26 | 29 | 27 | 29 | 35 | 33 | 29 | 29 |
| pick_traded | 230 | 179 | 210 | 201 | 204 | 259 | 214 | 202 | 216 | 214 |
| poach | 33 | 26 | 20 | 19 | 23 | 16 | 21 | 20 | 22 | 16 |
| poach_offer | 77 | 43 | 44 | 40 | 42 | 36 | 42 | 37 | 44 | 40 |
| poach_refused | 42 | 16 | 24 | 20 | 18 | 20 | 21 | 17 | 20 | 18 |
| position_change | 0 | 4 | 2 | 3 | 1 | 0 | 2 | 2 | 3 | 4 |
| potential_loss | 43 | 53 | 68 | 47 | 60 | 55 | 51 | 55 | 42 | 52 |
| practice_fight | 23 | 85 | 116 | 126 | 136 | 93 | 130 | 92 | 74 | 98 |
| practice_injury | 76 | 71 | 85 | 78 | 86 | 77 | 88 | 71 | 74 | 84 |
| practice_injury_knock | 55 | 58 | 51 | 54 | 46 | 54 | 70 | 42 | 54 | 58 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promise | 0 | 1 | 1 | 1 | 4 | 1 | 0 | 3 | 2 | 2 |
| promise_kept | 0 | 0 | 1 | 1 | 1 | 1 | 0 | 1 | 1 | 1 |
| promise_void | 0 | 0 | 0 | 0 | 2 | 2 | 0 | 0 | 2 | 0 |
| promote | 155 | 152 | 126 | 122 | 127 | 124 | 141 | 160 | 129 | 142 |
| protect | 164 | 155 | 195 | 151 | 181 | 90 | 155 | 122 | 41 | 162 |
| ps_promoted | 34 | 13 | 18 | 14 | 14 | 16 | 15 | 12 | 17 | 13 |
| ps_raise | 8 | 3 | 6 | 6 | 4 | 4 | 6 | 5 | 3 | 5 |
| release | 528 | 344 | 338 | 318 | 318 | 325 | 296 | 334 | 368 | 340 |
| release_ps | 189 | 211 | 242 | 245 | 254 | 223 | 203 | 229 | 253 | 268 |
| report_caught | 14 | 6 | 10 | 14 | 17 | 10 | 9 | 16 | 8 | 18 |
| report_reaction | 98 | 99 | 106 | 101 | 76 | 97 | 95 | 85 | 78 | 92 |
| reputation | 9 | 45 | 42 | 11 | 19 | 12 | 21 | 20 | 17 | 22 |
| reserve_did_not_report | 0 | 0 | 0 | 1 | 2 | 0 | 0 | 1 | 0 | 0 |
| reserve_injured_reserve | 279 | 289 | 283 | 257 | 239 | 263 | 296 | 280 | 254 | 278 |
| reserve_nfi | 7 | 3 | 10 | 5 | 4 | 11 | 6 | 10 | 6 | 11 |
| restructure | 15 | 24 | 16 | 1 | 12 | 7 | 11 | 33 | 22 | 46 |
| retire | 42 | 149 | 125 | 139 | 115 | 103 | 111 | 139 | 180 | 148 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 2 | 6 | 4 | 6 | 6 | 5 | 8 | 9 | 8 |
| role_voided | 0 | 2 | 3 | 2 | 3 | 2 | 2 | 2 | 2 | 2 |
| rookie_holdout | 0 | 1 | 0 | 1 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 0 | 8 | 22 | 3 | 7 | 7 | 11 | 9 | 11 |
| schemes_set | 0 | 1 | 1 | 3 | 2 | 2 | 3 | 5 | 1 | 1 |
| scuffle | 0 | 1 | 1 | 1 | 1 | 0 | 1 | 0 | 0 | 2 |
| sign | 202 | 965 | 1166 | 1162 | 1123 | 1224 | 1235 | 1243 | 1270 | 1380 |
| sign_ps | 516 | 519 | 524 | 527 | 526 | 526 | 528 | 533 | 533 | 538 |
| stash_returned | 76 | 79 | 91 | 105 | 99 | 93 | 99 | 97 | 86 | 95 |
| tag | 254 | 227 | 236 | 221 | 237 | 227 | 249 | 228 | 218 | 223 |
| tag_exclusive | 0 | 2 | 1 | 2 | 2 | 3 | 4 | 3 | 2 | 4 |
| tag_extension | 0 | 15 | 13 | 8 | 9 | 6 | 7 | 8 | 4 | 7 |
| tag_franchise | 0 | 22 | 19 | 12 | 16 | 18 | 15 | 16 | 18 | 35 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 1 | 1 |
| talks_walked | 0 | 6 | 3 | 3 | 1 | 3 | 5 | 7 | 3 | 8 |
| team_bonding | 32 | 11 | 9 | 9 | 14 | 12 | 17 | 20 | 16 | 18 |
| tender | 0 | 191 | 196 | 204 | 312 | 285 | 299 | 333 | 328 | 612 |
| three_team_trade | 3 | 1 | 3 | 3 | 1 | 1 | 3 | 3 | 3 | 3 |
| trade | 97 | 60 | 55 | 60 | 68 | 69 | 72 | 65 | 69 | 84 |
| trade_acquire | 173 | 98 | 99 | 115 | 122 | 123 | 138 | 125 | 127 | 156 |
| trade_request | 7 | 10 | 22 | 7 | 21 | 19 | 42 | 15 | 8 | 15 |
| trade_request_public | 1 | 2 | 5 | 0 | 1 | 1 | 4 | 2 | 0 | 1 |
| trade_request_withdrawn | 2 | 11 | 9 | 11 | 14 | 13 | 25 | 26 | 10 | 6 |
| tryout | 1285 | 1272 | 1268 | 1268 | 1233 | 1246 | 1302 | 1276 | 1199 | 1274 |
| tryouts | 450 | 449 | 450 | 455 | 442 | 442 | 454 | 448 | 439 | 455 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 198 | 186 | 195 | 183 | 182 | 194 | 188 | 184 | 181 |
| verbal_agreement | 0 | 6 | 10 | 8 | 3 | 9 | 9 | 5 | 6 | 20 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| visit | 18 | 135 | 104 | 87 | 123 | 106 | 84 | 88 | 74 | 82 |
| visit_declined | 9 | 42 | 27 | 35 | 36 | 19 | 17 | 25 | 13 | 11 |
| waive | 980 | 1206 | 1420 | 1468 | 1423 | 1512 | 1566 | 1555 | 1581 | 1677 |
| window_expired | 2 | 2 | 6 | 1 | 4 | 0 | 0 | 3 | 0 | 6 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 59 | 0 (0) | 5 | 0 | 5 |
| Boston Freedom | 58 | 0 (0) | 0 | 0 | 3 |
| Philadelphia Founders | 57 | 0 (0) | 4 | 0 | 6 |
| Toronto Voyageurs | 60 | 0 (0) | 5 | 0 | 6 |
| DC Statesmen | 60 | 0 (0) | 4 | 0 | 4 |
| Baltimore Harbormasters | 60 | 0 (0) | 7 | 0 | 4 |
| Pittsburgh Forge | 59 | 0 (0) | 4 | 0 | 4 |
| Cleveland Iron | 59 | 0 (0) | 6 | 0 | 1 |
| Miami Sol | 55 | 0 (0) | 5 | 0 | 3 |
| Atlanta Firebirds | 59 | 0 (0) | 6 | 0 | 4 |
| Carolina Charm | 57 | 0 (0) | 4 | 0 | 5 |
| Nashville Troubadours | 59 | 0 (0) | 1 | 0 | 1 |
| London Swans | 60 | 0 (0) | 6 | 0 | 4 |
| Munich Monks | 56 | 0 (0) | 7 | 0 | 8 |
| Paris Lumière | 59 | 0 (0) | 8 | 0 | 8 |
| Madrid Imperials | 57 | 0 (0) | 8 | 0 | 6 |
| Chicago Blizzard | 58 | 0 (0) | 1 | 0 | 2 |
| Detroit Chrome | 58 | 0 (0) | 3 | 0 | 3 |
| Minneapolis Pines | 60 | 0 (0) | 6 | 0 | 7 |
| Cincinnati Monarchs | 57 | 0 (0) | 5 | 0 | 4 |
| Kansas City Twisters | 57 | 0 (0) | 4 | 0 | 6 |
| St. Louis Archers | 57 | 0 (0) | 3 | 0 | 3 |
| Denver Prospectors | 57 | 0 (0) | 7 | 0 | 3 |
| Las Vegas Neon | 56 | 0 (0) | 0 | 0 | 5 |
| Dallas Wranglers | 58 | 0 (0) | 4 | 0 | 4 |
| Houston Slicks | 58 | 0 (0) | 3 | 0 | 6 |
| New Orleans Bayou | 58 | 0 (0) | 3 | 1 | 5 |
| Mexico City Quetzales | 58 | 0 (0) | 4 | 0 | 2 |
| Los Angeles Comets | 57 | 0 (0) | 5 | 0 | 5 |
| Bay Area Fog | 57 | 0 (0) | 2 | 0 | 6 |
| Seattle Evergreens | 60 | 0 (0) | 5 | 0 | 5 |
| Vancouver Orcas | 59 | 0 (0) | 7 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 10 2037 | all_league | Ryan Thacksley | QB |
| Feb 15 2037 | expiring_reminder |  | 27 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 27 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 27 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 3 2037 | tag_exclusive | Ryan Thacksley | $338.M for 2037 |
| Mar 8 2037 | expiring_decision | Shanmar Holfield | re-sign: worth his ask ($10.4M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Dexter Shawmore | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jaandre Hazellow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Tyion Lamburn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Charles Northfield | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Clark Ridgewood | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayandre Hatherden | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Dade Odom | re-sign: worth his ask ($5.5M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jarvis Kelridge | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Carl Shawton | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Max Coleton | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Viliami Bridgeley | re-sign: worth his ask ($15.6M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darnell Daldale | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Duke Fenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Max Redworth | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Frankie Hatherwood | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmari Drumby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Rex Rutings | re-sign: worth his ask ($2.3M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Alonzo Holland | re-sign: worth his ask ($24.4M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Dararius Belworth | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Neal Talson | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | DaVin Greymore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Shaneon Braddale | re-sign: worth his ask ($2.6M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jaylen Everden | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jajuan Yarborough | re-sign: worth his ask ($40.3M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Bruce Ralwin | tender: a one-year tender keeps his rights cheaply |
| Mar 9 2037 | tender | Charles Northfield | original_round: $7115K |
| Mar 9 2037 | tender | Jaylen Everden | erfa: $2135K |
| Mar 9 2037 | tender | Bruce Ralwin | first_round: $15700K |
| Mar 9 2037 | tender | Shanvaun Wilkins | first_round: $15700K |
| Mar 9 2037 | tender | Darnell Daldale | erfa: $2010K |
| Mar 9 2037 | tender | Clark Ridgewood | erfa: $1885K |
| Mar 9 2037 | tender | DaVin Greymore | erfa: $1885K |
| Mar 9 2037 | tender | Darmari Drumby | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
