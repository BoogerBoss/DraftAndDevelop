# Sacks per pressure by rusher role: findings and a parked trial (#14 B4, 2026-12-02)

Rob approved evening out how often each rusher role turns a pressure into a sack, with total sacks held. Parked as a
batch of its own: it re-tunes the pass rush and pocket together (shared core, full card).

## What `tune --stability` shows

A rusher's sacks per pressure repeats season to season (r 0.69), but within a role it's about 0: the role decides it,
not the man's ratings. The roles convert far apart (all seasons pooled):

| Who got the pressure | Sacks per pressure | Engaged at the pressure | ... sack when free |
|---|---|---|---|
| Edges | 0.30-0.37 | about 60% | 0.49-0.50 |
| Interior tackles | 0.05-0.14 | about 70% | 0.11-0.12 |
| Blitzing defenders | 0.24-0.53 | 25-37% | 0.33-0.50 |

NFL roles convert alike, about 0.12-0.16. Two causes in the sim:
- A free rusher at arm's reach is a sack unless the QB's slip roll saves him (pocket.cpp `slips_sack`); edges and
  blitzers arrive free far more often, and fast.
- An engaged rusher can never sack, and interior pressure is mostly a tackle driving his blocker back.

## The trial (not kept)

1. **The QB feels the hit, not the yards:** `nearest_free_rusher` as distance less 0.3 s of the rusher's closing speed.
   Alone: edges 0.20-0.22, blitzers 0.18-0.19, tackles 0.04-0.07; fewer pressures and sacks.
2. **The collapsing pocket:** an engaged rusher square in front of the QB (in front, within 0.8 m across), within 0.6 m,
   sacks at 6 a second. Raised tackles only to 0.06-0.09 and lifted edges again when not limited to square-on.
3. **A free arrival slips more:** +0.15 to +0.25 on the slip roll.

Best mix: edges 0.21-0.31, blitzers 0.20-0.32, tackles 0.06-0.09; league sacks 2.0 a game (target 2.2-2.8) and points
24.1 (21-24) - the QB's earlier reaction helps the passing game.

## Next time

Re-tune together, with the full card: the pressure ring (2 yd), the QB's time-based feel, the collapse, the slip, the
pressure-throw and throw-away bars, then sacks, pressure rate and points back to target. Measure with
`tune --stability 6 --stab-shuffle` (the role column and the by-role rates) and the per-role split (pressures engaged
or free, and how each converts).
