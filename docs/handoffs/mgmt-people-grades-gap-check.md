# Gap check: queue items 10–14 (#44, #42, #12, #74, #72) against `main` at e424b61

_Management session, 2026-11-23. Branch `mgmt/people-and-grades`, cut from main after the `mgmt/contracts` merge.
Brief: `mgmt-6b-followups.md`. Choices made while building go in `mgmt-people-grades-inferences.md` (P1…)._

## #44 GM philosophy (queue 10)
| Design | Today | Gap |
|---|---|---|
| A1 scales seeded from the person (traits, background, mentor) + noise | `roll_philosophy` (draft.cpp): each scale N(10.5, 4.5), independent; philosophy lives on the GM (`World::gmPhilosophy`) | Seed from the GM's personality, age, a stand-in background (scouting / coaching / cap / analytics, until #68) and a mentor GM; about half lean, half noise |
| A2 positional sliders seeded from the man; theme words read from them; ±4 % a point (±8 % at the ends) on what he pays | sliders N(0, 0.8) per group, ±2; board ±2 points; value ×(1+0.03×pos) | Seed from background, scheme lean, mentor; theme words; slider on price limit, AI offers, extension appetite, FA price and the cap planner's buy price |
| A3 draft board = #9 value on the roster after the pick | pick score = board value + GM pos + need × 2.5 × win_now/10 + scarcity | Replace the need × win-now bonus by the value over the roster's current holder (horizon-weighted); character tolerance in the risk quantile, small-school band trust, production weight from analytics |
| A4 scheme leans per family; coach hiring; re-pick at hire; fit weight | schemes rolled once at setup from the coordinators; no AI coach hiring except `fire_gm` re-rolling a head coach | GM lean per family; when a head coach is hired his schemes are re-picked toward the GM's lean; scheme-fit weight scaled by the strength of the lean |
| A5 one or two labels, "Balanced" ~20 %, the new list, news lines per label | 6 labels, ~60 % Balanced, never read | New label rules (data), at most two, ranked by strength; news line per label on the reason table |
| A6 your GM inside your policies when delegated | your club's rolled philosophy feeds every team read | Headless: "your team" doesn't exist yet (C53 of #40); the delegated GM already uses the team's GM philosophy; log the rule, nothing to build until the user team exists |
| A7 drift ≤ ±1 a season with the pushes | none | Season-end drift with results vs expectation, his own bets (from #72's hindsight once built), the owner, analytics staff, the head coach's schemes, positional hits and misses, age; scaled by coachability, ego resists |
| Philosophy tab export | `philosophy` in the dev export (scales, labels) | Export scales, sliders, theme, scheme leans, labels, background, mentor, drift history |

## #42 agents as people (queue 11)
| Design | Today | Gap |
|---|---|---|
| ~120 agents as people, ~5 big agencies (6–10 agents each, about half the starters and most stars) | 40 hash ids (`agent_of`), style by hash | `Agent` person (name, age, career, agency, personality + mind traits, Negotiation and Relationships 1–20); client list stored on the player; save migration (each player gets an agent at load) |
| Style from personality (financial ambition, resilience, ego), hardliners | style by hash share | Style and his point inside the band from traits |
| Negotiation rating: pricing accuracy (fog for him too), consistency misreads | asks are exact | His price read: noise by Negotiation, odd misread by consistency |
| Relationships per person (agent ↔ GM), −100..+100 words, up and down events, fade a third a season, clients' view | `agentRelation` "agent\|team" −2..+2, down only | New store keyed by agent and GM person id; events both ways; fade; the old −2..+2 read becomes a mapping of the word |
| Opening ask: Close −4 %, Hostile +6 %, player's feeling (loyalty, mood) hometown discount / premium | inflation by style + leverage | Add both terms |
| Patience by resilience; close offer extra round; opening day 6 hours | built (V65, V66) | Resilience in rounds and cooling-off |
| Shopping clients to teams with needs; Shopping to-do highlighted by scouts | none | Daily shopping list per team (to-do rows with a scout flag) |
| Considering list honest or inflated by professionalism; verbal fall-through by style and honesty; steering; leaks as rumours | considering list by style / relationship; verbal by gap, loyalty, style | Professionalism in both; steering weight in signing reasons; leaks as rumours sourced "agent" with accuracy by honesty |
| Holdout and trade-request odds; permission shops him | holdouts by player traits; trade requests by player mood | Agent hardline terms in both; the agent makes the request public |
| Rookie signing timing; undrafted steering | rookies sign at once; scramble by money, opportunity, coaching | Rare delay for tough agents on top picks; steering in the scramble |
| Fog: style, hardline, honesty learned through dealings | — | Word export by knowledge; numbers for… nobody (agents are never your staff) |
| Pre-window interest word clearer with a Close agent (00 §13) | built in #40 (fog by the −2..+2 relationship) | Read the new relationship |
| Exports: Agent page, Agents list | none | `franchise-agents.json` |
| **Watch item (design session):** minimum deals at 16–18 % against 25–35 % | — | Agents' pricing accuracy and the late-bargain path should lift it; report where it lands |

## #12 roster management (queue 12)
| Design | Today | Gap |
|---|---|---|
| Locked / Set entries at every rank, with lengths (until further notice, this game, a date, until X returns) and "across packages" | `TeamDepth.overrides` "package/slot" → player, starter only | Pins: package, slot, rank, player, kind, length; migration of old overrides to rank-1 Set "until further notice" |
| Unavailable players greyed in their spot, numbering moves up; take their number back | an override for a hurt player is skipped and silently returns | Chart keeps order; the built chart (what the sim reads) drops unavailable players; the export shows the greyed spot |
| Forced review only on leaving the team / position change / dropped package | overrides never cleared | Removal on trade / release / retire / illegal / dropped package, with log lines |
| Saved charts (12, four scopes), three triggers + "Up by 21+ in the 4th" | none | Saved charts with scopes and triggers, applied before each game; the 21+ trigger goes to the sim as a second chart (integration note; the sim side is not built, so this is data and an export only) |
| A trigger that would bench a promised starter waits for you | — | To-do item instead of applying |
| Hysteresis 2 points for Auto starters | starters rebuilt from scratch each time | Keep the incumbent unless beaten by 2 |
| "Head coach sets chart", camp-opening suggestion | — | One action; the camp suggestion row |
| Snap limit tag (Full / 75 % / half / situational) | none | Tag stored and exported, carried into snap shares and the sim (`rb_share`-style use only where the sim reads it) |
| Cut-down table: keep ranking, suggested cuts, bubble, PS eligibility, claim chance word, dead money and saving, counts by position vs staff minimums | the AI cut-down runs; nothing exported | Export table |
| Daily waivers that stop when a scout flags a player; delegate / mute | waivers process daily; no flag | Scout flag per claimable player for the sample team, a to-do row, mute window |
| Roster tabs (All, Active, PS, Reserve, Waivers), counter strip | roster export by player | `franchise-roster.json` with tabs and counters |

## #74 tendencies, management side (queue 13)
| Design | Today | Gap |
|---|---|---|
| Tendencies 1–20 in the person model | 0–99 (`Player::tendencies`) | Move to 1–20; migrate saves (0–99 → 1–20 by `tendency_20`'s rule); the adapter converts with `fsim::tendency_100` |
| Seeded as odds from personality, body, prospect type, background; never ratings; ~1 in 4 against type | `tendencyLinks` from ratings (speed, arm, interceptions, hit power …) | New seeding (lean ±5 capped + a bell-curve roll); remove the rating links |
| Off-season drift with six pushes, ±1 cap | none | Season-end drift |
| Unit game-plan dials and each player's effective lean (coachability × the game-plan coach's preparation), freelancing | the sim applies `Team::plan` to the whole unit | Store dials per team; the adapter passes each player's effective tendency and leaves `plan` at 0 |
| Style label from tendencies only | `derive_archetype_from` reads ratings + tendencies | A separate style label from tendencies only; archetype stays for the build |
| Scout notes on style; scheme fit by style in #9's value | fog shows tendencies with error | Notes from the fogged tendencies; scheme style wants in schemes data, a small fit term in the projection |
| Style stats from the sim | league games don't run through the sim | Store `StyleLine` per player when a game is played through the adapter; export; the scoring report plays a seeded league through the sim (fast mode) |
| Report the league's scoring after seeding | — | A tool run on seeded teams vs the sim's 21.3 / 22.1 |

## #72 contract grades (queue 14)
| Design | Today | Gap |
|---|---|---|
| Grades at signing for every contract and trade by staff, media, fans, letters A+–F with a reason, staff surplus number | none | Grader function: value over the deal in the grader's view vs cost, against similar deals; staff (fogged, GM ego lean), media (public: overall known publicly, big names), fans (by type weights) |
| Season grades and a whole-deal grade locking at the end; injuries noted; dead money in the final | none | Hindsight each season from what he played (snaps, role grade) at market price minus cap cost |
| Your staff's grade of an offer before sending | — | `grade_offer` |
| Best / worst lists, records, the GM Deals tab | — | `franchise-grades.json` |
| Feeds: GM reputation, #44 drift, news, fans, underpaid mood | — | Drift reads the GM's hindsight; news lines on big deals and turned deals; fan confidence nudge; underpaid mood event |

## Order and splits
Built in the brief's order. #74 needs a sim game per week for style stats, which management does not play yet: style
stats are collected by a tool that plays seeded league games through the adapter (the same run gives the scoring
report), and the franchise stores whatever a played game hands back.
