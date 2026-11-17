# Shared brief for the deep pass (areas 1–4), 2026-11-17

You are one of four researchers turning the broad pass into **implementation-ready rules** for the play sim.
Read first: `00-summary.md` and the broad notes named in your prompt (same folder), then `E:\football\docs\rulebook.md`
in full (it is how the sim plays today: its coordinates, names, timings and section 20 "Not built yet"), then skim the
sim source it describes (`E:\football\sim\src\*.cpp` and `E:\football\sim\include\` if present) so your rules use
the sim's coordinate system, units, existing role names and structures. Everything is read only. Write only your file.

**What "implementation-ready" means:** a programmer can build a first version from your file without more research.
- Exact numbers: alignments (yards / metres in the sim's coordinates), depths, landmarks, timings in seconds, speeds.
- Per-position assignment rules written as decision rules (if / then, with triggers and priorities).
- Every tunable number as a **data table with a default value and a real-world source or "estimate"**.
- **Interfaces:** what this part needs from the others and gives to them (e.g. the front gives each defender a gap;
  the run engine reads it).
- **Test and tuning targets** with real numbers (what to measure, the target range, the source).
- **Build order:** smallest useful first step, then increments, each testable.
- **Failure modes** to watch for (exploits, degenerate behaviour) and how to detect them.

**Shared conventions (all four files must agree):**
- Area 1 (formations / alignment / personnel) owns: the formation coordinate convention, personnel and package
  names, strength calls, receiver numbering (#1/#2/#3 from outside in), and secondary / LB alignment adjustments.
- Area 2 (fronts / run engine) owns: defensive line technique numbers (0, 1, 2i, 2, 3, 4i, 4, 5, 6, 7, 9), gap names
  (A/B/C/D, play side / back side), front names, run-fit roles (force, alley, cutback, spill / box).
- Area 3 (QB reads) owns: route definitions and depths, concept read types, drop depths and timing, shell names.
- Area 4 (play-action / protection / pressure) owns: protection names and rules, pressure and stunt names, the
  play-action bite model.
Use the other areas' names where you touch them; if you must assume one, state it in an "Assumed from area N" list.
Prefer the sim's existing names where they exist.

**Sources:** the broad notes first; then coaching material (clinics, coach-written playbooks and glossaries, film
study sites), and data (NGS, PFF, SIS, Sharp, nflfastR analyses) for targets. WebSearch standard mode, several per
turn. Paraphrase. Mark estimates.

**Output:** your file (path in your prompt), roughly 600–1,000 lines: summary, interfaces, rules, data tables, targets,
build order, failure modes, "Assumed from area N", sources. Return a 10–15 line summary.
