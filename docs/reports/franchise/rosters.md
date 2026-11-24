# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 127 | 125 | 123 | 132 | 117 | 125 | 125 | 137 | 107 | 142 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 273 | 275 | 294 | 280 | 264 | 278 | 285 | 300 | 252 | 297 |
| brawl | 0 | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 29 | 31 | 38 | 35 | 25 | 32 | 29 | 32 | 30 | 44 |
| camp_injury_knock | 18 | 20 | 21 | 16 | 20 | 11 | 14 | 26 | 17 | 25 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 153 | 199 | 213 | 303 | 266 | 277 | 230 | 252 | 306 | 382 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 771 | 947 | 1158 | 1194 | 1157 | 1215 | 1203 | 1166 | 1131 | 1313 |
| college_injury | 7 | 3 | 11 | 6 | 2 | 12 | 6 | 13 | 7 | 10 |
| comp_pick | 0 | 0 | 32 | 31 | 32 | 32 | 30 | 32 | 32 | 32 |
| concussion_effects | 5 | 8 | 12 | 7 | 13 | 21 | 22 | 16 | 15 | 14 |
| conduct_fine | 113 | 130 | 140 | 119 | 119 | 128 | 116 | 132 | 136 | 144 |
| contract_expired | 0 | 410 | 445 | 447 | 444 | 461 | 503 | 476 | 468 | 444 |
| core_extension | 7 | 6 | 7 | 17 | 17 | 7 | 10 | 6 | 5 | 8 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 291 | 293 | 291 | 292 | 293 | 292 | 292 | 291 |
| elevate | 188 | 178 | 190 | 188 | 160 | 170 | 190 | 211 | 188 | 215 |
| escalator | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 1 | 0 | 2 |
| escalator_earned | 0 | 0 | 7 | 10 | 16 | 19 | 10 | 18 | 13 | 13 |
| exit_interview | 85 | 94 | 96 | 99 | 104 | 109 | 107 | 101 | 94 | 105 |
| expiring_decision | 0 | 676 | 762 | 744 | 855 | 802 | 892 | 890 | 867 | 1647 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 20 | 153 | 170 | 150 | 189 | 152 | 149 | 189 | 153 | 230 |
| facility_order | 0 | 21 | 21 | 22 | 18 | 23 | 28 | 26 | 24 | 21 |
| facility_ready | 0 | 21 | 21 | 22 | 18 | 23 | 28 | 26 | 24 | 21 |
| flagrant_fine | 132 | 119 | 111 | 138 | 132 | 135 | 112 | 102 | 127 | 136 |
| front_load | 58 | 109 | 148 | 204 | 140 | 169 | 173 | 168 | 163 | 167 |
| futures | 314 | 319 | 318 | 320 | 317 | 317 | 317 | 316 | 320 | 313 |
| gm_fired | 3 | 4 | 5 | 4 | 4 | 4 | 3 | 2 | 6 | 4 |
| hc_fired | 0 | 1 | 3 | 2 | 4 | 4 | 0 | 0 | 4 | 3 |
| hold_in | 0 | 4 | 2 | 3 | 4 | 3 | 6 | 7 | 3 | 5 |
| holdout | 0 | 0 | 0 | 0 | 2 | 1 | 1 | 0 | 0 | 0 |
| holdout_over | 0 | 5 | 3 | 4 | 6 | 4 | 8 | 7 | 4 | 5 |
| identity | 9 | 21 | 24 | 26 | 29 | 26 | 28 | 29 | 32 | 31 |
| injury | 823 | 815 | 794 | 829 | 786 | 812 | 842 | 851 | 754 | 790 |
| injury_aggravated | 16 | 18 | 20 | 22 | 16 | 9 | 31 | 32 | 14 | 16 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 11 | 9 | 10 | 5 | 9 | 7 | 9 | 8 |
| june1_tender | 0 | 0 | 2 | 4 | 4 | 9 | 6 | 10 | 6 | 5 |
| knock | 486 | 479 | 485 | 487 | 483 | 499 | 517 | 461 | 472 | 494 |
| league_incident | 30 | 28 | 23 | 26 | 29 | 24 | 32 | 23 | 28 | 44 |
| league_ruling | 30 | 28 | 23 | 26 | 29 | 24 | 32 | 23 | 28 | 44 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 0 | 3 | 1 | 1 | 0 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 1 | 0 | 0 |
| offer_sheet | 0 | 1 | 0 | 0 | 2 | 2 | 1 | 1 | 0 | 0 |
| offer_sheet_matched | 0 | 1 | 0 | 0 | 2 | 2 | 1 | 1 | 0 | 0 |
| out_of_shape | 74 | 73 | 77 | 87 | 90 | 71 | 96 | 98 | 103 | 80 |
| owner_meeting | 12 | 16 | 20 | 22 | 18 | 21 | 18 | 22 | 25 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 26 | 29 | 29 | 28 | 33 | 31 | 33 | 31 | 27 |
| pick_traded | 242 | 199 | 214 | 216 | 219 | 204 | 247 | 202 | 213 | 222 |
| poach | 9 | 2 | 6 | 4 | 5 | 4 | 4 | 1 | 1 | 2 |
| position_change | 0 | 4 | 3 | 1 | 1 | 0 | 1 | 2 | 3 | 3 |
| potential_loss | 42 | 51 | 61 | 48 | 43 | 57 | 56 | 49 | 44 | 46 |
| practice_injury | 77 | 68 | 85 | 94 | 78 | 86 | 76 | 75 | 67 | 94 |
| practice_injury_knock | 43 | 57 | 43 | 53 | 42 | 53 | 61 | 55 | 63 | 51 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 135 | 124 | 131 | 122 | 104 | 115 | 130 | 135 | 117 | 133 |
| protect | 163 | 134 | 125 | 165 | 105 | 117 | 181 | 192 | 161 | 157 |
| release | 510 | 326 | 359 | 291 | 338 | 259 | 243 | 270 | 283 | 335 |
| release_ps | 59 | 73 | 69 | 76 | 97 | 87 | 74 | 79 | 94 | 88 |
| report_caught | 10 | 13 | 9 | 13 | 10 | 11 | 12 | 14 | 12 | 14 |
| report_reaction | 91 | 102 | 94 | 113 | 75 | 106 | 113 | 83 | 76 | 92 |
| reputation | 9 | 39 | 38 | 16 | 9 | 17 | 12 | 19 | 22 | 18 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 2 | 1 | 1 | 0 | 0 | 0 |
| reserve_injured_reserve | 257 | 259 | 273 | 262 | 252 | 263 | 266 | 275 | 233 | 270 |
| restructure | 8 | 8 | 10 | 3 | 6 | 9 | 8 | 13 | 24 | 13 |
| retire | 30 | 166 | 144 | 121 | 110 | 115 | 132 | 139 | 169 | 153 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 3 | 2 | 8 | 10 | 7 | 9 | 8 | 5 | 6 |
| role_voided | 0 | 0 | 2 | 1 | 0 | 0 | 5 | 3 | 0 | 4 |
| rookie_holdout | 0 | 1 | 1 | 1 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 1 | 6 | 6 | 6 | 12 | 6 | 14 | 5 | 8 |
| schemes_set | 0 | 1 | 3 | 2 | 4 | 4 | 0 | 0 | 4 | 3 |
| scuffle | 0 | 5 | 6 | 2 | 1 | 0 | 3 | 2 | 4 | 1 |
| sign | 179 | 799 | 1002 | 932 | 1002 | 976 | 993 | 948 | 912 | 1139 |
| sign_ps | 517 | 518 | 524 | 522 | 523 | 523 | 525 | 531 | 532 | 536 |
| tag | 252 | 233 | 226 | 229 | 220 | 222 | 232 | 216 | 226 | 230 |
| tag_broken | 0 | 0 | 0 | 0 | 1 | 0 | 3 | 1 | 0 | 2 |
| tag_exclusive | 0 | 2 | 2 | 1 | 0 | 2 | 3 | 3 | 1 | 4 |
| tag_extension | 0 | 14 | 16 | 9 | 11 | 6 | 6 | 7 | 10 | 5 |
| tag_franchise | 0 | 23 | 19 | 14 | 17 | 16 | 16 | 14 | 18 | 29 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 |
| talks_walked | 0 | 1 | 3 | 1 | 6 | 2 | 5 | 8 | 5 | 11 |
| team_bonding | 0 | 31 | 32 | 32 | 32 | 32 | 32 | 32 | 31 | 32 |
| tender | 0 | 164 | 198 | 199 | 281 | 237 | 279 | 274 | 286 | 517 |
| trade | 85 | 47 | 57 | 62 | 61 | 53 | 88 | 52 | 53 | 77 |
| trade_acquire | 136 | 71 | 98 | 104 | 105 | 90 | 152 | 79 | 88 | 129 |
| trade_request | 5 | 13 | 10 | 16 | 11 | 21 | 52 | 11 | 15 | 25 |
| trade_request_public | 0 | 1 | 2 | 0 | 1 | 1 | 8 | 3 | 1 | 2 |
| trade_request_withdrawn | 3 | 7 | 11 | 13 | 11 | 13 | 41 | 17 | 14 | 18 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 204 | 196 | 187 | 183 | 172 | 182 | 177 | 181 | 197 |
| verbal_agreement | 0 | 10 | 6 | 6 | 9 | 4 | 8 | 5 | 7 | 23 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 100 | 104 | 91 | 110 | 85 | 94 | 87 | 81 | 93 |
| visit_declined | 9 | 46 | 19 | 34 | 36 | 16 | 24 | 15 | 19 | 19 |
| waive | 924 | 1146 | 1371 | 1497 | 1423 | 1492 | 1433 | 1418 | 1437 | 1695 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 5 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 4 |
| Toronto Voyageurs | 63 | 0 (0) | 4 | 0 | 7 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 5 | 0 | 7 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 5 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 9 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 5 |
| Carolina Charm | 57 | 0 (0) | 3 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 1 | 0 | 4 |
| London Swans | 63 | 0 (0) | 6 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 7 |
| Paris Lumière | 63 | 0 (0) | 5 | 0 | 6 |
| Madrid Imperials | 63 | 0 (0) | 2 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 7 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 6 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 7 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 2 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 6 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 3 | 0 | 4 |
| New Orleans Bayou | 62 | 0 (0) | 5 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 2 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 6 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 7 |
| Seattle Evergreens | 63 | 0 (0) | 3 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Jaandre Hazellow | re-sign: worth his ask ($45.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Bodie Kingsbrook | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Tristan Deanlow | re-sign: worth his ask ($2.7M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jermaine Dunton | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jacquez Crawmore | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Trelon Fairland | re-sign: worth his ask ($19.5M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Freddie Garrfield | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Torrey Greenhurst | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jauan Wallow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Boden Ridgecott | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Terandre Sumdale | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Mateo Goldberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Alijah Norard | re-sign: worth his ask ($19.2M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Brett Drumward | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Timothy Garrden | re-sign: worth his ask ($28.4M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Carson Dalley | re-sign: worth his ask ($25.6M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Nathan Claywick | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Clint Finley | re-sign: worth his ask ($2.3M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Maurice Bradburn | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jayquan Bishop | re-sign: worth his ask ($2.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tevita Dalbrook | re-sign: worth his ask ($7.4M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Louis Warwin | re-sign: worth his ask ($2.8M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darvin Barkford | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Gerard Carrfield | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Darmarcus Redcott | re-sign: worth his ask ($10.7M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tyler Pickton | re-sign: worth his ask ($21.0M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jalen Elmberg | tender: a one-year tender keeps his rights cheaply |
| Mar 9 2037 | extension | Ira Crane | Extension: adds 1 year; new money $47.5M ($16.0M signing bonus) ($47.5M a year) |
| Mar 9 2037 | tender | Gerard Carrfield | first_round: $15729K |
| Mar 9 2037 | tender | Jalen Elmberg | first_round: $15729K |
| Mar 9 2037 | tender | Jacquez Crawmore | first_round: $15729K |
| Mar 9 2037 | tender | Boden Ridgecott | erfa: $2015K |
| Mar 9 2037 | tender | Kerry Garrwell | first_round: $15729K |
| Mar 9 2037 | tender | Nathan Claywick | first_round: $15729K |
| Mar 9 2037 | tender | Torrey Greenhurst | erfa: $2015K |
| Mar 9 2037 | tender | Jermaine Dunton | erfa: $2015K |
| Mar 9 2037 | tender | Freddie Garrfield | erfa: $1890K |
| Mar 9 2037 | tender | Mateo Goldberg | erfa: $2015K |
| Mar 9 2037 | tender | Darvin Barkford | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
