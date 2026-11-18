# UI flow research: summary by segment (2026-11-17)

Three notes files, each organised by the seven segments, with sources:
[01 sports management](01-sports-management.md) (FM24 → FM26 → FM27, OOTP, FOF / DDS, Madden 27, CFB, NBA 2K, EHM / FHM,
Motorsport / Pro Cycling Manager) · [02 strategy and controller](02-strategy-and-controller.md) (CK3 PC + console,
Victoria 3, EU V, Stellaris, Civ, XCOM 2, Frostpunk, Two Point, Anno console, Persona) ·
[03 player sentiment](03-player-sentiment.md) (top 15 complaints / praise). Builds on
[todo-delegation-advisors](../todo-delegation-advisors.md).

## The big lesson: FM26 → FM27
- **FM26** put a controller-shaped interface on PC: top bar instead of the sidebar, small tiles that open pop-ups,
  Home and Inbox merged into a "Portal", tools cut (column sorting, staff comparison). "Severe UI flaws" became the
  top Steam complaint (about 21 % positive at its low); SI's director later called the redesign "ultimately
  detrimental". SI restored spacebar-to-advance (as a "legacy" option) and slower / no transitions.
- **FM27** (10 Nov 2026, reception still provisional): menus only navigate, tiles only inform; each section opens
  straight on its main content (and the user can choose which); labelled bookmarks; remappable keys; act-in-place
  messages, grouped offers; full screens instead of pop-ups; Default / Detailed / Condensed density (but only at
  1440p+). "Mostly tamed": still too much navigation for some, staff attributes as words disliked.
- **For us:** one **dense PC layout** (with density modes that also work at **1080p**), with **controller focus
  and shortcuts layered on top**. Never push a controller layout onto PC, and **never remove an expert tool**: hide
  it behind a density mode.

## Segment 1: shell
- Fixed top-level sections; **menus navigate, content informs**; each section opens on its main content, and the
  user can set which sub-screen opens first.
- **Persistent strip:** date / phase, next deadline, to-do count, **one-key Continue** (space / a pad button), search.
- **Home = dashboard** with the to-do list first (FM27, Madden 27's decision cards, OOTP's home grid).
- **Labelled, pinnable shortcuts** (FM27 bookmarks); on a pad, one **hold-radial** with up to 8 pinned items.
- **Controller:** bumpers cycle sections, triggers cycle sub-tabs, every button keeps the same job on every screen,
  button prompts always visible, **no virtual mouse**, an obvious focus highlight.
- **Everything is a link** (OOTP); **instant screens** (Madden's 5–10 s player card is a top complaint); skippable
  transitions.
- **"Why?" as a dedicated button** opening a focusable breakdown panel (nested tooltips are the hardest thing to
  port to a pad: CK3 console's most criticised feature).
- **Per-type alert settings** (show / pause / mute, restore muted): Victoria 3 halved its notifications this way.
- **Universal "pin to compare" tray** (compare in place is a top request).
- **Time budget (inference):** about 5 minutes of management a week for a player who sims, 30–60 minutes with a
  coached game; simming takes seconds a week and doesn't slow as the save ages.

## Segment 2: regular-season week
- Madden 27: a dozen **prioritised decision cards** instead of a fixed weekly checklist; "sim the week" shown as
  delegating to your GM (with his face) — close to our delegation model.
- Persona / XCOM: a calendar with **fixed day slots** and **countdowns always visible**; time stops itself on events.
- Weekly prep screen with an **opponent matchup panel** (Madden 26, praised).
- **Bulk actions** for chores (top complaint: Madden releasing players one at a time, CFB recruiting hours).

## Segment 3: game day
- Skipping games is mainstream; it's only accepted if **simmed results look believable**.
- **Take over at any point**, skippable ceremonies, post-game and around-the-league recaps.
- Front Office Football is criticised for no depth-chart changes during a game.

## Segment 4: offseason
- Phases walked through with a calendar + checklist; FOF's **staged, multi-round free agency** is praised.
- No tedious one-at-a-time steps; cut-down and re-signing need bulk tools.

## Segment 5: deep tasks
- **Negotiation:** show ratings, personality and stats on one screen (Madden 27); black-box negotiations are a top
  complaint.
- **Trades:** NBA 2K's **trade finder** with target / block / untouchable lists is praised (ours must respect fog).
- **Draft night:** don't hide earlier rounds (Madden 27 criticised).
- **Recruiting / scouting:** pin team needs above the prospect list (CFB26 fix); show rank and movement inline.
- **Confidence signals** like Motorsport Manager's poor / average / good feedback map to our fog.

## Segment 6: cards and pages
- Numbers first; a **career résumé** (backs our career timeline); mood and contract markers on the card; **opens
  instantly**; compare in place (free agent vs my starter, prospect vs comparable players).
- Dense tables on a pad: **preset column sets** instead of sideways scrolling; sort / filter in an overlay;
  **shortlists, saved filters and saved views** are among the most-praised features.

## Segment 7: settings
- Per-alert controls with restore; **density modes**; accessibility set (Anno 1800 console: radial size, tap
  instead of hold, readable fonts, remapping); **text big enough for a TV** (a common console failure).
- Don't quietly weaken AI behind a speed setting (NBA 2K's faster sim weakens AI trading).
