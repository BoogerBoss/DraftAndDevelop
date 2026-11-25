# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 140 | 127 | 123 | 122 | 123 | 123 | 149 | 141 | 119 | 140 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 295 | 269 | 300 | 255 | 279 | 291 | 308 | 287 | 262 | 283 |
| blocking_claim | 5 | 0 | 6 | 0 | 1 | 0 | 1 | 0 | 4 | 2 |
| brawl | 0 | 2 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 30 | 34 | 39 | 35 | 24 | 35 | 35 | 32 | 31 | 44 |
| camp_injury_knock | 17 | 16 | 21 | 16 | 21 | 8 | 10 | 26 | 16 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 151 | 164 | 230 | 264 | 247 | 260 | 250 | 287 | 191 | 316 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 820 | 1005 | 1186 | 1252 | 1254 | 1277 | 1190 | 1207 | 1265 | 1284 |
| college_injury | 7 | 3 | 12 | 4 | 3 | 12 | 5 | 13 | 7 | 12 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 24 | 22 |
| concussion_effects | 4 | 14 | 16 | 13 | 11 | 18 | 8 | 17 | 14 | 18 |
| conduct_fine | 109 | 130 | 135 | 113 | 124 | 113 | 120 | 137 | 140 | 140 |
| contract_expired | 0 | 390 | 440 | 445 | 439 | 479 | 564 | 559 | 517 | 493 |
| core_extension | 6 | 7 | 5 | 14 | 16 | 8 | 6 | 6 | 4 | 8 |
| designated_to_return | 138 | 128 | 116 | 125 | 121 | 117 | 144 | 136 | 116 | 135 |
| direction | 55 | 23 | 14 | 18 | 13 | 14 | 16 | 12 | 7 | 22 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 293 | 292 | 292 | 294 | 292 | 292 | 295 |
| elevate | 167 | 214 | 188 | 185 | 175 | 186 | 144 | 198 | 144 | 201 |
| escalator | 0 | 0 | 0 | 2 | 1 | 1 | 1 | 0 | 0 | 2 |
| escalator_earned | 0 | 0 | 4 | 7 | 8 | 15 | 20 | 22 | 14 | 12 |
| exit_interview | 78 | 94 | 99 | 93 | 97 | 108 | 109 | 99 | 105 | 92 |
| expiring_decision | 0 | 671 | 745 | 749 | 846 | 849 | 955 | 984 | 920 | 1744 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 15 | 170 | 169 | 143 | 144 | 144 | 131 | 159 | 150 | 252 |
| facility_order | 0 | 21 | 19 | 23 | 21 | 24 | 28 | 27 | 26 | 22 |
| facility_ready | 0 | 21 | 19 | 23 | 21 | 24 | 28 | 27 | 26 | 22 |
| flagrant_fine | 132 | 125 | 106 | 142 | 132 | 134 | 112 | 99 | 129 | 136 |
| front_load | 60 | 141 | 128 | 182 | 144 | 130 | 106 | 108 | 166 | 149 |
| futures | 163 | 132 | 180 | 172 | 180 | 174 | 190 | 152 | 199 | 168 |
| gm_fired | 2 | 3 | 5 | 4 | 2 | 4 | 4 | 4 | 6 | 3 |
| hc_fired | 0 | 1 | 3 | 1 | 1 | 3 | 2 | 1 | 5 | 2 |
| hold_in | 0 | 9 | 4 | 1 | 9 | 5 | 4 | 7 | 4 | 3 |
| holdout | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 0 | 10 | 4 | 3 | 11 | 5 | 5 | 7 | 5 | 3 |
| hurt_sat | 3 | 2 | 0 | 5 | 3 | 4 | 6 | 3 | 4 | 4 |
| identity | 7 | 24 | 24 | 28 | 29 | 29 | 28 | 27 | 27 | 27 |
| injury | 841 | 801 | 785 | 796 | 785 | 804 | 850 | 824 | 746 | 784 |
| injury_aggravated | 30 | 15 | 14 | 13 | 20 | 18 | 34 | 29 | 16 | 31 |
| injury_nagging | 6 | 8 | 7 | 10 | 17 | 13 | 15 | 8 | 11 | 12 |
| joint_injury | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 12 | 9 | 11 | 6 | 10 | 7 | 9 | 12 |
| june1_tender | 0 | 0 | 0 | 3 | 5 | 6 | 8 | 6 | 7 | 2 |
| knock | 468 | 510 | 470 | 525 | 503 | 513 | 491 | 484 | 491 | 503 |
| league_incident | 27 | 30 | 32 | 24 | 24 | 23 | 33 | 23 | 27 | 35 |
| league_ruling | 27 | 30 | 32 | 24 | 24 | 23 | 33 | 23 | 27 | 35 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 0 | 3 | 2 | 0 | 0 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 2 |
| offer_sheet | 0 | 1 | 0 | 0 | 2 | 3 | 2 | 2 | 0 | 2 |
| offer_sheet_matched | 0 | 1 | 0 | 0 | 1 | 3 | 2 | 2 | 0 | 2 |
| out_of_shape | 85 | 76 | 80 | 85 | 92 | 75 | 76 | 94 | 95 | 87 |
| owner_meeting | 11 | 21 | 22 | 25 | 24 | 26 | 24 | 20 | 23 | 15 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 29 | 26 | 29 | 28 | 32 | 32 | 32 | 27 | 24 |
| pick_traded | 255 | 228 | 221 | 209 | 226 | 194 | 218 | 215 | 245 | 246 |
| poach | 42 | 26 | 20 | 21 | 25 | 19 | 20 | 12 | 14 | 21 |
| poach_offer | 77 | 45 | 35 | 39 | 45 | 46 | 30 | 33 | 38 | 35 |
| poach_refused | 34 | 17 | 15 | 18 | 20 | 27 | 10 | 19 | 24 | 14 |
| position_change | 0 | 4 | 2 | 2 | 0 | 0 | 1 | 3 | 3 | 4 |
| potential_loss | 57 | 45 | 65 | 49 | 56 | 54 | 45 | 54 | 43 | 50 |
| practice_injury | 81 | 83 | 83 | 83 | 80 | 67 | 78 | 75 | 72 | 92 |
| practice_injury_knock | 51 | 46 | 51 | 41 | 42 | 35 | 40 | 54 | 41 | 52 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 149 | 139 | 133 | 136 | 139 | 149 | 146 | 128 | 120 | 140 |
| protect | 216 | 150 | 238 | 151 | 228 | 97 | 197 | 182 | 80 | 90 |
| ps_promoted | 22 | 12 | 13 | 15 | 13 | 25 | 6 | 11 | 17 | 13 |
| ps_raise | 12 | 5 | 2 | 3 | 7 | 2 | 4 | 8 | 7 | 1 |
| release | 535 | 348 | 361 | 333 | 302 | 321 | 287 | 247 | 228 | 222 |
| release_ps | 209 | 271 | 231 | 242 | 217 | 236 | 248 | 309 | 266 | 260 |
| report_caught | 15 | 12 | 9 | 9 | 13 | 13 | 13 | 13 | 15 | 17 |
| report_reaction | 103 | 89 | 105 | 100 | 102 | 92 | 93 | 93 | 84 | 87 |
| reputation | 15 | 47 | 29 | 10 | 22 | 17 | 13 | 25 | 18 | 14 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 271 | 252 | 273 | 248 | 265 | 262 | 300 | 270 | 240 | 257 |
| reserve_nfi | 7 | 3 | 12 | 4 | 3 | 11 | 5 | 13 | 7 | 12 |
| restructure | 18 | 14 | 17 | 5 | 32 | 7 | 25 | 38 | 30 | 36 |
| retire | 42 | 154 | 129 | 142 | 106 | 124 | 116 | 135 | 175 | 151 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 6 | 3 | 8 | 6 | 7 | 10 | 8 | 9 | 5 |
| role_voided | 0 | 0 | 2 | 1 | 5 | 1 | 3 | 7 | 0 | 1 |
| rookie_holdout | 0 | 1 | 0 | 2 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 1 | 5 | 12 | 6 | 18 | 10 | 9 | 8 | 18 |
| schemes_set | 0 | 1 | 3 | 1 | 1 | 3 | 2 | 1 | 5 | 2 |
| scuffle | 0 | 6 | 8 | 2 | 1 | 2 | 2 | 2 | 3 | 1 |
| sign | 192 | 930 | 1193 | 1135 | 1149 | 1191 | 1170 | 1137 | 1165 | 1113 |
| sign_ps | 518 | 519 | 527 | 525 | 525 | 529 | 527 | 532 | 535 | 534 |
| stash_returned | 69 | 86 | 89 | 103 | 95 | 82 | 90 | 91 | 102 | 81 |
| tag | 255 | 226 | 234 | 225 | 219 | 236 | 221 | 224 | 230 | 220 |
| tag_broken | 2 | 1 | 0 | 2 | 1 | 3 | 0 | 1 | 2 | 3 |
| tag_exclusive | 0 | 2 | 2 | 2 | 2 | 4 | 4 | 4 | 3 | 6 |
| tag_extension | 0 | 20 | 14 | 6 | 7 | 8 | 4 | 8 | 5 | 6 |
| tag_franchise | 0 | 22 | 20 | 14 | 16 | 16 | 14 | 17 | 19 | 33 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 1 |
| talks_walked | 0 | 2 | 1 | 5 | 2 | 6 | 1 | 4 | 4 | 2 |
| team_bonding | 0 | 30 | 31 | 32 | 31 | 31 | 30 | 32 | 32 | 31 |
| tender | 0 | 173 | 180 | 213 | 308 | 283 | 299 | 301 | 290 | 553 |
| three_team_trade | 3 | 3 | 3 | 3 | 2 | 2 | 3 | 2 | 2 | 3 |
| trade | 79 | 61 | 64 | 53 | 65 | 44 | 58 | 65 | 65 | 78 |
| trade_acquire | 137 | 110 | 116 | 99 | 118 | 85 | 113 | 118 | 116 | 141 |
| trade_request | 7 | 9 | 16 | 13 | 12 | 22 | 14 | 18 | 21 | 14 |
| trade_request_public | 1 | 3 | 1 | 0 | 1 | 1 | 0 | 2 | 3 | 2 |
| trade_request_withdrawn | 2 | 8 | 13 | 7 | 14 | 11 | 17 | 12 | 12 | 18 |
| tryout | 1286 | 1274 | 1293 | 1260 | 1268 | 1266 | 1284 | 1308 | 1236 | 1279 |
| tryouts | 453 | 445 | 456 | 460 | 446 | 448 | 442 | 458 | 449 | 444 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 208 | 182 | 190 | 181 | 178 | 178 | 168 | 167 | 184 |
| verbal_agreement | 0 | 10 | 13 | 9 | 4 | 6 | 9 | 7 | 7 | 19 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 122 | 111 | 114 | 109 | 77 | 79 | 60 | 73 | 76 |
| visit_declined | 9 | 40 | 25 | 32 | 34 | 19 | 18 | 8 | 5 | 13 |
| waive | 971 | 1169 | 1416 | 1516 | 1501 | 1537 | 1440 | 1494 | 1456 | 1600 |
| window_expired | 4 | 4 | 2 | 5 | 3 | 2 | 0 | 6 | 1 | 6 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 60 | 0 (0) | 3 | 0 | 7 |
| Boston Freedom | 59 | 0 (0) | 0 | 0 | 3 |
| Philadelphia Founders | 58 | 0 (0) | 4 | 0 | 3 |
| Toronto Voyageurs | 58 | 0 (0) | 7 | 0 | 8 |
| DC Statesmen | 60 | 0 (0) | 5 | 0 | 0 |
| Baltimore Harbormasters | 59 | 0 (0) | 2 | 0 | 6 |
| Pittsburgh Forge | 57 | 0 (0) | 5 | 0 | 4 |
| Cleveland Iron | 59 | 0 (0) | 5 | 0 | 0 |
| Miami Sol | 62 | 0 (0) | 5 | 0 | 7 |
| Atlanta Firebirds | 57 | 0 (0) | 5 | 0 | 2 |
| Carolina Charm | 58 | 0 (0) | 3 | 0 | 4 |
| Nashville Troubadours | 59 | 0 (0) | 1 | 0 | 4 |
| London Swans | 58 | 0 (0) | 6 | 0 | 8 |
| Munich Monks | 59 | 0 (0) | 6 | 0 | 6 |
| Paris Lumière | 57 | 0 (0) | 3 | 0 | 4 |
| Madrid Imperials | 57 | 0 (0) | 3 | 0 | 8 |
| Chicago Blizzard | 57 | 0 (0) | 2 | 0 | 4 |
| Detroit Chrome | 59 | 0 (0) | 3 | 0 | 1 |
| Minneapolis Pines | 59 | 0 (0) | 3 | 0 | 7 |
| Cincinnati Monarchs | 58 | 0 (0) | 5 | 0 | 2 |
| Kansas City Twisters | 58 | 0 (0) | 6 | 0 | 7 |
| St. Louis Archers | 58 | 0 (0) | 1 | 1 | 3 |
| Denver Prospectors | 57 | 0 (0) | 6 | 0 | 4 |
| Las Vegas Neon | 59 | 0 (0) | 1 | 0 | 3 |
| Dallas Wranglers | 59 | 0 (0) | 4 | 0 | 5 |
| Houston Slicks | 57 | 0 (0) | 4 | 0 | 6 |
| New Orleans Bayou | 59 | 0 (0) | 4 | 0 | 2 |
| Mexico City Quetzales | 58 | 0 (0) | 5 | 0 | 4 |
| Los Angeles Comets | 59 | 0 (0) | 6 | 0 | 5 |
| Bay Area Fog | 56 | 0 (0) | 5 | 0 | 3 |
| Seattle Evergreens | 57 | 0 (0) | 5 | 0 | 3 |
| Vancouver Orcas | 57 | 0 (0) | 5 | 0 | 0 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Tyler Mansmont | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Duke Fenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanmond Dorley | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Lionel Bond | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Kemond Wynberg | re-sign: worth his ask ($56.3M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Bernard Stoneard | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | DeShawn Sumell | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Mateo Goldberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Forrest Medworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Treonte Warham | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Isaiah Evermore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Kejuan Ridgecombe | re-sign: worth his ask ($7.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Rod Gaines | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Louis Warwin | re-sign: worth his ask ($2.6M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tevita Dalbrook | re-sign: worth his ask ($7.3M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmar Peterson | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Rex Rutings | re-sign: worth his ask ($2.0M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinmond Hayridge | re-sign: worth his ask ($22.7M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | DaVin Greymore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mateo Wilmore | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinquan Atherward | re-sign: worth his ask ($4.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Keion Silverham | re-sign: worth his ask ($1.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Viliami Pryce | re-sign: worth his ask ($2.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanandre Westwin | re-sign: worth his ask ($2.1M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Parker Harmore | tender: a one-year tender keeps his rights cheaply |
| Mar 9 2037 | extension | Kemond Wynberg | Extension: adds 2 years; new money $109.8M ($51.6M signing bonus) ($54.9M a year) |
| Mar 9 2037 | extension | Quinquan Atherward | Extension: adds 2 years; new money $8.3M ($0.7M signing bonus) ($4.1M a year) |
| Mar 9 2037 | tender | Isaiah Evermore | first_round: $15735K |
| Mar 9 2037 | tender | Tyler Mansmont | first_round: $15735K |
| Mar 9 2037 | tender | Forrest Medworth | erfa: $1890K |
| Mar 9 2037 | tender | Parker Harmore | first_round: $15735K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15735K |
| Mar 9 2037 | tender | Bernard Stoneard | erfa: $2140K |
| Mar 9 2037 | tender | Jermaine Dunton | erfa: $2015K |
| Mar 9 2037 | tender | Shanmond Dorley | erfa: $1890K |
| Mar 9 2037 | tender | Quinarius Halburn | erfa: $2015K |
| Mar 9 2037 | tender | Treonte Warham | erfa: $2015K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $2015K |
| Mar 9 2037 | tender | DaVin Greymore | erfa: $1890K |
| Mar 9 2037 | tender | Rod Gaines | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
