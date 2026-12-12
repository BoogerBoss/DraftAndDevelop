# Stadium bowl (step 5): frame times

2026-12-11. RTX 3080 Ti, editor build run as `-game`, 1920 x 1080, vsync off, `-FootballWatch -FootballSeed=1
-FootballFrameStats=25` (25 s after a 5 s settle). Both bowls with the step 4 crowd (about 47,500 fans). Two passes each;
the first old-bowl pass overlapped a compiler run (left out).

| Bowl | View | Frame ms (pass 1 / 2) | fps | GPU ms |
|---|---|---|---|---|
| old (two straight decks) | game camera, day | (compiler) / 6.82 | 147 | 6.35 |
| new (three decks, seats, suites) | game camera, day | 7.33 / 7.49 | 135 | 6.9 |
| new | game camera, night | 6.77 / 7.11 | 144 | 6.3 |
| old | wide stadium view, day | 8.49 / 8.61 | 117 | 8.1 |
| new | wide stadium view, day | 10.31 / 10.39 | 96 | 9.8 |

- From the game camera the new bowl costs about 0.6 ms of GPU; with the whole bowl in view about 1.8 ms. Most of it is
  the 54,177 seats (two boxes each, 108k instances); the suites, ribbons, press box and tunnel are a few hundred pieces.
- The CPU doesn't move (all instanced, built once).
