# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 124 | 140 | 115 | 145 | 107 | 123 | 134 | 129 | 107 | 144 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 275 | 292 | 286 | 280 | 268 | 278 | 291 | 286 | 255 | 312 |
| brawl | 0 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 0 | 0 |
| camp_injury | 31 | 35 | 39 | 34 | 26 | 32 | 34 | 36 | 28 | 46 |
| camp_injury_knock | 16 | 15 | 21 | 17 | 18 | 11 | 9 | 22 | 19 | 23 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 151 | 204 | 224 | 293 | 285 | 286 | 365 | 256 | 369 | 368 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 754 | 1004 | 1204 | 1204 | 1183 | 1202 | 1204 | 1186 | 1132 | 1168 |
| college_injury | 7 | 3 | 11 | 6 | 2 | 12 | 6 | 13 | 7 | 11 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 4 | 14 | 17 | 13 | 21 | 18 | 21 | 14 | 11 | 11 |
| conduct_fine | 107 | 120 | 136 | 120 | 119 | 119 | 120 | 141 | 130 | 146 |
| contract_expired | 0 | 417 | 446 | 445 | 473 | 502 | 523 | 484 | 460 | 458 |
| core_extension | 5 | 8 | 5 | 16 | 12 | 10 | 9 | 5 | 6 | 3 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 292 | 291 | 292 | 293 | 292 | 291 | 293 | 291 |
| elevate | 204 | 207 | 180 | 168 | 199 | 174 | 162 | 214 | 168 | 176 |
| escalator | 0 | 0 | 0 | 2 | 2 | 1 | 1 | 0 | 1 | 1 |
| escalator_earned | 0 | 0 | 2 | 8 | 12 | 15 | 13 | 10 | 8 | 6 |
| exit_interview | 84 | 106 | 99 | 87 | 97 | 98 | 98 | 98 | 99 | 102 |
| expiring_decision | 0 | 666 | 755 | 753 | 851 | 864 | 911 | 883 | 861 | 1698 |
| expiring_reminder | 416 | 448 | 448 | 448 | 480 | 448 | 448 | 448 | 448 | 480 |
| extension | 19 | 163 | 163 | 150 | 152 | 145 | 153 | 142 | 149 | 243 |
| facility_order | 0 | 21 | 22 | 20 | 21 | 23 | 27 | 26 | 24 | 21 |
| facility_ready | 0 | 21 | 22 | 20 | 21 | 23 | 27 | 26 | 24 | 21 |
| flagrant_fine | 132 | 119 | 114 | 140 | 129 | 131 | 112 | 101 | 130 | 134 |
| front_load | 43 | 55 | 103 | 172 | 148 | 135 | 143 | 124 | 126 | 105 |
| futures | 317 | 319 | 317 | 317 | 317 | 318 | 313 | 320 | 319 | 315 |
| gm_fired | 3 | 4 | 4 | 4 | 5 | 2 | 7 | 6 | 3 | 3 |
| hc_fired | 0 | 2 | 3 | 2 | 4 | 1 | 5 | 4 | 1 | 1 |
| hold_in | 0 | 3 | 1 | 1 | 3 | 2 | 5 | 1 | 2 | 3 |
| holdout | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| holdout_over | 0 | 3 | 1 | 1 | 3 | 2 | 6 | 1 | 2 | 3 |
| identity | 6 | 21 | 22 | 22 | 23 | 23 | 23 | 28 | 25 | 29 |
| injury | 815 | 802 | 796 | 816 | 790 | 800 | 833 | 823 | 747 | 788 |
| injury_aggravated | 25 | 19 | 22 | 15 | 20 | 11 | 21 | 15 | 13 | 21 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| joint_practice | 11 | 13 | 11 | 10 | 8 | 6 | 7 | 6 | 8 | 7 |
| june1_tender | 0 | 0 | 1 | 7 | 7 | 12 | 8 | 6 | 8 | 6 |
| knock | 494 | 497 | 478 | 497 | 489 | 511 | 519 | 476 | 486 | 488 |
| league_incident | 32 | 36 | 30 | 24 | 28 | 25 | 33 | 25 | 25 | 41 |
| league_ruling | 32 | 36 | 30 | 24 | 28 | 25 | 33 | 25 | 25 | 41 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| minicamp_absence | 0 | 1 | 0 | 0 | 0 | 1 | 2 | 0 | 0 | 0 |
| negotiation | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| offer_sheet | 0 | 0 | 0 | 1 | 2 | 3 | 1 | 0 | 0 | 1 |
| offer_sheet_matched | 0 | 0 | 0 | 1 | 2 | 2 | 1 | 0 | 0 | 1 |
| out_of_shape | 80 | 68 | 85 | 87 | 91 | 79 | 87 | 99 | 119 | 82 |
| owner_meeting | 12 | 18 | 21 | 19 | 21 | 15 | 18 | 18 | 14 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 28 | 30 | 29 | 29 | 30 | 31 | 28 | 26 | 27 |
| pick_traded | 268 | 230 | 210 | 213 | 259 | 191 | 199 | 236 | 248 | 237 |
| poach | 7 | 3 | 1 | 5 | 5 | 3 | 3 | 1 | 3 | 3 |
| position_change | 0 | 3 | 3 | 2 | 0 | 0 | 1 | 2 | 3 | 3 |
| potential_loss | 42 | 56 | 64 | 42 | 48 | 60 | 52 | 49 | 46 | 40 |
| practice_injury | 95 | 89 | 91 | 72 | 89 | 95 | 66 | 92 | 84 | 95 |
| practice_injury_knock | 43 | 53 | 50 | 52 | 47 | 51 | 56 | 66 | 44 | 68 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 134 | 123 | 137 | 120 | 126 | 122 | 134 | 130 | 130 | 130 |
| protect | 243 | 135 | 150 | 113 | 75 | 165 | 154 | 178 | 108 | 73 |
| release | 502 | 285 | 298 | 234 | 262 | 238 | 223 | 237 | 285 | 274 |
| release_ps | 59 | 78 | 69 | 83 | 78 | 83 | 81 | 83 | 85 | 89 |
| report_caught | 9 | 18 | 9 | 12 | 14 | 9 | 13 | 14 | 11 | 16 |
| report_reaction | 102 | 89 | 93 | 91 | 85 | 85 | 86 | 77 | 78 | 84 |
| reputation | 4 | 42 | 47 | 12 | 19 | 16 | 19 | 22 | 24 | 16 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| reserve_injured_reserve | 249 | 275 | 269 | 268 | 250 | 265 | 274 | 268 | 241 | 284 |
| restructure | 7 | 11 | 14 | 1 | 5 | 10 | 4 | 2 | 22 | 19 |
| retire | 26 | 151 | 142 | 133 | 122 | 108 | 126 | 134 | 170 | 138 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| role_broken | 0 | 5 | 1 | 4 | 7 | 4 | 7 | 8 | 7 | 5 |
| role_voided | 0 | 1 | 1 | 0 | 5 | 4 | 1 | 1 | 3 | 1 |
| room_extension | 0 | 0 | 3 | 5 | 11 | 9 | 12 | 13 | 16 | 5 |
| scuffle | 0 | 2 | 2 | 1 | 1 | 4 | 0 | 0 | 2 | 2 |
| sign | 152 | 823 | 989 | 890 | 977 | 974 | 971 | 945 | 897 | 939 |
| sign_ps | 517 | 523 | 524 | 525 | 526 | 526 | 531 | 534 | 537 | 537 |
| tag | 254 | 230 | 231 | 219 | 210 | 218 | 210 | 235 | 228 | 231 |
| tag_broken | 0 | 0 | 0 | 0 | 1 | 0 | 2 | 1 | 0 | 1 |
| tag_exclusive | 0 | 2 | 1 | 1 | 3 | 1 | 2 | 2 | 2 | 6 |
| tag_extension | 0 | 16 | 9 | 5 | 8 | 7 | 4 | 6 | 7 | 6 |
| tag_franchise | 0 | 24 | 17 | 12 | 16 | 17 | 15 | 20 | 18 | 28 |
| tag_transition | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| talks_walked | 1 | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 0 | 1 |
| team_bonding | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| tender | 0 | 144 | 187 | 201 | 279 | 268 | 285 | 295 | 297 | 557 |
| trade | 108 | 68 | 57 | 60 | 81 | 44 | 45 | 81 | 80 | 85 |
| trade_acquire | 177 | 97 | 98 | 106 | 131 | 78 | 77 | 136 | 115 | 141 |
| trade_request | 9 | 15 | 18 | 7 | 12 | 13 | 12 | 26 | 14 | 17 |
| trade_request_withdrawn | 3 | 11 | 13 | 13 | 10 | 10 | 8 | 19 | 9 | 16 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 199 | 198 | 179 | 171 | 166 | 168 | 159 | 183 | 191 |
| verbal_agreement | 0 | 13 | 8 | 5 | 8 | 8 | 8 | 4 | 8 | 16 |
| verbal_fell_through | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| visit | 16 | 133 | 90 | 108 | 98 | 81 | 81 | 71 | 70 | 64 |
| visit_declined | 10 | 33 | 35 | 44 | 27 | 25 | 23 | 17 | 11 | 15 |
| waive | 905 | 1208 | 1428 | 1497 | 1468 | 1488 | 1569 | 1442 | 1501 | 1536 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 62 | 0 (0) | 5 | 0 | 7 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 3 |
| Philadelphia Founders | 63 | 0 (0) | 5 | 0 | 3 |
| Toronto Voyageurs | 63 | 0 (0) | 4 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 5 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 6 | 0 | 3 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 2 |
| Miami Sol | 63 | 0 (0) | 3 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 3 | 0 | 4 |
| London Swans | 62 | 0 (0) | 7 | 0 | 5 |
| Munich Monks | 60 | 0 (0) | 7 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 8 | 0 | 6 |
| Madrid Imperials | 63 | 0 (0) | 3 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 3 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 2 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 7 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 7 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 1 | 0 | 3 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 4 |
| Denver Prospectors | 63 | 0 (0) | 3 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 4 | 0 | 2 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 7 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 2 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 6 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 7 |
| Seattle Evergreens | 62 | 0 (0) | 6 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Mar 8 2037 | expiring_decision | Tevita Dalbrook | re-sign: worth his ask ($7.1M a year for 1) over the next four seasons |
| Mar 8 2037 | expiring_decision | Quinvon Fairberg | re-sign: worth his ask ($15.3M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Kenshawn Wardcombe | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Lyle Ramsley | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Felix Midward | re-sign: worth his ask ($5.3M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Darmarcus Redcott | re-sign: worth his ask ($8.8M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Raphael Darden | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Chandler Greenland | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Terandre Carr | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Jamel Gladbrook | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Trerick Wadings | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Simon Crawland | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Forrest Medworth | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Jayjuan Branfield | let walk: worth less to us than his price over the next four seasons |
| Mar 8 2037 | expiring_decision | Amos Brookwood | re-sign: worth his ask ($4.2M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Tymond Ralburn | re-sign: worth his ask ($2.1M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Hakeem Birchley | re-sign: worth his ask ($2.0M a year for 5) over the next four seasons |
| Mar 8 2037 | expiring_decision | Olivier Côté | re-sign: worth his ask ($3.6M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Augustus Penley | re-sign: worth his ask ($2.7M a year for 3) over the next four seasons |
| Mar 8 2037 | expiring_decision | Andre Redson | re-sign: worth his ask ($2.0M a year for 2) over the next four seasons |
| Mar 8 2037 | expiring_decision | Monroe Knightland | re-sign: worth his ask ($7.7M a year for 4) over the next four seasons |
| Mar 8 2037 | expiring_decision | Jalen Elmberg | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Dale Hatherburn | tender: a one-year tender keeps his rights cheaply |
| Mar 8 2037 | expiring_decision | Harrison Falson | re-sign: worth his ask ($3.9M a year for 1) over the next four seasons |
| Mar 9 2037 | extension | Ira Crane | Extension: adds 1 year; new money $34.7M ($11.7M signing bonus) ($34.7M a year) |
| Mar 9 2037 | extension | Anders Bridgehurst | Extension: adds 2 years; new money $27.4M ($2.5M signing bonus) ($13.7M a year) |
| Mar 9 2037 | tender | Jalen Elmberg | erfa: $2140K |
| Mar 9 2037 | tender | Trerick Wadings | original_round: $7131K |
| Mar 9 2037 | tender | Dale Hatherburn | second_round: $11275K |
| Mar 9 2037 | tender | Forrest Medworth | erfa: $2015K |
| Mar 9 2037 | tender | Jamel Gladbrook | right_of_first_refusal: $6885K |
| Mar 9 2037 | tender | Zeke Owen | erfa: $2140K |
| Mar 9 2037 | tender | Kenshawn Wardcombe | erfa: $1890K |
| Mar 9 2037 | tender | Raphael Darden | erfa: $1890K |
| Mar 9 2037 | tender | Tershawn Blackby | erfa: $2015K |
| Mar 9 2037 | tender | Shanmond Dorley | erfa: $1890K |
| Mar 9 2037 | tender | Dax Kirkell | erfa: $1890K |
| Mar 9 2037 | tender | Chandler Greenland | erfa: $1890K |
| Mar 9 2037 | waive | Dax Kirkell | cap room |
| Mar 10 2037 | cleared_waivers | Dax Kirkell |  |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
