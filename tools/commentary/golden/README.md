# Golden booth broadcasts

A frozen set of booth transcripts that every later booth change is diffed against (booth plan, Phase 0:
`docs/booth-improvements-plan.md`). A change that should not alter what the booth says must give no diff.

**What's in the set:** `tests/booth_golden/` holds 21 games:

- 20 AI-vs-AI games: `tune --booth` with game seeds 1 to 20 (`seed_N.tsv`).
- The league's week 14 replay: `leaguesim --booth 13`, Pittsburgh Forge at New York Skyline (`leaguesim_w14.tsv`).
  It is repeatable since the scoreboard hands the booth the day's other finals in game-id order (Phase 0.3).

Each transcript has one row per booth line: play index, quarter, clock, event, speaker, slot, rule id, variant index
and the text. `manifest.json` holds the exact commands that make them (leaguesim's `--out` goes to the run's temporary
folder, never `docs/`).

## Running it

Build first (`cmake --build build/all --config Release --target tune leaguesim`), then from the repo root:

```
py tools/commentary/golden/diff.py
```

- **Exit 0:** nothing changed.
- **Exit 1:** something changed. It prints a summary (games and lines changed), then each change: the game, the play
  index, the old and new rule id, and the old and new text.
- **`--update`:** prints the same summary, then overwrites the stored set. Use it only once a change to what the booth
  says is intended.
- **`--data DIR`:** reads the line files from `DIR` instead of `data/commentary`. This is for testing on a scratch
  copy; never point it at the real files with an edit you don't mean to keep.

It is not part of the test suite yet.

## The flags it uses (output only, off by default)

- `tune --booth N --booth-golden DIR`: also writes every game's transcript to `DIR/seed_<seed>.tsv`.
- `tune --booth-seeds A-B`: plays game seeds A to B (instead of the usual series).
- `tune --booth-data DIR` / `leaguesim --booth-data DIR`: the line files from another folder.
- `leaguesim --booth W --booth-golden FILE`: also writes the game as a transcript.
