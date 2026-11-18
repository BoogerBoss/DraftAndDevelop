# Shared brief for the football philosophy research (2026-11-17)

You are one of nine researchers. The project is a realistic American football game: a deterministic C++ play
sim plus deep franchise management, in a fictional pro league. Your notes feed two users:
- **The play sim.** Its current rules are in `E:\football\docs\rulebook.md` (read the sections relevant to your
  slice, and section 20 "Not built yet"). Earlier coverage research: `E:\Football Game\reports\NFL zone defender
  rules.md`, `NFL man coverage technique.md`, `NFL defensive coverage review.md`.
- **Management** (schemes, playbooks, game plans, scheme fit, coordinators). Design:
  `E:\football\docs\design\04-running-the-team.md` (section A). The build's current scheme data:
  `E:\football\.claude\worktrees\topics-1-2\data\schemes\schemes.json`. Player roles per position group:
  `E:\football\.claude\worktrees\topics-1-2\data\players\positions.json` (`roles`).
Read those first (skim; don't copy them). All files are read only. Write only your own notes file.

**Scope:** modern football only (2015 onward; mention older roots in one line at most). Pro level first; college
only where it shaped the pro game (Air Raid, RPO). Real coaches and teams may appear in your notes as examples;
the game will use generic names.

**For every system / concept you cover, give (as fits your slice):**
1. **Identity and core beliefs** (what it is trying to do and why).
2. **Personnel and roles it needs**, and the key ratings for those roles (in terms a ratings model can use:
   speed, size, strength, technique, recognition, etc.).
3. **Structure:** formations / fronts / personnel groupings, the concept menu, how it's called.
4. **Assignment rules** at concept-family level: who does what, reads, landmarks, gap fits, blocking rules
   (enough for a sim to implement a first version; flag where a deeper pass is needed).
5. **Real usage data with numbers, year and source** (rates by down / distance / field zone, league-wide and for
   notable teams; e.g. play-action rate, two-high rate, blitz rate, motion rate, 4th-down go rate).
6. **Strengths, weaknesses and counters** (what beats it, what it beats).
7. **What it means for our data:** suggested fields / values for a scheme library entry.
8. **Gaps vs `rulebook.md`:** what the sim lacks for this, in priority order.

**Method:** WebSearch (standard mode; send several searches per turn) and WebFetch. Prefer data and coaching
sources (coaching clinics, coach interviews, film-study sites, Next Gen Stats, Sports Info Solutions, PFF,
Sharp Football Analysis, FTN, nflfastR analyses, The Athletic, Match Quarters / Football Concepts style blogs).
Paraphrase; never copy long passages. Mark anything you couldn't source as an estimate.

**Output:** your notes file (path in your prompt): a one-paragraph summary, then sections per system / concept,
then "Data suggestions" and "Rulebook gaps", then a source list (URL + one line). Aim for dense and skimmable,
roughly 400–900 lines max. Return a 10–15 line summary of the most important findings.
