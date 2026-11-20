# Handoff: fog and scouting rebuild (management), plus coaching duties

_Written 2026-11-20 by the design session for the management session. Read this whole file first. Same architecture,
rules and logs as [topics-3-6-implementation.md](topics-3-6-implementation.md) and the progression rebuild; where
this file is silent, those apply._

## 1. Goal
Build the fog and scouting design Rob approved on 2026-11-20, on top of the progression rebuild (main 99e8783 or
later), working **without stopping for questions**. When the design is silent or ambiguous, make a reasonable choice,
log it in the inference log (`fog-scouting-inferences.md`: question, choice, why, design reference, data or code),
prefer choices that live in data files, and continue.

Sources, in this order of authority:
1. `docs/design/proposals/25-exact-ratings.md` (approved): bands by years in the league, time with you, weekly
   narrowing by the practice-reports reader and exposure, potential bands, the scouting margin with the S-curve,
   public floors, the meter, AI teams, soak checks, build notes.
2. `docs/design/proposals/36-scouting-reveals.md` (approved): three tracks (Football, Character, Medical), unlock
   ladders, letters for everyone not on your team, gains by source and focus, access factors, the scouting jobs page
   and queues, coverage targets by draft day, soak checks, build notes.
3. `docs/design/proposals/24-wording-standard.md` (approved): letters, word ladders, "None" interest, one Fans
   value, Atmosphere vs Home-field advantage, likelihood words, own staff exact with banded potential.
4. `docs/design/proposals/28-practice-report-duty.md` (approved): the practice-reports reader (#25's narrowing reads
   it).
5. `docs/handoffs/sim-integration-notes.md` §3.7 and `docs/rulebook.md` §28: the game-day coaching block the sim
   now reads (`CoachingContext` in `sim/include/footballsim/game.h`).
6. `docs/design/00-systems.md` §7–8 (summaries; the Projection rename) and the backlog.

## 2. Milestones (in order)

**FS0: gap check.** Branch, read the sources, and list what the code does today against them: `fog.json`,
`scouting.cpp`, `reports.cpp` (band_open_width, band_narrowing), `health.cpp` (season_band), the knowledge layer,
and any duty code. Write the gap list at the top of the progress log.

**FS1: coaching duties (management side).** Who holds each duty, including shared duties, the practice-reports
duty (#28) and who calls each side's plays, with workload. Build it from the staff docs and §3.7, then fill a
per-team record shaped like the sim's `CoachingContext` (play-callers, plan quality, situational plans, scheme
knowledge, influence, workload effect). Don't change sim/; if the adapter needs anything the sim lacks, write it in
`sim-integration-notes.md`.

**FS2: data model.** `fog.json`: the `seasonalBands` block (#25 build notes) and the `tracks` block (#36 build
notes), replacing the old pct fields. The knowledge layer stores three track % per team per player and a half-width
per rating for rostered players. Save migration: today's single % becomes the football %; character and medical
start at their floors (medical 100 for own players).

**FS3: own players' bands (#25).** Opening widths and floors by years in the league, +2 when new and one −1 step
after a full season with you, weekly narrowing (0.2 × reader × exposure; offseason programme at 0.5), every rating at
the same rate, serious injury reopens to ±3, potential bands (projection difficulty start, yearly step, floors 6 / 4,
+6 for an injury that can cost potential), the meter cut-offs. Drop the "exact potential" path.

**FS4: other teams' players and prospects (#25, #36).** Scouting margin (year width + 16 × (1 − S(p))), public
floors by player type, own players starting at your % with no floor, the league-year falls (character −10).

**FS5: the three tracks and unlocks (#36 §1–2).** Organisation as speed, judging skills as accuracy (rename the
scout's potential judging to **Projection**), unlock ladders per track with the chance roll, false notes, the
medical 90 % cap without your physical (shown as a requirement), the 100 % payoffs and "Fully scouted" marks.

**FS6: sources and gains (#36 §3).** Weekly coverage per scout, focus split (Full workup default 60/25/15, Tape,
Background, Records), interviews, visits, combine medicals shared with every team, all-star week, pro days, staff who
worked with him, games against him, TV, free-agent talks, physicals, own-player gains, access factors.

**FS7: scouting jobs (#36 §3b).** Job types (players, lists, team rosters with team knowledge, filter searches for
prospects or pros, regions, parts of the draft, hidden gems), assigning with presented options or Auto-assign, a
queue per scout, weekly results in one report, overload slipping Concentration, staff-recommended searches. Headless:
the data and logic a Scouting page needs, shown in the report viewer.

**FS8: AI teams.** AI scouting uses the same jobs, tracks and floors (both proposals' "AI teams" sections). AI
decisions read their own fogged knowledge, never the truth.

**FS9: wording (#24).** Letters for everyone not on your team (overall potential as a letter range), the word
ladders, likelihood words, Fans, Atmosphere / Home-field advantage, in every report and export.

**FS10: soaks.** Both proposals' soak checks: coverage by draft day (~50 deep / 120 fundamental / 140 light / 75
floor of ~384), track % by player type, unlock rates by % and skill, interview and visit use, false notes, band
widths over careers against #25's scenario tables. Tune the placeholders toward the targets and record the final
numbers in the progress log.

## 3. Rules for this run
- Work only in the worktree `E:\football\.claude\worktrees\topics-1-2`, on a new branch from main:
  `git switch -c mgmt/fog-scouting main`. Another session works in `E:\football` on sim/ and unreal/; never touch
  its files.
- Rob authorises a commit at the end of each milestone on that branch. Never push, never merge into main, never
  rewrite history, never commit build output.
- Don't change sim/ or unreal/. Put sim-side needs in `docs/handoffs/sim-integration-notes.md`.
- Every milestone ends with the build green, all tests passing and the reports and viewer regenerated. If something
  won't pass after a real effort, log it, make the smallest safe choice and move on. Don't skip silently.
- Keep `fog-scouting-progress.md` updated after every milestone so a fresh session could resume.
- Still ask before anything destructive.

## 4. Finish
Write `docs/handoffs/fog-scouting-review.md`: what was built per milestone, the soak results against the targets,
every inference Rob should look at (most important first), and questions for Rob. Put a summary at the top of the
progress log. Then tell Rob in plain words where it stands.
