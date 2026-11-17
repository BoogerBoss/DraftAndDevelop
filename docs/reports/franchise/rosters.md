# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 156 | 151 | 162 | 153 | 148 | 149 | 164 | 154 | 144 | 138 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 215 | 133 | 171 | 145 | 153 | 177 | 194 | 156 | 238 | 221 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 628 | 894 | 975 | 990 | 1033 | 977 | 1018 | 943 | 1012 | 971 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 28 | 32 | 29 |
| contract_expired | 0 | 283 | 270 | 283 | 339 | 363 | 419 | 420 | 427 | 439 |
| core_extension | 14 | 15 | 25 | 33 | 11 | 14 | 20 | 15 | 15 | 23 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 282 | 282 | 253 | 282 | 281 | 303 | 281 | 272 | 269 | 322 |
| escalator | 0 | 0 | 0 | 1 | 0 | 2 | 0 | 0 | 0 | 1 |
| extension | 15 | 213 | 173 | 157 | 179 | 136 | 127 | 130 | 133 | 303 |
| facility_decline | 0 | 0 | 0 | 26 | 16 | 0 | 19 | 11 | 0 | 2 |
| front_load | 18 | 108 | 92 | 88 | 28 | 15 | 12 | 12 | 21 | 19 |
| futures | 316 | 318 | 318 | 315 | 317 | 319 | 318 | 319 | 314 | 318 |
| hold_in | 3 | 1 | 3 | 3 | 6 | 4 | 8 | 11 | 12 | 10 |
| holdout | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| holdout_over | 3 | 1 | 3 | 3 | 6 | 4 | 8 | 11 | 13 | 10 |
| injury | 807 | 785 | 786 | 830 | 851 | 839 | 847 | 824 | 783 | 800 |
| injury_aggravated | 12 | 10 | 12 | 20 | 7 | 9 | 20 | 11 | 19 | 18 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 103 | 88 | 95 | 83 | 70 | 84 | 100 | 113 | 176 |
| offer_sheet | 0 | 3 | 1 | 3 | 5 | 5 | 4 | 2 | 1 | 2 |
| offer_sheet_matched | 0 | 3 | 1 | 3 | 4 | 4 | 4 | 2 | 1 | 2 |
| pick_traded | 255 | 231 | 221 | 242 | 223 | 190 | 205 | 227 | 245 | 247 |
| poach | 3 | 0 | 2 | 4 | 2 | 4 | 3 | 5 | 6 | 4 |
| position_change | 0 | 1 | 2 | 2 | 4 | 1 | 1 | 1 | 3 | 2 |
| practice_injury | 64 | 74 | 75 | 67 | 58 | 47 | 51 | 67 | 67 | 66 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 130 | 124 | 137 | 135 | 126 | 111 | 146 | 132 | 140 | 125 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 558 | 383 | 321 | 268 | 292 | 271 | 311 | 311 | 322 | 295 |
| release_ps | 74 | 90 | 78 | 86 | 99 | 110 | 77 | 88 | 84 | 97 |
| report_fine | 7 | 16 | 10 | 15 | 19 | 17 | 12 | 12 | 12 | 11 |
| report_reaction | 98 | 93 | 83 | 94 | 102 | 112 | 87 | 81 | 75 | 81 |
| reputation | 5 | 40 | 55 | 18 | 20 | 18 | 17 | 13 | 11 | 14 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| reserve_injured_reserve | 297 | 278 | 307 | 311 | 281 | 292 | 311 | 320 | 283 | 288 |
| restructure | 9 | 8 | 20 | 21 | 57 | 44 | 34 | 32 | 28 | 23 |
| retire | 1 | 115 | 116 | 106 | 127 | 98 | 128 | 122 | 160 | 139 |
| returns_to_school | 49 | 38 | 44 | 49 | 54 | 41 | 56 | 54 | 42 | 47 |
| sign | 106 | 649 | 611 | 586 | 695 | 685 | 760 | 730 | 757 | 753 |
| sign_ps | 523 | 532 | 535 | 540 | 544 | 544 | 544 | 544 | 544 | 544 |
| tag | 240 | 216 | 221 | 223 | 222 | 217 | 220 | 223 | 222 | 222 |
| tag_broken | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 |
| tag_franchise | 0 | 14 | 18 | 17 | 18 | 19 | 14 | 14 | 17 | 24 |
| tender | 0 | 94 | 124 | 211 | 289 | 198 | 200 | 230 | 251 | 475 |
| trade | 82 | 78 | 58 | 69 | 69 | 49 | 58 | 62 | 83 | 74 |
| trade_acquire | 137 | 137 | 93 | 109 | 96 | 81 | 88 | 94 | 138 | 116 |
| udfa | 320 | 271 | 331 | 314 | 315 | 315 | 333 | 305 | 322 | 332 |
| untag | 0 | 202 | 179 | 192 | 190 | 186 | 189 | 198 | 190 | 180 |
| verbal_agreement | 0 | 11 | 5 | 3 | 2 | 1 | 2 | 3 | 2 | 7 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 843 | 1027 | 1146 | 1135 | 1186 | 1154 | 1212 | 1099 | 1250 | 1192 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 3 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 1 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 2 |
| Baltimore Harbormasters | 63 | 0 (0) | 9 | 0 | 3 |
| Pittsburgh Forge | 63 | 0 (0) | 4 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 4 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 6 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 2 |
| London Swans | 63 | 0 (0) | 6 | 0 | 6 |
| Munich Monks | 63 | 0 (0) | 3 | 0 | 3 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 6 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 7 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 1 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 0 | 0 | 5 |
| Kansas City Twisters | 63 | 0 (0) | 4 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 6 | 0 | 8 |
| Las Vegas Neon | 63 | 0 (0) | 6 | 0 | 6 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 7 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 3 |
| Los Angeles Comets | 61 | 0 (0) | 5 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 5 |
| Seattle Evergreens | 63 | 0 (0) | 7 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 14 2036 | injury | Ladarius Edmont | hamstring, 1 game(s) (team sees 0-3) |
| Dec 14 2036 | waive | Zach Bradmont | made room for an IR return |
| Dec 14 2036 | activate | Jaylen Kingsburn |  |
| Dec 15 2036 | cleared_waivers | Zach Bradmont |  |
| Dec 21 2036 | injury | Treante Burer | back, 8 game(s) (team sees 6-9) |
| Dec 21 2036 | reserve_injured_reserve | Treante Burer |  |
| Dec 21 2036 | promote | Penei Chestercombe |  |
| Dec 28 2036 | injury | Elias Wiśniewski | hamstring, 5 game(s) (team sees 3-6) |
| Dec 28 2036 | injury | Tremaine Wilcombe | knee, 2 game(s) (team sees 1-4) |
| Dec 28 2036 | reserve_injured_reserve | Elias Wiśniewski |  |
| Dec 28 2036 | activate | Gage Evermore |  |
| Feb 9 2037 | futures | Herman Edell |  |
| Feb 9 2037 | futures | Desmond Foxsley |  |
| Feb 9 2037 | futures | Treshawn Harlan |  |
| Feb 9 2037 | futures | Devon Blacker |  |
| Feb 9 2037 | futures | LaJuan Sumdale |  |
| Feb 9 2037 | futures | Damon Wenhurst |  |
| Feb 9 2037 | futures | Odell Drumell |  |
| Feb 9 2037 | futures | Jayvaun Hodges |  |
| Feb 9 2037 | futures | Tershawn Ashfield |  |
| Feb 9 2037 | futures | Kofi Asante |  |
| Feb 10 2037 | pro_bowl | Amos Dalmore | CB |
| Mar 9 2037 | extension | Lane Aldings | 2 more years at $21.2M a year |
| Mar 9 2037 | extension | Jaylen Kingsburn | 5 more years at $9.40M a year |
| Mar 9 2037 | extension | Shanquan Sutland | 5 more years at $7.70M a year |
| Mar 9 2037 | negotiation | Kasey Wenhurst | won't re-sign: cooling-off: signed on Oct 12 2036 |
| Mar 9 2037 | negotiation | DeJuan Bellamy | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | extension | Ladarius Edmont | 3 more years at $14.9M a year |
| Mar 9 2037 | extension | Wallace Key | 3 more years at $10.1M a year |
| Mar 9 2037 | negotiation | Victor Bramdale | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Penei Chestercombe | won't re-sign: cooling-off: signed on Dec 21 2036 |
| Mar 9 2037 | negotiation | Brody Ralby | won't re-sign: cooling-off: signed on Oct 12 2036 |
| Mar 9 2037 | negotiation | Deacon Blackmore | won't re-sign: cooling-off: signed on Nov 16 2036 |
| Mar 9 2037 | tender | Montez Garrcott | erfa: $2005K |
| Mar 9 2037 | tender | Shanandre Morsley | erfa: $1880K |
| Mar 9 2037 | tender | Adrian Wadton | erfa: $1880K |
| Mar 9 2037 | tender | Preston Dalward | erfa: $2005K |
| Mar 9 2037 | tender | Trelon Halhurst | erfa: $1880K |
| Mar 9 2037 | tender | Penei Chestercombe | erfa: $1880K |
| Mar 9 2037 | tender | Deacon Blackmore | erfa: $1880K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
