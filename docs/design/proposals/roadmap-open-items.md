# Management roadmap: open items (from 2026-12-12)

Items still open after M1 and M2 were merged into main (Rob 2026-12-12). Each line says what's left and where it
lives. Strike an item through, with its date and commit, when it's done.

## M2 leftovers (still open)

- **Seen in Unreal.** The new parts compile in the editor but haven't been looked at on screen:
  - the watched game-day page;
  - the scoring summary at the final;
  - the Play prompt when the depth chart has holes ("Fill the depth chart" / "Head coach fills it, play");
  - Home's starters panel, read from the depth chart (24 rows);
  - your players' rating ranges.
- **The roadmap's done check.** Not yet run: a whole game called by the booth whose box score matches.
- **Featured players.** Set in the weekly game plan (up to two of your players to get the ball more), but the sim
  doesn't read them. This waits on a bible rule for what featuring a player does.
- **The depth chart cover bug.** When your listed starter is hurt, the game doesn't move your #2 up: the spot is
  filled by the head coach's best pick. Usually that's your #2, but not always, and Home shows your #2. Recorded in
  the Roster Building Bible, where the depth chart will be defined in full first.

## Other open items

- **Q19:** waits until Rob says.
- **The Reader rename:** approved (overnight Q11); rename one of the two `Reader` structures. Not started.
- **Development labels:** the development labels and the Home development tile still use the true potential gap.
  They should use your staff's potential range, as the player page and roster now do (M1).
- **Free agency delegation button:** staff bid for your club only when free agency is delegated
  (`GameSession::delegate_free_agency`), but no screen offers it yet, so today they never bid for you.
- **Bible items set aside for later:**
  - save size, to investigate (Game Modes, Menus and Saves Bible);
  - one definitive roster-minimum table (Roster Building Bible);
  - season stats moved into the World, together with playoff and preseason stats kept apart (Stats, Analytics and
    Records Bible).
- **The 0.594 strength test.** "Placeholder results follow strength" measures 0.594 against > 0.6. This is a
  tuning number, so it needs a proposal and Rob's yes first.

## M3 to M5 leftovers (2026-12-12, branch mgmt/m3)

Each milestone's done check passes as a headless test (test_m3_roster, test_m4_running, test_m5_people). Still open:

- **Not seen in Unreal.** The editor builds with the new nav pills; nobody has opened the screens there yet.
- **Reporters (M5).** There's no bible rule for reporters (#55 is marked not built), so none were built. The News
  page now has the #118 filters and rumours. It has no search box yet, because pages have no text input.
- **Roster minimums.** M3 makes in-season fills of your 53 and of short groups yours (or your staff's, if you hand
  over roster cover). This leans on the open roster-minimum table in the Roster Building Bible.
- **The room's loose ends:**
  - a trade request makes no to-do;
  - benching a promised starter doesn't warn you (`promise_warning` has no caller);
  - offered one-on-ones still go to the head coach after `openDays`.
- **The owner and the money:**
  - a plain "yes" from the owner talk grants nothing;
  - the direction (`set_direction`), the per-game ticket, concession and merch levers, and the business priority
    have no commands.
- **Legality fallbacks kept (M3):** these still happen for you, and the log says so:
  - your staff cut past 53 at the cut-down deadline;
  - they decide options still open at their deadline;
  - they fill a staff seat still open when camp opens.
