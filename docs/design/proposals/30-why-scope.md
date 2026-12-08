# #30 Why? scope — proposal

_Status: reviewed by Rob 2026-11-19 and revised with his answers (two-level signs, agents state their demands,
worked examples for complex facts, growth sources as signs only); the rest agreed as proposed. Group 1 of the
implementation order. Folded into 00 and the topic docs on Rob's go. Body updated to the answers 2026-12-03
(proposal review)._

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
2. **Named factors and direction, not sizes.** Contribution lines name the factor and show **+ / ++ or − / −−**
   (++ = one of the main reasons, as your staff judge it), ordered by estimated size (biggest first). This extends
   the approved mood rule (05; 09 6e) to every non-skill number (Rob 2026-11-19: two levels, not one).
3. **Two exceptions show full arithmetic, because the arithmetic is the decision:** your own staff's effective
   ratings (04 A4; 09 6b: you're meant to manage duties and load) and public cap and contract rules (the generated
   rulebook, 09 6f).
4. **Never reveal what is hidden:** hidden ratings and traits, rating potentials, profiles and curves (until
   hindsight), true values behind the fog, noise rolls, other teams' internal values.
5. **The words rule holds inside Why?:** anything shown as a word (24-wording-standard.md) is explained in words,
   never by the number behind it.
6. **Growth sources live on the Development and Health pages** (progression §10). A rating's Why? shows the net
   change and links there. Those pages show each source by **sign only** (a coach helping, hurting, or not listed),
   never its share of the change: real staff can't split growth into exact parts (Rob 2026-11-19).
7. **People may say what they want in their own terms** (detail is agent design work). An agent's demand ("he wants about $3M more in signing
   bonus", "he wants four years, not three") is part of the negotiation, not the model's arithmetic, so it can be
   numeric whether or not it is fair value (Rob 2026-11-19).

## The design

### 1. What Why? may and may not show
**May:** a definition and Handbook link · the value and its meter · the range behind it (numbers as a band, letters
as a letter range: "B to A−", words as a span) · sources, dates and number of looks · what would raise confidence, with its action ·
named factors with + / ++ / − / −−, ordered by estimated size · dated events · a person's own stated demands ·
worked examples for complex facts, using your own figures · net change over a period · a history of the
values **you saw** · a suggestion.

**May not:** formulas, weights or multipliers (except the two exceptions) · numeric size of any factor on a
non-skill number · hidden ratings or traits as numbers or ladder words (scout notes only, with their source) · rating
potentials, prospect profile and growth curve before hindsight · the true value behind a fogged value · the number
behind a word · random rolls · thresholds that trigger events (boiling point, firing line, morale cut-offs) · other
teams' internal values.

### 2. Rules per kind of number
| Kind | Definition, value, range, source | Contributions (part 4) | Changes (part 5) | History (part 6) |
|---|---|---|---|---|
| **Player rating** (fogged) | Yes; source = practice report / scout, date; what would raise it. Other teams' players: letter and letter range (#36) | **Temporary modifiers only**, by name and sign: rust −, morale −, playing out of position (shows his proficiency number, a visible rating) | **Net change** this season as your staff see it, with a link to Development; no sources | Your estimates over time, with the band |
| **Overall / role overall** | Yes | The role's key ratings in order of importance, each with his value; **no weights**; position proficiency | Net change | Yes |
| **Potential** (band) | Band, meter, which scouts, what would narrow it | None. Never rating potentials, profile or curve (progression principle 9, §3) | Band changes with dates ("narrowed after the combine") | Band over time |
| **Game / season grade** | Yes | **The plays**: tap a play for its actions and grades (07 V3). Results, not model inputs | — | Game by game |
| **Practice grade** (own) | Yes | Factors by sign only: effort, coaching, mood, scheme understanding, fatigue (progression §5d). Personality inputs read as effort; no numbers (they would expose hidden traits) | Week by week | Weeks |
| **Morale** | Level word | Dated reasons + / −, coach-estimated, can be wrong (05 #2–3). Teammate pull as a reason: "unsettled by WR1 (same group) −" | Dated reasons | Level steps over time |
| **Owner standing** | Word + arrow | **By area** (#15's five areas: Winning, Development, Culture, Goals, Money), + / − each, plus **what the owner expects this season in words** ("playoffs or a winning record"). Feeds #15 | Dated events ("missed the playoffs") | Steps over time |
| **Approval (incl. the one Fans value), home-field advantage** | Word + arrow | Factors + / − (results, prices, stars traded, press answers) | Dated events | Steps |
| **Contract ask** (money) | The ask, its meter, the agent | Factors + / ++ / − / −− (recent grades, age, market, other offers, agent style, mood, preferences met or unmet, your reputation tags). **Never dollars per factor.** **The agent's stated demands** in his words, which can be numbers ("about $3M more in signing bonus", "a fourth year"), fair value or not. Link to comparable contracts | Changes between rounds with the agent's reason (09 5a "priority shifts are explained") | Ask over the talks |
| **Interest, likelihoods** (words) | Word, meter, span | Factors + / − (preferences, scheme, team mood, facilities, reputation, visit) | Dated events (a visit, a rival offer) | Steps |
| **Your staff's effective rating** | Yes | **Full arithmetic** (exception): "calling plays like 14.7: Play-calling 16 × stretch 92 % (load 12 / 10)"; slider → stretch → shared average (04 A4) | Rating changes with dates | Yes |
| **Your staff's ratings** | Yes, exact | None (they're true values); growth sources on his Development tab (09 6b), as players | Net change | Yes |
| **Other clubs' staff** (letters, #24 Q1, #36) | Letter, meter, letter range ("C+ to B") | None | Sharpened by: interviews, reports, dates | No |
| **Cap and contract figures** | Yes | **Full arithmetic** (exception): proration, dead money, tag formulas; links to the rulebook | Restructures, cuts | Year by year |
| **Game-day decision advice** (#14) | The options' win probabilities (public tables) and your staff's estimated chance of success, with the meter (consistency review, Q10) | Named factors + / − (matchup, weather, range) | — | The decision log and season decision grade (#14) |
| **Staff recommendations** | Who, his relevant rating (yours: number; others' letters) | Reasons in words | — | His track record (hindsight) |
| **Labels** (development label, verdict, archetype, identity, load) | The label and its definition | The plain-language rule behind it, no thresholds ("most key ratings close to his potential, as your staff see it") | Dated label changes | Label steps |
| **Facts** (stats, measurables, money) | Definition, no meter; for complex ones a **worked example with your own figures** (a signing bonus: "$10M now, counts $2M a year on the cap for 5 years; cut him after 2 and $6M hits at once") | None | — | Stats already have their own pages |
| **Scout notes** (hidden ratings, personality, tendencies) | The note, who wrote it, when, meter | None | Notes added or withdrawn | No |

### 3. Contribution lines
- **Up to 5, then Show all** (09 6e), ordered by estimated size, biggest first. The order is the only size
  information, and it comes from your staff's read, so it can be wrong (like mood, 05 #2–3).
- **Signs: + / ++ and − / −−** (Rob 2026-11-19). ++ and −− mark the main reasons as your staff judge them; there is
  no third level, so the signs never become a number scale in disguise. The staff's read can be wrong.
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

**Morale (your WR):** Unsettled ▼ — Playing time −− (benched week 6) · Contract − · Winning + · Unsettled by QB1,
same group − · Coaching + .

**Contract ask (free agent):** $14.5M a year ▮▮▯▯ — Recent grades ++ · Two teams bidding + · Age − · Agent: tough +
· Wants a contender, you aren't one + · Comparable contracts →. **Agent:** "He'd sign for this if the signing bonus
were about $3M higher."

**Calling plays (your OC):** like **14.7** — Play-calling 16 · stretched: load 12 of capacity 10 (effectiveness 83 %)
→ 16 × (0.6 + 0.4 × 0.83). _Fix: move Cutting game film to the QC coach (Suggestion, Accept)._

**Another club's DC, Defence knowledge:** **B+** ▮▮▯▯ — somewhere between B and A− · from your first
interview (Jan 14) and his record against you. Would sharpen it: second interview.

### 5. Doc fixes this implies
- **09 6a:** "what changed it this season ('+2: practice +1, snaps +1')" becomes "net change this season, with a
  link to Development and health" (progression §10).
- **05 L4:** the example becomes a mood reason ("unsettled by WR1, same group −"); its on-field effect shows as the
  morale level's temporary modifier on the rating's Why? (− only). No hidden rating named, no number.
- **09 6e:** add the may / may-not list and the per-kind table, or point to them.
- **Two-level signs (Rob 2026-11-19):** 05 #2–3 and its "Changed" row ("+ or − only") become + / ++ / − / −−; so do
  proposals #8 (mentor fit Why?), #13 (staff mood reasons, market-value lines) and #15 (owner standing), which cite
  "+ or − only" from this rule.
- **progression.md §10:** one line: the Development and Health pages show sources by sign only, no shares.

## What you see
- The drawer is unchanged in place and look (09 6e, Layout): right side, over the context column, one at a time,
  Back closes it first (09 6g).
- **Fewer numbers, more names:** most drawers read as a short list of named reasons with + / −, like the mood list
  players already get.
- **Your staff's drawers are the numeric ones**, because managing their duties is the game.
- **The meter click** still lands on the confidence part with "what would raise it" (09 6g).
- **Click, never hover** (09 6e, kept 2026-11-19): dense tables would trigger hover panels constantly, a drawer stays
  put so you can follow its links, and a controller has no hover.
- **Key values look clickable (Rob 2026-11-19).** Two link styles, so you can tell where a click goes:
  - **Names and things** (a player, a coach, a team, a contract) are ordinary links to their page.
  - **Explained values** (a dotted underline) open the Why? drawer. Not everything gets the style: only the **key
    words and numbers** on cards, headers and summaries: the overall and role overall, the development label, morale,
    owner standing, fans, contract asks, cap space and dead money, grades, verdicts and staff effective ratings.
  - **Table cells** stay plain to keep tables readable; every value cell in a table still opens its Why? on click
    (09 6e), learned once.
  - **Plain text** (news, reports, notes) isn't styled, except Handbook terms on first use in a report ("dead money"),
    which link to the Handbook.

## AI teams
- AI teams have no Why?. They act on their own knowledge layer (00 header).
- **Explaining AI moves (genre 13.10)** belongs to #10 (league moves and news). When news gives an AI GM's "why", it
  follows the same may / may-not rules: named reasons, fogged by your sources, no internal values.

## Interactions
- **#24 wording standard:** words are explained with word spans, letters with letter ranges (#36); attitude, amount and likelihood factors are + / −
  (24-wording-standard.md).
- **progression.md §10:** growth sources stay on the Development and Health pages. Those pages follow the same
  hidden-input rule: visible sources (snaps, practice, coaching by name: "OL coaching 14.1", 09 6a) may show their
  **sign only** (Rob 2026-11-19): "OL coaching (14.1) +", "Snaps ++", "Wear −"; a source with no clear effect isn't
  listed. Hidden inputs (learning, personality) show only as notes and signs. No shares of the change. _This refines
  the approved page; progression §10 gets a line saying so._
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
  `link`; `sign` is +1 / +2 / −1 / −2; numeric fields only for kinds `ownStaffEffective` and `capRule`), `changes[]` (dated), `history[]`,
  `suggestionId`. The viewer renders it; it never computes one.
- **Factor order** comes from the staff's estimated size (the same estimate that drives mood fog, 05 code notes),
  not the true size.
- **Development page sources** use the same payload shape, sign only (no shares).
- **Stated demands** (`demands[]`: speaker, text, optional amount) are separate from `factors[]`, so the no-numbers
  test on factors still holds.
- **Worked examples** for complex facts come from a template per definition filled with the player's own figures.
- **Kinds come from the #24 reference table**, so a new screen picks its Why? rules by kind, not by hand.

## Questions for Rob (answered 2026-11-19)
1. The core rule (sources, confidence, named factors; no formulas, weights or hidden values; two exceptions): **yes.**
2. Signs: **+ / ++ and − / −−** (Rob), ordered by estimated size, no third level.
3. A rating's Why? shows the net change and links to Development, replacing 09 6a's "+2: practice +1, snaps +1": **yes.**
4. 05 L4's example becomes a mood reason with no hidden rating and no number: **yes.**
5. Contract asks: factors by sign and comparable contracts, never dollars per factor: **yes.** Agents stating demands
   in their own terms ("about $3M more in bonus"), fair value or not, is **a note for agent design work** (Rob); #30
   only allows it.
6. Owner standing by area with signs, plus this season's expectation in words: **yes** (designed in #15).
7. Overall's Why? lists the role's key ratings in order of importance, no weights: **yes.**
8. Facts: a definition with no meter, **plus a worked example with your own figures for complex ones** (bonus vs cap).
9. Development page: **sources by sign only** (helping, hurting, or not listed); no shares of the change.
10. Game-day advice (#14) as its own kind with public win probabilities and the staff's estimated chance as numbers,
    factors by sign: **yes.**
11. Click, not hover: **kept**, with key words and numbers styled as Why? links (Rob; What you see).
