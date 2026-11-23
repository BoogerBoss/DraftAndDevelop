# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 130 | 140 | 107 | 140 | 107 | 115 | 123 | 134 | 111 | 142 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 285 | 299 | 283 | 281 | 257 | 248 | 286 | 303 | 268 | 298 |
| brawl | 0 | 0 | 4 | 4 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 28 | 36 | 37 | 36 | 25 | 32 | 31 | 35 | 28 | 45 |
| camp_injury_knock | 19 | 15 | 22 | 15 | 19 | 11 | 14 | 23 | 19 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 2 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 187 | 191 | 245 | 296 | 293 | 402 | 299 | 273 | 320 | 302 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 765 | 1006 | 1133 | 1215 | 1150 | 1208 | 1231 | 1204 | 1223 | 1209 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 12 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 28 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 4 | 16 | 11 | 16 | 19 | 18 | 16 | 13 | 12 | 20 |
| conduct_fine | 116 | 113 | 125 | 109 | 126 | 114 | 125 | 130 | 131 | 142 |
| contract_expired | 0 | 417 | 436 | 460 | 460 | 494 | 512 | 499 | 478 | 465 |
| core_extension | 3 | 9 | 5 | 21 | 16 | 5 | 12 | 7 | 4 | 7 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 292 | 292 | 292 | 294 | 294 | 295 | 295 | 293 |
| elevate | 202 | 175 | 186 | 190 | 198 | 170 | 219 | 195 | 191 | 187 |
| escalator | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 1 |
| escalator_earned | 0 | 0 | 3 | 5 | 7 | 9 | 9 | 6 | 10 | 14 |
| exit_interview | 83 | 119 | 106 | 102 | 104 | 103 | 106 | 101 | 103 | 102 |
| expiring_decision | 0 | 691 | 776 | 738 | 858 | 845 | 911 | 901 | 866 | 1707 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 17 | 167 | 179 | 141 | 179 | 141 | 150 | 148 | 152 | 250 |
| facility_order | 0 | 21 | 19 | 23 | 20 | 26 | 29 | 26 | 24 | 23 |
| facility_ready | 0 | 21 | 19 | 23 | 20 | 26 | 29 | 26 | 24 | 23 |
| flagrant_fine | 132 | 119 | 112 | 139 | 128 | 135 | 116 | 101 | 128 | 134 |
| front_load | 47 | 67 | 98 | 190 | 144 | 125 | 101 | 98 | 109 | 154 |
| futures | 314 | 314 | 316 | 320 | 319 | 317 | 317 | 315 | 320 | 317 |
| gm_fired | 3 | 6 | 5 | 3 | 6 | 5 | 4 | 3 | 5 | 5 |
| hc_fired | 0 | 3 | 0 | 1 | 2 | 1 | 1 | 2 | 3 | 4 |
| hold_in | 0 | 3 | 2 | 1 | 8 | 5 | 4 | 2 | 1 | 2 |
| holdout | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 3 | 2 | 1 | 9 | 5 | 4 | 2 | 1 | 2 |
| identity | 7 | 21 | 20 | 24 | 24 | 29 | 25 | 26 | 26 | 27 |
| injury | 819 | 810 | 786 | 829 | 767 | 807 | 850 | 820 | 764 | 804 |
| injury_aggravated | 24 | 21 | 16 | 31 | 21 | 19 | 29 | 20 | 19 | 22 |
| joint_injury | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| joint_practice | 11 | 13 | 13 | 10 | 10 | 6 | 9 | 7 | 13 | 9 |
| june1_tender | 0 | 0 | 5 | 5 | 6 | 3 | 1 | 4 | 5 | 5 |
| knock | 490 | 493 | 478 | 491 | 506 | 507 | 528 | 484 | 476 | 476 |
| league_incident | 26 | 32 | 30 | 29 | 32 | 28 | 35 | 27 | 27 | 37 |
| league_ruling | 26 | 32 | 30 | 29 | 32 | 28 | 35 | 27 | 27 | 37 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| offer_sheet | 0 | 2 | 0 | 0 | 3 | 0 | 2 | 2 | 2 | 0 |
| offer_sheet_matched | 0 | 2 | 0 | 0 | 3 | 0 | 2 | 2 | 2 | 0 |
| out_of_shape | 85 | 82 | 70 | 90 | 86 | 72 | 88 | 85 | 98 | 83 |
| owner_meeting | 14 | 18 | 20 | 20 | 22 | 20 | 19 | 17 | 21 | 15 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 29 | 27 | 30 | 30 | 33 | 33 | 27 | 29 | 25 |
| pick_traded | 265 | 217 | 196 | 236 | 234 | 238 | 237 | 227 | 236 | 239 |
| poach | 9 | 2 | 3 | 2 | 0 | 2 | 3 | 1 | 0 | 0 |
| position_change | 0 | 3 | 2 | 1 | 0 | 1 | 2 | 1 | 3 | 4 |
| potential_loss | 50 | 42 | 60 | 52 | 49 | 58 | 55 | 47 | 44 | 49 |
| practice_injury | 84 | 81 | 82 | 77 | 72 | 78 | 78 | 95 | 80 | 74 |
| practice_injury_knock | 50 | 68 | 51 | 56 | 55 | 61 | 42 | 35 | 46 | 47 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 134 | 138 | 124 | 107 | 124 | 113 | 123 | 137 | 125 | 127 |
| protect | 220 | 119 | 118 | 148 | 122 | 125 | 163 | 77 | 91 | 167 |
| release | 486 | 331 | 319 | 285 | 248 | 286 | 245 | 241 | 243 | 275 |
| release_ps | 61 | 65 | 83 | 96 | 82 | 96 | 84 | 83 | 93 | 97 |
| report_caught | 13 | 13 | 15 | 10 | 16 | 11 | 12 | 11 | 12 | 12 |
| report_reaction | 84 | 95 | 87 | 94 | 75 | 90 | 104 | 86 | 98 | 80 |
| reputation | 6 | 46 | 43 | 15 | 16 | 18 | 15 | 22 | 16 | 14 |
| reserve_did_not_report | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 264 | 279 | 260 | 255 | 240 | 236 | 265 | 282 | 246 | 279 |
| restructure | 9 | 9 | 5 | 3 | 6 | 16 | 8 | 16 | 19 | 15 |
| retire | 25 | 164 | 149 | 129 | 120 | 106 | 126 | 124 | 174 | 143 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 1 | 16 | 17 | 17 | 17 | 12 | 15 | 10 | 13 | 9 |
| role_voided | 1 | 3 | 6 | 1 | 7 | 6 | 3 | 6 | 4 | 0 |
| room_extension | 0 | 0 | 0 | 5 | 14 | 12 | 6 | 5 | 10 | 6 |
| scuffle | 0 | 2 | 3 | 2 | 1 | 2 | 0 | 4 | 3 | 0 |
| sign | 155 | 846 | 936 | 977 | 921 | 1020 | 1046 | 974 | 976 | 998 |
| sign_ps | 518 | 519 | 526 | 525 | 525 | 528 | 527 | 536 | 538 | 541 |
| tag | 250 | 247 | 232 | 220 | 211 | 232 | 224 | 217 | 216 | 228 |
| tag_broken | 0 | 1 | 1 | 0 | 2 | 0 | 1 | 1 | 0 | 1 |
| tag_exclusive | 0 | 2 | 2 | 1 | 0 | 3 | 4 | 4 | 1 | 2 |
| tag_extension | 0 | 17 | 14 | 8 | 5 | 12 | 5 | 10 | 5 | 4 |
| tag_franchise | 0 | 23 | 17 | 13 | 15 | 19 | 15 | 17 | 14 | 26 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 | 0 |
| talks_walked | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 2 | 1 | 0 |
| team_bonding | 0 | 32 | 32 | 32 | 32 | 31 | 32 | 31 | 32 | 31 |
| tender | 0 | 164 | 207 | 195 | 280 | 262 | 282 | 294 | 278 | 569 |
| trade | 96 | 57 | 45 | 61 | 71 | 78 | 75 | 69 | 72 | 71 |
| trade_acquire | 150 | 84 | 75 | 105 | 117 | 129 | 126 | 104 | 109 | 117 |
| trade_request | 5 | 25 | 15 | 10 | 13 | 19 | 21 | 7 | 9 | 15 |
| trade_request_withdrawn | 1 | 17 | 15 | 12 | 11 | 16 | 14 | 12 | 7 | 7 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 205 | 195 | 192 | 174 | 167 | 187 | 170 | 188 | 177 |
| verbal_agreement | 0 | 9 | 6 | 6 | 6 | 6 | 5 | 5 | 7 | 14 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| visit | 16 | 99 | 99 | 95 | 78 | 81 | 88 | 71 | 90 | 81 |
| visit_declined | 10 | 49 | 33 | 35 | 26 | 15 | 25 | 9 | 17 | 23 |
| waive | 952 | 1197 | 1378 | 1511 | 1443 | 1610 | 1530 | 1477 | 1543 | 1511 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 5 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 6 | 0 | 2 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 3 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 7 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 4 |
| Miami Sol | 63 | 0 (0) | 9 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 6 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 4 |
| London Swans | 61 | 0 (0) | 10 | 0 | 6 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 6 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 8 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 7 |
| Detroit Chrome | 63 | 0 (0) | 2 | 0 | 6 |
| Minneapolis Pines | 63 | 0 (0) | 7 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 9 | 0 | 1 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 4 |
| St. Louis Archers | 63 | 0 (0) | 4 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 1 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 5 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 4 |
| Mexico City Quetzales | 62 | 0 (0) | 4 | 0 | 3 |
| Los Angeles Comets | 63 | 0 (0) | 1 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 6 | 0 | 8 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 3 2037 | tag_exclusive | Raekwon Gomez | $127.M for 2037 |
| Mar 8 2037 | expiring_decision | Jaandre Penley | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Gerardo Branland | re-sign: worth his ask ($52.6M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Rex Marworth | re-sign: worth his ask ($2.4M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Adonis Selstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Gunner Blackstone | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinron Hazelburn | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Cletus Saxsley | re-sign: worth his ask ($1.7M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quentin Wenwell | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Danny Okafor | re-sign: worth his ask ($4.6M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kemarcus Barkworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Mark Kelly | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Kekoa Stoneworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Delvin Harford | re-sign: worth his ask ($9.1M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Ricardo Harwin | re-sign: worth his ask ($7.0M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Francis Whitby | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | re-sign: worth his ask ($18.4M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Laird Farnburn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Mauricio Rutby | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Angelo McBride | re-sign: worth his ask ($19.1M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Zach Wildale | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Duke Fenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Tristan Prescott | re-sign: worth his ask ($1.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Daarius Bradard | re-sign: worth his ask ($10.7M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tresean Lane | re-sign: worth his ask ($20.7M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tyree Pineberg | re-sign: worth his ask ($16.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kerius Greycott | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jensen Shawley | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Colby Ramworth | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Isaac Greymont | re-sign: worth his ask ($4.2M a year for 1) over the next four seasons |
| Mar 9 2037 | extension | Gerardo Branland | Extension: adds 2 years; new money $115.8M ($54.5M signing bonus) ($57.9M a year) |
| Mar 9 2037 | extension | Rex Marworth | Extension: adds 5 years; new money $11.3M ($1.0M signing bonus) ($2.3M a year) |
| Mar 9 2037 | extension | Cletus Saxsley | Extension: adds 2 years; new money $3.6M ($0.2M signing bonus) ($1.8M a year) |
| Mar 9 2037 | tender | Kekoa Stoneworth | first_round: $15716K |
| Mar 9 2037 | tender | Francis Whitby | first_round: $15716K |
| Mar 9 2037 | tender | Kemarcus Barkworth | first_round: $15716K |
| Mar 9 2037 | tender | Quinron Hazelburn | erfa: $2140K |
| Mar 9 2037 | tender | Zach Wildale | erfa: $2010K |
| Mar 9 2037 | tender | Jensen Shawley | first_round: $15716K |
| Mar 9 2037 | tender | Adonis Selstone | erfa: $1885K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
