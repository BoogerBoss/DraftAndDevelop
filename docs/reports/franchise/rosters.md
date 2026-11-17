# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 88 | 93 | 114 | 109 | 108 | 122 | 104 | 111 | 96 | 127 |
| all_league | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| cash_floor | 0 | 0 | 0 | 0 | 20 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 213 | 167 | 134 | 158 | 101 | 143 | 146 | 131 | 107 | 133 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 590 | 871 | 967 | 984 | 963 | 986 | 966 | 957 | 971 | 986 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| contract_expired | 0 | 278 | 294 | 304 | 334 | 358 | 328 | 364 | 356 | 375 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 |
| elevate | 263 | 245 | 238 | 304 | 335 | 279 | 309 | 289 | 276 | 271 |
| extension | 0 | 132 | 124 | 129 | 133 | 156 | 111 | 112 | 111 | 272 |
| futures | 319 | 320 | 319 | 319 | 320 | 319 | 319 | 320 | 320 | 320 |
| hold_in | 0 | 3 | 1 | 2 | 5 | 5 | 7 | 7 | 4 | 8 |
| holdout | 1 | 0 | 1 | 2 | 3 | 3 | 3 | 7 | 3 | 4 |
| holdout_over | 1 | 3 | 2 | 4 | 8 | 8 | 10 | 14 | 7 | 12 |
| injury | 807 | 779 | 784 | 813 | 834 | 830 | 847 | 820 | 785 | 791 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 96 | 86 | 83 | 81 | 67 | 81 | 87 | 76 | 135 |
| offer_sheet | 0 | 9 | 3 | 4 | 6 | 5 | 8 | 1 | 2 | 4 |
| offer_sheet_matched | 0 | 8 | 4 | 4 | 6 | 5 | 7 | 2 | 2 | 4 |
| pick_traded | 145 | 134 | 121 | 142 | 119 | 117 | 110 | 125 | 126 | 120 |
| poach | 2 | 0 | 1 | 4 | 1 | 5 | 0 | 2 | 3 | 4 |
| position_change | 0 | 2 | 2 | 2 | 2 | 2 | 1 | 1 | 3 | 4 |
| pro_bowl | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 |
| promote | 107 | 99 | 106 | 110 | 113 | 118 | 125 | 121 | 107 | 120 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 565 | 377 | 294 | 273 | 287 | 273 | 299 | 293 | 288 | 302 |
| release_ps | 94 | 110 | 106 | 103 | 108 | 102 | 100 | 101 | 114 | 100 |
| reputation | 3 | 17 | 48 | 8 | 16 | 13 | 17 | 5 | 8 | 9 |
| reserve_did_not_report | 1 | 0 | 1 | 2 | 3 | 3 | 3 | 7 | 3 | 4 |
| reserve_injured_reserve | 188 | 205 | 216 | 211 | 213 | 245 | 220 | 210 | 196 | 228 |
| restructure | 9 | 2 | 2 | 1 | 10 | 28 | 66 | 11 | 24 | 22 |
| retire | 0 | 66 | 61 | 62 | 72 | 75 | 82 | 77 | 74 | 66 |
| returns_to_school | 49 | 38 | 44 | 48 | 54 | 42 | 56 | 54 | 42 | 46 |
| sign | 59 | 658 | 593 | 621 | 655 | 697 | 636 | 674 | 678 | 699 |
| sign_ps | 522 | 529 | 532 | 536 | 542 | 544 | 544 | 544 | 544 | 544 |
| tag | 238 | 215 | 220 | 221 | 220 | 222 | 223 | 223 | 224 | 223 |
| tag_franchise | 0 | 10 | 13 | 16 | 19 | 23 | 18 | 19 | 19 | 26 |
| tender | 0 | 151 | 157 | 191 | 295 | 201 | 230 | 218 | 224 | 444 |
| trade | 26 | 21 | 10 | 32 | 12 | 9 | 12 | 11 | 14 | 11 |
| trade_acquire | 26 | 21 | 10 | 32 | 12 | 9 | 12 | 11 | 14 | 11 |
| udfa | 320 | 271 | 331 | 314 | 316 | 314 | 332 | 306 | 322 | 332 |
| untag | 0 | 203 | 188 | 193 | 198 | 199 | 197 | 206 | 200 | 202 |
| verbal_agreement | 0 | 9 | 10 | 5 | 5 | 5 | 2 | 4 | 2 | 5 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| waive | 803 | 1038 | 1101 | 1142 | 1064 | 1129 | 1112 | 1088 | 1078 | 1119 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 6 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 1 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 1 | 0 | 0 |
| Baltimore Harbormasters | 63 | 0 (0) | 9 | 0 | 2 |
| Pittsburgh Forge | 63 | 0 (0) | 2 | 0 | 2 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 5 |
| Miami Sol | 63 | 0 (0) | 5 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 2 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 1 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 2 |
| London Swans | 63 | 0 (0) | 5 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 3 | 0 | 7 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 1 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 3 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 7 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 2 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 1 | 0 | 3 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 8 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 14 2036 | activate | Demario Stoneford |  |
| Dec 21 2036 | elevate | Roosevelt Lockdale |  |
| Dec 21 2036 | injury | Quincy Hazelcott | 2 game(s) |
| Dec 21 2036 | waive | Braxton Hardaway | made room for an IR return |
| Dec 21 2036 | activate | Noel Medman |  |
| Dec 22 2036 | cleared_waivers | Braxton Hardaway |  |
| Dec 28 2036 | elevate | Roosevelt Lockdale |  |
| Dec 28 2036 | elevate | Baylor Sherlow |  |
| Dec 28 2036 | injury | Mateo Haybrook | 17 game(s) |
| Dec 28 2036 | injury | Trevaun Cranbrook | 4 game(s) |
| Dec 28 2036 | reserve_injured_reserve | Mateo Haybrook |  |
| Dec 28 2036 | reserve_injured_reserve | Trevaun Cranbrook |  |
| Dec 28 2036 | activate | Quinshawn Whitstone |  |
| Dec 28 2036 | promote | Benicio Halfield |  |
| Feb 9 2037 | futures | Tremond Greenwell |  |
| Feb 9 2037 | futures | DeVon Bircher |  |
| Feb 9 2037 | futures | Baylor Sherlow |  |
| Feb 9 2037 | futures | Jeffrey Brightwell |  |
| Feb 9 2037 | futures | DaRick Manssley |  |
| Feb 9 2037 | futures | Trejuan Birchard |  |
| Feb 9 2037 | futures | Gilbert Temman |  |
| Feb 9 2037 | futures | Demarcus Hardin |  |
| Feb 9 2037 | futures | Lance Gladward |  |
| Feb 9 2037 | futures | Roosevelt Lockdale |  |
| Feb 9 2037 | release_ps | Marmarcus Highcombe | season over |
| Feb 10 2037 | pro_bowl | Damari Knightton | DL |
| Feb 10 2037 | pro_bowl | Ronald Whitwick | DL |
| Feb 10 2037 | pro_bowl | Ravin Fairmont | QB |
| Mar 9 2037 | extension | Marandre Falell | 2 more years at $54.9M a year |
| Mar 9 2037 | negotiation | Akeem Rodgers | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Hayden Kelell | won't re-sign: cooling-off: signed on Nov 16 2036 |
| Mar 9 2037 | negotiation | Clinton Woodland | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | negotiation | Quinshawn Whitstone | won't re-sign: cooling-off: signed on Oct 19 2036 |
| Mar 9 2037 | tender | Callum Lawson | erfa: $1710K |
| Mar 9 2037 | tender | Quinvonte Cartwell | first_round: $15667K |
| Mar 9 2037 | tender | Deandre Talcombe | erfa: $1570K |
| Mar 9 2037 | tender | Benicio Halfield | erfa: $1500K |
| Mar 9 2037 | tender | Quinshawn Whitstone | erfa: $1500K |
| Mar 9 2037 | tender | LaQuan Cannon | erfa: $1500K |
| Mar 9 2037 | tender | Clinton Woodland | erfa: $1500K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
