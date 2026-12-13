# Stadium v2: before and after (2026-12-12)

The same review set (`unreal/Football/Scripts/stadium_set.py`) before step 1 (`before/`) and after step 8 (`after/`), plus
the shots added along the way (outside, rain, snow, fog, sunset, the end zone names, the ring of honour), which have no before.
Shader Model 5, no ray tracing, no MegaLights; weather forced clear unless the shot names one.

## Frame times (1920x1080, VSync off, 25 s after a 5 s settle, two passes, nothing else running)

| Run | Before (ms) | After (ms) | GPU before / after | Game thread before / after |
|---|---|---|---|---|
| Plain ground, day | 7.58 / 7.71 | 7.37 / 7.51 | 7.1-7.2 / 6.9-7.0 | 4.6 / 5.2-5.5 |
| New York, day | 8.09 / 8.17 | 7.85 / 7.99 | 7.6-7.7 / 7.4-7.5 | 4.6-4.8 / 5.2 |
| Boston, night | 8.16 / 8.45 | 8.34 / 8.41 | 7.7 / 7.9-8.0 | 4.7-6.0 / 5.1 |
| Boston, night, wide view | 11.20 / 11.00 | 11.35 / 11.44 | 10.5-10.7 / 10.9-11.0 | 4.7-7.0 / 5.2 |

- By day the eight steps cost nothing measurable (a shade faster, within pass-to-pass noise of about 0.15 ms).
- At night about +0.1 ms from the game camera and +0.3 ms in the wide view: the lit skyline, the outside skin's windows,
  the night flashes in the stands.
- The game thread is up about 0.5 ms (4.6 to 5.2: the sideline people, chains, crowd reactions, weather shells, board
  painting), but the frame is bound by the GPU, so it doesn't show in the frame time.

## The 0.2 ms by day (step 6's leftovers)

Step 6's report measured New York by day at 7.88 / 7.95 ms, then 8.13 / 8.15 after the leftovers (press box, skyline
windows, painted names), and couldn't say which. Now:
- With the painted turf, end zone names and midfield logo all off (`-FootballOldField`), New York by day is 7.99 / 8.01 ms,
  the same as with them on (7.85 / 7.99). The names aren't it.
- The press box adds no lights (glowing boxes only), so it can't cost 0.2 ms either.
- After step 8 New York by day is back to 7.85 / 7.99, the step 6 numbers. So the 0.2 ms was the machine on the day
  (a busier session around it), not the stadium.

## What changed, step by step

1. Real skyline - `sky_*`, `skyend_*`, `wide_*`: each city's own downtown, street grid and traffic.
2. Structure - `out_NY_day`, `out_BOS_night`: an outside skin with floors, piers, ramps; trusses under the rim banks.
3. Video boards - every wide shot: the score board's live card; cards for big plays and replays.
4. Sideline life - `kick_*`, `side_NY_day`: players, coaches, cheerleaders, the chain crew, camera operators.
5. Weather and sky - `rain_*`, `snow_CHI_day`, `fog_BOS_dusk`, `sunset_NY_q1/q2`.
6. Crowd v3 - `side_NY_day`, `away_thin_day`: signs and flags, empty seats in patches, flashes at night.
7. Turf v2 - `names_CHI`, `snow_CHI_day`: outlined names (and the names fixed: they were streaks), wear over the game, snow.
8. Team identity - `ring_NY`, `wide_BOS_night`: seat patterns, roof styles, title banners, the ring of honour.
