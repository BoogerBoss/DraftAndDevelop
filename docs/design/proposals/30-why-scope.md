# #30 Why? scope — proposal

_Status: proposal for Rob's review (2026-11-18). Group 1 of the implementation order. Not current until approved._

## What exists today
- **The panel (09 6e; 00 §15):** every explained number (ratings, overall, grades, morale, contract asks, cap
  figures, effective coach ratings, owner standing, staff recommendations) opens a **Why? drawer** on click, never
  hover. Seven parts, top to bottom: (1) definition + More info link · (2) the number and its confidence (the band
  or letter and why it's that wide) · (3) source (who, when) · (4) **up to 5 contribution lines, then Show all;
  morale and owner standing as + / − only, never a number** · (5) what changed recently and why · (6) a small history
  graph · (7) a staff suggestion with Accept. Every line links to its thing.
- **The meter opens it (09 6g):** clicking the confidence meter opens the drawer at its confidence part: the range,
  who reported it and when, how many looks, and **what would raise it**, with the action one click away.
- **Rating Why? (09 6a):** source, confidence ("±3: OL coach 14.1, 2 seasons with us"), **what changed it this season
  ("+2: practice +1, snaps +1")** and a small career graph.
- **Progression moved growth sources out (progression.md §10, approved later the same day):** "Sources of growth and
  decline on the player's Development and Health pages, not in the rating's Why?". **09 6a's "+2: practice +1, snaps
  +1" now conflicts with it** and needs tidying.
- **Effective coach ratings (04 A4; 09 6b):** the Why? shows the arithmetic: "TE technique coaching 12.5 (Technical 15,
  TE 15)", "calling plays like a 14.7 (stretched)", slider → stretch → shared average; the raw slider only in the Why?.
- **Mood (05 #2–3, principles):** "You always see the direction, never the exact size"; reasons + / −; how much each
  matters is the coach's estimate and can be wrong. **Teammates (05 L4)** are "shown in the Why? panel (e.g. 'QB
  composure −2: unsettled by WR1, same group')". **That example shows a hidden rating (composure, 00 §3) and a
  numeric morale effect**, so it conflicts with both the hidden-ratings rule and "never a number".
- **Hidden numbers stay hidden (progression principle 9; 00 §3; 02 F6):** no rating potentials, no hidden ratings
  except as scout notes.
- **The Handbook (09 6f) shows "the factors and which way each pushes, not formulas (keeps some mystery; numbers stay
  free to tune)".** Most players will reach it by following a Why? down the rabbit hole.
- **08 principle:** "Every number shows its source (who estimated it, how confident)."
- **Research:**
  - The model we copied is Paradox's breakdown tooltip, which lists **every contributing modifier with its value
    and source** (ui-flow/02 §"Breakdowns everywhere"). Its known limit: it explains *what*, not *when* or *why to act*.
  - The genre's loudest trust complaints are **black boxes**: Madden free agents signing elsewhere "regardless of
    the offer", negotiation priorities shifting "for no clear reason" (ui-flow/03 §4–5).
  - The genre review flags Why? gaps: it covers only your own numbers (13.10), the owner has no **component
    breakdown** (14.1, ZenGM), and **a hidden, ratcheting expectation bar feels unfair** (14.3, H16).
  - FM keeps its hidden attributes hidden, shows board confidence **by area** (fm26 review #50), and shows uncertainty
    as stars or words rather than formulas (role suitability as 5 stars, #13; coaching stars, #55).
  - OOTP players build **external spreadsheets** to recover projections the game won't show (genre 5.1). Uncertainty
    shown as a number or grade (FOF volatility, OOTP scout accuracy) is praised (ui-flow/01 §5).
  - ZenGM warns that mood "should not need micromanaging" (genre H1).

**What's missing:** a rule for what the contribution lines may contain per kind of number. Today only morale and
owner standing are restricted; everything else defaults to the Paradox model of exact modifier values.

## Is it worth it? (Rob's question)
**Yes, but not as specified.** Weighing each part:

| Part | Worth | Harm | Verdict |
|---|---|---|---|
| 1 Definition + Handbook link | High: the main way players learn the game (09 6f) | None | Keep |
| 2 Number + confidence (range) | **The heart of a scout-heavy game.** The fog is only fun if you can see how sure you are | None: the range is your staff's belief, not the truth | Keep |
| 3 Source + what would raise it | High: turns fog into decisions ("assign a pro scout") | None | Keep |
| 4 Contributions | Medium: answers "why is this so?", the cure for black boxes | **High if exact.** Exact modifier values publish the model: players reverse-engineer formulas, optimise to the decimal, and every tuning change becomes a visible patch note. Contributions can also leak hidden ratings and true values | **Keep, restricted** (below) |
| 5 Recent changes | High: dated events are what players remember | Low, unless it lists growth sources (progression §10) | Keep, as events and net change |
| 6 History graph | Medium | Low: it graphs what you saw, not the truth | Keep where it makes sense |
| 7 Suggestion | Medium | None (reuses Suggestions) | Keep |

So Why? does more good than harm **as long as part 4 never shows the engine's arithmetic**. The harm Rob suspects is
real, but it lives almost entirely in one part.

## Principles
1. **Why? explains what your staff know and how they know it. It never shows the engine's arithmetic.**
2. **Named factors and direction, not sizes.** Contribution lines name the factor and show + or −, ordered by its
   estimated size (biggest first). This extends the approved mood rule (05; 09 6e) to every non-skill number.
3. **Two exceptions show full arithmetic, because the arithmetic is the decision:** your own staff's effective
   ratings (04 A4; 09 6b: you're meant to manage duties and load) and public cap and contract rules (the generated
   rulebook, 09 6f).
4. **Never reveal what is hidden:** hidden ratings and traits, rating potentials, profiles and curves (until
   hindsight), true values behind the fog, noise rolls, other teams' internal values.
5. **The words rule holds inside Why?:** anything shown as a word (24-wording-standard.md) is explained in words,
   never by the number behind it.
6. **Growth sources live on the Development and Health pages** (progression §10). A rating's Why? shows the net
   change and links there.

## The design

### 1. What Why? may and may not show
**May:** a definition and Handbook link · the value and its meter · the range behind it (numbers as a band, words
as a span: "Good to Great") · sources, dates and number of looks · what would raise confidence, with its action ·
named factors with + / −, ordered by estimated size · dated events · net change over a period · a history of the
values **you saw** · a suggestion.

**May not:** formulas, weights or multipliers (except the two exceptions) · numeric size of any factor on a
non-skill number · hidden ratings or traits as numbers or ladder words (scout notes only, with their source) · rating
potentials, prospect profile and growth curve before hindsight · the true value behind a fogged value · the number
behind a word · random rolls · thresholds that trigger events (boiling point, firing line, morale cut-offs) · other
teams' internal values.

### 2. Rules per kind of number
| Kind | Definition, value, range, source | Contributions (part 4) | Changes (part 5) | History (part 6) |
|---|---|---|---|---|
| **Player rating** (fogged) | Yes; source = practice report / scout, date; what would raise it | **Temporary modifiers only**, by name and sign: rust −, morale −, playing out of position (shows his proficiency number, a visible rating) | **Net change** this season as your staff see it, with a link to Development; no sources | Your estimates over time, with the band |
| **Overall / role overall** | Yes | The role's key ratings in order of importance, each with his value; **no weights**; position proficiency | Net change | Yes |
| **Potential** (band) | Band, meter, which scouts, what would narrow it | None. Never rating potentials, profile or curve (progression principle 9, §3) | Band changes with dates ("narrowed after the combine") | Band over time |
| **Game / season grade** | Yes | **The plays**: tap a play for its actions and grades (07 V3). Results, not model inputs | — | Game by game |
| **Practice grade** (own) | Yes | Factors by sign only: effort, coaching, mood, scheme understanding, fatigue (progression §5d). Personality inputs read as effort; no numbers (they would expose hidden traits) | Week by week | Weeks |
| **Morale** | Level word | Dated reasons + / −, coach-estimated, can be wrong (05 #2–3). Teammate pull as a reason: "unsettled by WR1 (same group) −" | Dated reasons | Level steps over time |
| **Owner standing** | Word + arrow | **By area** (e.g. results, goals, budget, behaviour, conversations; the areas are #15's to set), + / − each, plus **what the owner expects this season in words** ("playoffs or a winning record"). Feeds #15 | Dated events ("missed the playoffs") | Steps over time |
| **Approval, fan confidence, home crowd** | Word + arrow | Factors + / − (results, prices, stars traded, press answers) | Dated events | Steps |
| **Contract ask** (money) | The ask, its meter, the agent | Factors + / − (recent grades, age, market, other offers, agent style, mood, preferences met or unmet, your reputation tags). **Never dollars per factor.** Link to comparable contracts | Changes between rounds with the agent's reason (09 5a "priority shifts are explained") | Ask over the talks |
| **Interest, likelihoods** (words) | Word, meter, span | Factors + / − (preferences, scheme, team mood, facilities, reputation, visit) | Dated events (a visit, a rival offer) | Steps |
| **Your staff's effective rating** | Yes | **Full arithmetic** (exception): "calling plays like 14.7: Play-calling 16 × stretch 92 % (load 12 / 10)"; slider → stretch → shared average (04 A4) | Rating changes with dates | Yes |
| **Your staff's ratings** | Yes, exact | None (they're true values); growth sources on his Development tab (09 6b), as players | Net change | Yes |
| **Other clubs' staff** (words) | Word, meter, span ("Average to Good") | None | Sharpened by: interviews, reports, dates | No |
| **Cap and contract figures** | Yes | **Full arithmetic** (exception): proration, dead money, tag formulas; links to the rulebook | Restructures, cuts | Year by year |
| **Game-day decision advice** (#14) | The options' win probabilities (public tables) and your staff's estimated chance of success, with the meter (consistency review, Q10) | Named factors + / − (matchup, weather, range) | — | The decision log and season decision grade (#14) |
| **Staff recommendations** | Who, his relevant rating (yours: number; others' words) | Reasons in words | — | His track record (hindsight) |
| **Labels** (development label, verdict, archetype, identity, load) | The label and its definition | The plain-language rule behind it, no thresholds ("most key ratings close to his potential, as your staff see it") | Dated label changes | Label steps |
| **Facts** (stats, measurables, money) | Definition only, no meter | None | — | Stats already have their own pages |
| **Scout notes** (hidden ratings, personality, tendencies) | The note, who wrote it, when, meter | None | Notes added or withdrawn | No |

### 3. Contribution lines
- **Up to 5, then Show all** (09 6e), ordered by estimated size, biggest first. The order is the only size
  information, and it comes from your staff's read, so it can be wrong (like mood, 05 #2–3).
- **Sign only: + or −.** No ++ or −−: two-level signs become a number scale in disguise.
- **Each line links** to its thing (the coach, the game, the contract, the Handbook entry).
- **Hidden inputs appear by their visible face:** learning as the scout note ("picks things up fast"), personality
  as the trait note or "effort", never the multiplier.

### 4. Examples
**Your RT's pass-block footwork (own player):**
> **Pass-block footwork** — Feet and balance in pass protection. _More info_
> **71** ▮▮▮▯ · range 69–73 · OL coach, practice report, 2 days ago · 9 looks this season
> Would raise it: one more practice report.
> **Today:** a little rusty (−) after two weeks out.
> **This season:** +2 (estimate). _See Development →_
> [graph: estimates since 2025]

**Morale (your WR):** Unsettled ▼ — Playing time − (benched week 6) · Contract − · Winning + · Unsettled by QB1, same
group − · Coaching + .

**Contract ask (free agent):** $14.5M a year ▮▮▯▯ — Recent grades + · Two teams bidding + · Age − · Agent: tough + ·
Wants a contender, you aren't one + · Comparable contracts →.

**Calling plays (your OC):** like **14.7** — Play-calling 16 · stretched: load 12 of capacity 10 (effectiveness 83 %)
→ 16 × (0.6 + 0.4 × 0.83). _Fix: move Cutting game film to the QC coach (Suggestion, Accept)._

**Another club's DC, Defence knowledge:** **Great** ▮▮▯▯ — somewhere between Good and Elite · from your first
interview (Jan 14) and his record against you. Would sharpen it: second interview.

### 5. Doc fixes this implies
- **09 6a:** "what changed it this season ('+2: practice +1, snaps +1')" becomes "net change this season, with a
  link to Development and health" (progression §10).
- **05 L4:** the example becomes a mood reason ("unsettled by WR1, same group −"); its on-field effect shows as the
  morale level's temporary modifier on the rating's Why? (− only). No hidden rating named, no number.
- **09 6e:** add the may / may-not list and the per-kind table, or point to them.

## What you see
- The drawer is unchanged in place and look (09 6e, Layout): right side, over the context column, one at a time,
  Back closes it first (09 6g).
- **Fewer numbers, more names:** most drawers read as a short list of named reasons with + / −, like the mood list
  players already get.
- **Your staff's drawers are the numeric ones**, because managing their duties is the game.
- **The meter click** still lands on the confidence part with "what would raise it" (09 6g).

## AI teams
- AI teams have no Why?. They act on their own knowledge layer (00 header).
- **Explaining AI moves (genre 13.10)** belongs to #10 (league moves and news). When news gives an AI GM's "why", it
  follows the same may / may-not rules: named reasons, fogged by your sources, no internal values.

## Interactions
- **#24 wording standard:** words are explained with word spans; attitude, amount and likelihood factors are + / −
  (24-wording-standard.md).
- **progression.md §10:** growth sources stay on the Development and Health pages. Those pages follow the same
  hidden-input rule: visible sources (snaps, practice, coaching by name: "OL coaching 14.1", 09 6a) may show their
  share of this season's change; hidden inputs (learning, personality) show only as notes and signs. _This refines,
  and does not change, the approved page._
- **#15 owner model:** the standing-by-area breakdown and the stated expectation (genre 14.1, 14.3) are part 4 and
  the definition of the standing Why?.
- **#9 AI valuation, #7 promises with conditions:** a promise's progress ("grade 72 over 3 of 4 games") is a fact and
  shows as numbers; the player's reaction to it is mood (+ / −).
- **#25 exactness:** an exact rating's Why? drops the range; nothing else changes.
- **#14 analytics:** advanced stats are facts; win probability (if added) is a number with a definition and no
  contributions.
- **#32 rust and wear:** appear as temporary modifiers by sign.

## Soak checks
Not a soak item. A **unit test on the Why? payload** guards it: for every kind in the table, contribution entries
carry no numeric field except the two exceptions; no payload names a hidden rating, a rating potential, a profile or
a curve; a word-shown value never carries its number.

## Build notes
- **One Why? payload from management** per explained value: `definitionId`, `value` (number or word), `meter`,
  `range` (band or word span), `sources[]` (who, when, kind), `raiseBy[]` (actions), `factors[]` (`name`, `sign`,
  `link`; numeric fields only for kinds `ownStaffEffective` and `capRule`), `changes[]` (dated), `history[]`,
  `suggestionId`. The viewer renders it; it never computes one.
- **Factor order** comes from the staff's estimated size (the same estimate that drives mood fog, 05 code notes),
  not the true size.
- **Development page sources** use the same payload shape with visible sources allowed a share.
- **Kinds come from the #24 reference table**, so a new screen picks its Why? rules by kind, not by hand.

## Questions for Rob
1. **The core rule:** Why? shows sources, confidence and named factors with + / −, never formulas, weights or hidden
   values, except your own staff's effective ratings and public cap rules? _Recommend: yes._
2. **Sign only everywhere** outside those two exceptions, ordered by estimated size, no ++ / −−? _Recommend: yes._
3. **Rating Why?** shows net change and links to Development, replacing 09 6a's "+2: practice +1, snaps +1"?
   _Recommend: yes, as progression §10 already says._
4. **05 L4's example** becomes a mood reason ("unsettled by WR1, same group −") with no hidden rating and no number?
   _Recommend: yes._
5. **Contract asks:** factors + / − and comparable contracts, never dollars per factor? _Recommend: yes; it closes
   the negotiation-gaming route._
6. **Owner standing Why?** breaks down by area (+ / −) and states this season's expectation in words? _Recommend:
   yes, designed in #15._
7. **Overall Why?** lists the role's key ratings in order of importance, without weights? _Recommend: yes._
8. **Facts** (stats, measurables, money) get a definition-only Why? with no meter? _Recommend: yes._
9. **Development page:** visible sources may show their share of the change; hidden inputs only as notes and signs?
   _Recommend: yes._
10. **Consistency:** #14's game-day suggestion shows numbers in its Why? ("Go: 47 % win probability vs punt 44 %;
   convert about 58 %"), against principle 2. _Recommend: allow it as its own kind, added to the §2 table: the public
   WP figures and your staff's estimated chance are the value (with the meter), not engine weights; its factors stay
   + / −._
