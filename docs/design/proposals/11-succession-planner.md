# #11 Succession planner — proposal

_Status: **approved by Rob 2026-11-21** with questions 1–4 and 6–7 yes and these changes: four seasons; the visual
rewritten with Rob (the scheme-shaped field with an Offence / Defence / Special teams toggle, package spots, five lines
per spot, players out of contract disappear, §2); add players to the planner from other screens (§4); the Hole bar at
the 10th-percentile starter, separate from Weak starter (§3, Q5). Group 6. Folded into 00 §16. Every number is a
placeholder to tune. Body updated to the answers 2026-12-03 (proposal review)._

## What exists today

**In the docs**
- **The idea (fm26-systems-review.md #45 and its top pick #1):** FM's Squad Planner: a future depth chart for the next
  3 seasons per position (projected starter and backup, contract end, cliff-age risk, rookie-deal and 5th-year-option
  dates, cap hit), with gaps flagged ("need by 2028") feeding the director's suggestions and the draft board. 00 backlog
  #11 names it.
- **Pieces it reads, all agreed:**
  - Cap table year by year (09 Seg 1 Transactions → Contracts; 09 5a live cap table); a team page's expiring contracts
    and cap table (6c; "figures are public, plans aren't").
  - **Needs** = position needs only, "RT: starter 33, expiring", shown where roster decisions happen (09 Layout, context
    column); a team page's top needs with urgency and why (6c).
  - Tags: Future starter, Bridge, Day 1 starter, Developing (03 R2). _#40 (2026-11-21) split tags: start roles are now
    internal **promises** (#7), not public._
  - Contracts: rookie deals 4 years drafted, 3 undrafted, 5th-year option for first-rounders with its tiers and deadline
    (03 B3, B4); RFA / ERFA by accrued seasons (03 B6); franchise and transition tags (03 B5); risk of leaving, fogged
    (03 #28).
  - Aging: per-column peak start, peak end and **one cliff age**, hidden (progression.md §6); peak end → cliff about −2 to
    −3 overall a year, after the cliff −5 to −7 (02 cliff-age row, Rob 2026-11-17). Development label (progression.md §10).
  - The player page's **peak and decline projection** (09 6a; 00 §15) and potential range.
  - Fog: potential is always a band; every player reopens each year with a band (04 #11; 00 §8); the confidence meter
    and Why? (09 6g, 6e).
  - Draft boards show team-need markers (09 5e); boards, FA and the trade finder show a "vs my starter" column (6d).
- **Nothing defines** a multi-season view or how future needs are found.

**In the code (mgmt/src)**
- No planner. Needs are crude counts: `trades.cpp` / `free_agency.cpp` `need_gap` = the roster shape minus players at
  the group aged ≤ 31; `draft.cpp` `need_bonus` = depth goal minus healthy players ≤ 31; `neediest_group` for roster
  fills. None looks at contracts ending, decline or future seasons.
- The 5th-year option decision (`ai_fifth_year_options`), rookie extension eligibility (`rookieExtensionAfterYears`),
  tenders and tags exist, so every date the planner shows is already in the data.

## Principles
1. **A view, not a new system.** It reads contracts, the depth chart, ages and your staff's projections.
2. **Projections are estimates** with the same fog as everything else (progression.md §10; 00 §8): a plain value and a
   confidence meter, wider each year ahead; the range in Why?. Hidden numbers (cliff ages, rating potentials) stay hidden.
3. **One projection engine** for your planner, AI teams' needs (#10) and AI valuation (#9). Your staff's view on your
   screen; each AI team's own view for its moves.
4. **Auto-filled, editable as a private plan.** No setup chore. Your pencil marks are private; a promise to the player (internal, #7)
   is how a plan reaches him.
5. **Flags point at decisions** ("need a LT by 2028"); dated decisions reach the to-do list, the rest stay on the page.

## The design

### 1. The projection (shared engine)
For each player, role and future season (placeholders throughout):
- **Start:** your staff's current role overall (plain value of the band) — practice reports for your players, scouting
  for others (00 §8).
- **Growth:** the potential band and the scout notes' profile and curve hints (progression.md §3–4, §10) give expected
  growth per season; the development label (Room to grow / Nearing his ceiling / In his prime …) sets the direction.
- **Decline:** the staff estimate when his decline starts and when it steepens, from his age, his position's defaults and
  the development label. The cliff age itself is never shown; the estimate can be wrong.
- **Health:** serious injuries and medical notes lower the projection and widen it (#33).
- **Band:** this year's band, plus about ±2 per season ahead, plus a share of the potential band's width for young
  players. The meter drops one block per season ahead (never below 1 once he's been scouted).
- **Team control:** each season is marked **under contract**, **team option** (5th-year option), **RFA / ERFA**
  (tender), **tag possible**, or **free agent**, from the contract and accrued seasons (03 B2–B6).

### 2. The future depth chart
**Where:** a **Plan** view (a pill in the sub-row) on **Team → Depth chart and packages** (09 Seg 1 sections; #12), so it
sits beside the live chart.

**The field (Rob 2026-11-21).** A toggle at the top: **Offence / Defence / Special teams**. The side is drawn in the
**shape of your scheme**: each spot is a position name with its players under it, laid out where they line up. A 3-4
defence:

```
                 S                    S
   CB              Mike        LB              CB
          OLB    DE     NT     DE    OLB
```

A 4-3 shows four down linemen and three linebackers; the offence shows its base personnel (e.g. 11: the line, the tight
end, the receivers split out, the QB and the back). **Package spots:** the base shape plus every extra spot your scheme
uses for about a third of snaps or more (placeholder), marked with the package: "Nickel CB", "Dime", "12 personnel TE".
A 3-4 team that lives in nickel sees eleven base spots and a twelfth, the nickel corner. Package spots get the same
flags as base spots. **Special teams** shows the specialists (K, P, LS, returners) and the special-teams core.

**Seasons:** a **season selector** above the field: this season and the next three (**4 seasons**, Rob 2026-11-20;
labelled by year: 2027 · 2028 · 2029 · 2030). Picking a season redraws the same field with that season's projection.

**Five lines under every spot, always** (Rob 2026-11-21):
- **Auto-filled** with your own players for that season, best projected first. Only players under contract or team
  control count.
- **Anyone can go on any line:** a draft pick ("2028 R1"), a prospect from your board, a trade target, a free agent, or
  one of your own players moved up or down. A placed entry stays on the line you put it on; the auto-fill fills the
  lines around it.
- **Placed entries are marked** with what they are: Pick, Prospect, Trade target, FA, Planned re-sign.
- **Fewer than five players:** the leftover lines show "Open".
- Names are short (initial and surname) so every stack fits on the field.

**Looking ahead: players out of contract disappear** (Rob 2026-11-21). In a later season, anyone whose contract has
ended and who would be an unrestricted free agent is **not shown**, so you see plainly that he is gone. The auto-filled
players move up and the best remaining one becomes the starter. If he is below the starter bar, the spot gets a
**Hole** flag and a marker naming who left: "Starter gone: J. Smith (UFA 2028)". If you have placed someone on line 1
for that season, the flag shows as planned ("Planned: 2028 R1"). Players under **team control** stay with a chip
(Option, RFA, ERFA, Tag?), and so do players you have marked to re-sign or extend.

**At each spot, under each name** (kept short so the shape stays readable):
| Item | Example | Rule |
|---|---|---|
| Projected overall | 78 ▮▮▯▯ | Plain value + meter (09 6g); range in Why? |
| Markers | contract chip "UFA after 2028" · a flag icon | From the contract; flags from §3 |

**On click or hover**, the rest:
| Item | Example | Rule |
|---|---|---|
| Contract | "Rookie deal ends 2028" · "Option year" · "RFA" · "Tag?" | Facts, no meter |
| Development word | Room to grow / In his prime / Starting to decline | progression.md §10, projected |
| Risk words | Decline risk: High · Injury risk: Moderate · Risk of leaving: Possible | Staff estimates (03 #28), fogged; risks on #24's ladder G, risk of leaving on its likelihood ladder E |
| Your marks | Planned re-sign · Let walk · Placed as Trade target | §4 |

Under the field, a **cap strip** for the selected season: committed cap, dead money, the projected cap (03 B1;
announced a year ahead once #17 lands) and room, from the existing cap table.

### 3. Flags
The planner finds needs by rules (placeholders), each with a severity by season:

| Flag | Rule | Example |
|---|---|---|
| **Hole** | Nobody projected, or the best projected player is below the league's **starter bar** at that slot that season (he'd be a backup on most teams) | "Need a LT by 2028" |
| **Weak starter** | A real starter (above the bar) but in the bottom quarter of starters league-wide | "CB2 weak in 2027" |
| **Contract cliff** | The starter's control ends and his risk of leaving is Possible or higher | "LT: Okafor's deal ends after 2028 (risk of leaving: Possible)" |
| **Decline** | Decline risk High within the window | "RB: Mason (30) likely declining by 2028" |
| **Thin** | No backup within 8 points of the starter (placeholder) at a slot | "No cover at C" |
| **Decision date** | 5th-year option deadline, rookie extension eligibility, tag window, RFA tender | "Option decision for Kade due May 2028" |

- The **starter bar** is league-relative: the **10th-percentile starter** at that position by your staff's view (Rob
  2026-11-21: tunable, and it needs tuning in the soak). Hole is a must-fix; Weak starter is an upgrade target.
- **Words for states, numbers for quality** (09 6g): severities are words (Now / Next season / 2029); projected overalls
  are numbers.
- **Where flags go:** the planner's context column (**Needs** tab, 09 Layout) lists them; the team page's needs (6c), the
  draft board's need markers (5e), free agency's and the trade finder's Needs tab read them; the director and GM use them
  for **Suggestions** (09 6g: "Draft a LT in round 1–2: Okafor's deal ends after 2028").
- **To-do only for dated decisions** (option deadlines, extension windows, tags), which already exist as to-do items;
  other flags never become to-do items (09 6g, no flood).

### 4. Your plan (pencil marks)
- **Place anyone on any line** of any spot and season (§2): one of your players ("Jones to RG in 2028"), a **draft
  pick** ("2028 R1"), a **prospect**, a **trade target** or a **free agent**; or mark a planned **re-sign**,
  **extension**, **let walk** or **cut**. Placed entries show in a pencilled style, with no projection beyond what you
  know of the player.
- **Add to the planner from other screens** (Rob 2026-11-21): any player shown elsewhere (draft board, prospect and
  player pages, free agency, the trade finder, other teams' rosters, search results) can be sent to a spot and season
  in the planner by a right-click or a button. Specifics later (#12 or #40's screens).
- **Private:** pencil marks are your notes; agents, players and AI teams never see them. **"Make it a promise"** (was
  "Make it a tag"; #40 split tags, 2026-11-21) turns a planned starter into a Future starter promise to the player,
  internal, with #7's promise rules.
- **Flags respect the plan:** a hole you have pencilled shows as "Planned: 2028 R1" in a muted style, so the flag stays
  visible but answered.
- **Cap check:** pencilled re-signings use the staff's estimated ask (fogged) in the cap strip, so you see whether the
  plan fits.

### 5. Other teams
On a **team page** (6c, Roster and depth chart tab) the same Plan field, **read-only and fogged** by your scouts, with
public contract facts and auto-filled lines only. It shows what they will need ("they need a LT by 2028"), which feeds the trade finder's likely
partners (09 5b) and the pro report (00 §8). Their plans (pencil marks, promises in mind) are never visible.

## What you see
- **Plan pill** on Team → Depth chart and packages: the scheme-shaped field with the Offence / Defence / Special teams
  toggle and the season selector, cap strip, flags in the context column's Needs tab,
  Suggestions beneath.
- **Why? on a projected overall** (09 6e): "Projected 78 in 2028 (range 73–83): now 74 (±3, OL coach practice report),
  room to grow, two seasons of growth expected, age 25 then; what would raise it: another season of reports." Contributions
  in words, no formula.
- **Why? on a flag:** the rule that fired, the inputs and the suggested actions (draft, extend, trade finder, FA list),
  each one click away.
- **Player page (6a):** the peak and decline projection uses the same engine and the same numbers.

## AI teams
Each AI team runs the same projection with **its own** view; its needs list (#10 step 1) is its planner, weighted by
its horizon (#9: a rebuild cares about 2029, a win-now team about now). This replaces the crude `need_gap` counts. AI
teams do not pencil; they act.

## Interactions
- **#9 AI valuation:** uses r_y and the projected role per season from this engine.
- **#10 league moves:** the AI needs list is this planner.
- **#12 depth charts:** this season's field is the live chart (with your Locked and Set entries); planner pencil marks never change the live
  chart.
- **progression.md / #2 / #25:** the projection's inputs (profiles, curves, bands, exactness).
- **#24 / #30 (Groups 5 and 1):** the risk words and how much Why? shows.
- **03 R2 tags (start roles now promises, #40), 03 #28 risk of leaving, 03 B3–B6 contract rules, #17 cap changes.**
- **#7 promises with conditions (Group 7):** a conditional start promise could show as a pencil mark with its target.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Calibration: actual overall a year later inside the shown range | about 75–85 % of the time (your staff, average scouts) |
| Calibration by staff quality | narrower ranges for better staff, same hit rate |
| AI teams with a starting-slot hole on opening day | ≤ 1 slot a team on average |
| Flags per team per screen | ≤ 8 at once on average (no flood) |
| Hole and Weak starter rates per team, by the starter bar | tune the 10th-percentile bar and the bottom-quarter line |

## Build notes
- One `projection` module (shared with #9 and #10): per player, role and season, median and range, plus team-control
  status; per team's view (fog).
- The Plan view's data: spots from the scheme's base formation plus package spots over the snap-share threshold
  (`planner.json`); five lines per spot, computed on open and cached weekly.
- Pencil marks stored per team (user only): placed entries per spot, line and season; never read by AI.
- Flags as data rules (`data/roster/planner.json`: starter-bar percentile, thin margin, package-spot snap share, which risk words fire).
- Replace `need_gap` / `need_bonus` / `neediest_group` with the needs list (via #10).
- Export the planner field (spots, lines, flags) for Unreal; saves migrate forward.

## Questions for Rob
1. **Four seasons** (this season + three), covering a whole rookie deal and matching #9. _Recommend yes._
2. **A Plan pill on the Depth chart screen** rather than a new screen. _Recommend yes (no new screen, one click)._
3. **Private pencil marks, with "Make it a tag" to go public.** _Recommend yes._ _(Now "Make it a promise", internal,
   after #40 split tags; see §4.)_
4. **Show other teams' rosters projected (fogged, read-only), never their plans.** _Recommend yes; it powers trade-partner hints._
5. **Starter bar = the 10th-percentile starter league-wide** by your staff's view (Rob 2026-11-21; was 25th, which
   made Hole and Weak starter the same test). Tunable; needs tuning.
6. **Flags reach the to-do list only for dated decisions.** _Recommend yes (09 6g)._
7. **Decline shown only as risk words**, never as a projected cliff age. _Recommend yes: the cliff age stays hidden._
