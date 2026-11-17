# Catch-up for the Topics 1–2 build (`mgmt/topics-1-2`)

_Written 2026-11-16 on `main`. The build branched from `4bf8cb1`, before these design changes. Apply them
on the build branch **after MG14** (or when the run ends), as one follow-up milestone "MG15: catch-up",
with tests, and log any choices in the inference log. Most are data changes._

## Topic 1 — rules data (from the pro rules review, `docs/research/pro-rules-review.md`)
1. **Tiebreakers:** separate **division** and **wild-card** procedures, not one chain. Wild card: conference
   record before common games; common games need ≥ 4; reduce each division to one club first;
   head-to-head only as a sweep; restart at step 1 whenever a club drops out. Steps in
   `docs/research/pro-rules/05-league-discipline.md`; design ref Topic 1 T5. Add multi-way tie tests for both.
2. **Challenges:** extra challenge after **one** success (max 3); a lost challenge costs a timeout
   (Modern pro preset).
3. **Offseason cap rule setting:** default **pro top-51** (under the cap from day one of the league year,
   only the top 51 cap hits count until the regular season); old over-cap window + compliance date is
   an option.
4. **Missing rules → rule settings with pro defaults:** every item in section B of the review that is
   rules data (out-of-bounds clock, penalty enforcement, kickoff spots, hip-drop ban, OT detail, official
   error rate, auto-ejection, roster numbers — 48 actives / 47 unless 8 OL + emergency 3rd QB, IR
   numbers, waiver order, 90-man offseason roster, etc.). Values the sim doesn't use yet are still loaded
   and validated.
4b. **2026 rulebook check (2026-11-17):** the Rule settings table (Topic 1 #20) gained clock triggers, play-clock
   resets, runoff window from the two-minute warning, OT chance-to-possess and hard cap, kick spots as offsets from the
   kick spot, the penalty enforcement model (auto first down default + exceptions, 7 loss-of-down fouls, basic spots,
   double fouls), a foul-code catalogue, replay outcomes and jersey ranges. Load and validate them as rules data with
   pro defaults (see `docs/research/pro-rules/01-on-field.md` and `02-game-operations.md`, "2026 rulebook
   additions"). Tripping = 15. Leave the kickoff fair-catch value as a setting (unresolved).
5. **League sliders (Topic 8 X2):** injury rate, penalty rate, fatigue, rust strength, and official error
   rate **which can only be lowered from realistic**.

## Topic 2 — player model and ratings pool
6. **New rating — Coverage: `route squeeze`** (CB/S): staying in phase on deep routes, hands on the
   receiver, pinning him to the sideline. Generated like press (correlates with press, strength, arm length).
7. **New rating — Receiving: `hand fighting`** (WR/TE): beating downfield contact; counters route squeeze.
   Correlates with release and strength.
8. **Aggression tendency redefined:** impulsiveness — commits early and all-out on the first read ↔ waits
   to confirm. Raises variance, not quality; **not a penalty factor**. Only the definition / label text
   changes in data unless the generator tied it to penalties (if so, remove that link).
9. **Preferences — final list (Topic 5 S1–S2):**
   - Players: winning (direction: contender now / doesn't care), playing time / role, money (top dollar /
     right fit), contract length (security / short "prove it"), hometown, loyalty to original team,
     climate (warm / cold), market (big stage / quiet town), scheme fit, home country (international
     players), taxes / take-home pay, coaching style (player's coach / disciplinarian), playing with
     friends.
   - Coaches: winning, money, job security, control, scheme freedom, market, climate, hometown.
   - Generation: most low, **2–4 that matter a lot**; importance drifts slowly with age (veterans: winning
     up; young players: money and playing time up). Fogged.
10. **Staff ratings unchanged at 24** (Topic 6 U1 confirmed business staff reuse the 5 business ratings).

## Lore data
11. Conference **Cascade League → Timberline League**.
12. Player name **Corey Albright → Corey Ashbrook** (if the sample names were used as data).
13. Name generator: block exact full-name matches with a data list of notable real players
    (`docs/research/lore-name-check.md`).

## Not for this build (context only)
Route squeeze contact contest and speed cap (`docs/handoffs/sim-note-downfield-contact.md`, sim session),
rust (Topic 4), hierarchy / chemistry / identity (Topic 5), business (Topic 6).
