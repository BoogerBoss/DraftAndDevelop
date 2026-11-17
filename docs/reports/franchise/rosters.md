# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 89 | 100 | 115 | 118 | 116 | 127 | 107 | 101 | 93 | 123 |
| all_league | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| cash_floor | 0 | 0 | 0 | 0 | 8 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 157 | 94 | 89 | 118 | 114 | 114 | 128 | 117 | 130 | 163 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 552 | 722 | 891 | 906 | 922 | 909 | 917 | 965 | 954 | 992 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| contract_expired | 0 | 253 | 277 | 339 | 363 | 432 | 435 | 486 | 533 | 538 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 |
| elevate | 261 | 257 | 261 | 297 | 301 | 303 | 349 | 307 | 327 | 304 |
| extension | 0 | 137 | 155 | 131 | 99 | 134 | 92 | 122 | 110 | 243 |
| futures | 315 | 319 | 320 | 320 | 320 | 319 | 320 | 320 | 319 | 318 |
| hold_in | 2 | 4 | 1 | 1 | 4 | 4 | 8 | 12 | 5 | 7 |
| holdout | 2 | 3 | 3 | 4 | 5 | 4 | 3 | 6 | 6 | 6 |
| holdout_over | 4 | 7 | 4 | 5 | 9 | 8 | 11 | 18 | 11 | 13 |
| injury | 807 | 773 | 787 | 817 | 858 | 832 | 863 | 816 | 778 | 798 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 103 | 81 | 59 | 56 | 60 | 48 | 76 | 68 | 88 |
| offer_sheet | 0 | 8 | 2 | 6 | 8 | 6 | 6 | 4 | 4 | 4 |
| offer_sheet_matched | 0 | 8 | 2 | 6 | 8 | 6 | 6 | 4 | 4 | 3 |
| pick_traded | 107 | 118 | 101 | 126 | 116 | 125 | 102 | 140 | 127 | 152 |
| poach | 6 | 2 | 2 | 6 | 1 | 1 | 2 | 4 | 5 | 3 |
| position_change | 0 | 0 | 3 | 2 | 2 | 1 | 0 | 1 | 3 | 4 |
| pro_bowl | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 |
| promote | 116 | 114 | 113 | 105 | 102 | 119 | 122 | 110 | 111 | 114 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 417 | 369 | 371 | 355 | 338 | 350 | 320 | 289 | 295 | 279 |
| release_ps | 86 | 89 | 97 | 104 | 114 | 102 | 100 | 109 | 98 | 100 |
| reputation | 1 | 10 | 52 | 13 | 11 | 9 | 13 | 4 | 11 | 5 |
| reserve_did_not_report | 2 | 3 | 3 | 4 | 5 | 4 | 3 | 6 | 6 | 6 |
| reserve_injured_reserve | 189 | 206 | 217 | 216 | 222 | 242 | 224 | 204 | 193 | 227 |
| restructure | 2 | 12 | 49 | 29 | 75 | 74 | 52 | 46 | 33 | 46 |
| retire | 0 | 56 | 60 | 63 | 76 | 78 | 71 | 82 | 71 | 77 |
| returns_to_school | 49 | 38 | 43 | 50 | 55 | 40 | 54 | 51 | 42 | 47 |
| sign | 53 | 641 | 765 | 847 | 910 | 960 | 898 | 1011 | 1027 | 1061 |
| sign_ps | 523 | 524 | 532 | 535 | 537 | 541 | 544 | 543 | 533 | 535 |
| tag | 244 | 215 | 212 | 201 | 197 | 196 | 196 | 204 | 198 | 198 |
| tag_franchise | 0 | 7 | 10 | 11 | 17 | 20 | 18 | 19 | 22 | 30 |
| tender | 0 | 179 | 210 | 205 | 295 | 172 | 225 | 212 | 217 | 416 |
| trade | 11 | 14 | 6 | 14 | 9 | 14 | 5 | 17 | 14 | 23 |
| trade_acquire | 11 | 14 | 6 | 14 | 9 | 14 | 5 | 17 | 14 | 23 |
| udfa | 128 | 79 | 139 | 123 | 121 | 123 | 143 | 114 | 131 | 137 |
| untag | 0 | 208 | 203 | 193 | 182 | 183 | 182 | 180 | 191 | 179 |
| verbal_agreement | 0 | 8 | 4 | 3 | 1 | 3 | 2 | 3 | 3 | 6 |
| verbal_fell_through | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| waive | 709 | 816 | 980 | 1024 | 1036 | 1023 | 1045 | 1082 | 1084 | 1155 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 62 | 0 (0) | 8 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 1 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 1 | 0 | 0 |
| Baltimore Harbormasters | 62 | 0 (0) | 10 | 0 | 2 |
| Pittsburgh Forge | 63 | 0 (0) | 3 | 0 | 1 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 5 |
| Miami Sol | 63 | 0 (0) | 5 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 2 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 2 |
| London Swans | 63 | 0 (0) | 5 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 5 | 0 | 7 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 1 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 3 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 6 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 2 |
| Las Vegas Neon | 63 | 0 (0) | 4 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 2 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 6 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 1 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 2 |
| Vancouver Orcas | 63 | 0 (0) | 3 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 14 2036 | activate | Shannon Caldcombe |  |
| Dec 21 2036 | elevate | Riley James |  |
| Dec 21 2036 | injury | Warren Benson | 2 game(s) |
| Dec 21 2036 | waive | Ramar Grant | made room for an IR return |
| Dec 21 2036 | activate | Terarius Lamwood |  |
| Dec 22 2036 | cleared_waivers | Ramar Grant |  |
| Dec 28 2036 | elevate | Mack Saxland |  |
| Dec 28 2036 | elevate | Riley James |  |
| Dec 28 2036 | injury | Mateo Haybrook | 17 game(s) |
| Dec 28 2036 | injury | Jayandre Pruitt | 4 game(s) |
| Dec 28 2036 | reserve_injured_reserve | Mateo Haybrook |  |
| Dec 28 2036 | reserve_injured_reserve | Jayandre Pruitt |  |
| Dec 28 2036 | activate | Cedric Gladwood |  |
| Dec 28 2036 | sign | Gil Gladland | 1 yr, $1665K a year |
| Feb 9 2037 | futures | Toks Stonewell |  |
| Feb 9 2037 | futures | LaJuan Sumdale |  |
| Feb 9 2037 | futures | Parker Mansfield |  |
| Feb 9 2037 | futures | Kenonte McGowan |  |
| Feb 9 2037 | futures | Mack Saxland |  |
| Feb 9 2037 | futures | Myles Granlow |  |
| Feb 9 2037 | futures | Lane Westley |  |
| Feb 9 2037 | futures | Lamarr Hartcott |  |
| Feb 9 2037 | futures | Riley James |  |
| Feb 10 2037 | pro_bowl | Tomas Farndale | DL |
| Feb 10 2037 | pro_bowl | Marandre Falell | Edge |
| Feb 10 2037 | pro_bowl | Mateo Haybrook | LB |
| Feb 10 2037 | pro_bowl | Ivan Dalden | RB |
| Mar 3 2037 | tag_franchise | Marandre Falell | $56.7M for 2037 |
| Mar 9 2037 | negotiation | Herman Aldland | won't re-sign: cooling-off: signed on Sep 21 2036 |
| Mar 9 2037 | negotiation | Elvis Deanberg | won't re-sign: cooling-off: signed on Nov 2 2036 |
| Mar 9 2037 | tender | Abdul Newby | erfa: $1500K |
| Mar 9 2037 | tender | DaMar Knightley | erfa: $1500K |
| Mar 9 2037 | tender | Elvis Deanberg | erfa: $1570K |
| Mar 9 2037 | tender | Travis Hatherstone | first_round: $15667K |
| Mar 9 2037 | tender | Herman Aldland | erfa: $1570K |
| Mar 9 2037 | tender | Gage Barkwood | erfa: $1500K |
| Mar 9 2037 | tender | Taylor Benard | first_round: $15667K |
| Mar 9 2037 | tender | Marquan Dunburn | erfa: $1500K |
| Mar 9 2037 | tender | Kemar Pickell | erfa: $1570K |
| Mar 9 2037 | tender | Cornelius Stonesley | erfa: $1500K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
