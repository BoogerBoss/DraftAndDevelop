# Design backlog — groups and implementation order

_Written 2026-11-18 after progression (#1) was approved; Why? review moved first (Rob, same day). Numbers are the backlog numbers in 00-systems.md
"Design backlog". Each item has its own proposal in this folder (`NN-name.md`) for Rob's review; nothing in
them is current until Rob approves it._

The order follows dependencies: what the approved progression model (progression.md) needs first, then the
player model it reads, then the systems that sit on top. Items in one group are designed together because they
share data or would contradict each other if designed apart.

| # | Group | Items | Why here |
|---|---|---|---|
| **1** | **Why? review and adjustment** | #30 Why? scope | Rob 2026-11-18: first. Settles how much every explained number reveals before more screens and systems add new numbers to it. |
| **2** | **Practice, health and wear** | #22 practice types, schedule and participation · #32 rust, fatigue and wear · #33 injury impact on ratings and potential · #28 practice-report accuracy as a duty · #19 joint practices · #31 consistency | Progression's weekly step can't be built without the practice types' training lists, participation, wear, injury losses and the practice grade's noise. Joint practices are one more practice type. Consistency was held by the sim session pending a definition. |
| **3** | **Player model foundations** | #26 proficiency per position or per role · #27 align personality and hidden traits · #3 scheme knowledge for players · #4 tendencies coaching can shift (**deferred 2026-11-19**: full tendency evaluation later, more player tendencies, tendencies for coaches) | Progression's game growth trains "the ratings his role uses" (#26); practice grade reads personality and scheme understanding (#27, #3). Tendencies change through coaching, which needs the same per-rating machinery. |
| **4** | **Draft classes, prospects and fog** | #2 draft class and prospect rework · #21 draft soak · #25 when a rating becomes exact | Generates every person from stacked rolls and development dials (#2, approved 2026-11-19); busts come from scouting misses, so fog and exactness belong here; the draft soak proves it. |
| **5** | **Information display** | #24 one wording standard | Before more screens are specified, settle which scales show numbers or words and the word ladders (several later items show new data). |
| **6** | **AI judgement and the market** ("Roster and market") | #9 AI valuation rules (**approved 2026-11-20**) · #10 league moves and news (**approved 2026-11-20**) · #11 succession planner (**approved 2026-11-21**) · #12 roster management (saved depth charts + #39) (**approved 2026-11-21**) | AI GMs must value players by the new potentials and curves (#9); their moves then generate news (#10). The planner and depth charts read the same projections. #10 defines when an AI acts; #40 (group 6b) how it signs. |
| **6b** | **Contracts, signings and the other side of the table** | #40 trades, contracts, FA and signings: screens and engine (+ #50) (**approved 2026-11-21**) · #42 agents as people (**approved 2026-11-21**) · #44 GM football philosophy (**approved 2026-11-21**) · #45 contract structure and contract bets (+ #59, #64) (**approved 2026-11-21**) · #74 tendencies and styles, every position (+ #75) (**approved 2026-11-22**) · #72 contract grades and hindsight (**approved 2026-11-22**) · ~~#73 player finances~~ (merged into #45 A11, 2026-11-22) · #54 Plan mode (contract and roster scenarios) (**approved 2026-11-22**) · #58 poaching and roster games (**approved 2026-11-22**) · #81 in-season free agents and tryouts (**approved 2026-11-22**) · #82 injured-list choices and the Injuries screen (**approved 2026-11-22**) · ~~#60 tampering~~ (dropped 2026-11-22) · #61 multi-team trades (**approved 2026-11-22**) · #80 multi-year team direction (**approved 2026-11-22**, five directions) · #62 trade logic full pass (last in the group, after the others it plugs into; **review plan approved 2026-11-22**, runs once the trade code is merged) | One area: the screens and the engine (#40) first, then the people across the table (agents, GMs) and how they value a deal's parts. Scenarios (#54) run #40's cap engine on #11's plan. |
| **7** | **Locker room** (overview first: `group7-locker-room-overview.md`, 2026-11-22) | #87 the room's measures: chemistry, buy-in, voices (**approved 2026-11-23**, morale pass included) · #5 player relationships and memory (**approved 2026-11-23**) · #88 talking to players and team meetings (**approved 2026-11-23**) · #6 locker-room upside and escalation (**approved 2026-11-23**) · #7 promises with conditions (**approved 2026-11-23**) · #8 mentoring (**approved 2026-11-23**) · #41 approval groups review · #63 rumours as one system · #55 media as people · #56 player social posts | Share people, events and the storyteller; mentoring is a relationship and feeds progression's mentor multiplier. Reporters (#55) and players' posts (#56) are people and events the locker room and the media group react to. |
| **8** | **Staff and your career** | #13 staff loop · #14 analytics system (+ #52) · ~~#68 career backgrounds for everyone~~ (folded into #27, 2026-11-26) · #71 one person page for everyone (**approved 2026-11-26**) · #16 front-office job market (+ #43) · ~~#66 roster control: head coach vs GM~~ (dropped 2026-11-26) · #67 front-office trees · #77 front-office awards | All about people in the building and the job market; analytics adds a staff role. |
| **9** | **Owner and business** | #15 owner model · #49 budget and club finance (all money except player contracts; #29 sponsors folded in 2026-11-26) · ~~#79 pitching a plan~~ (dropped 2026-11-27: covered by #15 goals and #49 asks) · #78 facilities: full scoping (words, not levels) | Sponsors were placed beside the owner model; the owner sets the budget limits and #49 balances the spending. |
| **10** | **League over time and setup** | #17 cap changes (**approved 2026-11-27**) · #83 the league office (**approved 2026-11-27**) · #84 other leagues (**approved 2026-11-28**; group 10 closed) · #18 changes between seasons (**approved 2026-11-27**) · #23 league identity (rebrand, create your own team) (**approved 2026-11-27**) | The league calendar, committee and setup; long-save variety. |
| **10b** | **Players' identity and the draft** | #35 traits: full review, every person · #37 confirm archetypes (parked: finalise with #108 roles review) · #38 draft board and draft day (approved) · #76 draft grades and hindsight (approved) · #57 rating ranges by position (approved) | Traits (what he is) and archetypes (how he plays) in one model; the draft board shows both. |
| **10c** | **On-field gaps** | #47 situational football and trick plays (approved) · #48 special teams units (approved) · #46 fast mode revisit (approved; group 10c closed) | Packages and units the sim lacks, with management's depth chart and practice side; fast mode is retested after them. The sim is building #48's game side now. |
| **11** | **Long-run testing** | #20 enhanced soak test (approved 2026-11-29) | Adds checks for the systems above; the management session builds it alongside each group as they land. |
| **12** | **Labels, then player valuation review** | #70 labels and names: full review · #69 player valuation, draft and pro: full review · #85 exploit and weakness pass (Rob 2026-11-22, from #62) | Last (Rob 2026-11-21): checks every way players are valued once everything feeding it is built. |
| **13** | **Nice to have** | #65 agency business (proposal written 2026-11-22, questions open) · #56 players' posts (proposal written 2026-11-24, questions open; Rob: nice to have) · #86 trade history between teams (small; can ride with #72's build) | Rob 2026-11-22: a nice to have, end of the line. |
| **14** | **Difficulty (last)** | #51 difficulty, full review (proposal written 2026-11-29, parked) | Rob 2026-11-29: build one base version first; difficulty is adjusted from it once everything else is done. Moved from 10d. |

**Added after the order (Rob, 2026-11-19):** #34 how much each position matters on the field. It needs the 11v11
sim, so it runs on the sim's timeline rather than at a fixed place: headline cells now (the sim already plays full
even-team games), the full grid once line-play and coverage tuning settle. Its results feed group 6 (#9's positional
values and the market's position weights) and #2's draft position shifts; until then those use today's values.
Proposal: 34-position-impact.md.

**Added 2026-11-29:** #110 play events, play descriptions and the commentary booth (proposals/110-play-events-and-calls.md; **approved 2026-11-29**).
On-field and presentation, so it runs on the sim's timeline like #34, not in a management group; its text track
comes before stage 7's voice.

**Position review (2026-11-19):** star shares by position (docs/research/position-tiers.md) added to #2 §9b (elite
share, spread, class share per position), #9 §2 (value over replacement), #20 §2 (per-position watch bands) and
progression.md open point 6 (TE prime, RB decline timing, OL creep, QB watch). Odds and watch items, never caps.

**Merged 2026-11-20 (Rob):** #52 into #14, #50 into #40, #43 into #16, #39 into #12; 2026-11-21: #59 and #64 into #45.

**Added 2026-11-21 (Rob):** #54 to group 6b; #55 and #56 to group 7; #57 to group 10b (with archetypes; #34's grid uses it sooner); #58 and #59 to group 6b; #60 and #61 to group 6b.

**Parked:** fantasy-draft league start (long-term nice to have); #4 tendencies (deferred).
