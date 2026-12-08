# Live kick returns: you run back kickoffs and punts

_Status: **plan, 2026-12-04** (Rob: "why can't I control my player on the kickoff return?" ... "plan it"). Not
built. No number yet; Rob to assign one._

## Today
- Every kickoff and punt is played in full by the sim inside the game's turn between snaps (`Game::kickoff`,
  `Game::punt`, `KickPlay(ks).run()`), with the AI driving all 22 players.
- The 3D game gets the finished kicks from `Game::kicks()` and **replays** them (`StartKick` / `StepKick`). The camera
  sits behind the returner, so it looks like your play, but nothing you press reaches him. Y only fast-forwards.
- Kicks happen deep inside the game's flow: at the opening kickoff (the `Game` constructor), after every score, at
  the start of the second half and overtime, and on fourth down (`setup_for_next` → `fourth_down_kick` → `punt`). So
  the game can't simply stop and wait in the middle of one.

## What you get
- **When Home receives a kickoff or a punt, you are the returner, live.** Coverage, blockers and the kicker stay AI.
- **Before the catch:** the AI gets him under the ball (like your QB's drop) until you touch the stick. From then on
  he's yours. The catch itself is automatic when he's under it, the same as today.
- **Punts: Y calls a fair catch** while the ball is in the air. Move away from it to let it go.
- **Kickoffs: X takes a knee** when you catch it in the end zone (a touchback, to the 35 under today's rules).
- **After the catch, the ball-carrier controls you already know:** stick, RT to sprint, right stick for the jukes and
  the truck, the face-button moves.
- **AI vs AI, watch mode and the bots are unchanged:** their kicks still play out exactly as now.
- `-FootballReturnAuto` keeps the old replays for you too (for captures, or if you'd rather skip returns).

## How it works (the one design choice)
The game stays a plain step-by-step machine; it never waits mid-kick. Instead:

1. Before the 3D game hands a result to the game (`apply`, `setup_for_next`, the start of a game), it runs the same
   call on a **copy** of the game first.
2. If the copy kicked to Home and that kick hasn't been played live yet, the 3D game stops and plays that kick live
   from the kick's recorded setup, with you as the returner.
3. Your return's result (and every stick and button you pressed, tick by tick) is handed to the real game as that
   kick's result. The real game then makes the call, and when it reaches that kick it uses your return instead of
   running its own.
4. Repeat until no live kick is left. This covers a return touchdown followed by your own kickoff (that one isn't a
   return, so it replays as now).

The game is deterministic: the copy and the real game are identical up to the kick, the kick has its own seed, and
the game's random numbers aren't touched by the return itself. So the copy always finds the same kick the real game
will make. A replay stays seed + inputs: the kick's record keeps your per-tick inputs, so a saved game, the debug view
and the booth replay your return exactly.

## The work, in order

### Step 1: the sim (`sim/`, no Unreal)
- `KickPlay::step(const Input* human)`: a human drives the returner. Before the catch: the AI's path until the stick
  moves, then the stick. Y on a punt: a fair catch while the ball is in the air (the same check the AI's fair catch
  goes through). X: a knee in the end zone after a kickoff catch. After the catch: `contact_->carrier_input(human,
  ai_stick)`, the path run plays and pass plays already use.
- `KickRecord` gains the returner's per-tick inputs (empty: AI), and a replay of the record steps with them.
- `Game` takes a live kick's result by kick number (`set_live_kick(index, report, inputs)`; also on `GameSetup`, for
  the opening kickoff, which happens in the constructor). `kickoff()` and `punt()` use it in place of
  `KickPlay(ks).run()`. Nothing else in the game changes.
- **Tests (tier 1):**
  - Handing the game its own AI result as a "live" kick changes nothing (the same game hash as without).
  - A human return replays identically from the record (seed + inputs → the same hash).
  - The stick moves the returner, and no input leaves him to the AI.
  - Y gives a fair catch on a punt and does nothing on a kickoff.
  - X in the end zone gives a touchback.
  - A copied game finds the same kicks as the real one.
- **Rulebook section 24:** a "Your return" entry (the controls, the AI-until-you-move rule, fair catch, the knee).
- No tuning run: the AI's kicks don't change. The hash tests prove that.

### Step 2: the 3D game (`unreal/`)
- The director's copy-then-apply step around `apply`, `setup_for_next` and the game's start, and a live kick stage:
  `StartKick` builds the play from the record's setup, `StepKick` feeds your input every tick (the same reading of
  the pad and keys as for the ball carrier), and at the whistle the result goes to the game.
- Y no longer fast-forwards during your live return (it's the fair catch). X means "take a knee" only while you're
  in the end zone after a kickoff catch. Everywhere else it's the carrier's dive, as now.
- On-screen prompts: "Y fair catch" while a punt is in the air, "X take a knee" in the end zone.
- The camera stays as now (behind the returner, looking up the field). Check how it feels once you can steer.
- `-FootballReturnBot`: a scripted returner (holds the stick upfield after the catch) for screen captures, and
  `-FootballReturnAuto`.
- **Show it:** a short capture of a kickoff return and a punt with a fair catch, for you to judge the feel.

### Later (not in this plan)
- Playing a coverage man when you kick (the kicking team; much like the user defender on passes).
- Picking the returner when two are back deep.
- Kick-return schemes (proposal #48 lists them as not built in the sim).

## Size
Step 1 is about a day with the tests. Step 2 is one to two days, most of it the director's flow and the feel pass.
Each step is checked on its own: step 1 by the quick tests (tier 1), step 2 by a build and your playtest.

## Decisions
- **Controls:** Y fair catch, X take a knee (Rob 2026-12-04).
- **Before the catch:** the AI gets him under the ball until you touch the stick (the plan's default; Rob didn't
  pick, easy to change).
