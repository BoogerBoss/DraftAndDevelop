# #68 Career backgrounds for everyone — proposal

_Status: **closed 2026-11-26, folded into the one person model (#27).** Rob: coaches, players and everyone are just
people; when a player retires nothing changes, he stays the same person with the same background. So a background is
simply his **career history** on the person layer, which everyone already has. No paths, no nudges, no new data.
What remains:
1. **League start:** people who exist at league start (coaches, scouts, executives, agents, owners) get a short
   written history (1–3 past jobs) that **matches their rolled numbers** (labels describe, numbers act). #13 already
   does this for college coaches.
2. **Systems that read history keep reading it:** #13's retired players (approved), and #44's GM philosophy, whose
   stand-in background becomes his real past jobs (same effect).
The sections below are the superseded draft, kept as a record. (Written 2026-11-26.) Group 8 of the implementation order. Not current until
approved. Every number is a placeholder to tune._

## What exists today
- **The one person model** (#27, approved 2026-11-19): everyone shares one person layer (personality, traits,
  preferences, relationships); a career change keeps it.
- **Players' pre-pro background facts** (#2 §6, in code: `Background` in player.h): school, convert, two-sport, new to
  the game… They nudge rolls; they aren't types.
- **GMs:** #44 seeds the philosophy from a **stand-in background** rolled per GM (scouting · coaching · cap ·
  analytics; in code: `background`, `coachingSide` in draft_types.h), until #68 is built.
- **Retired players join the staff pool** (#13: mostly QC coaches, sometimes position coaches or scouts).
- **You:** a background label at setup, flavour only (#16 R11).
- **Agents** have a style (#42); **owners** a personality (#15); **media** wait for #55.

**Gaps:** coaches, scouts, agents and owners have no career path; nothing links what a man did to how he starts a
new job; people at league start have empty careers.

## Principles
1. **A background is what he did, not a type.** One short path word plus the facts (positions, schemes, years).
2. **It seeds once, at creation.** After that, his ratings and leanings grow like anyone's. Since #163 everyone
   carries every rating from generation, so a job change creates nothing; see B2.
3. **Small nudges to existing things.** No new ratings, no new scales; odds, not guarantees.
4. **After league start it's simply his record.** Only people who exist at league start need a made-up past.

## The design

### B1. What a background is
- **A path word** from a short list for his job (B3), e.g. "Former linebacker", "Defensive coordinator path",
  "Cap specialist".
- **The facts:** positions played or coached, schemes, years, clubs. For people created after league start these
  are just his real history.

### B2. When it seeds
- **At creation** (league start, a new staff member generated for the pool).
- **When he changes job:** his record so far is his background for the new job (a retired linebacker becoming a
  coach) and sets his path word. **Since #163 (Rob 2026-12-03) the switch creates no ratings:** he already carries
  them, and his career so far has moved them (a player's through #166). How a record nudges carried values, once or
  over the career, is #165's to settle; until then B3's nudges are read as targets for that drift.

### B3. Paths and what each seeds
| Job | Paths | What it nudges (existing things only) |
|---|---|---|
| **Coach** | Former player (his position) · Career coach (offence / defence / special teams) | Group sliders: his old position group or the side he coached starts higher (about +2 on 1–20); scheme preference from the schemes he played or coached; a former player starts with a little more Influence with players at his old position |
| **Scout** | Former player · Area scout · Analytics hire | Judging areas: a former player judges his old position group better; an area scout knows his region; an analytics hire leans to measurables and data |
| **GM, executive** | Scouting · Coaching (offence / defence) · Cap · Analytics | #44's philosophy, as the stand-in does today (replaces it) |
| **Agent** | Former player · Lawyer · Agency-trained | #42's style: former players lean player-first, lawyers hard bargainers, agency-trained balanced |
| **Owner** | Self-made · Inherited | #15's personality: self-made owners lean involved and impatient; inherited owners patient and less involved |
| **Media** | Former player · Career journalist | Waits for #55 |
| **Player** | No change: #2's pre-pro background facts | — |
| **You** | Label only (#16 R11) | Nothing |

### B4. League start
Each person who exists at league start gets a path and a **short made-up history**: 1–3 past jobs with years
(e.g. "LB coach, 2017–2021 · Defensive coordinator, 2022–2025"), consistent with his age and path. No seasons are
simulated.

### B5. What you see
- **One line on his page** (#71 when it's designed; the Career tab until then): "Former linebacker, 9 seasons ·
  Defensive coordinator path".
- **Why?** on a seeded rating or leaning names it: "+2 from his background (former linebacker)".

## AI
No change: AI clubs hire from the same pool and read the same seeded values.

## Not in scope
- A new rating or scale.
- Simulating past seasons for league start.
- Changing players' pre-pro background facts.

## Soak checks
| Check | Target |
|---|---|
| Coaches who are former players | about 40–60 % |
| Former-player coaches' old group slider vs others' | higher by about 2 |
| GM philosophy spread vs today's stand-in | unchanged |

## Build notes
- One `CareerBackground` on the person layer: path, facts, made-up past jobs for league-start people.
- Replace the GM stand-in (`background`, `coachingSide`) with it.
- The seeding runs in the existing generators (staff, agents, owners) and in #13's retired-player pipeline.

## Questions for Rob
See the condensed list sent 2026-11-26.
