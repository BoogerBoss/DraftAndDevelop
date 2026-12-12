# Step 6 and bowl extras: frame times (2026-12-12)

1920x1080, day unless noted, `-FootballWatch -FootballSeed=1 -FootballFrameStats=25` (25 s after a 5 s settle), two passes
each, nothing else running. Frame time (ms), with the GPU's share.

| Ground | Seats / fans | Pass 1 | Pass 2 | GPU |
|---|---|---|---|---|
| Old bowl (`-FootballOldBowl`) | boxes / 47k | 6.72 | 6.83 | 6.3 |
| Plain ground (step 5 + portals and rails) | 53,308 / 46,918 | 7.31 | 7.48 | 6.9 |
| New York (82,500, 3 decks, open) | 83,320 / 73,333 | 7.88 | 7.95 | 7.4 |
| Paris (64,000, retractable open, centre board) | 64,601 / 56,879 | 7.65 | 7.66 | 7.2 |
| Detroit (65,000, dome, indoor light) | 65,399 / 57,584 | 7.13 | 7.09 | 6.6 |
| Plain, wide view (`-FootballStadiumCam`) | | 10.29 | 10.33 | 9.8 |
| New York, wide view | | 11.66 | 11.70 | 11.2 |

- Portals and aisle rails: nothing measurable (the plain ground was 7.33 / 7.49 ms in step 5, 10.3 / 10.4 wide).
- Size is what costs: New York's 30,000 more seats and 26,000 more fans add about 0.5 ms from the game camera and 1.4 ms
  in the wide view. CPU (game thread) unchanged.
- A dome is cheaper than an open ground of the same size: no sun shadows, the sky hidden.

## Leftovers (2026-12-12, later): press box, skyline windows, painted names, crowd from the gate

Same settings, two passes, nothing else running.

| Ground | Pass 1 | Pass 2 | Before (above) |
|---|---|---|---|
| Plain ground, day | 7.59 | 7.69 | 7.31 / 7.48 |
| New York, day | 8.13 | 8.15 | 7.88 / 7.95 |
| Boston at night (lit city windows) | 8.12 | 8.17 | (not measured) |
| Boston at night, wide view | 11.12 | 11.15 | (not measured) |

- About 0.2 ms more by day, where there are no lit windows: the painted names and the press box's lights, or the
  machine since the morning (not separated).
