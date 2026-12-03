# #06 Locker-room upside and escalation — proposal

_Status: **approved by Rob 2026-11-23** (as refreshed; **the causes list in section 3 needs more scoping**: more
kinds of cause to design). Proposal 2026-11-18, **refreshed 2026-11-23**: the Refresh section fits it to #5, #7,
#8, #40, #87 and #88 and **overrides the older sections where they differ**. Group 7. Body updated to the answers
2026-12-03 (proposal review)._

## Refresh (2026-11-23)
**E1. Words.** "Team leader or highly influential" means **Team leaders or Locker room voices** (#87). Clout uses #87's
voice weights (4 · 2 · 1.5 · 1). "Dislike" means a **Wary or Hostile** tie and "memory" means a **reason on a
relationship** with its fade or year-by-year schedule (#5): "criticises a teammate" is #5's −25 for the target;
"Treat us right" starts from a heavy reason on players' ties with you (a cut while seriously hurt, a promise broken
after he met it). Buy-in moves through players' ties with the coach and you (#87), so "buy-in +2 / −" in this doc
means a reason on those ties.

**E2. Morale's upside.** Happy is +1 on key technical ratings (#87 F3, to tune); the rest of the upside is front-office
goodwill and good events, as section 1 says.

**E3. No caps, odds instead (Rob's rule).**
- **Good events:** no "one every 2 weeks" team cap; each player's weekly odds, lower for a team that just had one
  (the odds recover over about 2 weeks).
- **Breaks:** **venting stays** (aired grievances don't refire); the fixed **minimum gap becomes a cool-off in odds**
  (his break odds drop sharply after a break and recover over about 3 / 6 / 10 weeks by tier), as #5 does for fights.
- **Causes:** the ultimatum's 15 % / 35 % lines become **weekly odds that rise with clout**; a cause still **needs a
  Team leader or two Locker room voices behind it** to reach an ultimatum (the overview's "leaders lead demands").
- The storyteller's pacing setting (05 L7c, approved) stays the one team-level control.

**E4. Talks and promises (#88, #7).** "Asks for a meeting" and the cards' "Meet" become a **one-on-one** offered
through #88 (with its sentences, approaches and fogged likelihood). Every card's answers are **Talk** (#88) ·
**Promise** (#7) · the card's own options (fine, refuse, trade, permission). The heir and mentoring links are #8's
("Takes a kid under his wing" suggests a mentorship).

**E5. Tags.** The public tags are gone (#7 R2); only **trade tags** remain (Untouchable, Not for sale, Listening, For
sale), **messages to other GMs only, with no cost on anyone's tie or your credibility if you trade him** (#40, Rob
2026-11-21). So old question 5 is void: there's no tag penalty to waive. Old question 9 is void too.

**E6. Holdouts and permission follow #40 (approved).** #40 A9 owns the money and rules (fines, bonus forfeiture, a
holdout **can last into the season as rare odds**); this item owns the ladder and mood. So stage 3 is **odds, not a
setting** (old question 6 void). **Permission to seek a trade** is #40 A10's (built on main); section 5 here adds only
its mood and the "he asked" case.

**E7. Breaks don't move the Room by themselves** (#87: no single event sparks an extreme); they add reasons that
build up like any others.

**E8. Unchanged:** happy players' good events and goodwill (section 1); three break tiers with a personal threshold
shifted by ego, venting, private or public forms by personality (section 2); causes and their answers (section 3);
the holdout ladder's stage 2 public trade demand (section 4); events settings; AI teams under the same rules.

## What exists today

**Docs**
- **Morale levels** (05 L2; 00 §12): Happy **+1** · Content 0 · Unsettled −2 key ratings · Unhappy ~−5, occasional
  loafing · Checked out −10 or worse. The upside is one point; the downside runs to −10 with loafing.
- **Boiling point** (05 L7b): hidden pressure per player from negative mood reasons; **low resilience and
  professionalism fill it faster**; thresholds let the storyteller fire events.
- **Storyteller** (05 #14–16, L7, L7c; 00 §12): events from real state, traceable causes, **not a shield for a badly
  run team**; pacing 1–5 (default 3; 1 = at most one major event every ~4 weeks); core cast of 8–12; events lock at
  save start (05 #15).
- **Trade requests and troublemakers** (05 #7, kept); **leaders take sides** (F2); **buy-in** (F1).
- **Holdouts or hold-ins by personality** (03 #25, R13; B10 fines). Nothing comes after a holdout.
- **Tags** (03 R2; 00 §13): public; each sets expectations; **breaking a tag costs credibility** (trading a Not for
  sale player: most with him and his agent).
- **Stress and break events: "later"** (02 #18; 05 #9, S9, v1 scope). This item designs them.
- **Meetings and dialogue only when something changed** (09 6g; 05 L6).

**Code (mgmt)**
- `story.cpp boiling_point`: pressure = −(sum of live bad reasons) × (1 + 0.06 × points of resilience and
  professionalism under 10). Each week the most pressured player at **≥ 13** (`story.json boiling.speaksOut`) may
  **speak out** (a major event, chance 0.4 × style). **No tiers, no personal threshold, no cool-off**: the same
  player can speak out again as soon as pacing allows.
- `locker.cpp`: a **trade request** after 3 weeks Unhappy or worse with ego or financial ambition ≥ 12; the AI tags
  him For sale; leaders' sides spread or damp unrest. Withdrawn when mood recovers.
- `negotiation.cpp holdouts_at_camp / holdouts_daily`: underpaid veterans hold in (or, with ambition ≥ 17 and
  professionalism ≤ 8, hold out with daily fines); the AI pays 85 % of the time; every holdout ends **by the
  cut-down**. No escalation, no trade demand.
- `story.json cards`: decision cards for speaks out (meet / fine / ignore), hot seat, holdout (talk / hard line).
- Happy has no effect beyond the +1 rating (`mood.json levels`).

**Research:** RimWorld's minor / major / extreme breaks with personal thresholds and a "catharsis" so the same pawn
doesn't break weekly (genre-systems-review 12.4, H3); RimWorld inspirations for happy pawns (12.5, H1: "add
management-side perks, **do not add on-field buffs**"); CK3 factions with an ultimatum (12.2); Madden's holdout →
public trade demand (12.9); FM's "permission to seek a trade" (fm26-systems-review ranked item 8).

## Principles
1. **Happiness pays off in the front office, not on the field.** Happy stays +1 on the field (05 L2 is approved).
   The upside is events and goodwill that make management easier.
2. **Breaks scale with pressure and personality, then vent.** A break uses up the grievances that caused it; only
   new grievances can fire the next one.
3. **The storyteller stays honest.** Every event has a real cause; cool-offs stop repetition, never hide a badly run
   team (05 #14).
4. **Collective action is real and lawful.** Players can unite, go public and skip voluntary work; nothing breaks the
   CBA (no in-season strikes).
5. **Every escalation offers a way out**: talk, promise (#07), trade, or permission to seek one.
6. **Events change mood and behaviour, never personality** (00 §6).
7. **AI teams face the same events and answer with the same options.**

---

## The design

### 1. Good events for happy players
**Who:** a player at **Happy for 2+ weeks** in a row. **Chance:** about **1.5 % a week** (× 1.5 for team leaders and
captains; × the Events style multiplier, story.json `personalityMult`). **Not major**: they don't use the pacing
cooldown. **No team cap** (E3): the odds are lower for a team that just had one and recover over about 2 weeks. All
numbers are placeholders.

| Event | Who | Effect (through existing systems) |
|---|---|---|
| **Film-room breakthrough** | Age ≤ 26 | +10 on this week's **practice grade** (progression §5d), so more growth this week through the grade factor (§5f). Reported at the Saturday stop |
| **Leader moment** | Team leader or captain | Clears "room unrest" and "troublemaker" reasons in his group; buy-in +2 |
| **Takes a kid under his wing** | Veteran (5+ years), a young player in his room | A **mentoring suggestion** (#08) for that pair, Accept in place (mentoring only runs when assigned) |
| **Recruiter** | Has a named friend (#05) in free agency or on the trade block | That player's **interest in you** rises one word step (09 6g) — "X has been calling him" |
| **Team-first** | In extension talks, loyalty ≥ 12 | His ask to you **−5 %** this negotiation ("he wants to stay") |
| **Community favourite** | Media ≥ 12 or a cast member (05 #16) | Fans +2, media +2 approval |

**Goodwill (standing, no event):** while Happy, a player is **more willing to play hurt** (00 §9 willingness), **takes
a smaller role or position change better** (the bad reason × 0.7), and **won't hold out** (holdout check skipped).
These are behaviours, not personality changes.

### 2. Breaks: three tiers, a personal threshold, and venting
**Pressure** stays as coded (05 L7b; `story.cpp`). Low resilience and professionalism already fill it faster, so the
**threshold only shifts with ego** (no double count): threshold × (1 − 0.03 × (ego − 10)), clamped 0.75–1.25.

| Tier | Pressure (placeholder) | Forms (picked by personality and situation) | Major event? |
|---|---|---|---|
| **Minor** | ≥ 9 | Complains to his position coach · sulks at practice (practice grade −8 this week) · skips voluntary work (offseason) · asks for a meeting | No (rolled-up FYI / Story) |
| **Major** | ≥ 13 (today's speaks-out line) | **Speaks out** to the media (exists) · **trade request** (exists; now also triggered here) · **criticises a teammate** publicly (#5's −25 reason on the target's tie, E1) · demands a role | Yes (pacing) |
| **Extreme** | ≥ 20 | **Walks out of practice** (code-of-conduct fine; the team may send him home for a game, within pro rules checked at build) · a **practice fight** (#05) · a **public trade demand** (section 4) | Yes (pacing) |

- **Form choice:** media ≥ 13 → public forms; media ≤ 6 or professionalism ≥ 15 → private forms (a guarded player,
  as `mood.json estimate`); ego ≥ 15 → demands; a named rival in the room → criticising a teammate.
- **Venting (the cool-off):** when a player breaks, every reason that fed it is marked **vented**: it still counts
  for his **mood** but only **50 % (Minor), 25 % (Major) or 0 % (Extreme)** for his **pressure**. Standing reasons
  (benched, underpaid, shopped) stay vented **by kind** until they lapse for 2 weeks, so being benched again next
  week doesn't refill him. **New** grievances count in full.
- **Cool-off in odds** (E3; replaces the old fixed minimum gap): after a break, his break odds drop sharply and
  recover over about **3 / 6 / 10 weeks** (Minor / Major / Extreme), as #5 does for fights. _Open: whether the
  cool-off also lowers the odds of a higher-tier break (the old gap let a higher tier fire)._
- **What you see:** a break clears the fog on his mood (as loafing does, 05 L3): the reasons behind it show
  plainly. Major and Extreme breaks bring a decision card (existing speaks-out options plus **Promise** from #07).
- **Not a shield:** venting and cool-offs act per player. A badly run team still has many players under pressure, and the
  pacing slider (L7c) is the only team-level limiter, as today.

### 3. Players uniting behind a demand
A **cause** gathers players who share a stake (CK3-style faction, genre-systems-review 12.2).

| Cause | Starts when | Demand |
|---|---|---|
| **Pay him** | A Team leader or Locker room voice is underpaid (the `underpaid` reason), holding out, or in his contract year | Open extension talks |
| **Keep him** | A team leader is tagged For sale or Listening, or rumoured to be cut | Take him off the block |
| **Keep the coach** | The head coach is on the hot seat (story event) while buy-in is High or better | Back the coach publicly |
| **Treat us right** | A Defining or Major bad memory (#05) is written against your team (e.g. you cut an injured starter, broke a promise to a captain) | A gesture: a meeting, a promise (#07), or reversing the move where possible |

- **Who joins:** each player's **stake** = his tie to the subject (#05 friends join first) + same social group + his
  own matching mood reasons + loyalty and competitiveness. Players who would lose (the man competing for that job)
  oppose.
- **Clout:** joiners weighted by #87's voice weights (4 · 2 · 1.5 · 1, E1), divided by the whole roster's weight.
- **Odds, not thresholds** (E3; replaces the old fixed 15 % / 35 % lines): each week, odds that **rise with clout**
  decide whether your captains tell you (FYI, fogged: "players are rallying behind Ellis") and whether they bring an
  **ultimatum** (a Decision with a 7-day deadline). An ultimatum still **needs a Team leader or two Locker room
  voices** behind the cause.
- **Your answers:**

  | Answer | Effect |
  |---|---|
  | **Accept** | Do it (e.g. open talks with an offer in his ask band). Joiners: mood + "the room was heard"; buy-in + (× clout) |
  | **Promise** | A promise with a date or condition (#07). No change now; kept or broken later, with buy-in and memories |
  | **Refuse** | Joiners: mood −; buy-in − (× clout). Leaders who back you damp it (F2, existing) |

- **If refused and clout keeps rising:** one escalation, picked by season: **in the offseason**, joiners **skip
  voluntary work** (OTAs are voluntary; lower attendance lowers growth, progression §8); **in season**, a **public
  statement** (media −, buy-in −). Never a strike.
- **Cool-off:** a cause answered can't return with an ultimatum for **8 weeks** unless its trigger happens again.
- **Pacing:** an ultimatum is a major event.

### 4. Holdouts escalate
Today's holdout or hold-in (03 R13; `negotiation.cpp`) becomes stage 1 of a ladder.

| Stage | When | What happens |
|---|---|---|
| **1. Holdout / hold-in** | As today | Fines (03 B10), missed practice; talks open |
| **2. Public trade demand** | After **14 days** with no offer inside his ask band, **or** at once if he holds a Major bad memory of your team (#05); needs ego or financial ambition ≥ 14 | His agent goes public (news, a major event). AI teams call (incoming offers). Standing mood reason "Wants out" until resolved. Trade tags are messages only (E5): trading him costs nothing on anyone's tie or your credibility |
| **3. Into the season** _(rare odds, not a setting; E6)_ | Ambition ≥ 18 and professionalism ≤ 6, still unresolved at the opener | Misses games; the money and rules (fines, bonus forfeiture) are #40 A9's. Rare |

- **Ways out at any stage:** extend him · trade him · **give his agent permission to seek a trade** (section 5) · a
  **promise** (#07: "extension talks by week 6 if he reports now") · he **caves** (each week, chance from fines and
  lost money × professionalism; Happy-adjacent goodwill doesn't apply while holding out).
- **Memories (#05):** paying him writes "Paid him"; a hard line that ends with him caving writes "Called out"
  (Minor); a trade on request writes "Granted his wish".
- **Today's default end** (every holdout ends by the cut-down) stays for holdouts that don't reach stage 3.

### 5. Permission to seek a trade
_Superseded by #40 A10 (2026-11-21; E6): the route, its settings and price are #40's. This section adds only his mood
and the "he asked" case; the rest is kept for reference._

A real practice (fm26-systems-review ranked item 8): you let the player's agent find a trade.
- **Where:** the player's Contract tab and the trade block (09 5b); also an answer on trade-request, holdout and
  trade-demand cards.
- **Settings:** a **deadline** (default 14 days; in season it ends at the trade deadline) and optional **limits**
  (exclude your division, or a list of teams).
- **What the agent does:** canvasses teams and brings back **offers with a new contract agreed in principle with the
  acquiring team** (the usual reason for this route). They arrive as incoming offers in the to-do and on the trade
  board, marked "via his agent". **You still decide.**
- **Price:** teams know you're selling: offers come at For sale levels (tags.json `for_sale`: ask × 0.8, offer rate
  × 3.0; placeholders).
- **His mood:** if he asked to leave (request, demand, holdout), a standing **+ "Allowed to find a new team"**
  replaces "Wants out", and the "Granted his wish" memory follows if it ends in a trade. If he **didn't** ask, it
  counts as **being shopped** (existing reason).
- **Tags:** no cost (E5). The public tags are gone and trade tags are messages to other GMs only, so granting
  permission breaks nothing.
- **Public:** yes (news).

### 6. How this fits the storyteller
- **Boiling point (L7b):** unchanged formula; tiers and venting sit on top.
- **Pacing (L7c):** Major and Extreme breaks, ultimatums and public trade demands are **major** events and respect
  the cooldown. Minor breaks and good events are **not** major; good events have no team cap, only lower odds for a
  team that just had one (E3).
- **Core cast (05 #16):** cast members weigh ×1.2 for breaks (as today) and ×1.5 for good events.
- **Events settings (05 #15; 09 7a):** frequency and style scale both good and bad events; "off" turns off optional
  events (good events, Minor breaks); Major / Extreme breaks, trade requests and holdouts still happen because
  they come from contracts and mood. Settings lock at save start.

---

## What you see
- **Locker room screen** (Team → Locker room and morale): a **Pressure** view for your players — the coaches' read
  as words (**Settled · Frustrated · Close to speaking out**), fogged by the mood estimate accuracy (`mood.json
  estimate`), never the number; a **Causes** strip when one is rallying (members you know of, its demand, how close
  to an ultimatum as words: **Talk in the room · Growing · Ready to act**).
- **Player page → Personality and morale** (09 6a): recent breaks and good events with dates; "vented" grievances
  marked so you see why he's calmer.
- **To-do** (09 Home): Minor breaks and good events as rolled-up FYI / Story lines; Major / Extreme breaks,
  ultimatums, trade demands and agent offers as **Decisions** with a recommendation and Delegate.
- **Decision cards** add **Promise** (opens #07's builder pre-filled) and, where it applies, **Permission to seek a
  trade**.
- **News:** speaks out, criticism of a teammate, public statements, trade demands, community favourites.
- **Saturday stop:** film-room breakthroughs and practice sulks in the practice report.

## AI teams
- Same events, same tiers and venting, same causes, holdout ladder and permission route.
- AI answers pick by philosophy (03 B9) and personality: loyal ↔ ruthless and win-now ↔ rebuild decide Accept vs
  Refuse vs trade; the existing card rule (best for buy-in, then media) breaks ties.
- AI teams grant permission to seek a trade to players with a public demand when the GM leans rebuild or ruthless;
  agent offers then reach every team, the user included.

## Interactions
- **#05 Relationships and memory:** criticism creates dislikes; causes recruit through friendships; Recruiter uses
  named friends; holdouts, trades on request and Treat us right read or write memories.
- **#07 Conditional promises:** "Promise" on every card; promises answer ultimatums and holdouts.
- **#08 Mentoring:** "Takes a kid under his wing" suggests a mentorship.
- **Trade tags (#40):** messages to other GMs only; trading a tagged player or granting permission costs no
  credibility (E5).
- **#40 A9 / A10:** holdout money and rules; the permission-to-seek-a-trade route (E6).
- **Progression (progression.md §5d, §8):** breakthroughs and sulks move the practice grade; skipped voluntary work
  lowers offseason attendance.
- **#10 League moves and news (Group 6):** AI trade demands and agent-led trades are league stories.
- **#15 Owner model (Group 9):** public statements and trade demands may touch owner standing (left to #15).

## Soak checks
- Breaks per team-season by tier (target: Minor 4–8, Major 1–3, Extreme ≤ 0.5).
- **Repeat rate:** share of breaks by a player who broke in the previous 6 weeks (should be near zero except on new
  grievances).
- Good events per team-season (2–5), and their split by kind.
- Ultimatums per team-season (≤ 1 on average; 0 for well-run teams in most seasons).
- Holdouts reaching stage 2 (a few a league-season); stage 3 (rare).
- Permission-to-seek trades completed league-wide a season (a handful).
- Buy-in and atmosphere distributions vs team results (bad teams should still have trouble).

## Build notes
- **Data:** `story.json` gains `breaks` (tiers, forms, ego shift, venting shares, cool-off odds and recovery weeks),
  `upside` (events, chances, the recent-event odds drop, effects), `causes` (triggers, stake weights, weekly odds by
  clout, answers, escalation, cool-off); `contracts/negotiation.json holdout` gains the ladder (days to stage 2,
  traits, the stage-3 odds, cave chance). Permission's deadline and price are #40 A10's.
- **Code:** `MoodReason` gains a `vented` share; `PlayerFile` gains last break day and tier; `story.cpp` picks tiers
  and forms; causes as a small per-team list in `LockerRoom`; holdout ladder in `negotiation.cpp holdouts_daily`
  (today ends at the cut-down); permission as a timed state that feeds `trades.cpp` AI offers with an agreed
  extension. Cards gain Promise and Permission answers.
- Upside effects use existing hooks: practice grade (progression build), interest steps (free agency), negotiation ask.

## Questions for Rob
1. **Keep Happy at +1 on the field and put the upside in the front office?** Recommend **yes** (05 L2 stays; research
   H1 warns against on-field buffs).
2. **Move stress and break events from "later" into v1 (stage 6) as this tier system?** Recommend **yes**; it fixes
   the repeat-speaker problem in today's code.
3. **Venting by reason (grievances already aired don't refire) plus a minimum gap?** Recommend **yes**.
4. **Collective demands can escalate to skipping voluntary work in the offseason, never a strike?** Recommend
   **yes**.
5. **When a player publicly demands a trade, can you drop his tag (e.g. Not for sale) or grant permission without the
   credibility cost?** Recommend **yes with him and his agent only** (he released you from the promise); the
   league-wide reputation hit still applies. This changes 03 R2, so it's your call.
6. **Holdouts into the regular season as a rules setting, off by default?** Recommend **yes, off by default**.
7. **Permission-to-seek-trade offers priced like For sale?** Recommend **yes**.
8. **Should "Events: off" also stop Minor breaks and good events, but not contract-driven ones?** Recommend **yes**.
9. **Consistency:** two proposals make exceptions to 03 R2 "breaking a tag costs credibility": #6 Q5 (no cost with
   him and his agent when he publicly demanded the trade) and #16 §7 (a new regime clears any tag in its first 30
   days at no cost; inherited promises at half credibility in year one). _Recommend: approve both together, each
   limited as written; both change an approved rule, so they need Rob's call._
