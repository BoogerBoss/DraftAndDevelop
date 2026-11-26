# Afternoon, 2026-11-25: the sim session's summary for Rob

Nothing is committed (waiting for your word) and nothing is pushed. Nothing has been played with a controller.

## 1. Animation step 1: the floatiness fix (built)
- **Plan:** `docs/handoffs/animation-step1-plan.md` covers all three steps: what gets copied from the sample and its
  size, the sim hooks needed, the delay design, and the risks.
- **Step 1 changes:**
  - Firmer upper-body springs.
  - The neck and head now ride the chest instead of floating.
  - 40% of the upper body comes straight from the animation.
  - Feet the animation plants stay pinned until he lifts them.
  - A 0.15 s blend when the clip changes, instead of a pop.
  - Code only: no assets were copied, and there's no Animation Blueprint to maintain.
- **See it:**
  - `docs/media/animation/step1_before_after.mp4`: the same play, before on the left and after on the right.
  - `step1_before_after.png`: three moments from it.
  - In the stills, arms stay in, the bodies are steadier, and the QB holds the ball up.
- **Try it yourself:** `-FootballOldAnim` on the command line brings back the old look.
- **Review notes:** `docs/handoffs/animation-review.md`.

## 2. The play record for the data hub (#14 Part A1, built)
- **What it is:** every snap now leaves a compact record, `Game::plays()`:
  - the situation before it;
  - the call: personnel, box, rushers, coverage family;
  - who did what: passer, target, carrier, tackler, cover man, pressurer, sacker...;
  - pass, run, line and route detail;
  - the result and any flag;
  - kick detail.
- **Size:** 104 bytes a snap, about 17 KB a game, about 4.5 MB a season.
- **Test:** for 12 games (full and fast mode), the records add up exactly to every player's stat line and the team
  totals.
- **Rulebook:** section 32, "The play record".
- **A small addition inside the play** (read only, nothing played changes): who was blocking each rusher at 2.5 s,
  and which eligibles ran a route.
- **Spikes:** a spike is a record kind, but the sim never calls one yet.

## Checks
- **Sim tests:** all 333 pass.
- **Management tests:** all 327 pass.
- **Unreal build:** passes.

## What I need from you
1. **Step 2, the running animation: how to get each player's path a moment ahead.** The brief said "run the sim
   0.3 s ahead and show it that much behind".

   | Option | What it means | Cost |
   |---|---|---|
   | **A. The brief's** | Everything on screen is shown 0.3 s late | Your stick shows up 0.3 s late, which I expect to feel sluggish |
   | **B. My pick** | Each frame, a copy of the play runs 0.3 s ahead just to learn the paths, while what you see stays live | No delay; needs a small sim change (the play has to be copyable) |
   | **C. Estimate** | Guess the paths from speed and intent | No delay, less exact |

2. **Step 3, contact:** the hurdle and the QB slide need two small read-only hooks in the sim (the move used in a
   tackle attempt, and a "he slid" flag). OK to add them? Tackles, shoves and get-ups don't need anything new.
3. **Commits:**
   - Step 1 and the play record are ready to commit, one commit each.
   - Last night's open questions are still waiting: the bubble screen, the jump cut, the route squeeze, the pump
     fake, busts and the motion check.
