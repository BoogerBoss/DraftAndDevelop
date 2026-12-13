# The Game Modes, Menus and Saves Bible (bible 23; [index](bibles-index.md))

How the game is started, navigated and kept: the game modes, the menus, the management screens, saves and file formats.

**Status: stub** (created 2026-12-10, Rob). Nothing here is ruled yet. A rule counts as settled only when it is
reviewed and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs
and the proposals are what's built, not what's ruled.

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- **Game modes:** franchise and career, single game, and any others (the fantasy-draft league start is a long-term nice to have). *Stub.*
- **Menus:** the front end, setup and options. *Stub.*
- **The management screens** (Rob 2026-12-10): the hub, the to-do list's workings (08 I1, X3; 09; 00-systems §15), notifications, the roster and depth chart screens. The to-do list's catalog of items stays in Calendar and Weekly Flow. *Stub.*
- **Saves and file formats** (Rob 2026-12-10): save files, determinism and seeds, plays and playbooks as data (#138, #139). *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date.

### Terms

- None captured yet.

### Rules

- The topic docs 08-interface-and-tools.md and 09-ui-flow.md and the UI prototype (proto/ui, results only, no 3D) hold today's screen design. (2026-12-10)
- C9 setup (00-systems Conflicts): whether setup shows the generated history; measure how long it takes, then decide. (2026-12-10)
- #138 plays as data and #139 defensive playbooks as data: the file format half lives here; the plays themselves in Offense and Defense. (2026-12-10)
- The licensed-data rule (FLA is commercial) is in the bible index's general rules. (2026-12-10)
- **Save size, to investigate in detail here** (Rob 2026-12-12, overnight Q10b / Q10e2). M1's whole-World saves
  (branch mgmt/m1) measured 25 MB for an 8-team league in October of year two and 302 MB for a 32-team league at year
  12, growing about 25 MB a season. Biggest parts at year 12: the event log 66 MB (never trimmed), analytics 48 MB
  (two seasons of play records), player ties 31 MB, people files 30 MB, deals 14 MB, scout reads 14 MB. Options to
  weigh: keep only the last few seasons of the event log and ties (stories and soak checks read the log), compress
  the save (no zlib in the build yet), keep play records out and rebuild analytics from box scores. Decide here.
- **Autosave: three slots in rotation** (Rob 2026-12-12, overnight Q10c): "Autosave 1" to "Autosave 3", the oldest
  overwritten each time, so one bad save can't lose a career. Built on mgmt/m1.
- **Saves across builds** (Rob 2026-12-12, overnight Q9): until 1.0 a save from a build whose data structures differ
  is refused (M1's schema check); versioned migration forward comes later. 09 7c's "saves never break" applies from 1.0.
- **The staff pop-up (Rob 2026-12-12, to review):** the rule lives in the
  [Calendar and Weekly Flow Bible](calendar-and-weekly-flow-bible.md) (Rules: the staff pop-up). Before any staff move
  for your club in an area you haven't delegated, a pop-up says what the staff would do and offers three choices: a
  one-time staff fix, full delegation, or leave it to me. This bible owns how the pop-up looks and behaves on
  screen: when it interrupts Continue, its three buttons, and how it ties to the to-do list. "Leave it to me" is a
  hard wall where the game can't go on without the fix: Continue stays held until you fix it, take the one-time fix
  or delegate.

### Measures

- None captured yet.

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Calendar and Weekly Flow (the to-do list's catalog; the staff pop-up rule), Knowledge and Fog (what each screen may show), Visuals (the look), Offense and Defense (playbooks). Pointed to from: 3D Gameday, Difficulty and Settings.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-10: created as a stub (Rob, the bible reorganization).
