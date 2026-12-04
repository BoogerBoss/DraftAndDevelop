# #44 GM football philosophy — proposal

_Status: **approved 2026-11-21** (Q1–7 yes; drift as A7; the one person page became backlog #71; label names go to
#70). Group 6b, after #42. Facts behind it: `44-what-exists-notes.md`. Every number is a placeholder to tune._

## Where things stand (branch `mgmt/ai-valuation`)
- **A GM's philosophy** is 7 scales (1–20; since #163 every person carries them, and the GM's are the ones read): Win now ↔ Rebuild, Analytics ↔ Old school, Ruthless ↔ Loyal, Aggressive ↔
  Cautious, Trades picks ↔ Builds through the draft, Spends in FA ↔ Thrifty, Trades up ↔ Trades down; plus a
  **positional lean** per group (±2). The branch moved it onto the GM (it travels with him).
- **The scales already drive behaviour** (#9 §9's table): horizon, risk, trade and deadline activity, pick value, FA
  budget, re-sign age limits, draft-day trading.
- **The gaps:**
  - Every scale is an **independent random roll**, unrelated to the man (his personality, career, age).
  - The positional lean moves the draft board and value (±6 %) but **never what he'll pay**; it's random noise per
    group, with no roster-building idea behind it.
  - **Draft method** is only "need × win now"; character, small schools and traits vs production sit on scouts only.
  - **Schemes** are rolled once at league start; GMs have no scheme preference and AI coach hiring is random.
  - **Labels do nothing and mostly don't show:** about 60 % of GMs come out "Balanced"; no label covers the draft or
    positions.
  - Your own GM's philosophy has no defined role when you delegate.

## Principles
1. **One person model.** A GM's philosophy comes from who he is (personality, career, mentors), with some noise.
2. **No new scales.** Reuse the seven scales and the shared traits; add only what has no home.
3. **Different GMs build different teams.** Over years, a league should show visible team-building styles.
4. **Labels describe, scales act.** Labels are the readable summary (news, trade screen, hiring); behaviour reads the
   scales.
5. **Slow change.** Philosophy drifts with experience, like personality; events change behaviour, not who he is.

## Part A: the engine

### A1. Philosophy from the person
Each scale is seeded from his traits and career, then a smaller random part (placeholder: about half each):

| Scale | Seeded by |
|---|---|
| Win now ↔ Rebuild | age (older GMs lean win now), competitiveness, his career stage (a first-time GM leans patient) |
| Analytics ↔ Old school | career background (analytics / cap side vs scouting / coaching side), age, coachability (openness) |
| Ruthless ↔ Loyal | loyalty (inverse), ego |
| Aggressive ↔ Cautious (**= the person's Aggression tendency**, #95, 2026-11-26: same name and words, nothing it does changes) | competitiveness, resilience, financial ambition |
| Trades picks ↔ Builds through the draft | background (ex-scouts build through the draft), patience (resilience) |
| Spends in FA ↔ Thrifty | background (cap people thrifty), the owner's spending (#15) as a pull over time |
| Trades up ↔ Trades down | aggressive, analytics (analytics GMs trade down) |

**Background** is his career path, from **#68 career backgrounds for everyone** (until it's built, a simple stand-in
rolled per GM; **#68 closed 2026-11-26:** the stand-in becomes his real past jobs on the person layer, written at league
start to match, with the same effect): scouting, coaching, cap / business, analytics. **Mentors:** a
GM from another GM's front office starts closer to his mentor's philosophy (a front-office tree, like coaching trees).

### A2. Positional values: sliders with a shape, and money
- **Keep the per-group sliders** (every person carries them under #163; a GM's are read for value and pay) (QB, RB, WR, TE, OL, DL, Edge, LB, DB; ±2 now, placeholder) — Rob 2026-11-21: stay
  with sliders, not single themes. What changes is **how they're seeded**: not independent noise per group, but from
  the man (background: an ex-line coach leans OL / DL up; scheme preference, A4: a 3-4 GM values Edge and the nose;
  his mentor's sliders) plus noise, so each GM's sliders hang together.
- **Themes are labels read from the sliders**, never set: if his OL, DL and Edge sit clearly above his average he
  reads "Builds in the trenches"; QB far above the rest, "Quarterback first"; WR, CB and S, "Speed and space"; and so
  on. No pattern, no theme word. Same rule as A5: labels describe, sliders act.
- **It moves money, not only the board:** a GM pays more for positions he values. His price limit, offers and
  extension appetite take his slider (placeholder about ±4 % per point, ±8 % at the ends), alongside the league
  baseline from #34's `position-values.json`. So a GM high on linemen overpays them and lets a good WR walk.
- **Shown to you as words**, fogged for other clubs (#24); your own GM's as numbers.

### A3. Draft method: through #9's value, not a separate formula
**The draft board is #9's value of each prospect from the GM's own view** (#9 §1–3: value over his horizon, the risk
quantile, production vs the scouts' eye, all on #11's projection), **on the roster after the pick** (the same rule as
#9's trades: what he adds to this roster, not in a vacuum). The GM's philosophy acts only through #9's existing
inputs (Rob 2026-11-21: hook into the value work):

| Draft question | #9 input it moves | From |
|---|---|---|
| Best player vs need | value on the roster after the pick (need emerges from #10's needs list and #11's holes) replaces today's "need × win now" bonus; the horizon decides how much this year's hole counts | win now (horizon), resilience (patience) |
| Traits vs production | production weight in the projection (built) | analytics |
| Age | horizon weights (older prospects pay off sooner, decline earlier) | win now |
| Character risk | the risk quantile (a character red flag widens the downside his view prices) | professionalism, ego (his tolerance), aggressive (risk quantile, built) |
| Small schools | the width of the scouts' band he trusts for small-school prospects | analytics |
| Position | the positional sliders (A2), as in #9's `pos` | A2 |

His scouts' own leanings stay theirs and shape what he sees; his philosophy shapes how he values it.

### A4. Scheme preference
- **Every person has a lean toward each scheme family** (#163; a GM's is read here, and for coaches the strongest is their preferred scheme, #27) (offence and defence; a slider per family, most near neutral),
  from his background and mentors (an ex-defensive coach leans strongly one way). His strongest lean reads as his
  preference; weak leans mean none.
- **Coach hiring:** the GM's preference is an input to #16's hiring formula (a head coach whose schemes match);
  a new head coach brings his schemes (re-picked at hire, replacing today's one-time roll).
- **Valuing scheme fit:** a GM with a strong preference weights scheme fit more in trades, FA and the draft.
- **Tension:** if the owner hires a coach whose schemes clash with the GM, scheme fit valuation follows the head coach
  (who runs the team) and the GM's preference becomes friction (#16, #41).

### A5. Labels, reviewed
- **One or two labels per GM from his strongest leanings** (any scale end at 15+ or 6−, or a clear slider pattern), so "Balanced"
  appears only when nothing stands out (target about 20 %).
- **The list (placeholder names; the final names and every other label list go to backlog #70):**

  | Label | From |
  |---|---|
  | Gambler | aggressive + trades picks |
  | Moneyball | analytics + thrifty |
  | Old guard | old school + loyal |
  | Patient builder | rebuild + builds through the draft |
  | All in | win now + spends in FA (exists; not a new lean) |
  | Ruthless | ruthless |
  | Draft trader | trades down strongly (collects picks) |
  | Aggressive mover | trades up strongly |
  | Builds in the trenches / Quarterback first / Speed and space / Defence first / Ball control | read from his A2 sliders |

- **Where labels show:** the trade screen's "their GM" card, news reasons, the GM's page, the hiring screen (#16).
  Other clubs' GMs: the label is public; scale words are learned through dealings (#16, #24).
- **News:** add the missing lines (#10 promised "Patient builder holds his picks"), one per label.

### A6. Your own GM
- **When you delegate**, your GM acts on his own philosophy **inside your policies** (your limits and priorities
  win). Choosing a GM is choosing a philosophy; you see his scales as numbers (own staff, 00 §15).
- **When you're the GM** (no GM hired, or you act yourself), no philosophy applies to your own decisions (you are the one person with no ratings or scales, #16, #163); your staff's
  suggestions use your GM's or, with none, a neutral one.
- You can't edit his philosophy; you can hire, fire, and set policies.

### A7. Drift
Once a season (after the playoffs), each scale and slider can move, **at most ±1 a season** (placeholder), most GMs
by 0. Each push is a chance, not a rule:
- **Results against expectations:** a losing season with a win-now roster pushes win now down (toward rebuild); a
  surprise winner pushes it up. Missing the owner's goal adds to the push.
- **His own bets:** a big trade or signing that paid off nudges aggressive (or spends in FA) up; one that flopped,
  down. Picks that hit or missed nudge analytics toward whichever way he chose them (production or traits).
- **The owner (#15):** a demanding owner pulls win now and FA spending toward his own wishes each season.
- **The building:** a strong analytics department (#14) pulls analytics up; working under a head coach with strong
  schemes pulls his scheme leans toward them.
- **Positional sliders:** positions where his signings and picks worked edge up; where they failed, down.
- **Age:** older GMs drift slightly toward win now and caution.
- **How much he moves:** his **coachability** (openness) scales every push; high **ego** resists change after a
  failure.
- **Labels are recalculated**, so a Gambler burned twice can become Cautious over a few seasons; never in one.

## Part B: the screens
**One person page for everyone (Rob 2026-11-21): backlog #71** designs it; #44 only adds the GM's Philosophy tab. Today 09 6a (players) and 6b (coaches; scouts, medical and
front-office staff use the same page) share a shape, but personality sits in different places and agents, owners and
media have no page. Proposal: one layout for every person, the same header and shared tabs, with job tabs added:
- **Header (all):** name, role, age, team, personality label, contract line, flags, actions by context.
- **Shared tabs (all):** **Profile** (verdict, ratings by the job's groups) · **Personality and relationships**
  (traits fogged, relationships, mentor / tree) · **Career and history** (background #68, past jobs, records) ·
  **Reports** (what your staff and others think).
- **Job tabs:** players: Development and health, Stats, Contract · coaches: Duties and workload, Development ·
  **GMs: Philosophy** (labels, scale words or numbers for your own, positional sliders, scheme leans, drift history)
  · agents: Clients and deals (#42) · owners, media: their own when designed.
- **The trade screen's "their GM" card** shows his labels (as 09 5b); **GM hiring (#16)** shows each candidate's
  labels, sliders and scheme leans as words, fogged by how well you know him.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| GMs labelled "Balanced" | about 20 % |
| No single label | more than 25 % of GMs |
| Position-group cap share by GM slider | visibly higher where his sliders are high (e.g. linemen-heavy GMs spend more on OL / DL) |
| League-wide positional pay | still near #34's baseline (sliders cancel out across 32 teams) |
| Head coach hires matching the GM's scheme preference | most, when he has a strong one |
| Draft classes by GM: character-risk picks | fewer for high-professionalism GMs |
| Philosophy drift | small per season; labels change for a few GMs a year |

## Build notes
- `roll_philosophy` seeds from personality, background, mentor and the owner; keep the 7 scales and data file.
- Positional sliders seeded from background, scheme lean and mentor; theme words read from them; the slider feeds price limits, offers and extensions (#9's market and
  #40's planner), not only value and the board.
- Draft board = #9 value on the roster after the pick; remove the separate need × win-now bonus; character tolerance
  in the risk quantile, small-school band trust, production weight by the GM's scales and traits.
- Scheme preference on the GM; #16's hiring uses it; schemes re-picked when a head coach is hired.
- Labels from the strongest leanings; news lines per label.
- Delegation reads your GM's philosophy inside your policies.
- Drift per season. Export labels, theme, preference, scale words.
- Doc fixes: 03 B9 "seven scales", #16 "7-scale, on the team", #14's "no code" line.

## Questions for Rob
1. **Philosophy seeded from the person** (traits, background, mentor), with noise? _Recommend yes._
2. **Keep the positional sliders**, seeded from the man (background, scheme lean, mentor) so they hang together, with
   theme words read from them? _Recommend yes._
3. **The positional sliders move money** (about ±8 % at the ends), not only the board? _Recommend yes._
4. **Draft method through #9's value** on the roster after the pick, with the GM's scales and traits moving #9's
   existing inputs (horizon, production weight, risk quantile, band trust, positional sliders)? _Recommend yes._
5. **GM scheme leans** (a slider per family) feeding coach hiring and scheme-fit weight; schemes re-picked when a head coach is hired?
   _Recommend yes._
6. **Labels:** one or two per GM from his strongest leanings, with the list above; keep "All in"? _Recommend yes._
7. **Your GM's philosophy applies when you delegate, inside your policies**? _Recommend yes._
8. **Slow drift** with results and the owner? _Recommend yes._
9. **Screens:** one person page for everyone (shared header and tabs, job tabs added; GMs get a Philosophy tab),
   the trade card and hiring view? _Recommend yes._

## Suggested backlog items
- **#66 Roster control: head coach vs GM** (dropped 2026-11-26). Who has the final say on the 53 (some clubs give it to the head coach),
  how disagreements play out, and what happens when a power-coach is hired.
- **#67 Front-office trees.** GMs' and executives' mentors and protégés, like coaching trees: who came from whose
  front office, philosophy passed down, and hiring from a tree.
