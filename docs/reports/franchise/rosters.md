# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 129 | 131 | 111 | 132 | 107 | 122 | 128 | 141 | 104 | 141 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 298 | 278 | 286 | 263 | 263 | 273 | 298 | 305 | 263 | 298 |
| blocking_claim | 3 | 1 | 27 | 0 | 0 | 2 | 0 | 2 | 1 | 21 |
| brawl | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 29 | 33 | 37 | 33 | 27 | 30 | 32 | 36 | 29 | 45 |
| camp_injury_knock | 18 | 17 | 23 | 18 | 18 | 13 | 13 | 22 | 18 | 24 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 116 | 196 | 191 | 200 | 245 | 226 | 215 | 235 | 231 | 268 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 798 | 991 | 1194 | 1223 | 1215 | 1245 | 1257 | 1311 | 1244 | 1342 |
| college_injury | 7 | 3 | 11 | 5 | 3 | 11 | 7 | 9 | 7 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 7 | 19 | 13 | 17 | 21 | 16 | 12 | 17 | 15 | 19 |
| conduct_fine | 121 | 131 | 146 | 118 | 132 | 122 | 116 | 137 | 132 | 135 |
| contract_expired | 0 | 407 | 418 | 440 | 449 | 509 | 529 | 535 | 503 | 481 |
| core_extension | 7 | 10 | 4 | 16 | 13 | 8 | 11 | 5 | 5 | 7 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 290 | 291 | 294 | 292 | 292 | 293 | 293 |
| elevate | 173 | 221 | 228 | 163 | 185 | 162 | 182 | 191 | 181 | 177 |
| escalator | 0 | 0 | 0 | 1 | 1 | 1 | 0 | 1 | 0 | 0 |
| escalator_earned | 0 | 0 | 2 | 5 | 12 | 12 | 7 | 12 | 16 | 11 |
| exit_interview | 82 | 102 | 91 | 104 | 102 | 99 | 106 | 107 | 95 | 97 |
| expiring_decision | 0 | 697 | 731 | 732 | 853 | 862 | 911 | 941 | 915 | 1746 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 20 | 177 | 151 | 146 | 160 | 139 | 147 | 145 | 140 | 271 |
| facility_order | 0 | 21 | 21 | 19 | 21 | 25 | 23 | 25 | 26 | 22 |
| facility_ready | 0 | 21 | 21 | 19 | 21 | 25 | 23 | 25 | 26 | 22 |
| flagrant_fine | 132 | 121 | 105 | 136 | 132 | 133 | 114 | 98 | 128 | 136 |
| front_load | 56 | 102 | 126 | 225 | 129 | 149 | 156 | 139 | 120 | 142 |
| futures | 287 | 310 | 309 | 314 | 312 | 311 | 313 | 311 | 312 | 311 |
| gm_fired | 2 | 5 | 3 | 3 | 4 | 2 | 3 | 4 | 4 | 2 |
| hc_fired | 0 | 0 | 2 | 1 | 3 | 2 | 1 | 1 | 3 | 2 |
| hold_in | 0 | 7 | 4 | 7 | 4 | 4 | 4 | 6 | 3 | 5 |
| holdout | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 1 | 0 |
| holdout_over | 0 | 8 | 5 | 8 | 4 | 4 | 5 | 6 | 5 | 5 |
| identity | 7 | 21 | 21 | 26 | 28 | 28 | 29 | 30 | 30 | 30 |
| injury | 831 | 825 | 780 | 828 | 778 | 784 | 835 | 840 | 746 | 780 |
| injury_aggravated | 18 | 21 | 21 | 21 | 17 | 12 | 24 | 17 | 12 | 19 |
| joint_injury | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_injury_knock | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 12 | 11 | 7 | 9 | 5 | 11 | 7 | 10 | 9 |
| june1_tender | 0 | 0 | 3 | 5 | 5 | 4 | 5 | 6 | 6 | 5 |
| knock | 478 | 487 | 489 | 484 | 501 | 517 | 515 | 465 | 477 | 500 |
| league_incident | 27 | 31 | 28 | 23 | 30 | 24 | 33 | 23 | 25 | 39 |
| league_ruling | 27 | 31 | 28 | 23 | 30 | 24 | 33 | 23 | 25 | 39 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 0 | 1 | 0 |
| negotiation | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 1 | 1 |
| offer_sheet | 0 | 0 | 1 | 0 | 2 | 3 | 2 | 0 | 0 | 1 |
| offer_sheet_matched | 0 | 0 | 1 | 0 | 2 | 3 | 2 | 0 | 0 | 1 |
| out_of_shape | 79 | 85 | 67 | 93 | 95 | 85 | 98 | 95 | 102 | 102 |
| owner_meeting | 11 | 16 | 12 | 20 | 18 | 21 | 21 | 23 | 16 | 13 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 28 | 26 | 28 | 28 | 29 | 31 | 35 | 30 | 30 |
| pick_traded | 217 | 211 | 233 | 222 | 217 | 202 | 189 | 237 | 226 | 191 |
| poach | 34 | 21 | 23 | 29 | 18 | 15 | 15 | 17 | 21 | 21 |
| poach_offer | 72 | 46 | 38 | 43 | 43 | 42 | 34 | 41 | 43 | 49 |
| poach_refused | 38 | 23 | 14 | 14 | 25 | 27 | 19 | 23 | 22 | 28 |
| position_change | 0 | 2 | 3 | 4 | 3 | 0 | 2 | 4 | 2 | 4 |
| potential_loss | 42 | 52 | 66 | 47 | 51 | 52 | 58 | 49 | 53 | 48 |
| practice_injury | 83 | 79 | 95 | 80 | 76 | 66 | 89 | 88 | 89 | 89 |
| practice_injury_knock | 56 | 45 | 46 | 60 | 54 | 55 | 48 | 54 | 53 | 69 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 138 | 131 | 128 | 108 | 107 | 108 | 113 | 129 | 117 | 125 |
| protect | 224 | 171 | 158 | 154 | 132 | 105 | 152 | 227 | 171 | 126 |
| ps_promoted | 35 | 18 | 11 | 10 | 19 | 23 | 15 | 15 | 18 | 19 |
| ps_raise | 3 | 5 | 3 | 4 | 6 | 4 | 4 | 8 | 4 | 9 |
| release | 528 | 340 | 337 | 336 | 296 | 353 | 330 | 310 | 308 | 314 |
| release_ps | 23 | 40 | 52 | 63 | 66 | 68 | 72 | 60 | 66 | 60 |
| report_caught | 14 | 15 | 12 | 11 | 12 | 11 | 13 | 10 | 9 | 14 |
| report_reaction | 87 | 91 | 88 | 96 | 88 | 85 | 102 | 86 | 91 | 82 |
| reputation | 6 | 48 | 40 | 14 | 17 | 22 | 12 | 19 | 13 | 22 |
| reserve_did_not_report | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 1 | 0 |
| reserve_injured_reserve | 274 | 268 | 261 | 247 | 251 | 258 | 275 | 286 | 242 | 278 |
| restructure | 5 | 3 | 6 | 1 | 2 | 9 | 3 | 2 | 8 | 4 |
| retire | 41 | 152 | 148 | 122 | 106 | 117 | 121 | 137 | 179 | 157 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 5 | 3 | 6 | 6 | 5 | 12 | 6 | 6 | 5 |
| role_voided | 0 | 0 | 0 | 1 | 3 | 1 | 1 | 2 | 5 | 0 |
| rookie_holdout | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 1 | 0 |
| room_extension | 0 | 4 | 0 | 19 | 7 | 16 | 8 | 5 | 6 | 7 |
| schemes_set | 0 | 0 | 2 | 1 | 3 | 2 | 1 | 1 | 3 | 2 |
| scuffle | 0 | 7 | 4 | 1 | 4 | 0 | 0 | 0 | 2 | 0 |
| sign | 176 | 810 | 974 | 981 | 1005 | 1121 | 1149 | 1165 | 1063 | 1149 |
| sign_ps | 517 | 520 | 523 | 524 | 522 | 525 | 528 | 532 | 534 | 536 |
| stash_returned | 90 | 93 | 99 | 94 | 96 | 94 | 86 | 97 | 102 | 90 |
| tag | 253 | 235 | 221 | 221 | 216 | 226 | 216 | 227 | 219 | 223 |
| tag_broken | 0 | 1 | 0 | 1 | 1 | 1 | 0 | 1 | 1 | 1 |
| tag_exclusive | 0 | 2 | 1 | 2 | 2 | 2 | 4 | 5 | 4 | 6 |
| tag_extension | 0 | 20 | 13 | 9 | 7 | 4 | 7 | 5 | 9 | 7 |
| tag_franchise | 0 | 24 | 20 | 13 | 15 | 15 | 18 | 15 | 18 | 35 |
| tag_transition | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 |
| talks_walked | 0 | 2 | 3 | 5 | 4 | 7 | 3 | 4 | 3 | 7 |
| team_bonding | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| tender | 0 | 176 | 201 | 219 | 285 | 264 | 280 | 297 | 311 | 548 |
| three_team_trade | 1 | 2 | 3 | 1 | 3 | 1 | 0 | 3 | 3 | 3 |
| trade | 68 | 54 | 54 | 58 | 53 | 50 | 43 | 69 | 68 | 45 |
| trade_acquire | 110 | 85 | 103 | 98 | 95 | 90 | 72 | 126 | 118 | 84 |
| trade_request | 6 | 25 | 10 | 13 | 10 | 19 | 14 | 33 | 14 | 12 |
| trade_request_public | 1 | 3 | 2 | 2 | 2 | 2 | 0 | 3 | 1 | 4 |
| trade_request_withdrawn | 3 | 7 | 16 | 10 | 13 | 11 | 13 | 30 | 14 | 11 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 201 | 186 | 181 | 173 | 176 | 182 | 190 | 177 | 180 |
| verbal_agreement | 0 | 10 | 7 | 6 | 8 | 8 | 7 | 7 | 6 | 16 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| visit | 18 | 117 | 94 | 127 | 88 | 88 | 93 | 66 | 72 | 81 |
| visit_declined | 9 | 27 | 14 | 38 | 26 | 17 | 22 | 21 | 12 | 8 |
| waive | 914 | 1187 | 1385 | 1423 | 1460 | 1471 | 1472 | 1546 | 1475 | 1610 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 3 | 0 | 8 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 3 |
| Philadelphia Founders | 62 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 61 | 0 (0) | 2 | 0 | 8 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 4 | 0 | 7 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 5 | 0 | 1 |
| Miami Sol | 63 | 0 (0) | 10 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 3 |
| Carolina Charm | 62 | 0 (0) | 4 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 5 |
| London Swans | 62 | 0 (0) | 8 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 5 | 0 | 6 |
| Paris Lumière | 63 | 0 (0) | 8 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 3 |
| Chicago Blizzard | 63 | 0 (0) | 4 | 0 | 4 |
| Detroit Chrome | 62 | 0 (0) | 6 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 4 |
| Cincinnati Monarchs | 63 | 0 (0) | 8 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 5 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 2 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 4 | 0 | 5 |
| Houston Slicks | 62 | 0 (0) | 3 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 3 |
| Mexico City Quetzales | 63 | 0 (0) | 4 | 0 | 5 |
| Los Angeles Comets | 62 | 0 (0) | 2 | 0 | 7 |
| Bay Area Fog | 63 | 0 (0) | 1 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 62 | 0 (0) | 5 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 15 2037 | expiring_reminder |  | 27 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Feb 22 2037 | expiring_reminder |  | 27 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 1 2037 | expiring_reminder |  | 27 expiring contracts to decide before Mar 8 2037: re-sign, tag, tender or let walk |
| Mar 8 2037 | expiring_decision | Oliver Sherard | re-sign: worth his ask ($4.5M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Danny Halburn | re-sign: worth his ask ($4.1M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Giovanni Medmont | re-sign: worth his ask ($38.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Terry Lockbrook | re-sign: worth his ask ($35.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Danny Norstone | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Lee Waller | re-sign: worth his ask ($32.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Lawrence Ruthurst | re-sign: worth his ask ($35.0M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinron Hazelburn | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Kerell Saxman | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Joaquin Lucas | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Trelon Fairland | re-sign: worth his ask ($13.4M a year for 6) over the next four seasons |
| Mar 8 2037 | expiring_decision | Adam Blackland | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Ralen Alcott | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Shanvaun Wilkins | re-sign: worth his ask ($18.3M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Xzavier Hernandez | re-sign: worth his ask ($1.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Duke Fenlow | re-sign: worth his ask ($14.2M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Marvon Darstone | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | DeVin Aldard | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Quinvon Fairberg | re-sign: worth his ask ($14.9M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kenvaun Hartbrook | re-sign: worth his ask ($3.7M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kejuan Ridgecombe | re-sign: worth his ask ($6.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmarcus Baker | re-sign: worth his ask ($5.0M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Chris Kirkings | re-sign: worth his ask ($2.0M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Viliami Hazelham | re-sign: worth his ask ($21.5M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kenarius Stonewin | re-sign: worth his ask ($4.2M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Yaw Mbeki | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Torrey Wenby | re-sign: worth his ask ($2.5M a year for 3) over the next four seasons |
| Mar 9 2037 | talks_walked | Kenvaun Hartbrook | 0 lowballs |
| Mar 9 2037 | extension | Darmarcus Baker | Extension: adds 4 years; new money $19.4M ($1.0M signing bonus) ($4.8M a year) |
| Mar 9 2037 | tender | Yaw Mbeki | erfa: $2135K |
| Mar 9 2037 | tender | Adam Blackland | first_round: $15702K |
| Mar 9 2037 | tender | DeVin Aldard | first_round: $15702K |
| Mar 9 2037 | tender | Quinron Hazelburn | erfa: $2135K |
| Mar 9 2037 | tender | Joaquin Lucas | erfa: $2010K |
| Mar 9 2037 | tender | Marvon Darstone | erfa: $2010K |
| Mar 9 2037 | tender | Kerell Saxman | erfa: $2010K |
| Mar 9 2037 | verbal_agreement | Jim Newworth | agreed terms: $4832K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
