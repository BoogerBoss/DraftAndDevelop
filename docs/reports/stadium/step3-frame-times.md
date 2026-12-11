# Stadium lighting (step 3): frame times

2026-12-11. NVIDIA GeForce RTX 3080 Ti (12 GB; hardware ray tracing capable), editor build run as `-game`, 1920 x 1080
windowed, vsync off, no frame cap, `-FootballWatch -FootballSeed=1 -FootballFrameStats=25` (25 s after a 5 s settle: the
kickoff and the first plays from the game camera).

| Lighting | Frames | Frame ms (avg) | p95 ms | fps | Game ms | Render ms | GPU ms |
|---|---|---|---|---|---|---|---|
| old (before step 3) | 5019 | 4.98 | 5.85 | 201 | 4.40 | 4.60 | 4.50 |
| day | 4045 | 6.18 | 7.03 | 162 | 4.33 | 6.15 | 5.70 |
| dusk | 3965 | 6.31 | 7.26 | 159 | 4.44 | 6.27 | 5.83 |
| night | 4488 | 5.57 | 6.33 | 179 | 4.80 | 5.41 | 5.14 |
| night + MegaLights | 741 | 33.78 | 35.19 | 30 | 5.97 | 33.77 | 33.26 |
| night + MegaLights, hardware RT asked for | 764 | 32.77 | 33.92 | 31 | 6.03 | 32.76 | 32.24 |

- The presets cost about 0.6 - 1.3 ms of GPU over the old lighting (three soft shadowed lights, the glow, the boards).
- Dusk was measured with its banks at 0.8 (since raised to 1.0; a light's strength doesn't change its cost).
- MegaLights runs on software tracing here: the project's shaders are Shader Model 5, and Unreal's hardware ray tracing needs
  Shader Model 6 ("Ray tracing is disabled. Reason: not supported by current RHI" with `r.RayTracing=True` from the command
  line). Turning it on is a project setting (D3D12 targeted shader format SM6 + Support Hardware Ray Tracing) and a full
  shader rebuild; not done.
