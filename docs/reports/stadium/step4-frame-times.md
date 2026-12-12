# Stadium crowd (step 4): frame times

2026-12-11. RTX 3080 Ti, editor build run as `-game`, 1920 x 1080, vsync off, day lighting, `-FootballWatch -FootballSeed=1
-FootballFrameStats=25` (25 s after a 5 s settle). Two passes each. A pass that overlapped another session's C++ build
(30+ compilers) is left out (marked).

| Crowd | View | Frame ms (pass 1 / 2) | fps | GPU ms | Game ms |
|---|---|---|---|---|---|
| old boxes (about 35k, a seat every 75 cm) | game camera | 5.94 / 6.05 | 166 | 5.5 | 4.7 |
| fans, 47,498 (seat 55 cm, the default) | game camera | 6.70 / 6.81 | 148 | 6.3 | 4.8 |
| fans, 47,498, not animated (`-FootballCrowdStill`) | game camera | 6.27 / 6.35 | 158 | 5.9 | 4.7 |
| fans, 60,823 (seat 43 cm) | game camera | 7.05 / (build) | 142 | 6.6 | 4.5 |
| old boxes | wide stadium view | (build) / 6.70 | 149 | 6.2 | 4.5 |
| fans, 60,823 | wide stadium view | 9.03 / 9.14 | 110 | 8.6 | 4.9 |
| fans, 60,823, moods cycling | wide stadium view | 9.15 / 9.25 | 108 | 8.7 | 4.7 |

- From the game camera the default crowd costs about 0.8 ms of GPU over the boxes (about 0.45 ms of it the animation);
  60k fans about 1.1 ms. The whole bowl in view at 60k: about 2.4 ms. Mood changes cost nothing measurable.
- The CPU (game thread) doesn't move: the fans are four instanced meshes animated in the vertex shader, no per-fan ticking.
- The first, discarded set of runs overlapped another session's build and read 8-17 ms with no pattern.
