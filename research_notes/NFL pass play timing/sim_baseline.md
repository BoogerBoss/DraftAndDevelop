# The sim today (2026-11-23, commit f83fe82) - measured, not research

Source: `tune --qbstats 200` (200 full AI games), `tune --eleven --reps 300` (11-on-11 pass reps),
`tune --separation --reps 200` (7-on-7, QB holding the ball).

## Time to throw (snap to release)
- All throws incl. throwaways: 2.21 s average.
- By drop: quick (1-step) 11% of throws at 1.19 s; rhythm (3-step) 66% at 2.31 s; deep (5-step) 23% at 2.44 s.
- Clean pocket 1.99 s (74% of throws); pressured 2.85 s (26%).
- From the gun 2.17 s, under centre 2.45 s.
- By concept: Slant-flat 1.44, Smash 2.03, Boot 2.08, Curl-flat 2.19, Mesh 2.30, Outs 2.38, Four verticals 2.47,
  Dagger 2.72, Stick-nod 2.79, PA cross 2.89; Bubble 0.71, RB screen 1.41.

## Reads
- Share of throws: pre-snap hot 3%, first read 50% (1.86 s), second read 18% (2.79 s), third read 9% (2.93 s),
  fourth+ 0.2%, to the back 20% (2.52 s).
- 11-on-11 reps: why he threw - read 61%, checkdown 14%, hot 11%, pressure 3%, clock 0%;
  read step of read throws - 1st 82%, 2nd 16%, 3rd 2%.
- Working through a progression is worth about 0 points (QBprog probe in the position-impact tuner).

## Pressure
- Pressure 29.6% of dropbacks; median time to pressure 2.73 s; sacks 4.9% in 11-on-11 reps, 7.0% in full games
  (sacks + scrambles + throwaways 17.4% of dropbacks).
- Sacks per pressure 17%. Pressure from a lineman beating his block 92%, unblocked blitzer 1%, blitzer beating pickup 7%.
- Five-man protection (nobody but the line) 92% of dropbacks.
- Scrambles 3.9-4.8%, throwaways 5.5-7.1%, escapes 7-9%.

## Separation (yards to nearest defender, QB holding the ball, at 1.8 s / 2.6 s)
- Typical routes show 3-9 yards at 1.8 s against zone (e.g. Cover 2 go 8.0, Cover 3 out 9.5, Cover 3 slant 3.4-7.3,
  fire zone out 9.5), and about 1-3 yards in Cover 4 / Palms on verticals. Many receivers are wide open at the
  first read's time, so the first read is usually thrown and later reads rarely help.

## Outcomes
- 65.8-68.1% completions, 7.2-7.5 yards an attempt, INT 2.4% of attempts, aDOT 7.4 yards, 20+ yd completions 9.9%.
