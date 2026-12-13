# Jersey v2: before and after

The same review set before (main at 50f9643, before jersey v2) and after (`jersey/v2`):
`py unreal/Football/Scripts/jersey_set.py <dir>` - the game stills (`before/`, `after/`, same names), the uniform lineup
(`uniforms_*.png`), and the frame times. Step-by-step shots are in `step6/` .. `step8/` (steps 1-5: their commits).
`-FootballJerseyV1` brings back the old look.

## What changed, by step

1. Fit by position: linemen broad, receivers and backs snug, the pads showing, the jersey tucked in (e7ce36d).
2. Real fabric: mesh body panels, twill pants, stitched seams, a sheen on the pants (b0d80aa).
3. Numbers and names: each team's font, outlined numbers front, back and sleeves, the name on the back (ad158b5).
4. Team sets from data: home, away and alternate for all 32 teams in `data/uniforms/`, home in the dark (a3d66df).
5. Pose-driven wrinkles: folds at the elbows, waist and knees, the jersey pulled tight over the pads when the arms go up (de69097).
6. Wear and weather: grass stains and mud that build over the game, the cloth soaked by rain and snow (ccf381e).
7. Gear by player: gloves, arm sleeves, cleats, towels and visors, so team-mates seldom match (fd1c6ff).
8. Close-up: numbers and names as sewn-on tackle twill, knit arm sleeves (52d5860).

## Frame times

1920x1080, VSync off, 25 s after a 5 s settle; average of 2 passes each, measured back to back on a quiet machine.

| Scene | Before | After | Change |
|---|---|---|---|
| NY day | 7.94 ms (126 fps) | 8.19 ms (122 fps) | +0.25 ms |
| NY day, close camera | 7.86 ms (128 fps) | 8.13 ms (123 fps) | +0.27 ms |
| BOS night | 8.40 ms (119 fps) | 8.66 ms (115 fps) | +0.26 ms |

All of it is on the GPU (the uniform material's extra work: fit, fabric, lettering, wrinkles, gear, wear); game-thread
time moves about 0.1 ms. Raw lines: `after/frame-times.txt`; the before run's are below.

```
NY_day          pass 1: frame 7.89 ms (p95 8.77, 127 fps), game 5.30, render 7.82, GPU 7.37 ms
NY_day_close    pass 1: frame 7.78 ms (p95 8.64, 129 fps), game 5.39, render 7.74, GPU 7.27 ms
BOS_night       pass 1: frame 8.34 ms (p95 9.07, 120 fps), game 5.23, render 8.30, GPU 7.89 ms
NY_day          pass 2: frame 7.98 ms (p95 8.88, 125 fps), game 5.32, render 7.94, GPU 7.47 ms
NY_day_close    pass 2: frame 7.94 ms (p95 8.81, 126 fps), game 5.33, render 7.90, GPU 7.42 ms
BOS_night       pass 2: frame 8.45 ms (p95 9.20, 118 fps), game 5.27, render 8.42, GPU 8.00 ms
```
